; loading files and the Ultimate command interface: in the pre-loader and in the main program (ca65)
; ------------------------------------------------------------------ KERNAL LOAD ,dev,1
; _kload: name in _kname (length _klen), device _kdev, to _kaddr (0: the file's own address); returns 0 if it
; loaded, else the KERNAL error (4 file not found, 5 device not present, 30 stopped with RUN/STOP...). _kend is
; the address after the last byte. The turbo is off while it loads: a real drive needs exact timing.
        .export _kload, _kname, _klen, _kdev, _kaddr, _kend
.bss
_kname: .res 20
_klen:  .res 1
_kdev:  .res 1
_kaddr: .res 2
_kend:  .res 2
ktur:   .res 1
.code
_kload: lda $d031
        sta ktur
        lda #0
        sta $d031
        sta $9D                 ; no LOADING messages
        lda _klen
        ldx #<_kname
        ldy #>_kname
        jsr $FFBD               ; SETNAM
        lda _kaddr
        ora _kaddr+1
        beq @own
        ldy #0                  ; secondary 0: to X/Y
        beq @s
@own:   ldy #1                  ; secondary 1: the file's own address
@s:     lda #1
        ldx _kdev
        jsr $FFBA               ; SETLFS
        lda #0
        ldx _kaddr
        ldy _kaddr+1
        jsr $FFD5               ; LOAD
        stx _kend
        sty _kend+1
        bcc @ok
        cmp #0                  ; RUN/STOP: carry set, but no error number
        bne @e
        lda #30
        bne @e
@ok:    lda #0
@e:     ldx ktur
        stx $d031
        ldx #0
        rts

; ------------------------------------------------------------------ the Ultimate command interface (as SIDAmp)
; The pieces: _uci_send (send _ucmd, _ulen bytes, push, wait for the answer), _uci_pkt (this packet's data at
; _uptr, which moves on, _ucount counts; the status's first 2 characters to _ust), _uci_ack (returns the state
; it acked: $30 = more to come), _uci_next (wait for the next packet). _uci_do does all of it, every packet.
        .export _uci_do, _uci_send, _uci_pkt, _uci_ack, _uci_next, _ucmd, _ulen, _ucount, _ust
        .exportzp _uptr
_uptr   = $FB                   ; (free zero page on a C64)
.bss
_ucmd:  .res 100
_ulen:  .res 1
_ucount: .res 2
_ust:   .res 2
.code
_uci_send:
        lda #0
        sta _ucount
        sta _ucount+1
        lda #$3F
        sta _ust
        sta _ust+1
        lda $DF1C
        and #$08
        beq @m1
        lda #$08                ; clear an old error
        sta $DF1C
@m1:    lda $DF1C
        and #$30
        beq @m3
        lda #$04                ; not idle: abort what was going on
        sta $DF1C
@m2:    lda $DF1C
        and #$30
        bne @m2
@m3:    ldx #0
@m4:    cpx _ulen
        beq @m5
        lda _ucmd,x
        sta $DF1D
        inx
        bne @m4
@m5:    lda #$01                ; push
        sta $DF1C
@m6:    lda $DF1C
        and #$01
        bne @m6
_uci_next:
@nx:    lda $DF1C               ; wait for data or the last of it
        bmi @r
        and #$30
        cmp #$20
        bne @nx
@r:     rts

_uci_pkt:
        ldy #0
@r1:    lda $DF1C
        bpl @r3
        lda $DF1E
        sta (_uptr),y
        inc _uptr
        bne @r2
        inc _uptr+1
@r2:    inc _ucount
        bne @r1
        inc _ucount+1
        jmp @r1
@r3:    ldx #0
@r4:    bit $DF1C
        bvc @r6
        lda $DF1F
        cpx #2
        bcs @r4
        sta _ust,x
        inx
        bne @r4
@r6:    rts

_uci_ack:
        lda $DF1C
        and #$30
        pha
        lda #$02
        sta $DF1C
        pla
        ldx #0
        rts

_uci_do:
        jsr _uci_send
@l:     jsr _uci_pkt
        jsr _uci_ack
        cmp #$30
        bne @d
        jsr _uci_next
        jmp @l
@d:     rts

