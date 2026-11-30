; Matchboxes' rules, in a slice of their own: the moves, who has won, the
; mirror image, the boxes, white's choice when the console plays it, the
; dice, and the text, which DrawStr reads from this slice. HxFar, in the fixed slice, calls HrGo at the slice's start with
; X = the entry.

        SUBROUTINE
HrGo    lda HrLo,x
        pha
        lda HrHi,x
        tay
        pla
        sta HXTMP+4
        sty HXTMP+5
        jmp (HXTMP+4)
HrLo    .byte <HxAutoWhite, <HxWhiteMoves, <HxBlackTurn, <HxDrawBead, <HxWonW, <HxWonB, <HxFill, <HxText, <HxHelpHalf
HrHi    .byte >HxAutoWhite, >HxWhiteMoves, >HxBlackTurn, >HxDrawBead, >HxWonW, >HxWonB, >HxFill, >HxText, >HxHelpHalf

; HxAutoWhite: white's move when the console plays it, into HXFR and HXTO:
; at random, or one of the best.
        SUBROUTINE
HxAutoWhite
        jsr HxWhiteMoves
        lda HXWHITE
        cmp #2
        beq .best
        lda HXNM
        jsr HxBelow
        jmp .pick
.best   jsr HxBest
.pick   asl
        tax
        lda HXMV,x
        sta HXFR
        lda HXMV+1,x
        sta HXTO
        rts

; HxBlackTurn: the console's box for the board, and its moves there.
        SUBROUTINE
HxBlackTurn
        jsr HxCanon
        jsr HxFind
        lda #HX_BLACK
        jmp HxMoves

; HxDrawBead: a bead at random from the console's box: its move, in HXPICK.
        SUBROUTINE
HxDrawBead
        ldx HXBOX
        lda HXBEAD,x
        sta HXTMP
        ldy #0                  ; how many beads
        ldx #3
.cnt    lsr HXTMP
        bcc .nc
        iny
.nc     dex
        bpl .cnt
        tya
        jsr HxBelow
        sta HXTMP+1             ; the bead: the HXTMP+1-th in the box
        ldx HXBOX
        lda HXBEAD,x
        sta HXTMP
        ldx #0
.find   lsr HXTMP
        bcc .nf
        dec HXTMP+1
        bmi .got
.nf     inx
        bne .find
.got    stx HXPICK
        rts

; HxWonW, HxWonB: carry set if white, or the console, has just won.
HxWonW  lda #HX_WHITE
        jmp HxWon
HxWonB  lda #HX_BLACK
        jmp HxWon

; HxFill: every box full.
        SUBROUTINE
HxFill  ldx #HX_BOXES-1
.f      lda HxFull,x
        sta HXBEAD,x
        dex
        bpl .f
        rts

; HxWhiteMoves: white's moves on the board, into HXMV.
        SUBROUTINE
HxWhiteMoves
        ldx #8
.c      lda HXB,x
        sta HXC,x
        dex
        bpl .c
        lda #HX_WHITE
; HxMoves: side A's moves on HXC, into HXMV and HXNM: by the square moved
; from, then straight on, then taking to the left, then to the right.
HxMoves sta HXTMP               ; the side
        eor #3
        sta HXTMP+1             ; the other
        lda #0
        sta HXNM
        tay                     ; Y: where the next move goes in HXMV
        ldx #0
.sq     lda HXC,x
        cmp HXTMP
        bne .next
        stx HXTMP+2             ; from
        txa
        clc
        adc #3                  ; black goes down a row,
        ldx HXTMP
        cpx #HX_BLACK
        beq .dn
        sec
        sbc #6                  ; white up
.dn     cmp #9
        bcs .nx                 ; (off the board: below 0 is 250 and more)
        sta HXTMP+3             ; to
        tax
        lda HXC,x
        bne .take               ; straight on, if empty
        lda HXTMP+2
        ldx HXTMP+3
        jsr .add
.take   ldx HXTMP+2
        lda HrCol,x
        beq .right
        ldx HXTMP+3             ; to the left
        lda HXC-1,x
        cmp HXTMP+1
        bne .right
        dex
        lda HXTMP+2
        jsr .add
.right  ldx HXTMP+2
        lda HrCol,x
        cmp #2
        beq .nx
        ldx HXTMP+3
        lda HXC+1,x
        cmp HXTMP+1
        bne .nx
        inx
        lda HXTMP+2
        jsr .add
.nx     ldx HXTMP+2
.next   inx
        cpx #9
        bne .sq
        rts
.add    sta HXMV,y
        txa
        sta HXMV+1,y
        iny
        iny
        inc HXNM
        rts

