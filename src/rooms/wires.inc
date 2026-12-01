; Wires and brains: Wireworld and Brian's Brain, 24 cells by 16.
; docs/rooms/wires-and-brains.md is the specification; sims/wires_model.py the model.
;
; A row of cells is three planes of 24 bits: heads, tails and wire. A
; generation goes a row at a time: the heads of the rows above and below
; are shifted a cell each way, and the eight neighbours added bit by bit,
; 24 cells at once, into a count of 0 to 3 and a flag for 4 or more. The
; rule is then a few ANDs. Each new row is written to RAM and drawn: a
; code for each pair of cells, then four rows of the picture from a table.

WBJ_SET   = 0                   ; a row of the world from its table, or the soup
WBJ_SHOW  = 1                   ; a row's planes from RAM, to draw
WBJ_LOAD  = 2                   ; a generation: the rows round this one
WBJ_COUNT = 3                   ; the neighbours, and the rule
WBJ_CODES = 4                   ; the new row to RAM; a code for each pair of cells
WBJ_DRAW  = 5                   ; four rows of the picture
WBJ_EDIT  = 6                   ; the cell under the cursor changed
WBJ_WAIT  = 7                   ; between generations
Wb_TEXT   = 40                  ; a step of text: a half line of help, 12 bytes copied from its slice, then drawn
Wb_HELPSL = SL_WBD

WbNeed  .byte 34, 13, 14, 37, 24, 32, 10, 11    ; each job's longest, measured 2026-12-01, plus 2
WbJobLo .byte <(WbSet-1), <(WbShow-1), <(WbNext-1), <(WbCount-1), <(WbCodes-1), <(WbDraw-1), <(WbEdit-1), <(WbWait-1)
WbJobHi .byte >(WbSet-1), >(WbShow-1), >(WbNext-1), >(WbCount-1), >(WbCodes-1), >(WbDraw-1), >(WbEdit-1), >(WbWait-1)

        include "wires_base.inc"

        SUBROUTINE
WbInit  lda #0
        sta WBROOM
        sta WBHALF
        sta WBDIRTY
        sta WBDIRTY+1
        sta WBSET
        lda #<WB_SEED
        sta WBRNG
        lda #>WB_SEED
        sta WBRNG+1
        lda #12
        sta WBCX
        lda #8
        sta WBCY
        lda #WBJ_WAIT
        sta WBJOB
