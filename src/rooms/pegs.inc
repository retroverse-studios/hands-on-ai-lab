; Peg board: Galton's board. Balls bounce left or right at random through
; eight rows of pegs and pile up in nine bins, making a bell.
; docs/rooms/peg-board.md is the specification; sims/pegs_model.py the model.
;
; A ball is eight rolls: right if a roll's low three bits are under the
; lean. The first ten fall where they can be seen, a bounce every four
; frames; then a ball a unit. Each bin keeps where its next ball goes.

PGJ_CLEAR = 0                   ; the picture cleared, a column a unit
PGJ_BOARD = 1                   ; a row of pegs a unit, then half a wall a unit
PGJ_ANIM  = 2                   ; the ball seen falling: a bounce when its time comes
PGJ_BALL  = 3                   ; a ball a unit
PGJ_IDLE  = 4
Pg_TEXT   = 34                  ; a step of text: a half line is 32 at most
PG_SLOW   = 4                   ; frames a bounce, while the ball is seen

PgNeed  .byte 16, 38, 12, 33, 0 ; each job's longest, measured 2026-12-01, plus 2
PgJobLo .byte <(PgClear-1), <(PgBoard-1), <(PgAnim-1), <(PgBall-1)
PgJobHi .byte >(PgClear-1), >(PgBoard-1), >(PgAnim-1), >(PgBall-1)

        include "pegs_base.inc"

        SUBROUTINE
PgInit  lda #0
        sta PGROOM
        sta PGHALF
        sta PGDIRTY
        sta PGDIRTY+1
        lda #<PG_SEED
        sta PGRNG
        lda #>PG_SEED
        sta PGRNG+1
        lda #PG_LEAN0
        sta PGL
        lda #PGJ_IDLE
        sta PGJOB
        rts

; PgStart: fire on the help page, RESET, and a new lean: empty bins, the
; board drawn again, and the balls falling. The shift register runs on.
        SUBROUTINE
PgStart lda #0
        sta PGSTOP
        sta PGN
        sta PGN+1
        sta PGK                 ; the clear's column
        sta PGHALF
        ldx #8
.b      lda #0
        sta PGCOL,x
        lda #63
        sta PGROW,x
        dex
        bpl .b
        lda #$FF
        sta PGB
        lda #1
        sta PGRUN
        lda #PGJ_CLEAR
        sta PGJOB
        lda #3                  ; both lines
        ora PGDIRTY+1
        sta PGDIRTY+1
        rts

PgCleared lda #PGJ_BOARD
        sta PGJOB
        rts

; PgGo: the job for the balls: falling where seen for the first ten, then
; fast, or nothing while paused.
        SUBROUTINE
PgGo    ldx #PGJ_IDLE
        lda PGRUN
        beq .j
        ldx #PGJ_BALL
        lda PGN+1
        bne .j
        lda PGN
        cmp #10
        bcs .j
        ldx #PGJ_ANIM
.j      stx PGJOB
        rts

; ------------------------------------------------------------ the controls
; Up and down: the lean, and a new start. Fire: pause, or go on to the
; next stop. RESET: start again.
        SUBROUTINE
PgInput lda btnNew
        lsr
        bcc .nr
        jmp PgStart
.nr     lda joyNew
        and #$30
        beq .nl
        ldx PGL
        and #$10
        bne .up
        cpx #1                  ; down: less often right
        beq .nl
        dex
        bne .new
.up     cpx #7
        beq .nl
        inx
.new    stx PGL
        jmp PgStart
.nl     lda btnNew
        bpl .tick
        lda PGSTOP
        cmp #3
        bcs .tick
        lda PGRUN
        eor #1
        sta PGRUN
        lda #1                  ; the count as it is now
        ora PGDIRTY+1
        sta PGDIRTY+1
        lda PGJOB
        cmp #PGJ_ANIM
        bcc .out                ; drawing the board: it starts the balls
        jmp PgGo
.tick   lda PGJOB               ; while they fall fast, the count every 16 frames
        cmp #PGJ_BALL
        bne .out
        lda frame
        and #15
        bne .out
        lda #1
        ora PGDIRTY+1
        sta PGDIRTY+1
.out    rts

; ------------------------------------------------------------ the jobs
; PgBoard: units 0-7 a row of pegs; 8-27 half a wall each.
        SUBROUTINE
