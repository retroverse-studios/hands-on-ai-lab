; The K-Means Stepper's second slice: its text, and the controls while the
; player places centres or points. kmeans.inc calls in through KmFar, in the
; fixed slice, with X the entry. Nothing here can call back: it sets KREQ to
; ask for a fresh start when it returns.

        SUBROUTINE
Km2Go   lda Km2Hi,x
        pha
        lda Km2Lo,x
        pha
        rts
Km2Lo   .byte <(KmText-1), <(KmPlace-1), <(KmOwnPts-1), <(KmOwnCen-1)
Km2Hi   .byte >(KmText-1), >(KmPlace-1), >(KmOwnPts-1), >(KmOwnCen-1)

; KmOwnPts: no points, and the player places them.
KmOwnPts
        lda #0
        sta KN
        sta KHOLD
        lda #2
        sta KMODE
        lda #48
        sta KCUX
        lda #32
        sta KCUY
        bne KmOwn
; KmOwnCen: the player places the K centres, one at a time.
KmOwnCen
        lda #1
        sta KMODE
        lda #0
        sta KPL
        jsr KmCenCur
KmOwn   inc KREQ
        jmp KmCur

; KmCenCur: the cursor to where centre KPL's track starts, kept inside its range.
        SUBROUTINE
KmCenCur
        lda KPL
        asl
        asl
        asl
        asl
        pha
        tay
        ldx #1
        jsr RamRd
        sta KTMP
        pla
        ora #$80
        tay
        ldx #1
        jsr RamRd
        tay
        lda KTMP
        jsr Km2Scr
        lda LX1
        cmp #2
        bcs .x0
        lda #2
.x0     cmp #93
        bcc .x1
        lda #92
.x1     sta KCUX
        lda LY1
        cmp #2
        bcs .y0
        lda #2
.y0     cmp #62
        bcc .y1
        lda #61
.y1     sta KCUY
        rts

KmCur   lda KCUX
        ldy KCUY
        jmp SetCursor

; KmPlace: the controls while the player places centres (KMODE 1) or points (2).
        SUBROUTINE
KmPlace lda btnNew
        and #$01                ; RESET: begin the placing again
        beq .nr
        lda KMODE
        cmp #1
        beq KmOwnCen
        bne KmOwnPts
.nr     lda joy                 ; the stick moves the cursor: at once, then after a wait, then fast
        and #$F0
        bne .held
        sta KREP
        beq .fire
.held   lda joyNew
        and #$F0
        beq .rep
        lda #0
        sta KREP
        beq .move
.rep    inc KREP
        lda KREP
        cmp #K_DELAY
        bcc .fire
        lda #K_DELAY-K_RATE
        sta KREP
.move   lda joy
        bpl .nright
        lda KCUX
        cmp #92
        bcs .nright
        inc KCUX
.nright bit joy
        bvc .nleft
        lda KCUX
        cmp #3
        bcc .nleft
        dec KCUX
.nleft  lda joy
        and #$20
        beq .ndown
        lda KCUY
        cmp #61
        bcs .ndown
        inc KCUY
.ndown  lda joy
        and #$10
        beq .nup
        lda KCUY
        cmp #3
        bcc .nup
        dec KCUY
.nup    jsr KmCur
.fire   lda KJOB                ; (nothing is dropped while the picture is being drawn)
        bne .x
        lda KMODE
        cmp #1
        bne .points
        lda btnNew              ; placing centres: fire drops this one
        bpl .x
        ldx KPL
        jsr KmHere
        ldx KPL
        lda KPX
        sta KCX,x
        lda KPY
        sta KCY,x
        jsr Km2Hist0
        lda KPL                 ; its mark
        sta KI
        inc KPL
        lda #KJ_MARKS
        sta KJOB
        lda KDIRTY
        ora #$01
        sta KDIRTY
        lda KPL
        cmp KK
        beq .normal
        jsr KmCenCur            ; the next one
        jmp KmCur
.normal lda #0                  ; all down: the stepper again
        sta KMODE
        lda #$FF
        sta cur
        lda #$0F
        sta KDIRTY
