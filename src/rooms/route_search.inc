; Every town's search slice: the dice, the towns, their distances, the
; route's length, and the search. Far, in the fixed slice, calls RsGo at
; the slice's start with X = the job (RJ_ in route.inc), for one unit.

        SUBROUTINE
RsGo    lda RsJobHi,x
        pha
        lda RsJobLo,x
        pha
        rts
RsJobLo .byte <(RtMake1-1), <(RtDist-1), <(RtLen-1), 0, 0, 0, <(RtTry-1)
RsJobHi .byte >(RtMake1-1), >(RtDist-1), >(RtLen-1), 0, 0, 0, >(RtTry-1)
RtPairs .byte 20, 54, 104       ; changes to look at, untangling: n (n - 3) / 2

; ---------------------------------------------------------------- the dice
; RtRoll: A = the next roll, 0-255: eight steps of Nearly English's dice.
; Changes X.
        SUBROUTINE
RtRoll  ldx #8
.b      lsr RTRNG+1
        ror RTRNG
        bcc .n
        lda RTRNG+1
        eor #$B4
        sta RTRNG+1
.n      dex
        bne .b
        lda RTRNG
        rts

; RtBelow: A = a whole number from 0 to A - 1: a roll times A, over 256.
        SUBROUTINE
RtBelow sta mb
        jsr RtRoll
        sta mw
        lda #0
        sta mw+1
        jsr MulQS
        lda r1
        rts

; ---------------------------------------------------------------- the towns
; RtMake1: one town at random, kept if it is at least RT_GAP from every town
; so far, across or down.
        SUBROUTINE
RtMake1 lda #96 - 2 * RT_EDGE
        jsr RtBelow
        clc
        adc #RT_EDGE
        sta RTT
        lda #64 - 2 * RT_EDGE
        jsr RtBelow
        clc
        adc #RT_EDGE
        sta RTT+1
        ldy #0
.chk    cpy RTK
        beq .ok
        sty RTNUM
        ldx #1                  ; across
        jsr RamRd
        sec
        sbc RTT
        bcs .p
        eor #$FF
        adc #1
.p      cmp #RT_GAP
        bcs .next
        lda RTNUM               ; down
        clc
        adc #16
        tay
        ldx #1
        jsr RamRd
        sec
        sbc RTT+1
        bcs .q
        eor #$FF
        adc #1
.q      cmp #RT_GAP
        bcc .x                  ; too near: try again next time
.next   ldy RTNUM
        iny
        bne .chk
.ok     lda RTT                 ; keep it
        ldx #1
        jsr RamWr
        lda RTK
        clc
        adc #16
        tay
        lda RTT+1
        ldx #1
        jsr RamWr
        inc RTK
        lda RTK
        cmp RTN
        bne .x
        lda #0                  ; every town: on to their distances
        sta RTCH
        lda #1
        sta RTCH+1
        lda #RJ_DIST
        sta RTJOB
.x      rts

; RtDist: the distance between towns RTCH and RTCH+1, in dots, rounded:
; the square root of across squared plus down squared.
        SUBROUTINE
RtDist  ldy RTCH
        ldx #1
        jsr RamRd
        sta RTT
        ldy RTCH+1
        ldx #1
        jsr RamRd
        sec
        sbc RTT
        bcs .x
        eor #$FF
        adc #1
.x      tay
        lda RtSqLo,y
        sta RTG
        lda RtSqHi,y
        sta RTG+1
        lda RTCH
        clc
        adc #16
        tay
        ldx #1
        jsr RamRd
        sta RTT
        lda RTCH+1
        clc
        adc #16
        tay
        ldx #1
        jsr RamRd
        sec
        sbc RTT
        bcs .y
        eor #$FF
        adc #1
.y      tay
        clc
        lda RtSqLo,y
        adc RTG
        sta RTG
        lda RtSqHi,y
        adc RTG+1
        sta RTG+1               ; s, the distance squared
        lda #0                  ; r: the most whose square is not over s, a bit at a time
        sta RTT
        lda #64
        sta RTT+1
