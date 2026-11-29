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

; DataStr: draw string number X of strings.inc, which is in the data slice,
; at tcol, trow. PutPair puts curslice back after each pair of characters,
; so curslice is the data slice while the string is drawn.
        SUBROUTINE
DataStr lda curslice
        pha
        lda #SL_DATA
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

