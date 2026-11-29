; A 4K ROM holding the maths routines and the network, for tests/maths/test_mul.py to call
; one at a time in B3/S23's cycle-exact 6507 (shared/tools/vcs.py).
        processor 6502
        include "vcs.h"

        seg.u vars
        org $80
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
        ECHO "zero page used:", [* - $80]d, "of 128, before the stack"

        seg code
        org $F000
        include "squares.inc"   ; 2K, page-aligned, from src/maths/squares.py

; The pointers' high bytes never change: set them once.
Init    lda #>SqLo
        sta pSL+1
        lda #>SqHi
        sta pSH+1
        lda #>NgLo
        sta pDL+1
        lda #>NgHi
        sta pDH+1
        rts

        include "nn_tables.inc" ; Sig, Der: 512 bytes, from sims/nn_model.py tables
        include "mul.inc"
        include "net.inc"

GetSig  lda Sig,x               ; on the cartridge these switch to the data slice
        rts
GetDer  lda Der,x
        rts

Halt    jmp Halt                ; the test returns here

Reset   sei
        cld
        ldx #$FF
        txs
        jsr Init
.frame  lda #2                  ; a frame that does nothing, so the machine has a VSYNC
        sta VSYNC
        sta WSYNC
        sta WSYNC
        sta WSYNC
        lda #0
        sta VSYNC
        ldx #2                  ; 259 more lines: 2 x 128 + 3
.l      ldy #128
.l2     sta WSYNC
        dey
        bne .l2
        dex
        bne .l
        sta WSYNC
        sta WSYNC
        sta WSYNC
        jmp .frame

        org $FFFC
        .word Reset
        .word Reset
