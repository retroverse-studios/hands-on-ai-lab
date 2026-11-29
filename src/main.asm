; Hands-on AI Lab for the Atari 2600.
; A 128K 3E cartridge: 64 slices of 2K ROM and up to 32 banks of 1K RAM.
; The 6507 does every sum; the cartridge only switches memory.
;
; 3E, as docs/03-lab-plan.md describes it:
;   - $F800-$FFFF is always the last slice, slice 63: this file's fixed part;
;   - writing n to $3F puts ROM slice n at $F000-$F7FF;
;   - writing n to $3E puts RAM bank n there instead, read at $F000-$F3FF,
;     written at $F400-$F7FF.
; Code that touches RAM therefore runs from the fixed slice, and puts the
; caller's slice (curslice) back before it returns.
;
; Waiting for the timer watches INTIM, never TIMINT. Reading INTIM after the
; timer has run out clears TIMINT's flag, so a room that checks the time a
; moment too late would leave a TIMINT wait waiting for ever. Rooms check the
; time with TIME_LEFT, which treats a run-out timer as no time.
;
; Never write to the RAM through an indexed address that crosses a page:
; the 6507 first reads the uncorrected address, and a read of the write
; half stores whatever is on the bus there.
;
; Build: make (see the Makefile). NTSC, documented opcodes only.

        processor 6502
        include "vcs.h"
        include "macros.inc"

SLICES          = 64            ; 128K
SL_MENU         = 0
SL_SQUARES      = 1             ; MulQS's tables, all 2K of the slice
SL_ICED         = 2             ; the network and the Iced or hot room
SQ_SLICE        = SL_SQUARES    ; tells mul.inc to switch the tables in
RAM_PIC         = 0             ; the RAM bank that holds the picture

VB_TIM          = 62            ; picture off from line 3 to line 55
OS_TIM          = 52            ; and from line 217 to line 261
CLEAR_UNITS     = 8             ; clearing the picture: 8 units of 128 bytes
CELL_COL        = $CA           ; the picture's colour, B3/S23's green

NROOMS          = 2
ROOM_MENU       = 0
ROOM_ICED       = 1

; ---------------------------------------------------------------- zero page
        seg.u vars
        org $80
; the framework
frame   ds 1
curslice ds 1                   ; the ROM slice to put back after touching RAM
room    ds 1
nextroom ds 1                   ; $FF: stay. Otherwise the room to start next frame
clearing ds 1                   ; starting a room: 2-9 clear a piece of the picture, 1 the room's start
joy     ds 1                    ; joystick, 1 = pushed: bit 7 right, 6 left, 5 down, 4 up
joyNew  ds 1                    ; pushed this frame and not last
btn     ds 1                    ; 1 = pressed: bit 7 fire, 1 select, 0 reset
btnNew  ds 1
tcol    ds 1                    ; text: column 0-23, even
trow    ds 1                    ; text: picture row 0-74 of the characters' top
tptr    ds 2                    ; text: the characters
tlen    ds 1                    ; text: how many, even
; the multiply (src/maths/mul.inc)
mw      ds 2
mb      ds 1
r0      ds 1
r1      ds 1
r2      ds 1
t0      ds 1
pSL     ds 2
pSH     ds 2
pDL     ds 2
pDH     ds 2
; the network (src/maths/net.inc)
NMAXW   = 17                    ; 4 hidden x 3, then 5
rngL    ds 1
rngH    ds 1
nh      ds 1
nshift  ds 1
w2base  ds 1
n2      ds 1
WL      ds NMAXW
WH      ds NMAXW
XB      ds 3
HID     ds 5
DHL     ds 4
DHH     ds 4
dol     ds 1
doh     ds 1
tt      ds 1
outp    ds 1
acc0    ds 1
acc1    ds 1
acc2    ds 1
wi      ds 1
ti      ds 1
cnt     ds 1
jj      ds 1
kk      ds 1
wb      ds 1
inp     ds 2
; each room's own, shared because only one room runs at a time
rs      ds 16
ZPEND
        ECHO "zero page: $80 to", ZPEND-1, "-", [$100 - ZPEND]d, "bytes left for the stack"
        IF ZPEND > $F4
            ECHO "zero page leaves under 12 bytes for the stack"
            ERR
        ENDIF

; Text and drawing borrow the network's scratch bytes. They never run in
; the middle of a network unit.
g1      = wi
g2      = ti
gy      = cnt
wp      = acc0                  ; and acc1
NUMBUF  = DHL                   ; 8 bytes for numbers turned into text

; ---------------------------------------------------------------- the slices
        seg code

; Slice 0: the menu.
        org SL_MENU * $800
        rorg $F000
        include "rooms/menu.inc"
        ECHO "slice 0, menu:", [$F800 - *]d, "bytes free"

; Slice 1: the quarter-square tables, page-aligned, 2K exactly.
        org SL_SQUARES * $800
        rorg $F000
        include "squares.inc"

; Slice 2: the network and Iced or hot.
        org SL_ICED * $800
        rorg $F000
        include "maths/net.inc"
        include "rooms/iced.inc"
        ECHO "slice 2, Iced or hot:", [$F800 - *]d, "bytes free"

