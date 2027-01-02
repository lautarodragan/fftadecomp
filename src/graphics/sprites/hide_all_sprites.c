/* 0x08003454 HideAllSprites */
typedef unsigned short u16;

/* Each OAM entry has three attributes and one interleaved affine parameter. */
#define WRITE_HIDDEN_ENTRY(matrix_value) \
    *cursor++ = 0x0200; \
    *cursor++ = 0; \
    *cursor++ = 0; \
    *cursor++ = (matrix_value)

/* Hide all 128 objects and initialize all 32 affine matrices to identity. */
void HideAllSprites(void)
{
    u16 *cursor = (u16 *)0x07000000;
    int matrix;

    for (matrix = 0; matrix < 32; matrix++) {
        WRITE_HIDDEN_ENTRY(0x0100);
        WRITE_HIDDEN_ENTRY(0);
        WRITE_HIDDEN_ENTRY(0);
        WRITE_HIDDEN_ENTRY(0x0100);
    }
}

/* Retail alignment halfword after the function body. */
__asm__(".hword 0");
