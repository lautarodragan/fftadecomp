/* 0x08141860 ArcTan2 */
typedef unsigned int u32;
/* BIOS SWI 0x0A (ArcTan2) wrapper. Preserve the retail register-word
 * interface: callers already project the signed LOW16 coordinates (x in R0,
 * y in R1); the BIOS leaves the angle result in R0.
 * SWI is the owned 2-byte architectural island. The return is generated C. */
u32 ArcTan2(u32 horizontal, u32 vertical)
{
 register u32 first __asm__("r0") = horizontal;
 register u32 second __asm__("r1") = vertical;
 __asm__ volatile ("swi 10" : "+r"(first), "+r"(second) : : "r2", "r3", "cc");
 return first;
}
