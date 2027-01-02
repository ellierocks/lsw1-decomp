#include "types.h"
#include "game/levels.h"
#include "game/turret.h"
#include "numath/nuvec.h"
#include "numath/nuvec_ps.h"

struct fn_80140918_s {
    s32 x;
    s32 y;
    s32 z;
};
extern struct fn_80140918_s lbl_801E1774[];

s32 SetHint(s32, s32);
s32 CurrentHintId();
extern f32 lbl_801AF204[];
extern f32 lbl_801AF208[];
extern f32 lbl_80408E9C;
extern f32 lbl_80409578;
extern s32 lbl_80409AC0;
extern f32 lbl_8040A794;

s32 fn_80140E78(void *);

struct CHRISBUFFER_s {
    void *entries;
    s32 capacity;
    s32 count;
};

struct CHRISLEVELDATA_s {
    u8 pad00000[0x636D0];
    struct CHRISBUFFER_s buffer;
    u8 pad636DC[0x44];
    f32 upperBound;
    f32 lowerBound;
    f32 field63728;
    f32 target;
    f32 current;
    s32 field63734;
};


struct CHRISACTION_s {
    s32 kind;
    f32 value;
};

struct CHRIS43468_s {
    f32 field00[4];
    struct CHRISACTION_s *actions;
    struct CHRISACTION_s *action;
    s32 nextAction;
    s32 actionKind;
    u8 pad20[4];
    f32 remaining;
    u8 pad28[4];
    struct CHRISLEVELDATA_s *data;
};

extern struct CHRISACTION_s lbl_801E17C0[];
extern f32 lbl_802E9B40[4];

void *memset(void *dest, int ch, unsigned int count);

struct MINIKITMESSAGE_s {
    u8 pad00[0x7E];
    s16 field7E;
    s16 field80;
};

f32 NuFmod(f32 dividend, f32 divisor);
extern f32 lbl_803E8394[];

struct CHRISLEVELENTRY_s {
    u8 pad00[0x6C];
    f32 field6C;
};

struct CHRISVALUE_s {
    f32 threshold;
    f32 value;
};

extern f32 lbl_80409B70;

struct CHRISSPLINE_s;

struct CHRISFIGHTER_s {
    struct numtx_s transform;
    u8 pad040[0x20];
    struct nuvec4_s field60;
    u8 pad070[0x10];
    struct nuvec_s field80;
    f32 field8C;
    u8 pad090[0x30];
    s32 pitch;
    s32 yaw;
    u8 pad0C8[8];
    s32 fieldD0;
    struct CHRISSPLINE_s *spline;
    f32 fieldD8;
    f32 fieldDC;
    f32 fieldE0;
    u8 pad0E4[0xC];
    f32 fieldF0;
    f32 fieldF4;
    u8 pad0F8[4];
    s16 fieldFC;
    s16 fieldFE;
    s16 field100;
    u8 pad102[6];
    s32 field108;
    s32 field10C;
    s32 enabled;
    u8 pad114[4];
    s32 field118;
    s32 field11C;
    s32 field120;
    s32 field124;
    u8 pad128[8];
};

struct CHRISWING_s {
    u8 pad000[0x30];
    struct nuvec_s position;
    u8 pad03C[4];
    struct CHRISFIGHTER_s fighters[5];
    struct nuvec_s velocity;
    f32 field63C;
    struct nuvec_s localPosition;
    u8 pad64C[4];
    struct nuvec_s nextPosition;
    u8 pad65C[0xC];
    s32 enabled;
    s32 mode;
    u8 pad670[4];
    s32 field674;
    f32 remainingTime;
    f32 speed;
};

s32 ProcessStarFighter(struct CHRISFIGHTER_s *fighter, struct CHRISBUFFER_s *buffer);
extern struct numtx_s lbl_803E0158;
extern struct nuvec_s lbl_803E0188;

void fn_8002A3A8(struct nugscn_s *scene);

struct CHRISSAVEPROGRESS_s {
    u8 pad0[0x10];
    s16 unk10[0x7F];
    u8 pad10E[2];
    struct {
        u8 pad0[2];
        u8 superkit;
        u8 unk3;
        u8 unk4;
        u8 pad5[3];
    } levels[22];
};

extern struct CHRISSAVEPROGRESS_s lbl_803E0298;
extern u8 gSuperkitTotal[];
extern u8 lbl_8040B0FF;

s32 NuStrCmp(char *a, char *b);
extern char lbl_801E1780[2][16];

struct CHRISPROGRESSCONFIG_s {
    u8 pad0[0x10];
    char *directory;
    char *file;
    u8 pad18[0x33 - 0x18];
    u8 unk33;
    u8 pad34[0x68 - 0x34];
};

extern struct CHRISPROGRESSCONFIG_s lbl_801DC074[];

s32 NuStrICmp(char *, char *);

