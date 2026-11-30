; Mandelbrot: the set, a dot at a time, in 16-bit numbers with 12 bits after
; the point; and two shortcuts, each a knob, that draw the same picture for
; fewer multiplies.
; docs/rooms/mandelbrot.md is the specification; sims/mandel_model.py the
; model this must match dot for dot and multiply for multiply.
;
; A dot is c. z starts at c, and is squared and added to c, over and over:
;   x' = x*x - y*y + cx,  y' = 2*x*y + cy
; If x*x + y*y passes 4 the dot has got away. If it lasts LIMIT times it is
; taken to be in the set. Each time is three multiplies, and each multiply is
; a unit of work, so a dot's working is spread over many units.

MB_ONE  = 4096

; Where a dot's working has got to.
MS_NEW  = 0                     ; a new dot
MS_K1   = 1                     ; KNOWN: cy squared
MS_K2   = 2                     ; the circle: (cx + 1) squared
MS_K3   = 3                     ; the heart: (cx - 1/4) squared
MS_K4   = 4                     ; and its test
MS_I1   = 5                     ; a time: x squared
MS_I2   = 6                     ; y squared, and has it got away?
MS_I3   = 7                     ; x times y, and the new x and y
MS_PLOT = 8                     ; draw the dot, and on to the next
MS_DONE = 9                     ; the picture is finished
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
MbNeed  .byte 4, 11, 11, 11, 12, 11, 11, 13, 18, 0
MB_CLEAR_T = 17
MbTNeed .byte 36, 13, TEXT_TICKS, TEXT_TICKS, TEXT_TICKS       ; by piece of text

; ---------------------------------------------------------------- start
        SUBROUTINE
MbInit  lda #0
        sta MBROOM
        sta MBDIRTY
        sta MBKNOB
        sta MBVIEW
        sta MBFINE
        sta MBKNOWN
        sta MBMIRR
        sta MBBAND
        sta MBJOB
        sta MBRUN
        sta MBHOLD
        lda #1
        sta MBLIMK
        lda #$FF
        sta cur
        rts

; MbView: the view VIEW has, not zoomed, with the cursor in the middle.
        SUBROUTINE
MbView  lda MBVIEW              ; six bytes a view
        asl
        adc MBVIEW
        asl
        tax
        ldy #0
.c      lda MbViews,x
        sta MBVX0,y
        inx
        iny
        cpy #6
        bne .c
        lda #0
        sta MBZ
MbMiddle
        lda #48
        sta MBCC
        lda #32
        sta MBCR
; MbStart: the picture from nothing, with the view and the knobs as they are.
MbStart lda MBVX0               ; the first column's place, the first row's, the steps
        sta MBX0
        lda MBVX0+1
        sta MBX0+1
        lda MBVY0
        sta MBCY
        lda MBVY0+1
        sta MBCY+1
        lda MBVSX
        sta MBDX
        lda MBVSY
        sta MBDY
        lda #0
        sta MBDX+1
        sta MBDY+1
        lda MBFINE
        bne .fine
        clc                     ; blocks: worked out at their middles, half a step in,
        lda MBDX
        lsr
        adc MBX0
        sta MBX0
        bcc .hx
        inc MBX0+1
.hx     lda MBDY
        lsr
        clc
        adc MBCY
        sta MBCY
        bcc .hy
        inc MBCY+1
.hy     asl MBDX                ; and two steps apart
        rol MBDX+1
        asl MBDY
        rol MBDY+1
.fine   lda MBVSY               ; mirrored only if the view is the same above and below:
        sta MBT                 ; 2 y0 + 63 step down = 0
        lda #0
        sta MBT+1
        ldx #6
.s64    asl MBT
        rol MBT+1
        dex
        bne .s64
        sec
        lda MBT
        sbc MBVSY
        sta MBT
        bcs .s63
        dec MBT+1
.s63    lda MBVY0
        asl
        tax
        lda MBVY0+1
        rol
        tay
        clc
        txa
        adc MBT
        sta MBT
        tya
        adc MBT+1
        ora MBT
        beq .sym
        lda #0
        beq .mir
.sym    lda MBMIRR
.mir    sta MBMIRON
        lda #64
        ldy MBMIRON
        beq .end
        lda #32
