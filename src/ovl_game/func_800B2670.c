/** Weapon_DetonateTorpedo @ 0x800B2670 (GAME.OVL) [confirmed]
 * Read and verified: installed as +0x50 by Weapon_DeployTorpedo; Fx_SpawnWhiteFlash(100), if target +0xD8
 * Stats_CountPlayerHit and Ship_ApplyDamage with table 8011C308+id*0x34 (+2 shields, +0 hull), then +0x4C.
 */
#include "common.h"

void Fx_SpawnWhiteFlash(void *, s32);
void Math_NormalizeVector(s32 *, s32 *);
void Ship_ApplyDamage(void *, s32, void *, s32 *, s32, s32, s32);
void Stats_CountPlayerHit(void *, s32);
extern s32 D_8011C308;
void Weapon_DetonateTorpedo(void *arg0) {
    s16 *entry;
    s32 delta[3];
    void *target;
    entry = (s16 *)(D_8011C308 + *(u8 *)((u8 *)arg0 + 0x168) * 0x34);
    Fx_SpawnWhiteFlash((u8 *)arg0 + 0x20, 0x64);
    target = *(void **)((u8 *)arg0 + 0xD8);
    if (target != 0) {
        delta[0] = *(s32 *)((u8 *)target + 0x14) - *(s32 *)((u8 *)arg0 + 0x14);
        delta[1] = *(s32 *)((u8 *)target + 0x18) - *(s32 *)((u8 *)arg0 + 0x18);
        delta[2] = *(s32 *)((u8 *)target + 0x1C) - *(s32 *)((u8 *)arg0 + 0x1C);
        Math_NormalizeVector(delta, delta);
        Stats_CountPlayerHit(target, *(s32 *)((u8 *)arg0 + 0x68));
        Ship_ApplyDamage(target, *(s32 *)((u8 *)arg0 + 0x108), (u8 *)arg0 + 0x14, delta,
                         entry[1], entry[0], *(u8 *)((u8 *)arg0 + 0x168));
    }
    (*(void (**)(void *))((u8 *)arg0 + 0x4C))(arg0);
}
