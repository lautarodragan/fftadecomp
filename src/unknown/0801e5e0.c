#define ADDRESS_02007F40 0x02007f40

typedef unsigned short u16;
typedef signed short s16;
struct CoordinateState { unsigned char unknown[36]; u16 x; s16 y; };
extern void RefreshCoordinateState(void);
extern void RefreshChangedVerticalCoordinate(void);

void SetCurrentCoordinates(int x,s16 y) __asm__("BattleDependency_0001E5E0");
void SetCurrentCoordinates(int x,s16 y)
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
    RefreshCoordinateState();
    if (changed)
        RefreshChangedVerticalCoordinate();
}
