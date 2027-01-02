#include "types.h"
#include "numath/VuMath.h"

struct nulnode_s {
    struct nulnode_s* next;
    struct nulnode_s* prev;
};

struct nulist_s {
    struct nulnode_s* first;
    struct nulnode_s* last;
};

extern s32 lbl_80407AAC;

void* memset(void* dst, s32 v, u32 n);
u8 NuToUpper(u8 c);
void (*NuDebugMsgProlog(char* file, s32 line))();

/* Retail .rodata, in order: VuMath.h's stub strings (the include above), the file path and
 * the NuHexStringToI message, then fn_800077E8's literal pool, the strings of the functions
 * the linker dead-stripped, fn_800081CC's message and NuStrCatW's. They are file-scope here
 * because the later functions are defined in retail .text order, which differs from the
 * order of their strings. */
static const char lbl_8018D88C[] = "../nu2api.legogc/nucore/ngc_obj/../nustring.c";
static const char str_NuHexStringToI_InvalidCharacter[] = "NuHexStringToI: Invalid character";

void fn_80007594(s32 v)
{
    lbl_80407AAC = v;
}

void fn_8000759C(u8* dst, u8* src, s32 size)
{
    if (dst < src) {
        while (size != 0) {
            size--;
            *dst = *src;
            dst++;
            src++;
        }
    } else {
        dst += size;
        src += size;
        while (size != 0) {
            size--;
            dst--;
            src--;
            *dst = *src;
        }
    }
}

void fn_800075EC(void* p, s32 v, s32 n)
{
    memset(p, v, n << 4);
}

void fn_80007610(struct nulist_s* list, struct nulnode_s* node)
{
    node->next = 0;
    node->prev = list->last;
    if (list->last != 0) {
        list->last->next = node;
    }
    list->last = node;
    if (list->first == 0) {
        list->first = node;
    }
}

void fn_80007648(struct nulist_s* list, struct nulnode_s* node)
{
    node->next = list->first;
    node->prev = 0;
    if (list->first != 0) {
        list->first->prev = node;
    }
    if (list->last == 0) {
        list->last = node;
    }
    list->first = node;
}

void fn_80007680(struct nulist_s* list, struct nulnode_s* node)
{
    if (node->next != 0) {
        node->next->prev = node->prev;
    } else {
        list->last = node->prev;
    }
    if (node->prev != 0) {
        node->prev->next = node->next;
    } else {
        list->first = node->next;
    }
}

s32 fn_800076C4(s32* p)
{
    return *p;
}

s32 fn_800076CC(s32* a, s32* b)
{
    if (b != 0) {
        return *b;
    }
    return *a;
}

s32 fn_800076E4(char* a, char* b, s32 n)
{
    s8 ca;
    s8 cb;
    s32 len;
    if (a == 0) {
        return -1;
    }
    if (b == 0) {
        return 1;
    }
    if (n == 0) {
        return 0;
    }
    if (n == -1) {
        char* t = a;
        len = 0;
        while (*t != 0) {
            len++;
            t++;
        }
        n = len;
    } else if (n == -2) {
        char* t = b;
        len = 0;
        while (*t != 0) {
            len++;
            t++;
        }
        n = len;
    }
    do {
        ca = NuToUpper(*a);
        cb = NuToUpper(*b);
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        a++;
        b++;
        n--;
    } while (ca != 0 && cb != 0 && n != 0);
    return 0;
}

f32 fn_800077E8(char* s)
{
    f32 value = 0.0f;
    f32 div = 1.0f;
    s8 c = *s;
    s++;
    if (c == '-') {
        div = -1.0f;
        c = *s;
        s++;
    }
    while (c >= '0' && c <= '9') {
        value = value * 10.0f + (c - '0');
        c = *s;
        s++;
    }
    if (c == '.') {
        c = *s;
        s++;
        while (c >= '0' && c <= '9') {
            div = div * 10.0f;
            value = value * 10.0f + (c - '0');
            c = *s;
            s++;
        }
    }
    return value / div;
}

/* Nothing references these pools from the surviving functions: another float parser's
 * constants, then the dead-stripped NuStringTable* strings. */
static const u32 unk_8018D8F8[6] = { 0, 0x3F800000, 0xBF800000, 0x41200000, 0x43300000, 0x80000000 };
static const char lbl_8018D910[] = "UTF8 character out of unicode range";
static const char unk_8018D934[] = "+not+found+";
static const char unk_8018D940[] = "NuStringTableLoad() allocated tables %dk";
static const char unk_8018D96C[] = "NuStringTableLoad() - Error: %s not a UNICODE file.";
static const char unk_8018D9A0[] = "NuStringTableLoad() allocated strings %dk";
static const char unk_8018D9CC[] = "NuStringTableSaveCharacterList: ERROR - over 512 characters used";
static const char unk_8018DA10[] = "\n*** over 512 unique chars ***\n";
static const char unk_8018DA30[] = "\n*** %d unique chars ***\n";
/* The string "." (0x2E, NUL, padded); a word keeps the optimizer from folding the constant. */
static const u32 lbl_8018DA4C[1] __attribute__((section(".rodata"))) = { 0x2E000000 };
static const char lbl_8018DA50[] = "String buff overrun.";

