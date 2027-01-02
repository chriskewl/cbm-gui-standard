; the pre-loader's own machine code (ca65)
        .export _mhz_count, _sid_detect, _fast_now, _kprobe, _clock_start, _clock_tenths, _nmi_off, _go_main, _reset_c64
        .import _kname, _klen, _kdev, _preload, zerobss
        .import __STACKTOP__
        .importzp sp

; ---- the file's first bytes: 10 SYS2061, then a copy of the loader up to $A800, out of the main program's way
        .segment "LOADADDR"
        .word $0801
        .segment "STUB"
        .word nextl, 10
        .byte $9E, "2061", 0
nextl:  .word 0
go:     lda #<image
        sta $FB
        lda #>image
        sta $FC
        lda #$00
        sta $FD
        lda #$A8
        sta $FE
        ldx #$28                ; 10K, into the RAM under BASIC and on
        ldy #0
@c:     lda ($FB),y
        sta ($FD),y
        iny
        bne @c
        inc $FC
        inc $FE
        dex
        bne @c
        lda #$36                ; BASIC out
        sta $01
        jmp $A800
image:
        .segment "STARTUP"
        lda #<__STACKTOP__
        sta sp
        lda #>__STACKTOP__
        sta sp+1
        jsr zerobss
        jmp _preload
        .code
; times 39866 CPU cycles of plain loops with CIA 2's timer A, which always runs at 1 MHz. The display is
; blanked from line 0, so there are no badlines. Returns the 1 MHz cycles they took.
_mhz_count:
        sei
        lda $d011
        and #$ef
        sta $d011
@w0:    lda $d012               ; wait for line 0 (bit 8 clear)
        bne @w0
        bit $d011
        bmi @w0
        lda #$ff
        sta $dd04
        sta $dd05
        ldx #31
        ldy #0
        lda #$19                ; from $FFFF, once
        sta $dd0e
@l:     dey
        bne @l
        dex
        bne @l
        lda #0
        sta $dd0e               ; stop
        lda $d011
        ora #$10
        sta $d011
        cli
        lda $dd05
        eor #$ff
        tax
        lda $dd04
        eor #$ff
        rts

; 0 = 6581, 1 = 8580, else unknown
; SounDemoN's test: voice 3's saw, freshly restarted, reads 3 on a 6581 and 2 on an 8580.
; It counts single cycles, so it waits for line 255: a badline would make the answer random.
; The SID's address comes in A (low) and X (high); it is a multiple of 32.
_sid_detect:
        stx @a1+2
        stx @a2+2
        stx @a3+2
        stx @a4+2
        stx @a5+2
        stx @a6+2
        tay
        ora #$12
        sta @a1+1
        sta @a4+1
        sta @a6+1
        tya
        ora #$0E
        sta @a2+1
        tya
        ora #$0F
        sta @a3+1
        tya
        ora #$1B
        sta @a5+1
        sei
        lda #$FF
@w:     cmp $D012
        bne @w
@a1:    sta $D412               ; test bit: the oscillator stops
@a2:    sta $D40E
@a3:    sta $D40F
        lda #$20
@a4:    sta $D412               ; saw, and it runs
@a5:    lda $D41B
        tax
        lda #0
@a6:    sta $D412
        cli
        txa
        ldx #0
        rts


; quicker, and without blanking the screen: 1 if the CPU runs above about 1.3 MHz
_fast_now:
        sei
        lda #$ff
        sta $dd04
        sta $dd05
        ldy #0
        lda #$19
        sta $dd0e
@l:     dey                     ; 1280 cycles
        bne @l
        lda #0
        sta $dd0e
        lda $dd05
        cli
        ldx #0
        cmp #$FC                ; under 1024 microseconds
        lda #0
        rol
        rts

; is _kname on drive _kdev? 0 yes, 4 no, 5 no such drive
_kprobe:
        lda _klen
        ldx #<_kname
        ldy #>_kname
        jsr $FFBD
        lda #2
        ldx _kdev
        ldy #0
        jsr $FFBA
        jsr $FFC0               ; OPEN
        bcs @no
        ldx #2
        jsr $FFC6               ; CHKIN
        bcs @no
        jsr $FFCF               ; the first byte
        lda $90
        and #$82                ; nothing there
        beq @x
        lda #4
@x:     pha
        jsr $FFCC
        lda #2
        jsr $FFC3               ; CLOSE
        pla
        ldx #0
        rts
@no:    lda #5
        bne @x

; the time since the pre-loader started, by CIA 2's own clock: a KERNAL load holds the jiffy clock up
_clock_start:
        lda $dd0f
        and #$7f
        sta $dd0f
        lda #0
        sta $dd0b
        sta $dd0a
        sta $dd09
        sta $dd08
        rts
_clock_tenths:                  ; 0-250
        lda $dd0b
        lda $dd0a
        bne @m
        lda $dd09
        ldx $dd08
        stx @t
        cmp #$20                ; 20 seconds or more
        bcs @m2
        cmp #$10
        bcc @d
        sbc #6
@d:     sta @s
        asl
        asl
        adc @s
        asl                     ; seconds x 10
        adc @t
        bne @r
@r:     ldx #0
        rts
@m:     lda $dd08
@m2:    lda #250
        bne @r
        .bss
@s:     .res 1
@t:     .res 1
        .code

_nmi_off:
        lda #<nmirti
        sta $0318
        lda #>nmirti
        sta $0319
        rts
nmirti: rti

; the main program is in place: start it (its first instruction is after its own BASIC line)
_go_main:
        jmp $080D

_reset_c64:                         ; from RAM at $0340: $37 in $01 puts the BASIC ROM over this code
        sei
        ldx #rend-rst-1
:       lda rst,x
        sta $0340,x
        dex
        bpl :-
        jmp $0340
rst:    lda #0
        sta $d031
        lda #$37
        sta $01
        jmp ($fffc)
rend:

; ------------------------------------------------------------------ the spinner in the boot line's [ ] box
        .export _spin_on, _spin_off, _spin_at
.bss
_spin_at: .res 2
spv:    .res 2
spn:    .res 1
spf:    .res 1
.code
_spin_on:
        lda #1
        sta spn
        sei
        lda $0314
        sta spv
        lda $0315
        sta spv+1
        lda #<spirq
        sta $0314
        lda #>spirq
        sta $0315
        cli
        rts
_spin_off:
        sei
        lda spv
        sta $0314
        lda spv+1
        sta $0315
        cli
        rts
spirq:  dec spn
        bne @x
        lda #5                  ; a quarter turn every 5 jiffies
        sta spn
        inc spf
        lda spf
        and #3
        tax
        lda spch,x
        ldy _spin_at
        sty @w+1
        ldy _spin_at+1
        sty @w+2
@w:     sta $FFFF
@x:     jmp (spv)
spch:   .byte 67,77,66,78       ; the uppercase set's lines: - \ | /
