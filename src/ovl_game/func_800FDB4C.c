/** Vortex_UpdateAndDraw @ 0x800FDB4C (GAME.OVL) [confirmed]
 * Disasm: callback +0x40 of the weapon's vortex; if 80058DCC != 0 only Vortex_Draw, otherwise timer +0xB8-- and
 * at 0 transition (0->1 with timer weapon[2]+0x18*30 and Vortex_StunShipsInRange, 1->2, 2->Vortex_Detonate,
 * 3->destructor +0x4C), otherwise states 1-2 PullShips/TriggerCollapse/UpdateParticles and state 3
 * ExpandParticles; finally Vortex_Draw.
 */
#include "common.h"

extern void Vortex_Detonate(void *);
extern void Vortex_Draw(void *);
extern void Vortex_ExpandParticles(void *);
extern s32 Vortex_PullShips(void *);
extern void Vortex_StunShipsInRange(void *);
extern void Vortex_TriggerCollapse(void *);
extern void Vortex_UpdateParticles(void *);
extern s16 D_80058DCC;
extern void *D_8011C308;

void Vortex_UpdateAndDraw(void *self) {
    u8 *obj = self;
    s32 timer;
    u8 state;
    s32 phase;

    if (D_80058DCC == 0) {
        timer = *(s32 *)(obj + 0xB8) - 1;
        *(s32 *)(obj + 0xB8) = timer;
        if (timer == 0) {
            state = obj[0x166];
            switch (state) {
            case 0:
                obj[0x166] = 1;
                *(s32 *)(obj + 0xB8) = *(u16 *)((u8 *)D_8011C308 + 0x80) * 0x1E;
                Vortex_StunShipsInRange(obj);
                return;
            case 1:
                *(s32 *)(obj + 0xB8) = state;
                obj[0x166] = 2;
                return;
            case 2:
                Vortex_Detonate(obj);
                return;
            case 3:
                (*(void (**)(void *))(obj + 0x4C))(obj);
                return;
            default:
                return;
            }
        } else {
            switch (obj[0x166]) {
            case 0:
                break;
            case 1:
            case 2:
                if (Vortex_PullShips(obj) != 0) {
                    Vortex_TriggerCollapse(obj);
                }
                Vortex_UpdateParticles(obj);
                break;
            case 3:
                Vortex_ExpandParticles(obj);
                break;
            }
        }
    }
    Vortex_Draw(obj);
}