; Slices 3 to 62: empty, for the rooms to come.
        org 3 * $800
        rorg $F000
        ds (SLICES - 4) * $800, $FF

; ---------------------------------------------------------------- the fixed slice
        org (SLICES - 1) * $800
        rorg $F800

Reset   sei
        cld
        ldx #$FF
        txs
        lda #0
.clr    sta 0,x                 ; the TIA and the RAM, $FF down to $01
        dex
        bne .clr
        lda #>SqLo              ; MulQS's pointers: the high bytes never change
        sta pSL+1
        lda #>SqHi
        sta pSH+1
        lda #>NgLo
        sta pDL+1
        lda #>NgHi
        sta pDH+1
        lda #6                  ; three copies of each sprite, 32 dots apart
        sta NUSIZ0
        sta NUSIZ1
        lda #CELL_COL
        sta COLUP0
        sta COLUP1
        lda #ROOM_MENU          ; start in the menu
        sta nextroom
        lda #SL_MENU
        sta curslice

; ---------------------------------------------------------------- the frame
; Lines 0-2 VSYNC. 3-55 picture off: input, then the room's work. 56-215 the
; picture, 80 rows of 2 lines. 216-261 picture off: the room's work again.
Frame   lda #2
        sta WSYNC
        sta VBLANK
        sta VSYNC
        sta WSYNC
        sta WSYNC
        sta WSYNC
        lda #0
        sta VSYNC
        lda #VB_TIM
        sta TIM64T
        inc frame

        lda frame               ; both sprites to this frame's place, as B3/S23 does:
        and #1                  ; player 0 at 32 or 40, player 1 sixteen dots right of it
        tax
        sta WSYNC
        lda PlaceP0,x           ; 4
        sta HMP0                ; 7
        lda PlaceP1,x           ; 11
        sta HMP1                ; 14
        jsr Return              ; 26
        nop                     ; 28
        nop                     ; 30
        sta RESP0               ; 33
        nop                     ; 35
        sta RESP1               ; 38
        sta WSYNC
        sta HMOVE
        jsr ReadInput           ; long after the HMOVE
        sta HMCLR

        lda nextroom            ; a new room: clear the picture over the next few
        bmi .work               ; frames, with the picture off, then start it
        sta room
        lda #$FF
        sta nextroom
        lda #CLEAR_UNITS+1
        sta clearing
.work   lda #0                  ; the room's work, picture-off part 1
        jsr Work
        lda #RAM_PIC            ; the picture's RAM in the window for the kernel
        sta $3E
        WAIT_TIMER
        sta WSYNC
        lda clearing            ; picture on, unless a room is starting
        beq .on
        lda #2
.on     sta VBLANK

; The kernel: B3/S23's 96 by 80 grid (games/04-b3s23-hires/src/main.asm,
; HLINE and FarGrid), less the cursor and walls, reading 3E's read port.
        ldy #79
        lda frame
        lsr
        bcs .odd
HiA     sta WSYNC
        HLINE COL0,COL2,COL4,COL6,COL8,COL10,0
        sta WSYNC
        HLINE COL0,COL2,COL4,COL6,COL8,COL10,0
        dey
        bpl HiA
        bmi HiEnd
.odd
HiB     sta WSYNC
        HLINE COL1,COL3,COL5,COL7,COL9,COL11,1
        sta WSYNC
        HLINE COL1,COL3,COL5,COL7,COL9,COL11,1
        dey
        bpl HiB
HiEnd   sta WSYNC
        lda #0
        sta GRP0
        sta GRP1
Overscan
        lda #2
        sta VBLANK
        lda #OS_TIM
        sta TIM64T
        lda #1                  ; the room's work, part 2
        jsr Work
        WAIT_TIMER
        jmp Frame

; Work: A = 0 for the first picture-off part (input is new), 1 for the second.
; While a room is starting, its pieces of clearing; otherwise the room's work.
        SUBROUTINE
Work    ldx clearing
        beq RoomWork
        dex
        stx clearing
        beq .init
        dex                     ; piece 0-7: 128 bytes of the write half
        txa
        lsr                     ; page 0-3
        ora #>$F400
        sta wp+1
        txa
        lsr                     ; the piece's low bit into carry
        lda #0
        ror                     ; 0, or $80 for the second half of the page
        sta wp
        lda #RAM_PIC
        sta $3E
        lda #0
        ldy #127
.c      sta (wp),y              ; never crosses a page: wp is $xx00 or $xx80
        dey
        bpl .c
        lda curslice
        sta $3F
        rts
.init   ldx room                ; the room's start routine
        lda RoomSlice,x
        sta curslice
        sta $3F
        lda RoomInitHi,x
        pha
        lda RoomInitLo,x
        pha
        rts

        SUBROUTINE
; RoomWork: A = 0 for the first picture-off part (input is new), 1 for the second.
RoomWork
        ldx room
        ldy RoomSlice,x
        sty curslice
        sty $3F
        tay
        lda RoomWorkHi,x
        pha
        lda RoomWorkLo,x
        pha
        tya
        rts                     ; to the room's work routine, which returns to our caller

