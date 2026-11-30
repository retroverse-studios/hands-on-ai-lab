; The rooms' strings that do not fit in their own slices. They sit in the
; data slice, and DataStr, in the fixed slice, draws string number X.
; Lengths are even. A room's strings start at its ST_ number.
ST_TREE = 0
ST_NEURON = 27
ST_KM = 35
ST_DS = 58
ST_BF = 76
ST_MM = 80
ST_NE = 86
ST_MB = 91
ST_GP = 128

StrLo   .byte <SsT0, <SsT1, <SsT2, <SsT3, <SsT4, <SsT5, <SsT6, <SsT7, <SsT8
        .byte <SsT9, <SsT10, <SsT11, <SsT12, <SsT13, <SsT14, <SsT15, <SsT16, <SsT17
        .byte <SsTV, <(SsTV+4), <(SsTV+8), <(SsTV+12), <(SsTV+16), <(SsTV+20), <(SsTV+24), <(SsTV+28), <(SsTV+32)
        .byte <SsN0, <SsN1, <SsN2, <SsN3, <SsN4, <SsN5, <SsN6, <SsN7
        .byte <SsK0, <SsK1, <SsK2, <SsK3, <SsK4, <SsK5, <SsK6, <SsK7, <SsK8, <SsK9, <SsK10, <SsK11, <SsK12
        .byte <(SsKS+0), <(SsKS+10), <(SsKS+20), <(SsKS+30), <(SsKS+40), <(SsKS+50)
        .byte <(SsKV+0), <(SsKV+4), <(SsKV+8), <(SsKV+12)
        .byte <SsD0, <SsD1, <SsD2, <SsD3, <SsD4
        .byte <(SsDN+0), <(SsDN+10), <(SsDN+20), <(SsDN+30), <(SsDN+40), <(SsDN+50), <(SsDN+60), <(SsDN+70), <(SsDN+80), <(SsDN+90), <(SsDN+100), <(SsDN+110), <(SsDN+120)
        .byte <SsB0, <SsB1, <SsB2, <SsB3
        .byte <SsM0, <SsM1, <SsM2, <SsM3, <SsM4, <SsM5
        .byte <SsE0, <SsE1, <SsE2, <SsE3, <SsE4
        .byte <SsMb0, <SsMb1, <SsMb2, <SsMb3, <SsMb4, <SsMb5, <SsMb6, <SsMb7, <SsMb8
        .byte <SsMb9, <SsMb10, <SsMb11, <SsMb12, <SsMb13, <SsMb14, <SsMb15, <SsMb16, <SsMb17
        .byte <SsMb18, <SsMb19, <SsMb20, <SsMb21, <SsMb22, <SsMb23, <SsMb24, <SsMb25, <SsMb26
        .byte <SsMb27, <SsMb28, <SsMb29, <SsMb30, <SsMb31, <SsMb32, <SsMb33, <SsMb34, <SsMb35, <SsMb36
        .byte <SsGp0, <SsGp1, <SsGp2, <SsGp3, <SsGp4, <SsGp5, <SsGp6, <SsGp7, <SsGp8, <SsGp9, <SsGp10, <SsGp11, <SsGp12, <SsGp13, <SsGp14, <SsGp15, <SsGp16, <SsGp17, <SsGp18, <SsGp19, <SsGp20, <SsGp21
