; Hands-on AI Lab for the Atari 2600.
; A 128K 3E cartridge built on the lab kit (kit/, from atari-lab-kit):
; kit_defs.inc and kit_fixed.inc are the framework, and KIT.md its contract.
; This file is the cartridge: its slices, its rooms and their variables.
;
; Build: make (see the Makefile).

        processor 6502

SLICES          = 128           ; 256K: decision 53
KIT_DISPLAY_SWITCH = 1          ; scanlines or flicker, chosen at the map's lighthouse: decision 54
KIT_ROW_COLOUR  = 1             ; a colour for every row: tools/make_rows.py
KIT_ROW_RAM     = 2             ; its table's RAM bank, whose first bytes are the map's
KIT_FAR         = 80            ; and the slice of kit_far.inc and the lists
KIT_NO_MULSA    = 1             ; MulQS is the only multiply used
SL_MENU         = 0
SL_SQUARES      = 1             ; MulQS's tables, all 2K of the slice
SL_ICED         = 2             ; the network and the Iced or hot room
SL_CHAOS        = 3             ; the Chaos game
SL_KMEANS       = 4             ; the K-Means Stepper
SL_DATA         = 5             ; every room's help page: the kit's HelpStep reads them from here
SL_FLOCK        = 6             ; the Flock
SL_TREE         = 7             ; the Decision tree
SL_NEURON       = 8             ; Dividing line: one neuron
SL_LIFE         = 9             ; Life
SL_BFIT         = 19            ; Best fit
SL_MM           = 20            ; Mean vs median
SL_NE           = 21            ; Nearly English
SL_MB           = 36            ; Mandelbrot
SL_GPT          = 37            ; Tiny GPT: the room,
SL_GQP          = 38            ; qkv and proj,
SL_GATT         = 39            ; attention,
SL_GF0          = 40            ; fc and out for j = 0 to 31,
SL_GF1          = 41            ; and 32 to 63,
SL_GH           = 42            ; head,
SL_GEMB         = 43            ; and the embeddings, read through FarRd
SL_ROUTE        = 44            ; Every town: the room,
SL_RSRCH        = 45            ; and its search
FAR_GO          = $F000         ; where Far calls a slice: Every town's search, Matchboxes' rules
SL_HEX          = 46            ; Matchboxes: the room,
SL_HXR          = 47            ; and its rules
SL_MAZE         = 48            ; Mouse in a maze
SL_HOP          = 49            ; Memory that repairs: the room,
SL_HOPT         = 50            ; and its text
SL_ANT          = 51            ; Langton's ant
SL_OL           = 52            ; One-line worlds
SL_TD           = 53            ; Threshold dial: the room,
SL_TDX          = 54            ; and its counts and text
SL_WS           = 55            ; Twelve steps: the room,
SL_WSD          = 56            ; and the toy's runs, read through FarRd
SL_NX           = 57            ; Next word: the room,
SL_NXD          = 58            ; and its words, read through FarRd
SL_BS           = 59            ; Ball on a slope
SL_MAP          = 60            ; the map, room 0: decision 52
SL_EX           = 61            ; Rigged exam: the room,
SL_BC           = 63            ; Biased coin: the room,
SL_BCT          = 64            ; and its text, read through FarRd
SL_GB           = 65            ; Good or bad: the room,
SL_GBT          = 66            ; and its text, read through FarRd
SL_TK           = 67            ; Word pieces
SL_BR           = 68            ; Breeding
SL_EXD          = 62            ; and its test points, drawing and text, read through FarRd
SL_NE0          = 22            ; and its letter tables: slices 22 to 35, read through FarRd
SL_DSAUR        = 13            ; Datasaurus
SL_DS0          = 14            ; and its figures: slices 14 to 18, three sets each, read through FarRd
SL_KM2          = 12            ; the K-Means Stepper's second slice: its text and its placing
SL_KDATA        = 11            ; the K-Means Stepper's sets of points and its starts, read through FarRd
SL_NN           = SL_KDATA      ; and the network's two tables, read through GetSig and GetDer
SL_STR          = 10            ; strings.inc: rooms' strings, drawn by DataStr in the fixed slice
SL_DT          = 69            ; Darts for pi
SL_PG          = 70            ; Peg board
SL_RW          = 71            ; Random walkers
SL_WB          = 72            ; Wires and brains
SL_WBD         = 73            ; Wires and brains' worlds and help
SL_DK          = 74            ; The drink mixer
SL_EZ          = 75            ; ELIZA
SL_AQ          = 76            ; Twenty questions
SL_AQD         = 77            ; Twenty questions' help
SL_RF          = 78            ; Real or fake
SL_RFD         = 79            ; Real or fake's judge and help

