#include "types.h"
#include "numath/VuMath.h"

#include "game/levels.h"

#include "numath/numath.h"

#include "lsw/nualign.h"
#include "lsw/numtltypes.h"
#include "lsw/nutrig.h"
#include "lsw/socktypes.h"
#include "lsw/socksys.h"

/* Retail .rodata 0x8019E024..0x8019E0A0 (stripped/unmatched pool). */
static const u32 unk_8019E024[31] = {
    0x736F636B, 0x5F63616D, 0x5F000000, 0x736F636B, 0x5F615F00, 0x736F636B, 0x5F625F00, 0x736F636B,
    0x5F635F00, 0x736F636B, 0x5F645F00, 0x736F636B, 0x5F6D6964, 0x5F000000, 0x736F636B, 0x5F6C6566,
    0x745F0000, 0x736F636B, 0x5F726967, 0x68745F00, 0x736F636B, 0x5F6C6F6F, 0x6B5F0000, 0x736F636B,
    0x5F6C6174, 0x6572616C, 0x5F000000, 0x736F636B, 0x5F747261, 0x636B696E, 0x5F000000,
};

/* 0x10 bytes and up of a character animation record (OpenSaga CHARACTERANIM_s). */
struct socksys_anim_rec_s {
    u8 pad0[0x10];
    f32 blend_out_time;
    f32 playback_rate;
};

/* 0x54-byte character model (OpenSaga CHARACTERMODEL_s): per-animation tables. */
struct socksys_model_s {
    u8 pad0[0x8];
    struct socksys_anim_rec_s** anims;
    void** anim_data;
    u8 pad10[0x54 - 0x10];
};

/* Character system behind lbl_80408DF0 (OpenSaga apicharsys). */
struct socksys_a_s {
    s32 character_count;
    u8 pad4[4];
    s32 anim_capacity;
    u8 padC[0x18 - 0xC];
    struct socksys_model_s* models;
    s16* ids;
};

struct socksys_item_s {
    u8 pad0[0x20];
    f32 f20;
    f32 values[4];
};

struct socksys_list_s {
    u8 pad0[8];
    struct socksys_item_s** items;
    s32* present;
};

/* Sock (camera rail) node state; ResetAnimPacket initialises it and AnimPlaying picks the
 * sub-record whose id matches. */
struct socksys_b_s {
    f32 f0;
    f32 f4;
    u8 pad8[0x10 - 0x8];
    f32 f10;
    f32 f14;
    u8 pad18[0x3c - 0x18];
    u8 b3c;
    u8 flag;
    s16 s3e;
    s16 s40;
    s16 s42;
    s16 s44;
    s16 s46;
    u8 pad48[0x4c - 0x48];
    u8 b4c;
    u8 b4d;
    u8 b4e;
    u8 pad4f[0x52 - 0x4f];
    s16 s52;
};

/* 0x14-byte effect records (lbl_80409410->unk1B8): AddGameDebris spawns record idx. */
struct socksys_fx_item_s {
    s32 id;
    u8 pad4[0x14 - 0x4];
};

struct socksys_fx_s {
    u8 pad0[4];
    s32 count;
    struct socksys_fx_item_s *items;
};

static const char lbl_8019E0A0[] = "../gameapi.legogc/camera/socksys/ngc_obj/../socksys.c";

static const char unk_8019E0D8[] = "Not enough memory to create SOCK system. Eejit.";

/* Retail .rodata 0x8019E108..0x8019E124 (stripped/unmatched pool). */
static const u32 unk_8019E108[7] = { 0x252E3269, 0, 0x2573252E, 0x32690000, 0x3F800000, 0x40A00000, 0x3F000000 };

extern struct socksys_a_s* lbl_80408DF0;

extern s32 lbl_80408DE4;

extern s32 lbl_8040AF38;

extern f32 lbl_8019DFB8[];

extern u32 NuRandInt(void);

extern f32 lbl_8019DFC4[];

extern f32 lbl_8019DFC8[];

extern f32 lbl_8019DFCC[];

extern f32 lbl_8019DFD0[];

struct socksys_anim_s {
    f32 time;
    u8 unknown04[0x42];
    s16 index;
};

extern f32 fn_8000C038(void);

extern f32 fn_800215F0(void*);

extern f32 lbl_8019DFB4[];

struct relation_object {
    u32 word0;
    u8 pad04[0x20c - 4];
    union {
        s32 flags;
        struct {
            u32 occupied : 1;
            u32 : 31;
        };
    };
    u8 pad210[0x81];
    u8 index;
};

struct relation_pool { s32 stride; struct relation_object* objects; u64 masks[64]; };

extern u64 __ashldi3();

extern void *memset();

extern void *memset();

s32 NuStrICmp(s32, s32);

void fn_80093D84(void *, void *, void *, void *, void *, f32, s32);

void fn_80093D84(void *, void *, void *, void *, void *, f32, s32);

extern void AddFiniteShotDebrisEffect(s32 *, s32, void *, s32);

extern f32 lbl_8019DFB0[];

extern f32 lbl_8019DF68[];

extern f32 lbl_8019DF6C[];

extern f32 lbl_8019DF70[];

extern f32 lbl_8019DF74[];

extern f32 lbl_8040AF3C;

f32 NuFsqrt(f32);

f32 fn_8000ED40(f32);
extern s32 NuStrCpy(char *, char *);
extern char *NuStrIStr(char *, char *);
extern s32 NuStrLen(char *);
extern s32 NuAToI(char *);
extern f32 fn_800077E8(char *);
extern s32 NuSpecialFind(struct nugscn_s *, struct nuhspecial_s *, char *, s32);

struct socksys_speed_s {
    u8 unknown00[0x78];
    struct nuvec_s velocity;
    u8 unknown84[0x22c - 0x84];
    f32 speed;
    f32 horizontal_speed;
};

extern void *AISysBufferAlloc(u32 *, u32 *, u32);

struct socksys_table_s {
    s32 stride;
    void *items;
    u8 unknown08[0x218 - 8];
};

extern f32 lbl_8019DFBC[];

struct socksys_id_s {
    u8 id;
    u8 unknown01;
};

extern void fn_80063E40(s32, void *, s32, s16, s16);

struct socksys_joint_list_s {
    u8 unknown00[0x7e];
    u8 count;
};

struct socksys_joints_s {
    u8 unknown00[4];
    struct socksys_joint_list_s *list;
};

extern void AddVariableShotDebrisEffectMtx3(s32, const struct nuvec_s *, const struct nuvec_s *, s32, s32, s32);

struct socksys_anim_range_s {
    u8 unknown00[0xc];
    f32 end;
    f32 start;
};

struct socksys_anim_ranges_s {
    u8 unknown00[8];
    struct socksys_anim_range_s **ranges;
};

extern f32 lbl_8019DFAC[];

struct socksys_anim_state_s {
    s16 index;
    u8 unknown02;
    u8 unknown03;
    s32 unknown04;
    void **definitions;
    void **data;
    void **names;
    u8 unknown14[0x40];
};

#include "numath/numath.h"

struct nudlist_hgobj_s;

struct socksys_pois_s {
    u8 unknown00[4];
    struct nudlist_hgobj_s *hierarchy;
    u8 unknown08[0x14 - 8];
    s32 present[16];
};

extern void fn_8002B49C(struct nudlist_hgobj_s *, s32, struct numtx_s *, struct numtx_s *, struct numtx_s *);

struct socksys_offset_anim_s {
    u8 unknown00[0x34];
    struct nuvec_s offset;
};

struct socksys_offset_anims_s {
    u8 unknown00[8];
    struct socksys_offset_anim_s **anims;
};

struct socksys_motion_s {
    u8 unknown00[8];
    f32 time;
    u8 unknown0c[0x4e - 0xc];
    s16 anim;
    u8 unknown50[0x60 - 0x50];
    struct socksys_offset_anims_s *animations;
    u8 unknown64[0xc8 - 0x64];
    struct numtx_s basis;
    u8 unknown108[0x248 - 0x108];
    struct nuvec_s last_position;
    u8 unknown254[0x260 - 0x254];
    f32 last_time;
    u8 unknown264[0x270 - 0x264];
    struct nuvec_s motion;
};

extern f32 lbl_8019DF90[];

extern f32 lbl_8019DF94[];

struct socksys_named_anim_s {
    const char *name;
    s16 index;
    u8 unknown06[0x40 - 6];
};

struct socksys_named_anims_s {
    u8 unknown00[0x10];
    struct socksys_named_anim_s *anims;
};

struct socksys_rotation_s {
    u16 x;
    u16 y;
};

struct socksys_segment_s {
    u8 pad00[0x60];
    struct nuvec_s start;
    struct nuvec_s end;
    u8 pad78[8];
};

struct socksys_rail_s {
    struct nugspline_s *camera;
    struct nugspline_s *a;
    struct nugspline_s *b;
    struct nugspline_s *c;
    struct nugspline_s *d;
    struct nugspline_s *midpoint;
    struct nugspline_s *left;
    struct nugspline_s *right;
    struct nugspline_s *look;
    struct nugspline_s *lateral;
    struct nugspline_s *trackin;
    u16 segment_count;
    u8 pad2e;
    u8 flag2f;
    struct socksys_segment_s *segments;
    struct socksys_rotation_s *camera_rotations;
    struct socksys_rotation_s *midpoint_rotations;
    u8 pad3c[0x28];
    u16 flags;
    u8 pad66[2];
    u8 type68;
    u8 look_ahead_segments;
    u16 input_yaw;
    f32 current_speed;
    f32 mid_range_inner;
    f32 mid_range_outer;
    f32 mid_force_yscale;
    f32 unk7c;
    f32 unk80;
    f32 look_ratio_xz;
    f32 look_ratio_y;
    f32 camera_position_seek;
    f32 camera_angle_seek;
    f32 pad94;
    f32 camera_local_x_ratio;
    f32 camera_vertical_ratio;
    f32 camera_lateral_ratio;
    struct nuvec_s camera_arena_offset;
    f32 camera_rail_offset;
    struct nuvec_s camera_arena_blend;
    f32 camera_distance_to_target;
    f32 camera_pullback_ratio;
    f32 single_player_pullback;
    f32 two_player_pullback;
    f32 camera_height_above_ground;
    f32 camera_shake;
    u32 overlapExclusionMask[1];
    char name[16];
    f32 overlap_blend_ratio;
    struct nuvec_s extra_vec;
    struct nuhspecial_s *objects;
    u16 object_count;
    u8 pad102[2];
};

struct socksys_rails_s {
    struct socksys_rail_s *rails;
};

struct socksys_position_s {
    u8 pad00;
    s8 rail;
    s16 segment;
    f32 fraction;
    struct nuvec_s rail_point;
    struct nuvec_s camera_point;
    struct socksys_rotation_s camera_rotation;
    struct socksys_rotation_s midpoint_rotation;
    s16 next_segment;
    u8 flag2a;
    u8 flag2b;
    f32 segment_position;
    f32 normalized_position;
    u32 rail_mask;
};

/* .bss: retail range, address order (tools/bss_promote.py) */
struct nuvec_s lbl_802C4EDC __attribute__((section(".bss")));
struct nuvec_s lbl_802C4EE8 __attribute__((section(".bss")));

static inline s32 socksys_rotation_delta(u16 from, u16 to)
{
    s32 delta = to - from;
    if (delta > 0x8000) {
        delta -= 0x10000;
    } else if (delta < -0x8000) {
        delta += 0x10000;
    }
    return delta;
}

