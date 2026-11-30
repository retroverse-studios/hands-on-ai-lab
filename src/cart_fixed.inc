; Hands-on AI Lab's own routines in the fixed slice.

; GetSig, GetDer: A = Sig[X], A = Der[X]: the network's two tables, in
; slice SL_NN.
        SUBROUTINE
GetSig  lda #SL_NN
        sta $3F
        lda Sig,x
        jmp .back
GetDer  lda #SL_NN
        sta $3F
        lda Der,x
.back   pha
        lda curslice
        sta $3F
        pla
        rts

; DataStr: draw string number X of strings.inc, which is in a slice of its own,
; at tcol, trow. PutPair puts curslice back after each pair of characters,
; so curslice is that slice while the string is drawn.
        SUBROUTINE
DataStr lda curslice
        pha
        lda #SL_STR
        sta curslice
        sta $3F
        lda StrLo,x
        sta tptr
        lda StrHi,x
        sta tptr+1
        lda StrLen,x
        sta tlen
        jsr DrawStr
        pla
        sta curslice
        sta $3F
        rts


; GetRow: a row of the picture, its twelve bytes left to right, to zero page
; at rowbuf+X. Y = 79 - the row. A room that uses it lays twelve bytes first
; in its variables, where rowbuf is. Leaves X and Y alone.
        SUBROUTINE
GetRow  lda #RAM_PIC
        sta $3E
        lda COL0,y
        sta rowbuf+0,x
        lda COL1,y
        sta rowbuf+1,x
        lda COL2,y
        sta rowbuf+2,x
        lda COL3,y
        sta rowbuf+3,x
        lda COL4,y
        sta rowbuf+4,x
        lda COL5,y
        sta rowbuf+5,x
        lda COL6,y
        sta rowbuf+6,x
        lda COL7,y
        sta rowbuf+7,x
        lda COL8,y
        sta rowbuf+8,x
        lda COL9,y
        sta rowbuf+9,x
        lda COL10,y
        sta rowbuf+10,x
        lda COL11,y
        sta rowbuf+11,x
        lda curslice
        sta $3F
        rts

; PutRow: the twelve bytes at rowbuf to a row of the picture. Y = 79 - the
; row. Leaves X and Y alone. (No array crosses a page, so the indexed writes are safe.)
        SUBROUTINE
PutRow  lda #RAM_PIC
        sta $3E
        lda rowbuf+0
        sta COL0+WOFF,y
        lda rowbuf+1
        sta COL1+WOFF,y
        lda rowbuf+2
        sta COL2+WOFF,y
        lda rowbuf+3
        sta COL3+WOFF,y
        lda rowbuf+4
        sta COL4+WOFF,y
        lda rowbuf+5
        sta COL5+WOFF,y
        lda rowbuf+6
        sta COL6+WOFF,y
        lda rowbuf+7
        sta COL7+WOFF,y
        lda rowbuf+8
        sta COL8+WOFF,y
        lda rowbuf+9
        sta COL9+WOFF,y
        lda rowbuf+10
        sta COL10+WOFF,y
        lda rowbuf+11
        sta COL11+WOFF,y
        lda curslice
        sta $3F
        rts

; The rooms' own RAM: bank 1 of the cartridge's, 1K in four pages. Only one
; room runs at a time, so they share it.
RAM_ROOM = 1

; RamRd: A = byte Y of page X (0-3). Changes X and mw; the flags are not A's.
        SUBROUTINE
RamRd   txa
        ora #$F0
        sta mw+1
        lda #0
        sta mw
        lda #RAM_ROOM
        sta $3E
        lda (mw),y
        ldx curslice
        stx $3F
        rts

; RamWr: byte Y of page X (0-3) = A. Changes X and mw. (A page starts at
; $xx00, so the indexed write never crosses one.)
        SUBROUTINE
RamWr   pha
        txa
        ora #$F4
        sta mw+1
        lda #0
        sta mw
        lda #RAM_ROOM
        sta $3E
        pla
        sta (mw),y
        ldx curslice
        stx $3F
        rts

; FarRd: A = the byte at (mw),Y in slice X: a room's data that will not fit
; in its own slice. Changes X.
        SUBROUTINE
FarRd   stx $3F
        lda (mw),y
        ldx curslice
        stx $3F
        rts

; GpFar: call Tiny GPT's slice A at GP_GO, and come back to its room's
; slice. The carry comes back as that slice left it.
        SUBROUTINE
GpFar   sta curslice
        sta $3F
        jsr GP_GO
        lda #SL_GPT
        sta curslice
        sta $3F
        rts

; Far: call slice A at its start (FAR_GO) with X as it is, and come back
; to the slice of the room that is running. The carry comes back as the
; slice left it; A and X do not. K-means' second slice, Every town's
; search and Matchboxes' rules are called this way. It keeps nothing on the stack but its own return,
; so the stack stays inside its 12 bytes.
        SUBROUTINE
Far     sta curslice
        sta $3F
        jsr FAR_GO
        lda #ROOMTAB_SLICE      ; the room's slice, from the table of rooms
        sta $3F
        ldx room
        lda RoomSlice,x
        sta curslice
        sta $3F
        rts

; FlipDot: the dot at column X, row Y of the picture turned over. A = what
; it was: 0 off, not 0 on. Uses g1 and wp, as Plot does. Langton's ant.
        SUBROUTINE
FlipDot txa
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
        adc #79                 ; 79 - row
        tay
        lda #RAM_PIC
        sta $3E
        ldx g1
        lda (wp),y
        pha
        eor BitMask,x
        tax
        lda wp+1
        ora #$04                ; the write port
        sta wp+1
        txa
        sta (wp),y
        lda curslice
        sta $3F
        ldx g1
        pla
        and BitMask,x
        rts
