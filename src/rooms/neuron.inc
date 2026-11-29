; Dividing line: two kinds of point and one straight line between them.
; Each point it has wrong nudges the line: Rosenblatt's perceptron rule, so
; the room is one neuron, and the names in this file say so.
; docs/rooms/dividing-line.md is the specification; sims/neuron_model.py the
; model this must match. Every number is 16 bits, signed.
;
; A set's data, at (OP): 32 columns, then 32 rows. Both are even, and a
; point's kind is bit 0 of its column byte. They are the Decision tree's sets.
O_PY    = 32
O_N     = 32
O_ROWS  = 54                    ; the picture the line is drawn in: rows 0-53
O_CX    = 48                    ; a point's inputs are its column less this
O_CY    = 26                    ; and its row less this
O_BIAS  = 64                    ; a nudge moves the constant by this

; The jobs, in the order they follow one another after a nudge. Each runs as
; units that fit the time left in a frame.
OJ_CLEAR        = 1             ; clear the picture: OI columns to go. Only for a new set
OJ_ERASE        = 2             ; rub out the line as it was drawn, seven steps a unit
OJ_SETUP        = 3             ; work out the line the weights now give
OJ_DRAW         = 4             ; draw it, seven steps a unit
OJ_POINTS       = 5             ; draw the points again, one a unit: the rubbing out may have cut them
OJ_COUNT        = 6             ; count the points on the wrong side, one a unit
OJ_LOOK         = 7             ; show it points until one is wrong, one a unit
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
OnNeed  .byte 0, 17, 24, 14, 24, 21, 12, 19

; ---------------------------------------------------------------- start
        SUBROUTINE
OnInit  lda #0
        sta OROOM
        sta ODIRTY
        sta OKNOB
        sta OJOB
        sta OSET
        sta OAUTO
        lda #8
        sta OTILT
        lda #16
        sta OSLIDE
        rts

; OnNewSet: the chosen set on a cleared picture, and the line as the knobs have it.
        SUBROUTINE
OnNewSet
        ldx OSET
        lda NeSetLo,x
        sta OP
        lda NeSetHi,x
        sta OP+1
        jsr OnHand
        lda #OJ_CLEAR           ; clearing rubs the old line out too
        sta OJOB
        lda #12
        sta OI
        rts

; OnHand: the line as TILT and SLIDE have it. What was learned is forgotten.
        SUBROUTINE
OnHand  ldx OTILT
        ldy #0
        lda NeDirX,x
        sta OW1
        bpl .p1
        dey
.p1     sty OW1+1
        ldy #0
        lda NeDirY,x
        sta OW2
        bpl .p2
        dey
.p2     sty OW2+1
        lda OSLIDE              ; the constant: 128 for each step of SLIDE from the middle
        sec
        sbc #16
        cmp #$80
        ror
        sta OC+1
        lda #0
        ror
        sta OC
        lda #0
        sta OAT
        sta OLEARN
        sta ONUD
        sta ONUD+1
        lda #$FF
        sta OBEST
        sta cur
        lda #$35                ; all the text but WRONG and BEST, which come when they are counted
        sta ODIRTY
; OnRub: start rubbing out the line as it was drawn.
OnRub   lda #1
        sta OERASE
        lda #OJ_ERASE
        sta OJOB
; OnWalk0: the walk along the drawn line starts at column 0, row 0.
OnWalk0 lda #0
        sta OLX
        sta OLY
        lda ODF
        sta OF
        lda ODF+1
        sta OF+1
        rts

; OnLook0: start showing it points.
        SUBROUTINE
OnLook0 lda #0
        sta OSCAN
        lda #OJ_LOOK
        sta OJOB
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
OnWork  ldx OROOM
        bne .room
        cmp #0                  ; the help page
        bne .help
        lda btnNew
        bpl .help
        lda #1                  ; fire: into the room
        sta OROOM
        jmp OnNewSet
.help   lda ODIRTY
        cmp #14
        bcs .out
        TIME_LEFT TEXT_TICKS
        bcc .out
        lda ODIRTY
        ldx #HELP_NEURON
        jsr HelpStep
        inc ODIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr OnInput
