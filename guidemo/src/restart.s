; part 6: Restart, after a crash. What's in memory can't be trusted any more, so the C64 is put back the way it starts and
; the pre-loader is loaded again, which loads everything else (ca65). Nothing here uses main memory: it gets overwritten.
        .export _restart
        .import _device, _load_mode
        .segment "OVERLAY6"
_restart:
        sei
        cld
        ldx #$FF
        txs
        lda #0
        sta $D031                       ; turbo off
        sta $D015
        lda #$36                        ; the KERNAL in, BASIC out: this code is where BASIC would be
        sta $01
.ifdef CART
        ldx #cend-cpart-1               ; from $C800: the cartridge's ROM only shows with BASIC in, over this code
@c:     lda cpart,x
        sta $C800,x
        dex
        bpl @c
        jmp $C800
cpart:  lda #$37
        sta $01
        lda #0                          ; the cartridge's first bank, and a reset: it starts itself
        sta $DE00
        jmp ($FFFC)
cend:
.else
        ldx #0                          ; the rest runs at $C800: IOINIT switches BASIC in, over this code
cp:     lda part,x
        sta $C800,x
        lda part+$100,x
        sta $C900,x
        inx
        bne cp
        lda _device
        sta dev
        lda _load_mode
        sta mode
        jmp $C800
part:
        .org $C800
        jsr $FF84                       ; IOINIT
        lda #0                          ; pages 0, 2 and 3 empty, as after a reset (RAMTAS would test its way into the I/O chips)
        tax
clr:    sta $0200,x
        sta $0300,x
        cpx #2
        bcc clr2
        sta $00,x
clr2:   inx
        bne clr
        lda #4                          ; the screen's page
        sta $0288
        ldx #$00
        ldy #$A0                        ; the top of memory, where BASIC has it
        clc
        jsr $FF99
        jsr $FF8A                       ; RESTOR
        sei
        jsr $FF81                       ; CINT
        lda #0
        sta $D020
        sta $D021
        sta $9D                         ; no LOADING text
        lda #147
        jsr $FFD2
        cli
        lda dev
        sta $BA
        lda mode
        bne uci
        lda #namee-name                 ; the drive it came from
        ldx #<name
        ldy #>name
        jsr $FFBD
        lda #1
        ldx dev
        ldy #1                          ; to its own address, $0801
        jsr $FFBA
        lda #0
        jsr $FFD5
        bcs fail
        lda #$37
        sta $01
        jmp $080D
fail:   jmp ($FFFC)

; through the Ultimate: its DOS is still in the program's folder
uci:    lda #<$0400                     ; (what these two answer goes to the screen, unseen)
        sta $FB
        lda #>$0400
        sta $FC
        ldx #closec-cmds                ; a file that was open: closed
        jsr send
        jsr drain
        ldx #openc-cmds
        jsr send
        jsr drain
        lda stat
        cmp #'0'
        bne fail
        lda stat+1
        cmp #'0'
        bne fail
        lda #$FF                        ; the file's first two bytes are its address: they go to $07FF and $0800
        sta $FB
        lda #$07
        sta $FC
more:   lda $FC
        pha
        lda $FB
        pha
        ldx #readc-cmds
        jsr send
        jsr drain
        pla
        cmp $FB
        bne m1
        pla
        cmp $FC
        bne more
        beq done                        ; nothing came: that was all
m1:     pla
        jmp more
done:   ldx #closec-cmds
        jsr send
        jsr drain
        lda #0
        sta $0800
        lda #$37
        sta $01
        jmp $080D

send:   lda $DF1C                       ; a command: its length, then its bytes
        and #$30
        bne send
        ldy cmds,x
s1:     inx
        lda cmds,x
        sta $DF1D
        dey
        bne s1
        lda #1
        sta $DF1C
s2:     lda $DF1C
        and #$30
        cmp #$10
        beq s2
        rts
drain:  ldy #0                          ; its answer: data to ($FB), status to stat
d1:     bit $DF1C
        bpl d3
        lda $DF1E
        sta ($FB),y
        inc $FB
        bne d1
        inc $FC
        jmp d1
d3:     ldx #0
d4:     bit $DF1C
        bvc d6
        lda $DF1F
        cpx #2
        bcs d4
        sta stat,x
        inx
        bne d4
d6:     lda $DF1C
        and #$30
        pha
        lda #2
        sta $DF1C
        pla
        cmp #$30
        bne d9
d7:     lda $DF1C                       ; more of it is coming
        bmi drain
        and #$30
        cmp #$20
        bne d7
        beq drain
d9:     rts
cmds:
closec: .byte 2, 1, 3
openc:  .byte 14, 1, 2, 1, $67,$75,$69,$64,$65,$6D,$6F,$2E,$70,$72,$67          ; OPEN_FILE to read, guidemo.prg
readc:  .byte 4, 1, 4, 0, 8
name:   .byte $47,$55,$49,$44,$45,$4D,$4F              ; GUIDEMO, plain letters whatever the assembler makes of them
namee:
stat:   .byte 0, 0
dev:    .byte 0
mode:   .byte 0
        .assert * < $CA00, error, "restart: too long"
        .reloc
.endif
