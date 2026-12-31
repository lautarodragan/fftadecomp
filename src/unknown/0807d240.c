/* The ability-choice controller (19 states, the jump table's entry 18 is the
 * exit), a reduced variant of src/unknown/0807c7e8.c: [0x0807D240,
 * 0x0807D8EA), 1,706 bytes plus 2 of trailing alignment.  Plain C.
 *
 * Disclosed levers (shape choices that the output depends on):
 * - The choice-list build in states 0/1 and 2 goes through two inline
 *   helpers.  Inside an inline body the constant field offsets reach reload
 *   as (plus reg const), so loop.c never sees them as movable constants and
 *   the loop reloads them on every pass, as the original does; the loop
 *   itself stays in the caller so the ids array is indexed from the frame.
 * - The selection pointer `sel` is taken before `i = 0` and passed to both
 *   helpers; this gives the original's pointer copies and lets i share the
 *   zero with the cleared selection.
 * - The id is an int local (an u8 parameter or local adds a copy).
 * - DRAW_CHOICE_ROWS is a plain block (see there).
 * The case bodies are in the original's ROM order (3, 0/1, 2, 4, 7, 9, 10,
 * 11, 17, 18). */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

struct ChoiceUnitSnapshot {
    u8 unknown0[264];
};
struct ChoiceUnit {
    u8 unknown0[53];
    u8 choice_id;
};
struct ChoiceContext {
    u8 unknown0[0x45c];
    u8 field45c[0x561 - 0x45c];
    u8 source_index;
    u8 unknown562[0x95d - 0x562];
    u8 choice_visible;
    u8 unknown95e[0xbf9 - 0x95e];
    u8 category;
    u8 unknownbfa[0xc1f - 0xbfa];
    u8 fieldc1f;
    u8 unknownc20[0x1131 - 0xc20];
    u8 cycling_enabled;
    u8 choice_count;
    u8 choice_index;
    u8 choice_ids[0x1be4 - 0x1134];
    struct ChoiceUnitSnapshot unit_snapshot;
    u8 unknown1cec[0x1d04 - 0x1cec];
    u8 choice_active;
    u8 unknown1d05[7];
    struct ChoiceUnit *unit;
    u8 unknown1d10[0x2cbe - 0x1d10];
    u8 saved_index;
    u8 unknown2cbf[0x2d86 - 0x2cbf];
    u8 input_phase;
    u8 unknown2d87[11];
    u16 pressed;
    u8 unknown2d94[0x2e1c - 0x2d94];
    void *display;
};
struct ChoiceRuntime { u8 active; u8 unknown1[659]; s8 transition_height; };
struct ChoiceRuntimeRecord { u8 active; u8 unknown1[75]; };

extern struct ChoiceContext *data_03002818;
extern struct ChoiceRuntime data_030009E0;
extern struct ChoiceRuntimeRecord gUnitChoiceRuntimeRecords[] __asm__("data_030009E0");
extern u8 data_0200F235;
extern u8 data_0200F236;
extern void func_081443FC(void *destination, const void *source, u32 bytes);
extern void func_0807BA3C(void);
extern void func_0807C00C(u32 delay);
extern u8 func_08089D64(void *field);
extern void func_0807B928(u32 mode, u32 category, void *display);
extern void func_0807BDF8(u32 choice, u32 mode);
extern void func_0808136C(u32 mode, void *display, u32 layer, u32 option, u32 zero0, u8 transfer_mode);
extern u16 *func_0808B8E4(u32 layer, u32 mode, int x, int y);
extern void func_0808B858(int layer, u16 *position, u16 start, u16 length);
extern void func_0807B858(void);
extern u32 func_080C8EBC(struct ChoiceUnit *unit, u8 *output);
extern u32 func_0807C28C(void *display, int *selected_index);
extern u32 func_08083FB0(u32 mode);
extern void func_08141540(u32 sound);
extern void func_0808A604(u32 layer, u32 state);

/* A plain block, not do { } while (0): the extra loop level would double the
 * weighted references of the display offset and the zero constant. */
#define DRAW_CHOICE_ROWS() { \
    int row, remaining; \
    func_0808136C(1, data_03002818->display, 7, 0, 0, 0); \
    row = 2; \
    remaining = 4; \
    do { \
        func_0808B858(7, func_0808B8E4(7, 1, 0, row), 0, 20); \
        row += 2; \
        remaining--; \
    } while (remaining >= 0); \
}

/* Clears the selection and enumerates the unit's choices into ids. */
static inline int GetChoices(u8 *ids, int *selected)
{
    *selected = 0;
    return (u8)func_080C8EBC(data_03002818->unit, ids);
}

/* Records choice i; remembers it as selected when it is the snapshot's id. */
static inline void AddChoice(int i, int id, int *selected)
{
    if (id == data_03002818->unit_snapshot.unknown0[53])
        *selected = i;
    data_03002818->choice_ids[i] = id;
}

