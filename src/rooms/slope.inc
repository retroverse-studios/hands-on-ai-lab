; Ball on a slope, from AI Toys' Gradient Descent, with its curve: nine
; points joined by Catmull-Rom pieces, a shallow valley near 7.4 and a deep
; one near 2.35. The ball reads the slope under it and steps the other way,
; w <- w - step size x slope x 0.16, and never sees the other valley.
; docs/rooms/ball-on-a-slope.md is the specification; sims/slope_model.py
; the model this must match step for step and dot for dot. The pieces'
; numbers are in slope_tables.inc, made from the model.

; What the work is doing. Each unit is at most about 30 timer ticks.
GD_WIPE  = 0                    ; the picture cleared, eight rows a unit
GD_CAT   = 1                    ; the curve, a column at a time: its piece and T,
GD_CERR  = 2                    ; its error,
GD_CDRAW = 3                    ; and its dots
GD_LABEL = 4                    ; DEEP and SHALLOW under it: copied, then a half line a unit
GD_EAT   = 5                    ; where the ball is: its piece and T,
GD_EERR  = 6                    ; the error,
GD_ESLP  = 7                    ; and the slope
GD_ERASE = 8                    ; the ball taken off
GD_BPOS  = 9                    ; where it goes
GD_BALL  = 10                   ; and drawn there, in two units
GD_IDLE  = 11
GD_STEP  = 12                   ; a footprint, and a step
GD_FOOT  = 13                   ; the footprints rubbed out
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
BsNeed  .byte 23, 12, 23, 27, 28, 12, 23, 16, 25, 15, 23, 0, 12, 6
BS_TEXT = 29                    ; and a line's words copied, its numbers written, or half of it drawn

BS_FOOT = 44                    ; the footprints' row

; ---------------------------------------------------------------- start
        SUBROUTINE
BsInit  lda #0
        sta BSROOM
        sta BSDIRTY
        sta BSJOB
        sta BSHOLD
        sta BSREP
        sta BSDRAWN
        sta BSK
        rts

; BsFresh: RESET, or into the room. Dropped at 8.8, step size 1. If the
; curve is not all drawn yet, the picture from the start.
        SUBROUTINE
BsFresh lda #88
        sta BSDROP
        lda #4
        sta BSRATE
        lda BSJOB
        cmp #GD_EAT
        bcs BsPlace
        lda #GD_WIPE
        sta BSJOB
        lda #0
        sta BSK
        sta BSDRAWN
        beq BsPlace0
; BsPlace: the ball dropped at the drop point: no steps, no footprints.
BsPlace lda #GD_FOOT
        sta BSJOB
BsPlace0 lda #0
        sta BSW
        sta BSSTEPS
        sta BSVERD
        lda BSDROP
        sta BSW+1               ; a tenth is 256
        lda #$FF
        sta BSDIRTY
        sta BSBUILT
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
BsWork  ldx BSROOM
        bne .room
        cmp #0                  ; the help page, which this room draws itself
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta BSROOM
        jmp BsFresh
.help   lda BSDIRTY
        cmp #14
        bcs .hx
        TIME_LEFT BS_TEXT
        bcs .hgo
.hx     rts
.hgo    lda BSDIRTY
        and #1
        bne .hdraw              ; a right half: its line is copied already
        lda BSK
        bne .hdraw
        inc BSK                 ; a left half: its line copied first, drawn next time
        lda BSDIRTY
        lsr
        clc
        adc #9                  ; help line n is text line 9 + n
        jsr BsCopy
        jmp .help
.hdraw  lda #0
        sta BSK
        lda BSDIRTY
        lsr
        tax
        lda BsHRow,x
        sta trow
        lda #0
        bcc .hc
        lda #12
.hc     sta tcol
        jsr BsDraw
        inc BSDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr BsInput
.sched  lda BSJOB               ; text once the picture is cleared and the curve drawn
        cmp #GD_EAT
        bcc .job
        lda BSDIRTY
        beq .job
        TIME_LEFT BS_TEXT
        bcc .out
        jsr BsText
        jmp .sched
.job    ldx BSJOB
        cpx #GD_IDLE
        beq .out
        lda INTIM
        bmi .out
        cmp BsNeed,x
        bcc .out
        jsr .call
        jmp .sched
.call   lda BsJobHi,x
        pha
        lda BsJobLo,x
        pha
