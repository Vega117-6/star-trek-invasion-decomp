#include "common.h"
/** Boss_IsPartAlive @ 0x80100388 (GAME.OVL) [confirmed]
 * Returns 0 < parts[obj+0x144 + tab8011A040[tab8011A050[i]]*0x10 + 8] (life s16); tab A040={14,16,12,15,17,13},
 * A050={0,3,1,4,2,5}.
 */

typedef struct { u8 pad[8]; s16 hp; u8 pad2[6]; } Part;
typedef struct { u8 pad[0x144]; Part *parts; } Boss;
extern u8 D_8011A040[];
extern u8 D_8011A050[];
s32 Boss_IsPartAlive(Boss *boss, s32 i) {
    Part *p;
    p = boss->parts;
    p += D_8011A040[D_8011A050[i]];
    return p->hp > 0;
}
