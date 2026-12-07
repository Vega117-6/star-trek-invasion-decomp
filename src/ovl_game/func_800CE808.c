/** BorgTube_CollideNodesWithProjectiles @ 0x800CE808 (GAME.OVL) [confirmed]
 * If the current node tube+0x5a != -1 and there are projectiles/list 2 objects, collects nearby nodes (level 1,
 * 80117144+0x54 with count +0xa4) and for each calls 800cdb40 (and 800ce4f8 if tube 8011de08, index <3, flag
 * +0x5d8); called by Borg_UpdateLevel for both tubes.
 */
#include "common.h"

extern void *D_80117144;
extern s32 D_8011DE08;

s32 BorgTube_CollectNearbyNodes(void *, void *, void *, s32);
void BorgTube_CollideNodeWithProjectiles(void *, s32, s32);
void Borg_BlockProjectilesBehind(void *, s32, s32);
s32 Obj_GetListHead(s32);

void BorgTube_CollideNodesWithProjectiles(void *arg0, s32 arg1) {
    s32 unused[2];
    s32 i;
    s32 node;
    s32 list;
    void *temp_v1;

    if (*(s16 *)((u8 *)arg0 + 0x5A) == -1) {
        return;
    }
    list = Obj_GetListHead(2);
    if (arg1 == 0) {
        if (list == 0) {
            return;
        }
    }
    BorgTube_CollectNearbyNodes(arg0, (u8 *)D_80117144 + 0x54, (u8 *)D_80117144 + 0xA4, 1);
    temp_v1 = D_80117144;
    if (*(s32 *)((u8 *)temp_v1 + 0xA4) > 0) {
        i = 0;
        do {
            node = *(s32 *)((u8 *)temp_v1 + 0x54 + i * 4);
            if (arg0 == &D_8011DE08) {
                if (node < 3 && *(s32 *)((u8 *)temp_v1 + 0x5D8) != 0) {
                    Borg_BlockProjectilesBehind(arg0, arg1, node);
                }
            }
            BorgTube_CollideNodeWithProjectiles(arg0, arg1, node);
            i++;
            temp_v1 = D_80117144;
        } while (i < *(s32 *)((u8 *)temp_v1 + 0xA4));
    }
}
