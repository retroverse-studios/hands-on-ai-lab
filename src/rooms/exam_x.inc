; Rigged exam's data slice: its test points, where each point is drawn,
; the cells its points cover, its text, and the routines that draw: called
; from the room through Far, X saying which (XF_ in exam.inc).

ExDGo   lda ExDHi,x
        pha
        lda ExDLo,x
        pha
        rts
ExDLo   .byte <(ExHelp-1), <(ExText-1), <(ExBlink-1), <(ExGlyphP-1), <(ExCell-1), <(ExFieldX-1)
ExDHi   .byte >(ExHelp-1), >(ExText-1), >(ExBlink-1), >(ExGlyphP-1), >(ExCell-1), >(ExFieldX-1)

; ExHelp: a step of the help page: a line copied, or half of it drawn.
        SUBROUTINE
ExHelp  lda EDIRTY
        and #1
        bne .hd
        lda EBUILT
        bne .hd
        inc EBUILT              ; a left half: its line copied first
        lda EDIRTY
        lsr
        jmp ExCopy
.hd     lda #0
        sta EBUILT
        lda EDIRTY
        and #$FE
        asl
        asl                     ; line n at row 8 n
        sta trow
        lda EDIRTY
        and #1
        beq .hc
        lda #12
.hc     sta tcol
        inc EDIRTY
        jmp ExDraw

ExGlyphP ldx ETMP+3
        jmp ExGlyph

; Copies of the room's small helpers, for this slice.
ExCByte2 lda EFC+1
        asl
        asl
        asl
        asl
        asl
        sta t0
        lda EFC
        lsr
        lsr
        lsr
        ora t0
        tay
        rts
ExCY2   lda EFC+1
        asl
        asl
        asl
        sta t0
        lda EFC
        lsr
        lsr
        lsr
        lsr
        lsr
        ora t0
        rts
ExBase2 asl
        asl
        asl
        asl
        asl
        clc
        rts
ExKindOf2
        lda ExAK,x
        rts
ExSetN2 .byte 66, 60
ExKs2   .byte 31, 21, 15, 9, 5, 3, 1

; ExField: the map's next cell: from RAM if worked out already, else a
; search for it.
        SUBROUTINE
ExFieldX lda EFC+1               ; all 576?
        cmp #>576
        bne .more
        lda EFC
        cmp #<576
        bne .more
        lda #EF_IDLE
        sta EFG
        lda #24
        sta EBTIM
        rts
.more   ldx ESTOP               ; worked out already?
        jsr ExRdF
        lda EFC
        cmp ETMP+2
        lda EFC+1
        sbc ETMP+3
        bcs .new
        lda #4                  ; up to 4 cells from RAM: 22 ticks
        sta EFK
.c      jsr ExFBit
        jsr ExCell
        jsr ExFInc
        lda EFC
        cmp ETMP+2
        lda EFC+1
        sbc ETMP+3
        bcs .out
        dec EFK
        bne .c
.out    rts
.new    lda EQS
        cmp #3
        beq .rec
        cmp #0
        bne .step
        lda EFC                 ; a search for the cell's middle
        and #31
        tax
        lda ExQX,x
        sta EQX
        jsr ExCY2
        tax
        lda ExQY,x
        sta EQY
        ldx ESTOP               ; and the search started, as ExQStep starts one
        lda ExKs2,x
        sta EK
        clc
        adc #1
        lsr
        sta EH
        lda #1
        sta ELEV
        sta EQS
        lda #0
        sta EP
        sta EACC
        sta EBK
        sta EI
        sta EHV
        ldx #31
.cl     sta EXCA,x
        dex
        bpl .cl
.step   rts
.rec    lda #0
        sta EQS
        lda ERES
        beq .zero
        jsr ExFAddr             ; its bit set in RAM
        jsr RamRd
        sta ETMP
        lda EFC
        and #7
        tax
        lda BitMask,x
        ora ETMP
        pha
        jsr ExFAddr
        pla
        jsr RamWr
.zero   ldx ESTOP               ; one more cell worked out
        jsr ExRdF
        inc ETMP+2
        bne .s
        inc ETMP+3
.s      ldx ESTOP
        jsr ExWrF
        lda ERES
        jsr ExCell
        jmp ExFInc

; ExFAddr: X = the page and Y the byte of cell EFC's bit, at the k shown.
ExFAddr jsr ExCByte2
        tya
        ldx ESTOP
        clc
        adc ExFOff,x
        tay
        lda ExFPage,x
        tax
        rts

; ExFBit: A = cell EFC's bit, from RAM: 0 or not 0.
ExFBit  jsr ExFAddr
        jsr RamRd
        sta ETMP
        lda EFC
        and #7
        tax
        lda BitMask,x
        and ETMP
        rts

ExFInc  inc EFC
        bne .i
        inc EFC+1
.i      rts

; ExRdF, ExWrF: ETMP+2, ETMP+3 = the cells worked out at stop X, and back.
ExRdF   txa
        jsr ExBase2
        adc #XS_FHI
        tay
        ldx #EX_RAMP
        jsr RamRd
        sta ETMP+3
        dey
        ldx #EX_RAMP
        jsr RamRd
        sta ETMP+2
        rts
