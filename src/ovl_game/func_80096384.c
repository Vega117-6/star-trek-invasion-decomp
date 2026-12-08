#include "common.h"
/** Script_DispatchEvent @ 0x80096384 (GAME.OVL) [confirmed]
 * (object, event, arg count, args, filter): descriptor 801199e4+ev*0x18 (+0xc pre, +0x10 per member, +0x14
 * aggregate -> 8011c2d4); if the object's group has a trigger (node+1!=0) applies it, then to each composite
 * containing the object; each ends with Script_RaiseEvent. 7 callers.
 */

typedef struct Word0 { s32 w; } Word0;
typedef struct EventHandler {
    u8 pad0[0xC];
    void (*onBegin)(void *obj, s32 *args);
    void (*onMember)(void *obj, void *member, u8 *flag, s32 *args);
    u8 (*onEnd)(void *obj, s32 *args, u16 *count);
} EventHandler;

typedef struct ObjectGroup {
    u16 id;
    u8 pad2[7];
    u8 count;
    u8 padA[2];
    s32 base;
} ObjectGroup;

typedef struct Composite {
    u16 id;
    u8 pad2[10];
} Composite;

typedef struct GroupInfo {
    u8 pad0;
    u8 active;
    u8 pad2[6];
} GroupInfo;

extern EventHandler *D_80115FA4;
extern s32 *D_80115F94;
extern GroupInfo *D_8011C29C;
extern u16 D_8011C284;
extern Composite *D_8011C288;
extern u8 D_8011C2D4;

ObjectGroup *Mission_GetObjectGroup(void *obj);
u8 Mission_IsInComposite(Composite *group, void *obj, u8 flag);
void Script_ForEachCompositeMember(Composite *group, EventHandler *handler, void *obj, s32 *args, u16 *count);
void Script_RaiseEvent(s32 target, s32 a, s32 event, s32 *args, s32 param);

void Script_DispatchEvent(void *obj, u8 event, u8 param, s32 *args, u8 flag) {
    EventHandler *handler;
    ObjectGroup *group;
    Composite *composite;
    u16 i;
    u16 count;
    u8 result;
    u8 member;

    handler = &D_80115FA4[event];
    group = Mission_GetObjectGroup(obj);
    if (group != 0 && ((GroupInfo *)((u8 *)D_8011C29C + (group->id << 3)))->active != 0) {
        count = 0;
        if (handler->onBegin != 0) {
            handler->onBegin(obj, args);
        }
        if (handler->onMember != 0) {
            for (i = 0; i < group->count; i++) {
                s32 *item = (s32 *)D_80115F94[i + group->base];
                if (handler->onMember != 0) {
                    member = 0xFF;
                    handler->onMember(obj, item, &member, args);
                }
            }
        }
        count += group->count;
        if (handler->onEnd != 0) result = handler->onEnd(obj, args, &count); else result = 1;
        D_8011C2D4 = result;
        Script_RaiseEvent(((Word0 *)group)->w, 0xFF, event, args, param);
    }
    composite = D_8011C288;
    for (i = 0; i < D_8011C284; i++, composite++) {
        if (((GroupInfo *)((u8 *)D_8011C29C + (composite->id << 3)))->active != 0 && Mission_IsInComposite(composite, obj, flag) != 0) {
            count = 0;
            if (handler->onBegin != 0) {
                handler->onBegin(obj, args);
            }
            if (handler->onMember != 0) {
                Script_ForEachCompositeMember(composite, handler, obj, args, &count);
            }
            if (handler->onEnd != 0) result = handler->onEnd(obj, args, &count); else result = 1;
        D_8011C2D4 = result;
            Script_RaiseEvent(((Word0 *)composite)->w, 0xFF, event, args, param);
        }
    }
}
