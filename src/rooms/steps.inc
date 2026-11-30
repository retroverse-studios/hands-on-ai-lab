; Twelve steps, from AI Toys' Drift Compounds, with its data: a job of 12
; steps, each right with chance p; a run that goes wrong stays wrong and
; still delivers. A checkpoint after step c catches a run whose first
; uncaught error was at c - 2 to c. 100 runs, a bead each: solid if right,
; hollow if silently wrong.
; docs/rooms/twelve-steps.md is the specification; sims/drift_model.py the
; model this must match run for run. The runs are the toy's, a table in
; slice SL_WSD read through FarRd.

; What the work is doing.
WJ_RAIL  = 0                    ; the 12 steps' boxes, one a unit
WJ_MARKS = 1                    ; the checkpoints: their rows cleared, then a flag and bracket each
WJ_CLEAR = 2                    ; the beads' rows cleared, ten a unit
WJ_BEADS = 3                    ; the runs, one a frame
WJ_IDLE  = 4
WJ_WIPE  = 5                    ; on the way in from help: rows 0-23 cleared, six a unit
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
WsNeed  .byte 25, 26, 26, 33, 0, 17

; ---------------------------------------------------------------- start
        SUBROUTINE
WsInit  lda #0
        sta WSROOM
        sta WSDIRTY
        ldx #11
.z      sta WSZERO,x
        dex
        bpl .z
        lda #3                  ; 95%
        sta WSSTOP
        lda #6
        sta WSCUR
        rts

        SUBROUTINE
WsFresh lda #0                  ; RESET: no checkpoints
        sta WSCP
        sta WSCP+1
        sta WSNCP
        lda #WJ_WIPE
        sta WSJOB
        lda #0
        sta WSK
        lda #$0F
        sta WSDIRTY
        rts

; WsAgain: the checkpoints drawn again and every run again. WsRerun: only
; the runs again.
        SUBROUTINE
WsAgain lda #WJ_MARKS
        bne .j
WsRerun lda #WJ_CLEAR
.j      sta WSJOB
        lda #0
        sta WSK
        sta WSBEAD
        sta WSOK
        lda #$0F
        ora WSDIRTY
        sta WSDIRTY
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
WsWork  ldx WSROOM
        bne .room
        cmp #0                  ; the help page, which this room draws itself
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta WSROOM
        jmp WsFresh
.help   lda WSDIRTY
        cmp #14
        bcs .hx
        TIME_LEFT TEXT_TICKS
        bcs .hgo
.hx     rts
.hgo    lda WSDIRTY
        lsr
        tax
        lda WsHRow,x
        sta trow
        lda #0
        bcc .hc
        lda #12
.hc     sta tcol
        lda WSDIRTY             ; half line n: 12 characters from WsHelp + 12 n
        asl
        asl
        sta WSTMP
        asl
        adc WSTMP
        adc #<WsHelp
        sta tptr
        lda #>WsHelp
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jsr DrawStr
        inc WSDIRTY
        jmp .help
.room   sta WSTMP+2             ; which spell: a run a frame, in the first
        cmp #0
        bne .sched
        jsr WsInput
.sched  lda WSDIRTY             ; text first
        beq .job
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr WsText
        jmp .sched
.job    ldx WSJOB
        cpx #WJ_IDLE
        beq .out
        cpx #WJ_BEADS
        bne .go
        lda WSTMP+2             ; a run a frame
        bne .out
        inc WSTMP+2
.go     lda INTIM
        bmi .out
        cmp WsNeed,x
        bcc .out
        jsr .call
        jmp .sched
.call   lda WsJobHi,x
        pha
        lda WsJobLo,x
        pha
.out    rts

WsJobLo .byte <(WsBox-1), <(WsMarks-1), <(WsClear-1), <(WsBead-1), 0, <(WsWipe-1)
WsJobHi .byte >(WsBox-1), >(WsMarks-1), >(WsClear-1), >(WsBead-1), 0, >(WsWipe-1)

; WsWipe: rows 6 k to 6 k + 5 cleared, k = WSK; four units. Then the boxes.
        SUBROUTINE
WsWipe  lda WSK
        asl
        sta WSTMP
        asl
        adc WSTMP
        sta WSTMP
        lda #6
        sta WSTMP+1
.r      lda WSTMP
        eor #$FF
        sec
        adc #79
        tay
        jsr PutRow
        inc WSTMP
        dec WSTMP+1
        bne .r
        inc WSK
        lda WSK
        cmp #4
        bne .x
        lda #0
        sta WSK
        lda #WJ_RAIL
        sta WSJOB