.x      rts
.points lda btn                 ; placing points: a tap drops one, fire held still finishes
        bmi .down
        lda KHOLD
        beq .x
        lda #0
        sta KHOLD
        lda KN
        cmp #NPOINTS
        bcs .x
        jsr KmHere
        ldy KN
        lda KPX
        ldx #0
        jsr RamWr
        lda KN
        clc
        adc #K_PY
        tay
        lda KPY
        ldx #0
        jsr RamWr
        lda KN
        clc
        adc #K_GRP
        tay
        lda #$FF
        ldx #0
        jsr RamWr
        inc KN
        ldx KCUX
        ldy KCUY
        jsr Plot
        lda KDIRTY
        ora #$01
        sta KDIRTY
        rts
.down   lda KHOLD
        bne .count
        lda btnNew
        bpl .x
        inc KHOLD
        rts
.count  inc KHOLD
        lda KHOLD
        cmp #K_HOLD
        bcc .x
        lda #0
        sta KHOLD
        lda KN                  ; held still: done, if there is a point to sort
        beq .x
        lda #0
        sta KMODE
        lda #$FF
        sta cur
        inc KREQ
        rts

; KmHere: the place under the cursor into KPX, KPY: the lowest place across
; that is drawn in the cursor's column, (column x 8 + 2) / 3, and row x 4.
        SUBROUTINE
KmHere  lda #0
        sta mw+1
        lda KCUX
        asl
        asl
        rol mw+1
        asl
        rol mw+1
        clc
        adc #2
        sta mw
        bcc .n
        inc mw+1
.n      lda KCNT
        pha
        lda #3
        sta KCNT
        jsr Km2Div
        sta KPX
        pla
        sta KCNT
        lda KCUY
        asl
        asl
        sta KPY
        rts

; Copies of three short routines from kmeans.inc, which this slice cannot reach.
; Km2Scr: a place at A across, Y down, in the model's units, on screen into LX1, LY1.
        SUBROUTINE
Km2Scr  sta KTMP+1
        tya
        lsr
        lsr
        sta LY1
        lda KTMP+1
        asl
        sta LX1
        lda #0
        rol
        tay
        lda LX1
        clc
        adc KTMP+1
        sta LX1
        tya
        adc #0
        lsr
        ror LX1
        lsr
        ror LX1
        lsr
        ror LX1
        rts

; Km2Div: mw / KCNT, rounded down.
Km2Div  lda #0
        ldx #16
.dl     asl mw
        rol mw+1
        rol
        cmp KCNT
        bcc .dn
        sbc KCNT
        inc mw
.dn     dex
        bne .dl
        lda mw
        rts

; Km2Hist0: centre X's place is the first of its track.
Km2Hist0
        stx t0
        txa
        asl
        asl
        asl
        asl
        tay
        lda KCX,x
        ldx #1
        jsr RamWr
        lda t0
        asl
        asl
        asl
        asl
        ora #$80
        tay
        ldx t0
        lda KCY,x
        ldx #1
        jmp RamWr

; ---------------------------------------------------------------- the text
; Each half line is one unit. KDIRTY bit 0, 1: the status line's halves.
; 2, 3: the knob line's, which says what the controls do while the player
; is placing. The strings are in strings.inc, drawn by DataStr.
        SUBROUTINE
KmText  ldx #0
        lda KDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda KmBit,x
        eor #$FF
        and KDIRTY
        sta KDIRTY
        lda #ST_ROW
        cpx #2
        bcc .row
        lda #KN_ROW
.row    sta trow
        txa
        and #1
        beq .col
        lda #12
.col    sta tcol
        lda KmTextHi,x
        pha
        lda KmTextLo,x
        pha
        rts

KmBit   .byte 1, 2, 4, 8
KmTextLo .byte <(KmT0-1), <(KmT1-1), <(KmT2-1), <(KmT3-1)
KmTextHi .byte >(KmT0-1), >(KmT1-1), >(KmT2-1), >(KmT3-1)

        SUBROUTINE
