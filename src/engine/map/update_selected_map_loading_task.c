#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0801A518.c; SHA256 98af8630149b6e9eadc45020806af5d331517a612d1f2d6ef1adfe20d6e1a811; original notices retained. Local adaptation: hex dump removed from a comment. */

/* Complete [0x0801A518, 0x0801AC78): 1888 bytes, 781 instructions.
 */

enum {
    MAP_SELECTION_NONE = 0xFF,
    MAP_RESOURCE_OFFSET_LZ77 = 0x12,
    MAP_RESOURCE_OFFSET_BYTE_STREAM = 0x22,
    MAP_RESOURCE_OFFSET_RAW = 2,
    MAP_RESOURCE_LZ77 = 0x10,
    MAP_RESOURCE_BYTE_STREAM = 0x20,
};

enum MapLoadingPhase {
    MAP_LOAD_PREPARE = 0,
    MAP_LOAD_DECODE_TILES = 1,
    MAP_LOAD_QUEUE_FIRST_TILE_HALF = 2,
    MAP_LOAD_QUEUE_SECOND_TILE_HALF = 3,
    MAP_LOAD_PALETTE = 4,
    MAP_LOAD_QUEUE_ANIMATION_TILES = 5,
    MAP_LOAD_INITIALIZE_RUNTIME = 6,
    MAP_LOAD_REGISTER_CALLBACK = 7,
    MAP_LOAD_UPDATE_RUNTIME = 8,
    MAP_LOAD_REMOVE_CALLBACK = 9,
    MAP_LOAD_FINISHED = 0xFF,
};

typedef struct __attribute__((packed)) {
    u32 tiles_offset;
    u32 unknown_04;
    u32 unknown_08;
    u32 palette_offset;
    u32 unknown_10;
    u32 animation_offset;
    u32 animation_source;
    u32 animation_destination_address;
    u32 first[4];
    u32 second[4];
    u32 parameters[4];
    u8 unknown_50[8];
} MapRecord;

typedef struct __attribute__((packed)) {
    u8 type;
    u32 byte_count_or_offset : 24;
} PackedMapResourceHeader;

typedef struct __attribute__((packed)) {
    u16 byte_count;
} MapAnimationHeader;

/* Legacy 28-byte DMA queue view: unaccessed queue-private fields remain neutral.
 * Keep the source-local pointer-argument ABI pending canonical header adoption. */
typedef struct MapDmaRequestView {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    const void *source;
    void *destination;
    u32 control;
    u8 unknown_10[8];
    struct MapDmaRequestView *next;
} MapDmaRequestView;

typedef struct {
    u16 index;
    u8 unknown_02[2];
    void *cells;
    u8 unknown_08[0x21];
    u8 layer;
} MapSelection;

typedef struct {
    u8 unknown_00[0x1E];
    u16 fill_tile;
    u8 unknown_20[0xC];
    u16 flags;
    u8 min_x;
    u8 min_y;
    u8 max_x;
    u8 max_y;
    u8 unknown_32[0x6E];
    void *animation;
    u8 unknown_A4[0xB4];
    void *objects[4];
    void *unknown_168;
    void *unknown_16C;
    u8 unknown_170[0x14];
    u8 unknown_184;
    u8 unknown_185[0xA3];
    u8 unknown_228;
} MapState;

extern MapSelection CurrentMapSelection __asm__("data_02007F10");
extern MapState CurrentMapRuntime __asm__("g_state_02007F40");
extern MapDmaRequestView MapDmaRequests[] __asm__("data_02007EB0");
extern u16 data_02007CB0[];
extern u16 MapTileScratch[] __asm__("data_020091A0");
extern u16 MapPaletteShadow[] __asm__("data_03003860");
extern Table data_030027E0;
extern const MapRecord MapResourceRecords[] __asm__("data_08569104");

extern void ReadCurrentMapTransferAddresses(u32 *first, u32 *second, u32 *third)
    __asm__("func_0801E68C");
