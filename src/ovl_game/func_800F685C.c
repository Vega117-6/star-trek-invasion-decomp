/** Pickup_StartSpawner @ 0x800F685C (GAME.OVL) [confirmed]
 * From Script_Cmd_StartPickupSpawner 800A2DF4 (opcode 56, radius=arg*3000): e7ee=max, e7f4=first countdown (e7f6
 * stays 900 from Pickup_Reset), e7e8=radius; loads with Trk_LoadByIndex the model of each entry in entry+0x10
 * and calls Pickup_SpawnRandom while e7ec<e7ee.
 */
#include "common.h"

typedef struct SpawnCounter {
    s16 count;               /* 0x00 */
    s16 limit;               /* 0x02 */
} SpawnCounter;

void Pickup_SpawnRandom(void);
s16 Trk_LoadByIndex(u16, s32);
extern u8 D_80119568[];
extern u8 D_80119578[];
extern s32 D_8011E7E8;
extern SpawnCounter D_8011E7EC[];
extern s16 D_8011E7EE;
extern s16 D_8011E7F4;

void Pickup_StartSpawner(s16 arg0, s16 arg1, s32 arg2) {
    s32 index;
    s32 offset;
    SpawnCounter *counter;

    D_8011E7EE = arg0;
    D_8011E7F4 = arg1;
    D_8011E7E8 = arg2;
    index = 0;
    offset = 0;
    do {
        index += 1;
        *(s16 *)(D_80119578 + offset) = Trk_LoadByIndex(*(u16 *)(D_80119568 + offset), 1);
        offset += 0x14;
    } while (index < 0xC);
    while (D_8011E7EC[0].count < D_8011E7EC[0].limit) {
        Pickup_SpawnRandom();
    }
}
