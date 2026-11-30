; Every town: the travelling salesman. Towns at random, and a route
; through them all and home. The console improves the route by small
; changes: take two roads out and put two back the other way round, which
; reverses a stretch of the route (2-opt). UNTANGLE makes every change that
; shortens it until none does; COOLING makes changes at random, some that
; lengthen it, fewer as it cools, then untangles.
; docs/rooms/every-town.md is the specification; sims/route_model.py
; the model this must match change for change and dot for dot. This slice
; has the controls, the text and the drawing; rooms/route_search.inc, in a
; slice of its own, the dice, the towns, the distances and the search.
;
; The rooms' RAM: page 0 the distances, d(p, q) at p * 16 + q; page 1 the
; towns, across at 0-15 and down at 16-31.

RT_SEED   = $2600               ; the dice, as Nearly English's
RT_GAP    = 6                   ; towns at least this far apart, across or down
RT_EDGE   = 2                   ; and this far from the edge
RT_HOLD   = 40                  ; frames fire is held to pause
RT_STAGES = 9                   ; COOLING's stages; then it untangles

; What the work is doing.
RJ_TOWNS  = 0                   ; making towns, RTK of them so far
RJ_DIST   = 1                   ; their distances: the pair RTCH, RTCH+1
RJ_LEN    = 2                   ; the route's length
RJ_CLEAR  = 3                   ; clearing the picture, RTK columns to go
RJ_ROADS  = 4                   ; drawing road RTK
RJ_MARKS  = 5                   ; drawing town RTK
RJ_SEARCH = 6                   ; trying changes
RJ_CHANGE = 7                   ; a change made: two roads out, two in, line RTK
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
RtNeed  .byte 30, 15, 24, 17, 34, 26, 33, 33

; ---------------------------------------------------------------- start
        SUBROUTINE
RtInit  lda #0
        sta RTROOM
        sta RTDIRTY
        sta RTKNOB
        sta RTMETH
        sta RTRUN
        sta RTHOLD
        lda #1
        sta RTTOWN
        lda #<RT_SEED
        sta RTRNG
        lda #>RT_SEED
        sta RTRNG+1
        lda #$FF
        sta cur
        rts

; RtNew: new towns, as many as TOWNS says, and the route through them in
; the order they were made. RtRestart: the same towns, the route back to
; that order. Either way the search starts again.
        SUBROUTINE
RtNew   ldx RTTOWN
        lda RtTowns,x
        sta RTN
        lda #0
        sta RTK
        lda #RJ_TOWNS
        sta RTJOB
        beq .route
RtRestart
        lda #0
        sta RTK
        lda #RJ_LEN
        sta RTJOB
.route  ldx #0
.r      txa
        sta RTR,x
        inx
        cpx RTN
        bne .r
        lda #0                  ; the search from the start
        sta RTTRY
        sta RTTRY+1
        sta RTLEFT
        ldx RTMETH
        beq .u
        lda #0
        sta RTSTAGE
        beq RtTangle
.u      lda #RT_STAGES
        sta RTSTAGE
; RtTangle: untangling from the first change.
RtTangle
        lda #0
        sta RTI
        sta RTQUIET
        sta RTDONE
        sta RTLINE
        lda #2
        sta RTJ
        lda RTDIRTY
        ora #$07
        sta RTDIRTY
        rts

RtTowns .byte 8, 12, 16

; ---------------------------------------------------------------- each frame
        SUBROUTINE
RtWork  ldx RTROOM
        bne .room
        cmp #0                  ; the help page, which this room draws itself
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta RTROOM
        sta RTRUN
        lda #48
        sta RTCX
        lda #32
        sta RTCY
        lda #$3F
        sta RTDIRTY
        jsr RtCursor
        jmp RtNew
.help   lda RTDIRTY
        cmp #14
        bcs .hx
        TIME_LEFT TEXT_TICKS
        bcs .hgo
.hx     rts
.hgo    lda RTDIRTY
        lsr
        tax
        lda RtHRow,x
        sta trow
        lda #0
        bcc .hc
        lda #12
.hc     sta tcol
        lda RTDIRTY             ; half line n: 12 characters from RtHelp + 12 n
        asl
        asl
        sta RTT
        asl
        adc RTT
        adc #<RtHelp
        sta tptr
        lda #>RtHelp
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jsr DrawStr
        inc RTDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr RtInput
.sched  lda RTDIRTY             ; text first
        beq .job
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr RtText
        jmp .sched
