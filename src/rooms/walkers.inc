; Random walkers: sixteen walkers leave the middle, a dot a step any way at
; random, and spread as the square root of the steps.
; docs/rooms/random-walkers.md is the specification; sims/walkers_model.py the model.
;
; A unit moves four walkers by one roll, two bits each, and lights where
; they come to. Four units are a step. The lines say how far, typically,
; they have got, and the square root of the steps beside it.

RWJ_CLEAR = 0                   ; the picture cleared, a column a unit
RWJ_STEP  = 1                   ; four walkers a unit
RWJ_IDLE  = 2
Rw_TEXT   = 37                  ; a step of text: 35.1 at most, measured 2026-12-01

RwNeed  .byte 18, 16, 0         ; each job's longest, measured 2026-12-01, plus 2
RwJobLo .byte <(RwClear-1), <(RwStep-1)
RwJobHi .byte >(RwClear-1), >(RwStep-1)

        include "walkers_base.inc"

        SUBROUTINE
RwInit  lda #0
        sta RWROOM
        sta RWHALF
        sta RWDIRTY
        sta RWDIRTY+1
        lda #<RW_SEED
        sta RWRNG
        lda #>RW_SEED
        sta RWRNG+1
        lda #RWJ_IDLE
        sta RWJOB
        rts

; RwStart: fire on the help page, and RESET: every walker in the middle,
; the picture cleared, and walking. The shift register runs on.
        SUBROUTINE
RwStart ldx #15
.w      lda #48
        sta RWX,x
        lda #32
        sta RWY,x
        dex
        bpl .w
        lda #0
        sta RWN
        sta RWN+1
        sta RWSTOP
        sta RWW
        sta RWK
        sta RWHALF
        lda #1
        sta RWRUN
        lda #RWJ_CLEAR
        sta RWJOB
RwLines lda #3                  ; both lines
        ora RWDIRTY+1
        sta RWDIRTY+1
        rts

RwCleared ldx #48               ; the middle, where they all start
        ldy #32
        jsr Plot
RwGo    ldx #RWJ_IDLE
        lda RWRUN
        beq .j
        ldx #RWJ_STEP
.j      stx RWJOB
        rts

; ------------------------------------------------------------ the controls
; Fire: pause, or on to the next stop. RESET: again.
        SUBROUTINE
RwInput lda btnNew
        lsr
        bcc .nr
        jmp RwStart
.nr     lda btnNew
        bpl .tick
        lda RWSTOP
        cmp #3
        bcs .tick
        lda RWRUN
        eor #1
        sta RWRUN
        jsr RwLines
        lda RWJOB
        cmp #RWJ_STEP
        bcc .out                ; clearing: the clear starts them
        lda RWRUN
        bne .go
        lda RWW
        bne .out                ; part way through a step: it pauses at its end
.go     jmp RwGo
.tick   lda RWJOB               ; while walking, the lines every 8 frames
        cmp #RWJ_STEP
        bne .out
        lda frame
        and #7
        beq RwLines
.out    rts

; ------------------------------------------------------------ the jobs
; RwStep: four walkers, by a roll: bits 1-0 the first, 3-2 the next. Each
; goes right, left, down or up, unless that is off the picture, and its
; place is lit. After the sixteenth, a step is counted.
        SUBROUTINE
RwStep  jsr RwRoll
        sta RWR
        ldx RWW
.k      lda RWR
        and #3
        beq .right
        cmp #2
        bcc .left
        beq .down
        lda RWY,x               ; up
        beq .lit
        dec RWY,x
        bpl .lit
.right  lda RWX,x
        cmp #95
        beq .lit
        inc RWX,x
        bne .lit
.left   lda RWX,x
        beq .lit
        dec RWX,x
        bpl .lit
.down   lda RWY,x
        cmp #63
        beq .lit
        inc RWY,x