ROOMTAB_SLICE   = SL_MENU       ; the table of rooms is in the menu's slice, not the fixed slice: KIT.md, "Room for more rooms"
        include "kit_defs.inc"

NROOMS          = 37
ROOM_ICED       = 1
ROOM_CHAOS      = 2
ROOM_KMEANS     = 3
ROOM_FLOCK      = 4
ROOM_TREE       = 5
ROOM_NEURON     = 6
ROOM_LIFE       = 7
ROOM_DSAUR      = 8
ROOM_BFIT       = 9
ROOM_MM         = 10
ROOM_NE         = 11
ROOM_MB         = 12
ROOM_GPT        = 13
ROOM_ROUTE      = 14
ROOM_HEX        = 15
ROOM_MAZE       = 16
ROOM_HOP        = 17
ROOM_ANT        = 18
ROOM_OL         = 19
ROOM_TD         = 20
ROOM_WS         = 21
ROOM_NX         = 22
ROOM_BS         = 23
ROOM_EX         = 24
ROOM_BC         = 25
ROOM_GB         = 26
ROOM_TK         = 27
ROOM_BR         = 28
ROOM_DT         = 29
ROOM_PG         = 30
ROOM_RW         = 31
ROOM_WB         = 32
ROOM_DK         = 33
ROOM_EZ         = 34
ROOM_AQ         = 35
ROOM_RF         = 36
HELP_ICED       = 0             ; the help pages, in rooms/help.inc
HELP_CHAOS      = 1
HELP_KMEANS     = 2
HELP_FLOCK      = 3
HELP_TREE       = 4
HELP_NEURON     = 5
HELP_LIFE       = 6
HELP_DSAUR      = 7
HELP_BFIT       = 8
HELP_MM         = 9
HELP_NE         = 10

; Each room's variables, laid over one another from ROOMZP.
        org ROOMZP
        include "rooms/map_zp.inc"
MENUZP_END
        org ROOMZP
        include "rooms/iced_zp.inc"
ICEDZP_END
        org ROOMZP
        include "rooms/chaos_zp.inc"
CHAOSZP_END
        org ROOMZP
        include "rooms/kmeans_zp.inc"
KMEANSZP_END
        org ROOMZP
        include "rooms/flock_zp.inc"
FLOCKZP_END
        org ROOMZP
        include "rooms/tree_zp.inc"
TREEZP_END
        org ROOMZP
        include "rooms/neuron_zp.inc"
NEURONZP_END
        org ROOMZP
        include "rooms/life_zp.inc"
LIFEZP_END
        org ROOMZP
        include "rooms/datasaurus_zp.inc"
DSAURZP_END
        org ROOMZP
        include "rooms/bestfit_zp.inc"
BFITZP_END
        org ROOMZP
        include "rooms/meanmedian_zp.inc"
MMZP_END
        org ROOMZP
        include "rooms/nearly_zp.inc"
NEZP_END
        org ROOMZP
        include "rooms/mandel_zp.inc"
MBZP_END
        org ROOMZP
        include "rooms/gpt_zp.inc"
GPTZP_END
        org ROOMZP
        include "rooms/route_zp.inc"
ROUTEZP_END
        org ROOMZP
        include "rooms/hexapawn_zp.inc"
HEXZP_END
        org ROOMZP
        include "rooms/maze_zp.inc"
MAZEZP_END
        org ROOMZP
        include "rooms/hopfield_zp.inc"
HOPZP_END
        org ROOMZP
        include "rooms/ant_zp.inc"
ANTZP_END
        org ROOMZP
        include "rooms/oneline_zp.inc"
OLZP_END
        org ROOMZP
        include "rooms/threshold_zp.inc"
TDZP_END
        org ROOMZP
        include "rooms/steps_zp.inc"
WSZP_END
        org ROOMZP
        include "rooms/nextword_zp.inc"
NXZP_END
        org ROOMZP
        include "rooms/slope_zp.inc"
BSZP_END
        org ROOMZP
        include "rooms/exam_zp.inc"
