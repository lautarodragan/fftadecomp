/* Complete [0x0801F2EC, 0x0801F438): 332 bytes.  Loads one block into the
 * buffer that func_0801AD38(0) returns.  The block's first byte selects the
 * format: 0x10 is LZ77 data (BIOS LZ77UnCompWram), 1 and 17 name a base
 * block by a 24-bit index into the 88-byte records at 0x08569104 (loaded
 * first, recursively; 0xFFFFFF clears the buffer instead) followed by a
 * patch stream that func_0801EFB0 applies (17: LZ77-compressed into
 * 0x02003CB0 first); anything else is a 0x2000-byte raw copy.
 *
 * Pure C.  The byte assemblies follow the sibling LoadMapArrangementStream
 * (src/graphics/display/0801f1a8.c, 80% of the opcode skeleton): each
 * partial value is its own statement, so every ORRS lands in the original
 * register.  The base-block load is a macro: written as a static inline
 * function, its index parameter becomes a copied pseudo and the offset
 * assembly comes out with r0/r1 swapped (41 instructions differ). */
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
void func_0801F2EC(const u8 *block);
extern void func_0801EFB0(void);
extern void func_08141890(const void *source, void *destination); /* LZ77UnCompWram */
extern void func_08141868(const void *source, void *destination, u32 control); /* CpuFastSet */

/* Little-endian 24-bit index of a base block (bytes 1..3). */
static inline u32 ReadBaseBlockIndex(const u8 *block)
{
    u32 low = block[1];
    u32 index = block[2];

    index = (index << 8) | low;
    low = (u32)block[3] << 16;
    return low | index;
}

/* The base block lives at the table base plus the record's 32-bit offset. */
#define LOAD_BASE_BLOCK(index) do {                                  \
    u32 address = (index);                                          \
    const u8 *table;                                                \
    const u8 *record;                                               \
    u32 low, high;                                                  \
                                                                    \
    address *= sizeof(BlockRecord);                                 \
    table = (const u8 *)data_08569104;                              \
    address += (u32)table;                                          \
    record = (const u8 *)address;                                   \
    low = record[8];                                                \
    high = record[9];                                               \
    high = (high << 8) | low;                                       \
    low = ((u32)record[10] << 16) | high;                           \
    high = ((u32)record[11] << 24) | low;                           \
    high += (u32)table;                                             \
    func_0801F2EC((const u8 *)high);                                \
} while (0)

void func_0801F2EC(const u8 *block)
{
    u8 *buffer = func_0801AD38(0);
    u32 zero;
    u32 index;

    if (block[0] == 0x10) {
        func_08141890(block, buffer);
    } else if (block[0] == 1) {
        index = ReadBaseBlockIndex(block);
        if (index != 0xFFFFFF) {
            LOAD_BASE_BLOCK(index);
        } else {
            zero = 0;
            func_08141868(&zero, buffer, 0x01000800);
        }
        g_state_02007F40.source = block + 4;
        g_state_02007F40.palette = 0;
        while (g_state_02007F40.source != 0)
            func_0801EFB0();
    } else if (block[0] == 17) {
        index = ReadBaseBlockIndex(block);
        if (index != 0xFFFFFF) {
            LOAD_BASE_BLOCK(index);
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
