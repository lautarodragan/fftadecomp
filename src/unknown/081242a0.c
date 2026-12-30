#include "story/interfaces/081242a0.h"
/* Script-selected unit creation/reuse; recruitment meaning is not established. */
struct Actor *SceneActionDependency_001242A0(u8 id,u8 x,u8 y,u8 z,u8 flag_selector,u8 job,u8 mode)
{
    struct Template definition;
    struct Actor *actor=0;
    struct Unit *unit;
    int signed_id;
    u32 shifted_producer;
    int signed_id_word;
    int actor_group;
    switch(mode) {
    case 0: break;
    case 1:
    case 2: {
    if ((u8)(id-20)<=3) {
        const u8 **tables=gTemplateTables;
        gCopyTemplate(&definition,tables[1]+(id*48-960),48);
    }
    else gCopyTemplate(&definition,&gDefaultTemplate,48);
    shifted_producer=(u32)id<<24;
    signed_id=(int)shifted_producer>>24;
    signed_id_word=(int)shifted_producer;
    if (signed_id>=0) definition.id=id;
    if (job>1) definition.job=job;
    definition.x=x; definition.y=y; definition.z=z;
    {
        struct Template *store_base=&definition;
        u32 flags;
        flags=definition.flags;
        if (flag_selector==1) flags|=0x8000;
        store_base->flags=flags;
    }
    {
        struct Template *store_base=&definition;
        u32 flags;
        flags=definition.flags;
        if (flag_selector==2) flags|=0x2000;
        store_base->flags=flags;
    }
    {
        struct Template *store_base=&definition;
        u32 flags;
        flags=definition.flags;
        if (flag_selector==3) flags|=0x1000;
        store_base->flags=flags;
    }
    if (id==255) {
        struct Unit *cursor=gUnitPool;
        int slot;
        slot=0;
        actor_group=178;
        for(;slot<24;) {
            if (cursor->flags&0x400) {unit=cursor;goto unit_selected;}
            ++slot;
            {
                register u32 displacement asm("r0")=sizeof(struct Unit);
                asm("" : "+r"(displacement));
                cursor=(struct Unit *)((u8 *)cursor+displacement);
            }
        }
        goto allocate;
    } else {
        if (signed_id<0) unit=NFindSpecial(id);
        else unit=NFindUnit(id);
        actor_group=id-77;
    }
unit_selected:
    if (!unit) {
allocate:
        unit=NFindEmpty(0);
        NConstruct(unit,&definition,0);
        if (signed_id_word<0) NSpecialRef(id)->unit=unit;
    } else {
existing:
        actor=NFindActor(NActorSystem(),unit);
        if (actor) goto finish;
        {
            u8 *position=&unit->x;
            {
                register u32 store_x asm("r1")=x;
                *position=store_x;
            }
            ++position;
            {
                register u32 store_y asm("r2")=y;
                *position=store_y;
            }
            ++position;
            *position=z;
        }
        {
            const struct Template *template_flags=&definition;
            u32 flags;
            register u32 additions asm("r1");

            flags=unit->flags;
            additions=template_flags->flags;
            flags|=additions;
            unit->flags=flags;
        }
    }
    actor=NCreateActor(NActorSystem(),unit);
    actor->unit->previous_x=actor->unit->x;
    actor->unit->previous_y=actor->unit->y;
finish:
    {
        u32 group_view=(u8)actor_group;
        if (group_view<=3) actor->flags|=4;
    }
    NFinishActor(actor,0,0);
    break;
    }
    }
    return actor;
}

/* Existing selected CompilerCallViaR3 at142250; declaration-only binding. */
