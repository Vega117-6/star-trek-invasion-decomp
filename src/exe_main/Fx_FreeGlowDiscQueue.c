#include "common.h"
/** Fx_FreeGlowDiscQueue @ 0x80033854 (SLUS_009.24) [confirmed]
 * Verified: Mem_Free(0x80056B80). Called from Game_Main. Renamed together with Fx_AllocSprites (a disc queue,
 * not sprites).
 */

typedef struct { s32 vx, vy, vz; } SVEC3;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

typedef struct {
    u8 pad0[0x14];
    SVEC3 pos;          /* 0x14 */
} Obj;

typedef struct {
    void *head;
    s32 count;
} ObjList;

typedef struct {
    s32 queue[5];       /* 0x00 */
    s32 cdHandle;       /* 0x14 */
    s16 count;          /* 0x18 */
    s16 writeIndex;     /* 0x1A */
    s16 readIndex;      /* 0x1C */
    s16 busy;           /* 0x1E */
} VoiceState;

void Mem_Free(void *p);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
void Fx_DrawGlowDiscList(void *list, s32 count, void *camPos, s32 viewport);
s32 Cd_ReadStatus(s32 handle);
void Cd_Cancel(s32 handle);
void Msg_Reset(void);
void Voice_Reset(void);
s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);

void *D_80056B80;
s32 D_80056B84;
extern u8 *g_CurrentCamera;
extern s32 D_8005B414;
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s16 D_8005C370;
extern ObjList D_80065F4C[];
extern VoiceState D_80066608;

void Fx_FreeGlowDiscQueue(void) {
    Mem_Free(D_80056B80);
}

void Fx_DrawGlowDiscQueue(void);

void Voice_Queue(s32 id);

void Voice_Stop(s32 resetMessages, s32 force);

s32 Obj_GetDistance(Obj *a, Obj *b);

void *Obj_GetListHead(u32 kind);
