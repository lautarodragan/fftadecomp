/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DBA5C.c
 * Original SHA-256: af804284f3788f843e8a4b17af7d68908737fcd4129bf6b209b24d79f7f56535
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* PollAndReleaseEffectTask - 0x080DBA5C, 44 bytes
 *
 * Drops an object that is in state 2.  If the object is not null and its
 * state says 2, the update runs and the object is dropped - null comes back.
 * Any other object is handed back untouched.  Every caller loads a pointer,
 * calls this, stores the result back and compares it with zero.
 *
 * The state test and the update are separate functions in the ROM, right
 * before this one: 0x080DBA3C is `if (IsTaskStateTwo(x)) return 1; return 0;`
 * and 0x080DBA50 is a wrapper around RemoveCurrentGroupTask.  agbcc inlined both of
 * them here, and the inlined test is what puts the `movs r0, #1` /
 * `movs r0, #0` pair in the middle of this function: the helper answers 1 or
 * 0, so the answer has to be materialised before the caller can test it.
 * The wrapper around RemoveCurrentGroupTask leaves no trace of its own, so it is only
 * there to keep the shape of the original source.
 */

#include "abi/upstream/shubshub/ffta.h"

/* Answers 1 when the object's state field says 2. */
extern u32 IsTaskStateTwo(const void *object) __asm__("func_08005BB0");
/* Removes the task subtree from the current group. */
extern void RemoveCurrentGroupTask(void *object) __asm__("func_08005B58");

/* The ROM's 0x080DBA3C. */
static inline u8 EffectTaskIsStateTwo(const void *object)
{
    if (IsTaskStateTwo(object))
        return 1;
    return 0;
}

/* The ROM's 0x080DBA50. */
static inline void RemoveEffectTaskFromCurrentGroup(void *object)
{
    RemoveCurrentGroupTask(object);
}

void *PollAndReleaseEffectTask(void *object) __asm__("func_080DBA5C");
void *PollAndReleaseEffectTask(void *object)
{
    if (object != 0) {
        if (EffectTaskIsStateTwo(object)) {
            RemoveEffectTaskFromCurrentGroup(object);
            return 0;
        }
    }
    return object;
}
