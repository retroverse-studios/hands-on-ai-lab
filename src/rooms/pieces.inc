; Word pieces: byte-pair merging, a step a push, on six Atari titles.
; docs/rooms/word-pieces.md is the specification; sims/pieces_model.py the model.
;
; The text is a stream of piece numbers in the rooms' RAM, page 0: letters
; 1 to WP_L, a space 0, a title's end 255. Page 2 keeps each piece's place
; in the text (so its letters can be shown) and its length. A step counts
; every pair, a first piece at a time, keeps the commonest, glues it into a
; new piece from the left, and underlines every piece again.

PJ_INIT  = 0                    ; the letters again, 16 a unit
PJ_COUNT = 1                    ; pairs with first piece WPA, 16 places a unit
PJ_SCAN  = 2                    ; their counts: the commonest so far
PJ_MERGE = 3                    ; the commonest glued, 6 places a unit
PJ_LINES = 4                    ; the underlines, a piece a unit
PJ_IDLE  = 5
WP_TEXT = 30                    ; a step of a line: 27.2 at most, measured
WP_PAGE2 = 2                    ; places at 0 + n, lengths at 32 + n
WP_END  = 255

TkNeed  .byte 35, 23, 14, 29, 19, 0   ; each job's longest, measured, plus 2

        SUBROUTINE
TkInit  lda #0
        sta WPROOM
        sta WPDIRTY
        sta WPDIRTY+1
        sta WPBUILT
        sta WPHOLD
TkAgain lda #PJ_INIT            ; RESET too
        sta WPJOB
        lda #0
        sta WPI
        sta WPK
        rts

        SUBROUTINE
TkWork  ldx WPROOM
        bne .room
        cmp #0
        bne .help
        lda btnNew
        bpl .help
        lda #1
        sta WPROOM
        lda #$FF                ; every line of text
        sta WPDIRTY
        lda #3
        sta WPDIRTY+1
        lda #0
        sta WPBUILT
        jmp TkAgain
.help   lda WPDIRTY             ; the help page, a half line a unit
        cmp #20
        bcs .out
        TIME_LEFT WP_TEXT
        bcc .out
        lda WPDIRTY
        and #$FE
        asl
        asl
        sta trow
        lda WPDIRTY
        and #1
        beq .hc
        lda #12
.hc     sta tcol
        lda WPDIRTY             ; 12 characters from TkHelp + 12 n
        asl
        asl
        sta WPTMP
        asl
        adc WPTMP
        adc #<TkHelp
        sta tptr
        lda #>TkHelp
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jsr DrawStr
        inc WPDIRTY
        jmp .help
.out    rts
.room   cmp #0
        bne .sched
        jsr TkInput
.sched  ldx WPJOB               ; the work first; the text only when idle
        cpx #PJ_IDLE
        beq .text
        lda INTIM
        bmi .out
        cmp TkNeed,x
        bcc .out
        jsr .call
        jmp .sched
.call   lda TkJobHi,x
        pha
        lda TkJobLo,x
        pha
        rts
.text   lda WPDIRTY
        ora WPDIRTY+1
        ora WPBUILT
        beq .out
        TIME_LEFT WP_TEXT
        bcc .out
        jsr TkText
        jmp .sched

TkJobLo .byte <(TkInitS-1), <(TkCount-1), <(TkScan-1), <(TkMerge-1), <(TkLine-1)
TkJobHi .byte >(TkInitS-1), >(TkCount-1), >(TkScan-1), >(TkMerge-1), >(TkLine-1)

; ------------------------------------------------------------ the controls
; Fire: a step. Held, a step each time the last is shown. RESET: the
; letters again.
        SUBROUTINE
TkInput lda btnNew
        lsr
        bcc .nr
        jmp TkAgain
.nr     lda btn
        bmi .held
        lda #0
        sta WPHOLD
        beq .out
.held   lda WPHOLD
        cmp #20
        bcs .h
        inc WPHOLD
        lda btnNew
        bmi .go                 ; a push: a step now
        rts
.h      lda WPDIRTY             ; held: the next once the last is shown
        ora WPDIRTY+1
        ora WPBUILT
        bne .out
.go     lda WPJOB
        cmp #PJ_IDLE
        bne .out
        lda WPDONE
        bne .out
        lda #1                  ; a step: count every pair, first piece 1 first
        sta WPA
        lda #0
        sta WPI
        sta WPBC
        ldx #31
.c      sta WPCNT,x
        dex
        bpl .c
        lda #PJ_COUNT
        sta WPJOB
.out    rts

