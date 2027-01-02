/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080F173C.c
 * Original SHA-256: 85f6e3cc81c80cc51b46f181b75834450cb5312e21043ca30597676d4a1041ea
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: none (compiled unchanged).
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *input;
} Descriptor080F173C;

typedef struct {
    s16 x;
    s16 y;
    u32 unknown_04;
    void *timeline;
    void *children[5];
    void *input;
    void *result;
} Payload080F173C;

extern u16 gDisplayRegisters;
extern u32 GetBackgroundDisplayBit(u8 index);
extern void func_080D7220(const void *resource, u8 bank, u8 channel,
                          s16 x, s16 y, u16 extra);
extern void *func_080D3E9C(const void *resource, void *parent);
extern void *func_080D4704(const void *resource, void *parent);
extern void *func_080D4724(const void *resource, void *parent, u16 value);
extern void func_080D47DC(void *task, u16 value);
extern void *func_080DFD8C(const void *data, u8 mode, u16 flags,
                          u16 value, void *parent);
extern void *func_080D3F08(void *task);
extern u8 func_080D48DC(void **tasks, u16 count);

/* Target: complete [0x080F173C, 0x080F1856), 282 bytes.
 */
u32 func_080F173C(void *task, Descriptor080F173C *descriptor,
                  Payload080F173C *payload)
{
    switch (descriptor->phase) {
    case 0:
        payload->input = descriptor->input;
        payload->x = 120;
        payload->y = 52;
        break;
    case 0x100:
        func_080D7220((const void *)0x088F54A0, 0, 2,
                      payload->x, payload->y, 0);
        payload->timeline = func_080D3E9C((const void *)0x0894D69C, task);
        payload->children[0] = func_080D4704((const void *)0x0894959C, task);
        payload->children[1] = func_080D4704((const void *)0x089495FC, task);
        payload->children[2] = func_080D4704((const void *)0x0894B268, task);
        payload->children[3] = func_080D4704((const void *)0x08948634, task);
        payload->children[4] = func_080D4724((const void *)0x08948684, task, 30);
        func_080D47DC(payload->children[0], 6);
        func_080D47DC(payload->children[1], 6);
        payload->result = func_080DFD8C((const void *)0x0839A574, 1, 4, 0, task);
        descriptor->phase++;
        break;
    case 0x101:
        payload->timeline = func_080D3F08(payload->timeline);
        if (payload->timeline)
            break;
        if (func_080D48DC(payload->children, 5)) {
            u32 mask = GetBackgroundDisplayBit(2);
            gDisplayRegisters &= ~mask;
            descriptor->phase++;
        }
        break;
    case 0x102:
        descriptor->phase = 2;
        break;
    }
    return 0;
}
