; The rooms' strings that do not fit in their own slices. They sit in the
; data slice, and DataStr, in the fixed slice, draws string number X.
; Lengths are even. A room's strings start at its ST_ number.
ST_TREE = 0
ST_NEURON = 27

StrLo   .byte <SsT0, <SsT1, <SsT2, <SsT3, <SsT4, <SsT5, <SsT6, <SsT7, <SsT8
        .byte <SsT9, <SsT10, <SsT11, <SsT12, <SsT13, <SsT14, <SsT15, <SsT16, <SsT17
        .byte <SsTV, <(SsTV+4), <(SsTV+8), <(SsTV+12), <(SsTV+16), <(SsTV+20), <(SsTV+24), <(SsTV+28), <(SsTV+32)
        .byte <SsN0, <SsN1, <SsN2, <SsN3, <SsN4, <SsN5, <SsN6, <SsN7
StrHi   .byte >SsT0, >SsT1, >SsT2, >SsT3, >SsT4, >SsT5, >SsT6, >SsT7, >SsT8
        .byte >SsT9, >SsT10, >SsT11, >SsT12, >SsT13, >SsT14, >SsT15, >SsT16, >SsT17
        .byte >SsTV, >(SsTV+4), >(SsTV+8), >(SsTV+12), >(SsTV+16), >(SsTV+20), >(SsTV+24), >(SsTV+28), >(SsTV+32)
        .byte >SsN0, >SsN1, >SsN2, >SsN3, >SsN4, >SsN5, >SsN6, >SsN7
StrLen  .byte 6, 12, 12, 12, 6, 6, 4, 12, 2
        .byte 10, 10, 10, 10, 10, 10, 10, 8, 12
        .byte 4, 4, 4, 4, 4, 4, 4, 4, 4
        .byte 6, 6, 6, 12, 12, 12, 10, 10

; The Decision tree's. 0-3: what it is doing. 4-7: the score. 8-17: the knob
; line. 18-26: the knobs' values: DEPTH 1 to 5, STUCK, AUTO.
SsT0    .byte "ASKED "
SsT1    .byte "NO MORE     "
SsT2    .byte "FIRE: ASK IT"
SsT3    .byte "THINKING    "
SsT4    .byte "RIGHT "
SsT5    .byte "FRESH "
SsT6    .byte "/32 "
SsT7    .byte "            "
SsT8    .byte "< "
SsT9    .byte "DEPTH     "
SsT10   .byte "STUCK     "
SsT11   .byte "AUTO      "
SsT12   .byte "SET CLUMPS"
SsT13   .byte "SET SLOPE "
SsT14   .byte "SET ICED  "
SsT15   .byte "SET NOISY "
SsT16   .byte " > FIRE "
SsT17   .byte "     > FIRE "
SsTV    .byte "   1", "   2", "   3", "   4", "   5"
        .byte "STOP", " ASK"
        .byte "  NO", " YES"

; Dividing line's. 0-2: the counts. 3-5: what it is doing. 6, 7: two knobs' names.
; It borrows the Decision tree's set names, AUTO, NO and YES, and the knob line's ends.
SsN0    .byte "NUDGES"
SsN1    .byte "WRONG "
SsN2    .byte "BEST  "
SsN3    .byte "FIRE: NUDGE "
SsN4    .byte "LEARNING    "
SsN5    .byte "LEARNED     "
SsN6    .byte "TILT      "
SsN7    .byte "SLIDE     "
