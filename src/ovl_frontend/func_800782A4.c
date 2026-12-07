/** Widget_Load @ 0x800782A4 (FRONTEND.OVL) [confirmed]
 * Allocates the graphics object (Widget_AllocGfx), then sprite>=0 -> Widget_BuildSprite, sprite<0 ->
 * Widget_BuildRect from the color table; calls the init callback (+8) and sets bit 1
 */
#include "common.h"

s32 Widget_AllocGfx(void);
void Widget_BuildRect(void *, s32);
void Widget_BuildSprite(void *, s32);

void Widget_Load(void *arg0, s32 arg1, void *arg2) {
    s16 index;
    s32 spriteBase;
    void (*callback)(void *, s32, void *);

    *(s32 *)((u8 *)arg2 + 0xC) = Widget_AllocGfx();
    index = *(s16 *)((u8 *)arg2 + 2);
    if (index < 0) {
        Widget_BuildRect(arg2, *(s32 *)((u8 *)arg0 + 0xC) - index * 8);
    } else {
        spriteBase = *(s32 *)((u8 *)arg0 + 8);
        Widget_BuildSprite(arg2, spriteBase + index * 10);
    }
    callback = *(void (**)(void *, s32, void *))((u8 *)arg2 + 8);
    if (callback != NULL) {
        callback(arg0, arg1, arg2);
    }
    *(u16 *)arg2 = *(u16 *)arg2 | 1;
}
