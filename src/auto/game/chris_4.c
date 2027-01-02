#include "types.h"
#include "game/levels.h"
#include "game/turret.h"
#include "numath/nuvec.h"
#include "numath/nuvec_ps.h"

#include "lsw/aiscript.h"
#include "lsw/edfile.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/nucameratypes.h"
#include "lsw/nudlisttypes.h"

/* Retail .rodata 0x801AF210..0x801AF25C (stripped/unmatched pool). */
static const u32 unk_801AF210[19] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100,
};

/* Retail .rodata 0x801AF25C..0x801AF34C (stripped/unmatched pool). */
static const u32 unk_801AF25C[60] = {
    0x2E465350, 0, 0, 0x646F6F72, 0x31367200, 0x646F6F72, 0x31360000, 0x646F6F72,
    0x31357200, 0x646F6F72, 0x31350000, 0x646F6F72, 0x31327200, 0x646F6F72, 0x31320000, 0x646F6F72,
    0x31317200, 0x646F6F72, 0x31310000, 0x646F6F72, 0x31307200, 0x646F6F72, 0x31300000, 0x646F6F72,
    0x39720000, 0x646F6F72, 0x39000000, 0x646F6F72, 0x38720000, 0x646F6F72, 0x38000000, 0x646F6F72,
    0x37720000, 0x646F6F72, 0x37000000, 0x646F6F72, 0x36720000, 0x646F6F72, 0x36000000, 0x646F6F72,
    0x35720000, 0x646F6F72, 0x35000000, 0x646F6F72, 0x34720000, 0x646F6F72, 0x34000000, 0x646F6F72,
    0x33720000, 0x646F6F72, 0x33000000, 0x646F6F72, 0x32720000, 0x646F6F72, 0x32000000, 0x646F6F72,
    0x31720000, 0x646F6F72, 0x31000000, 0x3F800000,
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

int ProcessStarFighter(starfighter_s *fighter, void *bolts);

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
void MakeWingFormation(VUVEC4 *from, VUVEC4 *to, float time, int towards);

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

extern unsigned short SeekRot(unsigned short from, unsigned short to, float speed);
extern int JediRollDeg asm("lbl_80409AF0");
extern int JediTiltDeg asm("lbl_80409AF4");
extern SOCKPOSITION *PlayerSPos asm("lbl_80409AE0");
extern VUVEC4 PlayerVel asm("lbl_802E9B30");
extern VUVEC4 PlayerPos asm("lbl_802E9B20");
extern void SeekMom(NUVEC *speed, NUVEC *goal, NUVEC *rate);
extern float ForceAlongSock(GameObject_s *obj);
extern void NuVecMtxRotate_(NUVEC *out, NUVEC *v, NUMTX *m) asm("NuVecMtxRotate");
extern void KeepVehicleOnScreen(GameObject_s *obj, int unused);
extern GAMESAVE Game asm("lbl_803E0298");
extern float JediSFighterSpeedZ asm("lbl_80409B08");
extern float JediSFighterSpeedX asm("lbl_80409B04");
extern void MoveInactiveVehicle(GameObject_s *obj, int push);
extern int JediSFighterQUATMETHOD asm("lbl_80409B00");
extern int JediSFighterQUATINC asm("lbl_80409AFC");
extern worldinfo_s *WORLD asm("lbl_80409410");
extern void SockRotationMatrix(SOCKSYS *all, SOCKSPOT *spot, NUMTX *mtx, int step, int method);

int ChrisMovePlayer_JediStarFighter_Twist(GameObject_s *obj) {
    NUVEC accel;
    NUMTX mtx;
    GAMEPAD_s *pad;
    int turn;
    int tilt;
    float part = 0.0f;

    pad = obj->packet->controller;
    obj->rotation_mode = ROTATION_TWIST;
    SockRotationMatrix(WORLD->socks, &obj->sock.spot, &mtx, JediSFighterQUATINC, JediSFighterQUATMETHOD);
    obj->packet->twist_mtx = mtx;

    if (obj->packet->flags & PACKETF_PASSIVE) {
        MoveInactiveVehicle(obj, 1);
    } else {
        obj->wanted_velocity.x = obj->wanted_velocity.y = obj->wanted_velocity.z = 0.0f;
        if (pad->speed > 0.0f) {
            obj->wanted_velocity.x = pad->x * pad->speed * JediSFighterSpeedX;
            obj->wanted_velocity.y = -pad->z * pad->speed * JediSFighterSpeedZ;
            if (Game.options.invert_y) {
                obj->wanted_velocity.y = -obj->wanted_velocity.y;
            }
        }
        KeepVehicleOnScreen(obj, 1);
        obj->wanted_velocity.z = 0.0f;
        NuVecMtxRotate_(&obj->wanted_velocity, &obj->wanted_velocity, &obj->packet->twist_mtx);
        accel.x = accel.y = accel.z = obj->api.character->game->acceleration;
        ForceAlongSock(obj);
        SeekMom(&obj->api.velocity, &obj->wanted_velocity, &accel);
    }

    *(NUVEC *)&PlayerPos = obj->api.middle;
    *(NUVEC *)&PlayerVel = obj->api.velocity;
    PlayerSPos = &obj->sock;

    turn = pad->z * (float)((JediTiltDeg << 16) / 360);
    tilt = pad->x * (float)((JediRollDeg << 16) / 360);
    obj->api.pitch = SeekRot(obj->api.pitch, turn, 6.0f);
    obj->packet->twist_roll = SeekRot(obj->packet->twist_roll, tilt, 6.0f);
    obj->packet->twist_pitch = turn;
    obj->packet->twist_yaw = 0;

    part = 1.0f - part;
    if (part < 0.0f) {
        part = 0.0f;
    }
    return 1;
}

extern float FRAMETIME asm("lbl_80408E9C");
extern GameObject_s *Player[MAX_PLAYERS] asm("gPlayer1Pointer");
extern int ObjHitObj(GameObject_s *by, GameObject_s *obj, int hurt);
extern void NuVecScale_(NUVEC *out, NUVEC *v, float scale) asm("NuVecScale");

static inline void vu_add(VUVEC4 *result, VUVEC4 *a, VUVEC4 *b) {
    __asm__ __volatile__("psq_l 1,0(%1),0,0\n\tpsq_l 3,0(%2),0,0\n\tpsq_l 2,8(%1),1,0\n\tpsq_l 4,8(%2),1,0\n\t"
        "ps_add 1,1,3\n\tps_add 2,2,4\n\tpsq_st 1,0(%0),0,0\n\tpsq_st 2,8(%0),1,0"
        : : "b"(result), "b"(a), "b"(b) : "fr1", "fr2", "fr3", "fr4", "memory");
}

static inline void vu_scale(VUVEC4 *result, VUVEC4 *a, float s) {
    NuVecScale_((NUVEC *)result, (NUVEC *)a, s);
}

void QuickBolt_Process(quickboltinfo *info) {
    VUVEC4 position0;
    VUVEC4 position1;
    int active[2];
    VUVEC4 step;
    quickbolt_s *bolt;
    quickbolt_s *end;

    if (info && info->count) {
        if (Player[0] && Player[0]->api.is_player) {
            active[0] = 1;
            position0.f[0] = Player[0]->api.matrix._30;
            position0.f[1] = Player[0]->api.matrix._31;
            position0.f[2] = Player[0]->api.matrix._32;
        } else {
            active[0] = 0;
        }
        if (Player[1] && Player[1]->api.is_player) {
            active[1] = 1;
            position1.f[0] = Player[1]->api.matrix._30;
            position1.f[1] = Player[1]->api.matrix._31;
            position1.f[2] = Player[1]->api.matrix._32;
        } else {
            active[1] = 0;
        }
        end = info->bolts + info->count;
        for (bolt = info->bolts; bolt < end; bolt++) {
            if (bolt->time != 0.0f) {
                vu_scale(&step, &bolt->velocity, FRAMETIME);
                vu_add(&bolt->rows[3], &bolt->rows[3], &step);
                if (active[0]) {
                    if ((bolt->rows[3].f[0] - position0.f[0]) * (bolt->rows[3].f[0] - position0.f[0]) +
                        (bolt->rows[3].f[1] - position0.f[1]) * (bolt->rows[3].f[1] - position0.f[1]) +
                            (bolt->rows[3].f[2] - position0.f[2]) * (bolt->rows[3].f[2] - position0.f[2]) < 1.0f) {
                        bolt->time = 0.0f;
                        ObjHitObj(0, Player[0], 1);
                    }
                }
                if (active[1]) {
                    if ((bolt->rows[3].f[0] - position1.f[0]) * (bolt->rows[3].f[0] - position1.f[0]) +
                        (bolt->rows[3].f[1] - position1.f[1]) * (bolt->rows[3].f[1] - position1.f[1]) +
                            (bolt->rows[3].f[2] - position1.f[2]) * (bolt->rows[3].f[2] - position1.f[2]) < 1.0f) {
                        bolt->time = 0.0f;
                        ObjHitObj(0, Player[1], 1);
                    }
                }
                bolt->time -= FRAMETIME;
                if (bolt->time < 0.0f) {
                    bolt->time = 0.0f;
                }
            }
        }
    }
}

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

#define FILE_NAME "ngc_obj/../chris.c"

extern void EdFileSetSwap() asm("fn_8006F8A8");
extern int EdFileClose(void);
extern float EvaluateSplineLength(flightspline_s *line) asm("fn_80142A10");
extern float EdFileReadFloat(void);
extern ErrorFunction *NuErrorProlog_(char *file, int line) asm("NuErrorProlog");
extern int EdFileReadInt(void);
extern int EdFileOpen(char *name, int mode);
extern void EdFileSetMedia(int media) asm("fn_8006F7E0");
extern char *FSP_Extension asm("lbl_80409AE4");
extern void CalcSplinePoint_(flightspline_s *spline, VUVEC4 *point, float t) asm("CalcSplinePoint");
extern float SPLINEINC asm("lbl_80409B18");
extern float PODRACE_SPLINEINC asm("lbl_80409B1C");
extern int Area asm("lbl_804093C8");
extern float NuVecMag_(NUVEC *v) asm("fn_8000CB50");

static inline float vu_length(VUVEC4 *a) {
    return NuVecMag_((NUVEC *)a);
}

static inline void vu_sub(VUVEC4 *result, VUVEC4 *a, VUVEC4 *b) {
    __asm__ __volatile__("psq_l 1,0(%1),0,0\n\tpsq_l 3,0(%2),0,0\n\tpsq_l 2,8(%1),1,0\n\tpsq_l 4,8(%2),1,0\n\t"
        "ps_sub 1,1,3\n\tps_sub 2,2,4\n\tpsq_st 1,0(%0),0,0\n\tpsq_st 2,8(%0),1,0"
        : : "b"(result), "b"(a), "b"(b) : "fr1", "fr2", "fr3", "fr4", "memory");
}

static inline float EvaluateSplineLengthPod(flightspline_s *line) {
    VUVEC4 to;
    VUVEC4 from;
    VUVEC4 along;
    float total = 0.0f;
    float t = 1.0f;

    if (line->count) {
        CalcSplinePoint_(line, &to, t);
        while (t > 0.0f) {
            from = to;
            if (Area == AREA_MOS_ESPA_POD_RACE) {
                t -= PODRACE_SPLINEINC;
            } else {
                t -= SPLINEINC;
            }
            if (t < 0.0f) {
                t = 0.0f;
            }
            CalcSplinePoint_(line, &to, t);
            vu_sub(&along, &to, &from);
            total += vu_length(&along);
        }
    }
    return total;
}

static inline int repeats(flightspline_s *curve) {
    if (curve->interval != 0.0f) {
        if (!curve->repeats) {
            return 1;
        }
        return --curve->repeats_left;
    }
    return 0;
}

static inline void ReadFlightSpline(flightspline_s *line, int version, int index) {
    int j;

    line->count = EdFileReadInt();
    line->start_time = EdFileReadFloat();
    line->type = EdFileReadInt();
    line->unused528 = 1;
    if (version >= 2) {
        line->interval = EdFileReadFloat();
        line->repeats = EdFileReadInt();
    } else {
        line->interval = 0.0f;
        line->repeats = 0;
    }
    if (version >= 3) {
        line->target_id = EdFileReadInt();
        line->id = EdFileReadInt();
    } else {
        line->id = index;
        line->target_id = STARTARGET_NONE;
    }
    for (j = 0; j < line->count; j++) {
        line->points[j].f[0] = EdFileReadFloat();
        line->points[j].f[1] = EdFileReadFloat();
        line->points[j].f[2] = EdFileReadFloat();
        line->points[j].f[3] = EdFileReadFloat();
    }
}

void FlightSpline_Init(flightspline_s *splines, int max) {
    char name[0x100];
    int count;
    int version;
    int i;
    int j;

    EdFileSetSwap(1);
    sprintf(name, "%s%s", WORLD->path, FSP_Extension);
    EdFileSetMedia(EDFILE_DISC);
    if (EdFileOpen(name, EDFILE_READ)) {

        version = EdFileReadInt();
        count = EdFileReadInt();
        if (count > max) {
            NuErrorProlog_(FILE_NAME, 2322)("Too many splines in %s", name);
        }
        for (i = 0; i < count; i++) {
            ReadFlightSpline(&splines[i], version, i);
        }

        if (version > 3) {
            for (i = 0; i < count; i++) {
                splines[i].length = EdFileReadFloat();
                if (version > 4) {
                    for (j = 0; j < splines[i].count; j++) {
                        splines[i].lengths[j] = EdFileReadFloat();
                    }
                } else {
                    splines[i].length = EvaluateSplineLength(&splines[i]);
                }
            }
        } else {
            for (i = 0; i < count; i++) {
                splines[i].length = EvaluateSplineLengthPod(&splines[i]);
            }
        }
        for (; i < max; i++) {
            splines[i].count = 0;
        }
        EdFileClose();
    }
    EdFileSetSwap(0);
}

extern void NuVecRotateY_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateY");
extern void NuVecRotateX_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateX");
extern void NuVecRotateZ_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateZ");
extern NUANG NuAtan2D(float y, float x) asm("fn_8000ABDC");

static inline void DrawLine_Now(VUVEC4 *from, VUVEC4 *to, int colour, int depth) {
}

static inline void vu_set(VUVEC4 *result, float x, float y, float z, float w) {
    result->f[0] = x;
    result->f[1] = y;
    result->f[2] = z;
    result->f[3] = w;
}

static inline void CalcSplinePoints(flightspline_s *spline, VUVEC4 *points, int count) {
    float step = 1.0f / (count - 1);
    float t = step;
    int i;

    points[0] = spline->points[0];
    for (i = 1; i < count - 1; i++, t += step) {
        CalcSplinePoint_(spline, &points[i], t);
    }
    points[count - 1] = spline->points[spline->count - 1];
}

static inline void DrawCross_Now(VUVEC4 *place, float size, int colour, int depth) {
}

void FlightSpline_Draw(flightspline_s *spline, int current, int colour, int colour2, int mode) {
    VUVEC4 along;
    VUVEC4 point[512];
    VUVEC4 side;
    VUVEC4 left;
    VUVEC4 right;
    int i;
    int count;
    int at;
    int next;
    short ry;
    short rx;

    if (mode < 2) {
        for (i = 0; i < spline->count; i++) {
            if (i == current) {
                DrawCross_Now(&spline->points[i], 1.0f, colour2, 1);
            } else {
                DrawCross_Now(&spline->points[i], 1.0f, colour, 1);
            }
        }
    }
    if (mode == 1) {
        for (i = 1; i < spline->count; i++) {
            DrawLine_Now(&spline->points[i - 1], &spline->points[i], colour, 1);
        }
    } else if (mode == 2 || mode == 3) {

        count = 20;
        if (mode == 3) {
            count = spline->count * 8;
        }
        CalcSplinePoints(spline, point, count);
        for (i = 1; i < count; i++) {
            DrawLine_Now(&point[i], &point[i - 1], 0xFFFFFF, 1);
            if (mode == 3) {
                vu_sub(&along, &point[i], &point[i - 1]);
                ry = NuAtan2D(along.f[0], along.f[2]);
                NuVecRotateY_(&side, &along, -ry);
                rx = NuAtan2D(side.f[1], side.f[2]);
                vu_set(&side, 1.0f, 0.0f, 0.0f, 0.0f);
                NuVecRotateZ_(&side, &side, (short)point[i].f[3]);
                NuVecRotateX_(&side, &side, -rx);
                NuVecRotateY_(&side, &side, ry);
                vu_add(&left, &point[i], &side);
                vu_sub(&right, &point[i], &side);
                DrawLine_Now(&point[i], &left, 0x800080, 1);
                DrawLine_Now(&point[i], &right, 0x808080, 1);
            }
        }

        for (i = 0; i < spline->count; i++) {
            at = (float)(i * count) / (float)(spline->count - 1) + -0.5f;
            if (at < 0) {
                at = 0;
            } else if (at > count - 2) {
                at = count - 2;
            }
            next = at + 1;
            vu_sub(&along, &point[next], &point[at]);
            ry = NuAtan2D(along.f[0], along.f[2]);
            NuVecRotateY_(&side, &along, -ry);
            rx = NuAtan2D(side.f[1], side.f[2]);
            vu_set(&side, 2.0f, 0.0f, 0.0f, 0.0f);
            NuVecRotateZ_(&side, &side, (short)spline->points[i].f[3]);
            NuVecRotateX_(&side, &side, -rx);
            NuVecRotateY_(&side, &side, ry);
            vu_add(&left, &spline->points[i], &side);
            vu_sub(&right, &spline->points[i], &side);
            if (i == current) {
                DrawLine_Now(&left, &right, colour2, 1);
            } else {
                DrawLine_Now(&left, &right, colour, 1);
            }
        }
    }
}

/* Retail .rodata 0x801AF434..0x801AF438 (stripped/unmatched pool). */
static const u32 unk_801AF434[1] __attribute__((section(".rodata"))) = { 0 };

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
void FlightSpline_Draw(flightspline_s *spline, int current, int colour, int colour2, int mode);

extern void NuMtxPreRotateX(NUMTX *m, int angle) asm("fn_8000E318");
extern void NuMtxPreRotateY(NUMTX *m, int angle) asm("fn_8000E498");
extern float NuFabs(float x) asm("fn_8000ED40");
extern float MAXAIMDISTANCE asm("lbl_80409B4C");
extern float MINAIMDISTANCE asm("lbl_80409B48");
extern float NuRandFloat(void) asm("fn_8000C038");
extern void NuVecInvMtxRotate_(NUVEC *out, NUVEC *v, NUMTX *m) asm("NuVecInvMtxRotate");
extern float NuVecNorm_(NUVEC *out, NUVEC *v) asm("NuVecNorm");
extern void NuVecCross_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecCross");
extern float NuVecDot_(NUVEC *a, NUVEC *b) asm("NuVecDot");
extern float NuVecMagSqr_(NUVEC *v) asm("NuVecMagSqr");

static inline void vu_rotate(VUVEC4 *result, VUVEC4 *matrix, VUVEC4 *a) {
    NuVecMtxRotate_((NUVEC *)result, (NUVEC *)a, (NUMTX *)matrix);
}

static inline void vu_unrotate(VUVEC4 *result, VUVEC4 *matrix, VUVEC4 *a) {
    NuVecInvMtxRotate_((NUVEC *)result, (NUVEC *)a, (NUMTX *)matrix);
}

static inline void vu_normalise(VUVEC4 *result, VUVEC4 *a) {
    NuVecNorm_((NUVEC *)result, (NUVEC *)a);
}

static inline void vu_cross(VUVEC4 *result, VUVEC4 *a, VUVEC4 *b) {
    NuVecCross_((NUVEC *)result, (NUVEC *)a, (NUVEC *)b);
}

static inline float vu_dot(VUVEC4 *a, VUVEC4 *b) {
    return NuVecDot_((NUVEC *)a, (NUVEC *)b);
}

static inline float vu_square(VUVEC4 *a) {
    return NuVecMagSqr_((NUVEC *)a);
}

int ShipAim(starfighter_s *fighter, VUVEC4 *velocity, VUVEC4 *mtx, float bolt_speed) {
    VUVEC4 target;
    VUVEC4 offset;
    VUVEC4 *from;
    VUVEC4 *speed;
    VUVEC4 *axis;
    GameObject_s *player;
    float ahead;
    float closing;
    float x;
    float y;
    float z;
    short ry;
    short rx;

    if (fighter->target_id == STARTARGET_NONE) {
        return 1;
    }

    if (fighter->target_id == STARTARGET_PLAYERS) {
        if (Player[0] && Player[0]->api.is_player && Player[1] && Player[1]->api.is_player) {
            if (NuRandFloat() < 0.5f) {
                *(NUVEC *)&PlayerPos = Player[0]->api.middle;
                *(NUVEC *)&PlayerVel = Player[0]->api.velocity;
            } else {
                *(NUVEC *)&PlayerPos = Player[1]->api.middle;
                *(NUVEC *)&PlayerVel = Player[1]->api.velocity;
            }
        }
        from = &PlayerPos.vu;
        speed = &PlayerVel.vu;
    } else if (fighter->target_id == STARTARGET_AHEAD) {
        from = 0;
        speed = 0;
    } else {
        if (!fighter->target || !fighter->target->active) {
            return 1;
        }
        from = &fighter->target->rows[3];
        speed = &fighter->velocity;
    }
    if (!from) {
        vu_copy_matrix(mtx, fighter->rows);
        vu_set(velocity, 0.0f, 0.0f, bolt_speed, 0.0f);
        vu_rotate(velocity, mtx, velocity);
        return 0;
    }

    vu_sub(&target, from, &fighter->rows[3]);
    ahead = vu_dot(&target, &fighter->rows[2]);
    if (ahead < MINAIMDISTANCE || ahead > MAXAIMDISTANCE) {
        return 1;
    }
    if (ahead * ahead / vu_square(&target) < 0.969f) {
        return 2;
    }
    closing = 50.0f - vu_dot(speed, &fighter->rows[2]);
    if (closing < 1.0f) {
        return 2;
    }

    vu_scale(&offset, speed, ahead / closing);
    vu_add(&target, &target, &offset);

    if (!fighter->fired) {
        x = NuFabs(vu_dot(&target, &fighter->rows[0]));
        y = NuFabs(vu_dot(&target, &fighter->rows[1]));
        z = NuFabs(vu_dot(&target, &fighter->rows[2]));
        if (x < y) {
            if (x < z) {
                axis = &fighter->rows[0];
            } else {
                axis = &fighter->rows[2];
            }
        } else {
            if (y < z) {
                axis = &fighter->rows[1];
            } else {
                axis = &fighter->rows[2];
            }
        }
        vu_cross(&fighter->miss_axis, &target, axis);
        vu_normalise(&fighter->miss_axis, &fighter->miss_axis);
    }
    if (fighter->miss != 0.0f) {
        vu_scale(&offset, &fighter->miss_axis, fighter->miss);
        vu_add(&target, &target, &offset);
    }

    vu_copy_matrix(mtx, fighter->rows);
    vu_unrotate(&offset, mtx, &target);
    ry = NuAtan2D(offset.f[0], offset.f[2]);
    NuVecRotateY_(&offset, &offset, -ry);
    rx = NuAtan2D(offset.f[1], offset.f[2]);
    NuMtxPreRotateY((NUMTX *)mtx, ry);
    NuMtxPreRotateX((NUMTX *)mtx, -rx);
    vu_set(velocity, 0.0f, 0.0f, bolt_speed, 0.0f);
    vu_rotate(velocity, mtx, velocity);
    return 0;
}

#define SQR(value) ((value) * (value))
#define ALONG_DOOR_C 435.0f
#define SHIP_SOUND_RANGE 200.0f
#define IS_JEDI_LINE(line) ((line)->type == CHAR_JEDI_STARFIGHTER_RED_EP3 || (line)->type == CHAR_JEDI_STARFIGHTER_YELLOW_EP3)

extern int QuickBolt_Add_(quickboltinfo *info, VUVEC4 *mtx, VUVEC4 *velocity, float life, int type,
    int shooter) asm("QuickBolt_Add");
extern int PlaySfx(char *name, NUVEC *position) asm("fn_8006DCD4");
extern NUCAMERA global_camera asm("lbl_80313268");
extern float MissileDist asm("lbl_80409B50");
extern int ShipAim(starfighter_s *fighter, VUVEC4 *velocity, VUVEC4 *mtx, float bolt_speed);
extern float AIMSPEED asm("lbl_80409B44");
extern float AIMOFFSETDIST asm("lbl_80409B40");
extern float SHIPSPLINEDIST asm("lbl_80409B38");
extern void StarFighterAlign_(starfighter_s *fighter, VUVEC4 *dir, float distance, int spin) asm("StarFighterAlign");
extern float NuFsqrt_(float x) asm("NuFsqrt");
extern void PlaySfxAndSetPitch(char *name, NUVEC *position, float pitch) asm("fn_8006DD70");
extern float SHIPSPLINEDISTSQR asm("lbl_80409B3C");
extern void AddVariableShotDebrisEffect(int effect, NUVEC *pos, int count, short rotz, short roty) asm("fn_80063E40");
extern void NuMtxPreRotateZ(NUMTX *m, int angle) asm("fn_8000E608");
extern int qrand_(void) asm("qrand");
extern float STARFIGHTERDEATHVELSCALE asm("lbl_80409B34");
extern NUVEC v010 asm("lbl_801D597C");
extern void NuVecMtxTransform_(NUVEC *out, NUVEC *v, NUMTX *m) asm("NuVecMtxTransform");
extern int AddGameDebris(APIDEBRISSYS *all, int index, NUVEC *position);

static inline starfighter_s *FindEmptyStarFighter(spacelevel_s *space) {
    int i;

    for (i = 0; i < MAX_STARFIGHTERS; i++) {
        if (!space->fighters[i].active) {
            return &space->fighters[i];
        }
    }
    return 0;
}

static inline void ShipAquireTarget(starfighter_s *fighter) {
    spacelevel_s *space;
    starfighter_s *other;
    int target;
    int i;

    space = WORLD->spacelevel;
    if (fighter->spline) {
        target = fighter->spline->target_id;
        if (target == STARTARGET_NONE) {
            fighter->target_id = target;
            fighter->has_target = 0;
            fighter->target = 0;
        } else if (target == STARTARGET_PLAYERS) {
            fighter->target_id = target;
            fighter->has_target = 1;
            fighter->target = 0;
        } else if (target == STARTARGET_AHEAD) {
            fighter->target_id = target;
            fighter->has_target = 1;
            fighter->target = 0;
        } else {
            other = space->fighters;
            fighter->target_id = STARTARGET_NONE;
            fighter->has_target = 0;
            for (i = 0; i < MAX_STARFIGHTERS; i++, other++) {
                if (other->active && other->id == target) {
                    fighter->target_id = target;
                    fighter->has_target = 1;
                    fighter->target = other;
                    break;
                }
            }
        }
    }
}

static inline void vu_transform(VUVEC4 *result, VUVEC4 *matrix, VUVEC4 *a) {
    NuVecMtxTransform_((NUVEC *)result, (NUVEC *)a, (NUMTX *)matrix);
}

static inline FORCE_INLINE void explode_fighter(starfighter_s *fighter) {
    AddGameDebris(WORLD->debris, GAMEDEB_EXPOL_02, &fighter->rows[3]);
}

int ProcessStarFighter(starfighter_s *fighter, void *bolts) {
    VUVEC4 away;
    VUVEC4 step;
    VUVEC4 matrix[4];
    VUVEC4 speed;
    starfighter_s *missile;
    float distance;
    float x;
    float y;
    float z;
    float volume;
    float length;
    float far;
    float scale;
    int hit;
    int aim;

    if (Player[0]->sock.along > ALONG_DOOR_C) {
        MissileDist = 2.0f;
    }

    if (fighter->hits) {
        if (!fighter->spline || !IS_JEDI_LINE(fighter->spline)) {
            fighter->hit_points--;
        } else {
            fighter->hit_points = 0;
        }
        fighter->hits--;
        if (!fighter->hit_points) {
            if (!(fighter->spline && IS_JEDI_LINE(fighter->spline))) {
                fighter->hit_time = 2.0f;
            } else {
                fighter->hit_time = 1.0f;
            }
            if (fighter->wing) {
                vu_sub(&away, &fighter->rows[3], &fighter->wing->rows[3]);
                fighter->wing->centre = fighter->rows[3];
            } else {
                *(NUVEC *)&away = v010;
            }
            length = vu_length(&away);
            if (length != 0.0f) {
                length = ((float)qrand_()) * ((STARFIGHTERDEATHVELSCALE + 1.0f) / 65535.0f) / length;
                vu_scale(&away, &away, length);
            }
            vu_add(&fighter->velocity, &fighter->velocity, &away);
            fighter->xspin = qrand_() * (65536.0f / 65535.0f) - 32768.0f;
            fighter->zspin = qrand_() * (65536.0f / 65535.0f) - 32768.0f;
            if (!(fighter->spline && IS_JEDI_LINE(fighter->spline))) {
                explode_fighter(fighter);
            }
        }
        if (fighter->hit_points == -2) {
            fighter->hit_time = 0.0f;
        }
    }

    if (fighter->hit_points <= 0 && !(fighter->spline && IS_JEDI_LINE(fighter->spline))) {
        fighter->hit_time -= FRAMETIME;
        if (fighter->hit_time <= 0.0f) {
            explode_fighter(fighter);
            fighter->active = 0;
        } else {
            NuMtxPreRotateX(&fighter->mtx, (short)(fighter->xspin * FRAMETIME * 4.0f));
            NuMtxPreRotateZ(&fighter->mtx, (short)(fighter->zspin * FRAMETIME * 4.0f));
            vu_scale(&step, &fighter->velocity, FRAMETIME);
            vu_add(&fighter->rows[3], &fighter->rows[3], &step);
            AddVariableShotDebrisEffect(WORLD->debris->effects[GAMEDEB_DOGSMOKE].id, &fighter->rows[3], 1, 0, 0);
        }
        return 0;
    }

    if (fighter->wing) {
        vu_copy_matrix(fighter->rows, fighter->wing->rows);
        fighter->velocity = fighter->wing->velocity;
        vu_transform(&fighter->rows[3], fighter->wing->rows, &fighter->offset);
        fighter->fire_wait -= FRAMETIME;
        if (fighter->fire_wait <= 0.0f) {
            vu_set(&step, 0.0f, 0.0f, -10.0f, 1.0f);
            vu_transform(&step, fighter->rows, &step);
            fighter->fire_wait = 1.0f;
        }
        return 1;
    }

    if (fighter->spline) {
        hit = 0;
        vu_sub(&step, &fighter->goal, &fighter->rows[3]);
        distance = vu_square(&step);
        if (fighter->hit_time >= 0.0f) {
            fighter->hit_time -= FRAMETIME;
        }
        while (distance < SHIPSPLINEDISTSQR) {
            fighter->along += SPLINEINC;
            if (fighter->along > 1.0f) {
                fighter->along -= 1.0f;
                hit = 1;
                distance = 1000000.0f;
            } else {
                CalcSplinePoint_(fighter->spline, &fighter->goal, fighter->along);
                if (fighter->type == -OBJ_MISSILE) {
                    fighter->goal.f[0] += fighter->rows[1].f[0] * MissileDist;
                    fighter->goal.f[1] += fighter->rows[1].f[1] * MissileDist;
                    fighter->goal.f[2] += fighter->rows[1].f[2] * MissileDist;
                }
                vu_sub(&step, &fighter->goal, &fighter->rows[3]);
                distance = vu_square(&step);
            }
        }

        volume = (fighter->rows[3].f[0] - global_camera.mtx._30) * global_camera.mtx._20 +
            (fighter->rows[3].f[1] - global_camera.mtx._31) * global_camera.mtx._21 +
                (fighter->rows[3].f[2] - global_camera.mtx._32) * global_camera.mtx._22;
        if (volume >= 0.0f) {
            volume = 1.0f;
        }
        if (volume < -2.0f) {
            volume = 0.5f;
        } else {
            volume = volume / 4.0f + 1.0f;
        }
        switch (fighter->type) {
        case -OBJ_CA:
            PlaySfxAndSetPitch("Dog_CloneARC170EngLp", &fighter->rows[3], volume);
            break;
        case -OBJ_BVD:
        case -OBJ_VD:
            if (fighter->hit_points > 0) {
                PlaySfxAndSetPitch("Dog_DroidFighterEngLp", &fighter->rows[3], volume);
            }
            break;
        case -OBJ_DTF:
            if (fighter->hit_points > 0) {
                PlaySfxAndSetPitch("Dog_TriFighterEngLp", &fighter->rows[3], volume);
            }
            break;
        }

        if (hit) {
            fighter->active = 0;
        } else {
            far = NuFsqrt_(distance);
            if (far != 0.0f) {
                scale = fighter->speed / far;
                vu_scale(&fighter->velocity, &step, scale);
                vu_scale(&step, &fighter->velocity, FRAMETIME);
                vu_add(&fighter->rows[3], &fighter->rows[3], &step);
                StarFighterAlign_(fighter, &step, far / SHIPSPLINEDIST, fighter->hit_time > 0.0f);
                fighter->step = step;
            }
        }
        fighter->rows[3].f[3] = 1.0f;

        if (!fighter->done) {
            if (fighter->aim_wait != 0.0f) {
                fighter->aim_wait -= FRAMETIME;
                if (fighter->aim_wait <= 0.0f) {
                    fighter->aim_wait = 0.0f;
                    fighter->miss = AIMOFFSETDIST;
                }
            } else {
                if (!fighter->has_target) {
                    ShipAquireTarget(fighter);
                }
                if (fighter->has_target && fighter->type != -OBJ_MISSILE) {
                    if (fighter->fired) {
                        if (fighter->miss > 0.0f) {
                            fighter->miss -= AIMSPEED * FRAMETIME;
                        }
                    }
                    if (fighter->fire_wait > 0.0f) {
                        fighter->fire_wait -= FRAMETIME;
                    } else {
                        fighter->fire_wait = NuRandFloat() * 0.2f + 0.2f;
                        if (bolts) {
                            aim = ShipAim(fighter, &speed, matrix, 75.0f);
                            if (!aim) {
                                if (fighter->missiles && !IS_JEDI_LINE(fighter->spline) &&
                                    NuRandFloat() < 0.2f) {
                                    missile = FindEmptyStarFighter(WORLD->spacelevel);
                                    if (missile) {
                                        fighter->missiles--;
                                        *missile = *fighter;
                                        missile->type = -OBJ_MISSILE;
                                        missile->speed += 10.0f;
                                        missile->rows[3].f[0] += missile->rows[1].f[0] * MissileDist;
                                        missile->rows[3].f[1] += missile->rows[1].f[1] * MissileDist;
                                        missile->rows[3].f[2] += missile->rows[1].f[2] * MissileDist;
                                        if (SQR(missile->rows[3].f[0] - global_camera.mtx._30) + SQR(missile->rows[3].f[1] - global_camera.mtx._31) +
                                            SQR(missile->rows[3].f[2] - global_camera.mtx._32) < SHIP_SOUND_RANGE * SHIP_SOUND_RANGE) {
                                            PlaySfx("Ep3_1_ProtoXWingMissile", &missile->rows[3]);
                                        }
                                    }
                                }
                                QuickBolt_Add_(bolts, matrix, &speed, 2.5f, fighter->type == -OBJ_CA, fighter->type);
                                fighter->fired = 1;
                            } else if (aim == 1) {
                                if (fighter->fired) {
                                    fighter->done = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}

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

#define vu_identity_(matrix) NuMtxSetIdentity_((NUMTX *)(matrix))

extern float WINGSPEEDZ asm("lbl_80409B0C");
extern float WINGSPEEDZTOWARDS asm("lbl_80409B10");
extern GameCamera GameCam asm("MenuHeader");
extern void NuMtxSetIdentity_(NUMTX *m) asm("NuMtxSetIdentity");

static inline starfighterwing_s *FindInactiveWing(void) {
    int i;

    if (WORLD->spacelevel) {
        for (i = 0; i < MAX_WINGS; i++) {
            if (!WORLD->spacelevel->wings[i].active) {
                return &WORLD->spacelevel->wings[i];
            }
        }
    }
    return 0;
}

void MakeWingFormation(VUVEC4 *from, VUVEC4 *to, float time, int towards) {
    VUVEC4 offset;
    starfighterwing_s *wing;
    int i;
    short angle;
    short step;

    wing = FindInactiveWing();
    if (wing) {
        wing->active = 1;
        wing->dead = 0;
        vu_identity_(wing->rows);
        wing->mtx = GameCam.mtx;
        wing->rows[3] = *from;
        if (towards) {
            wing->away = 0;
            NuMtxPreRotateY(&wing->mtx, NU_HALF_TURN);
            wing->speed = WINGSPEEDZTOWARDS;
        } else {
            wing->speed = WINGSPEEDZ;
            wing->away = 1;
        }
        vu_sub(&wing->velocity, to, from);
        vu_normalise(&wing->velocity, &wing->velocity);
        vu_scale(&wing->velocity, &wing->velocity, wing->speed);
        wing->time = time;
        vu_set(&offset, -5.0f, 0.0f, 0.0f, 0.0f);
        angle = qrand_();
        step = qrand_() / 21 + 0x2666;
        for (i = 0; i < WING_STARFIGHTERS; i++) {
            NuVecRotateZ_(&wing->fighters[i].offset, &offset, angle);
            wing->fighters[i].active = 1;
            wing->fighters[i].wing = wing;
            wing->fighters[i].hit_points = 1;
            wing->fighters[i].hits = 0;
            wing->fighters[i].spline = 0;
            wing->fighters[i].type = CHAR_DROID_STAR_FIGHTER;
            wing->fighters[i].scale = 2.0f;
            wing->fighters[i].mask = 1;
            angle += step;
        }
    }
}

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

#define ALONG_DOOR_B 196.0f

extern float SpaceRumbleTimer asm("lbl_80409B5C");
extern void ResetScreenTargets(SCREENTARGET *target, int count) asm("fn_801433C0");
extern void ResetSpaceLevelAction_(spacelevelaction_s *action, spacelevel_s *space) asm("ResetSpaceLevelAction");

static inline void ResetStarFighters(starfighter_s *part, int count) {
    int i;

    for (i = 0; i < count; i++, part++) {
        part->active = 0;
        part->wing = 0;
        part->spline = 0;
    }
}

static inline void ResetWing(starfighterwing_s *group) {
    ResetStarFighters(group->fighters, WING_STARFIGHTERS);
    group->colour = 0xFF00;
    group->active = 0;
    group->dead = 0;
}

static inline void ResetFlightSplines(flightspline_s *curve, int count) {
    int i;

    for (i = 0; i < count; i++, curve++) {
        curve->time = curve->start_time;
        curve->repeats_left = curve->repeats;
    }
}

void ResetSpaceLevel(spacelevel_s *space) {
    int i;

    vu_set(&space->path_end, -141.0f, -121.0f, -1034.0f, 0.0f);
    vu_set(&space->path_start, -1456.9f, 326.5f, -394.0f, 0.0f);
    vu_sub(&space->path, &space->path_end, &space->path_start);
    vu_scale(&space->path, &space->path, 1.1f);
    vu_add(&space->path_end, &space->path_start, &space->path);
    space->path_length = vu_length(&space->path);
    space->path_scale = 1.0f / space->path_length;
    space->unused63718 = 0.0f;
    if (Player[0]->sock.along > ALONG_DOOR_C || Player[1]->sock.along > ALONG_DOOR_C) {
        space->real_time = 131.1f;
        space->time = space->real_time * 94.9774170f / 59.4496841f;
        space->last_time = (space->time - FRAMETIME) * 94.9774170f / 59.4496841f;
    } else if (Player[0]->sock.along > ALONG_DOOR_B || Player[1]->sock.along > ALONG_DOOR_B) {
        space->real_time = 59.2f;
        space->time = space->real_time * 94.9774170f / 59.4496841f;
        space->last_time = (space->time - FRAMETIME) * 94.9774170f / 59.4496841f;
    } else {
        space->time = 0.0f;
        space->real_time = 0.0f;
        space->last_time = 0.0f;
    }
    for (i = 0; i < MAX_WINGS; i++) {
        ResetWing(&space->wings[i]);
    }
    ResetSpaceLevelAction_(&space->action, space);
    ResetScreenTargets(space->targets, 2);
    ResetStarFighters(space->fighters, MAX_STARFIGHTERS);
    ResetFlightSplines(space->splines, MAX_FLIGHT_SPLINES);
    SpaceRumbleTimer = NuRandFloat() * 10.0f + 3.0f;
}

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
            MakeWingFormation(&fromPtr->xyz, &toPtr->xyz, state->action->value, 1);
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
            MakeWingFormation(&rotatedPtr->xyz, &transformedPtr->xyz, state->action->value, 0);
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

extern void SpaceRumbleProcess_(void) asm("SpaceRumbleProcess");
extern void SetLastDoor(char *name);
extern int NuStrICmp_(char *a, char *b) asm("NuStrICmp");
extern int ProcessStarFighter_(starfighter_s *fighter, void *bolts) asm("ProcessStarFighter");
extern void QuickBolt_Process(quickboltinfo *info);
extern void ProcessWing_(starfighterwing_s *wing, void *bolts) asm("ProcessWing");
extern void ProcessSpaceLevelActionList_(spacelevelaction_s *action) asm("ProcessSpaceLevelActionList");
extern void StarFighter_InitViaSpline_(starfighter_s *fighter, flightspline_s *spline) asm("StarFighter_InitViaSpline");

static inline starfighter_s *unused_fighter(spacelevel_s *space) {
    int i;

    for (i = 0; i < MAX_STARFIGHTERS; i++) {
        if (!space->fighters[i].active) {
            return &space->fighters[i];
        }
    }
    return 0;
}

static inline void ProcessFlightSpline(spacelevel_s *space, flightspline_s *curve) {
    starfighter_s *fighter;

    if (curve->count && space->last_time < curve->time && space->time >= curve->time) {
        fighter = unused_fighter(space);
        fighter->start_time = curve->time;
        StarFighter_InitViaSpline_(fighter, (flightspline_s *)curve);
        if (repeats(curve)) {
            curve->time += curve->interval;
        } else {
            curve->time = -1.0f;
        }
    }
}

void ProcessSpaceLevel(spacelevel_s *space) {
    DOOR_s *door;
    int i;

    space->last_time = space->time;
    space->real_time += FRAMETIME;
    space->time += FRAMETIME * space->rate;
    ProcessSpaceLevelActionList_(&space->action);
    for (i = 0; i < MAX_WINGS; i++) {
        ProcessWing_(&space->wings[i], &space->bolts);
    }
    QuickBolt_Process(&space->bolts);
    for (i = 0; i < MAX_FLIGHT_SPLINES; i++) {
        ProcessFlightSpline(space, &space->splines[i]);
    }
    for (i = 0; i < MAX_STARFIGHTERS; i++) {
        if (space->fighters[i].active) {
            ProcessStarFighter_(&space->fighters[i], &space->bolts);
        }
    }

    if (Player[0]->sock.along > ALONG_DOOR_C || Player[1]->sock.along > ALONG_DOOR_C) {
        door = WORLD->doors;
        for (i = 0; i < WORLD->ndoors; i++, door++) {
            if (NuStrICmp_(door->name, "door_to_c") == 0) {
                SetLastDoor(door);
                break;
            }
        }
    } else if (Player[0]->sock.along > ALONG_DOOR_B || Player[1]->sock.along > ALONG_DOOR_B) {
        door = WORLD->doors;
        for (i = 0; i < WORLD->ndoors; i++, door++) {
            if (NuStrICmp_(door->name, "door_to_b") == 0) {
                SetLastDoor(door);
                break;
            }
        }
    }
    if (WORLD->area == AREA_BATTLE_OVER_CORUSCANT) {
        SpaceRumbleProcess_();
    }
}

extern int DogDebKey[] asm("lbl_801E1830");
extern void DebrisPosOrientationMtx(int key, NUMTX *mtx);
extern NUVEC Jetpos asm("lbl_801E1840");
extern void AddDebrisEffect(int *key, int effect, float x, float y, float z);
extern void DrawStarFighter_(starfighter_s *fighter) asm("DrawStarFighter");
extern int EditMode asm("lbl_80409AE8");
extern int BoltObjB[] asm("lbl_801E1820");
extern int Draw3DObjectMtx(int number, NUMTX *mtx);
extern int BoltObjA[] asm("lbl_801E1810");

static inline void QuickBolt_Draw(quickboltinfo *list) {
    quickbolt_s *first;
    quickbolt_s *shot;
    quickbolt_s *end;
    int drawn[2];

    if (list && list->count) {
        first = list->bolts;
        end = first + list->count;
        for (shot = first; shot < end; shot++) {
            if (shot->time != 0.0f) {
                drawn[0] = Draw3DObjectMtx(BoltObjA[shot->type], (NUMTX *)shot);
                drawn[1] = Draw3DObjectMtx(BoltObjB[shot->type], (NUMTX *)shot);
            }
        }
    }
}

static inline void DrawWing(starfighterwing_s *group) {
    int j;

    if (group->active) {
        for (j = 0; j < WING_STARFIGHTERS; j++) {
            if (group->fighters[j].active) {
                DrawStarFighter_(&group->fighters[j]);
            }
        }
    }
}

void DrawSpaceLevel(spacelevel_s *space) {
    NUMTX mtx;
    GameObject_s *player;
    SCREENTARGET *target;
    int i;
    int k;
    int n;

    if (!EditMode) {

        for (k = 0, target = space->targets; k < 2; k++, target++) {
            if (target->active) {
                NuVecMtxTransform_(&target->screen_position, &target->position, &GameCam.mtx);
            }
        }
        for (i = 0; i < MAX_WINGS; i++) {
            DrawWing(&space->wings[i]);
        }
        for (i = 0; i < MAX_STARFIGHTERS; i++) {
            if (space->fighters[i].active) {
                DrawStarFighter_(&space->fighters[i]);
            }
        }
        QuickBolt_Draw(&space->bolts);
    }

    for (n = 0; n < 4; n++) {
        if (DogDebKey[n] == -1) {
            AddDebrisEffect(&DogDebKey[n], WORLD->debris->effects[GAMEDEB_DOGENGINE].id, 0.0f, 0.0f, 0.0f);
        } else {
            player = Player[n >> 1];
            mtx._00 = player->api.matrix._00;
            mtx._01 = player->api.matrix._01;
            mtx._02 = player->api.matrix._02;
            mtx._03 = player->api.matrix._03;
            mtx._10 = player->api.matrix._20;
            mtx._11 = player->api.matrix._21;
            mtx._12 = player->api.matrix._22;
            mtx._13 = player->api.matrix._23;
            mtx._20 = -player->api.matrix._10;
            mtx._21 = -player->api.matrix._11;
            mtx._22 = -player->api.matrix._12;
            mtx._23 = -player->api.matrix._13;
            mtx._30 = player->api.matrix._30;
            mtx._31 = player->api.matrix._31;
            mtx._32 = player->api.matrix._32;
            mtx._33 = player->api.matrix._33;
            if (n & 1) {
                mtx._30 += -mtx._00 * Jetpos.x + mtx._20 * Jetpos.y + mtx._10 * Jetpos.z;
                mtx._31 += -mtx._01 * Jetpos.x + mtx._21 * Jetpos.y + mtx._11 * Jetpos.z;
                mtx._32 += -mtx._02 * Jetpos.x + mtx._22 * Jetpos.y + mtx._12 * Jetpos.z;
            } else {
                mtx._30 += mtx._00 * Jetpos.x + mtx._20 * Jetpos.y + mtx._10 * Jetpos.z;
                mtx._31 += mtx._01 * Jetpos.x + mtx._21 * Jetpos.y + mtx._11 * Jetpos.z;
                mtx._32 += mtx._02 * Jetpos.x + mtx._22 * Jetpos.y + mtx._12 * Jetpos.z;
            }
            DebrisPosOrientationMtx(DogDebKey[n], &mtx);
        }
    }
}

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
