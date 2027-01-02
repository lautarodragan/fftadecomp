/* 0x080175E0 ChangeListFlags */
#include "windows/window.h"

enum ListFlagOperation {
    LIST_FLAGS_SET = 0,
    LIST_FLAGS_ADD = 1,
    LIST_FLAGS_REMOVE = 2,
};

void ChangeListFlags(List *list, u8 operation, u16 flags)
{
    switch (operation) {
    case LIST_FLAGS_SET: list->flags = flags; break;
    case LIST_FLAGS_ADD: list->flags |= flags; break;
    case LIST_FLAGS_REMOVE: list->flags &= ~flags; break;
    }
}
