; bank 0: starts the C64 as the KERNAL does, copies the pre-loader to $0801 and runs it (ca65)
        .include "loadlen.inc"          ; how long the pre-loader is (buildcart.sh)
        .segment "ROM"
        .word cold, cold
        .byte $C3, $C2, $CD, "80"
cold:   sei
        cld
        ldx #$FF
        txs
        stx $D016
        jsr $FDA3               ; IOINIT
        jsr $FD50               ; RAMTAS
        jsr $FD15               ; RESTOR
        jsr $FF5B               ; CINT
        lda #0
        sta $D020
        sta $D021
        lda #8
        sta $BA
        cli
        ldx #tend-tramp
@c:     lda tramp-1,x
        sta $0340-1,x
        dex
        bne @c
        jmp $0340
tramp:  lda #$01                ; bank 1 up: the pre-loader
        sta $DE00
        lda #$80
        sta $FC
        lda #$00
        sta $FB
        sta $FD
        lda #$08
        sta $FE
        ldx #>(LOADLEN+$1FF) ; its first page starts with a filler byte: it goes to $0800 on
        ldy #0
t1:     lda ($FB),y
        sta ($FD),y
        iny
        bne t1
        inc $FE
        inc $FC
        lda $FC
        cmp #$A0
        bne t2
        lda #$80
        sta $FC
        lda #$02
        sta $DE00
t2:     dex
        bne t1
        lda #$40                ; ROM off
        sta $DE00
        jmp $080D               ; SYS2061
tend:
