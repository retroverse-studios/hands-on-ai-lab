; Life: Conway's Game of Life, 96 cells across and 64 down, wrapping at
; every edge. docs/rooms/life.md is the specification; sims/life_model.py
; the model this must match after every generation.
;
; The grid is the picture, rows 0 to 63, and it is updated in place. This
; slice cannot see the picture: the fixed slice's GetRow and PutRow copy a
; row of it to and from zero page, so a generation is worked out a row at a
; time in three buffers of twelve bytes.
;
; For a row, with A the row above, B below and C the row itself, as they were:
;   first, for each cell, the sum of the three in its column, in two bits:
;       v0 = A ^ B ^ C,  v1 = the majority of A, B and C
;   then the eight neighbours are the column to the left, the column to the
;   right, and A and B in the cell's own column: three numbers of two bits.
;   They come to 2 or 3 just when exactly one of four bits is set, and the
;   cell lives if that is so and it is alive now or the low bits make it 3.
; Eight cells are done at once, a bit each. Nothing is counted.

L_ROWS  = 64
L_STROW = 65                    ; the status line: a row clear of the grid
L_MINF  = 6                     ; a generation takes at least this many frames
L_DELAY = 14                    ; frames before a held stick repeats
L_RATE  = 2                     ; and frames between repeats
L_HOLD  = 40                    ; frames fire is held still, when paused, to run

; What the room is doing. Each is a unit of work, or a loop of small ones,
; started only with time for it.
L_CLEAR = 1                     ; a new seed: clear the picture, LJ columns to go
L_CELLS = 2                     ; plot the seed's cells, four a unit
L_SOUP  = 3                     ; or fill the grid from the shift register, two bytes a unit
L_GO    = 4                     ; a generation starts: which rows need working out
L_SCAN  = 5                     ; pass over rows that do not, eight a unit
L_FETCH = 6                     ; fetch the rows above and below, and the row
L_SUM   = 7                     ; the column sums, as many bytes as there is time for
L_TOT   = 8                     ; the new cells, as many bytes as there is time for
L_PUT   = 9                     ; the row goes back to the picture
L_END   = 10                    ; the generation is done
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
; L_SUM and L_TOT are a byte's time, and they look at the timer between bytes.
L_SUMT  = 3
L_TOTT  = 5
LfNeed  .byte 0, 17, 15, 20, 12, 11, 12, L_SUMT, L_TOTT, 7, 3
; The text's pieces: the count, "GEN", the seed's name, the two halves of the hint.
LfTNeed .byte 13, 13, TEXT_TICKS, TEXT_TICKS, TEXT_TICKS
LfTBit  .byte 1, 2, 4, 8, 16

; ---------------------------------------------------------------- start
        SUBROUTINE
LfInit  lda #0
        sta LROOM
        sta LDIRTY
        sta LST
        sta LSEED
        sta LHOLD
        sta LREP
        lda #1
        sta LRUN
        lda #$FF
        sta cur
        lda #48
        sta LCX
        lda #32
        sta LCY
        rts

; LfLoad: seed LSEED, from an empty grid.
        SUBROUTINE
LfLoad  ldx #7
        lda #0
.f      sta LFL,x
        dex
        bpl .f
        sta LGEN
        sta LGEN+1
        lda #12
        sta LJ
        lda #L_CLEAR
        sta LST
        lda #$1F
        sta LDIRTY
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
LfWork  ldx LROOM
        bne .room
        cmp #0                  ; the help page
        bne .help
        lda btnNew
        bpl .help
        lda #1                  ; fire: into the room, running
        sta LROOM
        jmp LfLoad
.help   lda LDIRTY
        cmp #14
        bcs .out
        TIME_LEFT TEXT_TICKS
        bcc .out
        lda LDIRTY
        ldx #HELP_LIFE
        jsr HelpStep
        inc LDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr LfInput
