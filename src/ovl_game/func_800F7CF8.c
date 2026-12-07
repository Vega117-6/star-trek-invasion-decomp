#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } Mat;
typedef struct { s32 x,y,z,pad; } Vec;
typedef struct { s16 x,y,z,pad; } SVec;
typedef struct { char data[448]; } Ship;
typedef struct { char tag[8]; s32 xy0; char a[8]; s32 xy1; char b[8]; s32 xy2; char c[8]; s32 xy3; char d[4]; } Poly;
extern s16 D_8011E8EA,D_80058DCC,D_8011C36C,D_8011E8CE;
extern s16 D_8011E8BC,D_8011E8BE,D_8011E8C0,D_8011E8E6,D_8011E8E8;
extern s16 D_8011E8E0,D_8011E8E2,D_8011E8C6,D_8011E8C8,D_8011E8C2;
extern s16 D_8011E8CA[];
extern s32 D_8011E8DC,D_8011E8D8,D_8011E8D0,D_800569BC;
extern s16 D_8011E8E4;
extern Ship D_8005BF2C[];
extern Mat D_8005B400[],D_8011E890[];
extern Vec D_8011E880[];
extern SVec D_8006CE28;
extern struct { s16 v[16]; } D_8006CE30;
extern SVec *D_8011E87C;
extern Poly *D_8011E878;
extern s32 D_80059AD8[],*D_80056B1C;
extern s16 D_8005AB70[];
extern volatile s32 D_8005698C,D_80056AD8;
extern s32 D_80056994,D_80056AF4;
extern struct { s32 a,b; s32 x,y,z; } *D_80058C98;
extern void Math_SetIdentityMatrix(Mat *);
extern void Math_RotateMatrixYXZ(Mat *,s32,s32,s32);
extern void MulMatrix0(Mat *,Mat *,Mat *);
extern void ApplyMatrixLV(Mat *,Vec *,void *);
extern void Math_ScaleMatrixRot(Mat *,Mat *,s32);
extern void SetRotMatrix(Mat *);
extern void SetTransMatrix(Mat *);
extern s32 RotTransPers(SVec *,s32 *,s32 *,s32 *);
extern void Gte_TransformVerticesWaveZ(SVec *,s32 *,s16 *,s32);
extern void Gte_TransformVerticesWaveXYZ(SVec *,s32 *,s16 *,s32);
extern void Gte_TransformVertices(SVec *,s32 *,s16 *,s32);
extern void AddPrim(s32 *,Poly *);
extern s32 Math_RandRange(s32,s32);
extern void Math_CopyVector(Vec *,Vec *);
extern void Fx_DrawLightningBolt(Vec *,Vec *,s32,s32,s32,s32);
void func_800F7CF8(void) {
 Mat combined,rotation;
 Vec start,end;
 SVec origin=D_8006CE28;
 s32 screen[2];
 struct { s16 v[16]; } waves;
 s32 depth,flag;
 s32 i,j,cols;
 s32 waveIndex;
 s32 px,py,pz,qx,qy,qz;
 SVec *vertices;
 s32 *projected;
 s32 *grid;
 SVec *boltVertex;
 s16 *z;
 Poly *poly;
 waves = *(typeof(waves) *)&D_8006CE30;
 if (!D_8011E8EA) return;
 if (*(s32 *)&D_8005BF2C[D_80058DCC] && !D_8011C36C) return;
 D_8011E8DC += D_8011E8CE;
 Math_SetIdentityMatrix(&rotation);
 Math_RotateMatrixYXZ(&rotation,D_8011E8BC,D_8011E8BE,D_8011E8C0-D_8011E8DC);
 if (*(s32 *)&D_8011E8E4 != 0x01000100 || D_8011E8E8 != 256) {
 rotation.m[0][0]=(rotation.m[0][0]*D_8011E8E4)>>8;
 rotation.m[1][0]=(rotation.m[1][0]*D_8011E8E4)>>8;
 rotation.m[2][0]=(rotation.m[2][0]*D_8011E8E4)>>8;
 rotation.m[0][1]=(rotation.m[0][1]*D_8011E8E6)>>8;
 rotation.m[1][1]=(rotation.m[1][1]*D_8011E8E6)>>8;
 rotation.m[2][1]=(rotation.m[2][1]*D_8011E8E6)>>8;
 rotation.m[0][2]=(rotation.m[0][2]*D_8011E8E8)>>8;
 rotation.m[1][2]=(rotation.m[1][2]*D_8011E8E8)>>8;
 rotation.m[2][2]=(rotation.m[2][2]*D_8011E8E8)>>8;
 }
 MulMatrix0(D_8005B400,D_8011E890,&combined);
 MulMatrix0(&combined,&rotation,&combined);
 ApplyMatrixLV(D_8005B400,(Vec *)((char *)D_8011E890-16),D_8005B400[0].t);
 if(D_8011E8E2) {
 if(D_8011E8D8) {D_8011E8D8--; D_8011E8D0+=D_8011E8E0;}
 if(D_8011E8D0<=0) return;
 Math_ScaleMatrixRot(&combined,&combined,D_8011E8D0>>8);
 }
 SetRotMatrix(&combined);
 SetTransMatrix(D_8005B400);
 if(RotTransPers(&origin,screen,&depth,&flag)<51) return;
 if(D_8011E8C6==1) {
 D_8005698C=31;
 D_80056AD8=D_800569BC<<5;
 Gte_TransformVerticesWaveZ(D_8011E87C,D_80059AD8,D_8005AB70,D_8011E8C8);
 D_8005698C=0;
 } else if(D_8011E8C6==2) {
 vertices=D_8011E87C; projected=D_80059AD8; z=D_8005AB70;
 D_80056AF4=D_800569BC*22;
 for(waveIndex=0;waveIndex<16;waveIndex++) {
 D_80056994=waves.v[waveIndex];
 Gte_TransformVerticesWaveXYZ(vertices,projected,z,5);
 vertices+=15; projected+=15; z+=15;
 Gte_TransformVerticesWaveXYZ(vertices,projected,z,1);
 vertices++; projected++; z++;
 }
 D_80056994=0;
 } else Gte_TransformVertices(D_8011E87C,D_80059AD8,D_8005AB70,D_8011E8C8);
 grid=D_80059AD8;
 cols=16;
 poly=(Poly *)((char *)D_8011E878+(D_800569BC&1)*13312);
 for(i=0;i<15;i++) {
 for(j=0;j<cols;j++) {
 *(s32 *)((char *)poly+8)=grid[j+(i<<4)];
 *(s32 *)((char *)poly+20)=grid[((j+1)&15)+(i<<4)];
 *(s32 *)((char *)poly+32)=grid[j+((i+1)<<4)];
 *(s32 *)((char *)poly+44)=grid[((j+1)&15)+((i+1)<<4)];
 AddPrim(D_80056B1C+D_8011E8C2-i,poly);
 poly++;
 }
 }
 if(D_8011E8CA[0]!=5) return;
 if(D_8011E8E2 && D_8011E8D0<=63000) return;
 if(Math_RandRange(0,100)>=30) return;
 Math_CopyVector((Vec *)((char *)D_8011E8CA-74),&start);
 Math_CopyVector((Vec *)((char *)D_8011E8CA-74),&end);
 start.x+=(D_8011E87C[0].x*55)>>5;
 start.y+=(D_8011E87C[0].y*55)>>5;
 start.z+=(D_8011E87C[0].z*55)>>5;
 j=Math_RandRange(0,15);
 px=start.x*D_8011E8D0; py=start.y*D_8011E8D0; pz=start.z*D_8011E8D0;
 boltVertex=D_8011E87C+j;
 end.x+=(boltVertex[240].x*55)>>5;
 end.y+=(boltVertex[240].y*55)>>5;
 end.z+=(boltVertex[240].z*55)>>5;
 qx=end.x*D_8011E8D0; qy=end.y*D_8011E8D0; qz=end.z*D_8011E8D0;
 start.x=px>>16;
 start.y=py>>16;
 start.z=pz>>16;
 end.x=qx>>16;
 end.y=qy>>16;
 end.z=qz>>16;
 start.x<<=4; start.y<<=4; start.z<<=4;
 end.x<<=4; end.y<<=4; end.z<<=4;
 start.x+=D_80058C98->x; start.y+=D_80058C98->y; start.z+=D_80058C98->z;
 end.x+=D_80058C98->x; end.y+=D_80058C98->y; end.z+=D_80058C98->z;
 Fx_DrawLightningBolt(&start,&end,9,511,0x101060,500000);
}
