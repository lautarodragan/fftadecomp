typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
struct Rectangle { s8 left, top, right, bottom; };
struct Window {
 u8 unknown_00[16];
 u16 *first_tiles;
 u16 *second_tiles;
 u8 unknown_18[8];
 const u16 *first_buffer;
 const u16 *second_buffer;
 u8 unknown_28[8];
 struct Rectangle current;
 u8 unknown_34[16];
 struct Rectangle saved;
 u8 unknown_48[4];
};
typedef char WindowSize76[(sizeof(struct Window) == 76) ? 1 : -1];
typedef char SavedAt68[((u32)&((struct Window *)0)->saved == 68) ? 1 : -1];
typedef char CurrentAt48[((u32)&((struct Window *)0)->current == 48) ? 1 : -1];
typedef char FirstBufferAt32[((u32)&((struct Window *)0)->first_buffer == 32) ? 1 : -1];
extern struct Window gWindows8AAF0[];
extern void RetailCall_08000f48(const void *, void *, u16 count);
extern void RetailCall_0814186c(const void *, void *, u32 control);
/* Restores the window's saved tile rectangle from its two buffers, or clears the
 * current rectangle of both tilemaps when nothing was saved. */
void CoreRegion_0008AAF0(u32 index)
{
 s32 offset;
 u16 *first;
 u16 *second;
 const u16 *saved_tiles = gWindows8AAF0[index].first_buffer;

 if (saved_tiles != 0) {
  s32 x, y, width, height;
  const u16 *first_buffer;
  const u16 *second_buffer;

  x = gWindows8AAF0[index].saved.left;
  y = gWindows8AAF0[index].saved.top;
  offset = x + y * 32;
  first = gWindows8AAF0[index].first_tiles + offset;
  second = gWindows8AAF0[index].second_tiles + offset;
  first_buffer = saved_tiles;
  second_buffer = gWindows8AAF0[index].second_buffer;
  width = gWindows8AAF0[index].saved.right - x;
  height = gWindows8AAF0[index].saved.bottom - y;
  for (; height != 0; --height) {
   RetailCall_08000f48(first_buffer, first, width);
   first += 32;
   first_buffer += width;
   RetailCall_08000f48(second_buffer, second, width);
   second += 32;
   second_buffer += width;
  }
 } else {
  s32 x, y, width, height;

  x = gWindows8AAF0[index].current.left;
  y = gWindows8AAF0[index].current.top;
  offset = x + y * 32;
  first = gWindows8AAF0[index].first_tiles + offset;
  second = gWindows8AAF0[index].second_tiles + offset;
  width = gWindows8AAF0[index].current.right - x;
  height = gWindows8AAF0[index].current.bottom - y;
  for (; height != 0; --height) {
   volatile u16 first_zero;
   volatile u16 second_zero;

   first_zero = 0;
   RetailCall_0814186c((void *)&first_zero, first, 0x01000000 | (width & 0x1fffff));
   first += 32;
   second_zero = 0;
   RetailCall_0814186c((void *)&second_zero, second, 0x01000000 | (width & 0x1fffff));
   second += 32;
  }
 }
}
