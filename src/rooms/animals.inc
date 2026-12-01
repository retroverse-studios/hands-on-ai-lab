; Twenty questions: the Animal game, a tree that grows when it is wrong.
; docs/rooms/twenty-questions.md is the specification; sims/animals_model.py the model.
;
; The tree is in the rooms' RAM, node i at 3 i: what it is (a question,
; or 128 + an animal), then its yes and its no. Every screen is text,
; each line put together from a recipe: strings of the pool, and codes
; for your animal, its guess, the question it is at, the question chosen,
; and how many animals it knows.

AQS_ASK   = 0                   ; asking, or at an animal, guessing
AQS_WIN   = 1
AQS_PICKA = 2                   ; you choose your animal,
AQS_PICKQ = 3                   ; a question,
AQS_TELL  = 4                   ; and its answer for your animal
AQS_LEARN = 5
AQ_MOST   = 81                  ; nodes: 243 bytes
Tq_TEXT   = 40                  ; a step of text: a half line of help, 12 bytes copied from its slice, then drawn
Tq_HELPSL = SL_AQD

TqNeed  .byte 0                 ; no jobs: only text
TqJobLo .byte 0
TqJobHi .byte 0

        include "animals_base.inc"

        SUBROUTINE
TqInit  lda #0
        sta AQROOM
        sta AQHALF
        sta AQDIRTY
        sta AQDIRTY+1
        sta AQPA
        sta AQPQ
        sta AQJOB
TqCleared rts

; TqStart: fire on the help page, and RESET: a tree of one node, the cat;
; every line drawn.
        SUBROUTINE
TqStart lda #0
        sta AQHALF
        tay
        lda #128
        ldx #0
        jsr RamWr
        lda #0
        ldy #1
        ldx #0
        jsr RamWr
        lda #0
        ldy #2
        ldx #0
        jsr RamWr
        lda #1
        sta AQNODES
        sta AQKNOWN
        lda #$FF
        sta AQDIRTY
; TqNew: a new game, from the top.
TqNew   lda #0
        sta AQAT
        sta AQST
        jsr TqLoad
TqLines lda #$2C                ; lines 2, 3 and 5, and 8 and 9
        ora AQDIRTY
        sta AQDIRTY
        lda #3
        ora AQDIRTY+1
        sta AQDIRTY+1
        rts

; TqLoad: AQKIND = what node AQAT is. TqRd: A = byte X of node AQAT.
; TqNode: Y = 3 A, where node A is.
        SUBROUTINE
TqLoad  ldx #0
        jsr TqRd
        sta AQKIND
        rts
TqRd    stx AQT+1
        lda AQAT
        jsr TqNode
        tya
        clc
        adc AQT+1
        tay
        ldx #0
        jmp RamRd
TqNode  sta AQT
        asl
        adc AQT
        tay
        rts

; ------------------------------------------------------------ the controls
        SUBROUTINE
TqInput lda btnNew
        lsr
        bcc .nr
        jmp TqStart
.nr     lda btnNew
        bpl .ud
        ldx AQST
        cpx #AQS_WIN
        beq .new
        cpx #AQS_LEARN
        bne .f2
.new    jmp TqNew
.f2     cpx #AQS_PICKA
        bne .f3
        lda AQPA                ; your animal: its own guess is a win
        ora #128
        cmp AQKIND
        bne .q
        lda #AQS_WIN
        bne .set
.q      lda #AQS_PICKQ
        bne .set
.f3     cpx #AQS_PICKQ
        bne .ud
        lda #AQS_TELL
.set    sta AQST
        jmp TqLines
.ud     lda joyNew
        and #$30
        bne .yn
        rts
.yn     ldy #0                  ; up: yes, 1; down: no, 0
        and #$10
        beq .d
        iny
.d      sty AQT+1
        ldx AQST
        bne .n0
        lsr AQT+1
        jmp TqAsk
.n0     cpx #AQS_PICKA
        bne .n2
        ldx #0
        ldy #16
        lsr AQT+1
        jmp TqRound
.n2     cpx #AQS_PICKQ
        bne .n4
        ldx #1
        ldy #AQ_QS
        lsr AQT+1
        jmp TqRound
.n4     cpx #AQS_TELL
        bne .out
        lsr AQT+1
        jmp TqTell
.out    rts

; TqRound: the choice X (0 the animal, 1 the question) up (C set) or down
; one, round a list of Y.
        SUBROUTINE
TqRound sty AQR
        bcc .dn
        dec AQPA,x
        bpl .ok
        dey
        sty AQPA,x
        bpl .ok
.dn     inc AQPA,x
        lda AQPA,x
        cmp AQR
        bcc .ok
        lda #0
        sta AQPA,x
