; Flock: twelve birds, three rules each, and no leader.
; docs/rooms/flock.md is the specification; sims/flock_model.py the model
; this must match bird for bird. Craig Reynolds' rules of 1986.
;
; Scratch, free whenever no multiply or text is under way: t0, mb, and the
; low bytes of pSL, pSH, pDL, pDH (the multiply sets those itself each time).

NBIRDS          = 12
F_NEAR          = 4             ; closer than this each way, and they push apart
F_FEAR          = 12            ; the hawk is seen this far off
F_EDGE          = 12            ; this near an edge, a bird turns back
F_PNEAR         = 6             ; a post is seen this far off,
F_PPUSH         = 16            ; and pushes this hard: the hawk pushes 24
; Timer ticks each unit needs: its longest time measured with tools/run_lab.py, plus 2.
F_CLEAR_TICKS   = 16
F_MAKE_TICKS    = 22
FNeed   .byte 20, 20, 33, 19, 24    ; by FPH: looking, looking, steering and moving, counting, a post

; ---------------------------------------------------------------- start
        SUBROUTINE
FlockInit
        lda #0
        sta FST
        sta FDIRTY
        sta FKNOB
        sta FRUN
        sta FCLR
        sta FRNG                ; the dice start at $2600, as the model's do
        lda #$26
        sta FRNG+1
        lda #2
        sta FSEP
        sta FALI
        sta FCOH
        sta FHX                 ; the hawk waits in a corner
        sta FHY
        lda #1
        sta FSIGHT
        sta FSPEED
        lda #0
        sta FPOSTS
        rts

; FlockRestart: clear the picture, then twelve new birds from the dice.
        SUBROUTINE
FlockRestart
        lda #24
        sta FCLR
        lda #0
        sta FI
        sta FPH
        sta FSTEP
        lda #7
        sta FDIRTY
FlockCursor
        lda FHX
        ldy FHY
        jmp SetCursor

; ---------------------------------------------------------------- each frame
        SUBROUTINE
FlockWork
        ldx FST
        bne .room
        cmp #0                  ; the help page
        bne .help
        lda btnNew
        bpl .help
        lda #1                  ; fire: into the room, running
        sta FST
        sta FRUN
        jmp FlockRestart
.help   lda FDIRTY
        cmp #14
        bcs .out
        TIME_LEFT TEXT_TICKS
        bcc .out
        lda FDIRTY
        ldx #HELP_FLOCK
        jsr HelpStep
        inc FDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr FlockFrame          ; once a frame
.sched  lda FCLR                ; a new flock first, then text, then the birds' turns
        beq .text
        cmp #13
        bcc .make
        TIME_LEFT F_CLEAR_TICKS
        bcc .out
        dec FCLR
        lda FCLR
        sec
        sbc #12                 ; columns 11 down to 0
        tax
        jsr ClearCol
        jmp .sched
.make   TIME_LEFT F_MAKE_TICKS
        bcc .out
        jsr FlockMake
        jmp .sched
.text   lda FDIRTY
        beq .turn
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr FlockText
        jmp .sched
.turn   ldx FPH
        cpx #4                  ; (the posts are drawn even when it is paused)
        beq .go
        lda FRUN
        beq .out
.go     lda INTIM
        bmi .out
        cmp FNeed,x
        bcc .out
        jsr FlockUnit
        jmp .sched
.out    rts

; FlockFrame: the once-a-frame jobs.
        SUBROUTINE
FlockFrame
        lda #79                 ; the hawk is always on show
        sec
        sbc FHY
        sta cur
        lda frame               ; the count on screen, about once a second
        and #63
        bne .ctl
        lda FRUN
        beq .ctl
        lda FDIRTY
        ora #1
        sta FDIRTY
.ctl    lda btnNew
        bpl .nofire
        lda FRUN                ; fire: run or pause
        eor #1
        sta FRUN
        lda FDIRTY
        ora #6
        sta FDIRTY
