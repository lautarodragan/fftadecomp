/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/08009414.c
 * Original SHA-256: 11916c712cad4e9f82465d0e52a9452dbeec8784f04897705aea8496b5a9ccf8
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef void (*BufferInitializer)(void *destination, u32 size);

typedef struct {
    u8 unknown_00[0x10];
    u8 *buffer;
} Display08009414;

typedef struct {
    u16 unknown_00;
    u16 row;
    u8 unknown_04[0x14];
    Display08009414 *display;
    u8 unknown_1C[8];
    u8 renderer[0x33C];
    u8 descriptor[0x80];
    u8 scratch[0x2E8];
    u8 work[0xB00];
} State08009414;

extern State08009414 *gOptionsMenu;
extern BufferInitializer const gClearBytes[];
extern const u8 g_table_084E8FD4[];

extern u16 LoadText(u8 *destination, const u8 *table, u8 *workspace,
                       u16 index, u8 *status, u8 *mode);
extern void DrawTextBlock(void *renderer, void *destination,
                         const u8 *descriptor, u8 width,
                         u8 first, u8 second, u32 style,
                         const void *source, u16 flags);
extern void CpuSet(const void *source, void *destination, u32 control);

void DrawOptionHelp(u8 index)
{
    State08009414 **current = &gOptionsMenu;
    u8 *destination = (*current)->display->buffer + (*current)->row * 32 + 0x2680;
    u8 *descriptor;
    u8 *scratch;

    gClearBytes[0]((*current)->work, 0xB00);
    descriptor = (*current)->descriptor;
    scratch = (*current)->scratch;
    LoadText(descriptor, g_table_084E8FD4, scratch, index, 0, 0);
    DrawTextBlock((*current)->renderer, (*current)->work, descriptor, 22,
                   0, 0, 0, 0, 0);
    CpuSet((*current)->work, destination, 0x580);
}