WbCleared rts                   ; (the template's clear is not used: every row is drawn whole)

; WbStart: fire on the help page: the first world. WbLoad: world WBSET,
; from its start.
        SUBROUTINE
WbStart jsr WbCursor
WbLoad  lda #0
        sta WBK
        sta WBY
        sta WBGEN
        sta WBGEN+1
        sta WBPEND
        sta WBHALF
        ldx WBSET
        lda WbKind,x
        sta WBBRAIN
        lda #WBJ_SET
        sta WBJOB
        lda #3                  ; its name, and the knob line
        ora WBDIRTY+1
        sta WBDIRTY+1
        rts

; ------------------------------------------------------------ the controls
; The stick moves the cursor a cell, and once held, a cell every 4 frames.
; Fire: the cell changes, at the generation's end. RESET: the next world.
        SUBROUTINE
WbInput lda btnNew
        lsr
        bcc .nr
        ldx WBSET
        inx
        cpx #3
        bcc .s
        ldx #0
.s      stx WBSET
        jmp WbLoad
.nr     lda btnNew
        bpl .stick
        lda #1
        sta WBPEND
.stick  lda joy
        and #$F0
        bne .held
        sta WBHOLD
        rts
.held   inc WBHOLD
        lda joyNew
        and #$F0
        bne .move
        lda WBHOLD              ; held 16 frames: a move every 4
        cmp #16
        bcc .out
        lda #12
        sta WBHOLD
.move   lda joy
        ldx WBCX
        ldy WBCY
        asl
        bcc .r
        cpx #23
        bcs .r
        inx
.r      asl
        bcc .l
        cpx #0
        beq .l
        dex
.l      asl
        bcc .d
        cpy #15
        bcs .d
        iny
.d      asl
        bcc .u
        cpy #0
        beq .u
        dey
.u      stx WBCX
        sty WBCY
WbCursor lda WBCY               ; the cursor at (4 x + 1, 4 y + 1)
        asl
        asl
        tay
        iny
        lda WBCX
        asl
        asl
        clc
        adc #1
        jmp SetCursor
.out    rts

; ------------------------------------------------------------ RAM
; WbRd: X bytes of RAM page 0 from Y into zero page from A. Keeps Y past them.
        SUBROUTINE
WbRd    sta WBNUM+1
        stx WBNUM
.l      ldx #0
        jsr RamRd
        ldx WBNUM+1
        sta 0,x
        inc WBNUM+1
        iny
        dec WBNUM
        bne .l
        rts

; WbWr: X bytes of zero page from A to RAM page 0 from Y.
        SUBROUTINE
WbWr    sta WBNUM+1
        stx WBNUM
.l      ldx WBNUM+1
        lda 0,x
        ldx #0
        jsr RamWr
        inc WBNUM+1
        iny
        dec WBNUM
        bne .l
        rts

; WbRow9: WBT = 9 WBY, where the row is in RAM.
WbRow9  lda WBY
        asl
        asl
        asl
        adc WBY
        sta WBT
        rts

; ------------------------------------------------------------ the jobs
; WbSet: row WBY of the world: from its table, three planes; or for Brian's
; Brain the soup, rows 4-11 and columns 6-17, a roll a cell, on if under
; WB_SOUP. After the last row, every row drawn.
        SUBROUTINE
WbSet   lda WBK                 ; part way through a row of soup: on
        bne .x0
        ldx #8
.z      sta WBHA,x              ; (WBHA to WBHC: the row in hand)
        dex
        bpl .z
        lda WBBRAIN
        beq .table
        lda WBY
        cmp #4
        bcc .put
        cmp #12
        bcs .put
        lda #6
        sta WBK
.x0     lda WBK                 ; six cells a unit
        clc
        adc #6
        sta WBT
        lda WBK
        sta WBT+1
.x      jsr WbRoll
        cmp #WB_SOUP
        bcs .n
        lda WBT+1
        lsr
        lsr
        lsr
        tay
        lda WBT+1
        and #7
        tax
        lda BitMask,x
        ora WBHA,y
        sta WBHA,y
.n      inc WBT+1
        lda WBT+1
        cmp WBT
        bne .x
        sta WBK
        cmp #18
        bne .out
        lda #0
        sta WBK
        beq .put
.table  jsr WbRow9              ; 9 bytes from the world's table, in the data slice
        ldx WBSET
        clc
        adc WbTabLo,x
        sta mw
        lda WbTabHi,x
        adc #0
        sta mw+1
        ldy #8
.t      ldx #SL_WBD
        jsr FarRd
        sta WBHA,y
        dey
        bpl .t
.put    jsr WbRow9
        tay
        lda #WBHA
        ldx #9
        jsr WbWr
        inc WBY
        lda WBY
        cmp #16
        bne .out
        lda #0
        sta WBY
        sta WBMODE
        lda #WBJ_SHOW
        sta WBJOB
.out    rts

; WbShow: row WBY's planes from RAM, to draw.
        SUBROUTINE
WbShow  jsr WbRow9
        tay
        lda #WBNH               ; heads and tails, to WBNH and WBRT
        ldx #6
        jsr WbRd
        lda #WBWW               ; and the wire
        ldx #3
        jsr WbRd
        lda #WBJ_CODES
        sta WBJOB
        rts

; WbWait: between generations. A change asked for is made first; then,
; once the text is drawn, a generation starts: row 0's heads below, and
; above it nothing, or row 15's when the world wraps.
        SUBROUTINE
WbWait  lda WBPEND
        beq .g
        lda #WBJ_EDIT
        sta WBJOB
        rts
.g      lda WBDIRTY
        ora WBDIRTY+1
        ora WBHALF
        bne .out
        lda #1
        sta WBMODE
        lda #0
        sta WBY
        tay
        lda #WBHC
        ldx #3
        jsr WbRd
        ldx #2
.c      lda WBHC,x
        sta WBH0,x
        lda #0
        sta WBHB,x
        dex
        bpl .c
        lda WBBRAIN
        beq .go
        ldy #9*15
        lda #WBHB
        ldx #3
        jsr WbRd
.go     lda #WBJ_LOAD
        sta WBJOB
.out    rts

; WbNext: the rows round row WBY: above and this one moved up from the last
; row's, below read (or row 0's as they were, or nothing, after the last
; row), and this row's tails and wire.
        SUBROUTINE
WbNext  ldx #2
.r      lda WBHB,x
        sta WBHA,x
        lda WBHC,x
        sta WBHB,x
        dex
        bpl .r
        lda WBY
        cmp #15
        bcs .last
        jsr WbRow9
        adc #9                  ; carry clear: row y + 1's heads
        tay
        lda #WBHC
        ldx #3
        jsr WbRd
        jmp .tw
