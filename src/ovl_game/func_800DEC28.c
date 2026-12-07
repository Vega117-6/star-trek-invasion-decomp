#include "common.h"

typedef struct { s32 x,y,z,pad; } Vec;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Mat;
typedef struct { s16 x,y,z,pad; } SVec;
typedef struct { u8 pad[0x14]; Vec pos; u8 pad24[0x10C-0x24]; Mat mat; } Obj;
typedef struct { Obj *p; } ObjBox;
typedef struct { s32 v; } IntBox;
typedef struct { u32 tag; u8 r,g,b,code; s16 x,y; u16 uv,clut,w,h; } Spr;
extern s32 D_8011E124,D_8011E128,D_8011E170,D_8011E11C,D_8011E120;
extern s16 D_8011C36C,D_80058DCE,D_8011E162,D_8011E14C,D_8011E14E,D_8011E150,D_8011E17C,D_8011E146;
extern s16 D_8011E17E[];
extern s32 D_80056984,D_80056968,D_80056964,D_8011E110;
extern s32 D_80115EE4[];
extern ObjBox D_8011E16C,D_8011E168;
extern u8 *D_80058C98;
extern Mat D_8011E1AC;
extern s32 D_8006CD50[6];
extern SVec D_8006CD68;
extern u8 *D_80056B18;
extern s32 *D_80056B1C;
typedef struct { u16 v; } ShortBox;
extern ShortBox D_8011E140,D_8011E142,D_8011E108,D_8011E10A,D_8011E138;
extern IntBox D_8011E118;
extern s32 D_8011E114,D_800569B0;
void Math_CopyVector(void *,void *);
void Math_CopyMatrixRot(void *,void *);
void Math_RotateMatrixYXZ(void *,s32,s32,s32);
void ApplyMatrix(void *,void *,void *);
void Obj_DrawModel(void *);
void Model_DrawAt(s32,void *,void *,s32,s32,s32,s32);
void Proj_DrawModelShots(void);
void SetSprt(void *);
void AddPrim(void *,void *);
void SetDrawMode(void *,s32,s32,s32,s32);
void Hud_Draw(void);
void func_800DEC28(Obj *ship) {
    Mat base;
    Vec v;
    s32 table[6];
    SVec sv;
    Vec pos;
    Mat rot;
    u32 color;
    s32 yaw = D_8011E124 >> 8;
    s32 adjust = D_8011E170 >> 8;
    s32 pitch;
    s32 draw;
    s32 drawMode;
    u16 uv;
    u8 code;
    s32 scale;
    Spr *spr;
    u8 *mode;
    __builtin_memcpy(table,D_8006CD50,24);
    sv = D_8006CD68;
    if (adjust > 24) adjust = 24;
    else if (adjust < -24) adjust = -24;
    yaw += adjust;
    pitch = D_8011E128 >> 8;
    Math_CopyVector(&ship->pos,&pos);
    Math_CopyMatrixRot(&ship->mat,&rot);
    Math_RotateMatrixYXZ(&rot,yaw,pitch,0);
    if (!D_8011C36C && !D_80058DCE) {
        Math_CopyMatrixRot(&ship->mat,D_80058C98+0x58);
        Math_RotateMatrixYXZ(D_80058C98+0x58,D_8011E11C>>8,D_8011E120>>8,0);
        D_80056984=1;
        D_80056968=10;
        D_80056964=D_80115EE4[0];
        sv.z=table[D_8011E162];
        ApplyMatrix(&rot,&sv,&v);
        v.x+=pos.x; v.y+=pos.y; v.z+=pos.z;
        D_8011E16C.p->pos.x=v.x;
        D_8011E16C.p->pos.y=v.y;
        D_8011E16C.p->pos.z=v.z;
        D_8011E16C.p->mat=rot;
        Obj_DrawModel(D_8011E16C.p);
        D_80056984=0;
        D_80056968=9;
        D_80056984=1;
        D_80056964=D_80115EE4[0];
        v.x=pos.x; v.y=pos.y; v.z=pos.z;
        Model_DrawAt(D_8011E14C,&v,&rot,0,0,0,1);
        D_80056984=0; D_80056968=0;
        draw=1;
        if (D_8011E17C) {
            --D_8011E17C;
            if (D_8011E17C < 30) {
                scale=D_8011E17C*500/30;
                v.x=-((*(s16 *)(D_80058C98+0x5C)*scale)>>12);
                v.y=-((*(s16 *)(D_80058C98+0x62)*scale)>>12);
                v.z=-((*(s16 *)(D_80058C98+0x68)*scale)>>12);
                v.x+=pos.x; v.y+=pos.y; v.z+=pos.z;
            } else draw=0;
        } else { v.x=pos.x; v.y=pos.y; v.z=pos.z; }
        if (draw) {
            D_80056964=D_80115EE4[0];
            Model_DrawAt(D_8011E14E,&v,&rot,0,0,0,1);
        }
        draw=1;
        if (D_8011E17E[0]) {
            --D_8011E17E[0];
            if (D_8011E17E[0] < 30) {
                scale=D_8011E17E[0]*500/30;
                v.x=-((*(s16 *)(D_80058C98+0x5C)*scale)>>12);
                v.y=-((*(s16 *)(D_80058C98+0x62)*scale)>>12);
                v.z=-((*(s16 *)(D_80058C98+0x68)*scale)>>12);
                v.x+=pos.x; v.y+=pos.y; v.z+=pos.z;
            } else draw=0;
        } else { v.x=pos.x; v.y=pos.y; v.z=pos.z; }
        if (draw) {
            D_80056964=D_80115EE4[0];
            Model_DrawAt(D_8011E150,&v,&rot,0,0,0,1);
        }
        Math_CopyMatrixRot(&rot,&D_8011E1AC);
        Math_CopyMatrixRot(&ship->mat,&base);
        Math_RotateMatrixYXZ(&base,yaw,0,0);
        D_80056964=D_80115EE4[0];
        D_8011E168.p->pos.x=pos.x;
        D_8011E168.p->pos.y=pos.y;
        D_8011E168.p->pos.z=pos.z;
        D_80056968=8;
        D_8011E168.p->mat=base;
        Obj_DrawModel(D_8011E168.p);
        D_80056968=0;
        D_80115EE4[0]=0;
        if (D_8011E110<50400) {
            D_80056964=0; D_80056968=270; D_80056984=1;
            Model_DrawAt(D_8011E146,&pos,&ship->mat,0,0,0,1);
            D_80056968=0; D_80056984=0;
        }
        Proj_DrawModelShots();
        spr=(Spr *)D_80056B18;
        D_80056B18+=20;
        SetSprt(spr);
        spr->x=D_8011E108.v-(D_8011E140.v>>1);
        spr->y=D_8011E10A.v-(D_8011E142.v>>1);
        spr->w=D_8011E140.v; spr->h=D_8011E142.v;
        spr->clut=D_8011E118.v;
        uv=D_8011E138.v;
        color=0x66FA6464;
        *(u32 *)&spr->r=*(u32 *)(u8 *)&color;
        code=spr->code | 2;
        *(volatile u16 *)&spr->uv=uv;
        spr->code=code;
        AddPrim(D_80056B1C,spr);
        mode=D_80056B18;
        drawMode=D_8011E114;
        SetDrawMode(mode,0,D_800569B0,drawMode,0);
        AddPrim(D_80056B1C,mode);
        mode+=12;
        D_80056B18=mode;
        Hud_Draw();
    }
}