.out    rts

BsJobLo .byte <(BsWipe-1), <(BsCAt-1), <(BsCErr-1), <(BsCDraw-1), <(BsLabel-1), <(BsEAt-1), <(BsEErr-1), <(BsESlp-1)
        .byte <(BsErase-1), <(BsBPos-1), <(BsBall-1), 0, <(BsStep-1), <(BsFoot-1)
BsJobHi .byte >(BsWipe-1), >(BsCAt-1), >(BsCErr-1), >(BsCDraw-1), >(BsLabel-1), >(BsEAt-1), >(BsEErr-1), >(BsESlp-1)
        .byte >(BsErase-1), >(BsBPos-1), >(BsBall-1), 0, >(BsStep-1), >(BsFoot-1)
BsHRow  .byte 0, 16, 24, 32, 48, 56, 72

; ---------------------------------------------------------------- the picture
; BsWipe: rows 8 k to 8 k + 7 cleared, k = BSK; ten units. Then the curve.
        SUBROUTINE
BsWipe  jsr BsZRow
        lda BSK
        asl
        asl
        asl
        sta BSTMP
        lda #8
        sta BSTMP+1
.r      lda BSTMP
        eor #$FF
        sec
        adc #79
        tay
        jsr PutRow
        inc BSTMP
        dec BSTMP+1
        bne .r
        inc BSK
        lda BSK
        cmp #10
        bne .x
        lda #GD_CAT
        sta BSJOB
        lda #5
        sta BSC
        lda #0
        sta BSCW
        sta BSCW+1
        lda #$FF
        sta BSPREV
.x      rts

BsZRow  lda #0
        ldx #11
.z      sta BSROW,x
        dex
        bpl .z
        rts

; BsCurve: column BSC, at W = 305 (BSC - 5). Its row, and an upright line
; to the row of the column before: this column takes the rows between.
        SUBROUTINE
BsCAt   lda BSCW
        sta BSE
        lda BSCW+1
        sta BSE+1
        jsr BsAt
        lda #GD_CERR
        sta BSJOB
        rts
BsCErr  jsr BsErr
        lda #GD_CDRAW
        sta BSJOB
        rts
BsCDraw lda #GD_CAT
        sta BSJOB
        jsr BsRow
        sta BSTMP               ; its row
        sta BSTMP+1             ; the line's top
        sta BSTMP+2             ; and bottom
        ldx BSPREV
        cpx #$FF
        beq .draw
        cpx BSTMP
        bcs .ge
        inx                     ; the one before is higher: from just under it
        stx BSTMP+1
        bcc .draw
.ge     beq .draw
        dex                     ; lower: to just over it
        stx BSTMP+2
.draw   ldx BSC
        ldy BSTMP+1
        jsr Plot
        inc BSTMP+1
        lda BSTMP+2
        cmp BSTMP+1
        bcs .draw
        lda BSTMP
        sta BSPREV
        inc BSC
        clc
        lda BSCW
        adc #<305
        sta BSCW
        lda BSCW+1
        adc #>305
        sta BSCW+1
        lda BSC
        cmp #90
        bne .x
        lda #GD_LABEL
        sta BSJOB
        lda #0
        sta BSK
        lda #8                  ; and the valleys' names copied
        jmp BsCopy
.x      rts

; BsLabel: half BSK of "    DEEP     SHALLOW    ", row 48.
        SUBROUTINE
BsLabel lda #48
        sta trow
        lda BSK
        beq .l
        lda #12
.l      sta tcol
        jsr BsDraw
        inc BSK
        lda BSK
        cmp #2
        bne .x
        lda #GD_EAT
        sta BSJOB
        lda #$FF
        sta BSDIRTY
        sta BSBUILT
.x      rts

; BsEval: the error and the slope at the ball.
        SUBROUTINE
BsEAt   lda BSW
        sta BSE
        lda BSW+1
        sta BSE+1
        jsr BsAt
        lda #GD_EERR
        sta BSJOB
        rts
BsEErr  jsr BsErr
        lda BSH
        sta BSERR
        lda BSH+1
        sta BSERR+1
        lda #GD_ESLP
        sta BSJOB
        rts
BsESlp  jsr BsSlope
        lda BSH
        sta BSG
        lda BSH+1
        sta BSG+1
        lda #GD_ERASE
        sta BSJOB
        rts

