/* 0x08013390 SetCurrentDialog */
#define ADDRESS_0200918C 0x0200918C
void *SetCurrentDialog(void *value)
{
    *(void **)ADDRESS_0200918C = value;
    return value;
}
