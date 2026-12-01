; The drink mixer: one neuron learns which drinks you like.
; docs/rooms/drink-mixer.md is the specification; sims/drinks_model.py the model.
;
; A drink is four bits: ice, sugar, fizz, lemon. The neuron says yes if its
; bias plus the weights of what the drink has is over 0. Up or down is your
; answer; when the neuron was wrong, each weight of what the drink has, and
; the bias, take a step toward it. Sixteen glasses, filled where it says yes.

DKJ_CLEAR = 0                   ; the picture cleared, a column a unit
DKJ_GLASS = 1                   ; a glass's sides, or its bottom, a unit
DKJ_FILL  = 2                   ; a row of a glass's filling, put in or taken out
DKJ_IDLE  = 3
Dk_TEXT   = 34                  ; a step of text: a half line is 32 at most

DkNeed  .byte 17, 29, 34, 0     ; each job's longest, measured 2026-12-01, plus 2
DkJobLo .byte <(DkClear-1), <(DkGlass-1), <(DkFill-1)
DkJobHi .byte >(DkClear-1), >(DkGlass-1), >(DkFill-1)

        include "drinks_base.inc"

        SUBROUTINE
DkInit  lda #0
        sta DKROOM
        sta DKHALF
        sta DKDIRTY
        sta DKDIRTY+1
        lda #<DK_SEED
        sta DKRNG
        lda #>DK_SEED
        sta DKRNG+1
        lda #DKJ_IDLE
        sta DKJOB
        rts

; DkStart: fire on the help page: the picture cleared, the glasses drawn,
; their labels, and a new start.
        SUBROUTINE
DkStart lda #0
        sta DKK
        sta DKSHOWN
        sta DKSHOWN+1
        jsr DkNew
        lda #DKJ_CLEAR
        sta DKJOB
        rts

DkCleared lda #DKJ_GLASS
        sta DKJOB
        lda #$AA                ; the labels, lines 1, 3, 5 and 7, now the picture is clear
        ora DKDIRTY
        sta DKDIRTY
        rts

; DkNew: RESET, and the start: every weight 0, a drink offered, and the
; glasses emptied.
        SUBROUTINE
DkNew   lda #0
        ldx #4
.z      sta DKW,x
        dex
        bpl .z
        sta DKHALF
        jsr DkRoll
        and #15
        sta DKOFF
; DkAgain: the cursor and both lines again, and the glasses looked at
; again, to fill or empty those it now says otherwise of.
DkAgain lda #3
        ora DKDIRTY+1
        sta DKDIRTY+1
        lda DKOFF               ; the cursor on the glass offered
        jsr DkCorner
        lda DKY
        tay
        iny
        lda DKX
        clc
        adc #11
        jsr SetCursor
        lda #1                  ; a pass over every glass, from the first
        sta DKANY
        lda DKJOB
        cmp #DKJ_FILL
        bcc .out                ; still drawing the glasses: they fill after
        lda DKR
        bne .f                  ; part way through a glass: on with it
        sta DKG
.f      lda #DKJ_FILL
        sta DKJOB
.out    rts

; DkSum: DKS = what the neuron sums for drink X: the bias and the weights
; of what it has. Keeps X.
        SUBROUTINE
DkSum   lda DKB
        sta DKS
        txa
        ldy #3
.i      lsr
        pha
        bcc .n
        lda DKS                 ; bit 0 is lemon, weight 3; bit 3 ice, weight 0
        clc
        adc DKW,y
        sta DKS
.n      pla
        dey
        bpl .i
        rts

; DkCorner: DKX, DKY = the top left of glass A's square.
        SUBROUTINE
DkCorner tay
        and #3
        tax
        lda DkX4,x
        sta DKX
        tya
        lsr
        lsr
        tax
        lda DkY4,x
        sta DKY
        rts
DkX4    .byte 0, 24, 48, 72
DkY4    .byte 0, 16, 32, 48

; ------------------------------------------------------------ the controls
; Up: yes, you like it. Down: no. RESET: forget everything.
        SUBROUTINE
DkInput lda btnNew
        lsr
        bcc .nr
        jmp DkNew
.nr     lda joyNew
        and #$30
        beq .out
        and #$10                ; up: +1, down: -1
        beq .no
        lda #1
        bne .a
.no     lda #$FF
.a      pha                     ; the step, kept while the sum is made
        ldx DKOFF               ; was it right?
        jsr DkSum
        pla
        tay
        lda DKS
        beq .said0
        bmi .said0
        cpy #1                  ; it said yes
        beq .next
        bne .learn
.said0  cpy #1                  ; it said no
        bne .next
.learn  sty DKS                 ; wrong: each weight of what it has a step, and the bias
        lda DKOFF
        ldx #3
.i      lsr
        pha
        bcc .s
        lda DKW,x
        jsr DkStep
        sta DKW,x
.s      pla
        dex
        bpl .i
        lda DKB
        jsr DkStep
        sta DKB
.next   jsr DkRoll
        and #15
        sta DKOFF
        jmp DkAgain
.out    rts

; DkStep: A plus the step DKS (1 or -1), held within -9 and 9.
        SUBROUTINE
DkStep  clc
        adc DKS
        cmp #10
        beq .back
        cmp #$F6                ; -10
        bne .out
.back   sec
        sbc DKS
.out    rts

; ------------------------------------------------------------ the jobs
; DkGlass: unit 2 d the sides of glass d, 2 d + 1 its bottom.
        SUBROUTINE
