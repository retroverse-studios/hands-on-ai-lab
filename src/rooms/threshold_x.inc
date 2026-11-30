; Threshold dial's counts, text and help page, in a slice of their own.
; Far, in the fixed slice, calls TxGo at the slice's start with X = 0 for
; six thresholds' counts, 1 for a piece of text, 2 for a half line of the
; help page.

        SUBROUTINE
TxGo    txa
        beq .scan
        dex
        beq .text
        jmp TdHelpHalf
.scan   jmp TdScan
.text   jmp TdText

; ---------------------------------------------------------------- the counts
; TdScan: six thresholds, going down from 100: the false alarms and the
; faults caught at or above each, kept in RAM; and the presets: the highest
; accuracy (the lowest threshold of a tie), the highest that catches every
; fault, and the cheapest (the lowest of a tie).
        SUBROUTINE
TdScan  lda #2
        sta TDTMP+3
.t      ldx TDK
        clc                     ; the counts at or above this threshold
        lda TDFP
        adc TxGood,x
        sta TDFP
        bcc .c
        inc TDFP+1
.c      lda TDTP
        clc
        adc TxFault,x
        sta TDTP
        lda TDTPA
        clc
        adc TxFA,x
        sta TDTPA
        ldy TDK                 ; into RAM
        lda TDFP
        ldx #0
        jsr RamWr
        lda TDFP+1
        ldx #1
        jsr RamWr
        lda TDTP
        ldx #2
        jsr RamWr
        lda TDTPA
        ldx #3
        jsr RamWr
        jsr TdRight             ; right: highest so far, or as high
        lda TDTMP
        cmp TDBR
        lda TDTMP+1
        sbc TDBR+1
        bcc .nb
        lda TDTMP
        sta TDBR
        lda TDTMP+1
        sta TDBR+1
        lda TDK
        sta TDBEST
.nb     lda TDTP                ; every fault caught: the first, the highest
        cmp #50
        bne .na
        lda TDALL
        bpl .na
        lda TDK
        sta TDALL
.na     jsr TdCost              ; the cost: lowest so far, or as low
        lda TDBC
        cmp TDTMP
        lda TDBC+1
        sbc TDTMP+1
        bcc .nc
        lda TDTMP
        sta TDBC
        lda TDTMP+1
        sta TDBC+1
        lda TDK
        sta TDCHEAP
.nc     lda TDK
        beq .done
        dec TDK
        dec TDTMP+3
        beq .x
        jmp .t
.done   lda #0                  ; every threshold: on to the picture
        sta TDK
        lda #DJ_ROWS
        sta TDJOB
.x      rts

; TdRight: TDTMP = how many it gets right: caught + 950 - false alarms.
; From TDTP and TDFP.
        SUBROUTINE
TdRight sec
        lda #<950
        sbc TDFP
        sta TDTMP
        lda #>950
        sbc TDFP+1
        sta TDTMP+1
        clc
        lda TDTMP
        adc TDTP
        sta TDTMP
        bcc .x
        inc TDTMP+1
.x      rts

; TdCost: TDTMP = (50 - caught) * 400 + false alarms * 5, in dollars: the
; missed times 25 (16 + 8 + 1) times 16. Uses TDTMP to TDTMP+2 and TDNUM.
        SUBROUTINE
TdCost  sec
        lda #50
        sbc TDTP
        sta TDTMP+2             ; the sum, low: n
        sta TDNUM               ; n, to be doubled
        lda #0
        sta TDTMP+1
        sta TDNUM+1
        ldx #3                  ; n x 8
.s8     asl TDNUM
        rol TDNUM+1
        dex
        bne .s8
        jsr .add
        asl TDNUM               ; n x 16
        rol TDNUM+1
        jsr .add
        ldx #4                  ; x 16: n x 400
.s16    asl TDTMP+2
        rol TDTMP+1
        dex
        bne .s16
        lda TDFP                ; false alarms x 5
        sta TDNUM
        lda TDFP+1
        sta TDNUM+1
        asl TDNUM
        rol TDNUM+1
        asl TDNUM
        rol TDNUM+1
        clc
        lda TDNUM
        adc TDFP
        sta TDNUM
        lda TDNUM+1
        adc TDFP+1
        sta TDNUM+1
        jsr .add
        lda TDTMP+2
        sta TDTMP
        rts
.add    clc
        lda TDTMP+2
        adc TDNUM
        sta TDTMP+2
        lda TDTMP+1
        adc TDNUM+1
        sta TDTMP+1
        rts

