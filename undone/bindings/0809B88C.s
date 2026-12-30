.syntax unified
.thumb
@ libgcc routines the candidate calls through the compiler (/ and double -> int).
.global __divsi3
.thumb_set __divsi3, 0x81426b9
.global __fixdfsi
.thumb_set __fixdfsi, 0x81438bd
