/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08005BDC.c
 * Original SHA-256: 646a95c775ba63103f97d64e68980fb150f13d0eb7e4c13044f0a6ab9adb7fc0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */

#include "engine/tasks.h"

Task *GetTaskChild(const Task *parent, s32 index)
{
    Task *task = parent->child;

    if (task && index > 0) {
        do {
            task = task->next;
            --index;
        } while (index > 0 && task);
    }
    return task;
}
