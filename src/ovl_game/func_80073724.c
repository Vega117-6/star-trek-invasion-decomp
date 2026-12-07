/** Proj_UpdateHoming @ 0x80073724 (GAME.OVL) [confirmed]
 * Class 3 list (g8011a4a8): lifetime byte +0x8d (-1 every 2 frames, Proj_Kill at 0), target +0x74, turns
 * orientation +0x18 toward +0x74 (+0x94 offset in target space) with ratan2 and Math_ClampAbs(+0x89 angular
 * speed), advances along the Z column (shorts +0x1c,+0x22,+0x28) * u16 +0x8e (accelerates up to +0x90); if the
 * target is dead (+0xc==0 or +0xfc&0x10) unregisters it and goes straight; then draws the model (index +0x87 in
 * table g80116a2c) with glow Fx_DrawGlow*, colors +0x78/7c/80.
 */
#include "common.h"

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } HMat;
typedef struct { s32 x,y,z,pad; } HVec;
typedef struct { s16 x,y,z,pad; } HSVec;
typedef struct HTarget { u8 pad0[12]; s8 valid; u8 pad1[7]; s32 x,y,z; u8 pad2[0xDC]; u32 flags; u8 pad3[12]; HMat mat; } HTarget;
typedef struct { HTarget *target; s32 colA,colB,colC; u8 incX,incY,incZ,model,timer,turn,rotX,rotY,rotZ,fade; u16 speed,speedMax,pad; HVec aim; } Homing;
typedef struct HProj { u8 active; u8 pad1[15]; HTarget *owner; s32 pad14; HMat mat; u8 pad38[12]; s32 vx,vy,vz; s32 pad50[2]; u16 *trail; s32 pad5c; struct HProj *next; u8 pad64[16]; Homing h; } HProj;
typedef struct { s16 pad[4]; s16 disc,sprite; u8 other[12]; HSVec vertices[9]; } HModel;
extern s32 D_800569BC, D_8005695C;
extern s16 D_80058DCC,D_80058DCA;
extern s32 *D_80058C98;
extern HModel *D_80116AEC[];
extern s32 D_8005B400[];
extern s32 D_8005B414[],D_8005B418,D_8005B41C;
extern s32 D_1F800004[];
void Proj_Kill(HProj *);
void Proj_UnregisterIncoming(HProj *);
void ApplyMatrixLV(void *,void *,void *);
void ApplyTransposeMatrixLV(void *,void *,void *);
s32 ratan2(s32,s32);
s32 Math_ClampAbs(s32,s16);
void Math_RotateMatrixYXZ(void *,s32,s32,s32);
void Math_SetIdentityMatrix(void *);
void Trail_Register(void *,void *,void *);
void SetRotMatrix(void *);
void SetTransMatrix(void *);
s32 RotTransPers(void *,void *,void *,void *);
void ApplyMatrix(void *,void *,void *);
void Math_ShiftMatrixRot(void *,void *,s32);
void MulMatrix0(void *,void *,void *);
void Gte_TransformVertices(void *,void *,void *,s16);
void Fx_DrawGlowDisc(s32,s32,s32,s32,s32,s32,s32);
void Fx_DrawGlowSprite(void *,s32,s32,s32);
void Fx_DrawGlowStreak2D(void *,void *,s32,s32,s32,s32);
#define HC(out,c,f) { r=(c)&255; g=((c)&0xff00)>>8; b=((c)&0xff0000)>>16; r=(r*(f))>>5; g=(g*(f))>>5; b=(b*(f))>>5; out=r+(g<<8)+(b<<16); }
static __inline__ s32 HDetail(void) { return D_80058DCA!=1; }
void Proj_UpdateHoming(HProj *p) {
    HVec offset,view,delta;
    HSVec small;
    HMat shifted,combined;
    s16 xy[4];
    s16 rotation[12];
    s32 persp,flags;
    Homing *h;
    HModel *model;
    s32 yaw,pitch,shift,bits,depth;
    s32 colA,colB,colC;
    s32 size,width,i; s16 skip;
    s32 *vertex;
    void *camera;
    s32 r,g,b; u8 fade;
    for (;p;p=p->next) {
        if (!p->active) continue;
        p->h.fade -= D_800569BC & 1;
        h = &p->h;
        if (!h->fade) { Proj_Kill(p); continue; }
        if (!D_80058DCC) {
            h->rotX += h->incX;
            h->rotY += h->incY;
            h->rotZ += h->incZ;
            if (h->speed < h->speedMax) {
                h->speed += (D_800569BC & 1) ? 1 : 2;
            }
            if (h->target) {
                if (!h->target->valid || (h->target->flags & 16)) {
                    Proj_UnregisterIncoming(p);
                    h->target = 0;
                    h->fade = 90;
                    if (p->trail) p->trail[9] = 1;
                    p->vx = (p->mat.m[0][2] * h->speed)>>12;
                    p->vy = (p->mat.m[1][2] * h->speed)>>12;
                    p->vz = (p->mat.m[2][2] * h->speed)>>12;
                } else {
                    if (h->timer) h->timer--;
                    else {
                        ApplyMatrixLV(&h->target->mat,&h->aim,&offset);
                        delta.x = h->target->x + offset.x - p->mat.t[0];
                        delta.y = h->target->y + offset.y - p->mat.t[1];
                        delta.z = h->target->z + offset.z - p->mat.t[2];
                        ApplyTransposeMatrixLV(&p->mat,&delta,&delta);
                        yaw = ratan2(delta.x,delta.z);
                        pitch = ratan2(-delta.y,__builtin_abs(delta.z));
                        yaw = Math_ClampAbs(yaw,h->turn);
                        pitch = Math_ClampAbs(pitch,h->turn);
                        Math_RotateMatrixYXZ(&p->mat,yaw,pitch,0);
                        if (p->owner && (p->owner->flags & 0x60000)) {
                            if (h->turn < 255) h->turn++;
                        }
                    }
                    p->mat.t[0] += (p->mat.m[0][2] * h->speed)>>12;
                    p->mat.t[1] += (p->mat.m[1][2] * h->speed)>>12;
                    p->mat.t[2] += (p->mat.m[2][2] * h->speed)>>12;
                }
            }
            if (!h->target) {
                p->mat.t[0] += p->vx;
                p->mat.t[1] += p->vy;
                p->mat.t[2] += p->vz;
            }
        }
        Math_SetIdentityMatrix(rotation);
        Math_RotateMatrixYXZ(rotation,h->rotX<<4,h->rotY<<4,h->rotZ<<4);
        if (p->trail) Trail_Register(p->mat.t,p->trail,&p->mat);
        model = D_80116AEC[h->model];
        offset.x = p->mat.t[0]-D_80058C98[2];
        offset.y = p->mat.t[1]-D_80058C98[3];
        offset.z = p->mat.t[2]-D_80058C98[4];
        shift = 0;
        bits = (__builtin_abs(offset.x)|__builtin_abs(offset.y)|__builtin_abs(offset.z))>>14;
        while (bits) { bits >>= 1; shift++; }
        {
        s32 *translation=D_8005B414;
        void *firstCamera=translation-5;
        translation[0]=0; D_8005B418=0; D_8005B41C=0;
        small.x=offset.x>>shift; small.y=offset.y>>shift; small.z=offset.z>>shift;
        SetRotMatrix(firstCamera);
        SetTransMatrix(firstCamera);
        }
        depth=RotTransPers(&small,xy,&persp,&flags)<<(shift+2);
        if (depth<26 || (flags&0xffff0000)) continue;
        fade=h->fade;
        if (fade<32) {
            camera=0;
            HC(colA,h->colA,fade);
            HC(colB,h->colB,fade);
            HC(colC,h->colC,fade);
        } else { camera=0; colA=h->colA; colB=h->colB; colC=h->colC; }
        camera=D_8005B400;
        ApplyMatrix(camera,&small,&view);
        Math_ShiftMatrixRot(rotation,&shifted,shift);
        MulMatrix0(camera,&shifted,&combined);
        SetRotMatrix(&combined);
        D_8005B414[0]=view.x; D_8005B418=view.y; D_8005B41C=view.z;
        SetTransMatrix(camera);
        Gte_TransformVertices(model->vertices,(void *)0x1f800000,(void *)0x1f800024,3);

        size=300000/depth;
        vertex=(s32 *)0x1f800000;
        if (size<=0) size=1;
        width=size;
        if (width>30) width=30;
        if (size>20) size=20;
        D_8005695C=(-D_8005695C>>3)^(D_8005695C<<5);
        if (D_8005695C&7) Fx_DrawGlowDisc(xy[0],xy[1],depth-20,(model->disc*size)>>1,0,colA,1);
        Fx_DrawGlowSprite(xy,depth-20,(model->sprite*size)>>3,colC);
        if (depth<25000) { skip=HDetail(); }
        else if (depth<45000) { if (D_80058DCA==1) {skip=2; i=0;} else skip=3; }
        else if (depth<60000) { if (D_80058DCA==1) skip=3; else skip=5; }
        else if (depth<80000) { if (D_80058DCA==1) {skip=5; i=0;} else skip=7; }
        else skip=7;

        for (i=0;i<9-skip;i++) {
            Fx_DrawGlowStreak2D(xy,vertex,depth,width,colB,1);
            vertex++;
        }
    }
}
