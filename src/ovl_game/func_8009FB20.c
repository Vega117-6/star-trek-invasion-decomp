/** Script_ApplyToTarget @ 0x8009FB20 (GAME.OVL) [confirmed]
 * Resolves the reference by pointer range: placed object (8011c2dc, 0x24), group (8011c2e4, 0x14: members from
 * 80115f94+first), composite (8011c288, 0xc: section 10 members 8011c2bc, node type 0/1/2, recursive with
 * param_4+1). Calls Script_ApplyToShip for each ship.
 */
#include "common.h"

typedef struct ShipEnt { u8 b[36]; } ShipEnt;

typedef struct GroupEnt {
    u8 pad00[9];
    u8 count;
    u8 pad0A[2];
    s32 first;
    u8 pad10[4];
} GroupEnt;

typedef struct CompEnt {
    u8 pad00[8];
    u16 slot;
    u8 pad0A[2];
} CompEnt;

typedef struct LinkEnt {
    u16 group;
    u8 pad02[2];
    u16 composite;
    u8 pad06[2];
    u8 mark;
    u8 pad09[3];
} LinkEnt;

typedef struct TypeEnt {
    u8 type;
    u8 pad[7];
} TypeEnt;

extern ShipEnt *D_8011C2DC;
extern u16 D_8011C2D6;
extern GroupEnt *D_8011C2E4;
extern u16 D_8011C2E0;
extern CompEnt *D_8011C288;
extern u16 D_8011C284;
extern LinkEnt *D_8011C2BC;
extern u16 D_8011C2B8;
extern TypeEnt *D_8011C29C;
extern GroupEnt **D_80116134;
extern s32 **D_80115F94;
extern s32 D_8011D588;
extern s32 D_8011D58C;
extern s32 D_8011D558;
extern u8 D_801162A8;

extern void Script_ApplyToShip();
extern u16 Mission_GetObjectIndex(void *obj);
extern s32 Mission_GetCompositeIndex(void *comp);
extern void Script_NopBeginApply(s32 a0, s32 a1);
extern void Script_NopEndApply(void);

void Script_ApplyToTarget(void *target, s32 arg1, s32 arg2, u8 depth)
{
    LinkEnt *link;
    u16 i;
    s32 composite;
    s32 none;
    s32 result;

    if (target == 0) {
        return;
    }
    if ((u8 *)target >= (u8 *)D_8011C2DC && (ShipEnt *)target < D_8011C2DC + D_8011C2D6 && D_8011C2D6 != 0) {
        Script_ApplyToShip(target);
    } else if ((u8 *)target >= (u8 *)D_8011C2E4 && (GroupEnt *)target < D_8011C2E4 + D_8011C2E0 && D_8011C2E0 != 0) {
        for (i = 0; i < ((GroupEnt *)target)->count; i++) {
            D_8011D58C = D_80115F94[i + ((GroupEnt *)target)->first];
            if (D_8011D588 == 0 || Mission_GetObjectIndex(D_8011D58C) >= D_801162A8) {
                Script_ApplyToShip(D_8011D58C, arg1, arg2);
            }
            link++;
        }
    } else if ((u8 *)target >= (u8 *)D_8011C288 && (CompEnt *)target < D_8011C288 + D_8011C284 && D_8011C284 != 0) {
        if (*(u8 *)&((CompEnt *)target)->slot == 0xFF) {
            return;
        }
        result = Mission_GetCompositeIndex(target);
        none = 0xFF;
        link = D_8011C2BC + ((CompEnt *)target)->slot;
        composite = result;
        while (link < D_8011C2BC + D_8011C2B8) {
            if (link->composite != (u16)composite) {
                break;
            }
            switch (D_8011C29C[link->group].type) {
            case 0:
                D_8011D58C = (s32)D_80116134[link->group];
                if (link->mark != none) {
                    Script_NopBeginApply(link->mark, D_8011D558);
                }
                Script_ApplyToShip(D_8011D58C, arg1, arg2);
                if (link->mark != none) {
                    Script_NopEndApply();
                }
                break;
            case 1:
                for (i = 0; i < D_80116134[link->group]->count; i++) {
                    D_8011D58C = D_80115F94[i + D_80116134[link->group]->first];
                    if (D_8011D588 == 0 || Mission_GetObjectIndex(D_8011D58C) >= D_801162A8) {
                        Script_ApplyToShip(D_8011D58C, arg1, arg2);
                    }
                }
                break;
            case 2:
                Script_ApplyToTarget(D_80116134[link->group], arg1, arg2, depth + 1);
                break;
            }
            link++;
        }
    }
}
