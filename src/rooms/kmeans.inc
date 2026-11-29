; K-Means Stepper: 60 points sorted into K groups, a step at a time.
; From AI Toys' K-Means Stepper, with its points and starts.
; docs/rooms/k-means-stepper.md is the specification; sims/kmeans_model.py
; the model this must match.

NPOINTS         = 60

; The jobs. Each runs as units that fit the time left in a frame.
KJ_CLEAR        = 1             ; clear the picture: KI steps to go
KJ_POINTS       = 2             ; draw the points, six a unit
KJ_MARKS        = 3             ; draw the centres' marks, one a unit
KJ_DIST         = 4             ; ASSIGN: point KI's nearest centre
KJ_ROOT         = 5             ; its distance, its group, and its spoke set up
KJ_SPOKE        = 6             ; the spoke, eight dots a unit
KJ_MOVE         = 7             ; MOVE: KI = centre x 5 + part: four parts of summing, one of dividing
; Timer ticks each needs: its longest time measured with tools/run_lab.py, plus 2.
KmNeed  .byte 0, 16, 23, 24, 37, 31, 27, 28
KM_TEXT_TICKS   = 38            ; half a line with the distance worked out: 36 measured

; ---------------------------------------------------------------- start
        SUBROUTINE
KmInit  lda #0
        sta KST
        sta KDIRTY
        sta KKNOB
        sta KSTART
        sta KAUTO
        sta KJOB
        lda #3
        sta KK
        rts

; KmFresh: the starting centres for K and START, nothing assigned, and the
; picture drawn again.
        SUBROUTINE
KmFresh ldx KK
        lda KmStBase-2,x        ; where this K's starts begin
        ldy KSTART
        beq .have
.add    clc
        adc KK                  ; each start is K centres
        dey
        bne .add
.have   tay
        ldx #0
.c      lda KmStX,y
        sta KCX,x
        lda KmStY,y
        sta KCY,x
        iny
        inx
        cpx KK
        bne .c
        lda #$FF
        ldx #29
.a      sta KA,x
        dex
        bpl .a
        lda #0
        sta KPHASE
        sta KITER
        sta KMOVED
        sta KTOT
        sta KTOT+1
        lda #1
        sta KFIRST
        lda #$0F
        sta KDIRTY
; KmRedraw: clear the picture, then the points and the centres' marks.
KmRedraw
        lda #KJ_CLEAR
        sta KJOB
        lda #12
        sta KI
        rts

KmStBase .byte 0, 6, 15, 27

; ---------------------------------------------------------------- each frame
        SUBROUTINE
KmWork  ldx KST
        bne .room
        cmp #0                  ; the help page
        bne .help
        lda btnNew
        bpl .help
        lda #1                  ; fire: into the room
        sta KST
        jmp KmFresh
.help   lda KDIRTY
        cmp #14
        bcs .out
        TIME_LEFT TEXT_TICKS
        bcc .out
        lda KDIRTY
        ldx #HELP_KMEANS
        jsr HelpStep
        inc KDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr KmInput
.sched  lda KDIRTY              ; text first
        beq .job
        TIME_LEFT KM_TEXT_TICKS
        bcc .out
        jsr KmText
        jmp .sched
.job    ldx KJOB
        bne .unit
        lda KAUTO               ; idle: with AUTO, the next step by itself
        beq .out
        lda KPHASE
        cmp #2
        beq .out
        jsr KmStep
        ldx KJOB
.unit   lda INTIM
        bmi .out
        cmp KmNeed,x
        bcc .out
        jsr KmUnit
        jmp .sched
.out    rts

; ---------------------------------------------------------------- the controls
        SUBROUTINE
KmInput lda btnNew
        and #$01                ; RESET: this K and START again
        beq .noreset
        jmp KmFresh
.noreset
        lda btnNew
        bpl .nofire
        lda KJOB                ; fire: the next step, if nothing is under way
        bne .nofire
        jsr KmStep
.nofire lda joyNew
        and #$C0                ; left or right: the next knob
        beq .noknob
        ldx KKNOB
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
.k      stx KKNOB
        lda KDIRTY
        ora #$0C
        sta KDIRTY
.noknob lda joyNew
        and #$30                ; up or down: change it
        beq .done
        ldx KKNOB
        and #$10
        bne .up
        lda KKV,x
        cmp KmMin,x
        beq .done
        dec KKV,x
        jmp .changed
.up     lda KKV,x
        cmp KmMax,x
        beq .done
        inc KKV,x
