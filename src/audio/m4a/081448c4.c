/* Clear64byte of the MusicPlayer2000 (m4a) sound driver, [0x081448C4, 0x081448DC):
 * zeroes the 64 bytes at R0 with four STMIA of four zero registers, keeping
 * the caller's R4 in IP instead of on the stack.  The library's original is
 * hand-written assembly (m4a_1.s); agbcc would save R4 on the stack, so the
 * 22-byte body is inline assembly.  The final halfword is the original
 * zero alignment of the next routine. */
typedef unsigned int u32;

__attribute__((naked)) void Clear64Bytes(u32 *destination)
{
    __asm__ volatile(
        "mov ip, r4\n\t"
        "mov r1, #0\n\t"
        "mov r2, #0\n\t"
        "mov r3, #0\n\t"
        "mov r4, #0\n\t"
        "stmia r0!, {r1, r2, r3, r4}\n\t"
        "stmia r0!, {r1, r2, r3, r4}\n\t"
        "stmia r0!, {r1, r2, r3, r4}\n\t"
        "stmia r0!, {r1, r2, r3, r4}\n\t"
        "mov r4, ip\n\t"
        "bx lr\n\t"
        ".balign 4, 0");
}
