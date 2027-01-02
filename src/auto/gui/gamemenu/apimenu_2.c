#include "types.h"
#include "game/gamemenu.h"
#include "numath/numath.h"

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
void DrawMenuEntryEx(void *, char *, u32);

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
void fn_8007483C(void);
s32 PARTLookupType(char *name);

static const char unk_80199B18[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_80199B40[] = "VuMtxInitRot NOT fully implemented!";
static const u32 unk_80199B64[8] = {
    0xBF800000, 0x43300000, 0, 0x459C4000, 0x3D4CCCCD, 0x40000000, 0x3C23D70A, 0,
};
static const char unk_80199B84[] = "WARNING: %d Orphans";
static const char unk_80199B98[] = "Info Box";
static const char unk_80199BA4[] = "Co-ordinates";
static const char unk_80199BB4[] = "Current Type: <none>";
static const char unk_80199BCC[] = "Current Type: %s";
static const char unk_80199BE0[] = "Current List: <none>";
static const char unk_80199BF8[] = "Current List: Level";
static const char unk_80199C0C[] = "Current List: General";
static const char unk_80199C24[] = "Enclosed: %d";
static const char unk_80199C34[] = "Highlight: <none>";
static const char unk_80199C48[] = "Highlight: %s";
static const char unk_80199C58[] = "Instances: %d of %d";
static const char unk_80199C6C[] = "Types: %d/%d; Emits: %d/%d";
static const char unk_80199C88[] = "XYZ: %0.2f %0.2f %0.2f";
static const char unk_80199CA0[] = "RotZ: %d";
static const char unk_80199CAC[] = "RotY: %d";
static const char unk_80199CB8[] = "EmitRotZ: %d";
static const char unk_80199CC8[] = "EmitRotY: %d";
static const u32 unk_80199CD8[12] = {
    0x3F000000, 0, 0x3F0CCCCD, 0x3D4CCCCD, 0x3F19999A, 0xBD4CCCCD, 0x3F266666, 0xBCCCCCCD,
    0x3CCCCCCD, 0x3EC00000, 0x3E000000, 0x3E800000,
};

void fn_80074DDC(f32 best)
{
    struct nuvec_s d;
    s32 i;
    f32 dist;

    if (lbl_8040AF0C != -1 && lbl_803D8280[lbl_8040AF0C].id != -1) {
        NuVecSub(&d, &lbl_803D9060, &lbl_803D8280[lbl_8040AF0C].position);
        dist = d.x * d.x + d.y * d.y + d.z * d.z;
        if (dist == 0.0f) {
            return;
        }
    }
    lbl_8040AF0C = -1;
    for (i = 0; i < 32; i++) {
        if (lbl_803D8280[i].id != -1) {
            NuVecSub(&d, &lbl_803D9060, &lbl_803D8280[i].position);
            dist = d.x * d.x + d.y * d.y + d.z * d.z;
            if (best < 0.0f || dist < best) {
                lbl_8040AF0C = i;
                best = dist;
            }
        }
    }
    lbl_804088C0 = NULL;
    lbl_804088C4 = NULL;
    if (lbl_8040AF0C != -1) {
        lbl_804088C0 = &lbl_803D8280[lbl_8040AF0C];
        if (lbl_804088C0->id != -1) {
            lbl_804088C4 = &((PartType *)lbl_803D5680)[lbl_804088C0->id];
        }
    }
}
/* Particle editor tables, strings, and asm-only pools. */
static const u32 unk_80199D0C[3] = { 0x3D4CCCCD, 0x3F000000, 0x437F0000 };
static const char unk_80199D18[] = "Type Name";
static const u32 unk_80199D24[19] = {
    0x4E616D65, 0x3A200000, 0, 0x3F800000, 0x25732530, 0x33640000, 0x25730000, 0x43360B61,
    0, 0x43300000, 0x80000000, 0x43360B61, 0, 0x43300000, 0x80000000, 0x46800000,
    0, 0x43300000, 0x80000000,
};
static const char unk_80199D70[] = "Emits per Second";
static const char unk_80199D84[] = "Particle Life";
static const char unk_80199D94[] = "Max Instance Life";
static const u32 unk_80199DA8[14] = {
    0x3F800000, 0x3DCCCCCD, 0x43360B61, 0, 0x43300000, 0x80000000, 0x3F000000, 0,
    0x800000C0, 0x80FF0000, 0x80808080, 0x80404040, 0x4D657373, 0x61676500,
};
static const char unk_80199DE0[] = "Switch Type";
static const u32 unk_80199DEC[2] __attribute__((section(".rodata"))) = { 0x4E6F6E65, 0 };
static const char unk_80199DF4[] = "Global Switch";
static const char unk_80199E04[] = "Switch Menu";
static const char unk_80199E10[] = "Switch Type...";
static const char unk_80199E20[] = "Switch ID";
static const char unk_80199E2C[] = "Draw Flag";
static const char unk_80199E38[] = "Before Fog";
static const char unk_80199E44[] = "After Fog";
static const char unk_80199E50[] = "Super Early";
static const char unk_80199E5C[] = "Panel Mode";
static const u32 unk_80199E68[4] = { 0x80000000, 0x80FF0000, 0x80808080, 0x80404040 };
static const char unk_80199E78[] = "Render Settings";
static const char unk_80199E88[] = "Draw Flag...";
static const char unk_80199E98[] = "Group ID";
static const char unk_80199EA4[] = "Master Test Switch";
static const char unk_80199EB8[] = "Test Page Menu";
static const char unk_80199EC8[] = "Start Page 1";
static const char unk_80199ED8[] = "Start Page 2";
static const char unk_80199EE8[] = "Stop Page 1";
static const char unk_80199EF4[] = "Stop Page 2";
static const char unk_80199F00[] = "Clear Page 1";
static const char unk_80199F10[] = "Clear Page 2";
static const char unk_80199F20[] = "Dpad Mode";
static const char unk_80199F2C[] = "Emitter Rotate";
static const char unk_80199F3C[] = "Gravity Rotate";
static const u32 unk_80199F4C[2] __attribute__((section(".rodata"))) = { 0x4F666673, 0x65740000 };
static const char unk_80199F54[] = "Reflections";
static const char unk_80199F60[] = "Orphan List";
static const u32 unk_80199F6C[2] __attribute__((section(".rodata"))) = { 0x4E657725, 0x64000000 };
static const char unk_80199F74[] = "Emitter Type (General)";
static const char unk_80199F8C[] = "Add Type";
static const char unk_80199F98[] = "Emitter Type (Level)";
static const char unk_80199FB0[] = "Emitter Type";
static const char unk_80199FC0[] = "General List...";
static const char unk_80199FD0[] = "Level List...";
static const char unk_80199FE0[] = "World Scene";
static const char unk_80199FEC[] = "Things Scene";
static const char unk_80199FFC[] = "Instance Select";
static const char unk_8019A00C[] = "World Scene...";
static const char unk_8019A01C[] = "Things Scene...";
static const char unk_8019A02C[] = "Random Distribution";
static const char unk_8019A040[] = "Sequential Distribution";
static const char unk_8019A058[] = "Particle Colour";
static const char unk_8019A068[] = "Colour Grad";
static const char unk_8019A074[] = "Distortion Grad";
static const char unk_8019A084[] = "Alpha Grad";
static const char unk_8019A090[] = "X-axis Distortion";
static const char unk_8019A0A4[] = "Y-axis Distortion";
static const u32 unk_8019A0B8[5] = { 0x43300000, 0, 0x437F0000, 0x3F800000, 0 };
static const char unk_8019A0CC[] = "Particle Jibber";
static const char unk_8019A0DC[] = "Jibber X Freq";
static const char unk_8019A0EC[] = "Jibber X Amp";
static const char unk_8019A0FC[] = "Jibber Y Freq";
static const char unk_8019A10C[] = "Jibber Y Amp";
static const u32 unk_8019A11C[3] = { 0, 0x42000000, 0x447A0000 };
static const char unk_8019A128[] = "Particle Bounce";
static const char unk_8019A138[] = "Plane Offset";
static const char unk_8019A148[] = "Bounce Factor";
static const u32 unk_8019A158[6] = { 0x43300000, 0x80000000, 0xC0000000, 0x40800000, 0, 0x40000000 };
static const char unk_8019A170[] = "Particle Ghosts";
static const char unk_8019A180[] = "Number of Ghosts";
static const char unk_8019A194[] = "Ghost Separation";
static const u32 unk_8019A1A8[2] __attribute__((section(".rodata"))) = { 0, 0x3F800000 };
static const char unk_8019A1B0[] = "Star Settings";
static const char unk_8019A1C0[] = "Number of Points";
static const char unk_8019A1D4[] = "Radius Ratio";
static const u32 unk_8019A1E4[2] __attribute__((section(".rodata"))) = { 0x3DCCCCCD, 0x3F4CCCCD };
static const char unk_8019A1EC[] = "Sound ID";
static const u32 unk_8019A1F8[2] __attribute__((section(".rodata"))) = { 0x4E4F4E45, 0 };
static const char unk_8019A200[] = "Sound Control";
static const u32 unk_8019A210[3] = { 0x4F666600, 0x4F6E2045, 0x64676500 };
static const char unk_8019A21C[] = "Off Edge";
static const char unk_8019A228[] = "Per PART";
static const char unk_8019A234[] = "Continuous";
static const char unk_8019A240[] = "Sound %d Menu";
static const char unk_8019A250[] = "Sound ID...";
static const char unk_8019A25C[] = "Sound Control...";
static const char unk_8019A270[] = "Attached Sounds";
static const char unk_8019A280[] = "Sound %d...";
static const char unk_8019A28C[] = "Collision Spheres";
static const char unk_8019A2A0[] = "Collision Envelope";
static const char unk_8019A2B4[] = "Num Spheres";
static const char unk_8019A2C0[] = "Default Envelope";
static const u32 unk_8019A2D4[1] __attribute__((section(".rodata"))) = { 0x3F800000 };
static const char unk_8019A2D8[] = "Collision Torus";
static const char unk_8019A2E8[] = "Torus Life";
static const char unk_8019A2F4[] = "Base Major Radius";
static const char unk_8019A308[] = "Base Minor Radius";
static const char unk_8019A31C[] = "Major Radius Envelope";
static const char unk_8019A334[] = "Minor Radius Envelope 1";
static const char unk_8019A34C[] = "Minor Radius Envelope 2";
static const u32 unk_8019A364[7] = { 0, 0x43300000, 0x80000000, 0x40A00000, 0, 0x3C23D70A, 0x3F800000 };
static const char unk_8019A380[] = "Damage Flags";
static const u32 unk_8019A390[4] = { 0x476F6F64, 0, 0x4576696C, 0 };
static const char unk_8019A3A0[] = "Particle Damage";
static const char unk_8019A3B0[] = "Damage Flags...";
static const char unk_8019A3C0[] = "Collision Spheres...";
static const char unk_8019A3D8[] = "Collision Torus...";
static const char unk_8019A3EC[] = "Particle Size";
static const char unk_8019A3FC[] = "Width Envelope";
static const char unk_8019A40C[] = "Height Envelope";
static const char unk_8019A41C[] = "Min Size";
static const char unk_8019A428[] = "(%1.01f)";
static const char unk_8019A434[] = "Max Size";
static const char unk_8019A440[] = "Copy Width to Height";
static const char unk_8019A458[] = "Copy Height to Width";
static const u32 unk_8019A470[7] = { 0x3F800000, 0, 0x43300000, 0x80000000, 0x459C4000, 0, 0x3DCCCCCD };
static const char unk_8019A48C[] = "Particle Rotation";
static const char unk_8019A4A0[] = "Rotation Envelope";
static const char unk_8019A4B4[] = "Min Rotation";
static const char unk_8019A4C4[] = "Max Rotation";
static const u32 unk_8019A4D4[5] = { 0x3F800000, 0x3BB40000, 0xC4340000, 0x44B40000, 0x3DCCCCCD };
static const char unk_8019A4E8[] = "Repeat Box";
static const u32 unk_8019A4F4[2] __attribute__((section(".rodata"))) = { 0x585A204C, 0x6F636B00 };
static const char unk_8019A4FC[] = "Repeat Box X";
static const char unk_8019A50C[] = "Repeat Box Y";
static const char unk_8019A51C[] = "Repeat Box Z";
static const u32 unk_8019A52C[7] = {
    0, 0x43300000, 0x80000000, 0x40A00000, 0x3DCCCCCD, 0x52616469, 0x69000000,
};
static const char unk_8019A548[] = "CutOff Rad";
static const char unk_8019A554[] = "Emitter Variation";
static const char unk_8019A568[] = "Rand Emit X";
static const char unk_8019A574[] = "Rand Emit Y";
static const char unk_8019A580[] = "Rand Emit Z";
static const u32 unk_8019A58C[5] = { 0, 0x43300000, 0x80000000, 0x40A00000, 0 };
static const char unk_8019A5A0[] = "Instance Orientation";
static const char unk_8019A5B8[] = "Base Rotation X";
static const char unk_8019A5C8[] = "Base Rotation Y";
static const char unk_8019A5D8[] = "Base Rotation Z";
static const char unk_8019A5E8[] = "Rotation Variation X";
static const char unk_8019A600[] = "Rotation Variation Y";
static const char unk_8019A618[] = "Rotation Variation Z";
static const u32 unk_8019A630[8] = {
    0x43300000, 0x80000000, 0x3BB40000, 0xC3340000, 0x43B40000, 0x3DCCCCCD, 0, 0x43340000,
};
static const char unk_8019A650[] = "Random Start";
static const char unk_8019A660[] = "Rand Start X";
static const char unk_8019A670[] = "Rand Start Y";
static const char unk_8019A680[] = "Rand Start Z";
static const u32 unk_8019A690[4] = { 0x43300000, 0x80000000, 0x40A00000, 0 };
static const char unk_8019A6A0[] = "Start Velocity";
static const char unk_8019A6B0[] = "Emit Point Velocity";
static const char unk_8019A6C4[] = "Start Vel X";
static const char unk_8019A6D0[] = "Start Vel Y";
static const char unk_8019A6DC[] = "Start Vel Z";
static const char unk_8019A6E8[] = "Mag Velocity";
static const char unk_8019A6F8[] = "Rot Y Vel";
static const char unk_8019A704[] = "Rot Z Vel";
static const char unk_8019A710[] = "Ramp Time";
static const u32 unk_8019A71C[11] = {
    0, 0x43300000, 0x80000000, 0x40A00000, 0, 0x3BB40000, 0xC3340000, 0x43B40000,
    0x3DCCCCCD, 0x43340000, 0xC2B40000,
};
static const char unk_8019A748[] = "Scale Effect";
static const char unk_8019A758[] = "Scale Factor";
static const char unk_8019A768[] = "Super Scale";
static const char unk_8019A774[] = "Texture Select";
static const u32 unk_8019A784[4] = { 0x49000000, 0x3D000000, 0x54657874, 0x75726500 };
static const char unk_8019A794[] = "Addative";
static const char unk_8019A7A0[] = "Modulative";
static const char unk_8019A7AC[] = "Subtractive";
static const u32 unk_8019A7B8[2] __attribute__((section(".rodata"))) = { 0x476C6173, 0x73000000 };
static const char unk_8019A7C0[] = "Texture Selector...";
static const char unk_8019A7D4[] = "Emitter Timing";
static const char unk_8019A7E4[] = "Trigger effect inside cutoff";
static const u32 unk_8019A804[2] __attribute__((section(".rodata"))) = { 0x4F6E2054, 0x696D6500 };
static const char unk_8019A80C[] = "Random On Time";
static const char unk_8019A81C[] = "Off Time";
static const char unk_8019A828[] = "Random Off Time";
static const u32 unk_8019A838[5] = { 0x43300000, 0x80000000, 0x40A00000, 0x3C23D70A, 0 };
static const char unk_8019A84C[] = "Emitter Vel";
static const u32 unk_8019A858[14] = {
    0x47726176, 0x69747900, 0x426F756E, 0x63650000, 0x43300000, 0x80000000, 0xC1200000, 0x41A00000,
    0x3F000000, 0, 0x2E000000, 0x70617274, 0, 0x70617200,
};
static const char unk_8019A890[] = "%s\\%s.%s";
static const char unk_8019A89C[] = "%s\\%s.par.bak";
static const char unk_8019A8AC[] = "Saved OK";
static const char unk_8019A8B8[] = "Saved OK - Level Backup Failed";
static const char unk_8019A8D8[] = "Saved OK - General Backup Failed";
static const char unk_8019A8FC[] = "Saved OK - Both Backups Failed";
static const char unk_8019A91C[] = "Level Save Failed";
static const char unk_8019A930[] = "General Save Failed";
static const char unk_8019A944[] = "Both Saves Failed";

void fn_80074F48(PartType *t, s32 ver, PartScene *scene) {
    char name[16];
    s32 i;

    EdFileRead(t->name, 0x10);
    if (ver > 5) {
        for (i = 0; i < 8; i++) {
            t->kinds[i] = EdFileReadChar();
        }
    } else if (ver > 1) {
        t->kinds[0] = EdFileReadChar();
        for (i = 1; i < 8; i++) {
            t->kinds[i] = -1;
        }
    } else {
        t->kinds[0] = 0;
        for (i = 1; i < 8; i++) {
            t->kinds[i] = -1;
        }
    }
    if (ver > 5) {
        for (i = 0; i < 8; i++) {
            EdFileRead(name, 0x10);
            PART_LOOKUP(t->effectIds[i], name, t->kinds[i], scene);
        }
    } else {
        EdFileRead(name, 0x10);
        PART_LOOKUP(t->effectIds[0], name, t->kinds[0], scene);
    }
    t->numEffects = 0;
    for (i = 0; i < 8; i++) {
        if (t->effectIds[i] != -1 && t->effectIds[i] != 9999) {
            t->numEffects++;
        }
    }
    if (ver > 5) {
        t->unk29 = EdFileReadChar();
    } else {
        t->unk29 = 0;
    }
    t->unk2C = EdFileReadFloat();
    t->unk30 = EdFileReadFloat();
    t->unk34 = EdFileReadFloat();
    t->emissionRate = EdFileReadFloat();
    if (ver > 7) {
        t->unk3C = EdFileReadFloat();
    } else {
        t->unk3C = 0.75f;
    }
    t->unk40 = EdFileReadFloat();
    t->unk44 = EdFileReadFloat();
    t->unk48 = EdFileReadFloat();
    t->unk4C = EdFileReadFloat();
    t->unk50 = EdFileReadFloat();
    t->unk54 = EdFileReadFloat();
    t->emissionPeriod = EdFileReadFloat();
    t->emissionPeriodRandom = EdFileReadFloat();
    t->emissionPause = EdFileReadFloat();
    t->emissionPauseRandom = EdFileReadFloat();
    t->unk68[0] = EdFileReadShort();
    t->unk68[1] = EdFileReadShort();
    t->unk68[2] = EdFileReadShort();
    t->unk68[3] = EdFileReadShort();
    t->unk68[4] = EdFileReadShort();
    t->unk68[5] = EdFileReadShort();
    t->flags = EdFileReadUnsignedInt();
    if (t->effectIds[0] == 9999) {
        t->flags |= 0x10;
    }
    if (ver > 8) {
        EdFileRead(name, 0x10);
        t->unk78 = LookupDebrisEffect(name);
        EdFileRead(name, 0x10);
        t->unk7C = LookupDebrisEffect(name);
        EdFileRead(name, 0x10);
        t->unk88 = LookupDebrisEffect(name);
        t->unk80 = EdFileReadFloat();
        t->unk84 = EdFileReadFloat();
    } else if (ver > 4) {
        EdFileRead(name, 0x10);
        t->unk78 = LookupDebrisEffect(name);
        t->unk7C = -1;
        EdFileRead(name, 0x10);
        t->unk88 = LookupDebrisEffect(name);
        t->unk80 = EdFileReadFloat();
        t->unk84 = 60.0f;
    } else if (ver > 2) {
        s32 k;
        t->unk88 = t->unk7C = t->unk78 = -1;
        k = EdFileReadChar();
        EdFileRead(name, 0x10);
        if (k == 0) {
            t->unk78 = LookupDebrisEffect(name);
        } else if (k == 1) {
            t->unk88 = LookupDebrisEffect(name);
        }
        t->unk80 = EdFileReadFloat();
        t->unk84 = 60.0f;
    } else {
        f32 z = 60.0f;
        t->unk78 = -1;
        t->unk7C = -1;
        t->unk88 = -1;
        t->unk80 = z;
        t->unk84 = z;
    }
    if (ver > 3) {
        EdFileRead(name, 0x10);
        t->unk94 = LookupDebrisEffect(name);
        EdFileRead(name, 0x10);
        t->unk8C = LookupDebrisEffect(name);
    } else {
        t->unk8C = -1;
        t->unk94 = -1;
    }
    if (ver > 11) {
        EdFileRead(name, 0x10);
        t->unk90 = PARTLookupType(name);
    } else {
        t->unk90 = -1;
    }
    if (ver > 6) {
        for (i = 0; i < 4; i++) {
            EdFileRead(name, 0x10);
            t->unk98[i] = GetSfxIdN(name, 0x10);
        }
        for (i = 0; i < 4; i++) {
            t->unkA8[i] = EdFileReadChar();
        }
    } else {
        for (i = 0; i < 4; i++) {
            t->unk98[i] = -1;
            t->unkA8[i] = 0;
        }
    }
    if (ver > 9) {
        t->unkAC = EdFileReadFloat();
    } else {
        t->unkAC = 25.0f;
    }
}

void fn_80075B44(s32 page) {
    s32 i;

    lbl_80407B1C();
    fn_8007483C();
    if (lbl_803D9020[page] != 0) {
        lbl_803D9020[page] = 0;
        if (lbl_804088B0 == page) {
            lbl_804088B0 = 0;
        }
    }
    for (i = 0; i < 0x40; i++) {
        PartType *type = &((PartType *)lbl_803D5680)[i];
        if (type->page == page && type->effectIds[0] != -1) {
            type->effectIds[0] = -1;
            type->name[0] = 0;
            lbl_804088A8--;
        }
    }
    for (i = 0; i < 0x20; i++) {
        if ((s8)lbl_803D8280[i].unk32 == page) {
            if (lbl_803D8280[i].id != -1) {
                lbl_803D8280[i].id = -1;
                lbl_804088AC--;
            }
        }
    }
    fn_8007483C();
    lbl_80407B20();
    lbl_803D9000[page] = 0;
}
/* Particle editor data preceding fn_80075C78. */
static const u32 unk_8019A964[3] = { 0, 0x3F800000, 0x3F800000 };
static const char unk_8019A970[] = "Loaded OK";
static const u32 unk_8019A97C[1] __attribute__((section(".rodata"))) = { 0x461C3F9A };
static const char unk_8019A980[] = "Info Box Style";
static const u32 unk_8019A990[2] __attribute__((section(".rodata"))) = { 0x4E6F726D, 0x616C0000 };
static const char unk_8019A998[] = "Data Menu";
static const char unk_8019A9A4[] = "Type Name...";
static const char unk_8019A9B4[] = "Copy Type";
static const char unk_8019A9C0[] = "Delete Type";
static const char unk_8019A9CC[] = "Move Type to Level List";
static const char unk_8019A9E4[] = "Move Type to General List";
static const char unk_8019AA00[] = "Move Type";
static const char unk_8019AA0C[] = "Save all";
static const char unk_8019AA18[] = "Load all";
static const char unk_8019AA24[] = "Instance Flags";
static const char unk_8019AA34[] = "Die when stopped";
static const char unk_8019AA48[] = "Collide with Characters";
static const char unk_8019AA60[] = "Interact only with Active Chars";
static const char unk_8019AA80[] = "Damage Characters";
static const char unk_8019AA94[] = "Don't die when off-screen";
static const char unk_8019AAB0[] = "Is a Collectible";
static const char unk_8019AAC4[] = "Rotate Randomly";
static const char unk_8019AAD4[] = "Ordered Rotate Randomly";
static const char unk_8019AAEC[] = "No Bounce";
static const char unk_8019AAF8[] = "Slot Cannot be Stolen";
static const char unk_8019AB10[] = "Ignore Terrain";
static const char unk_8019AB20[] = "Face Direction of Movement";
static const char unk_8019AB3C[] = "Disable Draw";
static const char unk_8019AB4C[] = "Real Time Lighting";
static const char unk_8019AB60[] = "Ignore Creature";
static const u32 unk_8019AB70[2] __attribute__((section(".rodata"))) = { 0x5468726F, 0x776E0000 };
static const char unk_8019AB78[] = "Can Damage Owner";
static const char unk_8019AB8C[] = "Debris Type";
static const char unk_8019AB98[] = "Part Type";
static const char unk_8019ABA4[] = "Instance Settings";
static const char unk_8019ABB8[] = "Max Instance Life...";
static const char unk_8019ABD0[] = "Instance Orientation...";
static const char unk_8019ABE8[] = "Instance Flags...";
static const char unk_8019ABFC[] = "Trail 1 Debris";
static const char unk_8019AC0C[] = "Trail 1 particles per second";
static const u32 unk_8019AC2C[4] = { 0, 0x43300000, 0x80000000, 0x44960000 };
static const char unk_8019AC3C[] = "Trail 2 Debris";
static const char unk_8019AC4C[] = "Trail 2 particles per second";
static const u32 unk_8019AC6C[4] = { 0, 0x43300000, 0x80000000, 0x44960000 };
static const char unk_8019AC7C[] = "Emitter Debris";
static const char unk_8019AC8C[] = "Impact Debris";
static const char unk_8019AC9C[] = "Impact Part";
static const char unk_8019ACA8[] = "Die Debris";
static const char unk_8019ACB4[] = "Debris Settings";
static const char unk_8019ACC4[] = "Trail 1 Debris...";
static const char unk_8019ACD8[] = "Trail 2 Debris...";
static const char unk_8019ACEC[] = "Emitter Debris...";
static const char unk_8019AD00[] = "Impact Debris...";
static const char unk_8019AD14[] = "Die Debris...";
static const char unk_8019AD24[] = "Impact Part...";
static const char unk_8019AD34[] = "Trails stop when Part stops";
static const char unk_8019AD50[] = "Emitter Settings";
static const char unk_8019AD64[] = "Emitter Vel...";
static const char unk_8019AD74[] = "Gravity...";
static const char unk_8019AD80[] = "Random Start...";
static const char unk_8019AD90[] = "Random Emit...";
static const char unk_8019ADA0[] = "Emits per Sec...";
static const char unk_8019ADB4[] = "Emitter Timing...";
static const char unk_8019ADC8[] = "Radii...";
static const char unk_8019ADD4[] = "GenSort Type";
static const u32 unk_8019ADE4[2] __attribute__((section(".rodata"))) = { 0x52616469, 0x616C0000 };
static const char unk_8019ADEC[] = "Radial Rotor";
static const char unk_8019ADFC[] = "Spheroid";
static const u32 unk_8019AE08[2] __attribute__((section(".rodata"))) = { 0x426F756E, 0x63655900 };
static const char unk_8019AE10[] = "BounceXZ";
static const char unk_8019AE1C[] = "Improved Radial";
static const char unk_8019AE2C[] = "Star Radial";
static const char unk_8019AE38[] = "PART Editor";
static const char unk_8019AE44[] = "Emitter Type...";
static const char unk_8019AE54[] = "Instance Select...";
static const char unk_8019AE68[] = "Instance Settings...";
static const char unk_8019AE80[] = "Emitter Settings...";
static const char unk_8019AE94[] = "Debris Settings...";
static const char unk_8019AEA8[] = "Attached Sounds...";
static const char unk_8019AEBC[] = "Switch Menu...";
static const char unk_8019AECC[] = "Data Menu...";
static const char unk_8019AEDC[] = "Super Scale...";
static const u32 unk_8019AEEC[2] __attribute__((section(".rodata"))) = { 0x3F000000, 0x3F800000 };

void fn_80075C78(s32 arg0) {
    s32 i;
    f32 *p;

    Entry6C *b = lbl_803D8280;
    for (i = 0, p = (f32 *)((s8 *)b + 0x40); i < 0x20; i++, p += 0x6C / 4) {
        if (*(s32 *)((s8 *)p - 0x34) != -1 && *((s8 *)p - 0xE) == arg0) {
            *p = 9999.9f;
        }
    }
    lbl_803D9020[arg0] = 1;
    lbl_804088B0 = arg0;
}

void fn_80075CD8(s32 arg0) {
    *(s32 *)(((s8 *)lbl_803D9020) + (arg0 * 4)) = 0;
    if ((s32) lbl_804088B0 == arg0) {
        lbl_804088B0 = 0;
    }
}
/* Remaining particle editor data, VuMath.h copies, and menu tables. */
static const u32 unk_8019AEF8[26] = {
    0x3F800000, 0x3F800000, 0x43300000, 0x80000000, 0x44960000, 0, 0x43300000, 0x80000000,
    0x41C80000, 0, 0x43360B61, 0x43360B61, 0x42000000, 0x49000000, 0x43300000, 0x80000000,
    0x41200000, 0x41A00000, 0x43300000, 0x80000000, 0x43300000, 0x80000000, 0x43300000, 0x80000000,
    0x41200000, 0,
};
static const char unk_8019AF60[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_8019AF88[] = "VuMtxInitRot NOT fully implemented!";
static const char unk_8019AFAC[] = "Position";
static const u32 unk_8019AFB8[12] = {
    0x49742400, 0, 0x41200000, 0, 0x3F000000, 0x54726967, 0x67657200, 0,
    0x2E62616B, 0, 0x3F000000, 0x3F000000,
};
static const char unk_8019AFE8[] = "INVALID INDEX";

/* Retail .rodata 0x8019AFF6: 2-byte alignment pad to the 4-aligned TU end. */
__asm__(".section \".rodata\"\n.align 2\n");
