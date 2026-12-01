; One-line worlds: rows of 96 cells, each made from the one above by a rule
; of 8 bits: a cell, with its two neighbours, is one of 8 patterns, and the
; rule says what each makes. The rule is drawn at the top as its 8 patterns;
; the world fills picture rows 8 to 63, going on from the top when full.
; docs/rooms/one-line-worlds.md is the specification; sims/oneline_model.py
; the model this must match cell for cell.

OL_HOLD  = 40                   ; frames fire is held to pause
OL_TOP   = 8                    ; the world's first picture row
OL_ROWS  = 56
OL_SLOW  = 8                    ; frames a row at SLOW

; What the work is doing.
OW_CLEAR = 0                    ; clearing column OLK
OW_RULE  = 1                    ; the rule's pattern OLK drawn
OW_FIRST = 2                    ; the first row
OW_RUN   = 3                    ; making rows, a sixth (OLK) at a time
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
OlNeed  .byte 16, 27, 46, 33    ; OlFirst from random cells: 43.7, measured 2026-12-01

; ---------------------------------------------------------------- start
        SUBROUTINE
OlInit  lda #0
        sta OLROOM
        sta OLDIRTY
        sta OLKNOB
        sta OLGO
        sta OLHOLD
        sta OLRK
        sta OLSTART
        sta OLCUR
        lda #1
        sta OLSPEED
        lda #<$2600
        sta OLRNG
        lda #>$2600
        sta OLRNG+1
        lda #$FF
        sta cur
        ldx #0
        lda OlRules,x
        sta OLRULE
        rts

; OlFresh: the world from its first row again, with the rule as it is:
; the picture cleared, the rule drawn.
        SUBROUTINE
OlFresh lda #OW_CLEAR
        sta OLJOB
        lda #0
        sta OLK
        sta OLT
        lda #$FF
        sta cur
        lda #$1F
        ora OLDIRTY
        sta OLDIRTY
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
OlWork  ldx OLROOM
        bne .room
        cmp #0                  ; the help page, which this room draws itself
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta OLROOM
        sta OLGO
        lda #0
        sta OLDIRTY
        jmp OlFresh
.help   lda OLDIRTY
        cmp #14
        bcs .hx
        TIME_LEFT TEXT_TICKS
        bcs .hgo
.hx     rts
.hgo    lda OLDIRTY
        lsr
        tax
        lda OlHRow,x
        sta trow
        lda #0
        bcc .hc
        lda #12
.hc     sta tcol
        lda OLDIRTY             ; half line n: 12 characters from OlHelp + 12 n
        asl
        asl
        sta OLTMP
        asl
        adc OLTMP
        adc #<OlHelp
        sta tptr
        lda #>OlHelp
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jsr DrawStr
        inc OLDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr OlInput
.sched  lda OLDIRTY             ; text first
        beq .job
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr OlText
        jmp .sched
.job    ldx OLJOB
        cpx #OW_RUN
        bne .go
        lda OLGO                ; rows: while running, and at SLOW a new one every 8 frames
        beq .out
        lda OLK
        bne .go
        lda OLT
        bne .out
.go     lda INTIM
        bmi .out
        cmp OlNeed,x
        bcc .out
        jsr .call
        jmp .sched
.call   lda OlJobHi,x           ; to the unit, which returns to the jmp above
        pha
        lda OlJobLo,x
        pha
.out    rts

OlJobLo .byte <(OlClear-1), <(OlRuleP-1), <(OlFirst-1), <(OlHalf-1)
OlJobHi .byte >(OlClear-1), >(OlRuleP-1), >(OlFirst-1), >(OlHalf-1)
OlHRow  .byte 0, 16, 24, 32, 48, 56, 72

; ---------------------------------------------------------------- the picture
        SUBROUTINE
OlClear ldx OLK
        jsr ClearCol
        inc OLK
        lda OLK
        cmp #12
        bne .x
        lda #0
        sta OLK
        lda #OW_RULE
        sta OLJOB
.x      rts

; OlRuleP: the rule's pattern OLK, from the left 111 down to 000: three
; cells, and under the middle one what they make. A cell on is two by two
; dots; off, one dot.
        SUBROUTINE
