; Ball on a slope's text, in Memory that repairs' text slice (SL_HOPT):
; 24 characters a line, copied into BSLINE by BsCopy. Lines 0-1 and 7 are
; the number lines with gaps for the numbers, 2-6 the status line before a
; verdict and after each, 8 the valleys' names, 9-15 the help page.
BsFar   .byte "AT         ERROR        "
        .byte "STEP       SLOPE        "
        .byte "FIRE: STEP. HOLD: RUN   "
        .byte "SETTLED: DEEP VALLEY    "
        .byte "SETTLED: SHALLOW VALLEY "
        .byte "DIVERGED: OFF THE EDGE  "
        .byte "200 STEPS: NOT SETTLING "
        .byte "STEP SIZE      DROP     "
        .byte "    DEEP     SHALLOW    "
        .byte "    BALL ON A SLOPE     "
        .byte "THE BALL STEPS DOWNHILL,"
        .byte "FEELING ONLY THE SLOPE  "
        .byte "UNDER IT, NOTHING MORE. "
        .byte "LEFT, RIGHT: DROP POINT "
        .byte "UP, DOWN: STEP SIZE     "
        .byte "FIRE TO START           "
BsRates .byte "0.050.100.250.501.001.502.002.50"