static inline void socksys_point_on_segment(struct nuvec_s *out, struct nugspline_s *spline,
                                            s32 first, s32 next, f32 fraction)
{
    struct nuvec_s *from = (struct nuvec_s *)(spline->pts + first * spline->ptsize);
    struct nuvec_s *to = (struct nuvec_s *)(spline->pts + next * spline->ptsize);
    out->x = (to->x - from->x) * fraction + from->x;
    out->y = (to->y - from->y) * fraction + from->y;
    out->z = (to->z - from->z) * fraction + from->z;
}

extern struct nuvec_s lbl_803D9A4C;

extern struct socksys_position_s lbl_803D996C[];

extern struct socksys_position_s *const lbl_8019E17C[];

extern s32 lbl_80408E3C;

extern struct socksys_position_s *lbl_8040AF4C;

extern s32 lbl_8040AF50;

struct socksys_pair_s {
    s32 a;
    s32 b;
};

extern struct socksys_pair_s lbl_8040AF44;

float BestSockPosition(SOCKSYS *all, NUVEC *position, SOCKPOSITION *place, int index, int frame);

static inline void socksys_segment_endpoints(struct socksys_rail_s *rail,
                                            struct socksys_position_s *position,
                                            struct nuvec_s **from, struct nuvec_s **to)
{
    if (rail->midpoint != NULL) {
        struct nugspline_s *spline = rail->midpoint;
        *from = (struct nuvec_s *)(spline->pts + position->segment * spline->ptsize);
        *to = (struct nuvec_s *)(spline->pts + position->next_segment * spline->ptsize);
    } else {
        struct socksys_segment_s *points = &rail->segments[position->segment];
        *from = &points->start;
        *to = &points->end;
    }
}

s32 fn_800055EC(s32);

s32 fn_80038628(s32, s32 *, s32 *, s32);

void InitGame(void);

s32 fn_8011A83C(s32 *, char ***);

s32 NuInitHardware();

s32 NuCameraCreate(void);

void InitPanel(void);

void InitPauseRender(void);

void InitCutSceneSystem(void);

void DestroyCutScenes(void *);

s32 fn_80027348(void);

extern s32 lbl_80408E58;

extern s32 lbl_8040AF54;

extern s32 lbl_8040AF58;

extern s32 lbl_80408F68;

extern s32 lbl_80408F8C;

extern s32 lbl_80407E08;

extern s32 lbl_804093AC;

extern s32 lbl_80408E68;

extern u8 lbl_803D9A58[];

extern s32 lbl_8040AF5C;

extern f32 lbl_8019E5A8[];

extern f32 lbl_8019E5AC[];

extern f32 lbl_8019E5B0[];

extern f32 lbl_8019E5B4[];

extern f32 lbl_8019E5B8[];

extern f32 lbl_80408E98;

extern f32 lbl_80408E9C;

extern f32 lbl_80408EA0;

extern f32 lbl_8040835C;

/* Forward declarations for retail .text order */
f32 AnimDuration(s32 character, s32 anim, f32 start, f32 end, s32 subtract_blend);

void fn_80094F90(s32 a);

s32 fn_80094F98(void);

void APIObjectVelocities(struct socksys_speed_s *object);

struct socksys_table_s *APIObjectSysInit(s32 stride, u32 *current, u32 *end);

struct relation_object *APIObjectCreate(struct relation_pool *pool);

void APIObjectDestroy(struct relation_pool* pool, struct relation_object* object);

void APIObjectDestroyAll(void *arg0);

void fn_80095234(struct socksys_anim_state_s *state);

s32 APICharacterLoaded(s32 idx);

s16 FindAnimIX(struct socksys_named_anims_s *list, const char *name);

s32 MakeLayerList(struct socksys_joints_s *object, s16 *out, u32 selection);

void StoreLocatorCoordinates(struct socksys_pois_s *object, struct numtx_s *basis, struct numtx_s *joints, struct nuvec_s *positions, struct numtx_s *matrices);

f32 BlendTimeBetweenAnims(struct socksys_anim_ranges_s *list, s32 first, s32 second);

void ResetAnimPacket(struct socksys_b_s *o, s32 id);

void SetAnimTimeRandom(struct socksys_list_s* list, struct socksys_anim_s* anim);

struct socksys_b_s *AnimPlaying(struct socksys_b_s *o, s32 id, s32 a, s32 b);

f32 AnimSpeed(struct socksys_list_s* l, s32 idx);

s16 CurrentAnim(struct socksys_b_s* o);

f32 AnimListFrame(struct socksys_list_s *list, s32 item, s32 component);

f32* AnimListFrameArray(struct socksys_list_s* l, s32 idx);

s32 ParticlesPerFrame(f32 rate, f32 time);

s32 ParticlesPerSecond(f32 rate, f32 time);

void fn_80095874(s32 a);

s32 FindGameDebris(void *arg0, s32 arg1);

s32 AddGameDebris(struct socksys_fx_s *l, s32 idx, void *pos);

s32 AddGameDebrisXYZ(struct socksys_fx_s *effects, s32 index, f32 x, f32 y, f32 z);

s32 AddGameDebrisRot(struct socksys_fx_s *effects, s32 index, void *position, s32 count, s32 a, s32 b);

s32 AddGameDebrisMom(struct socksys_fx_s *effects, s32 index, const struct nuvec_s *position, s32 count, const struct nuvec_s *direction);

s32 InModelList(struct socksys_id_s *entries, s32 id, s32 *out);

void fn_80095B58(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, f32 farg0);

void fn_80095B7C(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, f32 farg0);

void FillSockPosition(struct socksys_rails_s *system, struct socksys_position_s *position);

void ComplexSockPosition(SOCKSYS *all, NUVEC *position, int index, int frame, SOCKPOSITION *place);

void MoveSockPosition(struct socksys_rails_s *system, const struct socksys_position_s *source, f32 distance, struct socksys_position_s *position);

void SetSockPostion(struct socksys_rails_s *system, struct socksys_position_s *position, s32 rail_id, s32 segment, f32 fraction);

void SetSockBit(s32 arg0, s32 arg1);

s32 SockBitSet(const struct socksys_rail_s *rail, s32 index);

f32 MidDistanceFromSockStart(s32 *arg0, void *arg1);

void fn_8009CB88(s32 *arg0, s32 arg1);

void fn_8009CBC4(s32 *arg0, s32 arg1);

void fn_8009CC00(s32 argc, char **argv);
struct socksys_anim_rec_full_s {
    u8 pad0[8];
    u16 flags;
    u8 padA[0xA];
    f32 playback_rate;
    f32 ref_speed;
    f32 max_rate;
};
struct socksys_model_full_s {
    u8 pad0[8];
    struct socksys_anim_rec_full_s **anims;
    void **anim_data;
};

#define KEY(keys, index) ((NUVEC *)((char *)(keys)->pts + (index) * (keys)->ptsize))

extern void NuVecScale_(NUVEC *out, NUVEC *v, float scale) asm("NuVecScale");
extern void NuVecAdd_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecAdd");
extern NUANG NuAtan2D(float y, float x) asm("fn_8000ABDC");
extern float NuFsqrt_(float x) asm("NuFsqrt");

static inline int RotDiff_(int from, int to) {
    int d = to - from;

    if (d > NU_HALF_TURN) {
        d -= NU_TURN;
    } else if (d < -NU_HALF_TURN) {
        d += NU_TURN;
    }
    return d;
}

static inline void SockEdgeAnglesXY(NUVEC *from, NUVEC *to, unsigned short *x, unsigned short *y) {
    float dx = to->x - from->x;
    float dz = to->z - from->z;

    *x = -NuAtan2D(to->y - from->y, NuFsqrt_(dx * dx + dz * dz));
    *y = NuAtan2D(dx, dz);
}

SOCKANGLES *SockRailAngles(SOCK *rail, NUGSPLINE *keys, SOCKANGLES *angles) {
    NUVEC before;
    NUVEC here;
    NUVEC after;
    unsigned short x[2];
    unsigned short y[2];
    int at[3];
    float scale;
    int count;
    int i;

    for (i = 0; i < rail->cam->len; i++) {

        at[0] = i - 1;
        if (at[0] < 0) {
            at[0] = rail->cam->len - 1;
        }
        at[1] = i;
        at[2] = i + 1;
        if (at[2] >= rail->cam->len) {
            at[2] = 0;
        }

        if (keys) {
            before = *KEY(keys, at[0]);
            here = *KEY(keys, at[1]);
            after = *KEY(keys, at[2]);
        } else {
            NuVecAdd_(&before, KEY(rail->a, at[0]), KEY(rail->b, at[0]));
            if (!(rail->flags & SOCK_FLAT)) {
                NuVecAdd_(&before, &before, KEY(rail->c, at[0]));
                NuVecAdd_(&before, &before, KEY(rail->d, at[0]));
                scale = 0.25f;
            } else {
                scale = 0.5f;
            }
            NuVecScale_(&before, &before, scale);
            NuVecAdd_(&here, KEY(rail->a, at[1]), KEY(rail->b, at[1]));
            if (!(rail->flags & SOCK_FLAT)) {
                NuVecAdd_(&here, &here, KEY(rail->c, at[1]));
                NuVecAdd_(&here, &here, KEY(rail->d, at[1]));
                scale = 0.25f;
            } else {
                scale = 0.5f;
            }
            NuVecScale_(&here, &here, scale);
            NuVecAdd_(&after, KEY(rail->a, at[2]), KEY(rail->b, at[2]));
            if (!(rail->flags & SOCK_FLAT)) {
                NuVecAdd_(&after, &after, KEY(rail->c, at[2]));
                NuVecAdd_(&after, &after, KEY(rail->d, at[2]));
                scale = 0.25f;
            } else {
                scale = 0.5f;
            }
            NuVecScale_(&after, &after, scale);
        }

        x[0] = x[1] = 0;
        y[0] = y[1] = 0;
        count = 2;
        if (i == 0) {
            if (!rail->loop) {
                SockEdgeAnglesXY(&here, &after, &x[0], &y[0]);
                count = 1;
            }
        } else if (i == rail->cam->len - 1) {
            if (!rail->loop) {
                SockEdgeAnglesXY(&before, &here, &x[0], &y[0]);
                count = 1;
            }
        }
        if (count == 2) {
            SockEdgeAnglesXY(&before, &here, &x[0], &y[0]);
            SockEdgeAnglesXY(&here, &after, &x[1], &y[1]);
        }
        angles->x = x[0];
        angles->y = y[0];

        if (count > 1) {
            angles->x += RotDiff_(x[0], x[1]) / 2;
            angles->y += RotDiff_(y[0], y[1]) / 2;
        }
        angles++;
    }
    return angles;
}

#define FILE_NAME lbl_8019E0A0
#define RAILS 32

extern void SetSockBit_(SOCK *rail, int index) asm("SetSockBit");
extern float NuVecDist_(NUVEC *a, NUVEC *b, NUVEC *delta) asm("NuVecDist");
extern void NuVecSurfaceNormal(NUVEC *out, NUVEC *a, NUVEC *b, NUVEC *c) asm("fn_8000CBF4");
extern SOCKANGLES *SockRailAngles(SOCK *rail, NUGSPLINE *keys, SOCKANGLES *angles);
extern float NuVecMag_(NUVEC *v) asm("fn_8000CB50");
extern void NuVecSub_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecSub");
extern ErrorFunction *NuErrorProlog_(char *file, int line) asm("NuErrorProlog");

