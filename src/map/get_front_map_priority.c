/* 0x0801E630 GetFrontMapPriority */
typedef unsigned char u8;
struct gMapView { u8 preceding[2]; u8 flag; };
extern struct gMapView gMapView;
u8 GetFrontMapPriority(void)
{
    return gMapView.flag;
}
