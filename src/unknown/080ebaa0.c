/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080EBAA0.c
 * Original SHA-256: 7e92563a7289aecd1bf91432a63222ab9ac62c77788bed35828101fb88b60725
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x080EBAA0 - 182 bytes.
 */
#include "symbol-map/unknown_rom.h"
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u16 phase;
    u16 unknown_02;
    u32 value;
} Descriptor080EBAA0;

typedef struct {
    u16 countdown;
    u16 unknown_02;
    void *first_child;
    void *second_child;
    u32 value;
    void *third_child;
} Payload080EBAA0;

extern void *func_080D4704(const void *record, void *parent);
extern void *func_080D3E9C(const void *record, void *parent);
extern void *func_080DFD68(u8 value, u16 duration, void *parent);
extern void func_080EDB80(u32 value);
extern void *func_080D4774(void *child);
extern void *func_080D3F08(void *child);
extern void *func_080DFED8(void *child);

u32 func_080EBAA0(void *task, Descriptor080EBAA0 *descriptor,
                  Payload080EBAA0 *payload)
{
    switch (descriptor->phase) {
    case 0:
        payload->value = descriptor->value;
        payload->countdown = 40;
        break;
    case 1:
        break;
    case 0x100:
        if (--payload->countdown == 0) {
            payload->first_child = func_080D4704((const void *)data_08949034, task);
            payload->second_child = func_080D3E9C((const void *)data_0894D700, task);
            payload->countdown = 120;
            descriptor->phase++;
        }
        break;
    case 0x101:
        if (payload->countdown != 0) {
            if (--payload->countdown != 0)
                break;
            payload->third_child = func_080DFD68(0, 30, task);
            func_080EDB80(payload->value);
        }
        if ((payload->first_child = func_080D4774(payload->first_child)) == 0 &&
            (payload->second_child = func_080D3F08(payload->second_child)) == 0 &&
            (payload->third_child = func_080DFED8(payload->third_child)) == 0)
            descriptor->phase = 2;
        break;
    }
    return 0;
}