static inline float SplineLength_(NUGSPLINE *keys, int loop) {
    NUVEC delta;
    NUVEC *from;
    NUVEC *to;
    float length;
    int count;
    int next;
    int i;

    if (!keys) {
        return 0.0f;
    }
    if (keys->len < 2) {
        return 0.0f;
    }
    if (loop) {
        count = keys->len;
    } else {
        count = keys->len - 1;
    }
    length = 0.0f;
    from = keys->pts;
    for (i = 0; i < count; i++) {
        if (i == keys->len - 1) {
            next = 0;
        } else {
            next = i + 1;
        }
        to = KEY(keys, next);
        NuVecSub_(&delta, to, from);
        length += NuVecMag_(&delta);
        from = to;
    }
    return length;
}

static inline void AdjustMinMaxBox(NUVEC *low, NUVEC *high, NUVEC *point) {
    if (point->x < low->x) {
        low->x = point->x;
    }
    if (point->x > high->x) {
        high->x = point->x;
    }
    if (point->y < low->y) {
        low->y = point->y;
    }
    if (point->y > high->y) {
        high->y = point->y;
    }
    if (point->z < low->z) {
        low->z = point->z;
    }
    if (point->z > high->z) {
        high->z = point->z;
    }
}

static inline void SockDataError(void) {
    NuErrorProlog_(FILE_NAME, 787)("Buffer too small to generate SOCK information.");
}

void SockSysGenerateData(SOCKSYS *all, variptr_t *buffer, variptr_t end) {
    SOCK *rail;
    SOCK *other;
    SOCKFRAME *box;
    SOCKFRAME *a;
    SOCKFRAME *b;
    float start;
    int count;
    int others;
    int next;
    int flat;
    int i;
    int j;
    int k;
    int m;

    if (all == 0) {
        return;
    }
    rail = all->rails;
    for (i = 0; i < RAILS; i++, rail++) {

        if (rail->exists) {
            if (buffer->address + rail->cam->len * sizeof(SOCKANGLES) >= end.address) {
                SockDataError();
                return;
            }
            rail->angles = buffer->any;
            buffer->any = SockRailAngles(rail, rail->cam, rail->angles);
            if (buffer->address + rail->cam->len * sizeof(SOCKANGLES) >= end.address) {
                SockDataError();
                return;
            }
            rail->mid_angles = buffer->any;
            buffer->any = SockRailAngles(rail, rail->mid, rail->mid_angles);
            if (buffer->address + rail->cam->len * sizeof(SOCKFRAME) >= end.address) {
                SockDataError();
                return;
            }
            rail->frames = buffer->any;
            box = rail->frames;

            start = 0.0f;
            for (j = 0; j < rail->cam->len; j++, box++) {
                next = (j + 1) % rail->cam->len;
                if (!(rail->flags & SOCK_FLAT)) {
                    NuVecSurfaceNormal(&box->normals[0], KEY(rail->a, j), KEY(rail->b, j), KEY(rail->d, j));
                    NuVecSurfaceNormal(&box->normals[1], KEY(rail->a, next), KEY(rail->b, next), KEY(rail->b, j));
                    NuVecSurfaceNormal(&box->normals[2], KEY(rail->b, next), KEY(rail->c, next), KEY(rail->c, j));
                    NuVecSurfaceNormal(&box->normals[3], KEY(rail->c, next), KEY(rail->d, next), KEY(rail->d, j));
                    NuVecSurfaceNormal(&box->normals[4], KEY(rail->d, next), KEY(rail->a, next), KEY(rail->a, j));
                    NuVecSurfaceNormal(&box->normals[5], KEY(rail->b, next), KEY(rail->a, next), KEY(rail->c, next));
                    NuVecAdd_(&box->low, KEY(rail->a, j), KEY(rail->b, j));
                    NuVecAdd_(&box->low, &box->low, KEY(rail->c, j));
                    NuVecAdd_(&box->low, &box->low, KEY(rail->d, j));
                    NuVecScale_(&box->low, &box->low, 0.25f);
                    NuVecAdd_(&box->high, KEY(rail->a, next), KEY(rail->b, next));
                    NuVecAdd_(&box->high, &box->high, KEY(rail->c, next));
                    NuVecAdd_(&box->high, &box->high, KEY(rail->d, next));
                    NuVecScale_(&box->high, &box->high, 0.25f);
                    box->boxhigh = *KEY(rail->a, j);
                    box->boxlow = box->boxhigh;
                    AdjustMinMaxBox(&box->boxlow, &box->boxhigh, KEY(rail->b, j));
                    AdjustMinMaxBox(&box->boxlow, &box->boxhigh, KEY(rail->c, j));
                    AdjustMinMaxBox(&box->boxlow, &box->boxhigh, KEY(rail->d, j));
                    AdjustMinMaxBox(&box->boxlow, &box->boxhigh, KEY(rail->a, next));
                    AdjustMinMaxBox(&box->boxlow, &box->boxhigh, KEY(rail->b, next));
                    AdjustMinMaxBox(&box->boxlow, &box->boxhigh, KEY(rail->c, next));
                    AdjustMinMaxBox(&box->boxlow, &box->boxhigh, KEY(rail->d, next));
                } else {
                    NuVecAdd_(&box->low, KEY(rail->a, j), KEY(rail->b, j));
                    NuVecScale_(&box->low, &box->low, 0.5f);
                    NuVecAdd_(&box->high, KEY(rail->a, next), KEY(rail->b, next));
                    NuVecScale_(&box->high, &box->high, 0.5f);
                    box->boxhigh = *KEY(rail->a, j);
                    box->boxlow = box->boxhigh;
                    AdjustMinMaxBox(&box->boxlow, &box->boxhigh, KEY(rail->b, j));
                    AdjustMinMaxBox(&box->boxlow, &box->boxhigh, KEY(rail->a, next));
                    AdjustMinMaxBox(&box->boxlow, &box->boxhigh, KEY(rail->b, next));
                }
                if (rail->mid) {
                    box->length = NuVecDist_(KEY(rail->mid, j), KEY(rail->mid, next), 0);
                } else {
                    box->length = NuVecDist_(&rail->frames[j].low, &rail->frames[j].high, 0);
                }
                box->start = start;
                start += box->length;
            }

            if (rail->mid) {
                rail->length = SplineLength_(rail->mid, rail->loop);
            } else {
                rail->length = 0.0f;
                if (rail->loop) {
                    next = rail->count + 1;
                } else {
                    next = rail->count;
                }
                for (j = 0; j < next; j++) {
                    rail->length += NuVecDist_(&rail->frames[j].low, &rail->frames[j].high, 0);
                }
            }
            buffer->any = box;
        }
    }
    buffer->address = ALIGN16(buffer->address);

    rail = all->rails;
    for (i = 0; i < RAILS; i++, rail++) {
        if (rail->exists) {
            other = all->rails;
            for (j = 0; j < RAILS; other++, j++) {
                if (j != i && other->exists) {
                    if ((rail->flags & SOCK_FLAT) || (other->flags & SOCK_FLAT)) {
                        flat = 1;
                    } else {
                        flat = 0;
                    }
                    if (rail->high.x < other->low.x || rail->low.x > other->high.x || rail->high.z < other->low.z
                        || rail->low.z > other->high.z || (!flat
                            && (rail->high.y < other->low.y || rail->low.y > other->high.y))) {
                        SetSockBit_(rail, j);
                    } else {
                        count = rail->count;
                        if (rail->loop) {
                            count++;
                        }
                        others = other->count;
                        if (other->loop) {
                            others++;
                        }
                        for (k = 0; k < count; k++) {
                            for (m = 0; m < others; m++) {
                                if (rail->frames[k].boxhigh.x >= other->frames[m].boxlow.x
                                    && rail->frames[k].boxlow.x <= other->frames[m].boxhigh.x
                                    && rail->frames[k].boxhigh.z >= other->frames[m].boxlow.z
                                    && rail->frames[k].boxlow.z <= other->frames[m].boxhigh.z
                                    && (flat || (rail->frames[k].boxhigh.y >= other->frames[m].boxlow.y
                                        && rail->frames[k].boxlow.y <= other->frames[m].boxhigh.y))) {
                                    goto near;
                                }
                            }
                        }
                        SetSockBit_(rail, j);
                    }
                }
            near:;
            }
        }
    }
}

void FillSockPosition(struct socksys_rails_s *system, struct socksys_position_s *position)
{
    if (system != NULL) {
        struct socksys_rail_s *rail = &system->rails[position->rail];
        s32 segment = position->segment;
        s32 next = position->next_segment;

        socksys_point_on_segment(&lbl_802C4EE8, rail->camera, segment, next, position->fraction);

        position->camera_rotation.x = (s32)(rail->camera_rotations[segment].x +
            (f32)socksys_rotation_delta(rail->camera_rotations[segment].x, rail->camera_rotations[next].x)
                * position->fraction);
        position->camera_rotation.y = (s32)(rail->camera_rotations[segment].y +
            (f32)socksys_rotation_delta(rail->camera_rotations[segment].y, rail->camera_rotations[next].y)
                * position->fraction);
        position->midpoint_rotation.x = (s32)(rail->midpoint_rotations[segment].x +
            (f32)socksys_rotation_delta(rail->midpoint_rotations[segment].x, rail->midpoint_rotations[next].x)
                * position->fraction);
        position->midpoint_rotation.y = (s32)(rail->midpoint_rotations[segment].y +
            (f32)socksys_rotation_delta(rail->midpoint_rotations[segment].y, rail->midpoint_rotations[next].y)
                * position->fraction);

        position->segment_position = (f32)position->segment + position->fraction;
        position->normalized_position = position->segment_position /
            (rail->flag2f ? (f32)(rail->segment_count + 1) : (f32)(s32)rail->segment_count);
    }
}

#define RAIL_FAR_AWAY 1000000.0f
#define SEARCH_UP 1
#define SEARCH_DOWN 2

extern SOCKSPOT TempSLoc asm("lbl_8040AF44");
extern void FillSockPosition_(SOCKSYS *all, SOCKPOSITION *place) asm("FillSockPosition");
extern NUVEC temp_sockmidpos asm("lbl_802C4EDC");
extern float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta) asm("fn_8000CD08");
extern float NuSinApprox(int angle);
extern float NuCosApprox(int angle);
extern float NuFabs(float x) asm("fn_8000ED40");

static inline void SockSysPointAlongMID(SOCK *rail, SOCKPOSITION *place, NUVEC *to) {
    NUVEC *a;
    NUVEC *b;

    if (rail->mid) {
        a = KEY(rail->mid, place->spot.frame);
        b = KEY(rail->mid, place->next);
    } else {
        a = &rail->frames[place->spot.frame].low;
        b = &rail->frames[place->spot.frame].high;
    }
    if (to == 0) {
        to = &temp_sockmidpos;
    }
    to->x = a->x + (b->x - a->x) * place->spot.part;
    to->y = a->y + (b->y - a->y) * place->spot.part;
    to->z = a->z + (b->z - a->z) * place->spot.part;
}

static inline int InsideLineXZ_(float x, float z, float ax, float az, float bx, float bz) {
    if ((x - ax) * (bz - az) + (z - az) * (ax - bx) >= 0.0f) {
        return 1;
    }
    return 0;
}

