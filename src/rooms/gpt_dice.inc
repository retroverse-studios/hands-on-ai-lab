; ---------------------------------------------------------------- the dice
; In attention's slice, which has the e^-x table, so that the room's has room.
; The best of head's 38 scores, a token a unit.
        SUBROUTINE
GdTop   jsr GdLogit
        ldx GJ
        beq .best
        lda GTOP                ; the best so far less this: below nought, and this is the best
        cmp GDD
        lda GTOP+1
        sbc GMW
        bvc .v
        eor #$80
.v      bpl .keep
.best   lda GDD
        sta GTOP
        lda GMW
        sta GTOP+1
.keep   inc GJ
        lda GJ
        cmp #38
        bne .x
        lda #0
        sta GJ
        sta GSUM
        sta GSUM+1
        ldx GTEMP
        lda GdTemps,x
        sta GTK
        lda #GS_SHARE
        sta GST
.x      rts

; GdLogit: head's score for token GJ to GDD (low) and GMW (high).
        SUBROUTINE
GdLogit lda GJ
        clc
        adc #GR_LOGIT
        tay
        ldx #0
        jsr RamRd
        sta GDD
        ldx #1
        jsr RamRd
        sta GMW
        rts

; Token GJ's share: e^-((best - its score) * GTK / 16), from the table.
        SUBROUTINE
GdShare jsr GdLogit
        sec
        lda GTOP
        sbc GDD
        sta mw
        lda GTOP+1
        sbc GMW
        sta mw+1
        lda GTK
        sta mb
        jsr MulQS               ; r1, r2: the product over 256
        ldx #255
        lda r2
        bne .far
        ldx r1
.far    lda GaExp,x
        pha
        lda GJ
        clc
        adc #GR_SHARE
        tay
        ldx #3
        pla
        pha
        jsr RamWr
        pla
        clc
        adc GSUM
        sta GSUM
        bcc .s
        inc GSUM+1
.s      inc GJ
        lda GJ
        cmp #38
        bne .x
        lda #GS_ROLL
        sta GST
.x      rts

; Down the shares, a token a unit, taking each off the target until the
; target is less than one.
        SUBROUTINE
GdWalk  lda GJ
        clc
        adc #GR_SHARE
        tay
        ldx #3
        jsr RamRd
        sta GDD
        lda GTOP+1
        bne .sub
        lda GTOP
        cmp GDD
        bcc .pick
.sub    sec
        lda GTOP
        sbc GDD
        sta GTOP
        bcs .s
        dec GTOP+1
.s      inc GJ
        rts
.pick   lda GJ
        sta GX
        lda #0
        sta GJ
        lda #GS_ODDS
        sta GST
        rts

; The three biggest shares, the lower token first on a tie, a token a unit:
; their tokens in GXV, GXV+1, GXV+2 and shares in GXV+3 to +5. Then each
; share as a percent of the total, rounded down.
        SUBROUTINE
GdOdds  lda GJ
        cmp #38
        beq .pct
        cmp #0
        bne .one
        lda #$FF                ; the three places empty
        sta GXV
        sta GXV+1
        sta GXV+2
.one    lda GJ
        clc
        adc #GR_SHARE
        tay
        ldx #3
        jsr RamRd
        sta GDD
        ldx #0
.slot   lda GXV,x
        cmp #$FF
        beq .ins
        lda GXV+3,x
        cmp GDD
        bcc .ins
        inx
        cpx #3
        bne .slot
        beq .nx
.ins    cpx #2                  ; the ones below it move down
        beq .put
        cpx #1
        beq .s1
        lda GXV+1
        sta GXV+2
        lda GXV+4
        sta GXV+5
.s1     lda GXV,x
        sta GXV+1,x
        lda GXV+3,x
        sta GXV+4,x
.put    lda GJ
        sta GXV,x
        lda GDD
        sta GXV+3,x
.nx     inc GJ
        rts
.pct    ldx #2
.p      stx GI
        lda GXV+3,x
        sta mw
        lda #0
        sta mw+1
        lda #100
        sta mb
        jsr MulQS               ; the share times 100
        lda #0
        sta GQ
        sta r2
        lda GSUM+1              ; over the total: the divisor 128 times over,
        lsr
        sta GD2
        lda GSUM
        ror
        sta GD1
        lda #0
        ror
        sta GD0
        ldx #8                  ; and eight steps of long division
.b      sec
        lda r0
        sbc GD0
        tay
        lda r1
        sbc GD1
        sta GMW
        lda r2
        sbc GD2
        bcc .no
        sta r2
        lda GMW
        sta r1
        sty r0
.no     rol GQ
        lsr GD2
        ror GD1
        ror GD0
        dex
        bne .b
        ldx GI
        lda GQ
        sta GXV+3,x
        dex
        bpl .p
        lda #0                  ; on to the room's slice, to draw them
        sta GHD
        sta GJ
        lda #GS_SHOW
        sta GST
        rts


GdTemps .byte 32, 23, 16, 11    ; TEMP's values, as 16 / temperature
