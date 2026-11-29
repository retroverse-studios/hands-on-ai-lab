; Datasaurus's variables. Every number is whole, low byte first.
DSX     ds 3                    ; the sums over the set's 142 points: of x, in hundredths,
DSY     ds 3                    ; of y,
DSXX    ds 5                    ; of x times x,
DSYY    ds 5                    ; of y times y,
DSXY    ds 5                    ; and of x times y. (These three, then the next three, are reached by one index.)
DQX     ds 5                    ; the sum of squares about the mean, for x
DQY     ds 5                    ; and for y
DCV     ds 5                    ; and the same for x with y, which may be below nought
DCS     ds 1                    ; 1: it was, and DCV holds its size
DPX     ds 2                    ; the point being added, in hundredths
DPY     ds 2
DM      ds 6                    ; the number being worked on, 48 bits
DN      ds 3                    ; a number to multiply by; and the first root
DT      ds 3                    ; another; and the second root
DRT     ds 2                    ; a square root,
DRM     ds 3                    ; and what is left over as it is worked out
DMX     ds 2                    ; what is shown, in tenths: the mean of x,
DMY     ds 2                    ; of y,
DDX     ds 2                    ; the spread of x,
DDY     ds 2                    ; of y,
DR      ds 1                    ; and the correlation's size
DI      ds 1                    ; the point being added
DSET    ds 1                    ; the set, 0-12
DJOB    ds 1                    ; the job under way, 0 none
DSTEP   ds 1                    ; which step of the working out
DROOM   ds 1                    ; 0 the help page, 1 the room
DLAB    ds 1                    ; help: half lines drawn. Room: a bit for each of the six labels to draw
DNUMD   ds 1                    ; and for each of the five numbers
DREADY  ds 1                    ; 1: the numbers are worked out
DBASE   ds 2                    ; where the set's figures are,
DSL     ds 1                    ; and in which slice
DK      ds 1                    ; a counter
DCH     ds 6                    ; a number as characters
