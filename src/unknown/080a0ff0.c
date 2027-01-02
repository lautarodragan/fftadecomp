/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080A0FF0.c
 * Original SHA-256: a20da5679e602c5f2864e3cb82758ebab4b786816b37ab2b271a06610b90e6b3
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct TransferRecord TransferRecord;
typedef void (*BufferCopier)(void *destination, const void *source, u32 size);

typedef struct {
    s16 from[3];
    s16 to[3];
    void *owner;
    u16 tile;
    void *menu;
    void *object;
    void *sprite;
    u8 transfer[0x1C];
    void *graphics;
    u8 palette[8];
} State080A0FF0;

extern void (*data_08394030[])(void *, void *);
extern BufferCopier const gCopyBytes[];
extern const u8 data_083943B4[8];
extern const void *const data_083943BC[];
extern void *func_08021B1C(void *owner);
extern s32 func_08021C90(void *owner, u32 alternate, s32 step);
extern void *func_08021B9C(void *menu);
extern void func_08021C84(void *object, u16 first, u16 second);
extern void *func_0808F79C(void);
extern u32 func_08021DA0(void *object, void *value);
extern void func_08021D98(void *menu, void *object);
extern void func_08021DE4(void *object, u16 clear, u16 set);
extern void *func_08022840(u32 size);
extern u16 ArcTan2(s16 horizontal, s16 vertical);
extern s32 DecodeDictionaryEntries(const void *data, u8 *output, u16 start, u16 count);
extern void QueueDmaCopy32(TransferRecord *entry, const void *source,
                          void *destination, u16 words);

/* Complete [0x080A0FF0, 0x080A10D4): 228 bytes.
 */
void func_080A0FF0(State080A0FF0 *state)
{
    s32 tile;
    s32 to_x;
    s32 from_x;
    s32 to_z;
    s32 from_z;
    u32 direction;

    state->menu = func_08021B1C(state->owner);
    tile = func_08021C90(state->owner, 1, 0x20);
    state->tile = tile;
    state->object = func_08021B9C(state->menu);
    func_08021C84(state->object, tile, 0x20);
    state->sprite = func_0808F79C();
    data_08394030[0](state->sprite, state->menu);
    gCopyBytes[0](state->palette, data_083943B4, sizeof(state->palette));
    func_08021DA0(state->object, state->palette);
    func_08021D98(state->menu, state->object);
    func_08021DE4(state->object, 0, 0x40);
    state->graphics = func_08022840(0x400);
    to_x = state->to[0];
    from_x = state->from[0];
    to_z = state->to[2];
    from_z = state->from[2];
    direction = ArcTan2(to_x - from_x, to_z - from_z) >> 8;
    direction = ((direction + 8) & 0xFF) >> 4;
    DecodeDictionaryEntries(data_083943BC[direction], state->graphics, 0, 0);
    QueueDmaCopy32((TransferRecord *)state->transfer, state->graphics,
                  (u8 *)0x06010000 + (state->tile << 5), 0x100);
}
