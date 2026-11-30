; Memory that repairs: a Hopfield network of 64 cells. It is taught some
; pictures by Hebb's rule; shown a damaged one, it settles, a cell at a time,
; into the nearest it was taught. Each cell takes the sign of
;   h = sum over taught pictures p of (its cell in p) * m_p  -  P * (itself)
; where m_p, the overlap, is how far the cells agree with picture p. Keeping
; the overlaps turns 64 multiplies a cell into P adds.
; docs/rooms/memory-that-repairs.md is the specification;
; sims/hopfield_model.py the model this must match cell for cell.

HF_HOLD  = 40                   ; frames fire is held to pause

; What the work is doing.
FJ_CLEAR = 0                    ; clearing columns HFK to 11
FJ_THUMB = 1                    ; the taught pictures, small, a row a unit
FJ_NOISE = 2                    ; a damaged picture, a row a unit
FJ_OVER  = 3                    ; the overlaps, two pictures a unit
FJ_CELLS = 4                    ; the cells drawn, a row a unit
FJ_RUN   = 5                    ; settling
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
HfNeed  .byte 17, 22, 30, 22, 27, 39

; ---------------------------------------------------------------- start
        SUBROUTINE
HfInit  lda #0
        sta HFROOM
        sta HFDIRTY
        sta HFKNOB
        sta HFGO
        sta HFHOLD
        sta HFSPEED
        sta HFSHOWN
        lda #3                  ; four pictures taught
        sta HFSTORE
        lda #2                  ; 20%
        sta HFNOISE
        lda #3
        sta HFCX
        sta HFCY
        lda #<$2600
        sta HFRNG
        lda #>$2600
        sta HFRNG+1
        lda #$FF
        sta cur
        rts

; HfFull: everything from nothing, then a damaged picture.
        SUBROUTINE
HfFull  lda #0
        ldx #1
        bne HfFrom
; HfPanel: STORED changed: the small pictures again, the overlaps, and on.
HfPanel lda #8
        ldx #0
HfFrom  sta HFK
        stx HFNOISY
        lda #FJ_CLEAR
        sta HFJOB
        lda #$FF
        sta HFNEAR
        sta cur
        lda #0
        sta HFQ
        lda #$3F
        ora HFDIRTY
        sta HFDIRTY
        rts
; HfShow: RESET: the next taught picture, damaged.
HfShow  lda #FJ_NOISE
        sta HFJOB
        lda #0
        sta HFK
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
HfWork  ldx HFROOM
        bne .room
        cmp #0                  ; the help page, which this room draws itself
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta HFROOM
        sta HFGO
        lda #0
        sta HFDIRTY
        jmp HfFull
.help   lda HFDIRTY
        cmp #14
        bcs .hx
        TIME_LEFT TEXT_TICKS
        bcs .hgo
.hx     rts
.hgo    ldx #1                  ; half line HFDIRTY, from the text's slice
        lda #SL_HOPT
        jsr Far
        inc HFDIRTY
        jmp .help
.room   sta HFSPELL             ; which spell: at SLOW, a cell in the first only
        cmp #0
        bne .sched
        jsr HfInput
.sched  lda HFDIRTY             ; text first
        beq .job
        TIME_LEFT TEXT_TICKS
        bcc .out
        ldx #0
        lda #SL_HOPT
        jsr Far
        jmp .sched
.job    ldx HFJOB
        cpx #FJ_RUN
        bne .go
        lda HFGO                ; settling: only while running, and not once settled
        beq .out
        lda HFQ
        cmp #64
        bcs .out
        lda HFSPEED
        bne .go
        lda HFSPELL
        bne .out
        inc HFSPELL             ; (one at SLOW)
.go     lda INTIM
        bmi .out
        cmp HfNeed,x
        bcc .out
        jsr HfUnit
        jmp .sched
.out    rts

HfUnit  lda HfJobHi,x
        pha
        lda HfJobLo,x
        pha
        rts
HfJobLo .byte <(HfClear-1), <(HfThumb-1), <(HfNoise-1), <(HfOver-1), <(HfCells-1), <(HfStep-1)
HfJobHi .byte >(HfClear-1), >(HfThumb-1), >(HfNoise-1), >(HfOver-1), >(HfCells-1), >(HfStep-1)

; ---------------------------------------------------------------- the picture
        SUBROUTINE
HfClear ldx HFK
        jsr ClearCol
        inc HFK
        lda HFK
        cmp #12
        bne .x
        lda #0
        sta HFK
        lda #FJ_THUMB
        sta HFJOB
