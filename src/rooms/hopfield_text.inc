; Memory that repairs' text, in a slice of its own: the status line, the
; knob line, the underline under the nearest picture, and the help page.
; Far, in the fixed slice, calls HtGo at the slice's start with X = 0 for
; a piece of text, 1 for a half line of the help page.

        SUBROUTINE
HtGo    txa
        beq .t
        jmp HfHelpHalf
.t      jmp HfText

; ---------------------------------------------------------------- the text
;   NEAREST  3  CELLS OFF 12
;   < STORED      4 > FIRE
; HfText: the lowest piece still to draw. 0: NEAREST. 1: which, and its
; underline, which moves in two visits. 2: how far off, in words. 3, 4: the
; knob line's halves. 5: how many cells off.
        SUBROUTINE
HfText  ldx #0
        lda HFDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda HfTBit,x
        eor #$FF
        and HFDIRTY
        sta HFDIRTY
        lda #ST_ROW
        sta trow
        txa
        bne .n0
        sta tcol
        STR HfSNear, 8
        rts
.n0     dex
        bne .n1
        jsr HfNearest           ; X: the nearest
        lda HFJOB               ; the picture still being drawn: the number only
        cmp #FJ_RUN
        bne .num1
        cpx HFNEAR
        beq .same
        lda #$02                ; its underline moves: come back for the number
        ora HFDIRTY
        sta HFDIRTY
        lda HFNEAR
        bmi .none
        ldy #0                  ; first the old one away,
        jsr HfUnder
        lda #$FF
        sta HFNEAR
        rts
.none   stx HFNEAR              ; then the new one
        txa
        ldy #1
        jmp HfUnder
.same   ldx HFNEAR
.num1   txa
        clc
        adc #1
        jsr HfTwo
        lda #8
        sta tcol
        jmp HfTwoDraw
.n1     dex
        bne .n2
        jsr HfNearest           ; A: how many cells off
        sta HFTMP+5
        ldx #0                  ; CELLS OFF while settling
        lda HFQ
        cmp #64
        bcc .lab
        ldx #10                 ; settled: MENDED, or STUCK OFF
        lda HFTMP+5
        beq .lab
        ldx #20
.lab    txa
        clc
        adc #<HfSOff
        sta tptr
        lda #>HfSOff
        adc #0
        sta tptr+1
        lda #10
        sta tlen
        lda #12
        sta tcol
        jmp DrawStr
.n2     cpx #3                  ; (X counts down from the piece: 5 is 2 here)
        bne .knob
        lda #22                 ; how many cells off; none when mended
        sta tcol
        jsr HfNearest
        tay
        beq .blank
        jsr HfTwo
        jmp HfTwoDraw
.blank  lda HFQ
        cmp #64
        bcc .zero
        lda #" "
        sta HFTMP
        sta HFTMP+1
        jmp HfTwoDraw
.zero   tya
        jsr HfTwo
        jmp HfTwoDraw
.knob   lda #KN_ROW             ; the knob line, a half
        sta trow
        cpx #1
        beq .right
        lda #0                  ; "< " and the knob's name
        sta tcol
        lda HFKNOB
        asl
        asl
        sta HFTMP
        asl
        adc HFTMP
        adc #<HfKNames
        sta tptr
        lda #>HfKNames
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr
.right  lda #12                 ; its value, and " > FIRE"
        sta tcol
        ldx HFKNOB
        bne .other
        lda HFSTORE             ; STORED: a number
        clc
        adc #1
        jsr HfTwo
        lda #" "
        sta HFTMP+2
        sta HFTMP+3
        lda HFTMP               ; four characters: two spaces, then it
        sta HFTMP+4
        lda HFTMP+1
        sta HFTMP+5
        lda #HFTMP+2
        sta tptr
        lda #0
        sta tptr+1
        lda #4
        sta tlen
        jsr DrawStr
        jmp .fire
.other  lda HfKBase,x
        clc
        adc HFKV,x
        asl
        asl
        adc #<HfKVals
        sta tptr
        lda #>HfKVals
        adc #0
        sta tptr+1
        lda #4
        sta tlen
        jsr DrawStr
.fire   STR HfSFire, 8
        rts

; HfTwo: A (0-99) as two characters in HFTMP and HFTMP+1, a space for a
; leading nought. HfTwoDraw: draw them at tcol.
        SUBROUTINE
HfTwo   ldx #"0"-1
.t      inx
        sec
        sbc #10
        bcs .t
        adc #10+"0"
        sta HFTMP+1
        cpx #"0"
        bne .h
        ldx #" "
.h      stx HFTMP
        rts
HfTwoDraw
        lda #HFTMP
        sta tptr
        lda #0
        sta tptr+1
        lda #2
        sta tlen
        jmp DrawStr

; HfNearest: X = the taught picture with the most overlap, the first of a
; tie; A = how many cells off it is.
        SUBROUTINE
HfNearest
        ldx #0
        ldy #1
.p      cpy HFSTORE
        beq .c
        bcs .x
.c      lda HFM,y               ; signed: is it more?
        sec
        sbc HFM,x
        bvc .v
        eor #$80
.v      bmi .n
        beq .n
        tya
        tax
.n      iny
        bne .p
.x      lda #64                 ; (64 - overlap) / 2
        sec
        sbc HFM,x
        lsr
        rts

; HfUnder: picture A's underline drawn (Y = 1) or undrawn (Y = 0).
        SUBROUTINE
HfUnder sty HFTMP+3
        tax
        lda HtTY,x
        clc
        adc #8
        sta HFTMP+2
        lda HtTX,x
        sta HFTMP+4
        lda #7
.d      pha
        clc
        adc HFTMP+4
        tax
        ldy HFTMP+2
        lda HFTMP+3
        beq .un
        jsr Plot
        jmp .on
.un     jsr Unplot
.on     pla
        sec
        sbc #1
        bpl .d
        rts

HfTBit  .byte 1, 2, 4, 8, 16, 32
HfKBase .byte 0, 0, 4
HfSNear .byte "NEAREST "
HfSOff  .byte "CELLS OFF ", "MENDED    ", "STUCK OFF "
HfSFire .byte " > FIRE "
HfKNames .byte "< STORED    "
        .byte "< NOISE     "
        .byte "< SPEED     "
HfKVals .byte "  5%", " 10%", " 20%", " 30%", "SLOW", "FAST"
HfHelp  .byte "   MEMORY THAT REPAIRS  "
        .byte "IT IS TAUGHT PICTURES.  "
        .byte "SHOWN ONE DAMAGED, EACH "
        .byte "CELL TURNS AS THE OTHERS"
        .byte "SAY. DOT AND FIRE: HARM "
        .byte "A CELL. HOLD: THE KNOBS "
        .byte "FIRE TO START           "

; HfHelpHalf: half line HFDIRTY of the help page.
        SUBROUTINE
HfHelpHalf
        lda HFDIRTY
        lsr
        tax
        lda HfHRow,x
        sta trow
        lda #0
        bcc .hc
        lda #12
.hc     sta tcol
        lda HFDIRTY             ; 12 characters from HfHelp + 12 n
        asl
        asl
        sta HFTMP
        asl
        adc HFTMP
        adc #<HfHelp
        sta tptr
        lda #>HfHelp
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr

HfHRow  .byte 0, 16, 24, 32, 48, 56, 72
; The small pictures' places: three across, six down.
HtTX    .byte 65, 75, 85, 65, 75, 85, 65, 75, 85, 65, 75, 85, 65, 75, 85, 65
HtTY    .byte 1, 1, 1, 11, 11, 11, 21, 21, 21, 31, 31, 31, 41, 41, 41, 51

