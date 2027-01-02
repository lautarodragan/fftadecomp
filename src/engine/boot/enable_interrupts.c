/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080005CC.c
 * Original SHA-256: 239cc2a2763f86fd591e3d0050bae101749936fe3997109e656dd9c1a48f3609
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u16 unknown_00[3];
    u16 interrupt_enable;
    u16 display_status;
} InterruptState;

extern InterruptState gInterrupts;
extern u16 gInterruptEnable;
/* IE, IME and DISPSTAT are halfword I/O registers. */
extern u16 data_04000200;
extern u16 data_04000208;
extern u16 data_04000004;
extern u32 gFlash;
extern void (*data_030008E8)(void);

extern void InitializeLinkAtBoot(void);
extern u16 SetFlashTimerIntr(u8 timer, void (**handler)(void));
extern void FindSaves(void);

void EnableInterrupts(void)
{
    InitializeLinkAtBoot();
    gInterrupts.interrupt_enable |= 0x2003;
    gInterruptEnable = gInterrupts.interrupt_enable;
    data_04000200 = gInterruptEnable;
    data_04000208 = 1;
    gInterrupts.display_status = 8;
    data_04000004 = gInterrupts.display_status;

    if (gFlash != 0) {
        if (SetFlashTimerIntr(2, &data_030008E8) != 0)
            gFlash = 0;
        else
            FindSaves();
    }
}
