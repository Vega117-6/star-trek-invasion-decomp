/** Databank_LoadEntryModel @ 0x8008E688 (FRONTEND.OVL) [confirmed]
 * Frees previous models (0x8002AB1C), loads the entry model with Trk_LoadByIndex (0xB7 also loads 0xB8) into
 * 0x8009890C/0x80098910 and clears some of its mesh fields; string '%d: %s'
 */
#include "common.h"

typedef struct Cell { s32 pad[2]; struct Part *part; } Cell;
typedef struct Sub { s32 count; Cell *cells; } Sub;
typedef struct Item { u8 pad0[0x28]; s32 subCount; Sub *subs; s32 pad1; s32 flags; s32 pad2; } Item;
typedef struct Rec { u8 pad0[0x10]; s16 count; s16 pad1; Item *items; u8 pad2[0x4C]; } Rec;
typedef struct Part { struct Inner *inner; s16 pad0; s16 f6; } Part;
typedef struct Inner { u8 pad0[8]; s16 f8; s16 pad1[3]; s16 f10; s16 f12; s16 f14; s16 f16; s16 f18; s16 f1A; } Inner;
extern void *D_80056B68;
extern s32 D_8009890C;
extern s32 D_80098910;
extern u8 D_800AFA88[];
extern Rec D_8005C9B0[];
extern s32 D_800AAA40;
extern s32 D_80099748;
typedef struct Ent { s16 a; s16 b; u8 pad0[0x10]; u16 flags; u8 pad1[0xE]; } Ent;
extern Ent D_80098920[];
extern s32 D_80098734;
extern s32 D_80098460[];
extern u8 D_800AF698[];
extern u8 D_80075CD8[];
extern u8 D_80075CE8[];
extern s32 D_800AAB04;
extern s32 D_80093DA4;
extern s32 D_800AB2FC;
extern void *D_800AB2F4;
extern u8 D_800AFB00[];
extern s32 D_800AFAD0;
extern s32 D_800AFAC8;
extern s32 D_800AFA98;
void Model_FreeSlot(s32 slot);
void Model_FreeAll(void);
void Vram_Reset(void);
void Vram_AddPages(s32 n);
void Model_ResetAll(void);
void Vram_SetClutArea(s32 x, s32 y, s32 z);
s32 Trk_LoadByIndex(s32 idx, s32 flag);
s32 sprintf(u8 *dst, u8 *fmt, ...);
void Math_SetIdentityMatrix(u8 *m);
void Math_RotateMatrixX(u8 *m, u8 *n, s32 a);
void Databank_UpdateAutoRotation(void);

void Databank_LoadEntryModel(s32 entry) {
    void *saved;
    Rec *rec;
    s32 i, j, k;
    s32 idx;
    s32 c;

    saved = D_80056B68;
    D_80056B68 = D_800AFA88;
    if (D_8009890C != -1) {
        Model_FreeSlot(D_8009890C);
        D_8009890C = -1;
    }
    c = D_80098910;
    if (c != -1) {
        Model_FreeSlot(c);
        D_80098910 = -1;
    }
    Model_FreeAll();
    Vram_Reset();
    Vram_AddPages(D_800AAA40);
    Model_ResetAll();
    Vram_SetClutArea(0x230, 0x46, 0xB9);
    D_8009890C = Trk_LoadByIndex(entry & 0xFFFF, 0);
    if (entry == 0xB7) {
        D_80098910 = Trk_LoadByIndex(0xB8, 0);
    }
    rec = &D_8005C9B0[D_8009890C];
    for (i = 0; i < rec->count; i++) {
        if (rec->items[i].flags & 0x2D) {
            for (j = 0; j < rec->items[i].subCount; j++) {
                for (k = 0; k < rec->items[i].subs[j].count; k++) {
                    rec->items[i].subs[j].cells[k].part->f6 = 0;
                    rec->items[i].subs[j].cells[k].part->inner->f8 = 0;
                    rec->items[i].subs[j].cells[k].part->inner->f10 = 0;
                    rec->items[i].subs[j].cells[k].part->inner->f12 = 0;
                    rec->items[i].subs[j].cells[k].part->inner->f14 = 0;
                    rec->items[i].subs[j].cells[k].part->inner->f16 = 0;
                    rec->items[i].subs[j].cells[k].part->inner->f18 = 0;
                    rec->items[i].subs[j].cells[k].part->inner->f1A = 0;
                }
            }
        }
    }
    idx = D_80099748;
    if (D_80098920[idx].b != -1) {
        sprintf(D_800AF698, D_80075CD8, idx + 1,
                D_80098460[D_80098920[idx].a], D_80098734,
                D_80098460[D_80098920[idx].b]);
    } else {
        sprintf(D_800AF698, D_80075CE8, idx + 1,
                D_80098460[D_80098920[idx].a]);
    }
    { u16 fl;
    fl = D_80098920[D_80099748].flags;
    c = 0x10000;
    D_800AAB04 = c;
    D_80093DA4 = c;
    do { } while (0);
    D_800AB2FC = 0;
    D_800AB2F4 = D_800AF698;
    do { } while (0);
    if (fl & 1) {
        Math_SetIdentityMatrix(D_800AFB00);
        Math_RotateMatrixX(D_800AFB00, D_800AFB00, 0x400);
    } else {
        Math_SetIdentityMatrix(D_800AFB00);
        Math_RotateMatrixX(D_800AFB00, D_800AFB00, 0xDC);
    }
    }
    D_800AFAD0 = 0;
    Databank_UpdateAutoRotation();
    D_80056B68 = saved;
    D_800AFAC8 = 1;
    D_800AFA98 = 0;
}
