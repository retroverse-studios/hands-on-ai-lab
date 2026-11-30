; Tiny GPT: qkv, with its weights. GpFar calls GqGo, at $F200,
; which works this slice's stages while there is time. Carry set on the way
; out: it stopped for time. Clear: the stage is another slice's now.

; Timer ticks a unit needs: its longest time measured with `make run`, plus 2.
GQ_ROW_T  = 37
GQ_QC_T   = 20

        SUBROUTINE
GqGo    lda GST
        cmp #GS_QKV
        beq .qkv
        cmp #GS_QC
        beq .qc
        clc
        rts
.qkv    TIME_LEFT GQ_ROW_T
        bcc .time
        jsr GqQkv
        jmp GqGo
.qc     TIME_LEFT GQ_QC_T
        bcc .time
        jsr GqQc
        jmp GqGo
.time   sec
        rts

; qkv's row GJ: 0-15 the query, kept in RAM until attention; 16-31 the key
; and 32-47 the value for this place, kept for every place after it.
        SUBROUTINE
GqQkv   lda GJ
        asl
        asl
        asl
        asl
        sta GWP
        lda GJ
        lsr
        lsr
        lsr
        lsr
        clc
        adc #>GW_QKV
        sta GWP+1
        GROW16
        GASR 6                  ; 1024ths to 16ths
        GSMB GACC, GACC+1
        pha
        lda GJ
        cmp #16
        bcs .kv
        adc #GR_Q               ; (C is clear) the query: page 0
        tay
        ldx #0
        beq .put
.kv     sbc #16                 ; (C is set) 0-15 the key's numbers, 16-31 the value's
        pha
        and #7
        sta GDD
        lda GT                  ; eight to a place
        asl
        asl
        asl
        ora GDD
        tay
        pla
        lsr
        lsr
        lsr
        tax                     ; the page: 0, 1 the keys, 2, 3 the values
.put    pla
        jsr RamWr
        inc GJ
        lda GJ
        cmp #48
        bne .x
        lda #GS_QC
        sta GST
.x      rts

; The query out of RAM into GXV: qkv is done with its inputs.
        SUBROUTINE
GqQc    lda #15
        sta GI
.q      lda GI
        clc
        adc #GR_Q
        tay
        ldx #0
        jsr RamRd
        ldx GI
        sta GXV,x
        dec GI
        bpl .q
        lda #0
        sta GI
        sta GJ
        sta GHD
        lda GT                  ; the start, before FIRST's letter: nothing to choose
        bne .att
        lda GFL
        beq .att
        lda #GS_GIVEN
        sta GST
        rts
.att    lda #GS_SC
        sta GST
        rts

