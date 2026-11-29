; Mean vs median's variables.
MMO     ds 2                    ; the owner's pay, in thousands: 40 to 2,000
MMSUM   ds 2                    ; all 21 pays added up
MMMEAN  ds 1                    ; the mean, to the nearest thousand
MMMED   ds 1                    ; the median: the eleventh of the 21 in order
MMABOVE ds 1                    ; how many are paid more than the mean
MMAXIS  ds 1                    ; 0: the picture is 0 to 200 across. 1: 0 to 2,000
MMCM    ds 1                    ; the columns of the mean,
MMCD    ds 1                    ; the median,
MMCO    ds 1                    ; and the owner, $FF if off the picture
MMDM    ds 1                    ; and the same as they were last drawn, for rubbing out. $FE: not drawn
MMDD    ds 1
MMDO    ds 1
MMJOB   ds 1                    ; 0 nothing, 1 clearing the picture, 2 working and drawing
MMSEQ   ds 1                    ; which step of that
MMI     ds 1                    ; a job's place: a column, a person
MMK     ds 1                    ; a counter
MMH     ds 1                    ; how high the heap of staff in one column has got, in rows
MMPREV  ds 1                    ; and which column that is
MMLC    ds 1                    ; an upright line being drawn: its column,
MMLR    ds 1                    ; the row it has got to,
MMLE    ds 1                    ; its last row,
MMLS    ds 1                    ; its step, 1 or 2; and bit 7: rub out
MMLON   ds 1                    ; 1: a line is under way
MMROOM  ds 1                    ; 0 the help page, 1 the room
MMDIRTY ds 1                    ; help: half lines drawn. Room: a bit for each of the five numbers to draw
MMLAB   ds 1                    ; and for each of the six labels
MMREP   ds 1                    ; frames the stick has been held
MMT     ds 1                    ; scratch
MMNUM   ds 4                    ; a number as characters
