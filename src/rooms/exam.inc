; Rigged exam: nearest neighbours, scored on the points they learnt from
; and on fresh ones. From AI Toys' Overfit, with its points.
; docs/rooms/rigged-exam.md is the specification; sims/exam_model.py the model.
;
; A spot is called a box or a plus as most of its k nearest training points
; are. The console finds the k nearest of 66 by counting them into 16
; buckets of distance, then counting again only the bucket that holds the
; k-th, a hex digit of the distance at a time, and only while the vote is
; still in doubt. At the same distance the earlier point counts first, as
; in the toy's sort.
;
; Its work: score all 126 points at every k (in the background, from the
; help page on), and the map, 576 cells, at the k shown. Scores and the
; map are kept, k by k, in the rooms' RAM, so a k comes back at once.

EF_WIPE  = 0
XF_HELP = 0                     ; the data slice's routines, through Far
XF_TEXT = 1
XF_BLINK = 2
XF_GLYPH = 3
XF_CELL = 4
XF_FIELD = 5
EF_SCORE = 1
EF_GLYPH = 2
EF_FIELD = 3
EF_IDLE  = 4
EX_NTR  = 66                    ; training points
EX_NPT  = 126                   ; all the points: training, then test
EX_TEXT = 37                    ; a step of a line: 33.6 at most, measured, and Far
EX_SRCH = 34                    ; a unit of the search or the scoring: 31 at most, measured
EX_BLK  = 30                    ; a point blinked: a box's eight dots
EX_RAMP = 3                     ; the scores' page of the rooms' RAM: 32 bytes a k
XS_DONE = 16                    ;   points scored
XS_TR   = 17                    ;   training points right
XS_TE   = 18                    ;   test points right
XS_FLO  = 19                    ;   the map's cells worked out
XS_FHI  = 20
XL_SCORE = 14                   ; ExFar's lines
XL_PROG = 15
XL_KNOB = 16
XL_VERD = 10
XL_CHECK = 13

ExNeed  .byte 17, EX_SRCH, 24, EX_SRCH, 0   ; each job's longest, measured, plus 2

        SUBROUTINE
ExInit  lda #0
        sta EXROOM
        sta EDIRTY
        sta EBUILT
        sta EQS
        sta EALL
        sta EVIEW
        sta ESP
        sta ESK
        sta EHV
        lda #3
        sta ESTOP
        lda #$FF
        sta EBSW
        ldx #6                  ; nothing scored, no map, at any k
.k      stx ETMP
        txa
        jsr ExBase
        adc #XS_FLO
        tay
        lda #0
        ldx #EX_RAMP
        jsr RamWr
        iny
        lda #0
        ldx #EX_RAMP
        jsr RamWr
        ldx ETMP
        dex
        bpl .k
        rts

; ExStart: into the room, or a new k or set of points: the picture again.
        SUBROUTINE
ExStart lda #EF_WIPE
        sta EFG
        lda #0
        sta EFK
        sta EBLINK
        sta EQS                 ; any search in hand is dropped, and its counts
        sta EHV
        sta EBUILT
        lda #$FF
        sta EBSW
        lda #7
        sta EDIRTY
        rts

        SUBROUTINE
ExWork  ldx EXROOM
        bne .room
        cmp #0
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta EXROOM
        jmp ExStart
.help   lda EDIRTY              ; the help page, then scoring behind it
        cmp #20
        bcs .bg
        TIME_LEFT EX_TEXT
        bcc .out
        ldx #XF_HELP            ; a step of it, in the data slice
        lda #SL_EXD
        jsr Far
        jmp .help
.bg     jsr ExBack
        bcs .bg
.out    rts
.room   cmp #0
        bne .sched
        jsr ExInput
.sched  lda EDIRTY              ; text, between searches: its line is in the search's bytes
        ora EBUILT
        beq .jobs
        lda EQS
        beq .tx
        cmp #3
        bne .jobs
.tx     TIME_LEFT EX_TEXT
        bcc .out
        ldx #XF_TEXT
        lda #SL_EXD
        jsr Far
        jmp .sched
.jobs   ldx EFG
        cpx #EF_IDLE
        beq .idle
        lda ExNeed,x
        cpx #EF_SCORE
        beq .q
        cpx #EF_FIELD
        bne .g
.q      jsr ExQNeed
.g      sta t0
        lda INTIM
        bmi .out
        cmp t0
        bcc .out
        jsr .call
        jmp .sched
.call   lda ExJobHi,x
        pha
        lda ExJobLo,x
        pha
        rts
.idle   lda EBSW
        cmp #$FF
        beq .bgr
        TIME_LEFT EX_BLK
        bcc .out
        ldx #XF_BLINK
        lda #SL_EXD
        jsr Far
        jmp .sched
