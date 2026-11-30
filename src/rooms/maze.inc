; Mouse in a maze: Q-learning. The mouse knows nothing. From each square it
; can go up, down, left or right, and it keeps a number for each, Q: how
; good that move has turned out to be. It takes the best, or now and then
; one at random, and after each move nudges that number towards what it got
; plus 15/16 of the best number where it landed, less 4 for the step. The
; cheese is worth 255.
; Each square is shaded by its best number, so the glow spreads back from
; the cheese, a run at a time.
; docs/rooms/mouse-in-a-maze.md is the specification; sims/maze_model.py
; the model this must match move for move.

MZ_HOLD   = 40                  ; frames fire is held to pause
MZ_SLOW   = 8                   ; frames a step at SLOW
MZ_COST   = 4                   ; what a step costs

; What the work is doing.
MJ_FORGET = 0                   ; every number to nought, 48 a unit
MJ_DRAW   = 1                   ; every square drawn, four a unit
MJ_MARK   = 2                   ; the cheese's mark
MJ_RUN    = 3                   ; the mouse moving
MJ_OLD    = 4                   ; the cheese has moved: its old square, its new
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
MzNeed  .byte 30, 30, 26, 33, 12

; ---------------------------------------------------------------- start
        SUBROUTINE
MzInit  lda #0
        sta MZROOM
        sta MZDIRTY
        sta MZKNOB
        sta MZGO
        sta MZHOLD
        sta MZRATE
        sta MZMAZE
        lda #1
        sta MZEXP
        sta MZSPEED
        lda #<$2600
        sta MZRNG
        lda #>$2600
        sta MZRNG+1
        lda #$FF
        sta cur
        rts

; MzNewMaze: the maze MAZE says, the cheese at its first place, and a
; mouse that knows nothing.
        SUBROUTINE
MzNewMaze
        lda #0
        sta MZSPOT
        jsr MzCheese
; MzForget: every number to nought, the mouse at the start, no runs. RESET.
MzForget
        ldx MZMAZE
        lda MzStX,x
        sta MZX
        lda MzStY,x
        sta MZY
        ldx MZX
        tay
        jsr MzSquare
        sta MZC
        lda #0
        sta MZRUNS
        sta MZRUNS+1
        sta MZSTEPS
        sta MZSTEPS+1
        sta MZLAST
        sta MZLAST+1
        sta MZK
        lda #MJ_FORGET
        sta MZJOB
        lda #$FF
        sta cur
        lda MZDIRTY
        ora #$0F
        sta MZDIRTY
        rts

; MzCheese: the cheese at place MZSPOT of this maze's three.
        SUBROUTINE
MzCheese
        lda MZMAZE
        asl
        adc MZMAZE
        adc MZSPOT
        tax
        lda MzSpX,x
        sta MZCX
        lda MzSpY,x
        sta MZCY
        ldx MZCX
        ldy MZCY
        jsr MzSquare
        sta MZCC
        rts

; MzSquare: A = the square at column X, row Y: 12 row + column.
MzSquare
        txa
        clc
        adc MzRow12,y
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
MzWork  ldx MZROOM
        bne .room
        cmp #0                  ; the help page, which this room draws itself
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta MZROOM
        sta MZGO
        lda #$3F
        sta MZDIRTY
        jmp MzNewMaze
.help   lda MZDIRTY
        cmp #14
        bcs .hx
        TIME_LEFT TEXT_TICKS
        bcs .hgo
.hx     rts
.hgo    lda MZDIRTY
        lsr
        tax
        lda MzHRow,x
        sta trow
        lda #0
        bcc .hc
        lda #12
.hc     sta tcol
        lda MZDIRTY             ; half line n: 12 characters from MzHelp + 12 n
        asl
        asl
        sta MZTMP
        asl
        adc MZTMP
        adc #<MzHelp
        sta tptr
        lda #>MzHelp
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jsr DrawStr
        inc MZDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr MzInput
.sched  lda MZDIRTY             ; text first
        beq .job
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr MzText
        jmp .sched
.job    ldx MZJOB
        cpx #MJ_RUN
        bne .go
        lda MZGO                ; the mouse: only while running, and at SLOW a step at a time
        beq .out
        lda MZSPEED
        bne .go
        lda MZT
        bne .out
        lda #MZ_SLOW
        sta MZT
.go     lda INTIM
        bmi .out
        cmp MzNeed,x
        bcc .out
        jsr MzUnit
        jmp .sched
.out    rts

MzUnit  lda MzJobHi,x
        pha
        lda MzJobLo,x
        pha
        rts
