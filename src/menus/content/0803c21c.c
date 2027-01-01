/* 0x0803C21C (2,042 bytes): one slot of the content panel: set up the window,
 * title and text for the selected content kind, run its dialogue or preview
 * list, and close it again. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
struct InputState { u16 repeated; u16 pressed; };
struct ServiceBuffers { u8 unknown00[20]; u8 *first; };
struct ContentOwner { u8 unknown00[29]; u8 content; };
/* The accessed part of the panel workspace (also used by 0x0803BAE8). */
struct PanelWorkspace {
    u8 unknown000[4];
    struct ContentOwner *owner;
    u8 unknown008[136];
    u16 *tiles_144;
    u16 *tiles_148;
    u8 unknown098[0x4b8 - 0x98];
    u8 closed[6];
    u8 active[6];
    u8 unknown4c4[0x994 - 0x4c4];
    u16 definition;
    u16 kind;
    u16 variant;
    u8 unknown99a[0xc08 - 0x99a];
    void *dialogue;
    u8 unknownc0c[0xc4c - 0xc0c];
    u8 text_context[4];
};
typedef char PanelKindOffset[(u32)&((struct PanelWorkspace *)0)->kind==0x996 ? 1 : -1];
typedef char PanelTextOffset[(u32)&((struct PanelWorkspace *)0)->text_context==0xc4c ? 1 : -1];
struct TransitionBank {
    u8 unknown000[380];
    u8 busy;
    u8 step;
    u8 unknown17e[3];
    u8 mode;
    u8 unknown182[8];
    u16 tile;
    u8 unknown18c[8];
    u16 *rows;
    u16 *layout;
    u8 unknown19c[8];
    u8 width;
    u8 height;
    u8 unknown1a6[10];
    u8 columns;
    u8 margin;
    u8 unknown1b2[18];
    u8 flag_452;
    u8 flag_453;
    u8 inner_width;
    u8 inner_height;
};
typedef char BankRowsOffset[(u32)&((struct TransitionBank *)0)->rows==404 ? 1 : -1];
typedef char BankFlagOffset[(u32)&((struct TransitionBank *)0)->flag_452==452 ? 1 : -1];
struct ContentRow8 { u16 unknown00; u16 identifier; u8 unknown04[4]; };
struct ContentRow36 { u16 unknown00; u16 identifier; u8 unknown04[32]; };
typedef char ContentRow8Size[sizeof(struct ContentRow8)==8 ? 1 : -1];
typedef char ContentRow36Size[sizeof(struct ContentRow36)==36 ? 1 : -1];
/* Only the accessed two-byte packed descriptor: bits7..14 form one index.
 * Bits0..6 and15 are observed but are not interpreted by this function. */
struct SavedDefinitionIndex {
    u16 unknown00 : 7;
    u16 definition_index : 8;
    u16 unknown15 : 1;
} __attribute__((packed));
typedef char SavedDefinitionIndexSize[sizeof(struct SavedDefinitionIndex)==2 ? 1 : -1];
/* Relative to the actual root+6*identifier base. This local view preserves the
 * descriptor's physical displacement, without defining a whole save format. */
struct SavedDefinitionView {
    u8 unknown00[0x2e36];
    struct SavedDefinitionIndex descriptor;
} __attribute__((packed));
struct Definition12 { u8 unknown00[6]; u8 category; u8 unknown07[5]; };
struct Definition27 { u8 text; u8 unknown01[26]; } __attribute__((packed));
extern struct PanelWorkspace *gPanelWorkspace;
extern u8 data_03000990[], data_030008B0[];
extern struct TransitionBank gTransitionBank;
extern struct InputState gInput;
extern struct ServiceBuffers gServiceBuffers;
struct DisplayRecord;
/* Only the observed fixed object prefix: original eight callback inputs load
 * the word at +4 from the same global parent, fresh after each helper. */
struct DisplayContextPrefix {
    u8 unknown00[4];
    struct DisplayRecord *record;
};
typedef char DisplayContextPrefixSize[sizeof(struct DisplayContextPrefix)==8 ? 1 : -1];
extern struct DisplayContextPrefix gDisplayContext;
extern u8 gSaveImage[];
extern u8 gSaveRoot[];
extern u8 gDialogResume;
extern u8 gContentCategory;
extern u16 gContentIdentifier;
extern const u8 *const gContentTexts[];
extern const u8 *const gDefaultTexts[];
extern const u8 *const gDerivedTexts[];
extern const u8 *const gPreviewTexts[];
extern const struct Definition12 gDefinitions12[];
extern const struct Definition27 gDefinitions27[];
extern const struct ContentRow36 gContentRows36[];
extern const struct ContentRow8 gContentRowsA[];
extern const struct ContentRow8 gContentRowsB[];
extern const struct ContentRow8 gContentRowsC[];
extern const struct ContentRow8 gContentRowsD[];
struct PreviewDefinition { u8 sprite; u8 text; u8 unknown02[6]; };
typedef char PreviewDefinitionSize[sizeof(struct PreviewDefinition)==8 ? 1 : -1];
extern const struct PreviewDefinition gPreviewDefinitions[];
extern void RequestService(u32);
struct TileWindow;
extern struct TileWindow *ConfigureTransition(u32,u8,u16 *,u16 *,u16 *,u16 *,
                                             u16 *,u16 *,u8,u8,u8,u8,u8,u8,
                                             u8,u8,u8,u8);
