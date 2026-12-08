#include "common.h"
/** Nebula_LoadFrames @ 0x8002F44C (SLUS_009.24) [confirmed]
 * Stream string \NEBULA\%s%d.TGA: loads N TGAs (0x8005FA28 = N, delay 0x8005FA2C/2E) in blocks of 0x14A0 with
 * Nebula_LoadColors. Called from GAME 0x800A177C.
 */

s32 Mem_Alloc(s32);
void Mem_Free(s32);
void Nebula_BuildSphere(void);
void Nebula_LoadColors(s32, s32);
s32 Res_FindByName(char *);
s32 Res_Load(s32, s32, s32);
s32 sprintf(char *, char *, s32, s32);
extern char D_80017ED4[];
extern s32 D_8005D900;
extern s32 D_8005FA24;
extern s16 D_8005FA28;
extern s16 D_8005FA2A;
extern s16 D_8005FA2C;
extern s16 D_8005FA2E;
extern s16 D_8005FA4A;

void Nebula_LoadFrames(s32 arg0, s16 arg1, s16 arg2) {
    char sp10[32];
    s32 unused[26];
    s32 temp_v0;
    s32 var_s1;
    s32 var_s2;

    D_8005FA2A = 0;
    D_8005FA28 = arg1;
    D_8005FA2E = arg2;
    D_8005FA2C = arg2;
    D_8005FA4A = 0;
    D_8005D900 = 0;
    Nebula_BuildSphere();
    var_s2 = Mem_Alloc(D_8005FA28 * 0x14A0);
    D_8005FA24 = var_s2;
    var_s1 = 0;
    if (D_8005FA28 > 0) {
        do {
            sprintf(sp10, D_80017ED4, arg0, var_s1);
            temp_v0 = Res_Load(Res_FindByName(sp10), 0, 0);
            Nebula_LoadColors(temp_v0, var_s2);
            Mem_Free(temp_v0);
            var_s1 += 1;
            var_s2 += 0x14A0;
        } while (var_s1 < D_8005FA28);
    }
}
