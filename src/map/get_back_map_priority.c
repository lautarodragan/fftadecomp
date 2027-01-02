/* 0x0801E63C GetBackMapPriority */
typedef unsigned char u8;
struct gMapView { u8 preceding[3]; u8 flag; };
extern struct gMapView gMapView;
u8 GetBackMapPriority(void)
{
    return gMapView.flag;
}
