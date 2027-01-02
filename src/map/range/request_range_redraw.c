/* 0x0801D918 RequestRangeRedraw */
typedef unsigned char u8;
typedef unsigned short u16;
struct SharedUpdateState {
    u8 unknown_0000[44];
    u16 flags;
};
extern struct SharedUpdateState gMapView;

void RequestRangeRedraw(void)
{
    gMapView.flags = 2 | gMapView.flags;
}
