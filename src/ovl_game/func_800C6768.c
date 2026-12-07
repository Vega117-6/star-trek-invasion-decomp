/** Asteroid_HandleNamedObject @ 0x800C6768 (GAME.OVL) [confirmed]
 * Compares with strcmp the object name with the table 0x80116ef0 ('ASTA', 'ASTB', 'ASTC') and calls the handler
 * 800c691c.
 */
#include "common.h"

typedef struct Entry { char *name; void (*fn)(void *); } Entry;
typedef struct Rec { char *name; u8 pad[0x40]; } Rec;
typedef struct Obj { u8 pad[0x1A]; u8 index; } Obj;
extern Entry D_80116EF0[];
extern Rec *D_8011C2FC;
extern char D_8006CA94[];
s32 strcmp(char *a, char *b);
void Asteroid_HandleNamedObject(Obj *obj) {
    s32 i = 0;
    Entry *e = D_80116EF0;
    Rec *rec = &D_8011C2FC[obj->index];
    for (;; e++, i++) {
        if (strcmp(rec->name, e->name) == 0) {
            D_80116EF0[i].fn(obj);
            return;
        }
        if (strcmp(D_8006CA94, e->name) == 0) {
            return;
        }
    }
}
