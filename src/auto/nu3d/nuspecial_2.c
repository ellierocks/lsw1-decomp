#include "types.h"
#include "game/levels.h"

#include "lsw/nudlisttypes.h"
#include "lsw/nufnttypes.h"
#include "lsw/varargs.h"

/* Texture animation types: CrashWOC DWARF (nutexanimprog_s, nutexanimenv_s) with the
 * OpenSaga additions (mask at 0x1B8, code at 0x1BA), both confirmed against the pfta*
 * handlers and NuTexAnimEnvCreate below. */
struct nutexanimprog_s {
    struct nutexanimprog_s *succ;   /* 0x000 */
    struct nutexanimprog_s *prev;   /* 0x004 */
    char name[32];                  /* 0x008 */
    s32 on_sig[32];                 /* 0x028 */
    s32 off_sig[32];                /* 0x0A8 */
    u32 on_mask;                    /* 0x128 */
    u32 off_mask;                   /* 0x12C */
    s16 xdef_ids[32];               /* 0x130 */
    s16 xdef_addrs[32];             /* 0x170 */
    s32 xdef_cnt;                   /* 0x1B0 */
    s16 eop;                        /* 0x1B4 */
    u8 flags;                       /* 0x1B6 */
    u8 pad1B7;                      /* 0x1B7 */
    s16 mask;                       /* 0x1B8 */
    s16 code[1];                    /* 0x1BA */
};

struct nutexanim_s {
    struct nutexanim_s *succ;       /* 0x00 */
    struct nutexanim_s *prev;       /* 0x04 */
    u16 *tids;                      /* 0x08 */
    s16 ntids;                      /* 0x0C */
    u8 dynalloc;                    /* 0x0E */
    u8 pad0F;
    struct numtl_s *mtl;            /* 0x10 */
    struct nutexanimenv_s *env;     /* 0x14 */
    char *name;                     /* 0x18 */
    char *progname;                 /* 0x1C */
};

struct nutexanimlist_s {
    struct nutexanim_s *nta;        /* 0x0 */
    struct nutexanimlist_s *succ;   /* 0x4 */
    struct nutexanimlist_s *prev;   /* 0x8 */
};

extern struct nutexanimprog_s *lbl_8040A2F8; /* parprog */
extern s32 NuFParGetInt(void *fp);
extern s32 NuFParGetWord(void *fp);
extern s32 strcasecmp(const char *a, const char *b);
extern u32 strlen(const char *s);

extern s32 lbl_80407BE0;
extern s32 lbl_80407BDC;
extern s32 lbl_8040AD2C;
extern s32 lbl_8040AD28;
extern s32 lbl_8040AD24;
extern s32 lbl_8040AD20;
extern s32 lbl_8040AD18;

extern u32 lbl_801B14D8[];

