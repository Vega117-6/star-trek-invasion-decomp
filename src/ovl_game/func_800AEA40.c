#include "common.h"

typedef struct {
    u8 pad[0x1F];
    u8 active;
    u8 kind;
    u8 pad2[3];
} Entry;
extern s16 D_8005905C[];
extern Entry *D_8011D61C;

void func_800AEA40(void) {
    Entry *entry;
    s32 i;

    entry = D_8011D61C;
    for (i = 0; i < D_8005905C[0]; i++, entry++) {
        if (entry->active != 0 && entry->kind == 1) {
            entry->active = 0;
        }
    }
}
