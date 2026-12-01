; Breeding: Dawkins' biomorphs, bred by the player.
; docs/rooms/breeding.md is the specification; sims/breed_model.py the model.
;
; Nine creatures in a 3 by 3 grid, each drawn from nine genes kept in the
; rooms' RAM, page 0, at 9 cell + gene. The middle one is the parent. Its
; eight children each have one gene changed by one, at random, and must
; fit their cells. Fire on one makes it the parent of eight more.
;
; A creature is drawn twice over: a walk of its lines to find its box, then
; the same walk again drawing each line, a dot a unit, and its mirror.

BRJ_CLEAR = 0                   ; the picture cleared, a column a unit
BRJ_MUT   = 1                   ; a child: a roll, and one gene changed
BRJ_BOX   = 2                   ; the creature's box, 4 lines a unit
BRJ_DRAW  = 3                   ; its lines, a dot a unit
BRJ_IDLE  = 4
BR_TEXT = 28                    ; a step of a line of text: 26.0 at most, measured
BR_MARKS = 17                   ; a corner of the marks: 15.0 at most, measured
BR_ORIGIN = 64                  ; the box is found about (64, 64)

BrNeed  .byte 20, 10, 22, 8, 0  ; each job's longest, measured 2026-12-01, plus 2

        SUBROUTINE
BrInit  lda #0
        sta BRROOM
        sta BRDIRTY
        sta BRBUILT
        lda #<BR_SEED
        sta BRRNG
        lda #>BR_SEED
        sta BRRNG+1
        lda #BRJ_IDLE
        sta BRJOB
        rts

; BrAgain: RESET, and the start: the first creature, and its brood.
        SUBROUTINE
BrAgain ldx #8
.g      lda BrStart,x
        sta BRG,x
        dex
        bpl .g
        lda #0
        sta BRGEN
        jmp BrBrood

        SUBROUTINE
BrWork  ldx BRROOM
        bne .room
        cmp #0
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta BRROOM
        jmp BrAgain
.help   lda BRDIRTY             ; the help page, a half line a unit
        cmp #20
        bcs .out
        TIME_LEFT BR_TEXT
        bcc .out
        lda BRDIRTY
        and #$FE
        asl
        asl
        sta trow
        lda BRDIRTY
        and #1
        beq .hc
        lda #12
.hc     sta tcol
        lda BRDIRTY             ; 12 characters from BrHelp + 12 n
        asl
        asl
        sta BRTMP
        asl
        adc BRTMP
        adc #<BrHelp
        sta tptr
        lda #>BrHelp
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jsr DrawStr
        inc BRDIRTY
        jmp .help
.out    rts
.room   cmp #0
        bne .sched
        jsr BrInput
.sched  ldx BRJOB               ; the work first; the marks and text only when idle
        cpx #BRJ_IDLE
        beq .idle
        lda INTIM
        bmi .out
        cmp BrNeed,x
        bcc .out
        jsr .call
        jmp .sched
.call   lda BrJobHi,x
        pha
        lda BrJobLo,x
        pha
        rts
.idle   lda BRMARK
        cmp BRCELL
        beq .text
        TIME_LEFT BR_MARKS
        bcc .out
        jsr BrMarks
        jmp .sched
.text   lda BRDIRTY
        ora BRBUILT
        beq .out
        TIME_LEFT BR_TEXT
        bcc .out
        jsr BrText
        jmp .sched

BrJobLo .byte <(BrClear-1), <(BrMut-1), <(BrBox-1), <(BrDraw-1)
BrJobHi .byte >(BrClear-1), >(BrMut-1), >(BrBox-1), >(BrDraw-1)

; ------------------------------------------------------------ the controls
; The stick: a cell. Fire, between broods: that one is the parent. RESET:
; the first creature again.
        SUBROUTINE
BrInput lda btnNew
        lsr
        bcc .nr
        jmp BrAgain
.nr     lda BRCELL
        sta BRTMP
        ldx #0                  ; X: the cell's column, Y its row
        ldy #0
.c      cmp #3
        bcc .cy
        sbc #3
        iny
        bne .c
