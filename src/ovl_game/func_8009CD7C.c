/** Path_FindLinkedNode @ 0x8009CD7C (GAME.OVL) [confirmed]
 * Scans the table in order and returns the first segment != param_1 with start_obj == param_2, or (param_3==0)
 * with end_obj == param_2: a 'sibling' segment that precedes the real successor wins. Cutscene_Start/Update use
 * it with flag 0, Path_GetLastNode with flag 1.
 */
#include "common.h"

typedef struct PathRec { u16 id; u16 pad2; u16 link; u8 rest[0x3E]; } PathRec;
u8 Path_IsAttackPathRecord(PathRec *rec);
extern u16 D_8011C24A; extern PathRec *D_8011C250; extern u16 D_8011C26E; extern PathRec *D_8011C278;
#define LOOP1 count = D_8011C24A; p = D_8011C250; for (i = 0; i < count; i++, p++) { if (rec != p) { if (p->id == id) return p; if (p->link == id) { if (!any) return p; } } }
PathRec *Path_FindLinkedNode(PathRec *rec, u16 id, u8 any) { u16 i; u16 count; PathRec *p;
 if (rec != NULL) { if (!Path_IsAttackPathRecord(rec)) { LOOP1 } else { count = D_8011C26E; id = rec->link; p = D_8011C278;
 for (i = 0; i < count; p++) { if (rec != p) { if (p->id == id) return p; if (p->link == id) { if (any) { i++; continue; } return p; } } i++; } } } return NULL; }
