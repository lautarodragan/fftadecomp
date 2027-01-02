/* 0x0814274C __div0 */
/* libgcc's __div0, the divide-by-zero hook: pret/agbcc libgcc/lib1thumb.asm
 * (pinned revision da598c1d918402c42c0c0d7128ba14567f3175e9, L_dvmd_tls), whose
 * whole body is `mov pc, lr`. The four neighbouring division routines
 * (__divsi3 0x081426B8, __modsi3 0x08142950, __udivsi3 0x08142AB0, __umodsi3
 * 0x08142B28) call it from their Ldiv0 exits (`push {lr}; bl __div0;
 * mov r0, #0; pop {pc}`). The provider retains GPL-2.0-or-later notices and the
 * linking exception. No compiled function returns without BX, so this
 * instruction has no C form: both bytes are inline ASM, not recovered C. */
__attribute__((naked)) void __div0(void)
{
    __asm__ volatile ("mov pc, lr");
}
