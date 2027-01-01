/* Runs two ROMs side by side on mGBA with the same input and compares them.
 *
 *   pair ADDRESS_MAP A.gba B.gba WORK_DIRECTORY < commands
 *
 * A is the reference (the retail ROM). ADDRESS_MAP has one "old new size" line
 * (hexadecimal) per module, as written by build_shiftable.py --address-map: a word
 * of memory may differ if it is a code address of A that maps to the one in B.
 * compare.py writes the commands; they are listed in README.md.
 */
#include <mgba/core/blip_buf.h>
#include <mgba/core/config.h>
#include <mgba/core/core.h>
#include <mgba/core/log.h>
#include <mgba/core/serialize.h>
#include <mgba/internal/gba/gba.h>
#include <mgba-util/png-io.h>
#include <mgba-util/vfs.h>

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Added to mGBA by mgba-0.10.5.patch. */
extern uint8_t *romAccessMap;
extern unsigned illegalOpcodeCount;
extern uint32_t illegalOpcodePc;

enum { WIDTH = 240, HEIGHT = 160, ROM_SIZE = 1 << 24, SAVE_LIMIT = 1 << 17 };
#define TRAP 0xE7FFDEFEu        /* fill of the old code range, see shiftable_link.py */

struct Side {
    struct mCore *core;
    color_t *picture;
    uint8_t *access;            /* per ROM byte: 1 read, 2 executed */
    unsigned illegal;
    uint64_t sound;             /* hash of every sample so far */
};
struct Range { uint32_t old, moved, size; };

static struct Side side[2];
static struct Range *ranges;
static int range_count;
static const char *directory;
static long frame, picture_differences, first_picture = -1, memory_differences;
static long moved_words, trap_words;
static int compare_memory = 1, both_pictures, interval = 10;

static void die(const char *what, const char *detail)
{
    fprintf(stderr, "pair: %s %s\n", what, detail);
    exit(2);
}

static void silent(struct mLogger *logger, int category, enum mLogLevel level,
                   const char *format, va_list arguments)
{
    (void)logger; (void)category; (void)level; (void)format; (void)arguments;
}

static uint32_t translate(uint32_t address)
{
    int low = 0, high = range_count - 1;
    if (address >> 28 == 8)     /* some tables use bit 31 as a flag */
        return translate(address & 0x7FFFFFFF) | 0x80000000;
    while (low <= high) {
        int middle = (low + high) / 2;
        const struct Range *r = &ranges[middle];
        if (address < r->old)
            high = middle - 1;
        else if (address >= r->old + r->size)
            low = middle + 1;
        else
            return address - r->old + r->moved;
    }
    return address;
}

static uint32_t word(const uint8_t *data, size_t offset)
{
    uint32_t value;
    memcpy(&value, data + offset, 4);
    return value;
}

static void compare_block(const char *name, int block, const uint8_t *a, const uint8_t *b,
                          size_t size)
{
    static uint8_t reported[7][0x40000 / 4];
    size_t i;
    for (i = 0; i < size; ++i) {
        size_t start, aligned = i & ~(size_t)3;
        int explained = 0;
        if (a[i] == b[i])
            continue;
        for (start = i >= 3 ? i - 3 : 0; start <= i && start + 4 <= size; ++start) {
            uint32_t old = word(a, start);
            if (old != word(b, start) && translate(old) == word(b, start)) {
                explained = 1;
                break;
            }
        }
        if (explained) {
            ++moved_words;
            if (block == 6)
                printf("SAVE DATA holds a code address at %zx (frame %ld)\n", start, frame);
            i = start + 3;
            continue;
        }
        i = aligned + 3;
        if (word(b, aligned) == TRAP) {
            ++trap_words;       /* a copy of bytes next to a function; never run */
            continue;
        }
        ++memory_differences;
        if (!reported[block][aligned / 4]) {
            reported[block][aligned / 4] = 1;
            printf("MEMORY frame %ld %s+%zx %08x %08x\n", frame, name, aligned,
                   word(a, aligned), word(b, aligned));
        }
    }
}

static void compare_all_memory(void)
{
    static const char *const names[] = {"EWRAM", "IWRAM", "IO", "PALETTE", "VRAM", "OAM"};
    void *save[2] = {0, 0};
    size_t size[2];
    int i;
    if (!compare_memory)
        return;
    for (i = 0; i < 6; ++i) {
        const uint8_t *a = side[0].core->getMemoryBlock(side[0].core, 2 + i, &size[0]);
        const uint8_t *b = side[1].core->getMemoryBlock(side[1].core, 2 + i, &size[1]);
        if (a && b && size[0] == size[1])       /* I/O registers have no plain block */
            compare_block(names[i], i, a, b, size[0]);
    }
    for (i = 0; i < 2; ++i)
        size[i] = side[i].core->savedataClone(side[i].core, &save[i]);
    if (size[0] != size[1])
        printf("SAVE DATA sizes differ\n");
    else
        compare_block("SAVE", 6, save[0], save[1], size[0]);
    free(save[0]);
    free(save[1]);
}

