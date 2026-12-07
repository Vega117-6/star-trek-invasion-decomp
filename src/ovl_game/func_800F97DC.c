/** Fx_CreateRift @ 0x800F97DC (GAME.OVL) [confirmed]
 * Called from Script_Cmd_CreateRift (800a3818, command 74, 8 args). param_5 = limit frame (arg4 in seconds *30
 * if >0), saved in g8011e8ee; if it is -0x29a it does not load the model, otherwise Trk_LoadByIndex(0x93,1) =
 * TRK\HQPLAN.TRK (index 147 in game/assets/index.csv). Creates the object with Ship_Create (not Obj_Create),
 * +0x40=Fx_DrawRift, +0x54/+0x58=param_6/7 (angles passed to Math_RotateMatrixYXZ in Fx_DrawRift: model
 * orientation), +0x60=+0x62=param_8*30 (interval between ray volleys, NOT the rift lifetime). Then
 * Fx_CreateWormhole(param_1,5,2,x,y,z,800,0) for the RIFTHOLE.TIM hole (type 5) and initializes g8011e8e4=0xb4,
 * e8e6=e8e8=0x118, e8f0..e900=0. Correction to the previous note: the *30 is not a duration.
 */
#include "common.h"

void *Ship_Create(s32, s32, s32, s32, s32);
s32 Trk_LoadByIndex(s32, s32);
void Fx_CreateWormhole(void *, s32, s32, s32, s32, s32, s32, s32);
extern s16 D_8011E8E4;
extern s16 D_8011E8E6;
extern s16 D_8011E8E8;
extern s16 D_8011E8EE;
extern s32 D_8011E8F0;
extern s32 D_8011E8F4;
extern s32 D_8011E8F8;
extern s16 D_8011E8FC;
extern s16 D_8011E8FE;
extern s16 D_8011E900;
extern u8 Fx_DrawRift[];

void Fx_CreateRift(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 model = 0;
    u8 *ship;
    s32 speed;

    if (arg4 != -0x29A) {
        model = Trk_LoadByIndex(0x93, 1);
    }
    ship = Ship_Create(model, 0, 0, 0, 1);
    *(void **)(ship + 0x40) = Fx_DrawRift;
    speed = arg7 * 0x1E;
    D_8011E8EE = arg4;
    *(s32 *)(ship + 0x54) = arg5;
    *(s32 *)(ship + 0x58) = arg6;
    *(s16 *)(ship + 0x62) = speed;
    *(s16 *)(ship + 0x60) = speed;
    Fx_CreateWormhole(arg0, 5, 2, arg1, arg2, arg3, 0x320, 0);
    D_8011E8E4 = 0xB4;
    D_8011E8E6 = 0x118;
    D_8011E8E8 = 0x118;
    D_8011E8F0 = 0;
    D_8011E8F4 = 0;
    D_8011E8F8 = 0;
    D_8011E8FC = 0;
    D_8011E8FE = 0;
    D_8011E900 = 0;
}
