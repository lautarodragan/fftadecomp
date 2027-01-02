typedef unsigned char u8;
struct NativeShopIndicatorControl;
extern void SetWindowLabels(struct NativeShopIndicatorControl *,u8,u8);
extern void LoadWindowLabel(struct NativeShopIndicatorControl *,u8 *,u8);

void ConfigureNativeShopIndicators(struct NativeShopIndicatorControl *,u8 *,u8,u8)
    __asm__("SceneTaskDependency_0002B368");
void ConfigureNativeShopIndicators(struct NativeShopIndicatorControl *control,
                                   u8 *data,u8 first_tag,u8 second_tag)
{
    SetWindowLabels(control,first_tag,second_tag);
    if (first_tag != 0)
        LoadWindowLabel(control,data,1);
    if (second_tag != 0)
        LoadWindowLabel(control,data + 192,0);
}
