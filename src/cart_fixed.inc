; Hands-on AI Lab's own routines in the fixed slice.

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
