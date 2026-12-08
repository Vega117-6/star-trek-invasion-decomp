#include "common.h"
/** Ai_StartCloakAttack @ 0x80112838 (GAME.OVL) [confirmed]
 * Called by NamedObj_SetupHColA/B (names HCOLA/HCOLB): creates a controller object (Ai_UpdateCloakAttack) with
 * references to the ship and player (obj+0x54/0x58/0x5C), obj+0x104 |= 0x40C000, zeroes ext+0x172..0x176 and
 * counters 80121190..92.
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

void *Obj_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
extern M2C_UNK Ai_UpdateCloakAttack;
extern s8 D_80121190;
extern s8 D_80121191;
extern s8 D_80121192;
extern void *g_CurrentCamera;

void Ai_StartCloakAttack(void *arg0) {
    void *temp_v0;

    temp_v0 = Obj_Create(0, 0, 0, 0, 1);
    M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Ai_UpdateCloakAttack;
    M2C_FIELD(temp_v0, void **, 0x54) = arg0;
    M2C_FIELD(temp_v0, s8 *, 0x64) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x6A) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x6B) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x5C) = (s32) M2C_FIELD(*M2C_FIELD(g_CurrentCamera, void ***, 4), s32 *, 0x50);    M2C_FIELD(temp_v0, s32 *, 0x58) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x50);
    M2C_FIELD(temp_v0, s8 *, 0x70) = 0;
    M2C_FIELD(arg0, s32 *, 0x104) = (s32) (M2C_FIELD(arg0, s32 *, 0x104) | 0x40C000);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x172) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x174) = 0;
    {
        void *p = M2C_FIELD(arg0, void **, 0);
        D_80121192 = 0;
        D_80121191 = 0;
        D_80121190 = 0;
        M2C_FIELD(p, s16 *, 0x176) = 0;
    }
}
