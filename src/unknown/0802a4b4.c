typedef unsigned char u8;
typedef unsigned short u16;
struct NativeShopWindowShadow {
    u16 control;
    u8 unknown02[56];
    volatile u8 byte58,byte59,byte60,byte61,byte62,byte63,byte64,byte65,byte66;
    u8 unknown67;
    volatile u8 byte68;
    u8 unknown69[5];
    volatile u8 byte74,byte75,byte76,byte77;
};
extern struct NativeShopWindowShadow gDisplayRegisters;

void ConfigureNativeShopPixelWindow(u8,u8,u8,u8) __asm__("SceneTaskDependency_0002A4B4");
void ConfigureNativeShopPixelWindow(u8 left,u8 top,u8 right,u8 bottom)
{
    gDisplayRegisters.byte68 = 31;
    gDisplayRegisters.byte66 = 63;
    gDisplayRegisters.byte74 = 72;
    gDisplayRegisters.byte75 = 51;
    gDisplayRegisters.byte76 = 14;
    gDisplayRegisters.byte77 = 9;
    gDisplayRegisters.byte59 = left;
    gDisplayRegisters.byte63 = top;
    gDisplayRegisters.byte58 = right;
    gDisplayRegisters.byte62 = bottom;
    gDisplayRegisters.control |= 0x2000;
}