; ---------------------------------------------------------------- the text
;   AT  64  96.5% RIGHT
;   CAUGHT  21 OF 50 SHIP 29
; TdText: the lowest piece still to draw. 0: the threshold. 1: how many it
; gets right. 2, 3: the view's words, a half each. 4: its numbers. 5: the
; labels A and B by the pins. 6: RIGHT.
        SUBROUTINE
TdText  ldx #0
        lda TDDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda TdTBit,x
        eor #$FF
        and TDDIRTY
        sta TDDIRTY
        lda #ST_ROW
        sta trow
        lda TdTLo,x
        pha
        lda TdTHi,x             ; (pushed high first: rts takes the low byte off first)
        tay
        pla
        sta TDPTR
        sty TDPTR+1
        jmp (TDPTR)
TdTLo   .byte <TdT0, <TdT1, <TdT2, <TdT2, <TdT4, <TdT5, <TdT6
TdTHi   .byte >TdT0, >TdT1, >TdT2, >TdT2, >TdT4, >TdT5, >TdT6
TdTBit  .byte 1, 2, 4, 8, 16, 32, 64

TdT0    lda #0                  ; AT and the threshold
        sta tcol
        STR TdSAt, 2
        lda TDT
        ldx #0
        jsr TdNum
        jmp TdDraw4

TdT1    jsr TdAt                ; how many right, of 1,000, as a percent
        jsr TdRight
        lda #8
        sta tcol
        jmp TdPct

TdT6    lda #14                 ; RIGHT
        sta tcol
        STR TdSRight, 6
        rts

TdT2    lda #72                 ; the view's words: a half (piece 2 left, 3 right)
        sta trow
        lda #0
        cpx #2
        beq .l
        lda #12
.l      sta tcol
        sta TDTMP
        lda TDVIEW              ; 24 characters a view
        asl
        asl
        asl
        sta TDTMP+1
        asl
        adc TDTMP+1
        adc TDTMP
        adc #<TdViews
        sta tptr
        lda #>TdViews
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr

TdT4    lda #72                 ; the view's numbers
        sta trow
        jsr TdAt
        ldx TDVIEW
        beq .v0
        dex
        beq .v1
        dex
        beq .v2
        dex
        beq .v3
        lda #100                ; flag nothing: right at 100
        sta TDTMP+3
        jsr TdAtX
        jsr TdRight
        lda #12
        sta tcol
        jmp TdPct
.v0     lda #8                  ; caught; shipped
        sta tcol
        lda TDTP
        ldx #2
        jsr TdNum
        jsr TdDraw2
        lda #22
        sta tcol
        sec
        lda #50
        sbc TDTP
        ldx #2
        jsr TdNum
        jmp TdDraw2
.v1     lda #8                  ; false alarms
        sta tcol
        lda TDFP
        ldx TDFP+1
        jsr TdNum16
        jmp TdDraw4
.v2     lda #8                  ; line A's, line B's caught, as percents
        sta tcol
        ldx TDTPA
        lda TdPctA,x
        jsr TdPctN
        lda #20
        sta tcol
        sec
        lda TDTP
        sbc TDTPA
        asl                     ; line B: of 20, so x 5
        asl
        clc
        adc TDTP
        sec
        sbc TDTPA
        jmp TdPctN
.v3     lda #6                  ; the cost
        sta tcol
        jsr TdCost
        lda TDTMP
        ldx TDTMP+1
        jsr TdNum16
        lda TDNUM               ; five digits, to the left, and a space
        ldx #0
.z      lda TDNUM,x
        cmp #" "
        bne .sh
        inx
        bne .z
.sh     ldy #0
.c      lda TDNUM,x
        sta TDNUM,y
        iny
        inx
        cpx #5
        bne .c
        lda #" "
.p      sta TDNUM,y
        iny
        cpy #6
        bne .p
        lda #6
        jmp TdDrawN

TdT5    lda #0                  ; the labels by the pins
        sta tcol
        sta trow
        STR TdSA, 2
        lda #0
        sta tcol
        lda #10
        sta trow
        STR TdSB, 2
        rts

; TdAt, TdAtX: the counts at the threshold (TdAtX: at TDTMP+3) from RAM:
; TDFP, TDTP, TDTPA.
        SUBROUTINE
TdAt    lda TDT
        sta TDTMP+3
