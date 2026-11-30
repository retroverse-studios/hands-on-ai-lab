; Langton's ant: on an empty dot it turns right, on a lit one left; it turns
; the dot over and steps on. For about ten thousand steps, a mess; then a
; highway. The grid is the picture: 96 by 64 dots, the edges joined round.
; docs/rooms/langtons-ant.md is the specification; sims/ant_model.py the
; model this must match dot for dot.

LA_HOLD  = 40                   ; frames fire is held to pause
LA_CLR_T = 16                   ; timer ticks a column's clearing needs
LA_STEP_T = 14                  ; and a step of every ant

; ---------------------------------------------------------------- start
        SUBROUTINE
LaInit  lda #0
        sta LAROOM
        sta LADIRTY
        sta LAKNOB
        sta LAGO
        sta LAHOLD
        sta LAANTS
        lda #1
        sta LASPEED
        lda #48
        sta LACX
        lda #32
        sta LACY
        lda #$FF
        sta cur
        rts

; LaFresh: a clear picture, the ants where they start, no steps. RESET.
        SUBROUTINE
LaFresh ldx #3
.a      lda LaStX,x
        sta LAX,x
        lda LaStY,x
        sta LAY,x
        lda LaStD,x
        sta LAD,x
        dex
        bpl .a
        lda #0
        sta LASTEPS
        sta LASTEPS+1
        sta LASTEPS+2
        sta LAJOB
        sta LAK
        lda #$0F
        ora LADIRTY
        sta LADIRTY
        rts

LaStX   .byte 48, 32, 64, 40
LaStY   .byte 32, 20, 44, 48
LaStD   .byte 0, 1, 3, 2

; ---------------------------------------------------------------- each frame
        SUBROUTINE
LaWork  ldx LAROOM
        bne .room
        cmp #0                  ; the help page, which this room draws itself
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta LAROOM
        sta LAGO
        lda #0
        sta LADIRTY
        jmp LaFresh
.help   lda LADIRTY
        cmp #14
        bcs .hx
        TIME_LEFT TEXT_TICKS
        bcs .hgo
.hx     rts
.hgo    lda LADIRTY
        lsr
        tax
        lda LaHRow,x
        sta trow
        lda #0
        bcc .hc
        lda #12
.hc     sta tcol
        lda LADIRTY             ; half line n: 12 characters from LaHelp + 12 n
        asl
        asl
        sta LATMP
        asl
        adc LATMP
        adc #<LaHelp
        sta tptr
        lda #>LaHelp
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jsr DrawStr
        inc LADIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr LaInput
.sched  lda LADIRTY             ; text first
        beq .job
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr LaText
        jmp .sched
.job    lda LAJOB
        bne .run
        TIME_LEFT LA_CLR_T      ; clearing, a column a unit
        bcc .out
        ldx LAK
        jsr ClearCol
        inc LAK
        lda LAK
        cmp #12
        bne .sched
        inc LAJOB
        bne .sched
.run    lda LAGO
        beq .out
        lda LALEFT
        beq .out
        TIME_LEFT LA_STEP_T
        bcc .out
        dec LALEFT
        jsr LaStep
        jmp .sched
.out    rts

LaHRow  .byte 0, 16, 24, 32, 48, 56, 72

; LaStep: every ant steps once, in order.
        SUBROUTINE
LaStep  ldx #0
.a      stx LATMP
        ldy LAY,x
        lda LAX,x
        tax
        jsr FlipDot             ; A: what the dot was
        ldx LATMP
        cmp #1                  ; lit: left (+3); empty: right (+1)
        lda LAD,x
        bcs .left
        adc #1
        bne .turn
.left   adc #2                  ; (carry set: + 3)
.turn   and #3
        sta LAD,x
        tay
        lda LAX,x               ; a step forward, the edges joined round
        clc
        adc LaDX,y
        bpl .x0
        lda #95
.x0     cmp #96
        bcc .x1
        lda #0
.x1     sta LAX,x
        lda LAY,x
        clc
        adc LaDY,y
        bpl .y0
        lda #63
.y0     cmp #64
        bcc .y1
        lda #0
.y1     sta LAY,x
        inx
        cpx LAANTS
        beq .a
        bcc .a
        sed                     ; steps + 1
        clc
        lda LASTEPS
        adc #1
        sta LASTEPS
        lda LASTEPS+1
        adc #0
        sta LASTEPS+1
        lda LASTEPS+2
        adc #0
        sta LASTEPS+2
        cld
        rts

LaDX    .byte 0, 1, 0, $FF
LaDY    .byte $FF, 0, 1, 0

; ---------------------------------------------------------------- the controls
; Running: the stick moves the cursor, a dot a frame; a tap of fire turns
; the dot under it over; fire held two thirds of a second pauses. Paused:
; left, right choose a knob; up, down change it (ANTS starts again); fire
; goes on. RESET: a clear picture, the ants back where they start.
        SUBROUTINE
LaInput ldx LASPEED             ; this frame's steps
        lda LaBudget,x
        sta LALEFT
        lda LAJOB
        beq .nocur
        lda LACX
        ldy LACY
        jsr SetCursor
        lda frame               ; the steps on the status line, every fourth frame
        and #3
        bne .ctl
        lda #$02
        ora LADIRTY
        sta LADIRTY
        bne .ctl
