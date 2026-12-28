; The map: room 0, where the cartridge opens (decision 52).
; docs/rooms/the-map.md is the specification; sims/lab_map.py the model.
;
; Two screens. The sea: the map's picture, copied from slice 0 a row at a
; time, a hut filled for each room visited, and the boat, which the stick
; sails. Fire on an island or the harbour asks for its list, by keeping the
; list's number and starting room 0 again. A list: seven rooms a page, the
; cursor beside the one chosen; fire goes in, left goes back to the sea.
; SELECT, anywhere, comes back to the sea, because a list's number is
; cleared as soon as its screen opens.

MJ_PIC  = 0                     ; the picture, a row a unit
MJ_HUTS = 1                     ; the huts of the rooms visited, one a unit
MJ_BOAT = 2                     ; the boat drawn, and where it is
MJ_IDLE = 3
MJ_MOVE = 4                     ; the boat taken off the picture and moved
MT_NEED = 40                    ; a step of a text line, built or half drawn: 37.6 at most, measured
MAP_MAGIC = $A7

MNeed   .byte 12, 9, 38, 0, 21  ; each job's longest, measured, plus 2

        SUBROUTINE
MapInit clc
        jsr MapKeep             ; the kept bytes, back from RAM bank 2
        lda MMAGIC
        cmp #MAP_MAGIC
        beq .ok
        lda #MAP_MAGIC          ; power on: the boat in the harbour, nothing seen
        sta MMAGIC
        jsr MFresh
.ok     lda MNEXT
        sta MSCREEN
        lda #0
        sta MNEXT               ; SELECT from here on comes back to the sea
        sta MHOLD
        sta MDRAWN
        sta MHALF
        sta MSEL
        sta MPAGE
        sta MDIRTY
        sta MDIRTY+1
        sta MK
        sec
        jsr MapKeep
        lda #$FF
        sta MREG
        ldx MSCREEN
        beq .sea
        txa                     ; a list: its colours
        clc
        adc #$80 + MAP_ROWS - 1
        sta nextroom
        lda ListStart,x         ; and its rooms
        sta MLIST
        lda ListLen,x
        sta MLEN
        lda #$FF                ; every line
        sta MDIRTY
        lda #3
        sta MDIRTY+1
        lda #MJ_IDLE
        sta MJOB
        lda #0
        sta MTMP
        jmp MCursor
.sea    lda #<MapPic
        sta MPTR
        lda #>MapPic
        sta MPTR+1
        lda #MJ_PIC
        sta MJOB
        rts

MFresh  lda #MAP_X0
        sta MAPX
        lda #MAP_Y0
        sta MAPY
        lda #0
        sta MSEEN
        sta MSEEN+1
        sta MSEEN+2
        sta MSEEN+3
        sta MSEEN+4
        sta MNEXT
        rts

        SUBROUTINE
MapWork cmp #0
        bne .sched
        jsr MInput
.sched  lda MJOB                ; text once the picture and the boat are drawn
        cmp #MJ_BOAT
        bcc .job
        lda MDIRTY
        ora MDIRTY+1
        beq .job
        TIME_LEFT MT_NEED
        bcc .out
        jsr MText
        jmp .sched
.job    ldx MJOB
        cpx #MJ_IDLE
        beq .out
        lda INTIM
        bmi .out
        cmp MNeed,x
        bcc .out
        jsr .call
        jmp .sched
.call   lda MJobHi,x
        pha
        lda MJobLo,x
        pha
.out    rts

MJobLo  .byte <(MPic-1), <(MHuts-1), <(MBoat-1), 0, <(MMove-1)
MJobHi  .byte >(MPic-1), >(MHuts-1), >(MBoat-1), 0, >(MMove-1)

; ------------------------------------------------------------ the controls
        SUBROUTINE
MInput  lda joy                 ; how long the stick has been held, every frame
        and #$F0
        bne .held
        sta MHOLD
        beq .go
.held   inc MHOLD
        lda MHOLD
        cmp #16
        bcc .go
        lda #8                  ; held: a move every other frame from the eighth
        sta MHOLD
.go     lda MJOB                ; nothing else while the room is drawing
        cmp #MJ_IDLE
        bne .out
        lda MSCREEN
        beq MSea
        jmp MListIn
.out    rts

        SUBROUTINE
MSea    lda btnNew
        lsr                     ; RESET: a new voyage
        bcc .nr
        jsr MFresh
        jmp MGo0
