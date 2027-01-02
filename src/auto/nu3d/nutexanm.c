#include "types.h"
#include "game/levels.h"

#include "lsw/nudlisttypes.h"
#include "lsw/nutexanm.h"

/* Retail .rodata 0x8018FBD0..0x8018FC48 (stripped/unmatched pool). */
static const u32 unk_8018FBD0[30] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E7533,
    0x642F6E67, 0x635F6F62, 0x6A2F2E2E, 0x2F6E7574, 0x6578616E, 0x6D2E6300,
};

static const char lbl_8018FC48[] = "unknown condition code %d";

/* Retail .rodata 0x8018FC64..0x8018FCF0 (stripped/unmatched pool). */
static const u32 unk_8018FC64[35] = {
    0x756E6B6E, 0x6F776E20, 0x636F6E64, 0x6974696F, 0x6E202725, 0x73272061, 0x74206C69, 0x6E652025,
    0x64000000, 0x54657820, 0x416E696D, 0x20417373, 0x656D626C, 0x65722046, 0x6174616C, 0x20457272,
    0x6F723A20, 0x746F6F20, 0x6D616E79, 0x206C6162, 0x656C7300, 0x54657820, 0x416E696D, 0x20417373,
    0x656D626C, 0x65722046, 0x6174616C, 0x20457272, 0x6F723A20, 0x746F6F20, 0x6D616E79, 0x20676C6F,
    0x62616C20, 0x6C616265, 0x6C730000,
};

/* strings that retail pools ahead of the code's literals (0x8018FC1C..0x8018FCF0) */
extern const char lbl_8018FC1C[];
extern const char lbl_8018FC64[];
extern const char lbl_8018FC88[];
extern const char lbl_8018FCB8[];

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
void NuTexAnimEnvProc(NUTEXANIMENV *env);

extern s32 lbl_8040A30C;
extern f32 lbl_8040A308;
extern s16 lbl_8040A310;
extern void NuStrCpy(char *dst, const char *src);
extern void *(*NuErrorProlog(s32 *file, s32 line))(const char *fmt, ...);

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
        NuErrorProlog((s32 *)lbl_8018FC1C, 0x249)(lbl_8018FC88);
    }
    NuStrCpy(lbl_8020A558[lbl_8040A2F0++], name);
    return lbl_8040A2F0 - 1;
}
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
        NuErrorProlog((s32 *)lbl_8018FC1C, 0x22C)(lbl_8018FC64, (char *)fp + 0x30A, *(s32 *)((char *)fp + 0x50C));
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
        NuErrorProlog((s32 *)lbl_8018FC1C, 0x25E)(lbl_8018FCB8);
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

void fn_80014274(struct nutexanimprog_s *p)
{
    s16 pc;
    s32 lp;

    pc = 0;
    while (pc < p->eop) {
        switch (p->code[pc]) {
        case 2:
            pc += 4;
            break;
        case 3:
            pc += 5;
            break;
        case 4:
            pc += 3;
            break;
        case 5:
        case 6:
            break;
        case 7:
            pc += 3;
            break;
        case 11:
            lp = pc + 3;
            pc += 4;
            p->code[lp] = lbl_80312D50[p->code[lp]];
            break;
        case 9:
            lp = pc + 1;
            pc += 2;
            p->code[lp] = lbl_80312D50[p->code[lp]];
            break;
        case 10:
            lp = pc + 1;
            pc += 2;
            p->code[lp] = lbl_80312D50[p->code[lp]];
            break;
        case 12:
            pc += 1;
            break;
        case 13:
            pc += 3;
            break;
        case 14:
            pc += 1;
            break;
        case 15:
            pc += 3;
            break;
        case 16:
            pc += 1;
            break;
        case 17:
            pc += 2;
            break;
        case 0:
            pc += 2;
            break;
        case 1:
            pc += 2;
            break;
        }
    }
}

