/* 0x08013B7C SetUpWindowLabels */
typedef unsigned char u8;
typedef unsigned short u16;
struct SelectionControl;
struct SelectionBranchGateView {
    u8 unknown[12];
    union {
        u16 combined;
        struct {
            u8 first;
            u8 second;
        } bytes;
    } resource_tags;
};
extern void SetWindowLabels(struct SelectionControl *, u8 first, u8 second);
extern void LoadWindowLabel(struct SelectionControl *, u8 *data, u8 first);

void SetUpWindowLabels(struct SelectionBranchGateView *gate,
    struct SelectionControl *control, u8 *data);
void SetUpWindowLabels(struct SelectionBranchGateView *gate,
    struct SelectionControl *control, u8 *data)
{
    if (gate->resource_tags.combined != 0) {
        u8 *branch_data = data;
        /* Keep this real copy across configuration, with the original data
         * pointer retained separately for the second branch's +192 view. */
        SetWindowLabels(control,
            gate->resource_tags.bytes.first, gate->resource_tags.bytes.second);
        if (gate->resource_tags.bytes.first != 0)
            LoadWindowLabel(control, branch_data, 1);
        if (gate->resource_tags.bytes.second != 0) {
            branch_data = data + 192;
            LoadWindowLabel(control, branch_data, 0);
        }
    }
}
