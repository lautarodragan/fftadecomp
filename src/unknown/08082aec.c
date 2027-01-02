/* CoreScene34_00082AEC: the owner selection-menu state machine (phases 0..13
 * and 99 at records[owner].phase, root data_03002818): [0x08082AEC,
 * 0x080835A4), 2,744 bytes.  Plain C: no inline asm, no register variables,
 * no Zero() lever.
 *
 * Shape choices the output depends on (lanes 38-43,
 * docs/near-miss-triage.md):
 * - The dispatch is a real switch with two break-only labels, 12 and 255:
 *   sixteen labels over range 255 give gcc's balanced compare tree (pivot 13
 *   for {12, 13, 99, 255}) instead of a jump table.
 * - Values set in several states (root, index, stride copies, row pointers)
 *   are one variable per set, so each is a block-local pseudo.
 * - COPY_ORDERED is a do/while(0) statement macro in states 99, 1 and 0 and
 *   a plain block in state 4 (loop notes raise the refs of the copied
 *   pointers; state 4's original allocation is the one without them).
 * - Phase stores with a fresh `owner * 204` go through a byte pointer
 *   (`p = root; p += owner * 204; p[0x2cba] = v`), the others as
 *   `*((u8 *)root + stride + 0x2cba)`.
 * - Several sums are written stride-first (`stride + (u32)root`) where the
 *   original adds in that order.
 * - State 3: the 0x2D10 flag address is advanced in place (so cse keeps no
 *   register holding root + stride) and the flag is or-ed as `u32`; the
 *   selection count takes `record + 0x78` with `record = ... + 0x2c88`,
 *   which cse folds into a fresh 0x2D00 that combine then folds into the add;
 *   the two cursor rows are read at the literal 0x2D20, a reload that
 *   reload_cse turns into `adds r5, #152`.
 * - State 10's two zero stores share one `u32` value.
 */
/* Same-target retained reconstruction by worker2 and worker4, continued by worker8.
 * Prior source and compile provenance are retained in local evidence.
 * First worker8 pass ports interfaces to mechanical address symbols, preserving
 * all original 14 cases, shared 56-byte frame obligation and 2744-byte span.
 * Callback declarations follow their existing exact C definitions. */
/* Same MENUS289-82AEC retained C by worker2 (round02); worker4 continuation.
 * Source history unchanged. T4 modifies only the actual row-fill byte quantity;
 * symbol-only bindings moved to symbols.s, no body ASM added.
 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
struct Selection32 {
    u8 unknown00[8];
    u16 *draw_buffer;
    u16 *backing_buffer;
    u8 unknown16[5];
    u8 width;
    u8 height;
    u8 circular_rows;
    s16 count;
    u16 position; /* Actual unsigned halfword producer for wrapped visible-row index. */
    u16 tile;
    u8 stride;
    u8 palette;
};
struct OrderRow20 {u8 unknown00[4];u16 display_id;u8 unknown06[2];u16 source_index;u8 unknown0A[10];};
struct PointerContainer {s32 count;u32 *pointer_words;u8 unknown08[16];struct OrderRow20 *order;};
/* Exact082254 shows the other pointer is an Object header, not a listdefinition. */
struct DetailRow20 { u8 unknown00[4]; u16 display_id; u8 unknown06[14]; };
struct DetailObject28 { u8 unknown00[24]; struct DetailRow20 *rows; };
struct OwnerCursor20 { u8 unknown00[17]; u8 row; u8 unknown12[2]; };
struct Menu116 { u8 panel[44]; struct Selection32 selection; struct OwnerCursor20 secondary; u8 scroll[20]; };
struct OwnerSelectionRecord204 {
    u8 unknown00[0x30];
    u16 slot;
    u8 phase;
    u8 unknown33[3];
    u8 byte36;
    u8 unknown37[9];
    u16 half40;
    u8 unknown42[6];
    struct PointerContainer *container;
    struct Menu116 menu;
    void *panel_data;
    u32 *ordered_output;
    struct DetailObject28 *details;
};
struct OwnerRoot82AEC {
    u8 unknown00[0x2c88];
    struct OwnerSelectionRecord204 records[0];
};
#define OFF(T,M) ((u32)&(((T*)0)->M))
typedef char SelectionSize[(sizeof(struct Selection32)==32)?1:-1];
typedef char SelectionStride[(OFF(struct Selection32,stride)==30)?1:-1];
typedef char OrderSize[(sizeof(struct OrderRow20)==20)?1:-1];
typedef char ContainerOrder[(OFF(struct PointerContainer,order)==24)?1:-1];
typedef char RecordSize[(sizeof(struct OwnerSelectionRecord204)==204)?1:-1];
typedef char RecordContainer[(OFF(struct OwnerSelectionRecord204,container)==72)?1:-1];
typedef char RecordOutput[(OFF(struct OwnerSelectionRecord204,ordered_output)==196)?1:-1];
extern struct OwnerRoot82AEC *data_03002818;
extern void func_080812E8(u32,void*,u32);
extern void func_080818A0(u32,void*,struct PointerContainer*,u32,u32);
extern void func_08082924(u32,u32);
extern u32 GetListIndex(struct Selection32*,s32);
extern u16 CountVisibleListRows(struct Selection32*);
extern void func_080876F4(u32,u32,u32);
extern void func_0808C630(u32);
extern void func_08080F68(struct Selection32*,s32,u32,u32);
extern void InitializeMenuListForWindow(void*,void*,u32,u32);
extern void InitializeListCursor(void*,struct Selection32*,void*,u32);
extern void InitializeScrollArrows(void*,struct Selection32*,void*,u32);
extern void func_0808286C(u32,u32);
extern void func_08081960(struct Selection32*);
extern void func_080814B4(u32,s32,struct Selection32*);
extern s32 func_08142950(s32,s32);
extern void UpdateScrollArrowFlags(void*);
extern u32 func_080823B0(u32);
extern void func_080817F8(u32);
extern u32 UpdateWindow(void*);
extern void OpenHelpDialog(void*,u32,void*,void*);
extern u32 UpdateDialog(void);
extern void func_08141868(const void*,void*,u32);
extern void func_0814186C(const void*,void*,u32);

