; Next word's arithmetic, in slice SL_NXD beside its words: each word's
; share at this HEAT, the chart's percents and bars, and the dice. Far, in
; the fixed slice, calls NxGo at the slice's start with X = 0 for a share,
; 1 for a row of the chart, 2 for a step of a roll.

        SUBROUTINE
NxGo    txa
        beq .val
        dex
        beq .pct
        jmp NxRoll
.val    jmp NxVal
.pct    jmp NxPctJ

; ---------------------------------------------------------------- the odds
; NxVal: word NXK's share at this HEAT, into page 2 and added up. Before the
; first, the table's size and the sums from nought.
        SUBROUTINE
NxVal   lda NXK
        bne .go
        ldx NXTAB
        lda NxTFirst,x
        sta NXFIRST
        lda NxTN,x
        sta NXN
        cmp #5
        bcc .r
        lda #4
.r      sta NXROWS
        lda #0
        ldx #5
.z      sta NXS,x               ; NXS and NXREST
        dex
        bpl .z
.go     lda NXFIRST
        clc
        adc NXK
        tax
        lda NxWLo,x
        sta NXM
        lda NxWHi,x
        sta NXM+1
        lda #0
        sta NXX
        sta NXX+1
        sta NXX+2
        sta NXX+3
        ldy NXHEAT
        bne .n0
        lda NXK                 ; HEAT 0: the first word, the largest, alone
        bne .put
        inc NXX
        bne .put
.n0     dey
        bne .n1
        jsr NxSquare            ; HEAT 0.5: w squared
        jmp .put
.n1     dey
        bne .n2
        lda NXM                 ; HEAT 1: w
        sta NXX
        lda NXM+1
        sta NXX+1
        jmp .put
.n2     jsr NxSqrt              ; HEAT 2: the square root of 65536 w
.put    lda NXK
        asl
        adc NXK
        tay
        lda NXX
        ldx #NP_VAL
        jsr RamWr
        iny
        lda NXX+1
        ldx #NP_VAL
        jsr RamWr
        iny
        lda NXX+2
        ldx #NP_VAL
        jsr RamWr
        clc
        lda NXS
        adc NXX
        sta NXS
        lda NXS+1
        adc NXX+1
        sta NXS+1
        lda NXS+2
        adc NXX+2
        sta NXS+2
        lda NXK
        cmp #3
        bcc .nr
        clc
        lda NXREST
        adc NXX
        sta NXREST
        lda NXREST+1
        adc NXX+1
        sta NXREST+1
        lda NXREST+2
        adc NXX+2
        sta NXREST+2
.nr     inc NXK
        lda NXK
        cmp NXN
        bne .x
        lda #0
        sta NXK
        lda #NJ_PCT
        sta NXJOB
.x      rts

; NxSquare: NXX = NXM squared, NXM under 1,024.
        SUBROUTINE
NxSquare
        lda NXM
        sta NXR
        sta NXPR
        lda NXM+1
        sta NXR+1
        sta NXPR+1
        lda #0
        sta NXPR+2
.b      lsr NXR+1
        ror NXR
        bcc .s
        clc
        lda NXX
        adc NXPR
        sta NXX
        lda NXX+1
        adc NXPR+1
        sta NXX+1
        lda NXX+2
        adc NXPR+2
        sta NXX+2
.s      asl NXPR
        rol NXPR+1
        rol NXPR+2
        lda NXR
        ora NXR+1
        bne .b
        rts

; NxSqrt: NXX = the square root of NXM x 65536, rounded down, NXM under
; 1,024: x's 26 bits taken two at a time from the top into a remainder,
; each giving a bit of the root. x is NXM's 10 bits then noughts, so NXPR
; holds them at the top of 16 bits; the remainder is NXR, 2 root + 1 NXA.
        SUBROUTINE
NxSqrt  lda NXM
        sta NXPR
        lda NXM+1
        sta NXPR+1
        ldx #6
.a      asl NXPR
        rol NXPR+1
        dex
        bne .a
        lda #0
        sta NXR
        sta NXR+1
        ldx #13
