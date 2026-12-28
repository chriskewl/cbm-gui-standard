; a list's scroll bar and A-Z index in the right border (List Edge: In Border), for a fast CPU
; After StrikeTerm Ultimate's side border tests (docs/BARS.md there): $d016 set to 38 columns in the
; microsecond between the two right edges keeps the side borders open for that line, on every line.
; One raster interrupt a frame stays for the whole picture (13 ms) and reads CIA 2's timer A to know
; where it is on the line, so the CPU's speed doesn't matter as long as it is high.
; Sprites 6 (bar) and 7 (letters): 0-2 are fetched right where the bars are, and smear.
; Their pictures sit in the RAM under the I/O chips: $D000-$D4FF, blocks 64-83 of the VIC's bank.
; This is in part 2's slot: bb_off before any other part loads.
        .export _bb_start, _bb_bar, _bb_let, _bb_col, _bb_put, _bb_p
        .import _bb_mode, _bb_cnt, _bb_old, _bb_spd, _dimmed, _pal
        .importzp ptr1
PTR6    = $E3FE
PTR7    = $E3FF
        .segment "OVERLAY2"

_bb_bar: .res 26                ; colors by row, 0-24
_bb_let: .res 26
_bb_p:  .byte 0                 ; write $d016 when the timer is under this
bbw:    .res 2
bbn:    .res 1
pc:     .res 1
yc:     .res 1
yv:     .res 1
pv:     .res 1

; bb_col(n): the next bb_put goes to the top of column n (0 bar, 1 letters)
_bb_col:
        tax
        lda #0
        sta bbw
        ldy #$D0
        cpx #0
        beq @s
        lda #$80
        sta bbw
        ldy #$D2                ; + 640: ten sprites
@s:     sty bbw+1
        lda #21
        sta bbn
        rts

; bb_put(v): one line of it, 8 pixels, and on to the next
_bb_put:
        ldx bbw
        stx ptr1
        ldx bbw+1
        stx ptr1+1
        ldx $01
        sei
        ldy #$34                ; RAM everywhere
        sty $01
        ldy #0
        sta (ptr1),y
        tya
        iny
        sta (ptr1),y
        iny
        sta (ptr1),y
        stx $01
        cli
        lda #3
        dec bbn
        bne @a
        ldx #21
        stx bbn
        lda #4
@a:     clc
        adc bbw
        sta bbw
        bcc @r
        inc bbw+1
@r:     rts

_bb_start:
        lda _bb_mode
        bne @r
        sei
        lda $0314
        sta _bb_old
        lda $0315
        sta _bb_old+1
        lda #<irq
        sta $0314
        lda #>irq
        sta $0315
        lda $d031
        sta _bb_spd
        lda #$8f                ; full speed, no badlines
        sta $d031
        lda #0
        sta $d017
        sta $d01b
        sta $d01c
        sta $d01d
        sta $dd05
        ldx #62                 ; PAL: 63 microseconds a line, NTSC 65. The write's moment, found
        ldy #11                 ;  on a C64U: one more or less and the border stays shut
        lda _pal
        bne @p
        ldx #64
        ldy #13
@p:     stx $dd04
        sty _bb_p
        lda $d011
        and #$7f
        sta $d011
        lda #30
        sta $d012
        lda #1
        sta _bb_mode
        sta $d019
        sta $d01a
        cli
@r:     rts

; colors of row Y (0-24) to the sprites; dark gray behind a dialog box
setcol: lda _dimmed
        beq @n
        lda #11
        sta $d02d
        sta $d02e
        rts
@n:     lda _bb_bar,y
        sta $d02d
        lda _bb_let,y
        sta $d02e
        rts

irq:    lda $d019
        and #1
        bne @m
        jmp (_bb_old)
@m:     sta $d019
        inc _bb_cnt
        lda _bb_mode
        cmp #1
        bne @no
        bit $d011               ; come late (something held interrupts up): not this frame
        bmi @no
        lda $d012
        cmp #47
        bcc @go
@no:    lda #0
        sta $d015
        jmp $ea81
@go:    lda #64
        sta pv
        sta PTR6
        lda #74
        sta PTR7
        lda #50
        sta yv
        sta $d00d
        sta $d00f
        lda #21
        sta pc
        lda #11                 ; the next sprite's place is set halfway down this one
        sta yc
        lda #$c0
        sta $d015
        ldx #0
        lda #50
@w:     cmp $d012
        bne @w
        lda #$11                ; the timer starts with the line
        sta $dd0e
@line:  lda $dd04               ; past the start of the line
        cmp #48
        bcc @line
@w1:    lda $dd04               ; and well into it: this line's sprites are fetched by now
        cmp #40
        bcs @w1
        cpx #0
        beq @y9
        dec pc
        bne @p9
        lda #21
        sta pc
        inc pv
        lda pv
        sta PTR6
        clc
        adc #10
        sta PTR7
@p9:    dec yc
        bne @y9
        lda #21
        sta yc
        clc
        adc yv
        sta yv
        sta $d00d
        sta $d00f
@y9:
@w2:    lda $dd04
        cmp _bb_p
        bcs @w2
        lda #$c0
        sta $d016
        lda #$c8
        ldy #37                 ; 3 us: past the bars
@d:     dey
        bne @d
        sta $d016
        txa
        and #7
        bne @c9
        txa
        lsr
        lsr
        lsr
        tay
        jsr setcol
@c9:    inx
        cpx #200
        bne @line
        jmp $ea81
