/** WeaponCharge_Update @ 0x800D990C (GAME.OVL) [confirmed]
 * Read: finds or allocates the entry for the ship (copies 16 bytes of position to +4), writes charge level +0x14
 * (u16, full=0x1000), screen flash (0x80,0x80,0xA0) when 0x1000 and +0x16==0, adds a particle on even frames
 * (DAT_800569BC&1==0).
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))
typedef struct { s32 w[4]; } Quad;

extern s32 g_FrameCounter;
void *WeaponCharge_FindByShip();
void *WeaponCharge_AllocSlot();
void Fx_AddScreenFlash(s32, s32, s32);
void WeaponCharge_AddParticle(void *);

void WeaponCharge_Update(s32 arg0, Quad *arg1, s32 arg2) {
    u8 *slot;
    s32 frame;

    slot = WeaponCharge_FindByShip();
    if (slot == NULL) {
        slot = WeaponCharge_AllocSlot();
        if (slot == NULL) {
            return;
        }
        FIELD(slot, s32, 0) = arg0;
        *(Quad *)(slot + 4) = *arg1;
    }
    if (arg2 == 0x1000 && FIELD(slot, s16, 0x16) == 0) {
        Fx_AddScreenFlash(0x80, 0x80, 0xA0);
    }
    frame = g_FrameCounter;
    FIELD(slot, s16, 0x14) = arg2;
    if (!(frame & 1)) {
        WeaponCharge_AddParticle(slot);
    }
}