static void open_core(struct Side *s, const char *rom)
{
    struct VFile *file = VFileOpen(rom, O_RDONLY);
    struct mCore *core = mCoreFind(rom);
    int channel;
    if (!core || !file)
        die("cannot open", rom);
    core->init(core);
    mCoreInitConfig(core, NULL);
    mCoreConfigSetDefaultValue(&core->config, "idleOptimization", "ignore");
    mCoreConfigSetDefaultIntValue(&core->config, "useBios", 0);
    core->loadConfig(core, &core->config);
    s->core = core;
    s->picture = calloc(WIDTH * HEIGHT, sizeof(color_t));
    s->access = calloc(1, ROM_SIZE);
    core->setVideoBuffer(core, s->picture, WIDTH);
    if (!core->loadROM(core, file))
        die("not a GBA ROM:", rom);
    core->loadSave(core, VFileMemChunk(NULL, 0));
    core->reset(core);
    core->setAudioBufferSize(core, 2048);
    for (channel = 0; channel < 2; ++channel)
        blip_set_rates(core->getAudioChannel(core, channel), core->frequency(core), 32768);
}

static void hash_sound(struct Side *s)
{
    short samples[4096];
    int channel, count, i;
    for (channel = 0; channel < 2; ++channel) {
        struct blip_t *buffer = s->core->getAudioChannel(s->core, channel);
        while ((count = blip_read_samples(buffer, samples, 4096, 0)) > 0)
            for (i = 0; i < count; ++i)
                s->sound = s->sound * 1000003u ^ (uint16_t)samples[i];
    }
}

static int same_picture(void)
{
    return !memcmp(side[0].picture, side[1].picture, WIDTH * HEIGHT * sizeof(color_t));
}

static void run(long frames, const char *keys)
{
    static const char names[] = "ABsS><^vRL";   /* in the order of the key bits */
    uint32_t mask = 0;
    const char *found;
    int i;
    for (; *keys; ++keys)
        if ((found = strchr(names, *keys)))
            mask |= 1u << (found - names);
    while (frames-- > 0) {
        for (i = 0; i < 2; ++i) {
            struct Side *s = &side[i];
            romAccessMap = s->access;
            illegalOpcodeCount = 0;
            s->core->setKeys(s->core, mask);
            s->core->runFrame(s->core);
            if (illegalOpcodeCount && !s->illegal)
                printf("UNDEFINED INSTRUCTION in %c, frame %ld, at %08x\n", 'A' + i, frame,
                       illegalOpcodePc);
            s->illegal += illegalOpcodeCount;
            hash_sound(s);
        }
        romAccessMap = NULL;
        ++frame;
        if (!same_picture()) {
            ++picture_differences;
            if (first_picture < 0)
                printf("PICTURE first differs at frame %ld\n", first_picture = frame);
        }
        if (frame % interval == 0)
            compare_all_memory();
    }
}

static struct VFile *work_file(const char *name, int which, const char *suffix, int flags)
{
    char path[1024];
    struct VFile *file;
    snprintf(path, sizeof(path), "%s/%s.%c.%s", directory, name, 'A' + which, suffix);
    if (!(file = VFileOpen(path, flags)))
        die("cannot open", path);
    return file;
}

static void picture(const char *name)
{
    int i;
    for (i = 0; i < (both_pictures || !same_picture() ? 2 : 1); ++i) {
        struct VFile *file = work_file(name, i, "png", O_CREAT | O_TRUNC | O_RDWR);
        png_structp png = PNGWriteOpen(file);
        png_infop info = PNGWriteHeader(png, WIDTH, HEIGHT);
        PNGWritePixels(png, WIDTH, HEIGHT, WIDTH, side[i].picture);
        PNGWriteClose(png, info);
        file->close(file);
    }
}

static void state(const char *name, int saving)
{
    int i;
    for (i = 0; i < 2; ++i) {
        struct VFile *file = work_file(name, i, "state",
                                       saving ? O_CREAT | O_TRUNC | O_RDWR : O_RDONLY);
        if (saving)
            mCoreSaveStateNamed(side[i].core, file, SAVESTATE_SAVEDATA);
        else if (!mCoreLoadStateNamed(side[i].core, file, SAVESTATE_SAVEDATA))
            die("cannot load state", name);
        file->close(file);
    }
}

