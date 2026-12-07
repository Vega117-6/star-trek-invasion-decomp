/** Ai_FollowPath @ 0x80080878 (GAME.OVL) [confirmed]
 * Read: follows the 32 path samples (ext+0x7C), brakes (obj+0x54+0x5A/0x59), approaches <0x5DC (6000 for
 * capitals) and moves to the next sample; at the end of a node finds the linked one (Path_FindLinkedNode) and
 * regenerates the spline, raises Script_RaiseEventType4 on markers; near the target (flag +0x64&1) it can switch
 * to states 3/4 of the strafe order. Called by Ai_UpdateAttack, Ai_UpdateFollowPathOrder,
 * Ai_UpdateStrafeTargetOrder.
 */
#include "common.h"

typedef struct { s32 x,y,z,pad; } V;
typedef struct Node { u8 pad[4]; u16 link; } Node;
typedef struct { u8 pad[0x1C]; void *state; } Obj;
typedef struct { s32 marker; u8 count,last,brake,braking; s32 lowSpeed,speed; u8 flags,mode,index,reset; Obj *owner; u8 pad18[0x10]; V aim; V point; u8 pad48[0x10]; u32 distance; u32 time; s16 bank; u8 reset2,pad63; s16 turn1,turn2; u8 range; } Follow;
typedef struct { u8 pad[0x28]; s32 targetSpeed,speed; u8 pad30[0xC]; s32 angle; u8 pad40[8]; s32 bank; u8 pad4C[4]; void *obj; Node *path; u8 pad58[0x24]; void *segment; u8 pad80[0x48]; s16 type; } Model;
typedef struct { Model *model; u8 pad4[0xE]; s16 turn; V pos; u8 pad24[0x30]; Follow follow; u8 padC0[0x3C]; u32 flagsFC; u32 flags100; u32 flags104; u8 pad108[8]; s16 mx; u8 pad112[4]; s16 my; u8 pad118[4]; s16 mz; } State;
typedef struct { u8 pad[0xA]; s16 kind; u8 padC[0x10]; s32 decel; u8 pad20[0x24]; } Type;
typedef struct { s32 value; u8 pad[8]; } Range;
typedef struct { u8 pad[0x24]; } Record;
extern Type *D_8011C2FC;
extern Record *D_8011C310;
extern s32 D_80116148,D_8011B408,D_8011B40C,D_8011B410,D_8005695C;
extern Range D_80115F10[];
void Ai_GetPathPoint(void *,V *,s32,Follow *);
s32 Ai_SteerTowards(State *,V *,s32,s32,s32);
void Vec3_Sub(V *,void *,void *);
void Vec3_SubInPlace(V *,void *);
s32 Math_ApproxDistance3(s32,s32,s32);
s32 Math_ClampAbs(s32,s32);
void Ai_TurnAxis(State *,s32 *,s32 *,s16 *,Type *,Follow *);
void Math_NormalizeVector(V *,V *);
s32 Math_DotProduct(V *,V *);
void Ai_PlanPathBraking(State *,Follow *);
void Ai_BankIntoTurn(State *,Follow *,V *);
void Ai_UpdatePathAimPoint(State *,Follow *);
void Ai_ComputePathTurnRates(State *,Follow *,V *,Type *);
void Ai_ComputeBrakeIndex(State *,Follow *,s32,s32,s32,s32);
void Ai_ComputeBearing(State *,V *,s32);
s32 Path_FindNextMarker(Node *,s32,s32,void *);
void Script_RaiseShipReached(void *,void *);
Node *Path_FindLinkedNode(Node *,s32,s32);
Node *Path_GetFirstNodeAny(Node *);
void Path_BuildSplineControls(void *,Node *,void *,s32,s32);
void Path_GetSegment(void *,Node *);
void Ai_HalveTargetSpeed(State *,Follow *);
void Ai_MoveShip(State *,Follow *);
void Ai_FollowPath(State *s) {
    V a,b;
    void *marker;
    Follow *f;
    V *pos,*bp;
    Model *m;
    Node *path,*old;
    Type *type;
    s32 dist,limit,n;
    path=s->model->path;
    f=&s->follow;
    if ((*(u32 *)&f->flags & 0xFF02)==0x200) {
        Ai_GetPathPoint(s->model->segment,&a,f->index+2,f);
        if (Ai_SteerTowards(s,&a,1,8,0)) {
            f->flags |=2;
            s->model->targetSpeed=f->speed;
        } else if (f->time+5 < (u32)D_80116148) f->mode++;
        goto move;
    }
    if (!(f->flags&4)) {
        if (Ai_SteerTowards(s,(V *)((u8 *)s+0x7C),0,0,0)) f->flags|=4;
    }
    Vec3_Sub(&b,&f->point,&s->pos);
    *(volatile s32 *)&D_8011B408=Math_ApproxDistance3(b.x,b.y,b.z);
    m=*(Model *volatile *)&s->model;
    type=&D_8011C2FC[m->type];
    if(m->speed>m->targetSpeed) {
        m->speed-=type->decel;
        if(s->model->speed<s->model->targetSpeed) s->model->speed=s->model->targetSpeed;
    }
    if(f->bank && type->kind!=2) {
        if(!(s->flags104&0x20000) || s->model->bank==0) {
            if(f->bank>0) { f->bank-=8; s->model->bank-=8; }
            else { f->bank+=8; s->model->bank+=8; }
            if(__builtin_abs(f->bank)<8) { f->bank=0; f->reset=0; f->reset2=0; }
        }
        if(s->flags104&0x20000) {
            s->turn=Math_ClampAbs(s->model->bank,8);
            s->model->bank-=s->turn;
        } else Ai_TurnAxis(s,&s->model->angle,&s->model->bank,&s->turn,type,f);
    }
    if(f->braking) {
        Ai_GetPathPoint(s->model->segment,&b,f->index+1,f);
        Vec3_SubInPlace(&b,&a);
        Math_NormalizeVector(&b,&b);
        a.x=s->mx; a.y=s->my; a.z=s->mz;
        if(__builtin_abs(Math_DotProduct(&a,&b))>=0xEE3) {
            s->model->targetSpeed=f->speed;
            Ai_PlanPathBraking(s,f);
            f->braking=0;
        }
    }
    if(D_8011B408<1500 || f->distance<(u32)D_8011B408) {
        limit=1500;
        if(s->flagsFC&0x100000) limit=6000;
        bp=&b;
        pos=&s->pos;
        do {
            f->index++;
            Ai_GetPathPoint(s->model->segment,bp,f->index,f);
            Vec3_SubInPlace(bp,pos);
            do { dist=Math_ApproxDistance3(b.x,b.y,b.z); } while(0);
        } while(dist<limit && f->index<30);
        n=f->index;
        if((u32)n>=3 && n+8<31 && type->kind!=2) {
            Ai_GetPathPoint(s->model->segment,bp,n+8,f);
            Vec3_SubInPlace(bp,pos);
            Ai_BankIntoTurn(s,f,bp);
        }
        f->distance=-1;
        f->flags&=~4;
        Ai_UpdatePathAimPoint(s,f);
        Ai_ComputePathTurnRates(s,f,&f->aim,type);
        if(f->index==f->brake) {
            if(s->model->speed!=s->model->targetSpeed) {
                Ai_ComputeBrakeIndex(s,f,s->model->speed,f->lowSpeed,f->last-1,f->index);
                s->model->targetSpeed=s->model->speed;
            }
            if(f->index!=f->brake) {
                if(s->model->targetSpeed<f->speed/2) goto low_speed;
            } else { low_speed: s->model->targetSpeed=f->lowSpeed; }
        }
        if(f->index-2>=f->last) f->braking=1;
        if(s->flags104&0x20000) {
            Ai_ComputeBearing(s,&f->point,0);
            if(dist) {
                f->turn1=(D_8011B40C*(s->model->speed>>8))/dist;
                f->turn2=(D_8011B410*(s->model->speed>>8))/dist;
            } else { *(s16 *)((u8 *)f+0x64)=D_8011B40C; f->turn2=D_8011B410; }
        }
        if(f->marker>0 && f->marker<(f->index<<7)) {
            f->marker=Path_FindNextMarker(path,f->index,32,&marker);
            Script_RaiseShipReached(s->model->obj,marker);
        }
        if(f->index>=32) {
            old=path;
            path=Path_FindLinkedNode(path,path->link,0);
            if(path) {
                if(!(f->flags&8)) Script_RaiseShipReached(s->model->obj,&D_8011C310[old->link]);
                s->model->path=path;
                f->index=0;
                f->marker=Path_FindNextMarker(path,0,1,0);
                f->count++;
                if(f->flags&1) Path_BuildSplineControls(s->model->obj,Path_GetFirstNodeAny(path),s->model->segment,f->count,0);
                else { Path_GetSegment(s->model->segment,path); f->index=1; }
                Ai_UpdatePathAimPoint(s,f);
            } else { f->mode++; Ai_MoveShip(s,f); return; }
        } else if(f->flags&1) {
            if(!(f->flags&16) && f->owner) {
                Vec3_Sub(&a,(u8 *)f->owner->state+0x14,&s->pos);
                if(Math_ApproxDistance3(a.x,a.y,a.z)<D_80115F10[f->range].value) {
                    D_8005695C=(-D_8005695C>>3)^(D_8005695C<<5);
                    if(!(D_8005695C&1)) {
                        Ai_HalveTargetSpeed(s,f);
                        f->time=D_80116148;
                        f->mode=3;
                    } else f->mode=4;
                }
            }
        }
    } else f->distance=D_8011B408;
move:
    Ai_MoveShip(s,f);
}
