/** Screen_Briefing_Handler @ 0x80084FBC (FRONTEND.OVL) [confirmed]
 * Handler of screen 23 (descriptor 0x800980A8): Text_WordWrap of the briefing 0x80094504[0x8005BCF8], Xa_Play
 * entry from 0x800940F0 (default 0x5C6), Briefing_CheckSecretCode1/2, Text_DrawScrolling; X when text is
 * finished -> ctx+0x1C = -1 (starts the mission), Triangle -> 1.
 */
#include "common.h"

typedef struct Rect {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} Rect;

typedef struct DrawEnv {
    Rect clip;
    s16 ofs[2];
    Rect tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u32 drEnv[0x10];
} DrawEnv;

typedef struct Row24 {
    s32 value;
    u8 pad[20];
} Row24;


typedef struct Header {
    u8 pad0[0xE];
    u16 id;
} Header;

typedef struct Menu {
    u8 pad0[0x10];
    Header *header;
    s32 request;
    u8 pad1[4];
    s32 selection;
    s32 cdLoad;
    s32 cdXa;
    s32 pad2;
    s32 field2C;
    s32 saved;
    u8 pad3[8];
    DrawEnv *env0;
    DrawEnv *env1;
} Menu;

typedef struct Item {
    u8 pad0[0x12];
    u8 state;
} Item;

extern DrawEnv D_800AA960[2];
extern s32 D_8005BCF8;
extern s32 D_8005BCF4;
extern char *D_80094504[];
extern char D_800AAB18[];
typedef struct TextState {
    u8 pad0[4];
    s32 w04;
    s32 w08;
    s32 w0C;
} TextState;
extern TextState D_800AAB00;
extern s32 D_800ABF4C;
extern Row24 D_80093DA8[];
extern Row24 D_800940F0[];
extern char *D_800AB2F4;
extern s32 D_800AB304;
extern s32 D_800AB2FC;
extern volatile s32 D_80069794[];
extern u32 D_8005BD74;
extern u32 D_8005BD78;
extern s32 D_80093DA4;

void SetDrawEnv(void *dr, DrawEnv *env);
void Text_WordWrap(char *src, char *dst);
void Text_SetRevealSpeed(u16 speed);
s32 Cd_ReadStatus(s32 handle);
s32 Xa_Play(s32 a, s32 b, s32 c, s32 d, s32 e);
void Briefing_CheckSecretCode1(void);
void Briefing_CheckSecretCode2(void);
void Text_DrawScrolling(s32 arg);
s32 Frontend_ReadMenuInput(void);
void Snd_Play(s32 sound, s32 volume);
void Cd_Cancel(s32 handle);

void Screen_Briefing_Handler(Menu *menu, Item *item, s32 mode) {
    s32 input;
    s32 now;
    s32 idx;
    s32 val;
    s32 d;
    char *text;

    if (mode == 0) {
        D_800AA960[0] = *menu->env0;
        D_800AA960[1] = *menu->env1;
        D_800AA960[0].clip.y += 0x28;
        D_800AA960[1].clip.y += 0x28;
        D_800AA960[0].clip.h -= 0x28;
        D_800AA960[1].clip.h -= 0x28;
        D_800AA960[0].isbg = 0;
        D_800AA960[1].isbg = 0;
        SetDrawEnv(D_800AA960[0].drEnv, &D_800AA960[0]);
        SetDrawEnv(D_800AA960[1].drEnv, &D_800AA960[1]);
        D_8005BCF4 = D_8005BCF8;
        text = *(char **)((u8 *)D_80094504 + D_8005BCF8 * 4);
        D_800AAB00.w04 = 0x10000;
        Text_WordWrap(text, D_800AAB18);
        D_800AB2F4 = D_800AAB18;
        Text_SetRevealSpeed(D_80093DA8[D_800ABF4C].value - 1);
        D_800AB304 = 0;
        D_800AB2FC = 0;
    }
    val = 2;
    if (mode == 1) {
        if (D_800AB304 == 0) {
            if (menu->cdXa == 0 || Cd_ReadStatus(menu->cdXa) == val) {
                if (D_800940F0[D_800ABF4C].value != 0) {
                    menu->cdXa = Xa_Play(D_800940F0[D_800ABF4C].value, menu->header->id, 0, 1, 0);
                } else {
                    menu->cdXa = Xa_Play(0x5C6, menu->header->id, 0, 1, 0);
                }
                D_800AB304 = 1;
            }
        }
        Briefing_CheckSecretCode1();
        Briefing_CheckSecretCode2();
        D_800AAB00.w08 = 0x68;
        D_800AAB00.w0C = 0x2E;
        Text_DrawScrolling(0x325A78);
        input = Frontend_ReadMenuInput();
        if (input & 0x1000) {
            Snd_Play(0xBB, 0xF);
            val = 1;
            menu->selection = val;
            if (menu->cdXa != 0) {
                Cd_Cancel(menu->cdXa);
                menu->cdXa = 0;
            }
            *(volatile s32 *)&menu->request = val;
        } else if (input & 0x4000) {
            if (*(u16 *)((u8 *)&D_800AAB00 + 6) == 0x800 || D_800AB2FC != 0) {
                Snd_Play(0xD5, 0xF);
                now = D_80069794[0];
                *(volatile s32 *)&menu->selection = -1;
                *(volatile s32 *)&menu->field2C = now;
                idx = *(volatile s32 *)&D_8005BCF8;
                d = idx - 0xD9;
                if (d < 0x1E) {
                    D_8005BD74 |= 1 << d;
                } else {
                    d = idx - 0xF7;
                    D_8005BD78 |= 1 << d;
                }
                if (menu->cdLoad != 0) {
                    Cd_Cancel(menu->cdLoad);
                    menu->cdLoad = 0;
                }
                if (menu->cdXa != 0) {
                    Cd_Cancel(menu->cdXa);
                    menu->cdXa = 0;
                    item->state = 2;
                }
                *(volatile s32 *)&menu->request = 1;
            } else {
                D_80093DA4 = 0x30000;
                D_800AB2FC = 1;
                Snd_Play(0xBB, 0xF);
                if (menu->cdLoad != 0) {
                    Cd_Cancel(menu->cdLoad);
                    menu->cdLoad = 0;
                }
                if (menu->cdXa != 0) {
                    Cd_Cancel(menu->cdXa);
                    menu->cdXa = 0;
                }
            }
        }
    }
}
