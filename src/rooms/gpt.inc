; Tiny GPT: a transformer of 4,688 weights, trained on a desktop on 671
; titles of Atari games, run here a letter at a time. It reads the title so
; far, gives every possible next letter a share, and the dice choose.
; docs/rooms/tiny-gpt.md is the specification; sims/gpt_model.py the model
; this must match letter for letter. rooms/gpt_mac.inc says how the work is
; spread over seven slices. This one is the room: the controls, the text,
; the embeddings, the dice and the drawing.
;
; The screen: six finished titles from the top. The title being written on
; row GP_BENCH, after a > for its start, and under each place a bar: how much
; the head on show looked at it, choosing the letter just written. The odds
; of the three likeliest letters on the status line.

GP_SEED = $2600
GP_A    = 12                    ; the token for A: FIRST's letters count on from it

; Timer ticks: the longest time measured with `make run`, plus 2. 0: the
; stage is another slice's, which looks at the timer itself.
GpNeed  .byte 7, 32, 30, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14, 0, 0, 4, 27, 33
GpSl    .byte 0, 0, 0, SL_GQP, SL_GQP, SL_GATT, SL_GATT, SL_GH, SL_GH, SL_GF0, SL_GF0, SL_GH, SL_GH
        .byte SL_GATT, SL_GATT, 0, SL_GATT, SL_GATT, 0, 0, 0

; ---------------------------------------------------------------- start
        SUBROUTINE
GpInit  lda #0
        sta GROOM
        sta GDIRTY
        sta GKNOB
        sta GFIRST
        sta GRUN
        lda #1                  ; temperature 0.7
        sta GTEMP
        lda #2                  ; head 3: it looks at more of the title than the others
        sta GHEAD
        lda #$FF
        sta cur
        rts

; GpFresh: the dice as they started, and an empty page.
        SUBROUTINE
GpFresh lda #<GP_SEED
        sta GRNG
        lda #>GP_SEED
        sta GRNG+1
        lda #0
        sta GSTEP
        sta GSTEP+1
        sta GLEN
        sta GLINE
        lda #1
        sta GRUN
        sta GHD                 ; the end of a title, part 1: the page cleared
        lda #12
        sta GJ
        lda #GS_END
        sta GST
        lda GDIRTY
        ora #$0F
        sta GDIRTY
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
GpWork  ldx GROOM
        bne .room
        cmp #0                  ; the help page: this room draws its own, from strings.inc
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta GROOM
        jmp GpFresh
.help   lda GDIRTY
        cmp #14
        bcs .hx
        TIME_LEFT TEXT_TICKS
        bcs .hgo
.hx     rts
.hgo    lda GDIRTY
        lsr
        tax
        lda GpHRow,x
        sta trow
        lda #0
        bcc .hc
        lda #12
.hc     sta tcol
        lda GDIRTY
        clc
        adc #ST_GP+8
        tax
        jsr DataStr
        inc GDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr GpInput
.sched  lda GDIRTY
        beq .work
        ldx #0
.f      lsr
        bcs .got
        inx
        bne .f
.got    TIME_LEFT TEXT_TICKS
        bcc .out
        jsr GpText
        jmp .sched
.work   lda GRUN
        beq .out
        ldx GST
        lda GpSl,x
        beq .main
        cpx #GS_FC              ; fc and out: the half of the weights j is in
        beq .ff
        cpx #GS_OUT
        bne .far
.ff     lda GJ
        and #32
        beq .f0
        lda #SL_GF1
        bne .far
.f0     lda #SL_GF0
.far    jsr GpFar
        bcs .out                ; it stopped for time
        jmp .sched
.main   lda INTIM
        bmi .out
        cmp GpNeed,x
        bcc .out
        jsr GpStep
        jmp .sched
.out    rts

GpHRow  .byte 0, 16, 24, 32, 48, 56, 72

        SUBROUTINE
GpStep  lda GpStHi,x
        pha
        lda GpStLo,x
        pha
        rts

GpStLo  .byte <(GpNew-1), <(GpEmb-1), <(GpXv-1), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        .byte 0, 0, <(GpRoll-1), 0, 0, <(GpGiven-1), <(GpShow-1), <(GpEnd-1)
GpStHi  .byte >(GpNew-1), >(GpEmb-1), >(GpXv-1), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        .byte 0, 0, >(GpRoll-1), 0, 0, >(GpGiven-1), >(GpShow-1), >(GpEnd-1)