.job    ldx RTJOB
        cpx #RJ_SEARCH
        bne .go
        lda RTRUN               ; searching: only while running, and not when done
        beq .out
        lda RTDONE
        bne .out
.go     lda INTIM
        bmi .out
        cmp RtNeed,x
        bcc .out
        jsr RtUnit
        jmp .sched
.out    rts

RtUnit  lda RtJobHi,x
        pha
        lda RtJobLo,x
        pha
        rts

RtJobLo .byte <(RtFarJ-1), <(RtFarJ-1), <(RtFarJ-1), <(RtClear-1), <(RtRoads-1), <(RtMarks-1), <(RtFarJ-1), <(RtChange-1)
RtJobHi .byte >(RtFarJ-1), >(RtFarJ-1), >(RtFarJ-1), >(RtClear-1), >(RtRoads-1), >(RtMarks-1), >(RtFarJ-1), >(RtChange-1)

; RtFarJ: job X is the search slice's: the towns, their distances, the
; length, a try.
RtFarJ  lda #SL_RSRCH
        jmp Far
RtHRow  .byte 0, 16, 24, 32, 48, 56, 72

; ---------------------------------------------------------------- the picture
        SUBROUTINE
RtClear dec RTK
        ldx RTK
        jsr ClearCol
        lda RTK
        bne .x
        sta RTLINE
        lda #1                  ; a clear picture: every road and town
        sta RTALL
        lda #RJ_ROADS
        sta RTJOB
.x      rts

; RtRoads: road RTK of the route, eight dots a unit. After the last road,
; the towns.
        SUBROUTINE
RtRoads lda RTLINE
        bne .draw
        ldx RTK
        lda RTR,x
        sta RTT
        inx
        cpx RTN
        bne .w
        ldx #0
.w      lda RTR,x
        ldx #0
        jsr RtRoad0
        lda RTALL
        bne .all
        jsr RtBox               ; mending: only a road whose box meets an undrawn one's
        jsr RtHit
        bcc .done
.all    lda #1
        sta RTLINE
.draw   jsr RtLineU
        bcc .x
.done   lda #0
        sta RTLINE
        inc RTK
        lda RTK
        cmp RTN
        bne .x
        lda #0
        sta RTK
        lda #RJ_MARKS
        sta RTJOB
.x      rts

; RtMarks: town RTK, a square of three by three dots. After the last, the
; search goes on.
        SUBROUTINE
RtMarks ldy RTK
        ldx #1
        jsr RamRd
        sta RTT
        dec RTT
        lda RTK
        clc
        adc #16
        tay
        ldx #1
        jsr RamRd
        sta RTT+1
        dec RTT+1
        lda RTALL
        bne .all
        lda RTT                 ; mending: only a town whose square meets an undrawn road's box
        sta RTNUM
        clc
        adc #2
        sta RTNUM+1
        lda RTT+1
        sta RTNUM+2
        clc
        adc #2
        sta RTNUM+3
        jsr RtHit
        bcc .next
.all    lda #8
        sta RTNUM
.m      ldx RTNUM
        lda RtM3a,x
        clc
        adc RTT
        tax
        ldy RTNUM
        lda RtM3b,y
        clc
        adc RTT+1
        tay
        jsr Plot
        dec RTNUM
        bpl .m
.next   inc RTK
        lda RTK
        cmp RTN
        bne .x
        lda #RJ_SEARCH
        sta RTJOB
        lda RTDIRTY
        ora #$07
        sta RTDIRTY
.x      rts

RtM3a   .byte 0, 1, 2, 0, 1, 2, 0, 1, 2
RtM3b   .byte 0, 0, 0, 1, 1, 1, 2, 2, 2

; RtChange: a change was made. Line RTK: undraw road a-b, undraw c-e, draw
; a-c, draw b-e. Then every road and town again, to mend where the undrawn
; roads crossed others.
        SUBROUTINE
RtChange lda RTLINE
        bne .draw
        ldx RTK
        ldy RtChP,x
        lda RTCH,y
        sta RTT
        ldy RtChQ,x
        lda RtChM,x
        pha
        lda RTCH,y
        tay
        pla
        tax
        tya
        jsr RtRoad0
        lda RTK                 ; an undrawn road: keep its box, for the mending
        cmp #2
        bcs .new
        asl
        asl
        tax
        lda RLX
        sta RTBX,x
        lda RLX1
        sta RTBX+1,x
        jsr RtBox
        lda RTNUM+2
        sta RTBX+2,x
        lda RTNUM+3
        sta RTBX+3,x
