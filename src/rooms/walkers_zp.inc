; Random walkers' variables.
        include "walkers_zp0.inc"
RWX     ds 16                   ; each walker: across,
RWY     ds 16                   ; and down
RWN     ds 2                    ; steps so far
RWRUN   ds 1                    ; 1 while they walk
RWSTOP  ds 1                    ; the next stop: 0-2 for 16, 64, 256; 3 done
RWW     ds 1                    ; the next walker to move, 0, 4, 8 or 12
RWR     ds 1                    ; the roll in hand: two bits a walker
RWS     ds 2                    ; the sum of squares
RWD     ds 1                    ; a walker's number, or a place in the line
