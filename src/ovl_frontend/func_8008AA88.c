#include "common.h"
/** StarMap_DrawBackground @ 0x8008AA88 (FRONTEND.OVL) [confirmed]
 * Read: MulMatrix0 between the camera 0x8005B400 and the received matrix, clears the translation,
 * SetRotMatrix/SetTransMatrix and Fx_DrawStarfield on OT +0x3064 (the map's starfield background); called from
 * MissionSelect_Update.
 */

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Mat;
s32 MulMatrix0(Mat *, Mat *, Mat *);
void SetRotMatrix(Mat *);
void SetTransMatrix(Mat *);
void Fx_DrawStarfield(s32, s32, s32);
extern s32 D_80056A98;
extern s32 D_80056B1C;
extern s32 D_80056BE0;
extern Mat D_8005B400;
extern s32 D_8005B414;
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s32 D_80066DC8[];
void StarMap_DrawBackground(Mat *arg0) {
    Mat rot;
    s32 *p;
    s32 i;
    s32 v;
    MulMatrix0(&D_8005B400, arg0, &rot);
    D_8005B414 = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(&rot);
    SetTransMatrix(&D_8005B400);
    p = D_80066DC8;
    v = -1;
    for (i = 0x3F; i >= 0; i--) {
        *p++ = v;
    }
    Fx_DrawStarfield(D_80056BE0, D_80056B1C + 0x3064, D_80056A98);
}
