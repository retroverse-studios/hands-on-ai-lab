; Biased coin: two believers watch the same tosses.
; docs/rooms/biased-coin.md is the specification; sims/coin_model.py the model.
;
; A belief is a Beta curve over the coin's bias. At column x its "badness"
; is E = hh L1[x] + tt L2[x], two of the kit's multiplies; its height is
; HT[(E - Emin) >> 7]. The lowest E is at one of the three columns round
; the mean, found with one division, so the curve is drawn in one pass.

BJ_MIN0 = 0                     ; OPEN's lowest E
BJ_MIN1 = 1                     ; SURE's
BJ_WIPE = 2                     ; a strip of the picture cleared
BJ_COL  = 3                     ; both curves' rows at column BCK
BJ_SPO  = 4                     ; OPEN's span drawn
BJ_SPS  = 5                     ; SURE's, in an even column
BJ_AXIS = 6                     ; the axis, a strip a unit
BJ_IDLE = 7
BC_TEXT = 37                    ; a step of a line: 34.5 at most, measured
BC_SEED = 163
BC_BASE = 47                    ; height 0's row
BC_AXIS = 49
BL_TMPL = 10                    ; BcFar's lines: 0-9 the help page, then the templates

BcNeed  .byte 39, 39, 16, 20, 23, 23, 39, 0   ; each job's longest, measured, plus 2

        SUBROUTINE
BcInit  lda #0
        sta BCROOM
        sta BCDIRTY
        sta BCBUILT
        sta BCHOLD
        lda #BC_COIN0
        sta BCCOIN
        lda #BC_SURE0
        sta BCSURE
BcFresh lda #0                  ; no tosses, and the coin's dice from the start
        sta BCN
        sta BCH
        lda #<BC_SEED
        sta BCLF
        lda #>BC_SEED
        sta BCLF+1
BcAgain lda #BJ_MIN0            ; the picture again
        sta BCJOB
        rts

        SUBROUTINE
BcWork  ldx BCROOM
        bne .room
        cmp #0
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta BCROOM
        lda #0
        sta BCDIRTY
        sta BCBUILT
        jmp BcAgain
.help   lda BCDIRTY             ; the help page, a half line a unit
        cmp #20
        bcs .out
        TIME_LEFT BC_TEXT
        bcc .out
        lda BCDIRTY
        and #1
        bne .hd
        lda BCBUILT
        bne .hd
        inc BCBUILT
        lda BCDIRTY
        lsr
        jsr BcCopy
        jmp .help
.hd     lda #0
        sta BCBUILT
        lda BCDIRTY
        and #$FE
        asl
        asl
        sta trow
        lda BCDIRTY
        and #1
        beq .hc
        lda #12
.hc     sta tcol
        jsr BcDraw
        inc BCDIRTY
        jmp .help
.out    rts
.room   cmp #0
        bne .sched
        jsr BcInput
.sched  lda BCJOB               ; the picture first, then the text
        cmp #BJ_IDLE
        bne .job
        lda BCDIRTY
        ora BCBUILT
        beq .out
        TIME_LEFT BC_TEXT
        bcc .out
        jsr BcText
        jmp .sched
.job    ldx BCJOB
        lda INTIM
        bmi .out
        cmp BcNeed,x
        bcc .out
        jsr .call
        jmp .sched
.call   lda BcJobHi,x
        pha
        lda BcJobLo,x
        pha
        rts

BcJobLo .byte <(BcMin-1), <(BcMin-1), <(BcWipe-1), <(BcCol-1), <(BcSpan-1), <(BcSpan-1), <(BcAxisS-1)
BcJobHi .byte >(BcMin-1), >(BcMin-1), >(BcWipe-1), >(BcCol-1), >(BcSpan-1), >(BcSpan-1), >(BcAxisS-1)

; ------------------------------------------------------------ the controls
; Fire: a toss; held, twenty at a time once the screen is drawn. Left, right:
; the coin, its tosses gone. Up, down: how sure SURE is. RESET: no tosses.
        SUBROUTINE
