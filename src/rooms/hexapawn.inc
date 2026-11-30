; Matchboxes: hexapawn against a machine that learns as Martin Gardner's
; did in 1962. A box for every position it can face, a position and its
; mirror image as one; a bead in it for every move it can make there. It
; draws a bead at random and makes that move. When it loses, the bead it
; played last is thrown away. A box with no beads left: it resigns.
; docs/rooms/matchboxes.md is the specification; sims/hexapawn_model.py the
; model this must match move for move.
;
; The board: square s = 3 * row + column, row 0 at the top. Its picture is
; 8 by 8 squares at map column 2c + 1 and row 2r + 1, with gaps between, in
; which a move is drawn as a short line. The boxes are on the right.

HX_EMPTY = 0
HX_WHITE = 1
HX_BLACK = 2
HX_HOLD  = 40                   ; frames fire is held to pause
HX_NEED  = 48                   ; timer ticks the longest step needs: 46.0 measured, plus 2

; The game's states.
HS_DRAW  = 0                    ; the picture from nothing: clear, then the boxes
HS_NEW   = 1                    ; a new game: the board
HS_WHITE = 2                    ; white to move
HS_BLACK = 3                    ; the console to move
HS_OVER  = 4                    ; the game is over

; Messages.
HM_YOU   = 0
HM_WHITE = 1
HM_IT    = 2
HM_ITW   = 3
HM_YOUW  = 4
HM_WHW   = 5
HM_RES   = 6
HM_FAST  = 7

; ---------------------------------------------------------------- start
        SUBROUTINE
HxInit  ldx #6                  ; every box full
        lda #SL_HXR
        jsr Far
        lda #0
        sta HXROOM
        sta HXDIRTY
        sta HXKNOB
        sta HXWHITE
        sta HXSPEED
        sta HXRUN
        sta HXHOLD
        sta HXGAME
        sta HXGAME+1
        sta HXLOST
        sta HXLOST+1
        lda #<$2600
        sta HXRNG
        lda #>$2600
        sta HXRNG+1
        lda #$FF
        sta cur
        rts

; HxForget: every box full again and the counts at nought: RESET. The
; knobs and the dice go on as they are.
HxForget
        ldx #6
        lda #SL_HXR
        jsr Far
        lda #0
        sta HXGAME
        sta HXGAME+1
        sta HXLOST
        sta HXLOST+1
; HxDraw: the picture from nothing, then a new game.
HxDraw  lda #HS_DRAW
        sta HXST
        lda #0
        sta HXK
        lda #$1F
        sta HXDIRTY
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
HxWork  ldx HXROOM
        bne .room
        cmp #0                  ; the help page, which this room draws itself
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta HXROOM
        sta HXRUN
        lda #4
        sta HXCUR
        jmp HxDraw
.help   lda HXDIRTY
        cmp #14
        bcs .hx
        TIME_LEFT TEXT_TICKS
        bcs .hgo
.hx     rts
.hgo    ldx #8                  ; half line HXDIRTY, from the rules' slice
        lda #SL_HXR
        jsr Far
        inc HXDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr HxInput
.sched  lda HXDIRTY             ; text first
        beq .step
        TIME_LEFT TEXT_TICKS
        bcc .out
        ldx #7
        lda #SL_HXR
        jsr Far
        jmp .sched
.step   lda HXRUN
        beq .out
        TIME_LEFT HX_NEED
        bcc .out
        jsr HxStep
        bcs .sched              ; carry set: more to do this frame
.out    rts


; HxStep: one step of the game. Carry set if another may follow at once,
; clear if it is waiting: for the timer, or for you.
        SUBROUTINE
HxStep  ldx HXST
        lda HxStHi,x
        pha
        lda HxStLo,x
        pha
        rts
