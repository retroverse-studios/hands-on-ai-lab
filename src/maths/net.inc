; The network: NIN inputs, nh hidden neurons (0 to 4; 0 is one neuron with no
; hidden layer), one output. It follows sims/nn_model.py step for step and
; must give the same bytes. docs/04-maths-spec.md says it in words.
;
; Weights are signed 16-bit, low bytes in WL and high bytes in WH: hidden
; neuron j's NIN+1 weights at j*(NIN+1), then the output's at w2base.
; The bias is an input that is always 255: XB+NIN and HID+nh hold it.
;
; Needs mul.inc (MulQS, MulSSigned), and GetSig and GetDer: A = Sig[X], A = Der[X].
; On the cartridge those two tables are in the data slice, so they are read
; through the fixed slice.
; Zero page the includer must define:
; rngL rngH nh nshift w2base n2   WL WH (NMAXW each)  XB (NIN+1)  HID (5)
;   DHL DHH (4 each)  dol tt outp  acc0 acc1 acc2  wi ti cnt jj kk wb  inp (2)

NIN     = 2

; ---------------------------------------------------------------- NetInit
; In: rngL rngH, the seed (not 0). nh, nshift. Out: random weights, the
; bias inputs set. Each weight takes sixteen steps of the LFSR, then is its
; low 9 bits less 256: -256 to 255. Hidden weights first, row by row.
; As units: NetInitStart, then NetInitW for X = 0 to acc2-1, in order.
        SUBROUTINE
NetInit jsr NetInitStart
        ldx #0
.w      jsr NetInitW
        inx
        cpx acc2
        bne .w
        rts

; NetInitStart: the sizes and the bias inputs. acc2 = how many weights.
        SUBROUTINE
NetInitStart
        lda nh
        asl
        clc
        adc nh
        sta w2base              ; nh x 3
        lda nh
        bne .h
        lda #NIN
.h      clc
        adc #1
        sta n2                  ; the output's weights
        clc
        adc w2base
        sta acc2                ; how many weights in all
        lda #255
        sta XB+NIN
        ldx nh
        sta HID,x               ; the hidden layer's bias
        rts

; NetInitW: weight X, from the next sixteen steps of the LFSR. X is kept.
        SUBROUTINE
NetInitW
        ldy #16
.s      lsr rngH
        ror rngL
        bcc .n
        lda rngH
        eor #$B4
        sta rngH
.n      dey
        bne .s
        lda rngL
        sta WL,x
        lda rngH
        and #1
        sec
        sbc #1                  ; bit 8 clear: $FF, set: $00
        sta WH,x
        rts

; ---------------------------------------------------------------- Sum
; One neuron. In: X, its first weight's index. cnt, how many inputs. inp,
; a pointer to them. Out: A, the neuron's output, SIG[(sum >> 5) + 128]
; with the index held to 0-255. The sum is of mul(w, a), each rounded down,
; in 24 bits.
        SUBROUTINE
Sum     stx wi
        lda #0
        sta acc0
        sta acc1
        sta acc2
        sta ti
.t      ldx wi
        lda WL,x
        sta mw
        lda WH,x
        sta mw+1
        ldy ti
        lda (inp),y
        sta mb
        jsr MulQS
        ldx #0                  ; the top byte of r1 r2 widened to 24 bits
        lda r2
        bpl .p
        dex
.p      clc
        lda acc0
        adc r1
        sta acc0
        lda acc1
        adc r2
        sta acc1
        txa
        adc acc2
        sta acc2
        inc wi
        inc ti
        lda ti
        cmp cnt
        bne .t
; The index: sum + 4096 is 0 to 8191 when the index is in range, and then
; the index is that divided by 32.
        clc
        lda acc1
        adc #$10
        sta acc1
        lda acc2
        adc #0
        bmi .low
        bne .high
        lda acc1
        cmp #$20
        bcs .high
        asl
        asl
        asl
        sta t0
        lda acc0
        lsr
        lsr
        lsr
        lsr
        lsr
        ora t0
        tax
        jmp GetSig
.low    ldx #0
        jmp GetSig
.high   ldx #255
        jmp GetSig

; ---------------------------------------------------------------- the units
; A training step and a forward pass are split into units, each well under
; 2,000 cycles, so a room can spread them over frames. Forward and Train
; below run them in order, and are what tests/maths/test_net.py checks.
;
;   NetHid      X = j: hidden neuron j's output into HID+j
;   NetOut      the output into outp
;   NetDeltaOut the output's delta into dol
;   NetDeltaHid X = j: hidden neuron j's delta into DHL+j/DHH+j
;   NetUpdHid   X = j: hidden neuron j's weights move
;   NetUpdOut   the output's weights move

        SUBROUTINE
