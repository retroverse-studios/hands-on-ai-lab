; EZIZA's variables.
        include "eliza_zp0.inc"
EZBUF   ds 24                   ; a line being put together
EZN     ds 1                    ; how much of it so far
EZSLOT  ds 1                    ; which word the stick changes: 0 the start, 1 the ending
EZPICK  ds 2                    ; the start and ending chosen
EZTURN  ds 6                    ; each start's next answer
EZTOP   ds 1                    ; the log's top line: the RAM slot it is in, 0-7
EZQ     ds 1                    ; the line of the exchange being written, 0-2
EZS     ds 1                    ; the exchange: its start,
EZE     ds 1                    ; its ending,
EZA     ds 1                    ; and its answer, of all twelve