.sched  lda LDIRTY              ; text first
        beq .job
        ldx #0
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda INTIM
        bmi .out
        cmp LfTNeed,x
        bcc .out
        jsr LfText
        jmp .sched
.job    ldx LST
        bne .unit
        lda LRUN                ; nothing under way
        beq .out
        cmp #2
        bne .run
        lda #0                  ; asked to pause, and the generation is done
        sta LRUN
        sta LHOLD
        jsr LfCursor
        lda LDIRTY
        ora #$18
        sta LDIRTY
        bne .sched
.run    lda LWAIT               ; running: the next generation, when the last has had its time
        cmp #L_MINF
        bcc .out
        ldx #L_GO
        stx LST
.unit   lda INTIM
        bmi .out
        cmp LfNeed,x
        bcc .out
        jsr LfUnit
        jmp .sched
.out    rts

; ---------------------------------------------------------------- the controls
        SUBROUTINE
LfInput inc LWAIT
        bne .w
        dec LWAIT
.w      lda btnNew
        and #$01                ; RESET: the next seed
        beq .nr
        inc LSEED
        lda LSEED
        cmp #L_SEEDS
        bcc .ld
        lda #0
        sta LSEED
.ld     jmp LfLoad
.nr     lda LRUN
        beq .paused
        cmp #1
        bne .x
        lda btnNew              ; running: fire pauses, when this generation is done
        bpl .x
        inc LRUN
.x      rts
.paused lda LST                 ; (a seed is loading)
        bne .x
        lda joy                 ; the stick moves the cursor: at once, then after a wait, then fast
        and #$F0
        bne .held
        sta LREP
        beq .fire
.held   lda joyNew
        and #$F0
        beq .rep
        lda #0
        sta LREP
        beq .move
.rep    inc LREP
        lda LREP
        cmp #L_DELAY
        bcc .fire
        lda #L_DELAY-L_RATE
        sta LREP
.move   lda LHOLD               ; with fire down, it paints: the cell it leaves and the cell it reaches
        beq .step
        ora #$80
        sta LHOLD
        jsr LfSet
.step   lda joy
        bpl .nright
        inc LCX
        lda LCX
        cmp #96
        bcc .nright
        lda #0
        sta LCX
.nright bit joy
        bvc .nleft
        dec LCX
        bpl .nleft
        lda #95
        sta LCX
.nleft  lda joy
        and #$20
        beq .ndown
        inc LCY
        lda LCY
        cmp #L_ROWS
        bcc .ndown
        lda #0
        sta LCY
.ndown  lda joy
        and #$10
        beq .nup
        dec LCY
        bpl .nup
        lda #L_ROWS-1
        sta LCY
.nup    lda LHOLD
        beq .show
        jsr LfSet
.show   jsr LfCursor
.fire   lda btn
        bmi .down
        lda LHOLD               ; fire is up. Let go without painting: the cell flips
        beq .done
        bmi .clr
        jsr LfFlip
.clr    lda #0
        sta LHOLD
.done   rts
.down   lda LHOLD
        bne .count
        lda btnNew              ; a new press starts the count
        bpl .done
        lda #1
        sta LHOLD
        rts
.count  bmi .done               ; painting: holding does not run it
        inc LHOLD
        lda LHOLD
        cmp #L_HOLD
        bcc .done
        lda #0                  ; held still: run
        sta LHOLD
        lda #1
        sta LRUN
        lda #$FF
        sta cur
        lda LDIRTY
        ora #$18
        sta LDIRTY
        rts

LfCursor
        lda LCX
        ldy LCY
        jmp SetCursor

; LfFlip, LfSet: flip the cell under the cursor, or make it live.
        SUBROUTINE
LfFlip  lda #1
        bne .c
LfSet   lda #0
.c      sta t0
        lda LCY
        jsr LfRowY
        sty mb
        ldx #0
        jsr GetRow
        lda LCX
        and #7
        tay
        lda LCX
        lsr
        lsr
        lsr
        tax
        lda t0
        beq .set
        lda LBUF,x
        eor BitMask,y
        jmp .put