; BsErase: the dots the ball lit, turned off again: the curve under it stays.
        SUBROUTINE
BsErase lda BSDRAWN
        beq .done
        lda #8
        sta BSK
.k      asl BSMASK              ; dot 8 first, as BsBall left them
        rol BSMASK+1
        bcc .n
        ldx BSK
        lda BsDX,x
        clc
        adc BSBX
        pha
        lda BsDY,x
        clc
        adc BSBY
        tay
        pla
        tax
        jsr FlipDot
.n      dec BSK
        bpl .k
        lda #0
        sta BSDRAWN
.done   lda #GD_BPOS
        sta BSJOB
        rts

; BsBall: three by three dots sitting on the curve at the ball, each lit if
; it was not already, and a note of which it lit.
        SUBROUTINE
BsBPos  jsr BsCol
        lda BSP+2
        clc
        adc #5
        sta BSBX
        lda BSERR
        sta BSH
        lda BSERR+1
        sta BSH+1
        jsr BsRow
        sta BSBY
        lda #0
        sta BSK
        lda #GD_BALL
        sta BSJOB
        rts
; Dots 0-4 in one unit, 5-8 in the next.
BsBall
.k      ldx BSK
        lda BsDX,x
        clc
        adc BSBX
        sta BSTMP
        lda BsDY,x
        clc
        adc BSBY
        sta BSTMP+1
        tay
        ldx BSTMP
        jsr FlipDot
        beq .lit
        ldx BSTMP               ; on already: back as it was
        ldy BSTMP+1
        jsr FlipDot
        clc
        bcc .bit
.lit    sec
.bit    ror BSMASK+1
        ror BSMASK
        inc BSK
        lda BSK
        cmp #9
        beq .all
        cmp #5
        bne .k
        rts
.all    lda #1
        sta BSDRAWN
        lda #GD_IDLE
        sta BSJOB
        lda #$3F                ; the numbers and the verdict
        ora BSDIRTY
        sta BSDIRTY
        lda #$FF
        sta BSBUILT
        rts

BsDX    .byte $FF, 0, 1, $FF, 0, 1, $FF, 0, 1
BsDY    .byte $FD, $FD, $FD, $FE, $FE, $FE, $FF, $FF, $FF

; BsStep: a footprint where the ball is; then W less (slope x K) >> 16, and
; the verdict: off the edge, settled (moved 10 or less), or 200 steps.
        SUBROUTINE
BsStep  ldx BSBX
        ldy #BS_FOOT
        jsr Plot
        lda BSG
        sta BSMA
        lda BSG+1
        sta BSMA+1
        ldx BSRATE
        lda BsKLo,x
        sta BSMB
        lda BsKHi,x
        sta BSMB+1
        jsr BsMul               ; the move: BSP+2, BSP+3
        sec
        lda BSW
        sbc BSP+2
        sta BSE
        lda BSW+1
        sbc BSP+3
        sta BSE+1
        inc BSSTEPS
        lda BSE+1
        bmi .left
        lda #<25600
        cmp BSE
        lda #>25600
        sbc BSE+1
        bcc .right
        lda BSE                 ; on the curve
        sta BSW
        lda BSE+1
        sta BSW+1
        lda BSP+3               ; moved 10 or less?
        bmi .neg
        bne .moving
        lda BSP+2
        cmp #11
        bcc .settled
        bcs .moving
.neg    cmp #$FF
        bne .moving
        lda BSP+2
        cmp #$F6
        bcs .settled
.moving lda BSSTEPS
        cmp #200
        bcc .ev
        lda #4
        bne .v
.settled lda #2                 ; shallow, unless within 0.5 of 2.2: 4353 to 6911
        sta BSTMP
        lda BSW
        cmp #<4353
        lda BSW+1
        sbc #>4353
        bcc .sh
        lda BSW
        cmp #<6912
        lda BSW+1
        sbc #>6912
        bcs .sh
        dec BSTMP
.sh     lda BSTMP
        bne .v
.left   lda BSE+1               ; off the left: kept to -0.4
        cmp #$FC
        bcs .keep
        lda #$00
        sta BSW
        lda #$FC
        sta BSW+1
        bne .off
.right  lda #<26624             ; off the right: kept to 10.4
        cmp BSE
        lda #>26624
        sbc BSE+1
        bcs .keep
        lda #<26624
        sta BSW
        lda #>26624
        sta BSW+1
        bne .off
