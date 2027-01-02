/* 0x08017E28 UpdateScrollArrowFlags */
#include "ffta/unsigned_types.h"
typedef short s16;
typedef struct SelectionData {
    u8 unknown[26];
    s16 position;
} SelectionData;
typedef struct SelectionBoundaryRequest {
    void *unknown;
    SelectionData *data;
    u8 unknown8[8];
    u8 flags;
} SelectionBoundaryRequest;
extern u32 CountVisibleListRows(SelectionData *data);
extern s16 GetLastListIndex(SelectionData *data);

void UpdateScrollArrowFlags(SelectionBoundaryRequest *request);
void UpdateScrollArrowFlags(SelectionBoundaryRequest *request)
{
    u32 length;
    SelectionData *data;
    int end;
    if (request->data->position != 0)
        request->flags |= 4;
    else
        request->flags &= 251;
    length = CountVisibleListRows(request->data);
    data = request->data;
    end = data->position + (u16)length - 1;
    if (end == GetLastListIndex(data))
        request->flags &= 247;
    else
        request->flags |= 8;
}