EXZP_END
        org ROOMZP
        include "rooms/coin_zp.inc"
BCZP_END
        org ROOMZP
        include "rooms/words_zp.inc"
GBZP_END
        org ROOMZP
        include "rooms/pieces_zp.inc"
TKZP_END
        org ROOMZP
        include "rooms/breed_zp.inc"
BRZP_END
        org ROOMZP
        include "rooms/darts_zp.inc"
DTZP_END
        org ROOMZP
        include "rooms/pegs_zp.inc"
PGZP_END
        org ROOMZP
        include "rooms/walkers_zp.inc"
RWZP_END
        org ROOMZP
        include "rooms/wires_zp.inc"
WBZP_END
        org ROOMZP
        include "rooms/drinks_zp.inc"
DKZP_END
        org ROOMZP
        include "rooms/eliza_zp.inc"
EZZP_END
        org ROOMZP
        include "rooms/animals_zp.inc"
AQZP_END
        org ROOMZP
        include "rooms/fake_zp.inc"
RFZP_END
rowbuf  = ROOMZP                ; where GetRow and PutRow, in cart_fixed.inc, keep a row of the picture
        ECHO "zero page: shared $80 to", ROOMZP-1, "- map to", MENUZP_END-1, "- Iced or hot to", ICEDZP_END-1, "- Chaos game to", CHAOSZP_END-1, "- K-means to", KMEANSZP_END-1, "- Flock to", FLOCKZP_END-1, "- Tree to", TREEZP_END-1, "- Neuron to", NEURONZP_END-1, "- Life to", LIFEZP_END-1, "- Datasaurus to", DSAURZP_END-1, "- Best fit to", BFITZP_END-1, "- Mean vs median to", MMZP_END-1, "- Nearly English to", NEZP_END-1, "- Mandelbrot to", MBZP_END-1, "- Tiny GPT to", GPTZP_END-1, "- Every town to", ROUTEZP_END-1, "- Matchboxes to", HEXZP_END-1, "- Mouse in a maze to", MAZEZP_END-1, "- Memory that repairs to", HOPZP_END-1, "- Langton's ant to", ANTZP_END-1, "- One-line worlds to", OLZP_END-1, "- Threshold dial to", TDZP_END-1, "- Twelve steps to", WSZP_END-1, "- Next word to", NXZP_END-1, "- Ball on a slope to", BSZP_END-1, "- Rigged exam to", EXZP_END-1, "- Biased coin to", BCZP_END-1, "- Good or bad to", GBZP_END-1, "- Word pieces to", TKZP_END-1, "- Breeding to", BRZP_END-1
        ECHO "zero page, rooms 29 on: Darts for pi to", DTZP_END-1, "- Peg board to", PGZP_END-1, "- Random walkers to", RWZP_END-1, "- Wires and brains to", WBZP_END-1, "- The drink mixer to", DKZP_END-1, "- ELIZA to", EZZP_END-1, "- Twenty questions to", AQZP_END-1, "- Real or fake to", RFZP_END-1
        IF DTZP_END > $F4 || PGZP_END > $F4 || RWZP_END > $F4 || WBZP_END > $F4 || DKZP_END > $F4 || EZZP_END > $F4 || AQZP_END > $F4 || RFZP_END > $F4
            ECHO "a room's variables leave under 12 bytes for the stack"
            ERR
        ENDIF
        IF MENUZP_END > $F4 || ICEDZP_END > $F4 || CHAOSZP_END > $F4 || KMEANSZP_END > $F4 || FLOCKZP_END > $F4 || TREEZP_END > $F4 || NEURONZP_END > $F4 || LIFEZP_END > $F4 || DSAURZP_END > $F4 || BFITZP_END > $F4 || MMZP_END > $F4 || NEZP_END > $F4 || MBZP_END > $F4 || GPTZP_END > $F4 || ROUTEZP_END > $F4 || HEXZP_END > $F4 || MAZEZP_END > $F4 || HOPZP_END > $F4 || ANTZP_END > $F4 || OLZP_END > $F4 || TDZP_END > $F4 || WSZP_END > $F4 || EXZP_END > $F4 || BCZP_END > $F4 || GBZP_END > $F4 || TKZP_END > $F4 || BRZP_END > $F4
            ECHO "a room's variables leave under 12 bytes for the stack"
            ERR
        ENDIF
ZPEND   = ICEDZP_END            ; the deepest, for the tests