.cy     tax
        lda joyNew
        bpl .nr2
        cpx #2
        bcs .nr2
        inx                     ; right
.nr2    asl
        bpl .nl
        cpx #0
        beq .nl
        dex                     ; left
.nl     asl
        bpl .nd
        cpy #2
        bcs .nd
        iny                     ; down
.nd     asl
        bpl .nu
        cpy #0
        beq .nu
        dey                     ; up
.nu     txa                     ; 3 row + column
        clc
        adc BrThree,y
        sta BRCELL
        cmp BRTMP
        beq .fire
        lda BRDIRTY             ; the genes' line again
        ora #1
        sta BRDIRTY
        lda #0
        sta BRBUILT
.fire   lda btnNew
        bpl .out
        lda BRJOB
        cmp #BRJ_IDLE
        bne .out
        lda BRGEN               ; a pick: one more generation, to 99
        cmp #99
        bcs .p
        inc BRGEN
.p      lda BRCELL              ; its genes in hand
        tax
        lda BrNine,x
        sta BRTMP
        ldx #8
.r      stx BRTMP+1
        txa
        clc
        adc BRTMP
        tay
        ldx #0
        jsr RamRd
        ldx BRTMP+1
        sta BRG,x
        dex
        bpl .r
BrBrood ldx #MIDDLE_CELL        ; BRG is the parent: to the middle, and clear
        stx BRCELL
        jsr BrKeep
        lda #0
        sta BRK
        sta BRDIRTY
        sta BRBUILT
        lda #$FF
        sta BRMARK
        lda #BRJ_CLEAR
        sta BRJOB
.out    rts

; BrKeep: BRG to the RAM of cell X.
        SUBROUTINE
BrKeep  lda BrNine,x
        sta BRTMP
        ldx #8
.w      stx BRTMP+1
        txa
        clc
        adc BRTMP
        tay
        lda BRG,x
        ldx #0
        jsr RamWr
        ldx BRTMP+1
        dex
        bpl .w
        rts

; ------------------------------------------------------------ the jobs
; BrClear: a column of the picture; after the last, the parent's box.
        SUBROUTINE
BrClear ldx BRK
        jsr ClearCol
        inc BRK
        lda BRK
        cmp #12
        bne .out
        lda #0
        sta BRAT
        lda #$FF                ; the parent: no gene changed
        sta BRJ
        jsr BrBox0
.out    rts

; BrMut: a roll for the next child: a gene (its low 4 bits, under 9) and
; up or down (bit 4). In range, its box next; if not, another roll.
        SUBROUTINE
BrMut   jsr BrRoll
        sta BRTMP
        and #15
        cmp #9
        bcs .out
        tax
        stx BRJ
        lda BRG,x
        sta BROLD
        lda BRTMP
        and #16
        beq .dn
        inc BRG,x
        jmp .chk
.dn     dec BRG,x
.chk    lda BRG,x
        cpx #8
        beq .depth
        clc                     ; a gene: -3 to 3
        adc #3
        cmp #7
        bcs .bad
        bcc .ok
.depth  sec                     ; the depth: 1 to 6
        sbc #1
        cmp #6
        bcs .bad
.ok     jmp BrBox0
.bad    lda BROLD
        sta BRG,x
.out    rts

; BrRoll: eight steps of the shift register: a roll of 0-255 in A.
        SUBROUTINE
BrRoll  ldy #8
.s      lsr BRRNG+1
        ror BRRNG
        bcc .n
        lda BRRNG+1
        eor #$B4
        sta BRRNG+1
.n      dey
        bne .s
        lda BRRNG
        rts

; BrBox0: the steps of BRG's eight directions, and a walk from (64, 64)
; for its box.
        SUBROUTINE
BrBox0  lda #0
        sta BRDX
        sta BRDX+4
        ldx #0                  ; DX: 0, g0, g1, g2, 0, -g2, -g1, -g0
        ldy #7
.x      lda BRG,x
        sta BRDX+1,x
        eor #$FF
        clc
        adc #1
        sta BRDX,y
        dey
        inx
        cpx #3
        bne .x
        lda BRG+3               ; DY: g3, g4, g5, g6, g7, g6, g5, g4
        sta BRDY
        lda BRG+7
        sta BRDY+4
        ldx #0
        ldy #7