void fn_800143B8(void *fp)
{
    s32 a = NuFParGetInt(fp);
    s32 b = NuFParGetInt(fp);
    s32 c = NuFParGetInt(fp);
    s32 d = NuFParGetInt(fp);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = 3;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = a;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = b;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = c;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = d;
}

void pftaWait(void *fp)
{
    s32 a = NuFParGetInt(fp);
    s32 b = NuFParGetInt(fp);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = 4;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = (s32)((f32)a * 0.016666668f * 4096.0f);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = (s32)((f32)b * 0.016666668f * 4096.0f);
}

void pftaRate(void *fp)
{
    s32 a = NuFParGetInt(fp);
    s32 b = NuFParGetInt(fp);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = 7;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = (s32)((f32)a * 0.016666668f * 4096.0f);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = (s32)((f32)b * 0.016666668f * 4096.0f);
}

/* Retail .rodata 0x8018FD10..0x8018FDB0 (stripped/unmatched pool). */
static const u32 unk_8018FD10[40] = {
    0x78726566, 0, 0x78646566, 0, 0x73637269, 0x70746E61, 0x6D650000, 0x656E6400,
    0x756E7469, 0x6C746578, 0, 0x72657065, 0x6E640000, 0x72657065, 0x61740000, 0x72657400,
    0x676F7375, 0x62000000, 0x62746578, 0, 0x676F746F, 0, 0x6C616265, 0x6C000000,
    0x6F666600, 0x6F6E0000, 0x72617465, 0, 0x77616974, 0, 0x74657861, 0x646A7200,
    0x74657861, 0x646A0000, 0x74657872, 0, 0x74657800, 0x73637269, 0x70746D61, 0x736B0000,
};

/* Pool of asm-only fn_80014EC0, NuTexAnimEnvProc (retail .rodata 0x8018FDB0..0x8018FF24). */
static const char unk_8018FDB0[] = "TexAnimBuffer overflow while reading %s - you're gonna need a bigger buffer!";

void fn_800146AC(void *fp)
{
    s32 idx;

    NuFParGetWord(fp);
    idx = XDefLabTabFind((char *)fp + 0x30A);
    lbl_8040A2F8->xdef_ids[lbl_8040A2F8->xdef_cnt] = idx;
    lbl_8040A2F8->xdef_addrs[lbl_8040A2F8->xdef_cnt] = lbl_8040A2F8->eop;
    lbl_8040A2F8->xdef_cnt++;
}

void fn_800147CC(void *fp)
{
    s32 idx;

    NuFParGetWord(fp);
    idx = LabTabFind((char *)fp + 0x30A);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = 9;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = idx;
}

void fn_800148F4(void *fp)
{
    s32 idx;

    NuFParGetWord(fp);
    idx = XDefLabTabFind((char *)fp + 0x30A);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = 0x11;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = idx;
}

/* pftaBtex (opcode 0xB: condition, value, label) with ParGetCC inlined. */
void pftaBtex(void *fp)
{
    s32 cc;
    s32 val;
    s32 idx;

    cc = ParGetCCInline(fp);
    val = NuFParGetInt(fp);
    NuFParGetWord(fp);
    idx = LabTabFind((char *)fp + 0x30A);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = 0xB;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = cc;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = val;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = idx;
}

void fn_80014C5C(void *fp)
{
    s32 idx;

    NuFParGetWord(fp);
    idx = LabTabFind((char *)fp + 0x30A);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = 0xA;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = idx;
}

/* pftaUntiltex (opcode 0xF: condition, value) with ParGetCC inlined. */
void pftaUntiltex(void *fp)
{
    s32 cc = ParGetCCInline(fp);
    s32 val = NuFParGetInt(fp);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = 0xF;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = cc;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = val;
}

extern void (*lbl_80407B1C)(void);             /* critical section enter */
extern void (*lbl_80407B20)(void);             /* critical section leave */

#define FILE_NAME lbl_8018FC1C
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

enum {
    TA_TEX, TA_TEXRAND, TA_TEXADJ, TA_TEXADJRAND, TA_WAIT, TA_RATE = 7, TA_GOTO = 9, TA_GOSUB, TA_BTEX,
    TA_RET, TA_REPEAT, TA_REPEND, TA_UNTILTEX, TA_END, TA_XREF
};

