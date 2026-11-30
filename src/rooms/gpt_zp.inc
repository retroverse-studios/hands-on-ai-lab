; Tiny GPT's variables.
GXV     ds 16                   ; a layer's inputs: bit 7 the sign, the rest the size, in 16ths. Also GetRow and PutRow's row
GHL     ds 16                   ; the running total for the place being read (h), in 256ths: low bytes,
GHH     ds 16                   ; and high
GACC    ds 3                    ; a sum
GWP     ds 2                    ; the weights of the row being worked on
GST     ds 1                    ; the stage the working is at: GS_
GJ      ds 1                    ; the row, place, token or part within it
GHD     ds 1                    ; attention: the head, 0-3. Showing a letter: 1 if it was given. A title's end: its part
GI      ds 1                    ; attention: the number within the head, 0-3. Else a counter
GT      ds 1                    ; the place being read: 0 the start, then the letters
GTOK    ds 1                    ; the token there
GTOP    ds 2                    ; the best score or logit; then the dice's two bytes, then their target
GSUM    ds 2                    ; attention's weights, added; the dice's shares, added
GF      ds 1                    ; fc's output j: a size, as ReLU leaves it 0 or more
GRNG    ds 2                    ; the dice
GSTEP   ds 2                    ; letters written, or titles ended, since the dice were set
; The knobs' values, in the knobs' order.
GKV
GTEMP   ds 1                    ; TEMP 0-3: 0.5, 0.7, 1.0, 1.5
GFIRST  ds 1                    ; FIRST 0 any, 1-26 A to Z
GHEAD   ds 1                    ; HEAD 0-3: whose looking the bars show
GKNOB   ds 1                    ; the knob chosen, 0-2
GROOM   ds 1                    ; 0 the help page, 1 the room
GDIRTY  ds 1                    ; help: half lines drawn. Room: a bit for each piece of text to draw
GRUN    ds 1                    ; 0 paused, 1 writing
GTK     ds 1                    ; 16 / temperature, as this letter's dice use it
GFL     ds 1                    ; FIRST, as this title began with it
GLEN    ds 1                    ; letters in the title being written
GLINE   ds 1                    ; finished titles on the page
GX      ds 1                    ; the token chosen
GDIV    ds 4                    ; a division's working; and four characters of text