s32 NuSpecialGetInstanceix(struct nuhspecial_s *);
s32 fn_8005A5F8(s32);

s32 NuSpecialFind(struct nugscn_s *, struct nuhspecial_s *, char *, s32);

struct CHRISVEC4_s {
    struct nuvec_s xyz;
    f32 w;
};

u16 qrand(void);
void MakeWingFormation(struct nuvec_s *start, struct nuvec_s *end, s32 mode, f32 value);

s32 fn_8000ABDC(f32 a, f32 b);
void fn_8000E318(struct numtx_s *matrix, s32 angle);
void fn_8000E498(struct numtx_s *matrix, s32 angle);
void fn_8000E608(struct numtx_s *matrix, s32 angle);

extern char str_SourceFile_Chris[];
extern char str_Assert_ChrisSLevel_OutOfMem[];
extern void (*NuErrorProlog(char *, s32))(char *, ...);

s32 NuStrCpy(char *dest, char *source);
void NuStrCat(char *dest, char *source);
s32 fn_8002A4B0(u32 *buf, u32 *bufend, char *name);
extern char str_Path_LevelsDir[];
extern char lbl_801AF0DC[];
extern char str_Extension_Gsc[];
struct CHRISMINIKITOBJECT_s {
    struct nuhspecial_s special;
    struct numtx_s transform;
    u8 pad4C[0x64 - 0x4C];
    u8 variant;
    u8 pad65[2];
    u8 variantIndex; /* InitMiniKit numbers objects of each variant */
};
struct CHRISMINIRUNNERNAMES_s {
    char *names[6];
};
extern const struct CHRISMINIRUNNERNAMES_s lbl_801AF19C;
extern s32 lbl_8040B0FC;
extern char str_Path_MiniRunnerScript[];
extern char str_Format_MiniRunner[];
struct numtx_s *NuSpecialGetDrawMtx(struct nuhspecial_s *);
s32 sprintf(char *, const char *, ...);
extern s32 lbl_804017F8[6];
extern char lbl_801E17A0[6][5];
extern char str_Format_LevelScript[];
extern char lbl_801AF0F4[];
struct ChrisBolt {
    struct numtx_s transform;
    struct CHRISVEC4_s velocity;
    f32 duration;
    u8 pad54[4];
    s32 owner;
    u8 pad5C[4];
};
struct ChrisBoltPool {
    struct ChrisBolt *bolts;
    s32 count;
    s32 next;
};
extern struct numtx_s lbl_80313268;
extern char lbl_801AF364[];
extern char lbl_801AF378[];
extern char lbl_801AF390[];
extern f32 lbl_801AF3A4[];
extern f32 lbl_801AF3A8[];
void fn_8006DCD4(const char *name, void *pos);
static inline struct ChrisBolt *ChrisBolt_Allocate(struct ChrisBoltPool *pool)
{
    struct ChrisBolt *start, *end, *bolt, *base;

    start = pool->bolts + pool->next;
    end = pool->bolts + pool->count;
    for (bolt = start; bolt < end; ++bolt) {
        if (bolt->duration == lbl_801AF3A4[0])
            goto found;
    }
    base = pool->bolts;
    for (bolt = base; bolt < start; ++bolt) {
        if (bolt->duration == lbl_801AF3A4[0])
            goto found;
    }
    return NULL;
found:
    pool->next = bolt - pool->bolts;
    memset(bolt, 0, sizeof(*bolt));
    return bolt;
}
struct ChrisStripMaterial {
    u8 pad0[0xCC];
    s32 fieldCC;
};
struct ChrisPoolNode {
    struct numtx_s transform;
    struct nuvec_s velocity;
    struct ChrisStripMaterial *material;
    f32 radius;
    f32 firstRadius;
    f32 lastRadius;
    u32 colour;
    u32 firstColour;
    u32 lastColour;
    f32 age;
    f32 duration;
    f32 delay;
    u16 flags;
    u8 pad76[2];
    struct ChrisPoolNode *next;
    struct ChrisPoolNode *previous;
};
struct ChrisPool {
    u16 capacity;
    u16 count;
    struct ChrisPoolNode *nodes;
    struct ChrisPoolNode *free;
    struct ChrisPoolNode *head;
    struct ChrisPoolNode *tail;
};
extern struct ChrisPoolNode **lbl_80409A60;
struct ChrisCameraPlayer {
    u8 pad000[0x6C];
    struct nuvec_s position;
    u8 pad078[0x194];
    u32 flags;
};
extern struct ChrisCameraPlayer *gPlayer1Pointer[];
extern char MenuHeader[];
extern f32 lbl_801AF5DC[];
extern f32 lbl_801AF5E0[];
extern f32 lbl_801AF5E4[];
extern f32 lbl_801AF5E8[];
extern f32 lbl_801AF5EC[];
extern f32 lbl_801AF5F0[];
extern f32 lbl_801AF5F4[];
extern f32 lbl_801AF5F8[];
extern f32 lbl_80409B5C;
extern f32 lbl_80409B60;
extern f32 lbl_80409B64;
extern f32 lbl_80409B68;
extern f32 lbl_80409B6C;
void fn_8000DDD0(struct numtx_s *transform, s32 angle);
void fn_8000E540(struct numtx_s *transform, s32 angle);
void NuVec4MtxTransformVU0(struct nuvec4_s *dest, struct nuvec4_s *src, struct numtx_s *transform);
void *NewRayCast(struct nuvec_s *position, struct nuvec_s *delta, f32 radius, void *context);
void NewGameCameraShake(void *camera, f32 amplitude, f32 duration, f32 speed);
void JudderGameCamera(void *camera, s32 mode, s32 flags, f32 duration);
f32 fn_8000C038(void);
struct ChrisSplinePoint {
    struct nuvec_s position;
    f32 value;
};
struct CHRISSPLINE_s {
    struct ChrisSplinePoint points[64];
    s32 count;
    u8 pad404[0x10];
    f32 lengths[64];
    u8 pad514[0xA];
    u16 field51E;
    s32 field520;
    s32 type;
};
extern f32 lbl_801AF3B8[];
extern f32 lbl_801AF3BC[];
extern f32 lbl_801AF3C0[];
extern f32 lbl_801AF3C4[];
extern f32 lbl_801AF3C8[];
extern struct nuvec_s lbl_801D5964;
extern const f32 lbl_801AF080[];
extern s32 lbl_80409A68;
f32 fn_8000CB50(struct nuvec4_s *v);
extern struct nuvec_s lbl_801D597C;
struct nuvtx_tc1_s {
    struct nuvec_s pnt, nrm;
    s32 diffuse;
    f32 tc[2];
};
extern s32 NuRndrTriStrip3dClip(struct nuvtx_tc1_s *, s32, struct numtx_s *, s32);
struct chris_quad_s {
    struct numtx_s mtx;
    u8 pad40[0xC];
    s32 mtl;
    f32 radius;
    u8 pad54[8];
    u8 r, g, b, a;
};
void InitMiniKit(struct CHRISMINIKIT_s *kit, u32 *cursor, u32 *limit);