.keep   lda BSE
        sta BSW
        lda BSE+1
        sta BSW+1
.off    lda #3
.v      sta BSVERD
.ev     lda #GD_EAT
        sta BSJOB
        rts

; BsFoot: the footprints' row cleared. Then the ball, where it was dropped.
        SUBROUTINE
BsFoot  jsr BsZRow
        ldy #79-BS_FOOT
        jsr PutRow
        lda #GD_EAT
        sta BSJOB
        rts

; ---------------------------------------------------------------- the sums
; BsMul: BSP = BSMA, signed, times BSMB, unsigned, all 32 bits: two of
; MulQS's 16 by 8, the second a byte up.
        SUBROUTINE
BsMul   lda BSMA
        sta mw
        lda BSMA+1
        sta mw+1
        lda BSMB
        sta mb
        jsr MulQS
        lda r0
        sta BSP
        lda r1
        sta BSP+1
        lda r2
        sta BSP+2
        and #$80
        beq .p
        lda #$FF
.p      sta BSP+3
        lda BSMB+1
        sta mb
        jsr MulQS
        clc
        lda r0
        adc BSP+1
        sta BSP+1
        lda r1
        adc BSP+2
        sta BSP+2
        lda r2
        adc BSP+3
        sta BSP+3
        rts

; BsAt: the piece of the curve W = BSE is in, BSI, and T in it, BST:
; (U R) >> 8, U = W less the piece's start, at most 65535; 0 left of it.
        SUBROUTINE
BsAt    ldx #0
        lda BSE+1
        bmi .left
.find   cpx #7
        beq .got
        lda BsXLo+1,x           ; past the next piece's start?
        cmp BSE
        lda BsXHi+1,x
        sbc BSE+1
        bcs .got
        inx
        bne .find
.got    stx BSI
        sec
        lda BSE
        sbc BsXLo,x
        sta BSMA
        lda BSE+1
        sbc BsXHi,x
        sta BSMA+1
        ora BSMA
        beq .zero
        lda BsRLo,x
        sta BSMB
        lda BsRHi,x
        sta BSMB+1
        jsr BsMul
        lda BSP+3
        bne .max
        lda BSP+1
        sta BST
        lda BSP+2
        sta BST+1
        rts
.max    lda #$FF
        sta BST
        sta BST+1
        rts
.left   stx BSI
.zero   lda #0
        sta BST
        sta BST+1
        rts

; BsHT: BSH = (BSH x T) >> 16, rounded down.
        SUBROUTINE
BsHT    lda BSH
        sta BSMA
        lda BSH+1
        sta BSMA+1
        lda BST
        sta BSMB
        lda BST+1
        sta BSMB+1
        jsr BsMul
        lda BSP+2
        sta BSH
        lda BSP+3
        sta BSH+1
        ldx BSI
        rts

        MAC BSADD               ; BSH += {1},x and {2},x
        clc
        lda BSH
        adc {1},x
        sta BSH
        lda BSH+1
        adc {2},x
        sta BSH+1
        ENDM

; BsErr: the error x 1024 at BSI, BST, into BSH: a3, a2, a1, a0 by Horner.
        SUBROUTINE
BsErr   ldx BSI
        lda BsA3Lo,x
        sta BSH
        lda BsA3Hi,x
        sta BSH+1
        jsr BsHT
        BSADD BsA2Lo, BsA2Hi
        jsr BsHT
        BSADD BsA1Lo, BsA1Hi
        jsr BsHT
        BSADD BsA0Lo, BsA0Hi
        rts

; BsSlope: the slope x 1024, the same way from e3, e2, e1.
        SUBROUTINE
BsSlope ldx BSI
        lda BsE3Lo,x
        sta BSH
        lda BsE3Hi,x
        sta BSH+1
        jsr BsHT
        BSADD BsE2Lo, BsE2Hi
        jsr BsHT
        BSADD BsE1Lo, BsE1Hi
        rts

; BsRow: A = 47 - (BSH x 227) >> 16, the row for an error BSH.
        SUBROUTINE
BsRow   lda BSH
        sta BSMA
        lda BSH+1
        sta BSMA+1
        lda #227
        jsr BsMulB
        lda #47
        sec
        sbc BSP+2
        rts

; BsCol: BSP+2 = (W x 216) >> 16: the ball's column, less 5.
        SUBROUTINE
