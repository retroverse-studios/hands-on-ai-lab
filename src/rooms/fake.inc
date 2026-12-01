; Real or fake: a real Atari title, or one Tiny GPT made up? You say, then
; a judge that knows only which pairs of letters are common.
; docs/rooms/real-or-fake.md is the specification; sims/fake_model.py the model.
;
; The judge's weights are a signed byte for each pair of character classes
; (29 by 29), in the data slice with the help page. Its sum over a title,
; over 0, says made up.

RFJ_JUDGE = 0                   ; the judge's sum over the title, and both scores
RFJ_IDLE  = 1
Rf_TEXT   = 40                  ; a step of text: a half line of help, 12 bytes copied from its slice, then drawn
Rf_HELPSL = SL_RFD

RfNeed  .byte 35, 0             ; each job's longest, measured 2026-12-01, plus 2
RfJobLo .byte <(RfJudge-1)
RfJobHi .byte >(RfJudge-1)

        include "fake_base.inc"

        SUBROUTINE
RfInit  lda #0
        sta RFROOM
        sta RFHALF
        sta RFDIRTY
        sta RFDIRTY+1
        lda #RFJ_IDLE
        sta RFJOB
RfCleared rts

; RfStart: fire on the help page, and RESET: the first title, no scores.
        SUBROUTINE
RfStart lda #0
        sta RFI
        sta RFST
        sta RFYOU
        sta RFMACH
        sta RFN
        sta RFHALF
        lda #RFJ_IDLE
        sta RFJOB
        lda #$FF                ; every line
        sta RFDIRTY
        lda #3
        sta RFDIRTY+1
        rts

RfLines lda #$35                ; lines 0, 2, 4 and 5, 8 and 9
        ora RFDIRTY
        sta RFDIRTY
        lda #3
        ora RFDIRTY+1
        sta RFDIRTY+1
        rts

; ------------------------------------------------------------ the controls
; Left: real. Right: made up. Then fire: the next title, round.
        SUBROUTINE
RfInput lda btnNew
        lsr
        bcc .nr
        jmp RfStart
.nr     lda RFJOB
        cmp #RFJ_IDLE
        bne .out
        lda RFST
        bne .shown
        lda joyNew
        and #$C0
        beq .out
        ldx #0
        and #$80
        beq .s
        inx
.s      stx RFSAID
        lda #0                  ; the judge from the title's start
        sta RFS
        sta RFS+1
        sta RFA
        sta RFC
        lda #RFJ_JUDGE
        sta RFJOB
.out    rts
.shown  lda btnNew
        bpl .out
        ldx RFI
        inx
        cpx #RF_N
        bcc .i
        ldx #0
.i      stx RFI
        lda #0
        sta RFST
        jmp RfLines

; ------------------------------------------------------------ the job
; RfJudge: the judge's sum over the title's pairs, start and end included,
; twelve pairs a unit; then both answers marked, and shown.
        SUBROUTINE
RfJudge jsr RfAt
        lda #12
        sta RFT+1
.c      ldy RFC
        lda #0                  ; past the end: the end, class 0
        cpy RFLEN
        bcs .cl
        lda (RFNUM),y
        jsr RfClass
.cl     pha                     ; the pair (before, this): weight 29 before + this
        ldx RFA
        clc
        adc RfM29Lo,x
        sta mw
        lda RfM29Hi,x
        adc #0
        sta mw+1
        lda mw
        clc
        adc #<RfW
        sta mw
        lda mw+1
        adc #>RfW
        sta mw+1
        ldy #0
        ldx #SL_RFD
        jsr FarRd
        ldx #0                  ; signed: its high byte
        cmp #$80
        bcc .p
        dex
.p      clc
        adc RFS
        sta RFS
        txa
        adc RFS+1
        sta RFS+1
        pla
        sta RFA
        inc RFC
        lda RFC
        cmp RFLEN
        beq .more               ; and the end, once more
        bcs .done
.more   dec RFT+1
        bne .c
        rts
.done   ldx #0                  ; over 0: made up
        lda RFS+1
        bmi .v
        ora RFS
        beq .v
        inx
