#include "common.h"
/** sprintf @ 0x80042F40 (SLUS_009.24) [confirmed]
 * sprintf(buffer, fmt, ...) signature with the formatter body (Lib_SprintfFormat); dozens of callers format file
 * names/HUD texts; the old note 'Cant find file' was just one use.
 */

typedef struct {
    u32 word;
    s32 width;
    s32 precision;
} printf_info;
#define F_LEFT 0
#define F_PLUS 1
#define F_ALT 2
#define F_ZERO 3
#define F_PREC 4
#define F_HALF 5
#define F_LONG 6
#define F_LL 7
#define GET(n) ((info.word >> (n)) & 1)
#define SET(n) (info.word |= (1 << (n)))
#define CLR(n) (info.word &= ~(1 << (n)))

extern printf_info D_8004FB10;
extern int strlen(char *);
extern char *memchr(char *, int, int);
extern void memmove(char *, char *, int);
extern char D_800189B4[];
extern char D_800189C8[];

int sprintf(char *out, s8 *f, ...) {
    char buf[0x200];
    printf_info info;
    char *args;
    char *hexChars;
    s32 written;
    u32 num;
    s32 len;
    char *bufPtr;
    s32 ch;
    s32 pc, mc, sc, zc;
    u8 lcv;

    args = (char *)&f + 4;
    written = 0;
    for (; ch = *f, ch != 0; ++f) {
                mc = '-'; pc = '+'; sc = ' '; zc = '0';
        if (ch != '%') {
            out[written++] = ch;
            continue;
        }
        info = D_8004FB10;

        while (1) {
            ch = *++f;
            if (ch == mc) {
                SET(F_LEFT);
            } else if (ch == pc) {
                SET(F_PLUS);
            } else if (ch == sc) {
                (*(s8 *)((char *)&info + 1)) = ch;
            } else if (ch == '#') {
                SET(F_ALT);
            } else if (ch == zc) {
                SET(F_ZERO);
            } else {
                break;
            }
        }

        if (ch == '*') {
            info.width = *(s32 *)args; args += 4;
            if (info.width < 0) {
                info.width = -info.width;
                SET(F_LEFT);
            }
            ch = *++f;
        } else {
            while (ch >= '0' && ch <= '9') {
                info.width = (info.width * 10) + (ch - '0');
                ch = *++f;
            }
        }
        if (ch == '.') {
            ch = *++f;
            if (ch == '*') {
                info.precision = *(s32 *)args; args += 4;
                ch = *++f;
            } else {
                while (ch >= '0' && ch <= '9') {
                    info.precision = (info.precision * 10) + (ch - '0');
                    ch = *++f;
                }
            }
            if (info.precision >= 0) {
                SET(F_PREC);
            }
        }

        bufPtr = (char *)&args - 16;

        if (GET(F_LEFT)) {
            CLR(F_ZERO);
        }

    loop_30:
        switch (ch) {
        case 'h':
            SET(F_HALF);
            ch = *++f;
            goto loop_30;
        case 'l':
            SET(F_LONG);
            ch = *++f;
            goto loop_30;
        case 'L':
            SET(F_LL);
            ch = *++f;
            goto loop_30;

        case 'd':
        case 'i':
            num = *(s32 *)args; args += 4;
            do {
                if (GET(F_HALF)) {
                    num = (s16)num;
                }
            } while (0);
            if ((s32)num < 0) {
                num = -num;
                (*(s8 *)((char *)&info + 1)) = mc;
            } else {
                do {
                    if (GET(F_PLUS)) {
                        (*(s8 *)((char *)&info + 1)) = pc;
                    }
                } while (0);
            }
            goto printDec;

        case 'u':
            num = *(u32 *)args; args += 4;
            do {
                if (GET(F_HALF)) {
                    num = (u16)num;
                }
            } while (0);
            (*(s8 *)((char *)&info + 1)) = 0;
        printDec:
            if (!GET(F_PREC)) {
                if (GET(F_ZERO)) {
                    info.precision = info.width;
                    if ((*(s8 *)((char *)&info + 1)) != 0) {
                        info.precision = info.width - 1;
                    }
                }
                if (info.precision <= 0) {
                    info.precision = 1;
                }
            }
            len = 0;
            while (num != 0) {
                *--bufPtr = (num % 10U) + '0';
                num /= 10U;
                len++;
            }
            while (len < info.precision) {
                *--bufPtr = zc;
                len++;
            }
            lcv = *(volatile u8 *)((char *)&info + 1);
            if ((*(s8 *)((char *)&info + 1)) != 0) {
                *--bufPtr = lcv;
                len++;
            }
            break;

        case 'o':
            num = *(u32 *)args; args += 4;
            do {
                if (GET(F_HALF)) {
                    num = (u16)num;
                }
            } while (0);
            if (!GET(F_PREC)) {
                if (GET(F_ZERO)) {
                    info.precision = info.width;
                }
                if (info.precision <= 0) {
                    info.precision = 1;
                }
            }
            len = 0;
            while (num != 0) {
                *--bufPtr = (num % 8U) + '0';
                num /= 8U;
                len++;
            }
            if (GET(F_ALT)) {
                if (len != 0) {
                    if (*(s8 *)bufPtr != zc) {
                        *--bufPtr = zc;
                        len++;
                    }
                }
            }
            while (len < info.precision) {
                *--bufPtr = zc;
                len++;
            }
            break;

        case 'p':
            info.precision = 8;
            SET(F_PREC);
            SET(F_LONG);
        case 'X':
            hexChars = D_800189B4;
            goto printHex;
        case 'x':
            hexChars = D_800189C8;
        printHex:
            num = *(u32 *)args; args += 4;
            do {
                if (GET(F_HALF)) {
                    num = (u16)num;
                }
            } while (0);
            if (!GET(F_PREC)) {
                if (GET(F_ZERO)) {
                    info.precision = info.width;
                    if (GET(F_ALT)) {
                        info.precision = info.width - 2;
                    }
                }
                if (info.precision <= 0) {
                    info.precision = 1;
                }
            }
            len = 0;
            while (num != 0) {
                *--bufPtr = hexChars[num % 16U];
                num /= 16U;
                len++;
            }
            while (len < info.precision) {
                *--bufPtr = zc;
                len++;
            }
            if (GET(F_ALT)) {
                *--bufPtr = ch;
                *--bufPtr = zc;
                len += 2;
            }
            break;

        case 'c':
            {
                char *p = args;
                *--bufPtr = *p;
                len = 1;
                args = p + 4;
            }
            break;

        case 's':
            bufPtr = *(char **)args; args += 4;
            if (GET(F_ALT)) {
                len = *(u8 *)bufPtr++;
                if (GET(F_PREC)) {
                    if (info.precision < len) {
                        len = info.precision;
                    }
                }
            } else if (!GET(F_PREC)) {
                len = strlen(bufPtr);
            } else {
                char *ptr = memchr(bufPtr, 0, info.precision);
                len = ptr - bufPtr;
                if (ptr == 0) {
                    len = info.precision;
                }
            }
            break;

        case 'n':
            bufPtr = *(char **)args; args += 4;
            if (GET(F_HALF)) {
                *(s16 *)bufPtr = written;
            } else if (GET(F_LONG)) {
                *(s32 *)bufPtr = written;
            } else if (GET(F_LL)) {
                *(s32 *)bufPtr = written;
            } else {
                *(s32 *)bufPtr = written;
            }
            continue;

        default:
            if (ch == '%') {
                out[written++] = ch;
                continue;
            } else {
                goto end;
            }
        }
        if (len < info.width && !GET(F_LEFT)) {
        pad1:
                out[written++] = sc;
                info.width--;
                if (len < info.width) goto pad1;
        }
        memmove(&out[written], bufPtr, len);
        written += len;
        if (len < info.width) {
        pad2:
            out[written++] = sc;
            len++;
            if (len < info.width) goto pad2;
        }
    }
end:
    out[written] = 0;
    return written;
}
