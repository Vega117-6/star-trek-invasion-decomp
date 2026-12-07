#include "common.h"

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } FM;
typedef struct { s32 x,y,z,pad; } FV;
typedef struct { s32 n; void *p; } FL;
typedef struct { FL *list; s16 pad; s16 n; } FG;
typedef struct { s32 x,y; FG *g; } FI;
typedef struct { char pad[8]; FV pos; char rest[0x14]; FL *list; char end[0xC]; } FN;
typedef struct { char pad[16]; s16 count; s16 pad2; FN *nodes; char end[76]; } FD;
extern s16 D_80058DCC, D_8011E164, D_8011C36C, D_80058E0C, D_80058DCE;
extern char D_8005BF2C[];
extern FM D_8005B400, D_8005B450;
extern s32 D_8005B414[], D_8005B418, D_8005B41C;
extern s16 D_8005C484[];
extern s16 D_8011B7F8[],D_8011B7FA,D_8011B7FC,D_8011B7FE;
extern void *D_8011BFC0[], *D_8011BFC4;
extern s32 D_8005695C, D_800697A4;
extern struct FQ { void *p; s32 pad[6]; } D_800697C8[];
extern char *D_80058C98;
extern void *D_80056AE8,*D_80056AEC;
extern FD D_8005C9B0[];
extern s32 D_80056994,D_800569BC,D_80056AF4,D_8005697C,D_80056968,D_80056964;
extern s32 D_80115F78,D_80115F7C,D_80115F80,D_80115F84;
extern void MulMatrix0(), ApplyMatrixLV(), SetLightMatrix(), SetGeomScreen(), SetRotMatrix(), SetTransMatrix();
extern s32 Math_RandRange();
extern void Fx_AddScreenFlash(), Gte_TransformVertices(), Gte_TransformVerticesWaveXYZ();
extern void Model_DrawListFT3(),Model_DrawListFT4(),Model_DrawListGT3(),Model_DrawListGT4();
extern void Fx_DrawVortexRings(),Math_LookAtMatrix(),Math_RotateMatrixYXZ(),Model_DrawAt();
typedef struct { char pad[0x10e]; s16 a; char p2[4]; s16 b; char p3[4]; s16 c; } ObjRot;
#define H(p,o) (*(s16 *)((char *)(p)+(o)))
#define U(p,o) (*(u16 *)((char *)(p)+(o)))
#define W(p,o) (*(s32 *)((char *)(p)+(o)))
#define P(p,o) (*(void **)((char *)(p)+(o)))
void func_8008F6C8(char *obj) {
    FM mat,light;
    FV trans,pos,dir;
    FM scaled;
    FD *data;
    s32 i,j;
    FN *node;
    FL *list;
    FI *item;
    char *fx;
    s32 r;
    s32 active;
    s32 screen;
    s32 flash;
    s32 x,y,z;
    void *tex;
    s32 seed;
    char *owner;

    if (W(D_8005BF2C,D_80058DCC*448)==0 || D_8011E164) {
    } else if (!D_8011C36C) return;
    MulMatrix0(&D_8005B400,obj+0x10c,&mat);
    ApplyMatrixLV(&D_8005B400,obj+0x14,&trans);
    MulMatrix0(&D_8005B450,obj+0x10c,&light);
    SetLightMatrix(&light);
    fx=obj+0x54;
    if (H(obj,0x82)==16 && !D_80058E0C) {
        H(obj,0x94)++;
        if(H(obj,0x94)>=1024) H(obj,0x94)=0;
        seed=D_8005695C;
        tex=P(obj,0x8c);
        tex=(char *)tex+H(obj,0x94)*32;
        D_8011B7F8[0]=U(obj,0x90);
        D_8011B7FA=U(obj,0x92);
        D_8011B7FC=r=16;
        *(volatile s16 *)&D_8011B7FE=1;
        *(void *volatile *)D_8011BFC0=D_8011B7F8;
        *(void *volatile *)&D_8011BFC4=tex;
        { s32 idx=D_800697A4;
        seed=D_8005695C=(-seed>>3)^(seed<<5);
        P(D_800697C8,idx*28)=D_8011BFC0; }
        if ((seed&127)==2) {
            flash=Math_RandRange(130,210);
            Fx_AddScreenFlash(flash,flash,flash>>1);
        }
    }
    r=H(D_80058C98,0xac)*W(fx,0);
    active=H(obj,0x160);
    D_80056AE8=(void *)0x1f8002a8;
    D_80056AEC=(void *)0x1f800000;
    data=&D_8005C9B0[active];
    SetGeomScreen(r>>12);
    node=data->nodes;
    for(i=0;i<data->count;i++,node++) {
        ApplyMatrixLV(&mat,&node->pos,D_8005B414);
        D_8005B414[0]+=trans.x;
        D_8005B418+=trans.y;
        D_8005B41C+=trans.z;
        SetRotMatrix(&mat);
        SetTransMatrix((char *)D_8005B414-20);
        list=node->list;
        item=list->p;
        for(j=0;j<list->n;j++,item++) {
            if ((u32)(U(fx,0x2e)-16)>=2 || D_80058DCE || D_80058E0C) {
                Gte_TransformVertices(P(item->g->list,0),D_80056AEC,D_80056AE8,item->g->n);
            } else {
                void *verts=P(item->g->list,0);
                s32 count=item->g->n;
                D_80056994=15;
                D_80056AF4=D_800569BC<<5;
                Gte_TransformVerticesWaveXYZ(verts,D_80056AEC,D_80056AE8,count);
                D_80056994=0;
            }
            owner=P(obj,0);
            { s32 ownerflag=H(owner,0xc0);
            D_8005697C=1;
            D_80056968=0x9bc;
            if (ownerflag) {
                D_80056964=H(owner,0xc2)+(H(owner,0xc4)<<8)+(H(owner,0xc6)<<16);
            } else if(H(fx,0x68)) {
                D_80056964=D_8005C484[0]+(D_8005C484[1]<<8)+(D_8005C484[2]<<16);
            } else D_80056964=0x808080;
            }
            Model_DrawListFT3(item->g->list);
            Model_DrawListFT4(item->g->list);
            Model_DrawListGT3(item->g->list);
            Model_DrawListGT4(item->g->list);
            D_8005697C=0;
            D_80056968=0;
            D_80056964=0;
        }
    }
    Fx_DrawVortexRings(obj);
    SetGeomScreen(H(D_80058C98,0xa8));
    screen=W(fx,0x34);
    if(screen) {
        pos.x=W(obj,0x14); pos.y=W(obj,0x18); pos.z=W(obj,0x1c);
        dir.x=-((ObjRot *)obj)->a; dir.y=-((ObjRot *)obj)->b; dir.z=-((ObjRot *)obj)->c;
        D_80056964=screen;

        D_80056968=0x9b7;
        Math_LookAtMatrix(&pos,&dir,&mat);
        x=mat.m[0][2]*D_80115F78;
        y=mat.m[1][2]*D_80115F78;
        { char *cam=D_80058C98; s32 m22=mat.m[2][2]; s32 cx; do { } while (0); cx=W(cam,8);

        trans.x=cx+(x>>12);
        trans.y=W(cam,12)+(y>>12);
        trans.z=W(cam,16)+((m22*D_80115F78)>>12); }
        W(fx,0x1c)+=H(fx,0x28); W(fx,0x20)+=H(fx,0x2a); W(fx,0x24)+=H(fx,0x2c);
        scaled.m[0][0]=(H(obj,0x10c)*D_80115F7C)>>8;
        scaled.m[1][0]=(H(obj,0x112)*D_80115F7C)>>8;
        scaled.m[2][0]=(H(obj,0x118)*D_80115F7C)>>8;
        scaled.m[0][1]=(H(obj,0x10e)*D_80115F80)>>8;
        scaled.m[1][1]=(H(obj,0x114)*D_80115F80)>>8;
        scaled.m[2][1]=(H(obj,0x11a)*D_80115F80)>>8;
        scaled.m[0][2]=(H(obj,0x110)*D_80115F84)>>8;
        scaled.m[1][2]=(H(obj,0x116)*D_80115F84)>>8;
        scaled.m[2][2]=(H(obj,0x11c)*D_80115F84)>>8;
        Math_RotateMatrixYXZ(&scaled,W(fx,0x1c)>>8,W(fx,0x20)>>8,W(fx,0x24)>>8);
        Model_DrawAt(H(fx,0x1a),&trans,&scaled,3,0,1,0);
        D_80056968=0;
    }
    if(W(fx,0x30)) {
        s32 model=H(fx,0x18); owner=D_80058C98+8;
        D_80056964=W(fx,0x30);
        D_80056968=0x9bc;
        Model_DrawAt(model,owner,obj+0x10c,0,0,1,1);
        D_80056968=0;
    }
}
