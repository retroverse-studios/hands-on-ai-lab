; K-Means Stepper: up to 60 points sorted into K groups, a step at a time.
; From AI Toys' K-Means Stepper, with its points and starts, four more sets,
; and points and centres the player can place.
; docs/rooms/k-means-stepper.md is the specification; sims/kmeans_model.py
; the model this must match.
;
; The room is two slices. This one steps and draws. kmeans2.inc has the text
; and the placing, called through Far in the fixed slice.

NPOINTS         = 60
K_HIST          = 16            ; places a centre's track holds
K_GRP           = 128           ; RAM page 0: where the groups are
K_PY            = 64            ; and the points' places down
K_HOLD          = 40            ; frames fire is held still, placing points, to finish
K_DELAY         = 14            ; frames before a held stick repeats
K_RATE          = 2

; The jobs. Each runs as units that fit the time left in a frame.
KJ_LOAD         = 1             ; copy a set's points to RAM, three a unit
KJ_CLEAR        = 2             ; clear the picture: KI columns to go
KJ_POINTS       = 3             ; draw the points, each as its group's mark, one a unit
KJ_TRACK        = 4             ; the next piece of a centre's track, made ready
KJ_TLINE        = 5             ; and drawn, eight steps a unit
KJ_MARKS        = 6             ; draw the centres' marks, one a unit
KJ_DIST         = 7             ; ASSIGN: point KI's nearest centre
KJ_ROOT         = 8             ; its distance, and its group
KJ_PMARK        = 9             ; and its mark
KJ_MOVE         = 10            ; MOVE: KI = centre x 9 + part: eight parts of summing, one of dividing
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
; (The last unit of a load goes on into KmFresh.)
KmNeed  .byte 0, 36, 23, 24, 11, 23, 24, 37, 28, 24, 30
KM_TEXT_TICKS   = 40            ; half a line with the distance worked out

; ---------------------------------------------------------------- start
        SUBROUTINE
KmInit  lda #0
        sta KST
        sta KDIRTY
        sta KKNOB
        sta KSET
        sta KSTART
        sta KAUTO
        sta KJOB
        sta KMODE
        lda #3
        sta KK
        rts

; KmLoad: the chosen set's points into RAM, then a fresh start.
KmLoad  lda #0
        sta KI
        sta KMODE
        lda #NPOINTS
        sta KN
        lda #KJ_LOAD
        sta KJOB
        lda #$FF
        sta cur
        rts

; KmFresh: the starting centres, nothing assigned, and the picture drawn
; again. START A, B and C are the toy's; OWN is where the player put them,
; which is the first place of each track.
        SUBROUTINE
KmFresh ldx KK
        lda KmStBase-2,x        ; where this K's starts begin
        ldy KSTART
        beq .have
.add    clc
        adc KK                  ; each start is K centres
        dey
        bne .add
.have   sta KTMP                ; (unused for OWN)
        lda #0
        sta KTMP+1              ; the centre
.c      lda KSTART
        cmp #3
        beq .own
        lda #<KdStX
        sta mw
        lda #>KdStX
        sta mw+1
        ldy KTMP
        ldx #SL_KDATA
        jsr FarRd
        ldx KTMP+1
        sta KCX,x
        lda KTMP
        clc
        adc #KdStY-KdStX
        tay
        ldx #SL_KDATA
        jsr FarRd
        ldx KTMP+1
        sta KCY,x
        jsr KmHist0             ; the track starts here
        jmp .next
.own    lda KTMP+1
        asl
        asl
        asl
        asl
        tay
        ldx #1
        jsr RamRd
        ldx KTMP+1
        sta KCX,x
        txa
        asl
        asl
        asl
        asl
        ora #$80
        tay
        ldx #1
        jsr RamRd
        ldx KTMP+1
        sta KCY,x
.next   inc KTMP
        inc KTMP+1
        lda KTMP+1
        cmp KK
        bne .c
        lda #0
        sta KPHASE
        sta KITER
        sta KMOVED
        sta KTOT
        sta KTOT+1
        sta KHN
        lda #1
        sta KFIRST
        lda #$0F
        sta KDIRTY
; KmRedraw: clear the picture, then the points, the tracks and the centres' marks.
KmRedraw
        lda #0
        sta KASG
KmClr   lda #KJ_CLEAR
        sta KJOB
        lda #12
        sta KI
        rts

KmStBase .byte 0, 6, 15, 27

