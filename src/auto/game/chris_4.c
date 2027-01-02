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
/* .bss: retail range, address order (tools/bss_promote.py) */
static u8 lbl_802E9B20[0x10] __attribute__((section(".bss")));
static u8 lbl_802E9B30[0x10] __attribute__((section(".bss")));
f32 lbl_802E9B40[4] __attribute__((section(".bss")));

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
void fn_8006DCD4(const char *name, void *pos);
/* Retail .rodata 0x801AF210..0x801AF25C (stripped/unmatched pool). */
static const u32 unk_801AF210[19] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100,
};

static inline struct ChrisBolt *ChrisBolt_Allocate(struct ChrisBoltPool *pool)
{
    struct ChrisBolt *start, *end, *bolt, *base;

    start = pool->bolts + pool->next;
    end = pool->bolts + pool->count;
    for (bolt = start; bolt < end; ++bolt) {
        if (bolt->duration == 0.0f)
            goto found;
    }
    base = pool->bolts;
    for (bolt = base; bolt < start; ++bolt) {
        if (bolt->duration == 0.0f)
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









void *memset();













void InitMiniKit(struct CHRISMINIKIT_s *kit, u32 *cursor, u32 *limit);



/* Retail .rodata 0x801AF25C..0x801AF364 (stripped/unmatched pool). */
static const u32 unk_801AF25C[66] = {
    0x2E465350, 0, 0, 0x646F6F72, 0x31367200, 0x646F6F72, 0x31360000, 0x646F6F72,
    0x31357200, 0x646F6F72, 0x31350000, 0x646F6F72, 0x31327200, 0x646F6F72, 0x31320000, 0x646F6F72,
    0x31317200, 0x646F6F72, 0x31310000, 0x646F6F72, 0x31307200, 0x646F6F72, 0x31300000, 0x646F6F72,
    0x39720000, 0x646F6F72, 0x39000000, 0x646F6F72, 0x38720000, 0x646F6F72, 0x38000000, 0x646F6F72,
    0x37720000, 0x646F6F72, 0x37000000, 0x646F6F72, 0x36720000, 0x646F6F72, 0x36000000, 0x646F6F72,
    0x35720000, 0x646F6F72, 0x35000000, 0x646F6F72, 0x34720000, 0x646F6F72, 0x34000000, 0x646F6F72,
    0x33720000, 0x646F6F72, 0x33000000, 0x646F6F72, 0x32720000, 0x646F6F72, 0x32000000, 0x646F6F72,
    0x31720000, 0x646F6F72, 0x31000000, 0x3F800000, 0, 0x43300000, 0x80000000, 0x40C00000,
    0, 0x3F800000,
};

s32 QuickBolt_Add(struct ChrisBoltPool *pool, struct numtx_s *transform, struct CHRISVEC4_s *velocity,
                  f32 duration, s32 owner, s32 sound)
{
    struct ChrisBolt *bolt = ChrisBolt_Allocate(pool);
    if (bolt != NULL) {
        f32 dy = transform->_31 - lbl_80313268._31;
        f32 dx = transform->_30 - lbl_80313268._30;
        f32 xy = dx * dx + dy * dy;
        f32 dz = transform->_32 - lbl_80313268._32;
        if (dz * dz + xy < 4.0e+04f) {
            switch (sound) {
            case -279:
                fn_8006DCD4("Dog_CloneARC170Gun", &transform->_30);
                break;
            case -277:
            case -276:
                fn_8006DCD4("Dog_DroidFighterBlast", &transform->_30);
                break;
            case -278:
                fn_8006DCD4("Dog_TriFighterGuns", &transform->_30);
                break;
            }
        }

        bolt->duration = duration;
        bolt->transform = *transform;
        fn_8000E318(&bolt->transform, 0x4000);
        bolt->velocity = *velocity;
        bolt->owner = owner;
        return 1;
    }
    return 0;
}

void CalcSplinePoint(struct CHRISSPLINE_s *spline, struct ChrisSplinePoint *result, f32 along)
{
    struct ChrisSplinePoint first, last, direction;
    struct ChrisSplinePoint constant, linear, quadratic, cubic, scratch;
    struct ChrisSplinePoint *previous, *current, *next, *following;
    const s32 initialCount = spline->count;
    s32 limit = initialCount - 1;
    f32 scaled = along * limit;
    s32 index = (s32)scaled;
    f32 fraction = scaled - index;
    f32 squared;

    /* Extend the curve beyond the first point with its endpoint direction. */
    if (index <= 0) {
        index = 0;
        NuVecSubPS(&direction, &spline->points[0], &spline->points[1]);
        NuVecNorm(&direction.position, &direction.position);
        NuVecScale(&direction.position, &direction.position, 1.0e+01f);
        NuVecAddPS(&first, &spline->points[0], &direction);
        previous = &first;
        first.value = spline->points[0].value;
    } else {
        if (index > limit)
            index = initialCount;
        previous = &spline->points[index - 1];
    }

    current = &spline->points[index];
    next = &spline->points[index + 1];
    /* Extend the curve beyond the last point the same way. */
    if (index >= spline->count - 2) {
        register u32 end asm("r11");
        register u32 lastPoint asm("r9");
        register u32 offset asm("r9");
        offset = spline->count * sizeof(*current);
        end = offset + (u32)spline;
        lastPoint = end;
        /* Preserve separate addresses for the two endpoint inputs. */
        asm("" : "=b"(lastPoint), "=b"(end) : "0"(lastPoint), "1"(end));
        lastPoint -= sizeof(*current);
        end -= 2 * sizeof(*current);
        NuVecSubPS(&direction, (struct ChrisSplinePoint *)lastPoint, (struct ChrisSplinePoint *)end);
        NuVecNorm(&direction.position, &direction.position);
        NuVecScale(&direction.position, &direction.position, 1.0e+01f);
        NuVecAddPS(&last, (void *)((spline->count << 4) + (u32)spline - 0x10), &direction);
        following = &last;
        last.value = *(f32 *)((u8 *)spline + ((spline->count - 1) << 4) + 0xC);
    } else {
        following = &spline->points[index + 2];
    }

    /* Evaluate the cubic for position and interpolate the fourth component linearly. */
    NuVecAddPS(&constant, current, current);
    NuVecSubPS(&linear, next, previous);
    NuVecScale(&linear.position, &linear.position, fraction);
    NuVecAddPS(&quadratic, previous, previous);
    {
        register struct nuvec_s *dest asm("r3");
        register struct nuvec_s *scaledScratch asm("r30");
        register struct nuvec_s *point asm("r4");
        f32 factor;
        dest = &scratch.position;
        point = &current->position;
        factor = 5.0f;
        /* Keep the scratch address live across both scale calls. */
        NuVecScale(scaledScratch = dest, point, factor);
        NuVecSubPS(&quadratic, &quadratic, scaledScratch);
    }
    NuVecScale(&scratch.position, &next->position, 4.0f);
    NuVecAddPS(&quadratic, &quadratic, &scratch);
    NuVecSubPS(&quadratic, &quadratic, following);
    squared = fraction * fraction;
    NuVecScale(&quadratic.position, &quadratic.position, squared);
    NuVecSubPS(&cubic, current, next);
    NuVecScale(&cubic.position, &cubic.position, 3.0f);
    NuVecSubPS(&cubic, &cubic, previous);
    NuVecAddPS(&cubic, &cubic, following);
    NuVecScale(&cubic.position, &cubic.position, squared * fraction);
    NuVecAddPS(result, &constant, &linear);
    NuVecAddPS(result, result, &quadratic);
    NuVecAddPS(result, result, &cubic);
    NuVecScale(&result->position, &result->position, 0.5f);
    result->value = fraction * (next->value - current->value) + current->value;
}


f32 fn_80142A10(struct CHRISSPLINE_s *spline)
{
    struct ChrisSplinePoint cur;
    struct ChrisSplinePoint prev;
    struct nuvec4_s delta;
    f32 total;
    s32 i;

    total = 0.0f;
    for (i = 0; i < spline->count; i++) {
        s32 j;
        CalcSplinePoint(spline, &prev, (f32)i / (f32)spline->count);
        for (j = 0; j < 10; j++) {
            CalcSplinePoint(spline, &cur, ((f32)i + (f32)(j + 1) / 10.0f) / (f32)spline->count);
            NuVecSubPS(&delta, &cur, &prev);
            total += fn_8000CB50(&delta);
            prev = cur;
        }
        spline->lengths[i] = total;
    }
    return total;
}


/* Stand-in for asm-only FlightSpline_Init's strings ("%s%s", the source path and its assert at
 * 0x801AF3DC..0x801AF410): emitted here so GrabMem's AllocSpaceState assert reuses the
 * path. The SN linker strips the deferred body. */
inline void chris_stripped_801AF3DC(char *buf, char *dir, char *name)
{
    sprintf(buf, "%s%s", dir, name);
    NuErrorProlog("ngc_obj/../chris.c", 0)("Too many splines in %s", buf);
}


/* Retail .rodata 0x801AF410..0x801AF438 (stripped/unmatched pool). */
static const u32 unk_801AF410[10] = {
    0, 0x3F800000, 0x3F800000, 0, 0x43300000, 0x80000000, 0, 0xBF000000,
    0x40000000, 0,
};

void fn_801433C0(void *records, s32 count)
{
    s32 remaining;
    u32 cursor;

    /* Retail walks the 0x50-byte records with its cursor at offset 0x20. */
    remaining = count;
    if (count > 0) {
        cursor = (u32)records + 0x20;
        do {
            *(s16 *)(cursor + 0x22) = 0;
            *(f32 *)(cursor - 0x20) = 80.0f;
            *(f32 *)(cursor - 0x1C) = 55.0f;
            *(f32 *)(cursor - 0x18) = 200.0f;
            *(f32 *)(cursor - 0x14) = 1.0f;
            *(f32 *)(cursor + 0x10) = 0.0f;
            *(f32 *)(cursor + 0x14) = 0.0f;
            *(f32 *)(cursor + 0x18) = 0.0f;
            *(f32 *)(cursor + 0x1C) = 0.0f;
            *(f32 *)(cursor - 0x10) = 0.0f;
            *(f32 *)(cursor - 0xC) = 0.0f;
            *(f32 *)(cursor - 4) = 0.0f;
            *(f32 *)cursor = 0.0f;
            *(f32 *)(cursor + 4) = 0.0f;
            (*(f32 *)((s8 *)(cursor) + (8))) = 0.0f;
            *(f32 *)(cursor + 0xC) = 0.0f;
            (*(f32 *)((s8 *)(cursor) + (-8))) = 200.0f;
            *(s32 *)(cursor + 0x28) = 0xFFFFFF;
            *(s16 *)(cursor + 0x20) = 0;
            *(f32 *)(cursor + 0x2C) = 5.0f;
            cursor += 0x50;
            remaining -= 1;
        } while (remaining != 0);
    }
}


void ResetSpaceLevelAction(struct CHRIS43468_s *state, struct CHRISLEVELDATA_s *data)
{
    struct CHRISBUFFER_s *buffer;
    s32 capacity;

    if (lbl_80409410->unk198 == 0x56) {
        lbl_802E9B40[0] = 4.0f;
        lbl_802E9B40[1] = 4.0f;
        lbl_802E9B40[2] = 4.0f;
        lbl_802E9B40[3] = 1.0f;
        state->field00[0] = -141.0f;
        state->field00[1] = -121.0f;
        state->field00[2] = -1034.0f;
        state->field00[3] = 1.0f;
        state->actions = NULL;
    } else {
        lbl_802E9B40[0] = 4.0f;
        lbl_802E9B40[1] = 4.0f;
        lbl_802E9B40[2] = 4.0f;
        lbl_802E9B40[3] = 1.0f;
        state->field00[0] = -141.0f;
        state->field00[1] = -121.0f;
        state->field00[2] = -1034.0f;
        state->field00[3] = 1.0f;
        state->actions = lbl_801E17C0;
    }
    buffer = &data->buffer;
    if (buffer != NULL) {
        capacity = buffer->capacity;
        if (capacity != 0) {
            memset(buffer->entries, 0, capacity * 0x60);
            buffer->count = 0;
        }
    }
    state->action = 0;
    state->actionKind = 4;
    state->nextAction = 0;
    state->data = data;
    data->target = 1.0f;
    data->current = 1.0f;
}


void StarFighterAlign(struct CHRISFIGHTER_s *fighter, struct nuvec_s *direction,
                 s32 fixedBank, f32 weight)
{
    struct CHRISVEC4_s localDirection, axis;
    struct nuvec_s *local = &localDirection.xyz;
    struct nuvec_s *rotation;
    struct CHRISVEC4_s *axisPtr;
    s32 yaw, pitch;
    s16 turn;
    f32 zero, one, limit, bank;

    NuVecInvMtxRotate(local, direction, &fighter->transform);
    yaw = (s16)fn_8000ABDC(localDirection.xyz.x, localDirection.xyz.z);
    fighter->yaw = yaw;
    NuVecRotateY(local, local, -yaw);
    pitch = (s16)fn_8000ABDC(localDirection.xyz.y, localDirection.xyz.z);
    fighter->pitch = pitch;
    fn_8000E498(&fighter->transform, yaw);
    fn_8000E318(&fighter->transform, -pitch);

    if (fixedBank) {
        fn_8000E608(&fighter->transform, 0x200);
        return;
    }

    axisPtr = &axis;
    rotation = &axisPtr->xyz;
    yaw = (s16)fn_8000ABDC(direction->x, direction->z);
    NuVecRotateY(rotation, direction, -yaw);
    pitch = (s16)fn_8000ABDC(axis.xyz.y, axis.xyz.z);

    one = 1.0f;
    zero = 0.0f;
    axis.xyz.x = one;
    axisPtr->xyz.y = zero;
    axisPtr->xyz.z = zero;
    axisPtr->w = zero;
    NuVecRotateZ(rotation, rotation, (s16)fighter->field8C + 0x4000);
    NuVecRotateX(rotation, rotation, -pitch);
    NuVecRotateY(rotation, rotation, yaw);
    NuVecInvMtxRotate(rotation, rotation, &fighter->transform);

    turn = (s16)fn_8000ABDC(axis.xyz.x, axis.xyz.y);
    if ((f32)turn > lbl_80408E9C * 24000.0f) {
        turn = (s16)(lbl_80408E9C * 24000.0f);
    }
    if ((f32)turn < lbl_80408E9C * -24000.0f) {
        turn = (s16)(lbl_80408E9C * -24000.0f);
    }
    bank = turn;
    if (weight > 2.0f) {
        bank = zero;
    } else if (weight > one) {
        bank *= 2.0f - weight;
    }
    fn_8000E608(&fighter->transform, -(s16)bank);
}


void StarFighter_InitViaSpline(struct CHRISFIGHTER_s *fighter, struct CHRISSPLINE_s *spline)
{
    struct nuvec4_s dir;
    struct nuvec4_s *v;
    struct nuvec_s *direction;

    if (spline->count != 0) {
        NuMtxSetIdentity(&fighter->transform);
        *(struct ChrisSplinePoint *)&fighter->transform._30 = spline->points[0];
        direction = (struct nuvec_s *)&dir;
        NuVecSubPS(direction, &spline->points[1], &spline->points[0]);
        StarFighterAlign(fighter, direction, 0, 1.0f);
        v = &fighter->field60;
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        v->w = 0.0f;
        *(struct ChrisSplinePoint *)&fighter->field80 = spline->points[0];
        fighter->enabled = 1;
        fighter->field10C = 1;
        fighter->fieldD0 = 0;
        fighter->spline = spline;
        fighter->fieldD8 = 0.0f;
        fighter->field118 = 0;
        fighter->field11C = 0;
        fighter->field120 = 0;
        fighter->fieldDC = 0.0f;
        fighter->fieldE0 = 0.0f;
        if (spline->type == 0x57) {
            fighter->fieldFE = -0x114;
        } else if (spline->type == 0x56) {
            fighter->fieldFE = -0x116;
        } else if (spline->type == 0x36) {
            fighter->fieldFE = -0x115;
        } else if (spline->type == 0x55) {
            fighter->fieldFE = -0x117;
        } else if (spline->type == 0x54) {
            fighter->fieldFE = -0x117;
        } else {
            fighter->fieldFE = spline->type;
        }
        fighter->fieldFC = 1;
        fighter->fieldF0 = 1.0f;
        fighter->fieldF4 = 50.0f;
        fighter->field108 = spline->field520;
        fighter->field100 = spline->field51E;
        fighter->field124 = 1;
        switch (spline->type) {
        case 0x54:
        case 0x55:
            fighter->fieldF0 = 1.0f;
            fighter->fieldF4 = 22.5f;
            break;
        case 0x56:
            fighter->fieldF0 = 1.0f;
            fighter->fieldF4 = 22.5f;
            break;
        case 0x36:
            fighter->fieldF4 = 50.0f;
            fighter->fieldF0 = 2.0f;
            break;
        case 0x57:
            fighter->fieldF0 = 1.0f;
            fighter->fieldF4 = 22.5f;
            break;
        case -0x11E:
            fighter->fieldF0 = 1.0f;
            fighter->fieldF4 = 33.0f;
            break;
        }
    }
}


/* Pool of asm-only ShipAim, ProcessStarFighter, DrawStarFighter, MakeWingFormation (retail .rodata 0x801AF49C..0x801AF574). */
static const u32 unk_801AF49C[5] = { 0x3F000000, 0, 0x3F781062, 0x42480000, 0x3F800000 };
static const char unk_801AF4B0[] = "Dog_CloneARC170EngLp";
static const char unk_801AF4C8[] = "Dog_DroidFighterEngLp";
static const char unk_801AF4E0[] = "Dog_TriFighterEngLp";
static const char unk_801AF4F4[] = "Ep3_1_ProtoXWingMissile";
static const u32 unk_801AF50C[21] = { 0x43D98000, 0x40000000, 0x3F800000, 0, 0, 0x43300000, 0x80000000, 0x477FFF00, 0x3F800080, 0x47000000, 0x40800000, 0xC1200000, 0x49742400, 0xC0000000, 0x3F000000, 0x3E800000, 0x3E4CCCCD, 0x42960000, 0x41200000, 0x471C4000, 0x40200000 };

struct c4_ship_s {
    struct numtx_s mtx;
    u8 pad40[0x90];
    s32 fD0;
    u8 *fD4;
    u8 padD8[0x18];
    f32 scale;
    u8 padF4[8];
    s16 fFC;
    s16 type;
    u8 pad100[0xC];
    s32 f10C;
};

struct c4_special_s {
    s32 a, b, c, d;
};

struct c4_level_s {
    u8 pad0[0x1B8];
    u8 *f1B8;
    u8 pad1BC[0x76C - 0x1BC];
    struct c4_special_s specials[1];
};

struct c4_df0_s {
    u8 pad0[0x18];
    u8 *models;
    s16 *map;
};

extern struct c4_df0_s *lbl_80408DF0;
extern s32 lbl_80409B54;
extern s32 lbl_80409B58;
s32 NuSpecialDrawAt(void *, void *);
void fn_80063E40(s32, void *, s32, s16, s16);
void NuMtxPreScaleUVU0(struct numtx_s *, f32);
s32 GameDrawCharacterModel(void *, void *, struct numtx_s *, void *, void *, void *, void *, s32);
void FlightSpline_Draw(void *, s32, s32, s32, s32);

void DrawStarFighter(struct c4_ship_s *arg0) {
    struct numtx_s m1;
    struct numtx_s m2;

    if (arg0->type < 0) {
        s16 t = arg0->type;
        if (t == -0x114 || t == -0x116 || t == -0x115 || t == -0x11E) {
            m1 = arg0->mtx;
            m1._00 *= 1.15f;
            m1._01 *= 1.15f;
            m1._02 *= 1.15f;
            m1._10 *= 1.15f;
            m1._11 *= 1.15f;
            m1._12 *= 1.15f;
            m1._20 *= 1.15f;
            m1._21 *= 1.15f;
            m1._22 *= 1.15f;
            NuSpecialDrawAt(&((struct c4_level_s *)lbl_80409410)->specials[-arg0->type], &m1);
        } else {
            NuSpecialDrawAt(&((struct c4_level_s *)lbl_80409410)->specials[-t], &arg0->mtx);
        }
        if (arg0->type == -0x11E) {
            u8 *p = *(u8 **)(((struct c4_level_s *)lbl_80409410)->f1B8 + 8);
            fn_80063E40(*(s32 *)(p + 0x3E8), &arg0->mtx._30, 1, 0, 0);
        }
    } else {
        s16 ffc = arg0->fFC;
        struct numtx_s *pm = &arg0->mtx;
        f32 scale = arg0->scale;
        s16 idx = lbl_80408DF0->map[arg0->type];
        if (idx != -1) {
            if (scale != 1.0f) {
                m2 = arg0->mtx;
                pm = &m2;
                NuMtxPreScaleUVU0(&m2, scale);
            }
            GameDrawCharacterModel(lbl_80408DF0->models + idx * 0x54, NULL, pm, NULL, NULL, NULL, NULL, ffc);
        }
    }

    if (lbl_80409B58 != 0 && arg0->f10C > 0 && arg0->fD0 == 0 && lbl_80409B54 != 0) {
        u8 *sp = arg0->fD4;
        if (sp != NULL && *(s32 *)(sp + 0x400) != 0) {
            FlightSpline_Draw(sp, -1, 0x00FF0000, 0x00FFFF00, 3);
        }
    }
}

/* Pool of asm-only MakeWingFormation (retail .rodata 0x801AF568..0x801AF574). */
static const u32 unk_801AF568[3] = { 0xC0A00000, 0, 0x40000000 };

void ProcessWing(struct CHRISWING_s *wing, struct CHRISBUFFER_s *buffer)
{
    struct nuvec_s step;
    struct CHRISFIGHTER_s *fighter;
    s32 mode, count;
    u32 enabledAddress;
    s32 result = 0;

    if (wing->enabled == 0) {
        return;
    }

    mode = wing->mode;
    if (mode <= 1) {
        if (mode >= 0) {
            struct nuvec_s *velocity = &wing->velocity;
            struct nuvec_s *position = &wing->position;
            struct nuvec_s *stepVec;
            f32 time, localZ;

            if (mode == 0) {
                NuVecSub(velocity, &lbl_803E0188, position);
                wing->field63C = 1.0f;
                NuVecNorm(velocity, velocity);
                NuVecScale(velocity, velocity, wing->speed);
            }
            stepVec = &step;
            NuVecScale(stepVec, velocity, lbl_80408E9C);
            NuVecAddPS(position, position, stepVec);
            NuVecInvMtxTransform(&wing->localPosition, position, &lbl_803E0158);
            time = wing->remainingTime - lbl_80408E9C;
            wing->remainingTime = time;
            if (time < 0.0f ||
                (((localZ = wing->localPosition.z) > 800.0f) && wing->mode == 1) ||
                (localZ < 0.0f && wing->mode == 0)) {
                wing->enabled = 0;
            }
        }
    }

    fighter = wing->fighters;
    /* The enabled-field cursor advances independently of the fighter argument. */
    enabledAddress = (u32)&fighter->enabled;
    count = sizeof(wing->fighters) / sizeof(*fighter);
    do {
        s32 enabled = *(s32 *)enabledAddress;

        enabledAddress += sizeof(*fighter);
        if (enabled != 0) {
            result |= ProcessStarFighter(fighter, buffer);
        }
        fighter++;
        count--;
    } while (count != 0);
    if (result == 0) {
        wing->field674 = 1;
    }
    if (wing->field674 != 0) {
        struct nuvec_s *stepVec = &step;

        NuVecScale(stepVec, &wing->velocity, lbl_80408E9C);
        NuVecAddPS(&wing->nextPosition, &wing->position, stepVec);
    }
}


/* Pool of asm-only ResetSpaceLevel (retail .rodata 0x801AF580..0x801AF5C4). */
static const u32 unk_801AF580[17] = { 0xC30D0000, 0xC2F20000, 0xC4814000, 0, 0xC4B61CCD, 0x43A34000, 0xC3C50000, 0x3F8CCCCD, 0x3F800000, 0x43D98000, 0x4303199A, 0x42BDF470, 0x426DCC7A, 0x43440000, 0x426CCCCD, 0x41200000, 0x40400000 };

void ProcessSpaceLevelActionList(struct CHRIS43468_s *state)
{
    struct CHRISVEC4_s from, to, rotated, transformed;
    struct CHRISVEC4_s *fromPtr, *toPtr;
    struct CHRISVEC4_s *rotatedPtr, *transformedPtr;
    struct CHRISACTION_s *actions;
    s32 advanced = 0;
    f32 one, time, first, second;

    actions = state->actions;
    if (actions == NULL) {
        return;
    }
    if (state->actionKind == 4) {
        advanced = 1;
        state->action = &actions[state->nextAction++];
        state->actionKind = state->action->kind;
        if (state->actionKind == 3) {
            state->action = actions;
            state->nextAction = 1;
            state->actionKind = actions[0].kind;
        }
    }
    if (advanced) {
        switch (state->actionKind) {
        case 0:
            state->remaining = state->action->value;
            break;
        case 1:
            toPtr = &to;
            toPtr->xyz = lbl_803E0188;
            fromPtr = &from;
            fromPtr->xyz.x = 0.0f;
            fromPtr->xyz.y = 0.0f;
            fromPtr->xyz.z = 300.0f;
            fromPtr->w = 1.0f;
            /* The matrix immediately precedes lbl_803E0188 in the retail layout. */
            NuVecMtxTransform(&fromPtr->xyz, &fromPtr->xyz,
                              (struct numtx_s *)((u32)&lbl_803E0188 - 0x30));
            MakeWingFormation(&fromPtr->xyz, &toPtr->xyz, 1, state->action->value);
            state->actionKind = 4;
            break;
        case 2:
            first = -10.0f;
            second = -5.0f;
            one = 1.0f;
            rotatedPtr = &rotated;
            rotatedPtr->xyz.x = first;
            rotatedPtr->xyz.y = second;
            rotatedPtr->xyz.z = first;
            rotatedPtr->w = one;
            NuVecRotateZ(&rotatedPtr->xyz, &rotatedPtr->xyz, qrand());
            NuVecMtxTransform(&rotatedPtr->xyz, &rotatedPtr->xyz, &lbl_803E0158);
            transformedPtr = &transformed;
            transformedPtr->xyz.x = 0.0f;
            transformedPtr->xyz.y = 0.0f;
            transformedPtr->xyz.z = 400.0f;
            transformedPtr->w = one;
            NuVecMtxTransform(&transformedPtr->xyz, &transformedPtr->xyz, &lbl_803E0158);
            MakeWingFormation(&rotatedPtr->xyz, &transformedPtr->xyz, 0, state->action->value);
            state->actionKind = 4;
            break;
        }
    }

    if (state->actionKind == 0) {
        time = state->remaining - lbl_80408E9C;
        state->remaining = time;
        if (time <= 0.0f) {
            state->actionKind = 4;
        }
    }
}


/* Retail .rodata 0x801AF5DC..0x801AF5FC (stripped/unmatched pool). */
static const u32 unk_801AF5DC[8] = {
    0x420C0000, 0x3F800000, 0xC20C0000, 0, 0x3F000000, 0x3E4CCCCD, 0x41200000, 0x40400000,
};

/* SpaceRumbleProcess reads its pool through the retail labels: GCC's literal order (0.0f before
 * 1.0f) would not match retail's 35, 1, -35, 0 without changing its schedule. */
extern f32 lbl_801AF5DC[];
extern f32 lbl_801AF5E0[];
extern f32 lbl_801AF5E4[];
extern f32 lbl_801AF5E8[];
extern f32 lbl_801AF5EC[];
extern f32 lbl_801AF5F0[];
extern f32 lbl_801AF5F4[];
extern f32 lbl_801AF5F8[];

void SpaceRumbleProcess(void)
{
    struct numtx_s transform;
    struct nuvec_s position, *origin;
    struct nuvec4_s delta, *rotated;
    s32 i;
    register f32 negative asm("fr28");
    register f32 positive asm("fr29");
    f32 nearest;
    f32 zero;
    f32 timer;

    nearest = lbl_801AF5DC[0];

    if (gPlayer1Pointer[0]->flags & 0x01000000) {
        position = gPlayer1Pointer[0]->position;
        origin = &position;
    } else {
        position = gPlayer1Pointer[1]->position;
        origin = &position;
    }
    fn_8000DDD0(&transform, 0x2000);
    i = 0;
    rotated = &delta;
    fn_8000E540(&transform, 0x2000);
    {
        f32 one;
        zero = lbl_801AF5E8[0];
        one = lbl_801AF5E0[0];
        negative = lbl_801AF5E4[0];
        /* Keep the zero and negative loads ordered as in the retail setup. */
        asm("" : "=f"(zero) : "0"(zero), "f"(negative));
        positive = lbl_801AF5DC[0];
        delta.w = one;
    }
    do {
        switch (i) {
        case 0:
        case 6:
            delta.x = negative;
            goto xAxis;
        case 1:
        case 7:
            delta.x = positive;
xAxis:
            delta.y = zero;
            delta.z = zero;
            break;
        case 2:
        case 8:
            delta.y = negative;
            goto yAxis;
        case 3:
        case 9:
            delta.y = positive;
yAxis:
            delta.x = zero;
            delta.z = zero;
            break;
        case 4:
        case 10:
            delta.z = negative;
            goto zAxis;
        case 5:
        case 11:
            delta.z = positive;
zAxis:
            delta.x = zero;
            delta.y = zero;
            break;
        }
        if (i > 5)
            NuVec4MtxTransformVU0(&delta, &delta, &transform);
        if (NewRayCast(origin, (struct nuvec_s *)rotated, lbl_801AF5EC[0], NULL) != NULL) {
            delta.x = NuFsqrt(delta.z * delta.z + (delta.x * delta.x + delta.y * delta.y));
            if (delta.x < nearest)
                nearest = delta.x;
        }
        i++;
    } while (i <= 11);
    if (nearest < lbl_801AF5DC[0]) {
        f32 amplitude;
        register f32 speed asm("fr3");
        zero = lbl_801AF5E0[0];
        zero -= nearest / lbl_801AF5DC[0];
        amplitude = zero * lbl_80409B68 + lbl_80409B6C;
        speed = zero * lbl_80409B60 + lbl_80409B64;
        NewGameCameraShake(MenuHeader, amplitude, lbl_801AF5F0[0], speed);
    }
    timer = lbl_80409B5C - lbl_80408E9C;
    lbl_80409B5C = timer;
    if (timer < lbl_801AF5E8[0]) {
        JudderGameCamera(MenuHeader, 2, 0, lbl_801AF5F0[0]);
        lbl_80409B5C = fn_8000C038() * lbl_801AF5F4[0] + lbl_801AF5F8[0];
    }
}


/* Pool of asm-only ProcessSpaceLevel, DrawSpaceLevel (retail .rodata 0x801AF5FC..0x801AF628). */
static const char unk_801AF5FC[] = "door_to_c";
static const char unk_801AF608[] = "door_to_b";
static const u32 unk_801AF614[5] = { 0, 0xBF800000, 0x43D98000, 0x43440000, 0 };

void ProcessCurrentSpeed(struct lbl_80409410_s *level, const struct CHRISVALUE_s *entry)
{
    f32 threshold = entry->threshold;
    struct CHRISLEVELDATA_s *data = level->unk1984;
    f32 target, current, value;

    if (threshold != 0.0f) {
        do {
            if (data->lowerBound < threshold && data->upperBound >= threshold) {
                data->target = entry->value;
            }
            threshold = (++entry)->threshold;
        } while (threshold != 0.0f);
    }
    target = data->target;
    current = data->current;
    if (target > current) {
        f32 next = (lbl_80408E9C * lbl_80409B70) + current;
        data->current = next;
        if (next > target) {
            data->current = target;
        }
    } else if (target < current) {
        f32 next = current - lbl_80408E9C * lbl_80409B70;
        data->current = next;
        if (next < target) {
            data->current = target;
        }
    }
    level->unk2DC[0]->field6C = data->current * 20.0f;
    if (level->unk198 == 0x56) {
        value = level->unk2DC[0]->field6C;
        if (value != 0.0f) {
            data->field63728 = value / 11.0f;
        }
    }
}



/* Retail .rodata 0x801AF634..0x801AF63C (stripped/unmatched pool). */
static const u32 __attribute__((section(".rodata"))) unk_801AF634[2] = {
    0x43656E74, 0x72650000,
};

static __inline__ void *AllocSpaceState(void **cursor, void **end, u32 size)
{
    u32 start = ((u32)*cursor + 15) & ~15u;
    *cursor = (void *)(start + size);
    if ((u32)*cursor > (u32)*end) {
        NuErrorProlog("ngc_obj/../chris.c", 0x122B)("Out of mem for Chris S Level");
    }
    return (void *)start;
}

void GrabMem(struct lbl_80409410_s *level)
{
    struct CHRISLEVELDATA_s *data;
    f32 entry;

    level->unk1980 = 1;
    switch (level->unk198) {
    case 0x56:
        data = AllocSpaceState(&level->creditBuffer, &level->creditBufferEnd, 0x63F40);
        level->unk1984 = data;
        data->buffer.entries = (u8 *)data + 0x5D6D0;
        data->buffer.capacity = 0x100;
        level->unk1984->field63728 = 1.0f;
        if (level->unk198 == 0x56) {
            entry = level->unk2DC[0]->field6C;
            if (entry != 0.0f) {
                level->unk1984->field63728 = entry / 11.0f;
            }
        }
        level->unk1984->field63734 = 0;
        break;
    case 0x1B:
    case 0x1C:
    case 0x1D:
        level->unk198C = AllocSpaceState(&level->creditBuffer, &level->creditBufferEnd, 0xB020);
        break;
    default:
        level->unk1980 = 0;
        break;
    }
}
