/* 0x08016234 UpdateMenuCursors */
typedef unsigned char u8;
extern void UpdateListCursor(void *widget);

void UpdateMenuCursors(u8 *controller)
{
    UpdateListCursor(controller + 76);
    UpdateListCursor(controller + 96);
}
