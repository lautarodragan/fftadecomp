/* 0x08000460 UpdateFrame */
#include "engine/keys.h"
#include "engine/routines.h"

/* The register has a 0 for each key that is down. */
#define REG_KEYINPUT (*(volatile u16 *)0x04000130)
enum { ALL_KEYS = 0x3FF };

/* This object is compiled without optimization. A name instead of the address would
 * leave an unused pointer in the data. */
#define MAIN_ROUTINES ((RoutineList *)0x03000E10)        /* gMainRoutines */

extern void ClearSpriteLists(void);
extern void ClearLateSpriteLists(void);
extern u32 NextRandom(void);
extern void SwapSpriteBuffers(void);
extern void SwapLateSpriteBuffers(void);
extern void ReadKeys(Keys *keys, u16 down);

/* One frame of the game. AgbMain calls it after each V-blank. */
void UpdateFrame(void)
{
    ClearSpriteLists();
    ClearLateSpriteLists();
    RunRoutines(MAIN_ROUTINES, 3);
    NextRandom();
    SwapSpriteBuffers();
    SwapLateSpriteBuffers();
    ReadKeys(&gKeys, (REG_KEYINPUT ^ ALL_KEYS) & 0xFFFF);
}