.bs     lda RTT
        clc
        adc RTT+1
        tay
        lda RtSqHi,y
        cmp RTG+1
        bcc .take
        bne .no
        lda RtSqLo,y
        cmp RTG
        beq .take
        bcs .no
.take   sty RTT
.no     lsr RTT+1
        bne .bs
        ldy RTT                 ; rounded: up if s - r^2 is over r
        sec
        lda RTG
        sbc RtSqLo,y
        tax
        lda RTG+1
        sbc RtSqHi,y
        bne .up
        cpx RTT
        beq .keep
        bcc .keep
.up     inc RTT
.keep   lda RTCH                ; d(p, q) and d(q, p)
        asl
        asl
        asl
        asl
        ora RTCH+1
        tay
        lda RTT
        ldx #0
        jsr RamWr
        lda RTCH+1
        asl
        asl
        asl
        asl
        ora RTCH
        tay
        lda RTT
        ldx #0
        jsr RamWr
        inc RTCH+1              ; the next pair
        lda RTCH+1
        cmp RTN
        bne .x2
        inc RTCH
        lda RTCH
        clc
        adc #1
        sta RTCH+1
        cmp RTN
        bne .x2
        lda #0
        sta RTK
        lda #RJ_LEN
        sta RTJOB
.x2     rts

; RtLen: the route's length, road by road.
        SUBROUTINE
RtLen   lda #0
        sta RTLEN
        sta RTLEN+1
.k      ldx RTK
        lda RTR,x
        inx
        cpx RTN
        bne .w
        ldx #0
.w      ldy RTR,x
        jsr RtD
        clc
        adc RTLEN
        sta RTLEN
        bcc .c
        inc RTLEN+1
.c      inc RTK
        lda RTK
        cmp RTN
        bne .k
        lda #12
        sta RTK
        lda #RJ_CLEAR
        sta RTJOB
        lda RTDIRTY
        ora #$01
        sta RTDIRTY
        rts

; RtD: A = d(A, Y), the distance between two towns. Changes X and Y.
        SUBROUTINE
RtD     asl
        asl
        asl
        asl
        sty RTT+1
        ora RTT+1
        tay
        ldx #0
        jmp RamRd

; ---------------------------------------------------------------- the search
; RtTry: one change tried. Untangling: the next in turn, made if it shortens
; the route. Cooling: one at random, made if it shortens the route, or by
; the dice now and then if not.
        SUBROUTINE
RtTry   lda RTTRY+1             ; tries + 1, in decimal, stopping at 9999
        cmp #$99
        bne .inc
        lda RTTRY
        cmp #$99
        beq .cnt
.inc    sed
        clc
        lda RTTRY
        adc #1
        sta RTTRY
        lda RTTRY+1
        adc #0
        sta RTTRY+1
        cld
.cnt    lda RTSTAGE
        cmp #RT_STAGES
        bcc .cool
        ldx RTI                 ; untangling
        ldy RTJ
        jsr RtGain
        lda RTG+1
        bpl .worse
        jsr RtMake
        lda #0
        sta RTQUIET
        beq .adv
.worse  inc RTQUIET
        ldx RTTOWN
        lda RtPairs,x
        cmp RTQUIET
        bne .adv
        lda #1                  ; a whole round, and nothing shortens it: done
        sta RTDONE
        lda RTDIRTY
        ora #$07
        sta RTDIRTY
.adv    inc RTJ                 ; the next change: j to n - 1, or n - 2 when i is 0
        ldx RTN
        lda RTI
        bne .full
        dex
.full   cpx RTJ
        bne .x
        inc RTI
        lda RTI
        clc
        adc #2
        sta RTJ
        lda RTN
        sec
        sbc #2
        cmp RTI
        bne .x
        lda #0
        sta RTI
        lda #2
        sta RTJ
.x      rts