HxStLo  .byte <(HxSDraw-1), <(HxSNew-1), <(HxSWhite-1), <(HxSBlack-1), <(HxSOver-1)
HxStHi  .byte >(HxSDraw-1), >(HxSNew-1), >(HxSWhite-1), >(HxSBlack-1), >(HxSOver-1)

; Clear the picture, a column a step; then each box's outline, in two
; halves; then its beads.
        SUBROUTINE
HxSDraw ldx HXK
        cpx #12
        bcs .box
        jsr ClearCol
        jmp .next
.box    txa
        sec
        sbc #12
        cmp #2*HX_BOXES
        bcs .beads
        lsr                     ; the box, and the half in the carry
        jsr HxOutline
        jmp .next
.beads  sbc #2*HX_BOXES
        cmp #HX_BOXES
        bcs .done
        tax
        lda HXBEAD,x
        ldy #0
        jsr HxBeads
.next   inc HXK
        sec
        rts
.done   lda #HS_NEW
        sta HXST
        lda #0
        sta HXK
        sec
        rts

; A new game: the board as it starts, then each square drawn.
        SUBROUTINE
HxSNew  ldx HXK
        bne .sq
        ldx #8
.b      lda HxStart,x
        sta HXB,x
        dex
        bpl .b
        lda #$FF
        sta HXLB
        sta HXSEL
        jsr HxCursor
        inc HXK
        sec
        rts
.sq     dex
        jsr HxSquare
        inc HXK
        lda HXK
        cmp #10
        bcc .x
        lda #HS_WHITE
        sta HXST
        lda #0
        sta HXK
        jsr HxDelay
        ldx #HM_YOU
        lda HXWHITE
        beq .m
        ldx #HM_WHITE
.m      jsr HxSay
.x      sec
        rts

HxStart .byte HX_BLACK, HX_BLACK, HX_BLACK, 0, 0, 0, HX_WHITE, HX_WHITE, HX_WHITE

; White to move. You, or the console for you: at random, or one of the best
; moves. Then the move made, its two squares drawn, and has white won?
        SUBROUTINE
HxSWhite
        ldx HXK
        bne .made
        lda HXWHITE
        bne .auto
        clc                     ; yours: HxTap moves on when you have chosen
        rts
.auto   lda HXT
        beq .go
        clc
        rts
.go     ldx #0                  ; at random, or one of the best
        lda #SL_HXR
        jsr Far
        lda #1
        sta HXK
        sec
        rts
.made   dex
        bne .sq2
        jsr HxMake              ; step 1: the move, and its first square
        ldx HXFR
        jsr HxSquare
        inc HXK
        sec
        rts
.sq2    dex
        bne .won
        ldx HXTO
        jsr HxSquare
        inc HXK
        sec
        rts
.won    ldx #4                  ; has white won?
        lda #SL_HXR
        jsr Far
        bcc .black
        ldx #HM_YOUW
        lda HXWHITE
        beq .m
        ldx #HM_WHW
.m      jsr HxSay
        lda #HX_WHITE
        sta HXWIN
        jmp HxOver
.black  lda #HS_BLACK
        sta HXST
        lda #0
        sta HXK
        ldx #HM_IT
        jsr HxSay
        sec
        rts

; The console to move. Step 0: its box. 1-4: the moves still in the box,
; drawn as lines. 5: wait, then draw a bead. 6-9: the other lines away.
; 10: wait, then its move. 11, 12: the squares. 13: has it won? At FAST,
; no lines and no waits.
        SUBROUTINE
HxSBlack
        ldx HXK
        bne .s1
        ldx #2                  ; step 0: its box, and its moves
        lda #SL_HXR
        jsr Far
        ldx HXBOX
        lda HXBEAD,x
        bne .play
        ldx #HM_RES             ; an empty box: it resigns
        jsr HxSay
        lda #HX_WHITE
        sta HXWIN
        jmp HxOver
.play   lda HXSPEED
        beq .slow
        lda #5
        sta HXK
        sec
        rts
.slow   ldy #1                  ; its box underlined
        jsr HxUnder
        inc HXK
        sec
        rts
.s1     cpx #5
        bcs .s5
        dex                     ; steps 1-4: the line for bead X, if it is in
        jsr .bead
        bcc .n1
        ldy #1
        jsr HxLine
.n1     inc HXK
        lda HXK
        cmp #5
        bne .c1
        lda #40
        sta HXT
.c1     sec
        rts
.s5     bne .s6
        lda HXT                 ; step 5: wait, then draw a bead
        beq .draw
        clc
        rts
.draw   ldx #3                  ; a bead drawn: HXPICK
        lda #SL_HXR
        jsr Far
        lda HXSPEED
        beq .w6
        lda #10
        sta HXK
        sec
        rts
.w6     inc HXK
        sec
        rts
.s6     cpx #10
        bcs .s10
        txa                     ; steps 6-9: the other lines away
        sec
        sbc #6
        tax
        cpx HXPICK
        beq .n6
        jsr .bead
        bcc .n6
        ldy #0
        jsr HxLine
.n6     inc HXK
        lda HXK
        cmp #10
        bne .c6
        lda #25
        sta HXT
.c6     sec
        rts
.s10    bne .s11
        lda HXT                 ; step 10: wait, then the move
        beq .move
        clc
        rts
.move   lda HXSPEED
        bne .fast
        ldx HXPICK
        ldy #0
        jsr HxLine
        ldy #0
        jsr HxUnder
.fast   lda HXBOX
        sta HXLB
        lda HXPICK
        sta HXLI
        asl
        tax
        ldy HXMV,x              ; the move, as the box keeps it,
        lda HXMV+1,x
        tax
        lda HXFLIP
        beq .nm
        lda HxMirror,y          ; and on the board
        tay
        lda HxMirror,x
        tax
.nm     sty HXFR
        stx HXTO
        jsr HxMake
        ldx HXFR
        jsr HxSquare
        inc HXK
        sec
        rts
.s11    cpx #11
        bne .s12
        ldx HXTO
        jsr HxSquare
        inc HXK
        sec
        rts
.s12    ldx #5                  ; has it won?
        lda #SL_HXR
        jsr Far
        bcc .white
        ldx #HM_ITW
        jsr HxSay
        lda #HX_BLACK
        sta HXWIN
        jmp HxOver
.white  lda #HS_WHITE
        sta HXST
        lda #0
        sta HXK
        jsr HxDelay
        ldx #HM_YOU
        lda HXWHITE
        beq .m
        ldx #HM_WHITE
.m      jsr HxSay
        sec
        rts
; .bead: carry set if move X is one of the box's and its bead is in.
.bead   cpx HXNM
        bcs .no
        ldy HXBOX
        lda HXBEAD,y
        and HxBit,x
        beq .no
        sec
        rts
.no     clc
        rts

; HxOver: the game is over. Counted; and if the console lost, the bead it
; played last is thrown away.
        SUBROUTINE
HxOver  lda #HS_OVER
        sta HXST
        lda #0
        sta HXK
        sed
        clc
        lda HXGAME
        adc #1
        sta HXGAME
        lda HXGAME+1
        adc #0
        sta HXGAME+1
        cld
        lda HXWIN
        cmp #HX_BLACK
        beq .won
        sed
        clc
        lda HXLOST
        adc #1
        sta HXLOST
        lda HXLOST+1
        adc #0
        sta HXLOST+1
        cld
        ldx HXLB
        bmi .won
        ldy HXLI                ; out goes the bead
        lda HxBit,y
        eor #$FF
        and HXBEAD,x
        sta HXBEAD,x
        lda HxBit,y
        ldy #1
        jsr HxBeads             ; undrawn
.won    lda #$06
        ora HXDIRTY
        sta HXDIRTY
        lda #90
        ldx HXSPEED
        beq .t
        lda #0
.t      sta HXT
        sec
        rts

; The game over: wait, then a new one.
        SUBROUTINE
HxSOver lda HXT
        beq .new
        clc
        rts
.new    lda #HS_NEW
        sta HXST
        lda #0
        sta HXK
        sec
        rts

; HxDelay: the frames before white moves, when the console plays it.
        SUBROUTINE
HxDelay lda #0
        ldx HXWHITE
        beq .t
        ldx HXSPEED
        bne .t
        lda #30
.t      sta HXT
        rts

; ---------------------------------------------------------------- the moves
; HxMake: make the move HXFR to HXTO on the board.
        SUBROUTINE
HxMake  ldx HXFR
        lda HXB,x
        ldy #HX_EMPTY
        sty HXB,x
        ldx HXTO
        sta HXB,x
        rts

HxMirror .byte 2, 1, 0, 5, 4, 3, 8, 7, 6
HxCol   .byte 0, 1, 2, 0, 1, 2, 0, 1, 2
HxRow   .byte 0, 0, 0, 1, 1, 1, 2, 2, 2
HxBit   .byte 1, 2, 4, 8


; ---------------------------------------------------------------- the picture
; HxSquare: square X drawn: faint if empty, checked for white (denser if it
; is the pawn chosen), solid for the console's.
        SUBROUTINE
HxSquare
        lda HXB,x
        tay
        lda HxShade,y
        cpx HXSEL
        bne .s
        lda #12
.s      pha
        lda HxRow,x
        asl
        tay
        iny
        lda HxCol,x
        asl
        tax
        inx
        pla
        jmp DrawCell
HxShade .byte 2, 7, 16

; HxLine: the line for move X of HXMV, drawn (Y = 1) or undrawn (Y = 0):
; eight dots across the gap between its two squares. Mirrored if the box
; keeps the mirror image.
        SUBROUTINE
HxLine  sty HXTMP+3
        txa
        asl
        tax
        lda HXMV,x
        ldy HXMV+1,x
        tax
        lda HXFLIP
        beq .nm
        lda HxMirror,x
        pha
        lda HxMirror,y
        tay
        pla
        tax
.nm     stx HXTMP               ; the upper square and the lower
        cpy HXTMP
        bcs .ok
        sty HXTMP
        tya
        stx HXTMP+1
        bcc .both
.ok     sty HXTMP+1
.both   ldx HXTMP
        lda HxRow,x             ; y: 16 row + 16
        asl
        asl
        asl
        asl
        clc
        adc #16
        sta HXTMP+2
        ldy HXTMP+1             ; x by where the lower square is
        lda HxCol,y
        sta HXTMP+4
        lda HxCol,x
        cmp HXTMP+4
        php
        asl
        asl
        asl
        asl
        plp
        beq .str
        bcs .lt
        adc #16                 ; lower to the right: from 16 c + 16, going right
        ldx #1
        bne .go
.lt     adc #6                  ; lower to the left: from 16 c + 7 (carry set), going left
        ldx #$FF
        bne .go
.str    adc #10                 ; straight: 16 c + 11 (carry set)
        ldx #0
.go     stx HXTMP+1             ; the step across
        sta HXTMP               ; x
        ldy #8
.dot    tya
        pha
        ldx HXTMP
        ldy HXTMP+2
        lda HXTMP+3
        beq .un
        jsr Plot
        jmp .on
.un     jsr Unplot
.on     clc
        lda HXTMP
        adc HXTMP+1
        sta HXTMP
        inc HXTMP+2
        pla
        tay
        dey
        bne .dot
        rts

; HxOutline: box A's outline, six by six dots: its top and bottom if the
; carry is clear, its sides if set.
        SUBROUTINE
HxOutline
        php
        jsr HxBoxAt             ; HXTMP, HXTMP+1: its top left
        lda #5
        sta HXTMP+2
        plp
        bcs .side
