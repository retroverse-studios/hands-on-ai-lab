; Tiny GPT: proj, after attention, and head, a score for each of the 38
; tokens, kept in RAM for the dice; with their weights. GpFar calls GhGo, at
; $F200. Carry set on the way out: it stopped for time.

GH_ROW_T  = 37
GH_PREP_T = 36

        SUBROUTINE
GhGo    lda GST
        cmp #GS_HEAD
        beq .head
        cmp #GS_PROJ
        beq .proj
        cmp #GS_PREP
        beq .prep
        cmp #GS_FIN
        beq .fin
        clc
        rts
.fin    TIME_LEFT GF_FIN_T
        bcc .time
        jsr GhFin
        jmp GhGo
.proj   TIME_LEFT GH_ROW_T
        bcc .time
        jsr GhProj
        jmp GhGo
.prep   TIME_LEFT GH_PREP_T
        bcc .time
        jsr GhPrep
        jmp GhGo
.head   TIME_LEFT GH_ROW_T
        bcc .time
        jsr GhRow
        jmp GhGo
.time   sec
        rts

        SUBROUTINE
GhRow   lda GJ                  ; the row: GW_HEAD + 16 * GJ
        lsr
        lsr
        lsr
        lsr
        sta GWP+1
        lda GJ
        asl
        asl
        asl
        asl
        clc
        adc #<GW_HEAD
        sta GWP
        lda GWP+1
        adc #>GW_HEAD
        sta GWP+1
        GROW16
        GASR 2                  ; 1024ths to 256ths
        lda GJ
        clc
        adc #GR_LOGIT
        tay
        ldx #0
        lda GACC
        jsr RamWr
        ldx #1
        lda GACC+1
        jsr RamWr
        inc GJ
        lda GJ
        cmp #38
        bne .x
        lda #0
        sta GJ
        lda #GS_TOP
        sta GST
.x      rts

; proj's row GJ, added into h. Its inputs are attention's outputs, in GXV.
        SUBROUTINE
GhProj  lda GJ                  ; the row: GW_PROJ + 16 * GJ
        asl
        asl
        asl
        asl
        clc
        adc #<GW_PROJ
        sta GWP
        lda #>GW_PROJ
        adc #0
        sta GWP+1
        GROW16
        GASR 3                  ; proj's weights are in 128ths
        ldx GJ
        clc
        lda GHL,x
        adc GACC
        sta GHL,x
        lda GHH,x
        adc GACC+1
        sta GHH,x
        inc GJ
        lda GJ
        cmp #16
        bne .x
        lda #GS_PREP
        sta GST
.x      rts

; h cut to bytes, fc's inputs; and h times four, for out to add into.
        SUBROUTINE
GhPrep  GTOXV
        ldx #15
.f      asl GHL,x
        rol GHH,x
        asl GHL,x
        rol GHH,x
        dex
        bpl .f
        lda #0
        sta GJ
        lda #GS_FC
        sta GST
        rts

; h = 4h plus out's sums, over four. Then cut to bytes for head.
        SUBROUTINE
GhFin   ldx #15
.h      lda GHH,x
        cmp #$80
        ror
        ror GHL,x
        cmp #$80
        ror
        ror GHL,x
        sta GHH,x
        dex
        bpl .h
        GTOXV
        lda #0
        sta GJ
        lda #GS_HEAD
        sta GST
        rts
