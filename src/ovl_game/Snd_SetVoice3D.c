#include "common.h"
/** Snd_SetVoice3D @ 0x800CC458 (GAME.OVL) [confirmed]
 * Read in part: distance with Snd_GetListenerDistance, ApplyTransposeMatrixLV into the camera system, ratan2 for
 * the angle -> Snd_SetPan and volume with Snd_SetChannelVolume/Snd_ScaleVolume.
 */

extern s16 D_80058DCA;
extern void *D_80058C98;
extern s32 D_80117040;
s32 Snd_GetListenerDistance(void *src, s32 *out);
void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);
s32 Math_ApproxDistance3(s32 a, s32 b, s32 c);
s32 ratan2(s32 a, s32 b);
void Snd_SetPan(s32 voice, s32 pan);
void Snd_ScaleVolume(s32 voice, u16 vol);
void Snd_SetChannelVolume(s32 voice, s32 a, s32 vol);

void Snd_SetVoice3D(s32 src, s32 voice, s32 scale) {
    s32 vec[4];
    s32 dist;
    s32 angle;
    s32 pan;
    s32 vol;
    s32 flag;

    dist = Snd_GetListenerDistance(src, vec);
    if (D_80058DCA == 1) {
        ApplyTransposeMatrixLV((u8 *)D_80058C98 + 0x58, vec, vec);
        Math_ApproxDistance3(vec[0], vec[1], vec[2]);
        angle = ratan2(vec[0], vec[2]);
        if (angle > 0) {
            if (angle < 0x401) {
                pan = ((angle * 15) >> 10) + 15;
            } else {
                angle -= 0x400;
                pan = 30 - ((angle * 15) >> 10);
            }
        } else {
            angle = __builtin_abs(angle);
            if (angle < 0x401) {
                pan = 15 - ((angle * 15) >> 10);
            } else {
                angle -= 0x400;
                pan = (angle * 15) >> 10;
            }
        }
        Snd_SetPan(voice, pan);
    }
    if (dist > 0x249F0) {
        vol = 0;
    } else if (dist >= 0) {
        vol = 0x80 - ((dist << 7) / 150000);
    } else {
        vol = 0x80;
    }
    vol = (vol * scale) >> 12;
    if (vol > 0x80) {
        vol = 0x80;
    }
    if (vol < 0) {
        vol = 0;
        flag = 0;
    }
    flag = D_80117040;
    if (flag != 0) {
        Snd_ScaleVolume(voice, vol & 0xFFFF);
    } else {
        Snd_SetChannelVolume(voice, 0, vol & 0xFF);
    }
    D_80117040 = 0;
}