.tb     ldx HXTMP               ; top and bottom
        txa
        clc
        adc HXTMP+2
        tax
        ldy HXTMP+1
        jsr Plot
        lda HXTMP
        clc
        adc HXTMP+2
        tax
        lda HXTMP+1
        clc
        adc #5
        tay
        jsr Plot
        dec HXTMP+2
        bpl .tb
        rts
.side   ldx HXTMP               ; left and right
        lda HXTMP+1
        clc
        adc HXTMP+2
        tay
        jsr Plot
        lda HXTMP
        clc
        adc #5
        tax
        lda HXTMP+1
        clc
        adc HXTMP+2
        tay
        jsr Plot
        dec HXTMP+2
        bpl .side
        rts

; HxBeads: in box X, the beads whose bits are in A: drawn (Y = 0) or
; undrawn (Y = 1). A bead is a square of two by two dots.
        SUBROUTINE
HxBeads sta HXTMP+3
        sty HXTMP+2
        txa
        jsr HxBoxAt
        ldx #0
.b      lsr HXTMP+3
        bcc .nb
        stx HXTMP+5             ; the bead
        lda HXTMP
        clc
        adc HxBeadX,x
        sta HXTMP+4             ; its left
        lda #3
.d      pha                     ; its dots, 3 to 0
        and #1
        clc
        adc HXTMP+4
        tax
        pla
        pha
        lsr
        ldy HXTMP+5
        clc
        adc HxBeadY,y
        clc
        adc HXTMP+1
        tay
        lda HXTMP+2
        bne .un
        jsr Plot
        jmp .on
.un     jsr Unplot
.on     pla
        sec
        sbc #1
        bpl .d
        ldx HXTMP+5
.nb     inx
        cpx #4
        bne .b
        rts

HxBeadX .byte 1, 3, 1, 3
HxBeadY .byte 1, 1, 3, 3

; HxBoxAt: box A's top left into HXTMP (across) and HXTMP+1 (down).
        SUBROUTINE
HxBoxAt pha
        and #3
        tax
        lda HxBoxX,x
        sta HXTMP
        pla
        lsr
        lsr
        tax
        lda HxBoxY,x
        sta HXTMP+1
        rts
HxBoxX  .byte 56, 66, 76, 86
HxBoxY  .byte 4, 14, 24, 34, 44

; HxUnder: the console's box underlined (Y = 1), or not (Y = 0).
        SUBROUTINE
HxUnder sty HXTMP+3
        lda HXBOX
        jsr HxBoxAt
        lda HXTMP+1
        clc
        adc #7
        sta HXTMP+1
        ldy #5
.d      tya
        pha
        clc
        adc HXTMP
        tax
        ldy HXTMP+1
        lda HXTMP+3
        beq .un
        jsr Plot
        jmp .on
.un     jsr Unplot
.on     pla
        tay
        dey
        bpl .d
        rts

; HxCursor: the cursor on its square, when you play white.
        SUBROUTINE
HxCursor
        lda HXWHITE
        beq .on
        lda #$FF
        sta cur
        rts
.on     ldx HXCUR
        lda HxRow,x
        asl
        asl
        asl
        asl
        clc
        adc #11
        tay
        lda HxCol,x
        asl
        asl
        asl
        asl
        clc
        adc #11
        jmp SetCursor

; ---------------------------------------------------------------- the controls
; Playing: the stick moves the cursor a square a push; a tap of fire picks
; a pawn, then where it goes; fire held two thirds of a second pauses.
; Paused: left, right choose a knob; up, down change it, and a new game
; starts; fire goes on. RESET: every box full again, the counts at nought.
        SUBROUTINE
HxInput lda HXRUN               ; the waits count down while playing
        beq .ctl
        lda HXT
        beq .ctl
        dec HXT
.ctl    lda btnNew
        lsr
        bcc .nr
        jmp HxForget
.nr     lda btnNew              ; fire
        bpl .held
        ldx #1
        lda HXRUN
        bne .down
        stx HXRUN               ; paused: go on
        ldx #$FF