TdAtX   ldy TDTMP+3
        ldx #0
        jsr RamRd
        sta TDFP
        ldy TDTMP+3
        ldx #1
        jsr RamRd
        sta TDFP+1
        ldy TDTMP+3
        ldx #2
        jsr RamRd
        sta TDTP
        ldy TDTMP+3
        ldx #3
        jsr RamRd
        sta TDTPA
        rts

; TdNum: A (0-255) as three characters in TDNUM+1 to +3, spaces for leading
; noughts, TDNUM a space. TdNum16: A, X (low, high) as five in TDNUM.
        SUBROUTINE
TdNum   ldx #0
TdNum16 sta TDTMP
        stx TDTMP+1
        ldy #0
.d      ldx #"0"-1
.s      inx
        sec
        lda TDTMP
        sbc TdP10L,y
        sta TDTMP
        lda TDTMP+1
        sbc TdP10H,y
        sta TDTMP+1
        bcs .s
        lda TDTMP
        adc TdP10L,y
        sta TDTMP
        lda TDTMP+1
        adc TdP10H,y
        sta TDTMP+1
        txa
        sta TDNUM,y
        iny
        cpy #4
        bne .d
        lda TDTMP
        ora #"0"
        sta TDNUM+4
        ldx #0                  ; leading noughts to spaces
.z      lda TDNUM,x
        cmp #"0"
        bne .x
        lda #" "
        sta TDNUM,x
        inx
        cpx #4
        bne .z
.x      rts
TdP10L  .byte <10000, <1000, <100, <10
TdP10H  .byte >10000, >1000, >100, >10

; TdDraw2, TdDraw4: the last two or four of TDNUM's five, at tcol.
TdDraw2 lda #<(TDNUM+3)
        ldx #2
        bne TdDrawAt
TdDraw4 lda #<(TDNUM+1)
        ldx #4
TdDrawAt
        sta tptr
        stx tlen
        lda #0
        sta tptr+1
        jmp DrawStr
TdDrawN sta tlen                ; A characters from TDNUM
        lda #TDNUM
        sta tptr
        lda #0
        sta tptr+1
        jmp DrawStr

; TdPct: TDTMP (right, of 1,000) as " 96.5%", at tcol. TdPctN: A (0-100)
; as " 60%".
        SUBROUTINE
TdPct   lda TDTMP
        ldx TDTMP+1
        jsr TdNum16             ; "  965" or " 1000": then " 96.5%"
        lda TDNUM+1
        sta TDNUM
        lda TDNUM+2
        sta TDNUM+1
        lda TDNUM+3
        cmp #" "
        bne .t
        lda #"0"                ; under 1%: "  0.5%"
.t      sta TDNUM+2
        lda #"."
        sta TDNUM+3
        lda #"%"
        sta TDNUM+5
        lda #6
        jmp TdDrawN
TdPctN  ldx #0
        jsr TdNum16             ; "   60"
        lda #"%"
        sta TDNUM+5
        lda #<(TDNUM+2)
        ldx #4
        jmp TdDrawAt

TdSAt   .byte "AT"
TdSRight .byte " RIGHT"
TdSA    .byte "A "
TdSB    .byte "B "
TdViews .byte "CAUGHT     OF 50 SHIP   "
        .byte "ALARMS       OF 950 GOOD"
        .byte "LINE A       LINE B     "
        .byte "COST $        ($400, $5)"
        .byte "FLAG NONE:         RIGHT"
TdHelp  .byte "     THRESHOLD DIAL     "
        .byte "50 OF 1000 UNITS ARE BAD"
        .byte "A SCORE AT THE LINE OR  "
        .byte "ABOVE IS FLAGGED. STICK:"
        .byte "THE LINE. FIRE: PRESETS."
        .byte "UP, DOWN: WHAT IT SHOWS."
        .byte "FIRE TO START           "


; TdHelpHalf: half line TDDIRTY of the help page.
        SUBROUTINE
TdHelpHalf
        lda TDDIRTY
        lsr
        tax
        lda TdHRow,x
        sta trow
        lda #0
        bcc .hc
        lda #12
.hc     sta tcol
        lda TDDIRTY             ; 12 characters from TdHelp + 12 n
        asl
        asl
        sta TDTMP
        asl
        adc TDTMP
        adc #<TdHelp
        sta tptr
        lda #>TdHelp
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr

TdHRow  .byte 0, 16, 24, 32, 48, 56, 72

        include "threshold_xtables.inc"