PgBoard lda PGK                 ; the unit, counted where the clear counted
        cmp #8
        bcs .wall
        sta PGT                 ; row k: k + 1 pegs from 48 - 4 k, 8 apart, at row 2 + 3 k
        asl
        sta PGT+1
        adc PGT
        adc #2
        tay
        lda PGT
        asl
        asl
        eor #$FF
        sec
        adc #48
        tax
.p      stx PGT+1
        sty PGNUM
        jsr Plot
        ldy PGNUM
        lda PGT+1
        clc
        adc #8
        tax
        dec PGT
        bpl .p
        jmp .next
.wall   sbc #8                  ; carry set: w = (K - 8) / 2, half (K - 8) & 1
        lsr
        tax
        lda #26
        bcc .top
        lda #45
.top    sta PGT                 ; 19 rows from there
        clc
        adc #19
        sta PGT+1
        txa                     ; at column 12 + 8 w
        asl
        asl
        asl
        adc #12
        sta PGNUM
.w      ldx PGNUM
        ldy PGT
        jsr Plot
        inc PGT
        lda PGT
        cmp PGT+1
        bne .w
.next   inc PGK
        lda PGK
        cmp #28
        bne .out
        lda #0
        sta PGK
        jmp PgGo
.out    rts

; PgAnim: the ball seen falling. A new ball at the top; then every
; PG_SLOW frames, a bounce: the ball put out, a roll, and drawn lower, or
; into its bin after the eighth.
        SUBROUTINE
PgAnim  lda PGB
        cmp #$FF
        bne .old
        lda #0
        sta PGB
        sta PGJ
        beq .draw
.old    lda frame
        sec
        sbc PGFR
        cmp #PG_SLOW
        bcc .out
        jsr PgAt
        jsr Unplot
        jsr PgRoll
        and #7
        cmp PGL
        bcs .l
        inc PGJ
.l      inc PGB
        lda PGB
        cmp #8
        bne .draw
        lda #$FF
        sta PGB
        ldx PGJ
        jmp PgLand
.draw   lda frame
        sta PGFR
        jsr PgAt
        jmp Plot
.out    rts

; PgAt: X, Y = the falling ball's dot: (48 + 8 j - 4 k, 3 k).
        SUBROUTINE
PgAt    lda PGB
        asl
        adc PGB
        tay
        lda PGJ
        asl
        sec
        sbc PGB
        asl
        asl
        clc
        adc #48
        tax
        rts

; PgBall: a ball, all eight bounces, into its bin.
        SUBROUTINE
PgBall  lda #8
        sta PGT
        ldx #0
.b      stx PGT+1
        jsr PgRoll
        ldx PGT+1
        and #7
        cmp PGL
        bcs .l
        inx
.l      dec PGT
        bne .b
; PgLand: a ball into bin X: its dot, counted, and at a stop a pause.
PgLand  stx PGT
        txa
        asl
        asl
        asl
        adc #13
        adc PGCOL,x
        pha
        ldy PGROW,x
        inc PGCOL,x
        lda PGCOL,x
        cmp #7
        bne .p
        lda #0
        sta PGCOL,x
        dec PGROW,x
.p      pla
        tax
        jsr Plot
        inc PGN
        bne .n
        inc PGN+1
.n      ldx PGSTOP
        lda PGN
        cmp PgStopLo,x
        bne .go
        lda PGN+1
        cmp PgStopHi,x
        bne .go
        inc PGSTOP
        lda #0
        sta PGRUN
        lda #1
        ora PGDIRTY+1
        sta PGDIRTY+1
.go     jmp PgGo

; ------------------------------------------------------------ text
; PgBuild: line 8, " 500 BALLS, RIGHT 4 IN 8", or 9, the knob line.
        SUBROUTINE
PgBuild ldx #23
        lda PGLN
        cmp #9
        beq .knob
.c      lda PgL64,x
        sta PGLINE,x
        dex
        bpl .c
        lda PGL
        ora #'0
        sta PGLINE+18
        lda PGN
        sta PGNUM
        lda PGN+1
        sta PGNUM+1
        ldx #0
        jmp PgDec
.knob   lda PgKnob,x
        sta PGLINE,x
        dex
        bpl .knob
        rts


        SUBROUTINE              ; (the next slice's locals start fresh)
        include "pegs_tables.inc"
