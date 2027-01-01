typedef unsigned char u8;
typedef unsigned int u32;
struct ResourceHandleView {
    u32 flags;
    u8 reserved[36];
    void *resource;
};
typedef char ResourceOffset[(u32)&(((struct ResourceHandleView *)0)->resource)==40?1:-1];
void *ReadExistingResourceFlags(struct ResourceHandleView *handle,
                                 u8 *horizontal_flag, u8 *vertical_flag)
{
    u32 flags = handle->flags;
    void *resource;
    if (flags & 64) {
        u32 first_axis = (u8)(flags >> 3) & 1;

        *horizontal_flag = ((flags >> 5) & 1) ^ first_axis;
        *vertical_flag = (flags >> 4) % 2;
        resource = handle->resource;
    } else {
        resource = 0;
    }
    return resource;
}