; ---------------------------------------------------------------- the controls
; Fire: pause, or go on. Reset: the dice and the page from the start. Left,
; right: choose a knob. Up, down: change it. TEMP counts from the next
; letter, FIRST from the next title, HEAD from the next bars.
        SUBROUTINE
GpInput lda btnNew
        lsr
        bcc .nr
        jmp GpFresh
.nr     lda btnNew
        bpl .nf
        lda GRUN
        eor #1
        sta GRUN
.nf     lda joyNew
        and #$C0
        beq .nk
        ldx GKNOB
        and #$80
        beq .left
        inx
        cpx #3
        bne .k
        ldx #0
        beq .k
.left   dex
        bpl .k
        ldx #2
.k      stx GKNOB
        lda GDIRTY
        ora #$0C
        sta GDIRTY
.nk     lda joyNew
        and #$30
        beq .x
        ldx GKNOB
        and #$10
        bne .up
        lda GKV,x
        beq .x
        dec GKV,x
        jmp .ch
.up     lda GKV,x
        cmp GpMax,x
        beq .x
        inc GKV,x
.ch     lda GDIRTY
        ora #$08
        sta GDIRTY
.x      rts

GpMax   .byte 3, 26, 3

; ---------------------------------------------------------------- the text
; GpText: piece X. 0, 1: the status line's halves cleared. 2: the knob's
; name. 3: its value, and " > FIRE".
        SUBROUTINE
GpText  lda GpBit,x
        eor #$FF
        and GDIRTY
        sta GDIRTY
        cpx #2
        bcs .t1
        lda #ST_ROW
        sta trow
        lda GpHalf,x
        sta tcol
        ldx #ST_TREE+7          ; twelve spaces
        jmp DataStr
.t1     dex
        lda #KN_ROW
        sta trow
        dex
        bne .t2
        stx tcol                ; (X is 0)
        ldx #ST_TREE+8
        jsr DataStr
        lda GKNOB
        clc
        adc #ST_GP
        tax
        jmp DataStr
.t2     lda #12
        sta tcol
        ldx GKNOB
        cpx #1
        beq .first
        lda GKV,x
        clc
        adc GpValBase,x
        tax
        jsr DataStr
        jmp .fire
.first  lda GFIRST
        bne .letter
        ldx #ST_GP+7            ; " ANY"
        jsr DataStr
        jmp .fire
.letter lda #" "
        sta GD0
        sta GD1
        sta GD2
        lda GFIRST
        clc
        adc #"A"-1
        sta GQ
        lda #GD0
        sta tptr
        lda #0
        sta tptr+1
        lda #4
        sta tlen
        jsr DrawStr
.fire   ldx #ST_TREE+16
        jmp DataStr

GpBit   .byte 1, 2, 4, 8
GpHalf  .byte 0, 12
GpValBase .byte ST_GP+3, 0, ST_TREE+18

; ---------------------------------------------------------------- reading a token
; A title starts: its start's mark on the bench.
        SUBROUTINE
GpNew   lda #0
        sta GT
        sta GTOK
        sta GLEN
        sta GJ
        lda GFIRST
        sta GFL
        lda #GP_BENCH
        sta trow
        lda #0
        sta tcol
        lda #">"-32
        sta g1
        lda #" "-32
        sta g2
        jsr PutPair
        lda #GS_EMB
        sta GST
        rts

; h = (the token's embedding + its place's) * 4: 64ths to 256ths. Eight
; numbers a unit: GJ 0 the top eight, 1 the rest.
        SUBROUTINE
GpEmb   lda GJ
        eor #1
        asl
        asl
        asl
        ora #7
        sta GI
.e      lda GTOK
        asl
        asl
        asl
        asl
        sta mw
        lda GTOK
        lsr
        lsr
        lsr
        lsr
        ora #>GE_TOK
        sta mw+1
        ldy GI
        ldx #SL_GEMB
        jsr FarRd
        sta GACC
        lda GT                  ; its place's: GE_POS + 16 * GT
        lsr
        lsr
        lsr
        lsr
        sta mw+1
        lda GT
        asl
        asl
        asl
        asl
        clc
        adc #<GE_POS
        sta mw
        lda mw+1
        adc #>GE_POS
        sta mw+1
        ldy GI
        ldx #SL_GEMB
        jsr FarRd
        sta GDD
        lda #0                  ; the two signed bytes added, in sixteen bits
        sta GACC+1
        lda GACC
        bpl .p1
        dec GACC+1
