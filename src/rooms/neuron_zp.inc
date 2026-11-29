; Dividing line's variables. The room is one neuron, and its names here say so.
OW1     ds 2                    ; the three weights, 16 bits, signed: the column's,
OW2     ds 2                    ; the row's,
OC      ds 2                    ; and the constant. (These six are copied as a block.)
OD1     ds 2                    ; the line as drawn: the weights, turned so the sum grows down the picture,
OD2     ds 2
ODF     ds 2                    ; and the sum at column 0, row 0
OLX     ds 1                    ; the walk along the line: its column,
OLY     ds 1                    ; its row,
OF      ds 2                    ; and the sum there
OERASE  ds 1                    ; 0: the walk draws the line. 1: it rubs it out
OS      ds 2                    ; a point's sum
OP      ds 2                    ; the set's data, in ROM
OAT     ds 1                    ; the next point it will be shown
OSCAN   ds 1                    ; how many it has been shown since its last mistake
OI      ds 1                    ; the point a job has got to
ONEW    ds 1                    ; the wrong ones so far, while they are counted
OJOB    ds 1                    ; the job under way, 0 none
; The knobs' values, in the knobs' order.
OKV
OSET    ds 1                    ; SET 0-3
OTILT   ds 1                    ; TILT 0-31
OSLIDE  ds 1                    ; SLIDE 0-32: 16 is the middle
OAUTO   ds 1                    ; AUTO 0 no, 1 yes
OKNOB   ds 1                    ; the knob chosen, 0-3
OROOM   ds 1                    ; 0 the help page, 1 the room
ODIRTY  ds 1                    ; help: half lines drawn. Room: bit n is half line n of the three text lines
OLEARN  ds 1                    ; 1: a whole round with no mistake
OWRONG  ds 1                    ; points on the wrong side of the line
OBEST   ds 1                    ; the fewest there have been ($FF: not counted yet)
ONUD    ds 2                    ; nudges, in BCD, to 999
OKIND   ds 1                    ; a counter in the drawing jobs
ONUM    ds 4                    ; a number as characters
