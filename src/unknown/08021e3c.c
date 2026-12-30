typedef signed short s16;
struct SequenceRange {unsigned char unknown0[12];s16 index,limit;};
int Remaining38_00021E3C(struct SequenceRange *object)
{
    struct SequenceRange *reload = object;
    int result;
    /* The subtract-one path reads the index through a second pointer. */
    if(object->index<object->limit)
        result = object->index;
    else
        result = reload->index-1;
    return result;
}
