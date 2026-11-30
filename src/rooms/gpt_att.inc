; Tiny GPT: attention. Four heads, each of four numbers. For each head: a
; score for every place so far, the query times that place's key; then each
; of the head's four outputs is the places' values weighted by e^-(how far
; their score is below the best), over the weights' total.
; GpFar calls GaGo, at $F200. Carry set on the way out: it stopped for time.

GA_SC_T  = 20
GA_VAL_T = 18
GD_PCT_T = 36                   ; the odds as percents: GS_ODDS at GJ 38

        SUBROUTINE
GaGo    lda GST
        cmp #GS_SC
        beq .sc
        cmp #GS_VAL
        beq .val
        cmp #GS_TOP
        bcc .not
        cmp #GS_ODDS+1
        bcs .not
        cmp #GS_ROLL            ; (the roll is the room's slice's)
        beq .not
        sec
        sbc #GS_TOP
        tax
        lda GdNeed,x
        cpx #GS_ODDS-GS_TOP
        bne .need
        ldy GJ
        cpy #38
        bne .need
        lda #GD_PCT_T
.need   sta GDD
        lda INTIM
        bmi .time
        cmp GDD
        bcc .time
        jsr .call
        jmp GaGo
.call   lda GdStHi,x            ; to the stage's routine, which returns to the jmp above
        pha
        lda GdStLo,x
        pha
        rts
.not    clc
        rts
.sc     TIME_LEFT GA_SC_T
        bcc .time
        jsr GaScore
        jmp GaGo
.val    TIME_LEFT GA_VAL_T
        bcc .time
        jsr GaVal
        jmp GaGo
.time   sec
        rts

; GaScore: head GHD's score for place GJ, kept in RAM; and the best so far.
        SUBROUTINE
GaScore lda #0
        sta GACC
        sta GACC+1
        lda #3
        sta GI
.d      lda GHD                 ; the number: 4 * head + i
        asl
        asl
        ora GI
        tax
        lda GXV,x
        asl
        beq .next
        lsr
        sta GMA
        lda GXV,x
        and #$80
        sta GSG
        txa                     ; that place's key for it
        and #7
        sta GMW
        lda GJ
        asl
        asl
        asl
        ora GMW
        tay
        txa
        lsr
        lsr
        lsr
        tax
        jsr RamRd
        GMAC2
.next   dec GI
        bmi .dd
        jmp .d
.dd     lda #0
        sta GI
        GASR 5                  ; 256ths, halved, to 16ths
        lda GJ
        clc
        adc #GR_SCORE
        tay
        ldx #2
        lda GACC
        jsr RamWr
        ldx #3
        lda GACC+1
        jsr RamWr
        lda GJ
        beq .best
        lda GTOP                ; the best so far less this: below nought, and this is the best
        cmp GACC
        lda GTOP+1
        sbc GACC+1
        bvc .v
        eor #$80
.v      bpl .keep
.best   lda GACC
        sta GTOP
        lda GACC+1
        sta GTOP+1
.keep   inc GJ
        lda GT
        cmp GJ
        bcs .x
        lda #0                  ; every place scored: on to the values
        sta GJ
        sta GSUM
        sta GSUM+1
        sta GACC
        sta GACC+1
        sta GACC+2
        lda #GS_VAL
        sta GST
.x      rts

; GaVal: head GHD's output GI, place GJ: that place's weight times its value.
; After the last place, the sum over the weights' total.
        SUBROUTINE
GaVal   lda GJ
        clc
        adc #GR_SCORE
        tay
        ldx #2
        jsr RamRd
        sta GDD
        ldx #3
        jsr RamRd
        sta GMW
        sec                     ; how far below the best: 0 or more
        lda GTOP
        sbc GDD
        tax
        lda GTOP+1
        sbc GMW
        beq .near
        lda #0                  ; 256 sixteenths or more: e^-16 is 0
        beq .e
.near   lda GaExp,x
.e      sta GMA
        ldx GI                  ; the head's first output: add the weight to the total,
        bne .v
        clc
        adc GSUM
        sta GSUM
        bcc .s
        inc GSUM+1
.s      lda GHD                 ; and keep it, for the bars, if this is the head on show
        cmp GHEAD
        bne .v
        lda GJ
        clc
        adc #GR_SEEN
        tay
        ldx #2
        lda GMA
        jsr RamWr
.v      lda GMA
        bne .vv
        jmp .next
.vv     lda GHD                 ; the value: page 2 or 3
        asl
        asl
        ora GI
        pha
        and #7
        sta GDD
        lda GJ
        asl
        asl
        asl
        ora GDD
        tay
        pla
        lsr
        lsr
        lsr
        ora #2
        tax
        jsr RamRd
        ldx #0                  ; a weight is never below nought
        stx GSG
        GMAC3
.next   inc GJ
        lda GT
        cmp GJ
        bcs .x
        jsr GaDiv               ; every place: the output
        pha
        lda GHD
        asl
        asl
        ora GI
        tax
        pla
        sta GXV,x
        lda #0
        sta GJ
        sta GACC
        sta GACC+1
        sta GACC+2
        inc GI
        lda GI
        cmp #4
        bne .x
        lda #0
        sta GI
        inc GHD
        lda GHD
        cmp #4
        beq .done
        lda #GS_SC              ; the next head
        sta GST
        rts
.done   lda #0
        sta GJ
        lda #GS_PROJ
        sta GST
.x      rts

; GaDiv: A = GACC (24-bit) over GSUM, the size rounded down, as sign and
; size. A weighted average of bytes, so a byte: eight steps of long division.
        SUBROUTINE
GaDiv   lda GACC+2
        sta GSG
        bpl .pos
        sec
        lda #0
        sbc GACC
        sta GACC
        lda #0
        sbc GACC+1
        sta GACC+1
        lda #0
        sbc GACC+2
        sta GACC+2
.pos    lda GSUM+1              ; the divisor, 128 times over
        lsr
        sta GD2
        lda GSUM
        ror
        sta GD1
        lda #0
        sta GQ
        ror
        sta GD0
        ldx #8
.b      sec
        lda GACC
        sbc GD0
        tay
        lda GACC+1
        sbc GD1
        sta GMW
        lda GACC+2
        sbc GD2
        bcc .no
        sta GACC+2
        lda GMW
        sta GACC+1
        sty GACC
.no     rol GQ
        lsr GD2
        ror GD1
        ror GD0
        dex
        bne .b
        lda GQ
        beq .x
        bit GSG
        bpl .x
        ora #$80
.x      rts

GdNeed  .byte 5, 8, 0, 4, 8      ; the dice's stages, but for the percents
GdStLo  .byte <(GdTop-1), <(GdShare-1), 0, <(GdWalk-1), <(GdOdds-1)
GdStHi  .byte >(GdTop-1), >(GdShare-1), 0, >(GdWalk-1), >(GdOdds-1)

        include "rooms/gpt_dice.inc"

GaExp
        include "gpt_exp.inc"
