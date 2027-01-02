/* Registered39_0008D624: a task step over the owner records (states 0..26 at
 * *state, root data_03002818), [0x0808D624, 0x0808EE74), 6,224 bytes.
 * Plain C: no inline asm, no register variables.
 *
 * Reconstructed from the disassembly (lanes 47, 49 and 52).  The record at
 * root + 0x2C88 is the owner selection record of CoreScene34_00082AEC
 * (src/unknown/08082aec.c); its phase, key and menu offsets are the same.
 *
 * Shape choices the output depends on (docs/near-miss-triage.md, lanes 49
 * and 52):
 * - Case bodies are in the original's layout order; the break-only
 *   `case 255` keeps gcc on the balanced compare tree (21 labels over a
 *   range of 255 instead of 26, which would give a jump table).
 * - Rows are 20 bytes; states 1 and 4 each have their own result local
 *   (state 4's is the spilled one, sp+140); state 0 sets first/count just
 *   before its loop; SET_CURSOR is a plain `{ }` block (a do/while(0)
 *   moves the then-arm of state 0's copy before the switch body).
 * - State 4's slot swap is the SWAP_WORDS block macro, written in each arm
 *   of the owner test with one caller temporary for both arms: the
 *   temporary spans both arms, so global allocation gives the slot r3
 *   before the temporary; the bank offset goes through a local (no folding
 *   into the base) and the index is scaled before the sums, which is the
 *   original's order.  The arms are cross-jumped after reload.
 * - State 12's zero goes through the inline helper fill16 (its frame reuses
 *   the row copy's slot at sp+28); state 20's zero is a block-local
 *   volatile u16, so the stored zero is the register shared with the later
 *   unknown_24 store; state 19's is a plain local.
 * - In state 19 one local (n) holds the title's left column and then counts
 *   the 42 marks, so it spans several blocks and is allocated globally (r7);
 *   the grid's inner loop counts columns up and passes column * 4 + 1 (gcc
 *   reverses the counter and reduces x, which orders the loop preheader as
 *   in the original); each mark is stored from an if/else.
 * Disclosed levers: the static inline helpers selected_row and fill16, the
 * SWAP_WORDS and SET_CURSOR block macros, the volatile zero of state 20.
 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u8 unknown_00[0x12];
    u16 slot;
} Row20;

typedef struct {
    u8 unknown_00[0x18];
    Row20 *rows;
} Rows28;

typedef struct {
    s32 count;
} Container;

typedef struct {
    u8 unknown_00[0x1a];
    u16 position;
    u8 unknown_1c[4];
} Selection32;

typedef struct {
    u8 unknown_00[0x11];
    s8 row;
    u8 unknown_12[2];
} Cursor20;

struct Record204 {
    u8 unknown_00[0x32];
    u8 phase;
    u8 unknown_33[0x3e - 0x33];
    u16 keys;
    u16 unknown_40;
    u8 unknown_42[6];
    Container *container;
    u8 unknown_4c[0x2c];
    Selection32 selection;
    Cursor20 cursor;
    u8 unknown_ac[0xc8 - 0xac];
    Rows28 *details;
};

typedef struct {
    u8 unknown_0[0x24 - 0x0];
    u8 unknown_24;
    u8 unknown_25;
    u16 timer;
    u8 unknown_28[0x42a - 0x28];
    u8 unknown_42a;
    u8 unknown_42b;
    u8 unknown_42c[0x43a - 0x42c];
    u8 unknown_43a;
    u8 unknown_43b;
    u8 unknown_43c[0x45c - 0x43c];
    u8 unknown_45c[4];
    u8 unknown_460[0x561 - 0x460];
    u8 unknown_561;
    u8 unknown_562[0x68c - 0x562];
    u8 unknown_68c[4];
    u8 unknown_690[0x95e - 0x690];
    s8 unknown_95e;
    u8 unknown_95f[0x964 - 0x95f];
    u16 unknown_964;
    u16 unknown_966;
    u16 unknown_968;
    u8 unknown_96a[0xc1d - 0x96a];
    u8 owner;
    u8 unknown_c1e[0xc1f - 0xc1e];
    u8 unknown_c1f;
    u8 unknown_c20;
    u8 owner_count;
    u8 unknown_c22[0xc38 - 0xc22];
    u8 unknown_c38;
    u8 unknown_c39[0xc5c - 0xc39];
    u16 owner_state[6];
    struct Record204 saved[6];
    u8 unknown_1130[0x1d04 - 0x1130];
    u8 unknown_1d04;
    u8 unknown_1d05[0x1d06 - 0x1d05];
    u8 unknown_1d06;
    u8 unknown_1d07[0x2c88 - 0x1d07];
    struct Record204 record;
} Root;

typedef struct {
    u8 active;
    u8 unknown_01[4];
    u8 unknown_05;
    u8 unknown_06[0x30 - 6];
    u8 unknown_30;
    u8 unknown_31;
    u8 unknown_32;
    u8 unknown_33;
    u8 unknown_34;
    u8 unknown_35[76 - 0x35];
} Window76;

#define OFF(t, m) ((u32)&((t *)0)->m)
#define CHECK(n, c) typedef char check_##n[(c) ? 1 : -1]
CHECK(a, sizeof(struct Record204) == 204);
CHECK(b, OFF(struct Record204, keys) == 0x3e);
CHECK(c, OFF(struct Record204, container) == 0x48);
CHECK(d, OFF(struct Record204, selection) == 0x78);
CHECK(e, OFF(struct Record204, details) == 0xc8);
CHECK(f, OFF(Root, record) == 0x2c88);
CHECK(g, OFF(Root, saved) == 0xc68);
CHECK(h, sizeof(Window76) == 76);
CHECK(i, OFF(Root, unknown_1d06) == 0x1d06);

extern Root *data_03002818;
extern Window76 data_030009E0[];
extern u16 data_03000000[];
extern u8 data_0200F298;
extern u8 data_0200F299;
extern u8 gTextContext[];
extern u8 data_02003CB0[];
extern u8 data_03000990[];
extern u8 data_03000E80[];
extern u8 data_03003A00[];
extern u32 data_02000000[];
extern void *data_08526680[];
extern u16 data_0851D180[];
extern u8 data_08393FEC[];

extern u32 func_08082AEC(u32 a, u32 b);
extern s32 func_0808CBDC(u16 owner, Rows28 *details);
extern void func_0808BE0C(u8 owner, u16 *states);
extern void func_0808A604(u32 a, u32 b);
extern void func_0808BF24(void);
extern void func_0808C16C(void);
extern void func_0808CACC(void);
extern void func_0808C9C4(void);
extern void func_08141540(u32 sound);
extern void func_0808AA18(u32 a);
extern void func_081443FC(void *dst, const void *src, u32 size);
extern u8 func_0808D5BC(void);
extern u8 func_0808D554(void);
extern void func_0808D0C4(u8 owner, void *buffer);
extern void StartDialog(void *buffer, u32 a, u32 b, void *c, void *d, u32 e,
                          u32 f, u32 g, u32 h, u32 i);
extern void SetDialogConfirmKeys(u32 a);
extern u16 UpdateDialog(void);
extern s8 GetDialogChoice(void);
extern void ContinueDialog(void);
extern void func_08088F5C(void *list);
extern void func_08089CAC(void *list);
extern void func_08088FEC(void *list, u32 a);
extern void func_08088DF0(void *list, const void *data, u32 a, u32 b, u32 c,
                          u32 d, u32 e, u32 f, u32 g, u32 h, s32 i);
extern u16 func_080876F4(u32 a, u32 b, u32 c);
extern u16 GetListIndex(Selection32 *selection, s32 row);
extern void func_080895A0(void);
extern void func_08089570(void);
extern void func_08087660(void *a, void *b, u32 c, u32 d);
extern u16 GetTextWidthInTiles(void);
extern u32 func_080CB99C(u16 id);
extern void func_080CB980(void *buffer, u16 id);
extern void func_0814186C(const void *src, void *dst, u32 control);
extern u16 *func_0808B8E4(u32 a, u32 b, u32 x, u32 y);
extern void func_0808B7C0(u32 a, u16 *p, u32 tile, u32 count, u32 attr);
extern void func_0808B80C(u32 a, u16 *p, u32 tile, u32 count, u32 attr);
extern void func_0808B858(u32 a, u16 *p, u32 tile, u32 count);
extern void DrawTextLine(void *a, void *b, void *c, u32 d, u32 e);
extern u8 func_080CB5A8(u8 index, u16 id);
extern u8 func_080CBA14(u8 index);

/* Swaps words a and b of the u32 bank at 0x02000000 + offset, through the
 * caller's temporary t (one variable for both arms of the owner test). */
