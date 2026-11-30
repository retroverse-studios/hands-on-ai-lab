; Next word, from AI Toys' Next Token, with its tables: a prompt, a chart of
; the words that could come next and their odds, and dice. The capital of
; Australia is Canberra; the same prompt again, Sydney, which sat at 24% all
; along. HEAT reshapes the odds; the dice are the toy's, a stream a prompt.
; docs/rooms/next-word.md is the specification; sims/nextword_model.py the
; model this must match roll for roll. The labels, texts and prompts are in
; slice SL_NXD, read through FarRd.

; What the work is doing.
NJ_COPY = 0                     ; the prompt or a word's text into the sentence, ten characters a unit
NJ_WRAP = 1                     ; the sentence's four lines found, one a unit
NJ_VAL  = 2                     ; each word's share at this HEAT, one a unit
NJ_PCT  = 3                     ; each chart row's percent and bar, one a unit
NJ_DRAW = 4                     ; the picture, in 36 pieces
NJ_IDLE = 5
NJ_ROLL = 6                     ; the dice and the pick, in 11 steps
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
NxNeed  .byte 22, 24, 30, 27, 31, 0, 21

NP_SENT = 0                     ; the rooms' RAM: page 0, the sentence
NP_VAL  = 2                     ; page 2, each word's share, 3 bytes
NP_SEED = 3                     ; page 3, the five dice, 4 bytes each
NX_ROW0 = 32                    ; the chart's first row

; ---------------------------------------------------------------- start
        SUBROUTINE
NxInit  lda #0
        sta NXROOM
        sta NXDIRTY
        lda #$FF
        sta cur
        rts

; NxFresh: every prompt's dice from the start, HEAT 1, the first prompt.
        SUBROUTINE
NxFresh ldy #19
.s      tya
        lsr
        lsr
        tax
        tya
        and #3
        bne .z
        lda NxSeed,x
        .byte $2C
.z      lda #0
        ldx #NP_SEED
        jsr RamWr
        dey
        bpl .s
        lda #2
        sta NXHEAT
        lda #0
; NxChoose: prompt A, its sentence begun again. Its dice go on.
NxChoose
        sta NXP
        tax
        lda NxPTab,x
        sta NXTAB
        lda NxPOLo,x
        sta NXSP
        lda NxPOHi,x
        sta NXSP+1
        lda NxPLen,x
        sta NXCN
        lda #SL_NX
        sta NXSSL
        lda #0
        sta NXDONE
        sta NXLEN
        sta NXLRANK
        sta NXK
        lda #NJ_COPY
        sta NXJOB
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
NxWork  ldx NXROOM
        bne .room
        cmp #0                  ; the help page, which this room draws itself
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta NXROOM
        jmp NxFresh
.help   lda NXDIRTY
        cmp #14
        bcs .hx
        TIME_LEFT TEXT_TICKS
        bcs .hgo
.hx     rts
.hgo    lda NXDIRTY
        lsr
        tax
        lda NxHRow,x
        sta trow
        lda #0
        bcc .hc
        lda #12
.hc     sta tcol
        lda NXDIRTY             ; half line n: 12 characters from NxHelp + 12 n
        asl
        asl
        sta NXTMP
        asl
        adc NXTMP
        adc #<NxHelp
        sta tptr
        lda #>NxHelp
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jsr DrawStr
        inc NXDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr NxInput
.sched  ldx NXJOB
        cpx #NJ_IDLE
        beq .out
        lda INTIM
        bmi .out
        cmp NxNeed,x
        bcc .out
        jsr .call
        jmp .sched
.call   lda NxJobHi,x
        pha
        lda NxJobLo,x
        pha
.out    rts

NxJobLo .byte <(NxCopy-1), <(NxWrap-1), <(NxValF-1), <(NxPctF-1), <(NxDraw-1), 0, <(NxRollF-1)
NxJobHi .byte >(NxCopy-1), >(NxWrap-1), >(NxValF-1), >(NxPctF-1), >(NxDraw-1), 0, >(NxRollF-1)

; NxInput: RESET at any time; the rest only when the work is done.
        SUBROUTINE
