/* UpdateUnitChoiceController, 0x0807C7E8 (2,648 bytes). Plain C.
 *
 * The unit-choice controller of 19 states (18 is the exit); the reduced
 * variant 0x0807D240 (src/unknown/0807d240.c) has the same structure. States
 * 0 to 6 rebuild the list and redraw, 7 reads the input, 9 to 15 wait for the
 * record task or move the window, 17 leaves.
 *
 * Choices the output depends on: BuildChoiceList and AddChoice are inline
 * (their constant field offsets are then reloaded in the loop instead of
 * hoisted), the tile clear's source is a volatile local, and the two tile
 * helpers only pass their arguments on, which puts the large constants after
 * the stack argument and after the source pointer. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
/* Only these physical fields are interpreted; the rendering objects stay opaque. */
struct AbilityListObject;
struct ChoiceUnitSnapshot {
    u8 unknown0[8];
    u8 graphic_id;
    u8 unknown9[53-9];
    u8 choice_id;
    u8 unknown54[264-54];
};
struct UnitChoiceContext {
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
    struct ChoiceUnitSnapshot *unit;
    u8 unknown1d10[0x2cbe - 0x1d10];
    u8 saved_index;
    u8 unknown2cbf[0x2d86 - 0x2cbf];
    u8 input_phase;
    u8 unknown2d87[11];
    u16 pressed;
    u8 unknown2d94[0x2e1c - 0x2d94];
    struct AbilityListObject *display;
};
struct ChoiceRuntime { u8 unknown0[660]; s8 transition_height; };
struct ChoiceRuntimeRecord { u8 active; u8 unknown1[75]; };
extern struct UnitChoiceContext *gUnitChoiceContext;
extern struct ChoiceRuntime gUnitChoiceRuntime;
extern struct ChoiceRuntimeRecord gUnitChoiceRuntimeRecords[];
extern u8 gChoiceNextState;
extern u8 gChoiceRuntimeSlot;
extern u8 gChoiceGraphicBuffer[];
#define CHOICE_VRAM ((u16 *)0x0600C560)
extern void CopyChoiceUnit(void *destination, const void *source, u32 bytes);
extern u32 QueryChoiceField(void *field);
extern void ResetChoicePresentation(void);
extern void SetChoicePresentationDelay(u32 delay);
extern void SetChoicePresentation(u32 mode, u32 category, void *display);
extern void CpuSetChoice(const void *source, void *destination, u32 control);
extern void LoadChoiceGraphic(void *destination, u32 graphic);
extern u32 GetChoicePalette(u32 graphic);
extern u16 *LocateChoiceLayer(u32 layer, u32 mode, int x, int y);
extern void SetChoiceLayerGraphic(u32 layer, u16 *position, u16 tile, u16 width, u16 palette);
extern void UpdateChoiceDisplay(u32 mode, void *display, u32 layer, u32 option, u32 zero0, u8 transfer_mode);
extern void SetChoiceLayerSpan(int layer, u16 *position, u16 start, u16 length);
extern void RefreshChoicePresentation(void);
extern u32 EnumerateUnitChoices(void *unit, u8 *output);
extern u32 PrepareChoiceDisplay(void *display, int *selected_index);
extern u32 PollChoiceInput(u32 mode);
extern void PlayChoiceSound(u32 sound);
extern void SetChoiceLayerState(u32 layer, u32 state);
#define CHECK_OFFSET(type,field,offset) typedef char check_##field[(unsigned long)&((type *)0)->field==(offset)?1:-1]
CHECK_OFFSET(struct UnitChoiceContext,choice_visible,0x95d);
CHECK_OFFSET(struct UnitChoiceContext,category,0xbf9);
CHECK_OFFSET(struct UnitChoiceContext,fieldc1f,0xc1f);
CHECK_OFFSET(struct UnitChoiceContext,cycling_enabled,0x1131);
CHECK_OFFSET(struct UnitChoiceContext,choice_ids,0x1134);
CHECK_OFFSET(struct UnitChoiceContext,unit_snapshot,0x1be4);
CHECK_OFFSET(struct UnitChoiceContext,choice_active,0x1d04);
CHECK_OFFSET(struct UnitChoiceContext,unit,0x1d0c);
CHECK_OFFSET(struct UnitChoiceContext,saved_index,0x2cbe);
CHECK_OFFSET(struct UnitChoiceContext,input_phase,0x2d86);
CHECK_OFFSET(struct UnitChoiceContext,pressed,0x2d92);
CHECK_OFFSET(struct UnitChoiceContext,display,0x2e1c);
typedef char check_snapshot_size[sizeof(struct ChoiceUnitSnapshot)==264?1:-1];


static inline void DrawChoiceTileRun(u32 layer, u16 *position, u16 tile, u16 width, u16 palette)
{
    SetChoiceLayerGraphic(layer, position, tile, width, palette);
}