static inline int OnOrOutsidePlane(NUVEC *position, NUVEC *point, NUVEC *normal) {
    if ((position->x - point->x) * normal->x + (position->y - point->y) * normal->y + (position->z - point->z) * normal->z >= 0.0f) {
        return 1;
    }
    return 0;
}

static inline float DistanceToLineXZ(NUVEC *position, NUVEC *a, NUVEC *b) {
    unsigned short angle = -NuAtan2D(b->x - a->x, b->z - a->z);

    return NuFabs((position->x - a->x) * NuCosApprox(angle) + (position->z - a->z) * NuSinApprox(angle));
}

static inline float RatioBetweenEdgesXZ(NUVEC *position, NUVEC *a, NUVEC *a2, NUVEC *b,
                                     NUVEC *b2) {
    float to_a = DistanceToLineXZ(position, a, a2);
    float to_b = DistanceToLineXZ(position, b, b2);

    return to_a / (to_a + to_b);
}

static inline FORCE_INLINE float DistanceToPlane(NUVEC *position, NUVEC *point, NUVEC *normal) {
    return (position->x - point->x) * normal->x + (position->y - point->y) * normal->y + (position->z - point->z) * normal->z;
}

static inline float RatioBetweenPlanes(NUVEC *position, NUVEC *a, NUVEC *normal_a, NUVEC *b,
                                     NUVEC *normal_b) {
    float to_a = DistanceToPlane(position, a, normal_a);
    float to_b = DistanceToPlane(position, b, normal_b);

    return to_a / (to_a + to_b);
}

float BestSockPosition(SOCKSYS *all, NUVEC *position, SOCKPOSITION *place, int index, int frame) {
    SOCK *rail;
    SOCKFRAME *box;
    NUVEC *a;
    NUVEC *b;
    NUVEC *next_a;
    NUVEC *next_b;
    NUVEC *next_c = 0;
    NUVEC *next_d;
    float distance = 0.0f;
    int count;
    int start;
    int up;
    int down;
    int step;
    int done;
    int at;
    int next;
    int inside;

    rail = &all->rails[index];
    place->spot.rail = -1;
    if (rail->exists == 0) {
        return distance;
    }

    if (!(rail->flags & SOCK_FLAT)) {
        if (position->x < rail->low.x || position->x > rail->high.x || position->y < rail->low.y
            || position->y > rail->high.y
            || position->z < rail->low.z || position->z > rail->high.z) {
            return 0.0f;
        }
    } else {
        if (position->x < rail->low.x || position->x > rail->high.x || position->z < rail->low.z
            || position->z > rail->high.z) {
            return 0.0f;
        }
    }
    if (rail->loop) {
        count = rail->count + 1;
    } else {
        count = rail->count;
    }
    if (frame == -1) {
        start = count / 2;
    } else {
        start = frame;
    }
    up = start + 1;
    down = start - 1;
    step = 0;
    done = 0;
    distance = RAIL_FAR_AWAY;

again:
    {
        if (step == 0) {
            at = start;
        } else if (step == SEARCH_UP) {
            at = up++;
        } else {
            at = down--;
        }
        if (at >= 0 && at < count) {
            next = at + 1;
            if (next == count && rail->loop) {
                next = 0;
            }
            a = KEY(rail->a, at);
            b = KEY(rail->b, at);
            next_a = KEY(rail->a, next);
            next_b = KEY(rail->b, next);
            box = &rail->frames[at];
            inside = 0;

            if (!(rail->flags & SOCK_FLAT)) {
                next_c = KEY(rail->c, next);
                next_d = KEY(rail->d, next);
                if (position->x >= box->boxlow.x && position->x <= box->boxhigh.x && position->y >= box->boxlow.y
                    && position->y <= box->boxhigh.y && position->z >= box->boxlow.z && position->z <= box->boxhigh.z
                    && OnOrOutsidePlane(position, a, &box->normals[0]) && OnOrOutsidePlane(position, next_a,
                        &box->normals[1])
                    && OnOrOutsidePlane(position, next_b, &box->normals[2]) && OnOrOutsidePlane(position, next_c,
                        &box->normals[3])
                    && OnOrOutsidePlane(position, next_d, &box->normals[4]) && OnOrOutsidePlane(position, next_b,
                        &box->normals[5])) {
                    inside = 1;
                }
            } else {

                if (position->x >= box->boxlow.x && position->x <= box->boxhigh.x && position->z >= box->boxlow.z
                    && position->z <= box->boxhigh.z && InsideLineXZ_(position->x, position->z, b->x, b->z, a->x, a->z)
                    && InsideLineXZ_(position->x, position->z, a->x, a->z, next_a->x, next_a->z)
                    && InsideLineXZ_(position->x, position->z, next_a->x, next_a->z, next_b->x, next_b->z)
                    && InsideLineXZ_(position->x, position->z, next_b->x, next_b->z, b->x, b->z)) {
                    inside = 1;
                }
            }

            if (inside) {
                place->spot.rail = index;
                place->spot.frame = at;
                if (!(rail->flags & SOCK_FLAT)) {
                    place->spot.part = RatioBetweenPlanes(position, a, &box->normals[0], next_c, &box->normals[5]);
                } else {
                    place->spot.part = RatioBetweenEdgesXZ(position, b, a, next_b, next_a);
                }
                place->next = next;
                SockSysPointAlongMID(rail, place, &temp_sockmidpos);
                distance = NuVecDistSqr(position, &temp_sockmidpos, 0);
                FillSockPosition_(all, place);
                TempSLoc = place->spot;
                return distance;
            }
        } else {
            done |= step;
        }
        if (done != (SEARCH_UP | SEARCH_DOWN)) {
            if (step == SEARCH_UP) {
                step = SEARCH_DOWN;
            } else {
                step = SEARCH_UP;
            }
            goto again;
        }
        return distance;
    }
}

extern int TempSPosCount asm("lbl_8040AF50");
extern SOCKPOSITION *TempBestSPos asm("lbl_8040AF4C");
extern NUVEC temp_sockcampos asm("lbl_802C4EE8");
extern float BestSockPosition_(SOCKSYS *all, NUVEC *position, SOCKPOSITION *place, int rail,
    int frame) asm("BestSockPosition");
extern int SockBitSet_(SOCK *rail, int other) asm("SockBitSet");
extern NUVEC temp_pos asm("lbl_803D9A4C");
extern SOCKPOSITION TempSPosList[SOCK_PLACES] asm("lbl_803D996C");
extern int complexsockposition_forcesock asm("lbl_80408E3C");

void ComplexSockPosition(SOCKSYS *all, NUVEC *position, int index, int frame, SOCKPOSITION *place) {
    SOCKPOSITION *best;
    float nearest;
    float distance;
    int i;
    int count;
    int bits;
    int only;
    int start;
    int found;
    int left;
    int again;
    SOCKPOSITION *places = TempSPosList;

    again = 0;
    if (!all) {
        place->spot.rail = -1;
        place->spot.frame = -1;
        place->valid = 0;
        return;
    }
    start = index;
    only = complexsockposition_forcesock;
    complexsockposition_forcesock = -1;
    found = 0;
    memset(TempSPosList, 0, sizeof(TempSPosList));
    best = 0;
    nearest = RAIL_FAR_AWAY;
    temp_pos = *position;
    count = RAILS;
    if (only != -1) {
        index = only;
        frame = -1;
        count = 1;
    }

    if (index == -1) {
        index = 0;
        frame = -1;
    }
retry:
    bits = 0;
    left = 0;
    for (i = 0; i < count; i++) {
        if (!(all->rails[index].flags & SOCK_OFF)) {
            if (only == -1 && !again && start != -1 && index != start && SockBitSet_(&all->rails[start], index)) {
                left = 1;
            } else {
                distance = BestSockPosition_(all, position, &places[found], index, frame);
                if (places[found].spot.rail != -1) {
                    places[found].position = temp_sockmidpos;
                    places[found].campos = temp_sockcampos;
                    if (!best || distance < nearest) {
                        best = &places[found];
                        nearest = distance;
                    }
                    bits |= 1 << index;
                    found++;
                    if (found == SOCK_PLACES) {
                        break;
                    }
                }
            }
        }
        index = (index + 1) % RAILS;
        frame = -1;
    }

    if (best) {
        *place = *best;
        place->socks = bits;
        place->valid = 0;
        if (again) {
            place->valid = 1;
        }
    } else if (left) {
        again = 1;
        index = 0;
        frame = -1;
        only = -1;
        found = 0;
        count = RAILS;
        goto retry;
    } else {

        place->spot.rail = -1;
        place->spot.frame = -1;
        place->valid = 0;
    }
    place->nfound = found;
    TempBestSPos = best;
    TempSPosCount = found;
    TempSLoc = place->spot;
}

void MoveSockPosition(struct socksys_rails_s *system, const struct socksys_position_s *source,
                      f32 distance, struct socksys_position_s *position)
{
    *position = *source;
    if (system != NULL && position->rail != -1 && distance != 0.0f) {
        s32 direction = 1;
        s32 limit;
        struct socksys_rail_s *rail;
        struct nuvec_s *point;

        if (!(distance > 0.0f)) {
            direction = 2;
            distance = -distance;
        }
        rail = &system->rails[position->rail];
        point = &position->rail_point;
        if (rail->flag2f) {
            limit = rail->segment_count + 1;
        } else {
            limit = rail->segment_count;
        }

    next_segment:
        {
            struct nuvec_s *from;
            struct nuvec_s *to;
            struct nuvec_s *target;
            f32 remaining;
            position->next_segment = position->segment + 1;

            if (position->next_segment == limit && rail->flag2f) {
                position->next_segment = 0;
            }

            socksys_segment_endpoints(rail, position, &from, &to);

            target = from;
            if (direction == 1) {
                target = to;
            }
            remaining = NuVecDist(point, target, NULL);
            if (distance > remaining) {
                distance -= remaining;
                *point = *target;
                position->fraction = 0.0f;
                if (direction == 1) {
                    if (rail->flag2f) {
                        position->segment++;
                        if (position->segment == limit) {
                            position->segment = 0;
                        }
                    } else if (position->segment < limit) {
                        position->segment++;
                    } else {
                        goto finished;
                    }
                } else {
                    if (rail->flag2f) {
                        position->segment--;
                        if (position->segment == -1) {
                            position->segment = rail->segment_count;
                        }
                    } else if (position->segment > 0) {
                        position->segment--;
                    } else {
                        goto finished;
                    }
                }
                goto next_segment;
            }

            if (remaining > 0.0f && distance > 0.0f) {
                f32 fraction = distance / remaining;
                f32 from_distance;
                point->x += (target->x - point->x) * fraction;
                point->y += (target->y - point->y) * fraction;
                point->z += (target->z - point->z) * fraction;

                socksys_segment_endpoints(rail, position, &from, &to);
                from_distance = NuVecDist(from, point, NULL);
                position->fraction = from_distance / NuVecDist(from, to, NULL);
            } else {
                position->fraction = 0.0f;
            }
        }
    finished:
        FillSockPosition(system, position);
        position->camera_point = lbl_802C4EE8;
    }
}

static inline FORCE_INLINE void PointBetween(NUVEC *to, NUVEC *a, NUVEC *b, float t) {
    to->x = (a->x + (b->x - a->x) * t);
    to->y = (a->y + (b->y - a->y) * t);
    to->z = a->z + (b->z - a->z) * t;
}