.set    lda LBUF,x
        ora BitMask,y
.put    sta LBUF,x
        ldy mb
        jsr PutRow
        lda LCY
; LfMark: row A may have live cells.
LfMark  jsr LfBit
        ora LFL,x
        sta LFL,x
        rts

; LfBit: for row A, X = its byte of the row bits and A = its bit.
LfBit   pha
        and #7
        tay
        pla
        lsr
        lsr
        lsr
        tax
        lda BitMask,y
        rts

; LfRowY: Y = where row A is in the picture's arrays.
LfRowY  eor #$FF
        sec
        adc #79
        tay
        rts

; ---------------------------------------------------------------- the work
; LfUnit: one unit of what it is doing, X.
        SUBROUTINE
LfUnit  lda LfJobHi,x
        pha
        lda LfJobLo,x
        pha
        rts

LfJobLo .byte 0, <(LfClear-1), <(LfCells-1), <(LfSoup-1), <(LfGo-1), <(LfScan-1)
        .byte <(LfFetch-1), <(LfSum-1), <(LfTot-1), <(LfPut-1), <(LfEnd-1)
LfJobHi .byte 0, >(LfClear-1), >(LfCells-1), >(LfSoup-1), >(LfGo-1), >(LfScan-1)
        .byte >(LfFetch-1), >(LfSum-1), >(LfTot-1), >(LfPut-1), >(LfEnd-1)

; Clear the picture's twelve columns, last first. Then the seed.
        SUBROUTINE