.last   ldx #2
.l      lda #0
        ldy WBBRAIN
        beq .z
        lda WBH0,x
.z      sta WBHC,x
        dex
        bpl .l
.tw     jsr WbRow9
        adc #3
        tay
        lda #WBTT               ; tails and wire, to WBTT and WBWW
        ldx #6
        jsr WbRd
        lda #WBJ_COUNT
        sta WBJOB
        rts

; WbCount: each byte of the row, 8 cells at once: the eight neighbours'
; heads added into s0 (WBT), s1 (WBT+1) and four-or-more (WBNUM). Then the
; rule: Wireworld, a head where there is wire, not a head or tail, and 1 or
; 2 heads round it; Brian's Brain, where off and exactly 2.
        SUBROUTINE
WbCount ldx #0
.k      lda #0
        sta WBT
        sta WBT+1
        sta WBNUM
        txa                     ; the row above: Y = its byte k
        tay
        lda WBHA,y
        jsr WbAdd
        jsr WbBefore
        jsr WbAdd
        jsr WbAfter
        jsr WbAdd
        tya                     ; this row, either side
        clc
        adc #3
        tay
        jsr WbBefore
        jsr WbAdd
        jsr WbAfter
        jsr WbAdd
        tya                     ; the row below
        clc
        adc #3
        tay
        lda WBHA,y
        jsr WbAdd
        jsr WbBefore
        jsr WbAdd
        jsr WbAfter
        jsr WbAdd
        lda WBBRAIN
        bne .brain
        lda WBT                 ; 1 or 2: s0 xor s1
        eor WBT+1
        jmp .c
.brain  lda WBT                 ; 2: s1 and not s0
        eor #$FF
        and WBT+1
.c      sta WBNUM+1
        lda WBNUM               ; and under 4
        eor #$FF
        and WBNUM+1
        sta WBNUM+1
        lda WBHB,x              ; not a head or a tail,
        ora WBTT,x
        eor #$FF
        ldy WBBRAIN
        bne .q
        and WBWW,x              ; and wire
.q      and WBNUM+1
        sta WBNH,x
        inx
        cpx #3
        bne .k
        lda #WBJ_CODES
        sta WBJOB
        rts

; WbAdd: the plane byte A added into the count, a bit a cell. Keeps X, Y.
        SUBROUTINE
WbAdd   sta WBNUM+1
        and WBT                 ; carry out of s0
        pha
        lda WBT
        eor WBNUM+1
        sta WBT
        pla
        sta WBNUM+1
        and WBT+1               ; carry out of s1: four or more
        ora WBNUM
        sta WBNUM
        lda WBT+1
        eor WBNUM+1
        sta WBT+1
        rts

; WbBefore: A = byte Y of the planes from WBHA (byte k = X of its row), each
; cell holding the heads bit of the cell before it: the row shifted right,
; the bit coming in from the byte before, or round from cell 23.
        SUBROUTINE
WbBefore cpx #0
        bne .in
        clc
        lda WBBRAIN
        beq .sh
        lda WBHA+2,y
        lsr
        jmp .sh
.in     lda WBHA-1,y
        lsr
.sh     lda WBHA,y
        ror
        rts

; WbAfter: the same with the cell after: shifted left, from the byte after,
; or round from cell 0.
        SUBROUTINE
WbAfter cpx #2
        bne .in
        clc
        lda WBBRAIN
        beq .sh
        lda WBHA-2,y
        asl
        jmp .sh
.in     lda WBHA+1,y
        asl
.sh     lda WBHA,y
        rol
        rts

; WbCodes: in a generation, the new row to RAM: heads, and tails the old
; heads. Then for each pair of cells a code, heads tails wire, two bits
; each, into WBLINE. Not while text is being drawn: WBLINE is the text's.
        SUBROUTINE
WbCodes lda WBDIRTY
        ora WBDIRTY+1
        ora WBHALF
        bne .out
        lda WBMODE
        cmp #1
        bne .c
        ldx #2
.cp     lda WBHB,x
        sta WBRT,x
        dex
        bpl .cp
        jsr WbRow9
        tay
        lda #WBNH
        ldx #6
        jsr WbWr
.c      ldx #0
        ldy #0
.k      lda WBNH,x
        sta WBT
        lda WBRT,x
        sta WBT+1
        lda WBBRAIN             ; Brian's Brain has no wire to draw
        beq .w
        lda #0
        beq .s
.w      lda WBWW,x
.s      sta WBNUM
        lda #4
        sta WBNUM+1