.nr     lda btnNew
        bpl .stick
        lda MREG                ; fire, by where the boat is
        beq .out
        cmp #REG_WHIRL
        beq MWhirl
        bcs MLight
        sta MNEXT               ; an island or the harbour: its list
MGo0    lda #0
MGoRoom sta nextroom            ; room A next frame, the kept bytes kept
        sec
        jmp MapKeep
.stick  lda joyNew
        and #$F0
        bne .move
        lda MHOLD
        cmp #8
        bcc .out
        lsr
        bcs .out
.move   ldx MAPX
        bit joy                 ; N right, V left
        bpl .r
        cpx #93
        bcs .r
        inx
.r      bvc .l
        cpx #2
        bcc .l
        dex
.l      stx MNX
        ldx MAPY
        lda joy
        and #$20                ; down
        beq .d
        cpx #62
        bcs .d
        inx
.d      lda joy
        and #$10                ; up
        beq .u
        cpx #2
        bcc .u
        dex
.u      stx MNY
        cpx MAPY
        bne .new
        lda MNX
        cmp MAPX
        beq .out
.new    lda #MJ_MOVE
        sta MJOB
.out    rts

; The lighthouse: scanlines or flicker, from the next frame.
MLight
    IFCONST KIT_DISPLAY_SWITCH
        lda flicker
        eor #1
        sta flicker
    ENDIF
        lda #2                  ; the knob line
        ora MDIRTY+1
        sta MDIRTY+1
        lda #0
        sta MHALF
        rts

; The whirlpool: from (frame & 31), folded into the rooms' count if it is over, the first room not
; yet seen, counting on and round; any room if every one has been.
        SUBROUTINE
MWhirl  lda frame
        and #31
        cmp #NROOMS_MAP
        bcc .f
        sbc #NROOMS_MAP
.f      sta MTMP+2
        ldy #NROOMS_MAP
.l      ldx MTMP+2
        inx
        stx MTMP+1
        txa
        jsr MBit
        and MSEEN,x
        beq .got
        inc MTMP+2
        lda MTMP+2
        cmp #NROOMS_MAP
        bcc .n
        lda #0
        sta MTMP+2
.n      dey
        bne .l
        ldx MTMP+2
        inx
        stx MTMP+1
.got    lda MTMP+1
; MEnter: room A, marked as seen.
MEnter  sta MTMP+1
        jsr MBit
        ora MSEEN,x
        sta MSEEN,x
        lda MTMP+1
        jmp MGoRoom

        SUBROUTINE
MListIn lda btnNew
        and #$02                ; SELECT, which the kit leaves to room 0,
        bne .sea
        lda joyNew
        and #$40                ; or left: back to the sea
        beq .nl
.sea    jmp MGo0
.nl     lda btnNew
        bpl .nf
        lda MLIST               ; fire: into the room chosen
        clc
        adc MSEL
        tax
        lda ListRooms,x
        jmp MEnter
.nf     lda joyNew
        and #$20                ; down
        beq .nd
        inc MSEL
        lda MSEL
        cmp MLEN
        bcc .set
        lda #0
        sta MSEL
        beq .set
.nd     lda joyNew
        and #$10                ; up
        beq .out
        dec MSEL
        bpl .set
        ldx MLEN
        dex
        stx MSEL
.set    lda MSEL                ; its page, and its line on the page
        ldx #0
.p      cmp #PER_PAGE
        bcc .pp
        sbc #PER_PAGE
        inx
        bne .p
.pp     sta MTMP
        cpx MPAGE
        beq MCursor
        stx MPAGE               ; a new page: its rooms and the status line
        lda #$FE
        ora MDIRTY
        sta MDIRTY
        lda #1
        ora MDIRTY+1
        sta MDIRTY+1
        lda #0
        sta MHALF
; MCursor: the cursor beside line MTMP of the page.
MCursor lda MTMP
        asl
        asl
        asl
        clc
        adc #10
        tay
        lda #1
        jmp SetCursor
.out    rts

; ------------------------------------------------------------ the jobs
; MPic: a row of the map's picture, from slice 0.
        SUBROUTINE
MPic    lda MPTR
        sta mw
        lda MPTR+1
        sta mw+1
        ldy #11
.c      ldx #SL_MENU
        jsr FarRd
        sta MROW,y
        dey
        bpl .c
        lda #79
        sec
        sbc MK
        tay
        jsr PutRow
        lda MPTR
        clc
        adc #12
        sta MPTR
        bcc .h
        inc MPTR+1
