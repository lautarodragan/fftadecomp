/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080EF37C.c
 * Original SHA-256: eaaef7d994376b522b7f657431f34601c232a91a39ab41c01f6e1b9a33932825
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: none (compiled unchanged).
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct Event { u16 phase; u16 unknown_2; void *object; u8 unknown_8[14]; u16 option; };
struct State { u8 count, index, timer, option; void *tasks[2]; void *pending; void *object; };
extern const u8 data_08399A3C[];
extern void *func_080E03F8(void *, const void *, int, int, int, void *);
extern void func_080D38B4(void);
extern void *func_080E05DC(void *);
extern int func_080D8858(void *, int);
extern u8 func_080E0570(void **, u16);
extern u32 func_080DD4A4(void *, int);
extern void func_080EF234(void);
extern void *func_08005B6C(void (*)(void), int, void *, void *);
/* Target: 0x080EF37C, complete 264-byte Thumb body.
 */
int func_080EF37C(void *owner, struct Event *event, struct State *state)
{
    u32 parameters[7];
    switch (event->phase) {
    case 0: {
        void *object;
        int mode;
        state->option = event->option;
        object = event->object;
        state->object = object;
        mode = 2;
        if (state->option) mode = 0;
        state->pending = func_080E03F8(object, data_08399A3C, mode, 1, 0, owner);
        break;
    }
    case 1:
        func_080D38B4();
        break;
    case 256:
        state->pending = func_080E05DC(state->pending);
        if (!state->pending) {
            state->count = func_080D8858(state->object, 0);
            if (state->count) {
                state->timer = 1;
                event->phase++;
            } else event->phase = 2;
        }
        break;
    case 257:
        func_080E0570(state->tasks, 2);
        if (--state->timer == 0) {
            u8 slot = state->tasks[0] != 0;
            parameters[1] = func_080DD4A4(state->object, state->index);
            state->tasks[slot] = func_08005B6C(func_080EF234, 40, parameters, owner);
            state->timer = 50;
            state->index++;
            if (state->index == state->count) event->phase++;
        }
        break;
    case 258:
        if (func_080E0570(state->tasks, 2)) event->phase = 2;
        break;
    }
    return 0;
}
