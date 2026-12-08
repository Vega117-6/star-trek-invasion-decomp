#include "common.h"
/** Beam_UpdateAll @ 0x800EC624 (GAME.OVL) [confirmed]
 * Beam_UpdateEndpoints only if 80058DCC==0 or 80118884!=0 (flag set by Beam_Alloc), then UpdateHeldBeams(type
 * 2), UpdateBolts(3), UpdateShipBeams(4), UpdatePressorBeams(1), Beam_DrawFlares and Beam_FlushDeadList; called
 * from Game_Main.
 */

extern void Beam_UpdateEndpoints(void);
extern void Beam_UpdateHeldBeams(s32);
extern void Beam_UpdateBolts(s32);
extern void Beam_UpdateShipBeams(s32);
extern void Beam_UpdatePressorBeams(s32);
extern void Beam_DrawFlares(s32);
extern void Beam_FlushDeadList(void);
extern void SetRotMatrix(void *);
extern void SetTransMatrix(void *);
extern s16 D_80058DCA;
extern s16 D_80058DCC;
extern s16 D_8005BF74;
extern s32 D_80118884;
extern s32 D_8011E464;
extern s32 D_8011E518;
extern s32 D_8011E51C;
extern s32 D_8011E520;
extern s32 D_8011E524;
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s32 D_8005B414[];

void Beam_UpdateAll(void) {
    s32 *mtx;
    s32 *tr;

    if (D_80058DCA == 2 && D_8005BF74 == 1) {
        D_80118884 = D_8005BF74;
    }
    if (D_80058DCC == 0 || D_80118884 != 0) {
        Beam_UpdateEndpoints();
    }
    tr = D_8005B414;
    mtx = tr - 5;
    *tr = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    if (D_8011E51C != 0) {
        Beam_UpdateHeldBeams(D_8011E51C);
    }
    if (D_8011E520 != 0) {
        Beam_UpdateBolts(D_8011E520);
    }
    if (D_8011E524 != 0) {
        Beam_UpdateShipBeams(D_8011E524);
    }
    if (D_8011E518 != 0) {
        Beam_UpdatePressorBeams(D_8011E518);
    }
    if (D_8011E464 != 0) {
        Beam_DrawFlares(D_8011E464);
    }
    Beam_FlushDeadList();
}