extern void RenderTextLayout(volatile u16 *,u32,u32,u32,u32,u32,u32);
extern void FillTextRows(volatile u16 *,u32,u32,u32,u32,u32,u32);
extern void CpuSet(const void *,void *,u32);
extern u16 *GridPointer(u32,u32,u32,u32);
extern u32 ReadTitleValue(const void *,u32,u32);
extern void DrawTitleValue(u32,u16 *,u32,u32);
extern void ClearRows(u32,u16 *,u16,u16);
extern void FillRows(u32,u16 *,u16,u16,u16);
extern void DrawBanner(void *,u16 *,u32,const u8 *,u16,u32);
extern u32 CollectPreviewEntries(u32,u8 *,u8 *);
extern u16 ProcessText(void *,void *,const u8 *,u8,u8);
extern void DrawPreview(s32,s32,u8,u8);
extern u32 RequestTransition(u32,u16);
extern void InitializeDialog(void *,u8,u32,void *,void *,u16,u16,u8,u8,u16);
extern void ConfigureDialogChild(u32);
extern u16 PollDialog(void);
extern void ClearDisplayRecord(void *,u32);

/* State byte of the slot's 204-byte row. */
#define SET_STATE(value) \
    { \
        u8 *panel_row = (u8 *)gPanelWorkspace; \
        panel_row += slot * 204; \
        panel_row[0x987] = (value); \
    }
/* The byte-mode argument is the high part of the u8 text index, always 0. A
 * literal 0 gives the same value but is set after the stack argument; the
 * original sets it before, as it does for a value cse cannot see through. */
#define DRAW_PREVIEW(index, tiles, x, y) \
    { \
        const struct PreviewDefinition *previews = gPreviewDefinitions; \
        const struct PreviewDefinition *preview = &previews[preview_ids[index]]; \
        text = gPreviewTexts[preview->text]; \
        ProcessText(gPanelWorkspace->text_context, (void *)(tiles), text, preview->text >> 8, 1); \
        DrawPreview(x, y, gPreviewDefinitions[preview_ids[index]].sprite, index); \
    }

