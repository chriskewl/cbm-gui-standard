; the KERNAL's file calls for save.c (ca65). They sit in part 5. The KERNAL is switched in all the time there.
        .export _k_open, _k_close, _k_in, _k_out, _k_clr, _k_get, _k_put, _k_st
        .import _kname, _klen, _kdev
        .segment "OVERLAY5"
; u8 k_open(u8 n): the name in kname/klen, device kdev, file and channel n. 0 = open
_k_open: pha
        lda _klen
        ldx #<_kname
        ldy #>_kname
        jsr $FFBD               ; SETNAM
        pla
        tay
        ldx _kdev
        jsr $FFBA               ; SETLFS
        jsr $FFC0               ; OPEN
        lda #0
        tax
        rol
        rts
_k_close = $FFC3
_k_in:  tax                     ; CHKIN: 0 = all right
        jsr $FFC6
        lda #0
        tax
        rol
        rts
_k_out: tax                     ; CHKOUT
        jsr $FFC9
        lda #0
        tax
        rol
        rts
_k_clr = $FFCC
_k_get: jsr $FFCF               ; CHRIN
        ldx #0
        rts
_k_put = $FFD2                  ; CHROUT
_k_st:  jsr $FFB7               ; READST
        ldx #0
        rts