; ---------------------------------------------------------------- the slices
        seg code

; Slice 0: the table of rooms, their names, and the map's picture.
        org SL_MENU * $800
        rorg $F000
        include "cart_rooms.inc"
        include "cart_menu.inc"
        include "map_pic.inc"
        ECHO "slice 0, rooms and the map's picture:", [$F800 - *]d, "bytes free"

; Slice 1: the quarter-square tables, page-aligned, 2K exactly.
        org SL_SQUARES * $800
        rorg $F000
        include "squares.inc"

; Slice 2: the network and Iced or hot.
        org SL_ICED * $800
        rorg $F000
        include "maths/net.inc"
        include "rooms/iced.inc"
        ECHO "slice 2, Iced or hot:", [$F800 - *]d, "bytes free"

; Slice 3: the Chaos game.
        org SL_CHAOS * $800
        rorg $F000
        include "rooms/chaos.inc"
        ECHO "slice 3, Chaos game:", [$F800 - *]d, "bytes free"

; Slice 4: the K-Means Stepper.
        org SL_KMEANS * $800
        rorg $F000
        include "rooms/kmeans.inc"
        ECHO "slice 4, K-Means Stepper:", [$F800 - *]d, "bytes free"

; Slice 5: shared data, read through the fixed slice.
        org SL_DATA * $800
        rorg $F000
        include "rooms/help.inc"
        ECHO "slice 5, data:", [$F800 - *]d, "bytes free"

; Slice 6: the Flock.
        org SL_FLOCK * $800
        rorg $F000
        include "rooms/flock.inc"
        ECHO "slice 6, Flock:", [$F800 - *]d, "bytes free"

; Slice 7: the Decision tree.
        org SL_TREE * $800
        rorg $F000
        include "rooms/tree.inc"
        ECHO "slice 7, Decision tree:", [$F800 - *]d, "bytes free"

; Slice 8: Dividing line.
        org SL_NEURON * $800
        rorg $F000
        include "rooms/neuron.inc"
        ECHO "slice 8, Dividing line:", [$F800 - *]d, "bytes free"

; Slice 9: Life.
        org SL_LIFE * $800
        rorg $F000
        include "rooms/life.inc"
        ECHO "slice 9, Life:", [$F800 - *]d, "bytes free"

; Slice 10: the rooms' strings.
        org SL_STR * $800
        rorg $F000
StrGo   lda StrLo,x             ; DataStr's string X, called through Far
        sta tptr
        lda StrHi,x
        sta tptr+1
        lda StrLen,x
        sta tlen
        jmp DrawStr
        IF StrGo != FAR_GO
            ERR
        ENDIF
        include "strings.inc"
        ECHO "slice 10, strings:", [$F800 - *]d, "bytes free"

; Slice 11: the K-Means Stepper's data.
        org SL_KDATA * $800
        rorg $F000
        include "kmeans_tables.inc"
        include "nn_tables.inc"
        ECHO "slice 11, K-means data and the network's tables:", [$F800 - *]d, "bytes free"

; Slice 12: the K-Means Stepper's second slice.
        org SL_KM2 * $800
        rorg $F000
        include "rooms/kmeans2.inc"
        ECHO "slice 12, K-means text and placing:", [$F800 - *]d, "bytes free"

; Slice 13: Datasaurus.
        org SL_DSAUR * $800
        rorg $F000
        include "rooms/datasaurus.inc"
        ECHO "slice 13, Datasaurus:", [$F800 - *]d, "bytes free"

; Slices 14 to 18: its figures.
        org SL_DS0 * $800
        rorg $F000
        include "datasaurus_0.inc"
        org (SL_DS0 + 1) * $800
        rorg $F000
        include "datasaurus_1.inc"
        org (SL_DS0 + 2) * $800
        rorg $F000
        include "datasaurus_2.inc"
        org (SL_DS0 + 3) * $800
        rorg $F000
        include "datasaurus_3.inc"
        org (SL_DS0 + 4) * $800
        rorg $F000
        include "datasaurus_4.inc"

; Slice 19: Best fit.
        org SL_BFIT * $800
        rorg $F000
        include "rooms/bestfit.inc"
        ECHO "slice 19, Best fit:", [$F800 - *]d, "bytes free"

; Slice 20: Mean vs median.
        org SL_MM * $800
        rorg $F000
        include "rooms/meanmedian.inc"
        ECHO "slice 20, Mean vs median:", [$F800 - *]d, "bytes free"

