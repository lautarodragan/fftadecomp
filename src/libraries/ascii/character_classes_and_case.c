/* 0x08002A08 IsAlphanumeric */
/* 0x08002A3C IsAlphabetic */
/* 0x08002A64 IsAscii */
/* 0x08002A78 IsControlCharacter */
/* 0x08002A90 IsDigit */
/* 0x08002AAC IsLowerCase */
/* 0x08002AC8 IsPrintable */
/* 0x08002AE4 IsPunctuation */
/* 0x08002B28 IsWhitespace */
/* 0x08002B4C IsUpperCase */
/* 0x08002D60 ToLowerCase */
/* 0x08002D84 ToUpperCase */
typedef unsigned char u8;

/* These predicates operate on the low byte of the caller's argument. */
#if defined(CLASS_ALNUM)
int IsAlphanumeric(int value)
{
    u8 character = (u8)value;
    if ((u8)(character - 'a') <= 25 ||
        (u8)(character - 'A') <= 25 ||
        (u8)(character - '0') <= 9)
        return 1;
    return 0;
}
#elif defined(CLASS_ALPHA)
int IsAlphabetic(int value)
{
    u8 character = (u8)value;
    if ((u8)(character - 'a') <= 25 ||
        (u8)(character - 'A') <= 25)
        return 1;
    return 0;
}
#elif defined(CLASS_SEVEN_BIT)
int IsAscii(int value)
{
    /* The sign of the low byte is its ASCII high-bit test. */
    if ((signed char)value >= 0)
        return 1;
    return 0;
}
#elif defined(CLASS_CONTROL)
int IsControlCharacter(int value)
{
    u8 character = (u8)value;
    if (character <= 0x1f || character == 0x7f)
        return 1;
    return 0;
}
#elif defined(CLASS_DIGIT)
int IsDigit(int value)
{
    u8 character = (u8)value;
    if ((u8)(character - '0') <= 9)
        return 1;
    return 0;
}
#elif defined(CLASS_LOWER)
int IsLowerCase(int value)
{
    u8 character = (u8)value;
    if ((u8)(character - 'a') <= 25)
        return 1;
    return 0;
}
#elif defined(CLASS_PRINTABLE)
int IsPrintable(int value)
{
    u8 character = (u8)value;
    if ((u8)(character - ' ') <= 0x5e)
        return 1;
    return 0;
}
#elif defined(CLASS_NONLETTER_NONCONTROL)
static inline u8 IsLetter(u8 character)
{
    if ((u8)(character - 'a') <= 25 || (u8)(character - 'A') <= 25)
        return 1;
    else
        return 0;
}

static inline u8 IsControl(u8 character)
{
    if (character <= 0x1f || character == 0x7f)
        return 1;
    else
        return 0;
}

int IsPunctuation(int value)
{
    u8 character = (u8)value;
    if (IsLetter(character) || IsControl(character))
        return 0;
    return 1;
}
#elif defined(CLASS_WHITESPACE)
int IsWhitespace(int value)
{
    u8 character = (u8)value;
    if (character == ' ' || character == '\t' ||
        character == '\r' || character == '\n' || character == '\f')
        return 1;
    return 0;
}
#elif defined(CLASS_UPPER)
int IsUpperCase(int value)
{
    u8 character = (u8)value;
    if ((u8)(character - 'A') <= 25)
        return 1;
    return 0;
}
#elif defined(CLASS_TO_LOWER)
int ToLowerCase(int value)
{
    u8 character = (u8)value;
    if ((u8)(character - 'A') <= 25)
        return (u8)(character + ('a' - 'A'));
    else
        return character;
}
#elif defined(CLASS_TO_UPPER)
int ToUpperCase(int value)
{
    u8 character = (u8)value;
    u8 result = (u8)(character - 'a') <= 25 ? character - ('a' - 'A') : character;

    return result;
}
#else
#error Select one character class
#endif