DkGlass lda DKK
        lsr
        php
        jsr DkCorner
        plp
        bcs .bottom
        lda #6                  ; the sides: rows y to y + 6, columns x + 7 and x + 16
        sta DKS
.s      lda DKY
        clc
        adc DKS
        tay
        lda DKX
        adc #7
        tax
        jsr Plot
        lda DKY
        clc
        adc DKS
        tay
        lda DKX
        adc #16
        tax
        jsr Plot
        dec DKS
        bpl .s
        bmi .next
.bottom lda #16                 ; the bottom: row y + 6, columns x + 7 to x + 16
        sta DKS
.b      lda DKY
        clc
        adc #6
        tay
        lda DKX
        adc DKS
        tax
        jsr Plot
        dec DKS
        lda DKS
        cmp #7
        bcs .b
.next   inc DKK
        lda DKK
        cmp #32
        bne .out
        lda #0
        sta DKK
        sta DKG
        sta DKR
        lda #1
        sta DKANY
        lda #DKJ_FILL
        sta DKJOB
.out    rts

; DkFill: up to four glasses looked at: what the neuron says of each,
; against what is drawn. At the first that differs, a row of its filling,
; rows y + 2 to y + 5, columns x + 8 to x + 15, lit to fill or put out to
; empty; after its fourth row it is as wanted. A pass that changed nothing
; ends the work.
        SUBROUTINE
DkFill  lda DKR
        bne .row                ; part way through a glass: on with it
        lda #4
        sta DKT+1
.g      ldx DKG
        cpx #16
        bcs .end
        jsr DkSum               ; yes: DKS over 0
        lda DKS
        beq .n0
        bmi .n0
        lda #$FF
        bne .w
.n0     lda #0
.w      sta DKT                 ; what it says, as $FF or 0
        txa
        lsr
        lsr
        lsr
        tay
        txa
        and #7
        tax
        lda BitMask,x
        and DKSHOWN,y
        beq .e
        lda #$FF
.e      eor DKT                 ; not 0: drawn otherwise
        bne .diff
        inc DKG
        dec DKT+1
        bne .g
        rts
.diff   lda #1
        sta DKANY
        bne .row
.end    lda #0
        sta DKG
        lda DKANY               ; a pass that changed something: another
        beq .idle
        lda #0
        sta DKANY
        rts
.idle   lda #DKJ_IDLE
        sta DKJOB
        rts
.row    lda DKG                 ; filled now? then this empties it
        lsr
        lsr
        lsr
        tay
        lda DKG
        and #7
        tax
        lda BitMask,x
        and DKSHOWN,y
        sta DKS
        lda DKG
        jsr DkCorner
        lda DKY
        clc
        adc #2
        adc DKR
        sta DKY
        lda #15
        clc
        adc DKX
        sta DKX
        lda #8
        sta DKT
.p      ldx DKX
        ldy DKY
        lda DKS
        beq .lit
        jsr Unplot
        jmp .n
.lit    jsr Plot
.n      dec DKX
        dec DKT
        bne .p
        inc DKR
        lda DKR
        cmp #4
        bne .out
        lda #0                  ; the glass done: as wanted now
        sta DKR
        lda DKG
        tax
        lsr
        lsr
        lsr
        tay
        txa
        and #7
        tax
        lda BitMask,x
        eor DKSHOWN,y
        sta DKSHOWN,y
        inc DKG
.out    rts

; ------------------------------------------------------------ text
; DkBuild: lines 1, 3, 5, 7 the glasses' labels; 8 "IS.L I SAY YES. YOU?";
; 9 the weights, "I+2 S-1 F+3 L+0 BIAS-1".
        SUBROUTINE
DkBuild lda DKLN
        cmp #8
        bcs .text
        lsr                     ; line 2 r + 1: labels row r
        tax
        lda DkL24,x
        clc
        adc #23
        tax
        ldy #23
.c      lda DkLabels,x
        sta DKLINE,y
        dex
        dey
        bpl .c
        rts
.text   beq .say
        ldy #23                 ; the weights
.w      lda DkL72,y
        sta DKLINE,y
        dey
        bpl .w
        ldx #3
.wd     lda DKW,x
        ldy DkWAt,x
        jsr DkSigned
        dex
        bpl .wd
        lda DKB
        ldy #20
        jmp DkSigned
.say    ldy #23
.s      lda DkL64,y
        sta DKLINE,y
        dey
        bpl .s
        lda DKOFF               ; its label: a letter or a dot for each
        ldx #3
.l      lsr
        pha
        lda #'.
        bcc .p
        lda DkNames,x
.p      sta DKLINE,x
        pla
        dex
        bpl .l
        ldx DKOFF
        jsr DkSum
        lda DKS
        beq .nos
        bmi .nos
        rts                     ; the line says YES
.nos    lda #'N
        sta DKLINE+11
        lda #'O
        sta DKLINE+12
        lda #' 
        sta DKLINE+13
        rts

; DkSigned: A, -9 to 9, as a sign and a digit at DKLINE + Y. Keeps X.
        SUBROUTINE
DkSigned cmp #$80
        bcc .p
        eor #$FF
        adc #0                  ; carry set: + 1
        ora #'0
        sta DKLINE+1,y
        lda #'-
        sta DKLINE,y
        rts
.p      ora #'0
        sta DKLINE+1,y
        lda #'+
        sta DKLINE,y
        rts

DkL24   .byte 0, 24, 48, 72
DkWAt   .byte 1, 5, 9, 13

        SUBROUTINE              ; (the next slice's locals start fresh)
        include "drinks_tables.inc"
