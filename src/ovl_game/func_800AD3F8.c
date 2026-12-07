/** Script_UpdateProximityWatches @ 0x800AD3F8 (GAME.OVL) [confirmed]
 * Per frame (Game_Main): for each active pair decrements timer +0xc; at <=0 reloads it with 15+(rand&7) frames
 * (RNG 0x8005695c) and calls Script_CheckProximity.
 */
#include "common.h"

typedef struct { u8 pad[0xC]; u16 timer; u8 enabled; u8 pad2; } Rec;
typedef struct { Rec *recs; u8 pad[0x114]; s16 count; } Watch;
extern Watch D_80058CB0;
extern s32 g_RandomSeed;
s32 Script_CheckProximity(Rec *rec);
void Script_UpdateProximityWatches(void) {
    s32 i;
    Rec *rec = D_80058CB0.recs;
    for (i = 0; i < D_80058CB0.count; i++) {
        if (rec->enabled != 0) {
            rec->timer--;
            if ((s16)rec->timer <= 0) {
                g_RandomSeed = ((-g_RandomSeed) >> 3) ^ (g_RandomSeed << 5);
                rec->timer = (g_RandomSeed & 7) + 15;
                Script_CheckProximity(rec);
            }
        }
        rec++;
    }
}