.nofire lda btnNew
        and #$01                ; RESET: a new flock
        beq .noreset
        jmp FlockRestart
.noreset
        lda FRUN
        beq .paused
        lda joy                 ; running: the stick moves the hawk, a dot a frame
        bne .stick
        rts
.stick  bpl .nr                 ; bit 7: right
        lda FHX
        cmp #94
        bcs .nr
        inc FHX
.nr     bit joy
        bvc .nl                 ; bit 6: left
        lda FHX
        beq .nl
        dec FHX
.nl     lda joy
        and #$20                ; down
        beq .nd
        lda FHY
        cmp #63
        bcs .nd
        inc FHY
.nd     lda joy
        and #$10                ; up
        beq .nu
        lda FHY
        beq .nu
        dec FHY
.nu     jmp FlockCursor
.paused lda joyNew
        and #$C0                ; left or right: the next knob
        beq .noknob
        ldx FKNOB
        and #$80
        beq .left
        inx
        cpx #6
        bne .k
        ldx #0
        beq .k
.left   dex
        bpl .k
        ldx #5
.k      stx FKNOB
        lda FDIRTY
        ora #6
        sta FDIRTY
.noknob lda joyNew
        and #$30                ; up or down: change it. The birds carry on from where they are
        beq .done
        ldx FKNOB
        and #$10
        bne .up
        lda FKV,x
        beq .done
        dec FKV,x
        jmp .changed
.up     lda FKV,x
        cmp FKMax,x
        beq .done
        inc FKV,x
.changed
        lda FDIRTY
        ora #4
        sta FDIRTY
        lda FPH                 ; the bird whose turn it is looks again, with the knobs as they now are
        cmp #3
        bcs .mid
        lda #0
        sta FPH
.mid    cpx #5                  ; POSTS: rub them all out now, and draw those there are next.
        bne .done               ; The bird whose turn it is starts its turn again
        lda #$80
        sta pDH
        ldy #1
        jsr FPost
        ldy #0
        jsr FPost
        lda #0
        sta FJ
        lda #4
        sta FPH
.done   rts

; FlockMake: one step of a new flock: bird 12 - FCLR, at random, and drawn.
        SUBROUTINE
FlockMake
        lda #NBIRDS
        sec
        sbc FCLR
        sta FI                  ; (FI is put back to 0 when the last is made)
        jsr FRand
.mx     cmp #80                 ; column: 8 + the roll's remainder on dividing by 80
        bcc .x
        sbc #80
        bcs .mx
.x      adc #8                  ; (carry is clear)
        ldx FI
        sta FX,x
        jsr FRand
.my     cmp #48                 ; row: 8 + the remainder on dividing by 48
        bcc .y
        sbc #48
        bcs .my
.y      adc #8
        ldx FI
        sta FY,x
        lda #0
        sta FF,x
        jsr FRand
        and #31                 ; speeds: -16 to 15
        sec
        sbc #16
        ldx FI
        sta FVX,x
        jsr FRand
        and #31
        sec
        sbc #16
        ldx FI
        sta FVY,x
        lda #0
        sta pDH                 ; draw it
        jsr FMarks
        dec FCLR
        bne .more
        lda #0
        sta FI
        sta FJ
        lda #4                  ; all made: the posts next
        sta FPH
.more   rts

; FRand: eight steps of the shift register: a roll of 0-255 in A.
        SUBROUTINE
FRand   ldy #8
.s      lsr FRNG+1
        ror FRNG
        bcc .n
        lda FRNG+1
        eor #$B4
        sta FRNG+1
.n      dey
        bne .s
        lda FRNG
        rts

; ---------------------------------------------------------------- a bird's turn
; FlockUnit: the next unit of bird FI's turn. X = FPH.
        SUBROUTINE
FlockUnit
        cpx #2
        bcc FLook
        bne .count
        jmp FSteer
.count  cpx #3
        bne .posts
        jmp FCount
.posts  jmp FPosts