.y      lda BRG+4,x
        sta BRDY+1,x
        sta BRDY,y
        dey
        inx
        cpx #3
        bne .y
        lda #BR_ORIGIN
        sta BRXLO
        sta BRXHI
        sta BRYLO
        sta BRYHI
        ldx #BR_ORIGIN
        ldy #BR_ORIGIN
        jsr BrWalk0
        lda #BRJ_BOX
        sta BRJOB
        rts

; BrWalk0: a walk of the creature's lines from the root (X, Y).
        SUBROUTINE
BrWalk0 stx BRSX
        sty BRSY
        lda #0
        sta BRWS
        sta BRINSEG
        rts

; BrBox: 4 more lines' ends into the box. At the walk's end: if the
; creature fits, kept and drawn; if not, the gene back, and another roll.
        SUBROUTINE
BrBox   lda #4
        sta BRTMP+1
.s      jsr BrSeg
        bcs .end
        lda BRX1
        cmp BRXLO
        bcs .a
        sta BRXLO
.a      cmp BRXHI
        bcc .b
        sta BRXHI
.b      lda BRY1
        cmp BRYLO
        bcs .c
        sta BRYLO
.c      cmp BRYHI
        bcc .d
        sta BRYHI
.d      dec BRTMP+1
        bne .s
        rts
.end    lda BRXHI               ; 14 across either side, 19 rows
        sec
        sbc #BR_ORIGIN
        cmp #15
        bcs .no
        lda #BR_ORIGIN
        sec
        sbc BRXLO
        cmp #15
        bcs .no
        lda BRYHI
        sec
        sbc BRYLO
        cmp #19
        bcc .fits
.no     ldx BRJ
        lda BROLD
        sta BRG,x
        lda #BRJ_MUT
        sta BRJOB
        rts
.fits   sta BRTMP+2             ; its height - 1
        ldy BRAT
        ldx BrOrder,y
        jsr BrKeep
        ldy BRAT                ; the root: the trunk in the cell's middle,
        ldx BrOrder,y
        lda BrCX,x
        asl
        sta BRCX2
        lda #18                 ; the spare rows halved, from the cell's top
        sec
        sbc BRTMP+2
        lsr
        clc
        adc BrTop,x
        adc #1+BR_ORIGIN
        sec
        sbc BRYLO
        tay
        lda BrCX,x
        tax
        jsr BrWalk0
        lda #BRJ_DRAW
        sta BRJOB
        rts

; BrDraw: the next line's start, or a dot of the line in hand and its
; mirror. At the walk's end, the next of the brood.
        SUBROUTINE
BrDraw  lda BRINSEG
        bne BrDot
        jsr BrSeg
        bcs .done
        ldx #1                  ; Bresenham's: sizes, ways, the error
        lda BRX1
        sec
        sbc BRX0
        bcs .px
        eor #$FF
        adc #1
        ldx #$FF
.px     sta BRAX
        stx BRSXS
        ldx #1
        lda BRY1
        sec
        sbc BRY0
        bcs .py
        eor #$FF
        adc #1
        ldx #$FF
.py     sta BRAY
        stx BRSYS
        lda BRAX
        sec
        sbc BRAY
        sta BRE
        lda #1
        sta BRINSEG
        rts
.done   ldx BRJ                 ; the parent's genes again
        bmi .next
        lda BROLD
        sta BRG,x
.next   inc BRAT
        lda BRAT
        cmp #9
        beq .all
        lda #BRJ_MUT
        sta BRJOB
        rts
.all    lda #0
        sta BRK                 ; for the marks
        lda #3                  ; both lines of text
        sta BRDIRTY
        lda #0
        sta BRBUILT
        lda #BRJ_IDLE
        sta BRJOB
        rts

; BrDot: the dot at (BRX0, BRY0) and its mirror, then a step along.
        SUBROUTINE