extern u32 lbl_8040A304;
extern u32 lbl_8040A300;
extern u32 lbl_8040A2FC;
void *NuMemAlloc(s32, s32 *, s32);
extern s32 lbl_8018FC1C[];
extern s32 NuStrICmp(const char *a, const char *b);
extern struct nutexanimprog_s *lbl_80407BF0;   /* sys_progs */
extern struct nutexanimlist_s lbl_80312E50[64]; /* ntalsysbuff */
extern struct nutexanimlist_s *lbl_80407BF8;   /* ntal_free */
extern struct nutexanimlist_s *lbl_80407BF4;   /* ntal_first */
extern s32 lbl_8040A2F4;                       /* xdeflabtabcnt */
extern s32 lbl_8040A2F0;                       /* labtabcnt */
extern char lbl_8020A558[64][21];              /* labtab */
extern s32 lbl_80312D50[64];                   /* nta_labels */
struct nutexanimenv_s {
    struct nutexanimprog_s *prog;   /* 0x00 */
    s32 pc;                         /* 0x04 */
    s32 rep_count[16];              /* 0x08 */
    s32 rep_start[16];              /* 0x48 */
    s32 rep_ix;                     /* 0x88 */
    s32 ret_addr[16];               /* 0x8C */
    s32 ra_ix;                      /* 0xCC */
    s32 pause;                      /* 0xD0 */
    s32 pause_r;                    /* 0xD4 */
    s32 pause_cnt;                  /* 0xD8 */
    struct numtl_s *mtl;            /* 0xDC */
    u16 *tids;                      /* 0xE0 */
    s32 tex_ix;                     /* 0xE4 */
    u32 dynalloc : 1;               /* 0xE8 */
};
extern void NuMemFree(void *p, s32 *file, s32 line);
extern void NuTexAnimEnvProc(struct nutexanimenv_s *env);
extern s32 lbl_8040A30C;
extern f32 lbl_8040A308;
extern s16 lbl_8040A310;
extern void NuStrCpy(char *dst, const char *src);
extern void *(*NuErrorProlog(s32 *file, s32 line))(const char *fmt, ...);
extern char lbl_8018FC88[];
static inline s32 LabTabFind(char *name)
{
    s32 i;

    if (strlen(name) > 20) {
        name[20] = 0;
    }
    for (i = 0; i < lbl_8040A2F0; i++) {
        if (strcasecmp(lbl_8020A558[i], name) == 0) {
            return i;
        }
    }
    if (lbl_8040A2F0 > 63) {
        NuErrorProlog(lbl_8018FC1C, 0x249)(lbl_8018FC88);
    }
    NuStrCpy(lbl_8020A558[lbl_8040A2F0++], name);
    return lbl_8040A2F0 - 1;
}
extern char lbl_8018FC64[];
static inline s32 ParGetCCInline(void *fp)
{
    s32 cc;

    NuFParGetWord(fp);
    switch (*((char *)fp + 0x30A)) {
    case '=':
        cc = 0;
        break;
    case '<':
        switch (*((char *)fp + 0x30B)) {
        case '>':
            cc = 5;
            break;
        case '=':
            cc = 3;
            break;
        default:
            cc = 1;
            break;
        }
        break;
    case '>':
        cc = 2;
        if (*((u8 *)fp + 0x30B) == '=') {
            cc = 4;
        }
        break;
    case '!':
        cc = 5;
        break;
    default:
        NuErrorProlog(lbl_8018FC1C, 0x22C)(lbl_8018FC64, (char *)fp + 0x30A, *(s32 *)((char *)fp + 0x50C));
        break;
    }
    return cc;
}
struct nutxtglyph_s {
    f32 u0;     /* 0x00 */
    f32 v0;     /* 0x04 */
    f32 u1;     /* 0x08 */
    f32 v1;     /* 0x0C */
    u8 w;       /* 0x10: advance in pixels */
    u8 h;       /* 0x11 */
    u8 pad12[2];
};
/* Fixed-point text metrics (font pointer at lbl_80407BC0, scale at BCC..BD8). */
struct nutxtfont_s {
    u8 pad0[0xC];
    s16 h;      /* 0x0C */
    u8 padE[6];
    s16 w;      /* 0x14 */
    s16 gap;    /* 0x16 */
    void *mtl;  /* 0x18 */
    u8 pad1C[4];
    u8 map[256];    /* 0x020: character -> glyph index, 0xFF = none */
    struct nutxtglyph_s glyph[1];   /* 0x120 */
};
extern struct nutxtfont_s *lbl_80407BC0;
extern struct nutxtfont_s *lbl_80407E04;
extern s32 lbl_80407BC4;
extern s32 lbl_80407BC8;
extern s32 lbl_80407BCC;
extern s32 lbl_80407BD0;
extern s32 lbl_80407BD4;
extern s32 lbl_80407BD8;
extern s32 lbl_8040AD04;
extern s32 lbl_8040AD14;
extern s32 lbl_8040AD1C;
extern char lbl_8020AA98[256][21];  /* xdeflabtab */
extern char lbl_8018FCB8[];
static inline s32 XDefLabTabFind(char *name)
{
    s32 i;

    if (strlen(name) > 20) {
        name[20] = 0;
    }
    for (i = 0; i < lbl_8040A2F4; i++) {
        if (strcasecmp(lbl_8020AA98[i], name) == 0) {
            return i;
        }
    }
    if (lbl_8040A2F4 > 255) {
        NuErrorProlog(lbl_8018FC1C, 0x25E)(lbl_8018FCB8);
    }
    NuStrCpy(lbl_8020AA98[lbl_8040A2F4++], name);
    return lbl_8040A2F4 - 1;
}
extern s32 vsprintf(char *buf, char *fmt, void *args);
extern s32 tolower();
extern s32 isdigit();
extern s32 toupper();
extern char lbl_8020A158[];
extern char *lbl_8040A2EC;
extern s32 lbl_80407E00;
extern s32 lbl_8040AD08;
extern s32 lbl_8040AD0C;
/* Draws one glyph at the text cursor and returns its advance; with lbl_8040AD10 set,
 * digits are centred in the width of '0'. NONMATCHING 90/109: colour word 0 is loaded
 * with lwz+clrlwi in the target, and the font pointer stays in r27 across the call. */