MzJobLo .byte <(MzClear-1), <(MzDraw-1), <(MzMark-1), <(MzStep-1), <(MzOld-1)
MzJobHi .byte >(MzClear-1), >(MzDraw-1), >(MzMark-1), >(MzStep-1), >(MzOld-1)
MzHRow  .byte 0, 16, 24, 32, 48, 56, 72

; ---------------------------------------------------------------- the picture
; MzClear: 24 of the 384 numbers to nought. After the last, the squares.
        SUBROUTINE
MzClear lda MZK
        lsr
        lsr
        tax                     ; the page: MZK / 4
        lda MZK
        and #3
        tay
        lda MzQuarter,y
        sta MZTMP               ; the first square
        clc
        adc #24
        sta MZTMP+1
        stx MZTMP+2
.w      ldx MZTMP+2
        ldy MZTMP
        lda #0
        jsr RamWr
        inc MZTMP
        lda MZTMP
        cmp MZTMP+1
        bne .w
        inc MZK
        lda MZK
        cmp #16
        bne .x
        lda #0
        sta MZK
        sta MZTMP+4             ; MzDraw's column and row
        sta MZTMP+5
        lda #MJ_DRAW
        sta MZJOB
.x      rts

MzQuarter .byte 0, 24, 48, 72

; MzDraw: three squares: a wall solid, the cheese's square empty (its mark
; comes after), any other shaded by its best number. After the last, the mark.
        SUBROUTINE
MzDraw  lda #3
        sta MZN                 ; (a count: MZN is free while drawing)
.sq     ldx MZTMP+4
        ldy MZTMP+5
        jsr MzSquare
        sta MZK                 ; (the square: MZK counts nothing here)
        jsr MzWall
        lda #16
        bcs .d
        lda MZK
        cmp MZCC
        bne .val
        lda #0
        beq .d
.val    jsr MzMax
        jsr MzLevel
.d      ldx MZTMP+4
        ldy MZTMP+5
        jsr DrawCell
        inc MZTMP+4
        lda MZTMP+4
        cmp #12
        bne .n
        lda #0
        sta MZTMP+4
        inc MZTMP+5
        lda MZTMP+5
        cmp #8
        beq .done
.n      dec MZN
        bne .sq
        rts
.done   lda #0
        sta MZK
        lda #MJ_MARK
        sta MZJOB
        rts

; MzMark: the cheese: a square of six by six dots, hollow, in its square.
; Its top and bottom, then its sides.
        SUBROUTINE
MzMark  lda MZCX
        asl
        asl
        asl
        sta MZTMP               ; its square's left,
        lda MZCY
        asl
        asl
        asl
        sta MZTMP+1             ; and top
        lda #5
        sta MZTMP+2
.d      lda MZK
        bne .sides
        lda MZTMP               ; top and bottom: x + 1 + d
        sec
        adc MZTMP+2
        tax
        ldy MZTMP+1
        iny
        jsr Plot
        lda MZTMP
        sec
        adc MZTMP+2
        tax
        lda MZTMP+1
        clc
        adc #6
        tay
        jsr Plot
        jmp .next
.sides  ldx MZTMP               ; left and right: y + 1 + d
        inx
        lda MZTMP+1
        sec
        adc MZTMP+2
        tay
        jsr Plot
        lda MZTMP
        clc
        adc #6
        tax
        lda MZTMP+1
        sec
        adc MZTMP+2
        tay
        jsr Plot
.next   dec MZTMP+2
        bpl .d
        lda MZK
        bne .run
        inc MZK
        rts
.run    lda #MJ_RUN
        sta MZJOB
        rts

; MzOld: the cheese has moved. Step 0: its old square, by its best number.
; Step 1: its new one cleared. Then the mark.
        SUBROUTINE
MzOld   lda MZK
        bne .new
        lda MZOLD
        jsr MzMax
        jsr MzLevel
        pha
        lda MZOLD
        jsr MzXY
        pla
        jsr DrawCell
        inc MZK
        rts
.new    lda #0
        ldx MZCX
        ldy MZCY
        jsr DrawCell
        lda #0
        sta MZK
        lda #MJ_MARK
        sta MZJOB
        rts

; ---------------------------------------------------------------- a step
; MzStep: the mouse moves once, and learns from it.
        SUBROUTINE
MzStep  lda MZC                 ; its numbers here, and the best
        jsr MzMax
        sta MZTMP+4
        jsr MzRoll              ; explore?
        ldx MZEXP
        cmp MzExplore,x
        bcs .greedy
        jsr MzRoll              ; a move at random
        and #3
        sta MZA
        jmp .moved
