#include "types.h"

#include "game/levels.h"

#include "numath/numath.h"

#include "lsw/aiscript.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nuhgobjanim.h"
#include "lsw/numath.h"
#include "lsw/nutexanm.h"
#include "lsw/world.h"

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

extern u32 NuRandInt(void);

struct socksys_anim_s {
    f32 time;
    u8 unknown04[0x42];
    s16 index;
};

extern f32 fn_8000C038(void);

extern f32 fn_800215F0(void*);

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

void ComplexSockPosition(struct socksys_rails_s *system, struct nuvec_s *pos, s32 rail, s32 segment, struct socksys_position_s *out);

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
f32 AnimDuration(s32 character, s32 anim, f32 start, f32 end, s32 subtract_blend) {
    f32 duration;
    struct socksys_model_s *model;

    if (character < 0 || character >= lbl_80408DF0->character_count)
        return 0.0f;
    if (anim < 0 || anim >= lbl_80408DF0->anim_capacity)
        return 0.0f;
    if (lbl_80408DF0->ids[character] == -1)
        return 0.0f;

    model = &lbl_80408DF0->models[lbl_80408DF0->ids[character]];
    if (model->anim_data[anim] == NULL)
        return 0.0f;

    duration = fn_800215F0(model->anim_data[anim]);
    if (start >= 1.0f && start < duration) {
        if (end >= 1.0f && end < duration && end > start) {
            duration = end - start;
        } else {
            duration -= start;
        }
    } else if (end >= 1.0f && end < duration && end > start) {
        duration = end - 1.0f;
    } else {
        duration -= 1.0f;
    }

    duration *= (1.0f / (model->anims[anim]->playback_rate / 3.0e+01f)) * 0.033333335f;
    lbl_8040AF3C = model->anims[anim]->blend_out_time;
    if (subtract_blend != 0) {
        duration -= lbl_8040AF3C;
    }
    return duration;
}

extern f32 fn_800215F0(void *);

#define MASK_LAYERS 32
#define HAS_BSA(character, animation)                                                                                             \
    ((animation) >= 0 && (animation) < apicharsys->animation_count && (character)->bsa_anims[animation])
#define HAS_ANI(character, animation)                                                                                             \
    ((animation) >= 0 && (animation) < apicharsys->animation_count && (character)->anims[animation])

extern void NuHGobjEval(NUHGOBJ *obj, int n, NUJOINTANIM *joints, NUMTX *matrices);
extern void NuHGobjEvalAnim2(NUHGOBJ *obj, NUANIMDATA2 *anim, float frame, int n, NUJOINTANIM *joints, NUMTX *matrices);
extern APICHARACTERSYS *apicharsys asm("lbl_80408DF0");
extern void NuHGobjEvalAnimBlend2(NUHGOBJ *obj, NUANIMDATA2 *anim, float frame, NUANIMDATA2 *second, float frame2,
    float blend, int n, NUJOINTANIM *joints, NUMTX *matrices);
extern DEFORMERWEIGHTSARRAY **NuHGobjEvalDwa2(int n, short *layers, NUANIMDATA2 *anim, float frame);
extern DEFORMERWEIGHTSARRAY **NuHGobjEvalDwaBlend2(int n, short *layers, NUANIMDATA2 *anim, float frame,
    NUANIMDATA2 *second, float frame2, float blend);
extern void NuHGobjPOIMtx(NUHGOBJ *obj, unsigned char id, NUMTX *world, NUMTX *joints, NUMTX *out) asm("fn_8002B49C");

static inline void StoreLocatorCoordinates_(CHARACTERMODEL_s *character, void *world, void *joints, NUVEC *positions,
    NUMTX *matrices) {
    NUMTX matrix;
    int i;

    if (positions || matrices) {
        for (i = 0; i < 16; i++) {
            if (character->points[i]) {
                NuHGobjPOIMtx(character->hgobj, i, world, joints, &matrix);
                if (positions) {
                    positions[i] = *(NUVEC *)&matrix._30;
                }
                if (matrices) {
                    matrices[i] = matrix;
                }
            }
        }
    }
}

static inline int MakeLayerList_(CHARACTERMODEL_s *character, short *list, int mask) {
    int count;
    int bit;
    int i;

    if (character == 0) {
        return 0;
    }
    count = 0;
    bit = 1;
    for (i = 0; i < MASK_LAYERS && character->hgobj->num_layers > i; i++) {
        if (mask & bit) {
            *list++ = i;
            count++;
        }
        bit <<= 1;
    }
    return count;
}

