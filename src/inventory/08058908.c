/* 0x08058908..0x08058C0C, 772 bytes and 321 reachable Thumb instructions.
 */
#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08058908.c; SHA256 9ee98d94d31d03f18afbced69a92c781c2b467c4cd15b59c918e6dba3ae12579; original notices retained. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u16 field_00 : 5;
    u16 field_05 : 5;
    u16 field_0A : 5;
    u16 field_0F : 5;
    u16 field_14 : 5;
    u16 field_19 : 5;
    u16 field_1E : 5;
    u16 field_23 : 5;
    u16 field_28 : 5;
    u16 limit : 8;
    u16 unknown_35 : 3;
} __attribute__((packed)) ProgressionInfo;

typedef struct {
    u32 name;
    u8 unknown_04;
    u8 appearance;
    u16 field_06 : 8;
    u16 level : 8;
    u16 health : 10;
    u16 magic : 10;
    u16 attack : 11;
    u16 defense : 11;
    u16 power : 11;
    u16 resistance : 11;
} __attribute__((packed)) ProgressionRecord;

typedef struct {
    u8 unknown_0000[0x2E78];
    ProgressionRecord records[20];
} ProgressionState;

typedef struct {
    u8 unknown_00[0x7C];
    void *item;
    void *context;
    u8 unknown_84[0x1001];
    u8 field_1085;
    u8 field_1086;
    u8 unknown_1087;
    u8 field_1088;
} State08029CD8;

typedef struct {
    u8 unknown_000[0x79A];
    u8 value;
} State0802B554;

typedef struct {
    u8 unknown_0000[0x1414];
    State0802B554 message;
    u8 unknown_1BB0[0x1BC0 - 0x1414 - sizeof(State0802B554)];
    State08029CD8 control;
} MenuState;

extern ProgressionState g_state_02000000;
extern const ProgressionInfo data_08528C24[];
extern MenuState *data_0200F428;
extern void func_08029CD8(State08029CD8 *state, u8 first, u8 second);
extern void func_0802B554(State0802B554 *state, u8 value);
extern u16 func_080CC348(u8 category, u16 id, u8 count);
extern u32 func_080CC3C8(u8 category, u8 index);

static inline void show_message(u8 style, u8 message)
{
    func_08029CD8(&data_0200F428->control, style, 4);
    func_0802B554(&data_0200F428->message, message);
}

void func_08058908(u8 category, u16 id, u8 count)
{
    if (g_state_02000000.records[category].level > 99) {
        u32 gain = 0;
        u16 index = id - 0x16A;

        if (data_08528C24[index].limit > 99)
            gain = (u8)func_080CC3C8(category, index) * count;
        if (gain < 10) {
            show_message(32, 0x9C);
        } else {
            u16 increase;
            show_message(24, 0x9B);
            increase = gain / 10;
            if (g_state_02000000.records[category].attack + increase > 999)
                g_state_02000000.records[category].attack = 999;
            else
                g_state_02000000.records[category].attack += increase;
            if (g_state_02000000.records[category].defense + increase > 999)
                g_state_02000000.records[category].defense = 999;
            else
                g_state_02000000.records[category].defense += increase;
            if (g_state_02000000.records[category].power + increase > 999)
                g_state_02000000.records[category].power = 999;
            else
                g_state_02000000.records[category].power += increase;
            if (g_state_02000000.records[category].resistance + increase > 999)
                g_state_02000000.records[category].resistance = 999;
            else
                g_state_02000000.records[category].resistance += increase;
        }
    } else {
        u16 gain = func_080CC348(category, id, count);
        g_state_02000000.records[category].level += gain;
        if (!gain)
            show_message(12, 0x9D);
        else if (gain < 20)
            show_message(32, 0x9C);
        else
            show_message(24, 0x9B);
    }
}
