typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct Unit { u8 pad0[6], kind, pad7[46], assigned53; };
struct Context {
    u8 pad0[0x1131], category, count, pad1133, mapping[0x1BE4 - 0x1134];
    u8 snapshot[264], pad1cec[32];
    struct Unit *unit;
};
struct Row {
    u16 index, status, pad4[2];
    const void *name;
    u16 description;
    u8 ability, pad15[5];
};
struct List {
    u32 count;
    const void *layout;
    u8 pad8[4], left, top, width, height;
    u16 tile;
    u8 zero18, pad19;
    u16 zero20;
    u8 spacing, zero23;
    struct Row *rows;
    u8 pad28[532];
    struct Row storage[256];
};
struct PackedAbility { u16 name, description; } __attribute__((packed));
struct Ability { u16 name, description; u8 tail[4]; };
extern struct Context *gContext;
extern const void *gTexts[];
extern const struct PackedAbility gPacked[];
extern const struct Ability *gAbilityBanks[];
extern const u8 gLayout[];
extern void *CopySnapshot(void *, const void *, u32);
extern u8 CollectPrimary(struct Unit *, u8 *);
extern u8 CollectCategory(struct Unit *, u8 *, u8);
extern u32 AbilityStatus(u8, u8);

static inline u32 GetAbilityStatus(u32 ability, u32 category)
{
    return AbilityStatus(ability, category);
}

static inline void FillRow(struct Row *row, int index, const void *name,
                           const struct Ability *entry, u8 ability)
{
    row->index = index;
    row->status = 1;
    row->name = name;
    row->description = entry->description;
    row->ability = ability;
}

u32 CoreScene34_0007D96C(int category, u8 unused, struct List *list)
{
    u8 choices[256];
    int count, index, length;
    const struct Ability *bank;
    u8 ability;
    struct Row *row, *rows;

    list->layout = gLayout;
    list->left = 0;
    list->top = 0;
    list->width = 14;
    list->height = 13;
    list->tile = 553;
    list->zero18 = 0;
    list->zero20 = 0;
    list->spacing = 16;
    list->zero23 = 0;
    rows = list->storage;
    list->rows = rows;
    gContext->category = category;
    count = 0;
    rows[count].description = 0;
    CopySnapshot(gContext->snapshot, gContext->unit, 264);
    if (category == 1) {
        length = CollectPrimary(gContext->unit, choices);
        for (index = 0; index < length; index++) {
            ability = choices[index];
            row = &rows[count];
            if (gContext->unit->assigned53 == ability)
                row->status = 0;
            else
                row->status = GetAbilityStatus(ability, category);
            row->index = count;
            row->name = gTexts[gPacked[ability].name];
            row->description = gPacked[ability].description;
            row->ability = ability;
            gContext->mapping[count] = ability;
            count++;
        }
    } else if (category == 2) {
        bank = gAbilityBanks[gContext->unit->kind];
        length = CollectCategory(gContext->unit, choices, 2);
        for (index = 0; index < length; index++) {
            ability = choices[index];
            FillRow(&rows[count], count, gTexts[bank[ability].name], &bank[ability], ability);
            gContext->mapping[count] = ability;
            count++;
        }
    } else if (category == 3) {
        bank = gAbilityBanks[gContext->unit->kind];
        length = CollectCategory(gContext->unit, choices, 3);
        for (index = 0; index < length; index++) {
            ability = choices[index];
            FillRow(&rows[count], count, gTexts[bank[ability].name], &bank[ability], ability);
            gContext->mapping[count] = ability;
            count++;
        }
    } else if (category == 5) {
        bank = gAbilityBanks[gContext->unit->kind];
        length = CollectCategory(gContext->unit, choices, 5);
        for (index = 0; index < length; index++) {
            ability = choices[index];
            FillRow(&rows[count], count, gTexts[bank[ability].name], &bank[ability], ability);
            gContext->mapping[count] = ability;
            count++;
        }
    }
    list->count = count;
    gContext->count = count;
    return count;
}
