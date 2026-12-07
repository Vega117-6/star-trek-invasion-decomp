/** WeaponType_UpdateCounters @ 0x800B3C7C (GAME.OVL) [confirmed]
 * Each frame increments +4 and re-enables +0 in the 31 entries at 0x8011D650. The table at 0x8006C984 applies to
 * types 0x00–0x15 the limits on active elements (+2) and interval (+4). Types 0x11 and 0x14 share a maximum of 9
 * active elements. Thresholds in docs/mapping/game_2.md.
 */
#include "common.h"

typedef struct WtEntry {
    s16 flag;
    s16 x;
    u16 cnt;
    s16 pad;
} WtEntry;
extern WtEntry D_8011D650[];

void WeaponType_UpdateCounters(void) {
    s32 i;
    s32 lt;
    WtEntry *e;
    for (i = 0, e = D_8011D650; i < 31; i++, e++) {
        e->cnt++;
        e->flag = 1;
        switch (i) {
        case 0: case 2: case 4: case 5: case 6: case 7: case 8: case 12:
            if ((s16)e->cnt < 4) e->flag = 0;
            break;
        case 1: case 3:
            if (e->x >= 6) e->flag = 0;
            break;
        case 14: case 15: case 19:
            lt = e->x < 4;
            goto j10;
        case 16: case 21:
            lt = e->x < 7;
            goto j10;
        case 18:
            if (e->x >= 3) e->flag = 0;
            if ((s16)e->cnt < 15) e->flag = 0;
            break;
        case 17: case 20:
            lt = e->x < 9;
        j10:
            if (!lt) e->flag = 0;
            if ((s16)e->cnt < 10) e->flag = 0;
            break;
        }
    }
    if (D_8011D650[17].x + D_8011D650[20].x >= 9 || (s16)D_8011D650[17].cnt < 10 || (s16)D_8011D650[20].cnt < 10) {
        D_8011D650[17].flag = 0;
        D_8011D650[20].flag = 0;
    }
}
