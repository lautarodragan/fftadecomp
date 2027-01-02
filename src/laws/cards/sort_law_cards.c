/* 0x080CB27C SortLawCards */
#define ADDRESS_02001F3C 0x02001f3c
#define ADDRESS_080CB63D 0x080cb63d
typedef unsigned char u8;

extern u8 CountLawCards(void);
extern void CompactLawCards(void);
extern void DispatchCompactSaveRecords(void *context, const void *records,
                                       int count, int record_size,
                                       const void *completion_callback);

/* Compact the observed 20-halfword queue before submitting its occupied span. */
void SortLawCards(void *context)
{
    u8 count = CountLawCards();

    if (count != 0) {
        CompactLawCards();
        DispatchCompactSaveRecords(context, (const void *)ADDRESS_02001F3C,
                                   count, 2, (const void *)ADDRESS_080CB63D);
    }
}