BsCol   lda BSW
        sta BSMA
        lda BSW+1
        sta BSMA+1
        lda #216
BsMulB  sta BSMB                ; times A
        lda #0
        sta BSMB+1
        jmp BsMul
        clc
        adc #5
        rts

; ---------------------------------------------------------------- the controls
; Fire: a step; held, a step every 8 frames; after a verdict, dropped again.
; Left, right: the drop point, a tenth a push, faster held. Up, down: the
; step size. RESET: 8.8 and 1, as at the start. Only when the room is idle.
        SUBROUTINE
BsInput lda btnNew
        lsr
        bcc .nr
        jmp BsFresh
.nr     lda btn                 ; fire held: counted to 8
        bmi .fh
        lda #0
        sta BSHOLD
        beq .c2
.fh     lda BSHOLD
        cmp #8
        bcs .c2
        inc BSHOLD
.c2     lda joy                 ; left or right held: counted to 20
        and #$C0
        bne .sh
        sta BSREP
        beq .c3
.sh     lda BSREP
        cmp #20
        bcs .c3
        inc BSREP
.c3     lda BSJOB
        cmp #GD_IDLE
        beq .idle
        rts
.idle   lda btnNew
        bpl .nf
        lda #0
        sta BSHOLD
        lda BSVERD
        beq .step
        jmp BsPlace
.step   lda #GD_STEP
        sta BSJOB
        rts
.nf     lda BSHOLD              ; held for 8 frames: a step, and count again
        cmp #8
        bcc .nh
        lda #0
        sta BSHOLD
        lda BSVERD
        beq .step
        rts
.nh     lda joyNew
        and #$C0
        bne .move
        lda BSREP               ; held 20 frames: a move every 4
        cmp #20
        bcc .ud
        lda #16
        sta BSREP
        lda joy
        and #$C0
.move   bmi .right
        lda BSDROP
        beq .place
        dec BSDROP
        jmp BsPlace
.right  lda BSDROP
        cmp #100
        beq .place
        inc BSDROP
.place  jmp BsPlace
.ud     lda joyNew
        and #$30
        beq .x
        and #$10
        bne .up
        lda BSRATE
        beq .x
        dec BSRATE
        jmp .kn
.up     lda BSRATE
        cmp #7
        beq .x
        inc BSRATE
.kn     lda #$C0                ; the knob line
        ora BSDIRTY
        sta BSDIRTY
        lda #$FF
        sta BSBUILT
.x      rts

; ---------------------------------------------------------------- the text
;   AT  8.80   ERROR  7.17          row 0
;   STEP   0   SLOPE  1.52          row 56
;   FIRE: STEP. HOLD: RUN           row 64, or the verdict
;   STEP SIZE 1.00 DROP  8.8        row 72
; BsText: the lowest half line still to draw, its line built whole first.
        SUBROUTINE
BsText  ldx #0
        lda BSDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    txa                     ; its line built yet?
        lsr
        cmp BSBUILT
        beq .draw
        sta BSTMP+2
        ora #$80
        cmp BSBUILT
        beq .fill
        sta BSBUILT             ; its words copied: half built
        ldx BSTMP+2
        jmp BsBuild
.fill   lda BSTMP+2             ; and its numbers written
        sta BSBUILT
        jmp BsFill
.draw   lda BsBit,x
        eor #$FF
        and BSDIRTY
        sta BSDIRTY
        txa
        and #1
        beq .h0
        lda #12
.h0     sta tcol
        txa
        lsr
        tax
        lda BsTRow,x
        sta trow
BsDraw  lda tcol                ; half of BSLINE, at tcol, trow
        clc
        adc #BSLINE
        sta tptr
        lda #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr

; BsCopy: text line A, of slope_text.inc in slice SL_HOPT, into BSLINE.
        SUBROUTINE
BsCopy  asl
        asl
        asl                     ; 8 n
        sta BSTMP
        asl
        clc
        adc BSTMP               ; 24 n
        ldx #>BsFar
        bcc .n
        inx
.n      clc
        adc #<BsFar
        sta mw
        bcc .m
        inx
.m      stx mw+1
        ldy #23
.c      ldx #SL_HOPT
        jsr FarRd
        sta BSLINE,y
        dey
        bpl .c
        rts

; BsBuild: line X (BSTMP+2 too) into BSLINE.
        SUBROUTINE