; ------------------------------------------------------------ the jobs
; TkInitS: 16 of the letters' stream to RAM; then the letters' places and
; lengths, and the underlines.
        SUBROUTINE
TkInitS lda WPK
        bne .names
        lda #16
        sta WPTMP+2
.c      ldy WPI
        cpy #WP_N0
        bne .cp
        inc WPK                 ; the stream done: the letters' places next time
        rts
.cp
        lda TkStart,y
        ldx #0
        jsr RamWr
        inc WPI
        dec WPTMP+2
        bne .c
        rts
.names  ldy #WP_L               ; each letter's place, and length 1
.n      sty WPTMP
        lda TkPos0-1,y
        ldx #WP_PAGE2
        jsr RamWr
        ldy WPTMP
        tya
        clc
        adc #32
        tay
        lda #1
        ldx #WP_PAGE2
        jsr RamWr
        ldy WPTMP
        dey
        bne .n
        lda #WP_N0
        sta WPN
        lda #WP_L+1
        sta WPV
        lda #0
        sta WPSTEP
        sta WPDONE
        sta WPLC                ; no pair glued yet
        lda #$C0                ; the step's four lines
        ora WPDIRTY
        sta WPDIRTY
        lda #3
        ora WPDIRTY+1
        sta WPDIRTY+1
        lda #0
        sta WPBUILT
TkLines0
        lda #0
        sta WPI
        sta WPK
        sta WPCOL
        sta WPPIECES
        sta WPSEEN
        sta WPSEEN+1
        sta WPSEEN+2
        sta WPSEEN+3
        ldx #11
.z      sta WPROW,x
        dex
        bpl .z
        lda #PJ_LINES
        sta WPJOB
        rts

; TkCount: 16 places: each pair whose first is WPA counted by its second.
        SUBROUTINE
TkCount lda WPI
        bne .go
        lda #WP_END             ; no piece before the first
        sta WPPREV
.go     lda #16
        sta WPTMP+2
.c      ldy WPI
        ldx #0
        jsr RamRd
        tax
        lda WPPREV
        cmp WPA
        bne .n
        txa                     ; a real second piece: not a space, not an end
        beq .n
        cmp #WP_END
        beq .n
        inc WPCNT,x
.n      stx WPPREV
        inc WPI
        lda WPI
        cmp WPN
        beq .end
        dec WPTMP+2
        bne .c
        rts
.end    lda #PJ_SCAN
        sta WPJOB
        rts

; TkScan: the counts for WPA: a bigger one is the commonest so far. Then
; the next first piece, or the step decided.
        SUBROUTINE
TkScan  ldx #1
.b      lda WPCNT,x
        cmp WPBC
        beq .n
        bcc .n
        sta WPBC
        stx WPBB
        lda WPA
        sta WPBA
.n      lda #0
        sta WPCNT,x
        inx
        cpx WPV
        bne .b
        inc WPA
        lda WPA
        cmp WPV
        beq .all
        lda #0
        sta WPI
        lda #PJ_COUNT
        sta WPJOB
        rts
.all    lda WPBC                ; found twice or more: glue it
        cmp #2
        bcs .glue
        lda #1                  ; no pair twice: done
        sta WPDONE
        lda #$C0
        ora WPDIRTY
        sta WPDIRTY
        lda #3
        ora WPDIRTY+1
        sta WPDIRTY+1
        lda #PJ_IDLE
        sta WPJOB
        rts
.glue   lda #0
        sta WPI
        sta WPW
        sta WPP
        lda #$FF
        sta WPFIRST
        lda #PJ_MERGE
        sta WPJOB
        rts

; TkMerge: 6 places of the stream: the pair WPBA WPBB as the new piece
; WPV, from the left, the rest copied down.
        SUBROUTINE
TkMerge lda #6
        sta WPTMP+2
.c      lda WPI
        cmp WPN
        beq .end
        tay
        ldx #0
        jsr RamRd
        sta WPTMP
        cmp WPBA
        bne .copy
        ldy WPI                 ; and the next is WPBB?
        iny
        cpy WPN
        beq .copy
        ldx #0
        jsr RamRd
        cmp WPBB
        bne .copy
        lda WPFIRST             ; glued: the first place it is found kept
        cmp #$FF
        bne .f
        lda WPP
        sta WPFIRST
.f      lda WPBA
        jsr TkAdv
        lda WPBB
        jsr TkAdv
        lda WPV
        ldy WPW
        ldx #0
        jsr RamWr
        inc WPI
        inc WPI
        jmp .n
.copy   lda WPTMP
        jsr TkAdv
        lda WPTMP
        ldy WPW
        ldx #0
        jsr RamWr
        inc WPI
