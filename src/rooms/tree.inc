; Decision tree: two kinds of point, parted by yes or no questions, each a
; straight line across or down the picture.
; docs/rooms/decision-tree.md is the specification; sims/tree_model.py the
; model this must match. All of it is counting: nothing is multiplied.
;
; A set's data, at (TP): 32 columns, 32 rows, then the same again for the
; 32 fresh points. Columns and rows are even, and a point's kind is bit 0 of
; its column byte. A region runs from its first column up to, not including,
; its end, which is even: so a column byte is in or out whatever its bit 0.
T_PX    = 0
T_PY    = 32
T_FX    = 64
T_FY    = 96
T_N     = 32
T_GAIN  = 3                     ; a question is worth asking if it puts this many more right
T_ROWS  = 54                    ; the picture the tree works in: rows 0-53

; The jobs. Each runs as units that fit the time left in a frame.
TJ_CLEAR        = 1             ; clear the picture: TI columns to go
TJ_POINTS       = 2             ; draw the points, one a unit
TJ_POP          = 3             ; take the next waiting region
TJ_COUNT        = 4             ; which points are in it, sixteen a unit
TJ_TRY          = 5             ; try the question at one point's place
TJ_DECIDE       = 6             ; choose the question, or none
TJ_LEAF         = 7             ; a finished region: count the fresh points it gets right, sixteen a unit
TJ_LINE         = 8             ; draw a question's line, eight dots a unit
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
; TJ_TRY's depends on how many points are in the region, and is worked out.
TrNeed  .byte 0, 17, 21, 4, 28, 0, 8, 24, 20

; ---------------------------------------------------------------- start
        SUBROUTINE
TrInit  lda #0
        sta TROOM
        sta TDIRTY
        sta TKNOB
        sta TJOB
        sta TSET
        sta TSTUCK
        sta TAUTO
        sta TWAIT
        lda #3
        sta TDEPTH
        rts

; TrFresh: the chosen set, no questions asked, the picture drawn again.
        SUBROUTINE
TrFresh ldx TSET
        lda TrSetLo,x
        sta TP
        lda TrSetHi,x
        sta TP+1
        lda #0
        sta TSP
        sta TDONE
        sta TWAIT
        sta TASKED
        sta TRIGHT
        sta TNEW
        lda #$FF
        sta cur
        lda #TJ_CLEAR
        sta TJOB
        lda #12
        sta TI
        lda #$3C                ; the two lower lines of text now; the top one after the clearing
        sta TDIRTY
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
TrWork  ldx TROOM
        bne .room
        cmp #0                  ; the help page
        bne .help
        lda btnNew
        bpl .help
        lda #1                  ; fire: into the room
        sta TROOM
        jmp TrFresh
.help   lda TDIRTY
        cmp #14
        bcs .out
        TIME_LEFT TEXT_TICKS
        bcc .out
        lda TDIRTY
        ldx #HELP_TREE
        jsr HelpStep
        inc TDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr TrInput
.sched  lda TDIRTY              ; text first
        beq .job
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr TrText
        jmp .sched
.job    ldx TJOB
        bne .unit
        lda TWAIT               ; idle. With AUTO, a waiting question is asked at once
        beq .out
        lda TAUTO
        beq .out
        TIME_LEFT 5
        bcc .out
        jsr TrAsk
        jmp .sched
.unit   cpx #TJ_TRY
        bne .tab
        lda TA                  ; trying a question: 33 ticks, and a quarter of one
        clc                     ; for each point in the region
        adc TB
        lsr
        lsr
        clc
        adc #33
        bne .have
.tab    lda TrNeed,x
.have   sta t0
        lda INTIM
        bmi .out
        cmp t0
        bcc .out
        jsr TrUnit
        jmp .sched
.out    rts

; ---------------------------------------------------------------- the controls
        SUBROUTINE
TrInput lda btnNew
        and #$01                ; RESET: this set again
        beq .noreset
        jmp TrFresh
.noreset
        lda btnNew
        bpl .nofire
        lda TWAIT               ; fire: ask the question that is ready
        beq .nofire
        jsr TrAsk
