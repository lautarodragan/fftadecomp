/* 0x0800A018 GetCurrentMission */
typedef unsigned char u8;
typedef unsigned short u16;
struct CurrentContentState {
    u8 unknown_0000[160];
    u16 current_index;
};
extern struct CurrentContentState gTextContext;

u16 GetCurrentMission(void)
{
    return gTextContext.current_index;
}
