; Wires and brains' variables. 83 bytes.
WBROW   ds 12                   ; rowbuf: a row of the picture for PutRow, so first
        include "wires_zp0.inc"
; A cell's state is three planes of 24 bits, 3 bytes, cell 0 the top bit:
; heads (on), tails (dying), and wire. Rows in the rooms' RAM, page 0, at
; 9 y: heads, tails, wire.
WBHA    ds 3                    ; heads of the row above, as they were
WBHB    ds 3                    ; of this row,
WBHC    ds 3                    ; and of the row below
WBH0    ds 3                    ; row 0's, as they were: below the last row when it wraps
WBTT    ds 3                    ; this row's tails, as they were
WBWW    ds 3                    ; and its wire
WBNH    ds 3                    ; to draw: heads,
WBRT    ds 3                    ; and tails (and WBWW the wire)
WBY     ds 1                    ; the row in hand
WBMODE  ds 1                    ; 0 drawing every row from RAM, 1 a generation, 2 one row after a change
WBBRAIN ds 1                    ; 1 Brian's Brain: it wraps round, and has no wire
WBSET   ds 1                    ; which world, 0-2
WBGEN   ds 2                    ; generations so far
WBCX    ds 1                    ; the cursor's cell
WBCY    ds 1
WBPEND  ds 1                    ; 1 a change waiting for the generation's end
WBHOLD  ds 1                    ; frames the stick has been held
