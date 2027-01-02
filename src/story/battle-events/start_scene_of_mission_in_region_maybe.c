#include "abi/interfaces/0800a040_bindings.h"

void StartSceneOfMissionInRegion_Maybe(const void *event_record_descriptor)
{
    const void *const descriptor_snapshot = event_record_descriptor;
    const u8 input_byte = gRamBase[0x1f69];
    const u8 predicate_result = (u8)EvaluateMissionEventByte(input_byte);

    StartSceneOfMission(descriptor_snapshot, predicate_result);
}
