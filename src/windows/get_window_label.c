/* 0x08018518 GetWindowLabel */
typedef unsigned char u8;
typedef unsigned int u32;
struct NativeWindowDescriptor {u8 span,unknown01[3];};
extern const struct NativeWindowDescriptor gNativeWindowDescriptors[];
const struct NativeWindowDescriptor *GetWindowLabel(u32);
const struct NativeWindowDescriptor *GetWindowLabel(u32 index)
{
    /* Original uses a wrapping full-word byte displacement, without narrowing
     * the index or dereferencing a table pointer. */
    u32 address=index*4;
    address+=(u32)gNativeWindowDescriptors;
    return (const struct NativeWindowDescriptor*)address;
}