OlRuleP lda OLK
        asl
        sta OLTMP
        asl
        adc OLTMP
        asl                     ; 12 a pattern,
        adc #2                  ; from column 2
        sta OLTMP
        lda #7
        sec
        sbc OLK
        sta OLTMP+1             ; the pattern: 7 - OLK
        lda #2                  ; its cells: left (bit 2), middle (1), right (0), at 0, 3, 6 across
        sta OLW
.c      ldx OLW
        lda OlBit,x
        and OLTMP+1
        tay
        lda OLTMP
        clc
        adc OlCellX,x
        tax
        tya
        ldy #0
        jsr OlCell
        dec OLW
        bpl .c
        ldx OLTMP+1             ; what it makes, under the middle
        lda OlBit,x
        and OLRULE
        pha
        lda OLTMP
        clc
        adc #3
        tax
        pla
        ldy #3
        jsr OlCell
        inc OLK
        lda OLK
        cmp #8
        bne .x
        lda #OW_FIRST
        sta OLJOB
.x      rts

OlCellX .byte 6, 3, 0           ; bit 0 the right cell, 2 the left
OlBit   .byte 1, 2, 4, 8, 16, 32, 64, 128

; OlCell: at column X, row Y, a cell: on (A not 0), two by two dots; off, one.
        SUBROUTINE
OlCell  stx OLI
        sty OLAT                ; (OLI, OLAT: free while the rule is drawn)
        pha
        jsr Plot
        pla
        beq .x
        ldx OLI
        inx
        ldy OLAT
        jsr Plot
        ldx OLI
        ldy OLAT
        iny
        jsr Plot
        ldx OLI
        inx
        ldy OLAT
        iny
        jmp Plot
.x      rts

; OlFirst: the first row: one cell in the middle, or twelve rolls of the
; dice; drawn at the world's top.
        SUBROUTINE
OlFirst ldx #0
.c      lda #0
        ldy OLSTART
        beq .one
        stx OLI
        jsr OlRoll
        ldx OLI
.one    sta OLOLD,x
        sta OLNEW,x
        inx
        cpx #12
        bne .c
        lda OLSTART
        bne .put
        lda #$80                ; cell 48: byte 6's top bit
        sta OLOLD+6
        sta OLNEW+6
.put    ldy #79-OL_TOP
        jsr PutRow
        lda #0
        sta OLAT
        sta OLGEN
        sta OLGEN+1
        sta OLGEN+2
        sta OLK
        lda #OW_RUN
        sta OLJOB
        lda #$05
        ora OLDIRTY
        sta OLDIRTY
        rts

; OlHalf: a sixth of the next row, 16 cells. After the last, the row is
; drawn and becomes the row above.
        SUBROUTINE
OlHalf  lda OLK
        bne .h1
        ldx OLSPEED             ; a new row: at SLOW, the next in 8 frames
        bne .f
        ldx #OL_SLOW
        stx OLT
.f      sta OLI                 ; cell 0: its left neighbour is cell 95
        ldx #11
.z      sta OLNEW,x
        dex
        bpl .z
        lda OLOLD+11
        and #1
        asl
        sta OLW
        lda OLOLD
        rol                     ; cell 0 into the carry
        lda OLW
        adc #0
        sta OLW                 ; left, itself
        lda OLK
.h1     clc                     ; where this sixth ends: 16 (OLK + 1)
        adc #1
        asl
        asl
        asl
        asl
        sta OLTMP+1
.c      lda OLI                 ; the right neighbour: cell i + 1, round
        clc
        adc #1
        cmp #96
        bcc .r
        lda #0
.r      tay
        lsr
        lsr
        lsr
        tax
        tya
        and #7
        tay
        lda OLOLD,x
        and OlMask,y
        cmp #1                  ; carry: it is on
        lda OLW
        rol
        and #7
        sta OLW
        tax
        lda OlBit,x             ; what the rule makes of the pattern
        and OLRULE
        beq .off
        lda OLI
        lsr
        lsr
        lsr
        tax
        lda OLI
        and #7
        tay
        lda OLNEW,x
        ora OlMask,y
        sta OLNEW,x
.off    inc OLI
        lda OLI
        cmp OLTMP+1
        bne .c
        inc OLK
        lda OLK
        cmp #6
        bne .x
        lda #0                  ; the row: drawn, counted, and the row above
        sta OLK
        inc OLAT
        lda OLAT
        cmp #OL_ROWS
        bne .row
        lda #0
        sta OLAT
