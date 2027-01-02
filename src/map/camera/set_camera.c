/* 0x0801E5E0 SetCamera */
#define ADDRESS_02007F40 0x02007f40

typedef unsigned short u16;
typedef signed short s16;
struct CoordinateState { unsigned char unknown[36]; u16 x; s16 y; };
extern void UpdateMapScroll(void);
extern void ScrollBackdrop(void);

void SetCamera(int x,s16 y);
void SetCamera(int x,s16 y)
{
    unsigned int changed = 0;
    struct CoordinateState *state = (struct CoordinateState *)ADDRESS_02007F40;
    state->x = x;
    {
    int current_y = state->y;
    /* Native materializes the signed current Y before comparing incoming Y. */
    if (current_y != y) {
        state->y = y;
        changed = 1;
    }
    }
    UpdateMapScroll();
    if (changed)
        ScrollBackdrop();
}