.x      rts
WsHRow  .byte 0, 16, 24, 32, 48, 56, 72

; ---------------------------------------------------------------- the picture
; WsBox: step k's box, k = WSK / 2: six by six dots, rows 9-14, from
; column 8 k + 1. Its top and bottom when WSK is even, its sides when odd.
        SUBROUTINE
WsBox   lda WSK
        and #$FE
        asl
        asl
        sta WSTMP               ; its left, less 1
        lda #5
        sta WSTMP+1
        lda WSK
        lsr
        bcs .side
.d      lda WSTMP               ; top and bottom
        sec
        adc WSTMP+1
        tax
        ldy #9
        jsr Plot
        lda WSTMP
        sec
        adc WSTMP+1
        tax
        ldy #14
        jsr Plot
        dec WSTMP+1
        bpl .d
        bmi .done
.side   ldx WSTMP               ; left and right
        inx
        lda #9
        clc
        adc WSTMP+1
        tay
        jsr Plot
        lda WSTMP
        clc
        adc #6
        tax
        lda #9
        clc
        adc WSTMP+1
        tay
        jsr Plot
        dec WSTMP+1
        bpl .side
.done   inc WSK
        lda WSK
        cmp #24
        bne .x
        lda #0
        sta WSK
        lda #WJ_MARKS
        sta WSJOB
.x      rts

; WsMarks: steps 0 and 1, the flags' and brackets' rows cleared, six a unit;
; steps 2-13, for a checkpoint after step WSK - 1, if there is one, a flag in
; the gap after it, rows 1-7; steps 14-37, under steps c - 2 to c, its
; bracket, row 17, in two halves.
        SUBROUTINE
WsMarks ldx WSK
        cpx #2
        bcs .cp
        txa                     ; rows 0-7 and 16-19, six a unit
        asl
        sta WSTMP
        asl
        adc WSTMP
        tax
        lda #6
        sta WSTMP+1
.c      ldy WsClrRow,x
        jsr PutRow
        inx
        dec WSTMP+1
        bne .c
        inc WSK
        rts
.cp     cpx #14
        bcs .bk
        dex                     ; a flag: for step WSK - 1
        bne .c1
.bk     txa                     ; a bracket's half: for step (WSK - 14) / 2 + 1
        sbc #14
        lsr
        tax
        inx
.c1     lda WsBitLo-1,x         ; a checkpoint after step X?
        and WSCP
        bne .yes
        lda WsBitHi-1,x
        and WSCP+1
        bne .yes
        jmp .next
.yes    stx WSTMP+2             ; the step
        txa                     ; the flag: x = 8 s - 1
        asl
        asl
        asl
        sec
        sbc #1
        sta WSTMP
        lda WSK
        cmp #14
        bcs .br
        lda #7
        sta WSTMP+1
.p      ldx WSTMP
        ldy WSTMP+1
        jsr Plot
        dec WSTMP+1
        bne .p
        ldx WSTMP               ; its pennant
        dex
        ldy #1
        jsr Plot
        ldx WSTMP
        dex
        ldy #2
        jsr Plot
        jmp .next
.br     lda WSTMP+2             ; the bracket: from 8 (max(1, c - 2) - 1) + 1 to 8 c - 2
        sec
        sbc #2
        beq .one
        bcs .from
.one    lda #1
.from   asl
        asl
        asl
        sec
        sbc #7
        sta WSTMP+1             ; its left
        dec WSTMP               ; its right: 8 c - 2
        lda WSTMP
        sta WSTMP+2             ; this half's right
        lda WSK
        lsr
        lda WSTMP+1
        bcs .h2
        adc #10                 ; the first half: to left + 10 at most
        cmp WSTMP+2
        bcs .b
        sta WSTMP+2
        bcc .b
.h2     adc #10                 ; the second half: from left + 11, and the tick
        sta WSTMP+1
        cmp WSTMP+2
        beq .b
        bcs .tick
.b      ldx WSTMP+1
        ldy #17
        jsr Plot
        inc WSTMP+1
        lda WSTMP+1
        cmp WSTMP+2
        bcc .b
        beq .b
        lda WSK
        lsr
        bcc .next
.tick   ldx WSTMP               ; its end's tick
        ldy #16
        jsr Plot
.next   inc WSK
        lda WSK
        cmp #38
        bne .x
        lda #0
        sta WSK
        lda #WJ_CLEAR
        sta WSJOB
.x      rts

WsClrRow .byte 79-0, 79-1, 79-2, 79-3, 79-4, 79-5, 79-6, 79-7, 79-16, 79-17, 79-18, 79-19
WsBitLo .byte 1, 2, 4, 8, 16, 32, 64, 128, 0, 0, 0, 0
WsBitHi .byte 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 4, 8