.p1     lda GDD
        bpl .p2
        dec GACC+1
.p2     lda GACC
        clc
        adc GDD
        sta GACC
        bcc .p3
        inc GACC+1
.p3     asl GACC
        rol GACC+1
        asl GACC
        rol GACC+1
        ldx GI
        lda GACC
        sta GHL,x
        lda GACC+1
        sta GHH,x
        dec GI
        lda GI
        and #7
        cmp #7
        bne .e
        inc GJ
        lda GJ
        cmp #2
        bne .x
        lda #0
        sta GI
        sta GJ
        lda #GS_XV
        sta GST
.x      rts

; h cut to bytes: qkv's inputs.
        SUBROUTINE
GpXv    GTOXV
        lda #0
        sta GJ
        lda #GS_QKV
        sta GST
        rts

; Two bytes of dice, low first, r: the target is the shares' total times r
; over 65536, 0 to the total less 1.
        SUBROUTINE
GpRoll  jsr GpByte
        sta GTOP
        jsr GpByte
        sta GTOP+1
        lda GSUM
        sta mw
        lda GSUM+1
        sta mw+1
        lda GTOP
        sta mb
        jsr MulQS               ; the total times the low byte, over 256
        lda r1
        sta GACC
        lda r2
        sta GACC+1
        lda GTOP+1
        sta mb
        jsr MulQS               ; and times the high byte: added, over 256
        clc
        lda r0
        adc GACC
        lda r1
        adc GACC+1
        sta GTOP
        lda r2
        adc #0
        sta GTOP+1
        lda #0
        sta GJ
        lda #GS_WALK
        sta GST
        rts

; GpByte: eight steps of the dice, Nearly English's: a 16-bit shift register
; with taps $B400. A = its low byte.
        SUBROUTINE
GpByte  ldx #8
.r      lsr GRNG+1
        ror GRNG
        bcc .n
        lda GRNG+1
        eor #$B4
        sta GRNG+1
.n      dex
        bne .r
        lda GRNG
        rts

; FIRST's letter, as the title's first: no dice, and no odds or bars.
        SUBROUTINE
GpGiven lda GFL
        clc
        adc #GP_A-1
        sta GX
        lda #1
        sta GHD
        lda #3
        sta GJ
        lda #GS_SHOW
        sta GST
        rts

; ---------------------------------------------------------------- drawing it
; GJ 0-2: the odds, a third of the status line a unit. 3: the letter. 4-10:
; the bars, a row a unit. 11: on to the next token, or the title's end.
        SUBROUTINE
GpShow  lda GJ
        cmp #3
        bcs .l
        jmp GpOddText
.l      bne .b
        jmp GpLetter
.b      cmp #11
        bcs .done
        jmp GpBar
.done   inc GSTEP               ; a letter written, or a title ended
        bne .s
        inc GSTEP+1
.s      lda GX
        beq .end
        lda GLEN
        cmp #GP_WIDTH
        beq .end
        inc GT
        lda GX
        sta GTOK
        lda #0
        sta GJ
        lda #GS_EMB
        sta GST
        rts
.end    lda #0
        sta GHD
        sta GJ
        lda #GS_END
        sta GST
        rts

; One of the three likeliest, a third of the status line: "A  41%  ".
        SUBROUTINE
GpOddText
        lda GJ
        sta GI
        tax
        lda GXV,x
        jsr GpSym
        sta GXV+8
        lda #" "
        sta GXV+9
        ldx GI
        lda GXV+3,x
        ldy #"0"-1
        sec
.h      iny
        sbc #100
        bcs .h
        adc #100
        sty GXV+10
        ldy #"0"-1
        sec
.t      iny
        sbc #10
        bcs .t
        adc #10
        sty GXV+11
        ora #"0"
        sta GXV+12
        lda #"%"
        sta GXV+13
        lda #" "
        sta GXV+14
        sta GXV+15
        ldx GXV+10              ; no leading noughts
        cpx #"0"
        bne .d
        sta GXV+10
        ldx GXV+11
        cpx #"0"
        bne .d
        sta GXV+11
.d      lda GJ
        asl
        asl
        asl
        sta tcol
        lda #ST_ROW
        sta trow
        lda #GXV+8
        sta tptr
        lda #0
        sta tptr+1
        lda #8
        sta tlen
        jsr DrawStr
        inc GJ
        rts