.p      lda #0
        asl WBT
        rol
        asl WBT
        rol
        asl WBT+1
        rol
        asl WBT+1
        rol
        asl WBNUM
        rol
        asl WBNUM
        rol
        sta WBLINE,y
        iny
        dec WBNUM+1
        bne .p
        inx
        cpx #3
        bne .k
        lda #WBJ_DRAW
        sta WBJOB
.out    rts

; WbDraw: the four rows of the picture of cell row WBY, from the codes.
; Then the next row, or the generation's end.
        SUBROUTINE
WbDraw  lda #0
        sta WBT
.r      lda WBT                 ; the table's quarter for row r: r * 64
        lsr
        ror
        ror
        and #$C0
        sta WBT+1
        ldy #11
.b      lda WBLINE,y
        ora WBT+1
        tax
        lda WbGly,x
        sta WBROW,y
        dey
        bpl .b
        lda WBY                 ; picture row 4 y + r, given as 79 less it
        asl
        asl
        ora WBT
        eor #$FF
        clc
        adc #80
        tay
        jsr PutRow
        inc WBT
        lda WBT
        cmp #4
        bne .r
        inc WBY
        lda WBMODE
        beq .show
        cmp #1
        beq .gen
.wait   lda #WBJ_WAIT           ; one row after a change: done
        sta WBJOB
        rts
.show   lda WBY
        cmp #16
        beq .wait
        lda #WBJ_SHOW
        sta WBJOB
        rts
.gen    lda WBY
        cmp #16
        bne .next
        inc WBGEN
        bne .wait
        inc WBGEN+1
        bne .wait
.next   lda #WBJ_LOAD
        sta WBJOB
        rts

; WbEdit: the cell under the cursor changed, in RAM, and its row drawn.
; Wireworld: empty, wire, head, empty. Brian's Brain: off, on, off.
        SUBROUTINE
WbEdit  lda #0
        sta WBPEND
        lda WBCY
        sta WBY
        jsr WbRow9
        lda WBCX
        lsr
        lsr
        lsr
        clc
        adc WBT
        sta WBT                 ; its heads byte in RAM
        tay
        ldx #0
        jsr RamRd
        sta WBHA
        jsr .t3
        ldx #0
        jsr RamRd
        sta WBHA+1
        jsr .t6
        ldx #0
        jsr RamRd
        sta WBHA+2
        lda WBCX
        and #7
        tax
        lda BitMask,x
        sta WBT+1
        eor #$FF
        sta WBNUM               ; its bit, and all but it
        lda WBBRAIN
        beq .ww
        lda WBHA
        ora WBHA+1
        and WBT+1
        beq .on
        lda WBHA                ; on or dying: off
        and WBNUM
        sta WBHA
        lda WBHA+1
        and WBNUM
        sta WBHA+1
        jmp .put
.on     lda WBHA
        ora WBT+1
        sta WBHA
        jmp .put
.ww     lda WBHA
        and WBT+1
        bne .hw
        lda WBHA+1
        and WBT+1
        bne .tw
        lda WBHA+2
        and WBT+1
        bne .on                 ; wire: a head
        lda WBHA+2              ; empty: wire
        ora WBT+1
        sta WBHA+2
        jmp .put
.tw     lda WBHA+1              ; a tail: empty
        and WBNUM
        sta WBHA+1
        jmp .nw
.hw     lda WBHA                ; a head: empty
        and WBNUM
        sta WBHA
.nw     lda WBHA+2
        and WBNUM
        sta WBHA+2
.put    ldy WBT
        lda WBHA
        ldx #0
        jsr RamWr
        jsr .t3
        lda WBHA+1
        ldx #0
        jsr RamWr
        jsr .t6
        lda WBHA+2
        ldx #0
        jsr RamWr
        lda #2
        sta WBMODE
        lda #WBJ_SHOW
        sta WBJOB
        rts
.t3     lda WBT
        clc
        adc #3
        tay
        rts
.t6     lda WBT
        clc
        adc #6
        tay
        rts

; ------------------------------------------------------------ text
; WbBuild: line 8 the world's name, 9 the knob line.
        SUBROUTINE
WbBuild ldy #23
        lda WBLN
        cmp #9
        beq .knob
        ldx WBSET
        lda WbN24,x
        clc
        adc #23
        tax
.c      lda WbNames,x
        sta WBLINE,y
        dex
        dey
        bpl .c
        rts
.knob   lda WbKnob,y
        sta WBLINE,y
        dey
        bpl .knob
        rts

WbN24   .byte 0, 24, 48

        SUBROUTINE              ; (the next slice's locals start fresh)
        include "wires_tables.inc"
