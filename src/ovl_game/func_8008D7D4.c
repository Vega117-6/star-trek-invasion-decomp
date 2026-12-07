/** Hud_ShowMessage @ 0x8008D7D4 (GAME.OVL) [confirmed]
 * Generic on-screen message (not just the three texts): replaces 80058cc0 by calling its +0x4C, creates
 * Obj_Create with draw 8008dc30 and destructor Hud_DestroyMessage, text param_1/param_2 (+0x54/+0x58), duration
 * param_3*0x1e+8, Y position depending on mode and weapons (80058dca, 8005be30/34), sound 0x2f; also called by
 * Pickup_UpdateObject, Hazard_UpdatePropulsionField, Player_CheckFriendlyFire.
 */
#include "common.h"

typedef struct HudMsg {
    char *text0;
    char *text1;
    s16 len0;
    s16 len1;
    s16 x;
    s16 unk0E;
    s16 unk10;
    s16 y;
    s16 unk14;
    s16 divisor;
    s32 arg5;
    volatile u32 color;
    s32 color2;
    s32 stepR;
    s32 stepG;
    s32 stepB;
    s16 arg6;
    s16 unk32;
    s16 sound;
} HudMsg;

typedef struct HudObj {
    u8 pad0[0x40];
    void *update;
    u8 pad44[8];
    void (*destroy)(struct HudObj *);
    u8 pad50[4];
    HudMsg msg;
} HudObj;

typedef struct Ship { u8 pad[0xC8]; s16 type; } Ship;
typedef struct ShipType { u8 pad[0x2D]; u8 kind; u8 pad2[0x44 - 0x2E]; } ShipType;

HudObj *Obj_Create(s32, s32, s32, s32, s32);
void Snd_Play(s32, s32);
s32 strlen(char *);
void func_8008DC30(void);
void Hud_DestroyMessage(HudObj *);

extern HudObj *D_80058CC0;
extern s16 D_80058DCA;
extern s16 D_80059046;
extern s16 D_8005BD64;
extern s16 D_8005BD94;
extern u8 D_8005BE30[];
extern u8 D_8005BE34[];
extern s16 D_8005C36C;
extern s32 D_80115F2C;
extern HudMsg *D_8011B7D4;
extern s16 D_8011C36C;
extern s32 g_FrameCounter;
extern Ship **g_PlayerShips;
extern ShipType *g_ShipTypes;

void Hud_ShowMessage(char *text0, char *text1, s32 row, s32 x, s32 y, s32 arg5, s32 arg6) {
    s32 one;
    s32 two;
    HudObj *obj;
    HudMsg *m;
    s32 r, g, bl;
    s32 off;
    s32 a;
    s32 b;
    s16 hi;
    u32 c;
    s32 unused[2];
    s32 t;
    s32 k;
    ShipType *td;
    s32 hi2;

    if (D_80058CC0 != 0) {
        obj = D_80058CC0;
        obj->destroy(obj);
    }
    if (D_80059046 == 0) {
        if (D_80058DCA == 1) {
            goto compute;
        }
        if (D_80058DCA == 2) {
            if (D_8005BD64 == 1) {
            compute:
                if (D_8005BD94 != 0) {
                    y = 0x82;
                } else {
                    t = (*g_PlayerShips)->type;
                    k = D_8005C36C;
                    y = k - 0x41;
                    td = &g_ShipTypes[t];
                    if (td->kind == 1) {
                        y = k - 0x51;
                    }
                    off = arg6 * 0x1C0;
                    {
                    s32 aa; s16 bb; s16 hh;
                    aa = *(s16 *)(D_8005BE34 + off);
                    bb = *(s16 *)(D_8005BE30 + off);
                    hh = aa;
                    if (aa < bb) {
                        hh = bb;
                    }
                    y -= hh * 10;
                    }
                }
            } else if (D_8005BD64 == 0) {
                if (D_8011C36C == 0) {
                    if (g_FrameCounter != 0) {
                        y = 0x1E;
                    }
                }
            }
        }
    }
    if (D_80058DCA == 2) {
        x = 0x11;
    }
    if (y > 0xB8) {
        y = 0xB8;
    }
    one = 1;
    obj = Obj_Create(0, 0, 0, 0, one);
    obj->update = func_8008DC30;
    obj->destroy = Hud_DestroyMessage;
    D_8011B7D4 = &obj->msg;
    D_80058CC0 = obj;
    obj->msg.text0 = text0;
    obj->msg.text1 = text1;
    obj->msg.unk32 = row * 30 + 8;
    obj->msg.len0 = strlen(text0);
    m = D_8011B7D4;
    m->len1 = strlen(text1);
    D_8011B7D4->color = 0xA0FFA0;
    c = D_8011B7D4->color;
    two = 2;
    *(volatile s16 *)&D_8011B7D4->divisor = two;
    D_8011B7D4->stepR = (s32)(0x80 - (c & 0xFF)) / D_8011B7D4->divisor;
    D_8011B7D4->stepG = (s32)(0xF0 - ((s32)(c & 0xFF00) >> 8)) / D_8011B7D4->divisor;
    D_8011B7D4->stepB = (s32)(0x80 - ((c >> 16) & 0xFF)) / D_8011B7D4->divisor;
    D_8011B7D4->x = 0;
    D_8011B7D4->unk0E = 0;
    D_8011B7D4->unk14 = two;
    D_8011B7D4->unk10 = x;
    D_8011B7D4->y = y;
    D_8011B7D4->arg5 = arg5;
    D_8011B7D4->arg6 = arg6;
    D_8011B7D4->color2 = 0x80F080;
    D_8011B7D4->sound = D_80115F2C;
    if ((s16)D_80115F2C != 0) {
        Snd_Play(0x2F, 0xF);
    }
    D_80115F2C = one;
}
