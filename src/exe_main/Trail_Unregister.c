/** Trail_Unregister @ 0x800254FC (SLUS_009.24) [confirmed]
 * compacts the table 0x8005B708 (stride 12), removing the entries whose trail field (+4) equals param_1, and
 * recalculates the counter 0x80058DE6; only caller Trail_FreeAll.
 */
#include "common.h"

typedef struct TrailSlot {
    s32 a;
    s32 b;
    s32 c;
} TrailSlot;

extern s16 D_80058DE6[];
extern TrailSlot D_8005B708[];

void Trail_Unregister(s32 arg0) {
    s32 count = D_80058DE6[0];
    s32 i;
    s32 j = 0;

    D_80058DE6[0] = 0;
    for (i = 0; i < count; i++) {
        D_8005B708[j].b = D_8005B708[i].b;
        D_8005B708[j].a = D_8005B708[i].a;
        D_8005B708[j].c = D_8005B708[i].c;
        if (D_8005B708[i].b != arg0) {
            j++;
            D_80058DE6[0] = (u16) D_80058DE6[0] + 1;
        }
    }
}
