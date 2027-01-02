#include "ffta/types.h"
struct BattleObject;
struct ListOwner;
struct UnitKindView { u8 unknown0[4]; u8 kind; };
struct BattleRegistry { u8 unknown0[16]; struct ListOwner *records; u8 unknown20[16]; u32 flags; };
struct BattleActorView {
    struct UnitKindView *unit;
    u8 unknown4[4];
    u16 x;
    s16 y;
    u16 z;
    u16 x_offset;
    u16 z_offset;
    u8 unknown18[30];
    u32 flags;
    u8 unknown52[2];
    u16 state;
    u8 unknown56[28];
    struct BattleObject *primary_object;
    struct BattleObject *secondary_object;
    u8 unknown92[36];
    struct BattleRegistry *registry;
};
struct CoordinateSearch {
    u32 unaccessed_word;
    s8 x, y;
    u16 unaccessed_padding;
    struct BattleActorView *found;
};
typedef void (*ObjectWordCallback)(struct BattleObject *, s32);
typedef u32 (*NodeVisitor)(void *, void *);
extern const ObjectWordCallback ObjectWordCallbackSlot __asm__("Import_08097F04_ObjectWordCallback");
extern void UpdateObjectCoordinates(struct BattleObject *, s32, s32, s32);
extern s32 ReadAdmissibleBattleCell(s32, s32);
extern void VisitBattleRecords(struct ListOwner *, NodeVisitor, void *);
extern u32 SelectActorAtCoordinates(void *, void *);
typedef char registry_offset_check[(u32)&((struct BattleActorView *)0)->registry==128?1:-1];
/* Keep the observed first halfword load out of combine's commuted PLUSmem.
 * The initialized HI operand constraint emits no instructions. */
u32 UpdateBattleActorObjects(struct BattleActorView *, struct BattleRegistry *)
    __asm__("CoreClosure31_00097F04");

static inline struct BattleActorView *FindActorAt(s32 x, s32 y, struct BattleRegistry *registry, u32 none)
{
    struct CoordinateSearch search;

    search.found = (struct BattleActorView *)none;
    search.x = x;
    search.y = y;
    VisitBattleRecords(registry->records, SelectActorAtCoordinates, &search);
    return search.found;
}

u32 UpdateBattleActorObjects(struct BattleActorView *actor, struct BattleRegistry *registry)
{
    s32 cell_value;
    u32 hidden;
    u8 kind;
    u16 state;
    struct BattleActorView *found;

    if (actor->flags & 1)
        return 1;
    if ((actor->flags & 0x20000) && (registry->flags & 64))
        return 1;
    UpdateObjectCoordinates(actor->primary_object,
                            (s16)(actor->x + actor->x_offset), actor->y,
                            (s16)(actor->z + actor->z_offset));
    hidden = actor->flags & 0x8000;
    if (hidden)
        return 1;
    kind = actor->unit->kind;
    if (kind == 31)
        return 1;
    if (kind == 64)
        return 1;
    if (kind == 65)
        return 1;
    if (kind == 66)
        return 1;
    if (kind == 67)
        return 1;
    if (kind == 68)
        return 1;
    if (kind == 69)
        return 1;
    if (kind == 70)
        return 1;
    state = actor->state;
    if (state == 0)
        return 1;
    if (state == 12)
        return 1;
    if (state == 16)
        return 1;
    if (state == 128)
        return 1;
    cell_value = ReadAdmissibleBattleCell((s8)(actor->x >> 5), (s8)(actor->z >> 5));
    found = FindActorAt(actor->x >> 5, actor->z >> 5, actor->registry, hidden);
    if (found != 0 && found != actor && actor->y > found->y + 48)
        cell_value = (found->y + 48) >> 4;
    if (actor->flags & 4)
        return 1;
    (ObjectWordCallbackSlot)(actor->secondary_object, -2);
    UpdateObjectCoordinates(actor->secondary_object,
                            (s16)(actor->x + actor->x_offset),
                            (s16)(cell_value << 4),
                            (s16)(actor->z + actor->z_offset));
    return 1;
}
