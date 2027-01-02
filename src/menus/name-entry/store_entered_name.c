#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0812A878.c; SHA256 7d39cd4684cc7c548da5273364f076329cb927cae6179ad04be94a00d2ed4272; original notices retained. */

typedef struct {
    u8 unknown_00[6];
    u16 variant;
    u8 unknown_08[0x30a];
    u8 text[18];
    u8 position;
    u8 index;
    u8 length;
    u8 unknown_327;
    u8 alternate;
    u8 unknown_329[3];
    void *window;
    u8 stage;
} State0812A5BC;

typedef void (*ClearBuffer)(void *destination, u32 size);
extern ClearBuffer const gClearBytes[];
extern void CpuSet(const void *source, void *destination, u32 control);

/* 0x0812A878..0x0812A91C, 164 bytes including the literal pool. */
void StoreEnteredName(State0812A5BC *state, void *destination)
{
    u8 name[20];
    u8 i;

    gClearBytes[0](name, sizeof(name));
    for (i = 0; i < 9; i++) {
        if (state->text[2 * i] != 0x40 || state->text[2 * i + 1] != 0x73) {
            CpuSet(&state->text[2 * i], name, (9 - i) & 0x1FFFFF);
            break;
        }
    }
    for (i = 8; (s8)i >= 0; i--) {
        /* 0812A8E2 clears an empty cell. 0812A8FC clears an encoded space. */
        if (name[2 * i] == 0) {
            name[2 * i] = 0;
            name[2 * i + 1] = 0;
        } else if (name[2 * i] == 0x40 && name[2 * i + 1] == 0x73) {
            name[2 * i] = 0;
            name[2 * i + 1] = 0;
        } else {
            break;
        }
    }
    CpuSet(name, destination, 10);
}