.bgr    jsr ExBack
        bcs .sched
        rts

ExJobLo .byte <(ExWipe-1), <(ExFgScore-1), <(ExGlyphs-1), <(ExField-1)
ExJobHi .byte >(ExWipe-1), >(ExFgScore-1), >(ExGlyphs-1), >(ExField-1)

; ------------------------------------------------------------ the controls
; Left, right: k. Fire: the training or the test points. RESET: k = 9 and
; the training points. The blink's clock runs here, every frame.
        SUBROUTINE
ExInput lda EFG
        cmp #EF_IDLE
        bne .nb
        dec EBTIM
        bne .nb
        lda #24
        sta EBTIM
        lda EBLINK
        eor #1
        sta EBLINK
        lda #0
        sta EBSW
.nb     lda btnNew
        lsr
        bcc .nr
        lda #3
        sta ESTOP
        lda #0
        sta EVIEW
        jmp ExStart
.nr     lda btnNew
        bpl .nf
        lda EVIEW
        eor #1
        sta EVIEW
        jmp ExStart
.nf     lda joyNew
        and #$40
        beq .nl
        lda ESTOP
        beq .out
        dec ESTOP
        jmp ExStart
.nl     lda joyNew
        bpl .out
        lda ESTOP
        cmp #6
        bcs .out
        inc ESTOP
        jmp ExStart
.out    rts

; ------------------------------------------------------------ the screen's jobs
        SUBROUTINE
ExWipe  ldx EFK                 ; a column of the picture's top 64 rows
        jsr ClearCol
        inc EFK
        lda EFK
        cmp #12
        bne .out
        lda #EF_SCORE
        sta EFG
        lda #1
        ora EDIRTY
        sta EDIRTY
.out    rts

; ExFgScore: the points scored at the k shown, if they are not yet.
        SUBROUTINE
ExFgScore
        lda EALL
        bne .done
        jmp ExScore
.done   lda #EF_GLYPH           ; scored: the points
        sta EFG
        lda #0
        sta EFK
        lda #7
        ora EDIRTY
        sta EDIRTY
        rts

; ExGlyphs: point EFK of the set shown.
        SUBROUTINE
ExGlyphs
        lda EFK
        ldx EVIEW
        beq .t
        clc
        adc #EX_NTR
.t      sta ETMP+3
        lda #0
        sta EGM
        ldx #XF_GLYPH
        lda #SL_EXD
        jsr Far
        inc EFK
        lda EFK
        ldx EVIEW
        cmp ExSetN,x
        bne .out
        lda #EF_FIELD
        sta EFG
        lda #0
        sta EFC
        sta EFC+1
.out    rts
ExSetN  .byte 66, 60

; ExField: the map's next cell. Its search runs here; the rest, the cells
; already worked out, a new search set up, a result kept, in the data slice.
        SUBROUTINE
ExField lda EQS
        cmp #1
        bcc .far
        cmp #3
        bcs .far
        jmp ExQStep
.far    ldx #XF_FIELD
        lda #SL_EXD
        jmp Far

; ExBase: A = 32 A, and the carry clear.
ExBase  asl
        asl
        asl
        asl
        asl
        clc
        rts

; ExKindOf: A = point X's kind, 0 plus or 1 box.
ExKindOf
        cpx #EX_NTR
        bcs .t
        lda ExPK,x
        rts
.t      txa
        sec
        sbc #EX_NTR
        tay
        lda #<ExTK
        sta mw
        lda #>ExTK
        sta mw+1
        ldx #SL_EXD
        jmp FarRd

; ------------------------------------------------------------ scoring
; Every point at every k: point ESP at each k ESK in turn. The first search
; for a point counts its near points; while those counts stand, each next
; k starts from them at the walk, and most need no other count.

; ExBack: a step of the scoring, if there is time. Carry set if it did one.
        SUBROUTINE
ExBack  lda EALL
        bne .no
        lda #EX_SRCH
        jsr ExQNeed
        sta t0
        TIME_LEFT 0
        cmp t0
        bcc .no
        jsr ExScore
        sec
        rts
.no     clc
        rts

; ExQNeed: the time a unit of the search needs, given A for anything else:
; a count under way stops itself when time runs short, so 8 ticks start it,
; and a walk takes 16.
ExQNeed ldy EQS
        cpy #1
        bne .w
        lda #8
.w      cpy #2
        bne .o
        lda #18
.o      rts

; ExSetK: EK and EH for stop X.
ExSetK  lda ExKs,x
        sta EK
        clc
        adc #1
        lsr
        sta EH
        lda #0
        sta EQS
        rts

; ExScore: a step of scoring point ESP at stop ESK: its search, or its
; result kept.
        SUBROUTINE
