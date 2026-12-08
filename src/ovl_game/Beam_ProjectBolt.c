#include "common.h"
/** Beam_ProjectBolt @ 0x800EA2A0 (GAME.OVL) [confirmed]
 * Clips with Gfx_ClipSegmentToView (discards if shift>3), projects with RotTransPers, fades color with
 * Gfx_ScaleColor and appends with Gfx_AddPrimByDepthLen; only caller Beam_UpdateBolts with widths 45000/120000.
 */

typedef struct { s32 x,y,z,w; } BoltVector;
typedef struct { s16 x,y,z,pad; } BoltShort;
typedef struct { s16 x,y; } BoltXY;
typedef struct { s32 pad[2]; s32 x,y,z; } BoltCamera;
typedef struct { u8 pad[0x18]; s16 v; } BoltPrim18;
extern BoltCamera *D_80058C98;
extern u8 D_8005B400[];
extern u8 *D_80056B18;
extern BoltXY *D_80056BF4, *D_80056BF0;
extern u32 D_8011DF50,D_8011DF54,D_8011DF58,D_8011DF5C;
extern u32 D_8011DF60,D_8011DF64,D_8011DF68,D_8011DF6C;
extern s32 Gfx_ClipSegmentToView(BoltVector *,BoltVector *,s32 *);
extern void SetRotMatrix(void *);
extern s32 RotTransPers(BoltShort *,BoltXY *,s32 *,s32 *);
extern u32 Gfx_ScaleColor(u32,s32);
extern void Gfx_AddPrimByDepthLen(s32,void *,s32);
#define H(o) (*(s16 *)(p+(o)))
#define W(o) (*(u32 *)(p+(o)))
s32 Beam_ProjectBolt(BoltVector *start, BoltVector *end, s32 arg2, s32 arg3, BoltXY *out, s32 *depth, s32 *endDepth, u32 *color)
{
    BoltVector a,b;
    BoltShort sv;
    BoltXY xy[2];
    s32 z[2];
    s32 width[2];
    u32 colors[8];
    s32 shift, dummy;

    s32 flags,dx,dy,sx,sy;
    s32 wx,wy,endWidth,lastProduct,lastY,beginWidth;
    BoltXY *table, *tableEnd;
    u8 *p, *pColor, *pBands;
    s32 delta, by, w1;
    s32 c0,c1,cm;
    a.x=start->x-D_80058C98->x;
    a.y=start->y-D_80058C98->y;
    a.z=start->z-D_80058C98->z;
    b.x=end->x-D_80058C98->x;
    b.y=end->y-D_80058C98->y;
    b.z=end->z-D_80058C98->z;
    a.w=0; b.w=4095;
    flags=Gfx_ClipSegmentToView(&a,&b,&shift);
    if (!(flags&4) || shift>=4) { *depth=0; return 0; }
    SetRotMatrix(D_8005B400);
    sv.x=a.x; sv.y=a.y; sv.z=a.z;
    z[0]=RotTransPers(&sv,&xy[0],&dummy,&dummy) << (shift+2);
    sv.x=b.x; sv.y=b.y; sv.z=b.z;
    z[1]=RotTransPers(&sv,&xy[1],&dummy,&dummy) << (shift+2);
    *(s32 *)out=*(s32 *)&xy[1];
    if(z[0]<=0) z[0]=1;
    if(z[1]<=0) z[1]=1;
    *depth=z[0]<z[1]?z[0]:z[1];
    *endDepth=z[1];
    dx=xy[0].x-xy[1].x; dy=xy[0].y-xy[1].y;
    if((dx|dy)==0) return 0;
    sx=1; if(dx<0) {dx=-dx; sx=-1;}
    sy=1; if(dy<0) {dy=-dy; sy=-1;}
do{do{    while((dx|dy)>=32) {dx>>=1; dy>>=1;}}while(0);}while(0);
    width[0]=0x200000/z[0]; width[1]=0x200000/z[1];
    if(width[0]>2048) width[0]=2048;
    if(width[1]>2048) width[1]=2048;
    if(width[0]<200) width[0]=200;
    if(width[1]<200) width[1]=200;
    dx<<=5; dx+=dy; dx<<=2; tableEnd=(BoltXY *)D_80056BF4; table=(BoltXY *)((u8 *)tableEnd+dx);
    w1=width[1];
    beginWidth=width[0];
    p=D_80056B18;
    wx=sx*beginWidth;
    wy=sy*beginWidth;
    H(0x30)=xy[0].x+((table->x*wx)>>17);
    H(0x32)=xy[0].y+((table->y*wy)>>18);
    H(0x3c)=xy[0].x-((table->x*wx)>>17);
    H(0x3e)=xy[0].y-((table->y*wy)>>18);
    beginWidth=sx*w1; dy=sy*w1;
    H(8)=xy[1].x+((table->x*beginWidth)>>17);
    H(10)=xy[1].y+((table->y*dy)>>18);
    H(16)=xy[1].x-((table->x*beginWidth)>>17);
    H(18)=xy[1].y-((table->y*dy)>>18);
    W(0xe4)=W(8); W(0xf0)=W(16);
    table=(BoltXY *)((u8 *)D_80056BF0+dx);
    H(0x20)=xy[1].x+((table->y*beginWidth)>>17);
    H(0x22)=xy[1].y+((-table->x*dy)>>18);
    ((BoltPrim18 *)p)->v=xy[1].x+((-table->x*beginWidth)>>17);
    wx=-table->y*dy;
    lastY=(u16)xy[1].y;
    W(12)=D_8011DF50;
    W(20)=D_8011DF54;
    W(28)=D_8011DF58;
    W(36)=D_8011DF5C;
do{do{do{ lastProduct=wx>>18;}while(0);}while(0);}while(0);
    H(0x1a)=lastY+lastProduct;
    colors[0]=Gfx_ScaleColor(*color,b.w);
    colors[2]=Gfx_ScaleColor(*color,a.w);
    c0=colors[0]; pColor=D_80056B18;
    ((u8 *)&colors[0])[3]=0x2e;
    c0 &= 0xfefefe; c0 >>= 1;
    c1=((s32)colors[2]&0xfefefe)>>1;
    colors[5]=c0+c1;
    cm=((s32)colors[5]&0xfefefe)>>1;
    colors[4]=cm+c1; colors[6]=c0+cm;
    *(u32 *)(pColor+4)=colors[0];
    Gfx_AddPrimByDepthLen(*depth,pColor,0x09000000);
#undef H
#undef W
#define H(o) (*(s16 *)(pBands+(o)))
#define W(o) (*(u32 *)(pBands+(o)))
    pBands=D_80056B18;
    W(0x34)=D_8011DF60; W(0x40)=D_8011DF64; W(0x4c)=D_8011DF68; W(0x58)=D_8011DF6C;
    W(0x68)=D_8011DF60; W(0x74)=D_8011DF64; W(0x80)=D_8011DF68; W(0x8c)=D_8011DF6C;
    W(0x9c)=D_8011DF60; W(0xa8)=D_8011DF64; W(0xb4)=D_8011DF68; W(0xc0)=D_8011DF6C;
    W(0xd0)=D_8011DF60; W(0xdc)=D_8011DF64; W(0xe8)=D_8011DF68; W(0xf4)=D_8011DF6C;
    ((u8 *)&colors[2])[3]=0x3e; ((u8 *)&colors[4])[3]=0x3e;
    ((u8 *)&colors[5])[3]=0x3e; ((u8 *)&colors[6])[3]=0x3e;
    W(0x38)=W(0x2c)=colors[2];
    W(0x60)=W(0x6c)=W(0x50)=W(0x44)=colors[4];
    W(0x94)=W(0xa0)=W(0x84)=W(0x78)=colors[5];
    W(0xc8)=W(0xd4)=W(0xb8)=W(0xac)=colors[6];
    W(0xec)=W(0xe0)=colors[0];
    dx=H(0xe4)-H(0x30);
    H(0x64)=H(0x48)=H(0x30)+dx/4;
    H(0x98)=H(0x7c)=H(0x30)+dx/2;
    H(0xcc)=H(0xb0)=H(0x30)+(dx*3)/4;
    dx=H(0xf0)-H(0x3c);
    H(0x70)=H(0x54)=H(0x3c)+dx/4;
    H(0xa4)=H(0x88)=H(0x3c)+dx/2;
    H(0xd8)=H(0xbc)=H(0x3c)+(dx*3)/4;
    dx=H(0xe6)-H(0x32);
    H(0x66)=H(0x4a)=H(0x32)+dx/4;
    H(0x9a)=H(0x7e)=H(0x32)+dx/2;
    H(0xce)=H(0xb2)=H(0x32)+(dx*3)/4;
    dx=H(0xf2)-H(0x3e);
    H(0x72)=H(0x56)=H(0x3e)+dx/4;
    H(0xa6)=H(0x8a)=H(0x3e)+dx/2;
    H(0xda)=H(0xbe)=H(0x3e)+(dx*3)/4;
    Gfx_AddPrimByDepthLen(*depth,pBands+0x28,0x0c000000);
    Gfx_AddPrimByDepthLen(*depth,D_80056B18+0x5c,0x0c000000);
    Gfx_AddPrimByDepthLen(*depth,D_80056B18+0x90,0x0c000000);
    Gfx_AddPrimByDepthLen(*depth,D_80056B18+0xc4,0x0c000000);
    D_80056B18+=0xf8;
    return flags;
}
