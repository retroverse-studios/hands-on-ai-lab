; Hands-on AI Lab's menu: its title and its rooms. kit_menu.inc draws it.
; A name is 22 characters. NITEMS, in main.asm, says how many: four at most
; until the menu has pages.

MenuTitle .byte "    HANDS-ON AI LAB     "
ItemLo  .byte <I0, <I1, <I2, <I3
ItemHi  .byte >I0, >I1, >I2, >I3
MenuRoom .byte ROOM_ICED, ROOM_CHAOS, ROOM_KMEANS, ROOM_FLOCK
I0      .byte "ICED OR HOT           "
I1      .byte "CHAOS GAME            "
I2      .byte "K-MEANS STEPPER       "
I3      .byte "FLOCK                 "
