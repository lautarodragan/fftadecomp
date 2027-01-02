/* 0x08149268 RestartPathSearchIfStarted */
typedef unsigned char u8;

struct TransientState {
    u8 transient : 7;
    u8 persistent : 1;
} __attribute__((packed));
struct BattleObjectTransient {
    u8 unknown_000[0x980];
    struct TransientState state;
    u8 unknown_981[3];
    u8 transient_984;
    u8 transient_985;
};

static inline void ClearTransientState(void *pointer)
{
    struct BattleObjectTransient *object = pointer;

    object->state.transient = 0;
    object->transient_984 = 0;
    object->transient_985 = 0;
}

void RestartPathSearchIfStarted(struct BattleObjectTransient *object)
{
    if (object->state.transient != 0)
        ClearTransientState(object);
}
