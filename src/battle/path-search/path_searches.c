/* 0x08149130 GetPathSearches */
/* 0x0814913C GetPathSearchOffset */
typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *gPathSearches;

enum { BATTLE_OBJECT_STRIDE = 0x98a };

/* InitializePathSearches stores the active pool pointer here. */
u8 *GetPathSearches(void)
{
    return *(u8 **)(&gPathSearches);
}

/* The same stride advances between objects during pool initialization. */
u32 GetPathSearchOffset(u8 index)
{
    return index * BATTLE_OBJECT_STRIDE;
}