.h      inc MK
        lda MK
        cmp #64
        bne .out
        lda #1
        sta MK
        lda #MJ_HUTS
        sta MJOB
.out    rts

; MHuts: room MK's hut filled, if it has been visited.
        SUBROUTINE
MHuts   lda MK
        jsr MBit
        and MSEEN,x
        beq .n
        lda #<HutY              ; its place, from slice 0
        sta mw
        lda #>HutY
        sta mw+1
        ldy MK
        ldx #SL_MENU
        jsr FarRd
        pha
        lda #<HutX
        sta mw
        lda #>HutX
        sta mw+1
        ldx #SL_MENU
        jsr FarRd
        tax
        pla
        tay
        jsr Plot
.n      inc MK
        lda MK
        cmp #NROOMS_MAP+1
        bne .out
        lda #MJ_BOAT
        sta MJOB
.out    rts

; MBoat: the hull's six dots, each lit only if it was not, and which it lit;
; the sail, the cursor, above; and where the boat is now.
        SUBROUTINE
MBoat   lda #0
        sta MMASK
        lda #5
        sta MK
.k      ldx MK
        lda HullDX,x
        clc
        adc MAPX
        sta MTMP+1
        lda HullDY,x
        clc
        adc MAPY
        sta MTMP+2
        tay
        ldx MTMP+1
        jsr FlipDot
        beq .lit
        ldx MTMP+1              ; on already: back as it was
        ldy MTMP+2
        jsr FlipDot
        clc
        bcc .bit
.lit    sec
.bit    rol MMASK               ; dot k ends at bit k
        dec MK
        bpl .k
        lda MAPX
        sta MOX
        lda MAPY
        sta MOY
        lda #1
        sta MDRAWN
        ldy MAPY
        dey
        lda MAPX
        jsr SetCursor
        jsr MWhere
        cmp MREG
        beq .same
        sta MREG                ; somewhere new: the two lines
        lda #3
        ora MDIRTY+1
        sta MDIRTY+1
        lda #0
        sta MHALF
.same   lda #MJ_IDLE
        sta MJOB
        rts

; MMove: the boat's dots put out, the boat moved, and kept.
        SUBROUTINE
MMove   lda MDRAWN
        beq .new
        lda #0
        sta MK
.k      lsr MMASK
        bcc .n
        ldx MK
        lda HullDY,x
        clc
        adc MOY
        tay
        lda HullDX,x
        clc
        adc MOX
        tax
        jsr Unplot
.n      inc MK
        lda MK
        cmp #6
        bne .k
.new    lda MNX
        sta MAPX
        lda MNY
        sta MAPY
        lda #0
        sta MDRAWN
        sec
        jsr MapKeep
        lda #MJ_BOAT
        sta MJOB
        rts

; ------------------------------------------------------------ helpers
; MWhere: A = where the boat is: the first box holding it, or 0 the sea.
        SUBROUTINE
MWhere  ldx #0
.l      lda MAPX
        cmp RegX0,x
        bcc .n
        lda RegX1,x
        cmp MAPX
        bcc .n
        lda MAPY
        cmp RegY0,x
        bcc .n
        lda RegY1,x
        cmp MAPY
        bcc .n
        inx
        txa
        rts
.n      inx
        cpx #NBOXES
        bne .l
        lda #0
        rts

; MBit: room A (1-40): X = its byte of MSEEN, A = its bit. Uses MTMP.
        SUBROUTINE
MBit    sec
        sbc #1
        pha
        lsr
        lsr
        lsr
        sta MTMP
        pla
        and #7
        tax
        lda BitMask,x
        ldx MTMP
        rts

; MCount: A = how many of list X's rooms have been seen.
        SUBROUTINE
MCount  lda ListStart,x
        sta MTMP+1
        lda ListLen,x
        sta MTMP+2
        lda #0
        sta MCNT
.l      ldy MTMP+1
        lda ListRooms,y
        jsr MBit
        and MSEEN,x
        beq .n
        inc MCNT
.n      inc MTMP+1
        dec MTMP+2
        bne .l
        lda MCNT
        rts

; MStrCopy: string A of map_tables.inc into MLINE.
        SUBROUTINE
MStrCopy tax
        lda MStrLo,x
        sta mw
        lda MStrHi,x
        sta mw+1
        ldy #23
.c      lda (mw),y
        sta MLINE,y
        dey
        bpl .c
        rts

; ------------------------------------------------------------ text
; MText: a step of the lowest text line still to draw: built, then its
; left half drawn, then its right.
        SUBROUTINE
