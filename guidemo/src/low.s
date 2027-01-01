; low-level helpers for GUI Demo's main program (ca65)
        .export _reset_c64, _nmi_setup, _brkcrash
        .import _crash
        .importzp tmp1, tmp2

_reset_c64:
        sei
        lda #0
        sta $d031               ; turbo off
        lda #$37
        sta $01
        jmp ($fffc)

; ------------------------------------------------------------------ the border bars' resident half (border.s)
        .export _bb_off, _bb_mode, _bb_cnt, _bb_old, _bb_spd
.bss
_bb_mode: .res 1                ; 0 off, 1 showing, 2 on but hidden (screensaver)
_bb_cnt: .res 1                 ; counts frames while on
_bb_old: .res 2
_bb_spd: .res 1
.code
_bb_off:
        lda _bb_mode
        beq @r
        sei
        lda _bb_old
        sta $0314
        lda _bb_old+1
        sta $0315
        lda #0
        sta $d01a
        sta $d015
        sta _bb_mode
        lda _bb_spd
        sta $d031
        cli
@r:     rts

; RESTORE does nothing
_nmi_setup:
        lda #<nmirti
        sta $0318
        lda #>nmirti
        sta $0319
        lda #<nmirti            ; and in the RAM under the KERNAL: hiread() switches the
        sta $FFFA               ;  KERNAL out, and the 6510 then takes its vector from there
        lda #>nmirti
        sta $FFFB
        rts
nmirti: rti

; a BRK (the @ key of a test build, main.c): the KERNAL has put A, X and Y on the stack. Show the crash screen, go on after it
_brkcrash:
        cli
        cld
        jsr _crash
        pla
        tay
        pla
        tax
        pla
        rti

