; The Chaos game: a dot jumps part of the way to a corner chosen by dice.
; docs/rooms/chaos-game.md is the specification; sims/chaos_model.py the
; model this must match dot for dot.

CH_LINES        = 7             ; lines on the help page
CH_CLEAR_TICKS  = 16            ; a step of clearing: 14 measured
CH_DOT_TICKS    = 15            ; a dot: 13 measured, with the multiply
CH_HOLD         = 20            ; frames a moved corner waits before the picture starts again

; ---------------------------------------------------------------- start
        SUBROUTINE
ChaosInit
        lda #0
        sta CST
        sta CDIRTY
        sta CKNOB
        sta CJUMP
        sta CSPEED
        sta CMOVE
        sta CRUN
        sta CCLEAR
        sta CHOLD
        sta CRNG                ; the dice start at $2600, as the model's do
        lda #$26
        sta CRNG+1
        lda #1
        sta CSAME
        lda #3
        sta CN
; LoadCorners: the starting corners for CN corners.
LoadCorners
        ldx CN
        ldy CornerBase-3,x
        ldx #0
.l      lda DefX,y
        sta CX,x
        lda DefY,y
        sta CY,x
        iny
        inx
        cpx CN
        bne .l
        rts

CornerBase .byte 0, 3, 7

; ---------------------------------------------------------------- each frame
        SUBROUTINE
ChaosWork
        ldx CST
        bne .room
        cmp #0                  ; the help page
        bne .help
        lda btnNew
        bpl .help
        lda #1                  ; fire: into the room, running
        sta CST
        sta CRUN
        jmp ChaosRestart
.help   lda CDIRTY
        cmp #2*CH_LINES
        bcs .out
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr ChaosHelp
        jmp .help
.room   cmp #0
        bne .sched
        jsr ChaosFrame          ; once a frame
.sched  lda CCLEAR              ; clearing first, then text, then dots
        beq .text
        TIME_LEFT CH_CLEAR_TICKS
        bcc .out
        jsr ClearStep
        jmp .sched
.text   lda CDIRTY
        beq .dots
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr ChaosText
        jmp .sched
.dots   lda CRUN
        beq .out
        lda CHOLD
        bne .out
        TIME_LEFT CH_DOT_TICKS
        bcc .out
        lda CSPEED
        bne .go
        lda CBUDGET             ; slow: one dot a frame
        beq .out
        dec CBUDGET
.go     jsr Dot
        jmp .sched
.out    rts

; ChaosFrame: the once-a-frame jobs.
        SUBROUTINE
ChaosFrame
        lda #1
        sta CBUDGET
        lda CHOLD               ; a moved corner: when the stick has been still
        beq .nohold             ; for a moment, the picture starts again
        dec CHOLD
        bne .nohold
        jsr ChaosRestart
.nohold lda frame               ; the count on screen, four times a second
        and #15
        bne .blink
        lda CRUN
        beq .blink
        lda CDIRTY
        ora #1
        sta CDIRTY
.blink  ldx CMOVE               ; the cursor blinks on the corner the stick moves
        lda frame
        and #$10
        beq .hide
        lda #79
        sec
        sbc CY,x
        bne .show
.hide   lda #$FF
.show   sta cur
; the controls
        lda btnNew
        bpl .nofire
        lda CRUN                ; fire: run or pause
        eor #1
        sta CRUN
        lda CDIRTY
        ora #6
        sta CDIRTY
.nofire lda btnNew
        and #$01                ; RESET: the corners back where they started
        beq .noreset
        jsr LoadCorners
        jmp ChaosRestart
.noreset
        lda CRUN
        beq .paused
        jmp MoveCorner
.paused lda joyNew
        and #$C0                ; left or right: the next knob
        beq .noknob
        ldx CKNOB
        and #$80
        beq .left
        inx
        cpx #5
        bne .k
        ldx #0
        beq .k
.left   dex
        bpl .k
        ldx #4
.k      stx CKNOB
        lda CDIRTY
        ora #6
        sta CDIRTY
.noknob lda joyNew
        and #$30                ; up or down: change it
        beq .done
        ldx CKNOB
        and #$10
        bne .up
        lda CKV,x
        cmp KMin,x
        beq .done
        dec CKV,x
        jmp .changed
.up     lda CKV,x
        cpx #4
        bne .max
        clc                     ; MOVE goes up to the last corner
        adc #1
        cmp CN
        bcs .done
        bcc .inc
.max    cmp KMax,x
        beq .done
