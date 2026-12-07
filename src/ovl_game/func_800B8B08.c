/** Mission_UpdateFriendlyFireMessage @ 0x800B8B08 (GAME.OVL) [confirmed]
 * Callback created only by Mission_FailFriendlyFire: 4 lines from table 0x8006ca04 (127-130 'PILOT MISSION
 * TERMINATED / compromised Starfleet Directives', 150-153 'traitor to your own Species'), 120 frames and fade;
 * then Mission_Fail(4) (1 player) or Mission_Complete 2/3 (4 without flag and outside DMISS4/5).
 */
#include "common.h"

typedef struct { u8 b[16]; } Blob;
typedef struct Ctx Ctx;
typedef struct {
    u8 pad0[0x14];
    s32 pos[3];
    u8 pad1[0xF8 - 0x20];
    s32 rot[1];
} Obj;
struct Ctx {
    u8 pad0[0x14];
    s32 pos[3];
    u8 pad1[0x4C - 0x20];
    void (*update)(Ctx *);
    u8 pad2[0x54 - 0x50];
    s32 slot;
    s32 outcome;
    s32 side;
    u8 pad3[0xB8 - 0x60];
    s32 timer;
    u8 pad4[0xD0 - 0xBC];
    Obj *obj;
    u8 pad5[0x10C - 0xD4];
    s32 rot[1];
    u8 pad6[0x166 - 0x110];
    u8 state;
};

extern Blob D_8006CA04;
extern char *D_8004F6E8[];
extern s16 D_80058DCE, D_80058DCA, D_80059058, D_8005905A, D_80059052[];
extern s32 D_8005BCF8;

extern void Math_CopyVector(void *, void *);
extern void Math_CopyMatrixRot(void *, void *);
extern s32 Gfx_ScaleColor(s32, s32);
extern void Text_SetFont(s32);
extern void Text_SetColor(s32);
extern void Text_DrawCentered(char *, s32);
extern void Mission_Fail(s32);
extern void Mission_Complete(s32);

void Mission_UpdateFriendlyFireMessage(Ctx *ctx)
{
    s16 ids[8];
    s32 color;

    *(Blob *)ids = D_8006CA04;
    Math_CopyVector(ctx->obj->pos, ctx->pos);
    Math_CopyMatrixRot((u8 *)ctx->obj + 0x10C, (u8 *)ctx + 0x10C);
    color = 0xFF7070;
    if (ctx->timer < 0x10) {
        color = Gfx_ScaleColor(0xFF7070, 0x1000 - ctx->timer * 16);
    }
    Text_SetFont(2);
    Text_SetColor(color);
    Text_DrawCentered(D_8004F6E8[ids[ctx->slot]], 0x1E);
    Text_DrawCentered(D_8004F6E8[ids[ctx->slot + 2]], 0x2D);
    Text_DrawCentered(D_8004F6E8[ids[ctx->slot + 4]], 0x3C);
    Text_DrawCentered(D_8004F6E8[ids[ctx->slot + 6]], 0x4B);
    switch (ctx->state) {
    case 0:
        ctx->timer++;
        if (ctx->timer == 0x78) {
            ctx->timer = 0x1E;
            ctx->state = 1;
        }
        break;
    case 1:
        ctx->timer--;
        if (ctx->timer <= 0) {
            if (ctx->outcome == 1) {
                D_80058DCE = 0;
                Mission_Fail(4);
            } else {
                D_80058DCA = ctx->outcome;
                D_80058DCE = 0;
                if (*(s32 *)((u8 *)ctx + 0x5C) == 0) {
                    D_80059058 = 0;
                    D_8005905A = 1;
                } else {
                    D_80059058 = 1;
                    D_8005905A = 0;
                }
                if (D_80059052[0] == 0) {
                    if ((u32)(D_8005BCF8 - 0xFA) < 2) { side_complete:
                        D_80059052[0] = 1;
                        if (*(s32 *)((u8 *)ctx + 0x5C) == 0) {
                            Mission_Complete(3);
                        } else {
                            Mission_Complete(2);
                        }
                    } else {
                        D_80059052[0] = 1;
                        Mission_Complete(4);
                    }
                } else {
                    goto side_complete;
                }
            }
            ctx->update(ctx);
        }
        break;
    }
}
