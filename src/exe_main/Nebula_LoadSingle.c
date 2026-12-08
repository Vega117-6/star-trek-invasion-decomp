#include "common.h"
/** Nebula_LoadSingle @ 0x8002E4A4 (SLUS_009.24) [confirmed]
 * Verified: frames 0x8005FA28=1, index/counters 0x8005FA2A/2C/2E=0, 0x8005FA4A=0 (not blended), 0x8005D900=0;
 * Nebula_BuildSphere; Mem_Alloc(1*0x14A0) into 0x8005FA24; Res_Load(id,0,0); Nebula_LoadColors(file,buffer);
 * Mem_Free of the file. 0x14A0 = 0x1080 (33x32 colours, 4 bytes each) + 0x400 (quad flags) + 0x20 unexplained
 * bytes (hypothesis: margin). No caller in the decompile (probably called from a script/table).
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

s32 Mem_Alloc(s32);                                 /* extern */
M2C_UNK Mem_Free(s32);                              /* extern */
M2C_UNK Nebula_BuildSphere();                       /* extern */
M2C_UNK Nebula_LoadColors(s32, s32);                /* extern */
s32 Res_Load(s32, M2C_UNK, M2C_UNK);                /* extern */
extern s32 D_8005D900;
extern s32 D_8005FA24;
extern s16 D_8005FA28;
extern s16 D_8005FA2A;
extern s16 D_8005FA2C;
extern s16 D_8005FA2E;
extern s16 D_8005FA4A;

void Nebula_LoadSingle(s32 arg0) {
    s32 temp_v0;

    D_8005FA2A = 0;
    D_8005FA28 = 1;
    D_8005FA2E = 0;
    D_8005FA2C = 0;
    D_8005FA4A = 0;
    D_8005D900 = 0;
    Nebula_BuildSphere();
    D_8005FA24 = Mem_Alloc(D_8005FA28 * 0x14A0);
    temp_v0 = Res_Load(arg0 & 0xFFFF, 0, 0);
    Nebula_LoadColors(temp_v0, D_8005FA24);
    Mem_Free(temp_v0);
}