.inc    inc CKV,x
.changed
        lda CDIRTY
        ora #4
        sta CDIRTY
        cpx #3                  ; SPEED: nothing else changes
        beq .done
        bcc .fresh
        jmp ChaosCursor         ; MOVE: the cursor to that corner
.fresh  cpx #0                  ; JUMP, SAME TWICE: a fresh picture
        bne .restart
        lda #0                  ; CORNERS: its starting corners first
        sta CMOVE
        jsr LoadCorners
.restart
        jmp ChaosRestart
.done   rts

; ChaosRestart: a clear picture, the dot on corner 0, the count at 0.
        SUBROUTINE
ChaosRestart lda #13
        sta CCLEAR
        lda #0
        sta CDOTS
        sta CDOTS+1
        sta CDOTS+2
        sta PXL
        sta PYL
        sta CHOLD
        lda CX
        sta PXH
        lda CY
        sta PYH
        lda #$FF
        sta CLAST
        lda #7                  ; all three half lines (and the help page's count is over)
        sta CDIRTY
; ChaosCursor: the cursor to the corner the stick moves.
ChaosCursor
        ldx CMOVE
        ldy CY,x
        lda CX,x
        jmp SetCursor

; MoveCorner: while it runs, the stick moves a corner, a dot every other frame.
        SUBROUTINE
MoveCorner
        lda frame
        lsr
        bcs .done
        lda joy
        beq .done
        ldx CMOVE
        lda joy
        bpl .nr                 ; bit 7: right
        lda CX,x
        cmp #94
        bcs .nr
        inc CX,x
.nr     bit joy
        bvc .nl                 ; bit 6: left
        lda CX,x
        beq .nl
        dec CX,x
.nl     lda joy
        and #$20                ; down
        beq .nd
        lda CY,x
        cmp #63
        bcs .nd
        inc CY,x
.nd     lda joy
        and #$10                ; up
        beq .nu
        lda CY,x
        beq .nu
        dec CY,x
.nu     lda #CH_HOLD
        sta CHOLD
        jmp ChaosCursor
.done   rts

; ClearStep: one step of clearing. Twelve columns, then the corners marked.
        SUBROUTINE
ClearStep
        dec CCLEAR
        ldx CCLEAR
        beq .corners
        dex
        jmp ClearCol
.corners
        ldx #0
.c      stx CTMP
        ldy CY,x
        lda CX,x
        tax
        jsr Plot
        ldx CTMP
        inx
        cpx CN
        bne .c
        rts

; ---------------------------------------------------------------- a dot
; Roll the dice, choose a corner, jump towards it, light the dot.
        SUBROUTINE
Dot     ldy #8                  ; eight steps of the shift register: a roll of 0-255
.s      lsr CRNG+1
        ror CRNG
        bcc .n
        lda CRNG+1
        eor #$B4
        sta CRNG+1
.n      dey
        bne .s
        ldx CN                  ; choose among all CN corners, counting from corner 0,
        lda #0
        ldy CSAME
        bne .any
        ldy CLAST
        cpy CN
        bcs .any                ; (there is no last corner yet)
        dex                     ; or among the other CN-1, counting from the one after the last
        iny
        tya
.any    sta t0                  ; where the counting starts
        stx CTMP                ; how many to choose among
        lda CRNG
        ldy #0                  ; the roll divided by Step: 0 to m-1
.sub    cmp Step-2,x
        bcc .have
        sbc Step-2,x
        iny
        bne .sub
.have   cpy CTMP
        bcc .ok
        ldy CTMP                ; a roll of 255 can come out one too many: the last
        dey
.ok     tya
        clc
        adc t0
        cmp CN
        bcc .c
        sbc CN
.c      sta CLAST
        tay
        ldx CJUMP
        bne .mul
        lda PXH                 ; a jump of 1/2: the dot and the corner, added and halved
        clc
        adc CX,y
        ror
        sta PXH
        ror PXL
        lda PYH
        clc
        adc CY,y
        ror
        sta PYH
        ror PYL
        jmp .plot
.mul    lda Frac-1,x            ; other jumps: corner + (dot - corner) x share left
        sta mb
        lda PXL
        sta mw
        lda PXH
        sec
        sbc CX,y
        sta mw+1
        jsr MulQS
        ldy CLAST
        lda r1
        sta PXL
        lda r2
        clc
        adc CX,y
        sta PXH
        lda PYL
        sta mw
        lda PYH
        sec
        sbc CY,y
        sta mw+1
        jsr MulQS
        ldy CLAST
        lda r1
        sta PYL
        lda r2
        clc
        adc CY,y
        sta PYH