enum { TA_EQ, TA_LT, TA_GT, TA_LE, TA_GE, TA_NE };

extern ErrorFunction *NuErrorProlog_(char *file, int line) asm("NuErrorProlog");
extern int NuRand(int *state);
extern void NuMtlChanged() asm("fn_80032AB0");
extern int nta_iframetime asm("lbl_8040A30C");
extern int nta_sig_on asm("lbl_8040A2FC");
extern int nta_sig_off asm("lbl_8040A300");
extern short nta_script_mask asm("lbl_8040A310");
extern NuTexAnimList *ntal_first asm("lbl_80407BF4");

static inline void NuTexAnimXCall(int label, NUTEXANIMENV *sender) {
    NuTexAnimList *node;
    NUTEXANIM *anim;
    NUTEXANIMENV *env;
    NUTEXANIMPROG *prog;
    int i;

    for (node = ntal_first; node; node = node->next) {
        for (anim = node->head; anim; anim = anim->succ) {
            env = anim->env;
            if (env && env != sender && (prog = env->prog) && prog->xdef_cnt) {
                for (i = 0; i < prog->xdef_cnt; i++) {
                    if (prog->xdef_ids[i] == label) {
                        env->pc = prog->xdef_addrs[i];
                        env->pause_cnt = 0;
                        env->ra_ix = 0;
                        env->rep_ix = 0;
                        break;
                    }
                }
            }
        }
    }
}

static inline int EvalVars(int texture, int condition, int value) {
    switch (condition) {
    case TA_EQ:
        if (texture == value) {
            return 1;
        }
        break;
    case TA_LT:
        if (texture < value) {
            return 1;
        }
        break;
    case TA_GT:
        if (texture > value) {
            return 1;
        }
        break;
    case TA_LE:
        if (texture <= value) {
            return 1;
        }
        break;
    case TA_GE:
        if (texture >= value) {
            return 1;
        }
        break;
    case TA_NE:
        if (texture != value) {
            return 1;
        }
        break;
    default:
        NuErrorProlog_(FILE_NAME, 510)(lbl_8018FC48, condition);
        break;
    }
    return 0;
}