void EvalModelAnim(CHARACTERMODEL_s *character, ANIMPACKET_s *packet, void *matrix, void *joints, void **blend,
                  NUVEC *places, NUMTX *matrices, int mask) {
    short layers[32];
    int count;

    count = MakeLayerList_(character, layers, mask);
    if (count >= 1) {
        if (blend) {
            if (packet->blend && HAS_BSA(character, packet->from) && HAS_BSA(character, packet->to)) {
                *blend = NuHGobjEvalDwaBlend2(count, layers, character->bsa_anims[packet->from], packet->from_time,
                    character->bsa_anims[packet->to], packet->to_time, packet->passed / packet->length);
            } else if (packet->blend && HAS_BSA(character, packet->to)) {
                *blend = NuHGobjEvalDwa2(count, layers, character->bsa_anims[packet->to], packet->to_time);
            } else if (packet->blend && HAS_BSA(character, packet->from)) {
                *blend = NuHGobjEvalDwa2(count, layers, character->bsa_anims[packet->from], packet->from_time);
            } else if (!packet->blend && HAS_BSA(character, packet->playing)) {
                *blend = NuHGobjEvalDwa2(count, layers, character->bsa_anims[packet->playing], packet->time);
            } else {
                *blend = 0;
            }
        }
        if (packet->blend && HAS_ANI(character, packet->from) && HAS_ANI(character, packet->to)) {
            NuHGobjEvalAnimBlend2(character->hgobj, character->anims[packet->from], packet->from_time,
                character->anims[packet->to], packet->to_time, packet->passed / packet->length, 0, 0, joints);
        } else if (packet->blend && HAS_ANI(character, packet->to)) {
            NuHGobjEvalAnim2(character->hgobj, character->anims[packet->to], packet->to_time, 0, 0, joints);
        } else if (packet->blend && HAS_ANI(character, packet->from)) {
            NuHGobjEvalAnim2(character->hgobj, character->anims[packet->from], packet->from_time, 0, 0, joints);
        } else if (!packet->blend && HAS_ANI(character, packet->playing)) {
            NuHGobjEvalAnim2(character->hgobj, character->anims[packet->playing], packet->time, 0, 0, joints);
        } else {
            NuHGobjEval(character->hgobj, 0, 0, joints);
        }
        StoreLocatorCoordinates_(character, matrix, joints, places, matrices);
    }
}

f32 UpdateAnimTimer(struct socksys_model_full_s *model, struct socksys_b_s *state, s32 anim_idx,
                f32 time, f32 dt, f32 speed, f32 rev_scale,
                s32 set_flags, u8 *reverse, s32 allow_reverse)
{
    struct socksys_anim_rec_full_s *anim;
    f32 rate;
    f32 duration;
    s32 looped = 0;

    anim = model->anims[anim_idx];
    rate = anim->playback_rate;
    if (anim->ref_speed > 0.0f) {
        f32 max_rate = anim->max_rate;
        rate *= speed / anim->ref_speed;
        if (rate < 0.0f) {
            if (max_rate < 0.0f && rate < max_rate) {
                rate = max_rate;
            }
        } else {
            if (max_rate > 0.0f && rate > max_rate) {
                rate = max_rate;
            }
        }
    }

    rate *= (*reverse != 0) ? -(dt * rev_scale) / 30.0f : dt / 30.0f;
    time += rate;
    duration = fn_800215F0(model->anim_data[anim_idx]);

    if (rate < 0.0f) {
        if (set_flags != 0) {
            state->b3c |= 8;
        }
        if (time < 1.0f) {
            if (model->anims[anim_idx]->flags & 2) {
                if (duration > 1.0f) {
                    do {
                        time += duration - 1.0f;
                    } while (time < 1.0f);
                } else {
                    time = 1.0f;
                }
                if (set_flags != 0) {
                    state->b3c |= 2;
                }
                looped = 1;
            } else {
                time = 1.0f;
                if (set_flags != 0) {
                    state->b3c |= 1;
                }
            }
        }
    } else if (time > duration) {
        if (model->anims[anim_idx]->flags & 2) {
            if (duration > 1.0f) {
                do {
                    time -= duration - 1.0f;
                } while (time > duration);
            } else {
                time = 1.0f;
            }
            if (set_flags != 0) {
                state->b3c |= 2;
            }
            looped = 1;
        } else {
            time = duration;
            if (set_flags != 0) {
                state->b3c |= 1;
            }
        }
    }

    if (looped != 0) {
        if (*reverse != 0) {
            if (allow_reverse == 0) {
                *reverse = 0;
            }
        } else if (allow_reverse != 0 && (model->anims[anim_idx]->flags & 0x80)) {
            *reverse = 1;
        }
    }

    return time;
}

#define START(animation, time, back)                                                                                              \
    if (reverse && character->anims[animation] && (character->animations[animation]->flags & ANIMLIST_CAN_PLAY_BACKWARDS)) {      \
        back = 1;                                                                                                                 \
        time = NuAnimEndFrame(character->anims[animation]);                                                                  \
    } else {                                                                                                                      \
        back = 0;                                                                                                                 \
        time = 1.0f;                                                                                                              \
    }

extern float UpdateAnimTimer_(CHARACTERMODEL_s *character, ANIMPACKET_s *packet, short animation, float time,
    float frame, float speed, int store, char *back, int reverse, float scale) asm("UpdateAnimTimer");
extern float NuAnimEndFrame(void *anim) asm("fn_800215F0");
extern int AnimBlendMode asm("lbl_80408DE4");

static inline void ResetAnimPacket_(ANIMPACKET_s *packet, int animation) {
    if (packet) {
        packet->animation = animation;
        packet->last_animation = animation;
        packet->playing = animation;
        packet->last_time = 1.0f;
        packet->to_time = 1.0f;
        packet->time = 1.0f;
        packet->blend = 0;
        packet->flags = ANIMPACKET_BEGUN;
        packet->overlay = -1;
        packet->backwards = 0;
        packet->from_backwards = 0;
        packet->to_backwards = 0;
    }
}

