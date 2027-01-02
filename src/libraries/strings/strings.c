/* 0x08002B68 AppendString */
/* 0x08002B90 AppendWideString */
/* 0x08002BB8 CompareWideStrings */
/* 0x08002C38 CopyWideString */
/* 0x08002C50 GetWideStringLength */
/* 0x08002DA4 SwapBytePairs */
typedef unsigned char u8;
typedef unsigned short u16;

#if defined(STRING_APPEND_ASCII)
u8 *AppendString(u8 *destination, const u8 *source)
{
    u8 *result = destination;
    while (*destination) {
        ++destination;
    }
    /* Copy the terminator as part of the string. */
    while ((*destination++ = *source++) != 0) {}
    return result;
}
#elif defined(STRING_APPEND_UTF16)
u16 *AppendWideString(u16 *destination, const u16 *source)
{
    u16 *result = destination;
    while (*destination) {
        ++destination;
    }
    /* Copy the terminating code unit as well. */
    while ((*destination++ = *source++) != 0) {}
    return result;
}
#elif defined(STRING_COMPARE_UTF16)
int CompareWideStrings(const u16 *left, const u16 *right)
{
    for (;;) {
        u16 unused_character = *left;
        u16 left_character = *left;
        u16 right_character = *right;
        if (left_character > right_character) return 1;
        right++;
        if (left_character < right_character) return -1;
        left++;
        if (left_character == 0) return 0;
    }
}
#elif defined(STRING_COPY_UTF16)
void CopyWideString(u16 *destination, const u16 *source)
{
    while ((*destination++ = *source++) != 0) {}
}
#elif defined(STRING_LENGTH_UTF16)
unsigned int GetWideStringLength(const u16 *text)
{
    u16 length = 0;
    while (*text++) {
        ++length;
    }
    return length;
}
#elif defined(STRING_SWAP_BYTE_PAIRS)
void SwapBytePairs(const u8 *source, u8 *destination, u16 byte_count)
{
    signed short pair_index = (signed short)(((signed short)byte_count >> 1) - 1);
    if (pair_index != -1) {
        do {
            u8 first = *source++;
            u8 second = *source;
            *destination = second;
            ++source;
            ++destination;
            *destination++ = first;
            --pair_index;
        } while (pair_index != -1);
    }
}
#else
#error Select one string primitive
#endif
