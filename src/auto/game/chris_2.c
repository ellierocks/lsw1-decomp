#include "types.h"
#include "game/levels.h"
#include "game/turret.h"
#include "numath/nuvec.h"
#include "numath/nuvec_ps.h"

#include "lsw/gameflags.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nuhgobjtypes.h"
#include "lsw/rippletypes.h"

/* Retail .rodata 0x801AF020..0x801AF06C (stripped/unmatched pool). */
static const u32 unk_801AF020[19] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100,
};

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

void *memset();

void InitMiniKit(struct CHRISMINIKIT_s *kit, u32 *cursor, u32 *limit);

void SetTurretTarget(struct fn_80140918_s* a)
{
    lbl_801E1774[0] = *a;
}

void StoreProgressTurrets(struct lbl_80409410_s *level)
{
    struct NUTURRET_s *turrets;
    struct NUTURRETENTRY_s *entry;
    struct NUTURRETMASK_s *mask;
    s32 i;

    if (level == NULL)
        return;
    mask = level->unk1B4;
    if (mask == NULL)
        return;
    turrets = level->turrets;
    if (turrets == NULL)
        return;

    mask->turretMask = 0;
    entry = turrets->entries;
    for (i = 0; i < turrets->count; i++, entry++) {
        if (entry->flags & 0x80)
            level->unk1B4->turretMask |= 1u << i;
    }
}

void InitRipples(struct ChrisPool **pool, u32 *buf, s32 unused, s32 count)
{
    struct ChrisPool *p;
    struct ChrisPoolNode *nodes;
    s32 n;
    s32 i;
    u32 ptrs;

    p = (struct ChrisPool *)((*buf + 3) & ~3);
    *buf = (u32)p + sizeof(struct ChrisPool);
    *pool = p;
    if (count < 0) {
        count = 0;
    }
    if (count > 0x40) {
        count = 0x40;
    }
    p->capacity = count;
    (*pool)->count = 0;
    n = (*pool)->capacity;
    nodes = (struct ChrisPoolNode *)((*buf + 0x7F) & ~0x7F);
    *buf = (u32)nodes + n * sizeof(struct ChrisPoolNode);
    if (nodes != NULL) {
        for (i = 1; i < n - 1; i++) {
            nodes[i].next = &nodes[i + 1];
            nodes[i].previous = &nodes[i - 1];
        }
        nodes[0].next = &nodes[1];
        nodes[0].previous = &nodes[n - 1];
        nodes[n - 1].previous = &nodes[n - 2];
        nodes[n - 1].next = &nodes[0];
    }
    ptrs = (*buf + 3) & ~3;
    *buf = ptrs + n * 4;
    lbl_80409A60 = (struct ChrisPoolNode **)ptrs;
    (*pool)->nodes = nodes;
    (*pool)->free = (*pool)->nodes;
    (*pool)->head = NULL;
    (*pool)->tail = NULL;
}

extern int erasecount asm("lbl_80409A64");
extern RIPPLE **eraselist asm("lbl_80409A60");
extern float FRAMETIME asm("lbl_80408E9C");

static inline void FreeRippleNode(RIPPLESET *set, RIPPLE *ripple) {
    RIPPLE *unused;
    RIPPLE *used;

    used = set->newest;
    unused = set->free;
    if (set->count > 0) {

        if (ripple->prev) {
            ripple->prev->next = ripple->next;
        } else {
            used = ripple->next;
        }
        if (ripple->next) {
            ripple->next->prev = ripple->prev;
        }

        if (!unused) {
            ripple->prev = ripple;
            ripple->next = ripple;
        } else {
            ripple->next = unused->next;
            unused->next = ripple;
            ripple->prev = unused;
            ripple->next->prev = ripple;
        }
        set->count--;
        set->free = ripple;
        set->newest = used;
        if (!set->count) {
            set->newest = 0;
            set->oldest = 0;
        }
    }
}

static inline void KillRipple(RIPPLESET *set, RIPPLE *ripple) {
    if (set && ripple) {
        if (ripple == set->oldest) {
            set->oldest = set->oldest->next;
        }
        FreeRippleNode(set, ripple);
    }
}

void UpdateRippleSet(RIPPLESET *set) {
    RIPPLE *ripple;
    RIPPLE *next;
    float ratio = 0.0f;
    int i = 0;

    if (set) {
        ripple = set->newest;
        for (i = 0; i < set->count; i++) {
            if (ripple) {
                next = ripple->next;

                if (ripple->time <= ripple->duration) {
                    if (ripple->delay > 0.0f) {
                        ripple->delay -= FRAMETIME;
                    } else {
                        ratio = ripple->time / ripple->duration;
                        if (ripple->flags & RIPPLEF_SIZE) {
                            ripple->size = ripple->start_size + (ripple->end_size - ripple->start_size) * ratio;
                        }
                        if (ripple->flags & RIPPLEF_ALPHA) {
                            ripple->colour.rgba[3] = ripple->start_colour.rgba[3] + (ripple->end_colour.rgba[3] - ripple->start_colour.rgba[3]) * ratio;
                        }
                        if (ripple->flags & RIPPLEF_COLOUR) {
                            ripple->colour.rgba[0] = ripple->start_colour.rgba[0] + (ripple->end_colour.rgba[0] - ripple->start_colour.rgba[0]) * ratio;
                            ripple->colour.rgba[1] = ripple->start_colour.rgba[1] + (ripple->end_colour.rgba[1] - ripple->start_colour.rgba[1]) * ratio;
                            ripple->colour.rgba[2] = ripple->start_colour.rgba[2] + (ripple->end_colour.rgba[2] - ripple->start_colour.rgba[2]) * ratio;
                        }
                        if (ripple->flags & RIPPLEF_PLACE) {
                            ripple->mtx._30 += ripple->velocity.x;
                            ripple->mtx._31 += ripple->velocity.y;
                            ripple->mtx._32 += ripple->velocity.z;
                        }
                    }
                    ripple->time += FRAMETIME;
                } else {
                    eraselist[erasecount++] = ripple;
                }
                ripple = next;
            }
        }

        for (i = 0; i < erasecount; i++) {
            KillRipple(set, eraselist[i]);
            eraselist[i] = 0;
        }
        erasecount = 0;
    }
}