void UpdateAnimPacket(CHARACTERMODEL_s *character, ANIMPACKET_s *packet, float frame, float speed, float elapsed,
    float scale) {
    int reverse = 0;
    int back = 0;
    int kept = 0;
    int hold;
    int again;
    float time;

    if (speed < 0.0f) {
        reverse = 1;
        speed = -speed;
    }
    if (character == 0 || packet == 0) {
        return;
    }
    hold = packet->flags & ANIMPACKET_HOLD;
    again = packet->flags & ANIMPACKET_BLEND_AGAIN;
    packet->flags = 0;

    if (packet->blend) {
        packet->last_time = packet->to_time;
    } else {
        packet->last_time = packet->time;
    }
    if (frame == 0.0f) {
        packet->flags |= ANIMPACKET_PAUSED;
        return;
    }
    if (packet->overlay == -1) {

        if (packet->blend) {
            if (packet->animation != -1 && packet->animation != packet->to && character->anims[packet->animation]
                && character->animations[packet->animation]->blend_in == 0.0f) {
                packet->playing = packet->animation;
                START(packet->animation, packet->time, packet->backwards)
                packet->blend = 0;
                packet->last_time = packet->time;
                packet->flags |= ANIMPACKET_BEGUN;
            } else {

                packet->passed += elapsed;
                if (packet->passed >= packet->length) {
                    packet->blend = 0;
                    packet->playing = packet->to;
                    packet->time = packet->to_time;
                    packet->backwards = packet->to_backwards;
                    packet->flags |= ANIMPACKET_BLENDED;
                } else if (AnimBlendMode == 1 && packet->animation != packet->to && character->anims[packet->animation]) {
                    if (packet->passed < packet->length * 0.5f) {
                        kept = 1;
                        packet->last_animation = packet->from;
                        back = packet->from_backwards;
                    } else {
                        kept = 1;
                        packet->last_animation = packet->to;
                        back = packet->to_backwards;
                        packet->from_time = packet->to_time;
                    }
                    goto change;
                }
            }
        } else if (packet->animation != packet->last_animation) {

        change:
            if (packet->last_animation != -1 && packet->animation != -1 && character->anims[packet->last_animation]
                && character->anims[packet->animation] && character->animations[packet->last_animation]->blend_out >
                elapsed
                && character->animations[packet->animation]->blend_in > elapsed) {
                packet->blend = 1;
                packet->from = packet->last_animation;
                packet->from_backwards = back;
                packet->to = packet->animation;
                if (!kept) {
                    packet->from_time = packet->time;
                }
                packet->from_backwards = packet->backwards;

                if ((character->animations[packet->from]->flags & ANIMLIST_CYCLE)
                    && (character->animations[packet->to]->flags & ANIMLIST_CYCLE)
                    && character->animations[packet->from]->fps == character->animations[packet->to]->fps
                    && NuAnimEndFrame(character->anims[packet->from]) == NuAnimEndFrame(character->anims[packet->to])) {
                    packet->to_time = packet->from_time;
                    if (reverse && character->anims[packet->to]
                        && (character->animations[packet->to]->flags & ANIMLIST_CAN_PLAY_BACKWARDS)) {
                        packet->to_backwards = 1;
                    } else {
                        packet->to_backwards = 0;
                    }
                } else {
                    START(packet->to, packet->to_time, packet->to_backwards)
                }
                packet->passed = 0.0f;

                packet->length = character->animations[packet->to]->blend_in;
                if (character->animations[packet->from]->blend_out < packet->length) {
                    packet->length = character->animations[packet->from]->blend_out;
                }
            } else {
                packet->playing = packet->animation;
                START(packet->animation, packet->time, packet->backwards)
                packet->blend = 0;
                packet->last_time = packet->time;
            }
            packet->flags |= ANIMPACKET_BEGUN;
        } else if (again && packet->animation == packet->playing && character->anims[packet->animation]
            && character->animations[packet->animation]->blend_in > 0.0f && character->animations[packet->animation]->blend_out > 0.0f) {
            goto change;
        } else {
            packet->playing = packet->animation;
            packet->blend = 0;
        }
    }

    if (packet->overlay != -1) {
        if (character->anims[packet->animation] && character->anims[packet->overlay]) {
            time = UpdateAnimTimer_(character, packet, packet->animation, packet->from_time, frame, speed, 0,
                                           &packet->from_backwards, reverse, scale);
            packet->from_time = time;
            packet->to_time = UpdateAnimTimer_(character, packet, packet->overlay, packet->to_time, frame, speed, 1,
                                           &packet->to_backwards, reverse, scale);
        }
    } else if (packet->blend) {
        if (character->anims[packet->from] && character->anims[packet->to]) {
            time = UpdateAnimTimer_(character, packet, packet->from, packet->from_time, frame, speed, 0,
                                           &packet->from_backwards, reverse, scale);
            packet->from_time = time;
            packet->to_time = UpdateAnimTimer_(character, packet, packet->to, packet->to_time, frame, speed, 1,
                                           &packet->to_backwards, reverse, scale);
        }
    } else if (character->anims[packet->playing]) {
        if (hold) {
            frame = 0.0f;
        }
        packet->time = UpdateAnimTimer_(character, packet, packet->playing, packet->time, frame, speed, 1,
                                           &packet->backwards, reverse, scale);
    } else {
        ResetAnimPacket_(packet, -1);
    }
}