.changed
        lda KDIRTY
        ora #$08
        sta KDIRTY
        cpx #2                  ; AUTO changes nothing else
        beq .done
        jmp KmFresh
.done   rts

; KmStep: start the next step, an assign or a move. Nothing once converged.
        SUBROUTINE
KmStep  lda KPHASE
        beq .assign
        cmp #1
        bne .done
        lda #KJ_MOVE
        sta KJOB
        lda #0
        sta KI
.done   rts
.assign lda #KJ_DIST
        sta KJOB
        lda #0
        sta KI
        sta KMOVED
        sta KTOT
        sta KTOT+1
        rts

; ---------------------------------------------------------------- the work
; KmUnit: one unit of job X.
        SUBROUTINE
KmUnit  lda KmJobHi,x
        pha
        lda KmJobLo,x
        pha
        rts

KmJobLo .byte 0, <(KmClear-1), <(KmPoints-1), <(KmMarks-1), <(KmDist-1), <(KmRoot-1), <(KmSpoke-1), <(KmMove-1)
KmJobHi .byte 0, >(KmClear-1), >(KmPoints-1), >(KmMarks-1), >(KmDist-1), >(KmRoot-1), >(KmSpoke-1), >(KmMove-1)

; Clear the picture's twelve columns, last first.
        SUBROUTINE
KmClear dec KI
        ldx KI
        bne .col
        lda #KJ_POINTS          ; (column 0 is this unit's; the points come next)
        sta KJOB
.col    jmp ClearCol

; Draw the points, six a unit.
        SUBROUTINE
KmPoints
        lda #6
        sta KTMP
.p      ldx KI
        jsr KmPoint
        ldx LX1
        ldy LY1
        jsr Plot
        inc KI
        lda KI
        cmp #NPOINTS
        beq .done
        dec KTMP
        bne .p
        rts
.done   lda #KJ_MARKS
        sta KJOB
        lda #0
        sta KI
        rts

; Draw centre KI's mark: an X five dots across. The points and the starts
; keep every centre at least two dots from the picture's edges.
        SUBROUTINE
KmMarks ldx KI
        jsr KmScreen            ; LX1, LY1: where the centre is drawn
        lda #4
        sta KTMP                ; d + 2, for d = 2 down to -2
.d      lda LX1
        clc
        adc KTMP
        sec
        sbc #2
        sta LX                  ; x + d
        tax
        lda LY1
        clc
        adc KTMP
        sec
        sbc #2
        tay                     ; y + d
        jsr Plot
        ldx LX
        lda LY1
        sec
        sbc KTMP
        clc
        adc #2
        tay                     ; y - d
        jsr Plot
        dec KTMP
        bpl .d
        inc KI
        lda KI
        cmp KK
        bne .x
        lda #0                  ; the picture is drawn
        sta KJOB
.x      rts

; KmScreen: centre X's place on screen into LX1, LY1.
; KmScr: the same for a place at A across, Y down, in the model's units:
; column x 3 / 8, row y / 4.
        SUBROUTINE
KmScreen
        ldy KCY,x
        lda KCX,x
KmScr   sta KTMP+1
        tya
        lsr
        lsr
        sta LY1
        lda KTMP+1
        asl                     ; x 2, into nine bits
        sta LX1
        lda #0
        rol
        tay
        lda LX1
        clc
        adc KTMP+1              ; x 3
        sta LX1
        tya
        adc #0
        lsr                     ; / 8
        ror LX1
        lsr
        ror LX1
        lsr
        ror LX1
        rts

; KmPoint: point X's place on screen into LX1, LY1.
KmPoint ldy KmPY,x
        lda KmPX,x
        jmp KmScr

; ASSIGN, first unit: the nearest centre to point KI. Distance squared is
; (x - cx)^2 + (y - cy)^2, each square from the lab's multiply.
        SUBROUTINE
KmDist  lda #0
        sta KTMP                ; the centre
.c      ldx KTMP
        ldy KI
        lda KmPX,y
        sec
        sbc KCX,x
        bcs .px
        eor #$FF
        adc #1                  ; (carry is clear)
.px     sta mw
        sta mb
        lda #0
        sta mw+1
        jsr MulQS
        lda r0
        sta KD
        lda r1
        sta KD+1
        ldx KTMP
        ldy KI
        lda KmPY,y
        sec
        sbc KCY,x
        bcs .py
        eor #$FF
        adc #1
