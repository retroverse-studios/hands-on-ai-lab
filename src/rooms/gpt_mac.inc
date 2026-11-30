; Tiny GPT: what its slices share. sims/gpt_model.py defines the arithmetic.
;
; The room is seven slices. SL_GPT has the room itself: the text, the
; controls, the embeddings' sums and the dice. Four more each hold some of
; the weights, with the code that multiplies by them: qkv, fc and out (in
; two halves), and proj and head. One has attention. SL_GEMB has the
; embeddings, read through FarRd.
;
; Every slice that multiplies starts the same way: a table of squares over
; four at $F000 (low bytes) and $F100 (high), then its code at $F200, which
; GpFar, in the fixed slice, calls. Its weights fill the slice's end.
;
; A multiply is a signed byte by a signed byte. Both are held as bit 7 the
; sign and the rest the size, 0 to 127, so two sizes add up to 254 at most:
;     a * b = f(a + b) - f(|a - b|),  f(n) = n * n / 4, rounded down.

GSQL    = $F000
GSQH    = $F100
GP_GO   = $F200
GW_QKV  = $F500                 ; 48 rows of 16
GW_PROJ = $F4A0                 ; 16 rows of 16, in head's slice
GW_FF   = $F400                 ; for each j: fc's row j, then out's column j
GW_HEAD = $F5A0                 ; 38 rows of 16
GE_TOK  = $F000                 ; in SL_GEMB: tok's 38 rows of 16,
GE_POS  = $F000 + 38 * 16       ; then pos's 23

GF_T     = 35                  ; timer ticks for a unit of fc or out (rooms/gpt_ff.inc, in two slices)
GF_FIN_T = 36

GP_WIDTH = 23                   ; letters in a title at most
GP_LINES = 6                    ; finished titles on the page
GP_BENCH = 40                   ; the row the title being written is on,
GP_BARS  = 53                   ; and the bottom row of its bars

; Cartridge RAM, bank RAM_ROOM: four pages, each a byte by place first.
; Keys and values for each place, 8 numbers to a place: pages 0 and 1 the
; keys, 2 and 3 the values. Then, from 184:
GR_LOGIT = 184                  ; head's 38 scores: pages 0 (low) and 1 (high)
GR_Q     = 222                  ; page 0: the query, until attention takes it
GR_TITLE = 222                  ; page 1: the title being written
GR_SCORE = 184                  ; attention's scores for the head: pages 2 (low) and 3 (high)
GR_SEEN  = 207                  ; page 2: the weights of the head on show, for its bars
GR_SHARE = 207                  ; page 3: the dice's shares

; The stages of reading one token and choosing the next.
GS_NEW   = 0                    ; a title starts
GS_EMB   = 1                    ; h = the token's embedding and its place's
GS_XV    = 2                    ; and cut to bytes for qkv
GS_QKV   = 3                    ; qkv, a row a unit
GS_QC    = 4                    ; the query out of RAM, for attention
GS_SC    = 5                    ; attention's scores for a head, a place a unit
GS_VAL   = 6                    ; its weighted values, a place a unit
GS_PROJ  = 7                    ; proj, added into h
GS_PREP  = 8                    ; h cut to bytes for fc, and 4h for out to add into
GS_FC    = 9                    ; fc's row j
GS_OUT   = 10                   ; out's column j, times fc's output
GS_FIN   = 11                   ; h, and cut to bytes for head
GS_HEAD  = 12                   ; head: a score for each token, a row a unit
GS_TOP   = 13                   ; the best score
GS_SHARE = 14                   ; each token's share for the dice
GS_ROLL  = 15                   ; the dice
GS_WALK  = 16                   ; the token they land on
GS_ODDS  = 17                   ; the three biggest shares, for the status line
GS_GIVEN = 18                   ; FIRST's letter: no dice
GS_SHOW  = 19                   ; draw it
GS_END   = 20                   ; the title is done

; The multiply's working, in the low bytes of the kit's multiply's table
; pointers, which MulQS sets afresh each time; never their high bytes, which
; the kit sets once, at the start. No unit that uses these calls MulQS in the
; middle of them.
GMA     = pSL                   ; the size of one side
GSG     = pSH                   ; its sign, bit 7
GMW     = pDL                   ; the other's size, then the difference
GDD     = pDH                   ; the product's sign, bit 7; else a byte of working
GD0     = GDIV                  ; division's divisor, three bytes
GD1     = GDIV+1
GD2     = GDIV+2
GQ      = GDIV+3                ; and its quotient

; GMAC2: GACC (2 bytes) += a * b. a: size in GMA, sign in GSG bit 7. b in A,
; sign and size. Uses X; leaves Y.
        MAC GMAC2
        eor GSG
        sta GDD
        and #$7F
        sta GMW
        clc
        adc GMA
        tax                     ; |a| + |b|
        lda GMW
        sec
        sbc GMA
        bcs .d
        eor #$FF
        adc #1
