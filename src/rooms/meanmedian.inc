; Mean vs median: twenty wages and the owner's. Raise the owner's pay and the
; mean walks past every wage in the building, while the median stays put.
; From AI Toys' Mean vs Median, with its twenty wages.
; docs/rooms/mean-vs-median.md is the specification; sims/meanmedian_model.py
; the model this must match.

MM_N     = 21
MM_LO    = 40
MM_HI    = 2000
MM_START = 260
MM_STAFF = 46                   ; the row the staff's marks stand on
MM_OWNER = 50                   ; the row of the owner's box
MM_TOP   = 8                    ; where the two lines start,
MM_MEDE  = 46                   ; and where the median's ends, and the mean's
MM_MEANE = 52

; Timer ticks: the longest time measured with `make run`, plus 2.
MM_CLEAR_T = 17
MM_SEQ_T   = 43                 ; any step of the working and drawing: 40.3 at most, measured, since Unplot became the kit's FlipDot's twin
MM_LAB_T   = 38                 ; a label, up to 14 characters
MM_NUM_T   = 20                 ; a number

; ---------------------------------------------------------------- start
        SUBROUTINE
MmInit  lda #0
        sta MMROOM
        sta MMDIRTY
        sta MMLAB
        sta MMJOB
        sta MMAXIS
        sta MMREP
        lda #<MM_START
        sta MMO
        lda #>MM_START
        sta MMO+1
        lda #$FF
        sta cur
        rts

; MmFull: the picture from nothing. MmMoved: the pay changed: work it out
; again, rub out what moved and draw it where it now is.
        SUBROUTINE
MmFull  lda #$FE                ; nothing is drawn, so nothing is rubbed out
        sta MMDM
        sta MMDD
        sta MMDO
        lda #12
        sta MMI
        lda #1
        bne .go
MmMoved lda #2
.go     sta MMJOB
        lda #0
        sta MMSEQ
        sta MMLON
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
MmWork  ldx MMROOM
        bne .room
        cmp #0                  ; the help page
        bne .help
        lda btnNew
        bpl .help
        lda #1                  ; fire: into the room
        sta MMROOM
        lda #$3C                ; the labels under the picture now; those in it when it is cleared
        sta MMLAB
        lda #$10
        sta MMDIRTY
        jmp MmFull
.help   lda MMDIRTY
        cmp #14
        bcs .out
        TIME_LEFT TEXT_TICKS
        bcc .out
        lda MMDIRTY
        ldx #HELP_MM
        jsr HelpStep
        inc MMDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr MmInput
.sched  lda MMLAB               ; text first: labels, then numbers
        beq .nums
        TIME_LEFT MM_LAB_T
        bcc .out
        jsr MmLabel
        jmp .sched
.nums   lda MMDIRTY
        beq .job
        TIME_LEFT MM_NUM_T
        bcc .out
        jsr MmNumber
        jmp .sched
.job    ldx MMJOB
        beq .out
        dex
        bne .seq
        TIME_LEFT MM_CLEAR_T
        bcc .out
        jsr MmClear
        jmp .sched
.seq    TIME_LEFT MM_SEQ_T
        bcc .out
        jsr MmSeq
        jmp .sched
.out    rts

; ---------------------------------------------------------------- the controls
; Left, right: the owner's pay, 5 a push; held, it goes on, after a while
; by 25 and then by 100. Fire: the other axis. RESET: the pay it started at.
        SUBROUTINE
MmInput lda btnNew
        lsr
        bcc .nr
        lda #<MM_START
        sta MMO
        lda #>MM_START
        sta MMO+1
        jmp MmMoved
.nr     lda btnNew
        bpl .nf
        lda MMAXIS
        eor #1
        sta MMAXIS
        lda MMDIRTY
        ora #$10
        sta MMDIRTY
        jmp MmFull
.nf     lda joy
        and #$C0
        bne .held
        sta MMREP
.x      rts
.held   lda joyNew
        and #$C0
        bne .go                 ; a fresh push always counts
        inc MMREP
        bne .r
        dec MMREP
.r      lda MMJOB               ; held: a step each time the picture is done
        bne .x
.go     ldx #5
        lda MMREP
        cmp #40
        bcc .step
        ldx #25
        cmp #100
        bcc .step
        ldx #100
