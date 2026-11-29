; Best fit: eighteen points and a line the player sets by its two ends. Each
; point the line misses makes a square, as wide as the miss. The line of best
; fit is the one whose squares have the least total area: least squares.
; From AI Toys' Best Fit, with its points.
; docs/rooms/best-fit.md is the specification; sims/bestfit_model.py the
; model this must match.
;
; Across, a point is in half hours, 2 to 19, drawn at column 3 + h * 9 / 2.
; Up, it is a score, drawn at row 92 - score: a row a point of score, so a
; miss in score is a side in dots. The line's ends are at 0 and 20 half hours.

BF_N    = 18
BF_LO   = 30
BF_HI   = 90
BF_REST = 20                    ; frames the line is left alone before the squares are drawn

BJ_CALC  = 1                    ; work out the machine's line, a step a unit
BJ_CLEAR = 2                    ; clear the picture: BFI columns to go
BJ_ERASE = 3                    ; or rub out the player's line as it was drawn
BJ_MLINE = 4                    ; the machine's line, dotted, if it is shown
BJ_LINE  = 5                    ; the player's line
BJ_POINTS = 6                   ; the points, two a unit
BJ_SUMS  = 7                    ; each point's miss, squared, onto the total: one a unit
BJ_AREA  = 8                    ; the total over 400: the area
BJ_SQ    = 9                    ; a point's square made ready
BJ_SQD   = 10                   ; and drawn, eight dots a unit
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
BfNeed  .byte 0, 46, 17, 23, 23, 23, 26, 22, 40, 18, 25
BF_TEXT_TICKS = 44              ; half a line with a number worked out

; ---------------------------------------------------------------- start
        SUBROUTINE
