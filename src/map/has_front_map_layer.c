/* 0x0801E648 HasFrontMapLayer */
typedef unsigned char u8;
typedef unsigned int u32;
struct PreviousChannels { u8 first; u8 second; };
extern struct PreviousChannels gMapView;

u32 HasFrontMapLayer(void);
u32 HasFrontMapLayer(void)
{
    return (gMapView.first >> 7) ^ 1;
}
