/** Snd_UpdateNearbyEngines @ 0x800CBE4C (GAME.OVL) [confirmed]
 * Read in part: for nearby ships updates pitch (Snd_SetPitch) and 3D position (Snd_SetVoice3D) of the engine
 * loops with Math_DotProduct/Math_NormalizeVector.
 */
#include "common.h"

typedef struct EngineObj {
    s32 id;
    u8 pad4[0x10];
    s32 x;
    s32 y;
    s32 z;
    s32 x2;
    s32 y2;
    s32 z2;
    s32 x3;
    s32 y3;
    s32 z3;
} EngineObj;

typedef struct EngineSlot {
    EngineObj *obj;
    s32 dist;
    s32 voice;
} EngineSlot;

typedef struct Camera {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
    u8 pad14[4];
    s32 x2;
    s32 y2;
    s32 z2;
} Camera;

typedef struct SndEngines {
    s32 count;
    EngineSlot slots[10];
    s32 voices[8][3];
    u8 pad2[0xE6 - 0x7C - 96];
    s16 type;
    s16 group;
} SndEngines;

s32 Math_DotProduct(s32 *a, s32 *b);
void Math_NormalizeVector(s32 *in, s32 *out);
void Snd_SetChannelVolume(s32 voice, s32 a, s32 b);
void Snd_SetPitch(s32 voice, s32 a, s16 pitch);
void Snd_SetVoice3D(void *pos, s32 voice, s32 vol);

extern SndEngines D_80058CE4;
extern s16 D_8005B470;
extern s32 D_8011703C;
extern Camera *D_80058C98;

void Snd_UpdateNearbyEngines(void) {
    s32 v[3];
    s32 pad;
    s32 w[3];
    s32 i;
    s32 j;
    s32 dot;
    s32 t;
    s16 pitch;
    EngineSlot *slot;
    EngineObj *obj;
    Camera *cam;

    if (D_8011703C != 0) {
        D_8011703C = 0;
        return;
    }
    if (D_8005B470 != 0) {
        D_8011703C = 1;
    }
    i = 0;
    slot = &D_80058CE4.slots[D_80058CE4.group * 5];
    {
        for (; i < D_80058CE4.count;) {
            if (slot->dist <= 150000) {
                if (D_80058CE4.type == 1) {
                    cam = D_80058C98;
                    v[0] = slot->obj->x - cam->x;
                    v[1] = slot->obj->y - cam->y;
                    v[2] = slot->obj->z - cam->z;
                    w[0] = (slot->obj->x - slot->obj->x2) - (cam->x - cam->x2);
                    w[1] = (slot->obj->y - slot->obj->y2) - (cam->y - cam->y2);
                    w[2] = (slot->obj->z - slot->obj->z2) - (cam->z - cam->z2);
                    Math_NormalizeVector(v, v);
                    dot = Math_DotProduct(v, w) >> 2;
                    if (dot < -500) {
                        dot = -500;
                    }
                    if (dot > 500) {
                        dot = 500;
                    }
                    obj = slot->obj;
                    t = 0x80 - dot;
                    t += ((obj->id ^ (s32)obj) >> 5) & 0xFF;
                    pitch = t;
                    Snd_SetPitch(slot->voice, 0, pitch);
                    if (i == D_80058CE4.count - 1) {
                        for (j = 0; j < 3; j++) {
                            Snd_SetPitch(D_80058CE4.voices[D_80058CE4.group][j], 0, pitch);
                        }
                    }
                }
                Snd_SetVoice3D(&slot->obj->x, slot->voice, 0x1000);
                if (i == D_80058CE4.count - 1) {
                    for (j = 0; j < 3; j++) {
                        Snd_SetVoice3D(&slot->obj->x, D_80058CE4.voices[D_80058CE4.group][j], 0x2710);
                    }
                }
            } else {
                Snd_SetChannelVolume(slot->voice, 0, 0);
                if (i == D_80058CE4.count - 1) {
                    for (j = 0; j < 3; j++) {
                        Snd_SetChannelVolume(D_80058CE4.voices[D_80058CE4.group][j], 0, 0);
                    }
                }
            }
            slot++;
            i++;
        }
    }
}
