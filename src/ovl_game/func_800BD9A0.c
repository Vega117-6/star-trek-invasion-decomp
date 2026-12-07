/** Weapon_StunHit @ 0x800BD9A0 (GAME.OVL) [confirmed]
 * Contains the string 'Target Craft Stunned' shown with 8008d7d4; creates a timer object 0xf0 on the hit ship
 * and effect 800284ac color 0x803030.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))
typedef s32 M2C_UNK;

extern s32 D_8004F860[];
extern void Ship_UpdateMotionDamp(void);

M2C_UNK Fx_InitShipArcs(void *, M2C_UNK, M2C_UNK, s32, s32, s32);
M2C_UNK Hud_ShowMessage(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32);
s32 Mem_Alloc(M2C_UNK);
M2C_UNK Proj_Kill(s32);
void *Ship_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
s32 Snd_PickImpactSound();
M2C_UNK Snd_PlayAtPosition(void *, s32);

void Weapon_StunHit(s32 arg0, u8 *arg1) {
    void *ship;
    s32 speed;

    if (arg0 != 0) {
        Hud_ShowMessage(D_8004F860[0], 0, 1, 0x28, 0xA0, 1, 0);
        Proj_Kill(arg0);
    }
    if ((FIELD(arg1, s8, 0xC) != 0) && (FIELD(arg1, void *, 0) != NULL)) {
        ship = Ship_Create(0, 0, 0, 0, 1);
        FIELD(ship, void *, 0x48) = Ship_UpdateMotionDamp;
        FIELD(ship, void *, 0xD0) = arg1;
        speed = FIELD(arg1, s16, 0x164);
        FIELD(ship, s32, 0xB8) = 0xF0;
        FIELD(ship, s32, 0x54) = 0;
        FIELD(ship, s32, 0xD4) = speed;
        if (FIELD(FIELD(arg1, void *, 0), s32, 0x160) == 0) {
            FIELD(FIELD(arg1, void *, 0), s32, 0x160) = Mem_Alloc(0x164);
        }
        Fx_InitShipArcs(arg1, 6, 0x803030, FIELD(ship, s32, 0xB8), 8,
                        FIELD(FIELD(arg1, void *, 0), s32, 0x160));
        Snd_PlayAtPosition(arg1 + 0x14, Snd_PickImpactSound());
    }
}
