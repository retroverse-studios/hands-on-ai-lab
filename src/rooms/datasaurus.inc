; Datasaurus: thirteen sets of 142 points with the same means, spreads and
; correlation, and nothing else in common. The console adds each set up and
; works the five numbers out, every time.
; docs/rooms/datasaurus.md is the specification; sims/datasaurus_model.py
; the model this must match, sum for sum and dot for dot.
;
; The figures are in five slices of their own, three sets a slice, read
; through FarRd. A set is 142 low bytes of x, 142 high bytes, then y the same.

DS_N    = 142
DS_SETS = 13

DJ_CLEAR = 1                    ; clear the picture: DI columns to go
DJ_ADD   = 2                    ; add a point to the sums and draw it, one a unit
DJ_STAT  = 3                    ; work the numbers out, a step a unit
; Timer ticks each needs: its longest time measured with `make run`, plus 2.
DsNeed  .byte 0, 17, 36, 50

; ---------------------------------------------------------------- start
        SUBROUTINE
DsInit  lda #0
        sta DROOM
        sta DLAB
        sta DNUMD
        sta DJOB
        sta DSET
        lda #$FF
        sta cur
        rts

; DsStart: the chosen set, from nothing: the sums at nought, the numbers
; blank, the picture cleared.
        SUBROUTINE
DsStart ldx #DSXY+4-DSX
        lda #0
.z      sta DSX,x
        dex
        bpl .z
        sta DREADY
        ldx DSET
        lda DsSetLo,x
        sta DBASE
        lda DsSetHi,x
        sta DBASE+1
        lda DsSetSl,x
        sta DSL
        lda #12
        sta DI
        lda #DJ_CLEAR
        sta DJOB
        lda DLAB
        ora #$10                ; the set's name
        sta DLAB
        lda #$1C                ; the numbers under the picture go blank now; the two in it are cleared with it
        sta DNUMD
        rts

; ---------------------------------------------------------------- each frame
        SUBROUTINE
DsWork  ldx DROOM
        bne .room
        cmp #0                  ; the help page
        bne .help
        lda btnNew
        bpl .help
        lda #1                  ; fire: into the room
        sta DROOM
        lda #$3F
        sta DLAB
        jmp DsStart
.help   lda DLAB
        cmp #14
        bcs .out
        TIME_LEFT TEXT_TICKS
        bcc .out
        lda DLAB
        ldx #HELP_DSAUR
        jsr HelpStep
        inc DLAB
        jmp .help
.room   cmp #0
        bne .sched
        jsr DsInput
.sched  lda DLAB                ; text first
        ora DNUMD
        beq .job
        TIME_LEFT TEXT_TICKS
        bcc .out
        jsr DsText
        jmp .sched
.job    ldx DJOB
        beq .out
        lda INTIM
        bmi .out
        cmp DsNeed,x
        bcc .out
        jsr DsUnit
        jmp .sched
.out    rts

; ---------------------------------------------------------------- the controls
; Right, or fire: the next set. Left: the one before. RESET: the first.
        SUBROUTINE
DsInput lda btnNew
        lsr
        bcc .nr
        lda #0
        beq .set
.nr     lda btnNew
        bmi .next
        lda joyNew
        bmi .next
        and #$40
        beq .x
        dec DSET
        bpl .go
        lda #DS_SETS-1
        bne .set
.next   inc DSET
        lda DSET
        cmp #DS_SETS
        bcc .go
        lda #0
.set    sta DSET
.go     jmp DsStart
.x      rts

; ---------------------------------------------------------------- the work
        SUBROUTINE
DsUnit  dex
        beq DsClear
        dex
        beq DsAdd
        jmp DsStat

; Clear the picture's twelve columns, last first.
        SUBROUTINE
DsClear dec DI
        ldx DI
        bne .col
        lda #DJ_ADD             ; (column 0 is this unit's; DI is 0 for the first point)
        sta DJOB
        lda DLAB                ; the labels that were in the picture
        ora #$03
        sta DLAB
        lda DNUMD
        ora #$03
        sta DNUMD
