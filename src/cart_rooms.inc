; The rooms. A room's work routine takes A = 0 or 1 (see RoomWork) and must
; not start anything it cannot finish before the timer runs out.
RoomSlice  .byte SL_MENU, SL_ICED, SL_CHAOS, SL_KMEANS, SL_FLOCK
RoomInitLo .byte <(MenuInit-1), <(IcedInit-1), <(ChaosInit-1), <(KmInit-1), <(FlockInit-1)
RoomInitHi .byte >(MenuInit-1), >(IcedInit-1), >(ChaosInit-1), >(KmInit-1), >(FlockInit-1)
RoomWorkLo .byte <(MenuWork-1), <(IcedWork-1), <(ChaosWork-1), <(KmWork-1), <(FlockWork-1)
RoomWorkHi .byte >(MenuWork-1), >(IcedWork-1), >(ChaosWork-1), >(KmWork-1), >(FlockWork-1)
RoomKernLo .byte 0, 0, 0, 0, 0       ; every room uses the kit's 96 by 80 picture
RoomKernHi .byte 0, 0, 0, 0, 0

