typedef unsigned char u8;
typedef unsigned int u32;
extern u8 *RosterDisplayRoot;
extern u8 RosterResourceScratch[];
extern u8 RosterPaletteSnapshot[];
extern u32 QuerySelectedRosterResource(void *);
extern void *CopySelectedRosterResource(void *,void *);
extern u32 QuerySelectedRosterVariant(void *,u32);
extern void PrepareRosterVariant(void *,u32);
extern void *GetSelectedRosterReference(void *);
extern void CopyRosterWords(const void *,void *,u32);

void PrepareSelectedRosterResources(void) __asm__("CoreScene34_0007478C");
void PrepareSelectedRosterResources(void)
{
    u8 *initial_scratch = RosterResourceScratch;
    u8 *scratch;
    u8 **root_slot;
    u8 *initial_root;
    u32 selected_offset;
    u32 raw;
    u8 *destination;
    u32 variant;
    void *reference;
    u8 *root;
    scratch = initial_scratch;
    root_slot = &RosterDisplayRoot;
    initial_root = *root_slot;
    selected_offset = 0x1d0c;
    raw = QuerySelectedRosterResource(*(void **)(initial_root + selected_offset));
    CopySelectedRosterResource(scratch,*(void **)(*root_slot + selected_offset));
    CopyRosterWords(scratch,(void *)0x06014300,(raw << 10) >> 11);
    {
        u8 *variant_root = *root_slot;
        u32 destination_offset;
        destination_offset = 0x2e8;
        destination = variant_root + destination_offset;
        variant = QuerySelectedRosterVariant(*(void **)(variant_root + selected_offset),1);
    }
    PrepareRosterVariant(destination,(u8)variant);
    reference = GetSelectedRosterReference(*(void **)(*root_slot + selected_offset));
    {
        u8 *published_root = *root_slot;
        u32 reference_offset;
        void **reference_destination;
        reference_offset = 0x454;
        reference_destination = (void **)(published_root + reference_offset);
        *reference_destination = reference;
        published_root[0x452] = 1;
    }
    {
        u8 *first_source = *root_slot + 40;
        u8 *palette_cursor;
        u32 copy_control;
        palette_cursor = RosterPaletteSnapshot;
        copy_control = 0x04000080;
        CopyRosterWords(first_source,palette_cursor,copy_control);
        {
            u8 *second_source = *root_slot;
            u32 second_source_offset;
            u32 snapshot_delta;
            second_source_offset = 552;
            second_source += second_source_offset;
            snapshot_delta = 512;
            palette_cursor += snapshot_delta;
            CopyRosterWords(second_source,palette_cursor,copy_control);
        }
    }
}
