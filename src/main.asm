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
SL_CHAOS        = 3             ; the Chaos game
SL_KMEANS       = 4             ; the K-Means Stepper
SL_DATA         = 5             ; shared data: the network's two tables, every room's help page
SL_FLOCK        = 6             ; the Flock
SQ_SLICE        = SL_SQUARES    ; tells mul.inc to switch the tables in
RAM_PIC         = 0             ; the RAM bank that holds the picture

VB_TIM          = 62            ; picture off from line 3 to line 55
OS_TIM          = 52            ; and from line 217 to line 261
CLEAR_UNITS     = 8             ; clearing the picture: 8 units of 128 bytes
CELL_COL        = $CA           ; the picture's colour, B3/S23's green
CURSOR_COL      = $0E           ; the cursor's: white
X0              = 32            ; the picture's left edge on the screen, in colour clocks
TEXT_TICKS      = 32            ; timer ticks a half line of text needs: 2,048 cycles
ST_ROW          = 64            ; every room's status line
KN_ROW          = 72            ; and its knob line

NROOMS          = 5
ROOM_MENU       = 0
ROOM_ICED       = 1
ROOM_CHAOS      = 2
ROOM_KMEANS     = 3
ROOM_FLOCK      = 4
HELP_ICED       = 0             ; the help pages, in rooms/help.inc
HELP_CHAOS      = 1
HELP_KMEANS     = 2
HELP_FLOCK      = 3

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
cur     ds 1                    ; the cursor's row, as the kernel counts: 79 - row. $FF: none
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
; Text and drawing use the multiply's result bytes as scratch: no room
; draws in the middle of a multiply.
g1      = r0
g2      = r1
gy      = r2
wp      = mw                    ; and mw+1

; Each room's own variables start here, laid over one another: only one
; room runs at a time, and starting a room starts its variables afresh.
; Every block must end by $F4, which leaves 12 bytes for the stack
; (tests/test_lab.py measures how deep it goes).
ROOMZP
        org ROOMZP
        include "rooms/menu_zp.inc"
MENUZP_END
        org ROOMZP
        include "rooms/iced_zp.inc"
ICEDZP_END
        org ROOMZP
        include "rooms/chaos_zp.inc"
CHAOSZP_END
        org ROOMZP
        include "rooms/kmeans_zp.inc"
KMEANSZP_END
        org ROOMZP
        include "rooms/flock_zp.inc"
FLOCKZP_END
        ECHO "zero page: shared $80 to", ROOMZP-1, "- menu to", MENUZP_END-1, "- Iced or hot to", ICEDZP_END-1, "- Chaos game to", CHAOSZP_END-1, "- K-means to", KMEANSZP_END-1, "- Flock to", FLOCKZP_END-1
        IF MENUZP_END > $F4 || ICEDZP_END > $F4 || CHAOSZP_END > $F4 || KMEANSZP_END > $F4 || FLOCKZP_END > $F4
            ECHO "a room's variables leave under 12 bytes for the stack"
            ERR
        ENDIF
ZPEND   = ICEDZP_END            ; the deepest, for the tests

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

; Slice 3: the Chaos game.
        org SL_CHAOS * $800
        rorg $F000
        include "rooms/chaos.inc"
        ECHO "slice 3, Chaos game:", [$F800 - *]d, "bytes free"

; Slice 4: the K-Means Stepper.
        org SL_KMEANS * $800
        rorg $F000
        include "rooms/kmeans.inc"
        ECHO "slice 4, K-Means Stepper:", [$F800 - *]d, "bytes free"

; Slice 5: shared data, read through the fixed slice.
        org SL_DATA * $800
        rorg $F000
        include "nn_tables.inc"
        include "rooms/help.inc"
        ECHO "slice 5, data:", [$F800 - *]d, "bytes free"

; Slice 6: the Flock.
        org SL_FLOCK * $800
        rorg $F000
        include "rooms/flock.inc"
        ECHO "slice 6, Flock:", [$F800 - *]d, "bytes free"

; Slices 7 to 62: empty, for the rooms to come.
        org 7 * $800
        rorg $F000
        ds (SLICES - 8) * $800, $FF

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
        lda #CURSOR_COL         ; the cursor is the ball, 2 colour clocks wide
        sta COLUPF
        lda #$10
        sta CTRLPF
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
; HLINE and FarGrid), less the walls, reading 3E's read port. Through it
; the stack pointer sits on ENABL, so each line's php writes "is this the
; cursor's row?" into the ball's enable bit. Nothing is called from here,
; and the stack is empty at this point of the frame, so $FF puts it back.
        ldx #ENABL
        txs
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
        sta ENABL
        ldx #$FF
        txs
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
.init   lda #$FF                ; no cursor until the room asks for one
        sta cur
        ldx room                ; the room's start routine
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

; Plot: light the dot at column X (0-95), row Y (0-79).
        SUBROUTINE
Plot    txa
        and #7
        sta g1                  ; the bit, 0 leftmost
        txa
        lsr
        lsr
        lsr
        tax
        lda ColWLo,x
        sta wp
        lda ColWHi,x
        and #$FB                ; the read port: $F0-$F3
        sta wp+1
        tya
        eor #$FF
        sec
        adc #79                 ; 79 - row
        tay
        lda #RAM_PIC
        sta $3E
        ldx g1
        lda (wp),y
        ora BitMask,x
        tax
        lda wp+1
        ora #$04                ; the write port: $F4-$F7
        sta wp+1
        txa
        sta (wp),y
        lda curslice
        sta $3F
        rts