extern void fn_80027868(s32 x, s32 y, s32 w, s32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 col, void *mtl);
extern s32 lbl_8040AD10;
extern s32 lbl_80407BDC;
extern s32 lbl_80407BE0;
extern s32 lbl_8040AD20;
extern s32 lbl_8040AD24;
extern s32 lbl_8040AD28;
extern s32 lbl_8040AD2C;
s32 NuTexAnimEnvCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);

/* Instance animation behind a special handle (levels.h: nuinstanim_s). Through the
 * special: special+0x40 -> +0x48. Through the display special: +0xC4, where -1 and 0 mean
 * none. */
struct nuinstanim_s *NuSpecialGetInstAnim(struct nuhspecial_s *sph) {
    if (sph->special != NULL) {
        return *(struct nuinstanim_s **)(*(s8 **)((s8 *)sph->special + 0x40) + 0x48);
    }
    if (sph->display != NULL && *(s32 *)((s8 *)sph->display + 0xC4) != -1
        && *(struct nuinstanim_s **)((s8 *)sph->display + 0xC4) != NULL) {
        return *(struct nuinstanim_s **)((s8 *)sph->display + 0xC4);
    }
    return NULL;
}

s32 fn_80013890(void *arg0, void *arg1) {
    s32 temp_r9;
    s32 temp_r9_2;

    temp_r9 = (*(s32 *)((s8 *)(arg0) + (4)));
    if ((temp_r9 != 0) && (temp_r9 == (s32) (*(s32 *)((s8 *)(arg1) + (4))))) {
        return 1;
    }
    temp_r9_2 = (*(s32 *)((s8 *)(arg0) + (8)));
    if (temp_r9_2 != 0 && temp_r9_2 == (s32) (*(s32 *)((s8 *)(arg1) + (8)))) {
        return 1;
    }
    return 0;
}

struct nugspline_s *NuSplineFind(struct nugscn_s *scene, const char *name) {
    struct nugspline_s *spline;
    s32 i;

    if (scene != NULL) {
        spline = scene->splines;
        for (i = 0; i < scene->numsplines; i++, spline++) {
            if (NuStrICmp(name, spline->name) == 0) {
                return spline;
            }
        }
    }
    return NULL;
}

/* Formats into a scratch buffer and returns the widest line in fixed-point pixels;
 * "#h", "#d" and digit runs closed by '#' are inline codes with no width. */
s32 fn_8001394C(char *fmt, void *args)
{
    struct nutxtglyph_s *glyph;
    s32 w;
    char *q;
    u8 c;

    w = 0;
    lbl_8040AD08 = 0;
    lbl_8040AD0C = lbl_8040AD04 >> 3;
    if (lbl_80407BC0 != NULL) {
        vsprintf(lbl_8020A158, fmt, args);
        for (lbl_8040A2EC = lbl_8020A158; *lbl_8040A2EC != 0; lbl_8040A2EC++) {
            switch (*lbl_8040A2EC) {
            case '\r':
            case '\n':
                lbl_8040AD08 = (lbl_8040AD08 < w) ? w : lbl_8040AD08;
                w = 0;
                lbl_8040AD0C += lbl_8040AD04 >> 3;
                continue;
            case '#':
                q = lbl_8040A2EC + 1;
                if (tolower(*q) == 'h') {
                    q++;
                }
                if (tolower(*q) == 'd') {
                    q++;
                }
                while (isdigit(*q) != 0) {
                    q++;
                }
                if (*q == '#') {
                    lbl_8040A2EC = q;
                    continue;
                }
                break;
            }
            c = *lbl_8040A2EC;
            if (lbl_80407E00 != 0) {
                c = toupper(c);
            }
            c = lbl_80407BC0->map[c];
            if (c != 0xFF) {
                glyph = lbl_80407BC0->glyph;
                w += (((glyph[c].w - 1) << 4) * lbl_80407BCC) >> 4;
            } else {
                w += (((lbl_80407BC0->glyph[0].w - 1) << 4) * lbl_80407BCC) >> 4;
            }
        }
        lbl_8040AD08 = (lbl_8040AD08 < w) ? w : lbl_8040AD08;
    }
    return lbl_8040AD08;
}

extern void (*lbl_80407B1C)(void);             /* critical section enter */
extern void (*lbl_80407B20)(void);             /* critical section leave */

#define FONT_COLOUR(rgba) ((unsigned char)(rgba)[3] << 24 | (unsigned char)(rgba)[2] << 16 | (unsigned char)(rgba)[1] << 8 | ((rgba)[0] & 0xFF))

