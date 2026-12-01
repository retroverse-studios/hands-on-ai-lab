; Peg board's variables.
        include "pegs_zp0.inc"
PGRUN   ds 1                    ; 1 while balls fall
PGSTOP  ds 1                    ; the next stop: 0-2 for 10, 100, 500; 3 done
PGN     ds 2                    ; balls so far
PGCOL   ds 9                    ; each bin: where its next ball goes across, 0-6,
PGROW   ds 9                    ; and its row
PGL     ds 1                    ; the lean: right if a roll's low 3 bits are under it
PGB     ds 1                    ; the ball seen falling: bounces made, $FF none yet
PGJ     ds 1                    ; and how many went right
PGFR    ds 1                    ; the frame it last moved
