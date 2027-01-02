/* 0x08018AA8 CloseCaption */
typedef unsigned char u8;
/* Observed prefix only; full984B extent is proven by185C8. */
struct NativeDialogFlags { u8 opaque00[14]; u8 flags; };
extern struct NativeDialogFlags *gCaption;

void CloseCaption(void);
void CloseCaption(void)
{
    gCaption->flags|=1;
}