void CoreScene34_0007D240(void *unused, u8 *state)
{
    u8 ids[256];
    int selected_rebuild, selected_resume, selected_refresh;
    int count, i, ordinal;
    int *sel;

    switch (*state) {
    case 3:
        func_081443FC(&data_03002818->unit_snapshot, data_03002818->unit, 264);
        data_03002818->choice_visible = 0;
        data_03002818->fieldc1f = func_08089D64(data_03002818->field45c);
        func_0807BA3C();
        func_0807C00C(30);
        func_0807B928(data_03002818->cycling_enabled, data_03002818->category,
                      data_03002818->display);
        func_0807BDF8(data_03002818->choice_ids[data_03002818->choice_index],
                      data_03002818->cycling_enabled);
        DRAW_CHOICE_ROWS();
        func_0807B858();
        data_0200F235 = 7;
        *state = 10;
        break;
    case 0:
    case 1:
        data_03002818->choice_index = 1;
        data_03002818->choice_visible = 0;
        func_081443FC(&data_03002818->unit_snapshot, data_03002818->unit, 264);
        data_03002818->fieldc1f = data_03002818->source_index;
        func_0807BA3C();
        func_0807C00C(30);
        data_03002818->category = 1;
        sel = &selected_rebuild;
        i = 0;
        count = GetChoices(ids, sel);
        for (ordinal = 0; ordinal < count; i++, ordinal++) {
            int id = ids[ordinal];
            AddChoice(i, id, sel);
        }
        data_03002818->choice_count = i;
        data_03002818->choice_index = selected_rebuild;
        func_0807C28C(data_03002818->display, &selected_rebuild);
        func_0807BDF8(data_03002818->choice_ids[data_03002818->choice_index],
                      data_03002818->cycling_enabled);
        DRAW_CHOICE_ROWS();
        func_0807B858();
        data_0200F235 = 7;
        *state = 10;
        break;
    case 2:
        data_03002818->choice_index = data_03002818->cycling_enabled;
        func_081443FC(&data_03002818->unit_snapshot, data_03002818->unit, 264);
        data_03002818->choice_visible = 0;
        func_0807BA3C();
        func_0807C00C(30);
        data_03002818->category = 1;
        sel = &selected_resume;
        i = 0;
        count = GetChoices(ids, sel);
        for (ordinal = 0; ordinal < count; i++, ordinal++) {
            int id = ids[ordinal];
            AddChoice(i, id, sel);
        }
        data_03002818->choice_count = i;
        data_03002818->choice_index = data_03002818->saved_index;
        func_0807C28C(data_03002818->display, &selected_resume);
        func_0807BDF8(data_03002818->choice_ids[data_03002818->choice_index],
                      data_03002818->cycling_enabled);
        DRAW_CHOICE_ROWS();
        func_0807B858();
        data_0200F235 = 7;
        *state = 10;
        break;
    case 4:
        func_0807C28C(data_03002818->display, &selected_refresh);
        func_0807BDF8(data_03002818->choice_ids[data_03002818->choice_index],
                      data_03002818->cycling_enabled);
        DRAW_CHOICE_ROWS();
        data_0200F235 = 7;
        *state = 10;
        break;
    case 7:
        if (func_08083FB0(1) == 255) {
            data_03002818->input_phase = 8;
            data_03002818->choice_active = 0;
            *state = 18;
            break;
        }
        {
            u16 pressed = data_03002818->pressed;
            if (pressed == 1) {
                func_08141540(100);
                func_0808A604(7, 5);
                data_03002818->choice_active = 0;
                *state = 18;
                break;
            }
            if (pressed == 2) {
                func_08141540(104);
                func_0808A604(7, 5);
                data_03002818->choice_active = 0;
                *state = 18;
                break;
            }
            if (data_03002818->cycling_enabled == 1 && data_03002818->choice_count > 1) {
                if (pressed == 16) {
                    if (data_03002818->choice_index >= data_03002818->choice_count - 1)
                        data_03002818->choice_index = 0;
                    else
                        data_03002818->choice_index++;
                    data_03002818->choice_active = 0;
                    data_0200F235 = 4;
                    *state = 11;
                } else if (pressed == 32) {
                    if (data_03002818->choice_index == 0)
                        data_03002818->choice_index = data_03002818->choice_count - 1;
                    else
                        data_03002818->choice_index--;
                    data_03002818->choice_active = 0;
                    data_0200F235 = 4;
                    *state = 11;
                }
            }
            if (data_03002818->input_phase == 6) {
                func_0808A604(7, 2);
                func_0808A604(8, 2);
            }
        }
        break;
    case 9:
        if (gUnitChoiceRuntimeRecords[data_0200F236].active == 0)
            *state = data_0200F235;
        break;
    case 10:
        if (data_030009E0.transition_height <= 20) {
            if (data_03002818->cycling_enabled == 1 && data_03002818->choice_count > 1)
                data_03002818->choice_active = 7;
            data_030009E0.transition_height = 20;
            *state = data_0200F235;
        } else
            data_030009E0.transition_height -= 2;
        func_0808A604(8, 3);
        break;
    case 11:
        if (data_030009E0.transition_height > 29) {
            data_030009E0.transition_height = 30;
            *state = data_0200F235;
        } else
            data_030009E0.transition_height += 2;
        func_0808A604(8, 3);
        break;
    case 17:
        func_0808A604(7, 5);
        *state = 18;
        break;
    case 18:
        break;
    }
}
