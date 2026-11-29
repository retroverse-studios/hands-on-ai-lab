; Nearly English: Shannon's experiment of 1948. Letters are chosen by dice
; from counts of which letter follows which, in 671 titles of Atari games.
; Looking back no letters, one, two or three.
; docs/rooms/nearly-english.md is the specification; sims/nearly_model.py the
; model this must match letter for letter. The counting was done on a
; desktop: the tables are in fourteen slices of their own, read through FarRd.
;
; A symbol is 0 for a title's start or end, then 1 to 37: space, 0-9, A-Z.
; A place in the tables is a 16-bit offset: its top five bits the slice, the
; rest the place in it. A list is pairs of symbol and share, the shares
; adding up to 256. An index is 38 offsets, one a symbol.

NE_LINES = 10
NE_WIDTH = 24
NE_STAY  = 150                  ; frames a full page stays
NE_SEED  = $2600

; Timer ticks: the longest time measured with `make run`, plus 2.
NE_START_T = 14                 ; to begin choosing a letter. After that it looks at the timer itself,
NE_EACH_T  = 7                  ; before each step along a list
NE_CLEAR_T = 17
NeTNeed .byte 12, 14, 12, TEXT_TICKS, TEXT_TICKS, TEXT_TICKS    ; by piece of text

; ---------------------------------------------------------------- start
        SUBROUTINE
NeInit  lda #0
        sta NEROOM
        sta NEDIRTY
        sta NEKNOB
        sta NEFIRST
        sta NESPD
        sta NEJOB
        lda #2
        sta NEORD
        lda #1
        sta NERUN
        lda #$FF
        sta cur
        rts

; NeFresh: the dice as they started, and an empty page.
        SUBROUTINE
NeFresh lda #<NE_SEED
        sta NERNG
        lda #>NE_SEED
        sta NERNG+1
        lda #0
        sta NEPICK
        sta NEPICK+1
; NeWipe: clear the page, and write from its top.
NeWipe  lda #12
        sta NEI
        lda #1
        sta NEJOB
        lda #0
        sta NELINE
        sta NEFULL
; NeNew: the next letter starts a title.
NeNew   lda #0
        sta NECOL
        sta NEA
        sta NEB
        sta NEC
        sta NEST
        rts

; NeEnd: the title being written is done. The next goes on the next line,
; and after the last line the page stays a while and is cleared.
        SUBROUTINE
NeEnd   lda NECOL
        beq NeNew
        inc NELINE
        lda NELINE
        cmp #NE_LINES
        bne NeNew
        lda #NE_STAY
        sta NEFULL
        bne NeNew

; ---------------------------------------------------------------- each frame
        SUBROUTINE
NeWork  ldx NEROOM
        bne .room
        cmp #0                  ; the help page
        bne .help
        lda btnNew
        bpl .help
        lda #1                  ; fire: into the room, writing
        sta NEROOM
        lda #$38
        sta NEDIRTY
        jmp NeFresh
.help   lda NEDIRTY
        cmp #14
        bcs .out
        TIME_LEFT TEXT_TICKS
        bcc .out
        lda NEDIRTY
        ldx #HELP_NE
        jsr HelpStep
        inc NEDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr NeInput
.sched  lda NEJOB               ; clearing the page comes first
        beq .text
        TIME_LEFT NE_CLEAR_T
        bcc .out
        dec NEI
        ldx NEI
        bne .col
        lda #0
        sta NEJOB
.col    jsr ClearCol
        jmp .sched
.text   lda NEDIRTY
        beq .letter
        ldx #0
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda INTIM
        bmi .out
        cmp NeTNeed,x
        bcc .out
        jsr NeText
        jmp .sched
.letter lda NEST                ; a letter half chosen goes on
        bne .more
        lda NERUN
        beq .out
        lda NEWAIT
        bne .out
        lda NELINE
        cmp #NE_LINES
        beq .out                ; (the page is full)
.more   TIME_LEFT NE_START_T
        bcc .out
        jsr NeLetter
        jmp .sched
.out    rts

; ---------------------------------------------------------------- the controls
; Fire: write or pause. Left, right: choose a knob. Up, down: change it, and
; the next letter starts a new title. RESET: the dice again, and an empty page.
        SUBROUTINE
NeInput lda NEWAIT              ; the once-a-frame counting
        beq .w
        dec NEWAIT
.w      lda NEFULL
        beq .f
        lda NERUN
        beq .f
        dec NEFULL
        bne .f
        jsr NeWipe
.f      lda btnNew
        lsr
        bcc .nr
        jmp NeFresh
.nr     lda btnNew
        bpl .nf
        lda NERUN
        eor #1
        sta NERUN