; The letter chosen, kept and drawn: its place is its column, after the >.
        SUBROUTINE
GpLetter
        lda GX
        beq .n                  ; the end of the title: no letter
        jsr GpChar
        sta GD0
        lda GLEN
        clc
        adc #GR_TITLE
        tay
        ldx #1
        lda GD0
        jsr RamWr
        inc GLEN
        lda #GP_BENCH
        sta trow
        lda GLEN
        and #$FE
        sta tcol
        lda GLEN
        lsr
        bcc .even
        lda GLEN                ; an odd column: the one before it, then it
        cmp #1
        bne .prev
        lda #">"
        bne .g1
.prev   clc
        adc #GR_TITLE-2
        tay
        ldx #1
        jsr RamRd
.g1     sec
        sbc #32
        sta g1
        lda GD0
        sec
        sbc #32
        sta g2
        jmp .draw
.even   lda GD0
        sec
        sbc #32
        sta g1
        lda #" "-32
        sta g2
.draw   jsr PutPair
.n      inc GJ
        lda GHD
        beq .x
        lda #11                 ; given: no bars
        sta GJ
.x      rts

; Bar row GJ - 4, from the bottom: lit under each place whose weight is at
; least 16 times the row plus one.
        SUBROUTINE
GpBar   ldx #11
        lda #0
.z      sta GXV,x
        dex
        bpl .z
        lda GJ
        sec
        sbc #3
        asl
        asl
        asl
        asl
        sta GD1
        lda #0
        sta GI
.p      lda GI
        clc
        adc #GR_SEEN
        tay
        ldx #2
        jsr RamRd
        cmp GD1
        bcc .nx
        lda GI
        lsr
        tax
        lda #$E0
        bcc .m
        lda #$0E
.m      ora GXV,x
        sta GXV,x
.nx     inc GI
        lda GT
        cmp GI
        bcs .p
        lda GJ
        clc
        adc #79-GP_BARS-4
        tay
        jsr PutRow
        inc GJ
        rts

; GpSym: A = how token A is shown in the odds: the end ".", a space "_".
; GpChar: as it is written in a title, a space a space.
        SUBROUTINE
GpChar  cmp #1
        bne GpSym
        lda #" "
        rts
GpSym   cmp #2
        bcs .ch
        tax
        lda GpSymS,x
        rts
.ch     cmp #12
        bcs .let
        adc #"0"-2
        rts
.let    adc #"A"-13             ; (C is set)
        rts
GpSymS  .byte ".", "_"

; ---------------------------------------------------------------- a title's end
; GHD, the part: 0 where to. 1 a full page cleared, a column a unit. 2 the
; title onto its line, a pair a unit. 3 the bench and its bars cleared, and
; a new title.
        SUBROUTINE
GpEnd   ldx GHD
        bne .p1
        lda GLEN
        bne .list
        lda #3                  ; nothing written: nothing to list
        sta GHD
        rts
.list   lda GLINE
        cmp #GP_LINES
        bne .copy
        lda #1
        sta GHD
        lda #12
        sta GJ
        rts
.copy   lda #2
        sta GHD
        lda #0
        sta GJ
        rts
.p1     dex
        bne .p2
        dec GJ
        ldx GJ
        jsr ClearCol
        lda GJ
        bne .x
        sta GLINE
        lda #2
        ldx GLEN
        bne .to
        lda #3
.to     sta GHD
        rts
.p2     dex
        bne .p3
        lda GLINE               ; the line's row: 6 * line
        asl
        adc GLINE
        asl
        sta trow
        lda GJ
        asl
        sta tcol
        clc
        adc #GR_TITLE
        tay
        ldx #1
        jsr RamRd
        sec
        sbc #32
        sta GD0
        lda GJ
        asl
        clc
        adc #1
        cmp GLEN
        bcs .sp
        adc #GR_TITLE
        tay
        ldx #1
        jsr RamRd
        sec
        sbc #32
        jmp .g2
.sp     lda #" "-32
.g2     sta g2
        lda GD0
        sta g1
        jsr PutPair
        inc GJ
        lda GJ
        asl
        cmp GLEN
        bcc .x
        inc GLINE
        lda #3
        sta GHD
        rts
.p3     ldx #11
        lda #0
.z      sta GXV,x
        dex
        bpl .z
        ldy #79-GP_BENCH
.r      jsr PutRow
        dey
        cpy #79-GP_BARS-1
        bne .r
        lda #GS_NEW
        sta GST
.x      rts