BsBuild cpx #2
        bne .t
        txa
        clc
        adc BSVERD
        tax
        bne .copy
.t      cpx #3
        bne .copy
        ldx #7
.copy   txa
        jmp BsCopy
BsFill  ldx BSTMP+2
        beq .l0
        dex
        beq .l1
        dex
        bne .l3
        rts
.l0     lda BSW                 ; AT: (W x 10 + 128) >> 8 hundredths
        sta mw
        lda BSW+1
        sta mw+1
        lda #10
        sta mb
        jsr MulQS
        clc
        lda r0
        adc #128
        lda r1
        adc #0
        sta BSTMP
        lda r2
        adc #0
        sta BSTMP+1
        ldy #3
        jsr BsFmt
        lda BSERR
        sta mw
        lda BSERR+1
        sta mw+1
        jsr BsHund
        ldy #17
        jmp BsFmt
.l1     jsr BsNum3              ; STEP
        lda BSG
        sta mw
        lda BSG+1
        sta mw+1
        jsr BsHund
        ldy #17
        jmp BsFmt
.l3     lda #<BsRates           ; STEP SIZE and DROP
        sta mw
        lda #>BsRates
        sta mw+1
        lda BSRATE
        asl
        asl
        tay
        lda #10
        sta BSTMP
.r      ldx #SL_HOPT
        jsr FarRd
        ldx BSTMP
        sta BSLINE,x
        iny
        inc BSTMP
        lda BSTMP
        cmp #14
        bne .r
        lda BSDROP
        ldx #"0"-1
.d      inx
        sec
        sbc #10
        bcs .d
        adc #10+"0"
        sta BSLINE+23
        lda #"."
        sta BSLINE+22
        cpx #"0"+10
        bne .one
        lda #"1"
        sta BSLINE+20
        ldx #"0"
.one    stx BSLINE+21
        rts

; BsHund: (mw x 100 + 512) >> 10, an error or slope x 1024 in hundredths,
; into BSTMP.
        SUBROUTINE
BsHund  lda #100
        sta mb
        jsr MulQS
        lda r1
        clc
        adc #2
        sta BSTMP
        lda r2
        adc #0
        cmp #$80
        ror
        ror BSTMP
        cmp #$80
        ror
        ror BSTMP
        sta BSTMP+1
        rts

; BsFmt: BSTMP, hundredths, as five characters at BSLINE + Y: " 8.80",
; "-0.40", "10.40".
        SUBROUTINE
BsFmt   lda #" "
        sta BSLINE,y
        lda BSTMP+1
        bpl .pos
        lda #"-"
        sta BSLINE,y
        sec
        lda #0
        sbc BSTMP
        sta BSTMP
        lda #0
        sbc BSTMP+1
        sta BSTMP+1
.pos    ldx #0                  ; the whole part: hundreds taken off
.h      lda BSTMP
        sec
        sbc #100
        pha
        lda BSTMP+1
        sbc #0
        bcc .hd
        sta BSTMP+1
        pla
        sta BSTMP
        inx
        bne .h
.hd     pla
        cpx #10
        bcc .one
        lda #"1"
        sta BSLINE,y
        ldx #0
.one    txa
        ora #"0"
        sta BSLINE+1,y
        lda #"."
        sta BSLINE+2,y
        lda BSTMP
        ldx #"0"-1
.t      inx
        sec
        sbc #10
        bcs .t
        adc #10+"0"
        sta BSLINE+4,y
        txa
        sta BSLINE+3,y
        rts

; BsNum3: the steps, 0-200, as three characters at BSLINE + 5.
        SUBROUTINE
BsNum3  lda BSSTEPS
        ldx #"0"-1
.h      inx
        sec
        sbc #100
        bcs .h
        adc #100
        cpx #"0"
        bne .hh
        ldx #" "
.hh     stx BSLINE+5
        ldx #"0"-1
.t      inx
        sec
        sbc #10
        bcs .t
        adc #10+"0"
        sta BSLINE+7
        cpx #"0"
        bne .tt
        lda BSLINE+5
        cmp #" "
        bne .tt
        ldx #" "
.tt     stx BSLINE+6
        rts

BsBit   .byte 1, 2, 4, 8, 16, 32, 64, 128
BsTRow  .byte 0, 56, ST_ROW, KN_ROW
        include "slope_tables.inc"
        SUBROUTINE