void CoreRegion_0003C21C(u32 slot)
{
    u32 selector = 0;
    volatile u16 zero;
    u8 source_entries[4];
    u8 preview_ids[4];
    u32 kind;
    u32 variant;
    const u8 *text;
    u32 text_flags;
    s32 preview_count;

    struct PanelWorkspace *workspace = gPanelWorkspace;
    u8 *row = (u8 *)workspace;
    u8 *state;
    row += slot * 204;
    state = row + 0x987;
    switch (*state) {
    case 0:
        gContentCategory = 255;
        gContentIdentifier = 0;
        kind = workspace->kind;
        RequestService(101);
        gPanelWorkspace->active[slot] = 0;
        ConfigureTransition(5,12,gPanelWorkspace->tiles_148,gPanelWorkspace->tiles_144,
            (u16 *)gServiceBuffers.first,(u16 *)(gServiceBuffers.first+616),0,0,4,2,22,14,4,2,22,14,22,14);
        gTransitionBank.columns = 4;
        gTransitionBank.margin = 2;
        gTransitionBank.tile = 243;
        gTransitionBank.step = 0;
        gTransitionBank.flag_452 = 1;
        gTransitionBank.flag_453 = 1;
        gTransitionBank.inner_width = 20;
        gTransitionBank.inner_height = 7;
        zero = 0;
        CpuSet((const void *)&zero,(void *)0x06009960,0x01001900);
        RenderTextLayout(gTransitionBank.layout,gTransitionBank.width,gTransitionBank.height,192,gTransitionBank.width,5,12);
        FillTextRows(gTransitionBank.rows,22,14,192,22,1,10);
        DrawTitleValue(0xc044, GridPointer(5,1,1,1), ReadTitleValue(gSaveImage,68,22), 1);
        text_flags = 0;
        variant = gPanelWorkspace->variant;
        text = gContentTexts[gPanelWorkspace->owner->content+717];
        ClearRows(5,GridPointer(5,1,1,2),0,20);
        FillRows(5,GridPointer(5,1,1,2),203,20,0xc000);
        switch (kind) {
        case 1:
        case 2: {
            const u8 *save_base = gSaveRoot;
            const struct SavedDefinitionView *saved = (const struct SavedDefinitionView *)(save_base + 6*gPanelWorkspace->definition);
            u32 index = saved->descriptor.definition_index;
            const struct Definition12 *definition = gDefinitions12 + index;
            const struct Definition27 *derived = gDefinitions27 + definition->category;
            text = gDerivedTexts[derived->text];
            selector = 6;
            text_flags = 0xd000;
            gContentCategory = 6;
            gContentIdentifier = derived->text;
            break;
        }
        case 3:
            text = gDefaultTexts[2];
            selector = 1;
            text_flags = 0xe000;
            gContentCategory = 7;
            gContentIdentifier = gContentRowsA[variant].identifier;
            break;
        case 4:
            text = gDefaultTexts[3];
            selector = 0;
            text_flags = 0xd000;
            gContentCategory = 7;
            gContentIdentifier = gContentRows36[variant].identifier;
            break;
        case 5:
            text = gDefaultTexts[4];
            selector = 2;
            text_flags = 0xd000;
            gContentCategory = 7;
            gContentIdentifier = gContentRowsB[variant].identifier;
            break;
        case 6:
            text = gDefaultTexts[5];
            selector = 4;
            text_flags = 0xd000;
            gContentCategory = 7;
            gContentIdentifier = gContentRowsC[variant].identifier;
            break;
        case 7:
            text = gDefaultTexts[6];
            selector = 3;
            text_flags = 0xe000;
            gContentCategory = 7;
            gContentIdentifier = gContentRowsD[variant].identifier;
            break;
        case 9:
            text = gDefaultTexts[2];
            selector = 1;
            text_flags = 0xe000;
            gContentCategory = 7;
            gContentIdentifier = gContentRowsA[variant].identifier;
            break;
        case 8:
            text = gDefaultTexts[2];
            selector = 1;
            text_flags = 0xe000;
            gContentCategory = 7;
            gContentIdentifier = gContentRowsA[variant].identifier;
            break;
        case 10:
        case 11:
            SET_STATE(253)
            break;
        case 12:
            preview_count = CollectPreviewEntries(gPanelWorkspace->owner->content-1,source_entries,preview_ids);
            FillRows(5,GridPointer(5,1,1,2),203,20,0xc000);
            FillRows(5,GridPointer(5,1,1,5),243,20,0xc000);
            FillRows(5,GridPointer(5,1,1,7),283,20,0xc000);
            FillRows(5,GridPointer(5,1,1,10),323,20,0xc000);
            text = gDefaultTexts[7];
            DrawBanner((void *)0x06009960,GridPointer(5,1,1,2),5,text,0xe0cb,22);
            DRAW_PREVIEW(0, 0x06009ee0, 40, 72)
            DRAW_PREVIEW(1, 0x0600a1a0, 128, 72)
            if (preview_count > 2)
                DRAW_PREVIEW(2, 0x0600a3e0, 40, 88)
            if (preview_count > 3)
                DRAW_PREVIEW(3, 0x0600a6a0, 128, 88)
            text = gDefaultTexts[1];
            ProcessText(gPanelWorkspace->text_context,(void *)0x0600a860,text,0,1);
            gTransitionBank.mode = 3;
            RequestTransition(5,2);
            SET_STATE(3)
            return;
        }
        DrawBanner((void *)0x06009960,GridPointer(5,1,1,2),selector,text,text_flags|203,22);
        InitializeDialog(gPanelWorkspace->dialogue,gContentCategory,gContentIdentifier,data_03000990,data_030008B0,4,5,20,8,243);
        ConfigureDialogChild(2);
        SET_STATE(1)
        return;
    case 1:
        gTransitionBank.mode = 3;
        RequestTransition(5,11);
        gDialogResume = 2;
        SET_STATE(4)
        return;
    case 2:
        if (PollDialog() != 0) {
            if (gInput.repeated & 1)
                RequestService(105);
            SET_STATE(253)
        }
        return;
    case 3:
        if (gInput.pressed & 1) {
            RequestService(105);
            ClearDisplayRecord(gDisplayContext.record,3);
            ClearDisplayRecord(gDisplayContext.record,4);
            ClearDisplayRecord(gDisplayContext.record,5);
            ClearDisplayRecord(gDisplayContext.record,6);
            SET_STATE(253)
        } else if (gInput.pressed & 2) {
            RequestService(105);
            ClearDisplayRecord(gDisplayContext.record,3);
            ClearDisplayRecord(gDisplayContext.record,4);
            ClearDisplayRecord(gDisplayContext.record,5);
            ClearDisplayRecord(gDisplayContext.record,6);
            SET_STATE(253)
        }
        return;
    case 4:
        if (gTransitionBank.busy == 0)
            *state = gDialogResume;
        return;
    case 253:
        if (gTransitionBank.busy == 0) {
            gTransitionBank.mode = 3;
            RequestTransition(5,12);
            gDialogResume = 255;
            SET_STATE(4)
        }
        return;
    case 255:
        workspace->closed[slot] = 0;
        return;
    }
}