.plot   ldx PXH
        ldy PYH
        jsr Plot
        sed                     ; one more dot, in decimal
        clc
        lda CDOTS
        adc #1
        sta CDOTS
        lda CDOTS+1
        adc #0
        sta CDOTS+1
        lda CDOTS+2
        adc #0
        sta CDOTS+2
        cld
        rts

Step    .byte 128, 85, 64, 51   ; a roll divided by this picks one of 2, 3, 4, 5
Frac    .byte 85, 98            ; the share of the distance left after a jump of 2/3, .62, in 256ths

; ---------------------------------------------------------------- the text
; Each half line is one unit. CDIRTY bit 0: the count. 1 and 2: the knob line.
        SUBROUTINE
ChaosText
        lda CDIRTY
        lsr
        bcc .knob
        jmp .count
.knob   lsr
        bcs .knobL
        lda CDIRTY              ; the knob line's right half
        and #$FB
        sta CDIRTY
        lda #KN_ROW
        sta trow
        lda #12
        sta tcol
        lda CRUN
        beq .kr
        STR CSRun2, 12
        rts
.kr     ldx CKNOB               ; the value: 4 characters
        lda CKV,x
        sec
        sbc KMin,x
        asl
        asl
        clc
        adc ValBase,x
        clc
        adc #<Vals
        sta tptr
        lda #>Vals
        adc #0
        sta tptr+1
        lda #4
        sta tlen
        jsr DrawStr
        STR CSEnd, 8
        rts
.knobL  lda CDIRTY
        and #$FD
        sta CDIRTY
        lda #KN_ROW
        sta trow
        lda #0
        sta tcol
        lda CRUN
        beq .kl
        STR CSRun, 12
        rts
.kl     STR CSLeft, 2
        ldx CKNOB
        lda KNameLo,x
        sta tptr
        lda KNameHi,x
        sta tptr+1
        lda #10
        sta tlen
        jmp DrawStr
.count  lda CDIRTY              ; "DOTS  123456"
        and #$FE
        sta CDIRTY
        lda #ST_ROW
        sta trow
        lda #0
        sta tcol
        STR CSDots, 6
        ldx #0
        ldy #2
.d      lda CDOTS,y
        lsr
        lsr
        lsr
        lsr
        sta CNUM,x
        inx
        lda CDOTS,y
        and #$0F
        sta CNUM,x
        inx
        dey
        bpl .d
        ldx #0                  ; leading zeros to spaces, all but the last digit
.z      lda CNUM,x
        bne .dg
        lda #" "
        sta CNUM,x
        inx
        cpx #5
        bne .z
.dg     lda CNUM,x
        ora #"0"
        sta CNUM,x
        inx
        cpx #6
        bne .dg
        lda #CNUM
        sta tptr
        lda #0
        sta tptr+1
        lda #6
        sta tlen
        jmp DrawStr

ChaosHelp
        HELPSTEP CDIRTY, CHRow, CHLo, CHHi

; ---------------------------------------------------------------- tables
        include "chaos_tables.inc"

KMin    .byte 3, 0, 0, 0, 0
KMax    .byte 5, 2, 1, 1, 4
ValBase .byte 0, 12, 24, 32, 40
Vals    .byte "   3", "   4", "   5"
        .byte " 1/2", " 2/3", " .62"
        .byte "  NO", " YES"
        .byte "SLOW", "FAST"
        .byte "   1", "   2", "   3", "   4", "   5"
KNameLo .byte <KN0, <KN1, <KN2, <KN3, <KN4
KNameHi .byte >KN0, >KN1, >KN2, >KN3, >KN4
KN0     .byte "CORNERS   "
KN1     .byte "JUMP      "
KN2     .byte "SAME TWICE"
KN3     .byte "SPEED     "
KN4     .byte "MOVE      "
CSDots  .byte "DOTS  "
CSLeft  .byte "< "
CSEnd   .byte " > FIRE "
CSRun   .byte "STICK MOVES "
CSRun2  .byte "A CORNER    "

CHRow   .byte 0, 16, 24, 32, 48, 56, 72
CHLo    .byte <CH0, <CH1, <CH2, <CH3, <CH4, <CH5, <CH6
CHHi    .byte >CH0, >CH1, >CH2, >CH3, >CH4, >CH5, >CH6
CH0     .byte "       CHAOS GAME       "
CH1     .byte "A DOT JUMPS HALF WAY TO "
CH2     .byte "A CORNER PICKED BY DICE "
CH3     .byte "AGAIN AND AGAIN         "
CH4     .byte "WHAT WILL RANDOM JUMPS  "
CH5     .byte "DRAW?                   "
CH6     .byte "FIRE TO START           "