.x      rts

; HfThumb: row HFK % 8 of taught picture HFK / 8, small, a dot a cell.
; After the last picture, a damaged one if asked, or the overlaps.
        SUBROUTINE
HfThumb lda HFK
        lsr
        lsr
        lsr
        cmp HFSTORE
        beq .draw
        bcc .draw
        lda #0
        sta HFK
        lda #FJ_OVER
        ldx HFNOISY
        beq .j
        lda #FJ_NOISE
.j      sta HFJOB
        rts
.draw   tax                     ; the picture
        lda HfTX,x
        sta HFTMP               ; its left,
        lda HfTY,x
        sta HFTMP+1             ; and top
        txa
        asl
        asl
        asl
        sta HFTMP+2             ; its first row's byte
        lda HFK
        and #7                  ; the row
        sta HFTMP+3
        lda #1
        sta HFTMP+4
.row    lda HFTMP+2
        clc
        adc HFTMP+3
        tax
        lda HfPics,x
        sta HFTMP+5
        lda #0                  ; its column, from the left
.dot    asl HFTMP+5
        bcc .nd
        pha
        clc
        adc HFTMP
        tax
        lda HFTMP+1
        clc
        adc HFTMP+3
        tay
        jsr Plot
        pla
.nd     clc
        adc #1
        cmp #8
        bne .dot
        inc HFTMP+3
        dec HFTMP+4
        bne .row
        inc HFK
        rts

; HfNoise: row HFK of a damaged picture: the next taught one, each cell
; flipped if a roll is under NOISE. After the last row, the overlaps.
        SUBROUTINE
HfNoise lda HFSHOWN
        asl
        asl
        asl
        clc
        adc HFK
        tax
        lda HfPics,x
        sta HFTMP
        lda #$80
        sta HFTMP+1             ; the cell's bit, from the left
.c      jsr HfRoll
        ldx HFNOISE
        cmp HfNoiseT,x
        bcs .n
        lda HFTMP
        eor HFTMP+1
        sta HFTMP
.n      lsr HFTMP+1
        bcc .c
        ldx HFK
        lda HFTMP
        sta HFS,x
        inc HFK
        lda HFK
        cmp #8
        bne .x
        inc HFSHOWN             ; the next picture RESET will show
        lda HFSHOWN
        cmp HFSTORE
        beq .sh
        bcc .sh
        lda #0
        sta HFSHOWN
.sh     lda #0
        sta HFK
        sta HFI
        sta HFQ
        lda #FJ_OVER
        sta HFJOB
.x      rts

; HfOver: the overlaps of pictures 2 HFK and 2 HFK + 1, as many as are
; taught: 64 less twice the cells that differ.
        SUBROUTINE
HfOver  lda HFK
        asl
        sta HFTMP               ; the picture
        lda #2
        sta HFTMP+1
.p      lda HFTMP
        cmp HFSTORE
        beq .do
        bcs .done
.do     asl
        asl
        asl
        sta HFTMP+2             ; its first row's byte
        lda #64
        sta HFTMP+3
        ldy #7
.r      tya
        clc
        adc HFTMP+2
        tax
        lda HfPics,x
        eor HFS,y               ; the cells that differ, in this row
        tax
        and #$0F
        sta HFTMP+4
        txa
        lsr
        lsr
        lsr
        lsr
        tax
        lda HfBits,x
        ldx HFTMP+4
        clc
        adc HfBits,x
        asl
        eor #$FF
        sec
        adc HFTMP+3             ; 64 less twice them
        sta HFTMP+3
        dey
        bpl .r
        ldx HFTMP
        lda HFTMP+3
        sta HFM,x
        inc HFTMP
        dec HFTMP+1
        bne .p
        inc HFK
        rts
.done   lda #0
        sta HFK
        lda #FJ_CELLS
        sta HFJOB
        rts

HfBits  .byte 0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4

; HfCells: row HFK of the cells: on solid, off empty. After the last, settling.
        SUBROUTINE
HfCells ldx HFK
        lda HFS,x
        sta HFTMP
        lda #0
        sta HFTMP+1             ; the column
.c      asl HFTMP
        lda #0
        bcc .s
        lda #16
.s      ldx HFTMP+1
        ldy HFK
        jsr DrawCell
        inc HFTMP+1
        lda HFTMP+1
        cmp #8
        bne .c
        inc HFK
        lda HFK
        cmp #8
        bne .x
        lda #FJ_RUN
        sta HFJOB
        lda #$26
        ora HFDIRTY
        sta HFDIRTY
