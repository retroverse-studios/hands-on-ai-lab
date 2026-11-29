; Iced or hot: a network learns which drinks you enjoy.
; docs/rooms/iced-or-hot.md is the specification; docs/04-maths-spec.md the arithmetic.

IST     = rs                    ; 0 the help page, 1 the room
IRUN    = rs+1                  ; 0 paused, 1 training, 2 sure, stopped
IEPL    = rs+2                  ; epochs done, in decimal (BCD), up to 9999
IEPH    = rs+3
ISTEP   = rs+4                  ; which of the four drinks is next, 0-3
IKNOB   = rs+5                  ; 0 HIDDEN, 1 RATE, 2 START
ISTART  = rs+6                  ; 0-15
IJOB    = rs+7                  ; 0 none, 1 a training step, 2 a map square
IUNIT   = rs+8                  ; the next unit of the job
ICELL   = rs+9                  ; the next map square: row in the high nybble, column in the low
ILEFT   = rs+10                 ; squares to draw before the next training step
IRIGHT  = rs+11                 ; this epoch's drinks on the right side of 128
ISURE   = rs+12                 ; and within 64 of the target
IDIRTY  = rs+13                 ; help: bit n is line n. Room: bits 0, 1 the status line's halves, 2, 3 the knob line's
ILAST   = rs+14                 ; IRIGHT of the last whole epoch
IHALF   = rs+15                 ; the help page: which half of the line is next

UNIT_TICKS      = 28            ; 1,792 cycles: room for any network unit
TEXT_TICKS      = 32            ; 2,048: room for half a line of text
CELLS_PER_EPOCH = 8
ST_ROW          = 64            ; the status line
KN_ROW          = 72            ; the knob line

; ---------------------------------------------------------------- start
        SUBROUTINE
IcedInit
        lda #0
        sta IST
        sta IKNOB
        sta ISTART
        sta nh                  ; HIDDEN 0: one neuron
        sta IHALF
        lda #4
        sta nshift              ; RATE 16
        lda #HELP_ALL
        sta IDIRTY
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
IcedWork
        ldx IST
        bne .room
        cmp #0                  ; the help page
        bne .help
        lda btnNew
        bpl .help
        lda #1                  ; fire: into the room, with a fresh network,
        sta IST                 ; paused. The map and the two lines draw over the help.
        jmp Restart
.help   lda IDIRTY
        beq .out
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr HelpLine
        jmp .help
.room   cmp #0
        bne .sched
        jsr IcedInput
.sched  lda IDIRTY              ; text first, but only between jobs
        beq .job
        lda IJOB
        bne .job
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr IcedText
        jmp .sched
.job    TIME_LEFT UNIT_TICKS
        bcc .out
        jsr IcedUnit
        jmp .sched
.out    rts

; ---------------------------------------------------------------- the controls
        SUBROUTINE
IcedInput
        lda btnNew
        bpl .nofire
        ldx IRUN                ; fire: run, or pause
        lda #1
        cpx #1
        bne .r
        lda #0
.r      sta IRUN
        lda IDIRTY
        ora #$0F
        sta IDIRTY
.nofire lda btnNew
        and #$01                ; RESET: the next start, paused
        beq .noreset
        lda ISTART
        clc
        adc #1
        and #15
        sta ISTART
        jmp Restart
.noreset
        lda IRUN
        cmp #1
        beq .done               ; the knobs move only while it is stopped
        lda joyNew
        and #$C0                ; left or right: the next knob
        beq .noknob
        ldx IKNOB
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
.k      stx IKNOB
        lda IDIRTY
        ora #$0C
        sta IDIRTY
.noknob lda joyNew
        and #$30                ; up or down: change it
        beq .done
        and #$10
        bne .up
        lda #$FF                ; down: -1
        bne .chg
.up     lda #1
.chg    ldx IKNOB
        beq .hid
        dex
        beq .rate
        clc                     ; START, 0-15 round and round
        adc ISTART
        and #15
        sta ISTART
        jmp Restart
.hid    clc                     ; HIDDEN, 0-4
        adc nh
        cmp #5
        bcs .done
        sta nh
        jmp Restart
.rate   clc                     ; RATE, 2^0 to 2^4
        adc nshift
        cmp #5
        bcs .done
        sta nshift
        jmp Restart
.done   rts

; Restart: the network from the current start, with the current knobs. Paused.
        SUBROUTINE
Restart ldx ISTART
        lda StartLo,x
        sta rngL
        lda StartHi,x
        sta rngH
        jsr NetInit
        lda #0
        sta IRUN
        sta IEPL
        sta IEPH
        sta ISTEP
        sta IJOB
        sta IRIGHT
        sta ISURE
        sta ILAST
        sta ICELL
        sta ILEFT
        lda #$0F
        sta IDIRTY
        rts

; ---------------------------------------------------------------- the work
; IcedUnit: one unit of the job under way, or start the next job.
        SUBROUTINE