MText   lda MHALF
        bne .draw
        ldx #0
        lda MDIRTY
        bne .lo
        lda MDIRTY+1
        ldx #8
.lo     lsr
        bcs .got
        inx
        bne .lo
.got    stx MLN
        jsr MBuild
        lda #1
        sta MHALF
        rts
.draw   lda MLN
        asl
        asl
        asl
        sta trow                ; line n is at row 8 n
        lda #0
        ldx MHALF
        cpx #1
        beq .l
        lda #12
.l      sta tcol
        clc
        adc #MLINE
        sta tptr
        lda #0
        sta tptr+1
        lda #12
        sta tlen
        jsr DrawStr
        inc MHALF
        lda MHALF
        cmp #3
        bne .out
        lda #0                  ; both halves: the line is done
        sta MHALF
        lda MLN
        and #7
        eor #7
        tax
        lda BitMask,x           ; 1 << (n & 7)
        eor #$FF
        ldx MLN
        cpx #8
        bcs .hi
        and MDIRTY
        sta MDIRTY
        rts
.hi     and MDIRTY+1
        sta MDIRTY+1
.out    rts

; MBuild: text line X into MLINE.
        SUBROUTINE
MBuild  lda MSCREEN
        bne .list
        cpx #8                  ; the sea: the status line says where,
        bne .knob
        lda MREG
        jmp MStrCopy
.knob   ldx MREG                ; and the knob line what fire does there
        lda KnobS,x
    IFCONST KIT_DISPLAY_SWITCH
        cpx #REG_LIGHT
        bne .k
        clc
        adc flicker
    ENDIF
.k      jsr MStrCopy
        lda MREG
        beq .all
        cmp #REG_HARB
        bcs .out
        tax                     ; an island: how many of its rooms seen
        jsr MCount
        ora #'0
        sta MLINE+18
        ldx MREG
        lda ListLen,x
        ora #'0
        sta MLINE+23
.out    rts
.all    ldx #REG_HARB           ; the open sea: how many rooms of all
        jsr MCount
        ldx #0
.t      cmp #10
        bcc .u
        sbc #10
        inx
        bne .t
.u      ora #'0
        sta MLINE+6
        txa
        beq .sp
        ora #'0
        bne .w
.sp     lda #'
.w      sta MLINE+5
        rts
.list   cpx #0
        bne .items
        lda MSCREEN             ; the title: the island's name
        cmp #REG_HARB
        bne .t0
        lda #S_AZ
.t0     jmp MStrCopy
.items  cpx #8
        bcs .st
        dex                     ; a room's line: k = 0-6 on the page
        stx MTMP+1
        lda MPAGE
        asl
        asl
        asl
        sec
        sbc MPAGE
        clc
        adc MTMP+1              ; i = 7 page + k
        cmp MLEN
        bcc .room
        lda #S_BLANK
        jmp MStrCopy
.room   clc
        adc MLIST
        tax
        lda ListRooms,x
        sta MTMP+2
        lda #S_BLANK
        jsr MStrCopy
        lda MTMP+2
        jsr MBit
        and MSEEN,x
        beq .nm
        lda #'*
        sta MLINE+2
.nm     lda #<MNameHi           ; where its name is, from slice 0
        sta mw
        lda #>MNameHi
        sta mw+1
        ldy MTMP+2
        dey
        ldx #SL_MENU
        jsr FarRd
        pha
        lda #<MNameLo
        sta mw
        lda #>MNameLo
        sta mw+1
        ldx #SL_MENU
        jsr FarRd
        sta mw
        pla
        sta mw+1
        ldy #19
.c      ldx #SL_MENU            ; its name, from the menu's slice
        jsr FarRd
        sta MLINE+4,y
        dey
        bpl .c
        rts
.st     bne .kn
        lda MSCREEN
        cmp #REG_HARB
        beq .pg
        lda #S_SEEN             ; an island's: how many seen
        jsr MStrCopy
        ldx MSCREEN
        jsr MCount
        ora #'0
        sta MLINE+5
        ldx MSCREEN
        lda ListLen,x
        ora #'0
        sta MLINE+10
        rts
.pg     lda #S_PAGE             ; the harbour's: the page
        jsr MStrCopy
        lda MPAGE
        clc
        adc #'1
        sta MLINE+5
        ldx MSCREEN
        lda ListPages,x
        ora #'0
        sta MLINE+10
        rts
.kn     lda #S_LISTKNOB
        jmp MStrCopy

        include "map_tables.inc"
        SUBROUTINE