.end    sta MBEND
        lda MBX0
        sta MBCX
        lda MBX0+1
        sta MBCX+1
        lda #0
        sta MBCOL
        sta MBROW
        sta MBST
        sta MBMUL
        sta MBMUL+1
        sta MBMUL+2
        sta MBFR
        sta MBSEC
        sta MBSEC+1
        lda #1                  ; (drawing, or paused, as it was)
        sta MBJOB
        lda #12
        sta MBK
        lda MBDIRTY
        ora #$1B
        sta MBDIRTY
MbCursor
        lda MBCC
        ldy MBCR
        jmp SetCursor

; The views: the first column's and the first row's place, the step across
; and down.
MbViews .byte <(-9216), >(-9216), <(-4662), >(-4662), 128, 148     ; WHOLE
        .byte <(-3712), >(-3712), <(-1218), >(-1218), 12, 14       ; SEAHORSE
        .byte <928, >928, <(-448), >(-448), 8, 10                  ; ELEPHANT
        .byte <(-7456), >(-7456), <(-315), >(-315), 6, 10          ; MINI

; MbZoom: twice as close, centred on the cursor's dot. The step across
; halves and the step down is 37/32 of it, rounded. At a step of 1 it gets
; no closer, and only moves to the dot. sims/mandel_model.py, zoom().
        SUBROUTINE
MbZoom  lda MBVSX               ; the cursor's dot: x0 + column * step
        sta mw
        lda #0
        sta mw+1
        lda MBCC
        sta mb
        jsr MulQS
        clc
        lda MBVX0
        adc r0
        sta MBVX0
        lda MBVX0+1
        adc r1
        sta MBVX0+1
        lda MBVSY               ; and y0 + row * step
        sta mw
        lda MBCR
        sta mb
        jsr MulQS
        clc
        lda MBVY0
        adc r0
        sta MBVY0
        lda MBVY0+1
        adc r1
        sta MBVY0+1
        lda MBVSX               ; the new steps
        cmp #2
        bcc .same
        lsr
        sta MBVSX
        inc MBZ
        sta mw
        lda #37
        sta mb
        jsr MulQS
        clc
        lda r0
        adc #16
        sta r0
        lda r1
        adc #0
        ldx #5
.s      lsr
        ror r0
        dex
        bne .s
        lda r0
        sta MBVSY
.same   lda MBVSX               ; the dot to the middle: x0 = it - 48 steps,
        sta mw
        lda #48
        sta mb
        jsr MulQS
        sec
        lda MBVX0
        sbc r0
        sta MBVX0
        lda MBVX0+1
        sbc r1
        sta MBVX0+1
        lda MBVSY               ; y0 = it - 32 steps
        sta mw
        lda #32
        sta mb
        jsr MulQS
        sec
        lda MBVY0
        sbc r0
        sta MBVY0
        lda MBVY0+1
        sbc r1
        sta MBVY0+1
        jmp MbMiddle

; ---------------------------------------------------------------- each frame
        SUBROUTINE
MbWork  ldx MBROOM
        bne .room
        cmp #0                  ; the help page: this room draws its own, from strings.inc
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta MBROOM
        sta MBRUN
        lda #$1C
        sta MBDIRTY
        jmp MbView
.help   lda MBDIRTY
        cmp #14
        bcs .hx
        TIME_LEFT TEXT_TICKS
        bcs .hgo
.hx     rts
.hgo    lda MBDIRTY
        lsr
        tax
        lda MbHRow,x
        sta trow
        lda #0
        bcc .hc
        lda #12
.hc     sta tcol
        lda MBDIRTY
        clc
        adc #ST_MB+22
        tax
        jsr DataStr
        inc MBDIRTY
        jmp .help
.room   cmp #0
        bne .sched
        jsr MbInput
.sched  lda MBJOB               ; clearing comes first
        beq .text
        TIME_LEFT MB_CLEAR_T
        bcc .out
        dec MBK
        ldx MBK
        bne .col
        lda #0
        sta MBJOB
.col    jsr ClearCol
        jmp .sched
.text   lda MBDIRTY
        beq .dot
        ldx #0
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda INTIM
        bmi .out
        cmp MbTNeed,x
        bcc .out
        jsr MbText
        jmp .sched
.dot    lda MBRUN
        beq .out
        ldx MBST
        cpx #MS_DONE
        beq .out
        lda INTIM
        bmi .out
        cmp MbNeed,x
        bcc .out
        jsr MbStep
        jmp .sched
.out    rts

