; Real or fake's variables.
        include "fake_zp0.inc"
RFI     ds 1                    ; the title shown, 0-47
RFST    ds 1                    ; 0 waiting for your answer, 1 the answers shown
RFYOU   ds 1                    ; your score,
RFMACH  ds 1                    ; the judge's,
RFN     ds 1                    ; and out of how many
RFSAID  ds 1                    ; your answer: 1 made up
RFMSAID ds 1                    ; the judge's
RFS     ds 2                    ; the judge's sum
RFA     ds 1                    ; the class of the character before
RFC     ds 1                    ; the character in hand
RFLEN   ds 1                    ; the title's length
