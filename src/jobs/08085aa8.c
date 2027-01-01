/* 0x08085AA8 (3,628 bytes): the job change screen of one unit, one call per
 * frame, as a state machine over *state: open (0), build the job list (3),
 * list input (4), apply the change and animate it (5, 6), fades (7, 8),
 * scrolling the wheel (9, 10), prompts (12..16), job help (17..19), close (254).
 *
 * Choices the bytes depend on: the job passed to ApplyUnitJobWithFlag is read
 * into a local first; the second cursor_style store and the two wheel centre
 * reads go through inline helpers; the `+ 0` keeps the unmarked job number an
 * int sum; the empty `case 255` shapes the compare tree. */
#include "jobs/definition_properties.h"
#include "jobs/interfaces/08085aa8_bindings.h"

typedef struct { s32 x, y; } WheelCenter;

typedef struct {
    u8 unknown_00[7];
    u8 job;
    u8 unknown_08[34];
    u16 equipment[5];
} JobUnit;

/* One job of the change list. */
typedef struct {
    u8 available;
    u8 index;
    u8 unknown_02;
    u8 job;
    u8 unknown_04;
    u8 mark;
    u8 unknown_06[22];
} JobRow;

typedef struct {
    u8 unknown_0000[37];
    u8 delay;
    u8 unknown_0026[2];
    u8 palette_0028[0x200];
    u8 palette_0228[0x2e8 - 0x228];
    u8 palette_02e8[0x42a - 0x2e8];
    u8 saved_arrow_layout;
    u8 input_delay;
    u8 unknown_042c[0x438 - 0x42c];
    u16 window_y;
    u8 text_speed;
    u8 saved_text_speed;
    u8 effect;
    u8 unknown_043d[0x44c - 0x43d];
    u8 view_mode;
    u8 unknown_044d[5];
    u8 icon_palette;
    u8 unknown_0453;
    u32 icon;
    s16 icon_x;
    u8 unknown_045a[0x564 - 0x45a];
    s16 wave_x;
    u8 unknown_0566[0x95e - 0x566];
    u8 button_0 : 1;
    u8 button_shown : 1;
    u8 button_2 : 6;
    u8 unknown_095f[0x986 - 0x95f];
    u8 owner;
    u8 row_kind;
    u8 unknown_0988[0xbf5 - 0x988];
    u8 cursor_style;
    u8 unknown_0bf6[0xc0c - 0xbf6];
    u16 dialog_result;
    u8 unknown_0c0e[0x1258 - 0xc0e];
    u8 unknown_1258;
    u8 unknown_1259;
    u8 unknown_125a[0x126c - 0x125a];
    u16 tick;
    u8 unknown_126e[2];
    s32 job_count;
    u8 current_job;
    u8 cursor;
    s8 scroll;
    u8 current_available;
    s8 jobs[12];
    JobRow rows[12];
    u16 wheel;
    u8 unknown_13d6[6];
    WheelCenter center;
    u8 wheel_work[0x1be4 - 0x13e4];
    JobUnit preview;
    u8 unknown_1c18[0x1d04 - 0x1be4 - sizeof(JobUnit)];
    u8 arrow_layout;
    u8 unknown_1d05[4];
    u8 lock_flags;
    u8 unknown_1d0a[2];
    JobUnit *unit;
} JobMenuState;
#define AT(field, offset) typedef char check_##field[(u32)&((JobMenuState *)0)->field == (offset) ? 1 : -1]
AT(saved_arrow_layout, 0x42a); AT(window_y, 0x438); AT(view_mode, 0x44c); AT(icon, 0x454);
AT(wave_x, 0x564); AT(owner, 0x986); AT(cursor_style, 0xbf5); AT(tick, 0x126c); AT(job_count, 0x1270);
AT(jobs, 0x1278); AT(rows, 0x1284); AT(wheel, 0x13d4); AT(center, 0x13dc); AT(preview, 0x1be4);
AT(arrow_layout, 0x1d04); AT(lock_flags, 0x1d09); AT(unit, 0x1d0c);

