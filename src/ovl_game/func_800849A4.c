#include "common.h"
/** Mission_CountCompositeMembers @ 0x800849A4 (GAME.OVL) [confirmed]
 * param_1 is a COMPOSITE record (stride 0xc; +8 = index of the first member in list 8011c2bc stride 0xc), not an
 * object; counts consecutive entries with short +4 == param_2 (composite index from Script_GetObjectIndex). Sole
 * caller AiGroup_Create 800fdcb0.
 */

extern u16 D_8011C2B8;
extern s32 D_8011C2BC;
typedef struct { u8 pad[4]; u16 key; u8 pad2[6]; } Rec;
s32 Mission_CountCompositeMembers(void *arg0, s32 arg1) {
    Rec *cur;
    Rec *end;
    s32 count = 0;

    cur = (Rec *)D_8011C2BC + *(u16 *)((u8 *)arg0 + 8);
    end = (Rec *)D_8011C2BC + D_8011C2B8;
    while (cur < end && cur->key == (u16)arg1) {
        cur++;
        count++;
    }
    return (u16)count;
}
