#include "common.h"
/** Gate_UpdateGlowAndCrossing @ 0x800DDE74 (GAME.OVL) [confirmed]
 * Callback +0x48 installed by Gate_SetCurrent (disasm): counter +0x58 rises to 30 if it is the current gate,
 * otherwise falls; when ext+8..+0x12 are all 0 it uninstalls (Callback_Nop 80030514), calls Obj_SpinSubMeshes
 * 800DDCB8, every 7 frames rotates the 6 levels ext+0x18..+0x22 and ext+8..+0x12 by one slot, and detects the
 * passage of player 0 (or of 8011E1E8 if 8011E0F8==1): side 1->2 increments 0x80059040 and posts event 0x1E with
 * sound 0xAC, side 2->1 event 0x1F.
 */

typedef struct GateMesh {
    u8 pad0[8];
    s16 a[6];
    u8 pad14[4];
    s16 b[6];
} GateMesh;

typedef struct Gate {
    GateMesh *mesh;
    u8 pad4[0x44];
    void *callback;
    u8 pad4c[0xC];
    s32 glow;
} Gate;

extern s32 Gate_GetSideOfObject(void *, s32);
extern void Mission_PostShipEvent(s32, s32, s32, s32, s32);
extern void Obj_SpinSubMeshes(void *);
extern void Snd_Play(s32, s32);
extern void Callback_Nop(void);
extern u16 D_80059040[];
extern s32 D_80118874;
extern s32 D_8011DE68;
extern s32 D_8011DE70;
extern s32 D_8011DE74;
extern Gate *D_8011E0EC;
extern s32 D_8011E0F8;
extern s32 D_8011E100;
extern s32 D_8011E1E8;
extern s16 D_8011E22C;
extern s32 g_FrameCounter;
extern s32 g_PlayerShips;

void Gate_UpdateGlowAndCrossing(Gate *gate) {
    s32 first;
    s32 side;

    if (gate == D_8011E0EC) {
        if (gate->glow < 30) {
            gate->glow = gate->glow + 1;
        }
    } else {
        if (gate->glow > 0) {
            gate->glow = gate->glow - 1;
        }
    }
    if (gate->mesh->a[0] + gate->mesh->a[1] + gate->mesh->a[2] + gate->mesh->a[3] + gate->mesh->a[4] + gate->mesh->a[5] == 0) {
        gate->callback = Callback_Nop;
        return;
    }
    Obj_SpinSubMeshes(gate);
    if (g_FrameCounter == (g_FrameCounter / 7) * 7) {
        first = gate->mesh->b[0];
        gate->mesh->b[0] = gate->mesh->b[1];
        gate->mesh->b[1] = gate->mesh->b[2];
        gate->mesh->b[2] = gate->mesh->b[3];
        gate->mesh->b[3] = gate->mesh->b[4];
        gate->mesh->b[4] = gate->mesh->b[5];
        gate->mesh->b[5] = first;
        first = gate->mesh->a[0];
        gate->mesh->a[0] = gate->mesh->a[1];
        gate->mesh->a[1] = gate->mesh->a[2];
        gate->mesh->a[2] = gate->mesh->a[3];
        gate->mesh->a[3] = gate->mesh->a[4];
        gate->mesh->a[4] = gate->mesh->a[5];
        gate->mesh->a[5] = first;
    }
    if (gate == D_8011E0EC) {
        if (D_8011E0F8 == 0) {
            D_8011DE68 = D_8011E100;
            if ((D_8011E100 = Gate_GetSideOfObject(gate, g_PlayerShips)) == 2 && D_8011DE68 == 1) {
                D_80059040[0]++;
                Mission_PostShipEvent(*(s32 *)((u8 *)D_8011E0EC->mesh + 0x50), 0x1E, 0, 0, 0);
                Snd_Play(0xAC, 0xF);
            } else if (D_8011E100 == 1 && D_8011DE68 == 2) {
                Mission_PostShipEvent(*(s32 *)((u8 *)D_8011E0EC->mesh + 0x50), 0x1F, 0, 0, 0);
                Snd_Play(0, 0xF);
            }
        }
        if (D_8011E0F8 == 1) {
            if (D_8011E22C != 0 && D_8011E1E8 != 0) {
                D_80118874 = D_8011E1E8;
            }
            if (D_80118874 != 0) {
                if (D_8011DE70 == -1) {
                    side = Gate_GetSideOfObject(D_8011E0EC, D_80118874);
                    D_8011DE74 = side;
                    D_8011DE70 = side;
                } else {
                    D_8011DE74 = D_8011DE70;
                    if ((D_8011DE70 = Gate_GetSideOfObject(gate, D_80118874)) == 2 && D_8011DE74 == 1) {
                        D_80059040[0]++;
                        Mission_PostShipEvent(*(s32 *)((u8 *)D_8011E0EC->mesh + 0x50), 0x1E, 0, 0, 0);
                        Snd_Play(0xAC, 0xF);
                    } else if (D_8011DE70 == 1 && D_8011DE74 == 2) {
                        Mission_PostShipEvent(*(s32 *)((u8 *)D_8011E0EC->mesh + 0x50), 0x1F, 0, 0, 0);
                        Snd_Play(0, 0xF);
                    }
                }
            } else {
                D_8011DE74 = -1;
                D_8011DE70 = -1;
            }
        }
    }
}
