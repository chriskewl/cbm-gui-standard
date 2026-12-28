; GUI Standard test: bars in all four borders, the same Border Gap everywhere
; by Chris Kewl. C64 Ultimate / Ultimate 64 with turbo registers, PAL or NTSC.
; F1 None, F3 Half, F5 Full (3, 7 or 11 pixels between the text and each bar)
; Left: A-Z. Right: scroll bar. Top and bottom: a bar that names the gap.
; The 25 rows of the screen stay where they are.
; Side borders as GUI Demo's border.s; top and bottom: 24 rows from line 248 to 251.
        * = $0801
        !byte $0b, $08, $0a, $00, $9e, $32, $30, $36, $31, $00, $00, $00
SB      = $2000 / 64            ; side sprites: 10 bar, 10 letters
TB      = SB + 20               ; top: 6 each for None, Half, Full
BB      = TB + 18               ; bottom: the same
gap     = $f0                   ; pixels: 0, 4, 8 (and 3 more)
gn      = $f1                   ; 0-2
pp      = $f2
pc      = $f3
yc      = $f4
yv      = $f5
pv      = $f6
bp      = $f7
        * = $080d
        sei
        lda #$7f
        sta $dc0d
        sta $dd0d
        lda $dc0d
        lda $dd0d
        ldx #62                 ; PAL
        ldy #11
        lda $02a6
        bne +
        ldx #64                 ; NTSC
        ldy #13
+       stx $dd04
        sty pp
        lda #0
        sta $dd05
        sta $d01a
        sta $d015
        sta $d017
        sta $d01b
        sta $d01c
        sta $d01d
        sta $d020
        sta $d021
        lda #$35
        sta $01
        lda #<nmi
        sta $fffa
        lda #>nmi
        sta $fffb
        lda #0
        sta $3fff
        ldx #0
-       lda scrd, x
        sta $0400, x
        lda scrd + $100, x
        sta $0500, x
        lda scrd + $200, x
        sta $0600, x
        lda scrd + $2e8, x
        sta $06e8, x
        lda cold, x
        sta $d800, x
        lda cold + $100, x
        sta $d900, x
        lda cold + $200, x
        sta $da00, x
        lda cold + $2e8, x
        sta $dae8, x
        inx
        bne -
        lda #$1b
        sta $d011
        lda #$1c
        sta $d018
        lda #$c8
        sta $d016
        lda #$8f
        sta $d031
; an Ultimate keeps the turbo off for the first 2.6 seconds of a program, and the bars can't be
; timed without it: just the page until the turbo is really on (20 MHz and up, 25 times in a row)
        lda #$ff
        sta $dd06
        sta $dd07
settle  lda #25
        sta yc
again   lda #$19                ; timer B from $FFFF, once
        sta $dd0f
        ldy #0
-       dey                     ; 1280 cycles
        bne -
        sty $dd0f
        lda $dd07
        cmp #$ff
        bne settle
        lda $dd06
        cmp #$ff - 64
        bcc settle
        dec yc
        bne again
        lda #1
        jsr setgap

frame   lda $d011               ; line 9: the bottom bar is done in PAL and NTSC
        bmi frame
        lda $d012
        cmp #9
        bne frame
        lda #0
        sta $d015
        lda #30 - 3             ; the top bar's last line: 50 less the gap (3 and up)
        sec
        sbc gap
        ldx #0
        ldy #0
-       pha
        sta $d001, y
        lda botx, y
        sta $d000, y
        lda #14
        sta $d027, x
        txa
        clc
        adc bp
        sec
        sbc #BB - TB
        sta $07f8, x
        pla
        iny
        iny
        inx
        cpx #6
        bne -
        lda #0
        sta $d010
        lda #$3f
        sta $d015
        jsr keys
        lda #48                 ; the top bar is over: 6 and 7 to the sides
-       cmp $d012
        bne -
        lda #0
        sta $d015
        lda #50
        sta yv
        sta $d00d
        sta $d00f
        lda #SB
        sta pv
        sta $07fe
        lda #SB + 10
        sta $07ff
        lda gap
        clc
        adc #<347
        sta $d00c
        lda #21
        sec
        sbc gap
        sta $d00e
        lda #$40
        sta $d010
        lda bc
        sta $d02d
        lda lc
        sta $d02e
        lda #$c0
        sta $d015
        lda #21
        sta pc
        lda #11
        sta yc
        ldx #0
        lda #50
-       cmp $d012
        bne -
        lda #$11                ; the timer starts with the line
        sta $dd0e
line    lda $dd04
        cmp #48
        bcc line
-       lda $dd04
        cmp #40
        bcs -
        cpx #0
        beq y9
        dec pc
        bne p9
        lda #21
        sta pc
        inc pv
        lda pv
        sta $07fe
        clc
        adc #10
        sta $07ff
p9      dec yc
        bne y9
        lda #21
        sta yc
        ldy yv                  ; (not an 11th one: it would start again in the bottom border)
        cpy #239
        beq y9
        clc
        adc yv
        sta yv
        sta $d00d
        sta $d00f
y9      cpx #198                ; line 248: 24 rows, so the picture never ends
        bne +
        lda #$13
        sta $d011
+       txa                     ; lines 150-155: the bottom bar's sprites, one a line
        sec
        sbc #100
        cmp #6
        bcs +
        tay
        adc bp
        sta $07f8, y
        lda #14
        sta $d027, y
        tya
        asl
        tay
        lda botx, y
        sta $d000, y
        lda gap                 ; its first line: 253 and the gap
        clc
        adc #252
        sta $d001, y
+       cpx #110
        bne +
        lda #$ff
        sta $d015
+
-       lda $dd04
        cmp pp
        bcs -
        lda #$c0
        sta $d016
        lda #$c8
        ldy #37
-       dey
        bne -
        sta $d016
        txa
        and #7
        bne +
        txa
        lsr
        lsr
        lsr
        tay
        lda bc, y
        sta $d02d
        lda lc, y
        sta $d02e
+       inx
        cpx #201
        beq +
        jmp line
+
-       lda $d012               ; past line 251: 25 rows again
        cmp #252
        bcc -
        lda #$1b
        sta $d011
        lda $02a6
        beq +                   ; NTSC: the bar runs on past the frame's end
-       lda $d012               ; PAL: off after it (line 276), or lines 0 and 4 start its sprites again
        cmp #276 - 256
        bne -
        lda #0
        sta $d015
+       jmp frame

keys    lda #$fe
        sta $dc00
        lda $dc01
        ldx #0
        cmp #$ef
        beq +
        inx
        cmp #$df
        beq +
        inx
        cmp #$bf
        beq +
        rts
+       txa
setgap  sta gn
        asl
        asl
        sta gap
        lda gn                  ; its label: 6 sprites each
        asl
        sta bp
        asl
        clc
        adc bp
        adc #BB
        sta bp
        rts
nmi     rti
botx    !byte 112, 0, 136, 0, 160, 0, 184, 0, 208, 0, 232, 0
bc      !binary "bc.bin"
lc      !binary "lc.bin"
        * = $2000
        !binary "spr.bin"
        * = $3000
        !binary "fnt.bin"
        * = $4000
scrd    !binary "scr.bin"
cold    !binary "col.bin"
