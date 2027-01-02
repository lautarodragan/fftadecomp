#define ADDRESS_03002810 0x03002810
#define ADDRESS_03000940 0x03000940
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

/* Observed prefix only; padding is not a claim of the complete record size. */
struct MotionView {
    u8 flags;
    u8 reserved1[7];
    s16 signed_h8;
    u16 reserved10;
    u16 current;
    u16 target;
    s8 step;
    u8 remaining;
    u8 reserved18[123];
    u8 special;
};
struct OwnerView {
    u32 reserved0;
    struct MotionView *record;
};
extern int RetailCall_081426b8(int numerator, int denominator);

extern struct OwnerView *data_03002810;
extern volatile u16 data_03000940[];
#define OWNER data_03002810

void CoreRegion_00038B58(void)
{
    int displacement = OWNER->record->signed_h8 - OWNER->record->current;
    int lower;
    int upper;

    if (OWNER->record->special) {
        lower = 38;
        upper = 108;
    } else if (!(OWNER->record->flags & 2)) {
        lower = 38;
        upper = 124;
    } else {
        lower = 62;
        upper = 100;
    }
    if (displacement < lower) {
        int excess = lower - displacement;

        OWNER->record->target = OWNER->record->current - excess;
        if (excess <= 3) {
            OWNER->record->remaining = excess;
            OWNER->record->step = -1;
        } else if (excess <= 11) {
            OWNER->record->remaining = excess / 2;
            OWNER->record->step = -(excess / OWNER->record->remaining);
        } else {
            OWNER->record->remaining = excess / 4;
            OWNER->record->step = -(excess / OWNER->record->remaining);
        }
    } else if (displacement > upper) {
        int excess = displacement - upper;

        OWNER->record->target = OWNER->record->current + excess;
        if (excess <= 3) {
            OWNER->record->remaining = excess;
            OWNER->record->step = 1;
        } else if (excess <= 11) {
            OWNER->record->remaining = excess / 2;
            OWNER->record->step = excess / OWNER->record->remaining;
        } else {
            OWNER->record->remaining = excess / 4;
            OWNER->record->step = excess / OWNER->record->remaining;
        }
    }
    if (OWNER->record->remaining) {
        OWNER->record->remaining--;
        if (OWNER->record->remaining) {
            OWNER->record->current += OWNER->record->step;
            if (OWNER->record->step > 0) {
                if (OWNER->record->current > 330 - upper)
                    OWNER->record->current = 330 - upper;
            } else if (OWNER->record->current > 0xf000) {
                OWNER->record->remaining = OWNER->record->current = 0;
            }
        } else {
            OWNER->record->current = OWNER->record->target;
        }
    }
    if (OWNER->record->current > 0xf000) {
        OWNER->record->current = 0;
        OWNER->record->remaining = 0;
    }
    if (OWNER->record->current > 192) {
        OWNER->record->current = 192;
        OWNER->record->remaining = 0;
    }
    data_03000940[6] = OWNER->record->current;
    data_03000940[8] = OWNER->record->current;
}
