typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;

struct StageRoot { u8 unknown_000[0x560]; u8 chapter; u8 total; u8 cursor_x; u8 cursor_y; };
struct StageSurface { u8 unknown_00[8]; u16 *tilemap; u8 unknown_0c[72]; };
struct StageWidget { u8 unknown_00[16]; };
struct StagePanel {
    struct StageRoot *root;
    u8 unknown_04[7];
    u8 ready;
    u8 unknown_0c[60];
    struct StageSurface surface;
    struct StageWidget cursor;
    struct StageWidget right_arrow;
    struct StageWidget left_arrow;
};

extern void init1(void *);
extern void init2(void *);
extern void clear(void *);
extern void init3(void *);
extern unsigned GetTilemapIndex(unsigned, unsigned, unsigned);
extern void digits(void *, unsigned);
extern void SetCursorSprite(void *, void *, unsigned, int);

void CoreRegion_000503E4(struct StagePanel *panel)
{
    struct StageSurface *surface = &panel->surface;
    u16 *tile;
    int i;

    init1(panel);
    init2(panel);
    clear(surface);
    init3(panel);
    tile = surface->tilemap + 21;
    for (i = 0; i <= 2; i++)
        tile[i] = 0xC085 + i;
    tile = surface->tilemap + (u16)GetTilemapIndex(20, 1, 32);
    digits(tile, panel->root->chapter + 1);
    tile += 2;
    *tile++ = 0xC088;
    digits(tile, panel->root->total);
    SetCursorSprite(&panel->cursor, (void *)0x0851BA52, panel->root->cursor_x * 32 + 16, (s16)(panel->root->cursor_y * 32 + 68));
    SetCursorSprite(&panel->right_arrow, (void *)0x083937BE, 212, 24);
    SetCursorSprite(&panel->left_arrow, (void *)0x083937C6, 28, 24);
    panel->ready = 1;
}
