#include "common.h"
/** Text_ParseMissionTextFile @ 0x800AEB18 (GAME.OVL) [confirmed]
 * Called by Mission_LoadExtraResource 800c4a7c: reads the file (or buffer), Text_ReadLine per line, skips those
 * starting with ';', Text_SplitTokens into 8011d628, strcmp against table 80116a0c (string, handler +4, step 8)
 * and calls the handler.
 */

typedef struct TextCmd {
    char *name;
    void (*handler)(char **tokens, s32 count);
} TextCmd;

extern s32 D_8011D620;
extern char *D_8011D628[];
extern TextCmd D_80116A0C[];

u8 *Mem_AllocTop();
s32 Stub_FileGetSize();
void Stub_FileRead();
u8 *Text_ReadLine();
s32 Text_SplitTokens();
s32 strcmp();
void Mem_Free();

void Text_ParseMissionTextFile(s32 file, u8 *buf, s32 length) {
    u8 *line;
    u8 *fileData;
    u8 *cur;
    u8 *end;
    s16 size;
    s16 i;
    s16 idx;
    s32 n;
    s32 t;

    fileData = 0;
    D_8011D620 = 1;
    line = Mem_AllocTop(1000);
    if (file != 0) {
        size = Stub_FileGetSize(file);
        if (size <= 0) {
            return;
        }
        fileData = Mem_AllocTop(size);
        Stub_FileRead(file, fileData);
        cur = fileData;
        end = fileData + size;
    } else {
        cur = buf;
        end = cur + length;
    }
    do {
        cur = Text_ReadLine(cur, line);
        if (line[0] != ';') {
            t = Text_SplitTokens(line, D_8011D628) << 16;
            if (t > 0) {
                for (i = 0, n = t;; i++) {
                    idx = i;
                    if (strcmp(D_8011D628[0], D_80116A0C[idx].name) == 0) {
                        D_80116A0C[idx].handler(D_8011D628, n >> 16);
                        break;
                    }
                    if (idx == 0 && D_80116A0C[0].name == 0) {
                        break;
                    }
                }
            }
        }
    } while (cur < end && D_8011D620 != 0);
    if (fileData != 0) {
        Mem_Free(fileData);
    }
    Mem_Free(line);
}