.nofire lda joyNew
        and #$C0                ; left or right: the next knob
        beq .noknob
        ldx TKNOB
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
.k      stx TKNOB
        lda TDIRTY
        ora #$30
        sta TDIRTY
.noknob lda joyNew
        and #$30                ; up or down: change it
        beq .done
        ldx TKNOB
        and #$10
        bne .up
        lda TKV,x
        cmp TrMin,x
        beq .done
        dec TKV,x
        jmp .changed
.up     lda TKV,x
        cmp TrMax,x
        beq .done
        inc TKV,x
.changed
        lda TDIRTY
        ora #$30
        sta TDIRTY
        cpx #3                  ; AUTO changes nothing else
        beq .done
        jmp TrFresh
.done   rts

; ---------------------------------------------------------------- the work
; TrUnit: one unit of job X.
        SUBROUTINE
TrUnit  lda TrJobHi,x
        pha
        lda TrJobLo,x
        pha
        rts

TrJobLo .byte 0, <(TrClear-1), <(TrPoints-1), <(TrPop-1), <(TrCount-1), <(TrTry-1), <(TrDecide-1), <(TrLeaf-1), <(TrLine-1)
TrJobHi .byte 0, >(TrClear-1), >(TrPoints-1), >(TrPop-1), >(TrCount-1), >(TrTry-1), >(TrDecide-1), >(TrLeaf-1), >(TrLine-1)

; Clear the picture's twelve columns, last first.
        SUBROUTINE
TrClear dec TI
        ldx TI
        bne .col
        lda #TJ_POINTS          ; (column 0 is this unit's; the points come next, from point 0)
        sta TJOB
        lda TDIRTY              ; and the top line of text, which was cleared with the picture
        ora #$03
        sta TDIRTY
.col    jmp ClearCol

; Draw point TI: a plus for one kind, a small box for the other. Then the
; whole picture is the first region.
        SUBROUTINE
TrPoints
        ldy TI
        lda (TP),y
        and #$FE
        sta mb                  ; its column
        tya
        ora #T_PY
        tay
        lda (TP),y
        sta t0                  ; its row
        ldy TI
        lda (TP),y
        lsr                     ; its kind
        bcc .plus
        lda #5                  ; a box: marks 5 to 12
        ldx #13
        bne .go
.plus   lda #0                  ; a plus: marks 0 to 4
        ldx #5
.go     sta TKIND
        stx pSL                 ; (scratch) where the marks stop
.m      ldx TKIND
        lda t0
        clc
        adc TrMarkY,x
        tay
        lda mb
        clc
        adc TrMarkX,x
        tax
        jsr Plot
        inc TKIND
        lda TKIND
        cmp pSL
        bne .m
        inc TI
        lda TI
        cmp #T_N
        bne .x
        lda #0                  ; all drawn: the first region is the whole picture
        sta TX0
        sta TY0
        sta TDP
        lda #96
        sta TX1
        lda #T_ROWS
        sta TY1
        lda #1
        sta TSP
        lda #TJ_POP
        sta TJOB
.x      rts

TrMarkX .byte 0, $FF, 1, 0, 0,  $FF, $FF, $FF, 0, 0, 1, 1, 1
TrMarkY .byte 0, 0, 0, $FF, 1,  $FF, 0, 1, $FF, 1, $FF, 0, 1

; Take the next waiting region, or finish.
        SUBROUTINE
TrPop   lda TSP
        bne .some
        lda #1                  ; none left: the tree is built
        sta TDONE
        lda #0
        sta TJOB
        lda #$FF
        sta cur
        lda TDIRTY
        ora #$0E
        sta TDIRTY
        rts
.some   dec TSP
        ldx TSP
        lda TX0,x
        sta CX0
        lda TX1,x
        sta CX1
        lda TY0,x
        sta CY0
        lda TY1,x
        sta CY1
        lda TDP,x
        sta CDP
        lda #0
        sta TMASK
        sta TMASK+1
        sta TMASK+2
        sta TMASK+3
        sta TA
        sta TB
        sta TI
        lda #TJ_COUNT
        sta TJOB
        rts

