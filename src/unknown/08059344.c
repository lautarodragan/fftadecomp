#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08059344.c; SHA256 556d40b2b08b08c59ac28d35c56a12ded75679decb69fae46a1854c36e015444; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x08059344, 0x080593E0): 156 bytes, 66 instructions and four
 * literal words.
 */
typedef struct __attribute__((packed)) {
    u32 name;
    u8 unknown_04;
    u8 appearance;
    u8 unknown_06[2];
    u32 health : 10;
    u32 magic : 10;
    u32 attack : 11;
    u32 defense : 11;
    u32 power : 11;
    u32 resistance : 11;
} UnitTemplate;

typedef struct {
    u8 unknown_0000[0x2E78];
    UnitTemplate templates[256];
} GameState;

typedef struct {
    u8 unknown_00[0x1084];
    u8 value_1084;
    u8 value_1085;
    u8 value_1086;
    u8 value_1087;
    u8 value_1088;
    u8 value_1089;
    u8 value_108a;
    u8 value_108b;
} State08029864;

typedef struct {
    u8 unknown_0000[0x1BC0];
    State08029864 control;
} MenuContext;

extern MenuContext *data_0200F428;
extern GameState g_state_02000000;
extern u8 func_080CCB08(u8 index);
extern u32 func_080CCB28(u8 index);
extern void func_08029864(State08029864 *state, u8 a, u8 b, u8 c,
                          u8 d, u8 e, u8 f, u8 g, u8 h, u8 i);
extern void func_0802A370(u8 x, u8 y, u8 width, u8 height);

void func_08059344(u8 index, u8 x, u8 y)
{
    u8 first = func_080CCB08(index);
    u8 second = func_080CCB28(index);

    func_08029864(&data_0200F428->control, x, y, 8,
                  g_state_02000000.templates[index].appearance, first, 0,
                  second, g_state_02000000.templates[index].name ? 1 : 2, 0);
    func_0802A370(x, y, 10, 10);
}