void NuTexAnimEnvProc(NUTEXANIMENV *env) {
    NUTEXANIMPROG *prog = env->prog;
    int i;
    int texture;
    int step;
    int done = 0;
    NuTexAnimCode *code;
    NUMTL *mtl;

    if (!prog || !(short)(prog->scriptmask & nta_script_mask)) {
        return;
    }
    mtl = env->mtl;

    if (nta_sig_off & prog->off_mask) {
        for (i = 0; i < NTA_SIGNALS; i++) {
            if ((nta_sig_off & (1U << i)) & prog->off_mask) {
                env->pc = prog->off_sig[i];
                env->pause_cnt = 0;
                env->ra_ix = 0;
                env->rep_ix = 0;
                break;
            }
        }
    }
    if (nta_sig_on & prog->on_mask) {
        for (i = 0; i < NTA_SIGNALS; i++) {
            if ((nta_sig_on & (1U << i)) & prog->on_mask) {
                env->pc = prog->on_sig[i];
                env->pause_cnt = 0;
                env->ra_ix = 0;
                env->rep_ix = 0;
                break;
            }
        }
    }

    if (env->pause_cnt) {
        env->pause_cnt -= nta_iframetime;
    }
    if (env->pause_cnt <= 0) {
        code = &prog->code;
        do {
            switch (code->words[env->pc]) {
            case TA_TEX:
                env->tex_ix = code->words[env->pc + 1];
                mtl->tid = env->tids[env->tex_ix];
                NuMtlChanged(mtl);
                env->pc += 2;
                env->pause_cnt += env->pause;
                if (env->pause_r) {
                    env->pause_cnt += NuRand(0) % env->pause_r;
                }
                done = 1;
                break;
            case TA_TEXRAND:
                env->tex_ix = NuRand(0) % code->words[env->pc + 1];
                mtl->tid = env->tids[env->tex_ix];
                NuMtlChanged(mtl);
                env->pc += 2;
                env->pause_cnt += env->pause;
                if (env->pause_r) {
                    env->pause_cnt += NuRand(0) % env->pause_r;
                }
                done = 1;
                break;
            case TA_TEXADJ:
                texture = MIN(code->words[env->pc + 3], MAX(code->words[env->pc + 2],
                    env->tex_ix + code->words[env->pc + 1]));
                env->tex_ix = texture;
                mtl->tid = env->tids[texture];
                NuMtlChanged(mtl);
                env->pc += 4;
                env->pause_cnt += env->pause;
                if (env->pause_r) {
                    env->pause_cnt += NuRand(0) % env->pause_r;
                }
                done = 1;
                break;
            case TA_TEXADJRAND:
                step = code->words[env->pc + 2] - code->words[env->pc + 1] + 1;
                step = NuRand(0) % step + code->words[env->pc + 1];
                texture = MIN(code->words[env->pc + 4], MAX(code->words[env->pc + 3], env->tex_ix + step));
                env->tex_ix = texture;
                mtl->tid = env->tids[texture];
                NuMtlChanged(mtl);
                env->pc += 5;
                env->pause_cnt += env->pause;
                if (env->pause_r) {
                    env->pause_cnt += NuRand(0) % env->pause_r;
                }
                done = 1;
                break;
            case TA_WAIT:
                env->pause_cnt += code->words[env->pc + 1];
                if (code->words[env->pc + 2]) {
                    env->pause_cnt += NuRand(0) % code->words[env->pc + 2];
                }
                env->pc += 3;
                done = 1;
                break;
            case TA_RATE:
                env->pause = code->words[env->pc + 1];
                env->pause_r = code->words[env->pc + 2];
                env->pc += 3;
                break;
            case TA_GOTO:
                env->pc = code->words[env->pc + 1];
                break;
            case TA_BTEX:
                if (EvalVars(env->tex_ix, code->words[env->pc + 1], code->words[env->pc + 2])) {
                    env->pc = code->words[env->pc + 3];
                } else {
                    env->pc += 4;
                }
                break;
            case TA_GOSUB:
                if (env->ra_ix >= NTA_STACK) {
                    NuErrorProlog_(FILE_NAME, 1136)("TexAnim Processor Alert: Call Stack Overflow at (%d)", env->pc);
                }
                env->ra[env->ra_ix++] = env->pc + 2;
                env->pc = code->words[env->pc + 1];
                break;
            case TA_RET:
                if (!env->ra_ix) {
                    NuErrorProlog_(FILE_NAME, 1144)("TexAnim Processor Alert: Call Stack Underflow at (%d)", env->pc);
                }
                env->pc = env->ra[--env->ra_ix];
                break;
            case TA_REPEAT:
                if (env->rep_ix >= NTA_STACK) {
                    NuErrorProlog_(FILE_NAME, 1152)("TexAnim Processor Alert: Too Many Nested Repeat Loops at (%d)",
                        env->pc);
                }
                env->rep_count[env->rep_ix] = code->words[env->pc + 1];
                if (code->words[env->pc + 2]) {
                    env->rep_count[env->rep_ix] += NuRand(0) % code->words[env->pc + 2];
                }
                env->pc += 3;
                env->rep_start[env->rep_ix++] = env->pc;
                break;
            case TA_REPEND:
                if (!env->rep_ix) {
                    NuErrorProlog_(FILE_NAME, 1162)("TexAnim Processor Alert: REPEND without REPEAT at (%d)", env->pc);
                }
                if (!env->rep_count[env->rep_ix - 1]) {
                    env->rep_ix--;
                    env->pc++;
                } else {
                    env->pc = env->rep_start[env->rep_ix - 1];
                    env->rep_count[env->rep_ix - 1]--;
                }
                break;
            case TA_UNTILTEX:
                if (!env->rep_ix) {
                    NuErrorProlog_(FILE_NAME, 1176)("TexAnim Processor Alert: UNTILTEX without REPEAT at (%d)",
                        env->pc);
                }
                if (EvalVars(env->tex_ix, code->words[env->pc + 1], code->words[env->pc + 2])
                    || !env->rep_count[env->rep_ix - 1]) {
                    env->pc += 3;
                    env->rep_ix--;
                } else {
                    env->pc = env->rep_start[env->rep_ix - 1];
                    env->rep_count[env->rep_ix - 1]--;
                }
                break;
            case TA_END:
                done = 1;
                break;
            case TA_XREF:
                NuTexAnimXCall(code->words[env->pc + 1], env);
                env->pc += 2;
                break;
            }
        } while (!done);
    }
    if (env->pause_cnt < 0) {
        env->pause_cnt = 0;
    }
}