void ComplexSockAngles(SOCKANGLES *angles) {
    NUVEC a;
    NUVEC b;
    NUVEC dir;
    NUVEC from;
    NUVEC pos;
    float length;
    float scale;
    float dot;
    int count = TempSPosCount;
    SOCKPOSITION *first = TempSPosList;
    int i;

    if (count > 0) {
        angles->x = first->mid_angles.x;
        angles->y = first->mid_angles.y;
        if (count > 1) {
            pos = first->position;
            for (i = 1; i < count; i++) {
                a = pos;
                b = first[i].position;
                NuVecSub_(&dir, &b, &a);
                length = NuFsqrt_(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
                scale = 1.0f / length;
                dir.x *= scale;
                dir.y *= scale;
                dir.z *= scale;
                NuVecSub_(&from, &temp_pos, &a);
                dot = from.x * dir.x + from.y * dir.y + from.z * dir.z;
                if (dot > 0.0f) {

                    if (dot >= 1.0f) {
                        angles->x = first[i].mid_angles.x;
                        angles->y = first[i].mid_angles.y;
                        pos = b;
                    } else {
                        scale = dot / length;
                        angles->x = angles->x + RotDiff_(angles->x, first[i].mid_angles.x) * scale;
                        angles->y = angles->y + RotDiff_(angles->y, first[i].mid_angles.y) * scale;
                        PointBetween(&pos, &pos, &b, scale);
                    }
                }
            }
        }
    }
}

void SetSockPostion(struct socksys_rails_s *system, struct socksys_position_s *position,
                 s32 rail_id, s32 segment, f32 fraction)
{
    position->rail = -1;
    if (system != NULL && (u32)rail_id <= 31) {
        struct socksys_rail_s *rail = &system->rails[rail_id];
        struct nuvec_s *out;
        struct nuvec_s *from;
        struct nuvec_s *to;
        s32 limit;

        if (rail->flag2f) {
            limit = rail->segment_count + 1;
            if (segment > limit) {
                segment = 0;
            }
        } else {
            limit = rail->segment_count;
            if (segment > limit) {
                segment = limit;
            }
        }
        if (segment < 0) {
            segment = 0;
        }
        if (fraction < 0.0f) {
            fraction = 0.0f;
        } else if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        position->fraction = fraction;
        position->rail = rail_id;
        position->segment = segment;
        position->next_segment = segment + 1;
        if (position->next_segment == limit && rail->flag2f) {
            position->next_segment = 0;
        }
        position->flag2a = 1;
        position->flag2b = 0;
        position->rail_mask = 1U << rail_id;
        FillSockPosition(system, position);

        position->camera_point = lbl_802C4EE8;
        out = &position->rail_point;
        socksys_segment_endpoints(rail, position, &from, &to);
        // This fallback is shared with other retail interpolation paths.
        if (out == NULL) {
            out = &lbl_802C4EDC;
        }
        out->x = (to->x - from->x) * position->fraction + from->x;
        out->y = (to->y - from->y) * position->fraction + from->y;
        out->z = (to->z - from->z) * position->fraction + from->z;
    }
}

void SetSockBit(s32 arg0, s32 arg1) {
    s32 temp_r11;
    s32 temp_r8;
    s32 var_r11;

    var_r11 = arg1;
    if (arg1 < 0) {
        var_r11 = arg1 + 0x1F;
    }
    temp_r8 = arg0 + 0xD8;
    temp_r11 = (var_r11 >> 5) * 4;
    *(s32 *)(temp_r8 + temp_r11) = *(s32 *)(temp_r8 + temp_r11) | (1 << (arg1 & 0x1F));
}

s32 SockBitSet(const struct socksys_rail_s *rail, s32 index)
{
    // Signed operands keep ProDG from turning the mask into a right shift.
    s32 flags = (s32)rail->overlapExclusionMask[index / 32];
    s32 mask = (s32)(1U << (index & 31));

    if (flags & mask) {
        return 1;
    }
    return 0;
}

struct socksys_type_entry_s {
    char *name;
    u8 value;
    u8 pad[3];
};

static inline s32 socksys_parse_int(char *text, char *tmp, s32 *out)
{
    s32 i = 0;
    while ((text[i] >= '0' && text[i] <= '9') || (i == 0 && text[i] == '-')) {
        tmp[i] = text[i];
        i++;
    }
    if (i == 0) {
        return 0;
    }
    tmp[i] = '\0';
    *out = NuAToI(tmp);
    return i;
}

static inline s32 socksys_parse_float(char *text, char *tmp, f32 *out)
{
    s32 i = 0;
    s32 dot = 0;
    while ((text[i] >= '0' && text[i] <= '9') || (text[i] == '.' && dot == 0) || (i == 0 && text[i] == '-')) {
        if (text[i] == '.') {
            dot = 1;
        }
        tmp[i] = text[i];
        i++;
    }
    if (i == 0) {
        return 0;
    }
    tmp[i] = '\0';
    *out = fn_800077E8(tmp);
    return i;
}

static inline s32 socksys_find_float(char *text, const char *key, char *tmp, f32 *out)
{
    char *p = NuStrIStr(text, (char *)key);
    if (p != NULL) {
        f32 val;
        p += NuStrLen((char *)key);
        if (socksys_parse_float(p, tmp, &val) != 0) {
            *out = val;
        }
        return 1;
    }
    return 0;
}

static inline s32 socksys_find_int(char *text, const char *key, char *tmp, s32 *out)
{
    char *p = NuStrIStr(text, (char *)key);
    if (p != NULL) {
        s32 val;
        p += NuStrLen((char *)key);
        if (socksys_parse_int(p, tmp, &val) != 0) {
            *out = val;
        }
        return 1;
    }
    return 0;
}

static inline s32 socksys_extract_ident(char *text, char *out, s32 max_len)
{
    s32 i = 0;
    while (text[i] != '"') {
        if ((text[i] >= 'a' && text[i] <= 'z') || (text[i] >= 'A' && text[i] <= 'Z') ||
            (text[i] >= '0' && text[i] <= '9') || text[i] == '_') {
            out[i] = text[i];
            i++;
            if (i >= max_len) {
                break;
            }
        } else {
            break;
        }
    }
    out[i] = '\0';
    return i;
}

static inline s32 socksys_parse_int_list(char *text, char *tmp, s32 *list, s32 max_count)
{
    s32 count = 0;
next_int:
    if (count < max_count) {
        s32 len = socksys_parse_int(text, tmp, &list[count]);
        if (len != 0) {
            text += len;
            count++;
            if (*text == ',') {
                text++;
                goto next_int;
            }
        }
    }
    return count;
}

static inline s32 socksys_extract_ident2(char *text, char *out, s32 max_len)
{
    s32 i = 0;
    u8 c = (u8)text[0];
    if (c != '"') {
        do {
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                (c >= '0' && c <= '9') || c == '_') {
                out[i] = text[i];
                i++;
                if (i >= max_len) {
                    break;
                }
            } else {
                break;
            }
            c = (u8)text[i];
        } while (c != '"');
    }
    out[i] = '\0';
    return i;
}

static inline void socksys_set_bit(struct socksys_rail_s *rail, s32 index)
{
    rail->overlapExclusionMask[index / 32] |= 1 << (index & 31);
}

