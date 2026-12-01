; Biased coin's variables.
BCROOM  ds 1                    ; 0 the help page, 1 the room
BCDIRTY ds 1                    ; help: half lines drawn. Room: bit 0 the guesses, 1 the counts, 2 the knob line
BCBUILT ds 1                    ; the line in hand: 0 to build, 1 its left half next, 2 its right
BCLN    ds 1                    ; which line that is
BCJOB   ds 1                    ; what the work is doing: BJ_
BCK     ds 1                    ; the column, 0-95
BCN     ds 1                    ; tosses, 0-200
BCH     ds 1                    ; heads
BCCOIN  ds 1                    ; the coin's bias in twentieths, 1-19
BCSURE  ds 1                    ; how sure SURE is: 0-5, as 2, 4, 10, 20, 50, 100 tosses
BCLF    ds 2                    ; the toss's shift register
BCHOLD  ds 1                    ; frames fire has been held, to 8
BCMIN   ds 6                    ; each curve's lowest E: OPEN, then SURE, 24 bits each
BCROW   ds 2                    ; each curve's row at this column
BCPREV  ds 2                    ; and at the one before
BCSPAN  ds 2                    ; the span being drawn: its next row, and its last
BCHH    ds 1                    ; the curve in hand: heads plus its prior's,
BCTT    ds 1                    ; and tails plus its prior's
BCE     ds 3                    ; E at a column
BCDN    ds 2                    ; a division: the number, then the quotient,
BCDD    ds 2                    ; the divisor,
BCRM    ds 2                    ; and the remainder
BCX     ds 1                    ; a column, kept through a multiply
BCC     ds 1                    ; which curve: 0 OPEN, 1 SURE
BCTMP   ds 3
BCLINE  ds 24                   ; a line of text