static inline void CopyChoiceTiles(const void *source, void *destination, u32 control)
{
    CpuSetChoice(source, destination, control);
}

static inline void ClearChoiceVram(void)
{
    volatile u16 zero = 0;
    CpuSetChoice((const void *)&zero, CHOICE_VRAM, 0x010002c0);
}

/* Draws the choice's graphic and the five text rows. A plain block, not do { } while (0): see src/unknown/0807d240.c. */
#define DRAW_CHOICE(graphic_id) { \
    u32 graphic = (graphic_id); \
    u8 *buffer = gChoiceGraphicBuffer; \
    int row, remaining; \
    ClearChoiceVram(); \
    if (graphic != 0) { \
        u16 palette; \
        LoadChoiceGraphic(buffer, graphic); \
        CopyChoiceTiles(buffer, CHOICE_VRAM, 128); \
        palette = (GetChoicePalette(graphic) & 15) << 12; \
        DrawChoiceTileRun(8, LocateChoiceLayer(8, 1, 5, 2), 555, 4, palette); \
    } \
    UpdateChoiceDisplay(1, gUnitChoiceContext->display, 7, 0, 0, 0); \
    row = 2; \
    remaining = 4; \
    do { \
        SetChoiceLayerSpan(7, LocateChoiceLayer(7, 1, 0, row), 0, 20); \
        row += 2; \
        remaining--; \
    } while (remaining >= 0); \
}

/* Records choice i; remembers it as selected when it is the snapshot's id. */
static inline void AddChoice(int i, int id, int *selected)
{
    if (id == gUnitChoiceContext->unit_snapshot.choice_id)
        *selected = i;
    gUnitChoiceContext->choice_ids[i] = id;
}

/* Enumerates the unit's choices into the scene; returns how many there are.
 * The ids array lives in this inline's frame, which the tile clear below
 * reuses (sp + 12 in state 1, sp + 8 in state 2). */
static inline int BuildChoiceList(int *sel)
{
    u8 ids[256];
    int count, i, ordinal;

    i = 0;
    *sel = i;
    count = (u8)EnumerateUnitChoices(gUnitChoiceContext->unit, ids);
    for (ordinal = 0; ordinal < count; i++, ordinal++) {
        int id = ids[ordinal];
        AddChoice(i, id, sel);
    }
    return i;
}