StrHi   .byte >SsT0, >SsT1, >SsT2, >SsT3, >SsT4, >SsT5, >SsT6, >SsT7, >SsT8
        .byte >SsT9, >SsT10, >SsT11, >SsT12, >SsT13, >SsT14, >SsT15, >SsT16, >SsT17
        .byte >SsTV, >(SsTV+4), >(SsTV+8), >(SsTV+12), >(SsTV+16), >(SsTV+20), >(SsTV+24), >(SsTV+28), >(SsTV+32)
        .byte >SsN0, >SsN1, >SsN2, >SsN3, >SsN4, >SsN5, >SsN6, >SsN7
        .byte >SsK0, >SsK1, >SsK2, >SsK3, >SsK4, >SsK5, >SsK6, >SsK7, >SsK8, >SsK9, >SsK10, >SsK11, >SsK12
        .byte >(SsKS+0), >(SsKS+10), >(SsKS+20), >(SsKS+30), >(SsKS+40), >(SsKS+50)
        .byte >(SsKV+0), >(SsKV+4), >(SsKV+8), >(SsKV+12)
        .byte >SsD0, >SsD1, >SsD2, >SsD3, >SsD4
        .byte >(SsDN+0), >(SsDN+10), >(SsDN+20), >(SsDN+30), >(SsDN+40), >(SsDN+50), >(SsDN+60), >(SsDN+70), >(SsDN+80), >(SsDN+90), >(SsDN+100), >(SsDN+110), >(SsDN+120)
        .byte >SsB0, >SsB1, >SsB2, >SsB3
        .byte >SsM0, >SsM1, >SsM2, >SsM3, >SsM4, >SsM5
        .byte >SsE0, >SsE1, >SsE2, >SsE3, >SsE4
        .byte >SsMb0, >SsMb1, >SsMb2, >SsMb3, >SsMb4, >SsMb5, >SsMb6, >SsMb7, >SsMb8
        .byte >SsMb9, >SsMb10, >SsMb11, >SsMb12, >SsMb13, >SsMb14, >SsMb15, >SsMb16, >SsMb17
        .byte >SsMb18, >SsMb19, >SsMb20, >SsMb21, >SsMb22, >SsMb23, >SsMb24, >SsMb25, >SsMb26
        .byte >SsMb27, >SsMb28, >SsMb29, >SsMb30, >SsMb31, >SsMb32, >SsMb33, >SsMb34, >SsMb35, >SsMb36
        .byte >SsGp0, >SsGp1, >SsGp2, >SsGp3, >SsGp4, >SsGp5, >SsGp6, >SsGp7, >SsGp8, >SsGp9, >SsGp10, >SsGp11, >SsGp12, >SsGp13, >SsGp14, >SsGp15, >SsGp16, >SsGp17, >SsGp18, >SsGp19, >SsGp20, >SsGp21
StrLen  .byte 6, 12, 12, 12, 6, 6, 4, 12, 2
        .byte 10, 10, 10, 10, 10, 10, 10, 8, 12
        .byte 4, 4, 4, 4, 4, 4, 4, 4, 4
        .byte 6, 6, 6, 12, 12, 12, 10, 10
        .byte 10, 12, 6, 4, 12, 4, 6, 12, 12, 12, 12, 10, 10
        .byte 10, 10, 10, 10, 10, 10
        .byte 4, 4, 4, 4
        .byte 6, 4, 6, 4, 6
        .byte 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10
        .byte 6, 6, 10, 10
        .byte 6, 6, 14, 6, 12, 4
        .byte 6, 6, 10, 10, 10
        .byte 6, 6, 10, 10, 10, 10, 4, 4, 4, 4, 10, 10, 10, 10, 10, 4, 4, 4
        .byte 4, 4, 4, 4, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 10
        .byte 10, 10, 10, 4, 4, 4, 4, 4, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12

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

; The K-Means Stepper's. 0-6: the status line. 7-10: what the controls do while placing.
; 11, 12: two knobs' names. 13-18: the sets. 19-22: START's values.
SsK0    .byte " POINTS   "
SsK1    .byte "CONVERGED   "
SsK2    .byte "MOVED "
SsK3    .byte "    "
SsK4    .byte "            "
SsK5    .byte "DIST"
SsK6    .byte "CENTRE"
SsK7    .byte "STICK MOVES "
SsK8    .byte "FIRE: DROP  "
SsK9    .byte "FIRE: POINT "
SsK10   .byte "HOLD: DONE  "
SsK11   .byte "K         "
SsK12   .byte "START     "
SsKS    .byte "SET TOY   ", "SET TWO   ", "SET THREE ", "SET FOUR  ", "SET BANDS ", "SET OWN   "
SsKV    .byte "   A", "   B", "   C", " OWN"