; HxWon: carry set if side A has just won: a pawn on the far row, or the
; other side has no pawns, or no moves. Uses HXC and HXMV.
        SUBROUTINE
HxWon   sta HXTMP
        ldx #0                  ; the far row: 0-2 for white, 6-8 for black
        cmp #HX_WHITE
        beq .far
        ldx #6
.far    ldy #3
.f      lda HXB,x
        cmp HXTMP
        beq .yes
        inx
        dey
        bne .f
        ldx #8                  ; the other side's moves, on the board
.c      lda HXB,x
        sta HXC,x
        dex
        bpl .c
        lda HXTMP
        eor #3
        jsr HxMoves             ; (none if it has no pawns)
        lda HXNM
        beq .yes
        clc
        rts
.yes    sec
        rts

; HxCanon: the board as its box keeps it, into HXC: itself, or its mirror
; image if that is smaller, read square by square. HXFLIP: which.
        SUBROUTINE
HxCanon ldx #0
.c      ldy HrMirror,x
        lda HXB,y
        cmp HXB,x
        bne .diff
        inx
        cpx #9
        bne .c
.diff   lda #0                  ; carry clear: the mirror is smaller
        bcs .same
        lda #1
.same   sta HXFLIP
        ldx #8
.m      ldy HrMirror,x
        lda HXFLIP
        bne .mir
        txa
        tay
.mir    lda HXB,y
        sta HXC,x
        dex
        bpl .m
        rts

; HxFind: the box for HXC: its three bytes, two bits a square, looked up.
        SUBROUTINE
HxFind  lda #0
        sta HXTMP
        sta HXTMP+1
        sta HXTMP+2
        ldx #0
.sq     ldy #2
.sh     asl HXTMP+2
        rol HXTMP+1
        rol HXTMP
        dey
        bne .sh
        lda HXC,x
        ora HXTMP+2
        sta HXTMP+2
        inx
        cpx #9
        bne .sq
        ldy #6                  ; 18 bits to the top of 24
.s6     asl HXTMP+2
        rol HXTMP+1
        rol HXTMP
        dey
        bne .s6
        ldx #HX_BOXES-1
.k      lda HxKey0,x
        cmp HXTMP
        bne .nk
        lda HxKey1,x
        cmp HXTMP+1
        bne .nk
        lda HxKey2,x
        cmp HXTMP+2
        beq .got
.nk     dex
        bpl .k
.got    stx HXBOX
        rts

; HxBest: A = one of white's best moves here, chosen by the dice: the place
; in HXMV. HXC is the board, as HxWhiteMoves left it.
        SUBROUTINE
HxBest  jsr HxFind              ; HXTMP: the board's three bytes
        ldx #HX_WHITES-1
.k      lda HxWKey0,x
        cmp HXTMP
        bne .nk
        lda HxWKey1,x
        cmp HXTMP+1
        bne .nk
        lda HxWKey2,x
        cmp HXTMP+2
        beq .got
.nk     dex
        bpl .k
.got    lda HxGood,x
        sta HXTMP+3
        sta HXTMP
        ldy #0                  ; how many
        ldx #3
.cnt    lsr HXTMP
        bcc .nc
        iny
.nc     dex
        bpl .cnt
        tya
        jsr HxBelow
        sta HXTMP
        ldx #0
.find   lsr HXTMP+3
        bcc .nf
        dec HXTMP
        bmi .x
.nf     inx
        bne .find
.x      txa
        rts

HrMirror .byte 2, 1, 0, 5, 4, 3, 8, 7, 6
HrCol   .byte 0, 1, 2, 0, 1, 2, 0, 1, 2

; ---------------------------------------------------------------- the dice
; HxBelow: A = 0 to A - 1: a roll of Nearly English's dice times A, over 256.
        SUBROUTINE
HxBelow sta HXTMP+2
        ldx #8
.b      lsr HXRNG+1
        ror HXRNG
        bcc .n
        lda HXRNG+1
        eor #$B4
        sta HXRNG+1
.n      dex
        bne .b
        lda #0                  ; the roll times A, a byte at a time
        ldx HXTMP+2
        ldy #0
.m      clc
        adc HXRNG
        bcc .c
        iny
.c      dex
        bne .m
        tya
        rts


; ---------------------------------------------------------------- the text
;   YOUR MOVE  LOST  12/66
;   < WHITE      YOU > FIRE
; HxText: the lowest piece still to draw. 0: the message. 1: LOST. 2: the
; counts. 3, 4: the knob line's halves.
        SUBROUTINE
