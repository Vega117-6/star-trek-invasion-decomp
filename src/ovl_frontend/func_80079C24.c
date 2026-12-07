/** Campaign_RecordMissionResult @ 0x80079C24 (FRONTEND.OVL) [confirmed]
 * On return from the game (0x8005BD10 1-3) marks mission 0x8005BCF8-0xD9 as completed in 0x8005BD6C (or
 * 0x8005BD70 for Dual Play), sets a bit in 0x8005BD68 and plays the movies (Movie_Play) after missions 0xE1,
 * 0xFB and 0xF6 (ending)
 */
#include "common.h"

typedef struct Mv {
    s32 id;
    s32 a;
    s32 b;
    u16 flag;
    u16 pad;
} Mv;

extern struct { u8 pad[4]; s8 f4; } *D_800AAA28;
extern s32 D_8005BCF8[];
extern s32 D_8005BD10;
extern s32 D_800AAA84;
extern s32 D_800ABF50;
extern s32 D_8005BD6C;
extern s32 D_8005BD70;
extern s32 D_8005BD68[];
extern s32 D_80093830[];
extern Mv D_80093870[];
extern Mv D_800938C0[];
extern Mv D_80093880[];
extern Mv D_800938A0[];
extern Mv D_800938D0[];

void Cd_Pause(void);
void Cd_Resume(void);
void Cd_CancelAllAndWait(void);
void Cd_CallIdleHook(void);
s32 Mem_Alloc(s32 size);
void Mem_Free(s32 p);
s32 Res_GetSector(s32 id);
s32 Movie_Play(s32 *m);
void Gfx_ClearVram(s32 a, s32 b);
s32 Campaign_IsMissionCompleted(s32 id);

#define PLAY(tbl, n) \
    p = tbl; e = p + n; \
    if (p != e) { s32 *m; u16 *f; \
        f = (u16 *)((u8 *)cur + 0xAC); \
        do { \
            *f |= p->flag; \
            D_80093830[-1] = Res_GetSector(p->id); \
            D_80093830[2] = p->a; \
            D_80093830[-2] = p->b; \
            if (!Movie_Play(D_80093830 - 4)) break; \
            p++; \
        } while (p != e); \
    }

void Campaign_RecordMissionResult(void) {
    s32 mission;
    Mv *p;
    Mv *e;
    s32 *cur;
    s32 *m;
    u16 *f;

    mission = D_8005BCF8[0] - 0xD9;
    if (D_800AAA28->f4 == 0) {
        if (mission == 0xD) {
            if (D_8005BD10 == 1 || D_8005BD10 == 2 || D_8005BD10 == 3) {
                D_800AAA84 = 1;
                goto done;
            }
        }
    }
    D_800AAA84 = 0;
done:
    switch (D_8005BD10) {
    case 1:
    case 2:
    case 3:
        D_800ABF50 = mission;
        if (mission != -1) {
            if (mission < 0x1E) {
                D_8005BD6C |= 1 << mission;
            } else {
                D_8005BD70 |= 1 << (mission - 0x1E);
            }
            switch (D_800ABF50) {
            case 0: D_8005BD68[0] |= 0xA; break;
            case 3: D_8005BD68[0] |= 0x30; break;
            case 5: D_8005BD68[0] |= 0x40; break;
            case 6: D_8005BD68[0] |= 0x100; break;
            case 8: D_8005BD68[0] |= 0x800; break;
            case 11: D_8005BD68[0] |= 0x3000; break;
            case 13: D_8005BD68[0] |= 0x4000; break;
            case 14: D_8005BD68[0] |= 0x18000; break;
            case 16: D_8005BD68[0] |= 0x20000; break;
            case 17:
                D_8005BD68[0] |= 0x40000;
                D_8005BD68[0] |= 0x80000;
                D_8005BD68[0] |= 0x100000;
                break;
            case 20: D_8005BD68[0] |= 0x200000; break;
            case 21: D_8005BD68[0] |= 0x400000; break;
            case 22:
                D_8005BD68[0] |= 0x800000;
                D_8005BD68[0] |= 0x1000000;
                D_8005BD68[0] |= 0x4000000;
                break;
            case 26:
                D_8005BD68[0] |= 0x8000000;
                D_8005BD68[0] |= 0x10000000;
                break;
            case 28: D_8005BD68[0] |= 0x20000000; break;
            }
        }
        { s32 *cur; cur = D_8005BCF8;
        if (*cur == 0xE1) {
            Cd_Pause();
                        D_80093830[0] = Mem_Alloc(0x36000);
                        PLAY(D_80093870, 1)
            Mem_Free(D_80093830[0]);
            Gfx_ClearVram(1, 0);
            Cd_Resume();
        }
        }
        { s32 *cur; cur = D_8005BCF8;
        if (*cur == 0xFB) {
            Cd_CancelAllAndWait();
                        D_80093830[0] = Mem_Alloc(0x36000);
                        PLAY(D_800938C0, 1)
            Mem_Free(D_80093830[0]);
            Cd_CallIdleHook();
            Gfx_ClearVram(1, 0);
        }
        }
        { s32 *cur; cur = D_8005BCF8;
        if (*cur == 0xF6) {
            s32 *b; s32 r;
            Cd_CancelAllAndWait();
            r = Mem_Alloc(0x36000);
            b = (s32 *)((u32)D_80093830 >> 31 >> 1 | (u32)D_80093830);
            *b = r;
            if (Campaign_IsMissionCompleted(9)) p = D_80093880; else p = D_800938A0;
            e = p + 2;
            if (p != e) { s32 *m; u16 *f;
                f = (u16 *)((u8 *)cur + 0xAC);
                m = b - 1;
                do {
                    *f |= p->flag;
                    D_80093830[-1] = Res_GetSector(p->id);
                    D_80093830[2] = p->a;
                    D_80093830[-2] = p->b;
                    if (!Movie_Play(D_80093830 - 4)) break;
                    p++;
                } while (p != e);
            }
            Mem_Free(D_80093830[0]);
            Cd_CallIdleHook();
            Gfx_ClearVram(1, 0);
        }
        }
        break;
    case 4:
    case 6:
        { s32 *cur; cur = D_8005BCF8;
        if (*cur == 0xF6) {
            Cd_CancelAllAndWait();
                        D_80093830[0] = Mem_Alloc(0x36000);
                        PLAY(D_800938D0, 1)
            Mem_Free(D_80093830[0]);
            Cd_CallIdleHook();
            Gfx_ClearVram(1, 0);
        }
        }
        break;
    }
}
