; fast screen writers for GUI Demo (ca65). C sets the px_ variables, then calls.
        .export _px_r, _px_c, _px_s, _px_col, _px_n, _px_pad, _px_code, _graymode
        .export _putx, _fillx
        .import _xlat, _rowlo, _rowhi
        .importzp ptr1, ptr2, ptr3, tmp1, tmp2, tmp3

.bss
_px_r:    .res 1
_px_c:    .res 1
_px_s:    .res 2
_px_col:  .res 1          ; bit 7 = reversed
_px_n:    .res 1          ; most characters to write
_px_pad:  .res 1          ; 1 = pad with spaces up to px_n
_px_code: .res 1
_graymode: .res 1

.code
; ptr1 = screen, ptr2 = color RAM at (px_r, px_c); tmp1 = color to store
setup:
        ldx _px_r
        lda _rowlo,x
        clc
        adc _px_c
        sta ptr1
        sta ptr2
        lda _rowhi,x
        adc #0
        sta ptr2+1
        clc
        adc #$E0                ; screen at $E000
        sta ptr1+1
        lda ptr2+1
        clc
        adc #$D8                ; color RAM at $D800
        sta ptr2+1
        lda _px_col
        and #$0F
        ldx _graymode
        beq @c
        lda #11
@c:     sta tmp1
        ; never past column 40
        lda #40
        sec
        sbc _px_c
        cmp _px_n
        bcs @n
        sta _px_n
@n:     rts

; one screen code in A -> reversed if px_col bit 7
rev:    bit _px_col
        bpl @r
        cmp #$C0
        beq @b
        cmp #$EB
        beq @e
        eor #$80
@r:     rts
@b:     lda #$DD
        rts
@e:     lda #$ED
        rts

_putx:
        jsr setup
        lda _px_s
        sta ptr3
        lda _px_s+1
        sta ptr3+1
        ldy #0
@l:     cpy _px_n
        beq @done
        lda (ptr3),y
        beq @pad
        tax
        lda _xlat,x
        jsr rev
        sta (ptr1),y
        lda tmp1
        sta (ptr2),y
        iny
        bne @l
@pad:   lda _px_pad
        beq @done
@p:     cpy _px_n
        beq @done
        lda #$20
        jsr rev
        sta (ptr1),y
        lda tmp1
        sta (ptr2),y
        iny
        bne @p
@done:  tya                     ; characters written
        ldx #0
        rts

_fillx:
        jsr setup
        lda _px_code
        jsr rev
        sta tmp2
        ldy #0
@l:     cpy _px_n
        beq @d
        lda tmp2
        sta (ptr1),y
        lda tmp1
        sta (ptr2),y
        iny
        bne @l
@d:     rts
