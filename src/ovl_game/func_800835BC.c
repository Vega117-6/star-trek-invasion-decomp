/** Ai_UpdateCollisionAvoidance @ 0x800835BC (GAME.OVL) [confirmed]
 * Per frame: scans ship list 80065F4C (next obj+0x130) with cursor 8011B424 and budget DAT_80056B48>>1 ships;
 * for ships (+0xFC&0x804)==4 with non-zero speed and ext+0xDA == 0 searches Ai_FindObstacle and, if found,
 * Ai_StartAvoidance(0x3C frames) + Ai_ComputeAvoidPoint (point in ext+0x128).
 */
#include "common.h"

typedef struct Target {
    struct Ship *ship;
    u8 pad0[0xFC - 4];
    u32 flags;
    u32 flags2;
    u8 pad1[0x130 - 0x104];
    struct Target *next;
} Target;

typedef struct Ship {
    u8 pad0[0x2C];
    s32 field2C;
    u8 pad1[0xDA - 0x30];
    u16 timer;
} Ship;

extern Target *Ai_FindObstacle(Target *, s32 *, u8 *, s32 *);
extern void Ai_StartAvoidance(Target *, Target *, s32);
extern void Ai_ComputeAvoidPoint(Target *, Target *, s32 *, s32, void *, s32);
extern u8 D_80056B48;
extern Target *D_80065F4C;
extern u8 D_8011B420;
extern Target *D_8011B424;
extern s16 D_8011C36C;

void Ai_UpdateCollisionAvoidance(void) {
    s32 point[4];
    s32 dist;
    u8 stop;
    u32 laps = 0;
    u8 budget = D_80056B48 >> 1;
    u32 t;
    Target *cur;
    Target *start;
    Target *obstacle;

    if (D_8011C36C == 0 || D_8011B420 != 0) {
        cur = D_8011B424;
        if (cur == 0) {
            cur = D_80065F4C;
        }
        start = cur;
        if (cur != 0) do {
            Ship *ship;
            if ((laps & 0xFF) < 2) {} else {
                break;
            }
            ship = cur->ship;
            if (ship != 0 && (cur->flags & 0x804) == 4 && !(cur->flags2 & 8) && ship->field2C != 0 && !(cur->flags2 & 0x20)) {
                if (ship->timer == 0) {
                    obstacle = Ai_FindObstacle(cur, &dist, &stop, point);
                    if (obstacle != 0) {
                        Ai_StartAvoidance(cur, obstacle, 0x3C);
                        Ai_ComputeAvoidPoint(cur, obstacle, point, dist, (u8 *)cur->ship + 0x128, *(s32 *)((u8 *)obstacle + 0xF8) * 8);
                    }
                }
                cur = cur->next;
                if (--budget == 0 || stop != 0) {
                    break;
                }
            } else {
                cur = cur->next;
            }
            if (cur == 0) {
                cur = D_80065F4C;
                laps = laps + 1;
            }
            if (cur == start) {
                break;
            }
        } while (cur != 0);
        D_8011B424 = cur;
    }
}
