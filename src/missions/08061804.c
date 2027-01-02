#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08061804.c; SHA256 afa8183ca74772047c4b6fff2459e60a2d65b75425aaeac9b5d246cf27a1aa58; original notices retained. Local adaptation: hex dump removed from a comment. */

/* Complete [0x08061804, 0x08061BFC): 1016 bytes, 412 instructions, including
 * the switch table at 0x0806182C and the literal pools.
 *
 * Phase dispatcher of the script state at 0x0200F450: phases 0 and 8-11 are
 * handled here, every other phase calls its entry in data_08393918 (as
 * src/080617C4.c does).  The caller, src/080615E0.c, reads the result: 2 after
 * phase 8, else 0.
 */

typedef struct {
    u8 text[0x14];
    u8 status;
    u8 age;
    u8 count_16;
    u8 count_17;
    u8 count_18;
    u8 count_19;
    u16 flags;
} Entry08061804;

typedef struct {
    u16 current;
    u16 count;
    u16 entries[32];
    void *context;
    u8 unknown_48[5];
    u8 marker;
    u16 message;
    u8 mode;
    u8 timer;
    u8 unknown_52[2];
    u32 flags;
    u8 unknown_58[0x830];
    Entry08061804 *entry;
} CommandState;

typedef struct {
    Entry08061804 *current;
    u8 unknown_04[8];
    u16 field_0c;
    u8 unknown_0e[0xA1];
    u8 selected;
    u8 unknown_b0[0x1E];
    u16 item;
    u8 unknown_d0[0x7A8];
    Entry08061804 entries[16];
    u8 unknown_a38[0x111C];
    u32 flags;
    u8 unknown_1b58[0x76];
    u8 value_1bce;
    u8 value_1bcf;
} Cache08061804;

typedef struct {
    u8 unknown_00[0x94];
    u16 flags;
} Control08061804;

typedef struct {
    u8 unknown_00[0x219E];
    u16 item;           /* the halfword at 0x020020D0 + 0xCE */
} Global08061804;

extern CommandState *data_0200F450;
extern Cache08061804 g_state_020020D0;
extern Control08061804 g_state_0200F390;
extern Global08061804 g_state_02000000;
extern void (*data_08393918[])(void);
extern void func_080C9574(u16 index, u16 enabled);
extern u8 func_08064E2C(void);
extern u8 func_08064E54(void);
extern void func_080CE93C(u8 reset);
extern u8 func_08064DB4(void);
extern void func_08066028(void *context);
extern void func_08011C60(void);
extern void func_08065028(u32 value);

/* The run-list push of src/080633F8.c and src/080629DC.c. */
static inline void queue_command(CommandState *state, u16 command)
{
    state->current = command;
    state->entries[state->count++] = state->current;
}

u8 func_08061804(void)
{
    u8 selector = data_0200F450->current;

    switch (selector) {
    case 0: {
        /* Read through this local here and in the 0xB2 arm, and through
         * data_0200F450 elsewhere, as src/08064004.c and src/0806216C.c
         * mix the two.  With direct reads throughout the loads are the same
         * (r3 at 0x0806185E and the +0x888 address in r2 at 0x0806187A are
         * reused in the 0xB2 arm either way); only r6 and r7 swap
         * (0x0806185C-0x08061A44). */
        CommandState *state = data_0200F450;

        state->flags &= ~0x10;
        g_state_0200F390.flags &= ~0x100;
        state->entry = &g_state_020020D0.entries[g_state_020020D0.selected];
        g_state_020020D0.current = state->entry;
        if (g_state_020020D0.flags & 1) {
            u16 item = g_state_020020D0.item;

            func_080C9574(item + 0x2FF, 1);
            data_0200F450->entry->flags |= 1 << (item - 0x16D);
            if (func_08064E2C() || func_08064E54()) {
                data_0200F450->message = 0xB1;
                queue_command(data_0200F450, 9);
                queue_command(data_0200F450, 0x34);
                data_0200F450->current = 0x33;
                if (data_0200F450->entry->count_16 < 99)
                    data_0200F450->entry->count_16++;
            } else if ((s8)(g_state_020020D0.value_1bce - g_state_020020D0.value_1bcf) >= 0) {
                data_0200F450->message = 0xB3;
                queue_command(data_0200F450, 9);
                queue_command(data_0200F450, 0x34);
                data_0200F450->current = 0x33;
                if (data_0200F450->entry->count_18 < 99)
                    data_0200F450->entry->count_18++;
                func_080CE93C(1);
            } else {
                data_0200F450->message = 0xB4;
                queue_command(data_0200F450, 0xB);
                queue_command(data_0200F450, 0x34);
                data_0200F450->current = 0x33;
                if (data_0200F450->entry->count_19 < 99)
                    data_0200F450->entry->count_19++;
                func_080C9574(0x5A1, 0);
                func_080C9574(0x5A2, 0);
                func_080C9574(0x5A3, 0);
                func_080C9574(0x5A9, 1);
                func_080CE93C(0);
            }
        } else {
            state->message = 0xB2;
            if (state->entry->count_17 < 99)
                state->entry->count_17++;
            queue_command(data_0200F450, 0xB);
            queue_command(data_0200F450, 0x34);
            data_0200F450->current = 0x33;
        }
        data_0200F450->flags |= 2;
        break;
    }
    case 8:
        g_state_02000000.item = 0;
        data_0200F450->flags |= 8;
        data_0200F450->count = 0;
        data_0200F450->current = 0;
        return 2;
    case 9:
        g_state_020020D0.field_0c = func_08064DB4();
        data_0200F450->marker = 0xB;
        data_0200F450->timer = 0x90;
        data_0200F450->entries[data_0200F450->count++] = data_0200F450->current;
        queue_command(data_0200F450, 0xA);
        queue_command(data_0200F450, 0x37);
        data_0200F450->current = 0x31;
        break;
    case 10:
        data_0200F450->timer = 0x10;
        func_08066028(data_0200F450->context);
        queue_command(data_0200F450, 0xB);
        data_0200F450->current = 0x32;
        break;
    case 11:
        data_0200F450->message = 0xCB;
        queue_command(data_0200F450, 8);
        queue_command(data_0200F450, 0x37);
        queue_command(data_0200F450, 0x34);
        queue_command(data_0200F450, 0x36);
        queue_command(data_0200F450, 0x3C);
        queue_command(data_0200F450, 0x34);
        data_0200F450->current = 0x35;
        break;
    default:
        data_08393918[selector]();
        break;
    }
    if (data_0200F450->flags & 2)
        func_08011C60();
    func_08065028(0);
    return 0;
}