ExWrF   txa
        jsr ExBase2
        adc #XS_FLO
        tay
        lda ETMP+2
        ldx #EX_RAMP
        jsr RamWr
        iny
        lda ETMP+3
        ldx #EX_RAMP
        jmp RamWr

; ExCell: the cell EFC's dot, if A is not 0 and no point stands there.
        SUBROUTINE
ExCell  cmp #0
        beq .out
        jsr ExCByte2             ; its mask byte
        lda ExMask0,y
        ldx EVIEW
        beq .m
        lda ExMask1,y
.m      sta ETMP
        lda EFC
        and #7
        tax
        lda BitMask,x
        and ETMP
        bne .out
        lda EFC                 ; (3 cx + 1, 3 cy + 1)
        and #31
        sta ETMP
        asl
        adc ETMP
        adc #1
        sta ETMP
        jsr ExCY2
        sta ETMP+1
        asl
        adc ETMP+1
        adc #1
        tay
        ldx ETMP
        jmp Plot
.out    rts

; ------------------------------------------------------------ the blink
; ExBlink: point EBSW of the set shown, put out or drawn, if it is one
; the machine gets wrong.
        SUBROUTINE
ExBlink lda EBSW
        ldx EVIEW
        beq .t
        clc
        adc #EX_NTR
.t      sta ETMP
        jsr ExRight
        bne .next
        lda EBLINK
        sta EGM
        ldx ETMP
        jsr ExGlyph
.next   inc EBSW
        lda EBSW
        ldx EVIEW
        cmp ExSetN2,x
        bne .out
        lda #$FF
        sta EBSW
.out    rts

; ExRight: point ETMP at the k shown: not 0 if it is right.
ExRight lda ESTOP
        jsr ExBase2
        sta ETMP+1
        lda ETMP
        lsr
        lsr
        lsr
        clc
        adc ETMP+1
        tay
        ldx #EX_RAMP
        jsr RamRd
        sta ETMP+1
        lda ETMP
        and #7
        tax
        lda BitMask,x
        and ETMP+1
        rts

; ExGlyph: point X's mark, drawn (EGM 0) or put out: a plus, or a box.
        SUBROUTINE
ExGlyph stx ETMP+3
        lda ExDX,x
        sta ETMP+1
        lda ExDY,x
        sta ETMP+2
        ldx ETMP+3
        jsr ExKindOf2
        tax
        lda ExGFrom,x
        sta ETMP
.d      ldx ETMP
        lda ExGDX,x
        cmp #$80
        beq .out
        clc
        adc ETMP+1
        pha
        lda ExGDY,x
        clc
        adc ETMP+2
        tay
        pla
        tax
        lda EGM
        bne .un
        jsr Plot
        jmp .n
.un     jsr Unplot
.n      inc ETMP
        bne .d
.out    rts
ExGFrom .byte 0, 6
ExGDX   .byte 0, $FF, 1, 0, 0, $80, $FF, 0, 1, $FF, 1, $FF, 0, 1, $80
ExGDY   .byte 0, 0, 0, $FF, 1, 0, $FF, $FF, $FF, 0, 0, 1, 1, 1, 0

; ------------------------------------------------------------ text
; ExText: a step of the lowest line still to draw: built, then each half.
        SUBROUTINE
ExText  ldx #0
        lda EDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda EBUILT
        bne .more
        stx ELN
        inc EBUILT
        jmp ExBuild
.more   cmp #4                  ; the scores' two percentages, a step each
        bcc .draw
        bne .test
        inc EBUILT
        ldx ESTOP
        jsr ExRdCnt
        lda ETMP+2
        ldx #0
        ldy #10
        jmp ExPct
.test   lda #1
        sta EBUILT
        ldx ESTOP
        jsr ExRdCnt
        lda ETMP+3
        ldx #1
        ldy #22
        jmp ExPct
.draw   ldx ELN
        lda ExTRow,x
        sta trow
        lda #0
        ldy EBUILT
        cpy #1
        beq .l
        lda #12
.l      sta tcol
        inc EBUILT
        cpy #2
        bne ExDraw
        lda #0                  ; its right half: the line is done
        sta EBUILT
        lda ExBit,x
        eor #$FF
        and EDIRTY
        sta EDIRTY
ExDraw  lda tcol                ; half of EXLINE, at tcol, trow
        clc
        adc #EXLINE
        sta tptr
        lda #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr
ExTRow  .byte 56, 64, 72
ExBit   .byte 1, 2, 4

; ExCopy: line A of ExFar, in Memory that repairs' text slice, into EXLINE.
        SUBROUTINE
ExCopy  ldx #0                  ; the line takes the search's counts' bytes
        stx EHV
        sta ETMP
        asl
        asl
        asl                     ; 8 n
        sta ETMP+1
        lda #0
        sta mw+1
        lda ETMP+1
        asl
        rol mw+1
        clc
        adc ETMP+1
        bcc .a
        inc mw+1                ; 24 n