BfInit  lda #0
        sta BFROOM
        sta BFDIRTY
        sta BFJOB
        sta BFKNOB
        sta BFSHOW
        sta BFSQ
        lda #59                 ; a level line at the mean score
        sta BFL
        sta BFR
        lda #$FF
        sta cur
        sta BFBEST+1            ; (the machine's area is not known yet)
        rts

; BfFull: the picture from nothing. BfQuick: the line alone moved, and no
; squares are on the screen: rub the old line out and draw the new.
        SUBROUTINE
BfMoved lda #0
        sta BFIDLE
        lda BFDIRTY
        ora #$08
        sta BFDIRTY
        lda BFSQ
        beq BfQuick
BfFull  lda #0
        sta BFSQ
        sta BFIDLE
        lda #12
        sta BFI
        lda #BJ_CLEAR
        bne .go
BfQuick lda #BJ_ERASE
.go     sta BFJOB
        lda #0
        sta BFSTEP
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
BfWork  ldx BFROOM
        bne .room
        cmp #0                  ; the help page
        bne .help
        lda btnNew
        bpl .help
        lda #1                  ; fire: into the room. First, the machine's line
        sta BFROOM
        lda #$0F
        sta BFDIRTY
        lda #0
        sta BFSTEP
        lda #BJ_CALC
        sta BFJOB
        rts
.help   lda BFDIRTY
        cmp #14
        bcs .out
        TIME_LEFT TEXT_TICKS
        bcc .out
        lda BFDIRTY
        ldx #HELP_BFIT
        jsr HelpStep
        inc BFDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr BfInput
.sched  lda BFDIRTY             ; text first
        beq .job
        TIME_LEFT BF_TEXT_TICKS
        bcc .out
        jsr BfText
        jmp .sched
.job    ldx BFJOB
        bne .unit
        lda BFSQ                ; nothing under way. Left alone a while, the squares are drawn
        bne .out
        lda BFIDLE
        cmp #BF_REST
        bcc .out
        lda #1
        sta BFSQ
        lda #0
        sta BFI
        ldx #BJ_SQ
        stx BFJOB
.unit   lda INTIM
        bmi .out
        cmp BfNeed,x
        bcc .out
        jsr BfUnit
        jmp .sched
.out    rts

; ---------------------------------------------------------------- the controls
; Left, right: which end the stick moves. Up, down: move it; held, it goes on
; moving. Fire: show or hide the machine's line. RESET: the level line again.
        SUBROUTINE
BfInput inc BFIDLE
        bne .i
        dec BFIDLE
.i      lda BFJOB
        cmp #BJ_CALC
        beq .x
        lda btnNew
        lsr
        bcc .nr
        lda #59
        sta BFL
        sta BFR
        lda #0
        sta BFSHOW
        beq .full
.nr     lda btnNew
        bpl .nf
        lda BFSHOW
        eor #1
        sta BFSHOW
.full   lda BFDIRTY
        ora #$08
        sta BFDIRTY
        jmp BfFull
.nf     lda joyNew
        and #$C0
        beq .nk
        lda BFKNOB
        eor #1
        sta BFKNOB
        lda BFDIRTY
        ora #$0C
        sta BFDIRTY
.nk     ldx BFKNOB
        lda joyNew
        and #$30
        bne .go                 ; a fresh push always counts
        ldy BFJOB               ; held: a step each time the new line has been drawn
        beq .held
        cpy #BJ_POINTS
        bcc .x
.held   lda joy
        and #$30
        beq .x
.go     and #$10
        bne .up
        lda BFL,x
        cmp #BF_LO
        beq .x
        dec BFL,x
        jmp BfMoved
.up     lda BFL,x
        cmp #BF_HI
        beq .x
        inc BFL,x
        jmp BfMoved
.x      rts

; ---------------------------------------------------------------- the work
        SUBROUTINE
BfUnit  lda BfJobHi,x
        pha
        lda BfJobLo,x
        pha
        rts

BfJobLo .byte 0, <(BfCalc-1), <(BfClear-1), <(BfErase-1), <(BfMLine-1), <(BfLine-1)
        .byte <(BfPoints-1), <(BfSums-1), <(BfArea-1), <(BfSq-1), <(BfSqD-1)
BfJobHi .byte 0, >(BfCalc-1), >(BfClear-1), >(BfErase-1), >(BfMLine-1), >(BfLine-1)
        .byte >(BfPoints-1), >(BfSums-1), >(BfArea-1), >(BfSq-1), >(BfSqD-1)

; Clear the picture's twelve columns, last first.
        SUBROUTINE
BfClear dec BFI
        ldx BFI
        bne .col
        lda #BJ_MLINE           ; (column 0 is this unit's)
        sta BFJOB
        lda #0
        sta BFSTEP
.col    jmp ClearCol

; The three lines. Each makes its line ready in its first unit and then
; draws it, eight steps a unit.
        SUBROUTINE
BfErase lda BFSTEP
        bne BfLDraw
        lda BFDL
        ldy BFDR
        ldx #$08                ; rubbed out
        bne BfLSet
BfMLine lda BFSHOW
        beq BfLNext             ; not shown
        lda BFSTEP
        bne BfLDraw
        lda BFMA
        ldy BFMB
        ldx #$40                ; dotted
        bne BfLSet
BfLine  lda BFSTEP
        bne BfLDraw
        lda BFL
        sta BFDL                ; (so that a line half drawn can be rubbed out whole)
        ldy BFR
        sty BFDR
        ldx #0
; BfLSet: a line from the left end at score A to the right end at score Y. X: how.
BfLSet  stx BFDIR
        eor #$FF                ; row 92 - score
        sec
        adc #92
        sta BFY
        tya
        eor #$FF
        sec
        adc #92
        sta BFY1
        lda #3
        sta BFX
        lda #93
        sta BFX1
        lda #90
        sta BFDX
        lda BFY1
        sec
        sbc BFY
        bcs .dy
        eor #$FF
        adc #1
        pha
        lda BFDIR
        ora #2                  ; upwards
        sta BFDIR
        pla
.dy     sta BFDY
        lda #45                 ; half the longer side: no line here is taller than wide
        sta BFERR
        inc BFSTEP
        rts
BfLDraw jsr BfLineU
        bcc .x
BfLNext lda #0
        sta BFSTEP
        sta BFI
        inc BFJOB               ; rub out, then the machine's, then the player's, then the points
.x      rts

; BfLineU: up to eight steps of the line. Carry set when its last dot is done.
        SUBROUTINE
BfLineU lda #8
        sta BFK
.dot    bit BFDIR
        bvc .plot
        lda BFDIR               ; dotted: every other dot, the first one drawn
        eor #4
        sta BFDIR
        and #4
        beq .noplot
.plot   ldx BFX
        ldy BFY
        lda BFDIR
        and #8
        bne .rub
        jsr Plot
        jmp .noplot
.rub    jsr Unplot
.noplot lda BFX
        cmp BFX1
        beq .end
        inc BFX                 ; a step across, and sometimes one up or down
        lda BFERR
        sec
        sbc BFDY
        bcs .ex
        adc BFDX
        sta BFERR
        lda BFDIR
        and #2
        bne .up
        inc BFY
        bne .next
.up     dec BFY
        jmp .next
.ex     sta BFERR
.next   dec BFK
        bne .dot
        clc
        rts
.end    sec
        rts

; The points, two a unit: a plus each.
        SUBROUTINE
BfPoints
        jsr .one
        jsr .one
        lda BFI
        cmp #BF_N
        bcc .x
        lda #0                  ; all drawn: add the squares up
        sta BFI
        sta BFT
        sta BFT+1
        sta BFT+2
        sta BFT+3
        lda #BJ_SUMS
        sta BFJOB
.x      rts
.one    ldx BFI
        cpx #BF_N
        bcs .x
        jsr BfAt
        lda #4
        sta BFK
.m      ldx BFK
        lda BFY
        clc
        adc BfMkY,x
        tay
        lda BFX
        clc
        adc BfMkX,x
        tax
        jsr Plot
        dec BFK
        bpl .m
        inc BFI
        rts

BfMkX   .byte 0, $FF, 1, 0, 0
BfMkY   .byte 0, 0, 0, $FF, 1

; BfAt: point X's place on screen into BFX, BFY.
        SUBROUTINE
BfAt    lda BfPY,x
        eor #$FF
        sec
        adc #92
        sta BFY
        lda BfPH,x              ; 3 + h * 9 / 2
        asl
        asl
        asl
        adc BfPH,x              ; (carry is clear: h is under 20)
        lsr                     ; the half is dropped
        clc
        adc #3
        sta BFX
        rts

; BfMiss: how far point BFI is above the line, in twentieths of a point of
; score: 20 * (score - left) - (right - left) * h. Its size to BFE, BFUP 1 if
; it is above. Then its square's side, (size + 10) / 20, to BFS.
        SUBROUTINE
BfMiss  ldx BFI
        ldy #0
        lda BfPY,x
        sec
        sbc BFL
        bcs .p1
        dey
.p1     sta mw
        sty mw+1
        lda #20
        sta mb
        jsr MulQS
        lda r0
        sta BFE
        lda r1
        sta BFE+1
        ldy #0
        lda BFR
        sec
        sbc BFL
        bcs .p2
        dey
.p2     sta mw
        sty mw+1
        ldx BFI
        lda BfPH,x
        sta mb
        jsr MulQS
        sec
        lda BFE
        sbc r0
        sta BFE
        lda BFE+1
        sbc r1
        sta BFE+1
        ldy #1
        lda BFE+1
        bpl .abs
        dey                     ; below the line: its size
        sec
        lda #0
        sbc BFE
        sta BFE
        lda #0
        sbc BFE+1
        sta BFE+1
.abs    sty BFUP
        lda BFE                 ; nought counts as on the line
        ora BFE+1
        bne .side
        sta BFUP
.side   clc                     ; (size + 10) / 20: sixteen bits by eight
        lda BFE
        adc #10
        sta r0
        lda BFE+1
        adc #0
        sta r1
        lda #0
        ldx #16
.d      asl r0
        rol r1
        rol
        cmp #20
        bcc .n
        sbc #20
        inc r0
.n      dex
        bne .d
        lda r0
        sta BFS
        rts

; Each point's miss, squared, onto the total. Then, in a unit of its own,
; the total over 400, to the nearest: the squares' area in points of score squared.
        SUBROUTINE
BfSums  jsr BfMiss
        lda BFE
        sta mw
        lda BFE+1
        sta mw+1
        lda BFE                 ; by its low byte,
        sta mb
        jsr MulQS
        ldx #0
        jsr .add
        lda BFE+1               ; and by its high byte, a byte further up
        sta mb
        jsr MulQS
        ldx #1
        jsr .add
        inc BFI
        lda BFI
        cmp #BF_N
        bne .x
        inc BFJOB               ; all added: the area next
        rts
BfArea  ldx #3
.c      lda BFT,x
        sta BFA,x
        dex
        bpl .c
        clc
        lda BFA
        adc #<200
        sta BFA
        lda BFA+1
        adc #>200
        sta BFA+1
        bcc .h
        inc BFA+2
        bne .h
        inc BFA+3
.h      lda #<400
        sta BFD
        lda #>400
        sta BFD+1
        lda #0
        sta BFD+2
        jsr BfDiv
        lda BFA
        sta BFYOURS
        lda BFA+1
        sta BFYOURS+1
        lda BFDIRTY
        ora #$03
        sta BFDIRTY
        lda #0
        sta BFJOB
        lda BFBEST+1            ; the first time, that was the machine's line: now the player's
        bpl .x
        lda BFA
        sta BFBEST
        lda BFA+1
        sta BFBEST+1
        lda #59
        sta BFL
        sta BFR
        jmp BfFull
.x      rts
.add    clc                     ; the product r0 r1 r2 onto the total at BFT+X
        lda BFT,x
        adc r0
        sta BFT,x
        lda BFT+1,x
        adc r1
        sta BFT+1,x
        lda BFT+2,x
        adc r2
        sta BFT+2,x
        bcc .ad
        cpx #1
        beq .ad                 ; (from its second byte there is nothing above to carry into)
        inc BFT+3
.ad     rts

; A point's square made ready. One upright edge runs from the point to the
; line; the square lies to the right of it, or to the left if that would
; leave the picture. Its edges may leave the picture; the dots that do are
; not drawn.
        SUBROUTINE
BfSq    lda BFI
        cmp #BF_N
        bne .p
        lda #0                  ; all drawn
        sta BFJOB
        rts
.p      jsr BfMiss
        inc BFI
        lda BFS
        beq .x                  ; on the line: no square
        ldx BFI
        dex
        jsr BfAt
        lda BFY                 ; top and bottom: the point's row, and the line's side of it
        sta BFQY
        ldy BFUP
        beq .above
        clc
        adc BFS
        sta BFQY+1
        bne .lr
.above  sec
        sbc BFS
        sta BFQY
        lda BFY
        sta BFQY+1
.lr     lda BFX                 ; left and right
        sta BFQX
        clc
        adc BFS
        cmp #96
        bcc .right
        lda BFX
        sta BFQX+1
        sec
        sbc BFS
        sta BFQX
        jmp .go
.right  sta BFQX+1
.go     lda #0
        sta BFQE
        lda BFQX
        sta BFQP
        lda #BJ_SQD
        sta BFJOB
.x      rts

; The square, eight dots a unit: the top edge, the bottom, the left, the right.
        SUBROUTINE
BfSqD   lda #8
        sta BFK
.dot    lda BFQE
        lsr
        tay                     ; 0: an edge across. 1: an upright one
        lda BFQE
        and #1
        tax                     ; 0: the top or the left. 1: the bottom or the right
        cpy #0
        bne .upr
        lda BFQY,x
        tay
        ldx BFQP
        jmp .put
.upr    lda BFQX,x
        tax
        ldy BFQP
.put    cpx #96                 ; (a place off the picture, either way, is a number too big)
        bcs .skip
        cpy #64
        bcs .skip
        jsr Plot
.skip   lda BFQE
        lsr
        tax                     ; the edge's last place: the right, or the bottom
        lda BFQX+1
        cpx #0
        beq .last
        lda BFQY+1
.last   cmp BFQP
        beq .edge
        inc BFQP
        jmp .next
.edge   inc BFQE                ; the next edge, from its first place
        lda BFQE
        cmp #4
        beq .done
        cmp #2
        lda BFQX
        bcc .first
        lda BFQY
.first  sta BFQP
.next   dec BFK
        bne .dot
        rts
.done   lda #BJ_SQ
        sta BFJOB
        rts

; ---------------------------------------------------------------- the machine's line
; Worked out once, from the points, by the closed form, a step a unit.
; With n = 18, h the half hours and y the scores:
;   sxx = n * sum of h * h - sum of h * sum of h, and sxy the same way
;   the line's height at 0 is (sum of y * sxx - sxy * sum of h) / (n * sxx)
;   and at 20 half hours that, with 20 * n * sxy more on top
; each division to the nearest. Then its squares are added up, as the
; player's line's are: that is BEST. The sums and what comes of them are reached
; as BFSH + an offset.
O_SH    = 0
O_SY    = BFSY-BFSH
O_SHH   = BFSHH-BFSH
O_SHY   = BFSHY-BFSH
O_XX    = BFXX-BFSH
O_XY    = BFXY-BFSH
O_NS    = BFNS-BFSH

        SUBROUTINE
BfCalc  ldx BFSTEP
        inc BFSTEP
        lda BfStepHi,x
        pha
        lda BfStepLo,x
        pha
        rts

BfStepLo .byte <(BfC0-1), <(BfC1-1), <(BfC1-1), <(BfC1-1), <(BfC1-1), <(BfC1-1)
        .byte <(BfCxx-1), <(BfCns-1), <(BfCxy-1)
        .byte <(BfCl1-1), <(BfCl2-1), <(BfCl3-1), <(BfCr1-1), <(BfCr2-1)
BfStepHi .byte >(BfC0-1), >(BfC1-1), >(BfC1-1), >(BfC1-1), >(BfC1-1), >(BfC1-1)
        .byte >(BfCxx-1), >(BfCns-1), >(BfCxy-1)
        .byte >(BfCl1-1), >(BfCl2-1), >(BfCl3-1), >(BfCr1-1), >(BfCr2-1)

; The four sums, three points a step.
        SUBROUTINE
BfC0    ldx #BFSHY+1-BFSH
        lda #0
.z      sta BFSH,x
        dex
        bpl .z
        sta BFI
BfC1    lda #3
        sta BFK
.p      ldx BFI
        clc
        lda BfPH,x
        adc BFSH
        sta BFSH
        clc
        lda BfPY,x
        adc BFSY
        sta BFSY
        bcc .1
        inc BFSY+1
.1      lda #0
        sta mw+1
        lda BfPH,x              ; h * h
        sta mw
        sta mb
        jsr MulQS
        clc
        lda r0
        adc BFSHH
        sta BFSHH
        lda r1
        adc BFSHH+1
        sta BFSHH+1
        ldx BFI                 ; h * y
        lda BfPY,x
        sta mb
        jsr MulQS
        clc
        lda r0
        adc BFSHY
        sta BFSHY
        lda r1
        adc BFSHY+1
        sta BFSHY+1
        inc BFI
        dec BFK
        bne .p
        rts

; sxx = n * sum of h * h - sum of h * sum of h
        SUBROUTINE
BfCxx   ldx #O_SHH
        lda #2
        jsr BfNtimes
        ldx #O_SH
        lda #1
        jsr BfLdB
        ldx #O_SH
        lda #1
        jsr BfLdCX
        jsr BfMulLess
        ldy #O_XX
        jmp BfStore
; n * sxx
BfCns   ldx #O_XX
        lda #3
        jsr BfNtimes
        ldy #O_NS
        jmp BfStore
; sxy = n * sum of h * y - sum of y * sum of h
BfCxy   ldx #O_SHY
        lda #2
        jsr BfNtimes
        ldx #O_SY
        lda #2
        jsr BfLdB
        ldx #O_SH
        lda #1
        jsr BfLdCX
        jsr BfMulLess
        ldy #O_XY
        jmp BfStore
; The left end: sum of y * sxx, less sxy * sum of h, over n * sxx.
BfCl1   ldx #O_SY
        lda #2
        jsr BfLdB
        ldx #O_XX
        lda #3
        jsr BfLdCX
        jmp BfMulT
BfCl2   ldx #O_XY
        lda #3
        jsr BfLdB
        ldx #O_SH
        lda #1
        jsr BfLdCX
        jsr BfMulLess
        jmp BfHalf
BfCl3   jsr BfDivNS             ; (the total keeps what was divided, for the right end)
        lda BFA
        sta BFMA
        rts
; The right end: 20 * n * sxy more, over n * sxx. Then the picture.
BfCr1   ldx #O_XY
        lda #3
        jsr BfLdB
        lda #<(20*BF_N)
        sta BFC
        lda #>(20*BF_N)
        sta BFC+1
        lda #0
        sta BFC+2
        jsr BfMul
        clc
        ldx #0
        ldy #4
.a      lda BFT,x
        adc BFA,x
        sta BFA,x
        inx
        dey
        bne .a
        rts
BfCr2   jsr BfDivNS
        lda BFA
        sta BFMB
        sta BFR                 ; its squares are added up as the player's are, with its ends for theirs
        lda BFMA
        sta BFL
        lda #0
        sta BFI
        ldx #3
.t      sta BFT,x
        dex
        bpl .t
        lda #BJ_SUMS
        sta BFJOB
        rts

; BfNtimes: the total and the number = n * the A bytes at BFSH+X.
        SUBROUTINE
BfNtimes
        jsr BfLdB
        lda #BF_N
        sta BFC
        lda #0
        sta BFC+1
        sta BFC+2
; BfMulT: the number = BFB * BFC, and the total keeps it.
BfMulT  jsr BfMul
BfAtoT  ldx #3
.c      lda BFA,x
        sta BFT,x
        dex
        bpl .c
        rts

; BfMulLess: the number = the total less BFB * BFC.
        SUBROUTINE
BfMulLess
        jsr BfMul
        sec
        ldx #0
        ldy #4
.s      lda BFT,x
        sbc BFA,x
        sta BFA,x
        inx
        dey
        bne .s
        rts

; BfHalf: half of n * sxx onto the number, so that the division rounds to
; the nearest; and the total keeps it.
        SUBROUTINE
BfHalf  lda BFNS+2
        lsr
        sta r2
        lda BFNS+1
        ror
        sta r1
        lda BFNS
        ror
        clc
        adc BFA
        sta BFA
        lda r1
        adc BFA+1
        sta BFA+1
        lda r2
        adc BFA+2
        sta BFA+2
        bcc .n
        inc BFA+3
.n      jmp BfAtoT

; BfLdB: BFB = the A bytes (1 to 3) at BFSH+X, the rest 0. BfLdCX: BFC the same.
; BfStore: three bytes of the number to BFSH+Y.
        SUBROUTINE
BfLdB   ldy #0
        beq .ld
BfLdCX  ldy #BFC-BFB
.ld     sta BFK
        lda #0
        sta BFB+1,y
        sta BFB+2,y
        lda BFSH,x
        sta BFB,y
        dec BFK
        beq .x
        lda BFSH+1,x
        sta BFB+1,y
        dec BFK
        beq .x
        lda BFSH+2,x
        sta BFB+2,y
.x      rts
BfStore lda BFA
        sta BFSH,y
        lda BFA+1
        sta BFSH+1,y
        lda BFA+2
        sta BFSH+2,y
        rts

; BfMul: the number = BFB * BFC, 24 bits each, the low 32 bits. BFC is used up.
        SUBROUTINE
BfMul   lda #0
        sta BFA
        sta BFA+1
        sta BFA+2
        sta BFA+3
        ldy #24
.l      asl BFA
        rol BFA+1
        rol BFA+2
        rol BFA+3
        asl BFC
        rol BFC+1
        rol BFC+2
        bcc .n
        clc
        lda BFA
        adc BFB
        sta BFA
        lda BFA+1
        adc BFB+1
        sta BFA+1
        lda BFA+2
        adc BFB+2
        sta BFA+2
        bcc .n
        inc BFA+3
.n      dey
        bne .l
        rts

; BfDivNS: the number = the number / (n * sxx). BfDiv: / BFD, 24 bits.
; Rounded down; what is left over is dropped.
        SUBROUTINE
BfDivNS ldx #2
.c      lda BFNS,x
        sta BFD,x
        dex
        bpl .c
BfDiv   lda #0
        sta r0
        sta r1
        sta r2
        ldy #32
.l      asl BFA
        rol BFA+1
        rol BFA+2
        rol BFA+3
        rol r0
        rol r1
        rol r2
        lda r0
        cmp BFD
        lda r1
        sbc BFD+1
        lda r2
        sbc BFD+2
        bcc .n
        lda r0
        sbc BFD                 ; (carry is set)
        sta r0
        lda r1
        sbc BFD+1
        sta r1
        lda r2
        sbc BFD+2
        sta r2
        inc BFA
.n      dey
        bne .l
        rts

; ---------------------------------------------------------------- the text
; Four halves. BFDIRTY bit 0: YOURS. 1: BEST. 2: which end. 3: its height.
        SUBROUTINE
BfText  ldx #0
        lda BFDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda BfBit,x
        eor #$FF
        and BFDIRTY
        sta BFDIRTY
        lda #ST_ROW
        cpx #2
        bcc .row
        lda #KN_ROW
.row    sta trow
        txa
        and #1
        beq .col
        lda #12
.col    sta tcol
        cpx #2
        bcs .knob
        txa                     ; YOURS or BEST, and its area
        pha
        clc
        adc #ST_BF
        tax
        jsr DataStr
        pla
        tax
        lda BFYOURS
        sta mw
        lda BFYOURS+1
        sta mw+1
        cpx #0
        beq .num
        lda BFBEST
        sta mw
        lda BFBEST+1
        sta mw+1
.num    ldx #0                  ; five digits, by taking each power of ten off
.dg     ldy #"0"-1
.sub    iny
        sec
        lda mw
        sbc BfPowLo,x
        sta mw
        lda mw+1
        sbc BfPowHi,x
        sta mw+1
        bcs .sub
        lda mw                  ; one too many: put it back
        adc BfPowLo,x
        sta mw
        lda mw+1
        adc BfPowHi,x
        sta mw+1
        sty BFNUM,x
        inx
        cpx #4
        bne .dg
        lda mw
        ora #"0"
        sta BFNUM+4
        lda #" "
        sta BFNUM+5
        ldx #0                  ; no leading noughts
.z      lda BFNUM,x
        cmp #"0"
        bne .six
        lda #" "
        sta BFNUM,x
        inx
        cpx #4
        bne .z
.six    lda #6
        bne .draw
.knob   bne .val
        ldx #ST_TREE+8          ; "< " and which end
        jsr DataStr
        lda BFKNOB
        clc
        adc #ST_BF+2
        tax
        jmp DataStr
.val    ldx BFKNOB              ; its height, and " > FIRE"
        lda BFL,x
        ldx #"0"-1
        sec
.t      inx
        sbc #10
        bcs .t
        adc #10+"0"
        sta BFNUM+3
        stx BFNUM+2
        lda #" "
        sta BFNUM
        sta BFNUM+1
        lda #4
        jsr .draw
        ldx #ST_TREE+16
        jmp DataStr
.draw   sta tlen
        lda #BFNUM
        sta tptr
        lda #0
        sta tptr+1
        jmp DrawStr

BfBit   .byte 1, 2, 4, 8
BfPowLo .byte <10000, <1000, <100, <10
BfPowHi .byte >10000, >1000, >100, >10

        include "bestfit_tables.inc"