typedef struct { u8 unknown_00[20]; u16 flags; u8 unknown_16[6]; } ListRecord;
typedef struct { u8 active; u8 unknown_01[75]; } TaskSlot;
typedef struct {
    u8 unknown_000[328];
    u32 destination;
    u8 unknown_14c[24];
    s8 blend;
} ResourceBlock;

extern u16 NativeInputWords_03000000[];
extern u32 NativeMenuResourceRoot_03000E30[];
extern JobMenuState *gRegistrationRoot_03002818;
extern u8 gRegistrationResourceBytes_030009E0[];
extern u8 gRegistrationNext_0200F28C;
extern u8 gRegistrationSlot_0200F28D;
extern u8 gRegistrationScratch_02003CB0[];
extern u8 gRegistrationGraphics_03000990[];
extern u8 gRegistrationPrompt_03000E80[];
extern u8 gRegistrationCopyBytes_03003860[];
extern const u16 gRegistrationHalfwords_0894FF54[];
extern const u8 gRegistrationGraphics_0894EAF4[];
extern const u8 gRegistrationLayout_0894EB80[];

#define ROOT gRegistrationRoot_03002818
#define BLOCK ((ResourceBlock *)gRegistrationResourceBytes_030009E0)
#define INPUT NativeInputWords_03000000

static inline s32 FindJobRow(u8 job)
{
    s32 i;
    for (i = 0; i < ROOT->job_count; i++)
        if (ROOT->rows[i].job == job)
            return i;
    return -1;
}

/* Reads the centre back through its address, as the original does. */
static inline u16 BuildWheel(s32 count, WheelCenter *center)
{
    return CoreGlobal36_00088CDC(count, center->x, center->y, ROOT->wheel_work, 58);
}
static inline void SetCursorStyle(u8 style) { ROOT->cursor_style = style; }

#define PROMPT(dialog, message) \
    SceneTaskDependency_0001174C(dialog, 1, message, gRegistrationGraphics_03000990, \
                                 gRegistrationPrompt_03000E80, 2, 2, 24, 4, 928)

