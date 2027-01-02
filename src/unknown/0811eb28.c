/* 0x0811EB28: complete 264-byte function, including the literal pool.
 */
#include "abi/upstream/shubshub/headers-bad4d0d19d61/control_flags.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0811EB28.c; SHA256 08560fa2fd6604dd0a7e582f677b8002bd7f1efefa11dd3580aa332efb9b1c34; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u16 phase;
    u8 unknown_02[0x12];
    u16 first;
} Descriptor0811EB28;

/* 8 bytes: func_0811ECD0 registers this callback with payload size 8. */
typedef struct {
    u8 enabled;
    u8 unknown_01[3];
    void *transition;
} Payload0811EB28;

extern const u8 data_088EB4A4[];
extern u8 data_06005000[];
extern u8 data_06005800[];
extern void func_080D45D0(const void *rows, u8 index, u8 bank, u8 first_row, u8 count);
extern void *func_080D8A58(u8 mode, u8 palette, void *first_destination,
                           void *second_destination, void *parent);
extern void *func_080D8AEC(void *task);
extern void func_080D8A98(u16 *first_output, u16 *second_output);
extern void GetMapPriorities(u8 *first, u8 *second);
extern void func_080D74E0(u8 first, u8 second, u8 third, s16 x, s16 y,
                          void *first_buffer, void *second_buffer);
extern u16 GetBackgroundDisplayBit(u8 index);

u32 func_0811EB28(void *task, Descriptor0811EB28 *descriptor,
                  Payload0811EB28 *payload)
{
    u16 x, y;
    u8 first, second;

    switch (descriptor->phase) {
    case 0:
        payload->enabled = descriptor->first;
        if (payload->enabled == 1)
            func_080D45D0(data_088EB4A4, 6, 0, 0, 1);
        break;
    case 1:
        /* The ROM tests phase 1 on its own (0x0811EB34) and does nothing. */
        break;
    case 0x100:
        payload->transition = func_080D8A58(payload->enabled != 0, 6,
                                            data_06005000, data_06005800, task);
        descriptor->phase++;
        break;
    case 0x101:
        payload->transition = func_080D8AEC(payload->transition);
        if (payload->transition == 0) {
            func_080D8A98(&x, &y);
            GetMapPriorities(&first, &second);
            func_080D74E0(2, 0, second, x, y, (void *)0x06000000, data_06005800);
            func_080D74E0(3, 0, first, x, y, (void *)0x06000000, data_06005000);
            gDisplayRegisters.display |= GetBackgroundDisplayBit(2);
            gDisplayRegisters.display |= GetBackgroundDisplayBit(3);
            descriptor->phase = 2;
        }
        break;
    }
    return 0;
}