static __inline__ void *AllocSpaceState(void **cursor, void **end, u32 size)
{
    u32 start = ((u32)*cursor + 15) & ~15u;
    *cursor = (void *)(start + size);
    if ((u32)*cursor > (u32)*end) {
        NuErrorProlog(str_SourceFile_Chris, 0x122B)(str_Assert_ChrisSLevel_OutOfMem);
    }
    return (void *)start;
}









void *memset();















struct NUTURRETENTRY_s *CreateTurret(struct NUTURRET_s *turrets, char *name, u8 value)
{
    struct nuhspecial_s special;
    struct NUTURRETENTRY_s *entry = NULL;

    if (turrets != NULL && turrets->count < 32 &&
        NuSpecialFind(turrets->scene, &special, name, 1)) {
        entry = &turrets->entries[turrets->count++];
        if (entry != NULL) {
            entry->special = special;
            entry->unk72 = value;
            entry->unk60 = 1.0f;
            entry->unk64 = 70.0f;
            entry->unk68 = 50.0f;
            entry->counter = 1;
        }
    }
    return entry;
}


void FindTurretPlatIDs(struct NUTURRET_s *turrets)
{
    struct NUTURRETENTRY_s *entry;
    s32 i;

    if (turrets != NULL) {
        entry = turrets->entries;
        for (i = 0; i < turrets->count; i++, entry++)
            entry->unk6C = fn_8005A5F8(NuSpecialGetInstanceix(&entry->special));
    }
}


struct NUTURRETENTRY_s *FindTurret(struct NUTURRET_s *turrets, char *name)
{
    struct NUTURRETENTRY_s *entry;
    s32 i;

    if (turrets != NULL) {
        entry = turrets->entries;
        for (i = 0; i < turrets->count; i++, entry++) {
            if (NuStrICmp(name, entry->name) == 0)
                return entry;
        }
    }
    return NULL;
}


struct NUTURRETENTRY_s *FindTurretPlatID(struct NUTURRET_s *turrets, s32 key)
{
    struct NUTURRETENTRY_s *entry;
    s32 i;

    if (turrets != NULL) {
        entry = turrets->entries;
        for (i = 0; i < turrets->count; i++, entry++) {
            if (entry->unk6C == key)
                return entry;
        }
    }
    return NULL;
}

/* Retail .rodata 0x801AF01C..0x801AF020 (stripped/unmatched pool). */
static const u32 __attribute__((section(".rodata"))) unk_801AF01C[1] = {
    0,
};