.new    lda #0
        sta RTALL
        lda #1
        sta RTLINE
.draw   jsr RtLineU
        bcc .x
        lda #0
        sta RTLINE
        inc RTK
        lda RTK
        cmp #4
        bne .x
        lda #0
        sta RTK
        lda #RJ_ROADS
        sta RTJOB
.x      rts

; RtBox: the road made ready's box into RTNUM: left, right, top, bottom.
; Keeps X.
        SUBROUTINE
RtBox   lda RLX
        sta RTNUM
        lda RLX1
        sta RTNUM+1
        lda RLY
        ldy RLY1
        cmp RLY1
        bcc .ok
        tay
        lda RLY1
.ok     sta RTNUM+2
        sty RTNUM+3
        rts

; RtHit: carry set if the box in RTNUM meets either undrawn road's box.
; Two boxes that do not meet have no dot in common.
        SUBROUTINE
RtHit   ldx #0
.b      lda RTNUM+1
        cmp RTBX,x
        bcc .no
        lda RTBX+1,x
        cmp RTNUM
        bcc .no
        lda RTNUM+3
        cmp RTBX+2,x
        bcc .no
        lda RTBX+3,x
        cmp RTNUM+2
        bcc .no
        sec
        rts
.no     txa
        clc
        adc #4
        tax
        cpx #8
        bne .b
        clc
        rts

RtChP   .byte 0, 2, 0, 1        ; a-b, c-e, a-c, b-e: places in RTCH
RtChQ   .byte 1, 3, 2, 3
RtChM   .byte $40, $40, 0, 0    ; undraw, undraw, draw, draw

; RtRoad0: make ready the road from town RTT to town A, to draw (X = 0) or
; undraw (X = $40). It always starts at the end further left, or higher if
; both are as far left, so undrawing takes away exactly what drawing put.
        SUBROUTINE
RtRoad0 stx RLDIR
        pha
        ldy RTT
        ldx #1
        jsr RamRd
        sta RLX
        lda RTT
        clc
        adc #16
        tay
        ldx #1
        jsr RamRd
        sta RLY
        pla
        sta RTT+1
        tay
        ldx #1
        jsr RamRd
        sta RLX1
        lda RTT+1
        clc
        adc #16
        tay
        ldx #1
        jsr RamRd
        sta RLY1
        lda RLX1                ; the left end first
        cmp RLX
        bcc .swap
        bne .ok
        lda RLY1
        cmp RLY
        bcs .ok
.swap   ldx RLX
        lda RLX1
        sta RLX
        stx RLX1
        ldx RLY
        lda RLY1
        sta RLY
        stx RLY1
.ok     lda RLX1                ; never leftwards
        sec
        sbc RLX
        sta RLDX
        lda RLY1
        sec
        sbc RLY
        bcs .dy
        eor #$FF
        adc #1
        pha
        lda RLDIR
        ora #2                  ; upwards
        sta RLDIR
        pla
.dy     sta RLDY
        lda RLDX
        cmp RLDY
        bcs .wide
        lda RLDIR
        ora #$80                ; taller than wide
        sta RLDIR
        lda RLDY
.wide   lsr
        sta RLERR               ; half the longer side
        rts

; RtLineU: up to eight dots of the road. Carry set when its last is done.
        SUBROUTINE
RtLineU lda #8
        sta RTT
.dot    ldx RLX
        ldy RLY
        bit RLDIR
        bvs .un
        jsr Plot
        jmp .moved
.un     jsr Unplot
.moved  lda RLX
        cmp RLX1
        bne .on
        lda RLY
        cmp RLY1
        beq .end
.on     bit RLDIR
        bmi .tall
        inc RLX                 ; wider: a step across, and sometimes one down or up
        lda RLERR
        sec
        sbc RLDY
        bcs .ex
        adc RLDX
        sta RLERR
        jsr .stepy
        jmp .next
.ex     sta RLERR
        jmp .next
.tall   jsr .stepy              ; taller: a step down or up, and sometimes one across
        lda RLERR
        sec
        sbc RLDX
        bcs .ey
        adc RLDY
        sta RLERR
        inc RLX
        jmp .next
.ey     sta RLERR
.next   dec RTT
        bne .dot
        clc
        rts
.end    sec
        rts
