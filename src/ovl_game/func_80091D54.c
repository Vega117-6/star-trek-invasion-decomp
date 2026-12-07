/** Fx_UpdateShockwave @ 0x80091D54 (GAME.OVL) [confirmed]
 * Verified: state machine at +0x68: 0 = amplitude growth +0x6E up to +0x6C=0x7800 (Math_ApproachClamped), writes
 * ship angle +0xE and flag +0x104|=0x200000, raises pitch of the two sounds (+10/frame from 100); at end of
 * growth (non-'d' type only) initializes the 440 particles with random delay, Snd_Play(0xD1,0xF) and goes to
 * state 1; 1 = every frame Fx_ApplyShockwavePush, particles drawn with
 * Fx_DrawStreakParticles(pool,0x1B8,0x52FF8080,camera) (semi-transparent LINE_G2, 0x52), life -1 with fade in
 * the last 7 and reinit at life 0x96, counter +0x64 then state 2; 2 = amplitude decreases by 2 steps, pitch
 * drops, at 0 clears flags 0x800000/0x200000 from the ship, Fx_StopShockwaveSounds, restores Obj_DrawModel,
 * Ai_FinishOrder and +0x4C.
 */
#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

void Color_StepFade(s32);
s16 Math_ApproachClamped(s16, s16, s32);
void Snd_SetPitch(s32, s32, s16);
void Fx_InitShockwaveParticle(u8 *, u8 *, s32, s16);
void Snd_Play(s32, s32);
void Fx_ApplyShockwavePush(u8 *);
void SetRotMatrix(s32 *);
void SetTransMatrix(s32 *);
void Fx_DrawStreakParticles(s32, s32, s32, s32);
s32 Gfx_ScaleColor(s32, s32);
s32 Math_RandRange(s32, s32);
void Fx_StopShockwaveSounds(void);
void Ai_FinishOrder(u8 *);
void Obj_DrawModel(void);
typedef void (*Cb)(void *);
typedef struct ShockSub {
    u8 pad0[0x10];
    s32 counter;
    s16 state;
    u8 pad1[4];
    s16 f1A;
    u16 f1C;
    u8 pad2[0xA];
    s16 f28;
    s16 f2A;
    s32 f2C;
} ShockSub;
typedef struct Shock {
    u8 pad0[0x4C];
    Cb cb;
    u8 pad1[4];
    u8 *tgt;
    u8 *parts;
    s32 fade;
    u8 pad2[8];
    s16 phase;
    u16 cnt;
    s16 f6C;
    s16 f6E;
    s16 f70;
    u8 pad3[0xA];
    s16 f7C;
} Shock;

extern s32 D_8005695C;
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s32 D_80115F88;
extern s32 D_80115F8C;
extern s32 D_80115F90;
extern s32 D_8011B7D0;
extern s32 D_8011B7DC;
extern s32 D_80058C98;