void fn_80093D84(void *destination, void *motion, void *position, void *unused,
                 void *translation, f32 unused_time, s32 include_y)
{
    struct numtx_s *out = destination;
    struct socksys_motion_s *state = motion;
    struct nuvec_s *pos = position;
    struct nuvec_s *base = translation;
    struct nuvec_s offset;
    s16 index;

    if (state->last_time > state->time) {
        state->last_position = *pos;
    }
    state->motion.x = pos->x - state->last_position.x;
    state->motion.y = include_y ? pos->y - state->last_position.y : 0.0f;
    state->motion.z = pos->z - state->last_position.z;
    NuVecMtxRotate(&state->motion, &state->motion, &state->basis);
    if (!include_y) {
        state->motion.y = 0.0f;
    }
    state->last_position = *pos;
    index = state->anim;
    state->last_time = state->time;
    if (index != -1) {
        struct socksys_offset_anims_s *animations = state->animations;
        f32 x;
        offset.x = animations->anims[index]->offset.x;
        x = base->x + offset.x;
        offset.z = animations->anims[index]->offset.z;
        out->_30 = x;
        out->_32 = base->z + offset.z;
        if (!include_y) {
            goto horizontal;
        }
        offset.y = state->animations->anims[state->anim]->offset.y;
        out->_31 = base->y + offset.y;
    } else {
        out->_30 = base->x;
        if (include_y) {
            out->_31 = base->y;
        }
        out->_32 = base->z;
    }
    if (include_y && state->motion.y == 0.0f) {
        state->motion.y = 1.0e-11f;
        return;
    }
horizontal:
    if (state->motion.x == 0.0f && state->motion.z == 0.0f) {
        state->motion.x = 1.0e-11f;
    }
}

static const float no_root_time = FLT_MAX;

extern void NuVecLerp(NUVEC *out, NUVEC *a, NUVEC *b, float t) asm("fn_8000CE8C");
extern void NuVecMtxRotate_(NUVEC *out, NUVEC *v, NUMTX *m) asm("NuVecMtxRotate");
extern void NuMtxTranslate_(NUMTX *m, NUVEC *t) asm("NuMtxTranslate");
extern NUVEC nuvec_zero asm("lbl_801B0ECC");

void BlendRootFn(NUMTX *mtx, void *data, NUVEC *a, NUVEC *b, NUVEC *offset, float t) {
    APIOBJECT_s *object = data;
    NUVEC start[2];
    NUVEC move[2];
    NUVEC pos[2];
    NUVEC middle;

    if (object->model->animations[object->anim.from]->flags & ANIMLIST_TRANSLATE) {
        if (object->last_root_time > object->anim.from_time
            || object->model->animations[object->anim.from] != object->last_root_anim) {
            object->last_root = *a;
            object->last_root_anim = object->model->animations[object->anim.from];
        }
        move[0].x = a->x - object->last_root.x;
        if (object->model->animations[object->anim.from]->flags & ANIMLIST_TRANSLATE_Y) {
            move[0].y = a->y - object->last_root.y;
        } else {
            move[0].y = 0.0f;
        }
        move[0].z = a->z - object->last_root.z;
        object->last_root = *a;
        pos[0].x = 0.0f;
        if (object->model->animations[object->anim.from]->flags & ANIMLIST_TRANSLATE_Y) {
            pos[0].y = 0.0f;
        } else {
            pos[0].y = a->y;
        }
        pos[0].z = 0.0f;
        object->last_root_time = object->anim.from_time;
    } else {
        move[0] = nuvec_zero;
        pos[0] = *a;
        object->last_root_time = no_root_time;
    }
    start[0].x = object->model->animations[object->anim.from]->root.x;
    start[0].y = object->model->animations[object->anim.from]->root.y;
    start[0].z = object->model->animations[object->anim.from]->root.z;

    if (object->model->animations[object->anim.to]->flags & ANIMLIST_TRANSLATE) {
        if (object->last_root_to_time > object->anim.to_time
            || object->model->animations[object->anim.to] != object->last_root_to_anim) {
            object->last_root_to = *b;
            object->last_root_to_anim = object->model->animations[object->anim.to];
        }
        move[1].x = b->x - object->last_root_to.x;
        if (object->model->animations[object->anim.to]->flags & ANIMLIST_TRANSLATE_Y) {
            move[1].y = b->y - object->last_root_to.y;
        } else {
            move[1].y = 0.0f;
        }
        move[1].z = b->z - object->last_root_to.z;
        object->last_root_to = *b;
        pos[1].x = 0.0f;
        if (object->model->animations[object->anim.to]->flags & ANIMLIST_TRANSLATE_Y) {
            pos[1].y = 0.0f;
        } else {
            pos[1].y = b->y;
        }
        pos[1].z = 0.0f;
        object->last_root_to_time = object->anim.to_time;
    } else {
        move[1] = nuvec_zero;
        pos[1] = *b;
        object->last_root_to_time = no_root_time;
    }
    start[1].x = object->model->animations[object->anim.to]->root.x;
    start[1].y = object->model->animations[object->anim.to]->root.y;
    start[1].z = object->model->animations[object->anim.to]->root.z;

    NuVecLerp((NUVEC *)&mtx->_30, &pos[1], &pos[0], t);
    NuVecLerp(&middle, &start[1], &start[0], t);
    offset->x += middle.x;
    offset->y += middle.y;
    offset->z += middle.z;
    NuMtxTranslate_(mtx, offset);

    NuVecMtxRotate_(&move[0], &move[0], &object->matrix);
    if (!(object->model->animations[object->anim.from]->flags & ANIMLIST_TRANSLATE_Y)) {
        move[0].y = 0.0f;
    }
    NuVecMtxRotate_(&move[1], &move[1], &object->matrix);
    if (!(object->model->animations[object->anim.to]->flags & ANIMLIST_TRANSLATE_Y)) {
        move[1].y = 0.0f;
    }
    NuVecLerp(&object->root_move, &move[1], &move[0], t);

    if (((object->model->animations[object->anim.from]->flags & ANIMLIST_TRANSLATE_Y) ||
        (object->model->animations[object->anim.to]->flags & ANIMLIST_TRANSLATE_Y))
        && object->root_move.y == 0.0f) {
        object->root_move.y = 1e-11f;
    } else if (object->root_move.x == 0.0f && object->root_move.y == 0.0f && object->root_move.z == 0.0f) {
        object->root_move.x = 1e-11f;
    }
}

