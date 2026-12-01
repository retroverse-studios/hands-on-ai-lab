; Darts for pi's variables.
        include "darts_zp0.inc"
DTRUN   ds 1                    ; 1 while darts are thrown
DTSTOP  ds 1                    ; the next stop: 0-3 for 10, 100, 1000, 10000; 4 done
DTN     ds 2                    ; darts thrown,
DTIN    ds 2                    ; and inside, in binary for the sum,
DTNB    ds 3                    ; and in decimal for the screen, two digits a byte, low byte first
DTINB   ds 3
DTU     ds 1                    ; the dart in hand
DTV     ds 1
DTR     ds 3                    ; the sum: the remainder, 24 bits
DTE     ds 3                    ; the estimate in decimal: 5 digits, low byte first
DTD     ds 1                    ; a digit of it
