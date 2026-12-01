; Darts for pi: darts at random in a square, and pi from where they land.
; docs/rooms/darts-for-pi.md is the specification; sims/darts_model.py the model.
;
; A dart is two rolls, u and v, 0 to 127. Inside the quarter circle if
; u * u + v * v < DT_T; then the dot (u / 2, 63 - v / 2) is lit. Four times
; the share inside is the estimate, worked out to four places by long
; division whenever its line is drawn. The counts are kept twice, in binary
; for the division and in decimal for the screen.

DTJ_CLEAR = 0                   ; the picture cleared, a column a unit
DTJ_PANEL = 1                   ; the square's edge, a quarter a unit, then the panel, a line a unit
DTJ_DART  = 2                   ; a dart a unit
DTJ_IDLE  = 3
Dt_TEXT   = 47                  ; a step of text: 44.2 at most, the division's line, measured 2026-12-01

DtNeed  .byte 16, 31, 13, 0     ; each job's longest, measured 2026-12-01, plus 2
DtJobLo .byte <(DtClear-1), <(DtPanel1-1), <(DtDart-1)
DtJobHi .byte >(DtClear-1), >(DtPanel1-1), >(DtDart-1)

        include "darts_base.inc"

        SUBROUTINE
DtInit  lda #0
        sta DTROOM
        sta DTHALF
        sta DTDIRTY
        sta DTDIRTY+1
        lda #<DT_SEED
        sta DTRNG
        lda #>DT_SEED
        sta DTRNG+1
        lda #DTJ_IDLE
        sta DTJOB
        rts

; DtStart: fire on the help page, and RESET: no darts, the picture
; cleared, and throwing. The shift register runs on.
        SUBROUTINE
DtStart ldx #DTINB+2-DTSTOP
        lda #0
.z      sta DTSTOP,x
        dex
        bpl .z
        sta DTK
        sta DTHALF
        lda #DTJ_CLEAR
        sta DTJOB
        lda #1
        sta DTRUN
DtLines lda #3                  ; both lines: rows 64 and 72
        ora DTDIRTY+1
        sta DTDIRTY+1
        rts

DtCleared lda #DTJ_PANEL
        sta DTJOB
        rts

; ------------------------------------------------------------ the controls
; Fire: pause, or go on to the next stop. RESET: start again.
        SUBROUTINE
DtInput lda btnNew
        lsr
        bcc .nr
        jmp DtStart
.nr     lda btnNew
        bpl .tick
        lda DTSTOP
        cmp #4
        bcs .tick
        lda DTRUN
        eor #1
        sta DTRUN
        lda DTJOB
        cmp #DTJ_DART
        bcc DtLines             ; clearing: the panel starts the darts
        ldx #DTJ_IDLE
        lda DTRUN
        beq .j
        ldx #DTJ_DART
.j      stx DTJOB
        jmp DtLines
.tick   lda DTJOB               ; while throwing, the lines every 16 frames
        cmp #DTJ_DART
        bne .out
        lda frame
        and #15
        beq DtLines
.out    rts

; ------------------------------------------------------------ the jobs
; DtPanel1: units 0-3 a quarter of the square's edge, column 63; units 4-7
; a line of the panel, at rows 8 to 32. Then the darts, if running.
        SUBROUTINE
DtPanel1 lda DTK
        cmp #4
        bcs .text
        asl
        asl
        asl
        asl
        sta DTT
        adc #16
        sta DTT+1
.e      ldx #63
        ldy DTT
        jsr Plot
        inc DTT
        lda DTT
        cmp DTT+1
        bne .e
        inc DTK
        rts
.text   sbc #4                  ; carry set
        asl
        asl
        asl
        sta DTT
        adc #8
        sta trow
        lda #16
        sta tcol
        lda DTT
        clc
        adc #<DtPanel
        sta tptr
        lda #>DtPanel
        adc #0
        sta tptr+1
        lda #8
        sta tlen
        jsr DrawStr
        inc DTK
        lda DTK
        cmp #8
        bne .out
        lda #0
        sta DTK
        ldx #DTJ_IDLE
        lda DTRUN
        beq .j
        ldx #DTJ_DART
.j      stx DTJOB
.out    rts

; DtDart: a dart. Counted, lit if inside, and at a stop the darts pause.
        SUBROUTINE
DtDart  jsr DtRoll
        and #127
        sta DTU
        jsr DtRoll
        and #127
        sta DTV
        inc DTN
        bne .n1
        inc DTN+1
.n1     ldx #DTNB
        jsr DtInc
        ldx DTU                 ; u * u + v * v, under 32768
        ldy DTV
        lda DtSqLo,x
        clc
        adc DtSqLo,y
        sta DTT
        lda DtSqHi,x
        adc DtSqHi,y
        sta DTT+1
        lda DTT
        cmp #<DT_T
        lda DTT+1
        sbc #>DT_T
        bcs .stop
        inc DTIN                ; inside
        bne .i1
        inc DTIN+1
.i1     ldx #DTINB
        jsr DtInc
        lda DTV
        lsr
        eor #63                 ; 63 - v / 2
        tay
        lda DTU
        lsr
        tax
        jsr Plot