void NuTexAnimProgSysInit(void)
{
    s32 i;

    lbl_80407BF0 = NULL;
    for (i = 0; i < 63; i++) {
        lbl_80312E50[i].succ = &lbl_80312E50[i + 1];
    }
    lbl_80407BF8 = &lbl_80312E50[0];
    lbl_8040A2FC = 0;
    lbl_80407BF4 = NULL;
    lbl_8040A2F4 = 0;
    lbl_8040A304 = 0;
    lbl_8040A300 = 0;
    lbl_80312E50[i].succ = NULL;
}

struct nutexanimprog_s *NuTexAnimProgFind(char *name)
{
    struct nutexanimprog_s *p;

    p = lbl_80407BF0;
    while (p != NULL) {
        if (strcasecmp(name, p->name) == 0) {
            break;
        }
        p = p->succ;
    }
    return p;
}

s32 NuTexAnimEnvCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_r0;
    s32 var_r3;

    if (arg0 != NULL) {
        var_r3 = (*arg0 + 3) & 0xFFFFFFFC;
        *arg0 = var_r3 + 0xEC;
    } else {
        var_r3 = NuMemAlloc(0xEC, (s32 *)lbl_8018FC1C, 0x1BD);
    }
    if (var_r3 != 0) {
        (*(s32 *)((s8 *)(var_r3) + (0))) = arg3;
        (*(s32 *)((s8 *)(var_r3) + (4))) = 0;
        (*(s32 *)((s8 *)(var_r3) + (0x88))) = 0;
        (*(s32 *)((s8 *)(var_r3) + (0xCC))) = 0;
        (*(s32 *)((s8 *)(var_r3) + (0xD0))) = 0;
        (*(s32 *)((s8 *)(var_r3) + (0xD4))) = 0;
        (*(s32 *)((s8 *)(var_r3) + (0xD8))) = 0;
        (*(s32 *)((s8 *)(var_r3) + (0xDC))) = arg1;
        (*(s32 *)((s8 *)(var_r3) + (0xE0))) = arg2;
        (*(s32 *)((s8 *)(var_r3) + (0xE4))) = 0;
        if (arg0 != NULL) {
            var_r0 = (*(s32 *)((s8 *)(var_r3) + (0xE8))) & 0x7FFFFFFF;
        } else {
            var_r0 = (*(s32 *)((s8 *)(var_r3) + (0xE8))) | 0x80000000;
        }
        (*(s32 *)((s8 *)(var_r3) + (0xE8))) = var_r0;
    }
    return var_r3;
}
void NuTexAnimSetSignals(u32 s)
{
    u32 old = lbl_8040A304;
    u32 x;
    lbl_8040A304 = s;
    x = s ^ old;
    lbl_8040A2FC = x & s;
    lbl_8040A300 = x & ~s;
}

void fn_80015D60(struct nutexanim_s *nta)
{
    if (nta->env != NULL && nta->env->dynalloc) {
        NuMemFree(nta->env, (s32 *)lbl_8018FC1C, 0x1A1);
    }
    if (nta->dynalloc) {
        NuMemFree(nta, (s32 *)lbl_8018FC1C, 0x566);
    }
}

