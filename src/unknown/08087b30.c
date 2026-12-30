#define ADDRESS_02003CB0 0x02003CB0

#include "ffta/unsigned_types.h"
typedef signed int s32;
extern u8 UnitPool[];
extern u8 *volatile JobMenuOwner;
extern const u8 PortraitVariantRows[];
extern const u8 PortraitResource[];
extern u32 ReadUnitRecordPropertyAndSlot(const void *, u8 *);
extern void DecodePortraitResource(const void *, void *, u32, u32);
extern void CopyPortraitCpuSet(const void *, void *, u32);

struct PortraitOutBytes { u8 all; u8 single; u8 unused[2]; };
void RefreshJobCompletionPortraits(u32 incoming) __asm__("CoreScene34_00087B30");
void RefreshJobCompletionPortraits(u32 incoming)
{
    struct PortraitOutBytes out;
    u32 slot = (u8)incoming;
    u8 *workspace;
    workspace = (u8 *)ADDRESS_02003CB0;
    if (slot == 255) {
        s32 index = 0;
        register u32 unit_offset __asm__("r6") = 0;
        u32 second_cursor = 0xFFFFEC00;
        u32 first_cursor = 0;
        do {
            u8 *destination = (u8 *)(0x06015300 + second_cursor);
            u32 pool_base;
            u8 *flag_address;
            u32 property;
            register u8 *query_input __asm__("r0");
            u8 *out_pointer;
            u8 *cache_entry;
            u32 cache_offset;
            if (index <= 7)
                destination = (u8 *)(0x06011000 + first_cursor);
            pool_base = (u32)UnitPool;
            flag_address = (u8 *)(unit_offset + pool_base);
            if (flag_address[132]) {
                query_input = (u8 *)(pool_base + 128);
                query_input = (u8 *)(unit_offset + (u32)query_input);
                out_pointer = &out.all;
                property = ReadUnitRecordPropertyAndSlot(query_input, out_pointer);
                cache_entry = JobMenuOwner;
                cache_offset = 0xBCC;
                __asm__("" : "+r"(cache_offset));
                cache_entry += cache_offset;
                cache_entry += index;
                out_pointer = &out.all;
                __asm__("" : "+r"(out_pointer));
                *cache_entry = *out_pointer;
                DecodePortraitResource(PortraitResource, workspace,
                                       PortraitVariantRows[property * 2], 1);
                CopyPortraitCpuSet(workspace, destination, 0x140);
            }
            {
                u32 unit_step = 264;
                register u32 vram_step __asm__("r1");
                __asm__("" : "+r"(unit_step));
                unit_offset += unit_step;
                vram_step = 640;
                second_cursor += vram_step;
                first_cursor += vram_step;
            }
            index++;
        } while (index <= 23);
    } else {
        u8 *destination;
        u32 pool_base;
        u32 unit_offset;
        u32 record_group;
        u32 variant;
        const u8 *resource;
        u8 *query_input;
        u32 property;
        if (slot <= 7)
            destination = (u8 *)(0x06011000 + slot * 640);
        else
            destination = (u8 *)(0x06015300 + (slot - 8) * 640);
        pool_base = (u32)UnitPool;
        record_group = slot * 33;
        unit_offset = record_group << 3;
        query_input = (u8 *)(unit_offset + pool_base);
        if (query_input[132]) {
            query_input = (u8 *)(pool_base + 128);
            query_input = (u8 *)(unit_offset + (u32)query_input);
            property = ReadUnitRecordPropertyAndSlot(query_input, &out.single);
            variant = PortraitVariantRows[property * 2];
            resource = PortraitResource;
            DecodePortraitResource(resource, workspace, variant, 1);
            CopyPortraitCpuSet(workspace, destination, 0x140);
        }
    }
}
