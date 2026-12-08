#include "common.h"
/** Screen_MotionLock_Handler @ 0x8007B66C (FRONTEND.OVL) [confirmed]
 * Handler of the Motion Lock screen (0x80097908). Widgets 0x97, 0x98 and 0x99 show DEFAULT, OFF and LOCK 3RD
 * PERSON. Uses option +6, corresponding to 0x8005BD54 in GAME.
 */

s32 Frontend_ReadMenuInput(void);
void MotionLockMenu_Apply(void *, void *);
void MotionLockMenu_Close(void *, void *);
void Snd_Play(s32, s32);

typedef struct {
    u8 pad0[6];
    s8 type;
} MotionInfo;

typedef struct {
    u8 pad0[0x10];
    MotionInfo *info;
    volatile s32 state;
    s32 pad18;
    s32 value;
} ScreenCtx;

typedef struct {
    u8 pad0[0x10];
    s16 mode;
    u8 busy;
    s8 result;
} ScreenData;

extern s16 D_800AAA90;

void Screen_MotionLock_Handler(ScreenCtx *ctx, ScreenData *data, s32 mode) {
    s32 input;
    s32 sound;
    s16 cur;
    s8 result;

    if (mode == 0) {
        switch (ctx->info->type) {
        case 0:
            data->mode = 0x98;
            break;
        case 1:
            data->mode = 0x97;
            break;
        case 2:
            data->mode = 0x99;
            break;
        }
        cur = data->mode;
        if (cur == 0x98) {
            D_800AAA90 = 0x99;
        } else {
            D_800AAA90 = cur;
        }
        return;
    }
    if (data->busy == 0) {
        result = data->result;
        if (result != -1) {
            ctx->value = result;
            ctx->state = 1;
            return;
        }
        input = Frontend_ReadMenuInput();
        if (input & 0x1000) {
            MotionLockMenu_Close(ctx, data);
            data->result = 2;
            Snd_Play(0xBB, 0xF);
        } else if (input & 0x4000) {
            MotionLockMenu_Apply(ctx, data);
            MotionLockMenu_Close(ctx, data);
            data->result = 2;
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x50) {
            if (data->mode == 0x98) {
                data->mode = D_800AAA90;
            } else {
                data->mode = 0x98;
            }
            Snd_Play(0xD5, 0xF);
        } else if (input & 0xA0) {
            if (data->mode != 0x98) {
                D_800AAA90 ^= 0xE;
                data->mode = D_800AAA90;
                Snd_Play(0xD5, 0xF);
            }
        }
    }
}
