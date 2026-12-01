; Good or bad: a phrase's words add up to a verdict.
; docs/rooms/good-or-bad.md is the specification; sims/words_model.py the model.
;
; Twelve words, each with a weight. A phrase of up to four is GOOD if its
; weights add up above 0, BAD below, and ??? at 0. Taught your verdict, it
; moves each of the phrase's words one step your way, but only when it was
; wrong: the perceptron's rule, with words for its inputs.

GJ_WIPE  = 0                    ; the help page cleared, a strip a unit
GJ_SCALE = 1                    ; the meter's scale, ten dots a unit
GJ_NEEDLE = 2                   ; the needle taken away
GJ_NDRAW = 3                    ; and drawn where the score is
GJ_IDLE  = 4
GB_TEXT = 30                    ; a step of a line: 27.3 at most, measured
GB_NW   = 12                    ; words
GB_ROW  = 57                    ; the meter's scale
GL_LABEL = 10                   ; GbFar's lines: the help page, then these
GL_ASK  = 11

GbNeed  .byte 16, 23, 28, 21, 0   ; each job's longest, measured, plus 2

        SUBROUTINE
GbInit  lda #0
        sta GBROOM
        sta GBDIRTY
        sta GBDIRTY+1
        sta GBBUILT
        sta GBSLOT
        sta GBASK
        sta GBPH
        sta GBPH+1
        sta GBPH+2
        sta GBPH+3
        lda #$FF
        sta GBNX
GbStart ldx #GB_NW-1            ; RESET too: the weights as they started
.w      lda GbStartW,x
        sta GBW,x
        dex
        bpl .w
        lda #0
        sta GBTAUGHT
        sta GBASK
        rts

        SUBROUTINE
GbWork  ldx GBROOM
        bne .room
        cmp #0
        bne .help
        lda btnNew
        bpl .help
        lda #1                  ; into the room: the help page wiped, everything drawn
        sta GBROOM
        lda #GJ_WIPE
        sta GBJOB
        lda #0
        sta GBK
        sta GBBUILT
        lda #$FF
        sta GBDIRTY
        lda #1
        sta GBDIRTY+1
        jmp GbCursor
.help   lda GBDIRTY             ; the help page, a half line a unit
        cmp #20
        bcs .out
        TIME_LEFT GB_TEXT
        bcc .out
        lda GBDIRTY
        and #1
        bne .hd
        lda GBBUILT
        bne .hd
        inc GBBUILT
        lda GBDIRTY
        lsr
        jsr GbCopy
        jmp .help
.hd     lda #0
        sta GBBUILT
        lda GBDIRTY
        and #$FE
        asl
        asl
        sta trow
        lda GBDIRTY
        and #1
        beq .hc
        lda #12
.hc     sta tcol
        jsr GbDraw
        inc GBDIRTY
        jmp .help
.out    rts
.room   cmp #0
        bne .sched
        jsr GbInput
.sched  ldx GBJOB               ; the picture first, then the text
        cpx #GJ_IDLE
        beq .text
        lda INTIM
        bmi .out
        cmp GbNeed,x
        bcc .out
        jsr .call
        jmp .sched
.call   lda GbJobHi,x
        pha
        lda GbJobLo,x
        pha
        rts
.text   lda GBDIRTY
        ora GBDIRTY+1
        ora GBBUILT
        beq .out
        TIME_LEFT GB_TEXT
        bcc .out
        jsr GbText
        jmp .sched

GbJobLo .byte <(GbWipe-1), <(GbScale-1), <(GbErase-1), <(GbNeedle-1)
GbJobHi .byte >(GbWipe-1), >(GbScale-1), >(GbErase-1), >(GbNeedle-1)

; ------------------------------------------------------------ the controls
; Left, right: the place in the phrase. Up, down: its word, round through
; empty; or, when asked, your verdict. Fire: ask, or stop asking. RESET:
; the weights as they started.
        SUBROUTINE
GbInput lda btnNew
        lsr
        bcc .nr
        jsr GbStart
        jmp GbAll
.nr     lda btnNew
        bpl .nf
        lda GBASK
        eor #1
        sta GBASK
        jmp GbVerd
