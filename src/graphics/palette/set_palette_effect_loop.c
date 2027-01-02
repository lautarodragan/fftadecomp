#include "ffta/types.h"

typedef struct {
    u16 unknown_00;
    u16 flags;
} Token081486A8;

void SetPaletteEffectLoop(Token081486A8 *token, u32 enable)
{
    if (enable)
        token->flags |= 4;
    else
        token->flags &= ~4;
}