.py     sta mw
        sta mb
        jsr MulQS
        clc
        lda KD
        adc r0
        sta KD
        lda KD+1
        adc r1
        sta KD+1
        lda #0
        adc #0
        sta KD+2
        ldx KTMP
        beq .take               ; the first centre is the nearest so far
        lda KD                  ; nearer than the best? A tie stays with the earlier centre
        cmp KBD
        lda KD+1
        sbc KBD+1
        lda KD+2
        sbc KBD+2
        bcs .next
.take   stx KBEST
        lda KD
        sta KBD
        lda KD+1
        sta KBD+1
        lda KD+2
        sta KBD+2
.next   inx
        stx KTMP
        cpx KK
        bne .c
        lda #KJ_ROOT
        sta KJOB
        rts

; ASSIGN, second unit: the distance, to the nearest whole number, onto the
; total; the point's group; and its spoke made ready.
        SUBROUTINE
KmRoot  asl KBD                 ; 4 x the distance squared: 19 bits
        rol KBD+1
        rol KBD+2
        asl KBD
        rol KBD+1
        rol KBD+2
        lda #0                  ; its square root, a bit at a time: mw the root,
        sta mw                  ; r0 r1 what is left over
        sta mw+1
        sta r0
        sta r1
        ldx #12
.bit    asl KBD                 ; bring down the next two bits
        rol KBD+1
        rol KBD+2
        rol r0
        rol r1
        asl KBD
        rol KBD+1
        rol KBD+2
        rol r0
        rol r1
        asl mw                  ; root x 2
        rol mw+1
        lda mw                  ; the trial: that again x 2, + 1
        asl
        sta KD
        lda mw+1
        rol
        sta KD+1
        inc KD                  ; (the low bit was clear)
        lda r0
        cmp KD
        lda r1
        sbc KD+1
        bcc .no
        lda r0                  ; it fits: take it off, and the root's low bit is 1
        sbc KD                  ; (carry is set)
        sta r0
        lda r1
        sbc KD+1
        sta r1
        inc mw
.no     dex
        bne .bit
        inc mw                  ; (root + 1) / 2: to the nearest
        bne .h
        inc mw+1
.h      lsr mw+1
        ror mw
        clc
        lda KTOT
        adc mw
        sta KTOT
        lda KTOT+1
        adc mw+1
        sta KTOT+1
        ldx KI                  ; the point's group: has it changed?
        jsr KmGet
        cmp KBEST
        beq .same
        inc KMOVED
        ldx KI
        lda KBEST
        jsr KmSet
.same   ldx KI                  ; the spoke: from the point to its centre
        jsr KmPoint
        lda LX1
        sta LX
        lda LY1
        sta LY
        ldx KBEST
        jsr KmScreen
        lda #0
        sta LDIR
        lda LX1
        sec
        sbc LX
        bcs .dx
        eor #$FF
        adc #1
        inc LDIR                ; leftwards
.dx     sta LDX
        lda LY1
        sec
        sbc LY
        bcs .dy
        eor #$FF
        adc #1
        pha
        lda LDIR
        ora #2                  ; upwards
        sta LDIR
        pla
.dy     sta LDY
        lda LDX
        cmp LDY
        bcs .wide
        lda LDIR
        ora #$80                ; taller than wide
        sta LDIR
        lda LDY
.wide   lsr
        sta LERR                ; half the longer side
        lda #KJ_SPOKE
        sta KJOB
        rts

; ASSIGN, the spoke: up to eight dots a unit, from (LX, LY) to (LX1, LY1).
        SUBROUTINE
KmSpoke lda #8
        sta KTMP
.dot    ldx LX
        ldy LY
        jsr Plot
        lda LX
        cmp LX1
        bne .on
        lda LY
        cmp LY1
        beq .end
.on     bit LDIR
        bmi .tall
        jsr .stepx              ; wider: a step across, and sometimes one down
        lda LERR
        sec
        sbc LDY
        bcs .ex
        adc LDX
        sta LERR
        jsr .stepy
        jmp .next
.ex     sta LERR
        jmp .next
.tall   jsr .stepy              ; taller: a step down, and sometimes one across
        lda LERR
        sec
        sbc LDX
        bcs .ey
        adc LDY
        sta LERR
        jsr .stepx
        jmp .next
.ey     sta LERR
.next   dec KTMP
        bne .dot
        rts
.stepx  lda LDIR
        lsr
        bcs .left
        inc LX
        rts