BrDot   ldx BRX0
        ldy BRY0
        jsr Plot
        lda BRCX2
        sec
        sbc BRX0
        cmp BRX0
        beq .m
        tax
        ldy BRY0
        jsr Plot
.m      lda BRX0
        cmp BRX1
        bne .step
        lda BRY0
        cmp BRY1
        bne .step
        lda #0                  ; the line's end
        sta BRINSEG
        rts
.step   lda BRE                 ; e2 = 2e
        asl
        sta BRTMP
        clc                     ; e2 >= -AY: across
        adc BRAY
        bmi .nx
        lda BRE
        sec
        sbc BRAY
        sta BRE
        lda BRX0
        clc
        adc BRSXS
        sta BRX0
.nx     lda BRAX                ; e2 <= AX: down
        sec
        sbc BRTMP
        bmi .ny
        lda BRE
        clc
        adc BRAX
        sta BRE
        lda BRY0
        clc
        adc BRSYS
        sta BRY0
.ny     rts

; BrSeg: the walk's next line, from (BRX0, BRY0) to (BRX1, BRY1); carry
; set when there are no more. The trunk, then one side's branches, each
; line's first branch (its direction - 1) before its second (+ 1).
        SUBROUTINE
BrSeg   lda BRWS
        cmp #2
        bne .go
        sec
        rts
.go     cmp #0
        bne .branch
        lda BRSX                ; the trunk: direction 0, the depth long
        sta BRX0
        lda BRSY
        sta BRY0
        ldx #0
        lda BRG+8
        jsr BrEnd
        lda #2
        ldx BRG+8
        dex
        beq .ws
        lda BRX1                ; its first branch: level 1, direction 7
        sta BRSX+1
        lda BRY1
        sta BRSY+1
        lda #7
        sta BRSK+1
        lda #0
        sta BRSIDE
        lda #1
        sta BRLEV
.ws     sta BRWS
        clc
        rts
.branch ldx BRLEV
        lda BRSX,x
        sta BRX0
        lda BRSY,x
        sta BRY0
        lda BRG+8
        sec
        sbc BRLEV
        sta BRL
        lda BRSK,x
        tax
        lda BRL
        jsr BrEnd
        lda BRL
        cmp #2
        bcc .back
        ldx BRLEV               ; down, to its first branch
        lda BRSK,x
        inx
        stx BRLEV
        sec
        sbc #1
        and #7
        sta BRSK,x
        lda BRX1
        sta BRSX,x
        lda BRY1
        sta BRSY,x
        lda BitMask,x
        eor #$FF
        and BRSIDE
        sta BRSIDE
        clc
        rts
.back   ldx BRLEV               ; up, to the nearest second branch not done
.b      cpx #2
        bcc .done
        lda BitMask,x
        and BRSIDE
        beq .second
        dex
        jmp .b
.second lda BitMask,x
        ora BRSIDE
        sta BRSIDE
        lda BRSK,x
        clc
        adc #2
        and #7
        sta BRSK,x
        stx BRLEV
        clc
        rts
.done   lda #2
        sta BRWS
        clc
        rts

; BrEnd: (BRX1, BRY1) = (BRX0, BRY0) + A times direction X's steps.
        SUBROUTINE
BrEnd   sta BRTMP
        tay
        lda #0
.x      clc
        adc BRDX,x
        dey
        bne .x
        clc
        adc BRX0
        sta BRX1
        ldy BRTMP
        lda #0
.y      clc
        adc BRDY,x
        dey
        bne .y
        clc
        adc BRY0
        sta BRY1
        rts

; ------------------------------------------------------------ the marks
; BrMarks: a corner of the marks round BRMARK out, or, if none, round
; BRCELL in. BRK counts the corners; BRMTO is the cell they are round.
        SUBROUTINE
BrMarks lda BRK
        bne .go
        lda BRMARK
        bpl .to
        lda BRCELL
.to     sta BRMTO
.go     ldx BRMTO
        lda BrCX,x              ; the cell's corner: (CX - 16, top)
        sec
        sbc #16
        sta BRTMP
        lda BrTop,x
        sta BRTMP+1
        lda BRK                 ; dots 5 k to 5 k + 4
        asl
        asl
        adc BRK
        tax
        adc #5
        sta BRTMP+2