IcedUnit
        lda IJOB
        bne .go
        lda IRUN                ; choose the next job
        cmp #1
        bne .cell
        lda ILEFT
        beq .train
        dec ILEFT
.cell   lda ICELL               ; a map square: the inputs are its day and drink
        and #$0F
        tax
        lda CellX,x
        sta XB
        lda ICELL
        lsr
        lsr
        lsr
        lsr
        tax
        lda CellY,x
        sta XB+1
        lda #2
        bne .start
.train  ldx ISTEP               ; a training step: the next drink
        lda In0,x
        sta XB
        lda In1,x
        sta XB+1
        lda Target,x
        sta tt
        lda #1
.start  sta IJOB
        lda #0
        sta IUNIT
.go     ldx IUNIT
        inc IUNIT
        cpx nh
        bcs .past               ; units 0 to nh-1: the hidden neurons
        jmp NetHid
.past   bne .after
        jsr NetOut              ; unit nh: the output
        lda IJOB
        cmp #1
        beq .score
        jmp CellDone
.score  lda outp                ; right: on the target's side of 128
        eor tt
        bmi .wrong
        inc IRIGHT
.wrong  lda tt                  ; sure: within 64 of it
        bne .hi
        lda outp
        cmp #64
        bcs .notsure
        bcc .sure
.hi     lda outp
        cmp #192
        bcc .notsure
.sure   inc ISURE
.notsure
        rts
.after  txa                     ; training only from here
        sec
        sbc nh                  ; 1: deltas; 2 to nh+1: hidden updates; nh+2: output update
        cmp #1
        bne .upd
        jmp NetDeltas
.upd    sec
        sbc #2
        cmp nh
        bcs .last
        tax
        jmp NetUpdHid
.last   jsr NetUpdOut
        lda #0                  ; the step is done
        sta IJOB
        inc ISTEP
        lda ISTEP
        cmp #4
        bne .x
        lda #0                  ; and so is the epoch
        sta ISTEP
        lda IEPL                ; one more, in decimal, stopping at 9999
        and IEPH
        cmp #$99
        beq .e
        sed
        clc
        lda IEPL
        adc #1
        sta IEPL
        lda IEPH
        adc #0
        sta IEPH
        cld
.e      lda IRIGHT
        sta ILAST
        lda #CELLS_PER_EPOCH
        sta ILEFT
        lda IDIRTY
        ora #$03
        sta IDIRTY
        lda ISURE
        cmp #4
        bne .ns
        lda #2                  ; SURE: stop
        sta IRUN
        lda IDIRTY
        ora #$0C
        sta IDIRTY
.ns     lda #0
        sta IRIGHT
        sta ISURE
.x      rts

; CellDone: shade the square by the output, and move on to the next square.
        SUBROUTINE
CellDone
        lda #0
        sta IJOB
        lda outp                ; shade = (outp + 8) / 16: 0-16
        clc
        adc #8
        ror
        lsr
        lsr
        lsr
        pha
        lda ICELL
        and #$0F
        tax
        lda ICELL
        lsr
        lsr
        lsr
        lsr
        tay
        pla
        jsr DrawCell
        lda ICELL               ; next: across, then down, then round again
        clc
        adc #1
        tax
        and #$0F
        cmp #12
        bne .s
        txa
        and #$F0
        clc
        adc #$10
        cmp #$80
        bne .t
        lda #0
.t      tax
.s      stx ICELL
        rts

; ---------------------------------------------------------------- the text
; Each half line, 12 characters, is one unit: IDIRTY bit 0 the status
; line's left half, 1 its right, 2 the knob line's left, 3 its right.
        SUBROUTINE
IcedText
        ldx #0
        lda IDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda HBits,x
        eor #$FF
        and IDIRTY
        sta IDIRTY
        lda #12
        sta tlen
        lda #ST_ROW
        cpx #2
        bcc .row
        lda #KN_ROW
.row    sta trow
        txa
        and #1
        tay
        lda IHalfCol,y
        sta tcol
        lda TextHi,x            ; high byte first: rts takes the low byte off first
        pha
        lda TextLo,x
        pha
        rts                     ; to the half's routine

TextLo  .byte <(StLeft-1), <(StRight-1), <(KnLeft-1), <(KnRight-1)
TextHi  .byte >(StLeft-1), >(StRight-1), >(KnLeft-1), >(KnRight-1)
IHalfCol .byte 0, 12

; The status line: "EPOCH    123  RIGHT 2/4 ", or "SURE AFTER   374 EPOCHS ".
        SUBROUTINE
StLeft  lda IRUN
        cmp #2
        beq .sure
        STR SEpoch, 8
        jmp Bcd4
.sure   STR SSure, 12
        rts

        SUBROUTINE
StRight lda IRUN
        cmp #2
        beq .sure
        STR SRight, 8
        lda ILAST
        ora #"0"
        sta NUMBUF
        lda #"/"
        sta NUMBUF+1
        lda #"4"
        sta NUMBUF+2
        lda #" "
        sta NUMBUF+3
        jmp Buf4
