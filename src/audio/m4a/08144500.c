/* umul3232H32 of the MusicPlayer2000 (m4a) sound driver, [0x08144500, 0x08144510):
 * the high word of the unsigned 32x32 -> 64-bit product of R0 and R1.
 * The library's original is hand-written assembly (m4a_1.s): a Thumb entry
 * that switches to ARM state for UMULL.  Agbcc only emits Thumb code and
 * lowers a 64-bit product to a __muldi3 call, so the whole 16-byte body is
 * inline assembly: the mode switch, UMULL, the high-word move and BX LR. */
typedef unsigned int u32;

__attribute__((naked)) u32 MultiplyUnsignedHighWord(u32 left, u32 right)
{
    __asm__ volatile(
        "add r2, pc, #0\n\t"
        "bx r2\n\t"
        ".arm\n\t"
        "umull r2, r3, r0, r1\n\t"
        "add r0, r3, #0\n\t"
        "bx lr\n\t"
        ".thumb");
}
