/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08011EBC.c
 * Original SHA-256: e9b8f2eebadb5a2577a5f440932c4f37929cedc37e4d6a3865e0b2d71d4976a1
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

struct Resource08011EBC {
    u8 unknown_00[0x14];
    u32 value;
};

struct Object08011EBC {
    u8 unknown_00[0x1c];
    u8 flags;
    u8 unknown_1d[0x74c - 0x1d];
};

struct Context08011EBC {
    struct Resource08011EBC *first;
    struct Resource08011EBC *second;
    u8 unknown_08[2];
    u8 kind;
    u8 variant;
    u16 flags;
    u8 left;
    u8 top;
    u8 width;
    u8 height;
    u8 unknown_12[0x0b];
    u8 value_1d;
    u8 value_1e;
    u8 value_1f;
    u8 unknown_20[7];
    u8 handle;
    u8 unknown_28[3];
    u8 extra;
    u8 unknown_2c[0x0e];
    u16 options;
    u8 unknown_3c[8];
    struct Object08011EBC object;
    u8 alternate_data[0];
};

extern struct Context08011EBC *gDialog;
extern u8 data_02004EB0[];
extern void InitializeWindow(struct Object08011EBC *, u32, u32,
                          u8, u8, u8, u8, u16, u8, u16, u16, u8);
extern void SaveWindowBackground(struct Object08011EBC *, void *);
extern u8 IsNoticeDialog(u8);
extern void SetWindowLabels(struct Object08011EBC *, u8, u8);
extern void LoadWindowLabel(struct Object08011EBC *, const void *, u8);
extern void func_08141540(u16);
extern void OpenWindow(struct Object08011EBC *, u8);
extern void LoadDialogPortrait(void);
extern void UpdateDialogWindow(void);
extern u8 func_080098F4(void (*)(void), u8);

/* Target: [0x08011EBC, 0x08012014), 344 bytes, 154 instructions. */
void OpenDialogWindow(void)
{
    struct Context08011EBC *context = gDialog;
    struct Object08011EBC *object = &context->object;
    u8 horizontal_margin = (context->flags & 0x20) ? 3 : 2;
    u8 vertical_margin = (context->flags & 0xc0) ? 3 : 2;

    InitializeWindow(object, context->first->value, context->second->value,
                   context->left, context->top,
                   (u8)(horizontal_margin + context->width),
                   (u8)(vertical_margin + context->height),
                   context->flags, 0x20, context->value_1d,
                   context->value_1e, context->value_1f);
    if (gDialog->options & 2) {
        if (gDialog->options & 0x200)
            object->flags |= 8;
        SaveWindowBackground(object, gDialog->alternate_data);
    }
    if ((gDialog->flags & 0x20) || IsNoticeDialog(gDialog->kind))
        object->flags |= 1;
    if (gDialog->options & 0x3c) {
        u8 mode = 1;

        if (gDialog->options & 0x20)
            mode = 0x18;
        else if (gDialog->options & 0x10)
            mode = 0x1b;
        else if (gDialog->options & 4)
            mode = 2;
        SetWindowLabels(object, mode, 0);
        LoadWindowLabel(object, data_02004EB0, 1);
    }
    if (IsNoticeDialog(gDialog->kind))
        func_08141540(0x70);
    OpenWindow(object, gDialog->variant);
    if (gDialog->extra != 0)
        LoadDialogPortrait();
    gDialog->handle = func_080098F4(UpdateDialogWindow, 0);
}