static inline u8* LastChar(u8* s, u8 c)
{
    u8* end = s;
    if (*end) { do { end++; } while (*end); }
    while (end >= s) {
        if (*end == c) return end;
        end--;
    }
    return 0;
}

static inline void Copy8(u8* dst, u8* src)
{
    if (src) {
        do { *dst++ = *src; } while (*src++);
    }
}

static inline void Cat8(u8* dst, u8* src)
{
    u8* p = dst;
    u8* s = src;
    while (*p) p++;
    if (src) { do { *p++ = *s; } while (*s++); }
}
/* Historical symbol: copy a byte path and replace or append its extension. */
void NuStrCatW(u8* dst, u8* src, u8* extension, s32 capacity)
{
    u8* dot;
    u8* slash;
    u8* backslash;
    s32 len;
    if (src && extension && dst) {
        Copy8(dst, src);
        dot = LastChar(dst, '.');
        slash = LastChar(dst, '/');
        backslash = LastChar(dst, '\\');
        if (backslash > slash) slash = backslash;
        if (slash >= dot) {
            Cat8(dst, (u8*)lbl_8018DA4C);
            Cat8(dst, extension);
        } else {
            *++dot = extension[0];
            *++dot = extension[1];
            *++dot = extension[2];
            dot[1] = 0;
        }
        len = 0;
        while (*dst) { dst++; len++; }
        if (len > capacity - 1) NuErrorProlog(lbl_8018D88C, 0x7b7)(lbl_8018DA50);
    }
}

void NuStrCat(char* dst, char* src)
{
    while (*dst != 0) {
        dst++;
    }
    if (src == 0) {
        return;
    }
    do {
        *dst++ = *src;
    } while (*src++ != 0);
}

s32 NuStrCpy(char* dst, char* src)
{
    s32 n = 0;
    if (src == 0) {
        *dst = 0;
    } else {
        do {
            *dst++ = *src;
            n++;
        } while (*src++ != 0);
    }
    return n;
}

s32 NuStrNCpy(char* dst, char* src, s32 n)
{
    s32 count = 0;
    if (src == 0) {
        *dst = 0;
    } else {
        do {
            n--;
            if (n < 1) {
                *dst = 0;
                count++;
                break;
            }
            *dst = *src;
            dst++;
            count++;
        } while (*src++ != 0);
    }
    return count;
}

s32 NuStrLen(char* s)
{
    s32 n = 0;
    while (*s != 0) {
        n++;
        s++;
    }
    return n;
}

char* NuStrStr(char* str, char* sub)
{
    char* sc;
    char* bc;
    while (*str != 0) {
        sc = str;
        bc = sub;
        while (*bc != 0) {
            if (*sc == 0) {
                break;
            }
            if (*sc != *bc) {
                break;
            }
            sc++;
            bc++;
        }
        if (*bc == 0) {
            return str;
        }
        str++;
    }
    return 0;
}

char* NuStrIStr(char* str, char* sub)
{
    char* sc;
    char* bc;
    while (*str != 0) {
        sc = str;
        bc = sub;
        while (*bc != 0) {
            if (*sc == 0) {
                break;
            }
            if (NuToUpper(*sc) != NuToUpper(*bc)) {
                break;
            }
            sc++;
            bc++;
        }
        if (*bc == 0) {
            return str;
        }
        str++;
    }
    return 0;
}

s32 NuStrCmp(char* a, char* b)
{
    s8 ca;
    s8 cb;
    if (a == 0) {
        return -1;
    }
    if (b == 0) {
        return 1;
    }
    do {
        ca = *a;
        cb = *b;
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        a++;
        b++;
    } while (ca != 0 && cb != 0);
    return 0;
}

s32 NuStrICmp(char* a, char* b)
{
    s8 ca;
    s8 cb;
    if (a == 0) {
        return -1;
    }
    if (b == 0) {
        return 1;
    }
    do {
        ca = NuToUpper(*a);
        cb = NuToUpper(*b);
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        a++;
        b++;
    } while (ca != 0 && cb != 0);
    return 0;
}

s32 NuStrNCmp(char* a, char* b, s32 n)
{
    s8 ca;
    s8 cb;
    if (a == 0) {
        return -1;
    }
    if (b == 0) {
        return 1;
    }
    if (n == 0) {
        return 0;
    }
    if (n == -1) {
        char* t = a;
        n = 0;
        while (*t != 0) {
            n++;
            t++;
        }
    } else if (n == -2) {
        char* t = b;
        n = 0;
        while (*t != 0) {
            n++;
            t++;
        }
    }
    do {
        ca = *a;
        cb = *b;
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        a++;
        b++;
        n--;
    } while (ca != 0 && cb != 0 && n != 0);
    return 0;
}

void NuStrUpr(char* dst, char* src)
{
    for (; *src != 0; src++) {
        *dst = NuToUpper(*src);
        dst++;
    }
    *dst = *src;
}

