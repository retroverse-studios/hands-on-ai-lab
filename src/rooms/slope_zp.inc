; Ball on a slope's variables.
BSROW   ds 12                   ; PutRow's rowbuf
BSROOM  ds 1                    ; 0 the help page, 1 the room
BSDIRTY ds 1                    ; help: half lines drawn. Room: a bit for each half line still to draw
BSJOB   ds 1                    ; what the work is doing: BJ_
BSK     ds 1                    ; a counter within it
BSDROP  ds 1                    ; where the ball is dropped, in tenths: 0-100
BSRATE  ds 1                    ; the step size, 0-7
BSW     ds 2                    ; where the ball is: w x 2560, signed
BSSTEPS ds 1                    ; steps since it was dropped
BSVERD  ds 1                    ; 0 none, 1 deep valley, 2 shallow, 3 off the edge, 4 200 steps
BSERR   ds 2                    ; the error there, x 1024
BSG     ds 2                    ; and the slope, x 1024
BSBX    ds 1                    ; the ball as drawn: its column,
BSBY    ds 1                    ; the row under it,
BSMASK  ds 2                    ; which of its nine dots it lit
BSDRAWN ds 1                    ; 1 while it is on the picture
BSC     ds 1                    ; the curve: the column being drawn,
BSCW    ds 2                    ; its W,
BSPREV  ds 1                    ; and the row of the one before, $FF none
BSHOLD  ds 1                    ; frames fire has been held, to 8
BSREP   ds 1                    ; frames left or right has been held, to 20
BSE     ds 2                    ; the W the sums are at
BSI     ds 1                    ; its piece of the curve
BST     ds 2                    ; and T in it
BSH     ds 2                    ; a sum
BSMA    ds 2                    ; BsMul: signed,
BSMB    ds 2                    ; times unsigned,
BSP     ds 4                    ; is this
BSTMP   ds 3
BSLINE  ds 24                   ; a line of text
BSBUILT ds 1                    ; the text line built in it, $FF none