#define MOVES_ROOT(character, animation) ((character)->animations[animation]->flags & (ANIMLIST_TRANSLATE | ANIMLIST_TRANSLATE_Y))
#define PLAY(animation, time)                                                                                                     \
    if (character->animations[animation]->flags & ANIMLIST_TRANSLATE) {                                                           \
        NuHGobjEvalAnim2Root(character->hgobj, character->anims[animation], time, joint_count, joint_anims, joints,               \
                     character->animations[animation]->flags & ANIMLIST_TRANSLATE_Y ? RootFnY : RootFn, object);                  \
    } else {                                                                                                                      \
        NuHGobjEvalAnim2(character->hgobj, character->anims[animation], time, joint_count, joint_anims, joints);                  \
    }

extern int drawcharactermodel_keepmergeaction asm("lbl_80408E04");
extern int drawcharactermodel_restpose asm("lbl_80408E00");
extern int drawcharactermodel_noani asm("lbl_80408DFC");
extern int drawcharactermodel_nobsa asm("lbl_80408DF8");
extern NUHGOBJ *root_hgobj asm("lbl_8040AF40");
extern unsigned char root_num_joints asm("lbl_80408E08");
extern int nurndr_forced_lod asm("lbl_80407D6C");
extern void NuRndrEndReflectionRender(void) asm("fn_8001AF70");
extern int NuHGobjRndrMtxDwa(NUHGOBJ *obj, NUMTX *place, int n, short *layers, NUMTX *matrices, void **blend,
    int always) asm("fn_80024F68");
extern void NuRndrStartReflectionRender(int visible) asm("fn_8001AF60");
extern void AddAnimEffects(CHARACTERMODEL_s *character, CHARACTERDATA *data, ANIMPACKET_s *packet, NUMTX *matrices,
    APIOBJECT_s *object, ANIMEFFECT_s *entry, int skip, float time, ANIMEFFECTFOOTPRINT *hit,
    APIDEBRISSYS *effects) asm("fn_800913BC");
extern void RootFn(NUMTX *matrix, void *data, NUVEC *position, NUVEC *unused, NUVEC *pos,
    float blend) asm("fn_80095B58");
extern void RootFnY(NUMTX *matrix, void *data, NUVEC *position, NUVEC *unused, NUVEC *pos,
    float blend) asm("fn_80095B7C");
extern void NuHGobjEvalAnim2Root(NUHGOBJ *obj, NUANIMDATA2 *anim, float frame, int n, NUJOINTANIM *joints,
    NUMTX *matrices, ROOTMOVEDFN *root_moved, void *data);
extern void BlendRootFn(NUMTX *mtx, void *data, NUVEC *a, NUVEC *b, NUVEC *offset, float t);
extern void NuHGobjEvalAnimBlend2Root(NUHGOBJ *obj, NUANIMDATA2 *anim, float frame, NUANIMDATA2 *second, float frame2,
    float blend, int n, NUJOINTANIM *joints, NUMTX *matrices, ROOTMOVEDFN *root_moved, void *data);
extern int NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, float farclip,
    int vport_only) asm("fn_80023628");

