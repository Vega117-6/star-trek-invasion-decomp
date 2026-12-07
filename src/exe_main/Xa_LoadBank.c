/** Xa_LoadBank @ 0x80041894 (SLUS_009.24) [confirmed]
 * Read: Res_Load of the .XAD table, saves it in 0x800699D0[id] and writes the .XAR sector into it
 * (Res_GetSector). main uses it for the four XA banks.
 */
#include "common.h"

typedef struct ResHandle {
    s32 sector;     /* 0x00 */
    u16 index;      /* 0x04 */
} ResHandle;

extern ResHandle *D_800699D0[];
extern ResHandle *Res_Load(s32 arg0, s32 arg1, s32 arg2);
extern s32 Res_GetSector(s32 arg0);

s32 Xa_LoadBank(s32 arg0, s32 arg1) {
    ResHandle *handle;

    handle = Res_Load(arg0, 0, 1);
    if (handle == NULL) {
        return 0;
    }
    D_800699D0[handle->index] = handle;
    handle->sector = Res_GetSector(arg1);
    return 1;
}