.b      asl NXPR
        rol NXPR+1
        rol NXR
        rol NXR+1
        asl NXPR
        rol NXPR+1
        rol NXR
        rol NXR+1
        asl NXX
        rol NXX+1
        lda NXX
        asl
        ora #1
        sta NXA
        lda NXX+1
        rol
        sta NXA+1
        sec
        lda NXR
        sbc NXA
        tay
        lda NXR+1
        sbc NXA+1
        bcc .no
        sta NXR+1
        sty NXR
        inc NXX
.no     dex
        bne .b
        rts

; NxPctJ: chart row NXK's percent and bar: a word's, or the others' together.
        SUBROUTINE
NxPctJ  ldx NXK
        cpx #3
        bne .one
        lda NXN
        cmp #5
        bcc .one
        lda NXREST
        sta NXX
        lda NXREST+1
        sta NXX+1
        lda NXREST+2
        sta NXX+2
        jmp .got
.one    txa
        asl
        adc NXK
        jsr NxGetV
.got    jsr NxPct
        ldx NXK
        sta NXRPC,x
        jsr NxBar
        ldx NXK
        sta NXRBAR,x
        inc NXK
        lda NXK
        cmp NXROWS
        bne .x
        lda #0
        sta NXK
        lda #NJ_DRAW
        sta NXJOB
.x      rts

; NxGetV: NXX = the share at byte A of page 2.
        SUBROUTINE
NxGetV  tay
        ldx #NP_VAL
        jsr RamRd
        sta NXX
        iny
        ldx #NP_VAL
        jsr RamRd
        sta NXX+1
        iny
        ldx #NP_VAL
        jsr RamRd
        sta NXX+2
        rts

; NxPct: A = (200 v + S) / 2 S, v in NXX: the percent, rounded. v x 200 is
; v x 8 + v x 64 + v x 128; the quotient is under 128, found a bit at a time.
        SUBROUTINE
NxPct   lda NXX
        sta NXM
        lda NXX+1
        sta NXM+1
        lda NXX+2
        sta NXM+2
        lda #0
        sta NXM+3
        ldx #3
        jsr .shl
        lda NXM
        sta NXPR
        lda NXM+1
        sta NXPR+1
        lda NXM+2
        sta NXPR+2
        lda NXM+3
        sta NXPR+3
        ldx #3
        jsr .shl
        jsr .add
        ldx #1
        jsr .shl
        jsr .add
        clc
        lda NXPR
        adc NXS
        sta NXPR
        lda NXPR+1
        adc NXS+1
        sta NXPR+1
        lda NXPR+2
        adc NXS+2
        sta NXPR+2
        lda NXPR+3
        adc #0
        sta NXPR+3
        lda #0                  ; S x 128
        sta NXR
        lda NXS
        sta NXR+1
        lda NXS+1
        sta NXR+2
        lda NXS+2
        sta NXR+3
        lsr NXR+3
        ror NXR+2
        ror NXR+1
        ror NXR
        lda #0
        sta NXTMP
        ldx #7
.d      asl NXTMP
        sec
        lda NXPR
        sbc NXR
        sta NXA
        lda NXPR+1
        sbc NXR+1
        sta NXA+1
        lda NXPR+2
        sbc NXR+2
        sta NXA+2
        lda NXPR+3
        sbc NXR+3
        bcc .ns
        sta NXPR+3
        lda NXA+2
        sta NXPR+2
        lda NXA+1
        sta NXPR+1
        lda NXA
        sta NXPR
        inc NXTMP
.ns     lsr NXR+3
        ror NXR+2
        ror NXR+1
        ror NXR
        dex
        bne .d
        lda NXTMP
        rts
.shl    asl NXM
        rol NXM+1
        rol NXM+2
        rol NXM+3
        dex
        bne .shl
        rts
.add    clc
        lda NXPR
        adc NXM
        sta NXPR
        lda NXPR+1
        adc NXM+1
        sta NXPR+1
        lda NXPR+2
        adc NXM+2
        sta NXPR+2
        lda NXPR+3
        adc NXM+3
        sta NXPR+3
        rts

; NxBar: A = the bar's dots for percent A: (8 A + 12) / 25, at least 1;
; none if the share in NXX is nought.
        SUBROUTINE
