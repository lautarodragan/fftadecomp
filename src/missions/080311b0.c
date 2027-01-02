/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080311B0.c
 * Original SHA-256: 6b2af7edef54fb86571a38028f26cd495cd5c674d67c7a1d65bd091ca08a3248
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x080311B0: 180 target bytes, including literal pool. */
#include "abi/upstream/shubshub/ffta.h"
typedef struct {
    u8 unknown_00[0x78];
    u32 pool;
    u8 unknown_7c[0x1c];
    void *buffer_98;
    u8 unknown_9c[0xb6c];
    void *buffer_c08;
} CompactSceneDisplayWorkspace;
typedef struct {
    u32 unknown_00;
    void *allocation;
} SceneDisplayAuxiliarySlotView;
extern u8 gTitleResult[];
extern void *gSceneDisplayArenaPool __asm__("data_0200F38C");
extern CompactSceneDisplayWorkspace *gSceneDisplayWorkspace __asm__("g_state_03002810");
extern SceneDisplayAuxiliarySlotView gSceneDisplayAuxiliarySlot __asm__("data_03000E30");
extern void *InitializeHeap(void *, u32);
extern void *AllocateMemory(void *, u32);
extern void GetAllocationSize(void *, void *);
extern void CpuSet(const void *, void *, u32);
void InitializeCompactSceneDisplayWorkspace(void) __asm__("func_080311B0");
void InitializeCompactSceneDisplayWorkspace(void)
{
    u16 first, second, third;
    void *buffer_98;
    void **pool;
    CompactSceneDisplayWorkspace **state;
    SceneDisplayAuxiliarySlotView *other;
    gSceneDisplayArenaPool = InitializeHeap(gTitleResult, 0xB880);
    pool = &gSceneDisplayArenaPool;
    state = &gSceneDisplayWorkspace;
    buffer_98 = AllocateMemory(*pool, 0x7570);
    *state = buffer_98;
    {
        u16 *source = &first;
        *source = 0;
        CpuSet(source, buffer_98, 0x01003AB8);
    }
    (*state)->pool = (u32)*pool;
    buffer_98 = AllocateMemory(*pool, 0x1840);
    (*state)->buffer_98 = buffer_98;
    {
        u16 *source = &second;
        *source = 0;
        CpuSet(source, buffer_98, 0x01000C20);
    }
    buffer_98 = AllocateMemory(*pool, 0x740);
    other = &gSceneDisplayAuxiliarySlot;
    other->allocation = buffer_98;
    {
        u16 *source = &third;
        *source = 0;
        CpuSet(source, buffer_98, 0x010003A0);
    }
    (*state)->buffer_c08 = AllocateMemory(*pool, 0xF68);
    GetAllocationSize((void *)(*state)->pool, (*state)->buffer_98);
}
