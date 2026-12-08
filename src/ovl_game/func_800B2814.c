#include "common.h"
/** Weapon_InitFactionShotTemplates @ 0x800B2814 (GAME.OVL) [confirmed]
 * From Fx_InitAll: for factions 1..10 (skips 8 and 9) allocates 13x16 bytes (0xD0) copying template 80116B88,
 * sound Snd_NextWeaponSound, colour Color_ScaleByIntensity with 80116B30[f], copies the extra blocks for class 5
 * (0x40), 6 (0x5C), 8 (0x20); pointers into 80116B60.
 */

typedef struct Shot {
    u8 type;
    u8 flag;
    u8 sub;
    u8 snd;
    s32 color;
    s32 color2;
    s32 *extra;
} Shot;

typedef struct Blob32 { u8 b[32]; } Blob32;
typedef struct Blob64 { u8 b[64]; } Blob64;
typedef struct Blob92 { u8 b[92]; } Blob92;

extern Shot D_80116B88[];
extern Shot *D_80116B5C[];
extern s32 D_80116B30[];
void Snd_ResetWeaponSoundCycle(void);
s32 Snd_NextWeaponSound(void);
void *Mem_Alloc(s32);
s32 Color_ScaleByIntensity(s32, s32);

void Weapon_InitFactionShotTemplates(void) {
    s32 i;
    s32 j;
    s32 scale;
    Shot *base;
    s32 *p;

    Snd_ResetWeaponSoundCycle();
    D_80116B5C[0] = D_80116B88;
    for (i = 1; i < 11; i++) {
        if ((u32)(i - 8) >= 2) {
            base = Mem_Alloc(0xD0);
            D_80116B5C[i] = base;
            scale = D_80116B30[i];
            j = 0;
            do {
                base[j].sub = D_80116B88[j].sub;
                if (D_80116B88[j].snd != 0) {
                    base[j].snd = Snd_NextWeaponSound();
                } else {
                    base[j].snd = 0;
                }
                base[j].color = Color_ScaleByIntensity(D_80116B88[j].color, scale);
                base[j].color2 = 0x808080;
                base[j].type = D_80116B88[j].type;
                base[j].flag = D_80116B88[j].flag;
                if (D_80116B88[j].extra != 0) {
                    switch (D_80116B88[j].type) {
                    case 8:
                        p = Mem_Alloc(0x20);
                        base[j].extra = p;
                        *(Blob32 *)p = *(Blob32 *)D_80116B88[j].extra;
                        p[1] = Color_ScaleByIntensity(p[1], scale);
                        p[2] = Color_ScaleByIntensity(p[2], scale);
                        p[3] = Color_ScaleByIntensity(p[3], scale);
                        break;
                    case 5:
                        base[j].extra = Mem_Alloc(0x40);
                        p = base[j].extra;
                        *(Blob64 *)p = *(Blob64 *)D_80116B88[j].extra;
                        p[12] = Color_ScaleByIntensity(p[12], scale);
                        p[13] = Color_ScaleByIntensity(p[13], scale);
                        p[14] = Color_ScaleByIntensity(p[14], scale);
                        p[15] = Color_ScaleByIntensity(p[15], scale);
                        break;
                    case 6:
                        base[j].extra = Mem_Alloc(0x5C);
                        p = base[j].extra;
                        *(Blob92 *)p = *(Blob92 *)D_80116B88[j].extra;
                        p[20] = Color_ScaleByIntensity(p[20], scale);
                        p[21] = Color_ScaleByIntensity(p[21], scale);
                        p[22] = Color_ScaleByIntensity(p[22], scale);
                        break;
                    }
                } else {
                    base[j].extra = 0;
                }
                            } while (++j < 13);
        } else {
            D_80116B5C[i] = 0;
        }
    }
}
