/* Custom register ABI from pret/agbcc libgcc/lib1thumb.asm, pinned revision
 * da598c1d918402c42c0c0d7128ba14567f3175e9, L_call_via_rX: _call_via_r1 to
 * _call_via_r13, [0x08142248, 0x0814227C), between CompilerCallViaR0 and
 * CompilerCallViaR14 of the same library object.
 * The provider retains GPL-2.0-or-later notices and the linking exception.
 * Each veneer is BX rN (forwarding the caller's LR, arguments and stack to
 * the target held in rN) followed by its owned NOP. All 52 bytes are inline
 * ASM, not pure C. */
#define CALL_VIA(n)                                                  \
    __attribute__((naked)) void CallViaR##n(void)            \
    {                                                                \
        __asm__ volatile("bx r" #n "\n\tnop");                       \
    }

CALL_VIA(1)
CALL_VIA(2)
CALL_VIA(3)
CALL_VIA(4)
CALL_VIA(5)
CALL_VIA(6)
CALL_VIA(7)
CALL_VIA(8)
CALL_VIA(9)
CALL_VIA(10)
CALL_VIA(11)
CALL_VIA(12)
CALL_VIA(13)