.nf     lda joyNew
        and #$C0
        beq .nk
        ldx NEKNOB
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
.k      stx NEKNOB
        lda NEDIRTY
        ora #$30
        sta NEDIRTY
.nk     lda joyNew
        and #$30
        beq .x
        ldx NEKNOB
        and #$10
        bne .up
        lda NEKV,x
        beq .x
        dec NEKV,x
        jmp .changed
.up     lda NEKV,x
        cmp NeMax,x
        beq .x
        inc NEKV,x
.changed
        lda NEDIRTY
        ora #$20
        sta NEDIRTY
        cpx #2                  ; SPEED changes nothing else
        beq .x
        lda NEST                ; (a letter half chosen is dropped: its roll is not)
        beq .e
        lda #0
        sta NEST
.e      jmp NeEnd
.x      rts

; ---------------------------------------------------------------- a letter
; NeLetter: choose the next letter, or go on choosing it. It finds the list
; for what has been written, rolls a byte, and goes down the list taking
; each share off the roll until the roll is less than a share.
        SUBROUTINE
NeLetter
        lda NEST
        beq .begin
        lda NEP                 ; going on: where it had got to
        ldx NEP+1
        jsr NeSeek
        ldy NEPY
        lda NEST
        cmp #2
        bne .sc
        jmp .walk
.sc     jmp .scan
.begin  inc NEPICK
        bne .p
        inc NEPICK+1
.p      lda NEA                 ; (for the status line: what it is chosen after)
        sta NELAST
        lda NEB
        sta NELAST+1
        lda NEC
        sta NELAST+2
        lda NECOL
        bne .dice
        ldx NEFIRST
        beq .dice
        lda #0                  ; the first letter is given: no roll
        sta NELAST
        sta NELAST+1
        sta NELAST+2
        txa
        clc
        adc #NE_A-1
        sta NEX
        jmp NeHave
.dice   ldy #8                  ; eight steps of the shift register: a roll
.s      lsr NERNG+1
        ror NERNG
        bcc .n
        lda NERNG+1
        eor #$B4
        sta NERNG+1
.n      dey
        bne .s
        lda NERNG
        sta NER
        ldx NEORD               ; the list, by how far back it looks
        bne .o1
        lda #<NE_L0
        ldx #>NE_L0
        jsr NeSeek
        jmp .list
.o1     dex
        bne .o2
        lda #<NE_I1
        ldx #>NE_I1
        jsr NeSeek
        lda NEC
        jsr NeIdx
        jmp .list
.o2     dex
        bne .o3
        lda #<NE_I2
        ldx #>NE_I2
        jsr NeSeek
        lda NEB
        jsr NeIdx
        lda NEC
        jsr NeIdx
        jmp .list
.o3     lda #<NE_I3
        ldx #>NE_I3
        jsr NeSeek
        lda NEA
        jsr NeIdx
        lda NEB
        jsr NeIdx
        lda #1                  ; then a short list of third symbols, each with its list's place
        sta NEST
        ldy #0
.scan   jsr NeRdY
        cmp NEC
        beq .found
        iny
        iny
        iny
        lda INTIM
        bmi .yield
        cmp #NE_EACH_T
        bcs .scan
.yield  sty NEPY                ; no time: go on next unit
        rts
.found  iny
        jsr NeRdY
        pha
        iny
        jsr NeRdY
        tax
        pla
        jsr NeSeek
.list   lda #2
        sta NEST
        ldy #0
.walk   jsr NeRdY               ; a symbol,
        sta NEX
        iny
        jsr NeRdY               ; and its share
        iny
        sta t0
        cmp #0                  ; (a share of all 256 is kept as 0: the only one in its list)
        beq .have
        lda NER
        cmp t0
        bcc .have
        sbc t0                  ; (carry is set)
        sta NER
        lda INTIM
        bmi .yield
        cmp #NE_EACH_T
        bcs .walk
        bcc .yield
.have   lda #0
        sta NEST
; NeHave: the symbol NEX is chosen. Write it, or end the title.
NeHave  lda NEDIRTY
        ora #$06
        sta NEDIRTY
        lda NESPD               ; the wait before the next
        asl
        tax
        lda NeWaits,x
        sta NEWAIT
        ldx NEX
        beq .end
        lda NECOL
        cmp #NE_WIDTH
        beq .end
        lsr                     ; letters are drawn in pairs. An even place: this letter and a space
        bcs .odd
        lda NeChar,x
        sta NEPAIR
        sta NEPREV
        lda #" "
        sta NEPAIR+1
        lda NECOL
        bcc .put
.odd    lda NEPREV              ; an odd place: the letter before it and this one
        sta NEPAIR
        lda NeChar,x
        sta NEPAIR+1
        lda NECOL
        sec
        sbc #1