int APIDrawCharacterModel(CHARACTERMODEL_s *character, CHARACTERDATA *data, ANIMPACKET_s *packet, NUMTX *mtx,
    int unused,
                 NUMTX *mirror, NUVEC *places, NUMTX *matrices, APIOBJECT_s *object,
                 int mask, NUJOINTANIM *joint_anims, int joint_count, int no_effects, float time, NUMTX *joints,
                 ANIMEFFECTFOOTPRINT *hit, APIDEBRISSYS *effects) {
    NUMTX own;
    NUMTX own_mirror;
    short layers[32];
    void *blend = 0;
    int count;
    int shown;
    int drawn;
    int only_root = 0;

    if (packet->overlay != -1) {
        if (HAS_ANI(character, packet->animation) && HAS_ANI(character, packet->overlay)) {
            if (MOVES_ROOT(character, packet->animation) || MOVES_ROOT(character, packet->overlay)) {
                only_root = 1;
            }
        }
    } else if (packet->blend && HAS_ANI(character, packet->from) && HAS_ANI(character, packet->to)) {
        if (MOVES_ROOT(character, packet->from) || MOVES_ROOT(character, packet->to)) {
            only_root = 1;
        }
    } else if (packet->blend && HAS_ANI(character, packet->to)) {
        if (MOVES_ROOT(character, packet->to)) {
            only_root = 1;
        }
    } else if (packet->blend && HAS_ANI(character, packet->from)) {
        if (MOVES_ROOT(character, packet->from)) {
            only_root = 1;
        }
    } else if (!packet->blend && HAS_ANI(character, packet->playing)) {
        if (MOVES_ROOT(character, packet->playing)) {
            only_root = 1;
        }
    }
    drawn = 0;
    if (mtx) {
        PUT_ON_BOUNDARY(mtx, own)
        if (!(object && object->not_shown)
            && !NuCameraClipTestExtents(&character->hgobj->min, &character->hgobj->max, mtx, 0.0f, 0)) {
            if (!only_root) {
                goto end;
            }
            only_root = 1;
        } else {
            only_root = 0;
        }
        if (only_root) {
            root_hgobj = character->hgobj;
            if (root_hgobj) {
                root_num_joints = root_hgobj->num_joints;
                root_hgobj->num_joints = 1;
            }
        }
        count = MakeLayerList_(character, layers, mask);
        if (count > 0) {

            if (!only_root) {
                if (!packet || drawcharactermodel_nobsa || drawcharactermodel_restpose) {
                    goto plain;
                }
                if (packet->blend && HAS_BSA(character, packet->from) && HAS_BSA(character, packet->to)) {
                    blend = NuHGobjEvalDwaBlend2(count, layers, character->bsa_anims[packet->from], packet->from_time,
                        character->bsa_anims[packet->to], packet->to_time, packet->passed / packet->length);
                } else if (packet->blend && HAS_BSA(character, packet->to)) {
                    blend = NuHGobjEvalDwa2(count, layers, character->bsa_anims[packet->to], packet->to_time);
                } else if (packet->blend && HAS_BSA(character, packet->from)) {
                    blend = NuHGobjEvalDwa2(count, layers, character->bsa_anims[packet->from], packet->from_time);
                } else if (!packet->blend && HAS_BSA(character, packet->playing)) {
                    blend = NuHGobjEvalDwa2(count, layers, character->bsa_anims[packet->playing], packet->time);
                } else {
                plain:
                    blend = 0;
                }
            }

            if (packet && !drawcharactermodel_noani && !drawcharactermodel_restpose) {
                if (packet->overlay != -1) {
                    if (HAS_ANI(character, packet->animation) && HAS_ANI(character, packet->overlay)) {
                        NuHGobjEvalAnimBlend2(character->hgobj, character->anims[packet->animation], packet->from_time,
                                     character->anims[packet->overlay], packet->from_time, packet->overlay_part,
                                     joint_count, joint_anims, joints);
                    } else {
                        goto still;
                    }
                } else if (packet->blend && HAS_ANI(character, packet->from) && HAS_ANI(character, packet->to)) {
                    if ((character->animations[packet->from]->flags & ANIMLIST_TRANSLATE) ||
                        (character->animations[packet->to]->flags & ANIMLIST_TRANSLATE)) {
                        NuHGobjEvalAnimBlend2Root(character->hgobj, character->anims[packet->from], packet->from_time,
                                     character->anims[packet->to], packet->to_time,
                                     packet->passed / packet->length, joint_count, joint_anims, joints, BlendRootFn, object);
                    } else {
                        NuHGobjEvalAnimBlend2(character->hgobj, character->anims[packet->from], packet->from_time,
                                     character->anims[packet->to], packet->to_time,
                                     packet->passed / packet->length, joint_count, joint_anims, joints);
                    }
                } else if (packet->blend && HAS_ANI(character, packet->to)) {
                    PLAY(packet->to, packet->to_time)
                } else if (packet->blend && HAS_ANI(character, packet->from)) {
                    PLAY(packet->from, packet->from_time)
                } else if (!packet->blend && HAS_ANI(character, packet->playing)) {
                    PLAY(packet->playing, packet->time)
                } else {
                    goto still;
                }
            } else {
            still:
                NuHGobjEval(character->hgobj, joint_count, joint_anims, joints);
            }

            StoreLocatorCoordinates_(character, mtx, joints, places, matrices);
            if (matrices && !no_effects && data && data->effects) {
                AddAnimEffects(character, data, packet, matrices, object,
                    apicharsys->data[character->character].effects, 0,
                             time, hit, effects);
            }
            if (object && object->not_shown) {
                shown = 0;
            } else {
                shown = 1;
            }
            if (object) {
                if (apicharsys->set_lights) {
                    apicharsys->set_lights(object);
                }
            }

            if (!only_root) {
                drawn = NuHGobjRndrMtxDwa(character->hgobj, mtx, count, layers, joints, blend, shown);
                if (mirror) {
                    PUT_ON_BOUNDARY(mirror, own_mirror)
                    character->hgobj->shadowoff = 1;
                    if (!object || !object->full_reflection) {
                        nurndr_forced_lod = 1;
                    }
                    NuRndrStartReflectionRender(drawn);
                    NuHGobjRndrMtxDwa(character->hgobj, mirror, count, layers, joints, blend, shown);
                    NuRndrEndReflectionRender();
                    if (!object || !object->full_reflection) {
                        nurndr_forced_lod = 0;
                    }
                }
            }
            if (only_root && root_hgobj) {
                root_hgobj->num_joints = root_num_joints;
                root_hgobj = 0;
            }
        }
    }
end:

    drawcharactermodel_nobsa = 0;
    drawcharactermodel_noani = 0;
    drawcharactermodel_restpose = 0;
    if (packet && !drawcharactermodel_keepmergeaction) {
        packet->overlay = -1;
    }
    drawcharactermodel_keepmergeaction = 0;
    return drawn;
}

void fn_80094F90(s32 a)
{
    lbl_80408DE4 = a;
}

s32 fn_80094F98(void)
{
    return lbl_80408DE4;
}

void APIObjectVelocities(struct socksys_speed_s *object)
{
    f32 horizontal_sq;
    f32 zero = 0.0f;
    f32 x = object->velocity.x;
    f32 speed;

    if (x != zero || object->velocity.z != zero) {
        f32 z = object->velocity.z;
        f32 y;
        horizontal_sq = x * x + z * z;

        speed = NuFsqrt(horizontal_sq);
        y = object->velocity.y;
        object->horizontal_speed = speed;
        if (y != zero) {
            speed = NuFsqrt(y * y + horizontal_sq);
        }
    } else {
        object->horizontal_speed = zero;
        speed = fn_8000ED40(object->velocity.y);
    }
    object->speed = speed;
}

struct socksys_table_s *APIObjectSysInit(s32 stride, u32 *current, u32 *end)
{
    struct socksys_table_s *table = AISysBufferAlloc(current, end, sizeof(*table));

