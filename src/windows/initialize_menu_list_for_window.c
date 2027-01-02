/* 0x08016210 InitializeMenuListForWindow */
typedef unsigned char u8;
typedef unsigned short u16;
struct ManagedControllerExtent { u8 unknown_00[18]; u8 extent_x, extent_y; };
extern void InitializeMenuList(struct ManagedControllerExtent *, void *,
                                         unsigned int, unsigned int, unsigned int, unsigned int);
void InitializeMenuListForWindow(struct ManagedControllerExtent *controller, void *buffer,
                              u16 first_value, u16 second_value)
{
    InitializeMenuList(controller, buffer, controller->extent_x,
                                   controller->extent_y, first_value, second_value);
}