; Looking: six of the twelve birds a unit. Each one near enough to see adds to the sums.
        SUBROUTINE
FLook   txa
        bne .second
        sta FCX                 ; the first unit: nothing seen yet (A is 0)
        sta FCY
        sta FAX
        sta FAY
        sta FSX
        sta FSY
        sta FJ
.second ldx FSIGHT
        lda FSightTab,x
        sta pDL                 ; how far it sees
        lda #6
        sta t0
.j      ldy FJ
        ldx FI
        cpy FI
        bne .other
        jmp .next
.other  lda FX,y
        sec
        sbc FX,x
        sta mb                  ; how far across the other is
        bpl .px
        eor #$FF
        clc
        adc #1
.px     cmp pDL
        bcs .next               ; too far to see
        cmp #F_NEAR
        ror pSH                 ; (carry clear: near, across)
        lda FY,y
        sec
        sbc FY,x
        sta pSL                 ; how far down
        bpl .py
        eor #$FF
        clc
        adc #1
.py     cmp pDL
        bcs .next
        cmp #F_NEAR
        ror pSH                 ; pSH bits 7 and 6: not near, down and across
        clc
        lda FCX
        adc mb
        sta FCX
        clc
        lda FCY
        adc pSL
        sta FCY
        lda FVX,y               ; an eighth of how its speed differs from mine, rounded towards
        sec                     ; nought: rounding down pulls the whole flock up and to the left
        sbc FVX,x
        bpl .a1
        clc
        adc #7
.a1     cmp #$80
        ror
        cmp #$80
        ror
        cmp #$80
        ror
        clc
        adc FAX
        sta FAX
        lda FVY,y
        sec
        sbc FVY,x
        bpl .a2
        clc
        adc #7
.a2     cmp #$80
        ror
        cmp #$80
        ror
        cmp #$80
        ror
        clc
        adc FAY
        sta FAY
        lda pSH
        and #$C0
        bne .next               ; not too near
        sec
        lda FSX
        sbc mb
        sta FSX
        sec
        lda FSY
        sbc pSL
        sta FSY
.next   inc FJ
        dec t0
        beq .done
        jmp .j
.done   inc FPH
        rts

FSightTab .byte 5, 8, 11

; FSat: A + mb, held to a signed byte: past 127 is 127, past -128 is -127.
        SUBROUTINE
FSat    clc
        adc mb
        bvc .ok
        bmi .high
        lda #$81
        rts
.high   lda #$7F
.ok     rts

; FTimes: A + mb, Y times over, each held as FSat holds it.
        SUBROUTINE
FTimes  cpy #0
        beq .x
.l      jsr FSat
        dey
        bne .l
.x      rts

; FAXIS: one direction's steering, the same across and down.
; {1} the speed, {2} the neighbours' sum, {3} the speeds' sum, {4} the push,
; {5} the place, {6} the hawk's place, {7} how wide the picture is that way.
        MAC FAXIS
        lda {2}                 ; COHERE: a quarter of the way to the middle of those it sees,
        bpl .cp                 ; rounded towards nought
        clc
        adc #3
.cp     cmp #$80
        ror
        cmp #$80
        ror
        sta mb
        lda {1},x
        ldy FCOH
        jsr FTimes
        sta t0
        lda {3}                 ; ALIGN: towards their speed
        sta mb
        lda t0
        ldy FALI
        jsr FTimes
        sta t0
        lda {4}                 ; SEPARATE: four times the push, the push held to 31 either way
        bmi .neg
        cmp #32
        bcc .held
        lda #31
        bne .held
.neg    cmp #$E1
        bcs .held
        lda #$E1
.held   asl
        asl
        sta mb
        lda t0
        ldy FSEP
        jsr FTimes
        sta {1},x
        ENDM

; FEDGE: back from the edges. {1} the speed, {2} the place, {3} how wide.
        MAC FEDGE
        lda {2},x
        cmp #F_EDGE
        bcs .far
        lda #10
        bne .push