.sched  lda ODIRTY              ; text first
        beq .job
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr OnText
        jmp .sched
.job    ldx OJOB
        bne .unit
        lda OAUTO               ; idle. With AUTO, it is shown points until it has learned
        beq .out
        lda OLEARN
        bne .out
        jsr OnLook0
        ldx OJOB
.unit   lda INTIM
        bmi .out
        cmp OnNeed,x
        bcc .out
        jsr OnUnit
        jmp .sched
.out    rts

; ---------------------------------------------------------------- the controls
        SUBROUTINE
OnInput lda btnNew
        and #$01                ; RESET: the line as the knobs have it
        beq .noreset
        jmp OnHand
.noreset
        lda btnNew
        bpl .nofire
        lda OJOB                ; fire: show it points until one is wrong
        ora OLEARN
        bne .nofire
        jsr OnLook0
.nofire lda joyNew
        and #$C0                ; left or right: the next knob
        beq .noknob
        ldx OKNOB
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
.k      stx OKNOB
        lda ODIRTY
        ora #$30
        sta ODIRTY
.noknob ldx OKNOB
        lda joyNew
        and #$30                ; up or down: change it
        bne .go
        cpx #1                  ; TILT and SLIDE go on changing while the stick is held,
        beq .hold               ; a step each time the new line has been drawn
        cpx #2
        bne .done
.hold   ldy OJOB
        beq .held
        cpy #OJ_POINTS
        bcc .done
.held   lda joy
        and #$30
        beq .done
.go     and #$10
        bne .up
        cpx #1
        beq .tdown
        lda OKV,x
        cmp OnMin,x
        beq .done
        dec OKV,x
        jmp .changed
.tdown  dec OTILT
        jmp .twrap
.up     cpx #1
        beq .tup
        lda OKV,x
        cmp OnMax,x
        beq .done
        inc OKV,x
        bne .changed
.tup    inc OTILT
.twrap  lda OTILT               ; TILT goes right round
        and #31
        sta OTILT
.changed
        txa
        beq .set
        cpx #3
        beq .auto
        jmp OnHand
.set    jmp OnNewSet
.auto   lda ODIRTY              ; AUTO changes nothing else
        ora #$34
        sta ODIRTY
.done   rts

; ---------------------------------------------------------------- the work
; OnUnit: one unit of job X.
        SUBROUTINE
OnUnit  lda OnJobHi,x
        pha
        lda OnJobLo,x
        pha
        rts

OnJobLo .byte 0, <(OnClear-1), <(OnLine-1), <(OnSetup-1), <(OnLine-1), <(OnPoints-1), <(OnCount-1), <(OnLook-1)
OnJobHi .byte 0, >(OnClear-1), >(OnLine-1), >(OnSetup-1), >(OnLine-1), >(OnPoints-1), >(OnCount-1), >(OnLook-1)

; Clear the picture's twelve columns, last first.
        SUBROUTINE
OnClear dec OI
        ldx OI
        bne .col
        lda #OJ_SETUP           ; (column 0 is this unit's)
        sta OJOB
        lda ODIRTY              ; the top line of text was cleared with the picture
        ora #$01
        sta ODIRTY
.col    jmp ClearCol

; OnMulAdd: OS += the weight at zero page X, times A. A is signed and under 64 in size.
        SUBROUTINE
OnMulAdd
        sta t0
        lda 0,x
        sta mw
        lda 1,x
        sta mw+1
        lda t0
        bpl .loop
        eor #$FF                ; a negative A: its size, and the weight turned over
        clc
        adc #1
        sta t0
        sec
        lda #0
        sbc mw
        sta mw
        lda #0
        sbc mw+1
        sta mw+1
.loop   lsr t0
        bcc .skip
        clc
        lda OS
        adc mw
        sta OS
        lda OS+1
        adc mw+1
        sta OS+1
.skip   asl mw
        rol mw+1
        lda t0
        bne .loop
        rts

