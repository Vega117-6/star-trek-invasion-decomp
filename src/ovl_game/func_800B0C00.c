/** Fx_StartShipGroupHullArcs @ 0x800B0C00 (GAME.OVL) [confirmed]
 * Renamed (consistent with Fx_StartShipHullArcs): if ship param_1 has a descriptor and is not 0x8011E544, starts
 * arcs on the ship, plays Snd_PickImpactSound with Snd_PlayAtPosition and, if it has flag +0x104&0x800000, also
 * starts arcs on DAT_80058DB8/BC/C0 (if different and with the same flag). Called by Weapon_OnPhotonicMissileHit
 * and Weapon_OnWarheadHitSplit.
 */
#include "common.h"

typedef struct { s32 f0; u8 pad[0x10]; s32 pos; u8 pad2[0xEC]; u32 flags; } Ship;

extern Ship *D_8011E544;
extern Ship * volatile D_80058DB8;
extern Ship * volatile D_80058DBC;
extern Ship * volatile D_80058DC0;

extern void Fx_StartShipHullArcs();
extern s32 Snd_PickImpactSound(void);
extern void Snd_PlayAtPosition(void *pos, s32 snd);

void Fx_StartShipGroupHullArcs(Ship *ship, s32 arg) {
    Ship *p;

    if (ship->f0 != 0 && ship != D_8011E544) {
        Fx_StartShipHullArcs();
        Snd_PlayAtPosition((u8 *)ship + 0x14, Snd_PickImpactSound());
        if (ship->flags & 0x800000) {
            p = D_80058DB8;
            if (p != 0) {
                if (p != ship) {
                    if (D_80058DB8->flags & 0x800000) {
                        Fx_StartShipHullArcs(p, arg);
                    }
                }
            }
            p = D_80058DBC;
            if (p != 0) {
                if (p != ship) {
                    if (D_80058DBC->flags & 0x800000) {
                        Fx_StartShipHullArcs(p, arg);
                    }
                }
            }
            p = D_80058DC0;
            if (p != 0) {
                if (p != ship) {
                    if (D_80058DC0->flags & 0x800000) {
                        Fx_StartShipHullArcs(p, arg);
                    }
                }
            }
        }
    }
}
