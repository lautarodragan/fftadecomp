#include "story/interfaces/081242a0.h"

/* Sets one template flag when the selector asks for it; the flags are always written back. */
#define SELECT_TEMPLATE_FLAG(value,flag) \
    do { \
        struct Template *target=&definition; \
        u32 flags=definition.flags; \
        if (flag_selector==(value)) flags|=(flag); \
        target->flags=flags; \
    } while(0)

/* The first pool unit that the story marked with flag 0x400, or 0. */
static inline struct Unit *FindReservedUnit(int *actor_group)
{
    struct Unit *unit=gUnitPool;
    int slot=0;

    *actor_group=178;
    for (;slot<24;++slot,++unit)
        if (unit->flags&0x400) return unit;
    return 0;
}

/* Script-selected unit creation/reuse; recruitment meaning is not established. */
struct Actor *SceneActionDependency_001242A0(u8 id,u8 x,u8 y,u8 z,u8 flag_selector,u8 job,u8 mode)
{
    struct Template definition;
    struct Actor *actor=0;
    struct Unit *unit;
    int actor_group;

    switch(mode) {
    case 0:
        break;
    case 1:
    case 2:
        if ((u8)(id-20)<=3) {
            const u8 **tables=gTemplateTables;

            gCopyTemplate(&definition,tables[1]+(id*48-960),48);
        } else
            gCopyTemplate(&definition,&gDefaultTemplate,48);
        if ((s8)id>=0) definition.id=id;
        if (job>1) definition.job=job;
        definition.x=x;
        definition.y=y;
        definition.z=z;
        SELECT_TEMPLATE_FLAG(1,0x8000);
        SELECT_TEMPLATE_FLAG(2,0x2000);
        SELECT_TEMPLATE_FLAG(3,0x1000);
        if (id==255) {
            /* The first pool unit that the story marked with flag 0x400. */
            unit=FindReservedUnit(&actor_group);
        } else {
            if ((s8)id<0) unit=NFindSpecial(id);
            else unit=NFindUnit(id);
            actor_group=id-77;
        }
        if (!unit) {
            unit=NFindEmpty(0);
            NConstruct(unit,&definition,0);
            if ((s8)id<0) NSpecialRef(id)->unit=unit;
        } else {
            actor=NFindActor(NActorSystem(),unit);
            if (actor) goto finish;
            unit->x=x;
            unit->y=y;
            unit->z=z;
            unit->flags|=definition.flags;
        }
        actor=NCreateActor(NActorSystem(),unit);
        actor->unit->previous_x=actor->unit->x;
        actor->unit->previous_y=actor->unit->y;
finish:
        if ((u8)actor_group<=3) actor->flags|=4;
        NFinishActor(actor,0,0);
        break;
    }
    return actor;
}