.col    jmp ClearCol

; DsGet: A = byte A (0-3: x low, x high, y low, y high) of point DI.
        SUBROUTINE
DsGet   tax
        clc
        lda DBASE
        adc DsFldLo,x
        sta mw
        lda DBASE+1
        adc DsFldHi,x
        sta mw+1
        ldy DI
        ldx DSL
        jmp FarRd

DsFldLo .byte <0, <DS_N, <(2*DS_N), <(3*DS_N)
DsFldHi .byte >0, >DS_N, >(2*DS_N), >(3*DS_N)

; Add point DI to the five sums, and draw it.
        SUBROUTINE
DsAdd   ldx #3
.rd     stx DK
        txa
        jsr DsGet
        ldx DK
        sta DPX,x
        dex
        bpl .rd
        clc                     ; the sum of x
        lda DSX
        adc DPX
        sta DSX
        lda DSX+1
        adc DPX+1
        sta DSX+1
        bcc .sy
        inc DSX+2
.sy     clc                     ; and of y
        lda DSY
        adc DPY
        sta DSY
        lda DSY+1
        adc DPY+1
        sta DSY+1
        bcc .pr
        inc DSY+2
.pr     lda #2                  ; the three products: x by x, y by y, x by y
        sta DK
.k      ldx DK
        ldy DsPA,x
        lda DPX,y
        sta mw
        lda DPX+1,y
        sta mw+1
        ldy DsPB,x
        lda DPX,y               ; by the low byte,
        sta mb
        jsr MulQS
        ldx DK
        lda DsK5,x
        tax
        jsr .add
        ldx DK
        ldy DsPB,x
        lda DPX+1,y             ; and by the high byte, a byte further up the sum
        sta mb
        jsr MulQS
        ldx DK
        lda DsK5,x
        tax
        inx
        jsr .add
        dec DK
        bpl .k
        lda DPX                 ; its dot: column x * 39 / 4096,
        sta mw
        lda DPX+1
        sta mw+1
        lda #39
        sta mb
        jsr MulQS
        jsr .top
        pha
        lda DPY                 ; row 54 less y * 22 / 4096
        sta mw
        lda DPY+1
        sta mw+1
        lda #22
        sta mb
        jsr MulQS
        jsr .top
        eor #$FF
        sec
        adc #54
        tay
        pla
        tax
        jsr Plot
        inc DI
        lda DI
        cmp #DS_N
        bne .x
        lda #0                  ; all added: work the numbers out
        sta DSTEP
        lda #DJ_STAT
        sta DJOB
.x      rts
.add    clc                     ; the product r0 r1 r2 onto the sum at DSXX+X
        lda DSXX,x
        adc r0
        sta DSXX,x
        lda DSXX+1,x
        adc r1
        sta DSXX+1,x
        lda DSXX+2,x
        adc r2
        sta DSXX+2,x
        bcc .ad
        inc DSXX+3,x
        bne .ad
        inc DSXX+4,x
.ad     rts
.top    lda r2                  ; A = the product / 4096
        asl
        asl
        asl
        asl
        sta t0
        lda r1
        lsr
        lsr
        lsr
        lsr
        ora t0
        rts

DsPA    .byte 0, 2, 0           ; which of x and y each product multiplies,
DsPB    .byte 0, 2, 2           ; and by which
DsK5    .byte 0, 5, 10          ; and where its sum is

; ---------------------------------------------------------------- the working out
; Twenty steps, one a unit. With n = 142, and every division rounding down:
;   the mean in tenths is (sum + 710) / 142 / 10
;   q, the sum of squares about the mean, is sum of squares - sum * sum / n
;   the spread in tenths is (root(q / (n - 1)) + 5) / 10
;   c is sum of x * y - sum of x * sum of y / n
;   the correlation in tenths is (10 * |c| + d / 2) / d, d = root(qx) * root(qy)
        SUBROUTINE
DsStat  ldx DSTEP
        inc DSTEP
        lda DsStepHi,x
        pha
        lda DsStepLo,x
        pha
        lda DsStepArg,x
        tax
        rts

