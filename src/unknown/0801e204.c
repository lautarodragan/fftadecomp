#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0801E204.c; SHA256 5feef4cd07175a2e787fec4dc27e61dd07c9a187dc9df36c7019ee23fe8d079e; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u8 first_layer;
    u8 second_layer;
    u8 first_mode;
    u8 second_mode;
    u8 unknown_04[0xC];
    u32 source_a;
    u32 source_b;
    u32 source_c;
    u8 unknown_1C;
    u8 unknown_1D;
    u16 fill_tile;
} State0801E204;

extern State0801E204 g_state_02007F40;
extern void func_0801E098(u8 index);
extern u16 func_08003A74(u32 packed);
extern u16 func_08003A80(u32 packed);
extern void func_080034B8(u16 control, u8 layer);

/* Target [0801E204, 0801E2A4), 160 bytes, 67 instructions.
 *
 * The five setters expanded here are also present out of line in the ROM, at
 * [0801E54C, 0801E58C), with no BL and no pointer to any of them.  Each
 * body below, compiled as an ordinary function, is byte-identical to its
 * out-of-line copy.
 */

/* An inlined copy of func_0801E54C ([0801E54C, 0801E558), not yet indexed). */
static inline void inlined_0801E54C(u8 first, u8 second)
{
    g_state_02007F40.first_layer = first;
    g_state_02007F40.second_layer = second;
}

/* An inlined copy of func_0801E558 ([0801E558, 0801E564), not yet indexed). */
static inline void inlined_0801E558(u8 first, u8 second)
{
    g_state_02007F40.first_mode = first;
    g_state_02007F40.second_mode = second;
}

/* An inlined copy of func_0801E564 ([0801E564, 0801E574), not yet indexed). */
static inline void inlined_0801E564(u32 a, u32 b, u32 c)
{
    g_state_02007F40.source_a = a;
    g_state_02007F40.source_b = b;
    g_state_02007F40.source_c = c;
}

/* An inlined copy of func_0801E574 ([0801E574, 0801E580), not yet indexed). */
static inline void inlined_0801E574(u8 first, u8 second)
{
    g_state_02007F40.unknown_1C = first;
    g_state_02007F40.unknown_1D = second;
}

/* An inlined copy of func_0801E580 ([0801E580, 0801E58C), not yet indexed). */
static inline void inlined_0801E580(u16 value)
{
    g_state_02007F40.fill_tile = value;
}

void func_0801E204(void)
{
    inlined_0801E54C(1, 0);
    inlined_0801E558(2, 3);
    func_0801E098(1);
    func_080034B8(func_08003A74(0x06007000) | func_08003A80(0x06000000) | 2, 1);
    func_080034B8(func_08003A74(0x06006000) | func_08003A80(0x06000000) | 3, 0);
    inlined_0801E564(0x06000000, 0x06007000, 0x06006000);
    inlined_0801E574(0, 8);
    inlined_0801E580(0);
}
