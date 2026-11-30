; Threshold dial, from AI Toys' Threshold Dial, with its data: 1,000 units
; a day, 50 faulty, each given a fault score 0-100; every unit at or above
; the threshold is flagged. The good units are bars, a column a score; the
; faulty ones pins above, line A's and line B's. The threshold is a dotted
; line, drawn by turning dots over, so moving it leaves the rest as it was.
; docs/rooms/threshold-dial.md is the specification;
; sims/threshold_model.py the model whose numbers this must show. The
; counts, the text and the help page are in rooms/threshold_x.inc, a slice
; of their own, called through Far.

TD_REP   = 4                    ; frames between steps while the stick is held

; What the work is doing.
DJ_SCAN  = 0                    ; every threshold from 100 down: counts, and the presets
DJ_ROWS  = 1                    ; the picture, a row a unit
DJ_LINE  = 2                    ; the dotted line: undrawn, then drawn, a half a unit
DJ_IDLE  = 3
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
TdNeed  .byte 24, 33, 20, 0
TD_TEXT_T = 38                  ; a piece of text: the longest, a view's numbers, 36.1 measured

; ---------------------------------------------------------------- start
        SUBROUTINE
TdInit  lda #0
        sta TDROOM
        sta TDDIRTY
        rts

; TdFresh: the threshold at 50, the counts worked out again, the picture
; drawn. RESET.
        SUBROUTINE
TdFresh lda #50
        sta TDT
        lda #0
        sta TDVIEW
        sta TDPRE
        sta TDFP
        sta TDFP+1
        sta TDTP
        sta TDTPA
        sta TDBR
        sta TDBR+1
        sta TDJOB               ; (DJ_SCAN)
        lda #$FF
        sta TDOLD
        sta TDALL
        sta TDBC
        sta TDBC+1
        lda #100
        sta TDK
        lda #$7F
        sta TDDIRTY
        lda #0
        sta TDHALF
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
TdWork  ldx TDROOM
        bne .room
        cmp #0                  ; the help page, which this room draws itself
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta TDROOM
        jmp TdFresh
.help   lda TDDIRTY
        cmp #14
        bcs .hx
        TIME_LEFT TEXT_TICKS
        bcs .hgo
.hx     rts
.hgo    ldx #2                  ; half line TDDIRTY, from the counts' slice
        lda #SL_TDX
        jsr Far
        inc TDDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr TdInput
.sched  ldx TDJOB               ; the counts come first: the text needs them
        beq .go
        lda TDDIRTY
        beq .job
        TIME_LEFT TD_TEXT_T
        bcc .out
        ldx #1                  ; a piece of text, from the counts' slice
        lda #SL_TDX
        jsr Far
        jmp .sched
.job    cpx #DJ_IDLE
        beq .out
.go     lda INTIM
        bmi .out
        cmp TdNeed,x
        bcc .out
        jsr .call
        jmp .sched
.call   lda TdJobHi,x
        pha
        lda TdJobLo,x
        pha
.out    rts

TdJobLo .byte <(TdFarScan-1), <(TdRow-1), <(TdLine-1)
TdJobHi .byte >(TdFarScan-1), >(TdRow-1), >(TdLine-1)

; TdFarScan: six thresholds' counts, in the counts' slice.
TdFarScan
        ldx #0
        lda #SL_TDX
        jmp Far

; ---------------------------------------------------------------- the picture
; TdRow: picture row TDK, built a cell at a time and put down whole. Rows
; 27-63: the good units' bars, a column a score, standing on row 63. Rows
; 1, 3, 5, 7: line A's faults, a dot each, stacked down; rows 11, 13, 15:
; line B's. The rest empty. After row 63, the labels and the dotted line.
        SUBROUTINE
TdRow   ldx TDK
        lda TdRowK,x            ; at least this many, or 0 for an empty row
        sta TDTMP
        lda TdRowT,x            ; which table: 0 good, 1 line A, 2 line B
        tax
        lda TdTabLo,x
        sta TDPTR
        lda TdTabHi,x
        sta TDPTR+1
        lda TDHALF              ; the score and the byte this half starts at
        beq .h0
        lda #6
.h0     sta TDTMP+2
        asl
        asl
        asl
        tay
.b      lda #8
        sta TDTMP+1
.c      lda TDTMP               ; an empty row: nothing lit
        beq .off
        lda (TDPTR),y
        cmp TDTMP               ; carry: this score's count is at least it
        bcs .on