ExScore lda EQS
        cmp #3
        beq .rec
        cmp #0
        bne .step
        lda ESP                 ; a new search
        bne .n
        jsr ExClrS              ; the first point: this k's bits and counts cleared
.n      ldx ESP
        cpx #EX_NTR
        bcs .t
        lda ExPX,x
        sta EQX
        lda ExPY,x
        sta EQY
        jmp .k
.t      txa
        sec
        sbc #EX_NTR
        sta ETMP
        tay
        lda #<ExTX
        sta mw
        lda #>ExTX
        sta mw+1
        ldx #SL_EXD
        jsr FarRd
        sta EQX
        ldy ETMP
        lda #<ExTY
        sta mw
        lda #>ExTY
        sta mw+1
        ldx #SL_EXD
        jsr FarRd
        sta EQY
.k      ldx ESK
        jsr ExSetK
        lda EHV                 ; this point's near counts still stand:
        beq .step               ; straight to the walk over them
        lda #1
        sta ELEV
        lda #0
        sta EP
        sta EACC
        sta EBK
        lda #2
        sta EQS
        rts
.step   jmp ExQStep
.rec    ldx ESP
        jsr ExKindOf
        eor ERES
        bne .wrong
        lda ESK                 ; right: its bit, and the count
        jsr ExBase
        sta ETMP+1
        lda ESP
        lsr
        lsr
        lsr
        clc
        adc ETMP+1
        tay
        sty ETMP+2
        ldx #EX_RAMP
        jsr RamRd
        sta ETMP
        lda ESP
        and #7
        tax
        lda BitMask,x
        ora ETMP
        ldy ETMP+2
        ldx #EX_RAMP
        jsr RamWr
        lda ETMP+1
        ldx ESP
        cpx #EX_NTR             ; the carry: 1 for a test point, so XS_TE
        adc #XS_TR
        tay
        sty ETMP+2
        ldx #EX_RAMP
        jsr RamRd
        clc
        adc #1
        ldy ETMP+2
        ldx #EX_RAMP
        jsr RamWr
.wrong  lda #0
        sta EQS
        inc ESK                 ; the next k
        lda ESK
        cmp #7
        bcc .out
        lda #0                  ; the next point: its counts are not this one's
        sta ESK
        sta EHV
        inc ESP
        lda ESP
        cmp #EX_NPT
        bne .prog
        lda #1                  ; every point at every k: the verdict can be given
        sta EALL
        lda #3
        ldx EXROOM
        beq .out
        ora EDIRTY
        sta EDIRTY
.out    rts
.prog   and #7                  ; on the screen, every eighth point
        bne .out
        lda EFG
        cmp #EF_SCORE
        bne .out
        lda #1
        ora EDIRTY
        sta EDIRTY
        rts

; ExClrS: stop ESK's bits and counts, 0.
ExClrS  lda ESK
        jsr ExBase
        sta ETMP+1
        lda #XS_TE
        sta ETMP+2
.c      lda ETMP+1
        clc
        adc ETMP+2
        tay
        lda #0
        ldx #EX_RAMP
        jsr RamWr
        dec ETMP+2
        bpl .c
        rts

; ------------------------------------------------------------ the search
; ExQStep: a unit of the search in hand.
        SUBROUTINE
ExQStep lda EQS
        bne .s1
        lda #1                  ; first the near points, distance < 4096,
        sta ELEV                ; by distance >> 8
        lda #0
        sta EP
        sta EACC
        sta EBK
        jmp ExClr
.s1     cmp #1
        bne .w
        jmp ExChunk
.w      jmp ExWalk

ExClr   ldx #31
        lda #0
.c      sta EXCA,x
        dex
        bpl .c
        sta EI
        sta EHV
        lda #1
        sta EQS
        rts

; ExChunk: training points counted into the buckets, while the frame has
; time: a point takes 2.5 ticks, or about 1 in the first count (ExNear).
        SUBROUTINE
ExChunk lda ELEV
        cmp #1
        bne .p
        lda EP
        bne .p
        jmp ExNear
.p      ldx EI
        lda ExPX,x              ; its distance: (dx^2 + dy^2) >> 1
        sec
        sbc EQX
        bcs .x
        eor #$FF
        adc #1
.x      tay
        lda ExSqLo,y
        sta EDL
        lda ExSqHi,y
        sta EDH
        lda ExPY,x
        sec
        sbc EQY
        bcs .y
        eor #$FF
        adc #1
.y      tay
        lda ExSqLo,y
        clc
        adc EDL
        sta EDL
        lda ExSqHi,y
        adc EDH
        ror
        sta EDH
        ror EDL
        lda ExPK,x
        sta EKB
        lda ELEV
        beq .l0
        cmp #2
        bcc .l1
        beq .l2
        cmp #3
        beq .l3
        lda EDH                 ; level 4: at exactly this distance, in order
        cmp EP
        bne .nx
        lda EDL
        cmp EP2
        bne .nx
        lda EREM
        beq .nx
        dec EREM
        lda EKB
        beq .nx
        inc EXCB
        bne .nx
