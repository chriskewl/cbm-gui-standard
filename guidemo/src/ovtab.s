; where each part ends in memory, its version and build bytes included (ca65)
        .export _ovend
        .import __OVRO1_RUN__, __OVRO1_SIZE__, __OVRO2_RUN__, __OVRO2_SIZE__, __OVRO3_RUN__, __OVRO3_SIZE__
        .import __OVRO4_RUN__, __OVRO4_SIZE__, __OVBS5_RUN__, __OVBS5_SIZE__, __OVBS6_RUN__, __OVBS6_SIZE__
        .segment "RODATA"
_ovend: .word 0, __OVRO1_RUN__+__OVRO1_SIZE__+2, __OVRO2_RUN__+__OVRO2_SIZE__+2, __OVRO3_RUN__+__OVRO3_SIZE__+2
        .word __OVRO4_RUN__+__OVRO4_SIZE__+2, __OVBS5_RUN__+__OVBS5_SIZE__+2, __OVBS6_RUN__+__OVBS6_SIZE__+2