extern void func_0801A060(void);
extern void QueueMapDmaFixedSource32(MapDmaRequestView *entry, u32 first, u32 second, u16 count) __asm__("func_08000B68");
extern void QueueMapDmaCopy32(MapDmaRequestView *entry, const void *source,
                          void *destination, u16 words) __asm__("func_08000ADC");
extern void DecompressMapResourceByteStream(void *destination, const void *source) __asm__("func_0800543C");
extern void BiosLz77UnCompWram(const void *source, void *destination) __asm__("func_08141890");
extern void BiosCpuSet(const void *source, void *destination, u32 control) __asm__("func_0814186C");
extern u16 ReadCurrentMapFillTile(void) __asm__("func_0801E6E4");
extern void ReadCurrentMapPaletteSpan(u8 *first, u8 *second) __asm__("func_0801E6D4");
extern void func_0801A42C(s16 index, void *destination);
extern void func_0801E2A4(void);
extern void func_0801B6C8(void);
extern void func_08019D18(const void *first, const void *second,
                          const void *third, u8 x, u8 y);
extern void func_0801B878(void);
extern void *func_08020DA0(const void *first, u32 parameters, const void *second);
extern void *func_08019FC8(u8 index);
extern void func_08020FA4(void *object, u32 value);
extern void func_08020274(u8 count);
extern void func_08006B8C(Table *table, u8 index);
extern void func_0801AC78(void);
extern void func_08020F64(void *object);
extern void func_0801BC94(void);
extern void func_08020A68(void);
extern void func_0801DE88(void);
extern u8 func_08020618(void);
extern void func_08020734(void);
extern void func_08020774(void);
extern void func_0801CE6C(void);

/* The map loader's step function: one step per call, the step number kept in
 * *state.  A resource starts with a type byte and a 24-bit size; types 0x12,
 * 0x22 and 2 wrap a second header (LZ77, the 0800543C packing, stored) and
 * keep the destination offset in the low half of the outer size. */
void UpdateSelectedMapLoadingTask(u8 index, u8 *state) __asm__("func_0801A518");