.n      inc WPW
        dec WPTMP+2
        bne .c
        rts
.end    lda WPW                 ; the new piece's place and length
        sta WPN
        lda WPFIRST
        ldy WPV
        ldx #WP_PAGE2
        jsr RamWr
        lda WPBA
        jsr TkLen
        sta WPTMP
        lda WPBB
        jsr TkLen
        clc
        adc WPTMP
        pha
        lda WPV
        clc
        adc #32
        tay
        pla
        ldx #WP_PAGE2
        jsr RamWr
        lda WPBA
        sta WPLA
        lda WPBB
        sta WPLB
        lda WPBC
        sta WPLC
        inc WPV
        inc WPSTEP
        lda #$C0                ; the step's lines
        ora WPDIRTY
        sta WPDIRTY
        lda #3
        ora WPDIRTY+1
        sta WPDIRTY+1
        jmp TkLines0

; TkAdv: WPP past piece A: its length on, or to the next line's start at an end.
        SUBROUTINE
TkAdv   cmp #WP_END
        beq .line
        jsr TkLen
        clc
        adc WPP
        sta WPP
        rts
.line   lda WPP
.m      sec
        sbc #24
        bcs .m
        eor #$FF                ; -(p mod 24) - 1 + 24 ... the steps to the next 24
        clc
        adc #1
        adc WPP
        sta WPP
        rts

; TkLen: A = the length of piece A: a space 1, an end 0.
        SUBROUTINE
TkLen   cmp #WP_END
        beq .zero
        cmp #0
        beq .one
        clc
        adc #32
        tay
        ldx #WP_PAGE2
        jmp RamRd
.zero   lda #0
        rts
.one    lda #1
        rts

; TkLine: the next piece of line WPK underlined in WPROW; at the line's
; end, WPROW to the picture, 3 rows under the letters.
        SUBROUTINE
TkLine  ldy WPI
        ldx #0
        jsr RamRd
        inc WPI
        cmp #WP_END
        beq .eol
        sta WPTMP+1
        jsr TkLen
        sta WPTMP
        lda WPTMP+1
        beq .adv                ; a space: no line under it
        inc WPPIECES
        lsr                     ; seen: bit (n & 7) of byte n >> 3
        lsr
        lsr
        tay
        lda WPTMP+1
        and #7
        tax
        lda BitMask,x
        ora WPSEEN,y
        sta WPSEEN,y
        lda WPCOL               ; dots 4 col to 4 (col + len) - 2
        asl
        asl
        sta WPTMP+2
        lda WPCOL
        clc
        adc WPTMP
        asl
        asl
        sec
        sbc #1
        sta WPTMP+1             ; one past the last dot
.d      lda WPTMP+2
        lsr
        lsr
        lsr
        tay
        lda WPTMP+2
        and #7
        tax
        lda BitMask,x
        ora WPROW,y
        sta WPROW,y
        inc WPTMP+2
        lda WPTMP+2
        cmp WPTMP+1
        bne .d
.adv    lda WPCOL
        clc
        adc WPTMP
        sta WPCOL
        rts
.eol    lda WPK                 ; the line's underlines to the picture
        asl
        asl
        asl
        eor #$FF
        sec
        adc #79-6               ; 79 - (8 line + 6)
        tay
        jsr PutRow
        lda #0
        sta WPCOL
        ldx #11
.z      sta WPROW,x
        dex
        bpl .z
        inc WPK
        lda WPK
        cmp #6
        bne .out
        lda #PJ_IDLE
        sta WPJOB
.out    rts

; ------------------------------------------------------------ text
; TkText: a step of the lowest line still to draw: built, then each half.
        SUBROUTINE
TkText  ldx #0
        lda WPDIRTY
        bne .lo
        lda WPDIRTY+1
        ldx #8
.lo     lsr
        bcs .got
        inx
        bne .lo
.got    lda WPBUILT
        bne .draw
        stx WPLN
        inc WPBUILT
        jmp TkBuild
.draw   ldx WPLN
        txa
        asl
        asl
        asl
        sta trow                ; line n at row 8 n
        lda #0
        ldy WPBUILT
        cpy #1
        beq .l
        lda #12
.l      sta tcol
        inc WPBUILT
        cpy #2
        bne TkDraw
        lda #0
        sta WPBUILT
        cpx #8
        bcs .hi
        lda TkBit,x
        eor #$FF
        and WPDIRTY
        sta WPDIRTY
        jmp TkDraw
.hi     lda TkBit-8,x
        eor #$FF
        and WPDIRTY+1
        sta WPDIRTY+1
