/** Ai_DrawPartLabel @ 0x800ACEE0 (GAME.OVL) [confirmed]
 * Draw: if the part obj+0x5C is active (ship obj+0x144 + part*0x10 bit 0) and the ship is visible, projects
 * (RotTransPers) the part's point and writes the text obj+0x58 with Text_Draw (font 0x72, colour obj+0x60),
 * fading between 230000 and 250000.
 */
#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

typedef struct {
    u8 pad0[0xC];
    s8 active;
    u8 pad1[0x14 - 0xD];
    s32 pos[3];
    u8 pad2[0x10C - 0x20];
    MATRIX rot;
    u8 pad3[0x144 - 0x12C];
    u8 *parts;
} Part;

typedef struct {
    Part *part;
    char *text;
    s32 index;
    s32 color;
} PartLabel;

typedef struct Obj {
    u8 pad0[0x4C];
    void (*fallback)(struct Obj *);
    u8 pad1[0x54 - 0x50];
    PartLabel label;
    VECTOR offset;
} Obj;

typedef struct {
    u8 pad[8];
    s32 pos[3];
} Camera;

extern s16 D_80058DCC;
extern Camera *D_80058C98;
extern MATRIX D_8005B400;

int abs(int);
void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
void SetRotMatrix(MATRIX *);
void SetTransMatrix(MATRIX *);
s32 RotTransPers(SVECTOR *, s32 *, s32 *, s32 *);
s32 Gfx_ScaleColor(s32, s32);
void Text_SetFont(s32);
void Text_SetColor(s32);
void Text_Draw(char *, s32, s32);

void Ai_DrawPartLabel(Obj *obj)
{
    s16 sxy[2];
    VECTOR v;
    SVECTOR sv;
    s32 p;
    s32 flag;
    PartLabel *label;
    Part *part;
    Camera *cam;
    s32 m;
    s32 shift;
    s32 z;
    s32 color;
    s32 t;

    part = obj->label.part;
    label = &obj->label;
    if (part->active == 0) {
        obj->fallback(obj);
        return;
    }
    if (!(*(s32 *)(part->parts + obj->label.index * 16) & 1)) {
        return;
    }
    if (((u8 *)part + D_80058DCC)[0xA] == 0) {
        return;
    }
    ApplyMatrixLV(&part->rot, &obj->offset, &v);
    cam = D_80058C98;
    v.vx += part->pos[0] - cam->pos[0];
    v.vy += part->pos[1] - cam->pos[1];
    v.vz += part->pos[2] - cam->pos[2];
    shift = 0;
    m = (abs(v.vx) | abs(v.vy) | abs(v.vz)) >> 14;
    while (m != 0) {
        m >>= 1;
        shift++;
    }
    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    sv.vx = v.vx >> shift;
    sv.vy = v.vy >> shift;
    sv.vz = v.vz >> shift;
    SetRotMatrix(&D_8005B400);
    SetTransMatrix(&D_8005B400);
    z = RotTransPers(&sv, (s32 *)sxy, &p, &flag) << (shift + 2);
    if (z <= 0) {
        return;
    }
    if (flag & 0xFFFF0000) {
        return;
    }
    if (z >= 250000) {
        return;
    }
    color = label->color;
    if (z > 230000) {
        color = Gfx_ScaleColor(color, ((250000 - z) * 4095) / 20000);
    }
    Text_SetFont(0x72);
    Text_SetColor(color);
    Text_Draw(label->text, sxy[0], sxy[1]);
}
