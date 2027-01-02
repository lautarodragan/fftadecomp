#define ADDRESS_0836D4BC 0x0836d4bc
#define ADDRESS_0200F440 0x0200f440
/* Build the retained unit-task text/number graphics and queue its DMA upload.
 * Empty operands preserve initialized mask, source and destination phases;
 * they emit no instructions. Shared DMA layout and actual helper bodies remain
 * dependencies; callbacks and live resource roots are reloaded at each site.
 */
#include "graphics/dma.h"
typedef signed short s16;
struct UnitDisplayTask {
    u8 unknown_00[12];
    const void *unit;
    u16 flags;
    u8 unknown_12[3];
    u8 amount;
    s16 magnitude;
    u8 unknown_18[16];
    u8 graphics[768];
};
typedef char GraphicsAt40[((u32)&((struct UnitDisplayTask *)0)->graphics) == 40 ? 1 : -1];
typedef void (*MemoryCopy)(void *, const void *, u32);
extern void RetailCall_0814186c(const void *, void *, u32);
extern void RetailCall_08142250(void *, const void *, u32, MemoryCopy);
extern void RetailCall_0802c830(void *, s16);
extern void *RetailCall_08022840(u32);
extern void RetailCall_08022854(void *);
extern u32 RetailCall_080c7ea4(const void *, u8);
extern u32 RetailCall_08015110(void *, u32, const u8 *, u32, u32);
extern void RetailCall_0802baf8(void *, const void *);
extern struct DmaRequest *RetailCall_0802ba08(void);
extern void RetailCall_08000adc(struct DmaRequest *, u32, u32, u16);

#define ABS(value) ((value) < 0 ? -(value) : (value))

void TaskConstructor45_0002C8C4(struct UnitDisplayTask *state)
{
    if (state->flags & 2) {
        MemoryCopy *copy;

        {
            u8 *destination = state->graphics;
            u16 zero;
            u16 *source = &zero;

            *source = 0;
            RetailCall_0814186c(source, destination, 0x01000180);
        }
        copy = (MemoryCopy *)ADDRESS_0836D4BC;
        RetailCall_08142250(state->graphics, *(u8 **)ADDRESS_0200F440 + 0x8fc, 256, *copy);
        if (state->magnitude < 0)
            RetailCall_08142250(state->graphics + 256, *(u8 **)ADDRESS_0200F440 + 0xa3c, 32, *copy);
        RetailCall_0802c830(state->graphics + 288, ABS(state->magnitude));
        RetailCall_0802c830(state->graphics + 416, state->amount);
        RetailCall_08142250(state->graphics + 512, *(u8 **)ADDRESS_0200F440 + 0xf5c, 64, *copy);
        RetailCall_08142250(state->graphics + 640, *(u8 **)ADDRESS_0200F440 + 0xa1c, 32, *copy);
    } else {
        u8 *temporary = RetailCall_08022840(768);

        {
            u16 zero;
            u16 *source = &zero;

            *source = 0;
            RetailCall_0814186c(source, temporary, 0x01000180);
        }

        RetailCall_08015110(*(u8 **)ADDRESS_0200F440 + 972, (u32)temporary,
            (const u8 *)RetailCall_080c7ea4(state->unit, 0), 0, 1);
        RetailCall_0802baf8(state->graphics, temporary);
        RetailCall_08022854(temporary);
    }
    RetailCall_08000adc(RetailCall_0802ba08(), (u32)state->graphics, 0x060097c0, 192);
}