.nf     lda GBASK
        beq .edit
        lda joyNew
        and #$10
        beq .nu
        lda #1                  ; up: GOOD
        jmp GbTeach
.nu     lda joyNew
        and #$20
        beq .out
        lda #$FF                ; down: BAD
        jmp GbTeach
.edit   lda joyNew
        and #$40
        beq .nl
        lda GBSLOT
        sec
        sbc #1
        and #3
        sta GBSLOT
        jmp GbCursor
.nl     lda joyNew
        bpl .nri
        lda GBSLOT
        clc
        adc #1
        and #3
        sta GBSLOT
        jmp GbCursor
.nri    ldx GBSLOT
        lda joyNew
        and #$10
        beq .nu2
        lda GBPH,x              ; up: the next word, round through empty
        cmp #GB_NW
        bcc .n1
        lda #$FF
.n1     clc
        adc #1
        sta GBPH,x
        jmp GbAll
.nu2    lda joyNew
        and #$20
        beq .out
        lda GBPH,x              ; down: the word before
        bne .n2
        lda #GB_NW+1
.n2     sec
        sbc #1
        sta GBPH,x
        jmp GbAll
.out    rts

; GbTeach: your verdict, A = 1 GOOD or -1 BAD. Wrong, or could not say: each
; word of the phrase a step your way, -9 to 9.
        SUBROUTINE
GbTeach sta GBTMP
        jsr GbScore
        tay                     ; the score: right if it has your sign
        beq .learn
        eor GBTMP
        bpl .done               ; same sign: right, nothing to learn
.learn  ldx #3
.s      ldy GBPH,x
        beq .n
        dey
        lda GBW,y
        clc
        adc GBTMP
        cmp #10
        beq .n                  ; past 9
        cmp #$F6
        beq .n                  ; past -9
        sta GBW,y
.n      dex
        bpl .s
.done   lda GBTAUGHT
        cmp #99
        bcs .t
        inc GBTAUGHT
.t      lda #0
        sta GBASK
GbAll   lda #$FF                ; the words, the phrase, the verdict and the needle
        sta GBDIRTY
        lda GBDIRTY+1
        ora #1
        sta GBDIRTY+1
        lda #0
        sta GBBUILT
        lda GBJOB
        cmp #GJ_NEEDLE
        bcc .out
        lda #GJ_NEEDLE
        sta GBJOB
.out    rts
GbVerd  lda GBDIRTY+1           ; the verdict line only
        ora #1
        sta GBDIRTY+1
        rts

; GbScore: A = the phrase's score, signed, and the flags A's.
        SUBROUTINE
GbScore lda #0
        ldx #3
.s      ldy GBPH,x
        beq .n
        clc
        adc GBW-1,y
.n      dex
        bpl .s
        cmp #0
        rts

; GbCursor: the cursor under the place being changed.
GbCursor
        lda GBSLOT
        asl
        asl
        asl
        sta GBTMP
        asl
        adc GBTMP               ; 24 slot
        ldy #70
        jmp SetCursor

; ------------------------------------------------------------ the picture
        SUBROUTINE
GbWipe  ldx GBK
        jsr ClearCol
        inc GBK
        lda GBK
        cmp #12
        bne .out
        lda #0
        sta GBK
        lda #GJ_SCALE
        sta GBJOB
.out    rts

; GbScale: dots GBK to GBK + 9 of the scale, 81 along row 57 then the
; marks at 8, 48 and 88, above and below it.
        SUBROUTINE
GbScale lda #10
        sta GBTMP+2
.d      lda GBK
        cmp #87
        beq .end
        cmp #81
        bcs .mark
        clc
        adc #8
        tax
        ldy #GB_ROW
        jsr Plot
        jmp .n
.mark   sbc #81                 ; the carry is 1
        tay
        lda GbMarkY,y
        pha
        lda GbMarkX,y
        tax
        pla
        tay
        jsr Plot
.n      inc GBK
        dec GBTMP+2
        bne .d
        rts
.end    lda #GJ_NEEDLE
        sta GBJOB
        rts
