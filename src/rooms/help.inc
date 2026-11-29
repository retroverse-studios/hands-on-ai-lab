; Every room's help page, in the data slice. HelpStep in the fixed slice
; draws them. A page is seven rows (the picture row of each line), then
; seven lines of 24 characters. Page numbers are the HELP_ constants in main.asm.

HelpLo  .byte <HelpIced, <HelpChaos, <HelpKmeans, <HelpFlock, <HelpTree, <HelpNeuron, <HelpLife, <HelpDsaur, <HelpBfit, <HelpMm, <HelpNe
HelpHi  .byte >HelpIced, >HelpChaos, >HelpKmeans, >HelpFlock, >HelpTree, >HelpNeuron, >HelpLife, >HelpDsaur, >HelpBfit, >HelpMm, >HelpNe

HelpIced
        .byte 0, 16, 24, 32, 48, 56, 72
        .byte "      ICED OR HOT       "
        .byte "ACROSS: HOW HOT THE DAY "
        .byte "UP: HOW HOT THE DRINK   "
        .byte "LIT: YOU WILL ENJOY IT  "
        .byte "CAN ONE NEURON LEARN    "
        .byte "WHAT YOU ENJOY?         "
        .byte "FIRE TO START           "

HelpChaos
        .byte 0, 16, 24, 32, 48, 56, 72
        .byte "       CHAOS GAME       "
        .byte "A DOT JUMPS HALF WAY TO "
        .byte "A CORNER PICKED BY DICE "
        .byte "AGAIN AND AGAIN         "
        .byte "WHAT WILL RANDOM JUMPS  "
        .byte "DRAW?                   "
        .byte "FIRE TO START           "

HelpKmeans
        .byte 0, 16, 24, 32, 48, 56, 72
        .byte "    K-MEANS STEPPER     "
        .byte "DOTS THAT SIT CLOSE ARE "
        .byte "ALIKE. THE MACHINE SORTS"
        .byte "THEM INTO K GROUPS      "
        .byte "ARE THE GROUPS REAL?    "
        .byte "SET OWN: PLACE YOUR OWN "
        .byte "FIRE TO START           "

HelpFlock
        .byte 0, 16, 24, 32, 48, 56, 72
        .byte "         FLOCK          "
        .byte "TWELVE BIRDS. EACH SEES "
        .byte "ONLY ITS NEIGHBOURS AND "
        .byte "FOLLOWS THREE RULES     "
        .byte "NO BIRD LEADS. WATCH    "
        .byte "WHAT THEY DO TOGETHER   "
        .byte "FIRE TO START           "

HelpTree
        .byte 0, 16, 24, 32, 48, 56, 72
        .byte "     DECISION TREE      "
        .byte "TWO KINDS OF POINT. THE "
        .byte "MACHINE PARTS THEM WITH "
        .byte "YES OR NO QUESTIONS     "
        .byte "EACH QUESTION IS A LINE "
        .byte "HOW MANY DOES IT NEED?  "
        .byte "FIRE TO START           "

HelpNeuron
        .byte 0, 16, 24, 32, 48, 56, 72
        .byte "     DIVIDING LINE      "
        .byte "ONE LINE PARTS PLUSES   "
        .byte "FROM BOXES. A POINT ON  "
        .byte "THE WRONG SIDE NUDGES IT"
        .byte "OR PLACE IT YOURSELF    "
        .byte "WITH TILT AND SLIDE     "
        .byte "FIRE TO START           "

HelpLife
        .byte 0, 16, 24, 32, 48, 56, 72
        .byte "          LIFE          "
        .byte "A CELL IS BORN WITH 3   "
        .byte "NEIGHBOURS AND LIVES ON "
        .byte "WITH 2 OR 3. ELSE: DEAD "
        .byte "FIRE PAUSES. THEN THE   "
        .byte "STICK AND FIRE DRAW     "
        .byte "FIRE TO START           "

HelpDsaur
        .byte 0, 16, 24, 32, 48, 56, 72
        .byte "       DATASAURUS       "
        .byte "142 POINTS. THE CONSOLE "
        .byte "ADDS THEM UP: THE MEANS,"
        .byte "THE SPREADS, AND R      "
        .byte "LEFT OR RIGHT: 12 MORE  "
        .byte "SETS. WATCH THE NUMBERS "
        .byte "FIRE TO START           "

HelpBfit
        .byte 0, 16, 24, 32, 48, 56, 72
        .byte "        BEST FIT        "
        .byte "A LINE THROUGH POINTS   "
        .byte "EACH POINT IT MISSES    "
        .byte "MAKES A SQUARE          "
        .byte "UP, DOWN: MOVE AN END   "
        .byte "FIRE: THE MACHINE'S LINE"
        .byte "FIRE TO START           "

HelpMm
        .byte 0, 16, 24, 32, 48, 56, 72
        .byte "     MEAN VS MEDIAN     "
        .byte "TWENTY WAGES AND THE    "
        .byte "OWNER'S. DOTTED LINE:   "
        .byte "THE MEAN. SOLID: MEDIAN "
        .byte "LEFT, RIGHT: THE OWNER'S"
        .byte "PAY. FIRE: A WIDER VIEW "
        .byte "FIRE TO START           "

HelpNe
        .byte 0, 16, 24, 32, 48, 56, 72
        .byte "     NEARLY ENGLISH     "
        .byte "671 ATARI GAME TITLES   "
        .byte "WERE COUNTED: WHICH     "
        .byte "LETTER FOLLOWS WHICH    "
        .byte "DICE WRITE THE REST     "
        .byte "LOOK BACK 0, 1, 2 OR 3  "
        .byte "FIRE TO START           "
