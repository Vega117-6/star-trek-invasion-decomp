/** AudioMenu_InitSfxBar @ 0x8007B0C4 (FRONTEND.OVL) [confirmed]
 * Init of widget 91 (screen 3): bar length = (w-1) * options+0x0A / 0x3FFF; +0x0A is the effects volume
 * (0x8005BD18) according to fe.md.
 */
#include "common.h"

typedef struct {
    s32 pad0;
    s32 state;          /* 0x04 */
    u8 pad8[0x14];
    s16 fill;           /* 0x1C */
    s16 width;          /* 0x1E */
} BarData;

typedef struct Widget {
    u8 pad0[0x4];
    u16 flags;          /* 0x04 */
    s16 depth;          /* 0x06 */
    void *prim[2];      /* 0x08 */
    BarData *data;      /* 0x10 */
} Widget;

typedef struct {
    u8 pad0[0xC];
    Widget *widget;     /* 0x0C */
} MenuItem;

typedef struct {
    u8 pad0[0xA];
    u16 sfxVolume;      /* 0x0A */
    u16 musicVolume;    /* 0x0C */
} AudioSettings;

typedef struct {
    u8 pad0[0x33A];
    u16 barWidth;       /* 0x33A */
} Layout;

typedef struct {
    u8 pad0[0x8];
    Layout *layout;     /* 0x08 */
    u8 padC[0x4];
    AudioSettings *audio; /* 0x10 */
} Screen;

void Tween_InitFadeIn(void *data, s32 frames, s32 delay);

void AudioMenu_InitSfxBar(Screen *screen, void *menu, MenuItem *item) {
    BarData *d;
    s16 width;

    item->widget->depth = 16000;
    d = item->widget->data;
    width = screen->layout->barWidth - 1;
    d->width = width;
    d->fill = width - screen->audio->sfxVolume * width / 16383;
    Tween_InitFadeIn(d, 4, 0);
    d->state = 0;
}

void AudioMenu_InitMusicBar(Screen *screen, void *menu, MenuItem *item) {
    BarData *d;
    s16 width;

    item->widget->depth = 16000;
    d = item->widget->data;
    width = screen->layout->barWidth - 1;
    d->width = width;
    d->fill = width - screen->audio->musicVolume * width / 32767;
    Tween_InitFadeIn(d, 4, 0);
    d->state = 0;
}