; Datasaurus's. 0-3: the labels. 4: a number not worked out yet. 5-17: the sets' names.
SsD0    .byte "MEAN X"
SsD1    .byte "   Y"
SsD2    .byte "SD   X"
SsD3    .byte "> R "
SsD4    .byte "      "
SsDN
        include "datasaurus_names.inc"

; Best fit's. 0, 1: the two areas. 2, 3: the line's two ends.
SsB0    .byte "YOURS "
SsB1    .byte "BEST  "
SsB2    .byte "LEFT      "
SsB3    .byte "RIGHT     "

; Mean vs median's six labels.
SsM0    .byte "MEAN  "
SsM1    .byte "MEDIAN"
SsM2    .byte "ABOVE THE MEAN"
SsM3    .byte " OF 21"
SsM4    .byte "OWNER       "
SsM5    .byte "AXIS"

; Nearly English's. 0, 1: the status line. 2-4: the knobs' names.
SsE0    .byte "AFTER "
SsE1    .byte "COMES "
SsE2    .byte "LOOK BACK "
SsE3    .byte "FIRST     "
SsE4    .byte "SPEED     "

; Mandelbrot's. 0, 1: the status line. 2-9: the views' names, in two pieces. 10-14: the other
; knobs' names. 15-21: their values. 22-35: its help page, in halves of lines: it draws its own.
; 36: VIEW's name when zoomed in.
SsMb0   .byte "MULTS "
SsMb1   .byte " SECS "
SsMb2   .byte "VIEW WHOLE"
SsMb3   .byte "VIEW SEAHO"
SsMb4   .byte "VIEW ELEPH"
SsMb5   .byte "VIEW MINI "
SsMb6   .byte "    "
SsMb7   .byte "RSE "
SsMb8   .byte "ANT "
SsMb9   .byte "    "
SsMb10  .byte "DETAIL    "
SsMb11  .byte "LIMIT     "
SsMb12  .byte "KNOWN     "
SsMb13  .byte "MIRROR    "
SsMb14  .byte "SHADE     "
SsMb15  .byte " LOW"
SsMb16  .byte "HIGH"
SsMb17  .byte "   8"
SsMb18  .byte "  16"
SsMb19  .byte "  32"
SsMb20  .byte " SET"
SsMb21  .byte "BAND"
SsMb22  .byte "       MANDE"
SsMb23  .byte "LBROT       "
SsMb24  .byte "SQUARE AND A"
SsMb25  .byte "DD, OVER AND"
SsMb26  .byte "OVER: DOES I"
SsMb27  .byte "T GET AWAY? "
SsMb28  .byte "KNOWN, MIRRO"
SsMb29  .byte "R: LESS WORK"
SsMb30  .byte "MOVE THE DOT"
SsMb31  .byte ", FIRE: ZOOM"
SsMb32  .byte "HOLD FIRE: T"
SsMb33  .byte "HE KNOBS    "
SsMb34  .byte "FIRE TO STAR"
SsMb35  .byte "T           "
SsMb36  .byte "VIEW ZOOM "             ; VIEW's name when zoomed in

; Tiny GPT's. 0-2: the knobs' names. 3-6: TEMP's values. 7: FIRST's, at nought. 8-21: the help page.
SsGp0   .byte "TEMP      "
SsGp1   .byte "FIRST     "
SsGp2   .byte "HEAD      "
SsGp3   .byte " 0.5"
SsGp4   .byte " 0.7"
SsGp5   .byte " 1.0"
SsGp6   .byte " 1.5"
SsGp7   .byte " ANY"
SsGp8   .byte "        TINY"
SsGp9   .byte " GPT        "
SsGp10  .byte "BUILT LIKE T"
SsGp11  .byte "HE BIG CHAT "
SsGp12  .byte "MODELS, WITH"
SsGp13  .byte " 4688       "
SsGp14  .byte "WEIGHTS. IT "
SsGp15  .byte "READ TITLES."
SsGp16  .byte "IT GIVES EAC"
SsGp17  .byte "H NEXT      "
SsGp18  .byte "LETTER ODDS."
SsGp19  .byte " DICE PICK. "
SsGp20  .byte "FIRE TO STAR"
SsGp21  .byte "T           "