extern int vscale_x asm("lbl_80407BD4");
extern int vNuFntICGap asm("lbl_80407BC8");
extern NUFNT *NuFntCur asm("lbl_80407BC0");
extern int fnt_fg_rgba[4] asm("lbl_801B14D8");
extern int nurndr_pixel_height asm("lbl_8040AD2C");
extern int PS2_VREZ_H asm("lbl_8040AD24");
extern int nurndr_pixel_width asm("lbl_8040AD28");
extern int PS2_VREZ_W asm("lbl_8040AD20");
extern int crsr_y asm("lbl_80407BE0");
extern int crsr_x asm("lbl_80407BDC");
extern void NuRndrRectUV2di(int x, int y, int w, int h, float umin, float vmin, float umax, float vmax, int colour,
    NUMTL *mtl) asm("fn_80027868");
extern int NuFntICGap asm("lbl_80407BC4");
extern int NuFntFixedWidthNumerals asm("lbl_8040AD10");
extern int vscale_y asm("lbl_80407BD8");

int NuFntPrintChar(char ch) {
    NUFNT *font;
    NUFNTCHAR *glyph;
    NUFNTCHAR *zero;
    int index;
    int width;
    int height;
    int step;
    int zero_width;
    int zero_step;
    int offset;

    font = NuFntCur;
    zero_width = 0;
    offset = 0;
    if (font) {
        index = font->chrix[(unsigned char)ch];
        if (index != NO_GLYPH) {
            glyph = &font->chars[index];
            width = (glyph->w << 4) * vscale_x >> 4;
            height = ((glyph->h - 1) << 3) * vscale_y >> 4;
            step = ((glyph->w + NuFntICGap) << 4) * vscale_x >> 4;

            if (NuFntFixedWidthNumerals && ch >= '0' && ch <= '9') {
                zero = &font->chars[font->chrix['0']];
                if (zero) {
                    zero_width = (zero->w << 4) * vscale_x >> 4;
                    zero_step = ((zero->w + NuFntICGap) << 4) * vscale_x >> 4;
                }
                offset = (zero_width - width) >> 1;
            }
            NuRndrRectUV2di((crsr_x + offset) * PS2_VREZ_W / nurndr_pixel_width,
                crsr_y * PS2_VREZ_H / nurndr_pixel_height,
                            width * PS2_VREZ_W / nurndr_pixel_width, height * PS2_VREZ_H / nurndr_pixel_height, glyph->x1, glyph->y1, glyph->x2, glyph->y2,
                            FONT_COLOUR(fnt_fg_rgba), NuFntCur->mtl);
            if (zero_width) {
                step = zero_step;
            }
        } else {
            step = ((font->chars[0].w + vNuFntICGap) << 4) * vscale_x >> 4;
        }
        return step;
    }
    return 0;
}

#define LARGER(a, b) ((b) > (a) ? (b) : (a))

extern int NuFntPrintLength asm("lbl_8040AD08");
extern int NuFntPrintChar_(char ch) asm("NuFntPrintChar");
extern int nufnt_upcase asm("lbl_80407E00");
extern int colour_codes[] asm("lbl_80312950");
extern int num_colour_codes asm("lbl_80407BE4");
extern int isdigit_() asm("isdigit");
extern int sscanf(char *text, char *format, ...);
extern unsigned char NuToLower(unsigned char c);
extern int NuFntPrintHeight asm("lbl_8040AD0C");
extern int NuFntHeight asm("lbl_8040AD04");

static inline FORCE_INLINE void set_colour(int colour) {
    fnt_fg_rgba[0] = colour & 0xFF;
    fnt_fg_rgba[1] = colour >> 8 & 0xFF;
    fnt_fg_rgba[2] = colour >> 16 & 0xFF;
    fnt_fg_rgba[3] = colour >> 24 & 0xFF;
}

