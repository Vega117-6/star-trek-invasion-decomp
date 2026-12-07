/** Pad_UpdateControlConfig @ 0x80071914 (GAME.OVL) [confirmed]
 * Read: if the pad type (0x80056B90) is 7 (analog) and scheme 0x8005BD2C <3 shifts it by +3; if 4 (digital) and
 * scheme >2 shifts by -3; copies the configuration 0x8004F420 (stride 0x1E) and calls Pad_ApplyControlConfig.
 */
#include "common.h"

typedef struct { s16 b[15]; } PadCfg;
extern s16 D_80056B90;
extern s16 D_80056B92;
extern s16 D_80058DCA;
extern s16 D_8005BD2C[];
extern s16 D_8005BD2E[];
extern PadCfg D_8004F420[];
extern PadCfg D_8004F4F4;
extern PadCfg D_8004F512;
void Pad_ApplyControlConfig(s32);

void Pad_UpdateControlConfig(void) {
    s16 *p;
    if (D_80056B90 == 7 && *(p = D_8005BD2C) < 3) {
        s16 v; do { v = *p + 3; } while (0);
        *p = v;
        D_8004F4F4 = D_8004F420[v];
        Pad_ApplyControlConfig(0);
    } else if (D_80056B90 == 4 && *(p = D_8005BD2C) >= 3) {
        s16 v; do { v = *p - 3; } while (0);
        *p = v;
        D_8004F4F4 = D_8004F420[v];
        Pad_ApplyControlConfig(0);
    }
    if (D_80058DCA == 2) {
        if (D_80056B92 == 7 && *(p = D_8005BD2E) < 3) {
            s16 v; do { v = *p + 3; } while (0);
            *p = v;
            D_8004F512 = D_8004F420[v];
            Pad_ApplyControlConfig(1);
        } else if (D_80056B92 == 4 && *(p = D_8005BD2E) >= 3) {
            s16 v; do { v = *p - 3; } while (0);
            *p = v;
            D_8004F512 = D_8004F420[v];
            Pad_ApplyControlConfig(1);
        }
    }
}
