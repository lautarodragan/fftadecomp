typedef unsigned char u8;
typedef unsigned int u32;
/* Only observed object prefix fields are named; no allocation-size claim. */
typedef struct { u32 field_00; void *record_pool; } NativeRecordControlPrefix;
extern u8 *gNativePanelState;
extern NativeRecordControlPrefix gNativeRecordControl;
extern void SetNativeRecordBytePair(void *,u8,u8,u8);

struct NativePane { u8 flag_0 : 1; u8 unknown_0_1 : 7; };

void HideNativePanelOptionalWidgets(u8 *pane) __asm__("CoreGlobal36_00088F5C");
void HideNativePanelOptionalWidgets(u8 *pane)
{
    ((struct NativePane *)pane)->flag_0 = 0;
    if (gNativePanelState[0x569] != 0) {
        void *pool = gNativeRecordControl.record_pool;
        u8 slot = pane[0x10d];
        SetNativeRecordBytePair(pool,slot,240,240);
    }
    if (gNativePanelState[0x56a] != 0) {
        void *pool = gNativeRecordControl.record_pool;
        u8 slot = pane[0x10e];
        SetNativeRecordBytePair(pool,slot,240,240);
    }
    if (gNativePanelState[0x56b] != 0) {
        void *pool = gNativeRecordControl.record_pool;
        u8 slot = pane[0x10f];
        SetNativeRecordBytePair(pool,slot,240,240);
    }
}
