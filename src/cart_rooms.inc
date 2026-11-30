; The rooms, in room-number order. A room's work routine takes A = 0 or 1
; and must not start anything it cannot finish before the timer runs out.
RoomSlice  .byte SL_MENU, SL_ICED, SL_CHAOS, SL_KMEANS, SL_FLOCK, SL_TREE, SL_NEURON, SL_LIFE, SL_DSAUR, SL_BFIT, SL_MM, SL_NE, SL_MB, SL_GPT, SL_ROUTE, SL_HEX, SL_MAZE, SL_HOP
RoomInitLo .byte <(MenuInit-1), <(IcedInit-1), <(ChaosInit-1), <(KmInit-1), <(FlockInit-1), <(TrInit-1), <(OnInit-1), <(LfInit-1), <(DsInit-1), <(BfInit-1), <(MmInit-1), <(NeInit-1), <(MbInit-1), <(GpInit-1), <(RtInit-1), <(HxInit-1), <(MzInit-1), <(HfInit-1)
RoomInitHi .byte >(MenuInit-1), >(IcedInit-1), >(ChaosInit-1), >(KmInit-1), >(FlockInit-1), >(TrInit-1), >(OnInit-1), >(LfInit-1), >(DsInit-1), >(BfInit-1), >(MmInit-1), >(NeInit-1), >(MbInit-1), >(GpInit-1), >(RtInit-1), >(HxInit-1), >(MzInit-1), >(HfInit-1)
RoomWorkLo .byte <(MenuWork-1), <(IcedWork-1), <(ChaosWork-1), <(KmWork-1), <(FlockWork-1), <(TrWork-1), <(OnWork-1), <(LfWork-1), <(DsWork-1), <(BfWork-1), <(MmWork-1), <(NeWork-1), <(MbWork-1), <(GpWork-1), <(RtWork-1), <(HxWork-1), <(MzWork-1), <(HfWork-1)
RoomWorkHi .byte >(MenuWork-1), >(IcedWork-1), >(ChaosWork-1), >(KmWork-1), >(FlockWork-1), >(TrWork-1), >(OnWork-1), >(LfWork-1), >(DsWork-1), >(BfWork-1), >(MmWork-1), >(NeWork-1), >(MbWork-1), >(GpWork-1), >(RtWork-1), >(HxWork-1), >(MzWork-1), >(HfWork-1)
RoomKernLo .byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0    ; every room uses the kit's 96 by 80 picture
RoomKernHi .byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
