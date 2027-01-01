typedef signed short s16; typedef unsigned short u16;
struct Triplet {s16 x,y,z;};
int PairAngle(s16,s16) __asm__("RetailCall_08141860");
int BattleStateDependency_000A8430(struct Triplet *first, struct Triplet *second)
{
    int dx = first->x - second->x;
    int raw_angle;
    int value;
    if (dx < 0) dx = -dx;
    raw_angle = first->z - second->z;
    if (raw_angle < 0) raw_angle = -raw_angle;
    {
        int second_y = second->y;
        int first_y = first->y;
        /* Original snapshots separate signed Y operands before adding the
         * absolute horizontal deltas, then subtracts them for the call. */
        raw_angle = (u16)PairAngle((s16)(dx+raw_angle), (s16)(second_y-first_y));
    }
    value = raw_angle >> 8;
    value -= 64;
    value = ~value & 255;
    value -= 15;
    if (value < 0) value=0;
    if (value >126) value=127;
    return value/16;
}