.l0     lda EDH
        lsr
        lsr
        lsr
        lsr
        jmp .cnt
.l1     lda EDH
        lsr
        lsr
        lsr
        lsr
        cmp EP
        bne .nx
        lda EDH
        and #15
        jmp .cnt
.l2     lda EDH
        cmp EP
        bne .nx
        lda EDL
        lsr
        lsr
        lsr
        lsr
        jmp .cnt
.l3     lda EDH
        cmp EP
        bne .nx
        lda EDL
        lsr
        lsr
        lsr
        lsr
        cmp EP2
        bne .nx
        lda EDL
        and #15
.cnt    tax
        inc EXCA,x
        lda EKB
        beq .nx
        inc EXCB,x
.nx     inc EI
        lda EI
        cmp #EX_NTR
        beq .end
        lda INTIM
        bmi .out
        cmp #6
        bcc .out
        jmp .p
.end    lda ELEV
        cmp #4
        beq .ord
        lda #2
        sta EQS
.out    rts
.ord    lda EBK
        clc
        adc EXCB
        cmp EH
        lda #0
        rol
        sta ERES
        lda #3
        sta EQS
        rts

; ExNear: the first count, of the near points (distance < 4096) by
; distance >> 8, which ExChunk would make, but quicker: a point far in x
; or in y is passed at once, and the sum need only be its top byte.
        SUBROUTINE
ExNear
.p      ldy EI
        lda ExPX,y
        sec
        sbc EQX
        bcs .x
        eor #$FF
        adc #1
.x      cmp #91                 ; dx >= 91: dx^2 >= 8281, too far
        bcs .nx
        tax
        lda ExSqLo,x
        sta EDL
        lda ExSqHi,x
        sta EDH
        lda ExPY,y
        sec
        sbc EQY
        bcs .y
        eor #$FF
        adc #1
.y      cmp #91
        bcs .nx
        tax
        lda ExSqLo,x
        clc
        adc EDL
        lda ExSqHi,x
        adc EDH
        bcs .nx
        cmp #32                 ; dx^2 + dy^2 >= 8192: distance >= 4096
        bcs .nx
        lsr                     ; distance >> 8
        tax
        inc EXCA,x
        lda ExPK,y
        beq .nx
        inc EXCB,x
.nx     inc EI
        lda EI
        cmp #EX_NTR
        beq .end
        lda INTIM
        bmi .out
        cmp #6
        bcc .out
        jmp .p
.end    lda #1                  ; its counts kept for the next k
        sta EHV
        lda #2
        sta EQS
.out    rts

; ExWalk: the buckets, nearest first, to the one holding the k-th point.
; Its vote decided whatever is in it: the kind. Otherwise count that
; bucket again, by the next digit.
        SUBROUTINE
ExWalk  ldx #0
.b      lda EACC
        clc
        adc EXCA,x
        cmp EK
        bcs .cross
        sta EACC
        lda EBK
        clc
        adc EXCB,x
        sta EBK
        inx
        cpx #16
        bne .b
        lda #0                  ; fewer than k near points: all of them by >> 12
        sta EACC
        sta EBK
        sta ELEV
        jmp ExClr
.cross  stx ETMP                ; b
        lda EK
        sec
        sbc EACC
        sta ETMP+1              ; r, still to take
        lda EXCA,x
        sec
        sbc EXCB,x
        sta ETMP+2              ; the pluses in it
        lda ETMP+1
        sec
        sbc ETMP+2
        bcs .lo
        lda #0
.lo     clc                     ; the fewest boxes the k could hold
        adc EBK
        cmp EH
        bcs .one
        lda EXCB,x
        cmp ETMP+1
        bcc .hi
        lda ETMP+1
.hi     clc                     ; and the most
        adc EBK
        cmp EH
        bcc .zero
        ldy ELEV                ; in doubt: narrow to bucket b
        beq .n0
        dey
        beq .n1
        dey
        beq .n2
        lda EP2
        asl
        asl
        asl
        asl
        ora ETMP
        sta EP2
        lda ETMP+1
        sta EREM
        jmp .next
.n0     lda ETMP
        sta EP
        jmp .next
.n1     lda EP
        asl
        asl
        asl
        asl
        ora ETMP
        sta EP
        jmp .next
.n2     lda ETMP
        sta EP2
.next   inc ELEV
        jmp ExClr
.one    lda #1
        bne .res
.zero   lda #0
.res    sta ERES
        lda #3
        sta EQS
        rts

        include "exam_tables.inc"
        SUBROUTINE