; WsClear: the beads' rows, 24-63, ten a unit. Then the runs.
        SUBROUTINE
WsClear lda WSK                 ; rows 24 + 10 k on
        asl
        sta WSTMP
        asl
        asl
        adc WSTMP
        adc #24
        sta WSTMP
        lda #10
        sta WSTMP+1
.r      lda WSTMP
        eor #$FF
        sec
        adc #79
        tay
        jsr PutRow
        inc WSTMP
        dec WSTMP+1
        bne .r
        inc WSK
        lda WSK
        cmp #4
        bne .x
        lda #0
        sta WSBEAD
        sta WSOK
        lda #WJ_BEADS
        sta WSJOB
.x      rts

; WsBead: run WSBEAD through the twelve steps, and its bead drawn.
        SUBROUTINE
WsBead  ldx WSSTOP              ; its failed steps, from the toy's table
        lda WsBaseLo,x
        sta mw
        lda WsBaseHi,x
        sta mw+1
        lda WSBEAD
        asl
        tay
        ldx #SL_WSD
        jsr FarRd
        sta WSF
        iny
        ldx #SL_WSD
        jsr FarRd
        sta WSF+1
        lda #0
        sta WSW
        ldx #1                  ; step by step
.s      lsr WSF+1               ; went wrong here, and not wrong already: wrong from here
        ror WSF
        bcc .nf
        lda WSW
        bne .nf
        stx WSW
.nf     lda WSW                 ; wrong, and a checkpoint after this step?
        beq .next
        lda WsBitLo-1,x
        and WSCP
        bne .cp
        lda WsBitHi-1,x
        and WSCP+1
        beq .next
.cp     cpx #3                  ; it catches it if it went wrong at s - 2 or after
        bcc .fix
        txa
        sbc #2
        sta WSTMP
        lda WSW
        cmp WSTMP
        bcc .next
.fix    lda #0
        sta WSW
.next   inx
        cpx #13
        bne .s
        lda WSW                 ; right: counted
        bne .draw
        inc WSOK
.draw   lda WSBEAD              ; its place: 28 + 4 column, 24 + 4 row
        ldy #0
.d10    cmp #10
        bcc .got
        sbc #10
        iny
        bne .d10
.got    asl
        asl
        adc #28
        sta WSTMP
        tya
        asl
        asl
        adc #24
        sta WSTMP+1
        lda #8                  ; three by three, the middle only if right
        sta WSTMP+2
.dot    ldx WSTMP+2
        cpx #4
        bne .pl
        lda WSW
        bne .no
.pl     lda WsDX,x
        clc
        adc WSTMP
        pha
        lda WsDY,x
        clc
        adc WSTMP+1
        tay
        pla
        tax
        jsr Plot
.no     dec WSTMP+2
        bpl .dot
        lda #$03
        ora WSDIRTY
        sta WSDIRTY
        inc WSBEAD
        lda WSBEAD
        cmp #100
        bne .x
        lda #WJ_IDLE
        sta WSJOB
.x      rts

WsDX    .byte 0, 1, 2, 0, 1, 2, 0, 1, 2
WsDY    .byte 0, 0, 0, 1, 1, 1, 2, 2, 2
WsBaseLo .byte <(WsRuns+0), <(WsRuns+200), <(WsRuns+400), <(WsRuns+600), <(WsRuns+800), <(WsRuns+1000), <(WsRuns+1200)
WsBaseHi .byte >(WsRuns+0), >(WsRuns+200), >(WsRuns+400), >(WsRuns+600), >(WsRuns+800), >(WsRuns+1000), >(WsRuns+1200)

; ---------------------------------------------------------------- the controls
; Left, right: the cursor along the gaps between steps. Fire: a checkpoint
; there, or taken away; four at most. Up, down: how reliable each step is.
; Each change: every run again. RESET: no checkpoints.
        SUBROUTINE
WsInput lda WSJOB               ; the cursor, in its gap, once the boxes are drawn
        beq .nc
        lda WSCUR
        asl
        asl
        asl
        sec
        sbc #1
        ldy #4
        jsr SetCursor
.nc     lda btnNew
        lsr
        bcc .nr
        jmp WsFresh
.nr     lda WSJOB
        bne .ok
        rts
