/** Shield_ActivateDomeScaled @ 0x800EEF14 (GAME.OVL) [confirmed]
 * Doubles the X and Y half-axes (8005c9d4/d6 + idx*100) and halves the reciprocals (8005c9dc/de) of the object,
 * then 8011e544=obj 8011e540=1 8011e548=0 and Model_TagPolysByHeight; only caller NamedObj_SetupSpine 800c6c48
 * (name SPINE).
 */
#include "common.h"

s32 Model_TagPolysByHeight(void *dome, s32 height);
typedef struct DomeRow {
    u16 a;
    u16 b;
    u8 pad4[4];
    u16 c;
    u16 d;
    u8 padC[100 - 0xC];
} DomeRow;
typedef struct Dome {
    u8 pad[0x160];
    s16 row;
} Dome;
extern DomeRow D_8005C9D4[];
extern Dome *D_8011E544;
extern s32 D_8011E548;
extern s32 D_8011E540;
void Shield_ActivateDomeScaled(Dome *dome) {
    s16 h;
    D_8005C9D4[dome->row].a *= 2;
    D_8005C9D4[dome->row].b *= 2;
    D_8005C9D4[dome->row].c = (s16)D_8005C9D4[dome->row].c >> 1;
    h = (s16)D_8005C9D4[dome->row].d >> 1;
    D_8005C9D4[dome->row].d = h;
    D_8011E544 = dome;
    D_8011E548 = 0;
    D_8011E540 = 1;
    Model_TagPolysByHeight(dome, h);
}