; KmHist0: centre X's place is the first of its track.
        SUBROUTINE
KmHist0 stx t0
        txa
        asl
        asl
        asl
        asl
        tay
        lda KCX,x
        ldx #1
        jsr RamWr
        lda t0
        asl
        asl
        asl
        asl
        ora #$80
        tay
        ldx t0
        lda KCY,x
        ldx #1
        jmp RamWr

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
        jmp KmLoad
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
        ldx #0
        lda #SL_KM2
        jsr Far
        jmp .sched
.job    ldx KJOB
        bne .unit
        lda KAUTO               ; idle: with AUTO, the next step by itself
        beq .out
        lda KMODE
        bne .out
        lda KPHASE
        cmp #2
        beq .out
        jsr KmStep
        ldx KJOB
        beq .out
.unit   lda INTIM
        bmi .out
        cmp KmNeed,x
        bcc .out
        jsr KmUnit
        jmp .sched
.out    rts

; ---------------------------------------------------------------- the controls
        SUBROUTINE
KmInput lda KMODE
        beq .normal
        ldx #1
        bne .far
.normal lda btnNew
        and #$01                ; RESET: these points and starts again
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
        cpx #4
        bne .k
        ldx #0
        beq .k
.left   dex
        bpl .k
        ldx #3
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
        ora #$0C
        sta KDIRTY
        txa
        bne .notset
        lda KSET                ; SET: OWN is placed by the player, the others come from ROM
        cmp #5
        bne .load
        ldx #2
        bne .far
.load   jmp KmLoad
.notset cpx #3                  ; AUTO changes nothing else
        beq .done
        lda KSTART              ; K or START. With START at OWN the player places the centres
        cmp #3
        beq .cen
        jmp KmFresh
.cen    ldx #3
.far    lda #SL_KM2
        jsr Far               ; the placing is in the room's second slice,
        lda KREQ                ; which may ask for a fresh start
        beq .done
        lda #0
        sta KREQ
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
.assign lda #0                  ; the picture is cleared first: every point is drawn again, as its group's mark
        sta KMOVED
        sta KTOT
        sta KTOT+1
        jsr KmClr
        lda #1
        sta KASG
        rts

; ---------------------------------------------------------------- the work
; KmUnit: one unit of job X.
        SUBROUTINE
KmUnit  lda KmJobHi,x
        pha
        lda KmJobLo,x
        pha
        rts

KmJobLo .byte 0, <(KmLoadU-1), <(KmClear-1), <(KmPoints-1), <(KmTrack-1), <(KmTLine-1), <(KmMarks-1)
        .byte <(KmDist-1), <(KmRoot-1), <(KmPMark-1), <(KmMove-1)
KmJobHi .byte 0, >(KmLoadU-1), >(KmClear-1), >(KmPoints-1), >(KmTrack-1), >(KmTLine-1), >(KmMarks-1)
        .byte >(KmDist-1), >(KmRoot-1), >(KmPMark-1), >(KmMove-1)

; Copy the set's points from ROM to RAM, three a unit.
        SUBROUTINE
KmLoadU lda #3
        sta KTMP
.p      lda KI
        jsr .get
        ldy KI
        ldx #0
        jsr RamWr
        lda KI
        clc
        adc #NPOINTS
        jsr .get
        pha
        lda KI
        clc
        adc #K_PY
        tay
        pla
        ldx #0
        jsr RamWr
        inc KI
        lda KI
        cmp #NPOINTS
        beq .done
        dec KTMP
        bne .p
        rts
.done   jmp KmFresh
.get    tay                     ; A = byte A of the set, which is 60 places across then 60 down
        ldx KSET
        lda KmSetLo,x
        sta mw
        lda KmSetHi,x
        sta mw+1
        ldx #SL_KDATA
        jmp FarRd

; Clear the picture's twelve columns, last first. Before anything is
; assigned, each unit also puts five points in no group.
        SUBROUTINE
KmClear dec KI
        lda KFIRST
        beq .col
        lda KI                  ; points KI x 5 to KI x 5 + 4
        asl
        asl
        adc KI                  ; (carry is clear)
        adc #K_GRP
        sta KTMP
        lda #5
        sta KTMP+1
.g      ldy KTMP
        lda #$FF
        ldx #0
        jsr RamWr
        inc KTMP
        dec KTMP+1
        bne .g
