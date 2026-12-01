; The common part of a room: its help page, the scheduler and its lines of
; text. tools/make_tables.py writes a copy for each room that uses it, with
; QQ its labels' prefix and ZZ its variables'. Rooms 29 to 36 use it.
;
; The room gives: QQStart (fire on the help page), QQInput (the controls,
; every frame), QQBuild (text line ZZLN into ZZLINE), QQCleared (the
; picture cleared), QQNeed and QQJobLo/Hi (its jobs: a need of 0 is idle),
; QQHelp (ten lines of 24 characters) and QQ_TEXT (a text step's ticks).
; QQ_HELPSL, if defined, is the slice QQHelp is in, when not the room's.
;
; Text: bit n of ZZDIRTY (n 0-7) or ZZDIRTY+1 (n 8-9) asks for line n, at
; row 8 n. A line is built, then drawn in two halves, one step each; its
; bit is cleared when it is built, so asking again while it is drawn draws
; it again after.

        SUBROUTINE
QQWork  ldx ZZROOM
        bne .room
        cmp #0
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta ZZROOM
        lda #0
        sta ZZHALF
        jmp QQStart
.help   lda ZZHALF              ; the help page, a half line a unit
        cmp #20
        bcs .out
        TIME_LEFT QQ_TEXT
        bcc .out
        lda ZZHALF
        and #$FE
        asl
        asl
        sta trow
        lda ZZHALF
        and #1
        beq .hc
        lda #12
.hc     sta tcol
        lda ZZHALF              ; 12 characters from QQHelp + 12 n
        asl
        asl
        sta ZZLN
        asl
        adc ZZLN
        adc #<QQHelp
        sta tptr
        lda #>QQHelp
        adc #0
        sta tptr+1
    IFCONST QQ_HELPSL
        lda tptr                ; a help page in another slice: copied here first
        sta mw
        lda tptr+1
        sta mw+1
        ldy #11
.hf     ldx #QQ_HELPSL
        jsr FarRd
        sta ZZLINE,y
        dey
        bpl .hf
        lda #ZZLINE
        sta tptr
        lda #0
        sta tptr+1
    ENDIF
        lda #12
        sta tlen
        jsr DrawStr
        inc ZZHALF
        jmp .help
.out    rts
.room   cmp #0
        bne .sched
        jsr QQInput
.sched  lda ZZDIRTY             ; text first, if there is time for a step
        ora ZZDIRTY+1
        ora ZZHALF
        beq .job
        TIME_LEFT QQ_TEXT
        bcc .job
        jsr QQText
        jmp .sched
.job    ldx ZZJOB
        lda QQNeed,x
        beq .out
        sta ZZT
        TIME_LEFT 0
        cmp ZZT
        bcc .out
        jsr .call
        jmp .sched
.call   lda QQJobHi,x
        pha
        lda QQJobLo,x
        pha
        rts

; QQText: a step of the lowest line asked for: built, then each half.
        SUBROUTINE
QQText  lda ZZHALF
        bne .draw
        ldx #0
        lda ZZDIRTY
        bne .lo
        lda ZZDIRTY+1
        ldx #8
.lo     lsr
        bcs .got
        inx
        bne .lo
.got    stx ZZLN
        lda QQBits,x            ; its bit cleared
        eor #$FF
        cpx #8
        bcs .hi
        and ZZDIRTY
        sta ZZDIRTY
        bcc .b
.hi     and ZZDIRTY+1
        sta ZZDIRTY+1
.b      inc ZZHALF
        jmp QQBuild
.draw   lda ZZLN
        asl
        asl
        asl
        sta trow
        lda #0
        ldx ZZHALF
        cpx #1
        beq .l
        lda #12
.l      sta tcol
        clc
        adc #ZZLINE
        sta tptr
        lda #0
        sta tptr+1
        lda #12
        sta tlen
        inc ZZHALF
        lda ZZHALF
        cmp #3
        bne .d
        lda #0
        sta ZZHALF
.d      jmp DrawStr
QQBits  .byte 1, 2, 4, 8, 16, 32, 64, 128, 1, 2

; QQClear: a column of the picture's top 64 rows a unit; then QQCleared.
        SUBROUTINE
QQClear ldx ZZK
        jsr ClearCol
        inc ZZK
        lda ZZK
        cmp #12
        bne .out
        lda #0
        sta ZZK
        jmp QQCleared
.out    rts

; QQRoll: A = a roll of the shift register (16 bits, taps $B400, eight
; steps), its low byte. Uses Y.
        SUBROUTINE
QQRoll  ldy #8
.s      lsr ZZRNG+1
        ror ZZRNG
        bcc .n
        lda ZZRNG+1
        eor #$B4
        sta ZZRNG+1
.n      dey
        bne .s
        lda ZZRNG
        rts

; QQDec: ZZNUM (16 bits, under 10000) as four digits into ZZLINE + X,
; with spaces for the leading zeros (a lone 0 stays). ZZNUM is used up.
        SUBROUTINE
QQDec   lda #'
        sta ZZT
        ldy #0
.dig    lda #'0-1
        sta ZZT+1
.sub    inc ZZT+1
        lda ZZNUM
        sec
        sbc QQTenLo,y
        pha
        lda ZZNUM+1
        sbc QQTenHi,y
        bcc .neg
        sta ZZNUM+1
        pla
        sta ZZNUM
        jmp .sub
.neg    pla
        lda ZZT+1
        cmp #'0
        bne .nz
        cpy #3
        beq .put
        lda ZZT                 ; a zero: a space before the first digit
        bne .put
.nz     lda #'0                 ; from here on zeros are zeros
        sta ZZT
        lda ZZT+1
.put    sta ZZLINE,x
        inx
        iny
        cpy #4
        bne .dig
        rts
QQTenLo .byte <1000, <100, <10, <1
QQTenHi .byte >1000, >100, >10, >1