.far    cmp #{3}-F_EDGE
        bcc .none
        lda #$F6                ; -10
.push   sta mb
        lda {1},x
        jsr FSat
        sta {1},x
.none
        ENDM

; FTOP: hold a speed to the SPEED knob's most, either way. {1} the speed.
        MAC FTOP
        lda {1},x
        bmi .neg
        cmp FTopTab,y
        bcc .ok
        lda FTopTab,y
        bcs .ok
.neg    cmp FNegTab,y
        bcs .ok
        lda FNegTab,y
.ok     sta {1},x
        ENDM

; Steering and moving: the bird's old dots out, the three rules, the hawk,
; the edges, the move, and its new dots in.
        SUBROUTINE
FSteer  lda #$80
        sta pDH
        jsr FMarks              ; rub out where it was
        ldx FI
        FAXIS FVX, FCX, FAX, FSX
        FAXIS FVY, FCY, FAY, FSY
        lda FHX                 ; away from the hawk
        sta pDL
        lda FHY
        sta pDH
        lda #24
        sta pSL+1
        lda #F_FEAR
        jsr FAway
        ldy FPOSTS              ; and from each post, less hard
.post   dey
        bmi .noposts
        sty pSH+1
        lda FPostX,y
        sta pDL
        lda FPostY,y
        sta pDH
        lda #F_PPUSH
        sta pSL+1
        lda #F_PNEAR
        jsr FAway
        ldy pSH+1
        jmp .post
.noposts
        FEDGE FVX, FX, 96
        FEDGE FVY, FY, 64
        ldy FSPEED
        FTOP FVX
        FTOP FVY
        lda FVX,x               ; a bird never hovers: under 6 both ways, and it speeds up
        clc
        adc #5
        cmp #11
        bcs .moving
        lda FVY,x
        clc
        adc #5
        cmp #11
        bcs .moving
        asl FVY,x
        lda FVX,x
        bmi .back
        asl
        ora #1                  ; twice, and one more
        bne .hov
.back   asl
        sec
        sbc #1
.hov    sta FVX,x
.moving
        lda FVX,x               ; across: the speed in sixteenths is 16 x a whole part and a fraction
        asl
        asl
        asl
        asl
        sta mb                  ; the fraction, in the high nybble
        lda FVX,x
        cmp #$80
        ror
        cmp #$80
        ror
        cmp #$80
        ror
        cmp #$80
        ror
        sta pSL                 ; the whole part
        lda FF,x
        and #$F0
        clc
        adc mb
        sta pSH
        lda FX,x
        adc pSL
        cmp #96
        bcs .wallx
        sta FX,x
        lda FF,x
        and #$0F
        ora pSH
        sta FF,x
        jmp .down
.wallx  lda #0                  ; a wall: stay, and turn back
        sec
        sbc FVX,x
        sta FVX,x
.down   lda FVY,x
        asl
        asl
        asl
        asl
        sta mb
        lda FVY,x
        cmp #$80
        ror
        cmp #$80
        ror
        cmp #$80
        ror
        cmp #$80
        ror
        sta pSL
        lda FF,x
        asl
        asl
        asl
        asl
        clc
        adc mb
        sta pSH
        lda FY,x
        adc pSL
        cmp #64
        bcs .wally
        sta FY,x
        lda pSH
        lsr
        lsr
        lsr
        lsr
        sta pSH
        lda FF,x
        and #$F0
        ora pSH
        sta FF,x
        jmp .draw
.wally  lda #0
        sec
        sbc FVY,x
        sta FVY,x
.draw   lda #0
        sta pDH
        jsr FMarks              ; and draw where it is now
        lda #0
        sta FPH
        inc FI
        lda FI
        cmp #NBIRDS
        bne .x
        lda #0                  ; a round is over: count who flies the flock's way
        sta FI
        lda #3
        sta FPH
.x      rts

