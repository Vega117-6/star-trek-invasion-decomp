#include "common.h"

typedef struct Msg {
    char *str0;
    char *str1;
    s16 limit0;
    s16 limit1;
    s16 pos;
    s16 line;
    s16 x;
    s16 y;
    s16 timer;
    u16 delay;
    s32 nLines;
    u8 r, g, b, pad1F;
    s32 cursorColor;
    s32 dr;
    s32 dg;
    s32 db;
    s16 pad30;
    s16 hold;
} Msg;

typedef struct Scr {
    Msg *msg;
    s32 x;
    s32 y;
    s32 lineH;
    s32 done;
    s32 len;
    s32 i;
    s32 color;
    s32 r;
    s32 g;
    s32 b;
    u8 saved;
} Scr;

typedef struct MsgObj {
    u8 pad0[0x4C];
    void (*func)(struct MsgObj *);
    u8 pad50[4];
    Msg msg;
    u8 pad88[0x70 - 0x54 - sizeof(Msg)];
} MsgObj;

#define SCR ((Scr *)0x1F800000)

extern s16 D_80058DCE;
extern s16 D_80058DCC;
extern s16 g_TurretMode;
extern u16 D_80065FC0;
extern s16 D_80065FBC;
extern s16 D_8005C48A;
extern char D_8005BBE8[];
extern char D_8005BBE9;
extern s32 D_80056B1C;
extern u8 *D_8011B7D4;

s32 Gfx_ScaleColor(s32, s16);
void Text_SetColor(s32);
void Text_SetFont(s32);
s32 Text_Draw(char *, s32, s32);
void Hud_DrawTextBackdrop(char *, s32, s32, s32, s32, s32);
void Gfx_DrawRectF4(s32, s32, s32, s32, s32, s32, s32);
void Snd_Play(s32, s32);
char *strcpy(char *, const char *);
int strlen(const char *);

void func_8008DC30(u8 *obj) {
    s32 shadow;
    s32 color;
    s32 fade;
    s32 line;
    u16 savedMode;
    Scr *s;
    char *str;

    shadow = 0x656565;
    if (D_80058DCE != 0) {
        (*(void (**)(void))(obj + 0x4C))();
        return;
    }
    s = SCR;
    *(Msg *volatile *)&s->msg = (Msg *)(obj + 0x54);
    if (D_80058DCC != *(s16 *)(obj + 0x84)) {
        return;
    }
    savedMode = D_80065FC0;
    D_80065FBC = 1;
    if (g_TurretMode == 0) {
        D_80065FC0 = 0;
    }
    fade = *(s16 *)(obj + 0x86);
    color = *(s32 *)(obj + 0x70);
    if (fade < 8) {
        fade = fade << 9;
        color = Gfx_ScaleColor(color, fade);
        shadow = Gfx_ScaleColor(0x656565, fade);
    }
    SCR->done = 0;
    SCR->saved = 0;
    {
        Msg *m = s->msg;
        s32 y;
        SCR->x = m->x;
        y = m->y;
        SCR->lineH = 8;
        SCR->y = y;
        if (D_8005C48A != 0) {
            SCR->y = y - D_8005C48A;
        }
    }
    Text_SetColor(color);
    Text_SetFont(0x72);
    str = D_8005BBE8;
    strcpy(str, s->msg->str0);
    {
        Msg *m = s->msg;
        s32 p = m->pos;
        SCR->len = p;
        if (m->timer > 0) {
            SCR->len = p - 1;
        }
    }
    line = s->msg->line;
    switch (line) {
    case 1:
        Hud_DrawTextBackdrop(str, SCR->x - 1, SCR->y, 1, shadow, 0);
        Text_Draw(str, SCR->x, SCR->y);
        SCR->y += SCR->lineH;
        strcpy(str, s->msg->str1);
        SCR->saved = ((char *)SCR->len)[(s32)str];
        if (SCR->len > 0) {
            ((char *)SCR->len)[(s32)str] = 0;
            Hud_DrawTextBackdrop(str, SCR->x - 1, SCR->y, 1, shadow, 0);
            SCR->x = Text_Draw(str, SCR->x, SCR->y);
        }
        break;
    case 0:
        SCR->saved = ((char *)SCR->len)[(s32)str];
        if (SCR->len > 0) {
            ((char *)SCR->len)[(s32)str] = 0;
            Hud_DrawTextBackdrop(str, SCR->x - 1, SCR->y, 1, shadow, 0);
            SCR->x = Text_Draw(str, SCR->x, SCR->y);
        }
        break;
    case 2:
        Hud_DrawTextBackdrop(str, SCR->x - 1, SCR->y, 1, shadow, 0);
        Text_Draw(str, SCR->x, SCR->y);
        if (s->msg->nLines == line) {
            strcpy(str, s->msg->str1);
            Hud_DrawTextBackdrop(str, SCR->x - 1, SCR->y + SCR->lineH, 1, shadow, 0);
            Text_Draw(str, SCR->x, SCR->y + SCR->lineH);
        }
        break;
    }
    if (s->msg->line < 2) {
        Msg *m;
        m = *(Msg *volatile *)&s->msg;
        s->r = s->msg->r;
        s->g = s->msg->g;
        s->b = s->msg->b;
        s->i = 0;
        if (m->timer > 0) {
            Msg *m2 = m;
            do {
                s->r += m->dr;
                s->g += m2->dg;
                s->b += m2->db;
                s->i++;
                m = s->msg;
            } while (s->i < m->timer);
        }
        s->color = s->r + (s->g << 8) + (s->b << 16);
        Text_SetColor(s->color);
        D_8005BBE9 = 0;
        D_8005BBE8[0] = s->saved;
        Hud_DrawTextBackdrop(D_8005BBE8, s->x, s->y, 5, shadow, 0);
        s->x = Text_Draw(D_8005BBE8, s->x, s->y);
        if (s->msg->pos != 0) {
            s->x++;
            Gfx_DrawRectF4(s->x, s->y, 4, 5, s->msg->cursorColor, 1, D_80056B1C);
        }
    }
    if (s->msg->line < s->msg->nLines) {
        s->msg->timer--;
        if (s->msg->timer > 0) goto end;
        s->msg->timer = s->msg->delay;
        s->msg->pos++;
        if (s->msg->pos == 1 && s->msg->nLines == 1) {
            s->msg->pos = 2;
        }
        if (s->msg->line == 0 && s->msg->pos >= s->msg->limit0) {
            s->done = 1;
        } else if (s->msg->line == 1 && s->msg->pos >= s->msg->limit1) {
            s->done = 1;
        }
        if (s->done != 0) {
            if (strlen(D_8005BBE8) != 0 && *(s16 *)(D_8011B7D4 + 0x34) != 0) {
                Snd_Play(0, 0xF);
            }
            s->msg->line++;
            if (s->msg->line >= s->msg->nLines) {
                s->msg->line = 2;
            }
            s->msg->pos = 0;
            s->msg->timer += s->msg->delay * 4;
        } else if (*(s16 *)(D_8011B7D4 + 0x34) != 0) {
            Snd_Play(0, 0xF);
        }
    } else {
        s->msg->hold--;
        if (s->msg->hold <= 0) {
            if (*(s16 *)(D_8011B7D4 + 0x34) != 0) {
                Snd_Play(0, 0xF);
            }
            (*(void (**)(u8 *))(obj + 0x4C))(obj);
        }
    }
end:
    D_80065FC0 = savedMode;
    D_80065FBC = 1;
}