.off    clc
.on     rol TDTMP+3
        iny
        dec TDTMP+1
        bne .c
        ldx TDTMP+2
        lda TDTMP+3
        sta TDROW,x
        inc TDTMP+2
        lda TDTMP+2
        cmp #6
        beq .half
        cpy #96
        bne .b
        lda #0                  ; the second half done: down it goes
        sta TDHALF
        lda TDK
        eor #$FF
        sec
        adc #79
        tay
        jsr PutRow
        inc TDK
        lda TDK
        cmp #64
        bne .x
        lda #0
        sta TDK
        lda #DJ_LINE
        sta TDJOB
        lda #$20                ; the labels
        ora TDDIRTY
        sta TDDIRTY
.x      rts

.half   inc TDHALF              ; the first half done
        rts

TdTabLo .byte <TdGood, <TdFA, <TdFB
TdTabHi .byte >TdGood, >TdFA, >TdFB

; TdLine: the dotted line, rows 0, 2, ... 62 of its column, by turning dots
; over, eight a step. Steps 0-3: where it was, undrawn; 4-7: where the
; threshold is, drawn. Off the picture (above 95): not drawn. Then, if the threshold has
; moved again meanwhile, round again.
        SUBROUTINE
TdLine  lda TDK
        cmp #4
        bcc .old
        bne .new
        lda TDT                 ; step 4: where the threshold is now, kept for 5-7
        cmp #96
        bcc .k
        lda #$FF
.k      sta TDDRAW
.new    lda TDDRAW
        jmp .at
.old    lda TDOLD
.at     cmp #96
        bcs .next
        sta TDTMP               ; the column
        lda TDK
        and #3                  ; the quarter: rows 0-14, 16-30, 32-46, 48-62
        asl
        asl
        asl
        asl
        sta TDTMP+1
        lda #8
        sta TDTMP+2
.d      ldx TDTMP
        ldy TDTMP+1
        jsr FlipDot
        inc TDTMP+1
        inc TDTMP+1
        dec TDTMP+2
        bne .d
.next   inc TDK
        lda TDK
        cmp #8
        bne .x
        lda TDDRAW              ; drawn there
        sta TDOLD
        lda #0
        sta TDK
        lda TDT                 ; moved again? round again; else rest
        cmp #96
        bcc .cmp
        lda #$FF
.cmp    cmp TDOLD
        beq .idle
        rts
.idle   lda #DJ_IDLE
        sta TDJOB
.x      rts

; TdMoved: the threshold has changed: the line moves, the text follows.
        SUBROUTINE
TdMoved lda #$13
        ora TDDIRTY
        sta TDDIRTY
        lda TDJOB
        cmp #DJ_IDLE
        bne .x
        lda #0
        sta TDK
        lda #DJ_LINE
        sta TDJOB
.x      rts

; ---------------------------------------------------------------- the controls
; Left, right: the threshold down or up, held to repeat. Up, down: what the
; knob line shows. Fire: the next preset: highest accuracy, catch every
; fault, cheapest, flag nothing. RESET: the threshold at 50.
        SUBROUTINE
TdInput lda btnNew
        lsr
        bcc .nr
        jmp TdFresh
.nr     lda TDJOB               ; nothing until the counts are done
        beq .x
        lda btnNew              ; fire: the next preset
        bpl .nf
        ldx TDPRE
        lda TDBEST,x            ; (TDBEST, TDALL, TDCHEAP in the presets' order)
        cpx #3
        bne .p
        lda #100
.p      sta TDT
        inx
        txa
        and #3
        sta TDPRE
        jmp TdMoved
.nf     lda joyNew              ; up, down: the view
        and #$30
        beq .lr
        and #$10
        bne .vu
        ldx TDVIEW
        inx
        cpx #5
        bne .v
        ldx #0
        beq .v
.vu     ldx TDVIEW
        dex
        bpl .v
        ldx #4
.v      stx TDVIEW
        lda #$1C
        ora TDDIRTY
        sta TDDIRTY
.lr     lda joy                 ; left, right: the threshold, a step now and every 4 frames
        and #$C0
        bne .held
        lda #0
        sta TDREP
.x      rts
.held   lda TDREP
        beq .step
        dec TDREP
        rts
.step   lda #TD_REP
        sta TDREP
        bit joy
        bmi .right
        lda TDT
        beq .x
        dec TDT
        jmp TdMoved
.right  lda TDT
        cmp #100
        beq .x
        inc TDT
        jmp TdMoved


        include "threshold_tables.inc"