.ok     jmp TqLines

; TqAsk: up (C set) or down at a question: down the tree; at an animal:
; got it, or it gives up.
        SUBROUTINE
TqAsk   lda AQKIND
        bmi .animal
        ldx #1                  ; yes: byte 1, no: byte 2
        bcs .y
        inx
.y      jsr TqRd
        sta AQAT
        jsr TqLoad
        jmp TqLines
.animal lda #AQS_WIN
        bcs .s
        lda #AQS_PICKA
.s      sta AQST
        jmp TqLines

; TqTell: your animal's answer (C set: yes). Your animal becomes node n,
; its guess node n + 1, and the node it guessed the question, its yes
; and no those two. With no room for two more nodes it learns nothing.
        SUBROUTINE
TqTell  php
        lda #AQS_LEARN
        sta AQST
        lda AQNODES
        cmp #AQ_MOST-1
        bcc .room
        plp
        jmp TqLines
.room   lda AQNODES
        jsr TqNode
        lda AQPA
        ora #128
        ldx #0
        jsr RamWr
        lda AQNODES
        clc
        adc #1
        jsr TqNode
        lda AQKIND
        ldx #0
        jsr RamWr
        lda AQAT
        jsr TqNode
        lda AQPQ
        ldx #0
        jsr RamWr
        lda AQNODES             ; yes: n, or n + 1 if your animal's answer is no
        sta AQR
        plp
        bcs .y
        inc AQR
.y      iny
        lda AQR
        ldx #0
        jsr RamWr
        iny
        lda AQNODES             ; no: the other, 2 n + 1 less yes
        asl
        adc #1
        sec
        sbc AQR
        ldx #0
        jsr RamWr
        inc AQNODES
        inc AQNODES
        inc AQKNOWN
        jmp TqLines

; ------------------------------------------------------------ text
; TqBuild: line AQLN from its recipe for what the room is doing: bytes of
; string numbers, or $F0 and on for the codes, to $FF.
        SUBROUTINE
TqBuild ldx #23
        lda #' 
.b      sta AQLINE,x
        dex
        bpl .b
        lda #AQLINE
        sta AQP
        lda AQST                ; asking at an animal is its own screen: 6
        bne .s
        lda AQKIND
        bpl .q
        lda #6
        bne .s
.q      lda #0
.s      asl                     ; recipe 10 s + line
        sta AQR
        asl
        asl
        adc AQR
        adc AQLN
        tax
        lda TqRecLo,x
        sta AQNUM
        lda TqRecHi,x
        sta AQNUM+1
        ldy #0
.c      sty AQR
        lda (AQNUM),y
        cmp #$FF
        beq .out
        cmp #$F0
        bcc .str
        and #7
        tax
        lda TqCodeHi,x
        pha
        lda TqCodeLo,x
        pha
        rts                     ; to the code's routine, which ends at TqNext
.str    jsr TqCat
TqNext  ldy AQR
        iny
        bne .c
.out    rts

TqMine  lda AQPA
        clc
        adc #S_ANIMAL
        jsr TqCat
        jmp TqNext
TqGuess lda AQKIND
        and #127
        clc
        adc #S_ANIMAL
        jsr TqCat
        jmp TqNext
TqQuest lda AQKIND
        clc
        adc #S_QUEST
        jsr TqCat
        jmp TqNext
TqPickQ lda AQPQ
        clc
        adc #S_QUEST
        jsr TqCat
        jmp TqNext
TqCount ldx AQP                 ; two places, a space for a leading zero
        lda AQKNOWN
        ldy #'0-1
.t      iny
        sec
        sbc #10
        bcs .t
        adc #10+'0
        sta 1,x
        cpy #'0
        bne .w
        ldy #' 
.w      sty 0,x
        inx
        inx
        stx AQP
        jmp TqNext
TqCodeLo .byte <(TqMine-1), <(TqGuess-1), <(TqQuest-1), <(TqPickQ-1), <(TqCount-1)
TqCodeHi .byte >(TqMine-1), >(TqGuess-1), >(TqQuest-1), >(TqPickQ-1), >(TqCount-1)

; TqCat: string A of the pool onto the line, at AQP.
        SUBROUTINE
TqCat   tax
        lda TqStrLo,x
        sta mw
        lda TqStrHi,x
        sta mw+1
        lda TqStrN,x
        beq .out
        sta AQT
        ldy #0
        ldx AQP
.c      lda (mw),y
        sta 0,x
        inx
        iny
        cpy AQT
        bne .c
        stx AQP
.out    rts

        SUBROUTINE              ; (the next slice's locals start fresh)
        include "animals_tables.inc"