/* Address-only interfaces retain the demonstrated helper/opaque buffer ABI. */
/* Same-ROM renderer layout: 08082924 and original 08083060..3070. */
struct Renderer76 { u8 unknown00[14]; u16 height; u8 unknown10[60]; };
typedef char RendererSize[(sizeof(struct Renderer76)==76)?1:-1];
extern struct Renderer76 data_030009E0[];
extern u8 data_02003CB0[];
extern u8 data_03000990[];
extern u8 data_03000E80[];
extern u16 data_03000000[3];
extern void func_08081078(u32 index, void *geometry);
extern void func_0808118C(u32 index, void *context);
extern void func_08085378(void);

#define HALF(P,O) (*(u16*)((u8*)(P)+(O)))
#define WORD(P,O) (*(u32*)((u8*)(P)+(O)))
#define CONTAINER(P,O) (*(struct PointerContainer**)((u8*)(P)+(O)))
#define SELECTION(P) ((struct Selection32*)((u8*)(P)+0x2d00))
/* Native row lives atcursor+17, notanindependent2D31base. Exact083FB0/081DEC idiom. */
#define CURSOR(P) (&((struct OwnerRoot82AEC *)(P))->records[owner].menu.secondary)
/* Four physically distinct source loops. This expansion preserves each loop's
 * count reread, wrapping u16 ordinal and pointer snapshots; it emits no helper. */
#define COPY_ORDERED_BODY(ROOT) \
    struct PointerContainer *container; \
    struct OrderRow20 *order; \
    u32 *output; u32 *words; u16 ordinal; \
    u32 **output_cell; struct PointerContainer **container_cell; \
    u8 *output_member_base; u8 *container_member_base; \
    u32 output_member_offset=OFF(struct OwnerRoot82AEC,records) \
        +OFF(struct OwnerSelectionRecord204,ordered_output); \
    u32 container_member_offset=OFF(struct OwnerRoot82AEC,records) \
        +OFF(struct OwnerSelectionRecord204,container); \
    /* Actual native output-member ADD precedes container observation. */ \
    output_member_base=(u8 *)(ROOT)+output_member_offset; \
    output_cell=(u32 **)(output_member_base+owner*204); \
    /* Actual independent full member-base ADD at 82BB0/82C40/82D08/82DE2. */ \
    container_member_base=(u8 *)(ROOT)+container_member_offset; \
    container_cell=(struct PointerContainer **)(container_member_base+owner*204); \
    /* Both actual cells exist at the original load boundary; the typed \
     * container load consumes this initialized address after the phase. */ \
    /* Real independent cells now exist without a zero-byte boundary. */ \
    container=*container_cell; \
    output=*output_cell; \
    for(ordinal=0;(s32)ordinal<container->count;ordinal=(u16)(ordinal+1)) \
        *output++=container->pointer_words[container->order[ordinal].source_index];