.x      rts

; ---------------------------------------------------------------- a cell
; HfStep: cell HFI takes the sign of what the others say to it.
        SUBROUTINE
HfStep  jsr HfCellAt            ; HFTMP: its row, HFTMP+1: its bit
        lda #0
        sta HFTMP+2             ; h, 16 bits
        sta HFTMP+3
        ldx #0                  ; picture p: its cell, + or - its overlap
.p      txa
        asl
        asl
        asl
        clc
        adc HFTMP
        tay
        lda HfPics,y
        and HFTMP+1
        beq .minus
        clc
        lda HFTMP+2
        adc HFM,x
        sta HFTMP+2
        lda HFM,x               ; (the overlap's sign, carried up)
        and #$80
        beq .pp
        lda #$FF
.pp     adc HFTMP+3
        sta HFTMP+3
        jmp .np
.minus  sec
        lda HFTMP+2
        sbc HFM,x
        sta HFTMP+2
        lda HFM,x
        and #$80
        beq .mm
        lda #$FF
.mm     eor #$FF
        adc HFTMP+3
        sta HFTMP+3
.np     inx
        cpx HFSTORE
        beq .p
        bcc .p
        ldx HFTMP               ; less P times itself
        lda HFS,x
        and HFTMP+1
        sta HFTMP+4             ; itself: not 0, on
        bne .on
        clc                     ; off (-1): + P
        lda HFTMP+2
        adc HFSTORE
        sta HFTMP+2
        bcc .c1
        inc HFTMP+3
.c1     inc HFTMP+2
        bne .sign
        inc HFTMP+3
        jmp .sign
.on     clc                     ; on (+1): - P
        lda HFSTORE
        adc #1
        sta HFTMP+5
        sec
        lda HFTMP+2
        sbc HFTMP+5
        sta HFTMP+2
        bcs .sign
        dec HFTMP+3
.sign   lda HFTMP+3             ; h's sign: flip if it is against the cell
        bmi .neg
        ora HFTMP+2
        beq .stay               ; nought: it stays
        lda HFTMP+4             ; above nought: on
        bne .stay
        beq .flip
.neg    lda HFTMP+4             ; below nought: off
        beq .stay
.flip   jsr HfFlip
        lda #0
        sta HFQ
        beq .next
.stay   inc HFQ
        lda HFQ
        cmp #64
        bne .next
        lda #$26                ; settled: the text says so
        ora HFDIRTY
        sta HFDIRTY
.next   inc HFI
        lda HFI
        and #63
        sta HFI
        rts

; HfCellAt: cell HFI's row into HFTMP, its bit into HFTMP+1, column in X.
        SUBROUTINE
HfCellAt
        lda HFI
        lsr
        lsr
        lsr
        sta HFTMP
        lda HFI
        and #7
        tax
        lda HfMask,x
        sta HFTMP+1
        rts
HfMask  .byte $80, $40, $20, $10, $08, $04, $02, $01

; HfFlip: cell (HFTMP, HFTMP+1) turned over: each overlap moves by 2 towards
; the pictures it now agrees with, and its square drawn.
        SUBROUTINE
HfFlip  ldx HFTMP
        lda HFS,x
        eor HFTMP+1
        sta HFS,x
        and HFTMP+1
        sta HFTMP+4             ; now: not 0, on
        ldx #0
.p      txa
        asl
        asl
        asl
        clc
        adc HFTMP
        tay
        lda HfPics,y
        and HFTMP+1
        beq .off
        lda HFTMP+4             ; the picture's cell on: alike if now on
        bne .up
        beq .down
.off    lda HFTMP+4             ; off: alike if now off
        beq .up
.down   dec HFM,x
        dec HFM,x
        jmp .np
.up     inc HFM,x
        inc HFM,x
.np     inx
        cpx HFSTORE
        beq .p
        bcc .p
        lda HFTMP+1             ; the square: its column from the bit
        ldx #0
.col    asl
        bcs .got
        inx
        bne .col
.got    ldy HFTMP
        lda HFTMP+4
        beq .d
        lda #16
.d      jmp DrawCell

; ---------------------------------------------------------------- the dice
; HfRoll: A = the next roll, eight steps of Nearly English's dice. Changes X.
        SUBROUTINE
HfRoll  ldx #8
.b      lsr HFRNG+1
        ror HFRNG
        bcc .n
        lda HFRNG+1
        eor #$B4
        sta HFRNG+1
.n      dex
        bne .b
        lda HFRNG
        rts

HfNoiseT .byte 13, 26, 51, 77

; ---------------------------------------------------------------- the controls
; Running: the stick moves the cursor a cell a push; a tap of fire turns
; that cell over, and the network goes on settling; fire held two thirds
; of a second pauses. Paused: left, right choose a knob; up, down change
; it; fire goes on. RESET: the next taught picture, damaged.
        SUBROUTINE
HfInput lda HFJOB
        cmp #FJ_RUN
        bne .nocur
        lda HFCX                ; the cursor, once the cells are drawn
        asl
        asl
        asl
        adc #3
        pha
        lda HFCY
        asl
        asl
        asl
        adc #3
        tay
        pla
        jsr SetCursor
        lda frame               ; the text, every fourth frame while settling
        and #3
        bne .ctl
        lda HFQ
        cmp #64
        bcs .ctl
        lda #$26
        ora HFDIRTY
        sta HFDIRTY
        bne .ctl
.nocur  lda #$FF
        sta cur
.ctl    lda btnNew
        lsr
        bcc .nr
        lda HFJOB
        cmp #FJ_RUN
        bne .nr
        jmp HfShow
.nr     lda btnNew              ; fire
        bpl .held
        ldx #1
        lda HFGO
        bne .down
        stx HFGO                ; paused: go on
        ldx #$FF
.down   stx HFHOLD
        rts
.held   lda btn
        bpl .up
        lda HFHOLD              ; down: long enough, and it pauses
        beq .stick
        cmp #$FF
        beq .stick
        inc HFHOLD
        cmp #HF_HOLD-1
        bcc .stick
        lda #0
        sta HFGO
        lda #$FF
        sta HFHOLD
        rts
.up     lda HFHOLD              ; let go: a tap turns the cell over
        ldx #0
        stx HFHOLD
        tax
        beq .stick
        inx
        beq .stick
        jmp HfHarm
.stick  lda HFGO
        beq .knobs
        lda joyNew              ; running: the cursor, a cell a push
        and #$F0
        beq .x
        ldx HFCX
        ldy HFCY
        lda joyNew
        bpl .nri
        cpx #7
        beq .nri
        inx
.nri    bit joyNew
        bvc .nle
        cpx #0
        beq .nle
        dex
.nle    lda joyNew
        and #$20
        beq .ndn
        cpy #7
        beq .ndn
        iny
.ndn    lda joyNew
        and #$10
        beq .nup
        cpy #0
        beq .nup
        dey
.nup    stx HFCX
        sty HFCY
.x      rts
.knobs  lda joyNew
        and #$C0
        beq .nk
        ldx HFKNOB
        and #$80
        beq .left
        inx
        cpx #3
        bne .k
        ldx #0
        beq .k
.left   dex
        bpl .k
        ldx #2
.k      stx HFKNOB
        lda HFDIRTY
        ora #$18
        sta HFDIRTY
.nk     lda joyNew
        and #$30
        beq .x
        ldx HFKNOB
        and #$10
        bne .upk
        lda HFKV,x
        beq .x
        dec HFKV,x
        jmp .changed
.upk    lda HFKV,x
        cmp HfKMax,x
        beq .x
        inc HFKV,x
.changed
        lda HFDIRTY
        ora #$18
        sta HFDIRTY
        cpx #0
        bne .x
        lda HFSHOWN             ; STORED: the pictures again
        cmp HFSTORE
        bcc .p
        beq .p
        lda #0
        sta HFSHOWN
.p      jmp HfPanel

HfKMax  .byte 15, 3, 1

; HfHarm: the cell under the cursor turned over.
        SUBROUTINE
HfHarm  lda HFJOB
        cmp #FJ_RUN
        bne .x
        lda HFCY
        sta HFTMP
        ldx HFCX
        lda HfMask,x
        sta HFTMP+1
        jsr HfFlip
        lda #0
        sta HFQ
        lda #$26
        ora HFDIRTY
        sta HFDIRTY
.x      rts

; The small pictures' places: three across, six down.
HfTX    .byte 65, 75, 85, 65, 75, 85, 65, 75, 85, 65, 75, 85, 65, 75, 85, 65
HfTY    .byte 1, 1, 1, 11, 11, 11, 21, 21, 21, 31, 31, 31, 41, 41, 41, 51

        include "hopfield_tables.inc"