    if (table != NULL) {
        ((void *(*)())memset)(table, 0, sizeof(*table));
        if (stride != 0) {
            u32 size = stride << 6;
            if ((table->items = AISysBufferAlloc(current, end, size)) != NULL) {
                table->stride = stride;
                memset((s32)table->items, 0, size);
            }
        }
    }
    return table;
}

struct relation_object *APIObjectCreate(struct relation_pool *pool)
{
    struct relation_object *object;
    u32 index;

    if (pool != NULL) {
        object = pool->objects;
        for (index = 0; index < 64; index++) {
            if (object->occupied == 0) {
                object->word0 = 0;
                object->occupied = 1;
                object->index = index;
                return object;
            }
            object = (struct relation_object *)((u8 *)object + pool->stride);
        }
    }
    return NULL;
}

void APIObjectDestroy(struct relation_pool* pool, struct relation_object* object)
{
    u64* masks;
    struct relation_object* p;
    s32 i;
    if (pool != NULL && object != NULL) {
        if (pool->masks != NULL) {
            p = pool->objects;
            for (i = 64; i != 0; i--) {
                masks = pool->masks;
                if (p->flags < 0) {
                    u64* mask = &masks[p->index];
                    *mask &= ~__ashldi3(1ULL, object->index);
                }
                p = (struct relation_object*)((u8*)p + pool->stride);
            }
            pool->masks[object->index] = 0;
        }
        memset(object, 0, pool->stride);
    }
}

void APIObjectDestroyAll(void *arg0) {
    if (arg0 != NULL) {
        memset((*(s32 *)((s8 *)(arg0) + (4))), 0, (*(s32 *)((s8 *)(arg0) + (0))) << 6);
    }
}

void fn_80095234(struct socksys_anim_state_s *state)
{
    state->index = 0;
    state->unknown02 = 0;
    state->unknown03 = 0;
    state->unknown04 = 0;

    if (lbl_80408DF0->anim_capacity != 0) {
        memset((s32)state->definitions, 0, lbl_80408DF0->anim_capacity * 4);
        memset((s32)state->data, 0, lbl_80408DF0->anim_capacity * 4);
        memset((s32)state->names, 0, lbl_80408DF0->anim_capacity * 4);
    }
    ((void *(*)())memset)(state->unknown14, 0, sizeof(state->unknown14));
}

s32 APICharacterLoaded(s32 idx)
{
    if (lbl_80408DF0->ids[idx] != -1) {
        return 1;
    }
    return 0;
}

s16 FindAnimIX(struct socksys_named_anims_s *list, const char *name)
{
    struct socksys_named_anim_s *anim;
    const char *entry_name;

    if (list != NULL) {
        anim = list->anims;
        for (; anim != NULL && (entry_name = anim->name, entry_name != NULL); anim++) {
            if (NuStrICmp((s32)name, (s32)anim->name) == 0) {
                return anim->index;
            }
        }
    }
    return -1;
}

s32 MakeLayerList(struct socksys_joints_s *object, s16 *out, u32 selection)
{
    s32 count;
    u32 bit;
    s32 index;

    if (object == NULL) {
        return 0;
    }
    count = 0;
    bit = 1;
    for (index = 0; index < 32 && object->list->count > index; index++, bit <<= 1) {
        if (selection & bit) {
            *out = index;
            count++;
            out++;
        }
    }
    return count;
}

void StoreLocatorCoordinates(struct socksys_pois_s *object, struct numtx_s *basis, struct numtx_s *joints,
                 struct nuvec_s *positions, struct numtx_s *matrices)
{
    struct numtx_s matrix;
    s32 index;

    if (positions != NULL || matrices != NULL) {
        for (index = 0; index < 16; index++) {
            if (object->present[index] != 0) {
                fn_8002B49C(object->hierarchy, (u8)index, basis, joints, &matrix);
                if (positions != NULL) {
                    positions[index] = *(struct nuvec_s *)&matrix._30;
                }
                if (matrices != NULL) {
                    matrices[index] = matrix;
                }
            }
        }
    }
}

f32 BlendTimeBetweenAnims(struct socksys_anim_ranges_s *list, s32 first, s32 second)
{
    struct socksys_anim_range_s *a = list->ranges[first];
    struct socksys_anim_range_s *b;
    f32 duration;

    if (a == NULL) {
missing:
        return 0.0f;
    }
    b = list->ranges[second];
    if (b == NULL) {
        goto missing;
    }
    duration = b->end;
    if (a->start < duration) {
        duration = a->start;
    }
    return duration;
}

void ResetAnimPacket(struct socksys_b_s *o, s32 id) {
    f32 z;
    if (o != NULL) {
        z = 1.0f;
        o->s46 = id;
        o->s44 = id;
        o->s42 = id;
        o->f4 = z;
        o->f14 = z;
        o->f0 = z;
        o->b3c = 4;
        o->s52 = -1;
        o->flag = 0;
        o->b4e = 0;
        o->b4c = 0;
        o->b4d = 0;
    }
}

void SetAnimTimeRandom(struct socksys_list_s* list, struct socksys_anim_s* anim)
{
    f32 time;
    if (list != NULL && anim != NULL && list->present[anim->index] != 0) {
        time = fn_8000C038();
        time = time * (fn_800215F0((void*)list->present[anim->index]) - 1.0f) + 1.0f;
        anim->time = time;
    }
}

struct socksys_b_s *AnimPlaying(struct socksys_b_s *o, s32 id, s32 a, s32 b) {
    if (o->flag != 0) {
        if (a != 0 && o->s40 == id) {
            return (struct socksys_b_s *)&o->f14;
        }
        if (b != 0 && o->s3e == id) {
            return (struct socksys_b_s *)&o->f10;
        }
    } else if (o->s42 == id) {
        return o;
    }
    return NULL;
}

