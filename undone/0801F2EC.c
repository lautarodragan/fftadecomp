/* Complete [0x0801F2EC, 0x0801F438): 332 bytes.  Loads one block into the
 * buffer that func_0801AD38(0) returns.  The block's first byte selects the
 * format: 0x10 is LZ77 data (BIOS LZ77UnCompWram), 1 and 17 name a base
 * block by a 24-bit index into the 88-byte records at 0x08569104 (loaded
 * first, recursively; 0xFFFFFF clears the buffer instead) followed by a
 * patch stream that func_0801EFB0 applies (17: LZ77-compressed into
 * 0x02003CB0 first); anything else is a 0x2000-byte raw copy.
 *
 * Unmatched: this version generates 328 of 332 bytes (198 differ); writing
 * both byte assemblies as right-nested ORs, b0 | (b1 << 8 | (b2 << 16 | ...)),
 * gives the full 332 bytes with 74 differing.  The original keeps the buffer in r3 and the decoded index
 * in r1, copying it to r2 before the multiply, which suggests the index is
 * a separate value from the product; with this source the buffer stays in
 * r1 and r4/r5 are both saved. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 unknown_00[0x16C];
    const u8 *source;
    u32 unknown_170;
    const u16 *palette;
} TransferState;

/* Byte-aligned little-endian fields; byte 8 starts the block's offset from
 * the table base. */
typedef struct {
    u8 unknown_00[8];
    u8 block_offset[4];
    u8 unknown_0C[0x4C];
} BlockRecord;

extern TransferState g_state_02007F40;
extern BlockRecord data_08569104[];
extern u8 data_02003CB0[];
extern u8 *func_0801AD38(u32 index);
extern void func_0801EFB0(void);
extern void func_08141890(const void *source, void *destination); /* LZ77UnCompWram */
extern void func_08141868(const void *source, void *destination, u32 control); /* CpuFastSet */

void func_0801F2EC(const u8 *block)
{
    u8 *buffer = func_0801AD38(0);
    u32 zero;

    if (block[0] == 0x10) {
        func_08141890(block, buffer);
    } else if (block[0] == 1) {
        u32 index = (block[3] << 16) | ((block[2] << 8) | block[1]);

        if (index != 0xFFFFFF) {
            BlockRecord *r = &data_08569104[index];
            func_0801F2EC((const u8 *)data_08569104 +
                          ((r->block_offset[3] << 24) | ((r->block_offset[2] << 16) |
                           ((r->block_offset[1] << 8) | r->block_offset[0]))));
        } else {
            zero = 0;
            func_08141868(&zero, buffer, 0x01000800);
        }
        g_state_02007F40.source = block + 4;
        g_state_02007F40.palette = 0;
        while (g_state_02007F40.source != 0)
            func_0801EFB0();
    } else if (block[0] == 17) {
        u32 index = (block[3] << 16) | ((block[2] << 8) | block[1]);

        if (index != 0xFFFFFF) {
            BlockRecord *r = &data_08569104[index];
            func_0801F2EC((const u8 *)data_08569104 +
                          ((r->block_offset[3] << 24) | ((r->block_offset[2] << 16) |
                           ((r->block_offset[1] << 8) | r->block_offset[0]))));
        } else {
            zero = 0;
            func_08141868(&zero, buffer, 0x01000800);
        }
        func_08141890(block + 4, data_02003CB0);
        g_state_02007F40.source = data_02003CB0;
        g_state_02007F40.palette = 0;
        while (g_state_02007F40.source != 0)
            func_0801EFB0();
    } else {
        func_08141868(block + 4, buffer, 0x800);
    }
}
