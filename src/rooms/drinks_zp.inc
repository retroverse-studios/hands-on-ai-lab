; The drink mixer's variables.
        include "drinks_zp0.inc"
DKW     ds 4                    ; the weights: ice, sugar, fizz, lemon, -9 to 9
DKB     ds 1                    ; and the bias
DKOFF   ds 1                    ; the drink offered, 0-15
DKANY   ds 1                    ; 1 if this pass over the glasses changed one
DKSHOWN ds 2                    ; the glasses drawn filled: drink d is bit d & 7 of byte d >> 3, as BitMask has it
DKG     ds 1                    ; the glass in hand,
DKR     ds 1                    ; and the row of its filling
DKX     ds 1                    ; its corner
DKY     ds 1
DKS     ds 1                    ; a sum
