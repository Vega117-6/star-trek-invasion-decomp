/** AudioMenu_InitVoiceBar @ 0x8007B1FC (FRONTEND.OVL) [confirmed]
 * Init of widget 97: like 0x8007B0C4 but with options+0x0E (voice volume) / 0x7FFF.
 */
#include "common.h"

/* Initializes the voice volume bar: max background, max index and fade */
typedef struct VoiceSet {
    u8 unk00[0x33A];
    u16 count;              /* 0x33A */
} VoiceSet;

typedef struct VoiceSrc {
    u8 unk00[0xE];
    u16 level;              /* 0x0E */
} VoiceSrc;

typedef struct VoiceOwner {
    u8 unk00[8];
    VoiceSet *set;          /* 0x08 */
    u8 unk0C[4];
    VoiceSrc *src;          /* 0x10 */
} VoiceOwner;

typedef struct VoiceFill {
    u8 unk00[4];
    s32 flag04;             /* 0x04 */
    u8 unk08[0x14];
    s16 fadeTarget;         /* 0x1C */
    s16 maxIndex;           /* 0x1E */
} VoiceFill;

typedef struct VoiceWidget {
    u8 unk00[6];
    s16 maxLevel;           /* 0x06 */
    u8 unk08[8];
    VoiceFill *fill;        /* 0x10 */
} VoiceWidget;

typedef struct VoiceRef {
    u8 unk00[0xC];
    VoiceWidget *widget;    /* 0x0C */
} VoiceRef;

extern void Tween_InitFadeIn(void *, s32, s32);

void AudioMenu_InitVoiceBar(VoiceOwner *owner, s32 arg1, VoiceRef *ref) {
    VoiceFill *fill;
    s16 maxIndex;
    u16 level;

    ref->widget->maxLevel = 0x3E80;
    maxIndex = (s16) (owner->set->count - 1);
    fill = ref->widget->fill;
    fill->maxIndex = maxIndex;
    level = owner->src->level;
    fill->fadeTarget = (s16) (maxIndex - ((level * maxIndex) / 32767));
    Tween_InitFadeIn(fill, 4, 0);
    fill->flag04 = 0;
}
