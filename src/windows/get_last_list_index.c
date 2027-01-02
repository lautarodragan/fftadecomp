/* 0x08017BE8 GetLastListIndex */
short GetLastListIndex(const unsigned short *data);
short GetLastListIndex(const unsigned short *data)
{
    return (short)(data[12] - 1);
}
