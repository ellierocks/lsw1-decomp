#include "types.h"
#include "numath/VuMath.h"

#include "game/levels.h"

#include "numath/numath.h"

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

extern void* memset();

s32 memset(s32, s32, s32);

s32 NuStrICmp(s32, s32);

extern f32 lbl_8019E4F4[];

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
    u8 pad04[0x10];
    struct nugspline_s *midpoint;
    u8 pad18[0x14];
    u16 segment_count;
    u8 pad2e;
    u8 flag2f;
    struct socksys_segment_s *segments;
    struct socksys_rotation_s *camera_rotations;
    struct socksys_rotation_s *midpoint_rotations;
    u8 pad3c[0xd8 - 0x3c];
    u32 overlapExclusionMask[1];
    u8 padDC[0x104 - 0xdc];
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

extern struct nuvec_s lbl_802C4EDC;

extern struct nuvec_s lbl_802C4EE8;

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

extern f32 lbl_8019E178[];

extern s32 lbl_80408E3C;

extern struct socksys_position_s *lbl_8040AF4C;

extern s32 lbl_8040AF50;

struct socksys_pair_s {
    s32 a;
    s32 b;
};

extern struct socksys_pair_s lbl_8040AF44;

f32 BestSockPosition(struct socksys_rails_s *system, struct nuvec_s *pos,
                struct socksys_position_s *entry, s32 rail, s32 segment);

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

void ComplexSockPosition(struct socksys_rails_s *system, struct nuvec_s *pos, s32 rail, s32 segment, struct socksys_position_s *out);

void MoveSockPosition(struct socksys_rails_s *system, const struct socksys_position_s *source, f32 distance, struct socksys_position_s *position);

void SetSockPostion(struct socksys_rails_s *system, struct socksys_position_s *position, s32 rail_id, s32 segment, f32 fraction);

void SetSockBit(s32 arg0, s32 arg1);

s32 SockBitSet(const struct socksys_rail_s *rail, s32 index);

f32 MidDistanceFromSockStart(s32 *arg0, void *arg1);

void fn_8009CB88(s32 *arg0, s32 arg1);

void fn_8009CBC4(s32 *arg0, s32 arg1);

void fn_8009CC00(s32 argc, char **argv);

/* Retail .rodata 0x8019E544..0x8019E5A8 (stripped/unmatched pool). */
static const u32 unk_8019E544[25] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100, 0, 0x73747566, 0x665C7073, 0x325F6269, 0x74732E67,
    0x73630000,
};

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

void fn_8009CC00(s32 argc, char **argv) {
    volatile s32 end;
    s32 count;
    char **args;
    f32 a;
    f32 b;

    fn_800055EC(lbl_80408E58);
    fn_80038628(0x4000, &lbl_8040AF54, &lbl_8040AF58, 0);
    lbl_80408F68 = lbl_8040AF54;
    lbl_80408F8C = lbl_8040AF54 + lbl_8040AF58;
    InitGame();
    lbl_80407E08 = 1;
    lbl_804093AC = -1;
    count = argc - 1;
    args = argv + 1;
    for (; count > 0; args++, count--) {
        fn_8011A83C(&count, &args);
    }
    lbl_80408E68 = 0;
    end = lbl_80408F8C;
    NuInitHardware(&lbl_80408F68, (s32 *)&end, 10, lbl_803D9A58, 11, lbl_803D9A58 + 0x5C, 0);
    lbl_8040AF5C = NuCameraCreate();
    InitPanel();
    InitPauseRender();
    InitCutSceneSystem();
    /* Keep the three stores ahead of the final constant load. */
    do {
        DestroyCutScenes(lbl_80409410);
        do {
            if (fn_80027348() == 0) {
                a = 0.02f;
                b = 5.0e+01f;
            } else {
                a = 0.016666668f;
                b = 6.0e+01f;
            }
            lbl_80408E9C = a;
        } while (0);
        lbl_80408EA0 = b;
    } while (0);
    lbl_80408E98 = a;
    lbl_8040835C = 1.1f;
}

extern f32 fn_800215F0(void *);

/* Stripped ngclego.c strings (0x8019E5BC..0x8019E608; nothing references them). */
static const char unk_8019E5BC[] = "ngc_obj/../ngclego.c";
static const char unk_8019E5D4[] = "Function not implemented.";
static const char unk_8019E5F0[24] = "Func not implemented\n";
