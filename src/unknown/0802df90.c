typedef unsigned char u8;
typedef unsigned int u32;
struct EffectCounterInput {
    u8 unknown_000[258];
    u8 weighted;
    u8 added;
};
u32 ClassifyEffectCounterTotal(const struct EffectCounterInput *input)
{
    const u8 *added = &input->added;
    u8 total;
    total = input->weighted * 2 + *added;
    if (total <= 2)
        return 0;
    if (total <= 6)
        return 1;
    if (total <= 11)
        return 2;
    {
        u32 tier = 3;
        return tier;
    }
}