s32 fn_80140E78(void *arg0)
{
    struct chris_quad_s *q = (struct chris_quad_s *)arg0;
    struct nuvtx_tc1_s v[4];
    struct nuvec_s corners[4];
    struct nuvec_s dir;
    struct numtx_s mtx;
    s32 i;
    s32 col;

    dir = lbl_801D597C;
    dir.x = 0.0f;
    dir.y = q->radius;
    dir.z = 0.0f;
    for (i = 0; i < 4; i++) {
        f32 t;
        corners[i].x = dir.x;
        corners[i].y = dir.y;
        corners[i].z = dir.z;
        t = dir.x;
        dir.x = -dir.y;
        dir.y = t;
    }

    v[0].pnt = corners[0];
    v[1].pnt = corners[1];
    v[2].pnt = corners[3];
    v[3].pnt = corners[2];

    v[0].tc[0] = 1.0f;
    v[0].tc[1] = 0.0f;
    v[1].tc[0] = 0.0f;
    v[1].tc[1] = 0.0f;
    v[2].tc[0] = 1.0f;
    v[2].tc[1] = 1.0f;
    v[3].tc[0] = 1.0f;
    v[3].tc[1] = 0.0f;

    col = (q->a << 25) | (q->b << 16) | (q->g << 8) | q->r;
    v[0].diffuse = col;
    v[1].diffuse = col;
    v[2].diffuse = col;
    v[3].diffuse = col;

    mtx = q->mtx;
    return NuRndrTriStrip3dClip(v, 4, &mtx, q->mtl);
}

s32 LookupRippleEffectIndex(char *name)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (NuStrCmp(lbl_801E1780[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

void DrawRippleSet(void *arg0) {
    s32 var_r30;
    void *var_r31;

    var_r30 = 0;
    if (arg0 != NULL) {
        var_r31 = (*(void **)((s8 *)(arg0) + (0xC)));
        if (var_r30 < (s32) (*(u16 *)((s8 *)(arg0) + (2)))) {
            do {
                if (var_r31 != NULL) {
                    fn_80140E78(var_r31);
                    var_r31 = (*(void **)((s8 *)(var_r31) + (0x78)));
                }
                var_r30 += 1;
            } while (var_r30 < (s32) (*(u16 *)((s8 *)(arg0) + (2))));
        }
    }
}

void fn_80141158(struct ChrisPool *pool, const struct numtx_s *transform,
                 const u32 *firstColour, const u32 *lastColour, u16 inputFlags,
                 struct ChrisStripMaterial *material, const struct nuvec_s *inputVelocity,
                 f32 firstRadius, f32 lastRadius, f32 duration, f32 delay)
{
    struct ChrisPoolNode *node;
    u32 first;
    u32 last;
    struct ChrisPoolNode *head;
    struct ChrisPoolNode *free;
    struct ChrisPoolNode *next;
    register u16 flags asm("r6");
    register const struct nuvec_s *velocity asm("r7");
    last = *lastColour;
    node = NULL;
    flags = inputFlags;
    first = *firstColour;
    velocity = inputVelocity;

    if (material != NULL && pool != NULL) {
        u16 capacity;
        register u16 count asm("r9");
        register struct ChrisPoolNode *slot asm("r0");
        head = pool->head;
        capacity = pool->capacity;
        asm("" : "=r"(capacity) : "0"(capacity));
        count = pool->count;
        slot = pool->free;
        if (count < capacity) {
            free = slot;
            {
                struct ChrisPoolNode *first = free->next;
                if (first == free) {
                    next = NULL;
                } else {
                    first->previous = free->previous;
                    free->previous->next = free->next;
                    next = free->next;
                }
            }
            if (head != NULL) {
                free->next = head->next;
                free->next->previous = free;
                free->previous = head;
                head->next = free;
            } else {
                free->next = free;
                free->previous = free;
            }
            ++pool->count;
            pool->free = next;
            pool->head = free;
            if (pool->count == pool->capacity)
                pool->free = NULL;
            node = free;
        }
        if (node == NULL) {
            node = pool->tail;
            pool->head = node;
            pool->tail = node->next;
        } else if (pool->tail == NULL) {
            pool->tail = node;
        }

        if (node != NULL) {
            node->transform = *transform;
            node->material = material;
            if (material->fieldCC == 0)
                ++lbl_80409A68;
            {
                f32 age;
                node->lastRadius = lastRadius;
                age = 0.0f;
                asm volatile("" : : : "memory");
                *(volatile f32 *)&node->radius = firstRadius;
                *(volatile u16 *)&node->flags = flags;
                *(volatile u32 *)&node->lastColour = last;
                *(volatile u32 *)&node->colour = first;
                *(volatile f32 *)&node->age = age;
            }
            node->duration = duration;
            node->delay = delay;
            node->firstRadius = firstRadius;
            node->firstColour = first;
            if (velocity != NULL)
                node->velocity = *velocity;
            else
                node->velocity = lbl_801D5964;
        }
    }
}

/* Retail .rodata 0x801AF084..0x801AF088 (stripped/unmatched pool). */
static const u32 __attribute__((section(".rodata"))) unk_801AF084[1] = {
    0,
};