NxBar   tay
        lda NXX
        ora NXX+1
        ora NXX+2
        beq .x
        sty NXTMP
        lda #0
        sta NXTMP+1
        asl NXTMP
        rol NXTMP+1
        asl NXTMP
        rol NXTMP+1
        asl NXTMP
        rol NXTMP+1
        lda NXTMP
        clc
        adc #12
        sta NXTMP
        bcc .c
        inc NXTMP+1
.c      ldy #0
.h      lda NXTMP               ; hundreds first, four at a time
        sec
        sbc #100
        tax
        lda NXTMP+1
        sbc #0
        bcc .d
        sta NXTMP+1
        stx NXTMP
        iny
        iny
        iny
        iny
        bne .h
.d      lda NXTMP               ; then 25s: what is left is under 100
        sec
        sbc #25
        bcc .done
        sta NXTMP
        iny
        bne .d
.done   tya
        bne .x
        lda #1
.x      rts

; ---------------------------------------------------------------- the dice
; NxRoll: step NXK of a roll. 0: this prompt's state, plus $6D2B79F5, and
; the first multiply set up. 1, 2: the multiply, 16 bits each. 3: the
; second set up. 4, 5: it. 6: u, the top 16 bits of the draw; the state put
; back. 7: (u S) >> 16. 8: the words' shares added up until the total is
; past it, five a unit. 9: its percent and row. 10: its text to be copied.
        SUBROUTINE
NxRoll  ldx NXK
        lda NxRollLo,x
        sta NXTMP
        lda NxRollHi,x
        sta NXTMP+1
        inc NXK
        jmp (NXTMP)

NxRollLo .byte <NxR0, <NxR1, <NxR2, <NxR3, <NxR1, <NxR2, <NxR6, <NxR7, <NxR8, <NxR9, <NxR10
NxRollHi .byte >NxR0, >NxR1, >NxR2, >NxR3, >NxR1, >NxR2, >NxR6, >NxR7, >NxR8, >NxR9, >NxR10

        SUBROUTINE
NxR0    lda NXP
        asl
        asl
        tay
        ldx #NP_SEED
        jsr RamRd
        sta NXA
        iny
        ldx #NP_SEED
        jsr RamRd
        sta NXA+1
        iny
        ldx #NP_SEED
        jsr RamRd
        sta NXA+2
        iny
        ldx #NP_SEED
        jsr RamRd
        sta NXA+3
        clc                     ; a += $6D2B79F5
        lda NXA
        adc #$F5
        sta NXA
        lda NXA+1
        adc #$79
        sta NXA+1
        lda NXA+2
        adc #$2B
        sta NXA+2
        lda NXA+3
        adc #$6D
        sta NXA+3
        lda NXA+1               ; NXM = a ^ (a >> 15)
        asl
        lda NXA+2
        rol
        eor NXA
        sta NXM
        lda NXA+3
        rol
        eor NXA+1
        sta NXM+1
        lda #0
        rol
        eor NXA+2
        sta NXM+2
        lda NXA+3
        sta NXM+3
        lda NXA                 ; times a | 1
        ora #1
        sta NXR
        lda NXA+1
        sta NXR+1
        lda NXA+2
        sta NXR+2
        lda NXA+3
        sta NXR+3
NxPr0   lda #0
        sta NXPR
        sta NXPR+1
        sta NXPR+2
        sta NXPR+3
        rts

; NxR1, NxR2: NXPR += NXM x the low, then the high, 16 bits of NXR, kept
; to 32 bits: Math.imul.
        SUBROUTINE
NxR1    ldx #0
        beq NxMul16
NxR2    ldx #2
NxMul16 lda #16
        sta NXTMP
.b      lsr NXR+1,x
        ror NXR,x
        bcc .s
        clc
        lda NXPR
        adc NXM
        sta NXPR
        lda NXPR+1
        adc NXM+1
        sta NXPR+1
        lda NXPR+2
        adc NXM+2
        sta NXPR+2
        lda NXPR+3
        adc NXM+3
        sta NXPR+3
.s      asl NXM
        rol NXM+1
        rol NXM+2
        rol NXM+3
        dec NXTMP
        bne .b
        rts

        SUBROUTINE
