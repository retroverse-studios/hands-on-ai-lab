; Best fit's variables. Every number is whole, low byte first.
BFL     ds 1                    ; the player's line: its height at the left end, in score, 30-90,
BFR     ds 1                    ; and at the right
BFDL    ds 1                    ; the line as it was last drawn, for rubbing out
BFDR    ds 1
BFMA    ds 1                    ; the machine's line, worked out when the room opens
BFMB    ds 1
BFSHOW  ds 1                    ; 1: the machine's line is shown
BFSQ    ds 1                    ; 1: squares are, or may be, on the screen
BFBEST  ds 2                    ; the machine's squares' total area ($FFxx: not worked out yet)
BFYOURS ds 2                    ; and the player's
BFT     ds 4                    ; a running total: the squares' areas in 400ths
BFA     ds 4                    ; the number being worked on,
BFB     ds 3                    ; a number to multiply by,
BFC     ds 3                    ; another, used up,
BFD     ds 3                    ; and a number to divide by
BFSH    ds 1                    ; the sums over the points: of the half hours,
BFSY    ds 2                    ; the scores,
BFSHH   ds 2                    ; half hours squared,
BFSHY   ds 2                    ; and half hours by scores
BFXX    ds 3                    ; and from them, n times the sum of squares about the mean: across,
BFXY    ds 3                    ; and across by up
BFNS    ds 3                    ; n times the first of those
BFX     ds 1                    ; a line being drawn: where it is,
BFY     ds 1
BFX1    ds 1                    ; where it ends,
BFY1    ds 1
BFDX    ds 1                    ; how far across and down,
BFDY    ds 1
BFERR   ds 1                    ; Bresenham's error,
BFDIR   ds 1                    ; and bit 0: leftwards, 1: upwards, 7: taller than wide, 6: dotted, 2: this dot is left out, 3: rub out
BFE     ds 2                    ; how far a point is from the line, in twentieths, as a size,
BFUP    ds 1                    ; and 1 if the point is above it
BFS     ds 1                    ; the side of its square
BFI     ds 1                    ; the point a job has got to
BFJOB   ds 1                    ; the job under way, 0 none
BFSTEP  ds 1                    ; how far a job has got
BFKNOB  ds 1                    ; 0: the stick moves the left end. 1: the right
BFROOM  ds 1                    ; 0 the help page, 1 the room
BFDIRTY ds 1                    ; help: half lines drawn. Room: bit n is half line n of the two text lines
BFIDLE  ds 1                    ; frames since the line was moved
BFK     ds 1                    ; a counter
BFQX    ds 2                    ; a square being drawn: its left and right,
BFQY    ds 2                    ; its top and bottom,
BFQE    ds 1                    ; the edge, 0-3,
BFQP    ds 1                    ; and where along it
BFNUM   ds 6                    ; a number as characters