int NuFntPrintV(char *format, va_list arguments) {
    char text[1024];
    char *p;
    char *code;
    char ch;
    float width = 0.0f;
    float start_x;
    float advance;
    int colour;
    int half;
    int twice;
    int index;

    NuFntPrintLength = 0;
    NuFntPrintHeight = NuFntHeight >> 3;
    if (NuFntCur) {
        vsprintf(text, format, arguments);
        start_x = crsr_x;
        for (p = text; *p; p++) {
            switch (*p) {
            case '\n':
                crsr_y += NuFntPrintHeight;
                crsr_x = start_x;
                NuFntPrintLength = LARGER(NuFntPrintLength, width);
                NuFntPrintHeight += NuFntPrintHeight;
                width = 0.0f;
                break;
            case '\r':
                crsr_y += NuFntPrintHeight;
                crsr_x = 0;
                NuFntPrintLength = LARGER(NuFntPrintLength, width);
                NuFntPrintHeight += NuFntPrintHeight;
                width = 0.0f;
                break;
            case '\t':
                break;
            case '#':

                code = p + 1;
                half = 0;
                if (NuToLower(*code) == 'h') {
                    half = 1;
                    code++;
                }
                twice = 0;
                if (NuToLower(*code) == 'd') {
                    twice = 1;
                    code++;
                }
                index = 1;
                if (NuToLower(code[0]) == '0' && NuToLower(code[1]) == 'x') {
                    index = 0;
                    sscanf(code, "0x%x", &colour);
                    code += 10;
                } else {
                    colour = 0;
                    while (isdigit_(*code)) {
                        colour *= 10;
                        colour += *code - '0';
                        code++;
                    }
                }

                if (*code == '#') {
                    if (index && colour < num_colour_codes) {
                        set_colour(colour_codes[colour]);
                    } else {
                        set_colour(colour);
                    }
                    if (half) {
                        fnt_fg_rgba[0] >>= 1;
                        fnt_fg_rgba[1] >>= 1;
                        fnt_fg_rgba[2] >>= 1;
                        fnt_fg_rgba[3] >>= 1;
                    }
                    if (twice) {
                        fnt_fg_rgba[0] <<= 1;
                        fnt_fg_rgba[1] <<= 1;
                        fnt_fg_rgba[2] <<= 1;
                        fnt_fg_rgba[3] <<= 1;
                    }
                    p = code;
                    break;
                }
            default:
                ch = *p;
                if (nufnt_upcase) {
                    ch = toupper(ch);
                }
                advance = NuFntPrintChar_(ch);
                width += advance;
                crsr_x += (int)advance;
                NuFntPrintLength = LARGER(NuFntPrintLength, width);
                break;
            }
        }
    }
    return NuFntPrintLength;
}

/* Retail .rodata 0x8018FBC8..0x8018FBD0 (stripped/unmatched pool). */
static const u32 unk_8018FBC8[2] __attribute__((section(".rodata"))) = { 0x43300000, 0x80000000 };

void fn_800140EC(struct nutxtfont_s *f)
{
    s32 t;

    if (f != NULL) {
        if (lbl_80407E04 == NULL) {
            lbl_80407E04 = f;
        }
    } else {
        f = lbl_80407E04;
    }
    t = ((f->h << 3) * lbl_80407BD0) >> 4;
    lbl_80407BC0 = f;
    lbl_8040AD1C = ((f->h << 3) * lbl_80407BD8) >> 4;
    lbl_8040AD04 = t;
    lbl_80407BC4 = (f->gap * lbl_80407BCC) >> 4;
    lbl_80407BC8 = (f->gap * lbl_80407BD4) >> 4;
    lbl_8040AD14 = ((f->w << 3) * lbl_80407BD0) >> 4;
    lbl_8040AD18 = ((f->w << 3) * lbl_80407BD8) >> 4;
}

/* NONMATCHING 9/37: scheduling of the scale divides and stores; see config/plan.toml. */
void fn_80014180(s32 sx, s32 sy)
{
    lbl_80407BCC = sx;
    lbl_80407BD0 = sy;
    lbl_80407BD4 = sx * lbl_8040AD28 / lbl_8040AD20;
    lbl_80407BD8 = sy * lbl_8040AD2C / lbl_8040AD24;
    lbl_8040AD18 = (lbl_80407BC0->w << 3) * lbl_80407BD8 >> 4;
    lbl_80407BC8 = (lbl_80407BC0->gap * lbl_80407BD4) >> 4;
    lbl_8040AD1C = (lbl_80407BC0->h << 3) * lbl_80407BD8 >> 4;
    lbl_8040AD04 = (lbl_80407BC0->h << 3) * lbl_80407BD0 >> 4;
    lbl_8040AD14 = (lbl_80407BC0->w << 3) * lbl_80407BD0 >> 4;
    lbl_80407BC4 = (lbl_80407BC0->gap * lbl_80407BCC) >> 4;
}

void fn_80014214(s32 a, s32 b)
{
    lbl_80407BE0 = b * lbl_8040AD2C / lbl_8040AD24 - lbl_8040AD18;
    lbl_80407BDC = a * lbl_8040AD28 / lbl_8040AD20;
}

void fn_80014248(u32 v)
{
    lbl_801B14D8[0] = v & 0xff;
    lbl_801B14D8[1] = (v >> 8) & 0xff;
    lbl_801B14D8[2] = (v >> 16) & 0xff;
    lbl_801B14D8[3] = v >> 24;
}

/* .bss: retail range, address order (tools/bss_promote.py) */
char lbl_8020A158[0x400 / sizeof(char)] __attribute__((section(".bss")));