static void write_save(const char *name)
{
    int i;
    for (i = 0; i < 2; ++i) {
        void *data = NULL;
        size_t size = side[i].core->savedataClone(side[i].core, &data);
        struct VFile *file = work_file(name, i, "sav", O_CREAT | O_TRUNC | O_RDWR);
        file->write(file, data, size);
        file->close(file);
        free(data);
    }
}

/* Both games start again with the save data that game A wrote. */
static void read_save(const char *name)
{
    uint8_t *data = malloc(SAVE_LIMIT);
    struct VFile *file = work_file(name, 0, "sav", O_RDONLY);
    ssize_t size = file->read(file, data, SAVE_LIMIT);
    int i;
    file->close(file);
    for (i = 0; i < 2; ++i) {
        side[i].core->savedataRestore(side[i].core, data, size, true);
        side[i].core->reset(side[i].core);
    }
    free(data);
}

static void dump(uint32_t address, unsigned size)
{
    unsigned i, j;
    for (i = 0; i < 2; ++i) {
        printf("%c %08x:", 'A' + i, address);
        for (j = 0; j < size; ++j)
            printf(" %02x", side[i].core->busRead8(side[i].core, address + j));
        printf("\n");
    }
}

/* Single-step A until it reaches a Thumb address and print its registers. Ends
 * the comparison, because B stays behind. */
static void until(uint32_t address)
{
    struct ARMCore *cpu = side[0].core->cpu;
    long steps;
    int i;
    compare_memory = 0;
    for (steps = 0; steps < 200000000; ++steps) {
        side[0].core->step(side[0].core);
        if (cpu->gprs[15] - 2 == address) {
            printf("REACHED %08x:", address);
            for (i = 0; i < 16; ++i)
                printf(" %08x", cpu->gprs[i]);
            printf("\n");
            return;
        }
    }
    printf("NOT REACHED %08x\n", address);
}

static void write_access(void)
{
    int i;
    for (i = 0; i < 2; ++i) {
        struct VFile *file = work_file("access", i, "bin", O_CREAT | O_TRUNC | O_RDWR);
        file->write(file, side[i].access, ROM_SIZE);
        file->close(file);
    }
}

int main(int argc, char **argv)
{
    static struct mLogger logger = {.log = silent};
    char line[512], name[256];
    unsigned address, value;
    long count;
    FILE *map;
    int i;
    if (argc != 5)
        die("usage:", "pair ADDRESS_MAP A.gba B.gba WORK_DIRECTORY < commands");
    setvbuf(stdout, NULL, _IOLBF, 0);
    mLogSetDefaultLogger(&logger);
    directory = argv[4];
    if (!(map = fopen(argv[1], "r")))
        die("cannot open", argv[1]);
    ranges = malloc(65536 * sizeof(*ranges));
    while (range_count < 65536 && fscanf(map, "%x %x %x", &ranges[range_count].old,
                                         &ranges[range_count].moved, &ranges[range_count].size) == 3)
        ++range_count;
    fclose(map);
    for (i = 0; i < 2; ++i)
        open_core(&side[i], argv[2 + i]);

    while (fgets(line, sizeof(line), stdin)) {
        char where = '*';
        if (sscanf(line, "run %ld %255s", &count, name) == 2)
            run(count, name);
        else if (sscanf(line, "every %d", &interval) == 1)
            interval = interval > 0 ? interval : 1;
        else if (sscanf(line, "picture %255s", name) == 1)
            picture(name);
        else if (sscanf(line, "save %255s", name) == 1)
            state(name, 1);
        else if (sscanf(line, "load %255s", name) == 1)
            state(name, 0);
        else if (sscanf(line, "write-save %255s", name) == 1)
            write_save(name);
        else if (sscanf(line, "read-save %255s", name) == 1)
            read_save(name);
        else if (sscanf(line, "dump %x %u", &address, &value) == 2)
            dump(address, value);
        else if (sscanf(line, "poke %x %x %c", &address, &value, &where) >= 2) {
            for (i = 0; i < 2; ++i)
                if (where == '*' || where == 'A' + i)
                    side[i].core->busWrite8(side[i].core, address, value);
        } else if (sscanf(line, "until %x", &address) == 1)
            until(address);
        else if (!strncmp(line, "reset", 5)) {
            for (i = 0; i < 2; ++i)
                side[i].core->reset(side[i].core);
        } else if (!strncmp(line, "different-games", 15)) {
            compare_memory = 0;
            both_pictures = 1;
        } else
            die("unknown command:", line);
    }
    compare_all_memory();
    write_access();
    printf("END frames %ld, pictures different %ld, sound %s, memory words different %ld, "
           "moved code addresses %ld, trap copies %ld, undefined instructions %u/%u\n",
           frame, picture_differences, side[0].sound == side[1].sound ? "same" : "DIFFERENT",
           memory_differences, moved_words, trap_words, side[0].illegal, side[1].illegal);
    return 0;
}
