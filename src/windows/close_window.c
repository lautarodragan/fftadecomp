/* 0x08017508 CloseWindow */
typedef unsigned char u8;
typedef unsigned int u32;
struct SelectionControlView {
    u8 unknown[31];
    u8 mode;
};
extern void StartWindowClosing(struct SelectionControlView *control);

void CloseWindow(struct SelectionControlView *control, u32 mode);
void CloseWindow(struct SelectionControlView *control, u32 mode)
{
    control->mode = mode;
    StartWindowClosing(control);
}