NxInput lda btnNew
        lsr
        bcc .nr
        jmp NxFresh
.nr     lda NXJOB
        cmp #NJ_IDLE
        bne .x
        lda btnNew
        bpl .nf
        lda NXDONE
        beq .roll
        lda NXP                 ; the sentence over: the same prompt again
        jmp NxChoose
.roll   lda #NJ_ROLL
        sta NXJOB
        lda #0
        sta NXK
.x      rts
.nf     lda joyNew
        and #$30
        beq .lr
        ldx NXP
        and #$10
        bne .up
        inx                     ; down: the next prompt
        cpx #5
        bcc .p
        ldx #0
        beq .p
.up     dex                     ; up: the one before
        bpl .p
        ldx #4
.p      txa
        jmp NxChoose
.lr     lda joyNew
        bpl .nri
        lda NXHEAT              ; right: hotter
        cmp #3
        beq .x
        inc NXHEAT
        bne .val
.nri    bit joyNew
        bvc .x
        lda NXHEAT              ; left: cooler
        beq .x
        dec NXHEAT
.val    lda #NJ_VAL
        sta NXJOB
        lda #0
        sta NXK
        rts

; ---------------------------------------------------------------- the sentence
; NxCopy: up to ten characters from the data slice onto the sentence's end.
        SUBROUTINE
NxCopy  lda #10
        sta NXTMP
.c      lda NXCN
        beq .end
        lda NXSP
        sta mw
        lda NXSP+1
        sta mw+1
        ldy #0
        ldx NXSSL
        jsr FarRd
        ldx #NP_SENT
        ldy NXLEN
        jsr RamWr
        inc NXLEN
        inc NXSP
        bne .n
        inc NXSP+1
.n      dec NXCN
        dec NXTMP
        bne .c
        rts
.end    lda #0
        sta NXWI
        sta NXK
        lda #NJ_WRAP
        sta NXJOB
        rts

; NxWrap: line NXK: from NXWI, the rest if 24 or fewer are left; if not,
; up to the last space at most 24 on.
        SUBROUTINE
NxWrap  ldx NXK
        lda NXWI
        sta NXLS,x
        lda NXLEN
        sec
        sbc NXWI
        cmp #25
        bcs .long
        lda NXLEN
        sta NXLE,x
        sta NXWI
        jmp .next
.long   lda NXWI
        clc
        adc #24
        sta NXTMP
.s      ldx #NP_SENT
        ldy NXTMP
        jsr RamRd
        cmp #" "
        beq .got
        dec NXTMP
        lda NXTMP
        cmp NXWI
        bne .s
        lda NXWI                ; no space: cut at 24 (never, with these words)
        clc
        adc #24
        sta NXTMP
        dec NXTMP
.got    ldx NXK
        lda NXTMP
        sta NXLE,x
        sta NXWI
        inc NXWI
.next   inc NXK
        lda NXK
        cmp #4
        bne .x
        lda #0
        sta NXK
        lda #NJ_VAL
        sta NXJOB
.x      rts

; ---------------------------------------------------------------- the odds and the dice
; In slice SL_NXD, beside the words: nextword_x.inc.
NxValF  ldx #0
        beq NxFar
NxPctF  ldx #1
        bne NxFar
NxRollF ldx #2
NxFar   lda #SL_NXD
        jmp Far

; ---------------------------------------------------------------- the picture
; NxDraw: piece NXK. 0-15: the sentence, half a line in two units, made
; then drawn. 16-19: the chart's bars. 20-27: its labels, made then drawn.
; 28-31: its percents. 32, 33: the status line. 34, 35: the knob line.
        SUBROUTINE
NxDraw  lda NXK
        inc NXK
        cmp #16
        bcc .sent
        cmp #20
        bcc .bars
        cmp #28
        bcc .labs
        cmp #32
        bcc .pcts
        cmp #34
        bcc .stat
        jmp NxKnob
.sent   lsr
        bcs .sd
        jmp NxSBuild
.sd     jmp NxSDraw
.bars   sec
        sbc #16
        jmp NxBars
.labs   sec
        sbc #20
        lsr
        tax
        bcs .ld
        jmp NxLBuild
.ld     jmp NxLDraw
.pcts   sec
        sbc #28
        jmp NxPcts
.stat   cmp #33
        bcs .s2
        jmp NxStat1
.s2     jmp NxStat2

; NxBuf: draw NXBUF's first A characters at tcol, trow.
        SUBROUTINE
NxBuf   sta tlen
        lda #<NXBUF
        sta tptr
        lda #0
        sta tptr+1
        jmp DrawStr

; NxSBuild: half line A of the sentence into NXBUF: the characters from
; the line's start + 12 h, spaces past its end.
        SUBROUTINE
NxSBuild
        tax
        lsr
        tay
        txa
        and #1
        beq .h0
        lda #12
.h0     clc
        adc NXLS,y
        sta NXTMP
        lda NXLE,y
        sta NXTMP+1
        lda #0
        sta NXX
.c      lda NXTMP
        cmp NXTMP+1
        lda #" "
        bcs .sp
        ldy NXTMP
        ldx #NP_SENT
        jsr RamRd
.sp     ldx NXX
        sta NXBUF,x
        inc NXTMP
        inx
        stx NXX
        cpx #12
        bne .c
        rts

; NxSDraw: half line A, from NXBUF: row 8 (A / 2), column 12 (A & 1).
        SUBROUTINE
NxSDraw tax
        and #1
        beq .t0
        lda #12
.t0     sta tcol
        txa
        and #$FE
        asl
        asl
        sta trow
        lda #12
        jmp NxBuf

; NxBars: chart row A's bar, in bytes 6-9 of its five rows, and the three
; rows under it cleared; the rest of each row cleared, for the text.
        SUBROUTINE
NxBars  tax
        asl
        asl
        asl
        adc #NX_ROW0
        sta NXTMP
        ldy #0
        cpx NXROWS
        bcs .len
        ldy NXRBAR,x
.len    sty NXTMP+1
        ldx #11
        lda #0
.z      sta NXROW,x
        dex
        bpl .z
        ldx #6
        lda NXTMP+1
.f      cmp #8
        bcc .part
        sbc #8
        tay
        lda #$FF
        sta NXROW,x
        tya
        inx
        cpx #10
        bne .f
        beq .rows
.part   tay
        lda NxLeft,y
        sta NXROW,x
.rows   lda #5
        jsr .put
        lda #0
        sta NXROW+6
        sta NXROW+7
        sta NXROW+8
        sta NXROW+9
        lda #3
.put    sta NXX
.r      lda NXTMP
        eor #$FF
        sec
        adc #79
        tay
        jsr PutRow
        inc NXTMP
        dec NXX
        bne .r
        rts

NxLeft  .byte $00, $80, $C0, $E0, $F0, $F8, $FC, $FE

; NxLBuild: chart row X's label into NXBUF: a mark if it is the pick, then
; the word's label, ten characters at most, or "n OTHERS"; spaces past the
; rows there are.
        SUBROUTINE
NxLBuild
        lda #" "
        ldy #11
.sp     sta NXBUF,y
        dey
        bpl .sp
        cpx NXROWS
        bcs .x
        lda NXDONE
        beq .nm
        cpx NXMARK
        bne .nm
        lda #">"
        sta NXBUF
.nm     cpx #3
        bne .word
        lda NXN
        cmp #5
        bcc .word
        sbc #3
        ora #"0"
        sta NXBUF+1
        ldy #6
.o      lda NxOthers,y
        sta NXBUF+2,y
        dey
        bpl .o
.x      rts
.word   txa                     ; the word's label: part of its text, in SL_NXD
        clc
        adc NXFIRST
        tax
        lda NxLLo,x
        sta mw
        lda NxLHi,x
        sta mw+1
        lda NxLLen,x
        sta NXX
        ldy #0
.l      ldx #SL_NXD
        jsr FarRd
        sta NXBUF+1,y
        iny
        cpy NXX
        bne .l
        rts

; NxLDraw: chart row X's label, from NXBUF.
        SUBROUTINE
NxLDraw txa
        asl
        asl
        asl
        adc #NX_ROW0
        sta trow
        lda #0
        sta tcol
        lda #12
        jmp NxBuf

; NxPcts: chart row A's percent, at column 20.
        SUBROUTINE
NxPcts  tax
        asl
        asl
        asl
        adc #NX_ROW0
        sta trow
        lda #20
        sta tcol
        lda #" "
        sta NXBUF
        sta NXBUF+1
        sta NXBUF+2
        sta NXBUF+3
        cpx NXROWS
        bcs .b
        ldy NXRBAR,x
        lda NXRPC,x
        jsr NxFmt
.b      lda #4
        jmp NxBuf

; NxFmt: percent A as four characters in NXBUF: "  62%", or " <1%" if it
; rounds to nought and Y, its bar, is not.
        SUBROUTINE
NxFmt   ldx #"%"
        stx NXBUF+3
        cmp #0
        bne .num
        cpy #0
        beq .num
        lda #" "
        sta NXBUF
        lda #"<"
        sta NXBUF+1
        lda #"1"
        sta NXBUF+2
        rts
.num    ldx #"0"-1
.h      inx
        sec
        sbc #100
        bcs .h
        adc #100
        stx NXBUF
        ldx #"0"-1
.t      inx
        sec
        sbc #10
        bcs .t
        adc #10+"0"
        sta NXBUF+2
        stx NXBUF+1
        lda NXBUF
        cmp #"0"
        bne .x
        lda #" "
        sta NXBUF
        lda NXBUF+1
        cmp #"0"
        bne .x
        lda #" "
        sta NXBUF+1
.x      rts

; NxStat1, NxStat2: the status line's halves. Before a pick, FIRE: THE NEXT
; WORD; after, PICKED NO. n AT p%.
        SUBROUTINE
NxStat1 lda #ST_ROW
        sta trow
        lda #0
        sta tcol
        lda NXLRANK
        bne .pk
        STR NxSFire, 12
        rts
.pk     STR NxSPick, 10
        lda NXLRANK
        ldx #" "
        cmp #10
        bcc .one
        ldx #"1"
        sbc #10
.one    ora #"0"
        sta NXBUF+1
        stx NXBUF
        lda #2
        jmp NxBuf

        SUBROUTINE
NxStat2 lda #ST_ROW
        sta trow
        lda #12
        sta tcol
        lda NXLRANK
        bne .pk
        STR NxSFire2, 12
        rts
.pk     STR NxSAt, 4
        lda NXLPC
        ldy #1
        jsr NxFmt
        lda #4
        jsr NxBuf
        STR NxSp4, 4
        rts

; NxKnob: pieces 34, 35: HEAT, then what fire does. The work is done.
        SUBROUTINE
NxKnob  ldx #KN_ROW
        stx trow
        cmp #35
        beq .fire
        lda #0
        sta tcol
        lda NXHEAT
        asl
        asl
        sta NXTMP
        asl
        adc NXTMP
        adc #<NxHeatT
        sta tptr
        lda #>NxHeatT
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr
.fire   lda #NJ_IDLE
        sta NXJOB
        lda #12
        sta tcol
        lda NXDONE
        bne .ag
        STR NxSSample, 12
        rts
.ag     STR NxSAgain, 12
        rts

NxSFire .byte "FIRE: THE NE"
NxSFire2 .byte "XT WORD     "
NxSPick .byte "PICKED NO."
NxSAt   .byte " AT "
NxSp4   .byte "    "
NxOthers .byte " OTHERS"
NxHeatT .byte "HEAT 0      ", "HEAT 0.5    ", "HEAT 1      ", "HEAT 2      "
NxSSample .byte "FIRE: SAMPLE"
NxSAgain .byte "FIRE: AGAIN "
NxHRow  .byte 0, 16, 24, 32, 48, 56, 72
NxHelp  .byte "       NEXT WORD        "
        .byte "A LANGUAGE MODEL GIVES  "
        .byte "ODDS FOR THE NEXT WORD  "
        .byte "AND ROLLS DICE: FIRE.   "
        .byte "UP, DOWN: ANOTHER PROMPT"
        .byte "LEFT, RIGHT: HEAT       "
        .byte "FIRE TO START           "

        include "nextword_room.inc"
