/** Mission_GetBonusStatus @ 0x8009A330 (GAME.OVL) [guessed]
 * Writes 8011C550 (obtained) and 8011C358 (total) based on DAT_8005BCF8 (missions 0xDA..0xF5, bits of 8005BD7C;
 * 0xE1 uses 8005BD60/62), but the two values have no callers or readers.
 */
#include "common.h"

extern s32 D_8005BCF8;
extern s16 D_8005BD60;
extern s16 D_8005BD62;
extern s32 D_8005BD7C;
extern s16 D_8011C550;
extern s16 D_8011C358;

s32 Mission_GetBonusStatus(void) {
    s32 id;
    s32 bit;
    s32 mask;

    id = D_8005BCF8;
    bit = id - 0xD9;
    D_8011C550 = 0;
    D_8011C358 = 0;
    switch (id) {
    case 0xE0:
    case 0xDE:
    case 0xE6:
        if (D_8005BD60 != 0) {
            D_8011C550++;
        }
        if (D_8005BD62 != 0) {
            D_8011C550++;
        }
        D_8011C358 = 2;
        break;
    case 0xDA:
    case 0xDB:
    case 0xDC:
    case 0xDD:
    case 0xDF:
    case 0xE1:
    case 0xE2:
    case 0xE3:
    case 0xE4:
    case 0xE5:
    case 0xE7:
    case 0xE8:
    case 0xEA:
    case 0xEB:
    case 0xEC:
    case 0xED:
    case 0xEE:
    case 0xEF:
    case 0xF1:
    case 0xF2:
    case 0xF3:
    case 0xF4:
    case 0xF5:
        mask = 1 << bit;
        if (D_8005BD7C & mask) {
            D_8011C550++;

        }
        D_8011C358 = 1;
        break;
    }
    return D_8011C550;
}