; OnEval: is point X on the wrong side of the line? A = 1, and Z clear, if so.
; Leaves its column byte in pDL, and its two inputs in pSL and pSH.
        SUBROUTINE
OnEval  txa
        tay
        lda (OP),y
        sta pDL
        and #$FE
        sec
        sbc #O_CX
        sta pSL
        tya
        ora #O_PY
        tay
        lda (OP),y
        sec
        sbc #O_CY
        sta pSH
        lda OC
        sta OS
        lda OC+1
        sta OS+1
        ldx #OW1
        lda pSL
        jsr OnMulAdd
        ldx #OW2
        lda pSH
        jsr OnMulAdd
        ldx #0                  ; it says kind 1 if the sum is above 0
        lda OS+1
        bmi .say
        ora OS
        beq .say
        inx
.say    txa
        eor pDL
        and #1
        rts

; Work out the line the weights give: turn them so that the sum grows down
; the picture, and find the sum at column 0, row 0.
        SUBROUTINE
OnSetup ldx #5
.c      lda OW1,x
        sta OD1,x
        dex
        bpl .c
        lda OD2+1
        bmi .neg
        ora OD2
        bne .ok
        lda OD1+1
        bpl .ok
.neg    ldx #4
.n      sec
        lda #0
        sbc OD1,x
        sta OD1,x
        lda #0
        sbc OD1+1,x
        sta OD1+1,x
        dex
        dex
        bpl .n
.ok     lda ODF
        sta OS
        lda ODF+1
        sta OS+1
        ldx #OD1
        lda #256-O_CX
        jsr OnMulAdd
        ldx #OD2
        lda #256-O_CY
        jsr OnMulAdd
        lda OS
        sta ODF
        lda OS+1
        sta ODF+1
        lda #0
        sta OERASE
        lda #OJ_DRAW
        sta OJOB
        jmp OnWalk0

; Walk the drawn line, seven steps a unit, drawing it or rubbing it out.
; In each column: down while the sum is below 0, or up while the row above
; is not, a dot for each row passed; then a dot where it rests, and on a column.
        SUBROUTINE
OnLine  lda #7
        sta OKIND
.step   lda OF+1
        bpl .tryup
        lda OLY
        cmp #O_ROWS
        bcs .tryup
        inc OLY                 ; down a row
        clc
        lda OF
        adc OD2
        sta OF
        lda OF+1
        adc OD2+1
        sta OF+1
        lda OLY
        cmp #O_ROWS             ; (row 54 is under the picture)
        bcs .next
        bcc .moved
.tryup  lda OLY
        beq .rest
        sec
        lda OF
        sbc OD2
        tay
        lda OF+1
        sbc OD2+1
        bmi .rest
        sta OF+1                ; up a row
        sty OF
        dec OLY
.moved  lda OLX                 ; column 0 is where the walk finds the line: no dots on the way
        beq .next
        jsr OnDot
        jmp .next
.rest   lda OLY
        beq .on
        cmp #O_ROWS
        bcs .on
        jsr OnDot
.on     clc                     ; on a column
        lda OF
        adc OD1
        sta OF
        lda OF+1
        adc OD1+1
        sta OF+1
        inc OLX
        lda OLX
        cmp #96
        beq .end
.next   dec OKIND
        bne .step
        rts
.end    lda OERASE
        beq .drawn
        lda #OJ_SETUP           ; rubbed out: now the new line
        sta OJOB
        rts
.drawn  lda #0                  ; drawn: now the points again
        sta OI
        lda #OJ_POINTS
        sta OJOB
        rts

OnDot   ldx OLX
        ldy OLY
        lda OERASE
        bne .rub
        jmp Plot
.rub    jmp Unplot

; Draw point OI: a plus for one kind, a small box for the other.
        SUBROUTINE
OnPoints
        ldy OI
        lda (OP),y
        and #$FE
        sta mb                  ; its column
        tya
        ora #O_PY
        tay
        lda (OP),y
        sta t0                  ; its row
        ldy OI
        lda (OP),y
        lsr                     ; its kind
        bcc .plus
        lda #5                  ; a box: marks 5 to 12
        ldx #13
        bne .go
