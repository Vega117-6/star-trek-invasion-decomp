#include "common.h"
/** Hazard_UpdatePropulsionField @ 0x800CA3A0 (GAME.OVL) [confirmed]
 * Field callback: if a player is within radius +0x54 it shows 'Motion Propulsion' (Hud_ShowMessage), plays sound
 * 0x7e and sets the timer 0x8005be5c/0x8005c01c = 150.
 */

typedef struct Ship {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
} Ship;

typedef struct Field {
    u8 pad0[0xA];
    u8 flagA;
    u8 flagB;
    u8 pad1[0x8];
    s32 x;
    s32 y;
    s32 z;
    u8 pad2[0x34];
    s32 radius;
} Field;

s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
void Hud_ShowMessage(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void Snd_Play(s32 a, s32 b);
extern s32 D_8004F870;
extern s16 D_80058DCA;
extern s16 D_8005BE5C[];
extern s16 D_8005C01C[];
extern Ship *D_80115ED4;
extern Ship *D_80115ED8;

void Hazard_UpdatePropulsionField(Field *f) {
    s32 m;
    f->flagA = 1;
    f->flagB = 1;
    if (Math_ApproxDistance3(D_80115ED4->x - f->x, D_80115ED4->y - f->y, D_80115ED4->z - f->z) < f->radius) {
        if (D_8005BE5C[0] == 0) {
            m = D_8004F870;
            Hud_ShowMessage(m, 0, 1, 0x1E, 0xAA, 1, 0);
        }
        D_8005BE5C[0] = 0x96;
        Snd_Play(0x7E, 0xF);
    }
    if (D_80058DCA == 2) {
        if (Math_ApproxDistance3(D_80115ED8->x - f->x, D_80115ED8->y - f->y, D_80115ED8->z - f->z) < f->radius) {
            if (D_8005C01C[0] == 0) {
                m = D_8004F870;
            Hud_ShowMessage(m, 0, 1, 0x1E, 0xAA, 1, 1);
            }
            D_8005C01C[0] = 0x96;
            Snd_Play(0x7E, 0xF);
        }
    }
}