MbHRow  .byte 0, 16, 24, 32, 48, 56, 72

; ---------------------------------------------------------------- the controls
; Drawing: the stick moves the cursor; a tap of fire zooms in on it; fire
; held two thirds of a second pauses. Paused: left, right choose a knob; up,
; down change it, and the picture starts again; fire goes on. RESET: the
; view VIEW has, not zoomed.
MB_HOLD = 40
        SUBROUTINE
MbInput lda MBRUN               ; the clock, while it is drawing
        beq .ctl
        lda MBST
        cmp #MS_DONE
        beq .ctl
        inc MBFR
        lda MBFR
        cmp #60
        bcc .ctl
        lda #0
        sta MBFR
        sed
        clc
        lda MBSEC
        adc #1
        sta MBSEC
        lda MBSEC+1
        adc #0
        sta MBSEC+1
        cld
        lda MBDIRTY
        ora #$03
        sta MBDIRTY
.ctl    lda btnNew
        lsr
        bcc .nr
        jmp MbView
.nr     lda btnNew              ; fire
        bpl .held
        ldx #1
        lda MBRUN
        bne .down
        stx MBRUN               ; paused: go on
        ldx #$FF
.down   stx MBHOLD
        jmp .stick
.held   lda btn
        bpl .up
        lda MBHOLD              ; down: long enough, and it pauses
        beq .stick
        cmp #$FF
        beq .stick
        inc MBHOLD
        cmp #MB_HOLD-1
        bcc .stick
        lda #0
        sta MBRUN
        lda #$FF
        sta MBHOLD
        bne .stick
.up     lda MBHOLD              ; let go: a tap zooms
        ldx #0
        stx MBHOLD
        tax
        beq .stick
        inx
        beq .stick
        jmp MbZoom
.stick  lda MBRUN
        beq .knobs
        lda joy                 ; drawing: the stick moves the cursor, a dot a frame
        and #$F0
        bne .move
        rts
.move   bpl .nright
        ldx MBCC
        cpx #95
        bcs .nright
        inc MBCC
.nright bit joy
        bvc .nleft
        ldx MBCC
        beq .nleft
        dec MBCC
.nleft  lda joy
        and #$20
        beq .ndown
        ldx MBCR
        cpx #63
        bcs .ndown
        inc MBCR
.ndown  lda joy
        and #$10
        beq .nup
        ldx MBCR
        beq .nup
        dec MBCR
.nup    jmp MbCursor
.knobs  lda joyNew
        and #$C0
        beq .nk
        ldx MBKNOB
        and #$80
        beq .left
        inx
        cpx #6
        bne .k
        ldx #0
        beq .k
.left   dex
        bpl .k
        ldx #5
.k      stx MBKNOB
        lda MBDIRTY
        ora #$18
        sta MBDIRTY
.nk     lda joyNew
        and #$30
        beq .x
        ldx MBKNOB
        bne .ud
        ldy MBZ                 ; VIEW, zoomed: first out to the view
        beq .ud
        jmp MbView
.ud     and #$10
        bne .upk
        lda MBKV,x
        beq .x
        dec MBKV,x
        jmp .changed
.upk    lda MBKV,x
        cmp MbMax,x
        beq .x
        inc MBKV,x
.changed
        lda MBKNOB              ; the picture starts again, still paused
        bne .again
        jmp MbView
.again  jmp MbStart
.x      rts

; ---------------------------------------------------------------- a dot
        SUBROUTINE
MbStep  lda MbStepHi,x
        pha
        lda MbStepLo,x
        pha
        rts

MbStepLo .byte <(MbNew-1), <(MbK1-1), <(MbK2-1), <(MbK3-1), <(MbK4-1), <(MbI1-1), <(MbI2-1), <(MbI3-1), <(MbPlot-1)
MbStepHi .byte >(MbNew-1), >(MbK1-1), >(MbK2-1), >(MbK3-1), >(MbK4-1), >(MbI1-1), >(MbI2-1), >(MbI3-1), >(MbPlot-1)
MbLimits .byte 8, 16, 32

; A new dot. With KNOWN, and the dot near the set's two big shapes, they are
; tried first.
        SUBROUTINE
