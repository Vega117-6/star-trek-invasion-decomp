#include "common.h"
/** Shield_CheckDomeHit @ 0x800EEE78 (GAME.OVL) [confirmed]
 * If dome active (8011e544 and 8011e540) and Shield_TestPoint(point,dome,thickness) != 0 adds 50 to 8011e548 and
 * above 100 posts event 0x29 with Mission_PostShipEvent(dome model +0x50) resetting the counter; only caller
 * Weapon_UpdateProjectileEntity.
 */

typedef struct { u8 pad[0x50]; s32 id; } ShipInfo;
typedef struct { ShipInfo *info; } Ship;
s32 Shield_TestPoint(void *p, Ship *dome, void *q);
void Mission_PostShipEvent(s32 id, s32 ev, s32 a, s32 b, s32 c);
extern s32 D_8011E540;
extern Ship *D_8011E544;
extern s32 D_8011E548;
void Shield_CheckDomeHit(void *p, void *q) {
    if (D_8011E544 != NULL && D_8011E540 != 0 && Shield_TestPoint(p, D_8011E544, q)) {
        D_8011E548 += 50;
        if (D_8011E548 > 100) {
            Mission_PostShipEvent(D_8011E544->info->id, 0x29, 0, 0, 0);
            D_8011E548 = 0;
        }
    }
}