/* States 99, 1 and 0 use the statement form; state 4 the plain block (its
 * original allocation is the one without loop notes around the copy). */
#define COPY_ORDERED(ROOT) do { COPY_ORDERED_BODY(ROOT) } while(0)
#define COPY_ORDERED_BLOCK(ROOT) { COPY_ORDERED_BODY(ROOT) }
/* Same-ROM nested inline fill/clear helper retained by upstream contributors
 * in src/unknown/080817f8.c (shubshub/fftadecomp,
 * 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94, src/080817F8.c).
 * Only the actual existing window field/interface names are adapted. */
/* BIOS fill source-temporary convention reused/adapted from
 * vendor/pokeemerald/include/gba/macro.h CPU_FILL/CpuFastFill (pret contributors).
 * Same-ROM whole-exact source src/graphics/display/08023fd0.c demonstrates
 * the volatile BIOS-source exception. No ordinary RAM field is qualified. */
#define fill_selection16(VALUE, DESTINATION, SIZE) { \
    volatile u16 bios_source_half = (u16)(VALUE); \
    func_0814186C((const void *)&bios_source_half, (DESTINATION), \
        (((SIZE) / 2) & 0x1FFFFF) | 0x01000000); \
}

static inline void clear_selection_rows(struct Selection32 *selection)
{
    u16 *destination = selection->draw_buffer;
    u32 size = selection->width * sizeof(u16);
    int row;

    for (row = 0; row < selection->height * 2; row++) {
        fill_selection16(0, destination, size);
        destination += selection->stride;
    }
}
/* Same-ROM inline copy helper retained in src/unknown/08082924.c.
 * Upstream reuse/adaptation: shubshub/fftadecomp e1149cf7e771448e8d531abeded13923916237fc,
 * src/08082924.c inlined_08085558; upstream contributors; original provenance
 * remains in the canonical source. Only local type/field/interface names adapted. */
static inline void copy_visible_selection_rows(struct Selection32 *state, u16 index)
{
    u16 rows = CountVisibleListRows(state) * 2;
    int width = state->width;
    u16 *destination = state->draw_buffer;
    u32 remaining = rows;

    while (remaining != 0) {
        index = (u16)func_08142950(index, state->circular_rows * 2);
        func_0814186C(state->backing_buffer + width * index,
                      destination, ((u32)(width * sizeof(u16)) >> 1) & 0x001FFFFF);
        destination += state->stride;
        remaining--;
        index++;
    }
}

/* Same-ROM exact 0808537C, upstream reuse/adaptation from
 * shubshub/fftadecomp ece7856b4816550174d46a7e6e9b246a5a70a54c
 * src/0808537C.c; upstream contributors, notices retained.
 * The native state13 pair is the nondestructive-object instance. */
struct PollObject116 { u8 window_and_list[0x4c]; u8 first[20]; u8 second[20]; };
static inline void poll_real_object(u32 context, struct PollObject116 *object, s32 enabled)
{
    func_080812E8(context,object->first,enabled);
    if(enabled)
        func_080812E8(context,object->second,enabled);
}

/* Actual nested menu subobject and exact082924 attach_menu inline body.
 * Upstream adaptation: shubshub/fftadecomp e1149cf7e771448e8d531abeded13923916237fc,
 * src/08082924.c, upstream contributors; original notices retained.
 * Unlike a numeric cast, the producer below is the genuine record.menu member. */
typedef void (*MenuCallback)();
static inline void attach_real_menu(struct Menu116 *menu, MenuCallback select, MenuCallback change)
{
    struct Selection32 *list=&menu->selection;
    InitializeListCursor(&menu->secondary,list,(void *)select,0);
    InitializeScrollArrows(menu->scroll,list,(void *)change,13);
}