.greedy ldy #0                  ; the best: how many share it
        ldx #0
.c      lda MZTMP,x
        cmp MZTMP+4
        bne .nc
        iny
.nc     inx
        cpx #4
        bne .c
        ldx #0
        cpy #1
        beq .k
        tya                     ; more than one: the dice choose
        jsr MzBelow
        tax
.k      stx MZTMP+5             ; the k-th of them
        ldx #0
.f      lda MZTMP,x
        cmp MZTMP+4
        bne .nf
        dec MZTMP+5
        bmi .got
.nf     inx
        bne .f
.got    stx MZA
.moved  lda MZC                 ; where it leads; a wall, and it stays
        clc
        ldx MZA
        adc MzDelta,x
        sta MZN
        jsr MzWall
        bcc .open
        lda MZC
        sta MZN
.open   lda MZN                 ; what it got: the cheese, or 15/16 of the best there
        cmp MZCC
        bne .nq
        lda #255
        bne .tg
.nq     jsr MzMax
        sta MZTMP
        lsr
        lsr
        lsr
        lsr
        sta MZTMP+1
        lda MZTMP
        sec
        sbc MZTMP+1
        sbc #MZ_COST            ; less what a step costs, not below nought
        bcs .tg
        lda #0
.tg     sta MZTMP+5             ; the target
        ldx MZA                 ; the number for this move, nudged towards it
        ldy MZC
        jsr RamRd
        sta MZTMP
        lda MZTMP+5
        cmp MZTMP
        bcc .down
        sbc MZTMP               ; up: (target - old) >> RATE, rounded down
        ldx MZRATE
        beq .su0
.su     lsr
        dex
        bne .su
.su0    clc
        adc MZTMP
        jmp .put
.down   lda MZTMP               ; down: (old - target) >> RATE, rounded up
        sec
        sbc MZTMP+5
        ldx MZRATE
        beq .sx
        clc
        adc MzRound,x
        ror                     ; nine bits: the first shift
.sd     dex
        beq .sx
        lsr
        bpl .sd
.sx     sta MZTMP+1
        lda MZTMP
        sec
        sbc MZTMP+1
.put    ldx MZA
        ldy MZC
        jsr RamWr
        lda MZC                 ; its square drawn again if its shade changed
        cmp MZCC
        beq .nod
        jsr MzMax
        jsr MzLevel
        sta MZTMP+5
        lda MZTMP+4
        jsr MzLevel
        cmp MZTMP+5
        beq .nod
        ldx MZX
        ldy MZY
        lda MZTMP+5
        jsr DrawCell
.nod    lda MZSTEPS+1           ; steps + 1, in decimal, stopping at 9999
        cmp #$99
        bne .inc
        lda MZSTEPS
        cmp #$99
        beq .cnt
.inc    sed
        clc
        lda MZSTEPS
        adc #1
        sta MZSTEPS
        lda MZSTEPS+1
        adc #0
        sta MZSTEPS+1
        cld
.cnt    lda MZN
        cmp MZCC
        bne .walk
        sed                     ; the cheese: a run done, back to the start
        clc
        lda MZRUNS
        adc #1
        sta MZRUNS
        lda MZRUNS+1
        adc #0
        sta MZRUNS+1
        cld
        lda MZSTEPS
        sta MZLAST
        lda MZSTEPS+1
        sta MZLAST+1
        lda #0
        sta MZSTEPS
        sta MZSTEPS+1
        ldx MZMAZE
        lda MzStX,x
        sta MZX
        lda MzStY,x
        sta MZY
        lda #$0F
        ora MZDIRTY
        sta MZDIRTY
        jmp .at
.walk   cmp MZC
        beq .x
        ldx MZA
        lda MZX
        clc
        adc MzDX,x
        sta MZX
        lda MZY
        clc
        adc MzDY,x
        sta MZY
.at     ldx MZX
        ldy MZY
        jsr MzSquare
        sta MZC
.x      rts

MzExplore .byte 0, 26, 77
MzRound .byte 0, 1, 3
MzDelta .byte <(-12), 12, <(-1), 1
MzDX    .byte 0, 0, $FF, 1
MzDY    .byte $FF, 1, 0, 0

; MzMax: square A's four numbers into MZTMP to MZTMP+3, and A = the best.
        SUBROUTINE