GbMarkX .byte 8, 8, 48, 48, 88, 88
GbMarkY .byte GB_ROW-1, GB_ROW+1, GB_ROW-1, GB_ROW+1, GB_ROW-1, GB_ROW+1

; GbErase: the needle where it was, put out, and the scale under it again.
        SUBROUTINE
GbErase lda GBNX
        cmp #$FF
        beq .done
        lda #0
        sta GBTMP+2
        jsr GbNDots
        ldx GBNX                ; the scale's dot
        ldy #GB_ROW
        jsr Plot
        lda GBNX                ; and its marks, if the needle stood on one
        ldx #4
.m      cmp GbMarkX,x
        beq .mk
        dex
        dex
        bpl .m
        bmi .done
.mk     ldx GBNX
        ldy #GB_ROW-1
        jsr Plot
        ldx GBNX
        ldy #GB_ROW+1
        jsr Plot
.done   lda #GJ_NDRAW
        sta GBJOB
        rts

; GbNeedle: the needle at 48 + 4 x the score, -10 to 10.
        SUBROUTINE
GbNeedle
        jsr GbScore
        bpl .p
        cmp #-10
        bcs .s
        lda #-10
        bne .s
.p      cmp #11
        bcc .s
        lda #10
.s      asl
        asl
        clc
        adc #48
        sta GBNX
        lda #1
        sta GBTMP+2
        jsr GbNDots
        lda #GJ_IDLE
        sta GBJOB
        rts

; GbNDots: the needle's dots at GBNX, drawn (GBTMP+2 1) or put out (0):
; rows 54 to 60, and either side of its top.
        SUBROUTINE
GbNDots lda #54
        sta GBTMP
.r      ldx GBNX
        ldy GBTMP
        jsr .dot
        inc GBTMP
        lda GBTMP
        cmp #61
        bne .r
        ldx GBNX
        dex
        ldy #54
        jsr .dot
        ldx GBNX
        inx
        ldy #54
.dot    lda GBTMP+2
        beq .un
        jmp Plot
.un     jmp Unplot

; ------------------------------------------------------------ text
; GbText: a step of the lowest line still to draw: built, then each half.
        SUBROUTINE
GbText  ldx #0
        lda GBDIRTY
        bne .lo
        lda GBDIRTY+1
        ldx #8
.lo     lsr
        bcs .got
        inx
        bne .lo
.got    lda GBBUILT
        bne .draw
        stx GBLN
        inc GBBUILT
        jmp GbBuild
.draw   ldx GBLN
        lda GbTRow,x
        sta trow
        lda #0
        ldy GBBUILT
        cpy #1
        beq .l
        lda #12
.l      sta tcol
        inc GBBUILT
        cpy #2
        bne GbDraw
        lda #0
        sta GBBUILT
        cpx #8
        bcs .hi
        lda GbBit,x
        eor #$FF
        and GBDIRTY
        sta GBDIRTY
        jmp GbDraw
.hi     lda GBDIRTY+1
        and #$FE
        sta GBDIRTY+1
GbDraw  lda tcol                ; half of GBLINE, at tcol, trow
        clc
        adc #GBLINE
        sta tptr
        lda #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr
GbTRow  .byte 0, 8, 16, 24, 32, 40, 48, 64, 72
GbBit   .byte 1, 2, 4, 8, 16, 32, 64, 128

; GbBuild: line GBLN into GBLINE.
        SUBROUTINE
GbBuild jsr GbBlank
        lda GBLN
        cmp #6
        bcs .lab
        jmp .words
.lab    bne .l7
        lda #GL_LABEL           ; BAD                 GOOD
        jmp GbCopy
.l7     cmp #7
        bne .l8
        ldx #3                  ; the phrase: each place 6 characters
.p      stx GBTMP+1
        txa
        asl
        sta GBTMP
        asl
        adc GBTMP
        tay                     ; 6 x
        ldx GBTMP+1
        lda GBPH,x
        jsr GbName
        ldx GBTMP+1
        dex
        bpl .p
        rts
.l8     lda GBASK
        beq .say
        lda #GL_ASK             ; UP: GOOD     DOWN: BAD
        jmp GbCopy
