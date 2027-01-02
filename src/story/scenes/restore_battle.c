/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08123D50.c
 * Original SHA-256: 2c4479f3c61c548ba096ffa3e4374096e4e4cb139a78bd514d1aa5ffa20993f4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_0000[0x2190];
    u8 field_2190;
} State08123D50;

typedef struct {
    u8 unknown_00[0x94];
    u16 field_94;
} Control08123D50;

extern State08123D50 g_state_02000000;
extern Control08123D50 gTitleResult;
extern Table data_03002710;

void SetGameModeStackToBattle(u8 value);
void func_08096BA0(void);
u8 func_080C95A8(u16 index);
void func_080BD11C(u8 value);
void *func_08096D7C(void);
void func_0809AB14(void *object);
void SetAllTeamsStance(void);
void func_08024758(void *object);
void CreateSceneWalkers(void);
void func_080231E8(u8 index, u8 *flag);
void func_08096E78(u8 index, u8 *flag);
void func_080D36B0(void *context, u8 *state);
void func_080231F4(u8 index, u8 *flag);
void func_0802326C(void *context, u8 *state);

/* 0x08123D50..0x08123E00: complete 176-byte target.
 */
void RestoreBattle(void)
{
    Control08123D50 *state;
    Table *table;

    SetGameModeStackToBattle(g_state_02000000.field_2190 != 2);
    state = &gTitleResult;
    state->field_94 |= 0x80;
    func_08096BA0();
    func_080BD11C(func_080C95A8(0x35));
    func_0809AB14(func_08096D7C());
    SetAllTeamsStance();
    func_08024758(state->unknown_00 + 0x1C);
    CreateSceneWalkers();
    table = &data_03002710;
    func_08006ADC(table, 4, (u32)func_080231E8);
    func_08006ADC(table, 2, (u32)func_08096E78);
    func_08006ADC(table, 5, (u32)func_080D36B0);
    func_08006ADC(table, 6, (u32)func_080231F4);
    func_08006ADC(table, 7, (u32)func_0802326C);
}