.row    clc
        adc #OL_TOP
        eor #$FF
        sec
        adc #79
        tay
        jsr PutRow
        ldx #11
.cp     lda OLNEW,x
        sta OLOLD,x
        dex
        bpl .cp
        sed
        clc
        lda OLGEN
        adc #1
        sta OLGEN
        lda OLGEN+1
        adc #0
        sta OLGEN+1
        lda OLGEN+2
        adc #0
        sta OLGEN+2
        cld
.x      rts

OlMask  .byte $80, $40, $20, $10, $08, $04, $02, $01

; OlRoll: A = the next roll of Nearly English's dice. Changes X.
        SUBROUTINE
OlRoll  ldx #8
.b      lsr OLRNG+1
        ror OLRNG
        bcc .n
        lda OLRNG+1
        eor #$B4
        sta OLRNG+1
.n      dex
        bne .b
        lda OLRNG
        rts

; ---------------------------------------------------------------- the controls
; Running: left, right move the cursor along the rule's patterns; a tap of
; fire turns what that pattern makes over: a new rule, and the world starts
; again; fire held two thirds of a second pauses. Paused: left, right
; choose a knob; up, down change it, and the world starts again; fire goes
; on. RESET: the world starts again.
        SUBROUTINE
OlInput lda OLT
        beq .t
        dec OLT
.t      lda OLJOB
        cmp #OW_FIRST
        bcc .nocur
        lda OLCUR               ; the cursor, under its pattern
        asl
        sta OLTMP
        asl
        adc OLTMP
        asl
        adc #5
        ldy #6
        jsr SetCursor
        lda OLGO
        beq .ctl
        lda frame               ; the count, every fourth frame
        and #3
        bne .ctl
        lda #$04
        ora OLDIRTY
        sta OLDIRTY
        bne .ctl
.nocur  lda #$FF
        sta cur
.ctl    lda btnNew
        lsr
        bcc .nr
        jmp OlFresh
.nr     lda btnNew              ; fire
        bpl .held
        ldx #1
        lda OLGO
        bne .down
        stx OLGO                ; paused: go on
        ldx #$FF
.down   stx OLHOLD
        rts
.held   lda btn
        bpl .up
        lda OLHOLD              ; down: long enough, and it pauses
        beq .stick
        cmp #$FF
        beq .stick
        inc OLHOLD
        cmp #OL_HOLD-1
        bcc .stick
        lda #0
        sta OLGO
        lda #$FF
        sta OLHOLD
        rts
.up     lda OLHOLD              ; let go: a tap turns the pattern's output over
        ldx #0
        stx OLHOLD
        tax
        beq .stick
        inx
        beq .stick
        lda #7
        sec
        sbc OLCUR
        tax
        lda OlBit,x
        eor OLRULE
        sta OLRULE
        jmp OlFresh
.stick  lda OLGO
        beq .knobs
        lda joyNew              ; running: the cursor along the patterns
        bpl .nri
        ldx OLCUR
        cpx #7
        beq .nri
        inc OLCUR
.nri    bit joyNew
        bvc .x
        ldx OLCUR
        beq .x
        dec OLCUR
.x      rts
.knobs  lda joyNew
        and #$C0
        beq .nk
        ldx OLKNOB
        and #$80
        beq .left
        inx
        cpx #3
        bne .k
        ldx #0
        beq .k
.left   dex
        bpl .k
        ldx #2
.k      stx OLKNOB
        lda OLDIRTY
        ora #$0C
        sta OLDIRTY
.nk     lda joyNew
        and #$30
        beq .x
        ldx OLKNOB
        and #$10
        bne .upk
        lda OLKV,x
        beq .x
        dec OLKV,x
        jmp .changed
.upk    lda OLKV,x
        cmp OlKMax,x
        beq .x
        inc OLKV,x
.changed
        lda OLDIRTY
        ora #$18
        sta OLDIRTY
        cpx #2                  ; SPEED: at once
        beq .x
        cpx #0
        bne .fresh
        ldy OLRK                ; RULE: the preset
        lda OlRules,y
        sta OLRULE