.step   stx MMT
        bit joy
        bpl .left
        clc                     ; right: more, to 2,000 at most
        lda MMO
        adc MMT
        sta MMO
        bcc .hi
        inc MMO+1
.hi     lda MMO
        cmp #<(MM_HI+1)
        lda MMO+1
        sbc #>(MM_HI+1)
        bcc .done
        lda #<MM_HI
        sta MMO
        lda #>MM_HI
        sta MMO+1
        bne .done
.left   sec                     ; left: less, to 40 at least
        lda MMO
        sbc MMT
        sta MMO
        bcs .lo
        dec MMO+1
.lo     lda MMO+1
        bmi .floor
        bne .done
        lda MMO
        cmp #MM_LO
        bcs .done
.floor  lda #MM_LO
        sta MMO
        lda #0
        sta MMO+1
.done   jmp MmMoved

; ---------------------------------------------------------------- the work
; Clear the picture's twelve columns, last first. Then the labels in it.
        SUBROUTINE
MmClear dec MMI
        ldx MMI
        bne .col
        lda MMLAB               ; (column 0 is this unit's)
        ora #$03
        sta MMLAB
        lda MMDIRTY
        ora #$03
        sta MMDIRTY
        lda #2
        sta MMJOB
.col    jmp ClearCol

; MmSeq: the next unit of working and drawing: more of a line if one is
; under way, or else the next step.
        SUBROUTINE
MmSeq   lda MMLON
        beq .next
        jmp MmLineU
.next   ldx MMSEQ
        inc MMSEQ
        lda MmStepHi,x
        pha
        lda MmStepLo,x
        pha
        rts

MmStepLo .byte <(MmCalc-1), <(MmAbove-1), <(MmAbove-1), <(MmRubA-1), <(MmRubD-1), <(MmRubO-1)
        .byte <(MmStaff-1), <(MmStaff-1), <(MmStaff-1), <(MmStaff-1), <(MmStaff-1)
        .byte <(MmDrawO-1), <(MmDrawD-1), <(MmDrawA-1), <(MmEnd-1)
MmStepHi .byte >(MmCalc-1), >(MmAbove-1), >(MmAbove-1), >(MmRubA-1), >(MmRubD-1), >(MmRubO-1)
        .byte >(MmStaff-1), >(MmStaff-1), >(MmStaff-1), >(MmStaff-1), >(MmStaff-1)
        .byte >(MmDrawO-1), >(MmDrawD-1), >(MmDrawA-1), >(MmEnd-1)

; The sum, the mean, the median, and where each is drawn.
        SUBROUTINE
MmCalc  lda MMO
        sta MMSUM
        lda MMO+1
        sta MMSUM+1
        ldx #MM_N-2
.a      clc
        lda MMSUM
        adc MmWage,x
        sta MMSUM
        bcc .n
        inc MMSUM+1
.n      dex
        bpl .a
        clc                     ; the mean: (the sum + 10) / 21, so to the nearest
        lda MMSUM
        adc #MM_N/2
        sta r0
        lda MMSUM+1
        adc #0
        sta r1
        lda #0
        ldx #16
.d      asl r0
        rol r1
        rol
        cmp #MM_N
        bcc .dn
        sbc #MM_N
        inc r0
.dn     dex
        bne .d
        lda r0
        sta MMMEAN
        ldy #0                  ; the median. How many wages are below the owner's?
        ldx #MM_N-2
.m      lda MMO+1
        bne .is                 ; (256 or more: all of them)
        lda MmWage,x
        cmp MMO
        bcs .not
.is     iny
.not    dex
        bpl .m
        lda MmWage+10           ; more than ten: the eleventh wage is the middle one
        cpy #11
        bcs .med
        lda MmWage+9            ; fewer than ten: the tenth is
        cpy #10
        bne .med
        lda MMO                 ; just ten: the owner is
.med    sta MMMED
        lda MMMEAN
        jsr MmCol8
        sta MMCM
        lda MMMED
        jsr MmCol8
        sta MMCD
        lda MMO
        sta mw
        lda MMO+1
        sta mw+1
        jsr MmCol
        sta MMCO
        lda MMDIRTY
        ora #$0B
        sta MMDIRTY
        lda #0
        sta MMI
        sta MMABOVE
        rts

; MmCol: the column the pay in mw is drawn in, or $FF if it is off the
; picture. MmCol8: the same for a pay in A.
        SUBROUTINE
MmCol8  sta mw
        lda #0
        sta mw+1
MmCol   lda MMAXIS
        bne .wide
        lda mw+1                ; 0 to 200 across: pay * 123 / 256
        bne .off
        lda mw
        cmp #200
        bcs .off
        lda #123
        sta mb
        jsr MulQS
        lda r1
        rts
.off    lda #$FF
        rts
.wide   lda mw                  ; 0 to 2,000 across: pay * 3 / 64
        asl
        sta r0
        lda mw+1
        rol
        sta r1
        clc
        lda r0
        adc mw
        sta r0
        lda r1
        adc mw+1
        sta r1
        asl r0
        rol r1
        asl r0
        rol r1
        lda r1
        rts

; How many are paid more than the mean, the mean taken exactly: those whose
; pay times 21 is more than the sum. Eleven people a step.
        SUBROUTINE
MmAbove lda #11
        sta MMK
.p      ldx MMI
        cpx #MM_N
        bcs .end
        cpx #MM_N-1
        beq .own
        lda MmWage,x
        sta mw
        lda #0
        beq .hi
.own    lda MMO
        sta mw
        lda MMO+1
.hi     sta mw+1
        lda #MM_N
        sta mb
        jsr MulQS
        lda r2
        bne .yes
        lda MMSUM
        cmp r0
        lda MMSUM+1
        sbc r1
        bcs .no
.yes    inc MMABOVE
.no     inc MMI
        dec MMK
        bne .p
        rts
.end    lda MMDIRTY
        ora #$04
        sta MMDIRTY
        rts

; Rub out the mean's line, the median's, and the owner's mark, as they were drawn.
        SUBROUTINE
MmRubA  lda MMDM
        ldx #$82
        ldy #MM_MEANE
        bne MmLine
MmRubD  lda MMDD
        ldx #$81
        ldy #MM_MEDE
        bne MmLine
MmDrawD lda MMCD
        sta MMDD
        ldx #1
        ldy #MM_MEDE
        bne MmLine
MmDrawA lda MMCM
        sta MMDM
        ldx #2
        ldy #MM_MEANE
; MmLine: an upright line in column A, from the top row to row Y, X its
; step, with bit 7 to rub it out. Nothing if the column is $FE: not drawn.
MmLine  cmp #$FE
        beq .x
        sta MMLC
        stx MMLS
        sty MMLE
        lda #MM_TOP
        sta MMLR
        lda #1
        sta MMLON
.x      rts

; MmLineU: sixteen dots of the line.
        SUBROUTINE
MmLineU lda #16
        sta MMK
.d      ldx MMLC
        ldy MMLR
        jsr MmDot
        lda MMLS
        and #$7F
        clc
        adc MMLR
        sta MMLR
        lda MMLE
        cmp MMLR
        bcc .done
        dec MMK
        bne .d
        rts
.done   lda #0
        sta MMLON
        rts

; MmDot: the dot at column X, row Y: drawn, or rubbed out if MMLS bit 7 is set.
MmDot   bit MMLS
        bmi .rub
        jmp Plot
.rub    jmp Unplot

; The owner's mark: a box, or an arrow at the picture's edge if the owner is
; off it.
        SUBROUTINE
MmRubO  lda #0                  ; (and the staff start again from the first)
        sta MMI
        sta MMH
        lda #$FF
        sta MMPREV
        lda #$80
        sta MMLS
        lda MMDO
        cmp #$FE
        bne MmMark
        rts
MmDrawO lda #0
        sta MMLS
        lda MMCO
        sta MMDO
MmMark  cmp #$FF
        beq .arrow
        cmp #1                  ; the box is kept inside the picture
        bcs .lo
        lda #1
.lo     cmp #95
        bcc .hi
        lda #94
.hi     sta MMT
        lda #7
        sta MMK
.b      ldx MMK
        lda #MM_OWNER
        clc
        adc MmBoxY,x
        tay
        lda MMT
        clc
        adc MmBoxX,x
        tax
        jsr MmDot
        dec MMK
        bpl .b
        rts
.arrow  lda #4
        sta MMK
.a      ldx MMK
        ldy MmArrY,x
        lda MmArrX,x
        tax
        jsr MmDot
        dec MMK
        bpl .a
        rts

MmBoxX  .byte $FF, 0, 1, $FF, 1, $FF, 0, 1
MmBoxY  .byte $FF, $FF, $FF, 0, 0, 1, 1, 1
MmArrX  .byte 93, 94, 95, 94, 93
MmArrY  .byte 48, 49, 50, 51, 52

; The staff: a mark three dots tall each, heaped where they share a column.
; Four a step.
        SUBROUTINE
MmStaff lda #4
        sta MMK
.s      ldx MMI
        cpx #MM_N-1
        bcs .x
        lda MmWage,x
        jsr MmCol8
        cmp MMPREV
        bne .new
        lda MMH
        clc
        adc #4
        bne .h
.new    sta MMPREV
        lda #0
.h      sta MMH
        lda #2
        sta MMT
.put    lda #MM_STAFF
        sec
        sbc MMH
        sec
        sbc MMT
        tay
        ldx MMPREV
        jsr Plot
        dec MMT
        bpl .put
        inc MMI
        dec MMK
        bne .s
.x      rts

MmEnd   lda #0
        sta MMJOB
        rts

; ---------------------------------------------------------------- the text
;   MEAN    83  MEDIAN  65
;   ABOVE THE MEAN  7 OF 21
;   OWNER  260  AXIS 200
; MmLabel draws the lowest label that needs it; MmNumber the lowest number.
        SUBROUTINE
MmLabel ldx #0
        lda MMLAB
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda MmBit,x
        eor #$FF
        and MMLAB
        sta MMLAB
        lda MmLRow,x
        sta trow
        lda MmLCol,x
        sta tcol
        txa
        clc
        adc #ST_MM
        tax
        jmp DataStr

        SUBROUTINE
MmNumber
        ldx #0
        lda MMDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda MmBit,x
        eor #$FF
        and MMDIRTY
        sta MMDIRTY
        lda MmNRow,x
        sta trow
        lda MmNCol,x
        sta tcol
        lda #0
        sta mw+1
        lda MMMEAN,x            ; the mean, the median, how many above: a byte each
        cpx #3
        bcc .have
        bne .axis
        lda MMO+1               ; the owner's pay
        sta mw+1
        lda MMO
        jmp .have
.axis   lda #200                ; the axis: 200 or 2,000
        ldy MMAXIS
        beq .have
        lda #>2000
        sta mw+1
        lda #<2000
.have   sta mw
        ldx #0                  ; four digits, by taking each power of ten off
.dg     ldy #"0"-1
.sub    iny
        sec
        lda mw
        sbc MmPowLo,x
        sta mw
        lda mw+1
        sbc MmPowHi,x
        sta mw+1
        bcs .sub
        lda mw                  ; one too many: put it back
        adc MmPowLo,x
        sta mw
        lda mw+1
        adc MmPowHi,x
        sta mw+1
        sty MMNUM,x
        inx
        cpx #3
        bne .dg
        lda mw
        ora #"0"
        sta MMNUM+3
        ldx #0                  ; no leading noughts
.z      lda MMNUM,x
        cmp #"0"
        bne .draw
        lda #" "
        sta MMNUM,x
        inx
        cpx #3
        bne .z
.draw   lda #MMNUM
        sta tptr
        lda #0
        sta tptr+1
        lda #4
        sta tlen
        jmp DrawStr

MmBit   .byte 1, 2, 4, 8, 16, 32
MmLRow  .byte 56, 56, ST_ROW, ST_ROW, KN_ROW, KN_ROW
MmLCol  .byte 0, 12, 0, 18, 0, 12
MmNRow  .byte 56, 56, ST_ROW, KN_ROW, KN_ROW
MmNCol  .byte 6, 18, 14, 6, 18
MmPowLo .byte <1000, <100, <10
MmPowHi .byte >1000, >100, >10
; The twenty wages, in order, in thousands.
MmWage  .byte 38, 42, 45, 47, 50, 52, 55, 58, 60, 62, 65, 68, 72, 78, 85, 92, 105, 118, 135, 160
