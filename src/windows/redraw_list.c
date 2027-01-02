/* 0x08017AD8 RedrawList */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct SelectionFieldRequest {
    u8 unknown[21];
    u8 byte21;
    u16 unknown22, unknown24;
    u16 half26;
} SelectionFieldRequest;
extern void PlaceListTiles(SelectionFieldRequest *request, u8 value);
extern void DrawList(SelectionFieldRequest *request, u16 value);

void RedrawList(SelectionFieldRequest *request);
void RedrawList(SelectionFieldRequest *request)
{
    PlaceListTiles(request, request->byte21);
    DrawList(request, (u16)(request->half26 * 2));
}