TkDraw  lda tcol                ; half of WPLINE, at tcol, trow
        clc
        adc #WPLINE
        sta tptr
        lda #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr
TkBit   .byte 1, 2, 4, 8, 16, 32, 64, 128

; TkBuild: line WPLN into WPLINE.
        SUBROUTINE
TkBuild lda #32
        ldx #23
.b      sta WPLINE,x
        dex
        bpl .b
        lda WPLN
        cmp #6
        bcs .info
        asl                     ; a title: 24 characters from TkLines + 24 n
        asl
        asl
        sta WPTMP
        asl
        adc WPTMP
        tax
        ldy #0
.t      lda TkLines,x
        sta WPLINE,y
        inx
        iny
        cpy #24
        bne .t
        rts
.info   bne .l7
        lda WPDONE              ; line 6: the glue, or what is left
        beq .l6
        ldx #PM_DONE
        jmp TkMsg
.l6     lda WPLC
        bne .glued
        ldx #PM_LETTERS
        jmp TkMsg
.glued  ldy #0                  ; A+B = AB
        lda WPLA
        jsr TkName
        lda #'+
        sta WPLINE,y
        iny
        lda WPLB
        jsr TkName
        iny
        lda #'=
        sta WPLINE,y
        iny
        iny
        lda WPLA
        jsr TkName
        lda WPLB
        jmp TkName
.l7     cmp #7
        bne .l8
        lda WPDONE
        bne .out
        lda WPLC
        beq .out
        ldx #PM_FOUND           ; FOUND  3 TIMES
        jsr TkMsg
        lda WPLC
        ldy #7
        ldx #2
        jmp TkNum
.l8     cmp #8
        bne .l9
        ldx #PM_PIECES          ; PIECES  42   KINDS 18
        jsr TkMsg
        lda WPPIECES
        ldy #9
        ldx #3
        jsr TkNum
        lda #0                  ; the kinds: the seen bits, counted
        sta WPTMP
        ldx #3
.k      lda WPSEEN,x
        beq .no
.sh     asl
        bcc .z
        inc WPTMP
.z      ora #0                  ; A's flags again
        bne .sh
.no     dex
        bpl .k
        lda WPTMP
        ldy #20
        ldx #2
        jmp TkNum
.l9     ldx #PM_STEP            ; STEP  7  FIRE: GLUE
        lda WPDONE
        beq .s
        ldx #PM_STEPD
.s      jsr TkMsg
        lda WPSTEP
        ldy #6
        ldx #2
        jmp TkNum
.out    rts

; TkMsg: message X of TkMsgs (an offset) into WPLINE, to its 0.
        SUBROUTINE
TkMsg   ldy #0
.c      lda TkMsgs,x
        beq .out
        sta WPLINE,y
        inx
        iny
        bne .c
.out    rts

; TkName: piece A's letters into WPLINE+Y, from the titles; Y comes back
; past them.
        SUBROUTINE
TkName  sta WPTMP+2
        sty WPTMP+1
        tay
        ldx #WP_PAGE2
        jsr RamRd               ; its place
        sta WPTMP
        lda WPTMP+2
        jsr TkLen
        tax
        ldy WPTMP+1
.c      stx WPTMP+2
        ldx WPTMP
        lda TkLines,x
        sta WPLINE,y
        inc WPTMP
        iny
        ldx WPTMP+2
        dex
        bne .c
        rts

; TkNum: A (0-255) in X characters, the last at WPLINE+Y, spaces before.
        SUBROUTINE
TkNum   sta WPTMP+1
        stx WPTMP
.d      lda WPTMP+1
        ldx #0
.t      cmp #10
        bcc .u
        sbc #10
        inx
        bne .t
.u      ora #'0
        sta WPLINE,y
        stx WPTMP+1
        dey
        dec WPTMP
        beq .out
        lda WPTMP+1
        bne .d
.out    rts

TkMsgs
TkMDone .byte "NO PAIR TWICE: DONE", 0
TkMLet  .byte "LETTERS ONLY", 0
TkMFnd  .byte "FOUND    TIMES", 0
TkMPcs  .byte "PIECES       KINDS", 0
TkMStp  .byte "STEP     FIRE: GLUE", 0
TkMStd  .byte "STEP     RESET: AGAIN", 0
PM_DONE = TkMDone - TkMsgs
PM_LETTERS = TkMLet - TkMsgs
PM_FOUND = TkMFnd - TkMsgs
PM_PIECES = TkMPcs - TkMsgs
PM_STEP = TkMStp - TkMsgs
PM_STEPD = TkMStd - TkMsgs

        include "pieces_tables.inc"
        SUBROUTINE
