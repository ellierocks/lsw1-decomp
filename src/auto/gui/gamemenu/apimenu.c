#include "types.h"
#include "game/gamemenu.h"
#include "numath/numath.h"

#include "lsw/menutypes.h"

static const char unk_8019AFF8[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_8019B020[] = "VuMtxInitRot NOT fully implemented!";

static const u32 unk_8019B044[1] __attribute__((section(".rodata"))) = { 0 };

static const char unk_8019B048[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_8019B070[] = "VuMtxInitRot NOT fully implemented!";

static const u32 unk_8019B094[2] __attribute__((section(".rodata"))) = { 0x47616D65, 0 };

extern s32 lbl_8040889C;

extern s32 lbl_803D9020[];
extern s32 lbl_804088B0;

typedef struct {
    struct nuvec_s position;
    s32 id;
    char name[16];
    f32 lastEmission;
    f32 periodStart;
    f32 periodEnd;
    s16 rotation[3];
    u8 unk32;
    u8 unk33;
    s32 shotsRemaining;
    f32 unk38;
    u8 unk3C;
    u8 unk3D;
    u8 unk3E[2];
    f32 unk40;
    s16 unk44;
    s16 unk46;
    u8 unk48[0x6C - 0x48];
} Entry6C;
extern Entry6C lbl_803D8280[];

s32 NuStrNCmp(char *a, char *b, s32 n);
extern char lbl_803D5680[];

typedef struct {
    char name[16];
    s16 effectIds[8];
    s8 kinds[8];
    u8 numEffects;
    u8 unk29;
    s8 page;
    u8 unk2B;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 emissionRate;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 emissionPeriod;
    f32 emissionPeriodRandom;
    f32 emissionPause;
    f32 emissionPauseRandom;
    s16 unk68[6];
    s32 flags;
    s32 unk78;
    s32 unk7C;
    f32 unk80;
    f32 unk84;
    s32 unk88;
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    s32 unk98[4];
    u8 unkA8[4];
    f32 unkAC;
} PartType;

extern s32 lbl_804088AC;

int sprintf(char *, const char *, ...);
extern s32 lbl_80408234;
extern s32 lbl_80408A54;
extern char *lbl_80408B4C;
extern char *lbl_80408B50;
extern void (*lbl_80408C70)(void);

extern s32 lbl_80408A48;
extern f32 lbl_80408A50;

s32 Menu_Open(s32, s32, s32);
extern s32 lbl_8040821C;
extern s32 lbl_80408A3C;
extern s32 lbl_80408A44;
extern s32 lbl_80408C4C;

extern char *lbl_80408B34;
extern char *lbl_80408B40;
extern s32 lbl_80408A68;
extern s32 lbl_80408C50;
extern char *lbl_80408B78;
extern char *lbl_80408B84;
extern f32 lbl_8040AF18;
extern f32 lbl_80408A84;
extern char *lbl_80408AB0;
extern char *lbl_80408B18;
extern u8 lbl_80408A57;
void DrawMenuEntryEx(MENU *menu, char *text, unsigned char alpha);

extern char *lbl_80408B44;
extern char *lbl_80408B30;

extern char *lbl_80408B54;
extern char *lbl_80408B58;
extern char *lbl_80408B5C;

extern char *lbl_80408B48;

extern char lbl_803D992C[];
extern const char *lbl_80408AC8;
extern s32 lbl_8040A618, lbl_8040A61C, lbl_8040A620;
extern s32 lbl_80408AA0, lbl_80408AAC;
extern char *lbl_80408B68, *lbl_80408B6C;
void NuStrCpy(char *, const char *);

extern s32 lbl_80408A38;
extern s32 lbl_80408AA4;
extern char *lbl_80408B04, *lbl_80408B08;

extern char *lbl_80408B38, *lbl_80408B3C;

extern s32 lbl_80408C00, lbl_80408BFC, lbl_80408C04;
extern f32 lbl_80408C20;
extern s32 lbl_80408B8C;
extern char *lbl_80408AE8, *lbl_80408AFC, *lbl_80408AE0;

extern const char *lbl_80408AD0;
extern s32 lbl_80408BF4, lbl_80408BF8;
extern f32 lbl_80408C28;
extern s32 lbl_80408B90;
extern char *lbl_80408AE4, *lbl_80408ADC;

extern s32 lbl_80408C10, lbl_80408C0C, lbl_80408C14;
extern f32 lbl_80408C24;
extern s32 lbl_80408B94;
extern char *lbl_80408B60, *lbl_80408B2C, *lbl_80408B64;

extern const char *lbl_80408ACC;
extern s32 lbl_80408BC0, lbl_80408BC4, lbl_80408BC8, lbl_80408BCC;
extern f32 lbl_80408C18;
extern s32 lbl_80408BA0;
extern char *lbl_80408B24, *lbl_80408AF4, *lbl_80408AF0, *lbl_80408AD8;

extern s32 lbl_80408A3C, lbl_80408A20;
extern f32 lbl_8040945C, lbl_8040AF1C;
extern char *lbl_80408B0C;
extern s32 lbl_80408B80;

extern void *memset(void *, int, u32);
extern void *lbl_8040AEFC;
extern s32 lbl_80408888;
extern s32 lbl_8040888C;

typedef struct Part {
    u8 unk000[0x30];
    struct nuvec_s position;
    u8 unk03C[0x80 - 0x3C];
    struct nuvec_s velocity;
    struct nuvec_s boundsMin;
    struct nuvec_s boundsMax;
    struct nuvec_s hitPos;
    struct nuvec_s hitNormal;
    u8 unk0BC[0xD4 - 0xBC];
    void *owner;
    u8 unk0D8[0xDC - 0xD8];
    f32 radius;
    f32 hitRadius;
    u8 unk0E4[0xE8 - 0xE4];
    f32 gravity;
    u8 unk0EC[0xF4 - 0xEC];
    f32 step;
    f32 age;
    u8 unk0FC[0x104 - 0xFC];
    u32 flags;
    u8 unk108[0x114 - 0x108];
    s32 rotationRates[2];
    u8 unk11C[0x126 - 0x11C];
    u8 rotationAxes[2];
    u32 state;
    u8 special[0xC];
    s32 specialName;
    u8 unk13C[0x140 - 0x13C];
    u8 unk140[0xC];
    u8 unk14C[0xC];
    u8 unk158[0xC];
    u8 unk164[0xC];
    u8 unk170[0xC];
    u8 unk17C[0xC];
    u8 unk188[0x1A8 - 0x188];
    void (*kill)(struct Part *, s32);
    u8 unk1AC[0x1B8 - 0x1AC];
    s32 (*canReset)(struct Part *);
    u8 unk1BC[0x1C0 - 0x1BC];
    s32 *unk1C0;
    s32 *unk1C4;
    u8 unk1C8[0x1DC - 0x1C8];
    s32 unk1DC;
    u8 unk1E0[0x1E4 - 0x1E0];
    s32 debris;
    u8 unk1E8[0x1F4 - 0x1E8];
} Part;

s32 DebFreeInstantly(s32 *);
void rtlDynamicFree(s32);
void AddFiniteShotDebrisEffect(s32 *, s32, struct nuvec_s *, s32);

u32 NuRandInt(void);
f32 fn_8000C038(void);

f32 NuRandIntSeeded(s32 *);
extern s32 lbl_804088A0;
extern f32 lbl_804088A4;

extern s32 lbl_80408218;
extern s32 lbl_80408220;
extern s32 lbl_8040822C;
extern u16 lbl_80408BAA;
extern s32 lbl_8040AE0C;

s32 fn_80079050();

extern s32 lbl_803D9000[];
extern void (*lbl_80407B1C)(void);
extern void (*lbl_80407B20)(void);
extern s32 lbl_804088A8;

extern s32 lbl_8034705C[];
extern s32 lbl_80408A30;
extern s32 lbl_80408A4C;
extern s32 lbl_80408BB4;

static inline void MenuFrame_ResetRange(MenuFrame *m) {
    m->max10 = lbl_80408BAA - 1;
    m->max12 = 1;
    lbl_80408C4C = 0;
    lbl_80408A30 = 0;
}

extern s32 lbl_80408224;
extern s32 lbl_80408230;
extern s32 lbl_80408BF4;
extern f32 lbl_80408C3C;

void fn_800385A4(void);
extern s32 lbl_80408210;

extern f32 lbl_8019B110[];
extern f32 lbl_8019B114[];
extern f32 lbl_8019B120[];
extern void (*lbl_80408A60)(MenuFrame *);
extern void (*lbl_80408A64)(void);
extern s32 lbl_80408BE0;
extern f32 lbl_80408BE4;
extern f32 lbl_80408BE8;

extern void (*NuDebugMsgProlog(char *, int))(char *, ...);
extern s32 gRegisteredMenuDefinitionCount;
extern s32 lbl_80408A28;
extern s32 lbl_80408A58;
extern s32 lbl_80408A5C;
extern f32 lbl_80409458;

extern s32 lbl_80408BD0, lbl_80408BD4, lbl_80408BD8;
extern f32 lbl_80408C1C;
extern s32 lbl_80408B98;
extern char *lbl_80408AEC, *lbl_80408B20, *lbl_80408AF8, *lbl_80408B28, *lbl_80408AD4;

extern s32 lbl_80408B9C;
extern f32 lbl_80408C30;
extern char *lbl_80408AA8;

extern char *lbl_80408AB4;
extern char *lbl_80408AB8;
extern char *lbl_80408ABC;
extern char *lbl_80408AC0;
extern s32 lbl_80408BA8;
extern s32 lbl_80408C54;
extern s32 lbl_8040AF10;

extern struct nuvec_s lbl_803D9060;
extern Entry6C *lbl_804088C0;
extern PartType *lbl_804088C4;
extern s32 lbl_8040AF0C;

s32 NuSpecialDrawAt(void *, struct numtx_s *);
void fn_8002D9E8(void *, void *, void *, void *, void *, void *);
void fn_8002DAD0(void *);

typedef struct {
    u8 unk00[0xB4];
    char *name;
    u8 unkB8[0xD0 - 0xB8];
} PartSceneItem;

typedef struct {
    u8 unk00[0x6C];
    s32 count;
    PartSceneItem *items;
} PartSceneTable;

typedef struct {
    u8 unk00[0x1A0];
    PartSceneTable *table;
} PartScene;

void EdFileRead(char *buf, s32 len);
s32 EdFileReadChar(void);
f32 EdFileReadFloat(void);
s32 EdFileReadShort(void);
s32 EdFileReadUnsignedInt(void);
s32 LookupDebrisEffect(void *arg0);
s32 GetSfxIdN(char *name, s32 len);
extern PartScene *lbl_8040848C;
extern char lbl_801BB51C[];

static inline s32 Part_FindSceneEffect(char *name, PartScene *scene) {
    s32 i;

    if (*name == 0) {
        return -1;
    }
    if (NuStrNCmp(name, lbl_801BB51C, 0x10) == 0) {
        return 9999;
    }
    if (scene == NULL) {
        return -1;
    }
    for (i = 0; i < scene->table->count; i++) {
        if (NuStrNCmp(name, scene->table->items[i].name, 0x10) == 0) {
            return i;
        }
    }
    return -1;
}

#define PART_LOOKUP(dst, n, k, s) \
    if ((k) == 0) { (dst) = Part_FindSceneEffect(n, s); } \
    else if ((k) == 1) { (dst) = Part_FindSceneEffect(n, lbl_8040848C); } \
    else { (dst) = -1; }

void KillPart(Part *part, s32 reason);
/* The compiler pads the cast constant by four bytes. Use the retail label
 * for the final float so the following function starts at its retail offset. */
extern const f32 lbl_8019B7E8[];

/* Menu_RegisterDescriptors references these strings before the menu pools. */
static const char str_Menu_RegisterDescriptors_MenusUsed[] = "Menus used: %d";
static const char str_Menu_RegisterDescriptors_File[] = "../gameapi.legogc/gui/gamemenu/ngc_obj/../apimenu.c";

/* Menu_Open pool. */
static const u32 unk_8019B0E0[1] __attribute__((section(".rodata"))) = { 0 };

void Menu_CloseCurrent(void) {
    MenuFrame *m;
    MenuDef *d;

    if (gMenuDepth != 0) {
        m = &gMenuStack[gMenuDepth];
        if (gRegisteredMenuDefinitions[m->id].close != NULL) {
            gRegisteredMenuDefinitions[m->id].close(m);
        }
        if (m->id != -1) {
            d = &gRegisteredMenuDefinitions[m->id];
            if (d->sel8 != -1) {
                d->sel8 = m->sel8;
            }
            d = &gRegisteredMenuDefinitions[m->id];
            if (d->selA != -1) {
                d->selA = m->selA;
            }
        }
        m->id = -1;
        m->unkB8 = 0;
        m->unkBC = 1;
        m->unkC0 = 0;
        gMenuDepth--;
        m = &gMenuStack[gMenuDepth];
        m->unkB4 = 0;
        m->unkC4 = 0;
        m->unkBC = 1;
        m->unkB8 = 1;
        m->t0 = 0.0f;
        m->unk50 = lbl_80408A48;
        if (m->id != -1 && gRegisteredMenuDefinitions[m->id].enter != NULL) {
            gRegisteredMenuDefinitions[m->id].enter(m);
        }
        lbl_80408A54 = 0;
        lbl_80408A50 = 0.0f;
    }
}

void fn_80076194(void) {
    MenuFrame *m;
    MenuDef *d;

    if (gMenuDepth != 0) {
        m = &gMenuStack[gMenuDepth];
        if (gRegisteredMenuDefinitions[m->id].close != NULL) {
            gRegisteredMenuDefinitions[m->id].close(m);
        }
        if (m->id != -1) {
            d = &gRegisteredMenuDefinitions[m->id];
            if (d->sel8 != -1) {
                d->sel8 = m->sel8;
            }
            d = &gRegisteredMenuDefinitions[m->id];
            if (d->selA != -1) {
                d->selA = m->selA;
            }
        }
        m->unkBC = 1;
        m->id = -1;
        m->unkB8 = 0;
        m->unkC0 = 0;
        gMenuDepth--;
        m = &gMenuStack[gMenuDepth];
        m->unkBC = 1;
        m->unkB8 = 1;
        m->unkB4 = 0;
        m->unkC4 = 0;
        m->t0 = 0.0f;
        m->unk50 = lbl_80408A48;
        lbl_80408A50 = 0.0f;
        lbl_80408A54 = 0;
    }
}

/* Retail .rodata 0x8019B0EC..0x8019B104 (stripped/unmatched pool). */
static const u32 unk_8019B0EC[6] = { 0x3F800000, 0x46800000, 0x43000000, 0, 0x3DCCCCCD, 0x3F000000 };

extern int dme_rgb asm("lbl_80408A9C");
extern float dme_sy asm("lbl_80408A98");
extern float dme_sx asm("lbl_80408A94");
extern void Text3DEx_(unsigned char *text, float x, float y, float z, float scale_x, float scale_y, float scale_z,
    int align, unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) asm("Text3DEx");
extern unsigned char MENUNORMALB asm("lbl_80408A8A");
extern unsigned char MENUNORMALG asm("lbl_80408A89");
extern unsigned char MENUNORMALR asm("lbl_80408A88");
extern unsigned char dme_b asm("lbl_8040AF16");
extern unsigned char dme_g asm("lbl_8040AF15");
extern unsigned char dme_r asm("lbl_8040AF14");
extern unsigned char MENUFLASH1B asm("lbl_80408A90");
extern unsigned char MENUFLASH1G asm("lbl_80408A8F");
extern unsigned char MENUFLASH1R asm("lbl_80408A8E");
extern unsigned char MENUFLASH0B asm("lbl_80408A8D");
extern unsigned char MENUFLASH0G asm("lbl_80408A8C");
extern unsigned char MENUFLASH0R asm("lbl_80408A8B");
extern int menu_flash asm("lbl_8040AF10");
extern void Text3DEx2(unsigned char *text, float x, float y, float z, float scale_x, float scale_y, float scale_z,
    int align, unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha);
extern float MENUDY asm("lbl_80408A84");

void DrawMenuEntryEx(MENU *menu, char *text, unsigned char alpha) {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    float size;
    float line_height;
    float height;

    alpha = alpha > 0x80 ? 0x80 : alpha;
    size = (menu->scale == 0.0f ? 0.5f : menu->scale) * dme_sy;
    line_height = (menu->line_height == 0.0f ? MENUDY : menu->line_height) * dme_sy;
    if (menu->shift) {
        float x = menu->draw_x;
        float y = menu->draw_y;

        x += menu->shift->x * menu->shift_scale;
        y += (menu->shift->y * menu->shift_scale);
        height = size;
        Text3DEx2(text, x, y, menu->draw_z, height * dme_sx, height, height, 0, 0, 0, 0, alpha >> 2);
    }
    if (menu->line >= menu->min_y && menu->line <= menu->max_y) {
        if (menu->line == menu->y) {
            if (menu_flash) {
                red = MENUFLASH0R;
                green = MENUFLASH0G;
                blue = MENUFLASH0B;
            } else {
                red = MENUFLASH1R;
                green = MENUFLASH1G;
                blue = MENUFLASH1B;
            }
        } else if (dme_rgb) {
            red = dme_r;
            green = dme_g;
            blue = dme_b;
        } else {
            red = MENUNORMALR;
            green = MENUNORMALG;
            blue = MENUNORMALB;
        }
        height = size;
        Text3DEx_(text, menu->draw_x, menu->draw_y, menu->draw_z, height * dme_sx, height, height, 0, red, green, blue,
            alpha);
    }
    menu->line++;
    menu->draw_y += line_height;
    dme_sx = 1.0f;
    dme_sy = 1.0f;
    dme_rgb = 0;
}

/* Retail .rodata 0x8019B110..0x8019B118 (stripped/unmatched pool). */
static const u32 unk_8019B110[2] __attribute__((section(".rodata"))) = { 0, 0x3F800000 };

void fn_80076B94(s32 arg0) {
    s32 busy = lbl_80408BE0;
    if (busy != 0 || lbl_80408BE8 > lbl_8019B110[0] || lbl_80408BE4 > lbl_8019B110[0]) {
        if (lbl_80408C70 != NULL) {
            lbl_80408C70();
        }
    } else {
        MenuFrame *m = &gMenuStack[gMenuDepth];
        if (m->id != -1) {
            s16 first = m->minE;
            f32 h;
            *(f32 *)((u8 *)m + 0x94) = lbl_8019B114[0];
            *(f32 *)((u8 *)m + 0xA4) = lbl_8019B110[0];
            *(f32 *)((u8 *)m + 0x98) = lbl_8019B110[0];
            *(f32 *)((u8 *)m + 0xA0) = lbl_8019B114[0];
            *(s32 *)((u8 *)m + 0xB0) = arg0;
            h = (f32)(m->max12 - first) * lbl_80408A84 * lbl_8019B120[0];
            *(f32 *)((u8 *)m + 0xA8) = h;
            *(s32 *)((u8 *)m + 0x90) = first;
            *(f32 *)((u8 *)m + 0x9C) = -h;
            lbl_803D992C[0] = busy;
            if (lbl_80408A60 != NULL) {
                lbl_80408A60(m);
            }
            if (gRegisteredMenuDefinitions[m->id].build != NULL) {
                gRegisteredMenuDefinitions[m->id].build(m);
            }
            if (lbl_80408A64 != NULL) {
                lbl_80408A64();
            }
        }
    }
}

/* the last float of the fn_80076B94 pool, read through lbl_8019B120 after its generated double */
static const u32 unk_8019B120[1] __attribute__((section(".rodata"))) = { 0x3F000000 };

/* Menu messages and table data preceding fn_80076DF0. */
static const u32 unk_8019B124[13] = {
    0x59657300, 0x4E6F0000, 0x4F4B0000, 0x43616E63, 0x656C0000, 0x52657472, 0x79000000, 0x536C6F74,
    0, 0x50726573, 0x656E7400, 0x456D7074, 0x79000000,
};

static const char unk_8019B158[] = "No Space";

static const char unk_8019B164[] = "Continue";

static const char unk_8019B170[] = "Save Game";

static const char unk_8019B17C[] = "Load Game";

static const char unk_8019B188[] = "Delete Game";

static const char unk_8019B194[] = "Game Saved";

static const char unk_8019B1A0[] = "Game Loaded";

static const char unk_8019B1AC[] = "Delete complete";

static const char unk_8019B1BC[] = "Formatting complete";

static const char unk_8019B1D0[] = "Deleting...";

static const char unk_8019B1DC[] = "Formatting...";

static const char unk_8019B1EC[] = "Overwriting data...";

static const char unk_8019B200[] = "Load Corrupted";

static const char unk_8019B210[] = "Failed to Load";

static const char unk_8019B220[] = "Failed to Overwrite";

static const char unk_8019B234[] = "Failed to Format";

static const char unk_8019B248[] = "Confirm Load?";

static const char unk_8019B258[] = "Confirm Save?";

static const char unk_8019B268[] = "Do you wish to overwrite previous Save?";

static const char unk_8019B290[] = "Do you want to start the game?";

static const char unk_8019B2B0[] = "Do you want to abort the save?";

static const char unk_8019B2D0[] = "Do you want to abort the load?";

static const char unk_8019B2F0[] = "Continue without Saving";

static const char unk_8019B308[] = "No Save data present on the Memory Card inserted in Slot A";

static const char unk_8019B344[] = "Saving game...";

static const char unk_8019B354[] = "Loading game...";

static const char unk_8019B364[] = "Failed to Save";

static const char unk_8019B374[] = "Failed to Create";

static const char unk_8019B388[] = "Do not touch the Memory Card or the POWER button.";

static const char unk_8019B3BC[] = "No Memory Card found in Slot A.";

static const char unk_8019B3DC[] = "The Memory Card in Slot A is corrupted and needs to be Formatted.";

static const char unk_8019B420[] = "Do you want to Format?";

static const char unk_8019B438[] = "%s requires 1 file and %i blocks to save.";

static const char unk_8019B464[] = "Checking the Memory Card in Slot A";

static const char unk_8019B488[] = "There is not enough free space on the Memory Card in Slot A.";

static const char unk_8019B4C8[] = "Autosave will now use Game %i on the Memory Card inserted in Slot A";

static const char unk_8019B50C[] = "Do not touch the Memory Card or the POWER button whenever you see the icon above on screen.";

static const char unk_8019B568[] = "The Memory Card in Slot A has been removed.";

static const char unk_8019B594[] = "Autosave has now been disabled.";

static const char unk_8019B5B4[] = "Autosave will be re-enabled when you Load or Save any game.";

static const char unk_8019B5F0[] = "Creating file...";

static const char unk_8019B604[] = "File creation complete";

static const char unk_8019B61C[] = "No file found on the Memory Card";

static const char unk_8019B640[] = "Create a new file on the Memory Card?";

static const char unk_8019B668[] = "The %s file on Memory Card in Slot A is corrupted. This file needs to be deleted.";

static const char unk_8019B6BC[] = "Delete file";

static const char unk_8019B6C8[] = "Wrong device in Slot A. Please insert a Memory Card.";

static const char unk_8019B700[] = "Formatting the Memory Card will erase all previously saved data. Continue?";

static const char unk_8019B74C[] = "Manage Memory Card";

static const char unk_8019B760[] = "The Memory Card in Slot A is damaged and cannot be used.";

static const char unk_8019B79C[] = "The Memory Card in Slot A has been changed.";

void Menu_OpenSpecial(MenuFrame *arg0) {
    s32 var_r3;
    s32 var_r4;

    lbl_80408C4C = 0;
    arg0->max10 = lbl_80408BAA - 1;
    NuStrCpy(lbl_803D992C, lbl_80408AC8);
    lbl_8040A618 = 0;
    lbl_8040A61C = 0x7F;
    lbl_8040A620 = 0xFF;
    arg0->max12 = 1;
    if (lbl_8040821C != 2) {
        Menu_Open(0x3EA, -1, -1);
        return;
    }
    if (lbl_8040AE0C != 0) {
        Menu_Open(0x3FD, -1, -1);
        return;
    }
    if (lbl_80408220 == 0) {
        Menu_Open(0x3EE, 1, -1);
        return;
    }
    if (lbl_8040822C == 0 && lbl_80408218 < lbl_80408C50) {
        Menu_Open(0x3EB, -1, -1);
        return;
    }
    if (lbl_8040821C == 2 && lbl_8040822C == 0) {
        Menu_Open(0x3FB, 1, -1);
    }
}

void fn_80076DF0(s16 *arg0, f32 y) {
    char buf[0x20];
    s32 i;
    s32 r, g;
    s32 b;
    f32 half = 0.5f;
    f32 zero = 0.0f;
    f32 n = lbl_80408BA8 - 1;
    f32 x;

    x = zero - n * half * half;
    y = y - n * zero * half;
    for (i = 0; i < lbl_80408BA8; i++) {
        if (arg0[5] == arg0[7] && arg0[4] == i && lbl_8040AF10 != 0) {
            r = 0;
            g = 255;
            b = 255;
        } else {
            r = 255;
            g = 0;
            b = 255;
        }
        sprintf(buf, "%s %i", lbl_80408AB4, i + 1);
        Text3DEx(buf, x, y, 1.0f, 0.5f, 0.5f, 0.5f, 0, r, g, b, lbl_80408A57);
        if (lbl_8034705C[i] != 0) {
            SmartTextEx(lbl_80408AB8, x, y + 0.25f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 0, 255, 0, lbl_8019B7E8[0], 2, 0, 0, lbl_80408A54);
        } else if (lbl_80408218 >= lbl_80408C54) {
            SmartTextEx(lbl_80408ABC, x, y + 0.25f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 0, 255, 0, lbl_8019B7E8[0], 2, 0, 0, lbl_80408A54);
        } else {
            SmartTextEx(lbl_80408AC0, x, y + 0.25f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 0, 0, lbl_8019B7E8[0], 2, 0, 0, lbl_80408A54);
        }
        x += half;
        y += zero;
    }
}

/* the last float of the fn_80076DF0 pool (0.4f), read through lbl_8019B7E8 */
static const u32 unk_8019B7E8[1] __attribute__((section(".rodata"))) = { 0x3ECCCCCD };

void fn_80077038(void) {
    char buf[0x80];
    f32 one = 1.0f;
    f32 half = 0.5f;

    if (lbl_80408C70 != NULL) {
        lbl_80408C70();
    }
    sprintf(buf, lbl_80408B4C, lbl_80408234 + 1);
    SmartTextEx(buf, 0.0f, 0.45f, one, half, half, half, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
    SmartTextEx(lbl_80408B50, 0.0f, -0.5f, one, half, half, half, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
}

void fn_80077148(void) {
    f32 one = 1.0f;
    f32 half = 0.5f;

    SmartTextEx(lbl_80408B54, 0.0f, 0.4f, one, half, half, half, 0, 255, 127, 0, 1.5f, 2, 0, 0, lbl_80408A54);
    SmartTextEx(lbl_80408B58, 0.0f, 0.0f, one, half, half, half, 0, 255, 127, 0, 1.5f, 2, 0, 0, lbl_80408A54);
    SmartTextEx(lbl_80408B5C, 0.0f, -0.4f, one, half, half, half, 0, 255, 127, 0, 1.5f, 2, 0, 0, lbl_80408A54);
}

void fn_80077274(void) {
    SmartTextEx(lbl_80408B44, 0.0f, 0.25f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
    SmartTextEx(lbl_80408B30, 0.0f, -0.3f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
}

void fn_80077340(void *arg0) {
    char buf[0x80];
    char *title;
    const f32 one = 1.0f;
    f32 half = 0.5f;

    if (lbl_8040821C == 1) {
        title = lbl_80408B78;
    } else if (lbl_8040821C == 3) {
        title = lbl_80408B84;
    } else {
        title = lbl_80408B34;
    }
    SmartTextEx(title, 0.0f, 0.3f, one, half, half, half, 0, 255, 127, 0, 1.5f, 2, 0, 0, lbl_80408A54);
    sprintf(buf, lbl_80408B40, lbl_80408A68, lbl_80408C50);
    SmartTextEx(buf, 0.0f, -0.3f, one, 0.5f, 0.5f, 0.5f, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
    {
        f32 time = lbl_8040AF18;
        f32 offset = lbl_80408A84;
        char *action = lbl_80408AB0;
        *(f32 *)((u8 *)arg0 + 0x9C) = time - offset;
        DrawMenuEntryEx(arg0, action, lbl_80408A57);
    }
    DrawMenuEntryEx(arg0, lbl_80408B18, lbl_80408A57);
}

void fn_80077480(void *arg0) {
    char buf[0x80];
    f32 one = 1.0f;
    f32 half = 0.5f;

    SmartTextEx(lbl_80408B48, 0.0f, 0.3f, one, half, half, half, 0, 255, 127, 0, 1.5f, 2, 0, 0, lbl_80408A54);
    sprintf(buf, lbl_80408B40, lbl_80408A68, lbl_80408C50);
    SmartTextEx(buf, 0.0f, -0.3f, one, half, half, half, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
    {
        f32 time = lbl_8040AF18;
        f32 offset = lbl_80408A84;
        char *action = lbl_80408AB0;
        *(f32 *)((u8 *)arg0 + 0x9C) = time - offset;
        DrawMenuEntryEx(arg0, action, lbl_80408A57);
    }
    DrawMenuEntryEx(arg0, lbl_80408B18, lbl_80408A57);
}

void fn_800775B4(void) {
    if (lbl_80408C00 != 0 || lbl_80408BFC != 0 || lbl_80408C20 > 0.0f) {
        f32 one = 1.0f;
        f32 half = 0.5f;

        lbl_80408B8C = 0;
        Text3DEx(lbl_80408AE8, 0.0f, 0.0f, one, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        SmartTextEx(lbl_80408B30, 0.0f, -0.3f, one, half, half, half, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
    } else if (lbl_80408C04 != 0) {
        if (lbl_80408B8C == 0) {
            lbl_80408A54 = 0;
            lbl_80408B8C = 1;
            lbl_80408A50 = 0.0f;
        }
        {
            f32 half = 0.5f;
            Text3DEx(lbl_80408AFC, 0.0f, 0.0f, 1.0f, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        }
    } else {
        if (lbl_80408B8C == 0) {
            lbl_80408A54 = 0;
            lbl_80408B8C = 1;
            lbl_80408A50 = 0.0f;
        }
        {
            f32 half = 0.5f;
            Text3DEx(lbl_80408AE0, 0.0f, 0.0f, 1.0f, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        }
    }
}

void fn_80077770(void) {
    NuStrCpy(lbl_803D992C, lbl_80408AD0);
    lbl_8040A618 = 0;
    lbl_8040A61C = 127;
    lbl_8040A620 = 255;
    if (lbl_80408BF4 != 0 || lbl_80408BF8 != 0 || lbl_80408C28 > 0.0f) {
        f32 one = 1.0f;
        f32 half = 0.5f;

        lbl_80408B90 = 0;
        Text3DEx(lbl_80408AE4, 0.0f, 0.0f, one, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        SmartTextEx(lbl_80408B30, 0.0f, -0.3f, one, half, half, half, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
    } else {
        if (lbl_80408B90 == 0) {
            lbl_80408A54 = 0;
            lbl_80408B90 = 1;
            lbl_80408A50 = 0.0f;
        }
        {
            f32 half = 0.5f;
            Text3DEx(lbl_80408ADC, 0.0f, 0.0f, 1.0f, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        }
    }
}

void fn_800778F0(void) {
    NuStrCpy(lbl_803D992C, lbl_80408AC8);
    lbl_8040A618 = 0;
    lbl_8040A61C = 127;
    lbl_8040A620 = 255;
    if (lbl_80408C10 != 0 || lbl_80408C0C != 0 || lbl_80408C24 > 0.0f) {
        f32 one = 1.0f;
        f32 half = 0.5f;

        lbl_80408B94 = 0;
        Text3DEx(lbl_80408B60, 0.0f, 0.0f, one, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        SmartTextEx(lbl_80408B30, 0.0f, -0.3f, one, half, half, half, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
    } else if (lbl_80408C14 != 0) {
        if (lbl_80408B94 == 0) {
            lbl_80408A54 = 0;
            lbl_80408B94 = 1;
            lbl_80408A50 = 0.0f;
        }
        {
            f32 half = 0.5f;
            Text3DEx(lbl_80408B2C, 0.0f, 0.0f, 1.0f, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        }
    } else {
        if (lbl_80408B94 == 0) {
            lbl_80408A54 = 0;
            lbl_80408B94 = 1;
            lbl_80408A50 = 0.0f;
        }
        {
            f32 half = 0.5f;
            Text3DEx(lbl_80408B64, 0.0f, 0.0f, 1.0f, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        }
    }
}

void fn_80077AD4(void *arg0) {
    SmartTextEx(lbl_80408B38, 0.0f, 0.0f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 127, 0, 1.5f, 2, 0, 0, lbl_80408A54);
    SmartTextEx(lbl_80408B3C, 0.0f, -0.3f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 127, 0, 1.2f, 2, 0, 0, lbl_80408A54);
    {
        f32 time = lbl_8040AF18;
        f32 offset = lbl_80408A84 + lbl_80408A84;
        s32 action = lbl_80408AA0;
        *(f32 *)((u8 *)arg0 + 0x9C) = time - offset;
        DrawMenuEntryEx(arg0, action, lbl_80408A57);
    }
    DrawMenuEntryEx(arg0, lbl_80408AB0, lbl_80408A57);
    if (gRegisteredMenuDefinitions[gMenuStack[gMenuDepth - 1].id].id == 0x3F4) {
        DrawMenuEntryEx(arg0, lbl_80408AAC, lbl_80408A57);
    } else {
        DrawMenuEntryEx(arg0, lbl_80408B18, lbl_80408A57);
    }
}

void fn_80077C34(void *arg0) {
    NuStrCpy(lbl_803D992C, lbl_80408AC8);
    lbl_8040A618 = 0;
    lbl_8040A61C = 127;
    lbl_8040A620 = 255;
    SmartTextEx(lbl_80408B68, 0.0f, 0.0f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 127, 0, 1.2f, 2, 0, 0, lbl_80408A54);
    SmartTextEx(lbl_80408B6C, 0.0f, -0.3f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 127, 0, 1.2f, 2, 0, 0, lbl_80408A54);
    {
        f32 time = lbl_8040AF18;
        f32 offset = lbl_80408A84;
        s32 action = lbl_80408AA0;
        *(f32 *)((u8 *)arg0 + 0x9C) = time - offset;
        DrawMenuEntryEx(arg0, action, lbl_80408A57);
    }
    DrawMenuEntryEx(arg0, lbl_80408AAC, lbl_80408A57);
}

void fn_80077D54(void *arg0) {
    NuStrCpy(lbl_803D992C, lbl_80408AC8);
    lbl_8040A618 = 0;
    lbl_8040A61C = 127;
    lbl_8040A620 = 255;
    if (lbl_80408A38 != 0) {
        SmartTextEx(lbl_80408B08, 0.0f, -0.3f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 127, 0, 1.2f, 2, 0, 0, lbl_80408A54);
    } else {
        SmartTextEx(lbl_80408B04, 0.0f, -0.3f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 127, 0, 1.2f, 2, 0, 0, lbl_80408A54);
    }
    {
        f32 time = lbl_8040AF18;
        f32 offset = lbl_80408A84;
        s32 action = lbl_80408AA0;
        *(f32 *)((u8 *)arg0 + 0x9C) = time - offset;
        DrawMenuEntryEx(arg0, action, lbl_80408A57);
    }
    DrawMenuEntryEx(arg0, lbl_80408AA4, lbl_80408A57);
}

void fn_80077E9C(void) {
    NuStrCpy(lbl_803D992C, lbl_80408AC8);
    lbl_8040A618 = 0;
    lbl_8040A61C = 127;
    lbl_8040A620 = 255;
    if (lbl_80408BD0 != 0 || lbl_80408BD4 != 0 || lbl_80408C1C > 0.0f) {
        lbl_80408B98 = 0;
        {
            f32 one = 1.0f;
            f32 half = 0.5f;

            if (lbl_80408A38 != 0) {
                Text3DEx(lbl_80408AEC, 0.0f, 0.0f, one, half, half, half, 0, 255, 127, 0, lbl_80408A57);
            } else {
                Text3DEx(lbl_80408B20, 0.0f, 0.0f, one, half, half, half, 0, 255, 127, 0, lbl_80408A57);
            }
        }
        SmartTextEx(lbl_80408B30, 0.0f, -0.3f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
    } else if (lbl_80408BD8 != 0) {
        if (lbl_80408B98 == 0) {
            lbl_80408A54 = 0;
            lbl_80408B98 = 1;
            lbl_80408A50 = 0.0f;
        }
        {
            f32 one = 1.0f;
            f32 half = 0.5f;

            if (lbl_80408A38 != 0) {
                Text3DEx(lbl_80408AF8, 0.0f, 0.0f, one, half, half, half, 0, 255, 127, 0, lbl_80408A57);
            } else {
                Text3DEx(lbl_80408B28, 0.0f, 0.0f, one, half, half, half, 0, 255, 127, 0, lbl_80408A57);
            }
        }
    } else {
        if (lbl_80408B98 == 0) {
            lbl_80408A54 = 0;
            lbl_80408B98 = 1;
            lbl_80408A50 = 0.0f;
        }
        {
            f32 half = 0.5f;

            Text3DEx(lbl_80408AD4, 0.0f, 0.0f, 1.0f, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        }
    }
}

void fn_800780C0(void *arg0) {
    if (lbl_80408C30 > 0.0f) {
        lbl_80408B9C = 0;
        {
            f32 one = 1.0f;
            f32 half = 0.5f;

            if (lbl_80408A38 != 0) {
                Text3DEx(lbl_80408AF8, 0.0f, 0.0f, one, half, half, half, 0, 255, 127, 0, lbl_80408A57);
            } else {
                Text3DEx(lbl_80408B28, 0.0f, 0.0f, one, half, half, half, 0, 255, 127, 0, lbl_80408A57);
            }
        }
        return;
    }
    if (lbl_80408B9C == 0) {
        lbl_80408A50 = 0.0f;
        lbl_80408A54 = lbl_80408B9C;
        lbl_80408B9C = 1;
    }
    fn_80077148();
    {
        f32 time = lbl_8040AF18;
        char *action = lbl_80408AA8;

        *(f32 *)((u8 *)arg0 + 0x9C) = time;
        DrawMenuEntryEx(arg0, action, lbl_80408A57);
    }
}

void fn_8007818C(void) {
    NuStrCpy(lbl_803D992C, lbl_80408ACC);
    lbl_8040A618 = 0;
    lbl_8040A61C = 127;
    lbl_8040A620 = 255;
    if (lbl_80408BC0 != 0 || lbl_80408BC4 != 0 || lbl_80408C18 > 0.0f) {
        f32 one = 1.0f;
        f32 half = 0.5f;

        lbl_80408BA0 = 0;
        Text3DEx(lbl_80408B24, 0.0f, 0.0f, one, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        SmartTextEx(lbl_80408B30, 0.0f, -0.3f, one, half, half, half, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
    } else if (lbl_80408BC8 != 0) {
        if (lbl_80408BA0 == 0) {
            lbl_80408A54 = 0;
            lbl_80408BA0 = 1;
            lbl_80408A50 = 0.0f;
        }
        {
            f32 half = 0.5f;
            Text3DEx(lbl_80408AF4, 0.0f, 0.0f, 1.0f, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        }
    } else if (lbl_80408BCC != 0) {
        if (lbl_80408BA0 == 0) {
            lbl_80408A54 = 0;
            lbl_80408BA0 = 1;
            lbl_80408A50 = 0.0f;
        }
        {
            f32 half = 0.5f;
            Text3DEx(lbl_80408AF0, 0.0f, 0.0f, 1.0f, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        }
    } else {
        if (lbl_80408BA0 == 0) {
            lbl_80408A54 = 0;
            lbl_80408BA0 = 1;
            lbl_80408A50 = 0.0f;
        }
        {
            f32 half = 0.5f;
            Text3DEx(lbl_80408AD8, 0.0f, 0.0f, 1.0f, half, half, half, 0, 255, 127, 0, lbl_80408A57);
        }
    }
}

void fn_800783B8(void *arg0) {
    char buf[0x80];
    s32 mode = lbl_80408A3C;

    if ((mode != 0 || lbl_80408A20 != 0) && mode != 3 && mode != 4) {
        *(f32 *)((u8 *)arg0 + 0x9C) = lbl_8040945C - (lbl_80408A84 + lbl_80408A84);
        switch (mode) {
        case 1:
            SmartTextEx(lbl_80408B34, 0.0f, lbl_8040AF1C, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 0, 0, 1.5f, 2, 0, 0, lbl_80408A54);
            break;
        case 2:
            SmartTextEx(lbl_80408B48, 0.0f, lbl_8040AF1C, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 0, 0, 1.5f, 2, 0, 0, lbl_80408A54);
            break;
        case 5:
            SmartTextEx(lbl_80408B78, 0.0f, lbl_8040AF1C, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 0, 0, 1.5f, 2, 0, 0, lbl_80408A54);
            break;
        case 6:
            SmartTextEx(lbl_80408B84, 0.0f, lbl_8040AF1C, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 0, 0, 1.5f, 2, 0, 0, lbl_80408A54);
            break;
        }
        sprintf(buf, lbl_80408B40, lbl_80408A68, lbl_80408C50);
        SmartTextEx(buf, 0.0f, 0.25f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
        SmartTextEx(lbl_80408B0C, 0.0f, -0.3f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 127, 0, 1.5f, 3, 0, 0, lbl_80408A54);
        DrawMenuEntryEx(arg0, lbl_80408AB0, lbl_80408A57);
        DrawMenuEntryEx(arg0, lbl_80408B18, lbl_80408A57);
        if (lbl_80408A3C == 2) {
            DrawMenuEntryEx(arg0, lbl_80408B80, lbl_80408A57);
        }
    }
}

void Menu_Navigate(void *arg0) {
    s32 var_r3;
    s32 var_r4;
    s16 temp_r9;
    s32 temp_r0;
    s32 var_r31;

    var_r31 = 0;
    if ((s32) (*(s32 *)((s8 *)(arg0) + (0x68))) != 0) {
        temp_r9 = (*(s16 *)((s8 *)(arg0) + (0xA)));
        (*(s32 *)((s8 *)(arg0) + (0x50))) = (s32) lbl_80408A44;
        if (temp_r9 == 0) {
            if ((s32) lbl_80408C4C != 0) {
                if ((s32) gRegisteredMenuDefinitions[gMenuStack[gMenuDepth - 1].id].id != 0x3FA) {
                    fn_80076194();
                    var_r3 = 0x3FF;
                    var_r4 = -1;
                    goto block_7;
                }
                goto block_9;
            }
            if ((s32) lbl_8040821C == 2) {
                fn_80076194();
                var_r3 = 0x3FE;
                var_r4 = 1;
block_7:
                Menu_Open(var_r3, var_r4, -1);
            } else {
                goto block_9;
            }
        } else if (temp_r9 == 1) {
block_9:
            Menu_CloseCurrent();
        } else {
            goto block_11;
        }
    } else if ((s32) (*(s32 *)((s8 *)(arg0) + (0x6C))) != 0) {
block_11:
        var_r31 = 1;
    }
    if (var_r31 != 0) {
        temp_r0 = gRegisteredMenuDefinitions[gMenuStack[gMenuDepth - 1].id].id;
        if (temp_r0 == 0x3E8) {
            fn_80076194();
            Menu_Open(0x3F8, 1, -1);
            return;
        }
        if (temp_r0 == 0x3FA) {
            lbl_80408A3C = 3;
            Menu_CloseCurrent();
            return;
        }
        fn_80076194();
        Menu_Open(0x3F9, 1, -1);
    }
}

void fn_800787B4(void *arg0) {
    s32 var_r3;
    s32 var_r4;
    s16 temp_r9;
    s32 var_r31;

    var_r31 = 0;
    if ((s32) (*(s32 *)((s8 *)(arg0) + (0x68))) != 0) {
        temp_r9 = (*(s16 *)((s8 *)(arg0) + (0xA)));
        (*(s32 *)((s8 *)(arg0) + (0x50))) = (s32) lbl_80408A44;
        if (temp_r9 == 0) {
            goto block_9;
        } else if (temp_r9 == 1) {
            if ((s32) lbl_80408C4C != 0) {
                if ((s32) gRegisteredMenuDefinitions[gMenuStack[gMenuDepth - 1].id].id != 0x3FA) {
                    fn_80076194();
                    var_r3 = 0x3FF;
                    var_r4 = -1;
                    goto block_7;
                }
                goto block_9;
            }
            if ((s32) lbl_8040821C != 2) {
block_9:
                Menu_CloseCurrent();
            } else {
                lbl_80408BF4 = temp_r9;
                lbl_80408BF8 = 0;
                fn_80076194();
                var_r3 = 0x3F7;
                var_r4 = 0;
block_7:
                Menu_Open(var_r3, var_r4, -1);
            }
        } else {
            goto block_11;
        }
    } else if ((s32) (*(s32 *)((s8 *)(arg0) + (0x6C))) != 0) {
block_11:
        var_r31 = 1;
    }
    if (var_r31 != 0) {
        fn_80076194();
        if (fn_80079050() == 0x3E8) {
            Menu_Open(0x3F8, 1, -1);
            return;
        }
        if ((s32) gRegisteredMenuDefinitions[gMenuStack[gMenuDepth - 1].id].id == 0x3FA) {
            lbl_80408A3C = 3;
            Menu_CloseCurrent();
            return;
        }
        Menu_CloseCurrent();
    }
}

void fn_8007890C(void) {
    if (lbl_80408BF4 != 0 || lbl_80408C28 > 0.0f) {
        lbl_80408C3C = 1.5f;
    }
    if (lbl_80408BF4 != 0 && lbl_80408224 != 0) {
        lbl_80408BF4 = 0;
        fn_80076194();
        MenuFrame_ResetRange(&gMenuStack[gMenuDepth]);
        if (lbl_8040AE0C != 0) {
            Menu_Open(0x3FD, -1, -1);
        } else if (lbl_8040821C != 2) {
            Menu_Open(0x3EC, -1, -1);
        } else if (lbl_80408220 == 0) {
            Menu_Open(0x3EE, 1, -1);
        } else if (lbl_8040822C == 0 || lbl_80408230 == 0) {
            Menu_Open(0x3ED, -1, -1);
        }
    }
    if (lbl_80408C3C <= 0.0f) {
        Menu_CloseCurrent();
    }
}

void fn_80078A44(MenuFrame *m) {
    s32 sel;

    if (*(s32 *)((s8 *)m + 0x68) != 0) {
        if (m->selA < m->max12) {
            if (lbl_80408C4C != 0) {
                Menu_Open(0x3FF, -1, -1);
            } else if (lbl_8040821C != 2) {
                MenuFrame_ResetRange(m);
                if (lbl_8040AE0C != 0) {
                    Menu_Open(0x3FD, -1, -1);
                } else {
                    Menu_Open(0x3EC, -1, -1);
                }
            } else {
                sel = m->sel8 - m->minC;
                lbl_80408BB4 = sel;
                if (lbl_8034705C[sel] != 0) {
                    Menu_Open(0x3F5, 1, -1);
                    m->unk50 = lbl_80408A44;
                } else {
                    m->unk50 = lbl_80408A4C;
                }
            }
        } else {
            Menu_Open(0x3F9, 1, -1);
            m->unk50 = lbl_80408A44;
        }
    } else if (*(s32 *)((s8 *)m + 0x6C) != 0) {
        Menu_Open(0x3F9, 1, -1);
    }
}

void fn_80078B5C(MenuFrame *m) {
    s32 mode = lbl_80408A3C;
    *(s32 *)((u8 *)m + 0x3C) = mode;
    switch (mode) {
    case 4:
        break;
    case 0:
        if (lbl_80408210 == 1) {
            if (lbl_8040821C == 1) {
                lbl_80408A3C = 5;
            } else if (lbl_8040821C == 3) {
                lbl_80408A3C = 6;
            } else if (lbl_8040821C != 2) {
                lbl_80408A3C = 1;
            } else if (lbl_80408220 == 0) {
                Menu_Open(0x3EE, 1, -1);
            } else if (lbl_8040AE0C != 0) {
                Menu_Open(0x3FD, -1, -1);
            } else if (lbl_80408218 < lbl_80408C50 && lbl_8040822C == 0) {
                lbl_80408A3C = lbl_8040821C;
            } else {
                lbl_80408A3C = 3;
            }
        }
        break;
    case 1:
    case 2:
    case 5:
    case 6:
        {
            s32 cur = lbl_80408A3C;
            if (cur == 1) {
                goto set_max;
            }
            if (cur == 2) {
            set_max:
                m->max12 = cur;
            }
        }
        if (*(s32 *)((u8 *)m + 0x68) != 0) {
            s32 sel;
            m->unk50 = lbl_80408A44;
            sel = *(s32 *)((u8 *)m + 0x34);
            if (sel == 0) {
                lbl_80408A3C = sel;
                lbl_80408C4C = sel;
            } else if (sel == 1) {
                lbl_80408A3C = 3;
            } else if (sel == 2) {
                if (lbl_80408A3C == 2) {
                    lbl_80408A3C = 4;
                    fn_800385A4();
                }
            }
        }
        break;
    }
    if (lbl_80408A3C == 3) {
        Menu_CloseCurrent();
    } else if (lbl_80408A3C != *(s32 *)((u8 *)m + 0x3C)) {
        m->t4 = 0.0f;
    }
}

void Menu_RegisterDescriptors(MenuDef *defs, s32 count, s32 arg2, s32 arg3, s32 arg4) {
    char buf[0x40];
    s32 i;
    s32 total;

    if (count + 24 > 100) {
        count = 76;
    }
    for (i = 0; i < count; i++) {
        gRegisteredMenuDefinitions[i + 24] = defs[i];
    }
    total = count + 24;
    gRegisteredMenuDefinitionCount = total;
    sprintf(buf, str_Menu_RegisterDescriptors_MenusUsed, total);
    NuDebugMsgProlog((char *)str_Menu_RegisterDescriptors_File, 0x1ED)(buf);
    lbl_803D992C[0] = 0;
    lbl_80408A28 = arg2;
    lbl_8040A618 = 0;
    lbl_8040A61C = 127;
    lbl_8040A620 = 255;
    if (arg3 != 0) {
        lbl_80408A5C = arg3;
    }
    lbl_80408A58 = arg4;
    lbl_8040AF1C = lbl_80409458;
    lbl_8040AF18 = lbl_8040945C;
}

/* Name the trailing menu float pools at their retail labels. The bytes are already in place; objdiff drops .rodata after the last sized symbol and rewrites a relocation onto a wider label. */
asm(".section .rodata\n"
    ".type lbl_8019B7EC, @object\n"
    ".size lbl_8019B7EC, 4\n"
    "lbl_8019B7EC = . - 332\n"
    ".type lbl_8019B7F0, @object\n"
    ".size lbl_8019B7F0, 4\n"
    "lbl_8019B7F0 = . - 328\n"
    ".type lbl_8019B7F4, @object\n"
    ".size lbl_8019B7F4, 4\n"
    "lbl_8019B7F4 = . - 324\n"
    ".type lbl_8019B7F8, @object\n"
    ".size lbl_8019B7F8, 4\n"
    "lbl_8019B7F8 = . - 320\n"
    ".type lbl_8019B7FC, @object\n"
    ".size lbl_8019B7FC, 4\n"
    "lbl_8019B7FC = . - 316\n"
    ".type lbl_8019B800, @object\n"
    ".size lbl_8019B800, 4\n"
    "lbl_8019B800 = . - 312\n"
    ".type lbl_8019B804, @object\n"
    ".size lbl_8019B804, 4\n"
    "lbl_8019B804 = . - 308\n"
    ".type lbl_8019B808, @object\n"
    ".size lbl_8019B808, 4\n"
    "lbl_8019B808 = . - 304\n"
    ".type lbl_8019B80C, @object\n"
    ".size lbl_8019B80C, 4\n"
    "lbl_8019B80C = . - 300\n"
    ".type lbl_8019B810, @object\n"
    ".size lbl_8019B810, 4\n"
    "lbl_8019B810 = . - 296\n"
    ".type lbl_8019B814, @object\n"
    ".size lbl_8019B814, 4\n"
    "lbl_8019B814 = . - 292\n"
    ".type lbl_8019B818, @object\n"
    ".size lbl_8019B818, 4\n"
    "lbl_8019B818 = . - 288\n"
    ".type lbl_8019B81C, @object\n"
    ".size lbl_8019B81C, 4\n"
    "lbl_8019B81C = . - 284\n"
    ".type lbl_8019B820, @object\n"
    ".size lbl_8019B820, 4\n"
    "lbl_8019B820 = . - 280\n"
    ".type lbl_8019B824, @object\n"
    ".size lbl_8019B824, 4\n"
    "lbl_8019B824 = . - 276\n"
    ".type lbl_8019B828, @object\n"
    ".size lbl_8019B828, 4\n"
    "lbl_8019B828 = . - 272\n"
    ".type lbl_8019B82C, @object\n"
    ".size lbl_8019B82C, 4\n"
    "lbl_8019B82C = . - 268\n"
    ".type lbl_8019B830, @object\n"
    ".size lbl_8019B830, 4\n"
    "lbl_8019B830 = . - 264\n"
    ".type lbl_8019B834, @object\n"
    ".size lbl_8019B834, 4\n"
    "lbl_8019B834 = . - 260\n"
    ".type lbl_8019B838, @object\n"
    ".size lbl_8019B838, 4\n"
    "lbl_8019B838 = . - 256\n"
    ".type lbl_8019B83C, @object\n"
    ".size lbl_8019B83C, 4\n"
    "lbl_8019B83C = . - 252\n"
    ".type lbl_8019B840, @object\n"
    ".size lbl_8019B840, 4\n"
    "lbl_8019B840 = . - 248\n"
    ".type lbl_8019B844, @object\n"
    ".size lbl_8019B844, 4\n"
    "lbl_8019B844 = . - 244\n"
    ".type lbl_8019B848, @object\n"
    ".size lbl_8019B848, 4\n"
    "lbl_8019B848 = . - 240\n"
    ".type lbl_8019B84C, @object\n"
    ".size lbl_8019B84C, 4\n"
    "lbl_8019B84C = . - 236\n"
    ".type lbl_8019B850, @object\n"
    ".size lbl_8019B850, 4\n"
    "lbl_8019B850 = . - 232\n"
    ".type lbl_8019B854, @object\n"
    ".size lbl_8019B854, 4\n"
    "lbl_8019B854 = . - 228\n"
    ".type lbl_8019B858, @object\n"
    ".size lbl_8019B858, 4\n"
    "lbl_8019B858 = . - 224\n"
    ".type lbl_8019B85C, @object\n"
    ".size lbl_8019B85C, 4\n"
    "lbl_8019B85C = . - 220\n"
    ".type lbl_8019B860, @object\n"
    ".size lbl_8019B860, 4\n"
    "lbl_8019B860 = . - 216\n"
    ".type lbl_8019B864, @object\n"
    ".size lbl_8019B864, 4\n"
    "lbl_8019B864 = . - 212\n"
    ".type lbl_8019B868, @object\n"
    ".size lbl_8019B868, 4\n"
    "lbl_8019B868 = . - 208\n"
    ".type lbl_8019B86C, @object\n"
    ".size lbl_8019B86C, 4\n"
    "lbl_8019B86C = . - 204\n"
    ".type lbl_8019B870, @object\n"
    ".size lbl_8019B870, 4\n"
    "lbl_8019B870 = . - 200\n"
    ".type lbl_8019B874, @object\n"
    ".size lbl_8019B874, 4\n"
    "lbl_8019B874 = . - 196\n"
    ".type lbl_8019B878, @object\n"
    ".size lbl_8019B878, 4\n"
    "lbl_8019B878 = . - 192\n"
    ".type lbl_8019B87C, @object\n"
    ".size lbl_8019B87C, 4\n"
    "lbl_8019B87C = . - 188\n"
    ".type lbl_8019B880, @object\n"
    ".size lbl_8019B880, 4\n"
    "lbl_8019B880 = . - 184\n"
    ".type lbl_8019B884, @object\n"
    ".size lbl_8019B884, 4\n"
    "lbl_8019B884 = . - 180\n"
    ".type lbl_8019B888, @object\n"
    ".size lbl_8019B888, 4\n"
    "lbl_8019B888 = . - 176\n"
    ".type lbl_8019B88C, @object\n"
    ".size lbl_8019B88C, 4\n"
    "lbl_8019B88C = . - 172\n"
    ".type lbl_8019B890, @object\n"
    ".size lbl_8019B890, 4\n"
    "lbl_8019B890 = . - 168\n"
    ".type lbl_8019B894, @object\n"
    ".size lbl_8019B894, 4\n"
    "lbl_8019B894 = . - 164\n"
    ".type lbl_8019B898, @object\n"
    ".size lbl_8019B898, 4\n"
    "lbl_8019B898 = . - 160\n"
    ".type lbl_8019B89C, @object\n"
    ".size lbl_8019B89C, 4\n"
    "lbl_8019B89C = . - 156\n"
    ".type lbl_8019B8A0, @object\n"
    ".size lbl_8019B8A0, 4\n"
    "lbl_8019B8A0 = . - 152\n"
    ".type lbl_8019B8A4, @object\n"
    ".size lbl_8019B8A4, 4\n"
    "lbl_8019B8A4 = . - 148\n"
    ".type lbl_8019B8A8, @object\n"
    ".size lbl_8019B8A8, 4\n"
    "lbl_8019B8A8 = . - 144\n"
    ".type lbl_8019B8AC, @object\n"
    ".size lbl_8019B8AC, 4\n"
    "lbl_8019B8AC = . - 140\n"
    ".type lbl_8019B8B0, @object\n"
    ".size lbl_8019B8B0, 4\n"
    "lbl_8019B8B0 = . - 136\n"
    ".type lbl_8019B8B4, @object\n"
    ".size lbl_8019B8B4, 4\n"
    "lbl_8019B8B4 = . - 132\n"
    ".type lbl_8019B8B8, @object\n"
    ".size lbl_8019B8B8, 4\n"
    "lbl_8019B8B8 = . - 128\n"
    ".type lbl_8019B8BC, @object\n"
    ".size lbl_8019B8BC, 4\n"
    "lbl_8019B8BC = . - 124\n"
    ".type lbl_8019B8C0, @object\n"
    ".size lbl_8019B8C0, 4\n"
    "lbl_8019B8C0 = . - 120\n"
    ".type lbl_8019B8C4, @object\n"
    ".size lbl_8019B8C4, 4\n"
    "lbl_8019B8C4 = . - 116\n"
    ".type lbl_8019B8C8, @object\n"
    ".size lbl_8019B8C8, 4\n"
    "lbl_8019B8C8 = . - 112\n"
    ".type lbl_8019B8CC, @object\n"
    ".size lbl_8019B8CC, 4\n"
    "lbl_8019B8CC = . - 108\n"
    ".type lbl_8019B8D0, @object\n"
    ".size lbl_8019B8D0, 4\n"
    "lbl_8019B8D0 = . - 104\n"
    ".type lbl_8019B8D4, @object\n"
    ".size lbl_8019B8D4, 4\n"
    "lbl_8019B8D4 = . - 100\n"
    ".type lbl_8019B8D8, @object\n"
    ".size lbl_8019B8D8, 4\n"
    "lbl_8019B8D8 = . - 96\n"
    ".type lbl_8019B8DC, @object\n"
    ".size lbl_8019B8DC, 4\n"
    "lbl_8019B8DC = . - 92\n"
    ".type lbl_8019B8E0, @object\n"
    ".size lbl_8019B8E0, 4\n"
    "lbl_8019B8E0 = . - 88\n"
    ".type lbl_8019B8E4, @object\n"
    ".size lbl_8019B8E4, 4\n"
    "lbl_8019B8E4 = . - 84\n"
    ".type lbl_8019B8E8, @object\n"
    ".size lbl_8019B8E8, 4\n"
    "lbl_8019B8E8 = . - 80\n"
    ".type lbl_8019B8EC, @object\n"
    ".size lbl_8019B8EC, 4\n"
    "lbl_8019B8EC = . - 76\n"
    ".type lbl_8019B8F0, @object\n"
    ".size lbl_8019B8F0, 4\n"
    "lbl_8019B8F0 = . - 72\n"
    ".type lbl_8019B8F4, @object\n"
    ".size lbl_8019B8F4, 4\n"
    "lbl_8019B8F4 = . - 68\n"
    ".type lbl_8019B8F8, @object\n"
    ".size lbl_8019B8F8, 4\n"
    "lbl_8019B8F8 = . - 64\n"
    ".type lbl_8019B8FC, @object\n"
    ".size lbl_8019B8FC, 4\n"
    "lbl_8019B8FC = . - 60\n"
    ".type lbl_8019B900, @object\n"
    ".size lbl_8019B900, 4\n"
    "lbl_8019B900 = . - 56\n"
    ".type lbl_8019B904, @object\n"
    ".size lbl_8019B904, 4\n"
    "lbl_8019B904 = . - 52\n"
    ".type lbl_8019B908, @object\n"
    ".size lbl_8019B908, 4\n"
    "lbl_8019B908 = . - 48\n"
    ".type lbl_8019B90C, @object\n"
    ".size lbl_8019B90C, 4\n"
    "lbl_8019B90C = . - 44\n"
    ".type lbl_8019B910, @object\n"
    ".size lbl_8019B910, 4\n"
    "lbl_8019B910 = . - 40\n"
    ".type lbl_8019B914, @object\n"
    ".size lbl_8019B914, 4\n"
    "lbl_8019B914 = . - 36\n"
    ".type lbl_8019B918, @object\n"
    ".size lbl_8019B918, 4\n"
    "lbl_8019B918 = . - 32\n"
    ".type lbl_8019B91C, @object\n"
    ".size lbl_8019B91C, 4\n"
    "lbl_8019B91C = . - 28\n"
    ".type lbl_8019B920, @object\n"
    ".size lbl_8019B920, 4\n"
    "lbl_8019B920 = . - 24\n"
    ".type lbl_8019B924, @object\n"
    ".size lbl_8019B924, 4\n"
    "lbl_8019B924 = . - 20\n"
    ".type lbl_8019B928, @object\n"
    ".size lbl_8019B928, 4\n"
    "lbl_8019B928 = . - 16\n"
    ".type lbl_8019B92C, @object\n"
    ".size lbl_8019B92C, 4\n"
    "lbl_8019B92C = . - 12\n"
    ".type lbl_8019B930, @object\n"
    ".size lbl_8019B930, 4\n"
    "lbl_8019B930 = . - 8\n"
    ".type lbl_8019B934, @object\n"
    ".size lbl_8019B934, 4\n"
    "lbl_8019B934 = . - 4\n");
