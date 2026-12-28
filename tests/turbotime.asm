; when does the turbo come on? log at $c000: count, jiffies at start(3), orig d031, then 6 bytes per change:
; clock hi-inverted (tb hi,tb lo,ta hi), loop time hi,lo , d031
!to "turbotime.prg",cbm
*=$0801
!byte $0b,$08,$0a,$00,$9e,$32,$30,$36,$31,0,0,0
start:  sei
        lda $a0
        sta $c001
        lda $a1
        sta $c002
        lda $a2
        sta $c003
        lda $d031
        sta $c004
        lda #0
        sta $c000
        sta last
        sta idx
        lda $d011
        and #$ef
        sta $d011
        lda #0
        sta $dd0e
        sta $dd0f
        lda #$ff
        sta $dd04
        sta $dd05
        sta $dd06
        sta $dd07
        lda #$59        ; B counts A underflows
        sta $dd0f
        lda #$11
        sta $dd0e
        lda #$8f
        sta $d031
loop:   lda #$ff
        sta $dc04
        sta $dc05
        lda #$19
        sta $dc0e
        ldx #8
        ldy #0
-       dey
        bne -
        dex
        bne -
        lda #0
        sta $dc0e
        lda $dc05
        eor #$ff
        sta t+1
        lda $dc04
        eor #$ff
        sta t
        ; changed by more than 25% (compare t with last, coarse = t>>3 one byte... use t/64)
        lda t+1
        sta tmp
        lda t
        asl
        rol tmp
        asl
        rol tmp         ; tmp = t/64 : 160 at 1 MHz, 2 at 64
        lda tmp
        sec
        sbc last
        bcs +
        eor #$ff
        adc #1
+       cmp #2
        bcc same
        lda tmp
        sta last
        ldx idx
        cpx #234
        bcs same
        lda $dd07
        eor #$ff
        sta $c010,x
        lda $dd06
        eor #$ff
        sta $c011,x
        lda $dd05
        eor #$ff
        sta $c012,x
        lda t+1
        sta $c013,x
        lda t
        sta $c014,x
        lda $d031
        sta $c015,x
        txa
        clc
        adc #6
        sta idx
        inc $c000
same:   lda $dd06
        cmp #<($ffff-230)       ; about 15 seconds
        bcc +
        jmp loop
+       lda $c004
        sta $d031
        lda $d011
        ora #$10
        sta $d011
        lda #$ff
        sta $c005
        jsr $fda3               ; CIAs back
        cli
        rts
t:      !word 0
tmp:    !byte 0
last:   !byte 0
idx:    !byte 0