.lit    stx RWD
        lda RWY,x
        tay
        lda RWX,x
        tax
        jsr Plot
        lsr RWR
        lsr RWR
        ldx RWD
        inx
        txa
        and #3
        bne .k
        cpx #16
        bne .on
        ldx #0
        inc RWN
        bne .stop
        inc RWN+1
.stop   stx RWW
        ldy RWSTOP              ; at a stop: a pause and the lines
        lda RWN
        cmp RwStopLo,y
        bne .out
        lda RWN+1
        cmp RwStopHi,y
        bne .out
        inc RWSTOP
        lda #0
        sta RWRUN
.idle   lda #RWJ_IDLE
        sta RWJOB
        jmp RwLines
.out    lda RWRUN               ; paused by fire during the step
        beq .idle
        rts
.on     stx RWW
        rts

; ------------------------------------------------------------ text
; RwBuild: line 8, "256 STEPS: ABOUT 13 AWAY", or 9, "SQUARE ROOT OF 256 IS 16".
        SUBROUTINE
RwBuild ldx #23
        lda RWLN
        cmp #9
        beq .root
.c      lda RwL64,x
        sta RWLINE,x
        dex
        bpl .c
        ldx #0
        jsr RwThree
        lda #0                  ; the sum of each walker's squares
        sta RWS
        sta RWS+1
        ldx #15
.s      lda RWX,x
        sec
        sbc #48
        bcs .px
        eor #$FF
        adc #1
.px     tay
        lda RwSqLo,y
        clc
        adc RWS
        sta RWS
        lda RwSqHi,y
        adc RWS+1
        sta RWS+1
        lda RWY,x
        sec
        sbc #32
        bcs .py
        eor #$FF
        adc #1
.py     tay
        lda RwSqLo,y
        clc
        adc RWS
        sta RWS
        lda RwSqHi,y
        adc RWS+1
        sta RWS+1
        dex
        bpl .s
        ldx #4                  ; the mean: / 16
.m      lsr RWS+1
        ror RWS
        dex
        bne .m
        jsr RwRoot
        ldx #17
        jmp RwTwo
.root   lda RwL72,x
        sta RWLINE,x
        dex
        bpl .root
        ldx #15
        jsr RwThree
        lda RWN
        sta RWS
        lda RWN+1
        sta RWS+1
        jsr RwRoot
        ldx #22
        jmp RwTwo

; RwThree: the steps, under 1000, as three places at RWLINE + X, spaces
; for leading zeros.
        SUBROUTINE
RwThree stx RWD
        lda RWN
        ldx RWN+1
        ldy #'0-1
.h      iny                     ; hundreds: take 100 off until it goes under
        sec
        sbc #100
        bcs .h
        dex
        bpl .h
        adc #100                ; one too many: back
        ldx RWD
        cpy #'0
        bne .hs
        ldy #' 
.hs     sty RWLINE,x
        inx
        jsr RwTwo
        lda RWLINE,x            ; hundreds but no tens: a 0, not a space
        cmp #' 
        bne .out
        lda RWLINE-1,x
        cmp #' 
        beq .out
        lda #'0
        sta RWLINE,x
.out    rts

; RwRoot: A = the whole square root of RWS: one less than the first square over it.
        SUBROUTINE
RwRoot  ldy #0
.l      iny
        lda RWS
        cmp RwSqLo,y
        lda RWS+1
        sbc RwSqHi,y
        bcs .l
        dey
        tya
        rts

; RwTwo: A, under 100, as two places at RWLINE + X, a space for a leading zero.
        SUBROUTINE
RwTwo   ldy #'0-1
.t      iny
        sec
        sbc #10
        bcs .t
        adc #10+'0
        sta RWLINE+1,x
        cpy #'0
        bne .w
        ldy #'
.w      sty RWLINE,x
        rts

        SUBROUTINE              ; (the next slice's locals start fresh)
        include "walkers_tables.inc"
