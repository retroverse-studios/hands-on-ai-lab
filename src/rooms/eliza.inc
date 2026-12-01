; EZIZA: Weizenbaum's therapist of 1966, which turns your words round.
; docs/rooms/eliza.md is the specification; sims/eliza_model.py the model.
;
; The stick builds a sentence from a start and an ending. Fire writes three
; lines to the log: the sentence, and the next of that start's answers,
; with the ending put into it. The log is eight lines of 24 characters in
; the rooms' RAM, slot i at 24 i, used round and round: EZTOP is the slot
; at the top of the screen.

EZJ_WIPE  = 0                   ; half a log slot filled with spaces
EZJ_WRITE = 1                   ; a line of the exchange put together, then kept, half a unit
EZJ_IDLE  = 2
El_TEXT   = 34                  ; a step of text: a half line is 32 at most

ElNeed  .byte 23, 19, 0         ; each job's longest, measured 2026-12-01, plus 2
ElJobLo .byte <(ElWipe-1), <(ElWrite-1)
ElJobHi .byte >(ElWipe-1), >(ElWrite-1)

        include "eliza_base.inc"

        SUBROUTINE
ElInit  lda #0
        sta EZROOM
        sta EZHALF
        sta EZDIRTY
        sta EZDIRTY+1
        sta EZSLOT
        sta EZPICK
        sta EZPICK+1
        lda #EZJ_IDLE
        sta EZJOB
ElCleared rts

; ElStart: fire on the help page, and RESET: the log wiped, every start's
; answers from the first.
        SUBROUTINE
ElStart lda #0
        sta EZK
        sta EZTOP
        sta EZHALF
        ldx #5
.t      sta EZTURN,x
        dex
        bpl .t
        lda #EZJ_WIPE
        sta EZJOB
        jsr ElCursor
        lda #3                  ; the sentence and the knob line
        ora EZDIRTY+1
        sta EZDIRTY+1
        rts

; ------------------------------------------------------------ the controls
        SUBROUTINE
ElInput lda btnNew
        lsr
        bcc .nr
        jmp ElStart
.nr     lda joyNew
        and #$C0                ; right or left: which word
        beq .ud
        ldx #0
        and #$80
        beq .s
        inx
.s      stx EZSLOT
        jsr ElCursor
.ud     lda joyNew
        and #$30
        beq .fire
        ldx EZSLOT
        and #$20                ; down: the next word, up: the one before, round
        beq .up
        inc EZPICK,x
        lda EZPICK,x
        cmp ElCount,x
        bcc .new
        lda #0
        sta EZPICK,x
        beq .new
.up     dec EZPICK,x
        bpl .new
        lda ElCount,x
        sec
        sbc #1
        sta EZPICK,x
.new    lda #1                  ; the sentence again
        ora EZDIRTY+1
        sta EZDIRTY+1
        jsr ElCursor
.fire   lda btnNew
        bpl .out
        lda EZJOB
        cmp #EZJ_IDLE
        bne .out
        ldx EZPICK              ; the exchange: its start, ending and answer
        stx EZS
        lda EZPICK+1
        sta EZE
        lda ElAnsAt,x
        clc
        adc EZTURN,x
        sta EZA
        inc EZTURN,x            ; that start's next answer, round
        lda EZTURN,x
        cmp ElAnsN,x
        bcc .k
        lda #0
        sta EZTURN,x
.k      lda #0
        sta EZQ
        sta EZK
        lda #EZJ_WRITE
        sta EZJOB
.out    rts

; ElCursor: under the word the stick changes.
        SUBROUTINE
ElCursor lda #8
        ldx EZSLOT
        beq .c
        ldx EZPICK
        lda #3
        clc
        adc ElStrN,x            ; (string x is start x)
        asl
        asl
.c      ldy #70
        jmp SetCursor

; ------------------------------------------------------------ the jobs
; ElWipe: half of log slot EZK / 2 all spaces. After the eighth slot, the
; log drawn.
        SUBROUTINE
ElWipe  jsr ElBlank
        lda EZK
        lsr
        jsr ElKeep
        inc EZK
        lda EZK
        cmp #16
        bne .out
        lda #0
        sta EZK
        lda #EZJ_IDLE
        sta EZJOB
        lda #$FF
        ora EZDIRTY
        sta EZDIRTY