NxR3    lda NXPR                ; t, kept in NXX
        sta NXX
        lda NXPR+1
        sta NXX+1
        lda NXPR+2
        sta NXX+2
        lda NXPR+3
        sta NXX+3
        lda NXX                 ; NXM = t ^ (t >> 7)
        asl
        lda NXX+1
        rol
        eor NXX
        sta NXM
        lda NXX+2
        rol
        eor NXX+1
        sta NXM+1
        lda NXX+3
        rol
        eor NXX+2
        sta NXM+2
        lda #0
        rol
        eor NXX+3
        sta NXM+3
        lda NXX                 ; times t | 61
        ora #61
        sta NXR
        lda NXX+1
        sta NXR+1
        lda NXX+2
        sta NXR+2
        lda NXX+3
        sta NXR+3
        jmp NxPr0

; NxR6: t = (t + the product) ^ t; the draw is t ^ (t >> 14), and u its top
; 16 bits: t's top byte, and its next ^ (t's top byte >> 6).
        SUBROUTINE
NxR6    clc
        lda NXX
        adc NXPR
        lda NXX+1
        adc NXPR+1
        lda NXX+2
        adc NXPR+2
        eor NXX+2
        sta NXPR+2
        lda NXX+3
        adc NXPR+3
        eor NXX+3
        sta NXU+1
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        eor NXPR+2
        sta NXU
        lda NXP                 ; the state put back
        asl
        asl
        tay
        lda NXA
        ldx #NP_SEED
        jsr RamWr
        iny
        lda NXA+1
        ldx #NP_SEED
        jsr RamWr
        iny
        lda NXA+2
        ldx #NP_SEED
        jsr RamWr
        iny
        lda NXA+3
        ldx #NP_SEED
        jsr RamWr
        rts

; NxR7: NXTGT = (u S) >> 16, shifting right as it adds.
        SUBROUTINE
NxR7    lda #0
        sta NXTGT
        sta NXTGT+1
        sta NXTGT+2
        ldx #16
.b      lsr NXU+1
        ror NXU
        bcc .s
        clc
        lda NXTGT
        adc NXS
        sta NXTGT
        lda NXTGT+1
        adc NXS+1
        sta NXTGT+1
        lda NXTGT+2
        adc NXS+2
        sta NXTGT+2
.s      ror NXTGT+2
        ror NXTGT+1
        ror NXTGT
        dex
        bne .b
        lda #0
        sta NXI
        sta NXRUN
        sta NXRUN+1
        sta NXRUN+2
        rts

; NxR8: the next words' shares onto the running total; the first to take it
; past the target is the pick. Five a unit; if none yet, this step again.
        SUBROUTINE
NxR8    lda #5
        sta NXTMP
.w      lda NXI
        asl
        adc NXI
        jsr NxGetV
        clc
        lda NXRUN
        adc NXX
        sta NXRUN
        lda NXRUN+1
        adc NXX+1
        sta NXRUN+1
        lda NXRUN+2
        adc NXX+2
        sta NXRUN+2
        sec                     ; target - total: a borrow if the total is past it
        lda NXTGT
        sbc NXRUN
        lda NXTGT+1
        sbc NXRUN+1
        lda NXTGT+2
        sbc NXRUN+2
        bcc .found
        inc NXI
        dec NXTMP
        bne .w
        dec NXK
.found  rts

; NxR9: the pick's percent, its place and its row on the chart.
        SUBROUTINE
NxR9    jsr NxPct
        sta NXLPC
        ldx NXI
        inx
        stx NXLRANK
        dex
        lda NXN
        cmp #5
        bcc .m
        cpx #4
        bcc .m
        ldx #3
.m      stx NXMARK
        rts

; NxR10: its text onto the sentence; then its table, or the end.
        SUBROUTINE
NxR10   lda NXFIRST
        clc
        adc NXI
        tax
        lda NxTOLo,x
        sta NXSP
        lda NxTOHi,x
        sta NXSP+1
        lda NxTLen,x
        sta NXCN
        lda #SL_NXD
        sta NXSSL
        lda NxNext,x
        cmp #$FF
        bne .more
        lda #1
        sta NXDONE
        bne .c
.more   sta NXTAB
.c      lda #0
        sta NXK
        lda #NJ_COPY
        sta NXJOB
        rts

        SUBROUTINE
        include "nextword_tables.inc"
        include "nextword_data.inc"