f32 AnimSpeed(struct socksys_list_s* l, s32 idx)
{
    if (idx != -1 && l->present[idx] != 0) {
        return l->items[idx]->f20;
    }
    return 0.0f;
}

s16 CurrentAnim(struct socksys_b_s* o)
{
    if (o->flag != 0) {
        return o->s40;
    }
    return o->s42;
}

f32 AnimListFrame(struct socksys_list_s *list, s32 item, s32 component)
{
    if (list->present[item] != 0 && component >= 0 && component < 4) {
        return list->items[item]->values[component];
    }
    return 0.0f;
}

/* Retail .rodata 0x8019DFC0..0x8019DFC4 (stripped/unmatched pool). */
static const u32 __attribute__((section(".rodata"))) unk_8019DFC0[1] = {
    0,
};

f32* AnimListFrameArray(struct socksys_list_s* l, s32 idx)
{
    if (l->present[idx] != 0) {
        return &l->items[idx]->values[0];
    }
    return 0;
}

s32 ParticlesPerFrame(f32 rate, f32 time)
{
    s32 scaled = (s32)((rate * 65536.0f) * (time * 6.0e+01f));
    s32 count = 0;
    while (scaled > 0xffff) {
        scaled -= 0x10000;
        count++;
    }
    if ((NuRandInt() >> 16) < (u32)scaled)
        count++;
    return count;
}

s32 ParticlesPerSecond(f32 rate, f32 time)
{
    s32 scaled = (s32)(((rate / 6.0e+01f) * 65536.0f) * (time * 6.0e+01f));
    s32 count = 0;
    while (scaled > 0xffff) {
        scaled -= 0x10000;
        count++;
    }
    if ((NuRandInt() >> 16) < (u32)scaled)
        count++;
    return count;
}

/* Unreferenced trailing alignment word at 0x8019DFD4. */
static const u32 unk_8019DFD4[1] __attribute__((section(".rodata"))) = { 0 };

void fn_80095874(s32 a)
{
    lbl_8040AF38 = a;
}

s32 FindGameDebris(void *arg0, s32 arg1) {
    s32 var_r30;
    s32 var_r31;

    var_r31 = (*(s32 *)((s8 *)(arg0) + (0)));
    if (var_r31 < (s32) (*(s32 *)((s8 *)(arg0) + (4)))) {
        var_r30 = var_r31 * 0x14;
loop_2:
        if (NuStrICmp(arg1, (*(s32 *)((s8 *)(arg0) + (8))) + var_r30 + 4) == 0) {
            return var_r31;
        }
        var_r31 += 1;
        var_r30 += 0x14;
        if (var_r31 >= (s32) (*(s32 *)((s8 *)(arg0) + (4)))) {
            goto block_5;
        }
        goto loop_2;
    }
block_5:
    return -1;
}

s32 AddGameDebris(struct socksys_fx_s *l, s32 idx, void *pos) {
    s32 sp8;

    if (idx >= 0 && idx < l->count && l->items[idx].id != -1) {
        sp8 = -1;
        AddFiniteShotDebrisEffect(&sp8, l->items[idx].id, pos, 1);
        return 1;
    }
    return 0;
}

s32 AddGameDebrisXYZ(struct socksys_fx_s *effects, s32 index, f32 x, f32 y, f32 z)
{
    struct nuvec_s pos;
    s32 handle;

    if (index >= 0 && index < effects->count && effects->items[index].id != -1) {
        pos.x = x;
        pos.y = y;
        pos.z = z;
        handle = -1;
        AddFiniteShotDebrisEffect(&handle, effects->items[index].id, &pos, 1);
        return 1;
    }
    return 0;
}

s32 AddGameDebrisRot(struct socksys_fx_s *effects, s32 index, void *position, s32 count, s32 a, s32 b)
{
    s32 id;

    if (index >= 0 && index < effects->count && (id = effects->items[index].id) != -1 && count > 0) {
        fn_80063E40(id, position, count, (s16)a, (s16)b);
        return 1;
    }
    return 0;
}

s32 AddGameDebrisMom(struct socksys_fx_s *effects, s32 index, const struct nuvec_s *position, s32 count,
                const struct nuvec_s *direction)
{
    struct nuvec_s zero;
    struct nuvec_s *zero_direction;
    if (index >= 0 && index < effects->count && effects->items[index].id != -1 && count > 0) {
        zero_direction = &zero;
        ((void *(*)())memset)(zero_direction, 0, sizeof(zero));
        if (direction == NULL) {
            direction = zero_direction;
        }
        AddVariableShotDebrisEffectMtx3(effects->items[index].id, position, direction, count, 0, 0);
        return 1;
    }
    return 0;
}

s32 InModelList(struct socksys_id_s *entries, s32 id, s32 *out)
{
    if (entries != NULL) {
        s32 index = 0;
        while (entries->id != 0xff) {
            if (entries->id == id) {
                if (out != NULL) {
                    *out = index;
                }
                return 1;
            }
            entries++;
            index++;
        }
    }
    if (out != NULL) {
        *out = -1;
    }
    return 0;
}

void fn_80095B58(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, f32 farg0) {
    fn_80093D84(arg0, arg1, arg2, arg3, arg4, farg0, 0);
}

void fn_80095B7C(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, f32 farg0) {
    fn_80093D84(arg0, arg1, arg2, arg3, arg4, farg0, 1);
}