.sure   jsr Bcd4
        STR SEpochs, 8
        rts

; The knob line: "TRAINING. FIRE TO PAUSE ", or "< HIDDEN       2 > FIRE ".
        SUBROUTINE
KnLeft  lda IRUN
        cmp #1
        bne .knob
        STR SRunning, 12
        rts
.knob   STR SLeft, 2
        ldx IKNOB
        lda KnobName,x
        sta tptr
        lda #>SHidden
        sta tptr+1
        lda #10
        sta tlen
        jmp DrawStr

        SUBROUTINE
KnRight lda IRUN
        cmp #1
        bne .knob
        STR SRunning2, 12
        rts
.knob   ldx IKNOB               ; the value, 0-16
        beq .h
        dex
        beq .r
        ldx ISTART              ; START: 1-16
        inx
        txa
        bne .v
.h      lda nh                  ; HIDDEN: 0-4
        jmp .v
.r      ldx nshift              ; RATE: 1, 2, 4, 8, 16
        lda Pow2,x
.v      ldx #" "                ; as "  16" or "   2"
        stx NUMBUF
        stx NUMBUF+1
        cmp #10
        bcc .one
        sbc #10
        ldx #"1"
.one    stx NUMBUF+2
        ora #"0"
        sta NUMBUF+3
        jsr Buf4
        STR SKnobEnd, 8
        rts

; Bcd4: the epoch count as 4 characters, no leading zeros.
        SUBROUTINE
Bcd4    lda IEPH
        lsr
        lsr
        lsr
        lsr
        sta NUMBUF
        lda IEPH
        and #$0F
        sta NUMBUF+1
        lda IEPL
        lsr
        lsr
        lsr
        lsr
        sta NUMBUF+2
        lda IEPL
        and #$0F
        sta NUMBUF+3
        ldx #0
.z      lda NUMBUF,x            ; leading zeros to spaces, all but the last digit
        bne .digits
        lda #" "
        sta NUMBUF,x
        inx
        cpx #3
        bne .z
.digits lda NUMBUF,x
        cmp #" "
        beq .n
        ora #"0"
        sta NUMBUF,x
.n      inx
        cpx #4
        bne .digits
; Buf4: 4 characters from NUMBUF.
Buf4    lda #NUMBUF
        sta tptr
        lda #0
        sta tptr+1
        lda #4
        sta tlen
        jmp DrawStr

Pow2    .byte 1, 2, 4, 8, 16

; ---------------------------------------------------------------- the help page
HELP_ALL = %01111111

        SUBROUTINE
HelpLine
        ldx #0
        lda IDIRTY
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda HRow,x
        sta trow
        ldy IHALF
        lda IHalfCol,y
        sta tcol
        clc
        adc HLo,x
        sta tptr
        lda HHi,x
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        stx t0                  ; DrawStr uses X
        jsr DrawStr
        lda IHALF
        eor #1
        sta IHALF
        bne .x                  ; the right half next time
        ldx t0
        lda HBits,x
        eor #$FF
        and IDIRTY
        sta IDIRTY
.x      rts

HBits   .byte 1,2,4,8,16,32,64,128
HRow    .byte 0, 16, 24, 32, 48, 56, 72
HLo     .byte <H0, <H1, <H2, <H3, <H4, <H5, <H6
HHi     .byte >H0, >H1, >H2, >H3, >H4, >H5, >H6
H0      .byte "      ICED OR HOT       "
H1      .byte "ACROSS: HOW HOT THE DAY "
H2      .byte "UP: HOW HOT THE DRINK   "
H3      .byte "LIT: YOU WILL ENJOY IT  "
H4      .byte "CAN ONE NEURON LEARN    "
H5      .byte "WHAT YOU ENJOY?         "
H6      .byte "FIRE TO START           "

; ---------------------------------------------------------------- tables
In0     .byte 0, 0, 255, 255    ; how hot the day is
In1     .byte 0, 255, 0, 255    ; how hot the drink is
Target  .byte 0, 255, 255, 0    ; enjoy it: exactly one is hot
CellX   .byte 0, 23, 46, 70, 93, 116, 139, 162, 185, 209, 232, 255
CellY   .byte 255, 219, 182, 146, 109, 73, 36, 0   ; top row: the hottest drink

        include "starts.inc"

SEpoch  .byte "EPOCH   "
SRight  .byte "  RIGHT "
SSure   .byte "SURE AFTER  "
SEpochs .byte " EPOCHS "
SRunning .byte "TRAINING. FIRE TO PAUSE "
SRunning2 = SRunning + 12
SLeft   .byte "< "
SKnobEnd .byte " > FIRE "
SHidden .byte "HIDDEN    "
SRate   .byte "RATE      "
SStart  .byte "START     "
KnobName .byte <SHidden, <SRate, <SStart
        IF >SHidden != >SStart
            ECHO "the knob names must share a page"
            ERR
        ENDIF
