/** Screen_PadConfig_Handler @ 0x80083118 (FRONTEND.OVL) [hot]
 * Handler of screen 12 (descriptor 0x80097834): entry Res_Load(0x132) and PadConfig_Open, left/right cycles
 * layouts 0..2 (bit 2 = analog), PadConfig_SetLayout/Close, X writes the layout to options+8+pad (0x80093DA0);
 * exit Mem_Free.
 */
#include "common.h"

extern s32 D_80056ACC;
extern s32 D_800AAAE8;
extern s32 D_800AAAEC;
extern s16 *D_800AAAF0;
extern s32 D_80093DA0;

typedef struct Screen {
    u8 pad0[0x10];
    u8 *data;
        volatile s32 state;
        s32 pad18;
        s32 next;
} Screen;

typedef struct PadCfg {
    s32 pad0;
    s32 res;
    u8 pad8[8];
    s16 layout;
    u8 busy;
    s8 result;
} PadCfg;

s32 Res_Load(s32, s32, s32);
void Mem_Free(s32);
s16 *PadConfig_Open(Screen *, PadCfg *);
void PadConfig_SetLayout(Screen *, PadCfg *, s32, s32);
void PadConfig_Close(Screen *, PadCfg *, s32);
u32 Frontend_ReadMenuInput(void);
void Snd_Play(s32, s32);

void Screen_PadConfig_Handler(Screen *screen, PadCfg *cfg, s32 mode) {
    u32 input;
    s32 two = 2;
    s32 v;

    if (mode == 2) {
        Mem_Free(cfg->res);
        cfg->res = 0;
        D_80056ACC = 0;
    } else if (mode == 0) {
        D_80056ACC = cfg->res = Res_Load(0x132, 0, 0);
        D_800AAAF0 = PadConfig_Open(screen, cfg);
        D_800AAAE8 = cfg->layout;
    } else if (cfg->busy == 0) {
        if (D_800AAAE8 != cfg->layout) {
            PadConfig_SetLayout(screen, cfg, D_800AAAE8, D_800AAAEC);
        } else if (cfg->result != -1) {
            screen->next = cfg->result;
            screen->state = 1;
        } else {
            D_800AAAE8 = cfg->layout & 3;
            input = Frontend_ReadMenuInput();
            if (D_80093DA0 != 0) {
                input >>= 16;
            }
            if (*D_800AAAF0 == 7) {
                D_800AAAE8 |= 4;
            }
            if (D_800AAAE8 != cfg->layout) {
                D_800AAAEC = two;
                PadConfig_Close(screen, cfg, two);
                Snd_Play(0xD5, 0xF);
            } else if (input & 0x1000) {
                PadConfig_Close(screen, cfg, 7);
                cfg->result = 2;
                Snd_Play(0xBB, 0xF);
            } else if (input & 0x4000) {
                PadConfig_Close(screen, cfg, 7);
                { u8 *d = screen->data + D_80093DA0; d[8] = cfg->layout; }
                cfg->result = 2;
                Snd_Play(0xD5, 0xF);
            } else if (input & 0x80) {
                v = D_800AAAE8 - 1;
                D_800AAAE8 = v;
                if (v < 0) {
                    D_800AAAE8 = 2;
                } else if (v == 3) {
                    D_800AAAE8 = 6;
                }
                D_800AAAEC = 1;
                PadConfig_Close(screen, cfg, 1);
                Snd_Play(0xD5, 0xF);
            } else if (input & 0x20) {
                v = D_800AAAE8 + 1;
                D_800AAAE8 = v;
                if (v == 3) {
                    D_800AAAE8 = 0;
                } else if (v == 7) {
                    D_800AAAE8 = 4;
                }
                D_800AAAEC = 1;
                PadConfig_Close(screen, cfg, 1);
                Snd_Play(0xD5, 0xF);
            }
        }
    }
}
