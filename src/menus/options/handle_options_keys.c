/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/08009140.c
 * Original SHA-256: 1bb5e6f1024b7bb4ac7478888867ccd41dae7016b75fa4f259536fa8512146bf
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
/* 0x08009140 - 316 target bytes, including four internal literal words. */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[0x18];
    u16 field_18;
    u16 field_1A;
} ClampState08017B68;

typedef struct {
    u8 unknown_00[0x15];
    u8 field_15;
    u8 unknown_16;
    u8 field_17;
    u16 field_18;
    u16 field_1A;
    u16 field_1C;
} ClampState08017B9C;

typedef struct {
    u8 unknown_00[0x10];
    u8 (*rows)[32];
} Display08009140;

typedef struct {
    u8 unknown_00[0x11];
    s8 selection;
} Panel08009140;

typedef struct {
    u8 current;
    u8 count;
    u8 unknown_02;
    u8 enabled;
} Entry08009140;

typedef struct {
    u8 unknown_00[0x18];
    Display08009140 *display;
    u8 unknown_1C[0x2d4];
    ClampState08017B9C control;
    Panel08009140 panel;
    u8 unknown_324[0x14];
    Entry08009140 entries[10];
    u8 unknown_360[0x186c];
    u8 settings[4];
} State08009140;

typedef struct {
    u16 unknown_00;
    u16 pressed;
    u16 repeated;
} Input08009140;

s32 AreBytesDifferent(const void *first, const void *second, s32 size);
void PlaySoundOn(s32 player_id, u16 song_id);
u16 GetListIndex(ClampState08017B68 *state, u32 index);
u16 GetListRowTile(ClampState08017B9C *state, u32 index);
u8 GetOrChangeOption(u8 index, u8 query);
u8 DrawOptionValue(u8 index, u8 *destination);
void DrawOptionRow(s8 index);
void PlaySound(u16 sound);
u8 MoveOptionsCursor(u16 input);

extern State08009140 *gOptionsMenu;
extern Input08009140 gKeys;
extern const u8 g_object_02002FC0[];

u8 HandleOptionsKeys(void)
{
    State08009140 **current = &gOptionsMenu;
    Panel08009140 *panel = &(*current)->panel;
    ClampState08017B9C *control = &(*current)->control;
    Input08009140 *input = &gKeys;
    u16 pressed = input->pressed;
    u16 repeated = input->repeated;
    u16 selected;
    u8 *destination;
    Entry08009140 *entry;
    u8 previous;

    if (pressed & 2) {
        if (AreBytesDifferent((*current)->settings, g_object_02002FC0, 4) == 0) {
            PlaySoundOn(1, 0x69);
            return 2;
        }
        return 4;
    }
    if (pressed & 1) {
        selected = GetListIndex((ClampState08017B68 *)control, panel->selection);
        destination = (*current)->display->rows[
            GetListRowTile(control, panel->selection)];
        entry = &(*current)->entries[(s16)selected];
        if (entry->enabled == 0) {
            PlaySoundOn(1, 0x6b);
            return 0;
        }
        if (entry->count == 0)
            return 3;
        previous = GetOrChangeOption(9, 1);
        entry->current++;
        if (entry->current >= entry->count)
            entry->current = 0;
        selected = (u8)selected;
        if (DrawOptionValue(selected, destination)) {
            entry = &(*current)->entries[9];
            GetOrChangeOption(selected, 0);
            if (previous != GetOrChangeOption(9, 1)) {
                entry->enabled = previous;
                if ((s16)control->field_1A > 2)
                    DrawOptionRow(6);
            }
            PlaySound(0x64);
        }
        return 0;
    }
    return MoveOptionsCursor(repeated);
}
