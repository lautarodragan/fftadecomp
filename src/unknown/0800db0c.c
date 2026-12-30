/* Advance two actual 44-byte coordinate curves and emit their low-byte values.
 * Empty operands preserve real independent address/value definition phases;
 * they emit no instructions and do not fabricate memory effects.
 */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
struct CoordinateCurve {
    int from_x, from_y, to_x, to_y, sign_x, sign_y;
    u32 delta_x, delta_y;
    int error, half_delta_y;
    u32 full_delta_y;
};
extern u8 *RetailCall_0800c614(void *object);
extern void RetailCall_0800c64c(void *object);
extern void RetailCall_080075cc(struct CoordinateCurve *, int, int, int, int);
extern void RetailCall_080076a0(struct CoordinateCurve *);
void CoreDependency29_0000DB0C(void *object, s16 first_index, u8 count,
    u8 first_low, u8 first_high, u8 final_low, u8 final_high)
{
    struct CoordinateCurve low_curve;
    struct CoordinateCurve high_curve;
    if (first_index <= 159) {
        volatile u8 *destination = RetailCall_0800c614(object);
        int index = first_index;
        int sample;
        if (index >= 0) {
            volatile u8 *initial_destination =
                destination + index * 2;
            (void)*initial_destination;
            *initial_destination = first_low;
            {
                volatile u8 *high_destination = destination;
                high_destination += 1;
                high_destination += index * 2;
                (void)*high_destination;
                *high_destination = first_high;
            }
        }
        ++index;
        RetailCall_080075cc(&low_curve, first_low, 0, final_low, count - 1);
        RetailCall_080075cc(&high_curve, first_high, 0, final_high, count - 1);
        for (sample = 1; sample < count && index <= 159; ++sample, ++index) {
            RetailCall_080076a0(&low_curve);
            RetailCall_080076a0(&high_curve);
            if (index >= 0) {
                int byte_offset = index * 2;
                int low_output;
                low_output = low_curve.from_x;
                (void)destination[index * 2];
                destination[index * 2] = low_output;
                {
                    volatile u8 *high_destination = destination;
                    high_destination += 1;
                    high_destination += byte_offset;
                    {
                        int high_output = high_curve.from_x;
                        (void)*high_destination;
                        *high_destination = high_output;
                    }
                }
            }
        }
        RetailCall_0800c64c(object);
    }
}