.put    sta NEPC
        lda NELINE
        sta NEPL
        lda NEDIRTY
        ora #$01
        sta NEDIRTY
        inc NECOL
        lda NEB
        sta NEA
        lda NEC
        sta NEB
        stx NEC
        rts
.end    jmp NeEnd

NeWaits .byte 8, 0, 2, 0        ; frames a letter, slow and fast

; NeSeek: go to the place whose offset is A (low) and X (high): the slice to
; NESL, the address to mw, and the offset kept in NEP.
        SUBROUTINE
NeSeek  sta mw
        sta NEP
        stx NEP+1
        txa
        and #7
        ora #$F0
        sta mw+1
        txa
        lsr
        lsr
        lsr
        clc
        adc #SL_NE0
        sta NESL
        rts

; NeIdx: go to the place that entry A of the index here points at.
NeIdx   asl
        tay
        jsr NeRdY
        pha
        iny
        jsr NeRdY
        tax
        pla
        jmp NeSeek

; NeRdY: A = byte Y of the place. Leaves Y alone.
NeRdY   ldx NESL
        jmp FarRd

; ---------------------------------------------------------------- the text
; NeText: draw piece X. 0: two letters of the title. 1: what the last letter
; was chosen after. 2: the letter. 3: AFTER and COMES. 4, 5: the knob line.
        SUBROUTINE
NeText  lda NeBit,x
        eor #$FF
        and NEDIRTY
        sta NEDIRTY
        txa
        bne .n0
        lda NEPL                ; the title's letters: line * 6 down
        asl
        adc NEPL
        asl
        sta trow
        lda NEPC
        sta tcol
        lda #NEPAIR
        ldx #2
        bne .zp
.n0     lda #ST_ROW
        cpx #4
        bcc .row
        lda #KN_ROW
.row    sta trow
        dex
        bne .n1
        lda #6                  ; what it looked back at: as many symbols as LOOK BACK says
        sta tcol
        ldy #2
.c      ldx NELAST,y
        lda NeChar,x
        cpx #0
        bne .ch
        lda #"-"                ; (a title's start)
.ch     sta NENUM,y
        dey
        bpl .c
        lda #" "
        sta NENUM+3
        ldx NEORD               ; blank what it did not look at
        cpx #3
        beq .four
        sta NENUM
        cpx #2
        beq .four
        sta NENUM+1
        cpx #1
        beq .four
        sta NENUM+2
.four   lda #NENUM
        ldx #4
.zp     sta tptr
        stx tlen
        lda #0
        sta tptr+1
        jmp DrawStr
.n1     dex
        bne .n2
        lda #16                 ; the letter chosen. A title's end is a full stop
        sta tcol
        ldx NEX
        lda NeChar,x
        sta NENUM
        lda #" "
        sta NENUM+1
        lda #NENUM
        ldx #2
        bne .zp
.n2     dex
        bne .n3
        stx tcol                ; (X is 0) "AFTER" and "COMES"
        ldx #ST_NE
        jsr DataStr
        lda #10
        sta tcol
        ldx #ST_NE+1
        jmp DataStr
.n3     dex
        bne .n4
        stx tcol                ; the knob's name
        ldx #ST_TREE+8
        jsr DataStr
        lda NEKNOB
        clc
        adc #ST_NE+2
        tax
        jmp DataStr
.n4     lda #12                 ; its value, and " > FIRE"
        sta tcol
        lda #" "
        sta NENUM
        sta NENUM+1
        sta NENUM+2
        ldx NEKNOB
        bne .k1
        lda NEORD
        ora #"0"
        bne .last
.k1     dex
        bne .k2
        lda NEFIRST
        bne .let
        lda #"A"                ; " ANY"
        sta NENUM+1
        lda #"N"
        sta NENUM+2
        lda #"Y"
        bne .last
.let    clc
        adc #"A"-1
        bne .last
.k2     lda NESPD               ; SLOW or FAST
        asl
        asl
        tax
        lda NeSpeeds,x
        sta NENUM
        lda NeSpeeds+1,x
        sta NENUM+1
        lda NeSpeeds+2,x
        sta NENUM+2
        lda NeSpeeds+3,x
.last   sta NENUM+3
        lda #NENUM
        sta tptr
        lda #0
        sta tptr+1
        lda #4
        sta tlen
        jsr DrawStr
        ldx #ST_TREE+16
        jmp DataStr

NeBit   .byte 1, 2, 4, 8, 16, 32
NeMax   .byte 3, 26, 1
NeSpeeds .byte "SLOW", "FAST"
; A symbol as a character. A title's end is a full stop.
NeChar  .byte ". 0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"

        include "nearly_tables.inc"