KmT0    lda KMODE               ; the status line, left: what has happened
        cmp #1
        bne .notc
        ldx #ST_KM+6            ; "CENTRE 2/3": the one being placed
        jsr DataStr
        lda #" "
        sta KNUM
        sta KNUM+4
        sta KNUM+5
        lda KPL
        clc
        adc #"1"
        sta KNUM+1
        lda #"/"
        sta KNUM+2
        lda KK
        ora #"0"
        sta KNUM+3
        lda #6
        bne KmNum
.notc   cmp #2
        beq .count
        lda KFIRST
        beq .some
.count  lda KN                  ; "60 POINTS"
        jsr KmTwo
        lda #2
        jsr KmNum
        ldx #ST_KM
        bne KmStr
.some   ldx #ST_KM+1
        lda KPHASE
        cmp #2
        beq KmStr               ; "CONVERGED"
        inx
        jsr DataStr             ; "MOVED 10"
        lda KMOVED
        jsr KmTwo
        lda #2
        jsr KmNum
        ldx #ST_KM+3
        bne KmStr
KmT1    ldx #ST_KM+4            ; the status line, right: the total distance
        lda KMODE
        ora KFIRST
        bne KmStr
        inx
        jsr DataStr
        jsr KmShown
        lda #6
; KmNum: A characters (even) from KNUM.
KmNum   sta tlen
        lda #KNUM
        sta tptr
        lda #0
        sta tptr+1
        jmp DrawStr
KmT2    ldx KMODE               ; the knob line, left: the knob's name, or what the stick does
        beq .knob
        lda KmHintL-1,x
        tax
        bne KmStr
.knob   ldx #ST_TREE+8
        jsr DataStr
        ldx KKNOB
        lda KmName,x
        bne .name
        lda KSET
        clc
        adc #ST_KM+13
.name   tax
        bne KmStr
KmT3    ldx KMODE               ; the knob line, right: its value, or what fire does
        beq .value
        lda KmHintR-1,x
        tax
        bne KmStr
.value  ldx KKNOB
        beq .blank
        lda KKV,x
        clc
        adc KmValBase,x
        tax
        jsr DataStr
        ldx #ST_TREE+16
        bne KmStr
.blank  ldx #ST_TREE+17         ; SET's value is in its name
KmStr   jmp DataStr             ; string X of strings.inc, at tcol, trow

; KmTwo: A (0-99) as two characters in KNUM, no leading nought.
        SUBROUTINE
KmTwo   ldx #" "
        cmp #10
        bcc .units
        ldx #"0"
.tens   sbc #10                 ; (carry is set)
        inx
        cmp #10
        bcs .tens
.units  ora #"0"
        sta KNUM+1
        stx KNUM
        rts

; KmShown: the total distance into KNUM as " NN.NN". The total x 102 / 256
; is hundredths of the toy's unit.
        SUBROUTINE
KmShown lda KTOT
        sta mw
        lda KTOT+1
        sta mw+1
        lda #102
        sta mb
        jsr MulQS               ; r1 r2: hundredths, 0-9999
        ldy #0                  ; thousands, hundreds and tens, by taking them off
.digit  ldx #"0"
.sub    lda r1
        sec
        sbc KmPowLo,y
        sta t0
        lda r2
        sbc KmPowHi,y
        bcc .got
        sta r2
        lda t0
        sta r1
        inx
        bne .sub
.got    stx KD,y                ; (KD is free between the units of a job)
        iny
        cpy #3
        bne .digit
        lda #" "
        sta KNUM
        lda KD
        cmp #"0"
        bne .th
        lda #" "                ; no leading zero
.th     sta KNUM+1
        lda KD+1
        sta KNUM+2
        lda #"."
        sta KNUM+3
        lda KD+2
        sta KNUM+4
        lda r1
        ora #"0"
        sta KNUM+5
        rts

; ---------------------------------------------------------------- tables
KmPowLo .byte <1000, <100, <10
KmPowHi .byte >1000, >100, >10
KmName  .byte 0, ST_KM+11, ST_KM+12, ST_TREE+11         ; a knob's name as a string. 0: the set's
KmValBase .byte 0, ST_TREE+17, ST_KM+19, ST_TREE+25     ; a knob's value as a string: this and the value
KmHintL .byte ST_KM+7, ST_KM+9
KmHintR .byte ST_KM+8, ST_KM+10
