; Hands-on AI Lab for the Atari 2600.
; A 128K 3E cartridge built on the lab kit (kit/, from atari-lab-kit):
; kit_defs.inc and kit_fixed.inc are the framework, and KIT.md its contract.
; This file is the cartridge: its slices, its rooms and their variables.
;
; Build: make (see the Makefile).

        processor 6502

SLICES          = 64            ; 128K
SL_MENU         = 0
SL_SQUARES      = 1             ; MulQS's tables, all 2K of the slice
SL_ICED         = 2             ; the network and the Iced or hot room
SL_CHAOS        = 3             ; the Chaos game
SL_KMEANS       = 4             ; the K-Means Stepper
SL_DATA         = 5             ; shared data: the network's two tables, every room's help page
SL_FLOCK        = 6             ; the Flock
SL_TREE         = 7             ; the Decision tree
SL_NEURON       = 8             ; Dividing line: one neuron
SL_LIFE         = 9             ; Life
SL_STR          = 10            ; strings.inc: rooms' strings, drawn by DataStr in the fixed slice

        include "kit_defs.inc"

NROOMS          = 8
NITEMS          = 7             ; rooms on the menu, four to a page
ROOM_ICED       = 1
ROOM_CHAOS      = 2
ROOM_KMEANS     = 3
ROOM_FLOCK      = 4
ROOM_TREE       = 5
ROOM_NEURON     = 6
ROOM_LIFE       = 7
HELP_ICED       = 0             ; the help pages, in rooms/help.inc
HELP_CHAOS      = 1
HELP_KMEANS     = 2
HELP_FLOCK      = 3
HELP_TREE       = 4
HELP_NEURON     = 5
HELP_LIFE       = 6

; Each room's variables, laid over one another from ROOMZP.
        org ROOMZP
        include "kit_menu_zp.inc"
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
rowbuf  = ROOMZP                ; where GetRow and PutRow, in cart_fixed.inc, keep a row of the picture
        ECHO "zero page: shared $80 to", ROOMZP-1, "- menu to", MENUZP_END-1, "- Iced or hot to", ICEDZP_END-1, "- Chaos game to", CHAOSZP_END-1, "- K-means to", KMEANSZP_END-1, "- Flock to", FLOCKZP_END-1, "- Tree to", TREEZP_END-1, "- Neuron to", NEURONZP_END-1, "- Life to", LIFEZP_END-1
        IF MENUZP_END > $F4 || ICEDZP_END > $F4 || CHAOSZP_END > $F4 || KMEANSZP_END > $F4 || FLOCKZP_END > $F4 || TREEZP_END > $F4 || NEURONZP_END > $F4 || LIFEZP_END > $F4
            ECHO "a room's variables leave under 12 bytes for the stack"
            ERR
        ENDIF
ZPEND   = ICEDZP_END            ; the deepest, for the tests

; ---------------------------------------------------------------- the slices
        seg code

; Slice 0: the menu.
        org SL_MENU * $800
        rorg $F000
        include "kit_menu.inc"
        ECHO "slice 0, menu:", [$F800 - *]d, "bytes free"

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
        include "nn_tables.inc"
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
        include "strings.inc"
        ECHO "slice 10, strings:", [$F800 - *]d, "bytes free"

; Slices 11 to 62: empty, for the rooms to come.
        org 11 * $800
        rorg $F000
        ds (SLICES - 12) * $800, $FF

        include "kit_fixed.inc"
