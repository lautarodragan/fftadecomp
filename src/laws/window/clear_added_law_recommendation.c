/* 0x0802F1D0 ClearAddedLawRecommendation */
#include "ffta/unsigned_types.h"
typedef signed int s32;
struct NativeDefaultRowRequest;
struct NativeDefaultRowLayer {u8 unknown00[16];u8 *buffer;};
typedef void (*NativeDefaultRowClearFunction)(u8 *,s32);
extern NativeDefaultRowClearFunction NativeDefaultRowClear;
extern const u8 *const NativeDefaultRowCatalog[];
extern u8 *gLawWindow;
extern u8 NativeDefaultRowScratch[];
extern struct NativeDefaultRowLayer NativeDefaultRowLayer;
extern u32 RenderNativeDefaultRowText(void *,u32,const u8 *,u32,u32) asm("RetailCall_08015110");
extern struct NativeDefaultRowRequest *NextLawWindowTransfer(void);
extern void QueueNativeDefaultRowCopy(struct NativeDefaultRowRequest *,u32,u32,u16) asm("RetailCall_08000adc");
void ClearAddedLawRecommendation(void);
void ClearAddedLawRecommendation(void)
{
    u8 *initial_state=gLawWindow;
    u8 *queue_state;
    u8 *buffer=NativeDefaultRowScratch+704*(initial_state[7]+initial_state[8]);
    struct NativeDefaultRowRequest *request;
    struct NativeDefaultRowLayer *queue_layer;
    u8 *destination;
    NativeDefaultRowClear(buffer,704);
    RenderNativeDefaultRowText(gLawWindow+16,(u32)buffer,NativeDefaultRowCatalog[0],0,1);
    request=NextLawWindowTransfer();
    queue_layer=&NativeDefaultRowLayer;
    queue_state=gLawWindow;
    destination=queue_layer->buffer+8640+704*(queue_state[7]+queue_state[8]);
    QueueNativeDefaultRowCopy(request,(u32)buffer,(u32)destination,176);
}