#define SWAP_WORDS(offset, a, b, t)                                  \
    {                                                                \
        u8 *base = (u8 *)data_02000000;                              \
        u32 index = (a) * 4;                                         \
        u32 bank = (offset);                                         \
        u32 *pa = (u32 *)(base + bank + index);                      \
        u32 *pb;                                                     \
                                                                     \
        (t) = *pa;                                                   \
        pb = (u32 *)(base + bank + (b) * 4);                         \
        *pa = *pb;                                                   \
        *pb = (t);                                                   \
    }

static inline u16 selected_row(Selection32 *selection, s8 row)
{
    return GetListIndex(selection, row);
}

static inline void fill16(u16 value, void *destination, u32 control)
{
    func_0814186C(&value, destination, control);
}

#define CURSOR_ROW() (((Cursor20 *)((u8 *)data_03002818 + 0x2d20))->row)

#define SAVED() \
    ((struct Record204 *)((u8 *)data_03002818 + data_03002818->owner * 204 + 0xc68))

#define SET_CURSOR(v)                                  \
    {                                                  \
        Root *r_ = data_03002818;                      \
        if (r_->owner_count > 1)                       \
            r_->unknown_1d04 = (v);                    \
        else {                                         \
            r_->unknown_1d04 = 0;                      \
            r_->unknown_42a = 0;                       \
        }                                              \
    }

