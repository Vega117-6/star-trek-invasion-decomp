/** Screen_MissionSelect_Handler @ 0x8008674C (FRONTEND.OVL) [confirmed]
 * Handler of screen 1 (descriptor 0x80097BB8): entry Gfx_SetFrameInterval(2), MissionSelect_Open, music
 * Xa_Play(0x29A); frame MissionSelect_DrawTransition/Update; on launch copies the fields of mission 0x800ABF4C
 * into the globals 0x8005BCF8..0x8005BD0C and goes to 23.
 */
#include "common.h"

typedef struct Screen {
    u8 pad0[0x10];
    u8 *info;
    volatile s32 state;
    u8 pad18[4];
    s32 next;
    u8 pad20[4];
    s32 xa;
} Screen;

typedef struct Entry {
    u8 pad0[0xC];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 pad1C[8];
} Entry;

typedef struct S16x2 { s16 a, b; } S16x2;
extern S16x2 D_80059072;
extern s32 D_800AF570;
extern s16 D_8005BD5C;
extern s32 D_80056BC0;
extern s32 D_80056B1C;
extern u16 D_80097264[];
extern u16 D_80097494;
extern u16 D_800974A4;
extern u16 D_800974B4;
extern u16 D_800974C4;
extern u16 D_800974D4;
extern s32 D_800ABF4C;
extern Entry D_80094908[];
typedef struct Dest { s32 a, z0, z1, b, c, d; } Dest;
extern Dest D_8005BCF8;

void Gfx_SetFrameInterval(s32);
void MissionSelect_Open(void);
void MissionSelect_Close(void);
void Cd_Cancel(s32);
s32 Xa_Play(s32, u16, s32, s32, s32);
u32 Frontend_ReadMenuInput(void);
void Snd_Play(s32, s32);
void MissionSelect_StartZoom(void);
void MissionSelect_DrawTransition(void);
s32 MissionSelect_Update(Screen *);
void Gfx_DrawRectF4(s32, s32, s32, s32, s32, s32, s32);
void MissionSelect_CheckReset(void);

void Screen_MissionSelect_Handler(Screen *screen, s32 unused, s32 mode) {
    s32 result;
    Entry *e;
    s32 lvl;
    s32 pad;

    if (mode == 0) {
        Gfx_SetFrameInterval(2);
        MissionSelect_Open();
        D_80059072.b = 0;
        if (screen->xa != 0) {
            Cd_Cancel(screen->xa);
        }
        screen->xa = Xa_Play(0x29A, *(u16 *)(screen->info + 0xE), 0, 1, 0);
    }
    if (mode == 2) {
        Gfx_SetFrameInterval(1);
        MissionSelect_Close();
    }
    if (mode == 1) {
        if (Frontend_ReadMenuInput() & 0x1000) {
            Snd_Play(0xBB, 0xF);
            if (D_800AF570 >= 4) {
                screen->next = mode;
                screen->state = mode;
                if (screen->xa != 0) {
                    Cd_Cancel(screen->xa);
                    screen->xa = 0;
                }
            } else {
                s32 *np = &screen->next;
                *np = 0;
                if (D_8005BD5C != 0) {
                    *np = 0x1A;
                }
                screen->state = mode;
            }
        } else {
            lvl = D_800AF570;
            pad = D_80056BC0;
            if (lvl < 3 && (pad & 0x4000)) {
                MissionSelect_StartZoom();
            }
            MissionSelect_DrawTransition();
            result = MissionSelect_Update(screen);
            Gfx_DrawRectF4(0x13, 0x36, 0x47, 0x90, 0, 0, D_80056B1C + 0x940);
            D_80097264[0] |= 2;
            D_80097494 |= 2;
            D_800974A4 |= 2;
            D_800974B4 |= 2;
            D_800974C4 |= 2;
            D_800974D4 |= 2;
            if (result != 0) {
                D_8005BCF8.z0 = 0;
                D_8005BCF8.z1 = 0;
                e = &D_80094908[D_800ABF4C];
                D_8005BCF8.a = e->a;
                D_8005BCF8.b = e->b;
                D_8005BCF8.c = e->c;
                D_8005BCF8.d = e->d;
                screen->next = 0x17;
                screen->state = 1;
            } else {
                MissionSelect_CheckReset();
            }
        }
    }
}
