/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0814011C.c
 * Original SHA-256: 7865473214fd6c4629da24e19cb43a0408af5e9008921d65439b99e18ccef0d4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
// UpdateOpeningSlides - 0x0814011C .. 0x081401C0, 164 bytes (60 instructions,
// literal pool 0x081401AC .. 0x081401C0).
//
// A three-step phase driver.  Phase 0 runs InitializeSlidesDisplay and stores the
// object made by CreateSlides in data_0200F3C0.  Phase 1 feeds the input
// halfwords at 0x03000000 to UpdateSlides until it reports done.  Phase 2
// releases the object, sets gTitleResult to 0xFF, clears 0xC000
// halfwords of VRAM from a zero halfword on the stack with DMA3, and sets
// the DISPCNT copy to 0x40.

#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

typedef struct {
    u16 held;
    u16 pressed;
} Input0814011C;

typedef struct {
    const void *source;
    void *destination;
    u32 control;
} DmaRegisters0814011C;

extern void *data_0200F3C0;
extern Input0814011C gKeys;
extern u8 gTitleResult;
extern DmaRegisters0814011C data_040000D4;

extern void InitializeSlidesDisplay(void);
extern void *CreateSlides(void);
struct State0814143C;
extern u8 UpdateSlides(struct State0814143C *object, u16 pressed, u16 held);
extern void FreeSlides(void *object);

static inline void fill_vram16(u16 value)
{
    // plausible: DMA3 MMIO requires volatile writes and control readback.
    volatile DmaRegisters0814011C *dma = &data_040000D4;

    dma->source = &value;
    dma->destination = (void *)0x06000000;
    dma->control = 0x8100C000;
    (void)dma->control;
}

void UpdateOpeningSlides(void *unused, u8 *phase)
{
    switch (*phase) {
    case 0:
        InitializeSlidesDisplay();
        data_0200F3C0 = CreateSlides();
        *phase = 1;
        break;
    case 1:
        if (UpdateSlides(data_0200F3C0, gKeys.pressed,
                          gKeys.held) == 0)
            *phase = 2;
        break;
    case 2:
        FreeSlides(data_0200F3C0);
        gTitleResult = 0xFF;
        *phase = 3;
        fill_vram16(0);
        gDisplayRegisters.display = 0x40;
        break;
    }
}
