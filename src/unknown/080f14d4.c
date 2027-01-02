/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080F14D4.c
 * Original SHA-256: 743b5e55561bab89e5bd3e08e90d3fb975174883cea3c36ffcad15158163b298
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: none (compiled unchanged).
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    u16 phase;
    u16 unknown_02;
    u32 input;
} Descriptor080F14D4;

typedef struct {
    u16 x;
    u16 y;
    u32 unknown_04;
    void *timeline;
    void *children[3];
    u32 input;
    void *result;
} Payload080F14D4;

extern u16 gDisplayRegisters;
extern u32 GetBackgroundDisplayBit(u8 index);
extern void func_080D7220(const void *resource, u8 bank, u8 channel,
                          s16 x, s16 y, u16 flags);
extern void *func_080D3E9C(const void *resource, void *parent);
extern void *func_080D4704(const void *resource, void *parent);
extern void *func_080DFD8C(const void *data, u8 mode, u16 flags,
                          u16 value, void *parent);
extern void *func_080D3F08(void *task);
extern u8 func_080D48DC(void **tasks, u16 count);

/* Target: complete [0x080F14D4, 0x080F15C6), 242 bytes.
 */
u32 func_080F14D4(void *task, Descriptor080F14D4 *descriptor,
                  Payload080F14D4 *payload)
{
    switch (descriptor->phase) {
    case 0:
        payload->input = descriptor->input;
        payload->x = 120;
        payload->y = 56;
        break;
    case 0x100:
        func_080D7220((const void *)0x088F5B18, 0, 2,
                      (s16)payload->x, (s16)(payload->y - 8), 0);
        payload->timeline = func_080D3E9C((const void *)0x0894DAD4, task);
        payload->children[0] = func_080D4704((const void *)0x0894B2C4, task);
        payload->children[1] = func_080D4704((const void *)0x0894848C, task);
        payload->children[2] = func_080D4704((const void *)0x0894B268, task);
        payload->result = func_080DFD8C((const void *)0x0839A564, 1, 4, 0, task);
        descriptor->phase++;
        break;
    case 0x101:
        payload->timeline = func_080D3F08(payload->timeline);
        if (payload->timeline)
            break;
        {
            u32 mask = GetBackgroundDisplayBit(2);
            gDisplayRegisters &= ~mask;
        }
        if (func_080D48DC(payload->children, 3))
            descriptor->phase++;
        break;
    case 0x102:
        descriptor->phase = 2;
        break;
    }
    return 0;
}