DsStepLo .byte <(DsMean-1), <(DsTen-1), <(DsMean-1), <(DsTen-1)
        .byte <(DsSq-1), <(DsByN-1), <(DsQ-1), <(DsRoot5-1), <(DsTen-1)
        .byte <(DsSq-1), <(DsByN-1), <(DsQ-1), <(DsRoot5-1), <(DsTen-1)
        .byte <(DsSq-1), <(DsByN-1), <(DsC-1), <(DsRootY-1), <(DsDen-1), <(DsRatio-1)
DsStepHi .byte >(DsMean-1), >(DsTen-1), >(DsMean-1), >(DsTen-1)
        .byte >(DsSq-1), >(DsByN-1), >(DsQ-1), >(DsRoot5-1), >(DsTen-1)
        .byte >(DsSq-1), >(DsByN-1), >(DsQ-1), >(DsRoot5-1), >(DsTen-1)
        .byte >(DsSq-1), >(DsByN-1), >(DsC-1), >(DsRootY-1), >(DsDen-1), >(DsRatio-1)
DsStepArg .byte 0, 0, 3, 2
        .byte 0, 0, 0, 0, 4
        .byte 1, 0, 5, 0, 6
        .byte 2, 0, 0, 0, 0, 0

; DsMean: the sum at DSX+X, plus 710, over 142.
        SUBROUTINE
DsMean  jsr DsZero
        clc
        lda DSX,x
        adc #<710
        sta DM
        lda DSX+1,x
        adc #>710
        sta DM+1
        lda DSX+2,x
        adc #0
        sta DM+2
DsByN   lda #DS_N
        jmp DsDiv

; DsTen: the number over ten, and that is what is shown: to DMX+X.
DsTen   stx DK
        lda #10
        jsr DsDiv
        ldx DK
        lda DM
        sta DMX,x
        lda DM+1
        sta DMX+1,x
        rts

; DsSq: the number = two of the sums multiplied. X = 0: x by x. 1: y by y. 2: x by y.
        SUBROUTINE
DsSq    ldy DsSqA,x
        lda DSX,y
        sta DN
        lda DSX+1,y
        sta DN+1
        lda DSX+2,y
        sta DN+2
        ldy DsSqB,x
        lda DSX,y
        sta DT
        lda DSX+1,y
        sta DT+1
        lda DSX+2,y
        sta DT+2
        jmp DsMul

DsSqA   .byte 0, 3, 0
DsSqB   .byte 0, 3, 3

; DsQ: q = the sum of squares at DSXX+X less the number; then the number = q / 141.
; DsQ0 does the taking away alone, on five bytes.
        SUBROUTINE
DsQ     jsr DsQ0
        jsr DsFromQ
        lda #DS_N-1
        jmp DsDiv
DsQ0    sec
        ldy #0
.s      lda DSXX,x
        sbc DM,y
        sta DQX,x
        inx
        iny
        tya
        eor #5                  ; (five bytes: the flags from eor leave the carry alone)
        bne .s
        rts

; DsFromQ: the number = the four bytes at DQX+X-5 (X is as DsQ0 left it).
DsFromQ jsr DsZero
        lda DQX-5,x
        sta DM
        lda DQX-4,x
        sta DM+1
        lda DQX-3,x
        sta DM+2
        lda DQX-2,x
        sta DM+3
        rts

; DsRoot5: the number = its square root, plus 5.
        SUBROUTINE
DsRoot5 jsr DsSqrt
        jsr DsZero
        clc
        lda DRT
        adc #5
        sta DM
        lda DRT+1
        adc #0
        sta DM+1
        rts

; DsC: c = the sum of x * y less the number. Below nought, it is turned
; over and marked. Then the first root: of qx.
        SUBROUTINE
DsC     ldx #10
        jsr DsQ0
        ldy #0
        lda DCV+4
        bpl .pos
        ldx #0                  ; nought less c, on five bytes
        sec
.n      lda #0
        sbc DCV,x
        sta DCV,x
        inx
        txa
        eor #5
        bne .n
        iny