Return  rts                     ; jsr Return: 12 cycles of nothing

; ---------------------------------------------------------------- input
ReadInput
        lda SWCHA
        eor #$FF
        and #$F0
        tay
        lda joy
        eor #$FF
        sty joy
        and joy
        sta joyNew
        lda SWCHB
        and #$03                ; reset, select: 0 = pressed
        eor #$03
        bit INPT4               ; fire: bit 7 0 = pressed
        bmi .nf
        ora #$80
.nf     tay
        lda btn
        eor #$FF
        sty btn
        and btn
        sta btnNew
        and #$02                ; SELECT from any room goes back to the menu
        beq .done
        lda room
        beq .done
        lda #ROOM_MENU
        sta nextroom
.done   rts

; ---------------------------------------------------------------- the picture
; Twelve column arrays of 80 bytes, three to a page, so an index never
; crosses a page. Index y is picture row 79 - y: the kernel counts down.
COL0    = $F000
COL1    = $F000+81
COL2    = $F000+162
COL3    = $F100
COL4    = $F100+81
COL5    = $F100+162
COL6    = $F200
COL7    = $F200+81
COL8    = $F200+162
COL9    = $F300
COL10   = $F300+81
COL11   = $F300+162
WOFF    = $400                  ; add to write

ColWLo  .byte <(COL0+WOFF),<(COL1+WOFF),<(COL2+WOFF),<(COL3+WOFF),<(COL4+WOFF),<(COL5+WOFF)
        .byte <(COL6+WOFF),<(COL7+WOFF),<(COL8+WOFF),<(COL9+WOFF),<(COL10+WOFF),<(COL11+WOFF)
ColWHi  .byte >(COL0+WOFF),>(COL1+WOFF),>(COL2+WOFF),>(COL3+WOFF),>(COL4+WOFF),>(COL5+WOFF)
        .byte >(COL6+WOFF),>(COL7+WOFF),>(COL8+WOFF),>(COL9+WOFF),>(COL10+WOFF),>(COL11+WOFF)

; DrawStr: tlen characters (even) from tptr, at column tcol (even) and
; picture row trow. Each line of characters is 5 rows and a blank row under
; them. tptr may point into the room's slice or into zero page.
        SUBROUTINE
DrawStr ldy #0
.p      lda (tptr),y
        sec
        sbc #32
        sta g1
        iny
        lda (tptr),y
        sec
        sbc #32
        sta g2
        iny
        sty gy
        jsr PutPair
        ldy gy
        cpy tlen
        bne .p
        rts

; PutPair: the characters g1 and g2 (codes less 32) at tcol, trow; tcol += 2.
        SUBROUTINE
PutPair lda tcol
        lsr
        tax
        lda ColWLo,x
        sta wp
        lda ColWHi,x
        sta wp+1
        lda #79
        sec
        sbc trow
        tay
        lda #RAM_PIC
        sta $3E
        PAIRROW FontR0
        PAIRROW FontR1
        PAIRROW FontR2
        PAIRROW FontR3
        PAIRROW FontR4
        lda #0                  ; the blank row under the characters
        sta (wp),y
        lda curslice
        sta $3F
        inc tcol
        inc tcol
        rts

; DrawCell: A = shade 0-16, X = column 0-11, Y = row 0-7 of the 12 by 8
; map of 8 by 8 squares in picture rows 0-63.
        SUBROUTINE
DrawCell
        asl
        asl
        sta g1                  ; shade x 4: its four rows of dither
        lda ColWLo,x
        sta wp
        lda ColWHi,x
        sta wp+1
        tya
        asl
        asl
        asl
        eor #$FF
        sec
        adc #79                 ; 79 - row x 8
        tay
        lda #RAM_PIC
        sta $3E
        ldx g1
        CELLROW 0
        CELLROW 1
        CELLROW 2
        CELLROW 3
        CELLROW 0
        CELLROW 1
        CELLROW 2
        CELLROW 3
        lda curslice
        sta $3F
        rts

        include "maths/mul.inc"
        include "font.inc"
        include "dither.inc"
        include "nn_tables.inc"

PlaceP0 .byte $40,$C0           ; the fine shift for each frame: even, odd
PlaceP1 .byte $30,$B0

; The rooms. A room's work routine takes A = 0 or 1 (see RoomWork) and must
; not start anything it cannot finish before the timer runs out.
RoomSlice  .byte SL_MENU, SL_ICED
RoomInitLo .byte <(MenuInit-1), <(IcedInit-1)
RoomInitHi .byte >(MenuInit-1), >(IcedInit-1)
RoomWorkLo .byte <(MenuWork-1), <(IcedWork-1)
RoomWorkHi .byte >(MenuWork-1), >(IcedWork-1)

        ECHO "fixed slice:", [$FFFC - *]d, "bytes free"
        org (SLICES - 1) * $800 + $7FC
        rorg $FFFC
        .word Reset
        .word Reset