.fresh  jmp OlFresh

OlKMax  .byte 7, 1, 1
OlRules .byte 30, 90, 110, 184, 54, 150, 45, 73

; ---------------------------------------------------------------- the text
;   RULE  30  ROWS 123
;   < RULE        30 > FIRE
; OlText: the lowest piece still to draw. 0: the rule's number. 1: ROWS.
; 2: the rows made. 3, 4: the knob line's halves.
        SUBROUTINE
OlText  ldx #0
        lda OLDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda OlTBit,x
        eor #$FF
        and OLDIRTY
        sta OLDIRTY
        lda #ST_ROW
        sta trow
        txa
        bne .n0
        sta tcol                ; "RULE " and its number
        STR OlSRule, 6
        lda OLRULE
        jsr OlThree
        jmp OlNum4
.n0     dex
        bne .n1
        lda #10                 ; " ROWS "
        sta tcol
        STR OlSRows, 6
        rts
.n1     dex
        bne .n2
        lda #16                 ; how many
        sta tcol
        ldy #0
        ldx #2
.d      lda OLGEN,x
        lsr
        lsr
        lsr
        lsr
        ora #"0"
        sta OLNUM,y
        iny
        lda OLGEN,x
        and #$0F
        ora #"0"
        sta OLNUM,y
        iny
        dex
        bpl .d
        ldx #0
.z      cpx #5
        beq .num
        lda OLNUM
        cmp #"0"
        bne .num
        inx
        ldy #0
.sh     lda OLNUM+1,y
        sta OLNUM,y
        iny
        cpy #5
        bne .sh
        lda #" "
        sta OLNUM+5
        bne .z
.num    lda #OLNUM
        sta tptr
        lda #0
        sta tptr+1
        lda #6
        sta tlen
        jmp DrawStr
.n2     lda #KN_ROW             ; the knob line, a half
        sta trow
        dex
        beq .right
        lda #0
        sta tcol
        lda OLKNOB
        asl
        asl
        sta OLTMP
        asl
        adc OLTMP
        adc #<OlKNames
        sta tptr
        lda #>OlKNames
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr
.right  lda #12
        sta tcol
        ldx OLKNOB
        bne .other
        lda OLRULE              ; RULE: the rule as it is
        jsr OlThree
        jsr OlNum4
        jmp .fire
.other  lda OlKBase,x
        clc
        adc OLKV,x
        asl
        asl
        adc #<OlKVals
        sta tptr
        lda #>OlKVals
        adc #0
        sta tptr+1
        lda #4
        sta tlen
        jsr DrawStr
.fire   STR OlSFire, 8
        rts

; OlThree: A (0-255) as " nnn" in OLNUM, spaces for leading noughts.
        SUBROUTINE
OlThree ldx #" "
        stx OLNUM
        ldx #"0"-1
.h      inx
        sec
        sbc #100
        bcs .h
        adc #100
        stx OLNUM+1
        ldx #"0"-1
.t      inx
        sec
        sbc #10
        bcs .t
        adc #10+"0"
        stx OLNUM+2
        sta OLNUM+3
        lda OLNUM+1
        cmp #"0"
        bne .x
        lda #" "
        sta OLNUM+1
        lda OLNUM+2
        cmp #"0"
        bne .x
        lda #" "
        sta OLNUM+2
.x      rts
OlNum4  lda #OLNUM
        sta tptr
        lda #0
        sta tptr+1
        lda #4
        sta tlen
        jmp DrawStr

OlTBit  .byte 1, 2, 4, 8, 16
OlKBase .byte 0, 0, 2
OlSRule .byte "RULE  "
OlSRows .byte " ROWS "
OlSFire .byte " > FIRE "
OlKNames .byte "< RULE      "
        .byte "< START     "
        .byte "< SPEED     "
OlKVals .byte " ONE", "RAND", "SLOW", "FAST"
OlHelp  .byte "    ONE-LINE WORLDS     "
        .byte "EACH ROW COMES FROM THE "
        .byte "ONE ABOVE, BY THE RULE  "
        .byte "DRAWN AT THE TOP.       "
        .byte "STICK, FIRE: A NEW RULE."
        .byte "HOLD FIRE: THE KNOBS    "
        .byte "FIRE TO START           "
