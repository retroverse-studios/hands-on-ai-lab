; Hands-on AI Lab's menu: its title and its rooms. kit_menu.inc draws it,
; four to a page. A name is 22 characters. NITEMS, in main.asm, says how many.

MenuTitle .byte "    HANDS-ON AI LAB     "
ItemLo  .byte <I0, <I1, <I2, <I3, <I4, <I5, <I6, <I7, <I8, <I9, <I10, <I11, <I12, <I13, <I14, <I15, <I16, <I17, <I18, <I19, <I20, <I21, <I22
ItemHi  .byte >I0, >I1, >I2, >I3, >I4, >I5, >I6, >I7, >I8, >I9, >I10, >I11, >I12, >I13, >I14, >I15, >I16, >I17, >I18, >I19, >I20, >I21, >I22
MenuRoom .byte ROOM_ICED, ROOM_CHAOS, ROOM_KMEANS, ROOM_FLOCK, ROOM_TREE, ROOM_NEURON, ROOM_LIFE, ROOM_DSAUR, ROOM_BFIT, ROOM_MM, ROOM_NE, ROOM_MB, ROOM_GPT, ROOM_ROUTE, ROOM_HEX, ROOM_MAZE, ROOM_HOP, ROOM_ANT, ROOM_OL, ROOM_TD, ROOM_WS, ROOM_NX, ROOM_BS
I0      .byte "ICED OR HOT           "
I1      .byte "CHAOS GAME            "
I2      .byte "K-MEANS STEPPER       "
I3      .byte "FLOCK                 "
I4      .byte "DECISION TREE         "
I5      .byte "DIVIDING LINE         "
I6      .byte "LIFE                  "
I7      .byte "DATASAURUS            "
I8      .byte "BEST FIT              "
I9      .byte "MEAN VS MEDIAN        "
I10     .byte "NEARLY ENGLISH        "
I11     .byte "MANDELBROT            "
I12     .byte "TINY GPT              "
I13     .byte "EVERY TOWN            "
I14     .byte "MATCHBOXES            "
I15     .byte "MOUSE IN A MAZE       "
I16     .byte "MEMORY THAT REPAIRS   "
I17     .byte "LANGTON'S ANT         "
I18     .byte "ONE-LINE WORLDS       "
I19     .byte "THRESHOLD DIAL        "
I20     .byte "TWELVE STEPS          "
I21     .byte "NEXT WORD             "
I22     .byte "BALL ON A SLOPE       "
