/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080D6134.c
 * Original SHA-256: 2dec438643cfc0ecb6316541f0e26222a5bc069cf02175c2c0eb84a13eeb6612
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: none (compiled unchanged).
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
typedef unsigned char u8;
typedef unsigned int u32;

extern u32 func_08005BB0(const void *task);
extern void func_08005B58(void *task);

static inline u8 task_finished(const void *task)
{
    if (func_08005BB0(task))
        return 1;
    return 0;
}

/* 0x080D6134: 40 bytes. Destroy a finished task and clear its handle. */
void *func_080D6134(void *task)
{
    void *result;

    if (!task_finished(task)) {
        result = task;
    } else {
        func_08005B58(task);
        result = 0;
    }
    return result;
}