.a      clc
        adc #<ExFar
        sta mw
        lda mw+1
        adc #>ExFar
        sta mw+1
        ldy #23
.c      ldx #SL_HOPT
        jsr FarRd
        sta EXLINE,y
        dey
        bpl .c
        rts

; ExBuild: line ELN into EXLINE: the scores, the verdict or the knob line.
        SUBROUTINE
ExBuild lda ELN
        beq .scores
        cmp #1
        beq .verd
        lda #XL_KNOB            ; K  9  TRAIN  9 WRONG
        clc
        adc EVIEW
        jsr ExCopy
        ldx ESTOP
        lda ExKs2,x
        ldy #3
        ldx #2
        jsr ExNum
        ldx ESTOP
        jsr ExRdCnt
        bcc .out                ; not yet scored
        lda ETMP+2
        ldx EVIEW
        beq .kt
        lda ETMP+3
.kt     sta ETMP+2
        lda ExSetN2,x
        sec
        sbc ETMP+2
        ldy #13
        ldx #2
        jmp ExNum
.verd   lda EALL
        bne .v
        lda #XL_CHECK
        jmp ExCopy
.v      ldx #0                  ; the k with the best test score: the first
        stx ETMP+3
        lda #0
        sta EDIV+2
.s      stx ETMP+1
        lda ETMP+1
        jsr ExBase2
        adc #XS_TE
        tay
        ldx #EX_RAMP
        jsr RamRd
        ldx ETMP+1
        cmp EDIV+2
        bcc .nb
        beq .nb
        sta EDIV+2
        stx ETMP+3
.nb     inx
        cpx #7
        bne .s
        lda ESTOP
        cmp ETMP+3
        lda #XL_VERD
        bcc .vv                 ; left of the best: underfit
        adc #0                  ; at it: the sweet spot (the carry is 1)
        ldx ESTOP
        cpx ETMP+3
        beq .vv
        adc #0                  ; right of it: overfit (the carry is 1 again)
.vv     jmp ExCopy
.out    rts
.scores lda EALL
        bne .sc
        lda #XL_PROG            ; still scoring: SCORING  40 OF 126
        jsr ExCopy
        lda ESP
        ldy #10
        ldx #3
        jmp ExNum
.sc     lda #4                  ; TRAIN  86.4% TEST  91.7%: the numbers next
        sta EBUILT
        lda #XL_SCORE
        jmp ExCopy

; ExRdCnt: ETMP+2 = the training points right at stop X, ETMP+3 the test
; points, and the carry set, if stop X is scored.
        SUBROUTINE
ExRdCnt stx ETMP+1
        lda EALL
        cmp #1
        bcc .out
        lda ETMP+1
        jsr ExBase2
        adc #XS_TR
        tay
        ldx #EX_RAMP
        jsr RamRd
        sta ETMP+2
        iny
        ldx #EX_RAMP
        jsr RamRd
        sta ETMP+3
        sec
.out    rts

; ExPct: A right of set X (66 or 60) as a percentage to a tenth, the last
; character at EXLINE+Y: (A x 1000 + n / 2) / n.
        SUBROUTINE
ExPct   sty ETMP+1
        stx ETMP
        sta mw
        lda #0
        sta mw+1
        lda #250
        sta mb
        jsr MulQS               ; 250 A
        lda r0
        sta EDIV
        lda r1
        sta EDIV+1
        lda #0
        sta EDIV+2
        asl EDIV                ; x 4
        rol EDIV+1
        rol EDIV+2
        asl EDIV
        rol EDIV+1
        rol EDIV+2
        ldx ETMP
        lda ExSetN2,x
        lsr
        clc
        adc EDIV
        sta EDIV
        bcc .h
        inc EDIV+1
        bne .h
        inc EDIV+2
.h      ldx ETMP
        lda ExSetN2,x
        jsr ExDiv               ; tenths
        lda #10
        jsr ExDiv               ; whole percent, and A the tenth
        ora #'0
        ldy ETMP+1
        sta EXLINE,y
        dey
        lda #'.
        sta EXLINE,y
        dey
        lda EDIV
        ldx #3
        jmp ExNum

; ExDiv: EDIV (24 bits) / A: the quotient in EDIV, the remainder in A.
        SUBROUTINE
ExDiv   sta ETMP+3
        lda #0
        ldx #24
.l      asl EDIV
        rol EDIV+1
        rol EDIV+2
        rol
        cmp ETMP+3
        bcc .n
        sbc ETMP+3
        inc EDIV
.n      dex
        bne .l
        rts

; ExNum: A (0-255) in X characters, the last at EXLINE+Y, spaces before.
        SUBROUTINE
ExNum   sta ETMP+2
        stx ETMP+1
.d      lda ETMP+2
        ldx #0
.t      cmp #10
        bcc .u
        sbc #10
        inx
        bne .t
.u      ora #'0
        sta EXLINE,y
        stx ETMP+2
        dey
        dec ETMP+1
        beq .out
        lda ETMP+2
        bne .d
.sp     lda #32
        sta EXLINE,y
        dey
        dec ETMP+1
        bne .sp
.out    rts


        include "exam_data.inc"
        SUBROUTINE
