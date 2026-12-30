#include "ffta/unsigned_types.h"
typedef signed int s32;
extern u8 *SceneDisplayRoot;
extern u8 PanelBufferState[];
extern u8 PanelLayouts[];
extern u8 ResourceScratch[];
extern const u8 UnitMenuLabels[];
extern u8 LabelTileBuffer[];
extern void *ConfigureUnitPanel(u32,u32,void *,void *,void *,void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void NativeCpuSet(const void *,void *,u32);
extern u16 *GetWindowCell(u32,u32,u32,u32);
extern void DrawWindowTileRun(u32,u16 *,u32,u32,u32);
extern void DrawUnitMenuLabel(u8 *,u8 *,const u8 *,u32,u32);
extern void RenderUnitPanelFrame(u16 *,u32,u32,u32,u32,u32,u32);
extern void FillUnitPanelRows(u16 *,u32,u32,u32,u32,u32,u32);
extern u32 LoadUnitPanelResource(void *,u32,u32);
extern void WriteUnitPanelTiles(u32,u16 *,u32,u32);
asm("\n\n\n\n\n.global LabelTileBuffer\n.set LabelTileBuffer,0x0600b4e0\n\n\n\n\n\n\n\n\n");
u32 InitializeUnitThreeRowPanel(u8 *incoming) __asm__("CoreScene34_000751AC");
u32 InitializeUnitThreeRowPanel(u8 *incoming)
{
    u8 *unit = incoming;
    u32 available = 0;
    u8 *scratch_load;
    u8 *scratch;
    u8 **root_cell;
    register u8 *flag_address __asm__("r0");
    u32 flag_offset;
    u32 one;
    u8 *owner;
    void *context24;
    void *context20;
    u8 *buffer_state;
    u8 *buffer;
    u8 *layout_init;
    u8 *layout_final;
    u16 zero;
    s32 index;
    u32 disabled_offset;
    u32 columns;
    u32 rows;
    u32 final_one;
    u32 tile_flags;
    u16 *tail_cell;
    u32 resource;
    scratch_load = ResourceScratch;
    scratch = scratch_load;
    root_cell = &SceneDisplayRoot;
    flag_address = *root_cell;
    flag_offset = 0xBF5;
    flag_address += flag_offset;
    one = 1;
    *flag_address = one;
    owner = *root_cell;
    context24 = *(void **)(owner+24);
    context20 = *(void **)(owner+20);
    buffer_state = PanelBufferState;
    buffer = *(u8 **)(buffer_state+16);
    ConfigureUnitPanel(4,12,context24,context20,buffer,buffer+264,available,available,
        17,8,12,9,17,8,12,9,12,9);
    layout_init = PanelLayouts;
    __asm__("" : "+r"(layout_init));
    {
        register u32 offset3 __asm__("r3") = 356;
        u32 offset1;
        u32 offset0;
        u8 *address0;
        u8 *address1;
        u16 *half_address;
        register u32 cleared __asm__("r1");
        register u32 continued_offset __asm__("r3");
        __asm__("" : "+r"(offset3));
        address0 = layout_init + offset3;
        *address0 = 17;
        offset1 = 357;
        address0 = layout_init + offset1;
        *address0 = 8;
        offset0 = 318;
        half_address = (u16 *)(layout_init + offset0);
        cleared = 0;
        offset0 += 105;
        *half_address = (u16)offset0;
        continued_offset = 305;
        address0 = layout_init + continued_offset;
        *address0 = cleared;
        offset1 = 376;
        address0 = layout_init + offset1;
        *address0 = one;
        continued_offset += 72;
        address0 = layout_init + continued_offset;
        *address0 = one;
        offset0 = 378;
        address1 = layout_init + offset0;
        *address1 = 11;
        continued_offset += 2;
        address1 = layout_init + continued_offset;
        *address1 = 6;
    }
    zero = (u16)available;
    NativeCpuSet(&zero,LabelTileBuffer,0x01000580);
    index = 0;
    disabled_offset = 1408;
    do {
        register s32 next __asm__("r4") = index+2;
        u16 *row;
        u32 tile_id;
        u16 *cell;
        register u32 tile_word __asm__("r2");
        register u32 stored_tile __asm__("r1");
        const u8 *label_base;
        u32 label_index;
        const u8 *label;
        row = GetWindowCell(4,1,1,next);
        tile_id = (u16)(11*index+423);
        DrawWindowTileRun(4,row,tile_id,11,0xC000);
        cell = GetWindowCell(4,1,0,index+3);
        tile_word = 0xD00C;
        __asm__("" : "+r"(tile_word));
        stored_tile = tile_word;
        *cell = (u16)stored_tile;
        label_base = UnitMenuLabels;
        label_index = (index>>1)+49;
        label = *(const u8 **)(label_base+4*label_index);
        if (index == 4) {
            const u8 *query_unit;
            available = 0;
            query_unit = unit;
            if (query_unit[6] <= 5)
                available = 1;
            if (available == 0)
                goto disabled;
        }
        {
            u8 *font = SceneDisplayRoot;
            u32 offset;
            u8 *destination;
            u32 row_byte_offset;
            u8 *tile_base;
            offset = 0x68C;
            font += offset;
            row_byte_offset = 352*index;
            tile_base = LabelTileBuffer;
            row_byte_offset += (u32)tile_base;
            destination = (u8 *)row_byte_offset;
            DrawUnitMenuLabel(font,destination,label,0,1);
        }
        goto next_row;
    disabled:
        {
            u8 *font = SceneDisplayRoot;
            u32 offset;
            offset = 0x68C;
            font += offset;
            DrawUnitMenuLabel(font,(u8 *)(0x0600B4E0u+disabled_offset),label,1,1);
        }
    next_row:
        index = next;
    } while (index <= 5);
    layout_final = PanelLayouts;
    __asm__("" : "+r"(layout_final));
    {
        u32 frame_offset = 332;
        u16 *frame;
        register u32 column_offset __asm__("r2");
        register u8 *column_address __asm__("r1");
        register u8 *row_address __asm__("r2");
        frame = *(u16 **)(layout_final+frame_offset);
        column_offset = 344;
        __asm__("" : "+r"(column_offset));
        column_address = layout_final+column_offset;
        columns = *column_address;
        frame_offset += 13;
        row_address = layout_final+frame_offset;
        rows = *row_address;
        RenderUnitPanelFrame(frame,columns,rows,192,columns,5,12);
    }
    {
        u32 fill_offset = 328;
        u16 *fill_surface;
        register u8 *fill_address __asm__("r0");
        fill_address = layout_final+fill_offset;
        fill_surface = *(u16 **)fill_address;
        FillUnitPanelRows(fill_surface,12,9,192,12,(final_one = 1),12);
    }
    tile_flags = 0xC03E;
    tail_cell = GetWindowCell(4,1,1,1);
    resource = LoadUnitPanelResource(scratch,62,3);
    WriteUnitPanelTiles(tile_flags,tail_cell,resource,1);
    flag_address = SceneDisplayRoot;
    flag_offset = 0xBF5;
    flag_address += flag_offset;
    *flag_address = final_one;
    return available;
}