void CoreRegistration33_00085AA8(u32 unused, u8 *state)
{
    switch (*state) {
    case 0:
        SceneTaskDependency_00141540(101);
        ROOT->cursor_style = 4;
        ROOT->arrow_layout = 6;
        ROOT->unknown_1258 = 0;
        ROOT->unknown_1259 = 0;
        ROOT->tick = 0;
        ROOT->cursor = 0;
        CoreScene34_00080E00();
        CoreScene34_00085678(30);
        SetCursorStyle(4);
        CoreRegion_00035578((u32)gRegistrationHalfwords_0894FF54, BLOCK->destination, 26, 50);
        CoreFrontier_001443FC(&ROOT->preview, ROOT->unit, 264);
        {
            u8 job = ROOT->preview.job;
            ApplyUnitJobWithFlag((u8 *)&ROOT->preview, job);
        }
        CoreScene34_00080DB4((u8 *)&ROOT->preview);
        gRegistrationNext_0200F28C = 3;
        *state = 7;
        break;
    case 2:
        break;
    case 3: {
        s32 i;
        ROOT->current_job = ROOT->unit->job;
        ROOT->job_count = (u8)CoreGlobal36_000C8A24((const u8 *)ROOT->unit, (u8 *)ROOT->jobs);
        CoreRecursive37_00089BA4((u8 *)ROOT->jobs, 0, ROOT->job_count - 1);
        for (i = 0; i < ROOT->job_count; i++) {
            if (ROOT->jobs[i] >= 0) {
                ROOT->rows[i].available = 0;
                ROOT->rows[i].job = ROOT->jobs[i];
            } else {
                ROOT->rows[i].available = 1;
                ROOT->rows[i].job = (u8)((u8)ROOT->jobs[i] + 128 + 0);
            }
            ROOT->rows[i].index = i;
        }
        ROOT->cursor = 0;
        for (i = 0; i < ROOT->job_count; i++) {
            if (ROOT->rows[i].job == ROOT->current_job) {
                ROOT->current_available = ROOT->rows[i].available;
                ROOT->rows[i].available = 0;
                ROOT->cursor = i;
                break;
            }
        }
        CoreScene34_00085770(ROOT->rows[ROOT->cursor].job, ROOT->rows[ROOT->cursor].available);
        {
            u8 marks[12];
            CoreScene34_00087C5C(ROOT->row_kind, ROOT->job_count, (const u8 *)ROOT->jobs, marks);
            for (i = 0; i < ROOT->job_count; i++)
                ROOT->rows[i].mark = marks[i];
        }
        ROOT->tick = 0;
        ROOT->center.x = 160;
        ROOT->center.y = 120;
        ROOT->wheel = BuildWheel(ROOT->job_count, &ROOT->center);
        CoreRegion_0004C4D4(NativeMenuResourceRoot_03000E30[1], 26, 0, 160, 148, 0, 3,
                            (u32)gRegistrationGraphics_0894EAF4, (u32)gRegistrationLayout_0894EB80, 432);
        ((ListRecord *)NativeMenuResourceRoot_03000E30[1])[26].flags = 1;
        {
            u8 job = ROOT->rows[ROOT->cursor].job;
            ApplyUnitJobWithFlag((u8 *)&ROOT->preview, job);
        }
        if (ROOT->view_mode == 1)
            CoreScene34_00075620(1, (u8 *)ROOT->unit, 1, 0);
        else
            CoreScene34_00075FA8((u8 *)&ROOT->preview, 0);
        CoreRegion_0008A604(4, 2);
        CoreRegion_0008A604(3, 2);
        ROOT->delay = 15;
        *state = 4;
        break;
    }
    case 5:
        ROOT->tick = 0;
        ApplyUnitJob((u8 *)ROOT->unit, ROOT->rows[ROOT->cursor].job);
        if (ROOT->view_mode == 1)
            CoreScene34_00075620(1, (u8 *)ROOT->unit, 1, 0);
        else
            CoreScene34_00075620(0, (u8 *)ROOT->unit, 1, 1);
        {
            u8 job = ROOT->preview.job;
            ApplyUnitJobWithFlag((u8 *)&ROOT->preview, job);
        }
        CoreScene34_00080DB4((u8 *)&ROOT->preview);
        CoreRegion_0008A604(3, 2);
        ROOT->effect = 24;
        *state = 6;
        break;
    case 12: {
        u8 *dialog = gRegistrationScratch_02003CB0;
        ROOT->saved_text_speed = ROOT->text_speed;
        ROOT->text_speed = 3;
        PROMPT(dialog, 10);
        *state = 13;
        break;
    }
    case 13:
        if ((u16)CoreMutationDependency_00011860()) {
            if (!(u8)SceneTaskDependency_00013380()) {
                sub_08013364();
                ROOT->text_speed = ROOT->saved_text_speed;
                gRegistrationNext_0200F28C = 14;
                *state = 16;
            } else {
                sub_08013364();
                ROOT->text_speed = ROOT->saved_text_speed;
                ROOT->delay = 15;
                gRegistrationNext_0200F28C = 4;
                *state = 16;
            }
        }
        break;
    case 14: {
        u8 *dialog = gRegistrationScratch_02003CB0;
        s32 total = 0;
        s32 i;
        for (i = 0; i < 5; i++)
            total += ROOT->unit->equipment[i];
        if (total) {
            ROOT->saved_text_speed = ROOT->text_speed;
            ROOT->text_speed = 3;
            ROOT->delay = 0;
            PROMPT(dialog, 18);
            *state = 15;
        } else {
            *state = 5;
        }
        break;
    }
    case 15:
        if (ROOT->delay++ > 70) {
            sub_08013364();
            ROOT->text_speed = ROOT->saved_text_speed;
            gRegistrationNext_0200F28C = 5;
            *state = 16;
        }
        CoreMutationDependency_00011860();
        break;
    case 4:
        if (ROOT->delay) {
            ROOT->delay--;
            CoreScene34_00085820();
            break;
        }
        if (INPUT[1] & 1) {
            if (!(ROOT->lock_flags & 28) && ROOT->rows[ROOT->cursor].available) {
                if (FindJobRow(ROOT->unit->job) != -1 && ROOT->current_available)
                    *state = 14;
                else
                    *state = 12;
            } else {
                SceneTaskDependency_00141540(106);
            }
        } else if (INPUT[1] & 2) {
            s32 i;
            CoreScene34_00075E24((u8 *)ROOT->unit);
            CoreRegion_0008A604(3, 2);
            ROOT->button_shown = 0;
            SceneTaskDependency_00141540(104);
            for (i = 0; i < ROOT->job_count; i++)
                CoreRegion_0004C7A0(NativeMenuResourceRoot_03000E30[1], i);
            CoreRegion_0004C7A0(NativeMenuResourceRoot_03000E30[1], 26);
            gRegistrationNext_0200F28C = 254;
            *state = 8;
            break;
        } else if (INPUT[1] & 16) {
            ROOT->button_shown = 0;
            SceneTaskDependency_00141540(116);
            ROOT->scroll = 1;
            *state = 10;
        } else if (INPUT[1] & 32) {
            SceneTaskDependency_00141540(116);
            ROOT->button_shown = 0;
            ROOT->scroll = -1;
            *state = 9;
        } else if (!(INPUT[0] & 256) && INPUT[1] & 4) {
            *state = 17;
            break;
        }
        CoreScene34_00085820();
        break;
    case 17: {
        u8 job = ROOT->rows[ROOT->cursor].job;
        u16 text = GetJobProperty(job, job, 0) + 0x247;
        ROOT->saved_arrow_layout = ROOT->arrow_layout;
        ROOT->arrow_layout = 0;
        ROOT->saved_text_speed = ROOT->text_speed;
        ROOT->dialog_result = 0;
        ROOT->text_speed = 3;
        SceneTaskDependency_00019A8C(gRegistrationScratch_02003CB0, text, gRegistrationGraphics_03000990,
                                     gRegistrationPrompt_03000E80);
        *state = 18;
        break;
    }
    case 18:
        if ((u16)CoreMutationDependency_00011860()) {
            ROOT->input_delay = 10;
            ROOT->text_speed = ROOT->saved_text_speed;
            ROOT->arrow_layout = ROOT->saved_arrow_layout;
            ROOT->delay = 10;
            *state = 19;
        }
        INPUT[0] = 0;
        INPUT[1] = 0;
        break;
    case 19:
        if (ROOT->delay) {
            ROOT->delay--;
            INPUT[0] = 0;
            INPUT[1] = 0;
        } else {
            ROOT->delay = 10;
            *state = 4;
        }
        break;
    case 9:
        CoreScene34_00085820();
        if (ROOT->scroll == 0) {
            if (ROOT->cursor == 0)
                ROOT->cursor = ROOT->job_count - 1;
            else
                ROOT->cursor--;
            CoreScene34_00085770(ROOT->rows[ROOT->cursor].job, ROOT->rows[ROOT->cursor].available);
            {
                u8 job = ROOT->rows[ROOT->cursor].job;
                ApplyUnitJobWithFlag((u8 *)&ROOT->preview, job);
            }
            CoreScene34_00075FA8((u8 *)&ROOT->preview, 0);
            CoreRegion_0008A604(3, 2);
            ROOT->delay = 0;
            *state = 4;
        }
        break;
    case 10:
        CoreScene34_00085820();
        if (ROOT->scroll == 0) {
            if (++ROOT->cursor >= ROOT->job_count)
                ROOT->cursor = 0;
            CoreScene34_00085770(ROOT->rows[ROOT->cursor].job, ROOT->rows[ROOT->cursor].available);
            {
                u8 job = ROOT->rows[ROOT->cursor].job;
                ApplyUnitJobWithFlag((u8 *)&ROOT->preview, job);
            }
            CoreScene34_00075FA8((u8 *)&ROOT->preview, 0);
            CoreRegion_0008A604(3, 2);
            ROOT->delay = 0;
            *state = 4;
        }
        break;
    case 7:
        if (BLOCK->blend == 16)
            *state = gRegistrationNext_0200F28C;
        else if (BLOCK->blend > 16)
            BLOCK->blend--;
        else if (BLOCK->blend < 16)
            BLOCK->blend++;
        ROOT->wave_x = BLOCK->blend << 3;
        CoreRegion_0008A604(4, 3);
        break;
    case 6:
        if (ROOT->tick <= 38) {
            if (ROOT->tick == 10)
                SceneTaskDependency_00141540(134);
            if (ROOT->tick > 10)
                ROOT->window_y -= 2;
            if (ROOT->icon_x > -64)
                ROOT->icon_x -= 4;
        } else {
            ROOT->window_y++;
            if (ROOT->icon_x + 4 < 0)
                ROOT->icon_x += 4;
            else
                ROOT->icon_x = 0;
        }
        if (ROOT->tick == 39) {
            u8 *scratch = gRegistrationScratch_02003CB0;
            u32 size;
            BattleRuntimeDependency_00141520(113);
            ROOT->effect = 44;
            CoreRegion_000717CC((u8 *)ROOT->unit, 0, 3);
            CoreScene34_00075620(0, (u8 *)ROOT->unit, 2, 0);
            size = CoreDependency29_000CB808((u8 *)ROOT->unit);
            CoreDependency29_000CB868(scratch, (u8 *)ROOT->unit);
            BiosCpuSet(scratch, (void *)0x06014300, size << 10 >> 11);
            CoreDependency29_000CB8D4(ROOT->palette_02e8, ReadUnitRecordProperty10Or11((u8 *)ROOT->unit, 1));
            ROOT->icon = CoreFrontier_000CB928((u8 *)ROOT->unit);
            ROOT->icon_palette = 3;
            BiosCpuSet(ROOT->palette_0028, gRegistrationCopyBytes_03003860, 0x04000080);
            BiosCpuSet(ROOT->palette_0228, gRegistrationCopyBytes_03003860 + 512, 0x04000080);
        }
        if (ROOT->tick++ > 99) {
            ROOT->effect = 0;
            ROOT->window_y = 56;
            *state = 3;
        }
        break;
    case 8:
        if (BLOCK->blend > 30) {
            if ((u8)BattleDependency_00133BC4((u8 *)ROOT->unit) == 1)
                CoreScene34_00076420(ROOT->owner);
            *state = gRegistrationNext_0200F28C;
        } else {
            BLOCK->blend += 2;
            ROOT->wave_x = BLOCK->blend << 3;
            CoreRegion_0008A604(4, 3);
        }
        break;
    case 16:
        if ((u16)CoreMutationDependency_00011860())
            *state = gRegistrationNext_0200F28C;
        break;
    case 11:
    {
        TaskSlot *slots = (TaskSlot *)gRegistrationResourceBytes_030009E0;
        if (slots[gRegistrationSlot_0200F28D].active == 0)
            *state = gRegistrationNext_0200F28C;
        break;
    }
    case 255:
        break;
    case 254: {
        u32 mode;
        CoreScene34_00087B30(255);
        ROOT->arrow_layout = 0;
        mode = 0;
        if (ROOT->view_mode == 1)
            mode = 1;
        CoreScene34_00075620(mode, (u8 *)ROOT->unit, 1, 1);
        *state = 255;
        break;
    }
    }
}
