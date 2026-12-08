#include "common.h"
/** BorgTube_FreeElements @ 0x801039B8 (GAME.OVL) [confirmed]
 * For tube+0x58 elements from 0x78 to tube+0x50 frees with Mem_Free the buffer +0x74 if not null, then the
 * array; called from Borg_Shutdown for each tube
 */

extern void Mem_Free(void *ptr);

typedef struct BorgTubeElement {
    u8 pad[0x74];
    void *buffer;
} BorgTubeElement;

typedef struct BorgTube {
    u8 pad0[0x50];
    BorgTubeElement *elements;
    u8 pad1[4];
    u16 count;
} BorgTube;

void BorgTube_FreeElements(BorgTube *tube) {
    s32 unused[1];
    s32 i;
    BorgTubeElement *element;

    element = tube->elements;
    for (i = 0; i < tube->count; i++) {
        if (element->buffer != NULL) {
            Mem_Free(element->buffer);
        }
        element++;
    }
    if (tube->elements != NULL) {
        Mem_Free(tube->elements);
    }
}