void UpdateUnitChoiceController(void *unused, u8 *state)
{
    int selected_rebuild, selected_resume, selected_refresh, selected_next, selected_previous;
    int i;

    switch (*state) {
    case 3:
        CopyChoiceUnit(&gUnitChoiceContext->unit_snapshot, gUnitChoiceContext->unit, 264);
        gUnitChoiceContext->choice_visible = 1;
        gUnitChoiceContext->fieldc1f = QueryChoiceField(gUnitChoiceContext->field45c);
        ResetChoicePresentation();
        SetChoicePresentationDelay(30);
        SetChoicePresentation(gUnitChoiceContext->cycling_enabled, gUnitChoiceContext->category,
                              gUnitChoiceContext->display);
        DRAW_CHOICE(gUnitChoiceContext->unit_snapshot.graphic_id);
        RefreshChoicePresentation();
        gChoiceNextState = 7;
        *state = 10;
        break;
    case 0:
    case 1:
        gUnitChoiceContext->choice_index = 1;
        gUnitChoiceContext->choice_visible = 1;
        CopyChoiceUnit(&gUnitChoiceContext->unit_snapshot, gUnitChoiceContext->unit, 264);
        gUnitChoiceContext->fieldc1f = gUnitChoiceContext->source_index;
        ResetChoicePresentation();
        SetChoicePresentationDelay(30);
        gUnitChoiceContext->category = 1;
        i = BuildChoiceList(&selected_rebuild);
        gUnitChoiceContext->choice_count = i;
        gUnitChoiceContext->choice_index = selected_rebuild;
        DRAW_CHOICE((u8)PrepareChoiceDisplay(gUnitChoiceContext->display, &selected_rebuild));
        gChoiceNextState = 7;
        *state = 10;
        break;
    case 2:
        gUnitChoiceContext->choice_index = gUnitChoiceContext->cycling_enabled;
        CopyChoiceUnit(&gUnitChoiceContext->unit_snapshot, gUnitChoiceContext->unit, 264);
        gUnitChoiceContext->choice_visible = 1;
        ResetChoicePresentation();
        SetChoicePresentationDelay(30);
        gUnitChoiceContext->category = 1;
        i = BuildChoiceList(&selected_resume);
        gUnitChoiceContext->choice_count = i;
        gUnitChoiceContext->choice_index = gUnitChoiceContext->saved_index;
        DRAW_CHOICE((u8)PrepareChoiceDisplay(gUnitChoiceContext->display, &selected_resume));
        RefreshChoicePresentation();
        gChoiceNextState = 7;
        *state = 10;
        break;
    case 4:
        DRAW_CHOICE((u8)PrepareChoiceDisplay(gUnitChoiceContext->display, &selected_refresh));
        gChoiceNextState = 7;
        *state = 10;
        break;
    case 5:
        DRAW_CHOICE((u8)PrepareChoiceDisplay(gUnitChoiceContext->display, &selected_next));
        gUnitChoiceRuntime.transition_height = 30;
        gChoiceNextState = 7;
        *state = 12;
        break;
    case 6:
        DRAW_CHOICE((u8)PrepareChoiceDisplay(gUnitChoiceContext->display, &selected_previous));
        gUnitChoiceRuntime.transition_height = 10;
        gChoiceNextState = 7;
        *state = 14;
        break;
    case 7:
        if (PollChoiceInput(1) == 255) {
            gUnitChoiceContext->input_phase = 8;
            gUnitChoiceContext->choice_active = 0;
            *state = 18;
            break;
        }
        {
            u16 pressed = gUnitChoiceContext->pressed;
            if (pressed == 1) {
                PlayChoiceSound(100);
                SetChoiceLayerState(7, 5);
                gUnitChoiceContext->choice_active = 0;
                *state = 18;
                break;
            }
            if (pressed == 2) {
                PlayChoiceSound(104);
                SetChoiceLayerState(7, 5);
                gUnitChoiceContext->choice_active = 0;
                *state = 18;
                break;
            }
            if (gUnitChoiceContext->cycling_enabled == 1 && gUnitChoiceContext->choice_count > 1) {
                if (pressed == 16) {
                    if (gUnitChoiceContext->choice_index >= gUnitChoiceContext->choice_count - 1)
                        gUnitChoiceContext->choice_index = 0;
                    else
                        gUnitChoiceContext->choice_index++;
                    gChoiceNextState = 6;
                    *state = 13;
                } else if (pressed == 32) {
                    if (gUnitChoiceContext->choice_index == 0)
                        gUnitChoiceContext->choice_index = gUnitChoiceContext->choice_count - 1;
                    else
                        gUnitChoiceContext->choice_index--;
                    gChoiceNextState = 5;
                    *state = 15;
                }
            }
            if (gUnitChoiceContext->input_phase == 6) {
                SetChoiceLayerState(7, 2);
                SetChoiceLayerState(8, 2);
            }
        }
        break;
    case 9:
        if (gUnitChoiceRuntimeRecords[gChoiceRuntimeSlot].active == 0)
            *state = gChoiceNextState;
        break;
    case 10:
        if (gUnitChoiceRuntime.transition_height <= 20) {
            if (gUnitChoiceContext->cycling_enabled == 1 && gUnitChoiceContext->choice_count > 1)
                gUnitChoiceContext->choice_active = 7;
            gUnitChoiceRuntime.transition_height = 20;
            *state = gChoiceNextState;
        } else
            gUnitChoiceRuntime.transition_height -= 2;
        SetChoiceLayerState(8, 3);
        break;
    case 11:
        if (gUnitChoiceRuntime.transition_height > 29) {
            gUnitChoiceRuntime.transition_height = 30;
            *state = gChoiceNextState;
        } else
            gUnitChoiceRuntime.transition_height += 2;
        SetChoiceLayerState(8, 3);
        break;
    case 12:
        if (gUnitChoiceRuntime.transition_height <= 20) {
            if (gUnitChoiceContext->cycling_enabled == 1 && gUnitChoiceContext->choice_count > 1)
                gUnitChoiceContext->choice_active = 7;
            gUnitChoiceRuntime.transition_height = 20;
            *state = gChoiceNextState;
        } else
            gUnitChoiceRuntime.transition_height -= 1;
        SetChoiceLayerState(8, 3);
        break;
    case 13:
        if (gUnitChoiceRuntime.transition_height > 29) {
            gUnitChoiceRuntime.transition_height = 30;
            *state = gChoiceNextState;
        } else
            gUnitChoiceRuntime.transition_height += 1;
        SetChoiceLayerState(8, 3);
        break;
    case 14:
        if (gUnitChoiceRuntime.transition_height > 19) {
            if (gUnitChoiceContext->cycling_enabled == 1 && gUnitChoiceContext->choice_count > 1)
                gUnitChoiceContext->choice_active = 7;
            gUnitChoiceRuntime.transition_height = 20;
            *state = gChoiceNextState;
        } else
            gUnitChoiceRuntime.transition_height += 1;
        SetChoiceLayerState(8, 3);
        break;
    case 15:
        if (gUnitChoiceRuntime.transition_height <= 10) {
            gUnitChoiceRuntime.transition_height = 10;
            *state = gChoiceNextState;
        } else
            gUnitChoiceRuntime.transition_height -= 1;
        SetChoiceLayerState(8, 3);
        break;
    case 17:
        SetChoiceLayerState(7, 5);
        *state = 18;
        break;
    case 18:
        break;
    }
}
