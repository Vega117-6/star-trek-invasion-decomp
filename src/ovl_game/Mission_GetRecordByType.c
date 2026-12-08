#include "common.h"
/** Mission_GetRecordByType @ 0x800961C0 (GAME.OVL) [confirmed]
 * Base + index*step: type 0 -> 8011c2dc step 0x24, 1 -> 8011c2e4 step 0x14, 2 -> 8011c288 step 0xc (the code
 * uses (i*8+i)*4, (i*4+i)*4, (i*2+i)*4); other type returns 0. Called by Mission_ResolveHandle.
 */

typedef struct { s32 data[9]; } MissionRecord36;
typedef struct { s32 data[5]; } MissionRecord20;
typedef struct { s32 data[3]; } MissionRecord12;

extern MissionRecord12 *D_8011C288;
extern MissionRecord36 *D_8011C2DC;
extern MissionRecord20 *D_8011C2E4;

void *Mission_GetRecordByType(s32 type, s32 index) {
    void *result = 0;

    switch (type) {
    case 0:
        result = &D_8011C2DC[index];
        break;
    case 1:
        result = &D_8011C2E4[index];
        break;
    case 2:
        result = &D_8011C288[index];
        break;
    }
    return result;
}