.col    ldx KI
        bne .go
        lda #0                  ; (column 0 is this unit's.) For an assign the points come later, each when its group is known
        sta KI
        sta KTS
        lda #KJ_TRACK
        ldy KASG
        bne .st
        ldy KN
        beq .st
        lda #KJ_POINTS
.st     sta KJOB
.go     jmp ClearCol

; Draw point KI as its group's mark.
        SUBROUTINE
KmPoints
        ldx KI
        jsr KmPoint
        lda KI
        clc
        adc #K_GRP
        tay
        ldx #0
        jsr RamRd
        jsr KmShape
        inc KI
        lda KI
        cmp KN
        bne .x
        lda #0
        sta KI
        sta KTS
        lda #KJ_TRACK
        sta KJOB
.x      rts

; KmShape: at LX1, LY1, the mark of group A: a plus, a box, a cross, a bar,
; a post, and for no group a dot. Each is a run of one list of dots.
        SUBROUTINE
KmShape cmp #5
        bcc .g
        lda #5
.g      tax
        lda KmRunB,x
        sta KTMP+1
        lda KmRunA,x
        sta KTMP
.m      ldx KTMP
        lda LY1
        clc
        adc KmShY,x
        tay
        lda LX1
        clc
        adc KmShX,x
        tax
        jsr Plot
        inc KTMP
        lda KTMP
        cmp KTMP+1
        bne .m
        rts

KmShX   .byte $FF, 1, 0, 0, 0,  0, $FF, 1, $FF, 1,  $FF, 1, 0, 0
KmShY   .byte 0, 0, 0, $FF, 1,  0, $FF, $FF, 1, 1,  0, 0, $FF, 1
KmRunA  .byte 0, 6, 5, 0, 2, 2
KmRunB  .byte 5, 14, 10, 3, 5, 3

; The tracks: for each centre, a dotted line from each place it has been to
; the next. This unit makes the next piece ready; KI is the centre and KTS
; the move.
        SUBROUTINE
KmTrack lda KTS
        cmp KHN
        bcc .piece
        lda #0                  ; this centre's track is drawn: the next centre's
        sta KTS
        inc KI
        lda KI
        cmp KK
        bcc KmTrack
        lda #0                  ; all drawn: the centres' marks
        sta KI
        lda #KJ_MARKS
        sta KJOB
        rts
.piece  lda KI
        asl
        asl
        asl
        asl
        ora KTS
        sta KTMP                ; where the piece starts, in the track
        jsr .at
        lda LX1
        sta LX
        lda LY1
        sta LY
        inc KTMP
        jsr .at
        lda #$40                ; dotted
        jsr KmLine0
        lda #KJ_TLINE
        sta KJOB
        rts
.at     ldy KTMP                ; place KTMP of the tracks, on screen, into LX1, LY1
        ldx #1
        jsr RamRd
        pha
        lda KTMP
        ora #$80
        tay
        ldx #1
        jsr RamRd
        tay
        pla
        jmp KmScr

; A piece of track, eight steps a unit.
KmTLine jsr KmLineU
        bcc .more
        inc KTS
        lda #KJ_TRACK
        sta KJOB
.more   rts

; Draw the centres' marks from centre KI on: an X five dots across. The
; points and the starts keep every centre at least two dots from the
; picture's edges. While the player is placing them, only those that are down.
        SUBROUTINE
KmMarks ldx KK
        lda KMODE
        beq .all
        ldx #0                  ; (placing points: none)
        cmp #2
        beq .all
        ldx KPL
.all    cpx KI
        beq .end
        bcc .end
        ldx KI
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
        rts
.end    lda #0                  ; the picture is drawn. An assign goes on to its points
        sta KJOB
        lda KASG
        beq .x
        lda #0
        sta KASG
        sta KI
        lda KN
        beq .x
        lda #KJ_DIST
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

; KmPoint: point X's place into KPX, KPY, and on screen into LX1, LY1.
KmPoint txa
        pha
        tay
        ldx #0
        jsr RamRd
        sta KPX
        pla
        clc
        adc #K_PY
        tay
        ldx #0
        jsr RamRd
        sta KPY
        tay
        lda KPX
        jmp KmScr

; ASSIGN, first unit: the nearest centre to point KI. Distance squared is
; (x - cx)^2 + (y - cy)^2, each square from the lab's multiply.
        SUBROUTINE
KmDist  ldx KI
        jsr KmPoint
        lda #0
        sta KTMP                ; the centre
.c      ldx KTMP
        lda KPX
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
        lda KPY
        sec
        sbc KCY,x
        bcs .py
        eor #$FF
        adc #1
