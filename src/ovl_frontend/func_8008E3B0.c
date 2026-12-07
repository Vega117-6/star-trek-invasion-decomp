/** Frontend_LoadFontAndVerify @ 0x8008E3B0 (FRONTEND.OVL) [confirmed]
 * Partly read: Mem_Alloc(0x2840), Res_Load(3), sums 0x2EE words; if not 0xE007179A sets 0x80056AA4=1 (resource
 * tampered: the existing note says MissionSelect_Open limits unlocks and Cheat_CheckCodeInput does not activate
 * cheats) and clears the buffer; then LoadImage of the CLUT (0x2C0,0x1FF) and of the font image.
 */
#include "common.h"

typedef struct Rect {
    s16 x, y, w, h;
} Rect;

typedef struct Blob32 {
    u8 b[32];
} Blob32;

extern s32 D_80056AA4;
extern u8 D_800AF678[];
extern s16 D_800AFA90;
extern s16 D_800AFA92;
extern s16 D_800AFA88;
extern s16 D_800AFA8A;

void *Mem_Alloc(s32 size);
void Mem_Free(void *p);
void Res_Load(s32 id, void *dst, s32 flags);
void LoadImage(Rect *r, void *data);
s32 DrawSync(s32 mode);

void Frontend_LoadFontAndVerify(void) {
    Rect rect;
    s32 *words;
    u8 *buf;
    u8 *font;
    u16 *pal;
    s32 sum;
    s32 i;
    s16 x;
    s16 y;
    s32 bit;

    buf = Mem_Alloc(0x2840);
    Res_Load(3, buf, 0);
    sum = 0;
    words = (s32 *)buf;
    for (i = 0x2ED; i >= 0; i--) {
        sum += *words++;
    }
    if (sum != 0xE007179A) {
        D_80056AA4 = 1;
        words = (s32 *)buf;
        for (i = 0x2ED; i >= 0; i--) {
            *words++ = 0;
        }
    }
    font = buf + 0x40;
    i = 0;
    pal = (u16 *)(buf + 0x14);
    {
        u16 *p = pal;
        bit = -0x8000;
        for (; i < 16; i++) {
            *p++ |= bit;
        }
    }
    *(Blob32 *)D_800AF678 = *(Blob32 *)pal;
    x = 0x2C0;
    y = 0x1FF;
    rect.x = x;
    rect.y = y;
    rect.w = 0x10;
    rect.h = 1;
    LoadImage(&rect, pal);
    DrawSync(0);
    rect.x = x;
    rect.y = 0x100;
    rect.w = 0x20;
    rect.h = 0x80;
    LoadImage(&rect, font);
    DrawSync(0);
    Mem_Free(buf);
    D_800AFA90 = x;
    D_800AFA92 = y;
    D_800AFA88 = x;
    D_800AFA8A = 0x100;
}