.stepy  lda RLDIR
        and #2
        bne .up
        inc RLY
        rts
.up     dec RLY
        rts

; ---------------------------------------------------------------- the controls
; Searching: the stick moves the cursor; a tap of fire moves the nearest
; town to it; fire held two thirds of a second pauses. Paused: left, right
; choose a knob; up, down change it; fire goes on. RESET: new towns.
        SUBROUTINE
RtInput lda RTJOB               ; the counts on the status line, every eighth frame while searching
        cmp #RJ_SEARCH
        bne .ctl
        lda frame
        and #7
        bne .ctl
        lda RTDIRTY
        ora #$03
        sta RTDIRTY
.ctl    lda btnNew
        lsr
        bcc .nr
        jmp RtNew
.nr     lda btnNew              ; fire
        bpl .held
        ldx #1
        lda RTRUN
        bne .down
        stx RTRUN               ; paused: go on
        ldx #$FF
.down   stx RTHOLD
        jmp .stick
.held   lda btn
        bpl .up
        lda RTHOLD              ; down: long enough, and it pauses
        beq .stick
        cmp #$FF
        beq .stick
        inc RTHOLD
        cmp #RT_HOLD-1
        bcc .stick
        lda #0
        sta RTRUN
        lda #$FF
        sta RTHOLD
        bne .stick
.up     lda RTHOLD              ; let go: a tap moves a town
        ldx #0
        stx RTHOLD
        tax
        beq .stick
        inx
        beq .stick
        jmp RtMove
.stick  lda RTRUN
        beq .knobs
        lda joy                 ; searching: the stick moves the cursor, a dot a frame
        and #$F0
        bne .move
        rts
.move   bpl .nright
        ldx RTCX
        cpx #96-1-RT_EDGE
        bcs .nright
        inc RTCX
.nright bit joy
        bvc .nleft
        ldx RTCX
        cpx #RT_EDGE+1
        bcc .nleft
        dec RTCX
.nleft  lda joy
        and #$20
        beq .ndown
        ldx RTCY
        cpx #64-1-RT_EDGE
        bcs .ndown
        inc RTCY
.ndown  lda joy
        and #$10
        beq .nup
        ldx RTCY
        cpx #RT_EDGE+1
        bcc .nup
        dec RTCY
.nup    jmp RtCursor
.knobs  lda joyNew
        and #$C0
        beq .nk
        lda RTKNOB
        eor #1
        sta RTKNOB
        lda RTDIRTY
        ora #$30
        sta RTDIRTY
.nk     lda joyNew
        and #$30
        beq .x
        ldx RTKNOB
        and #$10
        bne .upk
        lda RTKV,x
        beq .x
        dec RTKV,x
        jmp .changed
.upk    lda RTKV,x
        cmp RtMax,x
        beq .x
        inc RTKV,x
.changed
        lda RTDIRTY
        ora #$30
        sta RTDIRTY
        lda RTKNOB              ; TOWNS: new towns. METHOD: the same towns, from the start
        bne .meth
        jmp RtNew
.meth   jmp RtRestart
.x      rts

RtMax   .byte 2, 1

RtCursor
        lda RTCX
        ldy RTCY
        jmp SetCursor

; RtMove: the nearest town, across plus down, to the cursor; and the search
; untangles from there.
        SUBROUTINE
RtMove  lda RTJOB
        cmp #RJ_TOWNS
        beq .x
        lda #$FF
        sta RTT
        ldy #0
.n      sty RTNUM
        ldx #1
        jsr RamRd
        sec
        sbc RTCX
        bcs .a
        eor #$FF
        adc #1
.a      sta RTNUM+1
        lda RTNUM
        clc
        adc #16
        tay
        ldx #1
        jsr RamRd
        sec
        sbc RTCY
        bcs .b
        eor #$FF
        adc #1
.b      clc
        adc RTNUM+1
        cmp RTT
        bcs .nx
        sta RTT
        lda RTNUM
        sta RTNUM+2
.nx     ldy RTNUM
        iny
        cpy RTN
        bne .n
        ldy RTNUM+2
        lda RTCX
        ldx #1
        jsr RamWr
        lda RTNUM+2
        clc
        adc #16
        tay
        lda RTCY
        ldx #1
        jsr RamWr
        lda #RT_STAGES
        sta RTSTAGE
        lda #0
        sta RTCH
        lda #1
        sta RTCH+1
        lda #RJ_DIST
        sta RTJOB
        jmp RtTangle