.left   dec LX
        rts
.stepy  lda LDIR
        and #2
        bne .up
        inc LY
        rts
.up     dec LY
        rts
.end    inc KI                  ; the next point, or the assign is over
        lda KI
        cmp #NPOINTS
        beq .over
        lda #KJ_DIST
        sta KJOB
        rts
.over   lda #0
        sta KJOB
        inc KITER
        ldx #1                  ; a move comes next,
        lda KFIRST
        bne .move
        lda KMOVED
        bne .move
        inx                     ; unless nothing changed: converged
.move   stx KPHASE
        lda #0
        sta KFIRST
        lda KDIRTY
        ora #$03
        sta KDIRTY
        rts

; MOVE: each centre to the middle of its points. KI = centre x 5 + part.
; Parts 0 to 3 add up fifteen points each; part 4 divides.
        SUBROUTINE
KmMove  lda KI
        ldx #0
.c5     cmp #5                  ; centre = KI / 5, part = what is left
        bcc .have
        sbc #5
        inx
        bne .c5
.have   stx KTMP                ; the centre
        cmp #4
        beq .divide
        tay
        bne .sum
        sta KSUMX               ; part 0: start the sums (A is 0)
        sta KSUMX+1
        sta KSUMY
        sta KSUMY+1
        sta KCNT
.sum    lda KmPart,y            ; the part's first point
        sta KTMP+1
        lda #15
        sta LERR                ; a counter (no line is being drawn)
.p      ldx KTMP+1
        jsr KmGet
        cmp KTMP
        bne .skip
        ldy KTMP+1
        clc
        lda KSUMX
        adc KmPX,y
        sta KSUMX
        bcc .sx
        inc KSUMX+1
.sx     clc
        lda KSUMY
        adc KmPY,y
        sta KSUMY
        bcc .sy
        inc KSUMY+1
.sy     inc KCNT
.skip   inc KTMP+1
        dec LERR
        bne .p
        inc KI
        rts
.divide lda KCNT                ; a centre with no points stays where it is
        beq .stay
        lda KSUMX
        sta mw
        lda KSUMX+1
        sta mw+1
        jsr .div
        ldx KTMP
        sta KCX,x
        lda KSUMY
        sta mw
        lda KSUMY+1
        sta mw+1
        jsr .div
        ldx KTMP
        sta KCY,x
.stay   inc KI
        ldx KTMP
        inx
        cpx KK
        bne .x
        lda #0                  ; all moved: an assign comes next, and the
        sta KPHASE              ; picture is drawn again without spokes
        jmp KmRedraw
.x      rts
.div    lda #0                  ; mw / KCNT, rounded down: the answer fits a byte
        ldx #16
.dl     asl mw
        rol mw+1
        rol
        cmp KCNT
        bcc .dn
        sbc KCNT
        inc mw
.dn     dex
        bne .dl
        lda mw
        rts

KmPart  .byte 0, 15, 30, 45

; KmGet: A = point X's group. KmSet: point X's group = A.
        SUBROUTINE
KmGet   txa
        lsr
        tay
        lda KA,y
        bcc .even
        lsr
        lsr
        lsr
        lsr
.even   and #$0F
        rts

        SUBROUTINE
KmSet   sta t0
        txa
        lsr
        tay
        bcc .even
        lda t0
        asl
        asl
        asl
        asl
        sta t0
        lda KA,y
        and #$0F
        bcc .put                ; (the last asl left carry clear)
.even   lda KA,y
        and #$F0
.put    ora t0
        sta KA,y
        rts

; ---------------------------------------------------------------- the text
; Each half line is one unit. KDIRTY bit 0, 1: the status line's halves.
; 2, 3: the knob line's. Strings are drawn in pairs, so every length is even.
        SUBROUTINE
KmText  lda #ST_ROW
        sta trow
        lda #0
        sta tcol
        lda KDIRTY
        lsr
        bcs .t0
        lsr
        bcs .t1
        lda #KN_ROW
        sta trow
        lda KDIRTY
        and #$04
        beq .go3
        jmp .t2
.go3    jmp .t3
.t0     lda KDIRTY              ; the status line, left: what has happened
        and #$FE
        sta KDIRTY
        lda KFIRST
        beq .some
        ldx #0
        jsr KmStr
        rts
.some   lda KPHASE
        cmp #2
        bne .moved
        ldx #1
        jsr KmStr
        rts