MbNew   lda #0
        sta MBN
        lda MBKNOWN
        beq MbGo
        lda MBCX+1              ; near: -5120 <= cx < 1536,
        sec
        sbc #$EC
        cmp #$1A
        bcs MbGo
        lda MBCY+1              ; and -2816 <= cy < 2816
        sec
        sbc #$F5
        cmp #$16
        bcs MbGo
        lda #MS_K1
        sta MBST
        rts
; MbGo: z = c, and the tries begin.
MbGo    lda MBCX
        sta MBX
        lda MBCX+1
        sta MBX+1
        lda MBCY
        sta MBY
        lda MBCY+1
        sta MBY+1
        lda #MS_I1
        sta MBST
        rts

; KNOWN, a multiply a unit. The circle to the left: (cx + 1)^2 + cy^2 < 1/16.
; The heart: with xq = cx - 1/4 and q = xq^2 + cy^2, q * (q + xq) < cy^2 / 4.
; Each with a little to spare, so that no dot is called in that is not.
        SUBROUTINE
MbK1    ldx #MBCY
        jsr MbSq
        lda MBPR+1
        sta MBY2
        lda MBPR+2
        sta MBY2+1
        inc MBST
        rts
MbK2    clc
        lda MBCX
        sta MBX
        lda MBCX+1
        adc #>MB_ONE
        sta MBX+1
        ldx #MBX
        jsr MbSq
        clc
        lda MBPR+1
        adc MBY2
        tax
        lda MBPR+2
        adc MBY2+1
        bne .no
        cpx #250
        bcc MbIn
.no     inc MBST
        rts
MbK3    sec
        lda MBCX
        sta MBX
        lda MBCX+1
        sbc #>(MB_ONE/4)
        sta MBX+1               ; xq
        ldx #MBX
        jsr MbSq
        clc
        lda MBPR+1
        adc MBY2
        sta MBX2
        lda MBPR+2
        adc MBY2+1
        sta MBX2+1              ; q
        inc MBST
        rts
MbK4    clc                     ; q + xq
        lda MBX2
        adc MBX
        sta MBY
        lda MBX2+1
        adc MBX+1
        sta MBY+1
        lda #0
        sta MBSG
        ldx #MBY
        jsr MbMag
        lda mw
        sta MBT
        lda mw+1
        sta MBT+1
        ldx #MBX2
        jsr MbMag
        jsr MbMulU
        lda MBY2+1              ; cy^2 / 4 - 4
        lsr
        sta MBT+1
        lda MBY2
        ror
        lsr MBT+1
        ror
        sec
        sbc #4
        sta MBT
        bcs .c
        dec MBT+1
.c      sec                     ; the product less that: below nought, and the dot is in
        lda MBPR+1
        sbc MBT
        lda MBPR+2
        sbc MBT+1
        bmi MbIn
        jmp MbGo
; MbIn: the dot is in the set.
MbIn    ldx MBLIMK
        lda MbLimits,x
        sta MBN
        lda #MS_PLOT
        sta MBST
        rts

; A time round, a multiply a unit.
        SUBROUTINE
MbI1    lda MBX+1               ; a number of 4 or more cannot be squared: the dot has got away
        clc
        adc #$3F
        cmp #$7F
        bcs MbOut
        lda MBY+1
        clc
        adc #$3F
        cmp #$7F
        bcs MbOut
        ldx #MBX
        jsr MbSq
        lda MBPR+1
        sta MBX2
        lda MBPR+2
        sta MBX2+1
        inc MBST
        rts
MbI2    ldx #MBY
        jsr MbSq
        lda MBPR+1
        sta MBY2
        lda MBPR+2
        sta MBY2+1
        clc                     ; x^2 + y^2 over 4?
        lda MBX2
        adc MBY2
        tax
        lda MBX2+1
        adc MBY2+1
        bcs MbOut
        cmp #>(4*MB_ONE)
        bcc .in
        bne MbOut
        cpx #0
        bne MbOut
.in     inc MBST
        rts
; MbOut: the dot has got away, after MBN times.
MbOut   lda #MS_PLOT
        sta MBST
        rts
