; copying out of a GMod2 cartridge (ca65). $DE00: bits 0-5 the 8K bank at $8000; bit 6 the EEPROM's select, which also
; switches the ROM off; bit 5 its clock, bit 4 data to it; read bit 7: data from it.
; It runs with the ROM over $8000-$9FFF and BASIC over $A000-$BFFF, so it must sit under $8000 and keeps its numbers in
; zero page. Interrupts are off for one page at a time only. The source starts on a page; writes go to the RAM below.
        .export _cart_copy, _cart_code, _cart_end
        .exportzp _csrc, _cdst, _clen, _cbank
_csrc   = $FB
_cdst   = $FD
_clen   = $F9
_cbank  = $F8
czp     = $F7
.ifdef INMAIN
        .segment "LOWCODE"
.else
        .segment "RODATA"               ; the pre-loader copies it to $0340
.endif
_cart_code:
_cart_copy:
        lda $01
        sta czp
@page:  ldy #0
        ldx #0                  ; X: bytes in this page, 0 = all 256
        lda _clen+1
        bne @go
        ldx _clen
        beq @done
@go:    sei
        lda #$37
        sta $01
        lda _cbank
        sta $DE00
@b:     lda (_csrc),y
        sta (_cdst),y
        iny
        dex
        bne @b
        lda #$40                ; ROM off
        sta $DE00
        lda czp
        sta $01
        cli
        lda _clen+1
        beq @done
        dec _clen+1
        inc _cdst+1
        inc _csrc+1
        lda _csrc+1
        cmp #$A0
        bne @page
        lda #$80
        sta _csrc+1
        inc _cbank
        bne @page               ; always
@done:  rts
_cart_end:
