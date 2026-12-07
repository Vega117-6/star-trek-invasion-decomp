/** Script_ForEachCompositeMember @ 0x80096638 (GAME.OVL) [confirmed]
 * Recursive visit of the members of a composite (objects, groups, composites) calling callback +0x10; for
 * unknown types prints 'unknown ai group member'.
 */
#include "common.h"

typedef void (*MemberFn)(void *ctx, void *member, void *args, void *user);

typedef struct Callbacks {
    u8 pad00[0x10];
    MemberFn onMember;
} Callbacks;

typedef struct Source {
    u8 pad00[8];
    u16 index;
} Source;

typedef struct CompositeEntry {
    u16 member;
    u16 pad02;
    u16 composite;
    u16 pad06;
    u8 args[4];
} CompositeEntry;

typedef struct MemberDef {
    u8 type;
    u8 pad01[7];
} MemberDef;

typedef struct Group {
    u8 pad00[9];
    u8 count;
    u8 pad0A[2];
    u32 firstIndex;
} Group;

extern CompositeEntry *D_8011C2BC;
extern u16 D_8011C2B8;
extern MemberDef *D_8011C29C;
extern void **D_80116134;
extern void **D_80115F94;
extern char D_8006C640[];

s32 Mission_GetCompositeIndex(void *src);
void Debug_Print(char *s);
void Script_ForEachCompositeMember(void *src, Callbacks *cb, void *ctx, void *user, u16 *count);

void Script_ForEachCompositeMember(void *src, Callbacks *cb, void *ctx, void *user, u16 *count) {
    u16 composite;
    CompositeEntry *entry;
    u8 marker;
    Group *group;
    u16 i;
    u8 args;

    marker = 0xFF;
    composite = Mission_GetCompositeIndex(src);
    for (entry = D_8011C2BC + ((Source *)src)->index; entry < D_8011C2BC + D_8011C2B8; entry++) {
        if (entry->composite != composite) {
            break;
        }
        switch (*((u8 *)D_8011C29C + (entry->member << 3))) {
        case 0:
            if (cb->onMember != 0) {
                cb->onMember(ctx, D_80116134[entry->member], entry->args, user);
            }
            *count += 1;
            break;
        case 1:
            group = D_80116134[entry->member];
            for (i = 0; i < group->count; i++) {
                void *member = D_80115F94[i + group->firstIndex];
                if (cb->onMember != 0) {
                    args = marker;
                    cb->onMember(ctx, member, &args, user);
                }
            }
            *count += group->count;
            break;
        case 2:
            { void *nested; nested = *(void *volatile *)&D_80116134[entry->member]; Script_ForEachCompositeMember(nested, cb, ctx, user, count); }
            break;
        default:
            Debug_Print(D_8006C640);
            break;
        }
    }
}
