/** Ship_CountSubobjects @ 0x80082F50 (GAME.OVL) [confirmed]
 * Read: counts the linked list from (*ship)+0x9c with next +0x48; sole caller Ai_StartAttack.
 */
#include "common.h"

typedef struct Sub { u8 pad[0x48]; struct Sub *next; } Sub;
typedef struct { u8 pad[0x9C]; Sub *first; } Ext;
typedef struct { Ext *ext; } Ship;
s32 Ship_CountSubobjects(Ship *ship) {
    Sub *s;
    s32 n;
    n = 0;
    for (s = ship->ext->first; s != NULL; s = s->next) {
        n++;
    }
    return n;
}