BitMask .byte $80,$40,$20,$10,$08,$04,$02,$01

; Unplot: put out the dot at column X (0-95), row Y (0-79).
        SUBROUTINE
Unplot  txa
        and #7
        sta g1
        txa
        lsr
        lsr
        lsr
        tax
        lda ColWLo,x
        sta wp
        lda ColWHi,x
        and #$FB                ; the read port
        sta wp+1
        tya
        eor #$FF
        sec
        adc #79
        tay
        lda #RAM_PIC
        sta $3E
        ldx g1
        lda BitMask,x
        eor #$FF
        and (wp),y
        tax
        lda wp+1
        ora #$04                ; the write port
        sta wp+1
        txa
        sta (wp),y
        lda curslice
        sta $3F
        rts

; ClearCol: clear picture rows 0-63 of column X (0-11), 8 dots wide.
; The two lines of text under them are left alone.
        SUBROUTINE
ClearCol
        lda ColWLo,x
        sta wp
        lda ColWHi,x
        sta wp+1
        lda #RAM_PIC
        sta $3E
        lda #0
        ldy #79
.c      sta (wp),y
        dey
        cpy #15
        bne .c
        lda curslice
        sta $3F
        rts

; SetCursor: the cursor to column A (0-94), row Y (0-79). Takes three
; scanlines, and must be called with the picture off: any room's work is.
; To hide it, or blink it, a room stores $FF in cur, or 79 - row to show it.
        SUBROUTINE
SetCursor
        pha
        tya
        eor #$FF
        sec
        adc #79
        sta cur
        pla
        clc
        adc #X0+1               ; the ball is drawn a clock left of where a player would be
        ldx #4
        jsr PosObject
        sta WSYNC
        sta HMOVE
        jsr Return              ; the HM registers are left alone for 24 cycles
        jsr Return
        sta HMCLR
        rts

; PosObject: A = x, 0 to 159. X = object: 4 is the ball. From B3/S23's
; shared/pos.inc. One scanline; the caller strobes HMOVE after the next WSYNC.
; The loop takes 5 cycles a turn, the time the beam takes over 15 clocks,
; so it must not cross a page.
        SUBROUTINE
PosObject
        sec
        sta WSYNC
.div    sbc #15
        bcs .div
        IF ((.div) / 256) != ((.div+4) / 256)
            ECHO "PosObject's loop crosses a page"
            ERR
        ENDIF
        eor #7
        asl
        asl
        asl
        asl
        sta.wx HMP0,x
        sta RESP0,x
        rts

; GetSig, GetDer: A = Sig[X], A = Der[X]: the network's two tables, in the
; data slice.
        SUBROUTINE
GetSig  lda #SL_DATA
        sta $3F
        lda Sig,x
        jmp .back
GetDer  lda #SL_DATA
        sta $3F
        lda Der,x
.back   pha
        lda curslice
        sta $3F
        pla
        rts

; HelpStep: draw half line A (0-13) of help page X: line A / 2, its left
; half first. A page is seven rows, then seven lines of 24 characters, in
; the data slice. The room counts the half lines and stops at 14.
        SUBROUTINE
HelpStep
        lsr                     ; the line. Carry: the right half
        tay
        lda curslice
        pha
        lda #SL_DATA            ; the text is read from the data slice, and PutPair
        sta curslice            ; puts the slice back after each pair of characters
        sta $3F
        lda HelpLo,x
        sta tptr
        lda HelpHi,x
        sta tptr+1
        lda #0
        bcc .l
        lda #12
.l      sta tcol
        lda (tptr),y            ; the line's row
        sta trow
        lda tcol
        clc
        adc HelpOff,y           ; where the line's characters are in the page
        adc tptr
        sta tptr
        bcc .n
        inc tptr+1
.n      lda #12
        sta tlen
        jsr DrawStr
        pla
        sta curslice
        sta $3F
        rts

HelpOff .byte 7, 31, 55, 79, 103, 127, 151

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

PlaceP0 .byte $40,$C0           ; the fine shift for each frame: even, odd
PlaceP1 .byte $30,$B0

; The rooms. A room's work routine takes A = 0 or 1 (see RoomWork) and must
; not start anything it cannot finish before the timer runs out.
RoomSlice  .byte SL_MENU, SL_ICED, SL_CHAOS, SL_KMEANS, SL_FLOCK
RoomInitLo .byte <(MenuInit-1), <(IcedInit-1), <(ChaosInit-1), <(KmInit-1), <(FlockInit-1)
RoomInitHi .byte >(MenuInit-1), >(IcedInit-1), >(ChaosInit-1), >(KmInit-1), >(FlockInit-1)
RoomWorkLo .byte <(MenuWork-1), <(IcedWork-1), <(ChaosWork-1), <(KmWork-1), <(FlockWork-1)
RoomWorkHi .byte >(MenuWork-1), >(IcedWork-1), >(ChaosWork-1), >(KmWork-1), >(FlockWork-1)

        ECHO "fixed slice:", [$FFFC - *]d, "bytes free"
        org (SLICES - 1) * $800 + $7FC
        rorg $FFFC
        .word Reset
        .word Reset