.stop   ldx DTSTOP
        lda DTN
        cmp DtStopLo,x
        bne .out
        lda DTN+1
        cmp DtStopHi,x
        bne .out
        inc DTSTOP
        lda #0
        sta DTRUN
        lda #DTJ_IDLE
        sta DTJOB
        jmp DtLines
.out    rts

; DtInc: the decimal number at zero page X, 3 bytes, plus 1.
        SUBROUTINE
DtInc   sed
        sec
        lda 0,x
        adc #0
        sta 0,x
        lda 1,x
        adc #0
        sta 1,x
        lda 2,x
        adc #0
        sta 2,x
        cld
        rts

; ------------------------------------------------------------ text
; DtBuild: line DTLN, 8 or 9, into DTLINE.
        SUBROUTINE
DtBuild lda DTN
        ora DTN+1
        bne .some
        ldx #23                 ; no darts yet: blank
        lda #'
.b      sta DTLINE,x
        dex
        bpl .b
        rts
.some   lda DTLN
        cmp #9
        beq DtPi
        ldx #23                 ; "  769 IN  1000 DARTS"
.c      lda DtL64,x
        sta DTLINE,x
        dex
        bpl .c
        ldx #DTINB
        ldy #0
        jsr DtNumS
        ldx #DTNB
        ldy #9
        jmp DtNumS

; DtPi: "PI 3.1442 OFF BY 0.0026". The estimate, 4 inside / darts, by long
; division a digit at a time; off by, |estimate - 3.1416|, in decimal.
        SUBROUTINE
DtPi    ldx #23
.c      lda DtL72,x
        sta DTLINE,x
        dex
        bpl .c
        lda DTIN                ; the remainder: 4 inside
        asl
        sta DTR
        lda DTIN+1
        rol
        sta DTR+1
        asl DTR
        rol DTR+1
        lda #0
        sta DTR+2
        jsr DtDigit
        sta DTE+2
        jsr DtTen
        jsr DtDigit
        asl
        asl
        asl
        asl
        sta DTE+1
        jsr DtTen
        jsr DtDigit
        ora DTE+1
        sta DTE+1
        jsr DtTen
        jsr DtDigit
        asl
        asl
        asl
        asl
        sta DTE
        jsr DtTen
        jsr DtDigit
        ora DTE
        sta DTE
        ldx #DTE
        ldy #3
        jsr DtPt
        sed                     ; the estimate less 3.1416,
        sec
        lda DTE
        sbc #$16
        sta DTR
        lda DTE+1
        sbc #$14
        sta DTR+1
        lda DTE+2
        sbc #$03
        sta DTR+2
        bcs .pos
        sec                     ; or 3.1416 less the estimate
        lda #$16
        sbc DTE
        sta DTR
        lda #$14
        sbc DTE+1
        sta DTR+1
        lda #$03
        sbc DTE+2
        sta DTR+2
.pos    cld
        ldx #DTR
        ldy #17
        jmp DtPt

; DtDigit: A = how many times the darts go into the remainder, which keeps
; what is left.
        SUBROUTINE
DtDigit ldx #0
.l      lda DTR
        sec
        sbc DTN
        sta DTT
        lda DTR+1
        sbc DTN+1
        tay
        lda DTR+2
        sbc #0
        bcc .done
        sta DTR+2
        sty DTR+1
        lda DTT
        sta DTR
        inx
        bne .l
.done   txa
        rts

; DtTen: the remainder times 10: 2 r + 8 r.
        SUBROUTINE
DtTen   asl DTR
        rol DTR+1
        rol DTR+2
        lda DTR
        sta DTT
        lda DTR+1
        sta DTT+1
        lda DTR+2
        pha
        asl DTR
        rol DTR+1
        rol DTR+2
        asl DTR
        rol DTR+1
        rol DTR+2
        lda DTR
        clc
        adc DTT
        sta DTR
        lda DTR+1
        adc DTT+1
        sta DTR+1
        pla
        adc DTR+2
        sta DTR+2
        rts

; DtPt: the five digits at zero page X as D.DDDD at DTLINE + Y.
        SUBROUTINE
DtPt    lda #'0
        sta DTD
        sty DTT+1
        iny
        jsr DtNum
        ldy DTT+1
        lda DTLINE+1,y
        sta DTLINE,y
        lda #'.
        sta DTLINE+1,y
        rts

; DtNumS: the five digits at zero page X, 3 bytes low first, into DTLINE +
; Y, spaces for the leading zeros. DtNum: with DTD for them. Keeps X.
        SUBROUTINE
DtNumS  lda #'
        sta DTD
DtNum   lda 2,x
        jsr DtNib
        lda 1,x
        jsr DtHi
        lda 1,x
        jsr DtNib
        lda 0,x
        jsr DtHi
        lda #'0                 ; the last digit is never a space
        sta DTD
        lda 0,x
        jmp DtNib
DtHi    lsr
        lsr
        lsr
        lsr
DtNib   and #15
        beq .z
        ora #'0
        pha
        lda #'0                 ; zeros after a digit are zeros
        sta DTD
        pla
        bne .put
.z      lda DTD
.put    sta DTLINE,y
        iny
        rts

DtL64   .byte "      IN       DARTS    "
DtL72   .byte "PI  .     OFF BY  .     "

        SUBROUTINE              ; (the next slice's locals start fresh)
        include "darts_tables.inc"
