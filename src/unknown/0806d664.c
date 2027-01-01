/* SceneNestedState_0006D664: the reward-item scene's state machine (pick a
 * reward from the list, confirm and pay, show the item window, add the item):
 * [0x0806D664, 0x0806E0F0), 2,700 bytes.  Plain C.
 *
 * Disclosed levers (shape choices that the output depends on):
 * - Case 20: the layer buffers start at controller + 0xB54 (not at
 *   primary_image, which case 21 uploads).
 * - Case 21: the label index is an u16 (`0x2AF + suffix`).  The sum is then
 *   formed from an HImode constant register and a paradoxical subreg of the
 *   byte load, which combine cannot fold into one SImode add, so the constant
 *   is loaded and copied before the suffix load (`ldr r1; adds r4, r1, #0;
 *   ldrb r2; adds r4, r4, r2`), as in the original.
 * - Case 100: the price address is its own pointer (not a reused working
 *   variable), so the shared category variable takes r7 and state r8.
 * - Case 121: every controller access goes through one cell pointer
 *   (`u32 *cell = &gRewardControllerAddress`, kept in r9); the item_window
 *   offset is `0x1690 | Zero(*cell)` so cse keeps it in r4 across
 *   RenderWindowStep; y is read through the variable that held its offset;
 *   x is a plain field read, whose 0x16A0 constant reload takes r4 and which
 *   reload's move2add turns into `adds r4, #16`; the category block reads the
 *   definition base, then the save base, then the controller.
 * - PUBLISH_NEXT_STATE stores the next state through a fullword local.
 * Lanes 37-39 (docs/near-miss-triage.md). */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
#ifndef FFTA_TASK_GROUP_H
#define FFTA_TASK_GROUP_H

typedef unsigned char TaskU8;
typedef unsigned short TaskU16;
typedef unsigned int TaskU32;

/* A task group stores callback pointers separately from per-slot state bytes. */
typedef void (*TaskCallback)(TaskU8 slot, TaskU8 *state);

/* Offsets are grounded in retail loads/stores; semantic names remain inferred. */
struct TaskGroup {
    TaskU16 unknown_00;
    TaskU8 configured_slots;
    TaskU8 current_slot;
    TaskU8 processed_count;
    TaskU8 run_mode;
    TaskU16 unknown_06;
    TaskCallback *callbacks;
    TaskU8 *slot_state;
};

#endif

