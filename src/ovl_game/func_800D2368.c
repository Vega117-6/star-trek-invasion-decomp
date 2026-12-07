/** Borg_UpdateStateEntryTubeStart @ 0x800D2368 (GAME.OVL) [confirmed]
 * State 3: if the part record +0x144 of the ship lacks +0x50&1 and life (puVar3[1]) < 1.5*puVar3[2] with bit 2,
 * creates the timer object 800d21a8 (0x3c); starts Snd_StartBorgAmbience in +0x594, +0x5d8=1; ->4 when
 * 8011de62>1 (and sets the ship's +0x40 to Obj_UpdateAllAnims).
 */
#include "common.h"

typedef struct Track {
    s32 flags;
    s32 value;
    s32 max;
} Track;

typedef struct Node {
    u8 pad0[0x14];
    Track *track;
    u8 pad18[0x50 - 0x18];
    s32 flags;
} Node;

typedef struct Obj {
    u8 pad0[0x40];
    void (*update)(void);
    u8 pad44[0x48 - 0x44];
    void (*callback)(void);
    u8 pad4C[0xB8 - 0x4C];
    s32 timer;
    u8 padBC[0x144 - 0xBC];
    Node *node;
} Obj;

typedef struct Game {
    u8 pad0[0x594];
    s32 ambience;
    u8 pad598[0x5C4 - 0x598];
    Obj *player;
    u8 pad5C8[0x5D8 - 0x5C8];
    s32 started;
} Game;

extern s32 Snd_StartBorgAmbience(void);
extern Obj *Obj_Create(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void BorgTube_UpdatePlayerNode(void *node);
extern void Borg_UpdateClearPartFlagsTimer(void);
extern void Obj_UpdateAllAnims(void);
extern s32 D_80056A9C;
extern Game *D_80117144;
extern u8 D_8011DE08;
extern s16 D_8011DE62;

s32 Borg_UpdateStateEntryTubeStart(void) {
    Node *node;
    Obj *obj;

    node = D_80117144->player->node;
    if (!(node->flags & 1)) {
        Track *track = node->track;
        s32 max = track->max;
        if ((track->value < max + (max >> 1)) && (track->flags & 2)) {
            obj = Obj_Create(0, 0, 0, 0, 1);
            obj->callback = Borg_UpdateClearPartFlagsTimer;
            obj->timer = 0x3C;
        }
    }
    if (D_80117144->ambience == 0) {
        D_80117144->ambience = Snd_StartBorgAmbience();
    }
    BorgTube_UpdatePlayerNode(&D_8011DE08);
    if (D_80117144->started == 0) {
        D_80117144->started = 1;
    }
    if (D_8011DE62 < 2) {
        return 3;
    }
    D_80117144->player->update = Obj_UpdateAllAnims;
    D_80056A9C = 0;
    return 4;
}