.plus   lda #0                  ; a plus: marks 0 to 4
        ldx #5
.go     sta OKIND
        stx pSL                 ; (scratch) where the marks stop
.m      ldx OKIND
        lda t0
        clc
        adc OnMarkY,x
        tay
        lda mb
        clc
        adc OnMarkX,x
        tax
        jsr Plot
        inc OKIND
        lda OKIND
        cmp pSL
        bne .m
        inc OI
        lda OI
        cmp #O_N
        bne .x
        lda #0                  ; all drawn: count the wrong ones
        sta OI
        sta ONEW
        lda #OJ_COUNT
        sta OJOB
.x      rts

OnMarkX .byte 0, $FF, 1, 0, 0,  $FF, $FF, $FF, 0, 0, 1, 1, 1
OnMarkY .byte 0, 0, 0, $FF, 1,  $FF, 0, 1, $FF, 1, $FF, 0, 1

; Count the points on the wrong side of the line, one a unit.
        SUBROUTINE
OnCount ldx OI
        jsr OnEval
        beq .right
        inc ONEW
.right  inc OI
        lda OI
        cmp #O_N
        bne .x
        lda ONEW
        sta OWRONG
        cmp OBEST
        bcs .nb
        sta OBEST
.nb     lda #0
        sta OJOB
        lda ODIRTY
        ora #$0A
        sta ODIRTY
.x      rts

; Show it the next point. Right: on to the next, and after a whole round of
; them it has learned. Wrong: the point is added to the weights, or taken
; from them, and the line is drawn again.
        SUBROUTINE
OnLook  ldx OAT
        jsr OnEval
        bne .nudge
        jsr .on
        inc OSCAN
        lda OSCAN
        cmp #O_N
        bne .x
        lda #1
        sta OLEARN
        lda #0
        sta OJOB
        lda #$FF
        sta cur
        lda ODIRTY
        ora #$04
        sta ODIRTY
.x      rts
.on     inc OAT
        lda OAT
        and #31
        sta OAT
        rts
.nudge  lda pDL
        lsr
        lda #O_BIAS
        bcs .add                ; a box it called a plus: the point is added
        lda #0                  ; a plus it called a box: taken away
        sec
        sbc pSL
        sta pSL
        lda #0
        sec
        sbc pSH
        sta pSH
        lda #256-O_BIAS
.add    ldx #4
        jsr OnAdd8
        ldx #0
        lda pSL
        jsr OnAdd8
        ldx #2
        lda pSH
        jsr OnAdd8
        lda ONUD+1              ; one more nudge, to 999
        cmp #$09
        bne .inc
        lda ONUD
        cmp #$99
        beq .full
.inc    sed
        clc
        lda ONUD
        adc #1
        sta ONUD
        lda ONUD+1
        adc #0
        sta ONUD+1
        cld
.full   ldy OAT                 ; the cursor on the point that did it
        lda (OP),y
        and #$FE
        pha
        tya
        ora #O_PY
        tay
        lda (OP),y
        tay
        pla
        jsr SetCursor
        jsr .on
        lda ODIRTY
        ora #$01
        sta ODIRTY
        jmp OnRub

; OnAdd8: the weight at OW1+X += A, signed.
OnAdd8  sta t0
        ldy #0
        lda t0
        bpl .p
        dey
.p      clc
        adc OW1,x
        sta OW1,x
        tya
        adc OW1+1,x
        sta OW1+1,x
        rts

; ---------------------------------------------------------------- the text
; Three lines, six halves. ODIRTY bit 0: NUDGES. 1: WRONG. 2: what it is
; doing. 3: BEST. 4, 5: the knob line.
        SUBROUTINE
OnText  ldx #0
        lda ODIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda OnBit,x
        eor #$FF
        and ODIRTY
        sta ODIRTY
        lda OnRow,x
        sta trow
        txa
        and #1
        beq .col
        lda #12