; Slice 21: Nearly English.
        org SL_NE * $800
        rorg $F000
        include "rooms/nearly.inc"
        ECHO "slice 21, Nearly English:", [$F800 - *]d, "bytes free"

; Slices 22 to 35: its letter tables.
        org (SL_NE0 + 0) * $800
        rorg $F000
        include "nearly_0.inc"
        org (SL_NE0 + 1) * $800
        rorg $F000
        include "nearly_1.inc"
        org (SL_NE0 + 2) * $800
        rorg $F000
        include "nearly_2.inc"
        org (SL_NE0 + 3) * $800
        rorg $F000
        include "nearly_3.inc"
        org (SL_NE0 + 4) * $800
        rorg $F000
        include "nearly_4.inc"
        org (SL_NE0 + 5) * $800
        rorg $F000
        include "nearly_5.inc"
        org (SL_NE0 + 6) * $800
        rorg $F000
        include "nearly_6.inc"
        org (SL_NE0 + 7) * $800
        rorg $F000
        include "nearly_7.inc"
        org (SL_NE0 + 8) * $800
        rorg $F000
        include "nearly_8.inc"
        org (SL_NE0 + 9) * $800
        rorg $F000
        include "nearly_9.inc"
        org (SL_NE0 + 10) * $800
        rorg $F000
        include "nearly_10.inc"
        org (SL_NE0 + 11) * $800
        rorg $F000
        include "nearly_11.inc"
        org (SL_NE0 + 12) * $800
        rorg $F000
        include "nearly_12.inc"
        org (SL_NE0 + 13) * $800
        rorg $F000
        include "nearly_13.inc"

; Slice 36: Mandelbrot.
        org SL_MB * $800
        rorg $F000
        include "rooms/mandel.inc"
        ECHO "slice 36, Mandelbrot:", [$F800 - *]d, "bytes free"

; Slices 37 to 43: Tiny GPT. The room; then four slices of weights and one
; of attention, each starting with the same squares so that it can multiply
; by itself; then the embeddings.
        include "rooms/gpt_mac.inc"
        org SL_GPT * $800
        rorg $F000
        include "rooms/gpt.inc"
        ECHO "slice 37, Tiny GPT:", [$F800 - *]d, "bytes free"

        org SL_GQP * $800
        rorg $F000
        include "gpt_sq.inc"
        include "rooms/gpt_qp.inc"
        ECHO "slice 38, Tiny GPT's qkv:", [GW_QKV - *]d, "bytes free"
        IF * > GW_QKV || GqGo != GP_GO
            ERR
        ENDIF
        org SL_GQP * $800 + GW_QKV - $F000
        rorg GW_QKV
        include "gpt_wqp.inc"

        org SL_GATT * $800
        rorg $F000
        include "gpt_sq.inc"
        include "rooms/gpt_att.inc"
        ECHO "slice 39, Tiny GPT's attention:", [$F800 - *]d, "bytes free"
        IF GaGo != GP_GO
            ERR
        ENDIF

        org SL_GF0 * $800
        rorg $F000
        include "gpt_sq.inc"
GF_HALF SET 0
        include "rooms/gpt_ff.inc"
        ECHO "slice 40, Tiny GPT's fc and out, first half:", [GW_FF - *]d, "bytes free"
        IF * > GW_FF
            ERR
        ENDIF
        org SL_GF0 * $800 + GW_FF - $F000
        rorg GW_FF
        include "gpt_wff0.inc"

        org SL_GF1 * $800
        rorg $F000
        include "gpt_sq.inc"
GF_HALF SET 32
        include "rooms/gpt_ff.inc"
        IF * > GW_FF
            ERR
        ENDIF
        org SL_GF1 * $800 + GW_FF - $F000
        rorg GW_FF
        include "gpt_wff1.inc"

        org SL_GH * $800
        rorg $F000
        include "gpt_sq.inc"
        include "rooms/gpt_head.inc"
        ECHO "slice 42, Tiny GPT's proj and head:", [GW_PROJ - *]d, "bytes free"
        IF * > GW_PROJ || GhGo != GP_GO
            ERR
        ENDIF
        org SL_GH * $800 + GW_PROJ - $F000
        rorg GW_PROJ
        include "gpt_whead.inc"

        org SL_GEMB * $800
        rorg $F000
        include "gpt_wemb.inc"