.pos    sty DCS
        ldx #5
        jsr DsFromQ
        jsr DsSqrt
        lda DRT
        sta DN
        lda DRT+1
        sta DN+1
        lda #0
        sta DN+2
        rts

; DsRootY: the second root: of qy.
DsRootY ldx #10
        jsr DsFromQ
        jsr DsSqrt
        lda DRT
        sta DT
        lda DRT+1
        sta DT+1
        lda #0
        sta DT+2
        rts

; DsDen: d = the two roots multiplied.
DsDen   jmp DsMul

; DsRatio: 10 * |c| + d / 2, and how many times d goes into it. The numbers
; are ready.
        SUBROUTINE
DsRatio asl DCV                 ; 2c
        rol DCV+1
        rol DCV+2
        rol DCV+3
        ldx #3
.c2     lda DCV,x
        sta DQX,x               ; (qx is done with)
        dex
        bpl .c2
        ldy #2                  ; 8c
.c8     asl DCV
        rol DCV+1
        rol DCV+2
        rol DCV+3
        dey
        bne .c8
        clc                     ; + 2c
        ldx #0
        ldy #4
.a      lda DCV,x
        adc DQX,x
        sta DCV,x
        inx
        dey
        bne .a
        lda DM+3                ; + d / 2
        lsr
        sta DQX+3
        lda DM+2
        ror
        sta DQX+2
        lda DM+1
        ror
        sta DQX+1
        lda DM
        ror
        sta DQX
        clc
        ldx #0
        ldy #4
.h      lda DCV,x
        adc DQX,x
        sta DCV,x
        inx
        dey
        bne .h
        lda #0
        sta DR
.more   lda DCV                 ; take d off while it goes
        cmp DM
        lda DCV+1
        sbc DM+1
        lda DCV+2
        sbc DM+2
        lda DCV+3
        sbc DM+3
        bcc .done
        lda DCV
        sbc DM                  ; (carry is set)
        sta DCV
        lda DCV+1
        sbc DM+1
        sta DCV+1
        lda DCV+2
        sbc DM+2
        sta DCV+2
        lda DCV+3
        sbc DM+3
        sta DCV+3
        inc DR
        lda DR
        cmp #10
        bcc .more
.done   lda #1
        sta DREADY
        lda #$1F
        sta DNUMD
        lda #0
        sta DJOB
        rts

; DsZero: the number = 0. Leaves X and Y alone.
        SUBROUTINE
DsZero  lda #0
        sta DM
        sta DM+1
        sta DM+2
        sta DM+3
        sta DM+4
        sta DM+5
        rts

; DsMul: the number = DN * DT, 24 bits each. DT is used up.
        SUBROUTINE
DsMul   jsr DsZero
        ldy #24
.l      asl DM
        rol DM+1
        rol DM+2
        rol DM+3
        rol DM+4
        rol DM+5
        asl DT
        rol DT+1
        rol DT+2
        bcc .n
        clc
        lda DM
        adc DN
        sta DM
        lda DM+1
        adc DN+1
        sta DM+1
        lda DM+2
        adc DN+2
        sta DM+2
        bcc .n
        inc DM+3
        bne .n
        inc DM+4
        bne .n
        inc DM+5
.n      dey
        bne .l
        rts

; DsDiv: the number = the number / A, rounded down. A may be over 128.
        SUBROUTINE
DsDiv   sta t0
        lda #0
        ldy #48
.l      asl DM
        rol DM+1
        rol DM+2
        rol DM+3
        rol DM+4
        rol DM+5
        rol
        bcs .sub
        cmp t0
        bcc .n
.sub    sbc t0
        inc DM
.n      dey
        bne .l
        rts

; DsSqrt: DRT = the square root, rounded down, of the number's low 32 bits,
; a bit at a time. The number is used up.
        SUBROUTINE
DsSqrt  lda #0
        sta DRT
        sta DRT+1
        sta DRM
        sta DRM+1
        sta DRM+2
        ldy #16