void NuTexAnimAddList(struct nutexanim_s *nta)
{
    struct nutexanimlist_s *entry;

    lbl_80407B1C();
    entry = lbl_80407BF8;
    if (entry != NULL) {
        lbl_80407BF8 = entry->succ;
        entry->prev = NULL;
        entry->nta = nta;
        entry->succ = lbl_80407BF4;
        if (lbl_80407BF4 != NULL) {
            lbl_80407BF4->prev = entry;
        }
        lbl_80407BF4 = entry;
    }
    lbl_80407B20();
}

void NuTexAnimRemoveList(struct nutexanim_s *nta)
{
    struct nutexanimlist_s *cur;

    lbl_80407B1C();
    for (cur = lbl_80407BF4; cur != NULL; cur = cur->succ) {
        if (cur->nta == nta) {
            if (cur->succ != NULL) {
                cur->succ->prev = cur->prev;
            }
            if (cur->prev != NULL) {
                cur->prev->succ = cur->succ;
            } else {
                lbl_80407BF4 = cur->succ;
            }
            cur->succ = lbl_80407BF8;
            lbl_80407BF8 = cur;
            lbl_80407B20();
            return;
        }
    }
    lbl_80407B20();
}

void fn_80015EFC(void)
{
    struct nutexanimlist_s *list;
    struct nutexanim_s *nta;

    lbl_8040A30C = 0x44;
    lbl_8040A308 = 0.016666668f;
    lbl_8040A310 = -1;
    for (list = lbl_80407BF4; list != NULL; list = list->succ) {
        for (nta = list->nta; nta != NULL; nta = nta->succ) {
            if (nta->env != NULL) {
                NuTexAnimEnvProc(nta->env);
            }
        }
    }
}

/* Retail .rodata 0x8018FF28..0x8018FF7C (stripped/unmatched pool). */
static const u32 unk_8018FF28[21] = {
    0x45800000, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F,
    0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54,
    0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100,
};

void fn_80015F7C(void *fp)
{
    lbl_8040A2F8->mask = NuFParGetInt(fp);
}

void pftaTex(void *fp)
{
    s32 tex = NuFParGetInt(fp);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = 0;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = tex;
}

void fn_80016000(void *fp)
{
    s32 a = NuFParGetInt(fp);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = 1;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = a;
}

void pftaTexAdj(void *fp)
{
    s32 a = NuFParGetInt(fp);
    s32 b = NuFParGetInt(fp);
    s32 c = NuFParGetInt(fp);
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = 2;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = a;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = b;
    lbl_8040A2F8->code[lbl_8040A2F8->eop++] = c;
}

void fn_8001610C(void *fp)
{
    s32 sig = NuFParGetInt(fp);
    lbl_8040A2F8->on_sig[sig] = lbl_8040A2F8->eop;
    lbl_8040A2F8->on_mask |= 1 << sig;
}

void fn_80016154(void *fp)
{
    s32 sig = NuFParGetInt(fp);
    lbl_8040A2F8->off_sig[sig] = lbl_8040A2F8->eop;
    lbl_8040A2F8->off_mask |= 1 << sig;
}

void fn_8001619C(void *fp)
{
    s32 idx;

    NuFParGetWord(fp);
    idx = LabTabFind((char *)fp + 0x30A);
    lbl_80312D50[idx] = lbl_8040A2F8->eop;
}

/* .bss: retail range, address order (tools/bss_promote.py) */
char lbl_8020A558[64][21] __attribute__((section(".bss")));
char lbl_8020AA98[256][21] __attribute__((section(".bss")));

extern void *memset();
extern void *NuFParCreate(const char *fname);
extern void NuFParPushCom(void *fp, void *comtab);
extern s32 fn_80006398(void *fp);
extern s32 NuWaterRender(void *fp);
extern void NuFParDestroy(void *fp);
extern u8 lbl_801B14E8[];