.cool   lda RTN                 ; i at random from 0 to n - 2,
        sec
        sbc #1
        jsr RtBelow
        sta RTI
        lda RTN                 ; j 2 to n - 2 places on, going round
        sec
        sbc #3
        jsr RtBelow
        clc
        adc #2
        clc
        adc RTI
        sta RTJ
        cmp RTN
        bcc .inr
        sbc RTN                 ; past the end: the same change, the other way about
        ldx RTI
        sta RTI
        stx RTJ
.inr    lda RTJ                 ; not two roads that meet
        sec
        sbc RTI
        cmp #2
        bcc .stage
        lda RTI
        bne .okk
        ldx RTN
        dex
        cpx RTJ
        beq .stage
.okk    ldx RTI
        ldy RTJ
        jsr RtGain
        lda RTG+1
        bmi .make
        lda RTG                 ; longer by g: made with chance EXP[g K / 4]
        sta mw
        lda #0
        sta mw+1
        ldx RTSTAGE
        lda RtCool,x
        sta mb
        jsr MulQS
        lsr r1
        ror r0
        lsr r1
        ror r0
        lda r1
        beq .lo
        lda #255
        bne .e
.lo     lda r0
.e      tax
        lda RtExp,x
        sta RTT
        jsr RtRoll
        cmp RTT
        bcs .stage
.make   jsr RtMake
.stage  dec RTLEFT              ; 256 tries a stage
        bne .x2
        inc RTSTAGE
        lda RTSTAGE
        cmp #RT_STAGES
        bne .x2
        jmp RtTangle            ; cooled: untangle from the first change
.x2     rts

RtCool  .byte 8, 10, 12, 16, 20, 24, 32, 48, 64

; RtGain: the change that reverses the route from place X + 1 to place Y.
; RTCH = its towns a, b, c, e; RTG = d(a,c) + d(b,e) - d(a,b) - d(c,e),
; how much longer it makes the route.
        SUBROUTINE
RtGain  lda RTR,x
        sta RTCH
        lda RTR+1,x
        sta RTCH+1
        lda RTR,y
        sta RTCH+2
        iny
        cpy RTN
        bne .e
        ldy #0
.e      lda RTR,y
        sta RTCH+3
        lda RTCH
        ldy RTCH+2
        jsr RtD
        sta RTG
        lda #0
        sta RTG+1
        lda RTCH+1
        ldy RTCH+3
        jsr RtD
        clc
        adc RTG
        sta RTG
        bcc .1
        inc RTG+1
.1      lda RTCH
        ldy RTCH+1
        jsr RtD
        sta RTT
        sec
        lda RTG
        sbc RTT
        sta RTG
        bcs .2
        dec RTG+1
.2      lda RTCH+2
        ldy RTCH+3
        jsr RtD
        sta RTT
        sec
        lda RTG
        sbc RTT
        sta RTG
        bcs .3
        dec RTG+1
.3      rts

; RtMake: make the change: reverse the route from place RTI + 1 to RTJ, and
; draw it.
        SUBROUTINE
RtMake  clc
        lda RTLEN
        adc RTG
        sta RTLEN
        lda RTLEN+1
        adc RTG+1
        sta RTLEN+1
        ldx RTI
        inx
        ldy RTJ
.r      stx RTT
        cpy RTT
        bcc .done
        beq .done
        lda RTR,x
        pha
        lda RTR,y
        sta RTR,x
        pla
        sta RTR,y
        inx
        dey
        jmp .r
.done   lda #RJ_CHANGE
        sta RTJOB
        lda #0
        sta RTK
        sta RTLINE
        lda RTDIRTY
        ora #$01
        sta RTDIRTY
        rts

; Squares, 0 to 127, for the distances.
RtSqLo
RT_I    SET 0
        REPEAT 128
        .byte <(RT_I * RT_I)
RT_I    SET RT_I + 1
        REPEND
RtSqHi
RT_I    SET 0
        REPEAT 128
        .byte >(RT_I * RT_I)
RT_I    SET RT_I + 1
        REPEND

; e^-(i/16) out of 256, held to 255: sims/route_model.py's EXP.
RtExp
        include "route_exp.inc"