BcInput lda btn
        bmi .held
        lda #0
        sta BCHOLD
        beq .nh
.held   lda BCHOLD
        cmp #8
        bcs .h8
        inc BCHOLD
        bne .nh
.h8     lda BCJOB               ; held: ten more once the last ten are shown
        cmp #BJ_IDLE
        bne .nh
        lda BCDIRTY
        ora BCBUILT
        bne .nh
        lda #BC_HELD
        jmp BcToss
.nh     lda btnNew
        lsr
        bcc .nr
        jmp BcFresh
.nr     lda btnNew
        bpl .nf
        lda #1
        jmp BcToss
.nf     lda joyNew
        and #$40
        beq .nl
        lda BCCOIN
        cmp #2
        bcc .out
        dec BCCOIN
        jmp .new
.nl     lda joyNew
        bpl .nri
        lda BCCOIN
        cmp #19
        bcs .out
        inc BCCOIN
.new    lda #0                  ; a new coin: its tosses start again
        sta BCN
        sta BCH
        jmp BcAgain
.nri    lda joyNew
        and #$10
        beq .nu
        lda BCSURE
        cmp #BC_NSURE-1
        bcs .out
        inc BCSURE
        jmp BcAgain
.nu     lda joyNew
        and #$20
        beq .out
        lda BCSURE
        beq .out
        dec BCSURE
        jmp BcAgain
.out    rts

; BcToss: A tosses, to 200 in all; heads if the register's low byte is
; below the coin's TH.
        SUBROUTINE
BcToss  sta BCTMP
.t      lda BCN
        cmp #BC_MAXN
        bcs .done
        lsr BCLF+1
        ror BCLF
        bcc .s
        lda BCLF+1
        eor #$B4
        sta BCLF+1
.s      ldx BCCOIN
        lda BCLF
        cmp BcTH,x
        bcs .tail
        inc BCH
.tail   inc BCN
        dec BCTMP
        bne .t
.done   jmp BcAgain

; ------------------------------------------------------------ the curves
; BcCurve: BCHH and BCTT for curve A: 0 OPEN, 1 SURE (its prior's half on
; each).
        SUBROUTINE
BcCurve sta BCC
        lda BCN
        sec
        sbc BCH
        sta BCTT
        lda BCH
        sta BCHH
        lda BCC
        beq .out
        ldx BCSURE
        lda BcHalf,x
        clc
        adc BCHH
        sta BCHH
        lda BcHalf,x
        clc
        adc BCTT
        sta BCTT
.out    rts

; BcE: E at column X for the curve in hand, into BCE: hh L1 + tt L2.
        SUBROUTINE
BcE     stx BCX
        lda BcL1Lo,x
        sta mw
        lda BcL1Hi,x
        sta mw+1
        lda BCHH
        sta mb
        jsr MulQS
        lda r0
        sta BCE
        lda r1
        sta BCE+1
        lda r2
        sta BCE+2
        ldx BCX
        lda BcL2Lo,x
        sta mw
        lda BcL2Hi,x
        sta mw+1
        lda BCTT
        sta mb
        jsr MulQS
        lda r0
        clc
        adc BCE
        sta BCE
        lda r1
        adc BCE+1
        sta BCE+1
        lda r2
        adc BCE+2
        sta BCE+2
        ldx BCX
        rts

; BcMin: the lowest E of curve BCJOB (0 OPEN, 1 SURE): at one of the columns
; q - 1, q, q + 1, q = 96 hh / (hh + tt).
        SUBROUTINE
BcMin   lda BCJOB
        jsr BcCurve
        lda #$FF
        ldx BCC                 ; BCMIN + 3 BCC
        ldy BcM3,x
        sta BCMIN,y
        sta BCMIN+1,y
        sta BCMIN+2,y
        lda BCHH
        clc
        adc BCTT
        sta BCDD
        lda #0
        adc #0
        sta BCDD+1
        ora BCDD
        bne .q
        ldx #0                  ; no counts: flat, and 0 everywhere
        jsr .try
        jmp .next