.moved  STR KmSMoved, 6
        lda KMOVED              ; 0-60 as two digits, no leading zero
        ldx #" "
        cmp #10
        bcc .units
        ldx #"0"
.tens   sbc #10                 ; (carry is set)
        inx
        cmp #10
        bcs .tens
.units  ora #"0"
        sta KNUM+1
        stx KNUM
        lda #2
        jsr KmNum
        ldx #2
        jsr KmStr
        rts
.t1     lda KDIRTY              ; the status line, right: the total distance
        and #$FD
        sta KDIRTY
        lda #12
        sta tcol
        lda KFIRST
        beq .dist
        ldx #3
        jsr KmStr
        rts
.dist   STR KmSDist, 4
        jsr KmShown
        lda #6
        jmp KmNum
.t2     lda KDIRTY              ; the knob line, left: the knob's name
        and #$FB
        sta KDIRTY
        ldx #4
        jsr KmStr
        ldx KKNOB
        lda KmNameLo,x
        sta tptr
        lda #>KmN0
        sta tptr+1
        lda #10
        sta tlen
        jmp DrawStr
.t3     lda KDIRTY              ; the knob line, right: its value
        and #$F7
        sta KDIRTY
        lda #12
        sta tcol
        ldx KKNOB
        lda KKV,x
        sec
        sbc KmMin,x
        asl
        asl
        clc
        adc KmValBase,x
        clc
        adc #<KmVals
        sta tptr
        lda #>KmVals
        adc #0
        sta tptr+1
        lda #4
        sta tlen
        jsr DrawStr
        ldx #5
        jsr KmStr
        rts

; KmStr: draw string number X at tcol, trow.
KmStr   lda KmStrLo,x
        sta tptr
        lda KmStrHi,x
        sta tptr+1
        lda KmStrLen,x
        sta tlen
        jmp DrawStr

KmStrLo .byte <KmS60, <KmSConv, <KmSBlank, <KmSBlank, <KmSLeft, <KmSEnd
KmStrHi .byte >KmS60, >KmSConv, >KmSBlank, >KmSBlank, >KmSLeft, >KmSEnd
KmStrLen .byte 12, 12, 2, 12, 2, 8

; KmNum: A characters (even) from KNUM.
KmNum   sta tlen
        lda #KNUM
        sta tptr
        lda #0
        sta tptr+1
        jmp DrawStr

; KmShown: the total distance into KNUM as " NN.NN". The total x 102 / 256
; is hundredths of the toy's unit.
        SUBROUTINE
KmShown lda KTOT
        sta mw
        lda KTOT+1
        sta mw+1
        lda #102
        sta mb
        jsr MulQS               ; r1 r2: hundredths, 0-9999
        ldy #0                  ; thousands, hundreds and tens, by taking them off
.digit  ldx #"0"
.sub    lda r1
        sec
        sbc KmPowLo,y
        sta t0
        lda r2
        sbc KmPowHi,y
        bcc .got
        sta r2
        lda t0
        sta r1
        inx
        bne .sub
.got    stx KD,y                ; (KD is free between the units of a job)
        iny
        cpy #3
        bne .digit
        lda #" "
        sta KNUM
        lda KD
        cmp #"0"
        bne .th
        lda #" "                ; no leading zero
.th     sta KNUM+1
        lda KD+1
        sta KNUM+2
        lda #"."
        sta KNUM+3
        lda KD+2
        sta KNUM+4
        lda r1
        ora #"0"
        sta KNUM+5
        rts

; ---------------------------------------------------------------- tables
        include "kmeans_tables.inc"

KmPowLo .byte <1000, <100, <10
KmPowHi .byte >1000, >100, >10
KmMin   .byte 2, 0, 0
KmMax   .byte 5, 2, 1
KmValBase .byte 0, 16, 28
KmVals  .byte "   2", "   3", "   4", "   5"
        .byte "   A", "   B", "   C"
        .byte "  NO", " YES"
KmNameLo .byte <KmN0, <KmN1, <KmN2
KmN0    .byte "K         "
KmN1    .byte "START     "
KmN2    .byte "AUTO      "
        IF >KmN0 != >KmN2
            ECHO "the K-means knob names must share a page"
            ERR
        ENDIF
KmS60   .byte "60 POINTS   "
KmSConv .byte "CONVERGED   "
KmSMoved .byte "MOVED "
KmSDist .byte "DIST"
KmSBlank .byte "            "
KmSLeft .byte "< "
KmSEnd  .byte " > FIRE "