s32 fn_80098D48(struct socksys_rails_s *sock_sys, char *text, struct socksys_type_entry_s *table, u32 *buf,
                void *buf_end, struct nugscn_s *gscn)
{
    char start_tag[16];
    char end_tag[16];
    char key_buf[64];
    char val_buf[64];
    s32 ignore_list[32];
    struct nuhspecial_s spec;
    char num_buf[32];
    s32 sock_idx;
    f32 fval;
    s32 ival;
    char *p;
    char *end;
    char *next_start;
    char *q;
    s32 saved_char;
    s32 n;
    struct socksys_rail_s *sock;

    if (sock_sys == NULL) {
        return 0;
    }
    if (text == NULL) {
        return 0;
    }
    {
        NuStrCpy(start_tag, "sock_start=");
        NuStrCpy(end_tag, "sock_end");

    loop:
        text = NuStrIStr(text, start_tag);
        if (text != NULL) {
            p = text + NuStrLen(start_tag);
            next_start = NuStrIStr(p, start_tag);
            end = NuStrIStr(p, end_tag);
            if (end != NULL && (next_start == NULL || next_start >= end) &&
                (n = socksys_parse_int(p, num_buf, &sock_idx)) != 0 && sock_idx >= 0 && sock_idx <= 31) {
                sock = &sock_sys->rails[sock_idx];
                p += n;
                saved_char = *end;
                *end = '\0';

                if (table != NULL) {
                    s32 found;
                    ival = 0;
                    found = 0;
                    while (!found && table[ival].name != NULL) {
                        if (NuStrIStr(p, table[ival].name) != NULL) {
                            sock->type68 = table[ival].value;
                            found = 1;
                        } else {
                            ival++;
                        }
                    }
                }

                if (NuStrIStr(p, "circuit") != NULL) {
                    sock->flag2f = 1;
                }
                if (socksys_find_float(p, "current_speed=", num_buf, &fval) != 0) {
                    sock->current_speed = fval;
                }
                if (socksys_find_float(p, "mid_range_inner=", num_buf, &fval) != 0) {
                    if (fval >= 0.0f) {
                        sock->mid_range_inner = fval;
                    }
                }
                if (socksys_find_float(p, "mid_range_outer=", num_buf, &fval) != 0) {
                    if (fval >= 0.0f && fval > sock->mid_range_inner) {
                        sock->mid_range_outer = fval;
                    } else {
                        sock->mid_range_outer = sock->mid_range_inner;
                    }
                }
                if (socksys_find_float(p, "mid_force_yscale=", num_buf, &fval) != 0) {
                    if (fval > 0.0f) {
                        sock->mid_force_yscale = fval;
                    }
                }

                if (NuStrIStr(p, "mid_force=y") != NULL) {
                    sock->flags |= 2;
                } else if (NuStrIStr(p, "mid_force=xz") != NULL) {
                    sock->flags |= 4;
                } else if (NuStrIStr(p, "mid_force=xyz") != NULL) {
                    sock->flags |= 4;
                    sock->flags ^= 4;
                }

                if (NuStrIStr(p, "mid_force_down") != NULL) {
                    sock->flags |= 8;
                }
                if (NuStrIStr(p, "cam_scale_lateral") != NULL) {
                    sock->flags |= 0x800;
                }

                if (socksys_find_float(p, "cam_look_ratio=", num_buf, &fval) != 0) {
                    if (fval < 0.0f) {
                        fval = 0.0f;
                    } else if (fval > 1.0f) {
                        fval = 1.0f;
                    }
                    sock->unk7c = fval;
                    sock->unk80 = fval;
                    sock->look_ratio_xz = fval;
                    sock->look_ratio_y = fval;
                }
                if (socksys_find_float(p, "cam_look_ratio_y=", num_buf, &fval) != 0) {
                    if (fval < 0.0f) {
                        fval = 0.0f;
                    } else if (fval > 1.0f) {
                        fval = 1.0f;
                    }
                    sock->unk80 = fval;
                    sock->look_ratio_y = fval;
                }
                if (socksys_find_float(p, "campos_seek=", num_buf, &fval) != 0) {
                    sock->camera_position_seek = fn_8000ED40(fval);
                }
                if (socksys_find_float(p, "camang_seek=", num_buf, &fval) != 0) {
                    sock->camera_angle_seek = fn_8000ED40(fval);
                }
                if (socksys_find_int(p, "cam_segments_ahead=", num_buf, &ival) != 0) {
                    if (ival > 0) {
                        sock->look_ahead_segments = (u8)ival;
                    }
                }
                if (socksys_find_float(p, "cam_lateral_ratio=", num_buf, &fval) != 0) {
                    sock->camera_local_x_ratio = fval;
                    sock->camera_lateral_ratio = fval;
                }
                if (socksys_find_float(p, "cam_vertical_ratio=", num_buf, &fval) != 0) {
                    sock->camera_vertical_ratio = fval;
                }
                if (socksys_find_float(p, "cam_x_offset=", num_buf, &fval) != 0) {
                    sock->camera_arena_offset.x = fval;
                }
                if (socksys_find_float(p, "cam_y_offset=", num_buf, &fval) != 0) {
                    sock->camera_arena_offset.y = fval;
                }
                if (socksys_find_float(p, "cam_z_offset=", num_buf, &fval) != 0) {
                    sock->camera_arena_offset.z = fval;
                }
                if (socksys_find_float(p, "cam_rail_offset=", num_buf, &fval) != 0) {
                    sock->camera_rail_offset = fval;
                }
                if (socksys_find_float(p, "cam_arena_offset=", num_buf, &fval) != 0) {
                    sock->camera_rail_offset = fval;
                }
                if (socksys_find_float(p, "offset_blend_ratio=", num_buf, &fval) != 0) {
                    if (fval > 0.0f) {
                        sock->camera_arena_blend.x =
                            sock_sys->rails[sock_idx].camera_arena_blend.y =
                            sock_sys->rails[sock_idx].camera_arena_blend.z = fval;
                    }
                }
                if (socksys_find_float(p, "offset_blend_x_ratio=", num_buf, &fval) != 0) {
                    if (fval > 0.0f) {
                        sock->camera_arena_blend.x = fval;
                    }
                }
                if (socksys_find_float(p, "offset_blend_y_ratio=", num_buf, &fval) != 0) {
                    if (fval > 0.0f) {
                        sock->camera_arena_blend.y = fval;
                    }
                }
                if (socksys_find_float(p, "offset_blend_z_ratio=", num_buf, &fval) != 0) {
                    if (fval > 0.0f) {
                        sock->camera_arena_blend.z = fval;
                    }
                }
                if (socksys_find_float(p, "cam_dist_to_target=", num_buf, &fval) != 0) {
                    sock->camera_distance_to_target = fval;
                }
                if (socksys_find_float(p, "cam_dist_ratio=", num_buf, &fval) != 0) {
                    sock->camera_pullback_ratio = fval;
                }

                NuStrCpy(key_buf, "ignore_socks=");
                {
                    q = NuStrIStr(p, key_buf);
                    if (q != NULL) {
                        s32 count;
                        q += NuStrLen(key_buf);
                        count = socksys_parse_int_list(q, num_buf, ignore_list, 32);
                        for (ival = 0; ival < count; ival++) {
                            s32 idx = ignore_list[ival];
                            if ((u32)idx <= 31 && idx != sock_idx) {
                                socksys_set_bit(sock, idx);
                            }
                        }
                    }
                }

                if (NuStrIStr(p, "y_limits") != NULL) {
                    sock->flags |= 0x20;
                }

                sock->name[0] = '\0';
                NuStrCpy(key_buf, "name=\"");
                {
                    q = NuStrIStr(p, key_buf);
                    if (q != NULL) {
                        ival = socksys_extract_ident(q + NuStrLen(key_buf), val_buf, 15);
                        if (ival > 0) {
                            NuStrCpy(sock->name, val_buf);
                        }
                    }
                }

                if (socksys_find_int(p, "move_angle=", num_buf, &ival) != 0) {
                    sock->flags |= 0x40;
                    sock->input_yaw = (u16)(((ival % 360) << 16) / 360);
                }
                if (socksys_find_float(p, "cam_behind_setting=", num_buf, &fval) != 0) {
                    sock->flags |= 0x80;
                    sock->camera_local_x_ratio = fval;
                    sock->camera_vertical_ratio = fval;
                    sock->camera_lateral_ratio = fval;
                }
                if (socksys_find_float(p, "cam_blend_time=", num_buf, &fval) != 0) {
                    sock->overlap_blend_ratio = fval;
                }
                if (socksys_find_float(p, "cam_1player_zoom=", num_buf, &fval) != 0) {
                    if (fval > 0.0f) {
                        sock->single_player_pullback = fval;
                    }
                }
                if (socksys_find_float(p, "cam_pullback_ratio=", num_buf, &fval) != 0) {
                    sock->two_player_pullback = fval;
                }
                if (NuStrIStr(p, "player_drift") != NULL) {
                    sock->flags |= 0x100;
                }
                if (socksys_find_float(p, "cam_height_above_terrain=", num_buf, &fval) != 0) {
                    if (fval > 0.0f) {
                        sock->camera_height_above_ground = fval;
                    }
                }
                if (socksys_find_float(p, "cam_shake=", num_buf, &fval) != 0) {
                    sock->camera_shake = fval;
                }
                if (socksys_find_float(p, "burnout_threshold=", num_buf, &fval) != 0) {
                    sock->extra_vec.x = fn_8000ED40(fval);
                }
                if (socksys_find_float(p, "burnout_intensity=", num_buf, &fval) != 0) {
                    sock->extra_vec.y = fn_8000ED40(fval);
                }
                if (socksys_find_float(p, "burnout_flare=", num_buf, &fval) != 0) {
                    sock->extra_vec.z = fn_8000ED40(fval);
                }

                if (buf != NULL && buf_end != NULL && gscn != NULL) {
                    s32 key_len;
                    q = p;
                    *buf = (*buf + 3) & ~3;
                    sock->objects = (struct nuhspecial_s *)*buf;
                    NuStrCpy(key_buf, "obj=\"");
                    key_len = NuStrLen(key_buf);
                    while ((q = NuStrIStr(q, key_buf)) != NULL) {
                        ival = socksys_extract_ident2(q + key_len, val_buf, 63);
                        if (ival > 0) {
                            if (NuSpecialFind(gscn, &spec, val_buf, 1) != 0) {
                                sock->objects[sock->object_count] = spec;
                                sock->object_count++;
                            }
                            q += key_len + ival + 1;
                        } else {
                            q += key_len;
                        }
                    }
                    if (sock->object_count != 0) {
                        *buf += sock->object_count * sizeof(struct nuhspecial_s);
                    } else {
                        sock->objects = NULL;
                    }
                }

                *end = (char)saved_char;
                text = end + NuStrLen(end_tag);
            } else {
                text += NuStrLen(start_tag);
            }
            goto loop;
        }
    }

    return 0;
}

f32 fn_8005A470(struct nuvec_s *, s32, f32, f32);

static inline void socksys_perspect_midpoint(struct nuvec_s *out, struct nuvec_s *p0, struct nuvec_s *p1,
                                             struct nuvec_s *cam)
{
    f32 d[2];
    f32 t;
    d[0] = NuVecDist(cam, p0, NULL);
    d[1] = NuVecDist(cam, p1, NULL);
    t = d[0] / (d[0] + d[1]);
    out->x = p0->x + (p1->x - p0->x) * t;
    out->y = p0->y + (p1->y - p0->y) * t;
    out->z = p0->z + (p1->z - p0->z) * t;
}

static inline s32 socksys_bit_set(struct socksys_rail_s *rail, s32 index)
{
    if (rail->overlapExclusionMask[index / 32] & (1 << (index & 31))) {
        return 1;
    }
    return 0;
}

static inline f32 socksys_enforce_y_limits(f32 y, struct socksys_position_s *pos, struct socksys_rails_s *sys)
{
    if (sys != NULL) {
        if (y < pos->camera_point.y) {
            y = pos->camera_point.y;
        } else if (sys->rails[pos->rail].midpoint != NULL && y > pos->rail_point.y) {
            y = pos->rail_point.y;
        }
    }
    return y;
}

static inline s32 socksys_segments_ahead(struct socksys_rail_s *rail, s32 seg, s32 *from, s32 *to)
{
    s32 found = 0;
    if (rail->look_ahead_segments != 0) {
        s32 ahead;
        *from = seg;
        ahead = rail->look_ahead_segments;
        if (rail->flag2f != 0) {
            while (ahead > 0) {
                (*from)++;
                if (*from == rail->segment_count + 1) {
                    *from = 0;
                }
                ahead--;
            }
            *to = *from + 1;
            if (*to == rail->segment_count + 1) {
                *to = 0;
            }
            found = 1;
        } else {
            while (ahead > 0 && *from < rail->segment_count - 1) {
                found = 1;
                ahead--;
                (*from)++;
                *to = *from + 1;
            }
        }
    }
    return found;
}