FTopTab .byte 20, 28, 36
FNegTab .byte $EC, $E4, $DC     ; -20, -28, -36

; FMarks: bird FI's dots: its head, and a tail behind it if it is moving
; half a dot a turn that way and the tail is in the picture.
; pDH bit 7: clear to draw them, set to rub them out.
        SUBROUTINE
FMarks  ldx FI
        ldy FY,x
        lda FX,x
        tax
        jsr .op
        ldx FI
        lda FX,x
        sta mb                  ; the tail's column
        lda FVX,x
        clc
        adc #7
        cmp #15
        bcc .ydir               ; under half a dot a turn: no step
        lda FVX,x
        bmi .xneg
        dec mb
        jmp .ydir
.xneg   inc mb
.ydir   lda FY,x
        sta t0                  ; the tail's row
        lda FVY,x
        clc
        adc #7
        cmp #15
        bcc .have
        lda FVY,x
        bmi .yneg
        dec t0
        jmp .have
.yneg   inc t0
.have   lda mb
        cmp FX,x
        bne .tail
        lda t0
        cmp FY,x
        beq .none               ; the tail is the head: nothing to add
.tail   lda mb
        cmp #96
        bcs .none
        lda t0
        cmp #64
        bcs .none
        tay
        ldx mb
.op     bit pDH
        bmi .rub
        jmp Plot
.rub    jmp Unplot
.none   rts

; Counting: how many birds fly the way the whole flock does, across and down.
        SUBROUTINE
FCount  lda #0
        sta mb                  ; the speeds across added up: mb, pSL
        sta pSL
        sta t0                  ; and down: t0, pSH
        sta pSH
        ldx #NBIRDS-1
.sum    clc
        lda FVX,x
        adc mb
        sta mb
        lda #0
        ldy FVX,x
        bpl .px
        lda #$FF
.px     adc pSL
        sta pSL
        clc
        lda FVY,x
        adc t0
        sta t0
        lda #0
        ldy FVY,x
        bpl .py
        lda #$FF
.py     adc pSH
        sta pSH
        dex
        bpl .sum
        ldy #0
        ldx #NBIRDS-1
.c      lda FVX,x
        eor pSL
        bmi .no                 ; the other way across
        lda FVY,x
        eor pSH
        bmi .no
        iny
.no     dex
        bpl .c
        sty FSTEP
        lda #0                  ; the posts are drawn again each round, in case a bird crossed one
        sta FJ
        lda #4
        sta FPH
        rts

; FAway: bird X turns from the place at column pDL, row pDH, if it is
; within A dots of it both ways: by the push in pSL+1, away from it. A place
; level with the bird, or straight above or below, counts as to its right or
; below it.
        SUBROUTINE
FAway   sta t0
        lda pDL
        sec
        sbc FX,x
        sta pSL
        bpl .ax
        eor #$FF
        clc
        adc #1
.ax     cmp t0
        bcs .no
        lda pDH
        sec
        sbc FY,x
        sta pSH
        bpl .ay
        eor #$FF
        clc
        adc #1
.ay     cmp t0
        bcs .no
        lda pSL+1
        ldy pSL
        bmi .p1
        eor #$FF
        clc
        adc #1
.p1     sta mb
        lda FVX,x
        jsr FSat
        sta FVX,x
        lda pSL+1
        ldy pSH
        bmi .p2
        eor #$FF
        clc
        adc #1
.p2     sta mb
        lda FVY,x
        jsr FSat
        sta FVY,x
.no     rts

; FPosts: draw the posts there are. FPost: post Y's nine dots, drawn, or
; rubbed out if pDH bit 7 is set.
        SUBROUTINE
FPosts  lda #0                  ; one post a unit: FJ counts them
        sta pDH
        ldy FJ
        cpy FPOSTS
        bcc .one
        sta FPH                 ; (A is 0) all drawn: the birds' turns again
        rts
.one    inc FJ
FPost   sty pSH+1
        lda #8
        sta pSL+1