.py     sta mw
        sta mb
        lda #0
        sta mw+1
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
; total; and the point's group.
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
        lda KI                  ; the point's group: has it changed?
        clc
        adc #K_GRP
        tay
        sty KTMP
        ldx #0
        jsr RamRd
        cmp KBEST
        beq .same
        inc KMOVED
        ldy KTMP
        lda KBEST
        ldx #0
        jsr RamWr
.same   lda #KJ_PMARK
        sta KJOB
        rts

; ASSIGN, third unit: the point's mark. Then the next point, or the assign is over.
        SUBROUTINE
KmPMark ldx KI
        jsr KmPoint
        lda KBEST
        jsr KmShape
        inc KI
        lda KI
        cmp KN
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

; KmLine0: make a line ready, from (LX, LY) to (LX1, LY1). A = $40 for a
; dotted one, as the tracks are; 0 would be solid.
        SUBROUTINE
KmLine0 sta LDIR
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
        rts

; KmLineU: up to eight steps of the line. Carry set when its last dot is drawn.
        SUBROUTINE
KmLineU lda #8
        sta KTMP
.dot    bit LDIR
        bvc .plot
        lda LDIR                ; dotted: every other dot, the first one drawn
        eor #4
        sta LDIR
        and #4
        beq .noplot
.plot   ldx LX
        ldy LY
        jsr Plot
.noplot lda LX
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
        clc
        rts
.end    sec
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

; MOVE: each centre to the middle of its points. KI = centre x 9 + part.
; Parts 0 to 7 add up eight points each; part 8 divides, and adds the new
; place to the centre's track.
        SUBROUTINE
KmMove  lda KI
        ldx #0
.c9     cmp #9                  ; centre = KI / 9, part = what is left
        bcc .have
        sbc #9
        inx
        bne .c9
.have   stx KBEST               ; the centre (KBEST is free in a move)
        cmp #8
        beq .divide
        tay
        bne .sum
        sta KSUMX               ; part 0: start the sums (A is 0)
        sta KSUMX+1
        sta KSUMY
        sta KSUMY+1
        sta KCNT
.sum    tya
        asl
        asl
        asl
        sta KTMP+1              ; the part's first point
        lda #8
        sta LERR                ; a counter (no line is being drawn)
.p      lda KTMP+1
        cmp KN
        bcs .skip
        adc #K_GRP              ; (carry is clear)
        tay
        ldx #0
        jsr RamRd
        cmp KBEST
        bne .skip
        ldy KTMP+1
        ldx #0
        jsr RamRd
        clc
        adc KSUMX
        sta KSUMX
        bcc .sx
        inc KSUMX+1
.sx     lda KTMP+1
        clc
        adc #K_PY
        tay
        ldx #0
        jsr RamRd
        clc
        adc KSUMY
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
        jsr KmDiv
        ldx KBEST
        sta KCX,x
        lda KSUMY
        sta mw
        lda KSUMY+1
        sta mw+1
        jsr KmDiv
        ldx KBEST
        sta KCY,x
.stay   lda KHN                 ; its new place joins its track. A full track forgets its last place
        cmp #K_HIST-1
        bcs .full
        adc #1                  ; (carry is clear)
.full   sta KTMP
        lda KBEST
        asl
        asl
        asl
        asl
        ora KTMP
        sta KTMP
        tay
        ldx KBEST
        lda KCX,x
        ldx #1
        jsr RamWr
        lda KTMP
        ora #$80
        tay
        ldx KBEST
        lda KCY,x
        ldx #1
        jsr RamWr
        inc KI
        ldx KBEST
        inx
        cpx KK
        bne .x
        lda KHN
        cmp #K_HIST-1
        bcs .hn
        inc KHN
.hn     lda #0                  ; all moved: an assign comes next, and the
        sta KPHASE              ; picture is drawn again without spokes
        jmp KmRedraw
.x      rts

; KmDiv: mw / KCNT, rounded down. The answer fits a byte.
KmDiv   lda #0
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

; ---------------------------------------------------------------- tables
KmMin   .byte 0, 2, 0, 0
KmMax   .byte 5, 5, 3, 1
; Where each set's points are, in the K-means data slice.
KmSetLo .byte <KdSet0, <KdSet1, <KdSet2, <KdSet3, <KdSet4
KmSetHi .byte >KdSet0, >KdSet1, >KdSet2, >KdSet3, >KdSet4
