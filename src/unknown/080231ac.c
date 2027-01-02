/* C09 selector80 delegates the three observed setup steps in order. */
extern void CloseRangeOverlay(void);
extern void ConfigureDisplayLayerBindings(void);
extern void RefreshDisplayRegisterShadow(void);



void RunBattleDisplaySetupSequence(void)
{
    CloseRangeOverlay();
    ConfigureDisplayLayerBindings();
    RefreshDisplayRegisterShadow();
}
