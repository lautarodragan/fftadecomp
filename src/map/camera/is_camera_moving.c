/* 0x0801BDB0 IsCameraMoving */
typedef unsigned char u8;
typedef struct { u8 prefix[52]; u8 readiness; } DefinitionRuntimeState;
extern DefinitionRuntimeState gMapView;

u8 IsCameraMoving(void)
{
    return gMapView.readiness;
}