.down   stx HXHOLD
        jmp .stick
.held   lda btn
        bpl .up
        lda HXHOLD              ; down: long enough, and it pauses
        beq .stick
        cmp #$FF
        beq .stick
        inc HXHOLD
        cmp #HX_HOLD-1
        bcc .stick
        lda #0
        sta HXRUN
        lda #$FF
        sta HXHOLD
        bne .stick
.up     lda HXHOLD              ; let go: a tap
        ldx #0
        stx HXHOLD
        tax
        beq .stick
        inx
        beq .stick
        jmp HxTap
.stick  lda HXRUN
        beq .knobs
        lda HXWHITE             ; the cursor, when you play
        beq .cur
        rts
.cur
        lda joyNew
        and #$F0
        beq .x
        ldx HXCUR
        lda joyNew
        bpl .nri
        ldy HxCol,x
        cpy #2
        beq .nri
        inx
.nri    bit joyNew
        bvc .nle
        ldy HxCol,x
        beq .nle
        dex
.nle    lda joyNew
        and #$20
        beq .ndn
        ldy HxRow,x
        cpy #2
        beq .ndn
        inx
        inx
        inx
.ndn    lda joyNew
        and #$10
        beq .nup
        ldy HxRow,x
        beq .nup
        dex
        dex
        dex
.nup    stx HXCUR
        jmp HxCursor
.knobs  lda joyNew
        and #$C0
        beq .nk
        lda HXKNOB
        eor #1
        sta HXKNOB
        lda HXDIRTY
        ora #$18
        sta HXDIRTY
.nk     lda joyNew
        and #$30
        beq .x
        ldx HXKNOB
        and #$10
        bne .upk
        lda HXKV,x
        beq .x
        dec HXKV,x
        jmp .changed
.upk    lda HXKV,x
        cmp HxMax,x
        beq .x
        inc HXKV,x
.changed
        lda HXDIRTY
        ora #$18
        sta HXDIRTY
        lda HXST                ; a new game, unless the picture is still being drawn
        beq .x
        lda #HS_NEW
        sta HXST
        lda #0
        sta HXK
.x      rts

HxMax   .byte 2, 1

; HxTap: your turn: a pawn chosen, then where it goes. Game over: no wait.
        SUBROUTINE
HxTap   lda HXST
        cmp #HS_OVER
        bne .play
        lda #0
        sta HXT
        rts
.play   cmp #HS_WHITE
        bne .x
        lda HXWHITE
        bne .x
        lda HXK
        bne .x
        ldx HXSEL
        bmi .pick
        cpx HXCUR
        beq .drop
        ldx #1                  ; is it one of white's moves?
        lda #SL_HXR
        jsr Far
        lda HXNM
        asl
        sta HXTMP+4
        ldy #0
.m      cpy HXTMP+4
        bcs .drop
        lda HXMV,y
        cmp HXSEL
        bne .nm
        lda HXMV+1,y
        cmp HXCUR
        beq .found
.nm     iny
        iny
        bne .m
.found  lda HXSEL
        sta HXFR
        lda HXCUR
        sta HXTO
        lda #$FF
        sta HXSEL
        lda #1
        sta HXK
        rts
.drop   ldx HXSEL               ; not a move: the pawn put back
        lda #$FF
        sta HXSEL
        jmp HxSquare
.pick   ldx HXCUR               ; your pawn: chosen
        lda HXB,x
        cmp #HX_WHITE
        bne .x
        stx HXSEL
        jmp HxSquare
.x      rts

; HxSay: message X on the status line.
        SUBROUTINE
; Playing itself fast, the message stays PLAYING.
HxSay   lda HXSPEED
        beq .s
        lda HXWHITE
        beq .s
        ldx #HM_FAST
.s      cpx HXMSG
        beq .x
        stx HXMSG
        lda HXDIRTY
        ora #$01
        sta HXDIRTY
.x      rts