.l      ldx #2                  ; bring down the next two bits
.b      asl DM
        rol DM+1
        rol DM+2
        rol DM+3
        rol DRM
        rol DRM+1
        rol DRM+2
        dex
        bne .b
        asl DRT                 ; root * 2
        rol DRT+1
        lda DRT                 ; the trial: that again * 2, + 1
        asl
        sta r0
        lda DRT+1
        rol
        sta r1
        lda #0
        rol
        sta r2
        inc r0                  ; (the low bit was clear)
        lda DRM
        cmp r0
        lda DRM+1
        sbc r1
        lda DRM+2
        sbc r2
        bcc .n
        lda DRM                 ; it fits: take it off, and the root's low bit is 1
        sbc r0                  ; (carry is set)
        sta DRM
        lda DRM+1
        sbc r1
        sta DRM+1
        lda DRM+2
        sbc r2
        sta DRM+2
        inc DRT
.n      dey
        bne .l
        rts

; ---------------------------------------------------------------- the text
; Six labels and five numbers, one a unit. The strings are in strings.inc.
;   MEAN X 54.3     Y 47.8
;   SD   X 16.8     Y 26.9
;   < DINOSAUR  > R  -0.1
        SUBROUTINE
DsText  ldx #0
        lda DLAB
        beq .nums
.f      lsr
        bcs .lab
        inx
        bne .f
.lab    lda DsBit,x
        eor #$FF
        and DLAB
        sta DLAB
        lda DsLRow,x
        sta trow
        lda DsLCol,x
        sta tcol
        cpx #4
        bne .plain
        ldx #ST_TREE+8          ; "< " and the set's name
        jsr DataStr
        lda DSET
        clc
        adc #ST_DS+5
        tax
        bne .str
.plain  lda DsLStr,x
        tax
.str    jmp DataStr
.nums   lda DNUMD
.g      lsr
        bcs .num
        inx
        bne .g
.num    lda DsBit,x
        eor #$FF
        and DNUMD
        sta DNUMD
        lda DsNRow,x
        sta trow
        lda DsNCol,x
        sta tcol
        lda DREADY
        bne .show
        ldx #ST_DS+4            ; not worked out yet: blank
        bne .str
.show   lda #" "
        sta DCH
        sta DCH+1
        sta DCH+5
        lda #"."
        sta DCH+3
        cpx #4
        beq .r
        txa                     ; a mean or a spread, in tenths: up to 99.9
        asl
        tax
        lda DMX,x
        sta mw
        lda DMX+1,x
        sta mw+1
        ldy #"0"-1              ; the tens, by taking hundreds off
        sec
.h      iny
        lda mw
        sbc #100
        sta mw
        lda mw+1
        sbc #0
        sta mw+1
        bcs .h
        lda mw
        adc #100                ; (carry is clear) put the last one back
        cpy #"0"
        beq .units              ; no leading nought
        sty DCH+1
.units  ldy #"0"-1
        sec
.u      iny
        sbc #10
        bcs .u
        adc #10+"0"             ; (carry is clear)
        sty DCH+2
        sta DCH+4
        bne .draw
.r      lda DCS                 ; the correlation: -0.1
        beq .rp
        lda #"-"
        sta DCH+1
.rp     lda DR
        ldy #"0"
        cmp #10
        bcc .rd
        iny                     ; (1.0, which no set here reaches)
        lda #0
.rd     ora #"0"
        sty DCH+2
        sta DCH+4
.draw   lda #DCH
        sta tptr
        lda #0
        sta tptr+1
        lda #6
        sta tlen
        jmp DrawStr

DsBit   .byte 1, 2, 4, 8, 16, 32
DsLRow  .byte 56, 56, ST_ROW, ST_ROW, KN_ROW, KN_ROW
DsLCol  .byte 0, 12, 0, 12, 0, 12
DsLStr  .byte ST_DS, ST_DS+1, ST_DS+2, ST_DS+1, 0, ST_DS+3
DsNRow  .byte 56, 56, ST_ROW, ST_ROW, KN_ROW
DsNCol  .byte 6, 16, 6, 16, 16

        include "datasaurus_tables.inc"
