/* 0x0801E658 HasBackMapLayer */
typedef unsigned char u8;
typedef unsigned int u32;
struct PreviousChannels { u8 first; u8 second; };
extern struct PreviousChannels gMapView;

u32 HasBackMapLayer(void);
u32 HasBackMapLayer(void)
{
    return (gMapView.second >> 7) ^ 1;
}
