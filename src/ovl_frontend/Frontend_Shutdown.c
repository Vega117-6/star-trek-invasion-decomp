#include "common.h"
/** Frontend_Shutdown @ 0x800772B8 (FRONTEND.OVL) [confirmed]
 * Frees all loaded widgets (flag bit0), Mem_Free(ctx+8), calls Settings_StoreToGlobals and 0x80042A18 (voice
 * volume)
 */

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

M2C_UNK Gfx_FreeFontAtlas();                        /* extern */
M2C_UNK Gfx_FreePrimBuffers();                      /* extern */
M2C_UNK Mem_Free(s32);                              /* extern */
M2C_UNK MissionSelect_Free();                       /* extern */
M2C_UNK Movie_SetAudioVolume(u16);                  /* extern */
M2C_UNK Settings_StoreToGlobals(void *);            /* extern */
M2C_UNK Vram_Reset();                               /* extern */
extern s32 D_800569F0;

typedef struct { u16 flags; u8 pad[0xE]; } Widget;
void Widget_Unload(Widget *);
void Frontend_Shutdown(void *arg0) {
    s32 unused[64];
    Widget *w;
    Widget *end;

    w = M2C_FIELD(arg0, Widget **, 4);
    end = w + 510;
    while (w != end) {
        if (w->flags & 1) {
            Widget_Unload(w);
        }
        w++;
    }
    Mem_Free(M2C_FIELD(arg0, s32 *, 8));
    Vram_Reset();
    Gfx_FreePrimBuffers();
    Gfx_FreeFontAtlas();
    D_800569F0 = 1;
    MissionSelect_Free();
    Settings_StoreToGlobals(arg0);
    Movie_SetAudioVolume(M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u16 *, 0xE));
}