.x      rts

; ---------------------------------------------------------------- the text
;   LEN 655 TRIES 2412  DONE
;   < TOWNS 16: 654 BILLION
; RtText: the lowest piece still to draw. 0: the length. 1: the tries. 2:
; DONE. 3: the labels. 4, 5: the knob line's halves.
        SUBROUTINE
RtText  ldx #0
        lda RTDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda RtBit,x
        eor #$FF
        and RTDIRTY
        sta RTDIRTY
        lda #ST_ROW
        sta trow
        txa
        bne .n0
        lda #4                  ; the length
        sta tcol
        lda RTLEN
        sta RTT
        lda RTLEN+1
        sta RTT+1
        jsr RtDec
        jmp .num
.n0     dex
        bne .n1
        lda #14                 ; the tries
        sta tcol
        lda RTTRY+1
        lsr
        lsr
        lsr
        lsr
        ora #"0"
        sta RTNUM
        lda RTTRY+1
        and #$0F
        ora #"0"
        sta RTNUM+1
        lda RTTRY
        lsr
        lsr
        lsr
        lsr
        ora #"0"
        sta RTNUM+2
        lda RTTRY
        and #$0F
        ora #"0"
        sta RTNUM+3
        jsr RtLeft
.num    lda #RTNUM
        sta tptr
        lda #0
        sta tptr+1
        lda #4
        sta tlen
        jmp DrawStr
.n1     dex
        bne .n2
        lda #18                 ; DONE, or not
        sta tcol
        lda RTDONE
        beq .nd
        STR RtSDone, 6
        rts
.nd     STR RtSBlank, 6
        rts
.n2     dex
        bne .n3
        stx tcol                ; the labels
        STR RtSLen, 4
        lda #8
        sta tcol
        STR RtSTries, 6
        rts
.n3     lda #KN_ROW             ; the knob line, a half: TOWNS by its value, or METHOD by its
        sta trow
        lda #0
        cpx #1
        bne .left
        lda #12
.left   sta tcol
        clc
        adc #<RtKnobs
        sta tptr
        lda #>RtKnobs
        adc #0
        sta tptr+1
        lda RTKNOB
        beq .t
        lda RTMETH
        clc
        adc #3
        bne .line
.t      lda RTTOWN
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

RtBit   .byte 1, 2, 4, 8, 16, 32

; RtDec: RTT, RTT+1 (under 10,000) as four characters in RTNUM, to the left.
        SUBROUTINE
RtDec   ldx #0
.d      ldy #"0"-1
.s      iny
        sec
        lda RTT
        sbc RtP10L,x
        sta RTT
        lda RTT+1
        sbc RtP10H,x
        sta RTT+1
        bcs .s
        lda RTT                 ; one too many: put it back
        adc RtP10L,x
        sta RTT
        lda RTT+1
        adc RtP10H,x
        sta RTT+1
        sty RTNUM,x
        inx
        cpx #3
        bne .d
        lda RTT
        ora #"0"
        sta RTNUM+3
; RtLeft: RTNUM without its leading noughts, to the left, spaces after.
RtLeft  ldx #0
.z      lda RTNUM,x
        cmp #"0"
        bne .sh
        inx
        cpx #3
        bne .z
.sh     ldy #0
.c      lda RTNUM,x
        sta RTNUM,y
        iny
        inx
        cpx #4
        bne .c
        lda #" "
.p      cpy #4
        beq .x
        sta RTNUM,y
        iny
        bne .p
.x      rts

RtP10L  .byte <1000, <100, <10
RtP10H  .byte >1000, >100, >10

RtSLen  .byte "LEN "
RtSTries .byte "TRIES "
RtSDone .byte "  DONE"
RtSBlank .byte "      "
RtKnobs .byte "< TOWNS  8: 2520 ROUTES "
        .byte "< TOWNS 12: 20 MILLION  "
        .byte "< TOWNS 16: 654 BILLION "
        .byte "< METHOD UNTANGLE > FIRE"
        .byte "< METHOD  COOLING > FIRE"
RtHelp  .byte "       EVERY TOWN       "
        .byte "VISIT EVERY TOWN ONCE,  "
        .byte "THEN HOME. TOO MANY WAYS"
        .byte "TO TRY: IT SWAPS ROADS. "
        .byte "MOVE THE DOT, FIRE: MOVE"
        .byte "A TOWN. HOLD: THE KNOBS "
        .byte "FIRE TO START           "

