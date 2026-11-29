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

