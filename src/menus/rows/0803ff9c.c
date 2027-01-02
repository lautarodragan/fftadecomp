/* Continuation of the retained menu-row controller source.
 * Shared record views adapted from src/engine/08041bb0.c:
 * shubshub/fftadecomp ce9961e68f9b1895829cf0e982d911f5959c1cd2,
 * src/08041BB0.c, Git blob 623d98018c2ac19b40843234e15b65960d9b60e1.
 * Only shared physical fields/ABI are reused; this is not that function body.
 * Existing [1] tail-prefix convention asserts no runtime owner capacity.
 */
#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h"

typedef struct {
    u16 unknown_00;
    u16 disabled;
    u8 unknown_04[4];
    const u8 *text;
    u8 unknown_0c[8];
} MenuRowEntry;
typedef struct {
    u8 unknown_00[24];
    MenuRowEntry *entries;
} MenuRowText;
typedef struct {
    u8 unknown_00[8];
    u8 flags;
} MenuRowFlags;
typedef struct {
    u8 unknown_00[16];
    u8 *tiles;
    u8 unknown_14[28];
    u16 display_id;
    u8 unknown_32[22];
    MenuRowFlags *flags;
    u8 unknown_4c[44];
    u8 list[72];
    u8 unknown_c0[8];
    MenuRowText *text;
} MenuRowRecord;
typedef struct {
    u8 unknown_000[0x954];
    MenuRowRecord records[1];
    u8 unknown_a20[0x22c];
    u8 text_state[1];
} MenuRowState;
typedef struct {
    u8 unknown_00[28];
    u16 *tiles;
    u8 unknown_20[22];
    s8 stride;
    u8 unknown_37[18];
    u8 row;
    s8 width;
    u8 circular_rows;
} MenuRowDisplay;
extern MenuRowState *NativeMenuRowRoot;
extern MenuRowDisplay NativeMenuRowDisplays[];
extern u32 NativeRowOffset(void *,s8,u16) asm("RetailCall_08037f40");
extern u32 NativeRowSelection(void *,u32) asm("RetailCall_08017b68");
extern void NativeRowFastFill(const void *,void *,u32) asm("RetailCall_08141868");
extern u32 NativeRowText(void *,u32,const u8 *,u32,u32) asm("RetailCall_08015110");

/* A halfword-sized mask, so that the test keeps the flags in their own register. */
typedef struct __attribute__((packed,aligned(2))) { u16 value; } HalfwordMask;

void RedrawNativeMenuRow(u32 slot,s8 row) asm("CoreRegion_0003FF9C");
void RedrawNativeMenuRow(u32 slot,s8 row)
{
    u8 *destination;
    const u8 *string;
    MenuRowText *text=NativeMenuRowRoot->records[slot].text;
    u32 flags;
    const MenuRowFlags *row_flags;
    HalfwordMask marker;
    u32 zero;
    u32 selected;
    u16 *cell;
    u32 display_id=NativeMenuRowRoot->records[slot].display_id;
    u16 width=NativeMenuRowDisplays[display_id].width;
    u16 row_offset=NativeRowOffset(NativeMenuRowRoot->records[slot].list,row,width);
    destination=NativeMenuRowRoot->records[slot].tiles+row_offset*32;
    zero=0;
    NativeRowFastFill(&zero,destination,0x01000000|(width<<4));
    selected=(u16)NativeRowSelection(NativeMenuRowRoot->records[slot].list,row);
    row_flags=NativeMenuRowRoot->records[slot].flags;
    marker.value=128;
    flags=row_flags->flags;
    if((u16)((u16)flags&marker.value)) {
        if(flags&8) {
            cell=NativeMenuRowDisplays[display_id].tiles+(NativeMenuRowDisplays[display_id].width+1)
                +NativeMenuRowDisplays[display_id].stride*((s8)NativeMenuRowDisplays[display_id].row+1)
                +(NativeMenuRowDisplays[display_id].stride<<1)*((s32)selected%((s8)NativeMenuRowDisplays[display_id].circular_rows>>1));
            cell[0]=0xD00B;
            cell[NativeMenuRowDisplays[display_id].stride]=0xD00C;
        } else {
            cell=NativeMenuRowDisplays[display_id].tiles
                +NativeMenuRowDisplays[display_id].stride*((s8)NativeMenuRowDisplays[display_id].row+1)
                +(NativeMenuRowDisplays[display_id].stride<<1)*((s32)selected%((s8)NativeMenuRowDisplays[display_id].circular_rows>>1));
            cell[0]=0xD00B;
            cell[NativeMenuRowDisplays[display_id].stride]=0xD00C;
        }
    }
    string=text->entries[selected].text;
    if(text->entries[selected].disabled==0)
        NativeRowText(NativeMenuRowRoot->text_state,(u32)destination,string,1,1);
    else
        NativeRowText(NativeMenuRowRoot->text_state,(u32)destination,string,0,1);
}