.say    ldy #13                 ; SAYS GOOD  +2  TAUGHT  0
.c      lda GbSays,y
        sta GBLINE,y
        dey
        bpl .c
        ldy #21
.c2     lda GbTaught-15,y
        sta GBLINE,y
        dey
        cpy #15
        bcs .c2
        jsr GbScore             ; the verdict
        beq .q
        bmi .b
        ldx #0
        beq .v
.b      ldx #4
        bne .v
.q      ldx #8
.v      ldy #0
.vc     lda GbVerds,x
        sta GBLINE+5,y
        inx
        iny
        cpy #4
        bne .vc
        jsr GbScore             ; the score, a sign and up to 2 digits, to column 12
        ldx #'+
        cmp #0
        bpl .pos
        eor #$FF
        clc
        adc #1
        ldx #'-
.pos    stx GBTMP+2
        ldy #12
        jsr GbNum
        lda GBTMP+2
        sta GBLINE,y            ; the sign before the digits
        lda GBTAUGHT
        ldy #23
        jmp GbNum
.words  asl                     ; words 2 n and 2 n + 1
        sta GBTMP+1
        ldy #3
        jsr GbEntry
        inc GBTMP+1
        ldy #15
; GbEntry: word GBTMP+1, its mark at Y - 1, its name at Y, its weight at Y + 6.
GbEntry sty GBTMP
        lda #32
        sta GBLINE-1,y
        ldx #3
.m      lda GBPH,x              ; in the phrase? A mark
        sec
        sbc #1
        cmp GBTMP+1
        bne .nm
        lda #'>
        sta GBLINE-1,y
.nm     dex
        bpl .m
        lda GBTMP+1
        clc
        adc #1
        jsr GbName
        lda GBTMP
        clc
        adc #6
        tay
        ldx GBTMP+1
        lda GBW,x
        beq .z
        bmi .neg
        ldx #'+
        bne .wr
.neg    eor #$FF
        clc
        adc #1
        ldx #'-
.wr     ora #'0
        sta GBLINE+1,y
        txa
        sta GBLINE,y
        rts
.z      lda #'0
        sta GBLINE+1,y
        rts

; GbName: word A (0 empty, else its index + 1), 5 characters at GBLINE+Y,
; or "....." if empty. Y comes back 5 on.
        SUBROUTINE
GbName  tax
        beq .empty
        dex
        stx t0
        txa
        asl
        asl
        clc
        adc t0                  ; 5 x
        tax
        lda #5
        sta t0
.c      lda GbNames,x
        sta GBLINE,y
        inx
        iny
        dec t0
        bne .c
        rts
.empty  ldx #4
        lda #'.
.e      sta GBLINE,y
        iny
        dex
        bpl .e
        rts

; GbNum: A (0-99) right-aligned in 2 characters, the last at GBLINE+Y;
; Y comes back at the first character's place less 1.
        SUBROUTINE
GbNum   ldx #0
.t      cmp #10
        bcc .u
        sbc #10
        inx
        bne .t
.u      ora #'0
        sta GBLINE,y
        dey
        txa
        beq .sp
        ora #'0
        sta GBLINE,y
        dey
        rts
.sp     rts

; GbBlank: GBLINE all spaces.
GbBlank lda #32
        ldx #23
.b      sta GBLINE,x
        dex
        bpl .b
        rts

; GbCopy: line A of GbFar, in slice SL_GBT, into GBLINE.
        SUBROUTINE
GbCopy  asl
        asl
        asl
        sta GBTMP
        lda #0
        sta mw+1
        lda GBTMP
        asl
        rol mw+1
        clc
        adc GBTMP
        bcc .a
        inc mw+1
.a      clc
        adc #<GbFar
        sta mw
        lda mw+1
        adc #>GbFar
        sta mw+1
        ldy #23
.c      ldx #SL_GBT
        jsr FarRd
        sta GBLINE,y
        dey
        bpl .c
        rts

GbSays  .byte "SAYS          "
GbTaught .byte "TAUGHT "
GbVerds .byte "GOODBAD ??? "

        include "words_tables.inc"
        SUBROUTINE
