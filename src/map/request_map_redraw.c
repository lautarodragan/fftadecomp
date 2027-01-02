/* 0x0801B878 RequestMapRedraw */
typedef unsigned char u8;
typedef unsigned short u16;
struct SharedUpdateState { u8 unknown[44]; u16 flags; };
extern struct SharedUpdateState gMapView;

void RequestMapRedraw(void);
void RequestMapRedraw(void)
{
    gMapView.flags = 1 | gMapView.flags;
}