s32 SockSysCamera(struct socksys_rails_s *sock_sys, struct nuvec_s *fallback_camera_position, s32 socket_changed,
                  struct nuvec_s *player_camera_positions, struct nuvec_s *player_positions, s32 player_count,
                  struct socksys_position_s *camera_socket_position, struct nuvec_s *camera_position,
                  struct nuvec_s *camera_target, f32 *overlap_blend, f32 *position_seek, f32 *angle_seek,
                  f32 *camera_shake, struct nuvec_s *extra_out)
{
    struct nuvec_s average_camera_position;
    struct nuvec_s average_player_position;
    struct nuvec_s accumulated_target;
    struct nuvec_s scratch = { 0.0f, 0.0f, 0.0f };
    struct nuvec_s candidate_camera;
    struct nuvec_s look_position;
    struct nuvec_s displacement;
    struct nuvec_s local_right;
    struct nuvec_s limit_delta;
    s32 i;
    f32 magnitude;
    f32 side;
    f32 half_width;
    f32 height_sum;
    f32 pair_offset;
    f32 working_scale;
    s32 contributing_sockets;
    f32 two_player_pullback;
    f32 single_player_pullback;
    f32 camera_height_above_ground;

    if (sock_sys == NULL) {
        return 0;
    }

    average_camera_position.x = average_camera_position.y = average_camera_position.z = 0.0f;
    average_player_position.x = average_player_position.y = average_player_position.z = 0.0f;
    for (i = 0; i < player_count; i++) {
        NuVecAdd(&average_camera_position, &average_camera_position, &player_camera_positions[i]);
        NuVecAdd(&average_player_position, &average_player_position, &player_positions[i]);
    }
    working_scale = 1.0f / (f32)player_count;
    NuVecScale(&average_camera_position, &average_camera_position, working_scale);
    NuVecScale(&average_player_position, &average_player_position, working_scale);

    if (player_count == 2 && socket_changed == 0) {
        socksys_perspect_midpoint(camera_target, &player_camera_positions[0], &player_camera_positions[1],
                                  fallback_camera_position);
    } else {
        *camera_target = average_camera_position;
    }

    ComplexSockPosition(sock_sys, &average_camera_position, camera_socket_position->rail,
                camera_socket_position->segment, camera_socket_position);
    if (camera_socket_position->rail == -1) {
        *camera_position = *fallback_camera_position;
        return 0;
    }

    camera_position->x = camera_position->y = camera_position->z = 0.0f;
    accumulated_target.x = accumulated_target.y = accumulated_target.z = 0.0f;
    contributing_sockets = 0;
    *overlap_blend = 0.0f;
    *position_seek = 0.0f;
    *angle_seek = 0.0f;
    *camera_shake = 0.0f;
    if (extra_out != NULL) {
        extra_out->x = 0.0f;
        extra_out->y = 0.0f;
        extra_out->z = 0.0f;
    }

    two_player_pullback = 0.0f;
    single_player_pullback = 0.0f;
    camera_height_above_ground = 0.0f;
    for (i = 0; i < lbl_8040AF50; i++) {
        struct socksys_position_s *candidate = &lbl_803D996C[i];
        if (socket_changed == 0 || candidate->rail == camera_socket_position->rail ||
            socksys_bit_set(&sock_sys->rails[camera_socket_position->rail], candidate->rail) == 0) {
            struct socksys_rail_s *sock = &sock_sys->rails[candidate->rail];
            f32 lateral_ratio;

            if ((sock->flags & 0x80) != 0) {
                struct nuvec_s local_x = { 1.0f, 0.0f, 0.0f };
                struct nuvec_s local_y = { 0.0f, 1.0f, 0.0f };
                f32 projection_x;
                f32 projection_y;
                NuVecSub(&scratch, &average_camera_position, &candidate->rail_point);
                NuVecRotateX(&local_x, &local_x, candidate->camera_rotation.x);
                NuVecRotateY(&local_x, &local_x, candidate->camera_rotation.y);
                NuVecRotateX(&local_y, &local_y, candidate->camera_rotation.x);
                NuVecRotateY(&local_y, &local_y, candidate->camera_rotation.y);
                projection_x = NuVecDot(&scratch, &local_x);
                projection_y = NuVecDot(&scratch, &local_y);
                projection_x *= sock->camera_local_x_ratio;
                projection_y *= sock->camera_vertical_ratio;
                NuVecScale(&local_x, &local_x, projection_x);
                NuVecScale(&local_y, &local_y, projection_y);
                NuVecAdd(&candidate_camera, &local_x, &local_y);
                NuVecAdd(&candidate_camera, &candidate_camera, &candidate->camera_point);
            } else {
                candidate_camera = candidate->camera_point;
            }

            if (sock->camera_rail_offset != 0.0f) {
                scratch.x = scratch.y = 0.0f;
                scratch.z = 1.0f;
                NuVecRotateX(&scratch, &scratch, candidate->camera_rotation.x);
                NuVecRotateY(&scratch, &scratch, candidate->camera_rotation.y);
                working_scale = sock->camera_rail_offset;
                candidate_camera.x += scratch.x * working_scale;
                candidate_camera.y += scratch.y * working_scale;
                candidate_camera.z += scratch.z * working_scale;
            }

            if (sock->lateral != NULL) {
                socksys_point_on_segment(&scratch, sock->lateral, candidate->segment,
                                         candidate->next_segment, candidate->fraction);
                local_right.x = 1.0f;
                local_right.y = local_right.z = 0.0f;
                NuVecRotateY(&local_right, &local_right, candidate->midpoint_rotation.y);
                displacement.x = scratch.x - candidate->rail_point.x;
                displacement.z = scratch.z - candidate->rail_point.z;
                side = local_right.x * displacement.x + local_right.z * displacement.z;
                magnitude = side;

                socksys_point_on_segment(&scratch, sock->a, candidate->segment,
                                         candidate->next_segment, candidate->fraction);
                displacement.x = scratch.x - candidate->rail_point.x;
                displacement.z = scratch.z - candidate->rail_point.z;
                half_width = NuFsqrt(displacement.x * displacement.x + displacement.z * displacement.z);
                socksys_point_on_segment(&scratch, sock->b, candidate->segment,
                                         candidate->next_segment, candidate->fraction);
                displacement.x = scratch.x - candidate->rail_point.x;
                displacement.z = scratch.z - candidate->rail_point.z;
                half_width += NuFsqrt(displacement.x * displacement.x + displacement.z * displacement.z);
                half_width *= 0.5f;
                if (half_width > 0.0f) {
                    lateral_ratio = working_scale * (magnitude / half_width);
                } else {
                    lateral_ratio = 0.0f;
                }
            } else {
                lateral_ratio = sock->camera_lateral_ratio;
            }

            if (lateral_ratio != 0.0f && (sock->flags & 0x80) == 0) {
                displacement.x = (average_camera_position.x - candidate->rail_point.x) * lateral_ratio;
                displacement.z = (average_camera_position.z - candidate->rail_point.z) * lateral_ratio;
                if (sock->left != NULL || sock->right != NULL) {
                    s32 have_limit;
                    magnitude = NuFsqrt(displacement.x * displacement.x + displacement.z * displacement.z);
                    local_right.x = 1.0f;
                    local_right.y = local_right.z = 0.0f;
                    NuVecRotateY(&local_right, &local_right, candidate->midpoint_rotation.y);
                    side = local_right.x * displacement.x + local_right.z * displacement.z;
                    have_limit = 0;
                    if (side < 0.0f) {
                        if (sock->left != NULL) {
                            socksys_point_on_segment(&scratch, sock->left, candidate->segment,
                                                     candidate->next_segment, candidate->fraction);
                            have_limit = 1;
                        }
                    } else if (sock->right != NULL) {
                        socksys_point_on_segment(&scratch, sock->right, candidate->segment,
                                                 candidate->next_segment, candidate->fraction);
                        have_limit = 1;
                    }
                    if (have_limit) {
                        limit_delta.x = scratch.x - candidate->camera_point.x;
                        limit_delta.z = scratch.z - candidate->camera_point.z;
                        half_width = NuFsqrt(limit_delta.x * limit_delta.x + limit_delta.z * limit_delta.z);
                        if (magnitude > half_width) {
                            working_scale = half_width / magnitude;
                            displacement.x *= working_scale;
                            displacement.z *= working_scale;
                        }
                    }
                }
                candidate_camera.x += displacement.x;
                candidate_camera.z += displacement.z;
            }

            if (sock->camera_vertical_ratio != 0.0f && (sock->flags & 0x80) == 0) {
                displacement.y = (average_camera_position.y - candidate->rail_point.y) * sock->camera_vertical_ratio;
                candidate_camera.y += displacement.y;
            }

            if ((sock->camera_arena_blend.x > 0.0f || sock->camera_arena_blend.y > 0.0f ||
                 sock->camera_arena_blend.z > 0.0f) &&
                (sock->camera_arena_offset.x != 0.0f || sock->camera_arena_offset.y != 0.0f ||
                 sock->camera_arena_offset.z != 0.0f)) {
                NuVecAdd(&scratch, &average_player_position, &sock->camera_arena_offset);
                if (1.0f > sock->camera_arena_blend.x) {
                    candidate_camera.x += (scratch.x - candidate_camera.x) * sock->camera_arena_blend.x;
                } else {
                    candidate_camera.x = scratch.x;
                }
                if (1.0f > sock->camera_arena_blend.y) {
                    candidate_camera.y += (scratch.y - candidate_camera.y) * sock->camera_arena_blend.y;
                } else {
                    candidate_camera.y = scratch.y;
                }
                if (1.0f > sock->camera_arena_blend.z) {
                    candidate_camera.z += (scratch.z - candidate_camera.z) * sock->camera_arena_blend.z;
                } else {
                    candidate_camera.z = scratch.z;
                }
                if ((sock->flags & 0x20) != 0) {
                    candidate_camera.y = socksys_enforce_y_limits(candidate_camera.y, candidate, sock_sys);
                }
            } else if (sock->camera_arena_offset.y != 0.0f) {
                s32 player;
                height_sum = 0.0f;
                for (player = 0; player < player_count; player++) {
                    height_sum += player_camera_positions[player].y;
                    height_sum += sock->camera_arena_offset.y;
                }
                candidate_camera.y = height_sum / (f32)player_count;
                if ((sock->flags & 0x20) != 0) {
                    candidate_camera.y = socksys_enforce_y_limits(candidate_camera.y, candidate, sock_sys);
                }
            }

            if (sock->camera_distance_to_target != 0.0f) {
                NuVecSub(&scratch, camera_target, &candidate_camera);
                NuVecNorm(&scratch, &scratch);
                candidate_camera.x = camera_target->x - scratch.x * sock->camera_distance_to_target;
                candidate_camera.y = camera_target->y - scratch.y * sock->camera_distance_to_target;
                candidate_camera.z = camera_target->z - scratch.z * sock->camera_distance_to_target;
            } else if (sock->camera_pullback_ratio != 0.0f) {
                candidate_camera.x += (camera_target->x - candidate_camera.x) * sock->camera_pullback_ratio;
                candidate_camera.y += (camera_target->y - candidate_camera.y) * sock->camera_pullback_ratio;
                candidate_camera.z += (camera_target->z - candidate_camera.z) * sock->camera_pullback_ratio;
            }

            if (!(sock->look_ratio_xz == 1.0f && sock->look_ratio_y == 1.0f && sock->look_ahead_segments == 0)) {
                if (sock->look != NULL) {
                    socksys_point_on_segment(&look_position, sock->look, candidate->segment,
                                             candidate->next_segment, candidate->fraction);
                } else {
                    s32 look_from;
                    s32 look_to;
                    s32 segments_ahead;
                    look_position.x = look_position.y = 0.0f;
                    look_position.z = NuVecDist(&candidate_camera, camera_target, NULL);
                    segments_ahead = socksys_segments_ahead(sock, candidate->segment, &look_from, &look_to);
                    if (segments_ahead != 0) {
                        u16 pitch = (u16)(s32)(sock->camera_rotations[look_from].x +
                                               socksys_rotation_delta(sock->camera_rotations[look_from].x,
                                                                      sock->camera_rotations[look_to].x) *
                                                   candidate->fraction);
                        u16 yaw = (u16)(s32)(sock->camera_rotations[look_from].y +
                                             socksys_rotation_delta(sock->camera_rotations[look_from].y,
                                                                    sock->camera_rotations[look_to].y) *
                                                 candidate->fraction);
                        NuVecRotateX(&look_position, &look_position, pitch);
                        NuVecRotateY(&look_position, &look_position, yaw - 0x1555);
                    } else {
                        NuVecRotateX(&look_position, &look_position, candidate->camera_rotation.x);
                        NuVecRotateY(&look_position, &look_position, candidate->camera_rotation.y);
                    }
                    NuVecAdd(&look_position, &look_position, &candidate_camera);
                }
                accumulated_target.x +=
                    look_position.x + (camera_target->x - look_position.x) * sock->look_ratio_xz;
                accumulated_target.y +=
                    look_position.y + (camera_target->y - look_position.y) * sock->look_ratio_y;
                accumulated_target.z +=
                    look_position.z + (camera_target->z - look_position.z) * sock->look_ratio_xz;
            } else {
                NuVecAdd(&accumulated_target, &accumulated_target, camera_target);
            }

            *overlap_blend += sock->overlap_blend_ratio;
            NuVecAdd(camera_position, camera_position, &candidate_camera);
            *position_seek += sock->camera_position_seek;
            *angle_seek += sock->camera_angle_seek;
            *camera_shake += sock->camera_shake;
            single_player_pullback += sock->single_player_pullback;
            two_player_pullback += sock->two_player_pullback;
            camera_height_above_ground += sock->camera_height_above_ground;
            if (extra_out != NULL) {
                extra_out->x += sock->extra_vec.x;
                extra_out->y += sock->extra_vec.y;
                extra_out->z += sock->extra_vec.z;
            }
            contributing_sockets++;
        }
    }

    if (contributing_sockets > 0) {
        working_scale = 1.0f / (f32)contributing_sockets;
        *overlap_blend *= working_scale;
        NuVecScale(camera_position, camera_position, working_scale);
        *position_seek *= working_scale;
        *angle_seek *= working_scale;
        *camera_shake *= working_scale;
        NuVecScale(camera_target, &accumulated_target, working_scale);
        single_player_pullback *= working_scale;
        two_player_pullback *= working_scale;
        camera_height_above_ground *= working_scale;
        if (extra_out != NULL) {
            extra_out->x *= working_scale;
            extra_out->y *= working_scale;
            extra_out->z *= working_scale;
        }
    }

    if (camera_height_above_ground > 0.0f) {
        height_sum = fn_8005A470(camera_position, -1, 0.0f, 5.0f);
        if (height_sum != 2000000.0f && camera_position->y < height_sum + camera_height_above_ground) {
            camera_position->y = height_sum + camera_height_above_ground;
        }
    }

    if (player_count == 1 && single_player_pullback != 0.0f) {
        working_scale = NuVecDist(camera_target, camera_position, &scratch);
        if (working_scale > 1.0f) {
            NuVecNorm(&scratch, &scratch);
            if (working_scale - single_player_pullback < 1.0f) {
                single_player_pullback = working_scale - 1.0f;
            }
            camera_position->x += scratch.x * single_player_pullback;
            camera_position->y += scratch.y * single_player_pullback;
            camera_position->z += scratch.z * single_player_pullback;
        }
    }

    if (player_count == 2 && two_player_pullback != 0.0f) {
        pair_offset = NuVecDist(&player_camera_positions[0], &player_camera_positions[1], NULL);
        pair_offset *= -two_player_pullback;
        working_scale = NuVecDist(camera_target, camera_position, &scratch);
        NuVecNorm(&scratch, &scratch);
        if (working_scale - pair_offset < 1.0f) {
            pair_offset = working_scale - 1.0f;
        }
        camera_position->x += scratch.x * pair_offset;
        camera_position->y += scratch.y * pair_offset;
        camera_position->z += scratch.z * pair_offset;
    }
    return 1;
}

