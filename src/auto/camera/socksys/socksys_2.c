#include "types.h"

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

/* Pool of asm-only UpdateAnimPacket (retail .rodata 0x8019DF84..0x8019DF90). */
static const u32 unk_8019DF84[3] = { 0, 0x3F800000, 0x3F000000 };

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

void fn_80094F90(s32 a)
{
    lbl_80408DE4 = a;
}

s32 fn_80094F98(void)
{
    return lbl_80408DE4;
}

/* Pool of asm-only BlendRootFn, APIDrawCharacterModel (retail .rodata 0x8019DF98..0x8019DFA8). */
static const u32 unk_8019DF98[4] = { 0, 0x7F7FFFFF, 0x2D2FEBFF, 0 };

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

f32* AnimListFrameArray(struct socksys_list_s* l, s32 idx)
{
    if (l->present[idx] != 0) {
        return &l->items[idx]->values[0];
    }
    return 0;
}

/* Retail .rodata 0x8019DFC0..0x8019DFC4 (stripped/unmatched pool). */
static const u32 __attribute__((section(".rodata"))) unk_8019DFC0[1] = {
    0,
};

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

/* Unreferenced trailing alignment word at 0x8019DFD4. */
static const u32 unk_8019DFD4[1] __attribute__((section(".rodata"))) = { 0 };
