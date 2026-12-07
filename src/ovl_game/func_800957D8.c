/** Mission_IsInComposite @ 0x800957D8 (GAME.OVL) [confirmed]
 * param_1 = composite record (+8 = first member in list 8011c2bc step 0xc: {u16 node, +4 u16 composite index, +8
 * byte filter}), param_2 = object record, param_3 = filter; true if node==*param_2 and filter equal, or by
 * recursion over groups (node type 1, Mission_IsObjectInGroup) and composites (type 2).
 */
#include "common.h"

typedef struct Comp { u8 pad[8]; u16 index; } Comp;
typedef struct Link { u16 id; u16 pad0; u16 composite; u16 pad1; u8 flag; u8 pad2[3]; } Link;
typedef struct Node { u8 type; u8 pad[7]; } Node;

extern Link *D_8011C2BC;
extern u16 D_8011C2B8;
extern Node *D_8011C29C;
extern Comp **D_80116134;

extern u16 Mission_GetCompositeIndex(Comp *comp);
extern u8 Mission_IsObjectInGroup(u16 *obj, Comp *group);

u8 Mission_IsInComposite(Comp *comp, u16 *obj, u8 flag) {
    u8 result = 0;
    Link *link;
    Node *node;
    u32 id;
    u8 found;

    if (comp->index != 0xFFFF) {
        u16 composite = Mission_GetCompositeIndex(comp);

        for (link = D_8011C2BC + comp->index; link < D_8011C2BC + D_8011C2B8; link++) {
            if (link->composite != composite) {
                break;
            }
            id = link->id;
            node = D_8011C29C + id;
            if (*obj == id) {
                if (link->flag == flag) {
                    result = 1;
                    break;
                }
            }
            if (node->type == 1) {
                do { found = Mission_IsObjectInGroup(obj, (Comp *)D_80116134[id]); } while (0);
                if (found) {
                    result = 1;
                    break;
                }
            }
            if (node->type == 2) {
                do { do { do { do { found = Mission_IsInComposite(D_80116134[link->id], obj, flag); } while (0); } while (0); } while (0); } while (0); 
                if (found) {
                    result = 1;
                    break;
                }
            }
        }
    }
    return result;
}
