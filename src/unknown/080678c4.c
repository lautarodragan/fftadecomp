/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080678C4.c
 * Original SHA-256: df7d5e9a2e4eef179766350032fa07569522d72bfc67c0513e13cbb01425aa79
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef union {
    u16 *halfwords[0];
    u8 *bytes[0];
    u16 values[0][2];
} Entry080678C4;

typedef struct {
    u8 unknown_00[0x424];
    Entry080678C4 entries;
} Table080678C4;

typedef struct {
    Table080678C4 *table;
    u8 unknown_04[4];
    u8 mode;
} State080678C4;

typedef struct {
    u8 unknown_00[2];
    u8 category;
    u8 unknown_03[13];
} Category080678C4;

extern const Category080678C4 g_table_08521214[];
extern void *func_08005B28(u32 size);
extern void func_08005B40(void *buffer);
extern void func_080CB9B0(void *buffer, u32 category);
extern void func_080CB980(void *buffer, u32 id);
extern void func_0814186C(const void *source, void *destination, u32 control);

/* Complete target [0x080678C4, 0x08067994), 208 bytes.
 */
u8 *func_080678C4(State080678C4 *state, void *output, u16 index)
{
    u8 *destination = output;
    void *buffer;

    switch (state->mode) {
    case 3:
        buffer = func_08005B28(0x80);
        func_080CB9B0(buffer, 0x12);
        func_0814186C(buffer, destination, 0x40);
        func_08005B40(buffer);
        destination += 0x80;
        break;
    case 4:
        buffer = func_08005B28(0x80);
        func_080CB980(buffer, *state->table->entries.halfwords[index]);
        func_0814186C(buffer, destination, 0x40);
        func_08005B40(buffer);
        destination += 0x80;
        break;
    case 5:
        {
            const Category080678C4 *entry;
            u16 id;

            buffer = func_08005B28(0x80);
            entry = &g_table_08521214[state->table->entries.bytes[index][0]];
            id = entry->category ? 0x18A + entry->category : 0;
            func_080CB980(buffer, id);
            func_0814186C(buffer, destination, 0x40);
            func_08005B40(buffer);
            destination += 0x80;
        }
        break;
    case 6:
        buffer = func_08005B28(0x80);
        func_080CB980(buffer, state->table->entries.values[index][0] > 0x55 ? 0x18A : 0x189);
        func_0814186C(buffer, destination, 0x40);
        func_08005B40(buffer);
        destination += 0x80;
        break;
    }
    return destination;
}