; TrIn: is the point whose column byte is at (TP),Y in the region? Carry
; clear if it is. Leaves the column byte in t0.
        SUBROUTINE
TrIn    lda (TP),y
        sta t0
        cmp CX0
        bcc .no
        cmp CX1
        bcs .out
        tya
        adc #32                 ; (carry is clear) its row
        tay
        lda (TP),y
        cmp CY0
        bcc .no
        cmp CY1
        rts
.no     sec
.out    rts

; Which points are in the region, sixteen a unit, and how many of each kind.
        SUBROUTINE
TrCount lda TI
        clc
        adc #16
        sta pSL                 ; (scratch) where this unit stops
        ldx TI
.p      txa
        tay
        jsr TrIn
        bcs .next
        ldy TrByte,x
        lda TMASK,y
        ora TrBitOf,x
        sta TMASK,y
        lsr t0
        bcc .a
        inc TB
        bne .next
.a      inc TA
.next   inx
        cpx pSL
        bne .p
        stx TI
        cpx #T_N
        bne .x
        lda TA                  ; all counted. One kind only, or deep enough: a finished region
        cmp TB
        bcc .min
        lda TB
.min    tax
        beq TrLeafStart
        lda CDP
        cmp TDEPTH
        bcs TrLeafStart
        lda #$FF                ; else every question is tried
        sta TSS
        lda #0
        sta TEE
        sta TAXIS
        sta TI
        lda #TJ_TRY
        sta TJOB
.x      rts

; TrLeafStart: the region is finished. It answers with its larger kind.
        SUBROUTINE
TrLeafStart
        ldx #0
        lda TA
        cmp TB
        bcs .k                  ; as many or more of kind 0: it answers 0
        inx
        lda TB
.k      stx TKIND
        clc
        adc TRIGHT              ; the points it gets right
        sta TRIGHT
        lda #0
        sta TI
        lda #TJ_LEAF
        sta TJOB
        rts

; Try one question: the next point in the region lends its column (or row),
; and the points at or below it are counted by kind.
        SUBROUTINE
TrTry   ldx TI
.find   cpx #T_N
        beq .axis
        ldy TrByte,x
        lda TMASK,y
        and TrBitOf,x
        bne .eval
        inx
        bne .find
.axis   lda #0                  ; this way is done: the other way, or decide
        sta TI
        lda TAXIS
        clc
        adc #32
        sta TAXIS
        cmp #64
        bne .x
        lda #TJ_DECIDE
        sta TJOB
.x      rts
.eval   stx TI
        txa
        clc
        adc TAXIS
        tay
        lda (TP),y
        ora #1
        sta mb                  ; the question's line: one past the point's column or row
        lda #0
        sta TLA
        sta TLB
        ldx #0
.j      ldy TrByte,x
        lda TMASK,y
        and TrBitOf,x
        beq .nj
        txa
        clc
        adc TAXIS
        tay
        lda (TP),y
        cmp mb
        beq .low
        bcs .nj
.low    txa
        tay
        lda (TP),y
        lsr
        bcc .la
        inc TLB
        bne .nj
.la     inc TLA
.nj     inx
        cpx #T_N
        bne .j
; On the low side TLA and TLB; on the high side what is left.
        lda TA
        sec
        sbc TLA
        sta pSL                 ; (scratch) high side, kind 0
        lda TB
        sec
        sbc TLB
        sta pSH                 ; high side, kind 1
        ora pSL
        beq .skip               ; nothing on the high side: not a question
        lda TLA                 ; wrong on the low side: the fewer kind
        cmp TLB
        bcc .m1
        lda TLB
.m1     sta t0
        lda pSL                 ; and on the high side
        cmp pSH
        bcc .m2
        lda pSH
.m2     clc
        adc t0
        sta t0                  ; the score: how many it leaves wrong
        lda TLA                 ; how evenly it splits: the smaller side
        clc
        adc TLB
        sta pDL
        lda pSL
        clc
        adc pSH
        cmp pDL
        bcc .ev
        lda pDL