MzMax   sta MZNUM+2                 ; (MZNUM+2, +3: the text's, free here)
        ldx #3
.r      stx MZNUM+3
        ldy MZNUM+2
        jsr RamRd
        ldx MZNUM+3
        sta MZTMP,x
        dex
        bpl .r
        lda MZTMP
        cmp MZTMP+1
        bcs .a
        lda MZTMP+1
.a      cmp MZTMP+2
        bcs .b
        lda MZTMP+2
.b      cmp MZTMP+3
        bcs .c
        lda MZTMP+3
.c      rts

; MzLevel: A = the shade for a best number A: A / 16, at most 13. A wall is 16.
        SUBROUTINE
MzLevel lsr
        lsr
        lsr
        lsr
        cmp #14
        bcc .x
        lda #13
.x      rts

; MzWall: carry set if square A is a wall in this maze.
        SUBROUTINE
MzWall  pha
        lsr
        lsr
        lsr
        sta MZTMP+3
        lda MZMAZE              ; 12 bytes a maze
        asl
        adc MZMAZE
        asl
        asl
        adc MZTMP+3
        tay
        pla
        and #7
        tax
        lda MzWalls,y
        and MzBits,x
        cmp #1                  ; carry set if not 0
        rts
MzBits  .byte 1, 2, 4, 8, 16, 32, 64, 128

; MzXY: X = the column, Y = the row of square A.
        SUBROUTINE
MzXY    ldy #0
.d      cmp #12
        bcc .x
        sbc #12
        iny
        bne .d
.x      tax
        rts

MzRow12 .byte 0, 12, 24, 36, 48, 60, 72, 84

; ---------------------------------------------------------------- the dice
; MzRoll: A = the next roll, eight steps of Nearly English's dice. Changes X.
        SUBROUTINE
MzRoll  ldx #8
.b      lsr MZRNG+1
        ror MZRNG
        bcc .n
        lda MZRNG+1
        eor #$B4
        sta MZRNG+1
.n      dex
        bne .b
        lda MZRNG
        rts

; MzBelow: A = 0 to A - 1: a roll times A, over 256 (A is 2 to 4).
        SUBROUTINE
MzBelow sta MZNUM               ; (MZNUM: the text's, free in a step)
        jsr MzRoll
        ldx MZNUM
        sta MZNUM+1
        lda #0
        ldy #0
.m      clc
        adc MZNUM+1
        bcc .c
        iny
.c      dex
        bne .m
        tya
        rts

; ---------------------------------------------------------------- the controls
; Running: a tap of fire moves the cheese to its next place; fire held two
; thirds of a second pauses. Paused: left, right choose a knob; up, down
; change it (MAZE: a new maze, and the mouse forgets); fire goes on. RESET:
; the mouse forgets.
        SUBROUTINE
MzInput lda MZT
        beq .cur
        dec MZT
.cur    lda MZJOB               ; the mouse, once the maze is drawn
        cmp #MJ_RUN
        bcc .nocur
        lda MZX
        asl
        asl
        asl
        adc #3
        pha
        lda MZY
        asl
        asl
        asl
        adc #3
        tay
        pla
        jsr SetCursor
.nocur  lda frame               ; the counts, every fourth frame
        and #3
        bne .ctl
        lda MZDIRTY
        ora #$02
        sta MZDIRTY
.ctl    lda btnNew
        lsr
        bcc .nr
        jmp MzForget
.nr     lda btnNew              ; fire
        bpl .held
        ldx #1
        lda MZGO
        bne .down
        stx MZGO                ; paused: go on
        ldx #$FF
.down   stx MZHOLD
        rts
.held   lda btn
        bpl .up
        lda MZHOLD              ; down: long enough, and it pauses
        beq .stick
        cmp #$FF
        beq .stick
        inc MZHOLD
        cmp #MZ_HOLD-1
        bcc .stick
        lda #0
        sta MZGO
        lda #$FF
        sta MZHOLD
        rts
.up     lda MZHOLD              ; let go: a tap moves the cheese
        ldx #0
        stx MZHOLD
        tax
        beq .stick
        inx
        beq .stick
        jmp MzMove
.stick  lda MZGO
        bne .x
        lda joyNew              ; paused: the knobs
        and #$C0
        beq .nk
        ldx MZKNOB
        and #$80
        beq .left
        inx
        cpx #4
        bne .k
        ldx #0
        beq .k
.left   dex
        bpl .k
        ldx #3
.k      stx MZKNOB
        lda MZDIRTY
        ora #$30
        sta MZDIRTY
.nk     lda joyNew
        and #$30
        beq .x
        ldx MZKNOB
        and #$10
        bne .upk
        lda MZKV,x
        beq .x
        dec MZKV,x
        jmp .changed
.upk    lda MZKV,x
        cmp MzKMax,x
        beq .x
        inc MZKV,x
.changed
        lda MZDIRTY
        ora #$30
        sta MZDIRTY
        cpx #3
        bne .x
        jmp MzNewMaze
.x      rts

MzKMax  .byte 2, 2, 1, 1

; MzMove: the cheese to its next place. What the mouse has learned stays.
        SUBROUTINE
MzMove  lda MZJOB
        cmp #MJ_RUN
        bne .x
        lda MZCC
        sta MZOLD
        inc MZSPOT
        lda MZSPOT
        cmp #3
        bne .s
        lda #0
        sta MZSPOT
.s      jsr MzCheese
        lda #0
        sta MZK
        lda #MJ_OLD
        sta MZJOB
.x      rts

; ---------------------------------------------------------------- the text
;   RUN 12  NOW 34  LAST 620
;   < EXPLORE    10% > FIRE
; MzText: the lowest piece still to draw. 0: the runs. 1: the steps now.
; 2: the last run's. 3: the labels. 4, 5: the knob line's halves.
        SUBROUTINE
MzText  ldx #0
        lda MZDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda MzTBit,x
        eor #$FF
        and MZDIRTY
        sta MZDIRTY
        lda #ST_ROW
        sta trow
        cpx #3
        bcs .other
        lda MzTCol,x            ; a count: four digits, to the left
        sta tcol
        lda MzTVar,x
        tay
        lda 1,y
        lsr
        lsr
        lsr
        lsr
        ora #"0"
        sta MZNUM
        lda 1,y
        and #$0F
        ora #"0"
        sta MZNUM+1
        lda 0,y
        lsr
        lsr
        lsr
        lsr
        ora #"0"
        sta MZNUM+2
        lda 0,y
        and #$0F
        ora #"0"
        sta MZNUM+3
        cpx #2                  ; the last run's: noughts to spaces, to the right
        bne .left
        ldx #0
.r      lda MZNUM,x
        cmp #"0"
        bne .num
        lda #" "
        sta MZNUM,x
        inx
        cpx #3
        bne .r
        beq .num
.left   ldx #0                  ; the others: noughts dropped, to the left
.z      cpx #3
        beq .num
        lda MZNUM
        cmp #"0"
        bne .num
        inx
        lda MZNUM+1
        sta MZNUM
        lda MZNUM+2
        sta MZNUM+1
        lda MZNUM+3
        sta MZNUM+2
        lda #" "
        sta MZNUM+3
        bne .z
.num    lda #MZNUM
        sta tptr
        lda #0
        sta tptr+1
        lda #4
        sta tlen
        jmp DrawStr
.other  bne .knob
        lda #0                  ; the labels
        sta tcol
        STR MzSRun, 4
        lda #8
        sta tcol
        STR MzSNow, 4
        lda #16
        sta tcol
        STR MzSLast, 4
        rts
.knob   lda #KN_ROW
        sta trow
        cpx #5
        beq .right
        lda #0                  ; "< " and the knob's name
        sta tcol
        lda MZKNOB              ; 12 characters a name
        asl
        asl
        sta MZTMP
        asl
        adc MZTMP
        adc #<MzKNames
        sta tptr
        lda #>MzKNames
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr
.right  lda #12                 ; its value, and " > FIRE"
        sta tcol
        ldx MZKNOB
        lda MzKBase,x
        clc
        adc MZKV,x
        asl
        asl
        adc #<MzKVals
        sta tptr
        lda #>MzKVals
        adc #0
        sta tptr+1
        lda #4
        sta tlen
        jsr DrawStr
        STR MzSFire, 8
        rts

MzTBit  .byte 1, 2, 4, 8, 16, 32
MzTCol  .byte 4, 12, 20
MzTVar  .byte MZRUNS, MZSTEPS, MZLAST
MzKBase .byte 0, 3, 6, 8
MzSRun  .byte "RUN "
MzSNow  .byte "NOW "
MzSLast .byte "LAST"
MzSFire .byte " > FIRE "
MzKNames .byte "< EXPLORE   "
        .byte "< RATE      "
        .byte "< SPEED     "
        .byte "< MAZE      "
MzKVals .byte "  0%", " 10%", " 30%", "   1", " 1/2", " 1/4", "SLOW", "FAST", "   1", "   2"
MzHelp  .byte "     MOUSE IN A MAZE    "
        .byte "IT KNOWS NOTHING. EACH  "
        .byte "STEP IT LEARNS HOW GOOD "
        .byte "A MOVE WAS: THE GLOW.   "
        .byte "FIRE MOVES THE CHEESE.  "
        .byte "HOLD FIRE: THE KNOBS.   "
        .byte "FIRE TO START           "

        include "maze_tables.inc"