; Slice 44: Every town.
        org SL_ROUTE * $800
        rorg $F000
        include "rooms/route.inc"
        ECHO "slice 44, Every town:", [$F800 - *]d, "bytes free"

; Slice 45: its search.
        org SL_RSRCH * $800
        rorg $F000
        include "rooms/route_search.inc"
        ECHO "slice 45, Every town's search:", [$F800 - *]d, "bytes free"
        IF RsGo != FAR_GO
            ERR
        ENDIF

; Slice 46: Matchboxes.
        org SL_HEX * $800
        rorg $F000
        include "rooms/hexapawn.inc"
        ECHO "slice 46, Matchboxes:", [$F800 - *]d, "bytes free"

; Slice 47: its rules.
        org SL_HXR * $800
        rorg $F000
        include "rooms/hexapawn_rules.inc"
        ECHO "slice 47, Matchboxes' rules:", [$F800 - *]d, "bytes free"
        IF HrGo != FAR_GO
            ERR
        ENDIF

; Slice 48: Mouse in a maze.
        org SL_MAZE * $800
        rorg $F000
        include "rooms/maze.inc"
        ECHO "slice 48, Mouse in a maze:", [$F800 - *]d, "bytes free"

; Slice 49: Memory that repairs.
        org SL_HOP * $800
        rorg $F000
        include "rooms/hopfield.inc"
        ECHO "slice 49, Memory that repairs:", [$F800 - *]d, "bytes free"

; Slice 50: its text.
        org SL_HOPT * $800
        rorg $F000
        include "rooms/hopfield_text.inc"
        include "rooms/slope_text.inc"
        include "exam_text.inc"
        ECHO "slice 50, Memory that repairs' text:", [$F800 - *]d, "bytes free"
        IF HtGo != FAR_GO
            ERR
        ENDIF

; Slice 51: Langton's ant.
        org SL_ANT * $800
        rorg $F000
        include "rooms/ant.inc"
        ECHO "slice 51, Langton's ant:", [$F800 - *]d, "bytes free"

; Slice 52: One-line worlds.
        org SL_OL * $800
        rorg $F000
        include "rooms/oneline.inc"
        ECHO "slice 52, One-line worlds:", [$F800 - *]d, "bytes free"

; Slice 53: Threshold dial.
        org SL_TD * $800
        rorg $F000
        include "rooms/threshold.inc"
        ECHO "slice 53, Threshold dial:", [$F800 - *]d, "bytes free"

; Slice 54: its counts and text.
        org SL_TDX * $800
        rorg $F000
        include "rooms/threshold_x.inc"
        ECHO "slice 54, Threshold dial's counts and text:", [$F800 - *]d, "bytes free"
        IF TxGo != FAR_GO
            ERR
        ENDIF

; Slices 55 and 56: Twelve steps, and the toy's runs.
        org SL_WS * $800
        rorg $F000
        include "rooms/steps.inc"
        ECHO "slice 55, Twelve steps:", [$F800 - *]d, "bytes free"
        org SL_WSD * $800
        rorg $F000
        include "steps_data.inc"
        ECHO "slice 56, Twelve steps' runs:", [$F800 - *]d, "bytes free"

; Slices 57 and 58: Next word, and its words.
        org SL_NX * $800
        rorg $F000
        include "rooms/nextword.inc"
        ECHO "slice 57, Next word:", [$F800 - *]d, "bytes free"
        org SL_NXD * $800
        rorg $F000
        include "rooms/nextword_x.inc"
        ECHO "slice 58, Next word's words and sums:", [$F800 - *]d, "bytes free"
        IF NxGo != FAR_GO
            ERR
        ENDIF

; Slice 59: Ball on a slope.
        org SL_BS * $800
        rorg $F000
        include "rooms/slope.inc"
        ECHO "slice 59, Ball on a slope:", [$F800 - *]d, "bytes free"

; Slices 60 to 62: empty, for the rooms to come.
; Slice 60: the map.
        org SL_MAP * $800
        rorg $F000
        include "rooms/map.inc"
        ECHO "slice 60, the map:", [$F800 - *]d, "bytes free"

; Slice 61: Rigged exam.
        org SL_EX * $800
        rorg $F000
        include "rooms/exam.inc"
        ECHO "slice 61, Rigged exam:", [$F800 - *]d, "bytes free"