.out    rts

; ElKeep: half of EZBUF to log slot A: the first half if EZK is even, the
; second if odd.
        SUBROUTINE
ElKeep  asl
        asl
        asl
        sta EZN
        asl
        adc EZN                 ; 24 A
        sta EZN
        ldx #0
        lda EZK
        lsr
        bcc .h
        ldx #12
.h      txa
        clc
        adc #12
        sta EZT+1
.w      stx EZT
        txa
        clc
        adc EZN
        tay
        lda EZBUF,x
        ldx #0
        jsr RamWr
        ldx EZT
        inx
        cpx EZT+1
        bne .w
        rts

; ElWrite: line EZQ of the exchange, the sentence, the answer's first line
; or its second. Unit EZK 0 puts it together; 1 and 2 keep its halves at
; the bottom of the log, in place of the top line.
        SUBROUTINE
ElWrite lda EZK
        beq .make
        lda EZTOP
        jsr ElKeep
        inc EZK
        lda EZK
        cmp #3
        bne .out
        lda #0
        sta EZK
        lda EZTOP
        clc
        adc #1
        and #7
        sta EZTOP
        inc EZQ
        lda EZQ
        cmp #3
        bne .out
        lda #EZJ_IDLE
        sta EZJOB
        lda #$FF                ; the whole log again
        ora EZDIRTY
        sta EZDIRTY
.out    rts
.make   inc EZK
        jsr ElBlank
        lda EZQ
        bne .a
        jmp ElSay0
.a      ldx EZA
        cmp #1
        bne .b
        txa                     ; the first line
        clc
        adc #S_FIRST
        jmp ElCat
.b      txa                     ; the second: before, the ending made yours, after
        clc
        adc #S_BEFORE
        jsr ElCat
        ldx EZA
        lda ElUses,x
        beq .af
        lda EZE
        clc
        adc #S_YOURS
        jsr ElCat
.af     lda EZA
        clc
        adc #S_AFTER
        jmp ElCat

; ElSay0: the sentence chosen onto the line started: "> I AM A BANANA".
        SUBROUTINE
ElSay0  lda #S_PROMPT
        jsr ElCat
        lda EZPICK
        jsr ElCat
        lda #S_SPACE
        jsr ElCat
        lda EZPICK+1
        clc
        adc #S_ENDING
        jmp ElCat

; ElBlank: EZBUF all spaces, to be put together from its start.
; ElBlankL: the same with the text line, EZLINE.
        SUBROUTINE
ElBlank ldx #EZBUF
        .byte $2C               ; (skips the next load)
ElBlankL ldx #EZLINE
        stx EZN
        lda #' 
        ldy #23
.b      sta 0,x
        inx
        dey
        bpl .b
        rts

; ElCat: string A of the pool onto the line being put together: EZN is
; where the next character goes, in zero page.
        SUBROUTINE
ElCat   tax
        lda ElStrLo,x
        sta mw
        lda ElStrHi,x
        sta mw+1
        lda ElStrN,x
        beq .out
        sta EZT
        ldy #0
        ldx EZN
.c      lda (mw),y
        sta 0,x
        inx
        iny
        cpy EZT
        bne .c
        stx EZN
.out    rts

; ------------------------------------------------------------ text
; ElBuild: lines 0-7 the log, from RAM; 8 the sentence; 9 the knob line.
        SUBROUTINE
ElBuild lda EZLN
        cmp #8
        bcs .bottom
        clc
        adc EZTOP
        and #7
        asl
        asl
        asl
        sta EZT+1
        asl
        adc EZT+1
        sta EZT+1
        ldx #0
.r      stx EZT
        txa
        clc
        adc EZT+1
        tay
        ldx #0
        jsr RamRd
        ldx EZT
        sta EZLINE,x
        inx
        cpx #24
        bne .r
        rts
.bottom bne .knob
        jsr ElBlankL
        jmp ElSay0
.knob   ldx #23
.k      lda ElKnob,x
        sta EZLINE,x
        dex
        bpl .k
        rts

ElCount .byte EZ_STARTS, EZ_ENDINGS

        SUBROUTINE              ; (the next slice's locals start fresh)
        include "eliza_tables.inc"