MbI3    lda #0
        sta MBSG
        ldx #MBY
        jsr MbMag
        lda mw
        sta MBT
        lda mw+1
        sta MBT+1
        ldx #MBX
        jsr MbMag
        jsr MbMulU
        asl MBPR+1              ; y = 2 x y + cy
        rol MBPR+2
        clc
        lda MBPR+1
        adc MBCY
        sta MBY
        lda MBPR+2
        adc MBCY+1
        sta MBY+1
        sec                     ; x = x^2 - y^2 + cx
        lda MBX2
        sbc MBY2
        tax
        lda MBX2+1
        sbc MBY2+1
        tay
        clc
        txa
        adc MBCX
        sta MBX
        tya
        adc MBCX+1
        sta MBX+1
        inc MBN
        ldx MBLIMK
        lda MBN
        cmp MbLimits,x
        beq MbOut               ; it lasted: in the set
        lda #MS_I1
        sta MBST
        rts

; MbSq: the number at zero page X, squared. MbMulU: mw times MBT, both
; sizes under 4. The answer, in 4096ths, to MBPR+1 and +2, below nought if
; MBSG bit 0 is set; and one more multiply counted.
        SUBROUTINE
MbSq    lda #0
        sta MBSG
        jsr MbMag
        lda mw
        sta MBT
        lda mw+1
        sta MBT+1
        lda #0
        sta MBSG
MbMulU  lda MBT
        sta mb
        jsr MulQS
        lda r0
        sta MBPR
        lda r1
        sta MBPR+1
        lda r2
        sta MBPR+2
        lda MBT+1
        sta mb
        jsr MulQS
        clc
        lda MBPR+1
        adc r0
        sta MBPR+1
        lda MBPR+2
        adc r1
        sta MBPR+2
        lda r2
        adc #0
        sta MBPR+3
        ldx #4                  ; the low 12 bits dropped
.sh     lsr MBPR+3
        ror MBPR+2
        ror MBPR+1
        dex
        bne .sh
        inc MBMUL
        bne .c
        inc MBMUL+1
        bne .c
        inc MBMUL+2
.c      lda MBSG
        lsr
        bcc .x
        sec
        lda #0
        sbc MBPR+1
        sta MBPR+1
        lda #0
        sbc MBPR+2
        sta MBPR+2
.x      rts

; MbMag: mw = the size of the number at zero page X. Below nought, and MBSG
; is turned over.
        SUBROUTINE
MbMag   lda 1,x
        bmi .neg
        sta mw+1
        lda 0,x
        sta mw
        rts
.neg    sec
        lda #0
        sbc 0,x
        sta mw
        lda #0
        sbc 1,x
        sta mw+1
        inc MBSG
        rts

; Draw the dot, or its block of four, with its mirror if mirroring; and on
; to the next. SHADE at the set: lit if it lasted. Bands: lit if it got away
; after an odd number of times.
        SUBROUTINE
MbPlot  ldx MBLIMK
        lda MBN
        ldy MBBAND
        bne .bands
        cmp MbLimits,x
        beq .lit
        bne .next
.bands  cmp MbLimits,x
        beq .next
        lsr
        bcc .next
.lit    lda MBROW
        jsr .row
        lda MBFINE
        bne .next
        lda MBROW
        clc
        adc #1
        jsr .row
.next   ldx #1                  ; on a dot, or a block
        lda MBFINE
        bne .st
        inx
.st     stx MBK
        clc
        lda MBCX
        adc MBDX
        sta MBCX
        lda MBCX+1
        adc MBDX+1
        sta MBCX+1
        lda MBCOL
        clc
        adc MBK
        sta MBCOL
        cmp #96
        bne .new
        lda #0                  ; the next row
        sta MBCOL
        lda MBX0
        sta MBCX
        lda MBX0+1
        sta MBCX+1
        clc
        lda MBCY
        adc MBDY
        sta MBCY
        lda MBCY+1
        adc MBDY+1
        sta MBCY+1
        lda MBROW
        clc
        adc MBK
        sta MBROW
        cmp MBEND
        bne .new
        lda #MS_DONE            ; the picture is finished
        sta MBST
        lda MBDIRTY
        ora #$03
        sta MBDIRTY
        rts
.new    lda #MS_NEW
        sta MBST
        rts
.row    sta MBT                 ; row A: this column, the next if a block, and the same in the mirror
        ldx MBCOL
        ldy MBT
        jsr Plot
        lda MBFINE
        bne .m
        ldx MBCOL
        inx
        ldy MBT
        jsr Plot
.m      lda MBMIRON
        beq .rx
        lda #63
        sec
        sbc MBT
        sta MBT
        ldx MBCOL
        tay
        jsr Plot
        lda MBFINE
        bne .rx
        ldx MBCOL
        inx
        ldy MBT
        jsr Plot
.rx     rts