void Fx_UpdateShockwave(Shock *obj) {
    u8 *tgt;
    ShockSub *s3;
    u8 *pp;
    u8 *p;
    s32 i;
    s32 seed;
    s32 r1;
    s32 r2;
    s32 col;

    tgt = obj->tgt;
    col = 0x52FF8080;
    s3 = (ShockSub *)((u8 *)obj + 0x54);
    if (F(tgt, s8, 0xC) == 0) {
        (*obj->cb)(obj);
        return;
    }
    {
        Color_StepFade(obj->fade);
        switch (obj->phase) {
        case 0:
            if (obj->f6E < obj->f6C) {
                obj->f6E = Math_ApproachClamped(obj->f6E, obj->f6C, obj->f70);
            }
            if (obj->f7C != 0) {
                F(tgt, s16, 0xE) = (s16)((u16)obj->f6E << 16 >> 24);
                F(tgt, s32, 0x104) |= 0x200000;
            }
            Snd_SetPitch(D_80115F88, 0, D_8011B7DC);
            Snd_SetPitch(D_80115F8C, 0, D_8011B7DC);
            D_8011B7DC += 0xA;
            obj->cnt--;
            if (obj->f6E < obj->f6C) {
                return;
            }
            i = 0;
            if (obj->f7C != 0) {
                obj = (Shock *)obj->parts;
                p = (u8 *)obj + 0x22;
                for (; i < 0x1B8; i++) {
                    Fx_InitShockwaveParticle((u8 *)obj, tgt, s3->f2C, s3->f2A);
                    D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
                    seed = D_8005695C;
                    if ((seed & 3) == 0) {
                        *(s16 *)p = 0;
                    } else {
                        r1 = ((-seed) >> 3) ^ (seed << 5);
                        r2 = ((-r1) >> 3) ^ (r1 << 5);
                        D_8005695C = r2;
                        *(s16 *)p = (r1 & 0x3F) + (r2 & 0x1F);
                    }
                    p += 0x24;
                    obj = (Shock *)((u8 *)obj + 0x24);
                }
            }
            Snd_Play(0xD1, 0xF);
            s3->state = 1;
            return;
        case 1:
            Fx_ApplyShockwavePush(tgt);
            Snd_SetPitch(D_80115F88, 0, D_8011B7DC);
            Snd_SetPitch(D_80115F8C, 0, D_8011B7DC);
            D_8011B7DC = D_8011B7DC + 0xA;
            if (obj->f7C != 0) {
                s32 *t = D_8005B414;
                s32 *m = t - 5;
                F(tgt, s16, 0xE) = (s16)((u16)obj->f6E << 16 >> 24);
                *t = 0;
                D_8005B418 = 0;
                D_8005B41C = 0;
                SetRotMatrix(m);
                SetTransMatrix(m);
                Fx_DrawStreakParticles((s32)obj->parts, 0x1B8, col, D_80058C98 + 8);
                obj = (Shock *)obj->parts;
                i = 0;
                
                for (; i < 0x1B8; i++) {
                    s16 c;
                    F((u8 *)obj, u16, 0x20) = F((u8 *)obj, u16, 0x20) - 1;
                    c = F((u8 *)obj, s16, 0x20);
                    if (c <= 0) {
                        F((u8 *)obj, u16, 0x20) = 0x96;
                        if (s3->f28 != 0) {
                            Fx_InitShockwaveParticle((u8 *)obj, tgt, s3->f2C, s3->f2A);
                        }
                    } else if (c < 8) {
                        F((u8 *)obj, s32, 0xC) = Gfx_ScaleColor(col, c << 9);
                    }
                    p += 0x24;
                    obj = (Shock *)((u8 *)obj + 0x24);
                }
            }
            s3->counter = s3->counter - 1;
            if (s3->counter <= 0) {
                u16 w = s3->f1C;
                s32 d = (D_8011B7DC - 0x64) / (s3->f1A / (s16)(w * 2));
                s3->f1C = w * 2;
                s3->state = 2;
                D_8011B7D0 = d;
            }
            if (Math_RandRange(0, 7) == 0) {
                Snd_Play(0xD1, 0xF);
            }
            return;
        case 2:
            if (obj->f6E > 0) {
                obj->f6E = Math_ApproachClamped(obj->f6E, 0, -(obj->f70 * 2));
            }
            if (obj->f7C != 0) {
                F(tgt, s16, 0xE) = (s16)((u16)obj->f6E << 16 >> 24);
            }
            if (D_8011B7DC >= 0x65) {
                D_8011B7DC = D_8011B7DC - D_8011B7D0;
            }
            Snd_SetPitch(D_80115F88, 0, D_8011B7DC);
            Snd_SetPitch(D_80115F8C, 0, D_8011B7DC);
            if (obj->f6E > 0) {
                return;
            }
            if (F(tgt, s32, 0xFC) & 0x800000) {
                F(tgt, s32, 0xFC) ^= 0x800000;
                if (F(tgt, s32, 0x104) & 0x200000) {
                    F(tgt, s32, 0x104) ^= 0x200000;
                }
            }
            Fx_StopShockwaveSounds();
            D_80115F90 = 0;
            F(tgt, void *, 0x40) = Obj_DrawModel;
            Ai_FinishOrder(tgt);
            break;
        default:
            return;
        }
    }
call:
    (*obj->cb)(obj);
}