.col    sta tcol
        lda OnTextHi,x
        pha
        lda OnTextLo,x
        pha
        rts

OnBit   .byte 1, 2, 4, 8, 16, 32
OnRow   .byte 56, 56, ST_ROW, ST_ROW, KN_ROW, KN_ROW
OnTextLo .byte <(OnT0-1), <(OnT1-1), <(OnT2-1), <(OnT3-1), <(OnT4-1), <(OnT5-1)
OnTextHi .byte >(OnT0-1), >(OnT1-1), >(OnT2-1), >(OnT3-1), >(OnT4-1), >(OnT5-1)

        SUBROUTINE
OnT0    ldx #ST_NEURON          ; "NUDGES nnn"
        jsr DataStr
        lda #" "
        sta ONUM
        lda ONUD+1
        ora #"0"
        sta ONUM+1
        lda ONUD
        lsr
        lsr
        lsr
        lsr
        ora #"0"
        sta ONUM+2
        lda ONUD
        and #$0F
        ora #"0"
        sta ONUM+3
        ldx #1                  ; no leading noughts
.z      lda ONUM,x
        cmp #"0"
        bne OnFour
        lda #" "
        sta ONUM,x
        inx
        cpx #3
        bne .z
OnFour  lda #ONUM               ; the four characters of ONUM
        ldx #4
OnChars sta tptr
        stx tlen
        lda #0
        sta tptr+1
        jmp DrawStr
OnT1    ldx #ST_NEURON+1        ; "WRONG nn"
        lda OWRONG
        bpl OnScore
OnT3    ldx #ST_NEURON+2        ; "BEST  nn"
        lda OBEST
OnScore pha
        jsr DataStr
        pla
        jsr OnTwo
        lda #ONUM+2
        ldx #2
        bne OnChars
OnT2    ldx #ST_NEURON+5        ; what it is doing
        lda OLEARN
        bne OnStr
        dex
        lda OAUTO
        bne OnStr
        dex
        bne OnStr
OnT4    ldx #ST_TREE+8          ; "< " and the knob's name: for SET, the set's
        jsr DataStr
        ldx OKNOB
        lda OnName,x
        bne .name
        lda OSET
        clc
        adc #ST_TREE+12
.name   tax
        bne OnStr
OnT5    ldx OKNOB               ; its value, and " > FIRE"
        beq .blank
        cpx #3
        beq .auto
        lda #" "
        sta ONUM
        sta ONUM+1
        lda OTILT
        cpx #1
        beq .num
        lda OSLIDE              ; SLIDE is shown from -16 to 16
        sec
        sbc #16
        bcs .num
        eor #$FF
        adc #1                  ; (carry is clear)
        jsr OnTwo
        ldx #2                  ; the minus goes next to the number
        lda ONUM+2
        cmp #" "
        beq .sign
        dex
.sign   lda #"-"
        sta ONUM,x
        bne .four
.num    jsr OnTwo
.four   jsr OnFour
        jmp .fire
.auto   lda OAUTO
        clc
        adc #ST_TREE+25
        tax
        jsr DataStr
.fire   ldx #ST_TREE+16
        bne OnStr
.blank  ldx #ST_TREE+17         ; SET's value is in its name
OnStr   jmp DataStr             ; string X of strings.inc, at tcol, trow

; OnTwo: A (0-99) as two characters in ONUM+2 and +3, no leading nought.
        SUBROUTINE
OnTwo   ldx #" "
        cmp #10
        bcc .units
        ldx #"0"
.tens   sbc #10                 ; (carry is set)
        inx
        cmp #10
        bcs .tens
.units  ora #"0"
        sta ONUM+3
        stx ONUM+2
        rts

; ---------------------------------------------------------------- tables
OnMin   .byte 0, 0, 0, 0
OnMax   .byte 3, 31, 32, 1
OnName  .byte 0, ST_NEURON+6, ST_NEURON+7, ST_TREE+11   ; a knob's name as a string. 0: the set's

        include "neuron_tables.inc"
