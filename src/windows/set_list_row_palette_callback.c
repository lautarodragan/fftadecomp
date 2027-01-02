/* 0x08017AC4 SetListRowPaletteCallback */
typedef unsigned short u16;
typedef struct SelectionCallbackRecord {
    void *callback;
    void *context;
    unsigned char unknown[8];
    u16 flags;
} SelectionCallbackRecord;
void SetListRowPaletteCallback(SelectionCallbackRecord *record, void *callback, void *context);
void SetListRowPaletteCallback(SelectionCallbackRecord *record, void *callback, void *context)
{
    record->flags |= 2;
    record->callback = callback;
    record->context = context;
}