NetHid  stx jj
        lda #XB
        sta inp
        lda #0
        sta inp+1
        lda #NIN+1
        sta cnt
        txa                     ; j x (NIN+1) = j x 3
        asl
        clc
        adc jj
        tax
        jsr Sum
        ldx jj
        sta HID,x
        rts

; Points inp at the output's inputs: the hidden outputs, or with no hidden
; layer the inputs themselves.
        SUBROUTINE
OutInputs
        lda #0
        sta inp+1
        lda nh
        beq .x
        lda #HID
        sta inp
        rts
.x      lda #XB
        sta inp
        rts

        SUBROUTINE
NetOut  jsr OutInputs
        lda n2
        sta cnt
        ldx w2base
        jsr Sum
        sta outp
        rts

; NetDeltaOut: the output's delta into dol, -63 to 63.
        SUBROUTINE
NetDeltaOut
        lda tt                  ; e = tt - outp, signed 16-bit
        sec
        sbc outp
        sta mw
        lda #0
        sbc #0
        sta mw+1
        ldx outp
        jsr GetDer
        sta mb
        jsr MulQS
        lda r1
        sta dol                 ; -63 to 63, so r2 is only its sign
        rts

; NetDeltaHid: X = j: hidden neuron j's delta into DHL/DHH, from the output
; weights before any of them moves.
        SUBROUTINE
NetDeltaHid
        stx jj
        txa
        clc
        adc w2base
        tax
        lda WL,x
        sta mw
        lda WH,x
        sta mw+1
        lda dol                 ; the delta fits a signed byte
        sta mb
        jsr MulSSigned
        lda r1
        sta mw
        lda r2
        sta mw+1
        ldx jj
        lda HID,x
        tax
        jsr GetDer
        sta mb
        jsr MulQS
        ldx jj
        lda r1
        sta DHL,x
        lda r2
        sta DHH,x
        rts

        SUBROUTINE
NetUpdHid
        stx jj
        txa
        asl
        clc
        adc jj
        sta wb                  ; j x 3, the row's first weight
        lda #0
        sta kk
.k      ldx jj
        lda DHL,x
        sta mw
        lda DHH,x
        sta mw+1
        ldx kk
        lda XB,x
        sta mb
        jsr MulQS
        ldx wb
        jsr AddShifted
        inc wb
        inc kk
        lda kk
        cmp #NIN+1
        bne .k
        rts

        SUBROUTINE
NetUpdOut
        jsr OutInputs
        lda #0
        sta jj
.u      lda dol
        sta mw
        asl                     ; its sign, to the carry,
        lda #0
        adc #$FF
        eor #$FF                ; and to the high byte: $FF if negative
        sta mw+1
        ldy jj
        lda (inp),y
        sta mb
        jsr MulQS
        lda w2base
        clc
        adc jj
        tax
        jsr AddShifted
        inc jj
        lda jj
        cmp n2
        bne .u
        rts

; ---------------------------------------------------------------- Forward
; In: XB, the inputs. Out: HID, the hidden outputs; outp, the output.
        SUBROUTINE
Forward ldx #0
        cpx nh
        beq .out
.h      stx kk
        jsr NetHid
        ldx kk
        inx
        cpx nh
        bne .h
.out    jmp NetOut

; ---------------------------------------------------------------- Train
; One example. In: XB, the inputs; tt, the target. Out: outp, the output
; before learning; every weight moved once.
        SUBROUTINE
Train   jsr Forward
        jsr NetDeltaOut
        ldx #0
        cpx nh
        beq .out
.d      stx wi
        jsr NetDeltaHid
        ldx wi
        inx
        cpx nh
        bne .d
        ldx #0
        cpx nh
        beq .out
.h      stx wi                  ; NetUpdHid uses jj, kk and wb, not wi
        jsr NetUpdHid
        ldx wi
        inx
        cpx nh
        bne .h
.out    jmp NetUpdOut

; ---------------------------------------------------------------- AddShifted
; Weight X += (r1 r2 shifted left nshift times), held to -32768 to 32767.
        SUBROUTINE
AddShifted
        ldy nshift
        beq .add
.s      asl r1
        rol r2
        dey
        bne .s
.add    clc
        lda WL,x
        adc r1
        sta WL,x
        lda WH,x
        adc r2
        bvc .ok
        bmi .max                ; two positives made a negative
        lda #$80
        sta WH,x
        lda #$00
        sta WL,x
        rts
.max    lda #$7F
        sta WH,x
        lda #$FF
        sta WL,x
        rts
.ok     sta WH,x
        rts
