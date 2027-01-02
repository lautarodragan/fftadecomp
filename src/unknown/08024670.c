/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08024670.c
 * Original SHA-256: 307cbd4cb83332422fbf93c926f45521951230f3336f46ee4ea97e47d67553a1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct TableSlot {
    u16 unknown_00;
    u8 count;
    u8 index;
    u32 unknown_04;
    u32 *words;
    u8 *flags;
} TableSlot;

typedef struct InputState {
    u8 unknown_00[7];
    u8 flags;
} InputState;

extern TableSlot data_03002710;
extern TableSlot gVBlankRoutine2;
extern TableSlot gVBlankRoutines;
extern u8 *data_03002778;
extern InputState gKeys;
extern u16 gDisplayRegisters;
extern void RemoveRoutine(TableSlot *table, u8 index);
extern void ResumeRoutine(TableSlot *table, u8 index);
extern void func_08022854(u8 *object);
extern void BlackenScreen(void);
extern void WaitForVBlank(void);
extern void func_08022874(void);
extern void func_0802292C(u32 value);
extern void func_08022A04(u32 value);
extern void func_08022C44(u8 timer);
extern void ShowMapLayers(void);
extern void RequestMapRedraw(void);

/* 08024670..08024758: 232 bytes, 80 instructions, including literal pools. */
void func_08024670(u8 reset)
{
    TableSlot *table;
    u16 display;

    RemoveRoutine(&data_03002710, 8);
    func_08022854(data_03002778);
    data_03002778 = 0;
    RemoveRoutine(&gVBlankRoutines, 0);
    RemoveRoutine(&gVBlankRoutines, 1);

    if (reset) {
        BlackenScreen();
        WaitForVBlank();
        func_08022874();
        func_0802292C(5);
    } else {
        func_08022A04(1);
    }

    gVBlankRoutine2.index = 0;
    ResumeRoutine(&gVBlankRoutine2, 0);
    func_08022C44(6);
    gKeys.flags |= 1;
    table = &data_03002710;
    table->index = 0;
    ResumeRoutine(table, 0);
    ResumeRoutine(table, 4);
    ResumeRoutine(table, 2);
    ResumeRoutine(table, 5);
    ResumeRoutine(table, 6);
    ResumeRoutine(table, 7);
    ResumeRoutine(table, 3);

    display = gDisplayRegisters | 0xF00;
    display |= 0x1040;
    gDisplayRegisters = display;
    ShowMapLayers();
    RequestMapRedraw();
}