s32 NuHexStringToI(u8* s)
{
    s32 value = 0;
    while (*s != 0) {
        u8 c = NuToUpper(*s);
        value <<= 4;
        if ((u32)(c - '0') <= 9) {
            value |= c - '0';
        } else if ((u32)(c - 'A') <= 5) {
            value |= c - 'A' + 10;
        } else {
            (*NuDebugMsgProlog(lbl_8018D88C, 0x1E5))(str_NuHexStringToI_InvalidCharacter);
            return 0;
        }
        s++;
    }
    return value;
}

s32 NuAToI(char* s)
{
    s32 value = 0;
    s32 sign = 0;
    s8 c = *s;
    s++;
    if (c == '-') {
        sign = -1;
        c = *s;
        s++;
    }
    while (c >= '0' && c <= '9') {
        value = (value << 3) + (value << 1);
        value = value + c - 0x30;
        c = *s;
        s++;
    }
    if (sign != 0) {
        return value * sign;
    }
    return value;
}

u8 NuToUpper(u8 c)
{
    if (c >= 'a' && c <= 'z') {
        c -= 0x20;
    } else if (c > 0xdf) {
        c -= 0x20;
    }
    return c;
}

u8 NuToLower(u8 c)
{
    if (c >= 'A' && c <= 'Z') {
        c += 0x20;
    } else if (c > 0xbf && c < 0xe0) {
        c += 0x20;
    }
    return c;
}

void NuUnicodeToAscii(char* dst, u16* src)
{
    s32 pos = 0;
    *dst = 0;
    if (src == 0) {
        return;
    }
    if (dst == 0) {
        return;
    }
    for (; src[pos] != 0; pos++) {
        if ((src[pos] & 0xff00) != 0) {
            switch (src[pos]) {
                case 0x2018:
                    dst[pos] = 0x91;
                    break;
                case 0x2019:
                    dst[pos] = 0x92;
                    break;
                case 0x2013:
                    dst[pos] = 0x96;
                    break;
                case 0x2026:
                    dst[pos] = 0x85;
                    break;
                case 0x2122:
                    dst[pos] = 0x99;
                    break;
                default:
                    dst[pos] = '?';
            }
        } else {
            dst[pos] = src[pos];
        }
    }
    dst[pos] = 0;
}

u8* fn_800081CC(u16* dst, u8* src)
{
    u16 c[3];
    c[0] = *src++;
    if (c[0] < 0x80) {
        *dst = c[0];
    } else if ((c[0] & 0xE0) == 0xC0) {
        c[1] = *src++;
        *dst = ((c[0] & 0x1F) << 6) | (c[1] & 0x3F);
    } else if ((c[0] & 0xF0) == 0xE0) {
        c[1] = *src++;
        c[2] = *src++;
        *dst = ((c[0] & 0xF) << 12) | ((c[1] & 0x3F) << 6) | (c[2] & 0x3F);
    } else {
        (*NuErrorProlog(lbl_8018D88C, 0x5D5))(lbl_8018D910);
    }
    return src;
}

/* nuqt.c, nurdpf.c and nurdpi.c follow in retail; the linker dead-stripped all of their
 * functions, so nothing references these bytes. */
static const char unk_8018DA68[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_8018DA90[] = "VuMtxInitRot NOT fully implemented!";
static const char unk_8018DAB4[] = "../nu2api.legogc/nucore/ngc_obj/../nuqt.c";
static const char unk_8018DAE0[] = "source data lower than insertion point is not possible";
static const u32 unk_8018DB18[2] __attribute__((section(".rodata"))) = { 0x3F000000, 0 };
static const char unk_8018DB20[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_8018DB48[] = "VuMtxInitRot NOT fully implemented!";
static const char unk_8018DB6C[] = "../nu2api.legogc/nucore/ngc_obj/../nurdpf.c";
static const char unk_8018DB98[] = "Unexpected decimal point!";
static const char unk_8018DBB4[] = "unexpected variable '%s' - GetVar Not Set";
static const char unk_8018DBE0[] = "Unknown variable - '%s'";
static const u32 unk_8018DBF8[5] = { 0, 0x3DCCCCCD, 0x43300000, 0x80000000, 0x41200000 };
static const char unk_8018DC0C[] = "no names";
static const char unk_8018DC18[] = "Missing \")\"";
static const char unk_8018DC24[] = "Prim expected";
static const u32 unk_8018DC34[3] = { 0x3F800000, 0, 0 };
static const char unk_8018DC40[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_8018DC68[] = "VuMtxInitRot NOT fully implemented!";
static const char unk_8018DC8C[] = "../nu2api.legogc/nucore/ngc_obj/../nurdpi.c";
static const char unk_8018DCB8[] = "unexpected variable '%s' - GetVar Not Set";
static const char unk_8018DCE4[] = "Unknown variable - '%s'";
static const char unk_8018DCFC[] = "Missing \")\"";
static const char unk_8018DD08[] = "Prim expected";
static const char unk_8018DD18[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_8018DD40[] = "VuMtxInitRot NOT fully implemented!";