struct nutexanimprog_load_s {
    struct nutexanimprog_load_s *succ; /* 0x000 */
    struct nutexanimprog_load_s *prev; /* 0x004 */
    char name[32];                     /* 0x008 */
    s32 on_sig[32];                    /* 0x028 */
    s32 off_sig[32];                   /* 0x0A8 */
    u32 on_mask;                       /* 0x128 */
    u32 off_mask;                      /* 0x12C */
    s16 xdef_ids[32];                  /* 0x130 */
    s16 xdef_addrs[32];                /* 0x170 */
    s32 xdef_cnt;                      /* 0x1B0 */
    s16 eop;                           /* 0x1B4 */
    u8 dynalloc : 1;                   /* 0x1B6 */
    s16 mask;                          /* 0x1B8 */
    s16 code[1];                       /* 0x1BA */
};

struct nufpar_min_s {
    u8 pad0[0x30A];
    char wbuff[0x100];
};

typedef union {
    void *voidptr;
    u32 intaddr;
    struct nutexanimprog_load_s *prog;
} texprogptr_t;

struct nutexanimprog_s *fn_80014EC0(const char *fname, texprogptr_t *buff, texprogptr_t *buffend)
{
    struct nufpar_min_s *fp;
    texprogptr_t p;
    struct nutexanimprog_load_s *prog;
    u32 end;
    s32 i;
    s32 len;
    u32 tmp;

    end = buffend->intaddr;
    if (buff != NULL) {
        p.voidptr = buff->voidptr;
        p.intaddr = (p.intaddr + 3) & ~3;
    } else {
        p.voidptr = NuMemAlloc(0x400, (s32 *)lbl_8018FC1C, 0x358);
        end = p.intaddr + 0x3FF;
    }

    memset(lbl_8020A558, 0, sizeof(lbl_8020A558));
    lbl_8040A2F0 = 0;
    prog = NULL;

    fp = (struct nufpar_min_s *)NuFParCreate(fname);
    if (fp != NULL) {
        prog = p.prog;
        NuFParPushCom(fp, lbl_801B14E8);
        if ((u32)(prog + 1) >= end) {
            NuErrorProlog((s32 *)lbl_8018FC1C, 0x366)(unk_8018FDB0, fname);
        }
        if (prog != NULL) {
            for (i = 0; i < 32; i++) {
                prog->on_sig[i] = prog->off_sig[i] = -1;
            }
            prog->eop = 0;
            prog->name[0] = 0;
            prog->dynalloc = 0;
            prog->on_mask = 0;
            prog->off_mask = 0;
            prog->xdef_cnt = 0;
            prog->mask = 1;
        }
        lbl_8040A2F8 = (struct nutexanimprog_s *)prog;
        while (fn_80006398(fp) != 0) {
            len = NuFParGetWord(fp);
            if (len != 0) {
                if (NuWaterRender(fp) == 0 && fp->wbuff[0] != 0) {
                    if (fp->wbuff[len - 1] == ':') {
                        fp->wbuff[len - 1] = 0;
                        lbl_80312D50[LabTabFind(fp->wbuff)] = lbl_8040A2F8->eop;
                    }
                }
            }
            if ((u32)&prog->code[prog->eop] >= end) {
                NuErrorProlog((s32 *)lbl_8018FC1C, 0x37A)(unk_8018FDB0, fname);
            }
        }
        tmp = (u32)&p.prog->code[p.prog->eop];
        p.intaddr = tmp;
        if (buff != NULL) {
            buff->intaddr = tmp;
        }
        NuFParDestroy(fp);
        fn_80014274((struct nutexanimprog_s *)prog);
        prog->succ = (struct nutexanimprog_load_s *)lbl_80407BF0;
        if (lbl_80407BF0 != NULL) {
            lbl_80407BF0->prev = (struct nutexanimprog_s *)prog;
        }
        prog->prev = NULL;
        lbl_80407BF0 = (struct nutexanimprog_s *)prog;
    }

    return (struct nutexanimprog_s *)prog;
}