.ev     sta pDL
        lda t0                  ; sharper than the sharpest? Or as sharp and more even?
        cmp TSS
        bcc .sharp
        bne .even
        lda TSE
        cmp pDL
        bcs .even
.sharp  lda t0
        sta TSS
        lda pDL
        sta TSE
        lda TAXIS
        sta TSAX
        lda mb
        sta TSAT
.even   lda TEE                 ; more even than the most even? Or as even and sharper?
        cmp pDL
        bcc .take
        bne .skip
        lda t0
        cmp TES
        bcs .skip
.take   lda t0
        sta TES
        lda pDL
        sta TEE
        lda TAXIS
        sta TEAX
        lda mb
        sta TEAT
.skip   lda TAXIS               ; the cursor shows the place just tried
        ldx mb
        inc TI
; TrCur: the cursor on the line at X, which cuts the way A, in the middle of the region.
TrCur   cmp #0
        bne .row
        lda CY0
        clc
        adc CY1
        lsr
        tay
        txa
        jmp SetCursor
.row    txa
        tay
        lda CX0
        clc
        adc CX1
        lsr
        jmp SetCursor

; Choose: the sharpest question if it is worth asking; else, if told to ask
; anyway, the most even; else none.
        SUBROUTINE
TrDecide
        lda TA
        cmp TB
        bcc .min
        lda TB
.min    sta t0                  ; how many the region gets wrong as it is
        lda TSS
        cmp #$FF
        beq .even
        lda t0
        sec
        sbc TSS
        cmp #T_GAIN
        bcc .even
        lda TSAX
        ldx TSAT
        jmp .ask
.even   lda TSTUCK
        beq .none
        lda TEE
        beq .none
        lda TEAX
        ldx TEAT
.ask    sta TQAX
        stx TQAT
        lda #1                  ; ready, and waiting for fire
        sta TWAIT
        lda #0
        sta TJOB
        lda TDIRTY
        ora #$02
        sta TDIRTY
        lda TQAX                ; the cursor shows where the line would go
        jmp TrCur
.none   jmp TrLeafStart

; TrAsk: ask the waiting question. The region becomes two, both waiting,
; and the question's line is drawn between them.
        SUBROUTINE
TrAsk   lda #0
        sta TWAIT
        inc TASKED
        ldx TSP
        ldy CDP
        iny
        lda CX0                 ; both start as the region, a question deeper
        sta TX0,x
        sta TX0+1,x
        lda CX1
        sta TX1,x
        sta TX1+1,x
        lda CY0
        sta TY0,x
        sta TY0+1,x
        lda CY1
        sta TY1,x
        sta TY1+1,x
        tya
        sta TDP,x
        sta TDP+1,x
        ldy TQAT
        iny                     ; one past the line: the near side's end and the far side's start
        lda TQAX
        bne .rows
        sty TX0,x               ; the far side waits; the near side is looked at first
        sty TX1+1,x
        lda CY0                 ; the line runs down the region
        sta TQLO
        lda CY1
        sta TQHI
        jmp .line
.rows   sty TY0,x
        sty TY1+1,x
        lda CX0
        sta TQLO
        lda CX1
        sta TQHI
.line   inx
        inx
        stx TSP
        lda #$FF
        sta cur
        lda #TJ_LINE
        sta TJOB
        lda TDIRTY
        ora #$03
        sta TDIRTY
        rts

; Draw the question's line, every other dot, eight a unit.
        SUBROUTINE
TrLine  lda #8
        sta TKIND
.d      lda TQAX
        bne .row
        ldx TQAT
        ldy TQLO
        jmp .p
.row    ldx TQLO
        ldy TQAT
.p      jsr Plot
        lda TQLO
        clc
        adc #2
        sta TQLO
        cmp TQHI
        bcs .done
        dec TKIND
        bne .d
        rts
.done   lda #TJ_POP
        sta TJOB
        rts

; A finished region: how many of the fresh points in it does its answer
; get right? Sixteen a unit.
        SUBROUTINE
TrLeaf  lda TI
        clc
        adc #16
        sta pSL
        ldx TI