.d      ldy pSH+1
        ldx pSL+1
        lda FPostY,y
        clc
        adc FOffY,x
        pha
        lda FPostX,y
        clc
        adc FOffX,x
        tax
        pla
        tay
        bit pDH
        bmi .rub
        jsr Plot
        jmp .n
.rub    jsr Unplot
.n      dec pSL+1
        bpl .d
.x      rts

FPostX  .byte 32, 64
FPostY  .byte 24, 40
FOffX   .byte $FF, 0, 1, $FF, 0, 1, $FF, 0, 1
FOffY   .byte $FF, $FF, $FF, 0, 0, 0, 1, 1, 1

; ---------------------------------------------------------------- the text
; Each half line is one unit. FDIRTY bit 0: the count. 1 and 2: the knob line.
        SUBROUTINE
FlockText
        lda #0
        sta tcol
        lda FDIRTY
        lsr
        bcc .knob
        lda FDIRTY              ; "IN STEP 11"
        and #$FE
        sta FDIRTY
        lda #ST_ROW
        sta trow
        ldx #0
        jsr FStr
        lda FSTEP               ; 0-12 as two characters
        ldx #" "
        cmp #10
        bcc .units
        sbc #10
        ldx #"1"
.units  ora #"0"
        sta pDL+1               ; (scratch: the two characters)
        stx pDL
        lda #pDL
        sta tptr
        lda #0
        sta tptr+1
        lda #2
        sta tlen
        jmp DrawStr
.knob   ldy #KN_ROW
        sty trow
        lsr
        bcc .right
        lda FDIRTY              ; the knob line, left
        and #$FD
        sta FDIRTY
        lda FRUN
        beq .kl
        ldx #1
        jmp FStr
.kl     ldx #3
        jsr FStr
        ldx FKNOB
        lda FNameLo,x
        sta tptr
        lda #>FN0
        sta tptr+1
        lda #10
        sta tlen
        jmp DrawStr
.right  lda FDIRTY              ; the knob line, right
        and #$FB
        sta FDIRTY
        lda #12
        sta tcol
        lda FRUN
        beq .kr
        ldx #2
        jmp FStr
.kr     ldx FKNOB
        lda FKV,x
        asl
        asl
        clc
        adc FValBase,x
        clc
        adc #<FVals
        sta tptr
        lda #>FVals
        adc #0
        sta tptr+1
        lda #4
        sta tlen
        jsr DrawStr
        ldx #4
; FStr: draw string number X at tcol, trow.
FStr    lda FStrLo,x
        sta tptr
        lda FStrHi,x
        sta tptr+1
        lda FStrLen,x
        sta tlen
        jmp DrawStr

; ---------------------------------------------------------------- tables
FStrLo  .byte <FSStep, <FSRun, <FSRun2, <FSLeft, <FSEnd
FStrHi  .byte >FSStep, >FSRun, >FSRun2, >FSLeft, >FSEnd
FStrLen .byte 8, 12, 12, 2, 8
FSStep  .byte "IN STEP "
FSRun   .byte "STICK MOVES "
FSRun2  .byte "THE HAWK    "
FSLeft  .byte "< "
FSEnd   .byte " > FIRE "
FKMax   .byte 3, 3, 3, 2, 2, 2
FValBase .byte 0, 0, 0, 16, 28, 0
FVals   .byte "   0", "   1", "   2", "   3"
        .byte "NEAR", " MID", " FAR"
        .byte "SLOW", " MID", "FAST"
FNameLo .byte <FN0, <FN1, <FN2, <FN3, <FN4, <FN5
FN0     .byte "SEPARATE  "
FN1     .byte "ALIGN     "
FN2     .byte "COHERE    "
FN3     .byte "SIGHT     "
FN4     .byte "SPEED     "
FN5     .byte "POSTS     "
        IF >FN0 != >FN5
            ECHO "the Flock's knob names must share a page"
            ERR
        ENDIF
