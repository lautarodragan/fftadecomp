typedef unsigned char u8;
typedef unsigned int u32;
struct EffectScanlineContext { u8 unaccessed0[324]; u8 channel; };
extern void StopHBlankDma(u32 channel);

void CancelEffectScanlineTransfer(struct EffectScanlineContext *context)
{
    StopHBlankDma(context->channel);
}
