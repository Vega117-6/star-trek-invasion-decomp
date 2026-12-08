#include "common.h"
/** Script_Cmd_SetCockpitView @ 0x800A36F4 (GAME.OVL) [confirmed]
 * Cmd 72, 1 arg: player view 0x8005bdb6+p*0x1c0 = a0 and 0x8011fd94 (read by 80076b7c and 80097200); a0=0 shows
 * the ship (+0x100 bit0 off, camera+0x98=1, Cam_SnapToTarget), otherwise hides it. 0 uses in the DSMs.
 */

typedef struct CockpitShip {
    u8 pad0[0x100];
    s32 flags;
} CockpitShip;

typedef struct CockpitCam {
    u8 pad0[4];
    CockpitShip *ship;
    u8 pad1[0x90];
    s16 snap;
} CockpitCam;

typedef struct ViewEntry {
    s16 view;
    u8 pad[0x1BE];
} ViewEntry;

extern CockpitCam *g_CurrentCamera;
extern s16 D_80058DCC;
extern ViewEntry D_8005BDB6[];
extern s8 D_8011FD94;
extern void Cam_SnapToTarget(CockpitCam *cam);

s32 Script_Cmd_SetCockpitView(s32 arg0, s32 *args) {
    s32 view;
    CockpitShip *ship;

    view = *args;
    ship = g_CurrentCamera->ship;
    *(s16 *)((u8 *)D_8005BDB6 + D_80058DCC * 0x1C0) = view;
    D_8011FD94 = view;
    if (view != 0) {
        g_CurrentCamera->snap = 0;
        *(s32 *)((u8 *)ship + 0x100) |= 1;
    } else {
        g_CurrentCamera->snap = 1;
        *(s32 *)((u8 *)ship + 0x100) &= ~1;
        Cam_SnapToTarget(*(CockpitCam * volatile *)&g_CurrentCamera);
    }
    return 1;
}
