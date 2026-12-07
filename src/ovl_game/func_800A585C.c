/** Ship_StartVanish @ 0x800A585C (GAME.OVL) [confirmed]
 * Read: closes any 0x20000 effects with +0x54==1, saves update +0x40 into +0x44, sets rest 80030514 and flag
 * +0xfc|=0x10, creates effect object +0x48=Ship_UpdateVanish with duration +0xb8=0x5a and draw
 * Ship_DrawCloakFade; callers Ai_OrderSetCloak, Ai_UpdateCloakAttack, Decoy.
 */
#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

typedef void (*Fn)(void *);
typedef struct ShipDef {
    s16 partCount;
    u8 pad[98];
} ShipDef;

extern s32 g_FrameCounter;
extern ShipDef D_8005C9C0[];
extern void Callback_Nop(void);
extern void Ship_UpdateVanish(void);
extern void Ship_DrawCloakFade(void);
void *Obj_GetListHead(s32);
void *Obj_Create(s32, s32, s32, s32, s32);

void Ship_StartVanish(void *ship) {
    void *o;
    s32 i;
    s32 flags;
    s32 old;
    s32 fc;

    for (o = Obj_GetListHead(1); o != 0; o = F(o, void *, 0x130)) {
        if (F(o, s8, 0xC) != 0 && (F(o, s32, 0x100) & 0x20000) && F(o, s32, 0x54) == 1 && F(o, void *, 0xD0) == ship) {
            F(o, Fn, 0x4C)(o);
            F(ship, s32, 0x40) = F(ship, s32, 0x44);
        }
    }
    for (o = Obj_GetListHead(1); o != 0; o = F(o, void *, 0x130)) {
        if (F(o, s8, 0xC) != 0 && (F(o, s32, 0x100) & 0x20000) && F(o, s32, 0x54) == 0 && F(o, void *, 0xD0) == ship) {
            return;
        }
    }
    flags = F(ship, s32, 0xFC);
    old = F(ship, s32, 0x40);
    fc = g_FrameCounter;
    F(ship, void *, 0x40) = Callback_Nop;
    F(ship, s32, 0xFC) = flags | 0x10;
    F(ship, s32, 0x44) = old;
    if (fc > 0) {
        o = Obj_Create(F(ship, s16, 0x160), 0, 0, 0, 1);
        F(o, void *, 0x48) = Ship_UpdateVanish;
        F(o, s32, 0xB8) = 0x5A;
        F(o, void *, 0xD0) = ship;
        F(o, s32, 0xD4) = F(ship, s16, 0x164);
        F(o, void *, 0x40) = Ship_DrawCloakFade;
        F(o, u16, 0x160) = F(ship, u16, 0x160);
        F(o, s32, 0xFC) |= 3;
        F(o, s32, 0x100) |= 0x20000;
        F(o, u16, 0x162) = F(ship, u16, 0x162);
        F(o, u8, 0xD) = F(ship, u8, 0xD);
        F(o, s32, 0x54) = 0;
        for (i = 0; i < D_8005C9C0[F(ship, s16, 0x160)].partCount; i++) {
            F(F(o, u8 *, 0x144) + i * 16, s32, 0) = F(F(ship, u8 *, 0x144) + i * 16, s32, 0);
        }
    }
}