u32 CoreScene34_00082AEC(u32 owner,u32 poll_widgets)
{
    u8 * owner_snapshot_3;
    u32 index_4;
    u32 index_3;
    u32 index_2;
    u32 index_1;
    u32 stride_8;
    u32 stride_7;
    u32 stride_6;
    u32 stride_4;
    struct OwnerRoot82AEC * root_20;
    struct OwnerRoot82AEC * root_19;
    struct OwnerRoot82AEC * root_18;
    struct OwnerRoot82AEC * root_17;
    struct OwnerRoot82AEC * root_16;
    struct OwnerRoot82AEC * root_15;
    struct OwnerRoot82AEC * root_14;
    struct OwnerRoot82AEC * root_13;
    struct OwnerRoot82AEC * root_12;
    struct OwnerRoot82AEC * root_11;
    struct OwnerRoot82AEC * root_10;
    struct OwnerRoot82AEC * root_9;
    struct OwnerRoot82AEC * root_8;
    struct OwnerRoot82AEC * root_7;
    struct OwnerRoot82AEC * root_6;
    struct OwnerRoot82AEC * root_5;
    struct OwnerRoot82AEC * root_3;
    struct OwnerRoot82AEC * root_2;
    struct OwnerRoot82AEC * root_1;
    struct OwnerRoot82AEC **root_cell;
    struct OwnerRoot82AEC *root;
    struct OwnerRoot82AEC *entry_root; /* The one pre-helper snapshot is not a later reload value. */
    u8 *owner_snapshot;
    u32 stride;
    s32 state;
    u32 slot;
    u32 index;
    struct Selection32 *selection;
    u8 *panel;
    void *callback;
    s32 row;
    u32 count;
    u32 row_index;
    u32 width;
    u16 *destination;
    u8 metadata;
    if(poll_widgets==1) {
        u8 *bypass_root;
        u32 bypass_slot; /* This halfword observation belongs only to this helper pair. */
        root_cell=&data_03002818;
        /* This actual symbol address is materialized before the initial root
         * load and survives both helpers into this distinct return path. */
        bypass_root=(u8 *)*root_cell;
        stride=owner*204;
        /* The original loaded root is consumed into this owner row, then
         * advanced to the boundary address after its last other consumer. */
        bypass_root += stride;
        bypass_slot=HALF(bypass_root,0x2cb8);
        func_080812E8(bypass_slot,bypass_root+0x2d20,1);
        bypass_root += 0x2d34;
        func_080812E8(bypass_slot,bypass_root,1);
        {
            /* Root first, then the row: the original's `adds r0, r0, r6`
             * (the member form sums stride + root). */
            u8 *bypass_phase=(u8 *)*root_cell+stride+0x2cba;
            /* The original branch passes the complete byte address to its shared load. */
            
            return *bypass_phase;
        }
    }
    root_cell=&data_03002818;
    entry_root=*root_cell;
    stride=owner*204;
    state=((struct OwnerRoot82AEC *)entry_root)->records[owner].phase;
    /* A real switch (lane 42). The original's balanced compare tree (pivots
     * 7, 3, 1, 0, 5, 11, 9, 13, 99) is gcc's case tree for 16 labels:
     * 0..13, 99 and 255. Cases 12 and 255 only break; 255 (the phase state 9
     * sets) makes the range 255 > 10 * 16, so expand_end_case emits a tree
     * instead of a table, and 12 makes 13 the pivot of {12, 13, 99, 255}. */
    switch(state) {
    case 99:
        ((u8 *)entry_root)[0x42b]=0;
        root_1=data_03002818;
        COPY_ORDERED(root_1);
        {
            volatile u32 bios_source_word=0;
            func_08141868((const void *)&bios_source_word,(void*)0x0600c520,0x01000720);
        }
        clear_selection_rows(&((struct OwnerRoot82AEC *)data_03002818)->records[owner].menu.selection);
        {
            u8 *phase_base=(u8 *)data_03002818;
            phase_base+=owner*204;
            phase_base[0x2cba]=3;
        }
        break;
    case 8:
        ((struct OwnerRoot82AEC *)entry_root)->records[owner].byte36=255;
        func_080817F8(owner);
        *((u8 *)data_03002818+stride+0x2cba)=9;
        break;
    case 1:
        COPY_ORDERED(entry_root);
        {
            volatile u32 bios_source_word=0;
            func_08141868((const void *)&bios_source_word,(void*)0x0600c520,0x01000720);
        }
        clear_selection_rows(&((struct OwnerRoot82AEC *)data_03002818)->records[owner].menu.selection);
        {
            u8 *phase_base=(u8 *)data_03002818;
            phase_base+=owner*204;
            phase_base[0x2cba]=3;
        }
        break;
    case 0:
        ((u8 *)entry_root)[0x42b]=0;
        fill_selection16(0,(void*)0x0600c520,0x1c80);
        root_2=data_03002818;
        COPY_ORDERED(root_2);
        {
            u8 *phase_base=(u8 *)data_03002818;
            phase_base+=owner*204;
            phase_base[0x2cba]=2;
        }
        break;
    case 2:
        ((u8 *)entry_root)[0x42b]=0;
        root_3=data_03002818;
        {
            u8 *panel_3=root_3->records[owner].menu.panel;
            u8 *container_base=(u8 *)root_3+0x2cd0;
            func_080818A0(owner,panel_3,
                *(struct PointerContainer **)(container_base+stride),255,255);
        }
        *((u8 *)data_03002818+stride+0x2cba)=3;
        break;
    case 4:
        COPY_ORDERED_BLOCK(entry_root);
        {
            volatile u32 bios_source_word=0;
            func_08141868((const void *)&bios_source_word,(void*)0x0600c520,0x01000720);
        }
        clear_selection_rows(&((struct OwnerRoot82AEC *)data_03002818)->records[owner].menu.selection);
        func_08082924(owner,1);
        index_1=(u16)GetListIndex(&data_03002818->records[owner].menu.selection,
                                     (s8)CURSOR(data_03002818)->row);
        {
            struct OwnerRoot82AEC *details_root=data_03002818;
            struct DetailObject28 *selected_details; /* This actual observation dies before row repaint. */
        selected_details=((struct OwnerRoot82AEC *)details_root)->records[owner].details;
        if(((u8 *)details_root)[0x44d]==2) {
            if(((struct OwnerRoot82AEC *)details_root)->records[owner].container->count==0) {
                func_080876F4(2,0,5);
                func_0808C630(0);
            } else {
                func_080876F4(2,selected_details->rows[index_1].display_id,1);
            }
        }
        root_5=data_03002818;
        if(((u8 *)root_5)[0xc20]!=0) {
            func_0808C630(selected_details->rows[index_1].display_id);
            ((u8 *)data_03002818)[0x42b]=1;
        } else {
            ((u8 *)root_5)[0x42b]=0;
        }
        }
        {
            struct OwnerRoot82AEC **repaint_cell=&data_03002818;
        stride_4=owner*204;
        count=(u16)CountVisibleListRows(SELECTION(stride_4+(u32)(*repaint_cell)));
        row=0;
        if(row<(s32)count) {
            /* Native82FF0 mutates the actual working offset; recomputed below. */
            stride_4+=0x2c88;
            do {
                func_08080F68(&((struct OwnerSelectionRecord204*)
                    (((u8 *)(*repaint_cell))+stride_4))->menu.selection,(s8)row,12,17);
                ++row;
            } while(row<(s32)count);
        }
        }
        root_cell=&data_03002818;
        stride=owner*204;
        root_6=*root_cell;
        func_08080F68(&((struct OwnerRoot82AEC *)root_6)->records[owner].menu.selection,(s8)CURSOR(root_6)->row,11,17);
        owner_snapshot=(u8 *)*root_cell;
        /* Actual root_6 observation belongs to this post-draw predecessor. */
        
        goto poll_then_six;
    case 3:
        if(((struct OwnerRoot82AEC *)entry_root)->records[owner].half40!=0) {
            InitializeMenuListForWindow(((struct OwnerRoot82AEC *)entry_root)->records[owner].menu.panel,
                ((struct OwnerRoot82AEC *)entry_root)->records[owner].panel_data,
                data_030009E0[((struct OwnerRoot82AEC *)entry_root)->records[owner].slot].height,
                HALF(((struct OwnerRoot82AEC *)entry_root)->records[owner].container,0));
            root_7=data_03002818;
            if(((struct OwnerRoot82AEC *)root_7)->records[owner].container->count>0) {
                attach_real_menu(&((struct OwnerRoot82AEC *)root_7)->records[owner].menu,
                    func_08081078,func_0808118C);
            } else {
                attach_real_menu(&((struct OwnerRoot82AEC *)root_7)->records[owner].menu,
                    func_08085378,func_0808118C);
            }
            {
                struct OwnerRoot82AEC *setup_root=data_03002818;
                stride_6=owner*204;
                func_0808286C(owner,setup_root->records[owner].half40);
            }
            func_08081960(SELECTION(stride_6+(u32)data_03002818));
            root_8=data_03002818;
            {
                u8 *flags_8=(u8 *)root_8+stride_6;
                u32 flag_bits;
                u32 flag_bit;
                flags_8+=0x2d10;
                flag_bits=*(u16 *)flags_8;
                flag_bit=2;
                flag_bit|=flag_bits;
                *(u16 *)flags_8=flag_bit;
            }
            {
                u8 *record_8=(u8 *)(stride_6+(u32)root_8)+0x2c88;
                count=(u16)CountVisibleListRows((struct Selection32 *)(record_8+0x78));
            }
            row=0;
            if(row<(s32)count) {
                /* Native8314E same destructive offset, dead after sweep. */
                stride_6+=0x2c88;
                do {
                    func_080814B4(owner,(s16)row,
                      &((struct OwnerSelectionRecord204*)
                        (((u8 *)data_03002818)+stride_6))->menu.selection);
                    ++row;
                } while(row<(s32)count);
            }
            root_9=data_03002818;
            stride_7=owner*204;
            /* Canonical082924 passes each actual member directly; no biased row cache. */
            copy_visible_selection_rows(
                &((struct OwnerRoot82AEC *)root_9)->records[owner].menu.selection,
                (u16)(((struct OwnerRoot82AEC *)root_9)->records[owner].menu.selection.position*2));
            {
                struct OwnerRoot82AEC **refresh_cell=&data_03002818;
                u32 refresh_offset;
                u32 cursor_origin;
            stride_8=owner*204;
            cursor_origin=OFF(struct OwnerRoot82AEC,records);
            refresh_offset=stride_8+cursor_origin;
            {
                struct OwnerRoot82AEC *draw_root=(*refresh_cell);
                struct Selection32 *draw_selection=&((struct OwnerSelectionRecord204*)
                    (((u8 *)draw_root)+refresh_offset))->menu.selection;
                u8 *cursor_base=(u8 *)(stride_8+(u32)draw_root);
                func_08080F68(draw_selection,(s8)((struct OwnerCursor20*)
                    (cursor_base+0x2d20))->row,11,17);
            }
            root_10=(*refresh_cell);
            selection=&((struct OwnerSelectionRecord204*)
                (((u8 *)root_10)+refresh_offset))->menu.selection;
            index_2=(u16)GetListIndex(selection,(s8)((struct OwnerCursor20*)
                ((u8 *)(stride_8+(u32)root_10)+0x2d20))->row);
            root_11=(*refresh_cell);
            {
                struct DetailObject28 *refresh_details;
            refresh_details=((struct OwnerRoot82AEC *)root_11)->records[owner].details;
            if(((u8 *)root_11)[0x44d]==2)
                func_080876F4(2,refresh_details->rows[index_2].display_id,1);
            if(((u8 *)(*refresh_cell))[0xc20]!=0)
                func_0808C630(refresh_details->rows[index_2].display_id);
            }
            *((u8 *)(*refresh_cell)+stride_8+0x2cba)=7;
            }
        } else {
            func_08082924(owner,0);
            root_12=data_03002818;
            index_3=(u16)GetListIndex(&((struct OwnerRoot82AEC *)root_12)->records[owner].menu.selection,
                                         (s8)CURSOR(root_12)->row);
            root_13=data_03002818;
            {
                struct DetailObject28 *fallback_details;
            fallback_details=((struct OwnerRoot82AEC *)root_13)->records[owner].details;
            if(((u8 *)root_13)[0x44d]==2) {
                if(((struct OwnerRoot82AEC *)root_13)->records[owner].container->count==0) {
                    func_080876F4(2,0,5);
                    func_0808C630(0);
                } else {
                    func_080876F4(2,fallback_details->rows[index_3].display_id,1);
                }
            }
            if(((u8 *)data_03002818)[0xc20]!=0)
                func_0808C630(fallback_details->rows[index_3].display_id);
            }
            {
                u32 close_offset; /* Real byte offset: owner delta, then phase origin after its last use. */
            close_offset=owner*204;
            root_14=data_03002818;
            func_08080F68(&((struct OwnerRoot82AEC *)root_14)->records[owner].menu.selection,(s8)CURSOR(root_14)->row,11,17);
            {
                u8 *phase_byte=(u8 *)data_03002818;
                phase_byte+=close_offset;
                close_offset=OFF(struct OwnerRoot82AEC,records)
                    +OFF(struct OwnerSelectionRecord204,phase);
                
                phase_byte+=close_offset;
                *phase_byte=6;
            }
            }
        }
        break;
    case 7:
        UpdateScrollArrowFlags(entry_root->records[owner].menu.scroll);
        owner_snapshot=(u8 *)*root_cell;
    poll_then_six:
        owner_snapshot+=stride;
        slot=HALF(owner_snapshot,0x2cb8);
        func_080812E8(slot,owner_snapshot+0x2d20,1);
        owner_snapshot += 0x2d34;
        func_080812E8(slot,owner_snapshot,1);
        *((u8 *)*root_cell+stride+0x2cba)=6;
        break;
    case 5:
        index_4=(u16)GetListIndex(&((struct OwnerRoot82AEC *)entry_root)->records[owner].menu.selection,
                                     (s8)CURSOR(entry_root)->row);
        root_15=data_03002818;
        {
            struct DetailObject28 *state5_details;
        state5_details=((struct OwnerRoot82AEC *)root_15)->records[owner].details;
        if(((u8 *)root_15)[0xc20]!=0)
            func_0808C630(state5_details->rows[index_4].display_id);
        }
        /* The original falls through into state6 input dispatch. */
    case 6:
        {
            u32 result=func_080823B0(owner);
            struct OwnerRoot82AEC *dispatch_root=data_03002818;
            u32 dispatch_delta=owner*204;
            /* Full helper return; narrowing occurs at the actual byte store. */
            *((u8 *)dispatch_root+dispatch_delta+0x2cba)=result;
            root_16=data_03002818;
            owner_snapshot_3=((u8 *)root_16)+dispatch_delta;
        }
        slot=HALF(owner_snapshot_3,0x2cb8);
        func_080812E8(slot,owner_snapshot_3+0x2d20,1);
        owner_snapshot_3 += 0x2d34;
        func_080812E8(slot,owner_snapshot_3,1);
        break;
    case 13:
        poll_real_object(((struct OwnerRoot82AEC *)entry_root)->records[owner].slot,
            (struct PollObject116 *)&((struct OwnerRoot82AEC *)entry_root)->records[owner].menu,1);
        break;
    case 9:
        if((u8)UpdateWindow(((struct OwnerRoot82AEC *)entry_root)->records[owner].menu.panel)!=0)
            *((u8 *)data_03002818+stride+0x2cba)=255;
        break;
    case 10:
        {
        u32 cleared;
        ((u8 *)entry_root)[0x1d04]=cleared=0;
        root_17=data_03002818;
        {
            u8 saved_mode=((u8 *)root_17)[0x43a];
            ((u8 *)root_17)[0x43b]=saved_mode;
        }
        root_18=data_03002818;
        HALF(root_18,0xc0c)=cleared;
        ((u8 *)root_18)[0x43a]=3;
        }
        OpenHelpDialog(data_02003CB0,
            HALF(((u8 *)data_03002818)+stride,0x2cc0),data_03000990,data_03000E80);
        *((u8 *)data_03002818+stride+0x2cba)=11;
        break;
    case 11:
        if((u16)UpdateDialog()!=0) {
            ((u8 *)data_03002818)[0x42b]=10;
            root_19=data_03002818;
            {
                u8 restored_mode=((u8 *)root_19)[0x43b];
                ((u8 *)root_19)[0x43a]=restored_mode;
            }
            root_20=data_03002818;
            metadata=((u8 *)root_20)[0x42a];
            if((s8)((u8 *)root_20)[0x42a]>=0) ((u8 *)root_20)[0x1d04]=metadata;
            *((u8 *)data_03002818+stride+0x2cba)=6;
        }
        HALF(data_03000000,0)=0;
        HALF(data_03000000,2)=0;
        break;
    case 12:
    case 255:
        break;
    }
    return data_03002818->records[owner].phase;
}
