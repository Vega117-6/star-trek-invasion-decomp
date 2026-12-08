#include "common.h"
/** Snd_MarkSamplesLoaded @ 0x8003F6D8 (SLUS_009.24) [confirmed]
 * Read: transfer-done callback: sets bit 1 in +2 of each entry (stride 8) of the block and frees the node with
 * Pool_FreeNoLock.
 */

typedef struct {
    u16 pad0;
    u16 flags;
    s32 pad4;
} SampleEntry;

typedef struct {
    u8 pad0[8];
    SampleEntry *begin;
    SampleEntry *end;
} SampleList;

typedef struct {
    u8 pad0[0x18];
    SampleList *list;
} SoundBank;

void Pool_FreeNoLock(void *p);
void Snd_MarkSamplesLoaded(SoundBank *bank) {
    SampleList *list;
    SampleEntry *e;

    list = bank->list;
    e = list->begin;
    if (e != list->end) {
loop:
        e->flags |= 1;
        e++;
        if (e != list->end) {
            goto loop;
        }
    }
    Pool_FreeNoLock(list);
}
