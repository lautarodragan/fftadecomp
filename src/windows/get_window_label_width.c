/* 0x080185B8 GetWindowLabelWidth */
typedef unsigned char u8;
typedef unsigned int u32;
struct NativeWindowDescriptor {u8 span,unknown01[3];};
extern const struct NativeWindowDescriptor *GetWindowLabel(u32);
u32 GetWindowLabelWidth(u32);
u32 GetWindowLabelWidth(u32 index)
{
    return GetWindowLabel((u8)index)->span;
}
