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

void ResetNativeShopWindowShadow(void) __asm__("SceneTaskDependency_0002A534");
void ResetNativeShopWindowShadow(void)
{
    gDisplayRegisters.byte68 = 0;
    gDisplayRegisters.byte66 = 0;
    gDisplayRegisters.byte75 = 0;
    gDisplayRegisters.byte74 = gDisplayRegisters.byte75;
    gDisplayRegisters.byte77 = 0;
    gDisplayRegisters.byte76 = gDisplayRegisters.byte77;
    gDisplayRegisters.byte63 = 0;
    gDisplayRegisters.byte59 = gDisplayRegisters.byte63;
    gDisplayRegisters.byte62 = 0;
    gDisplayRegisters.byte58 = gDisplayRegisters.byte62;
    gDisplayRegisters.byte65 = 0;
    gDisplayRegisters.byte61 = gDisplayRegisters.byte65;
    gDisplayRegisters.byte64 = 0;
    gDisplayRegisters.byte60 = gDisplayRegisters.byte64;
    gDisplayRegisters.control &= 0xDFFF;
    gDisplayRegisters.control &= 0xBFFF;
}