.v      stx RFMSAID
        lda RFN                 ; the scores, to 99
        cmp #99
        bcs .shown
        inc RFN
        jsr RfTruth
        cmp RFSAID
        bne .m
        inc RFYOU
.m      jsr RfTruth
        cmp RFMSAID
        bne .shown
        inc RFMACH
.shown  lda #1
        sta RFST
        lda #RFJ_IDLE
        sta RFJOB
        jmp RfLines

; RfClass: A, a character, as its class: 1 a space, 2 a digit, 3-28 a letter.
        SUBROUTINE
RfClass cmp #' 
        bne .n
        lda #1
        rts
.n      cmp #'A
        bcs .l
        lda #2
        rts
.l      sec
        sbc #'A-3
        rts

; RfAt: RFNUM = where title RFI is, RFLEN its length.
        SUBROUTINE
RfAt    ldx RFI
        lda RfOffLo,x
        sta RFNUM
        lda RfOffHi,x
        sta RFNUM+1
        lda RfLen,x
        sta RFLEN
        rts

; RfTruth: A = 1 if title RFI was made up.
RfTruth ldx RFI
        lda RfFake,x
        rts

; ------------------------------------------------------------ text
; RfBuild: line RFLN: 0 its number, 2 the title, 4 and 5 the answers once
; shown, 8 the scores, 9 the knob line.
        SUBROUTINE
RfBuild ldx #23
        lda #' 
.b      sta RFLINE,x
        dex
        bpl .b
        lda RFLN
        bne .n0
        ldx #23                 ; "TITLE 12: REAL OR FAKE?"
.t0     lda RfL0,x
        sta RFLINE,x
        dex
        bpl .t0
        ldx RFI
        inx
        txa
        ldx #6
        jmp RfTwo
.n0     cmp #2
        bne .n2
        jsr RfAt                ; the title, in the middle
        lda #24
        sec
        sbc RFLEN
        lsr
        tax
        ldy #0
.tt     cpy RFLEN
        beq .out
        lda (RFNUM),y
        sta RFLINE,x
        inx
        iny
        bne .tt
.n2     cmp #8
        bne .n8
        ldx #23                 ; "YOU  7/10  MACHINE  6/10"
.t8     lda RfL8,x
        sta RFLINE,x
        dex
        bpl .t8
        lda RFYOU
        ldx #4
        jsr RfTwo
        lda RFN
        ldx #7
        jsr RfTwo
        lda RFMACH
        ldx #19
        jsr RfTwo
        lda RFN
        ldx #22
        jmp RfTwo
.n8     cmp #9
        bne .n9
        ldy #0                  ; the knob line
        lda RFST
        beq .k
        ldy #24
.k      ldx #0
.kc     lda RfKnobs,y
        sta RFLINE,x
        iny
        inx
        cpx #24
        bne .kc
.out    rts
.n9     ldx RFST                ; lines 4 and 5 only once shown
        beq .out
        cmp #4
        bne .n4
        ldx #23                 ; "YOU: FAKE  MACHINE: REAL"
.t4     lda RfL4,x
        sta RFLINE,x
        dex
        bpl .t4
        lda RFSAID
        ldx #5
        jsr RfWord
        lda RFMSAID
        ldx #20
        jmp RfWord
.n4     cmp #5
        bne .out
        jsr RfTruth             ; what it was
        tay
        beq .r
        ldy #24
.r      ldx #0
.rc     lda RfWas,y
        sta RFLINE,x
        iny
        inx
        cpx #24
        bne .rc
        rts

; RfWord: REAL (A = 0) or FAKE at RFLINE + X.
        SUBROUTINE
RfWord  asl
        asl
        tay
        lda #4
        sta RFT
.c      lda RfRF,y
        sta RFLINE,x
        inx
        iny
        dec RFT
        bne .c
        rts
RfRF    .byte "REALFAKE"

; RfTwo: A, under 100, as two places at RFLINE + X, a space for a leading zero.
        SUBROUTINE
RfTwo   ldy #'0-1
.t      iny
        sec
        sbc #10
        bcs .t
        adc #10+'0
        sta RFLINE+1,x
        cpy #'0
        bne .w
        ldy #' 
.w      sty RFLINE,x
        rts

        SUBROUTINE              ; (the next slice's locals start fresh)
        include "fake_tables.inc"