.d      stx BRL
        lda BrMkX,x
        clc
        adc BRTMP
        pha
        lda BrMkY,x
        clc
        adc BRTMP+1
        tay
        pla
        tax
        jsr FlipDot
        ldx BRL
        inx
        cpx BRTMP+2
        bne .d
        inc BRK
        lda BRK
        cmp #4
        bne .out
        lda #0
        sta BRK
        lda BRMARK              ; out, or in
        bmi .in
        lda #$FF
        sta BRMARK
        rts
.in     lda BRMTO
        sta BRMARK
.out    rts

BrMkX   .byte 0, 1, 2, 0, 0, 31, 30, 29, 31, 31, 0, 1, 2, 0, 0, 31, 30, 29, 31, 31
BrMkY   .byte 0, 0, 0, 1, 2, 0, 0, 0, 1, 2, 20, 20, 20, 19, 18, 20, 20, 20, 19, 18

; ------------------------------------------------------------ text
; BrText: a step of the lowest line still to draw: built, then each half.
        SUBROUTINE
BrText  lda BRBUILT
        bne .draw
        lda BRDIRTY
        lsr
        lda #0
        bcs .l
        lda #1
.l      sta BRLN
        inc BRBUILT
        jmp BrBuild
.draw   lda BRLN
        asl
        asl
        asl
        adc #64
        sta trow
        lda #0
        ldy BRBUILT
        cpy #1
        beq .h
        lda #12
.h      sta tcol
        inc BRBUILT
        cpy #2
        bne .str
        lda #0
        sta BRBUILT
        ldx BRLN
        lda BrNotBit,x
        and BRDIRTY
        sta BRDIRTY
.str    lda tcol                ; half of BRLINE, at tcol, trow
        clc
        adc #BRLINE
        sta tptr
        lda #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr
BrNotBit .byte $FE, $FD

; BrBuild: line BRLN into BRLINE: the genes of the cell the stick points
; at, or the generation.
        SUBROUTINE
BrBuild lda BRLN
        bne .knob
        ldx BRCELL              ; " 1-2 0 3-1 2 0-3 DEPTH 6"
        lda BrNine,x
        sta BRTMP
        ldx #23
.c      lda BrMDep-16,x
        sta BRLINE,x
        dex
        cpx #15
        bne .c
        ldx #7
.g      stx BRTMP+1
        txa
        clc
        adc BRTMP
        tay
        ldx #0
        jsr RamRd
        ldy #'
        cmp #$80
        bcc .p
        ldy #'-
        eor #$FF
        adc #0                  ; carry is set: + 1
.p      ora #'0
        pha
        lda BRTMP+1
        asl
        tax
        pla
        sta BRLINE+1,x
        tya
        sta BRLINE,x
        ldx BRTMP+1
        dex
        bpl .g
        lda BRTMP               ; the depth
        clc
        adc #8
        tay
        ldx #0
        jsr RamRd
        ora #'0
        sta BRLINE+23
        rts
.knob   ldx #23                 ; GENERATION 12 FIRE: PICK
.k      lda BrMGen,x
        sta BRLINE,x
        dex
        bpl .k
        lda BRGEN
        ldx #'0-1
.t      inx
        sec
        sbc #10
        bcs .t
        adc #10+'0
        sta BRLINE+12
        cpx #'0
        bne .tens
        ldx #'
.tens   stx BRLINE+11
        rts

BrMDep  .byte " DEPTH 0"
BrMGen  .byte "GENERATION  0 FIRE: PICK"

MIDDLE_CELL = 4
BrOrder .byte 4, 0, 1, 2, 3, 5, 6, 7, 8   ; the parent, then its children
BrCX    .byte 16, 48, 80, 16, 48, 80, 16, 48, 80
BrTop   .byte 0, 0, 0, 21, 21, 21, 42, 42, 42
BrNine  .byte 0, 9, 18, 27, 36, 45, 54, 63, 72
BrThree .byte 0, 3, 6

        include "breed_tables.inc"
        SUBROUTINE
