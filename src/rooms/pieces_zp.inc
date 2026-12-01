; Word pieces' variables.
WPROW   ds 12                   ; PutRow's rowbuf: an underline row
WPCNT   ds 32                   ; counting: pairs (a, b) for each b. Between counts, a line of text:
WPLINE  = WPCNT
WPROOM  ds 1                    ; 0 the help page, 1 the room
WPDIRTY ds 2                    ; help: half lines drawn. Room: a bit for each text line still to draw
WPBUILT ds 1                    ; the line in hand: 0 to build, 1 its left half next, 2 its right
WPLN    ds 1                    ; which line that is
WPJOB   ds 1                    ; what the work is doing: PJ_
WPK     ds 1                    ; a counter within it
WPI     ds 1                    ; the stream: where the job is reading,
WPW     ds 1                    ; and writing, gluing
WPN     ds 1                    ; its length
WPP     ds 1                    ; the text's place, 24 a line, of the piece at WPI
WPPREV  ds 1                    ; the piece before, counting
WPA     ds 1                    ; the first piece of the pairs being counted
WPV     ds 1                    ; the next piece's number
WPBA    ds 1                    ; the commonest pair so far, and its count
WPBB    ds 1
WPBC    ds 1
WPLA    ds 1                    ; the last pair glued, and its count
WPLB    ds 1
WPLC    ds 1
WPFIRST ds 1                    ; gluing: the first place found, $FF none yet
WPSTEP  ds 1
WPDONE  ds 1                    ; 1 once no pair is found twice
WPHOLD  ds 1                    ; frames fire has been held
WPCOL   ds 1                    ; underlining: the column
WPPIECES ds 1
WPSEEN  ds 4                    ; which pieces are in the text: a bit each
WPTMP   ds 3
