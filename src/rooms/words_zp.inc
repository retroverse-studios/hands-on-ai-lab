; Good or bad's variables.
GBROOM  ds 1                    ; 0 the help page, 1 the room
GBDIRTY ds 2                    ; help: half lines drawn. Room: a bit for each text line still to draw: 0-5 the words, 6 the meter's, 7 the phrase, 8 the verdict
GBBUILT ds 1                    ; the line in hand: 0 to build, 1 its left half next, 2 its right
GBLN    ds 1                    ; which line that is
GBJOB   ds 1                    ; what the work is doing: GJ_
GBK     ds 1                    ; a counter within it
GBW     ds 12                   ; each word's weight, -9 to 9
GBPH    ds 4                    ; the phrase: 0 empty, else a word's index + 1
GBSLOT  ds 1                    ; the place being changed, 0-3
GBASK   ds 1                    ; 1 while asking for your verdict
GBTAUGHT ds 1                   ; verdicts given
GBNX    ds 1                    ; where the needle is drawn, $FF nowhere
GBTMP   ds 3
GBLINE  ds 24                   ; a line of text
