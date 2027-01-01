/* Adapted from retained worker2 same-task C; historical three starts retained.
 * worker4 T4 tests actual runtime mode bitfield storage only. */
#include "abi/project/headers-ad9be16f66af5fb5-raw/ffta.h"

/* Preserve policy-specific continuations and the captured runtime record.
 * Helper-visible bytes are reloaded only at their original use sites. */
void CoreRegion_00044E44(u8 slot)
{
    u8 neighbors[4];
    u8 filtered[4];
    TrackedLocation *state = (TrackedLocation *)(gLocationContext + 0x7b8 + 52 * slot);
    PersistentLocation *persistent;
    u8 count;

    if (gSaveData[0x2fbb] & 1) 
            goto none;
    persistent = (PersistentLocation *)(gSaveData + 0x2e2e + 6 * slot);
    switch (state->flags.bits.mode) {
    case 3:
        count = EnumerateLocationNeighbors(state->current_location, neighbors);
        if (count == 0) goto none;
        state->next_location = neighbors[(u8)UnsignedRemainder((u8)NextRandom15(), count)];
        state->position_state = 0;
        break;
    case 1:
        state->route_count = FindLocationRoute(state->current_location,
                                 gLocationContext[0x7bc], state->route_bytes);
        if (state->route_count == 0) goto none;
        state->next_location = state->route_bytes[1];
        state->position_state = 0;
        break;
    case 2:
        if (state->current_location != state->target_location) {
            state->next_location = state->route_bytes[state->route_index + 1];
            state->position_state = 0;
            if ((u8)AreLocationsAdjacent(state->current_location, state->next_location) == 0) {
                state->flags.bits.mode = 0;
                persistent->first.bits.mode = 0;
                persistent->second.bits.mode = 0;
                state->position_state = 255;
            }
        } else {
            state->flags.bits.mode = 0;
            persistent->first.bits.mode = 0;
            persistent->second.bits.mode = 0;
            state->position_state = 255;
        }
        break;
    case 4:
        if (state->current_location != state->target_location) {
            state->next_location = state->route_bytes[state->route_index + 1];
            state->position_state = 0;
            if ((u8)AreLocationsAdjacent(state->current_location, state->next_location) == 0) {
                state->flags.bits.mode = 0;
                persistent->first.bits.mode = 0;
                persistent->second.bits.mode = 0;
                state->position_state = 255;
            }
        } else {
            state->flags.bits.mode = 3;
            persistent->first.bits.mode = 3;
            persistent->second.bits.mode = 0;
            count = EnumerateLocationNeighbors(state->current_location, neighbors);
            if (count == 0) 
            goto none;
            state->next_location = neighbors[(u8)UnsignedRemainder((u8)NextRandom15(), count)];
            state->position_state = 0;
        }
        break;
    case 5: {
        u8 associated;
        u32 random_value;
        u8 *cursor;
        u8 filtered_count;
        u8 index;

        count = EnumerateLocationNeighbors(state->current_location, neighbors);
        if (count == 0) goto none;
        associated = ResolveAssociatedLocation(persistent->association.bits.index);
        if (associated == state->current_location) {
            state->next_location = neighbors[(u8)UnsignedRemainder((u8)NextRandom15(), count)];
            state->position_state = 0;
            return;
        }
        index = 0;
        filtered_count = index;
        for (; index < count; index++) {
            u8 neighbor = neighbors[index];
            u8 current = ResolveAssociatedLocation(persistent->association.bits.index);

            if ((u8)AreLocationsAdjacent(neighbor, current)) {
                filtered[filtered_count] = neighbors[index];
                filtered_count++;
            }
        }
        if (filtered_count != 0)
            goto choose_filtered;
none:
        state->position_state = 255;
        return;
choose_filtered:
        random_value = NextRandom15();
        cursor = filtered;
        cursor += (u8)UnsignedRemainder((u8)random_value, filtered_count);
        state->next_location = *cursor;
        state->position_state = 0;
        break;
    }
    case 0:
        goto none;
    }
}