; Slice 62: Rigged exam's test points, drawing and text.
        org SL_EXD * $800
        rorg $F000
        include "rooms/exam_x.inc"
        ECHO "slice 62, Rigged exam's data:", [$F800 - *]d, "bytes free"

; Slice 63: Biased coin.
        org SL_BC * $800
        rorg $F000
        include "rooms/coin.inc"
        ECHO "slice 63, Biased coin:", [$F800 - *]d, "bytes free"

; Slice 64: Biased coin's text.
        org SL_BCT * $800
        rorg $F000
        include "coin_text.inc"
        ECHO "slice 64, Biased coin's text:", [$F800 - *]d, "bytes free"

; Slice 65: Good or bad.
        org SL_GB * $800
        rorg $F000
        include "rooms/words.inc"
        ECHO "slice 65, Good or bad:", [$F800 - *]d, "bytes free"

; Slice 66: Good or bad's text.
        org SL_GBT * $800
        rorg $F000
        include "words_text.inc"
        ECHO "slice 66, Good or bad's text:", [$F800 - *]d, "bytes free"

; Slice 67: Word pieces.
        org SL_TK * $800
        rorg $F000
        include "rooms/pieces.inc"
        ECHO "slice 67, Word pieces:", [$F800 - *]d, "bytes free"

; Slice 68: Breeding.
        org SL_BR * $800
        rorg $F000
        include "rooms/breed.inc"
        ECHO "slice 68, Breeding:", [$F800 - *]d, "bytes free"

; Slice 69: Darts for pi.
        org SL_DT * $800
        rorg $F000
        include "rooms/darts.inc"
        ECHO "slice 69, Darts for pi:", [$F800 - *]d, "bytes free"

; Slice 70: Peg board.
        org SL_PG * $800
        rorg $F000
        include "rooms/pegs.inc"
        ECHO "slice 70, Peg board:", [$F800 - *]d, "bytes free"

; Slice 71: Random walkers.
        org SL_RW * $800
        rorg $F000
        include "rooms/walkers.inc"
        ECHO "slice 71, Random walkers:", [$F800 - *]d, "bytes free"

; Slice 72: Wires and brains.
        org SL_WB * $800
        rorg $F000
        include "rooms/wires.inc"
        ECHO "slice 72, Wires and brains:", [$F800 - *]d, "bytes free"

; Slice 73: Wires and brains' worlds and help.
        org SL_WBD * $800
        rorg $F000
        include "rooms/wires_x.inc"
        ECHO "slice 73, Wires and brains' worlds and help:", [$F800 - *]d, "bytes free"

; Slice 74: The drink mixer.
        org SL_DK * $800
        rorg $F000
        include "rooms/drinks.inc"
        ECHO "slice 74, The drink mixer:", [$F800 - *]d, "bytes free"

; Slice 75: ELIZA.
        org SL_EZ * $800
        rorg $F000
        include "rooms/eliza.inc"
        ECHO "slice 75, ELIZA:", [$F800 - *]d, "bytes free"

; Slice 76: Twenty questions.
        org SL_AQ * $800
        rorg $F000
        include "rooms/animals.inc"
        ECHO "slice 76, Twenty questions:", [$F800 - *]d, "bytes free"

; Slice 77: Twenty questions' help page.
        org SL_AQD * $800
        rorg $F000
        include "rooms/animals_x.inc"
        ECHO "slice 77, Twenty questions' help:", [$F800 - *]d, "bytes free"

; Slice 78: Real or fake.
        org SL_RF * $800
        rorg $F000
        include "rooms/fake.inc"
        ECHO "slice 78, Real or fake:", [$F800 - *]d, "bytes free"

; Slice 79: Real or fake's judge and help.
        org SL_RFD * $800
        rorg $F000
        include "rooms/fake_x.inc"
        ECHO "slice 79, Real or fake's judge and help:", [$F800 - *]d, "bytes free"

; Slice 80: the kit's part outside the fixed slice, and the rows' colours.
        org KIT_FAR * $800
        rorg $F000
        include "kit_far.inc"
        include "rows.inc"
        ECHO "slice 80, the rows' colours:", [$F800 - *]d, "bytes free"

; Slices 81 on: free, to the fixed slice.
        org 81 * $800
        rorg $F000
        ds (SLICES - 82) * $800, $FF

        include "kit_fixed.inc"
