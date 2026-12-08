#include "common.h"
/** Mission_FindModel @ 0x80097820 (GAME.OVL) [confirmed]
 * Searches the name in the model cache 0x8011c570 (name/model pairs, count 0x80115fa8); if missing formats
 * 'Model not found: %s'.
 */

s32 sprintf();
extern u8 D_8005BBE8[];
extern u8 D_8006C664[];
extern s32 D_80115FA8;
extern u8 D_8011C570[];
extern u8 D_8011C574[];

s32 Mission_FindModel(s32 arg0) {
    s32 unused[2];
    s32 result;
    s32 offset;
    s32 count;

    result = 0;
    count = D_80115FA8;
    if (count > 0) {
        offset = 0;
        do {
            if (*(s32 *)(D_8011C570 + offset) == arg0) {
                result = *(s32 *)(D_8011C574 + offset);
                goto end;
            }
            offset += 8;
        } while (offset < count * 8);
    }
end:
    if (result == 0) {
        sprintf(D_8005BBE8, D_8006C664, arg0);
    }
    return result;
}
