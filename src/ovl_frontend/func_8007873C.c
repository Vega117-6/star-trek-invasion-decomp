/** Frontend_UpdateWidgets @ 0x8007873C (FRONTEND.OVL) [confirmed]
 * For each widget of the screen calls the animation callback +0x14 of the widget and of its child
 */
#include "common.h"

typedef void (*WidgetUpdateFn)(void *screen, void *cursor, void *widget);

typedef struct FrontendWidget {
    u8 pad0[0x14];
    WidgetUpdateFn update;
    struct FrontendWidget *next;
} FrontendWidget;

typedef struct FrontendSlot {
    u8 pad0[0xC];
    FrontendWidget *widget;
} FrontendSlot;

void Frontend_UpdateWidgets(void *arg0, u16 **arg1) {
    u16 *cursor;
    FrontendSlot *table;
    FrontendWidget *w;

    cursor = *arg1;
    table = *(FrontendSlot **)((u8 *)arg0 + 4);
    while (*(s16 *)cursor != -1) {
        w = table[(s16)*cursor].widget;
        cursor++;
        if (w->update != NULL) {
            w->update(arg0, arg1, w);
        }
        w = w->next;
        if (w != NULL && w->update != NULL) {
            w->update(arg0, arg1, w);
        }
    }
}
