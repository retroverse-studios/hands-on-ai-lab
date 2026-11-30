; Tiny GPT: fc and out, half of them. This file is in two slices, SL_GF0
; for j = 0 to 31 and SL_GF1 for 32 to 63, each with its own half of the
; weights; GF_HALF says which. Its labels are local, so that it can be,
; except two in the first copy, for `make run` to time.
; For each j: fc's row j gives one number; ReLU makes it 0 if it is below
; nought, and if it is not 0, out's column j times it is added into the 16
; numbers of 4h. GpFar comes in at $F200. Carry set on the way out: it
; stopped for time.

        SUBROUTINE
.go     lda GST
        cmp #GS_FC
        beq .fc
        cmp #GS_OUT
        beq .out
.not    clc
        rts
.time   sec
        rts
.fc     lda GJ                  ; the other half's j: back to the room, to switch
        and #32
        cmp #GF_HALF
        bne .not
        TIME_LEFT GF_T
        bcc .time
        jsr .fcu
        jmp .go
.out    TIME_LEFT GF_T
        bcc .time
        jsr .outu
        jmp .go

; fc's row j.
    IF GF_HALF = 0
GfFc
    ENDIF
.fcu    lda GJ                  ; fc's row and out's column: 32 bytes for each j
        and #31
        asl
        asl
        asl
        asl
        asl
        sta GWP
        lda GJ
        and #31
        lsr
        lsr
        lsr
        clc
        adc #>GW_FF
        sta GWP+1
        GROW16
        lda GACC+1              ; below nought: ReLU makes it 0
        bmi .zero
        ldy #6                  ; 1024ths to 16ths, held to 127
.s      lsr
        ror GACC
        dey
        bne .s
        tax
        bne .big
        lda GACC
        bpl .f
.big    lda #127
.f      sta GF
        beq .next
        lda #GS_OUT
        sta GST
        rts
.zero   lda #0
        sta GF
.next   inc GJ
        lda GJ
        cmp #64
        bne .more
        lda #GS_FIN             ; (proj and head's slice's)
        bne .st
.more   lda #GS_FC
.st     sta GST
        rts

; out's column j, times fc's output, into 4h.
    IF GF_HALF = 0
GfOut
    ENDIF
.outu   lda GWP                 ; out's column: after fc's row
        ora #16
        sta GWP
        lda GF
        sta GMA
        lda #0
        sta GSG
        ldy #0
.o      lda (GWP),y
        GMACH
        iny
        cpy #16
        beq .on
        jmp .o
.on     jmp .next