.d      sta GMW                 ; ||b| - |a||
        bit GDD
        bmi .neg
        lda GACC
        clc
        adc GSQL,x
        sta GACC
        lda GACC+1
        adc GSQH,x
        sta GACC+1
        ldx GMW
        lda GACC
        sec
        sbc GSQL,x
        sta GACC
        lda GACC+1
        sbc GSQH,x
        sta GACC+1
        jmp .x
.neg    lda GACC
        sec
        sbc GSQL,x
        sta GACC
        lda GACC+1
        sbc GSQH,x
        sta GACC+1
        ldx GMW
        lda GACC
        clc
        adc GSQL,x
        sta GACC
        lda GACC+1
        adc GSQH,x
        sta GACC+1
.x
        ENDM

; GMAC3: the same into three bytes of GACC.
        MAC GMAC3
        eor GSG
        sta GDD
        and #$7F
        sta GMW
        clc
        adc GMA
        tax
        lda GMW
        sec
        sbc GMA
        bcs .d
        eor #$FF
        adc #1
.d      sta GMW
        bit GDD
        bmi .neg
        lda GACC
        clc
        adc GSQL,x
        sta GACC
        lda GACC+1
        adc GSQH,x
        sta GACC+1
        bcc .a1
        inc GACC+2
.a1     ldx GMW
        lda GACC
        sec
        sbc GSQL,x
        sta GACC
        lda GACC+1
        sbc GSQH,x
        sta GACC+1
        bcs .x
        dec GACC+2
        jmp .x
.neg    lda GACC
        sec
        sbc GSQL,x
        sta GACC
        lda GACC+1
        sbc GSQH,x
        sta GACC+1
        bcs .a2
        dec GACC+2
.a2     ldx GMW
        lda GACC
        clc
        adc GSQL,x
        sta GACC
        lda GACC+1
        adc GSQH,x
        sta GACC+1
        bcc .x
        inc GACC+2
.x
        ENDM

; GMACH: h[Y] += a * b, into the running total's bytes GHL,y and GHH,y.
        MAC GMACH
        eor GSG
        sta GDD
        and #$7F
        sta GMW
        clc
        adc GMA
        tax
        lda GMW
        sec
        sbc GMA
        bcs .d
        eor #$FF
        adc #1
.d      sta GMW
        bit GDD
        bmi .neg
        lda GHL,y
        clc
        adc GSQL,x
        sta GHL,y
        lda GHH,y
        adc GSQH,x
        sta GHH,y
        ldx GMW
        lda GHL,y
        sec
        sbc GSQL,x
        sta GHL,y
        lda GHH,y
        sbc GSQH,x
        sta GHH,y
        jmp .x
.neg    lda GHL,y
        sec
        sbc GSQL,x
        sta GHL,y
        lda GHH,y
        sbc GSQH,x
        sta GHH,y
        ldx GMW
        lda GHL,y
        clc
        adc GSQL,x
        sta GHL,y
        lda GHH,y
        adc GSQH,x
        sta GHH,y
.x
        ENDM

; GROW16: GACC = the sixteen inputs in GXV times the row of weights at
; (GWP). An input of 0 is skipped.
        MAC GROW16
        lda #0
        sta GACC
        sta GACC+1
        ldy #0
.i      lda GXV,y
        asl
        beq .next
        lsr
        sta GMA
        lda GXV,y
        and #$80
        sta GSG
        lda (GWP),y
        GMAC2
.next   iny
        cpy #16
        beq .done
        jmp .i
.done
        ENDM

; GASR: GACC's two bytes shifted down {1} places, rounded down.
        MAC GASR
        ldy #{1}
        lda GACC+1
.s      cmp #$80
        ror
        ror GACC
        dey
        bne .s
        sta GACC+1
        ENDM

; GSMB: A = the 16-bit number at {1} (low) and {2} (high), held to -127 to
; 127, as sign and size.
        MAC GSMB
        lda {2}
        bmi .neg
        bne .big
        lda {1}
        bpl .x
.big    lda #127
        bne .x
.neg    cmp #$FF
        bne .small
        lda {1}
        cmp #$81
        bcc .small
        eor #$FF
        adc #0                  ; (C is set) the size,
        ora #$80                ; and the sign
        bne .x
.small  lda #$FF                ; -127
.x
        ENDM

; GTOXV: GXV = h, each shifted down four places, rounded down, held to
; -127 to 127: a layer's inputs.
        MAC GTOXV
        ldx #15
.o      lda GHL,x
        sta GACC
        lda GHH,x
        ldy #4
.s      cmp #$80
        ror
        ror GACC
        dey
        bne .s
        sta GACC+1
        GSMB GACC, GACC+1
        sta GXV,x
        dex
        bpl .o
        ENDM