void Registered39_0008D624(u32 unused, u8 *state)
{
    u8 s = *state;

    s32 i;

    switch (s) {
    case 0: {
        s32 first;
        s32 count;

        data_03002818->unknown_c1f = data_03002818->unknown_561;
        data_03002818->timer = 10;
        data_03002818->unknown_c20 = 0;
        data_03002818->unknown_c38 = 0;
        data_03002818->unknown_1d06 = 4;
        func_0808BF24();
        func_0808C16C();
        data_03002818->record.unknown_40 = s;
        data_03002818->unknown_964 = s;
        first = -1;
        count = 0;
        for (i = 0; i <= 5; i++) {
            s32 found = func_0808CBDC(i, data_03002818->record.details);

            if (found) {
                if (first == -1)
                    first = i;
                data_03002818->owner_state[i] = 1;
                count++;
            } else
                data_03002818->owner_state[i] = found;
        }
        data_03002818->owner_count = count;
        data_03002818->owner = first;
        func_0808CBDC(data_03002818->owner, data_03002818->record.details);
        func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
        func_0808A604(5, 2);
        func_0808A604(6, 2);
        SET_CURSOR(4);
        *state = 1;
        break;
    }
    case 2: {
        u8 *buffer;

        if (func_08082AEC(0, 0) != 6)
            break;
        buffer = data_02003CB0;
        data_03002818->record.keys = 0;
        if (data_03002818->owner == 5) {
            data_03002818->unknown_1d04 = data_03002818->unknown_42a;
            *state = 1;
            break;
        }
        StartDialog(buffer, 1, 40, data_03000990, data_03000E80, 2, 2,
                      24, 4, 928);
        SetDialogConfirmKeys(4);
        *state = 3;
        break;
    }
    case 3:
        if (!UpdateDialog())
            break;
        data_03002818->unknown_42a &= 0x7f;
        if (gTextContext[182]) {
            func_08141540(105);
            data_03002818->unknown_1d06 = 0;
            func_0808A604(6, 5);
            func_0808A604(9, 5);
            data_030009E0[2].unknown_05 = 2;
            func_0808A604(2, 12);
            data_03002818->unknown_24 = 0;
            data_03002818->unknown_95e &= ~0xc;
            data_0200F299 = 5;
            data_030009E0[data_0200F299].unknown_05 = 1;
            func_0808A604(5, 12);
            data_0200F298 = 19;
            *state = 25;
            break;
        }
        data_03002818->unknown_1d04 = data_03002818->unknown_42a & 0x7f;
        *state = 1;
        break;
    case 1: {
        u32 result = func_08082AEC(0, 0);

        if (result == 255) {
            data_03002818->record.phase = 8;
            data_0200F298 = result;
            *state = 25;
            break;
        }
        if (result == 10) {
            if (data_03002818->owner != 5)
                data_03002818->unknown_42a += 128;
        } else if (result == 11) {
            *state = 2;
        } else if (result != 6)
            break;
        if (!data_03002818->timer) {
            if (data_03002818->record.keys == 0x100) {
                data_03002818->record.keys = 0;
                func_08141540(100);
                data_03002818->unknown_c20 = 1;
                data_03002818->unknown_42b = 10;
                data_03002818->record.phase = 5;
                data_030009E0[6].unknown_34 = 17;
                func_0808AA18(6);
                *state = 12;
                break;
            } else if (data_03002818->record.keys == 2) {
                func_08141540(105);
                data_03002818->unknown_1d06 = 0;
                func_0808A604(6, 5);
                func_0808A604(9, 5);
                data_030009E0[2].unknown_05 = 2;
                func_0808A604(2, 12);
                data_03002818->unknown_24 = 0;
                data_03002818->unknown_95e &= ~0xc;
                data_0200F299 = 5;
                data_030009E0[data_0200F299].unknown_05 = 1;
                func_0808A604(5, 12);
                data_0200F298 = 255;
                *state = 25;
                break;
            } else if (data_03002818->record.keys == 0x20) {
                data_03002818->record.keys = 0;
                if (data_03002818->owner_count == 1)
                    break;
                func_081443FC(SAVED(),
                              &data_03002818->record, 204);
                data_03002818->owner_state[data_03002818->owner] = 2;
                data_03002818->owner = func_0808D5BC();
                if (data_03002818->owner_state[data_03002818->owner] > 1) {
                    func_081443FC(&data_03002818->record,
                                  SAVED(), 204);
                    data_03002818->record.unknown_40 = 0;
                    func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
                    func_0808CBDC(data_03002818->owner, data_03002818->record.details);
                    data_03002818->record.phase = 4;
                    break;
                }
                data_03002818->record.unknown_40 = 0;
                func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
                func_0808CBDC(data_03002818->owner, data_03002818->record.details);
                data_03002818->record.phase = 1;
            } else if (data_03002818->record.keys == 0x10) {
                data_03002818->record.keys = 0;
                if (data_03002818->owner_count == 1)
                    break;
                func_081443FC(SAVED(),
                              &data_03002818->record, 204);
                data_03002818->owner_state[data_03002818->owner] = 2;
                data_03002818->owner = func_0808D554();
                if (data_03002818->owner_state[data_03002818->owner] > 1) {
                    func_081443FC(&data_03002818->record,
                                  SAVED(), 204);
                    data_03002818->record.unknown_40 = 0;
                    func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
                    func_0808CBDC(data_03002818->owner, data_03002818->record.details);
                    data_03002818->record.phase = 4;
                    break;
                }
                data_03002818->record.unknown_40 = 0;
                func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
                func_0808CBDC(data_03002818->owner, data_03002818->record.details);
                data_03002818->record.phase = 1;
            } else if (data_03002818->record.keys == 8) {
                data_03002818->record.keys = 0;
                if (!data_03002818->unknown_42b) {
                    *state = 8;
                    break;
                }
            } else if (data_03002818->record.keys == 1) {
                data_03002818->record.keys = 0;
                if (data_03002818->owner == 5) {
                    func_08141540(106);
                    break;
                }
                func_08141540(105);
                data_03002818->unknown_1d06 = 0;
                data_03002818->unknown_42a = data_03002818->unknown_1d04;
                func_0808A604(6, 5);
                func_0808A604(9, 5);
                data_030009E0[2].unknown_05 = 2;
                func_0808A604(2, 12);
                data_03002818->unknown_24 = 0;
                data_03002818->unknown_95e &= ~0xc;
                data_0200F299 = 5;
                data_030009E0[data_0200F299].unknown_05 = 1;
                func_0808A604(5, 12);
                data_0200F298 = 19;
                *state = 25;
                break;
            }
        } else
            data_03002818->timer--;
        if (result == 6)
            func_0808A604(5, 2);
        break;
    }
    case 5:
        if (func_08082AEC(0, 0) != 6)
            break;
        *state = 4;
        *data_03002818->unknown_45c |= 1;
        break;
    case 4: {
        u32 result = func_08082AEC(0, 0);

        if (result == 255) {
            data_03002818->record.phase = 8;
            data_0200F298 = result;
            *state = 25;
            break;
        }
        if (result == 11) {
            func_08088F5C(data_03002818->unknown_45c);
            *state = 5;
            break;
        }
        if (result != 6)
            break;
        if (!data_03002818->timer) {
            if (data_03002818->unknown_964) {
                if (data_03002818->record.keys == 1) {
                    Rows28 *details = data_03002818->record.details;
                    u16 row = selected_row(&data_03002818->record.selection,
                                            CURSOR_ROW());
                    u16 slot = details->rows[row].slot;
                    Row20 copy;
                    u32 t;

                    if (data_03002818->owner == 5) {
                        SWAP_WORDS(0x1ee4, data_03002818->unknown_968, slot, t);
                    } else {
                        SWAP_WORDS(0x1940, data_03002818->unknown_968, slot, t);
                    }
                    copy = details->rows[data_03002818->unknown_966];
                    details->rows[data_03002818->unknown_966] = details->rows[row];
                    details->rows[row] = copy;
                    func_0808CBDC(data_03002818->owner, data_03002818->record.details);
                    SET_CURSOR(4);
                    data_03002818->unknown_964 = 0;
                    func_08089CAC(data_03002818->unknown_45c);
                    data_03002818->record.phase = 4;
                    func_08141540(100);
                    data_03002818->record.keys = 0;
                } else if (data_03002818->record.keys == 2) {
                    func_08141540(104);
                    SET_CURSOR(4);
                    data_03002818->unknown_964 = 0;
                    func_08089CAC(data_03002818->unknown_45c);
                    data_03002818->record.keys = 0;
                }
                {
                    u16 position = data_03002818->record.selection.position;
                    u16 k = data_03002818->record.keys;

                    if (k == 0x40 || k == 0x80) {
                        s32 limit = data_03002818->unknown_966 + 1;

                        data_03002818->record.keys = 0;
                        if (position > limit)
                            data_03002818->unknown_561 = 0;
                        else if (position + 5 < limit)
                            data_03002818->unknown_561 = 5;
                        else
                            data_03002818->unknown_561 = limit - position;
                        func_08088FEC(data_03002818->unknown_45c, 0);
                    } else
                        func_08088FEC(data_03002818->unknown_45c, 0);
                }
                if (result == 6)
                    func_0808A604(5, 2);
                break;
            } else {
                if (data_03002818->record.keys == 1) {
                    Rows28 *details = data_03002818->record.details;
                    s32 position = data_03002818->record.selection.position;

                    data_03002818->unknown_966 = selected_row(
                        &data_03002818->record.selection,
                        CURSOR_ROW());
                    data_03002818->unknown_964 = func_080876F4(0, 0, -1);
                    data_03002818->unknown_968 =
                        details->rows[data_03002818->unknown_966].slot;
                    data_03002818->unknown_1d04 = 0;
                    func_08141540(100);
                    func_08088DF0(data_03002818->unknown_45c, data_08393FEC, 6, 31, 1,
                                  0, 0, 3, 0, 0,
                                  data_03002818->unknown_966 - --position);
                    func_08141540(100);
                    data_03002818->record.keys = 0;
                } else if (data_03002818->record.keys == 2) {
                    data_03002818->record.keys = 0;
                    func_08141540(104);
                    data_03002818->unknown_1d06 = 4;
                    SET_CURSOR(4);
                    data_03002818->unknown_964 = 0;
                    data_03002818->unknown_95e = (data_03002818->unknown_95e & ~0xc) | 4;
                    func_08089CAC(data_03002818->unknown_45c);
                    *state = 1;
                    break;
                }
                if (data_03002818->record.keys == 0x20) {
                    data_03002818->record.keys = 0;
                    if (data_03002818->owner_count == 1)
                        break;
                    func_081443FC(SAVED(),
                                  &data_03002818->record, 204);
                    data_03002818->owner_state[data_03002818->owner] = 2;
                    data_03002818->owner = func_0808D5BC();
                    if (data_03002818->owner_state[data_03002818->owner] > 1) {
                        func_081443FC(&data_03002818->record,
                                      SAVED(), 204);
                        data_03002818->record.unknown_40 = 0;
                        func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
                        func_0808CBDC(data_03002818->owner, data_03002818->record.details);
                        data_03002818->record.phase = 4;
                        break;
                    }
                    data_03002818->record.unknown_40 = 0;
                    func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
                    func_0808CBDC(data_03002818->owner, data_03002818->record.details);
                    data_03002818->record.phase = 1;
                } else if (data_03002818->record.keys == 0x10) {
                    data_03002818->record.keys = 0;
                    if (data_03002818->owner_count == 1)
                        break;
                    func_081443FC(SAVED(),
                                  &data_03002818->record, 204);
                    data_03002818->owner_state[data_03002818->owner] = 2;
                    data_03002818->owner = func_0808D554();
                    if (data_03002818->owner_state[data_03002818->owner] > 1) {
                        func_081443FC(&data_03002818->record,
                                      SAVED(), 204);
                        data_03002818->record.unknown_40 = 0;
                        func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
                        func_0808CBDC(data_03002818->owner, data_03002818->record.details);
                        data_03002818->record.phase = 4;
                        break;
                    }
                    data_03002818->record.unknown_40 = 0;
                    func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
                    func_0808CBDC(data_03002818->owner, data_03002818->record.details);
                    data_03002818->record.phase = 1;
                }
            }
        } else
            data_03002818->timer--;
        if (result == 6)
            func_0808A604(5, 2);
        break;
    }
    case 19: {
        u8 *buffer = data_02003CB0;
        u32 id;
        void *text;
        s32 n;
        u16 attr;
        u8 *vram;
        u16 *p;
        u16 marks[42];
        u16 zero;
        s32 row;
        s32 index;

        func_080895A0();
        func_08087660(data_03003A00, data_03003A00 - 0x1a0, 64, 40);
        func_08087660(data_03003A00 + 32, data_03003A00 - 0x180, 64, 40);
        id = func_080876F4(0, 0, -1);
        text = data_08526680[data_0851D180[id * 16]];
        n = (12 - GetTextWidthInTiles()) >> 1; /* left column of the title */
        vram = (u8 *)0x6002a20;
        attr = (func_080CB99C(id) << 12) + 0xd000;
        func_080CB980(buffer, id);
        func_0814186C(buffer, vram, 64);
        p = func_0808B8E4(1, 1, n + 8, 0);
        p[0] = attr | 0x151;
        p[1] = attr | 0x152;
        p[32] = attr | 0x153;
        p[33] = attr | 0x154;
        func_0808B7C0(1, func_0808B8E4(1, 1, n + 10, 0), 0x155, 12, 0xc000);
        zero = 0;
        vram += 0x80;
        func_0814186C(&zero, vram, 0x1000180);
        DrawTextLine(data_03002818->unknown_68c, vram, text, 0, 1);
        for (n = 0; n <= 41; n++) {
            if (func_080CB5A8(n + 2, id))
                marks[n] = 1;
            else
                marks[n] = 0;
        }
        index = 2;
        for (row = 0; row <= 5; row++) {
            s32 column;

            for (column = 0; column <= 6; column++) {
                u16 mark = marks[index - 2];
                u16 palette = func_080CBA14(index);

                if (!mark)
                    palette -= 13;
                func_0808B80C(1, func_0808B8E4(1, 1, column * 4 + 1, row * 3 + 2),
                              (u16)(index * 8 - 15), 4, (u16)(palette << 12));
                index++;
            }
        }
        *state = 20;
        break;
    }
    case 20: {

        if (!(data_03000000[1] & 3))
            break;
        func_08141540(105);
        {
            volatile u16 zero = 0;
            func_0814186C((void *)&zero, func_0808B8E4(1, 1, 0, 0), 0x1000200);
        }
        func_08089570();
        func_080876F4(2, 0xffff, 1);
        func_0808A604(9, 2);
        func_0808A604(5, 2);
        data_03002818->unknown_95e = (data_03002818->unknown_95e & ~0xc) | 4;
        data_03002818->unknown_1d04 = data_03002818->unknown_42a;
        data_03002818->unknown_1d06 = 4;
        data_03002818->unknown_24 = 0;
        data_03002818->timer = 10;
        data_0200F298 = 1;
        *state = 24;
        break;
    }
    case 8: {
        u8 *buffer = data_02003CB0;

        data_03002818->unknown_43b = data_03002818->unknown_43a;
        data_03002818->unknown_43a = 3;
        data_03002818->unknown_1d04 = 0;
        StartDialog(buffer, 1, 39, data_03000990, data_03000E80, 2, 2,
                      24, 4, 928);
        *state = 9;
        break;
    }
    case 9: {
        s8 answer;

        if (!UpdateDialog())
            break;
        answer = GetDialogChoice();
        if (answer == 0) {
            ContinueDialog();
            data_03002818->unknown_43a = data_03002818->unknown_43b;
            data_0200F298 = 10;
            *state = 23;
        } else if (answer == 1) {
            ContinueDialog();
            data_03002818->unknown_43a = data_03002818->unknown_43b;
            data_03002818->unknown_25 = 15;
            SET_CURSOR(4);
            data_03002818->unknown_1d06 = 0;
            data_03002818->unknown_95e = (data_03002818->unknown_95e & ~0xc) | 8;
            data_0200F298 = 4;
            *state = 23;
        } else {
            ContinueDialog();
            data_03002818->unknown_43a = data_03002818->unknown_43b;
            data_03002818->unknown_25 = 15;
            data_0200F298 = 1;
            SET_CURSOR(4);
            *state = 23;
        }
        break;
    }
    case 10:
        data_03002818->unknown_25 = 10;
        func_08141540(156);
        SET_CURSOR(4);
        func_0808D0C4(data_03002818->owner, data_02003CB0);
        data_03002818->record.unknown_40 = 0;
        func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
        func_0808CBDC(data_03002818->owner, data_03002818->record.details);
        data_03002818->record.phase = 1;
        data_0200F298 = 1;
        *state = 23;
        break;
    case 23:
        if (data_03002818->unknown_25)
            data_03002818->unknown_25--;
        if (!UpdateDialog())
            break;
        data_03002818->unknown_42b = 5;
        *state = data_0200F298;
        break;
    case 24:
        if (data_03002818->unknown_25)
            data_03002818->unknown_25--;
        data_03002818->unknown_42b = 15;
        *state = data_0200F298;
        break;
    case 12:
        if (!data_030009E0[data_0200F299].active) {
            s32 row;

            SET_CURSOR(5);
            data_030009E0[6].unknown_34 = 31;
            fill16(0, (void *)0x600e1a0, 0x10007a0);
            for (row = 0; row <= 8; row++)
                func_0808B858(6, func_0808B8E4(6, 1, 0, row * 2), 0, 13);
            func_0808C9C4();
            *state = 11;
        }
        func_08082AEC(0, 1);
        break;
    case 26:
        if (data_030009E0[data_0200F299].active)
            break;
        *state = data_0200F298;
        break;
    case 11: {
        u8 height;

        func_08082AEC(0, 1);
        height = data_030009E0[6].unknown_34;
        if ((s8)height > 17) {
            data_030009E0[6].unknown_34 = height - 2;
            func_0808A604(6, 2);
            break;
        }
        if ((s8)height <= 16) {
            data_030009E0[6].unknown_34 = height + 2;
            func_0808A604(6, 2);
            break;
        }
        data_030009E0[5].unknown_32 = 17;
        data_030009E0[11].unknown_32 = 17;
        data_030009E0[2].unknown_32 = 17;
        func_0808A604(6, 2);
        *state = 16;
        break;
    }
    case 13: {
        u8 height;

        data_03002818->unknown_42b = 100;
        func_08082AEC(0, 1);
        height = data_030009E0[6].unknown_34;
        if ((s8)height <= 30) {
            data_030009E0[2].unknown_32 = 29;
            data_030009E0[6].unknown_30 = height;
            data_030009E0[6].unknown_34 = height + 8;
            func_0808A604(9, 2);
            func_0808A604(5, 2);
            func_0808A604(6, 3);
            break;
        }
        if (data_03002818->record.container->count == 0)
            func_080876F4(2, 0, 5);
        else
            func_080876F4(2, 0xffff, 1);
        data_030009E0[6].unknown_30 = 17;
        data_030009E0[6].unknown_34 = 31;
        SET_CURSOR(4);
        data_03002818->unknown_42b = 10;
        *state = 1;
        break;
    }
    case 16: {
        u8 choice = func_08082AEC(0, 0);
        u16 keys;

        if (choice == 255) {
            data_03002818->record.keys = 0;
            data_03002818->unknown_c20 = 0;
            data_03002818->unknown_c38 = 0;
            data_030009E0[5].unknown_32 = 24;
            data_030009E0[11].unknown_32 = 23;
            *state = 13;
            break;
        }
        keys = data_03002818->record.keys;
        if (keys == 0x100) {
            data_03002818->unknown_c20 = 0;
            data_03002818->unknown_c38 = 0;
            data_03002818->record.keys = 0;
            data_030009E0[5].unknown_32 = 24;
            data_030009E0[11].unknown_32 = 23;
            func_08141540(104);
            *state = 13;
        } else if (keys == 2) {
            data_03002818->unknown_c20 = 0;
            data_03002818->unknown_c38 = 0;
            data_030009E0[5].unknown_32 = 24;
            data_030009E0[11].unknown_32 = 23;
            func_08141540(104);
            data_03002818->record.keys = 0;
            *state = 13;
        } else if (keys == 0x20) {
            data_03002818->record.keys = 0;
            if (data_03002818->owner_count == 1)
                break;
            func_081443FC(SAVED(),
                          &data_03002818->record, 204);
            data_03002818->owner_state[data_03002818->owner] = 2;
            data_03002818->owner = func_0808D5BC();
            if (data_03002818->owner_state[data_03002818->owner] > 1) {
                func_081443FC(&data_03002818->record,
                              SAVED(), 204);
                data_03002818->record.unknown_40 = 0;
                func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
                func_0808CBDC(data_03002818->owner, data_03002818->record.details);
                data_03002818->record.phase = 4;
                break;
            }
            data_03002818->record.unknown_40 = 0;
            func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
            func_0808CBDC(data_03002818->owner, data_03002818->record.details);
            data_03002818->record.phase = 1;
        } else if (keys == 0x10) {
            data_03002818->record.keys = 0;
            if (data_03002818->owner_count == 1)
                break;
            func_081443FC(SAVED(),
                          &data_03002818->record, 204);
            data_03002818->owner_state[data_03002818->owner] = 2;
            data_03002818->owner = func_0808D554();
            if (data_03002818->owner_state[data_03002818->owner] > 1) {
                func_081443FC(&data_03002818->record,
                              SAVED(), 204);
                data_03002818->record.unknown_40 = 0;
                func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
                func_0808CBDC(data_03002818->owner, data_03002818->record.details);
                data_03002818->record.phase = 4;
                break;
            }
            data_03002818->record.unknown_40 = 0;
            func_0808BE0C(data_03002818->owner, data_03002818->owner_state);
            func_0808CBDC(data_03002818->owner, data_03002818->record.details);
            data_03002818->record.phase = 1;
        }
        if (choice == 6) {
            func_0808CACC();
            func_0808A604(5, 2);
        }
        break;
    }
    case 25:
        if (++data_03002818->unknown_24 == 2) {
            data_03002818->unknown_1d04 = 0;
            func_080876F4(2, 0, 4);
        }
        if (!data_030009E0[data_0200F299].active)
            *state = data_0200F298;
        break;
    case 21:
    case 22:
    case 255:
        break;
    }
}