; ---------------------------------------------------------------- the text
;   MULTS  31664 SECS  35
;   < DETAIL      LOW > FIRE
; MbText: draw piece X. 0: the multiplies. 1: the seconds. 2: the two
; labels. 3, 4: the knob line.
        SUBROUTINE
MbText  lda MbBit,x
        eor #$FF
        and MBDIRTY
        sta MBDIRTY
        lda #ST_ROW
        cpx #3
        bcc .row
        lda #KN_ROW
.row    sta trow
        txa
        bne .n0
        lda #6                  ; the multiplies: six digits, by taking each power of ten off
        sta tcol
        lda MBMUL
        sta mw
        lda MBMUL+1
        sta mw+1
        lda MBMUL+2
        sta mb
        ldx #0
.dg     ldy #"0"-1
.sub    iny
        sec
        lda mw
        sbc MbPow0,x
        sta mw
        lda mw+1
        sbc MbPow1,x
        sta mw+1
        lda mb
        sbc MbPow2,x
        sta mb
        bcs .sub
        lda mw                  ; one too many: put it back
        adc MbPow0,x
        sta mw
        lda mw+1
        adc MbPow1,x
        sta mw+1
        lda mb
        adc MbPow2,x
        sta mb
        sty MBNUM,x
        inx
        cpx #5
        bne .dg
        lda mw
        ora #"0"
        sta MBNUM+5
        ldx #0                  ; no leading noughts
.z      lda MBNUM,x
        cmp #"0"
        bne .six
        lda #" "
        sta MBNUM,x
        inx
        cpx #5
        bne .z
.six    ldx #6
        bne .zp
.n0     dex
        bne .n1
        lda #18                 ; the seconds: three digits
        sta tcol
        lda MBSEC+1
        and #$0F
        ora #"0"
        sta MBNUM
        lda MBSEC
        lsr
        lsr
        lsr
        lsr
        ora #"0"
        sta MBNUM+1
        lda MBSEC
        and #$0F
        ora #"0"
        sta MBNUM+2
        lda #" "
        sta MBNUM+3
        ldx MBNUM               ; no leading noughts
        cpx #"0"
        bne .four
        sta MBNUM
        ldx MBNUM+1
        cpx #"0"
        bne .four
        sta MBNUM+1
.four   ldx #4
.zp     stx tlen
        lda #MBNUM
        sta tptr
        lda #0
        sta tptr+1
        jmp DrawStr
.n1     dex
        bne .n2
        stx tcol                ; (X is 0) the labels
        ldx #ST_MB
        jsr DataStr
        lda #12
        sta tcol
        ldx #ST_MB+1
        jmp DataStr
.n2     dex
        bne .n3
        stx tcol                ; the knob's name: for VIEW, the view's
        ldx #ST_TREE+8
        jsr DataStr
        ldx MBKNOB
        bne .name
        lda MBZ
        beq .vname
        ldx #ST_MB+36           ; "VIEW ZOOM "
        jmp DataStr
.vname  lda MBVIEW
        clc
        adc #ST_MB+2
        tax
        jmp DataStr
.name   txa
        clc
        adc #ST_MB+9
        tax
        jmp DataStr
.n3     lda #12                 ; its value, and " > FIRE"
        sta tcol
        ldx MBKNOB
        bne .val
        lda MBZ                 ; VIEW, zoomed: how many times
        beq .val
        ora #"0"
        sta MBNUM+3
        lda #" "
        sta MBNUM
        sta MBNUM+1
        sta MBNUM+2
        lda #4
        sta tlen
        lda #MBNUM
        sta tptr
        lda #0
        sta tptr+1
        jsr DrawStr
        ldx #ST_TREE+16
        jmp DataStr
.val    lda MBKV,x
        clc
        adc MbValBase,x
        tax
        jsr DataStr
        ldx #ST_TREE+16
        jmp DataStr

MbBit   .byte 1, 2, 4, 8, 16
MbMax   .byte 3, 1, 2, 1, 1, 1
MbValBase .byte ST_MB+6, ST_MB+15, ST_MB+17, ST_TREE+25, ST_TREE+25, ST_MB+20
MbPow0  .byte <100000, <10000, <1000, <100, <10
MbPow1  .byte >100000, >10000, >1000, >100, >10
MbPow2  .byte 1, 0, 0, 0, 0     ; (100,000 is $0186A0)
