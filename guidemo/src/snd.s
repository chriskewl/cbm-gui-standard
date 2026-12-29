; the sounds: one SID voice, played by the jiffy interrupt (60 times a second), so a note always ends
; on time, even while the program draws or loads.
;  - no noise: it's random, so a short one never sounds the same twice
;  - attack, decay and release are all 0. The SID's envelope has a timing bug (up to 33 ms late or stuck)
;    that only shows when those rates change, so they never do. The fade at the end lowers the sustain
;    level step by step instead.
        .export _snd_req, _snd_lev, _snd_setup
.bss
_snd_req: .res 1                ; sound to start, 0 = none (sound() writes it last)
_snd_lev: .res 1                ; its loudness, 1-15
old:    .res 2
on:     .res 1                  ; 0 quiet, 1 playing, 2 fading
pos:    .res 1                  ; where in the steps
cnt:    .res 1
lev:    .res 1
wave:   .res 1
fade:   .res 1
.code
_snd_setup:
        lda #0
        sta _snd_req
        sta on
        sei
        lda $0314
        sta old
        lda $0315
        sta old+1
        lda #<irq
        sta $0314
        lda #>irq
        sta $0315
        cli
        rts

irq:    ldx _snd_req
        beq play
        lda #0
        sta _snd_req
        lda #$08                ; the last note off, and the wave back to its start
        sta $d404
        lda #0
        sta $d405
        sta $d402
        lda #$08
        sta $d403
        lda _snd_lev
        sta lev
        lsr                     ; fades out in about 4 steps
        lsr
        clc
        adc #1
        sta fade
        lda lev
        asl
        asl
        asl
        asl
        sta $d406
        lda #$0f
        sta $d418
        lda first-1,x
        sta pos
        lda waves-1,x
        sta wave
        lda #0
        sta cnt
        lda #1
        sta on
        bne out
play:   lda on
        beq out
        cmp #2
        beq fading
        lda cnt
        bne hold
        ldx pos
        lda steps+2,x           ; frames
        beq ended
        sta cnt
        lda steps,x
        sta $d401
        lda steps+1,x
        sta $d400
        inx
        inx
        inx
        stx pos
        lda wave
        ora #1
        sta $d404
hold:   dec cnt
out:    jmp (old)
ended:  lda wave
        cmp #$41                ; Move ends at once
        beq stop
        lda #2
        sta on
fading: lda lev
        sec
        sbc fade
        beq stop
        bcc stop
        sta lev
        asl
        asl
        asl
        asl
        sta $d406
        jmp (old)
stop:   lda wave
        and #$f0
        sta $d404
        lda #0
        sta on
        jmp (old)

.rodata
; Move Press Back Done Warn Ding Alert
first:  .byte move-steps, press-steps, back-steps, done-steps, warn-steps, ding-steps, alert-steps
waves:  .byte $41, $40, $40, $10, $20, $10, $40
steps:                          ; frequency high, low, frames
move:   .byte $44,$96,1, 0,0,0
press:  .byte $22,$4b,3, $33,$61,4, 0,0,0
back:   .byte $33,$61,3, $22,$4b,4, 0,0,0
done:   .byte $2b,$30,6, $39,$ac,8, 0,0,0
warn:   .byte $0e,$6b,8, $0a,$cd,9, 0,0,0
ding:   .byte $39,$ac,12, 0,0,0
alert:  .byte $18,$00,2, $20,$00,2, $28,$00,3, $30,$00,2, $38,$00,4, 0,0,0