void UpdateSelectedMapLoadingTask(u8 index, u8 *state)
{
    /* One fill source for steps 4 and 6: both sites use sp+6
     * (0x0801A870, 0x0801A958). */
    u16 zero;

    switch (*state) {
    case MAP_LOAD_PREPARE:
        func_0801A060();
        CurrentMapRuntime.flags |= 0x8000;
        *state = MAP_LOAD_DECODE_TILES;
        break;
    case MAP_LOAD_DECODE_TILES:
    {
        u32 tile_destination_address;
        u32 second;
        u32 third;

        ReadCurrentMapTransferAddresses(&tile_destination_address, &second, &third);
        if (CurrentMapSelection.index == MAP_SELECTION_NONE) {
            QueueMapDmaFixedSource32(&MapDmaRequests[0], 0, tile_destination_address, 0x13F8);
        } else {
            const PackedMapResourceHeader *header = (const PackedMapResourceHeader *)
                ((const u8 *)MapResourceRecords
                 + MapResourceRecords[CurrentMapSelection.index].tiles_offset);
            u8 type = header->type;

            if (type == MAP_RESOURCE_OFFSET_LZ77) {
                /* 0x0801A5E4 steps the pointer in place and joins the
                 * type 0x10 call at 0x0801A608. */
                header++;
                BiosLz77UnCompWram(header, MapTileScratch);
            } else if (type == MAP_RESOURCE_OFFSET_BYTE_STREAM) {
                DecompressMapResourceByteStream(MapTileScratch, header + 2);
            } else if (type != MAP_RESOURCE_OFFSET_RAW) {
                if (type == MAP_RESOURCE_LZ77) {
                    BiosLz77UnCompWram(header, MapTileScratch);
                } else if (type == MAP_RESOURCE_BYTE_STREAM) {
                    DecompressMapResourceByteStream(MapTileScratch, header + 1);
                }
            }
        }
        *state = MAP_LOAD_QUEUE_FIRST_TILE_HALF;
        break;
    }
    case MAP_LOAD_QUEUE_FIRST_TILE_HALF:
    {
        u32 tile_destination_address;
        u32 second;
        u32 third;

        ReadCurrentMapTransferAddresses(&tile_destination_address, &second, &third);
        if (CurrentMapSelection.index != MAP_SELECTION_NONE) {
            const PackedMapResourceHeader *header = (const PackedMapResourceHeader *)
                ((const u8 *)MapResourceRecords
                 + MapResourceRecords[CurrentMapSelection.index].tiles_offset);
            const PackedMapResourceHeader *inner = header + 1;
            s32 tile_byte_count = header->byte_count_or_offset;
            u16 tile_destination_byte_offset = header->byte_count_or_offset;
            u8 type = header->type;

            /* The ROM keeps both wrapped arms: 0x0801A678 and 0x0801A6A4. */
            if (type == MAP_RESOURCE_OFFSET_LZ77) {
                QueueMapDmaCopy32(&MapDmaRequests[0], MapTileScratch,
                              (void *)(tile_destination_address + tile_destination_byte_offset), inner->byte_count_or_offset >> 3);
            } else if (type == MAP_RESOURCE_OFFSET_BYTE_STREAM) {
                QueueMapDmaCopy32(&MapDmaRequests[0], MapTileScratch,
                              (void *)(tile_destination_address + tile_destination_byte_offset), inner->byte_count_or_offset >> 3);
            } else if (type == MAP_RESOURCE_OFFSET_RAW) {
                QueueMapDmaCopy32(&MapDmaRequests[0], inner + 1,
                              (void *)(tile_destination_address + tile_destination_byte_offset), inner->byte_count_or_offset >> 3);
            } else if (type == MAP_RESOURCE_LZ77 || type == MAP_RESOURCE_BYTE_STREAM) {
                QueueMapDmaCopy32(&MapDmaRequests[0], MapTileScratch,
                              (void *)tile_destination_address, tile_byte_count >> 3);
            } else {
                QueueMapDmaCopy32(&MapDmaRequests[0], inner,
                              (void *)tile_destination_address, tile_byte_count >> 3);
            }
        }
        *state = MAP_LOAD_QUEUE_SECOND_TILE_HALF;
        break;
    }
    case MAP_LOAD_QUEUE_SECOND_TILE_HALF:
    {
        u32 tile_destination_address;
        u32 second;
        u32 third;

        ReadCurrentMapTransferAddresses(&tile_destination_address, &second, &third);
        if (CurrentMapSelection.index != MAP_SELECTION_NONE) {
            const PackedMapResourceHeader *header = (const PackedMapResourceHeader *)
                ((const u8 *)MapResourceRecords
                 + MapResourceRecords[CurrentMapSelection.index].tiles_offset);
            const PackedMapResourceHeader *inner = header + 1;
            s32 tile_byte_count = header->byte_count_or_offset;
            u16 tile_destination_byte_offset = header->byte_count_or_offset;
            u8 type = header->type;

            /* The ROM keeps both wrapped arms: 0x0801A76A and 0x0801A7A0. */
            if (type == MAP_RESOURCE_OFFSET_LZ77) {
                QueueMapDmaCopy32(&MapDmaRequests[1],
                              (const u8 *)MapTileScratch + (inner->byte_count_or_offset >> 1),
                              (void *)(tile_destination_address + tile_destination_byte_offset + (inner->byte_count_or_offset >> 1)),
                              inner->byte_count_or_offset >> 3);
            } else if (type == MAP_RESOURCE_OFFSET_BYTE_STREAM) {
                QueueMapDmaCopy32(&MapDmaRequests[1],
                              (const u8 *)MapTileScratch + (inner->byte_count_or_offset >> 1),
                              (void *)(tile_destination_address + tile_destination_byte_offset + (inner->byte_count_or_offset >> 1)),
                              inner->byte_count_or_offset >> 3);
            } else if (type == MAP_RESOURCE_OFFSET_RAW) {
                QueueMapDmaCopy32(&MapDmaRequests[1],
                              (const u8 *)(inner + 1) + (inner->byte_count_or_offset >> 1),
                              (void *)(tile_destination_address + tile_destination_byte_offset + (inner->byte_count_or_offset >> 1)),
                              inner->byte_count_or_offset >> 3);
            } else if (type == MAP_RESOURCE_LZ77 || type == MAP_RESOURCE_BYTE_STREAM) {
                QueueMapDmaCopy32(&MapDmaRequests[1],
                              (const u8 *)MapTileScratch + (tile_byte_count >> 1),
                              (void *)(tile_destination_address + (tile_byte_count >> 1)), tile_byte_count >> 3);
            } else {
                QueueMapDmaCopy32(&MapDmaRequests[1],
                              (const u8 *)inner + (tile_byte_count >> 1),
                              (void *)(tile_destination_address + (tile_byte_count >> 1)), tile_byte_count >> 3);
            }
        }
        *state = MAP_LOAD_PALETTE;
        break;
    }
    case MAP_LOAD_PALETTE:
    {
        u16 tile = ReadCurrentMapFillTile();
        u32 tile_destination_address;
        u32 second;
        u32 third;

        ReadCurrentMapTransferAddresses(&tile_destination_address, &second, &third);
        QueueMapDmaFixedSource32(&MapDmaRequests[2], 0, tile_destination_address + (tile & 0x3FF) * 32, 8);
        if (CurrentMapSelection.index == MAP_SELECTION_NONE) {
            u8 first_palette_bank;
            u8 palette_bank_count;

            ReadCurrentMapPaletteSpan(&first_palette_bank, &palette_bank_count);
            zero = 0;
            BiosCpuSet(&zero, MapPaletteShadow, 0x01000000 | (palette_bank_count << 4));
        } else {
            u16 saved = MapPaletteShadow[0];
            u8 first_palette_bank;
            u8 palette_bank_count;
            u8 *destination;

            ReadCurrentMapPaletteSpan(&first_palette_bank, &palette_bank_count);
            destination = (u8 *)MapPaletteShadow + first_palette_bank * 32;
            func_0801A42C(CurrentMapSelection.index, destination);
            MapPaletteShadow[0] = saved;
        }
        *state = MAP_LOAD_QUEUE_ANIMATION_TILES;
        break;
    }
    case MAP_LOAD_QUEUE_ANIMATION_TILES:
        if (CurrentMapSelection.index != MAP_SELECTION_NONE) {
            const u8 *base = (const u8 *)MapResourceRecords;
            const MapRecord *record = &MapResourceRecords[CurrentMapSelection.index];

            if (record->animation_offset != 0) {
                const MapAnimationHeader *header =
                    (const MapAnimationHeader *)(base + record->animation_offset);
                const u8 *source = base + record->animation_source;
                void *destination = (void *)record->animation_destination_address;

                QueueMapDmaCopy32(&MapDmaRequests[0], source, destination,
                              header->byte_count >> 2);
            }
        }
        func_0801E2A4();
        *state = MAP_LOAD_INITIALIZE_RUNTIME;
        break;
    case MAP_LOAD_INITIALIZE_RUNTIME:
    {
        const MapRecord *record = &MapResourceRecords[CurrentMapSelection.index];

        if (CurrentMapSelection.index == MAP_SELECTION_NONE) {
            func_0801B6C8();
            zero = 0;
            BiosCpuSet(&zero, data_02007CB0, 0x01000100);
            CurrentMapSelection.cells = data_02007CB0;
        } else {
            func_08019D18((const u8 *)MapResourceRecords + record->unknown_10,
                          (const u8 *)MapResourceRecords + record->unknown_04,
                          (const u8 *)MapResourceRecords + record->unknown_08,
                          32, 32);
        }
        func_0801B878();
        if (CurrentMapSelection.index != MAP_SELECTION_NONE) {
            s16 min_x = 63;
            s16 min_y = 63;
            s16 max_x = 0;
            s16 max_y = 0;
            const u8 *base;
            u16 i;

            for (i = 0; i < 0x1000; i++) {
                if (MapTileScratch[i] != CurrentMapRuntime.fill_tile
                    || (MapTileScratch + 0x1000)[i] != MapTileScratch[i]) {
                    s32 x = i & 63;
                    s32 y = i >> 6;

                    if (x < min_x)
                        min_x = x;
                    if (x > max_x)
                        max_x = x;
                    if (y < min_y)
                        min_y = y;
                    if (y > max_y)
                        max_y = y;
                }
            }
            CurrentMapRuntime.min_x = min_x;
            CurrentMapRuntime.min_y = min_y;
            CurrentMapRuntime.max_x = max_x;
            CurrentMapRuntime.max_y = max_y;
            CurrentMapRuntime.animation = 0;
            base = (const u8 *)MapResourceRecords;
            record = &MapResourceRecords[CurrentMapSelection.index];
            if (record->animation_offset != 0) {
                CurrentMapRuntime.animation =
                    func_08020DA0(base + record->animation_offset,
                                  record->animation_destination_address,
                                  base + record->animation_source);
            }
            for (i = 0; i < 4; i++) {
                CurrentMapRuntime.objects[i] = 0;
                if (MapResourceRecords[CurrentMapSelection.index].first[i] != 0) {
                    CurrentMapRuntime.objects[i] = func_08019FC8(i);
                    func_08020FA4(CurrentMapRuntime.objects[i], 1);
                }
            }
        }
        *state = MAP_LOAD_REGISTER_CALLBACK;
        break;
    }
    case MAP_LOAD_REGISTER_CALLBACK:
        if (CurrentMapSelection.layer != 0)
            func_08020274(CurrentMapSelection.layer);
        func_08006ADC(&data_030027E0, 0, (u32)func_0801AC78);
        CurrentMapRuntime.flags &= ~0x8000;
        *state = MAP_LOAD_UPDATE_RUNTIME;
        break;
    case MAP_LOAD_UPDATE_RUNTIME:
        if (CurrentMapRuntime.flags & 0x100) {
            u8 i;

            if (CurrentMapRuntime.animation != 0)
                func_08020F64(CurrentMapRuntime.animation);
            for (i = 0; i < 4; i++) {
                if (CurrentMapRuntime.objects[i] != 0)
                    func_08020F64(CurrentMapRuntime.objects[i]);
            }
            CurrentMapRuntime.flags &= ~0x100;
            *state = MAP_LOAD_PREPARE;
        } else {
            if (!(CurrentMapRuntime.flags & 0x1000)) {
                func_0801BC94();
                func_08020A68();
                func_0801DE88();
                if (CurrentMapRuntime.unknown_184 != 0) {
                    if (func_08020618() != 0)
                        CurrentMapRuntime.unknown_184 = 0;
                }
                if (CurrentMapRuntime.unknown_168 != 0)
                    func_08020734();
                if (CurrentMapRuntime.unknown_16C != 0)
                    func_08020774();
                if (CurrentMapRuntime.unknown_228 != 0)
                    func_0801CE6C();
            }
            if (CurrentMapRuntime.flags & 0x4000) {
                CurrentMapRuntime.flags &= ~0x4000;
                *state = MAP_LOAD_REMOVE_CALLBACK;
            }
        }
        break;
    case MAP_LOAD_REMOVE_CALLBACK:
        func_08006B8C(&data_030027E0, 0);
        CurrentMapRuntime.flags = 0x2000;
        *state = MAP_LOAD_FINISHED;
        break;
    case MAP_LOAD_FINISHED:
        break;
    }
}