typedef void (*MenuHook)(void*);
struct InputHook { MenuHook callback; void *argument; u16 keys; u16 unknown0a; };
struct MenuList { u8 unknown00[12]; u16 *tiles; u8 unknown10[5]; u8 columns, rows, rows_plus_one; u16 unknown18, cursor, first_tile; u8 unknown1e, palette; };
struct WindowChild { u8 unknown00[17]; u8 selected_row; u8 unknown12[2]; };
struct Window {
    u16 *map_a,*map_b; void *tiles; u16 *tilemap;
    u8 x,y,width,height; u16 flags; u8 rows,page; u16 palette,tile;
    u8 unknown1c[16]; struct MenuList list;
    struct WindowChild child_a,child_b;
};
struct Dialog { u8 unknown00[0x797]; u8 state; u8 unknown798[2]; u8 message; };
struct ReturnInput { u8 *state; u32 next_state; u32 continuation; };
struct RewardController {
    u8 unknown00[0xb54]; u8 layer_buffers[0xcd8-0xb54]; struct Dialog dialog;
    u8 unknown1474[5]; u8 dialog_return; u8 unknown147a[2];
    struct TaskGroup group; u8 unknown148c[4]; u8 dirty; u8 unknown1491[3];
    struct Window primary_window; u8 primary_image[0x1690-0x1508];
    struct Window item_window; u8 item_image[0x39f4-0x1704];
    u8 text_state[0]; u8 unknown39f4[0x4418-0x39f4];
    struct InputHook hooks[2]; u8 unknown4430[12];
    struct ReturnInput cancel_input;
    u8 unknown4448[0x446c-0x4448]; u8 continuation;
    u8 unknown446d[0x44ef-0x446d]; u8 selected_reward;
    u8 unknown44f0[16]; u32 price;
    u8 unknown4504[0x4bfa-0x4504]; u8 timer; u8 unknown4bfb[2]; u8 message_base;
};
struct RewardParameters { u32 unknown0,unknown4,total_price; u16 item,category; };
struct RewardSave {
    u8 unknown00[0x1f30]; u16 reward_items[5]; u8 unknown1f3a[0x1f64-0x1f3a]; u32 money;
    u8 unknown1f68[0x20d0-0x1f68]; struct RewardParameters parameters;
};
struct ItemDefinition { u8 unknown00[24]; u8 category; u8 unknown19[7]; };
struct ItemClassRule { u8 unknown0,text_suffix; u16 price_factor; };
struct LayerDescriptor { u8 unknown00[16]; u8 *tile_data; u16 *map; };
struct InputState { u16 held,pressed,repeated; };
#define ASSERT_OFFSET(type,field,offset) typedef char Check_##field[(u32)&((struct type*)0)->field==(offset)?1:-1]
ASSERT_OFFSET(RewardController,layer_buffers,0xb54);
ASSERT_OFFSET(RewardController,dialog,0xcd8);
ASSERT_OFFSET(RewardController,dialog_return,0x1479);
ASSERT_OFFSET(RewardController,group,0x147c);
ASSERT_OFFSET(RewardController,dirty,0x1490);
ASSERT_OFFSET(RewardController,primary_window,0x1494);
ASSERT_OFFSET(RewardController,primary_image,0x1508);
ASSERT_OFFSET(RewardController,item_window,0x1690);
ASSERT_OFFSET(RewardController,item_image,0x1704);
ASSERT_OFFSET(RewardController,text_state,0x39f4);
ASSERT_OFFSET(RewardController,hooks,0x4418);
ASSERT_OFFSET(RewardController,cancel_input,0x443c);
ASSERT_OFFSET(RewardController,continuation,0x446c);
ASSERT_OFFSET(RewardController,selected_reward,0x44ef);
ASSERT_OFFSET(RewardController,price,0x4500);
ASSERT_OFFSET(RewardController,timer,0x4bfa);
ASSERT_OFFSET(RewardController,message_base,0x4bfd);
ASSERT_OFFSET(RewardSave,reward_items,0x1f30);
ASSERT_OFFSET(RewardSave,money,0x1f64);
ASSERT_OFFSET(RewardSave,parameters,0x20d0);
typedef char WindowSize[sizeof(struct Window)==116?1:-1];
typedef char MenuListSize[sizeof(struct MenuList)==32?1:-1];
typedef char ItemDefinitionSize[sizeof(struct ItemDefinition)==32?1:-1];
typedef char ItemClassRuleSize[sizeof(struct ItemClassRule)==4?1:-1];
extern u32 gRewardControllerAddress;
extern struct RewardSave gRewardSave;
extern const struct ItemDefinition gItemDefinitions[];
extern const struct ItemClassRule gItemClassRules[];
extern const u8 *const gRewardLabels[];
extern const u8 gItemFontArchive[];
extern struct LayerDescriptor gPrimaryLayer,gSecondaryLayer;
extern struct InputState gInput;
extern volatile u16 gDisplayControl;
extern u8 gItemVram[];
extern u32 CountRandomItemSlots(void);
extern void SetDialogState(struct Dialog*,u8);
extern u32 ReadDialogState(struct Dialog*);
extern void SetDialogMessage(struct Dialog*,u8);
extern u32 CompactRewardItems(void);
extern void SetupWindow(struct Window*,u8,u8,u8,u8,u16,u8);
extern void CreateLayerBuffers(struct Window*,void*,u8,u8);
extern u32 RenderWindowStep(struct Window*);
extern void UploadWindow(struct Window*,void*,u16,u16);
extern void ResetRewardRows(struct MenuList*);
extern u32 GetInventoryItemClass(u16);
extern void AppendRewardRow(struct MenuList*,u8,const u8*,u32,u16,u8);
extern void SetupWindowCallbacks(struct Window*,MenuHook,MenuHook);
extern void DrawWindowCursor(void*);
extern void ColorRewardRow(struct MenuList*,s8,u8,u8,u8);
extern void CopyRewardRows(struct MenuList*);
extern void CancelRewardInput(void*);
extern void ConfirmRewardInput(void*);
extern void SelectDialogContext(struct RewardController*);
extern void StartItemHelp(struct RewardController*,u16,struct LayerDescriptor*,struct LayerDescriptor*);
extern void ConfigureSceneWindow(u8,u8,u8,u8);
extern void ProcessWindowInput(struct Window*,u8,MenuHook,void*,struct InputHook*,u8);
extern void RefreshWindow(struct Window*);
extern void CloseWindow(struct Window*,u8);
extern s32 ReadConfirmation(void);
extern void DisplayMoney(s32,struct LayerDescriptor*,void*,u16,u16);
extern void InitializeWindow(struct Window*,void*,void*,u8,u8,u8,u8,u16,u8,u16,u16,u8);
extern void OpenWindow(struct Window*,u8);
extern void FillTiles(u16*,u16,u8,u16);
extern u16 DecodeItemFont(void*,const u8*,void*,u16,u8*,u8*);
extern void ClearTiles(void*,u16);
extern void PrepareTextSubwindow(struct MenuList*);
extern void DrawTextTiles(void*,void*,const u8*,u8,u8,u8,u8);
extern s32 AddInventoryItem(u16,u8);
extern s32 AdvanceDialog(void);
extern void AttachTaskCallback(struct TaskGroup*,u8,TaskCallback);
extern void ResumeInventoryMenu(u8,u8*);

