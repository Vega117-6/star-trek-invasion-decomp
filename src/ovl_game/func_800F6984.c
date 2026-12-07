/** Pickup_SpawnRandom @ 0x800F6984 (GAME.OVL) [confirmed]
 * Math_RandRange(0,e7f0) and the cumulative sum of weights (+2 per entry from 0x14) pick the entry; center =
 * ship 80115ED4 (+0x14) if 8011DAF6==0, otherwise point 8011DAC0, three RandRange(-e7e8..) offsets,
 * Pickup_Create 800F6AF0 and e7ec++.
 */
#include "common.h"

typedef struct PickupSpawnEntry {
    s16 unk0;
    u16 weight;
    u8 unk4[0x10];
} PickupSpawnEntry;

extern s32 Math_RandRange(s32, s32);
extern void Pickup_Create(s32 *pos, PickupSpawnEntry *entry);

extern PickupSpawnEntry D_80119568[];
extern s32 D_8011DAC0;
extern s32 D_8011DAC4;
extern s32 D_8011DAC8;
extern s16 D_8011DAF6;
extern s32 D_8011E7E8[];
extern u16 D_8011E7EC;
extern s16 D_8011E7F0;
extern s32 *D_80115ED4;

void Pickup_SpawnRandom(void) {
    s32 pos[3];
    PickupSpawnEntry *entry;
    s16 threshold;
    s16 sum;
    s16 count;

    threshold = (s16)Math_RandRange(0, D_8011E7F0);
    entry = D_80119568;
    sum = 0;
    for (count = 0; count < 0xC; count++) {
        sum = (s16)(sum + entry->weight);
        if (sum >= threshold) {
            break;
        }
        entry++;
    }
    if (D_8011DAF6 != 0) {
        pos[0] = D_8011DAC0;
        pos[1] = D_8011DAC4;
        pos[2] = D_8011DAC8;
    } else {
        pos[0] = D_80115ED4[5];
        pos[1] = D_80115ED4[6];
        pos[2] = D_80115ED4[7];
    }
    pos[0] += Math_RandRange(-D_8011E7E8[0], D_8011E7E8[0]);
    pos[1] += Math_RandRange(-D_8011E7E8[0], D_8011E7E8[0]);
    pos[2] += Math_RandRange(-D_8011E7E8[0], D_8011E7E8[0]);
    Pickup_Create(pos, entry);
    D_8011E7EC++;
}