#define ROW(matrix, row) ((NUVEC *)&(matrix)._##row##0)

extern void NuQuatToMtx(NUQUAT *q, NUMTX *m) asm("fn_8000B518");
extern void NuQuatHermiteInt(NUQUAT *out, NUQUAT *q0, NUQUAT *q1, NUQUAT *q2, NUQUAT *q3, float t) asm("fn_8000B8CC");
extern void NuQuatCubicInt(NUQUAT *out, NUQUAT *q0, NUQUAT *q1, NUQUAT *q2, NUQUAT *q3, float t) asm("fn_8000B5F4");
extern void NuQuatSlerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, float t) asm("fn_8000BAFC");
extern void NuQuatLerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, float t) asm("fn_8000BCB0");
extern float NuVecNorm_(NUVEC *out, NUVEC *v) asm("NuVecNorm");
extern void NuMtxToQuat(NUMTX *mtx, NUQUAT *quat) asm("NuMtxMulR");
extern void NuVecCross_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecCross");
extern void NuMtxSetIdentity_(NUMTX *m) asm("NuMtxSetIdentity");

void SockRotationMatrix(SOCKSYS *all, SOCKSPOT *spot, NUMTX *mtx, int step, int method) {
    SOCKFRAME *frames[4];
    int at[4];
    NUVEC side;
    NUVEC up;
    NUVEC dir;
    NUMTX mtxs[4];
    NUQUAT turns[4];
    NUQUAT turn;
    float widths[4];
    float heights[4];
    SOCK *rail;
    NUVEC *a;
    NUVEC *b;
    NUVEC *c;
    NUVEC *d;
    float width;
    float height;
    float ratio;
    float wide;
    float high;
    int frame;
    int first;
    int last;
    int i;

    NuMtxSetIdentity_(mtx);
    if (spot->rail != -1) {
        if (method == SOCK_CUBIC || method == SOCK_HERMITE) {
            first = 0;
            last = 3;
        } else {
            first = 1;
            last = 2;
        }
        rail = &all->rails[spot->rail];
        frame = spot->frame;

        at[1] = frame;
        at[1] -= frame % step;
        at[2] = at[1] + step;
        at[3] = at[2] + step;
        at[0] = at[1] - step;
        if (at[0] < 0) {
            at[0] = 0;
        }
        if (at[2] > rail->count) {
            at[2] = rail->count;
        }
        if (at[3] > rail->count) {
            at[3] = rail->count;
        }
        for (i = first; i <= last; i++) {
            frames[i] = &rail->frames[at[i]];
        }

        for (i = first; i <= last; i++) {
            NuMtxSetIdentity_(&mtxs[i]);
            a = KEY(rail->a, at[i]);
            b = KEY(rail->b, at[i]);
            c = KEY(rail->c, at[i]);
            d = KEY(rail->d, at[i]);
            side.x = (b->x - a->x) + (c->x - d->x);
            side.y = (b->y - a->y) + (c->y - d->y);
            side.z = (b->z - a->z) + (c->z - d->z);
            up.x = (b->x - c->x) + (a->x - d->x);
            up.y = (b->y - c->y) + (a->y - d->y);
            up.z = (b->z - c->z) + (a->z - d->z);
            widths[i] = NuVecMag_(&side);
            heights[i] = NuVecMag_(&up);
            NuVecNorm_(&side, &side);
            NuVecNorm_(&up, &up);
            NuVecCross_(&dir, &side, &up);
            NuVecNorm_(&dir, &dir);
            NuVecCross_(&up, &dir, &side);
            NuVecNorm_(&up, &up);
            *ROW(mtxs[i], 0) = side;
            *ROW(mtxs[i], 1) = up;
            *ROW(mtxs[i], 2) = dir;
            NuMtxToQuat(&mtxs[i], &turns[i]);
        }

        a = KEY(rail->a, 0);
        b = KEY(rail->b, 0);
        c = KEY(rail->c, 0);
        d = KEY(rail->d, 0);
        side.x = (b->x - a->x) + (c->x - d->x);
        side.y = (b->y - a->y) + (c->y - d->y);
        side.z = (b->z - a->z) + (c->z - d->z);
        up.x = (b->x - c->x) + (a->x - d->x);
        up.y = (b->y - c->y) + (a->y - d->y);
        up.z = (b->z - c->z) + (a->z - d->z);
        width = NuVecMag_(&side);
        height = NuVecMag_(&up);
        ratio = spot->part;
        ratio += frame % step;
        ratio /= step;

        if (rail->flags & SOCK_CAM_SCALE_LATERAL) {
            wide = (widths[1] / width) * (1.0f - ratio) + (widths[2] / width) * ratio;
            if (wide <= 1.0f) {
                rail->lateral_ratio_x = rail->cam_lateral_ratio * wide;
            } else {
                rail->lateral_ratio_x = rail->cam_lateral_ratio + (1.0f - rail->cam_lateral_ratio) * (1.0f - 1.0f / wide);
            }
            high = (heights[1] / height) * (1.0f - ratio) + (heights[2] / height) * ratio;
            if (high <= 1.0f) {
                rail->lateral_ratio_y = rail->cam_lateral_ratio * high;
            } else {
                rail->lateral_ratio_y = rail->cam_lateral_ratio + (1.0f - rail->cam_lateral_ratio) * (1.0f - 1.0f / high);
            }
            if (wide > 1.0f) {
                rail->look_ratio = rail->cam_look_ratio / wide;
            }
            if (high > 1.0f) {
                rail->look_ratio_y = rail->cam_look_ratio_y / high;
            }
        } else {
            rail->lateral_ratio_x = rail->lateral_ratio_y = rail->cam_lateral_ratio;
        }
        if (method == SOCK_BLEND_AXES) {
            mtx->_00 = mtxs[1]._00 + ratio * (mtxs[2]._00 - mtxs[1]._00);
            mtx->_01 = mtxs[1]._01 + ratio * (mtxs[2]._01 - mtxs[1]._01);
            mtx->_02 = mtxs[1]._02 + ratio * (mtxs[2]._02 - mtxs[1]._02);
            mtx->_10 = mtxs[1]._10 + ratio * (mtxs[2]._10 - mtxs[1]._10);
            mtx->_11 = mtxs[1]._11 + ratio * (mtxs[2]._11 - mtxs[1]._11);
            mtx->_12 = mtxs[1]._12 + ratio * (mtxs[2]._12 - mtxs[1]._12);
            mtx->_20 = mtxs[1]._20 + ratio * (mtxs[2]._20 - mtxs[1]._20);
            mtx->_21 = mtxs[1]._21 + ratio * (mtxs[2]._21 - mtxs[1]._21);
            mtx->_22 = mtxs[1]._22 + ratio * (mtxs[2]._22 - mtxs[1]._22);
            NuVecNorm_(ROW(*mtx, 0), ROW(*mtx, 0));
            NuVecNorm_(ROW(*mtx, 1), ROW(*mtx, 1));
            NuVecNorm_(ROW(*mtx, 2), ROW(*mtx, 2));
        } else if (method == SOCK_LERP) {
            NuQuatLerp(&turn, &turns[1], &turns[2], ratio);
            NuQuatToMtx(&turn, mtx);
        } else if (method == SOCK_SLERP) {
            NuQuatSlerp(&turn, &turns[1], &turns[2], ratio);
            NuQuatToMtx(&turn, mtx);
        } else if (method == SOCK_CUBIC) {
            NuQuatCubicInt(&turn, &turns[0], &turns[1], &turns[2], &turns[3], ratio);
            NuQuatToMtx(&turn, mtx);
        } else if (method == SOCK_HERMITE) {
            NuQuatHermiteInt(&turn, &turns[0], &turns[1], &turns[2], &turns[3], ratio);
            NuQuatToMtx(&turn, mtx);
        } else {
            *mtx = mtxs[1];
        }
    }
}

f32 MidDistanceFromSockStart(s32 *arg0, void *arg1) {
    u8 temp_r0;
    void *temp_r9;

    if (arg0 != NULL) {
        temp_r0 = (*(u8 *)((s8 *)(arg1) + (1)));
        if ((s8) temp_r0 != -1) {
            temp_r9 = (*(s32 *)((s8 *)((((s8) temp_r0 * 0x104) + *arg0)) + (0x30))) + ((*(s16 *)((s8 *)(arg1) + (2))) << 7);
            return ((*(f32 *)((s8 *)(temp_r9) + (0x78))) * (*(f32 *)((s8 *)(arg1) + (4)))) + (*(f32 *)((s8 *)(temp_r9) + (0x7C)));
        }
    }
    return 0.0f;
}

void fn_8009CB88(s32 *arg0, s32 arg1) {
    void *temp_r9;

    if ((arg0 != NULL) && (arg1 >= 0) && (arg1 <= 0x1F)) {
        temp_r9 = (arg1 * 0x104) + *arg0;
        (*(u16 *)((s8 *)(temp_r9) + (0x64))) = (u16) ((*(u16 *)((s8 *)(temp_r9) + (0x64))) & 0xFDFF);
    }
}

void fn_8009CBC4(s32 *arg0, s32 arg1) {
    void *temp_r9;

    if ((arg0 != NULL) && (arg1 >= 0) && (arg1 <= 0x1F)) {
        temp_r9 = (arg1 * 0x104) + *arg0;
        (*(u16 *)((s8 *)(temp_r9) + (0x64))) = (u16) ((*(u16 *)((s8 *)(temp_r9) + (0x64))) | 0x200);
    }
}

extern f32 fn_800215F0(void *);