/* Always 0: the upper half of a u16. Neither cse nor the tree folder sees
 * that (only combine does, through nonzero_bits), so `X | Zero(v)` is a
 * value cse cannot rewrite as a constant: case 121 keeps the item_window
 * offset 0x1690 in r4 across RenderWindowStep and advances it with
 * `adds r4, #16` (lane 38). */
static inline u32 Zero(s32 value)
{
    return (u16)value >> 16;
}

#define CONTROLLER ((struct RewardController *)gRewardControllerAddress)
/* GBA display-control MMIO: numeric hardware address is compiler-visible. */
#define DISPLAY_CONTROL (*(volatile u16 *)0x04000000)
/* Each original publication consumes a defined fullword next-state value in R0.
 * The macro contains the real store; the empty operand emits no instructions. */
#define PUBLISH_NEXT_STATE(value) \
    ({ u32 next_state = (u32)(value); \
       *state = next_state; })

void SceneNestedState_0006D664(u8 slot, u8 *state)
{
    u8 font_tiles[512];
    u8 decompression_scratch[512];
    u32 category;
    s32 current_state = *state;
    
    switch (current_state) {
    case 0:
        if (!(u8)CountRandomItemSlots()) {
            SetDialogState(&CONTROLLER->dialog, 4);
            SetDialogMessage(&CONTROLLER->dialog, (u8)(CONTROLLER->message_base + 7));
            PUBLISH_NEXT_STATE(1);
        } else {
            SetDialogState(&CONTROLLER->dialog, 6);
            PUBLISH_NEXT_STATE(2);
        }
        break;
    case 1:
        if ((u8)ReadDialogState(&CONTROLLER->dialog) == 5 && (gInput.pressed & 1))
            PUBLISH_NEXT_STATE(255);
        break;
    case 2:
        if (!(u8)ReadDialogState(&CONTROLLER->dialog))
            PUBLISH_NEXT_STATE(20);
        break;
    case 20:
        CompactRewardItems();
        if (!(u8)CountRandomItemSlots()) {
            SetDialogState(&CONTROLLER->dialog, 1);
            SetDialogMessage(&CONTROLLER->dialog, (u8)(CONTROLLER->message_base + 7));
            PUBLISH_NEXT_STATE(1);
        } else {
            SetupWindow(&CONTROLLER->primary_window, 4, 2, 22, 13, 192, 1);
            CreateLayerBuffers(&CONTROLLER->primary_window, CONTROLLER->layer_buffers, 10, 12);
            PUBLISH_NEXT_STATE(21);
        }
        break;
    case 21:
        if ((u8)RenderWindowStep(&CONTROLLER->primary_window)) {
            struct Window *window = &CONTROLLER->primary_window;
            void *image = CONTROLLER->primary_image;
            u16 first_tile = (s32)(gItemVram - gPrimaryLayer.tile_data) / 32;
            u8 row;
            const struct ItemDefinition *definitions;
            const u16 *reward_items;
            UploadWindow(window, image, first_tile, (u8)CountRandomItemSlots());
            ResetRewardRows(&CONTROLLER->primary_window.list);
            row = 0;
            definitions = gItemDefinitions;
            /* The original ROM definition base and RAM reward-list base are
             * independent values surviving every helper in this loop. */
            
            reward_items = gRewardSave.reward_items;
            /* This original list base survives every helper call in the row
             * loop, independently of the ROM definition base and entry. */
            
            for (; row < (u8)CountRandomItemSlots(); row++) {
                u16 item = reward_items[row];
                const struct ItemClassRule *rule;
                const struct ItemClassRule *rule_base;
                u16 label_index;
                u32 rule_address;
                u8 item_class;
                category = definitions[item].category;
                rule_base = gItemClassRules;
                /* Original materializes the ROM rule base before scaling the
                 * category; the resulting rule pointer crosses the helper. */
                
                rule_address = category * sizeof(*rule_base);
                
                rule_address += (u32)rule_base;
                rule = (const struct ItemClassRule *)rule_address;
                /* An u16 sum: see the header (case 21). */
                label_index = 0x2af + rule->text_suffix;
                item_class = GetInventoryItemClass(item);
                AppendRewardRow(({
                    struct RewardController *root = CONTROLLER;
                    u32 list_offset =
                        (u32)&((struct RewardController *)0)->primary_window.list;
                    
                    (struct MenuList *)((u8 *)root + list_offset);
                }), item_class,
                    gRewardLabels[label_index], 200 * rule->price_factor, row, 13);
            }
            PUBLISH_NEXT_STATE(22);
        }
        break;
    case 22:
        SetupWindowCallbacks(({
            struct RewardController *root = CONTROLLER;
            u32 window_offset =
                (u32)&((struct RewardController *)0)->primary_window;
            
            (struct Window *)((u8 *)root + window_offset);
        }), DrawWindowCursor, 0);
        ColorRewardRow(&CONTROLLER->primary_window.list, 0, 11, 2,
            (u8)(CONTROLLER->primary_window.list.columns - 2));
        {
            struct RewardController *controller = CONTROLLER;
            const struct WindowChild *selected_child =
                &controller->primary_window.child_a;
            u32 selected;
            
            selected = selected_child->selected_row;
            controller->selected_reward = selected;
        }
        CopyRewardRows(&CONTROLLER->primary_window.list);
        {
            struct RewardController *controller = CONTROLLER;
            controller->hooks[0].keys = 2;
            controller->hooks[0].callback = CancelRewardInput;
            controller->hooks[0].argument = &controller->cancel_input;
            controller->cancel_input.state = state;
            controller->cancel_input.next_state = 60;
            controller->cancel_input.continuation = 255;
            controller->hooks[1].keys = 1;
            controller->hooks[1].callback = ConfirmRewardInput;
            controller->hooks[1].argument = state;
        }
        PUBLISH_NEXT_STATE(23);
        break;
    case 23:
        if (gInput.pressed & 4) {
            SelectDialogContext(CONTROLLER);
            StartItemHelp(CONTROLLER,
                0x613 + gItemDefinitions[gRewardSave.reward_items[CONTROLLER->selected_reward]].category,
                &gPrimaryLayer, &gSecondaryLayer);
            ConfigureSceneWindow(2, 2, 26, 6);
            CONTROLLER->dialog_return = 23;
            PUBLISH_NEXT_STATE(140);
        } else {
            u8 selected;
            ProcessWindowInput(&CONTROLLER->primary_window, 1, 0, 0, CONTROLLER->hooks, 2);
            {
                const struct WindowChild *selected_child = &CONTROLLER->primary_window.child_a;
                /* Same physical child observation as state 22, after input
                 * processing; retain its own base before the byte member. */
                
                selected = selected_child->selected_row;
            }
            if (selected != CONTROLLER->selected_reward) {
                ColorRewardRow(&CONTROLLER->primary_window.list, (s8)CONTROLLER->selected_reward,
                    255, 2, (u8)(CONTROLLER->primary_window.list.columns - 2));
                ColorRewardRow(&CONTROLLER->primary_window.list, (s8)selected,
                    11, 2, (u8)(CONTROLLER->primary_window.list.columns - 2));
                CopyRewardRows(&CONTROLLER->primary_window.list);
                CONTROLLER->selected_reward = selected;
            }
        }
        RefreshWindow(&CONTROLLER->primary_window);
        break;
    case 60:
        CloseWindow(&CONTROLLER->primary_window, 1);
        PUBLISH_NEXT_STATE(61);
        break;
    case 61:
        if ((u8)RenderWindowStep(&CONTROLLER->primary_window))
            PUBLISH_NEXT_STATE(CONTROLLER->continuation);
        break;
    case 80:
        SetDialogState(&CONTROLLER->dialog, 1);
        SetDialogMessage(&CONTROLLER->dialog, (u8)(CONTROLLER->message_base + 1));
        PUBLISH_NEXT_STATE(81);
        break;
    case 81:
        if (!(u8)ReadDialogState(&CONTROLLER->dialog))
            PUBLISH_NEXT_STATE(20);
        break;
    case 100:
    {
        u32 price;
        struct RewardController *controller;
        const struct ItemDefinition *definitions = gItemDefinitions;
        struct RewardSave *save = &gRewardSave;
        u32 *price_address;
        /* The price address is its own pointer (not one working variable
         * reused for the definition base and the address): with it the
         * shared category variable conflicts with r4..r6 and takes r7,
         * and state gets r8, as in the original (lane 38). */
        controller = CONTROLLER;
        category = definitions[save->reward_items[controller->selected_reward]].category;
        price_address = &controller->price;
        price = 200 * gItemClassRules[category].price_factor;
        *price_address = price;
        {
            struct RewardParameters *parameters = &save->parameters;
            parameters->total_price = price;
        }
        SetDialogState(&controller->dialog, 1);
        SetDialogMessage(&CONTROLLER->dialog, (u8)(CONTROLLER->message_base + 3));
        PUBLISH_NEXT_STATE(101);
        break;
    }
    case 101:
        if ((u8)ReadDialogState(&CONTROLLER->dialog) == 5) {
            if (!(u8)ReadConfirmation()) {
                gRewardSave.money -= CONTROLLER->price;
                DisplayMoney(0, &gPrimaryLayer, 0, 20, 17);
                SetDialogState(&CONTROLLER->dialog, 4);
                SetDialogMessage(&CONTROLLER->dialog, (u8)(CONTROLLER->message_base + 6));
                PUBLISH_NEXT_STATE(102);
            } else {
                if ((s8)ReadConfirmation() == 1) {
                    SetDialogState(&CONTROLLER->dialog, 4);
                    SetDialogMessage(&CONTROLLER->dialog, (u8)(CONTROLLER->message_base + 11));
                } else if ((s8)ReadConfirmation() == -1) {
                    SetDialogState(&CONTROLLER->dialog, 6);
                }
                PUBLISH_NEXT_STATE(103);
            }
        }
        break;
    case 102:
        if ((u8)ReadDialogState(&CONTROLLER->dialog) == 5)
            PUBLISH_NEXT_STATE(120);
        break;
    case 103:
        if (!(u8)ReadDialogState(&CONTROLLER->dialog))
            PUBLISH_NEXT_STATE(20);
        break;
    case 104:
        if ((u8)ReadDialogState(&CONTROLLER->dialog) == 5 && (gInput.pressed & 1))
            PUBLISH_NEXT_STATE(255);
        break;
    case 120:
        InitializeWindow(&CONTROLLER->item_window, gPrimaryLayer.map, gSecondaryLayer.map,
            2, 9, 24, 6, 2048, 32, 13, 3, 11);
        OpenWindow(&CONTROLLER->item_window, 1);
        ConfigureSceneWindow(0, 0, 30, 15);
        PUBLISH_NEXT_STATE(121);
        break;
    case 121:
    {
        /* The controller cell address lives in r9 for the whole case; every
         * controller read is a fresh low temporary through it. */
        u32 *cell = &gRewardControllerAddress;
#define ROOT ((struct RewardController *)*cell)
        u32 offset = (u32)&((struct RewardController *)0)->item_window | Zero(*cell);
        if ((u8)RenderWindowStep((struct Window *)((u8 *)ROOT + offset))) {
            struct LayerDescriptor *fill_layer = &gSecondaryLayer;
            u8 *item_vram;
            u32 tile_byte_offset;
            {
                struct RewardController *controller = ROOT;
                /* The y offset goes through the variable that then holds y, so
                 * cse does not keep 0x16A1 for DrawTextTiles' y read. */
                u32 fill_y = (u32)&((struct RewardController *)0)->item_window.y;
                fill_y = *((u8 *)controller + fill_y);
                tile_byte_offset = (fill_y * 32 + controller->item_window.x) * 2 + 2;
            }
            FillTiles((u16 *)((u8 *)fill_layer->map + tile_byte_offset), 844, 11, 4);
            UploadWindow(&ROOT->item_window, ROOT->item_image,
                ({ u8 *layer_tiles = gPrimaryLayer.tile_data;
                   item_vram = gItemVram;
                   (s32)(item_vram - layer_tiles) / 32; }), 2);
            ROOT->item_window.list.palette = 11;
            {
                const struct ItemDefinition *definitions = gItemDefinitions;
                struct RewardSave *reward_save = &gRewardSave;
                struct RewardController *controller = ROOT;
                category = definitions[reward_save->reward_items[controller->selected_reward]].category;
                {
                    struct RewardParameters *parameters = &reward_save->parameters;
                    parameters->category = category;
                    parameters->item = reward_save->reward_items[controller->selected_reward];
                }
            }
            DecodeItemFont(font_tiles, gItemFontArchive, decompression_scratch, 1, 0, 0);
            ClearTiles(item_vram, ROOT->item_window.list.columns * 4);
            PrepareTextSubwindow(&ROOT->item_window.list);
            {
                struct RewardController *controller = ROOT;
                DrawTextTiles(controller->text_state, item_vram, font_tiles,
                    controller->item_window.list.columns, controller->item_window.x,
                    controller->item_window.y, 0);
            }
            ROOT->timer = 0;
            PUBLISH_NEXT_STATE(122);
        }
#undef ROOT
        break;
    }
    case 122:
        if (CONTROLLER->timer <= 59)
            CONTROLLER->timer++;
        if (((gInput.pressed & 1) && CONTROLLER->timer > 59) || (gInput.pressed & 2)) {
            AddInventoryItem(gRewardSave.reward_items[CONTROLLER->selected_reward], 1);
            gRewardSave.reward_items[CONTROLLER->selected_reward] = 0;
            CloseWindow(&CONTROLLER->item_window, 1);
            PUBLISH_NEXT_STATE(123);
        }
        break;
    case 123:
        if ((u8)RenderWindowStep(&CONTROLLER->item_window)) {
            if ((u8)CountRandomItemSlots()) {
                SetDialogState(&CONTROLLER->dialog, 6);
                PUBLISH_NEXT_STATE(103);
            } else {
                SetDialogState(&CONTROLLER->dialog, 4);
                SetDialogMessage(&CONTROLLER->dialog, (u8)(CONTROLLER->message_base + 7));
                PUBLISH_NEXT_STATE(104);
            }
        }
        break;
    case 140:
        if ((u16)AdvanceDialog()) {
            PUBLISH_NEXT_STATE(CONTROLLER->dialog_return);
            DISPLAY_CONTROL &= 0xdfff;
            ConfigureSceneWindow(0, 0, 0, 0);
            PUBLISH_NEXT_STATE(CONTROLLER->dialog_return);
        }
        break;
    case 255:
        AttachTaskCallback(&CONTROLLER->group, 0, ResumeInventoryMenu);
        CONTROLLER->dirty = 1;
        break;
    }
}