HxText  ldx #0
        lda HXDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda HxTBit,x
        eor #$FF
        and HXDIRTY
        sta HXDIRTY
        lda #ST_ROW
        sta trow
        txa
        bne .n0
        sta tcol                ; the message: ten characters from HxMsgs + 10 n
        lda HXMSG
        asl
        sta HXTMP
        asl
        asl
        adc HXTMP
        adc #<HxMsgs
        sta tptr
        lda #>HxMsgs
        adc #0
        sta tptr+1
        lda #10
        sta tlen
        jmp DrawStr
.n0     dex
        bne .n1
        lda #10
        sta tcol
        STR HxSLost, 6
        rts
.n1     dex
        beq .cnt
        jmp .n2
.cnt    lda #16                 ; lost: three digits and a stroke
        sta tcol
        lda HXLOST+1
        and #$0F
        ora #"0"
        sta HXTMP
        lda HXLOST
        lsr
        lsr
        lsr
        lsr
        ora #"0"
        sta HXTMP+1
        lda HXLOST
        and #$0F
        ora #"0"
        sta HXTMP+2
        lda #"/"
        sta HXTMP+3
        lda #" "
        ldx HXTMP
        cpx #"0"
        bne .l4
        sta HXTMP
        ldx HXTMP+1
        cpx #"0"
        bne .l4
        sta HXTMP+1
.l4     jsr .four
        lda HXGAME+1            ; games: four digits, to the left
        lsr
        lsr
        lsr
        lsr
        ora #"0"
        sta HXTMP
        lda HXGAME+1
        and #$0F
        ora #"0"
        sta HXTMP+1
        lda HXGAME
        lsr
        lsr
        lsr
        lsr
        ora #"0"
        sta HXTMP+2
        lda HXGAME
        and #$0F
        ora #"0"
        sta HXTMP+3
        ldx #0                  ; no leading noughts
.z      lda HXTMP
        cmp #"0"
        bne .four
        inx
        cpx #4
        beq .four
        lda HXTMP+1
        sta HXTMP
        lda HXTMP+2
        sta HXTMP+1
        lda HXTMP+3
        sta HXTMP+2
        lda #" "
        sta HXTMP+3
        bne .z
.four   lda #HXTMP
        sta tptr
        lda #0
        sta tptr+1
        lda #4
        sta tlen
        jmp DrawStr
.n2     lda #KN_ROW             ; the knob line, a half: WHITE by its value, or SPEED by its
        sta trow
        lda #0
        cpx #1
        bne .left
        lda #12
.left   sta tcol
        clc
        adc #<HxKnobs
        sta tptr
        lda #>HxKnobs
        adc #0
        sta tptr+1
        lda HXKNOB
        beq .w
        lda HXSPEED
        clc
        adc #3
        bne .line
.w      lda HXWHITE
.line   tax                     ; 24 characters a line
        beq .l0
.l      lda tptr
        clc
        adc #24
        sta tptr
        bcc .lc
        inc tptr+1
.lc     dex
        bne .l
.l0     lda #12
        sta tlen
        jmp DrawStr

HxTBit  .byte 1, 2, 4, 8, 16
HxSLost .byte " LOST "
HxMsgs  .byte "YOUR MOVE "
        .byte "WHITE     "
        .byte "ITS MOVE  "
        .byte "IT WINS   "
        .byte "YOU WIN   "
        .byte "WHITE WINS"
        .byte "IT RESIGNS"
        .byte "PLAYING   "
HxKnobs .byte "< WHITE      YOU > FIRE "
        .byte "< WHITE   RANDOM > FIRE "
        .byte "< WHITE     BEST > FIRE "
        .byte "< SPEED     SLOW > FIRE "
        .byte "< SPEED     FAST > FIRE "
HxHelp  .byte "       MATCHBOXES       "
        .byte "HEXAPAWN. IT KEEPS A BOX"
        .byte "OF BEADS, ONE A MOVE. IT"
        .byte "LOSES: OUT GOES A BEAD. "
        .byte "DOT AND FIRE: A PAWN AND"
        .byte "WHERE TO. HOLD: KNOBS   "
        .byte "FIRE TO START           "


; HxHelpHalf: half line HXDIRTY of the help page.
        SUBROUTINE
HxHelpHalf
        lda HXDIRTY
        lsr
        tax
        lda HxHRow,x
        sta trow
        lda #0
        bcc .hc
        lda #12
.hc     sta tcol
        lda HXDIRTY             ; 12 characters from HxHelp + 12 n
        asl
        asl
        sta HXTMP
        asl
        adc HXTMP
        adc #<HxHelp
        sta tptr
        lda #>HxHelp
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr

HxHRow  .byte 0, 16, 24, 32, 48, 56, 72


        include "hexapawn_tables.inc"
