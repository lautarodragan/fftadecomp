#include "abi/upstream/shubshub/headers-bad4d0d19d61/control_flags.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0804D86C.c; SHA256 208b04f32cbbcf3d3bbcc3b00c7688d4afe4c42d4f13552d1bae8874d43dd484; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x0804D86C, 0x0804D91C): 176 bytes including the jump table.
 */

extern void func_0804D9D0(void);
extern void func_0804DBF8(void);
extern void func_0804DD54(void);
extern void func_0804DDCC(u8 fade_in, u16 speed);
extern void func_0804DE8C(void);
extern u8 func_0804DF08(void);

void func_0804D86C(void *unused, u8 *state)
{
    switch (*state) {
    case 8:
        g_control_flags_03000940.display |= 0x1C00;
        *state = 9;
        break;
    case 0:
        func_0804D9D0();
        *state = 1;
        break;
    case 1:
        func_0804DBF8();
        *state = 2;
        break;
    case 2:
        func_0804DD54();
        *state = 6;
        break;
    case 6:
        func_0804DDCC(1, 12);
        *state = 3;
        break;
    case 3:
        if (func_0804DF08())
            *state = 5;
        break;
    case 5:
        func_0804DE8C();
        *state = 8;
        break;
    case 7:
        func_0804DDCC(0, 12);
        *state = 4;
        break;
    case 4:
        if (func_0804DF08())
            *state = 8;
        break;
    case 9:
        break;
    }
}