.q      lda BCHH                ; 96 hh = 64 hh + 32 hh
        sta BCDN
        lda #0
        sta BCDN+1
        ldx #5
.s5     asl BCDN
        rol BCDN+1
        dex
        bne .s5                 ; 32 hh
        lda BCDN
        sta BCTMP
        lda BCDN+1
        sta BCTMP+1
        asl BCDN
        rol BCDN+1              ; 64 hh
        lda BCDN
        clc
        adc BCTMP
        sta BCDN
        lda BCDN+1
        adc BCTMP+1
        sta BCDN+1
        jsr BcDiv
        ldx BCDN                ; q, 0 to 96
        dex
        jsr .try                ; q - 1
        inx
        jsr .try
        inx
        jsr .try
.next   inc BCJOB
        lda BCJOB
        cmp #BJ_WIPE
        bne .out
        lda #0
        sta BCK
.out    rts
; .try: E at column X, if 0-95, kept if the lowest so far. X as it was.
.try    cpx #96
        bcs .no
        jsr BcE
        ldy BCC
        lda BcM3,y
        tay
        lda BCE
        cmp BCMIN,y
        lda BCE+1
        sbc BCMIN+1,y
        lda BCE+2
        sbc BCMIN+2,y
        bcs .no
        lda BCE
        sta BCMIN,y
        lda BCE+1
        sta BCMIN+1,y
        lda BCE+2
        sta BCMIN+2,y
.no     rts
BcM3    .byte 0, 3

; BcWipe: the strip of columns BCK to BCK + 7 cleared.
        SUBROUTINE
BcWipe  lda BCK
        lsr
        lsr
        lsr
        tax
        jsr ClearCol
        lda #BJ_COL
        sta BCJOB
        rts

; BcCol: both curves' rows at column BCK, then OPEN's span.
        SUBROUTINE
BcCol   lda #0
        jsr .row
        lda #1
        jsr .row
        ldx #0
        jsr BcSpanSet
        lda #BJ_SPO
        sta BCJOB
        rts
.row    jsr BcCurve
        ldx BCK
        jsr BcE
        ldy BCC
        ldx BcM3,y
        lda BCE                 ; d = E - Emin
        sec
        sbc BCMIN,x
        sta BCTMP
        lda BCE+1
        sbc BCMIN+1,x
        sta BCTMP+1
        lda BCE+2
        sbc BCMIN+2,x
        bne .zero
        lda BCTMP+1
        cmp #96                 ; d >> 7 >= 192: nothing
        bcs .zero
        asl BCTMP
        rol                     ; d >> 7
        tay
        lda #<BcHT              ; its height, from the text slice
        sta mw
        lda #>BcHT
        sta mw+1
        ldx #SL_BCT
        jsr FarRd
        jmp .h
.zero   lda #0
.h      sta BCTMP
        lda #BC_BASE
        sec
        sbc BCTMP
        ldy BCC
        sta BCROW,y
        rts

; BcSpanSet: curve X's span at this column: from its row to the row of the
; column before, as the model's span.
        SUBROUTINE
BcSpanSet
        lda BCROW,x
        sta BCSPAN
        sta BCSPAN+1
        lda BCK
        beq .out
        lda BCPREV,x
        cmp BCROW,x
        beq .out
        bcs .down
        adc #1                  ; prev < y: prev + 1 to y (the carry is 0)
        sta BCSPAN
        rts
.down   sbc #1                  ; prev > y: y to prev - 1 (the carry is 1)
        sta BCSPAN+1
.out    rts

; BcSpan: up to 12 dots of the span in hand, at column BCK; then the next
; curve, or the next column.
        SUBROUTINE
BcSpan  lda #12
        sta BCTMP+2
.d      ldx BCK
        ldy BCSPAN
        jsr Plot
        lda BCSPAN
        cmp BCSPAN+1
        beq .end
        inc BCSPAN
        dec BCTMP+2
        bne .d
        rts