.nocur  lda #$FF
        sta cur
.ctl    lda btnNew
        lsr
        bcc .nr
        jmp LaFresh
.nr     lda btnNew              ; fire
        bpl .held
        ldx #1
        lda LAGO
        bne .down
        stx LAGO                ; paused: go on
        ldx #$FF
.down   stx LAHOLD
        rts
.held   lda btn
        bpl .up
        lda LAHOLD              ; down: long enough, and it pauses
        beq .stick
        cmp #$FF
        beq .stick
        inc LAHOLD
        cmp #LA_HOLD-1
        bcc .stick
        lda #0
        sta LAGO
        lda #$FF
        sta LAHOLD
        rts
.up     lda LAHOLD              ; let go: a tap turns the dot over
        ldx #0
        stx LAHOLD
        tax
        beq .stick
        inx
        beq .stick
        lda LAJOB
        beq .stick
        ldx LACX
        ldy LACY
        jmp FlipDot
.stick  lda LAGO
        beq .knobs
        lda joy                 ; running: the cursor, a dot a frame
        and #$F0
        beq .x
        bpl .nri
        ldx LACX
        cpx #95
        bcs .nri
        inc LACX
.nri    bit joy
        bvc .nle
        ldx LACX
        beq .nle
        dec LACX
.nle    lda joy
        and #$20
        beq .ndn
        ldx LACY
        cpx #63
        bcs .ndn
        inc LACY
.ndn    lda joy
        and #$10
        beq .x
        ldx LACY
        beq .x
        dec LACY
.x      rts
.knobs  lda joyNew
        and #$C0
        beq .nk
        lda LAKNOB
        eor #1
        sta LAKNOB
        lda LADIRTY
        ora #$0C
        sta LADIRTY
.nk     lda joyNew
        and #$30
        beq .x
        ldx LAKNOB
        and #$10
        bne .upk
        lda LAKV,x
        beq .x
        dec LAKV,x
        jmp .changed
.upk    lda LAKV,x
        cmp LaKMax,x
        beq .x
        inc LAKV,x
.changed
        lda LADIRTY
        ora #$0C
        sta LADIRTY
        cpx #0
        bne .x
        jmp LaFresh             ; ANTS: from the start

LaKMax  .byte 3, 2
LaBudget .byte 1, 8, 255

; ---------------------------------------------------------------- the text
;   STEPS 9984
;   < ANTS         1 > FIRE
; LaText: the lowest piece still to draw. 0: STEPS. 1: the count. 2, 3:
; the knob line's halves.
        SUBROUTINE
LaText  ldx #0
        lda LADIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda LaTBit,x
        eor #$FF
        and LADIRTY
        sta LADIRTY
        lda #ST_ROW
        sta trow
        txa
        bne .n0
        sta tcol
        STR LaSSteps, 6
        rts
.n0     dex
        bne .n1
        lda #6                  ; six digits, to the left
        sta tcol
        ldy #0
        ldx #2
.d      lda LASTEPS,x
        lsr
        lsr
        lsr
        lsr
        ora #"0"
        sta LANUM,y
        iny
        lda LASTEPS,x
        and #$0F
        ora #"0"
        sta LANUM,y
        iny
        dex
        bpl .d
        ldx #0
.z      cpx #5
        beq .num
        lda LANUM
        cmp #"0"
        bne .num
        inx
        ldy #0
.sh     lda LANUM+1,y
        sta LANUM,y
        iny
        cpy #5
        bne .sh
        lda #" "
        sta LANUM+5
        bne .z
.num    lda #LANUM
        sta tptr
        lda #0
        sta tptr+1
        lda #6
        sta tlen
        jmp DrawStr
.n1     lda #KN_ROW             ; the knob line, a half
        sta trow
        cpx #1
        beq .right
        lda #0
        sta tcol
        lda LAKNOB
        asl
        asl
        sta LATMP
        asl
        adc LATMP
        adc #<LaKNames
        sta tptr
        lda #>LaKNames
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr
.right  lda #12
        sta tcol
        ldx LAKNOB
        lda LaKBase,x
        clc
        adc LAKV,x
        asl
        asl
        adc #<LaKVals
        sta tptr
        lda #>LaKVals
        adc #0
        sta tptr+1
        lda #4
        sta tlen
        jsr DrawStr
        STR LaSFire, 8
        rts

LaTBit  .byte 1, 2, 4, 8
LaKBase .byte 0, 4
LaSSteps .byte "STEPS "
LaSFire .byte " > FIRE "
LaKNames .byte "< ANTS      "
        .byte "< SPEED     "
LaKVals .byte "   1", "   2", "   3", "   4", "SLOW", " MID", "FAST"
LaHelp  .byte "     LANGTON'S ANT      "
        .byte "ON AN EMPTY DOT IT TURNS"
        .byte "RIGHT, ON A LIT ONE LEFT"
        .byte "TURNS IT OVER, STEPS ON."
        .byte "DOT AND FIRE: FLIP A DOT"
        .byte "HOLD FIRE: THE KNOBS    "
        .byte "FIRE TO START           "