.p      txa
        clc
        adc #T_FX
        tay
        jsr TrIn
        bcs .next
        lda t0
        and #1
        cmp TKIND
        bne .next
        inc TNEW
.next   inx
        cpx pSL
        bne .p
        stx TI
        cpx #T_N
        bne .x
        lda #TJ_POP
        sta TJOB
.x      rts

; ---------------------------------------------------------------- the text
; Three lines, six halves. TDIRTY bit 0, 1: "ASKED nn" and what it is doing.
; 2, 3: the score, when done. 4, 5: the knob line.
        SUBROUTINE
TrText  ldx #0
        lda TDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda TrBitOf,x
        eor #$FF
        and TDIRTY
        sta TDIRTY
        lda TrRow,x
        sta trow
        txa
        and #1
        beq .col
        lda #12
.col    sta tcol
        lda TrTextHi,x
        pha
        lda TrTextLo,x
        pha
        rts

TrRow   .byte 56, 56, ST_ROW, ST_ROW, KN_ROW, KN_ROW
TrTextLo .byte <(TrT0-1), <(TrT1-1), <(TrT2-1), <(TrT3-1), <(TrT4-1), <(TrT5-1)
TrTextHi .byte >(TrT0-1), >(TrT1-1), >(TrT2-1), >(TrT3-1), >(TrT4-1), >(TrT5-1)

        SUBROUTINE
TrT0    ldx #ST_TREE            ; "ASKED nn"
        jsr DataStr
        lda TASKED
        jmp TrNum
TrT1    ldx #ST_TREE+1          ; what it is doing
        lda TDONE
        bne TrStr
        inx
        lda TWAIT
        bne TrStr
        inx
        bne TrStr
TrT2    lda TDONE               ; "RIGHT nn/32", once done
        beq TrBlank
        ldx #ST_TREE+4
        lda TRIGHT
        bpl TrScore
TrT3    lda TDONE               ; "FRESH nn/32"
        beq TrBlank
        ldx #ST_TREE+5
        lda TNEW
TrScore pha
        jsr DataStr
        pla
        jsr TrNum
        ldx #ST_TREE+6
        bne TrStr
TrBlank ldx #ST_TREE+7
        bne TrStr
TrT4    ldx #ST_TREE+8          ; "< " and the knob's name: for SET, the set's
        jsr DataStr
        lda TKNOB
        bne .name
        lda TSET
        clc
        adc #4
.name   clc
        adc #ST_TREE+8          ; names: strings 9 to 11 the knobs', 12 to 15 the sets'
        tax
        bne TrStr
TrT5    ldx TKNOB               ; its value, and " > FIRE"
        beq .blank
        lda TKV,x
        clc
        adc TrValBase,x
        tax
        jsr DataStr
        ldx #ST_TREE+16
        bne TrStr
.blank  ldx #ST_TREE+17         ; SET's value is in its name
TrStr   jmp DataStr             ; string X of strings.inc, at tcol, trow

; TrNum: A (0-99) as two characters at tcol, no leading zero.
        SUBROUTINE
TrNum   ldx #" "
        cmp #10
        bcc .units
        ldx #"0"
.tens   sbc #10                 ; (carry is set)
        inx
        cmp #10
        bcs .tens
.units  ora #"0"
        sta TNUM+1
        stx TNUM
        lda #TNUM
        sta tptr
        lda #0
        sta tptr+1
        lda #2
        sta tlen
        jmp DrawStr

; ---------------------------------------------------------------- tables
TrByte  .byte 0,0,0,0,0,0,0,0, 1,1,1,1,1,1,1,1, 2,2,2,2,2,2,2,2, 3,3,3,3,3,3,3,3
TrBitOf .byte 1,2,4,8,16,32,64,128, 1,2,4,8,16,32,64,128
        .byte 1,2,4,8,16,32,64,128, 1,2,4,8,16,32,64,128

TrMin   .byte 0, 1, 0, 0
TrMax   .byte 3, 5, 1, 1
TrValBase .byte 0, ST_TREE+17, ST_TREE+23, ST_TREE+25   ; a knob's value as a string: this and the value

        include "tree_tables.inc"