LfClear dec LJ
        ldx LJ
        bne .col
        ldy LSEED               ; (column 0 is this unit's)
        lda LfPatLo,y
        sta LA
        lda LfPatHi,y
        sta LA+1
        lda #L_CELLS
        cpy #L_SOUP_N
        bne .st
        lda #<L_SOUP_SEED       ; SOUP: the shift register starts here, at row 0
        sta LA
        lda #>L_SOUP_SEED
        sta LA+1
        lda #0
        sta LROW
        lda #L_SOUP
.st     sta LST
.col    jmp ClearCol

; Plot the seed's cells, four a unit. (LA) is the list: column, row, and $FF to end.
        SUBROUTINE
LfCells lda #4
        sta LANY
.c      ldy LJ
        lda (LA),y
        cmp #$FF
        beq .end
        sta mb
        iny
        lda (LA),y
        sta t0
        iny
        sty LJ
        jsr LfMark
        ldx mb
        ldy t0
        jsr Plot
        dec LANY
        bne .c
        rts
.end    lda #0
        sta LST
        sta LWAIT
        rts

; Fill the grid from the shift register, two bytes a unit: each byte is two
; of the register's, eight steps apart, anded, so a quarter of the cells live.
        SUBROUTINE
LfSoup  jsr .one
        jsr .one
        lda LJ
        cmp #12
        bne .x
        lda #0
        sta LJ
        lda LROW
        jsr LfRowY
        jsr PutRow
        lda LROW
        jsr LfMark
        inc LROW
        lda LROW
        cmp #L_ROWS
        bne .x
        lda #0
        sta LST
        sta LWAIT
.x      rts
.one    jsr .eight
        lda LA
        sta t0
        jsr .eight
        lda LA
        and t0
        ldx LJ
        sta LBUF,x
        inc LJ
        rts
.eight  ldy #8
.s      lsr LA+1
        ror LA
        bcc .n
        lda LA+1
        eor #$B4
        sta LA+1
.n      dey
        bne .s
        rts

; A generation starts. Row 0 is kept for the last row to read. Then which
; rows need working out: those that may have live cells, or lie next to one
; that may. The rows' own bits are cleared, to be set again as rows are done.
        SUBROUTINE
LfGo    lda #0
        sta LWAIT
        sta LROW
        sta LPREV
        ldy #79
        ldx #LG-LBUF
        jsr GetRow
        lda LFL+7               ; each row's bit moved down a row, the last round to the first
        lsr
        ldx #0
        ldy #8
.r      lda LFL,x
        ror
        sta LFN,x
        inx
        dey
        bne .r
        lda LFL                 ; and up a row, the first round to the last
        asl
        ldx #7
.l      lda LFL,x
        rol
        ora LFL,x
        ora LFN,x
        sta LFN,x
        lda #0
        sta LFL,x
        dex
        bpl .l
        lda #L_SCAN
        sta LST
        rts

; Pass over rows that need no work, eight a unit.
        SUBROUTINE
LfScan  lda #8
        sta LJ
.s      lda LROW
        cmp #L_ROWS
        beq .end
        jsr LfBit
        and LFN,x
        bne .busy
        sta LPREV               ; (A is 0) passed over: its row in the picture is still as it was
        inc LROW
        dec LJ
        bne .s
        rts
.busy   lda #L_FETCH
        sta LST
        rts
.end    lda #L_END
        sta LST
        rts

; Fetch the three rows. The row above is in LC if it was just worked out,
; and otherwise still in the picture as it was. The last row's row below is
; row 0, as it was.
        SUBROUTINE
LfFetch lda LPREV
        beq .geta
        ldx #11
.c      lda LC,x
        sta LA,x
        dex
        bpl .c
        bmi .getc
.geta   ldx LROW
        dex
        bpl .ok
        ldx #L_ROWS-1
.ok     txa
        jsr LfRowY
        ldx #LA-LBUF
        jsr GetRow
.getc   lda LROW
        jsr LfRowY
        ldx #LC-LBUF
        jsr GetRow
        lda LROW
        cmp #L_ROWS-1
        beq .ghost
        dey                     ; the row below is one back in the arrays
        ldx #0
        jsr GetRow
        jmp .go
.ghost  ldx #11
.g      lda LG,x
        sta LBUF,x
        dex
        bpl .g
.go     lda #0
        sta LJ
        lda #L_SUM
        sta LST
        rts

; The column sums, a byte at a time while there is time: the low bits to LA,
; the high bits to LBUF. Then the copies the next pass reads round the ends.
        SUBROUTINE
LfSum   ldx LJ
.s      lda LA,x
        eor LBUF,x
        sta t0                  ; A ^ B
        lda LA,x
        and LBUF,x
        sta mb                  ; A & B
        lda t0
        and LC,x
        ora mb
        tay                     ; the majority of A, B, C
        lda t0
        eor LC,x
        sta LA,x                ; A ^ B ^ C
        sty LBUF,x
        inx
        cpx #12
        beq .done
        lda INTIM
        bmi .out
        cmp #L_SUMT
        bcs .s
.out    stx LJ
        rts
.done   lda LA+11
        sta LAG0
        lda LA
        sta LAG1
        lda LBUF
        sta LBG
        lda LBUF+11
        sta LPV
        lda #0
        sta LJ
        sta LANY
        lda #L_TOT
        sta LST
        rts

; The new cells, a byte at a time while there is time, written over the
; high bits in LBUF.
        SUBROUTINE
LfTot   ldx LJ
.t      lda LA,x
        eor LC,x
        sta r0                  ; the low bit of A + B: the column sum less the cell
        and LC,x
        eor #$FF
        and LBUF,x
        sta r1                  ; the high bit of A + B
        lda LA-1,x              ; the column to the left: the sums moved a cell right
        lsr
        lda LA,x
        ror
        sta r2
        lda LPV
        lsr
        lda LBUF,x
        sta LPV                 ; (kept for the next byte, before the new cells go here)
        ror
        sta t0
        lda LA+1,x              ; the column to the right: the sums moved a cell left
        asl
        lda LA,x
        rol
        sta mb
        lda LBUF+1,x
        asl
        lda LBUF,x
        rol
        sta pSL
        lda r2                  ; the three low bits: their sum's low bit, and its carry
        eor mb
        sta pSH
        eor r0
        sta pDL
        lda pSH
        and r0
        sta pSH
        lda r2
        and mb
        ora pSH
        sta pSH
        lda t0                  ; exactly one of the three high bits and the carry?
        eor pSL
        sta pDH
        lda r1
        eor pSH
        eor pDH
        sta pDH
        lda t0
        and pSL
        sta mb
        lda r1
        and pSH
        ora mb
        eor #$FF
        and pDH
        sta pDH                 ; yes: two neighbours or three
        lda pDL
        ora LC,x                ; and three, or alive now
        and pDH
        sta LBUF,x
        ora LANY
        sta LANY
        inx
        cpx #12
        beq .done
        lda INTIM
        bmi .out
        cmp #L_TOTT
        bcc .out
        jmp .t
.out    stx LJ
        rts
.done   lda #L_PUT
        sta LST
        rts

; The row goes back to the picture.
        SUBROUTINE
LfPut   lda LROW
        jsr LfRowY
        jsr PutRow
        lda LANY
        beq .e
        lda LROW
        jsr LfMark
.e      lda #1
        sta LPREV
        inc LROW
        lda #L_SCAN
        sta LST
        rts

; The generation is done.
        SUBROUTINE
LfEnd   sed
        clc
        lda LGEN
        adc #1
        sta LGEN
        lda LGEN+1
        adc #0
        sta LGEN+1
        cld
        lda LDIRTY
        ora #$01
        sta LDIRTY
        lda #0
        sta LST
        rts

; ---------------------------------------------------------------- the text
; LfText: draw piece X. 0: the count. 1: "GEN". 2: the seed's name.
; 3, 4: what the controls do now.
        SUBROUTINE
LfText  lda LfTBit,x
        eor #$FF
        and LDIRTY
        sta LDIRTY
        lda LfTRow,x
        sta trow
        lda LfTCol,x
        sta tcol
        txa
        bne .str
        lda LGEN+1              ; the count: four digits in the scratch bytes
        jsr .two
        sta pSL+1
        sty pSL
        lda LGEN
        jsr .two
        sta pSH+1
        sty pSH
        lda #pSL
        sta tptr
        lda #0
        beq .draw
.two    pha                     ; a BCD byte as two characters: Y the first, A the second
        lsr
        lsr
        lsr
        lsr
        ora #"0"
        tay
        pla
        and #$0F
        ora #"0"
        rts
.str    cpx #2
        bne .other
        ldx LSEED               ; the seed's name
        lda LfNameLo,x
        sta tptr
        lda LfNameHi,x
        bne .draw12
.other  bcs .hint
        lda #<LfGenS
        sta tptr
        lda #>LfGenS
.draw   sta tptr+1
        lda #4
        bne .len
.hint   lda LRUN                ; pieces 3 and 4, for running and for paused
        beq .p
        inx
        inx
.p      lda LfHintLo-3,x
        sta tptr
        lda #>LfHints
.draw12 sta tptr+1
        lda #12
.len    sta tlen
        jmp DrawStr

LfTRow  .byte L_STROW, L_STROW, L_STROW, KN_ROW, KN_ROW
LfTCol  .byte 4, 0, 12, 0, 12
LfGenS  .byte "GEN "
LfHints .byte "FIRE: DRAW  "
        .byte "HOLD: RUN   "
        .byte "FIRE: PAUSE "
        .byte "RESET: SEED "
LfHintLo .byte <LfHints, <(LfHints+12), <(LfHints+24), <(LfHints+36)
        IF >LfHints != >(LfHints+47)
            ECHO "Life's hints cross a page"
            ERR
        ENDIF

        include "life_tables.inc"
