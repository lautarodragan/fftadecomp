/* 0x0801D8B8 IsRangeOverlayReady */
typedef unsigned char u8;
typedef unsigned int u32;
struct SharedPhaseState {
    u8 unknown_0000[552];
    u8 condition;
    u8 selector;
};
extern struct SharedPhaseState gMapView;

u32 IsRangeOverlayReady(void)
{
    if (gMapView.condition == 0)
        return 0;
    if (gMapView.selector != 3)
        return 0;
    return 1;
}
