/** Borg_DrawInterior @ 0x800D5514 (GAME.OVL) [confirmed]
 * From Game_Main if DAT_80058de4!=0 and state != 9: saves light/color matrices, animates the lights and draws
 * according to 80117144+0x678 (state 2 doors of the two tubes with Model_DrawNode, state 1 three nodes, states
 * 3-5 BorgTube_DrawVisibleNodes on 8011de08, 6-8 on 8011dd58), BorgTube_UpdateDoors, restores the matrices.
 */
#include "common.h"

typedef struct Vec3l Vec3l;
typedef struct Matrix Matrix;
typedef struct TubeNode TubeNode;
typedef struct Tube Tube;
typedef struct ModelDef ModelDef;
typedef struct BorgObj BorgObj;
typedef struct GameState GameState;
typedef struct Camera Camera;

struct Vec3l {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
};

struct Matrix {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
};

struct TubeNode {
    u16 flags;
    u8 pad02[0x1A];
};

struct Tube {
    u8 pad00[0xC];
    TubeNode *nodes;
};

struct ModelDef {
    u8 pad00[0x18];
    u8 *nodes;
    u8 pad1C[0x48];
};

struct BorgObj {
    u8 pad00[0x14];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xEC];
    Matrix rot;
    u8 pad12C[0x34];
    s16 modelIndex;
};

struct GameState {
    u8 pad000[0x5BC];
    BorgObj *borgA;
    BorgObj *borgB;
    BorgObj *borgC;
    u8 pad5C8[0xC];
    s32 facing;
    u8 pad5D8[0xA0];
    s32 state;
};

struct Camera {
    u8 pad00[0x14];
    s32 x;
    s32 y;
    s32 z;
};

extern s16 D_80058DE4;
extern GameState *D_80117144;
extern Matrix D_8011DDB8;
extern Matrix D_8011DDD8;
extern Matrix D_8005B450;
extern ModelDef D_8005C9B0[];
extern Tube D_8011DE08;
extern Tube D_8011DD58;
extern s32 D_80056AF8;
extern Camera *D_80115ED4;

extern void ReadLightMatrix(Matrix *m);
extern void ReadColorMatrix(Matrix *m);
extern void SetLightMatrix(Matrix *m);
extern void SetColorMatrix(Matrix *m);
extern void Math_CopyMatrixRot(Matrix *src, Matrix *dst);
extern void Borg_AnimateInteriorLights(void);
extern void BorgTube_GetNodeDoorOffset(Tube *tube, s32 index, Vec3l *out);
extern s32 BorgTube_GetNodeDoorFlags(Tube *tube, s32 index);
extern void Model_DrawNode(BorgObj *obj, u8 *node, Vec3l *pos, s32 flag, s32 a4, s32 a5);
extern void ApplyTransposeMatrixLV(Matrix *m, Vec3l *in, Vec3l *out);
extern void BorgTube_DrawVisibleNodes(Tube *tube);
extern void BorgTube_UpdateDoors(Tube *tube);

void Borg_DrawInterior(void) {
    Vec3l pos;
    Matrix saved;
    ModelDef *def;
    u8 *nodePtr;
    s32 i;
    s32 node;
    s32 count;

    if (D_80058DE4 != 0 && D_80117144->state != 9) {
        ReadLightMatrix(&D_8011DDB8);
        ReadColorMatrix(&D_8011DDD8);
        Math_CopyMatrixRot(&D_8005B450, &saved);
        Borg_AnimateInteriorLights();
        def = &D_8005C9B0[D_80117144->borgA->modelIndex];
        if (D_80117144->state == 2) {
            for (i = 0; i < 4; i++) {
                D_80056AF8 = 0x1068;
                node = 0x6C - i;
                nodePtr = def->nodes + node * 48;
                if (D_8011DE08.nodes[node].flags & 0x10) {
                    BorgTube_GetNodeDoorOffset(&D_8011DE08, node, &pos);
                    if (BorgTube_GetNodeDoorFlags(&D_8011DE08, node) & 1) {
                        i = 200;
                    }
                } else {
                    pos.x = 0;
                    pos.y = 0;
                    pos.z = 0;
                }
                Model_DrawNode(D_80117144->borgA, nodePtr, &pos, 1, 0, 0);
            }
            def = &D_8005C9B0[D_80117144->borgB->modelIndex];
            count = 4;
            if (BorgTube_GetNodeDoorFlags(&D_8011DD58, 0) & 1) {
                count = 2;
            }
            for (i = 0; i < count; i++) {
                D_80056AF8 = 0x1068;
                nodePtr = def->nodes + i * 48;
                if (D_8011DD58.nodes[i].flags & 0x10) {
                    BorgTube_GetNodeDoorOffset(&D_8011DD58, i, &pos);
                } else {
                    pos.x = 0;
                    pos.y = 0;
                    pos.z = 0;
                }
                Model_DrawNode(D_80117144->borgB, nodePtr, &pos, 1, 0, 0);
            }
        } else if (D_80117144->state == 1) {
            pos.x = D_80115ED4->x - D_80117144->borgC->x;
            pos.y = D_80115ED4->y - D_80117144->borgC->y;
            pos.z = D_80115ED4->z - D_80117144->borgC->z;
            ApplyTransposeMatrixLV(&D_80117144->borgC->rot, &pos, &pos);
            if (D_80117144->facing == 0) {
                pos.z = -pos.z;
            }
            if (pos.z <= 0) {
                def = &D_8005C9B0[D_80117144->borgA->modelIndex];
                pos.x = 0;
                pos.y = 0;
                pos.z = 0;
                for (i = 0; i < 3; i++) {
                    nodePtr = def->nodes + i * 48;
                    D_80056AF8 = 0x1068;
                    Model_DrawNode(D_80117144->borgA, nodePtr, &pos, 0, 0, 0);
                }
            } else {
                def = &D_8005C9B0[D_80117144->borgB->modelIndex];
                pos.x = 0;
                pos.y = 0;
                pos.z = 0;
                for (i = 0; i < 3; i++) {
                    D_80056AF8 = 0x1068;
                    nodePtr = def->nodes + (0x30 - i) * 48;
                    Model_DrawNode(D_80117144->borgB, nodePtr, &pos, 0, 0, 1);
                }
            }
        } else if (D_80117144->state == 3) {
            BorgTube_DrawVisibleNodes(&D_8011DE08);
        } else if (D_80117144->state == 4) {
            BorgTube_DrawVisibleNodes(&D_8011DE08);
        } else if (D_80117144->state == 5) {
            BorgTube_DrawVisibleNodes(&D_8011DE08);
        } else if (D_80117144->state == 6) {
            goto drawB;
        } else if (D_80117144->state == 7) {
            goto drawB;
        } else if (D_80117144->state == 8) {
drawB:
            BorgTube_DrawVisibleNodes(&D_8011DD58);
        }
        BorgTube_UpdateDoors(&D_8011DE08);
        BorgTube_UpdateDoors(&D_8011DD58);
        SetLightMatrix(&D_8011DDB8);
        SetColorMatrix(&D_8011DDD8);
        Math_CopyMatrixRot(&saved, &D_8005B450);
    }
}
