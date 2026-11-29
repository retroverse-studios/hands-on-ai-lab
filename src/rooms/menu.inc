; The menu: the lab's title and its rooms. Up and down choose, fire enters.
; Every line of text is one unit of work, drawn when there is time.

NITEMS  = 1                     ; rooms built so far
msel    = rs                    ; the chosen item
mdirty  = rs+1                  ; lines still to draw: bit n is line n
mline   = rs+2
mhalf   = rs+3                  ; which half of the line is next: 0 left, 1 right
TEXT_TICKS = 32                 ; 2,048 cycles: room for half a line of text

ML_ITEM0 = 2                    ; the first item's line
ITEM_BITS = %00000100           ; all the item lines' bits
ALL_LINES = %00111111

        SUBROUTINE
MenuInit
        lda #0
        sta msel
        sta mhalf
        lda #ALL_LINES
        sta mdirty
        rts

        SUBROUTINE
MenuWork
        cmp #0
        bne .draw               ; only the first part of a frame reads the controls
        lda joyNew
        and #$10                ; up
        beq .nu
        ldx msel
        dex
        bpl .su
        ldx #NITEMS-1
.su     stx msel
        lda mdirty
        ora #ITEM_BITS
        sta mdirty
.nu     lda joyNew
        and #$20                ; down
        beq .nd
        ldx msel
        inx
        cpx #NITEMS
        bne .sd
        ldx #0
.sd     stx msel
        lda mdirty
        ora #ITEM_BITS
        sta mdirty
.nd     lda btnNew
        bpl .draw               ; fire enters the chosen room
        ldx msel
        lda MenuRoom,x
        sta nextroom
        rts
.draw   lda mdirty
        beq .out
        TIME_LEFT TEXT_TICKS
        bcc .out
        ldx #0                  ; the lowest line still to draw
        lda mdirty
.f      lsr
        bcs .got
        inx
        bne .f
.got    stx mline
        jsr MenuLine            ; half of it
        lda mhalf
        eor #1
        sta mhalf
        bne .draw               ; the right half next
        ldx mline
        lda Bits,x              ; both halves done
        eor #$FF
        and mdirty
        sta mdirty
        jmp .draw
.out    rts

; MenuLine: draw half mhalf of line mline: 12 characters.
        SUBROUTINE
MenuLine
        ldx mline
        lda MLRow,x
        sta trow
        lda #12
        sta tlen
        ldy mhalf
        lda MHalfCol,y
        sta tcol
        cpx #ML_ITEM0
        bcc .static
        cpx #ML_ITEM0+NITEMS
        bcs .static
        txa                     ; an item
        sec
        sbc #ML_ITEM0
        tax
        lda mhalf
        bne .right
        stx t0                  ; left half: a marker, then the name's first 10 characters
        lda #<Mark
        cpx msel
        beq .m
        lda #<NoMark
.m      sta tptr
        lda #>Mark
        sta tptr+1
        lda #2
        sta tlen
        jsr DrawStr
        ldx t0
        lda ItemLo,x
        sta tptr
        lda ItemHi,x
        sta tptr+1
        lda #10
        sta tlen
        jmp DrawStr
.right  lda ItemLo,x            ; right half: the name's last 12 characters
        clc
        adc #10
        sta tptr
        lda ItemHi,x
        adc #0
        sta tptr+1
        jmp DrawStr
.static lda MLLo,x
        ldy mhalf
        clc
        adc MHalfCol,y
        sta tptr
        lda MLHi,x
        adc #0
        sta tptr+1
        jmp DrawStr

MHalfCol .byte 0, 12

Bits    .byte 1,2,4,8,16,32,64,128

; Picture row of each line. Lines sit on multiples of 8 so they never touch
; rows 6 and 7 of an 8-row band.
MLRow   .byte 0, 16, 32, 56, 64, 72
MLLo    .byte <M0, <M1, 0, <M3, <M4, <M5
MLHi    .byte >M0, >M1, 0, >M3, >M4, >M5

M0      .byte "    HANDS-ON AI LAB     "
M1      .byte "  MACHINES THAT LEARN   "
M3      .byte "UP DOWN  CHOOSE         "
M4      .byte "FIRE     ENTER          "
M5      .byte "SELECT   BACK TO MENU   "
Mark    .byte "> "
NoMark  .byte "  "
        IF >Mark != >NoMark
            ECHO "Mark and NoMark must share a page"
            ERR
        ENDIF

ItemLo  .byte <I0
ItemHi  .byte >I0
MenuRoom .byte ROOM_ICED
I0      .byte "ICED OR HOT           "
