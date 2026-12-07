/** Movie_StartStream @ 0x800905A4 (FRONTEND.OVL) [confirmed]
 * DecDCTReset, DMA end callback, StSetRing 0x80044100, StSetStream 0x80047550, CD volume 0x7FFF, 0x800447F8 and
 * Movie_StartCdRead
 */
#include "common.h"

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK CdMix(s32 *);                               /* extern */
M2C_UNK DecDCTReset(M2C_UNK);                       /* extern */
M2C_UNK DecDCToutCallback(M2C_UNK);                 /* extern */
M2C_UNK Movie_StartCdRead(s32);                     /* extern */
M2C_UNK Snd_SetCdVolume(M2C_UNK);                   /* extern */
M2C_UNK StSetRing(s32, M2C_UNK);                    /* extern */
M2C_UNK StSetStream(s32, s32, M2C_UNK, M2C_UNK, s32); /* extern */
extern s32 D_800AFB28;
extern void *D_800AFBA8;

void Movie_StartStream(s32 arg0, M2C_UNK arg1) {
    s32 sp18;

    DecDCTReset(0);
    DecDCToutCallback(arg1);
    StSetRing(D_800AFB28, 0x20);
    StSetStream(M2C_FIELD(D_800AFBA8, s32 *, 0), M2C_FIELD(D_800AFBA8, s32 *, 0x14), -1, 0, 0);
    Snd_SetCdVolume(0x7FFF);
    sp18 = 0x7F007F;
    CdMix(&sp18);
    Movie_StartCdRead(arg0);
}
