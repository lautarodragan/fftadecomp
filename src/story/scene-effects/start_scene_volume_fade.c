/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0812800C.c
 * Original SHA-256: fd79e3ce035dbcd54d02803f359e2609d28d7aa05de130f2d7f548ca289ca85f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Complete [0x0812800C, 0x0812803C), 48 bytes. */
typedef struct {
    u8 unknown_00[6];
    u8 active;
} Object0812800C;

typedef struct {
    u32 unknown_00;
    Object0812800C *object;
    void *context;
    u32 unknown_0C[2];
    u16 first;
    u16 second;
    u32 unknown_18;
} Request0812800C;

extern int UpdateSceneVolumeFade(void *, void *, void *);
extern void *AddSceneTask(int (*)(void *, void *, void *), u16,
    const Request0812800C *, void *);

void StartSceneVolumeFade(Object0812800C *object, void *context, u16 first, u8 second)
{
    Request0812800C request;

    object->active = 0;
    request.object = object;
    request.context = context;
    request.first = first;
    request.second = second;
    AddSceneTask(UpdateSceneVolumeFade, 0x6C, &request, 0);
}
