/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08017FC4.c
 * Original SHA-256: 09af6104700139fb65e008e386431927242ad0fc8fad6d878533bd235f2e0da1
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08017FC4 GetDownArrowY */
#include "windows/window.h"

extern u8 GetListHeight(const List *list);

u16 GetDownArrowY(const ListCursor *arrows)
{
    return GetListHeight(arrows->data) * 8 + 8 + arrows->y;
}