.end    lda BCJOB
        cmp #BJ_SPS
        beq .col
        lda BCK                 ; SURE, dashed: the even columns only
        lsr
        bcs .col
        ldx #1
        jsr BcSpanSet
        lda #BJ_SPS
        sta BCJOB
        rts
.col    lda BCROW               ; the next column
        sta BCPREV
        lda BCROW+1
        sta BCPREV+1
        inc BCK
        lda BCK
        cmp #96
        beq .axis
        and #7
        bne .c
        lda #BJ_WIPE
        sta BCJOB
        rts
.c      lda #BJ_COL
        sta BCJOB
        rts
.axis   lda #0
        sta BCK
        lda #BJ_AXIS
        sta BCJOB
        rts

; BcAxisS: the axis, its ticks and the coin's mark, for strip BCK.
        SUBROUTINE
BcAxisS lda BCK
        asl
        asl
        asl
        sta BCX
        clc
        adc #8
        sta BCTMP+2
.x      ldx BCX
        ldy #BC_AXIS
        jsr Plot
        ldx BCX                 ; a tick?
        ldy #4
.t      lda BcTicks,y
        cmp BCX
        beq .tk
        dey
        bpl .t
        bmi .m
.tk     ldy #BC_AXIS+1
        jsr Plot
.m      lda BCCOIN              ; the coin's mark: column 96 c / 20, at most 95
        jsr BcMark
        sec
        sbc BCX
        beq .mid
        cmp #1
        beq .side
        cmp #$FF
        bne .nx
.side   ldx BCX
        ldy #53
        jsr Plot
        jmp .nx
.mid    ldx BCX
        ldy #52
        jsr Plot
        ldx BCX
        ldy #53
        jsr Plot
        ldx BCX
        ldy #54
        jsr Plot
.nx     inc BCX
        lda BCX
        cmp BCTMP+2
        bne .x
        inc BCK
        lda BCK
        cmp #12
        bne .out
        lda #BJ_IDLE
        sta BCJOB
        lda #7                  ; and every line of text
        sta BCDIRTY
        lda #0
        sta BCBUILT
.out    rts
BcTicks .byte 0, 24, 48, 72, 95

; BcMark: A = the coin's column, 96 c / 20, from the table.
BcMark  tax
        lda BcMarkX,x
        rts

; BcDiv: BCDN / BCDD, 16 bits each: the quotient in BCDN, the remainder in
; BCRM.
        SUBROUTINE
BcDiv   lda #0
        sta BCRM
        sta BCRM+1
        ldx #16
.l      asl BCDN
        rol BCDN+1
        rol BCRM
        rol BCRM+1
        lda BCRM
        sec
        sbc BCDD
        tay
        lda BCRM+1
        sbc BCDD+1
        bcc .n
        sta BCRM+1
        sty BCRM
        inc BCDN
.n      dex
        bne .l
        rts

; ------------------------------------------------------------ text
; BcText: a step of the lowest line still to draw: built (the guesses in
; two steps), then each half.
        SUBROUTINE
BcText  ldx #0
        lda BCDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda BCBUILT
        bne .more
        stx BCLN
        inc BCBUILT
        jmp BcBuild
.more   cmp #4                  ; SURE's guess, the second step of line 0
        bne .draw
        lda #1
        sta BCBUILT
        lda #1
        ldy #22
        jmp BcGuess
.draw   ldx BCLN
        lda BcTRow,x
        sta trow
        lda #0
        ldy BCBUILT
        cpy #1
        beq .l
        lda #12
.l      sta tcol
        inc BCBUILT
        cpy #2
        bne BcDraw
        lda #0
        sta BCBUILT
        lda BcBit,x
        eor #$FF
        and BCDIRTY
        sta BCDIRTY
BcDraw  lda tcol                ; half of BCLINE, at tcol, trow
        clc
        adc #BCLINE
        sta tptr
        lda #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr
BcTRow  .byte 56, 64, 72
BcBit   .byte 1, 2, 4

; BcBuild: line BCLN into BCLINE.
        SUBROUTINE
BcBuild lda BCLN
        bne .l1
        lda #BL_TMPL            ; OPEN 0.67     SURE 0.53: OPEN's now, SURE's next
        jsr BcCopy
        lda #4
        sta BCBUILT
        lda #0
        ldy #8
        jmp BcGuess
.l1     cmp #1
        bne .l2
        lda #BL_TMPL+1          ; TOSSES  10  HEADS   7
        jsr BcCopy
        lda BCN
        ldy #9
        ldx #3
        jsr BcNum
        lda BCH
        ldy #20
        ldx #3
        jmp BcNum
.l2     lda #BL_TMPL+2          ; COIN 0.70  SURE AS  50
        jsr BcCopy
        lda BCCOIN
        asl
        asl
        adc BCCOIN              ; 5 c, in hundredths
        ldy #8
        jsr BcHund
        ldx BCSURE
        lda BcSures,x
        ldy #21
        ldx #3
        jmp BcNum

; BcGuess: curve A's mean, (hh + 1) / (hh + tt + 2), in hundredths to the
; nearest, its last character at BCLINE+Y.
        SUBROUTINE
BcGuess sty BCTMP+2
        jsr BcCurve
        lda BCHH                ; the denominator, hh + tt + 2
        clc
        adc BCTT
        sta BCDD
        lda #0
        adc #0
        sta BCDD+1
        lda BCDD
        clc
        adc #2
        sta BCDD
        bcc .a
        inc BCDD+1
.a      lda BCHH                ; (hh + 1) x 200
        clc
        adc #1
        sta mw
        lda #0
        adc #0
        sta mw+1
        lda #200
        sta mb
        jsr MulQS
        lda r0                  ; + the denominator
        clc
        adc BCDD
        sta BCDN
        lda r1
        adc BCDD+1
        sta BCDN+1
        asl BCDD                ; / twice the denominator
        rol BCDD+1
        jsr BcDiv
        lda BCDN
        ldy BCTMP+2
; BcHund: A hundredths (0-100) as d.dd, its last character at BCLINE+Y.
BcHund  ldx #0
.h      cmp #100
        bcc .r
        sbc #100
        inx
        bne .h
.r      sta BCTMP
        txa
        ora #'0
        pha
        lda BCTMP
        ldx #0
.t      cmp #10
        bcc .u
        sbc #10
        inx
        bne .t
.u      ora #'0
        sta BCLINE,y
        dey
        txa
        ora #'0
        sta BCLINE,y
        dey
        lda #'.
        sta BCLINE,y
        dey
        pla
        sta BCLINE,y
        rts

; BcNum: A (0-255) in X characters, the last at BCLINE+Y, spaces before.
        SUBROUTINE
BcNum   sta BCTMP+1
        stx BCTMP
.d      lda BCTMP+1
        ldx #0
.t      cmp #10
        bcc .u
        sbc #10
        inx
        bne .t
.u      ora #'0
        sta BCLINE,y
        stx BCTMP+1
        dey
        dec BCTMP
        beq .out
        lda BCTMP+1
        bne .d
.sp     lda #32
        sta BCLINE,y
        dey
        dec BCTMP
        bne .sp
.out    rts

; BcCopy: line A of BcFar, in slice SL_BCT, into BCLINE.
        SUBROUTINE
BcCopy  asl
        asl
        asl                     ; 8 n
        sta BCTMP
        lda #0
        sta mw+1
        lda BCTMP
        asl
        rol mw+1
        clc
        adc BCTMP
        bcc .a
        inc mw+1                ; 24 n
.a      clc
        adc #<BcFar
        sta mw
        lda mw+1
        adc #>BcFar
        sta mw+1
        ldy #23
.c      ldx #SL_BCT
        jsr FarRd
        sta BCLINE,y
        dey
        bpl .c
        rts

        include "coin_tables.inc"
        SUBROUTINE