.ok     lda btnNew              ; fire: a checkpoint, or none
        bpl .nf
        ldx WSCUR
        lda WsBitLo-1,x
        and WSCP
        bne .off
        lda WsBitHi-1,x
        and WSCP+1
        bne .off
        lda WSNCP               ; four at most
        cmp #4
        bcs .nf
        inc WSNCP
        lda WsBitLo-1,x
        ora WSCP
        sta WSCP
        lda WsBitHi-1,x
        ora WSCP+1
        sta WSCP+1
        jmp WsAgain
.off    dec WSNCP
        lda WsBitLo-1,x
        eor #$FF
        and WSCP
        sta WSCP
        lda WsBitHi-1,x
        eor #$FF
        and WSCP+1
        sta WSCP+1
        jmp WsAgain
.nf     lda joyNew
        bpl .nri
        lda WSCUR
        cmp #12
        beq .nri
        inc WSCUR
.nri    bit joyNew
        bvc .nle
        lda WSCUR
        cmp #1
        beq .nle
        dec WSCUR
.nle    lda joyNew
        and #$30
        beq .x
        and #$10
        bne .up
        lda WSSTOP
        beq .x
        dec WSSTOP
        jmp WsRerun
.up     lda WSSTOP
        cmp #6
        beq .x
        inc WSSTOP
        jmp WsRerun
.x      rts

; ---------------------------------------------------------------- the text
;   CORRECT   54  WRONG   46
;   STEP  95%    400 REVIEWS
; WsText: the lowest piece still to draw. 0: CORRECT. 1: WRONG. 2: the
; reliability. 3: the reviews.
        SUBROUTINE
WsText  ldx #0
        lda WSDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda WsTBit,x
        eor #$FF
        and WSDIRTY
        sta WSDIRTY
        lda #ST_ROW
        sta trow
        txa
        bne .n0
        sta tcol
        STR WsSRight, 8
        lda WSOK
        jmp WsNum
.n0     dex
        bne .n1
        lda #12
        sta tcol
        STR WsSWrong, 8
        sec
        lda WSBEAD
        sbc WSOK
        jmp WsNum
.n1     lda #KN_ROW
        sta trow
        dex
        bne .n2
        stx tcol                ; STEP and the reliability
        STR WsSStep, 4
        lda WSSTOP              ; eight characters: the two after it cleared
        asl
        asl
        asl
        adc #<WsStops
        sta tptr
        lda #>WsStops
        adc #0
        sta tptr+1
        lda #8
        sta tlen
        jmp DrawStr
.n2     lda #12                 ; the reviews: 100 a checkpoint
        sta tcol
        ldx WSNCP
        lda WsRev,x
        jsr WsNum3
        STR WsSRev, 8
        rts

; WsNum: A (0-100) as four characters, to the right, at tcol.
; WsNum3: A x 100 is the number: "   0", " 100" ... " 400".
        SUBROUTINE
WsNum   ldx #" "
        stx WSNUM
        ldx #"0"-1
.h      inx
        sec
        sbc #100
        bcs .h
        adc #100
        stx WSNUM+1
        ldx #"0"-1
.t      inx
        sec
        sbc #10
        bcs .t
        adc #10+"0"
        stx WSNUM+2
        sta WSNUM+3
        lda WSNUM+1
        cmp #"0"
        bne .draw
        lda #" "
        sta WSNUM+1
        lda WSNUM+2
        cmp #"0"
        bne .draw
        lda #" "
        sta WSNUM+2
.draw   lda #WSNUM
        sta tptr
        lda #0
        sta tptr+1
        lda #4
        sta tlen
        jmp DrawStr
WsNum3  tax
        lda #" "
        sta WSNUM
        cpx #0
        bne .some
        sta WSNUM+1             ; none: "   0"
        sta WSNUM+2
        lda #"0"
        sta WSNUM+3
        jmp .draw
.some   txa                     ; " n00"
        ora #"0"
        sta WSNUM+1
        lda #"0"
        sta WSNUM+2
        sta WSNUM+3
        jmp .draw

WsRev   .byte 0, 1, 2, 3, 4
WsTBit  .byte 1, 2, 4, 8
WsSRight .byte "CORRECT "
WsSWrong .byte "  WRONG "
WsSStep .byte "STEP"
WsSRev  .byte " REVIEWS"
WsStops .byte "  80%   ", "  85%   ", "  90%   ", "  95%   ", "  97%   ", "  99%   ", " 99.9%  "
WsHelp  .byte "      TWELVE STEPS      "
        .byte "EACH STEP OF A JOB IS   "
        .byte "RIGHT MOST OF THE TIME. "
        .byte "A WRONG STEP STAYS WRONG"
        .byte "LEFT, RIGHT, FIRE: CHECK"
        .byte "UP, DOWN: HOW RELIABLE. "
        .byte "FIRE TO START           "
