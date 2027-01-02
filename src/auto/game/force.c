#include "game/levels.h"
#include "numath/VuMath.h"
#include "numath/nuvec.h"

#include "lsw/aiscript.h"
#include "lsw/forcekinds.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/gameflags.h"
#include "lsw/nudlisttypes.h"

typedef struct NUFORCEOBJECT_s {
    u8 unk0[4];
    struct nuhspecial_s special;
    struct nuvec_s origin;
    f32 rate;
    u16 flags;
    s16 id;
    u8 unk24[4];
    struct nuhspecial_s alt;
    u8 unk34[0x18];
    struct NUFORCEOBJECTPARAMS_s {
        u8 unk0[2];
        u16 unk2;
        s32 unk4;
        s32 index;
        u8 unkC[8];
        u32 unk14;
        u8 unk18[4];
        f32 unk1C;
        f32 unk20;
        s32 unk24;
        u8 unk28;
        u8 unk29[0xB];
        u32 unk34;
        u8 unk38[0xC];
        f32 unk44;
        u8 unk48[4];
        u32 soundBits;
    } *params;
    u8 unk50[0xc];
    f32 stepA;
    f32 stepB;
    f32 stepC;
    f32 timer;
    struct NUFORCEGROUP_s {
        struct NUFORCEOBJECT_s *items[0x80];
        s32 count;
    } *group;
    f32 unk70;
    u8 unk74[4];
    struct nuvec_s position;
    struct nuvec_s boxMin;
    struct nuvec_s boxMax;
    u8 clipBox[0x8];
    f32 clipValue;
    struct NUFORCEACTOR_s {
        u8 unk0[0x20C];
        u32 flags20C;
        u8 unk210[0x284 - 0x210];
        s8 unk284;
        u8 unk285[0xEEC - 0x285];
        struct NUFORCEACTORPLAYER_s {
            u8 unk0[0x61C];
            s32 *unk61C;
            struct NUFORCEOBJECT_s *object;
            u8 unk624[0x64C - 0x624];
            struct NUFORCEACTORLINK_s {
                u8 unk0[0xE8];
                f32 unkE8;
                u8 unkEC[0xFE];
                s8 unk1EA;
            } *link;
            struct NUFORCEACTOR_s *other650;
            s32 unk654;
            u8 unk658[0x678 - 0x658];
            struct NUFORCEACTOR_s *other678;
            u8 unk67C[0x6E8 - 0x67C];
            f32 unk6E8;
            u8 unk6EC[0x73C - 0x6EC];
            f32 unk73C;
            u8 unk740[0x7DF - 0x740];
            s8 state;
        } *player;
    } *actor;
    u16 unkAC;
    u8 unkAE;
    u8 unkAF;
    struct NUFORCEOBJECT_s *next;
    u8 unkB4[4];
    f32 savedTimer;
    u8 unkBC;
    u8 savedCount;
    u8 unkBE[2];
    u8 unkC0;
    u8 unkC1[0x1f];
    s32 slotIds[3];
    u8 unkEC[8];
} NUFORCEOBJECT;

typedef struct NUFORCEENTRY_s {
    NUFORCEOBJECT *object;
    u8 unk4[4];
    u16 size;
    u8 count;
    u8 flags;
} NUFORCEENTRY;

typedef struct NUFORCELEVELGROUP_s {
    u8 unk0;
    u8 count;
    u8 unk2;
    u8 active;
    u8 unk4[4];
    NUFORCEOBJECT *head;
    u8 unkC[8];
} NUFORCELEVELGROUP;

typedef struct NUFORCESAVESTATE_s {
    u8 unk0[0x70];
    u16 visibilityBits;
    u8 unk72[0xe0 - 0x72];
    u64 objectBits[4];
    u8 unk100[0x40];
    struct NUFORCESAVEGROUP_s {
        u16 values[8];
        u8 count;
    } groups[8];
} NUFORCESAVESTATE;

typedef struct NUFORCESCENE_s {
    u8 unk0[0x184];
    s32 bufPos;
    s32 bufEnd;
    u8 unk18C[0xC];
    s32 unk198;
    u8 unk19C[0x18];
    NUFORCESAVESTATE *save;
    u8 unk1B8[0x3c4];
    s32 unk57C;
    u8 unk580[0xc];
    NUFORCEOBJECT *objects;
    s32 objectCount;
    NUFORCELEVELGROUP *groups;
    s32 unk598;
    NUFORCEOBJECT **specials;
    s32 specialCount;
    u8 unk5A4[0x28];
    s32 unk5CC;
    s32 unk5D0;
    NUFORCEENTRY *entries;
    s32 entryCount;
    u8 unk5DC[0x1e04 - 0x5dc];
    s32 sounds[16];
} NUFORCESCENE;
#define SCENE_G ((NUFORCESCENE *)lbl_80409410)

extern s32 lbl_8040AFB8;
extern f32 lbl_803E8394[];
extern f32 lbl_80409978;
extern f32 NuFmod(f32, f32);
extern s32 Draw3DObject(s32, const struct nuvec_s *, s32, s32, s32, f32, f32, f32, s32);

extern void *memset();

struct FORCEVISIBILITYSLOT_s {
    struct nuhspecial_s special;
    u8 flags;
    u8 padD[3];
};
extern s32 NuSpecialExists(struct nuhspecial_s *);
extern void NuSpecialSetVisibility(struct nuhspecial_s *, s32);
extern struct nuinstanim_s *NuSpecialGetInstAnim(struct nuhspecial_s *);
void BlowUpForceObject(force_s *force, int effects, int player_ix);

extern void JudderGameCamera(void *, s8, s8, f32);
extern char MenuHeader[];
extern f32 lbl_80408E9C;
s32 NuFileExists(void *);
s32 edforLoadPage(s32 *, void *);
void fn_80127FBC(void *);
extern void *memset();
int sprintf(void *, void *, ...);
void *fn_800133E4(s32);
void *fn_80013550(s32);
extern void *memset();
s32 fn_8000ABDC(f32, f32);
extern void SetupForceGlobalArray(void);
extern s32 lbl_804005EC[];
extern s32 lbl_80400BEC[];
extern s32 lbl_804011EC[];
typedef struct NUFORCEPOSOBJ_s {
    u8 unk0[0x30];
    struct nuvec_s pos;
} NUFORCEPOSOBJ;
extern s32 NuSpecialGetVisibility(void *);
extern void NuSpecialDrawAt(void *, void *);
extern s32 GetCoinDataSize();
typedef struct NUFORCESLOT_s {
    u8 state;
    u8 count;
    u8 unk2;
    u8 flag;
    f32 timer;
    NUFORCEOBJECT *src;
    u8 unkC[4];
    s32 unk10;
} NUFORCESLOT;
extern s32 lbl_803FFE9C[];
extern s32 lbl_8040B23C;
extern void EndForce(void *, s32);
extern s32 fn_80013310(void *);
extern s32 NuCameraTransformClip(void *, void *, s32, s32);
extern s32 lbl_804005EC[];
extern s32 fn_8006DEB8(s32);
extern void fn_8006DE5C(s32, void *);
extern void fn_8006DCD4(const char *, void *);
#define FORCE_SOUND_POS(object) ((void *)(SCENE_G->unk598 + (object)->params->index * 0x210 + 0x204))
extern s32 qrand(void);
extern void *fn_80013550(s32);
extern NUFORCEOBJECT *lbl_803EAEC4[];
extern u8 lbl_803EAF84[];
extern void NewPickupDebris(s32);
static inline s32 ForceGroupReady(NUFORCESCENE *scene, NUFORCEOBJECT *object) {
    s32 groupIndex = object->params->index;

    if (object != NULL && groupIndex > -1 && groupIndex <= 0x7F && (object->params->unk4 == 0xA || object->params->unk4 == 0x14 || object->params->unk4 == 0x15 || object->params->unk4 == 0x16 || object->params->unk4 == 0x17 || object->params->unk4 == 0x18) && scene != NULL && scene->groups[groupIndex].active != 0) {
        return 1;
    }
    return 0;
}
extern f32 fn_8000CD08(void *, void *, void *);
extern void BlendGameCamera(void *, f32, f32);
extern f32 lbl_80409710;
extern void SmashForce(void *, NUFORCEOBJECT *, s32, s32, s32);
extern void NuSpecialGetRadius(struct nuhspecial_s *, struct nuvec_s *, f32 *);
extern s32 SphereSphereOverlap(void *, void *, f32, f32);
static inline s32 ForceObjectSkipped(NUFORCEOBJECT *object, f32 limit) {
    s32 skip = 1;
    s32 type;
    struct nuinstanim_s *anim;

    if (!(object->flags & 2)
        && ((type = object->params->unk4) == 0xA || type == 0x14 || type == 0x15 || type == 0x16
            || type == 0x17 || type == 0x18 || object->unk70 > limit
            || ((anim = NuSpecialGetInstAnim(&object->special)), skip = 0, anim != NULL && anim->flags < 0))) {
        skip = 1;
    }
    return skip;
}
extern u64 lbl_803ED4B0[];
extern f32 lbl_80409980;
extern void NewBuzz(s32, f32);
extern void fn_8013CBAC(s32, s32, void *, void *, s32, s32, s32, f32, f32, f32);
extern s32 ReleaseHearts();
extern void NewRumble(s32, f32);
void ProcessForceObject(force_s *force);

struct SMASHSRC_s {
    struct NUFORCEACTOR_s *actor;
    u8 unk4[0xE0];
    u8 unkE4;
};
struct SMASHITEM_s {
    void *ptr;
    u8 flags;
    u8 pad[11];
};
struct SMASHENTRY_s {
    u8 unk0[0xA];
    u8 count;
    u8 unkB[0x21];
    struct SMASHITEM_s items[1];
};
struct SMASHPART_s {
    u8 unk0[0x18];
    u32 unk18;
    u8 unk1C[4];
    u16 unk20;
    u16 unk22;
};
static inline NUFORCEENTRY *SmashFindEntry(NUFORCESCENE *scene, NUFORCEOBJECT *object) {
    NUFORCEENTRY *entry = scene->entries;
    s32 i;

    if (entry != NULL) {
        for (i = 0; i < scene->entryCount; i++, entry = (NUFORCEENTRY *)((u8 *)entry + entry->size)) {
            if (entry->object == object) {
                return entry;
            }
        }
    }
    return NULL;
}
static inline void SmashFinish2(NUFORCEOBJECT *object, s32 index) {
    if (lbl_8040AFB8 == 0 || !((u32)(lbl_803ED4B0[(s16)object->unkAC >> 6] >> (object->unkAC & 0x3F)) & 1)) {
        if (object->unkAF == 0) {
            if (object->params->unk24 > 0 || object->params->unk28 != 0) {
                fn_8013CBAC(object->params->unk24, ReleaseHearts(), (u8 *)object + 0xD4,
                            (u8 *)object->params + 0x38, index, 0,
                            (object->params->unk14 >> 0x13) & 1, 5.0f,
                            object->params->unk44, 2.0e+06f);
            }
            object->unkAF = 1;
        }
    }
}
#define SmashFinish(o, a) SmashFinish2(o, -1)
inline void LoadForceFile(void *arg0) {
    char sp8[0x100];
    s32 temp_r9;

    memset(arg0 + 0x5A8, 0, 0x20);
    (*(s32 *)((s8 *)(arg0) + (0x5C8))) = 0;
    temp_r9 = ((*(s32 *)((s8 *)(arg0) + (0x184))) + 3) & 0xFFFFFFFC;
    (*(s32 *)((s8 *)(arg0) + (0x580))) = temp_r9;
    (*(s32 *)((s8 *)(arg0) + (0x184))) = (s32) (temp_r9 + 0x7800);
    fn_80127FBC(arg0);
    (*(s32 *)((s8 *)(arg0) + (0x184))) = (s32) (((*(s32 *)((s8 *)(arg0) + (0x184))) + 0x3F) & 0xFFFFFFC0);
    sprintf(sp8, "%s.for", arg0 + 0x80);
    if (NuFileExists(sp8) != 0) {
        edforLoadPage(sp8, arg0);
    }
}

struct force_nuanimdatachunk_s {
    s32 numnodes;
    s32 num_valid_animcurvesets;
    void **animcurvesets;
};

struct force_nuanimdata_s {
    f32 time;
    char *node_name;
    s32 nchunks;
    struct force_nuanimdatachunk_s **chunks;
};

struct force_nuanimtime_s {
    f32 time;
    f32 time_offset;
    s32 chunk;
    u32 time_mask;
    u32 time_byte;
    u32 unk14;
};

extern void fn_80016944(struct force_nuanimdata_s *, f32, struct force_nuanimtime_s *);
extern void NuAnimCurveSetApplyToMatrix(void *, struct force_nuanimtime_s *, struct numtx_s *);

static inline void ForceEvalSpecialAnimEnd(struct nuhspecial_s *special, struct numtx_s *mtx,
                                           struct force_nuanimtime_s *atime) {
    struct nuinstanim_s *inst = NuSpecialGetInstAnim(special);
    struct force_nuanimdata_s *animdata = NULL;

    if (inst != NULL) {
        animdata = (struct force_nuanimdata_s *)special->scene->instanim_data[inst->anim_ix];
    }
    if (animdata != NULL) {
        fn_80016944(animdata, *special->scene->instanim_data[inst->anim_ix], atime);
        NuAnimCurveSetApplyToMatrix(animdata->chunks[atime->chunk]->animcurvesets[0], atime, mtx);
    }
}

void SetStackObjToAnimEnd(NUFORCEOBJECT *object) {
    struct numtx_s mtx;
    struct force_nuanimtime_s atime;
    struct nuinstanim_s *inst;
    struct numtx_s *orig;

    NuMtxSetIdentity(&mtx);
    inst = NuSpecialGetInstAnim(&object->special);
    if (NuSpecialExists(&object->special) != 0 && inst != NULL) {
        ForceEvalSpecialAnimEnd(&object->special, &mtx, &atime);
        *(struct numtx_s *)inst = mtx;
        orig = (struct numtx_s *)fn_80013550((s32)&object->special);
        ((struct numtx_s *)inst)->_30 = orig->_30;
        ((struct numtx_s *)inst)->_31 = orig->_31;
        ((struct numtx_s *)inst)->_32 = orig->_32;
        inst->ltime = *object->special.scene->instanim_data[inst->anim_ix];
    }

    NuMtxSetIdentity(&mtx);
    inst = NuSpecialGetInstAnim((struct nuhspecial_s *)&object->unk34[0]);
    if (NuSpecialExists((struct nuhspecial_s *)&object->unk34[0]) != 0 && inst != NULL) {
        ForceEvalSpecialAnimEnd((struct nuhspecial_s *)&object->unk34[0], &mtx, &atime);
        orig = (struct numtx_s *)fn_80013550((s32)&object->unk34[0]);
        ((struct numtx_s *)inst)->_30 = orig->_30;
        ((struct numtx_s *)inst)->_31 = orig->_31;
        ((struct numtx_s *)inst)->_32 = orig->_32;
        inst->ltime = *object->special.scene->instanim_data[inst->anim_ix];
    }
}

/* Pool of asm-only SetupForceGlobalArray (retail .rodata 0x801ACB6C..0x801ACB9C). */
static const u32 unk_801ACB6C[12] = { 0x5F736861, 0x646F7700, 0x5F646563, 0x616C0000, 0x62000000, 0x3F800000, 0, 0x3F000000, 0x3E800000, 0x3D800000, 0x42C80000, 0x461C4000 };

static const char str_SourceFile_Force[] = "ngc_obj/../force.c";

static const char str_Assert_BufferOverflow_SaveBytes[] = "Buffer overflow - please save at least %i bytes.";

extern NUINSTANIM *NuSpecialGetInstAnim_(NUHSPECIAL *handle) asm("NuSpecialGetInstAnim");

static inline void ResetForceObjectSingle(force_s *force) {
    NUINSTANIM *anim;
    force->rate = 0.0f;
    force->paid = 0;
    force->flags &= ~(FORCEOBJ_DONE | FORCEOBJ_MOVING | FORCEOBJ_UNSTACK | FORCEOBJ_FINISHED | FORCEOBJ_DECAL);
    force->offset.x = 0;
    force->offset.y = 0;
    force->offset.z = 0;
    force->wait_time = force->info->wait_time;
    force->rattle_time = force->info->rattle_time;
    force->below = 0;
    force->unused_a4 = 0.0f;
    force->base = 0.0f;
    force->unused_ac = 0;
    force->decal_time = 0;
    anim = NuSpecialGetInstAnim_(&force->special);
    if (anim) {
        anim->playing = 0;
        anim->backwards = 0;
        anim->waiting = 0;
        anim->repeating = 0;
        anim->oscillate = 0;
        anim->ltime = 1.0f;
    }
}

int ResetForceObject(force_s *force) {
    int i = 0;

    if (force) {
        if (force->group) {
            for (i = 0; i < force->group->count; i++) {
                ResetForceObjectSingle(force->group->members[i]);
            }
            return 1;
        }
        ResetForceObjectSingle(force);
        return 0;
    }
    return -1;
}

#define INSTANCE_PLACE(handle) ((NUVEC *)&NuSpecialGetInstanceMtx(handle)->_30)

extern void NuSpecialGetBounds(NUHSPECIAL *handle, NUVEC *min, NUVEC *max);
extern void IncStackHeight_(force_s *force, FORCESTACK *stacks, int index, int type) asm("IncStackHeight");
extern NUMTX *NuSpecialGetInstanceMtx(NUHSPECIAL *handle) asm("fn_80013550");
extern int NuSpecialExists_(NUHSPECIAL *handle) asm("NuSpecialExists");
extern void SetStackObjToAnimEnd_(force_s *force) asm("SetStackObjToAnimEnd");
extern void CompleteForceObject_(force_s *force, char *name) asm("CompleteForceObject");
extern void NuSpecialSetVisibility_(NUHSPECIAL *handle, int visible) asm("NuSpecialSetVisibility");
extern void BlowUpForceObject_(force_s *force, int effects, int player_ix) asm("BlowUpForceObject");
extern void FixUpObstacles(worldinfo_s *world);
extern int NuSpecialGetInstanceix(NUHSPECIAL *handle);
extern int FindPlatInst(int id) asm("fn_8005A5F8");
extern short idtabcount[] asm("lbl_8040051C");
extern short idtab[][8] asm("lbl_8040049C");
extern int NuSpecialGetVisibility_(NUHSPECIAL *handle) asm("NuSpecialGetVisibility");
extern worldinfo_s *WORLD asm("lbl_80409410");
extern void SetupForceGlobalArray_(worldinfo_s *world) asm("SetupForceGlobalArray");

void ResetForce(worldinfo_s *world) {
    int done[128];
    force_s *force;
    force_s *other;
    force_s *last;
    NUINSTANIM *anim;
    NUVEC least;
    NUVEC most;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float total;
    int count;
    int id;
    int i = 0;
    int j;
    int k;

    if (world->no_force) {
        return;
    }
    world->ntwin_forces = 0;

    for (i = 0; i < FORCE_STACKS; i++) {
        memset(idtab[i], -1, sizeof(idtab[i]));
        idtabcount[i] = 0;
    }
    SetupForceGlobalArray_(world);
    force = world->forces;

    if (!world->force_visible_known) {
        for (i = 0; i < WORLD->nforces; i++) {
            if (NuSpecialGetVisibility_(&force[i].special)) {
                world->force_visible[i / 64] |= (int64)1 << (i % 64);
            }
        }
        world->force_visible_known = 1;
    }
    for (i = 0; i < world->nforces; force++, i++) {
        if (world->force_visible[i / 64] & ((uint64)1 << (i % 64))) {
            NuSpecialSetVisibility_(&force->special, 1);
        } else {
            NuSpecialSetVisibility_(&force->special, 0);
        }
        *INSTANCE_PLACE(&force->special) = force->origin;

        anim = NuSpecialGetInstAnim_(&force->special);
        if (anim) {
            anim->playing = 0;
            anim->backwards = 0;
            anim->waiting = 0;
            anim->repeating = 0;
            anim->oscillate = 0;
            anim->ltime = 1.0f;
        }
        anim = NuSpecialGetInstAnim_(&force->shadow);
        if (anim) {
            anim->playing = 0;
            anim->backwards = 0;
            anim->waiting = 0;
            anim->repeating = 0;
            anim->oscillate = 0;
            anim->ltime = 1.0f;
        }
        if (NuSpecialExists_(&force->decal)) {
            NuSpecialSetVisibility_(&force->special, 1);
            NuSpecialSetVisibility_(&force->decal, 0);
        }

        force->rate = 0.0f;
        force->offset.x = 0.0f;
        force->offset.y = 0.0f;
        force->offset.z = 0.0f;
        force->flags |= FORCEOBJ_DONE | FORCEOBJ_MOVING;
        force->flags ^= FORCEOBJ_DONE | FORCEOBJ_MOVING;
        force->flags |= FORCEOBJ_RETURN_SFX;
        force->screen.z = 0;
        force->wait_time = force->info->wait_time;
        force->level = -1;
        force->moving = 0;
        if (IS_PART(force->info->type)) {
            idtab[force->info->i_group][idtabcount[force->info->i_group]] = i;
            idtabcount[force->info->i_group]++;
        }
        force->rattle_time = 0.0f;
        force->plat_id = -1;
        if (world->terrain) {
            force->plat_id = FindPlatInst(NuSpecialGetInstanceix(&force->special));
        }
        force->unused_d8 = 0.0f;
    }
    for (i = 0; i < world->ntwin_forces; i++) {
        NuSpecialSetVisibility_(&world->twin_forces[i]->special, 1);
    }
    FixUpObstacles(world);

    if (world->progress) {
        force = world->forces;
        for (i = 0; i < world->nforces; force++, i++) {
            if (world->progress->used_force[i / 64] & ((uint64)1 << (i % 64))) {
                if (force->info->type == FORCE_BLOWUP || (force->info->blows_up
                    && (world->progress->blown_up_force[i / 64] & ((uint64)1 << (i % 64)))) || force->info->type == FORCE_PROXIMITY) {
                    BlowUpForceObject_(force, 0, -1);
                } else if (force->info->type == FORCE_TWIN) {
                    NuSpecialSetVisibility_(&force->special, 0);
                    force->flags |= FORCEOBJ_FINISHED;
                } else {
                    CompleteForceObject_(force, 0);
                }
            }
        }

        for (i = 0; i < FORCE_STACKS; i++) {
            total = 0.0f;
            last = 0;
            count = world->progress->stacks[i].count;
            for (j = 0; j < count; j++) {
                id = world->progress->stacks[i].objects[j];
                if (id != -1) {
                    force = world->forces;
                    for (k = 0; force && force->info && force->info->instance != id; k++) {
                        force++;
                    }
                    if (k < FORCE_OBJECTS && force && force->info) {
                        SetStackObjToAnimEnd_(force);
                        if (last) {
                            switch (force->info->type) {
                            case FORCE_PART_XPLUS:
                            case FORCE_PART_XMINUS:
                                total += last->size_x;
                                NuSpecialGetInstanceMtx(&force->special)->_30 += total;
                                if (NuSpecialExists_(&force->shadow)) {
                                    NuSpecialGetInstanceMtx(&force->shadow)->_30 += total;
                                }
                                break;
                            case FORCE_PART_UP:
                            case FORCE_PART_DOWN:
                                total += last->size_y;
                                NuSpecialGetInstanceMtx(&force->special)->_31 += total;
                                break;
                            case FORCE_PART_ZPLUS:
                            case FORCE_PART_ZMINUS:
                                total += last->size_z;
                                NuSpecialGetInstanceMtx(&force->special)->_32 += total;
                                if (NuSpecialExists_(&force->shadow)) {
                                    NuSpecialGetInstanceMtx(&force->shadow)->_32 += total;
                                }
                                break;
                            }
                        }
                        IncStackHeight_(force, world->forcestacks, i, force->info->type);
                        force->flags |= FORCEOBJ_DONE;
                        last = force;
                    }
                }
            }
        }
    }

    memset(done, 0, sizeof(done));
    force = world->forces;
    for (i = 0; i < world->nforces; i++, force++) {
        if (force->info->type == FORCE_GROUP && !done[force->info->i_group]) {

            k = 0;
            for (j = 0; j < force->group->count; j++) {
                NuSpecialGetBounds(&force->special, &least, &most);
                x += least.x + ((most.x - least.x) * 0.5f);
                y += least.y + ((most.y - least.y) * 0.5f);
                z += least.z + ((most.z - least.z) * 0.5f);
                k++;
            }
            if (k > 0) {

                force->group->centre.x = (x / k);
                force->group->centre.y = (y / k);
                force->group->centre.z = (z / k);
            }
            done[force->info->i_group] = 1;
        }
    }

    memset(done, 0, sizeof(done));
    force = world->forces;
    for (i = 0; i < world->nforces; i++, force++) {
        if (force->info->type == FORCE_GROUP && !done[force->info->i_group]) {
            for (j = 0; j < force->group->count; j++) {
                other = force->group->members[j];
                if (other != force) {
                    if (other->process_sfx == -1) {
                        other->process_sfx = force->process_sfx;
                    }
                    if (other->complete_sfx == -1) {
                        other->complete_sfx = force->complete_sfx;
                    }
                }
            }
            done[force->info->i_group] = 1;
        }
    }
}

inline void fn_801271A0(void *arg0) {
    NUFORCESCENE *scene = arg0;
    s32 over;
    s32 a = (scene->bufPos + 3) & ~3;
    s32 b, c, d, e;
    scene->objects = (NUFORCEOBJECT *)a;
    b = a - -0x16E00; scene->groups = (NUFORCELEVELGROUP *)b;
    c = b - -0xA0; scene->unk598 = c;
    d = c - -0x18C00; scene->specials = (NUFORCEOBJECT **)d;
    e = d - -0xB700; scene->unk5D0 = e + 0x600; scene->unk5CC = e;
    over = e + 0xC00 - scene->bufEnd;
    scene->bufPos = e + 0xC00;
    if (over > 0) {
        NuErrorProlog(str_SourceFile_Force, 0x6E7)(str_Assert_BufferOverflow_SaveBytes, over + GetCoinDataSize());
    }
}

void StoreProgressForce(NUFORCESCENE *scene)
{
    s32 i = 0;

    if (scene->unk57C == 0 && scene->save != NULL) {
        memset(scene->save->objectBits, 0, sizeof(scene->save->objectBits));
        memset(scene->save->groups, 0, sizeof(scene->save->groups));
        for (; i < scene->objectCount; i++) {
            NUFORCEOBJECT *object = (NUFORCEOBJECT *)((u8 *)scene->objects + i * sizeof(NUFORCEOBJECT));

            if ((object->flags & 0x101) != 0) {
                scene->save->objectBits[i / 64] |= 1ULL << (i % 64);
            }
        }
        for (i = 0; i < 8; i++) {
            NUFORCEOBJECT *member;
            s32 index;

            scene->save->groups[i].count = scene->groups[i].count;
            member = scene->groups[i].head;
            index = scene->groups[i].count - 1;
            for (; member != NULL && index >= 0; member = member->next, index--) {
                scene->save->groups[i].values[index] = member->params->unk2;
            }
        }
    }
}

s32 NuStrICmp(const char *, const char *);

struct f12073c_anim_s {
    u8 pad0[0x4C];
    f32 f4C;
    u32 flags50;
};

struct f12073c_sub_s {
    s32 unk0;
    s32 type;
    s32 idx;
};

struct f12073c_grp_s {
    u8 *items[0x80];
    s32 count;
};

struct f12073c_obj_s {
    const char *name;
    u8 unk4[0xC];
    struct nuvec_s v10;
    u8 pad1C[4];
    u16 flags20;
    u8 pad22[0x4C - 0x22];
    struct f12073c_sub_s *sub;
    u8 pad50[0x6C - 0x50];
    struct f12073c_grp_s *grp;
    u8 pad70[0xF4 - 0x70];
};

struct f12073c_mtx_s {
    f32 m[12];
    struct nuvec_s pos;
    f32 w;
};

static inline struct f12073c_obj_s *f12073c_find(const char *name) {
    u8 *g = (u8 *)lbl_80409410;
    struct f12073c_obj_s *cur = *(struct f12073c_obj_s **)(g + 0x58C);
    s32 i;
    if (*(s32 *)(g + 0x57C) != 0) {
        return NULL;
    }
    for (i = 0; i < *(s32 *)(g + 0x590); i++, cur++) {
        if (NuStrICmp(cur->name, name) == 0) {
            return cur;
        }
    }
    return NULL;
}

void CompleteForceObject(struct f12073c_obj_s *arg0, const char *arg1) {
    if (arg0 == NULL && arg1 != NULL) {
        arg0 = f12073c_find(arg1);
    }
    if (arg0 != NULL) {
        if (arg0->sub->type == 8) {
            struct f12073c_grp_s *grp = arg0->grp;
            s32 i;
            for (i = 0; i < grp->count; i++) {
                struct f12073c_obj_s *item = (struct f12073c_obj_s *)grp->items[i];
                struct f12073c_anim_s *anim;
                item->flags20 |= 0x101;
                anim = (struct f12073c_anim_s *)NuSpecialGetInstAnim((struct nuhspecial_s *)item->unk4);
                if (anim != NULL) {
                    anim->f4C = 3.4028234e+38f;
                    anim->flags50 &= 0x7FFFFFFF;
                }
            }
        } else {
            struct f12073c_anim_s *anim;
            arg0->flags20 |= 1;
            anim = (struct f12073c_anim_s *)NuSpecialGetInstAnim((struct nuhspecial_s *)arg0->unk4);
            if (anim != NULL) {
                s32 idx;
                s32 type;
                anim->flags50 &= 0x7FFFFFFF;
                anim->f4C = 3.4028234e+38f;
                idx = arg0->sub->idx;
                if (idx > -1) {
                    type = arg0->sub->type;
                    if (type == 0xA || type == 0x14 || type == 0x15 || type == 0x16 || type == 0x17 || type == 0x18) {
                        struct f12073c_mtx_s *mtx = (struct f12073c_mtx_s *)fn_80013550((s32)arg0->unk4);
                        f32 off = *(f32 *)(*(u8 **)((s8 *)lbl_80409410 + 0x594) + idx * 0x14 + 4);
                        s32 t = arg0->sub->type;
                        mtx->pos = arg0->v10;
                        switch (t) {
                        case 20:
                            mtx->pos.x += off;
                            break;
                        case 21:
                            mtx->pos.x -= off;
                            break;
                        case 10:
                            mtx->pos.y += off;
                            break;
                        case 22:
                            mtx->pos.y -= off;
                            break;
                        case 23:
                            mtx->pos.z += off;
                            break;
                        case 24:
                            mtx->pos.z -= off;
                            break;
                        }
                    }
                }
            }
        }
    }
}

void fn_801209A4(NUFORCESCENE *scene)
{
    s32 entryIndex;
    s32 bitIndex;
    NUFORCEENTRY *entry;
    s32 slotIndex;
    struct FORCEVISIBILITYSLOT_s *slot;
    s32 visible;

    if (scene->unk57C != 0 || (entry = scene->entries) == NULL) {
        return;
    }

    entryIndex = 0;
    bitIndex = 0;
    if (entryIndex < scene->entryCount) {
        do {
            slotIndex = 0;
            if (slotIndex < entry->count) {
                slot = (struct FORCEVISIBILITYSLOT_s *)((u8 *)entry + 0x24);
                do {
                    u32 flags = slot->flags;
                    s32 masked = flags & 0xC;
                    /* Keep the mask and zero comparison separate in ProDG. */
                    asm("" : "+r"(masked));
                    if (masked == 0) {
                        s32 update = 0;
                        if (entry->flags & 8) {
                            update = 1;
                            if ((scene->save->visibilityBits >> bitIndex) & 1) {
                                visible = 0;
                            } else {
                                visible = 1;
                            }
                        } else if (flags & 3) {
                            visible = flags & 1;
                            update = 1;
                        } else {
                            visible = 0;
                        }
                        if (update != 0 && NuSpecialExists(&slot->special) != 0) {
                            NuSpecialSetVisibility(&slot->special, visible);
                        }
                    }
                    slotIndex++;
                    slot++;
                } while (slotIndex < entry->count);
            }
            if (entry->flags & 8) {
                if ((scene->save->visibilityBits >> bitIndex) & 1) {
                    entry->object->flags |= 0x101;
                }
                bitIndex++;
            }
            entryIndex++;
            entry = (NUFORCEENTRY *)((u8 *)entry + entry->size);
        } while (entryIndex < scene->entryCount);
    }
}

#define PART_FLAGS_LIE (PART_DIE_WHEN_STOPPED | PART_KEEP_OFF_SCREEN | PART_ROTATE_RANDOMLY | PART_IGNORE_TERRAIN)
#define PART_FLAGS_BOUNCE (PART_KEEP_OFF_SCREEN | PART_ROTATE_RANDOMLY)

extern PART_s *AddPart2(ADDPART_s *how);
extern void PartImpact_Brick(PART_s *part);
extern int PartDraw_Flickerer(PART_s *part) asm("fn_8013F1DC");
extern void PartStop_Flickerer(PART_s *part) asm("fn_8013F1B0");
extern float FRAMETIME asm("lbl_80408E9C");
extern ADDPART_s Default_ADDPART asm("lbl_801BB478");
extern NUVEC v010 asm("lbl_801D597C");
extern void MakePartVector(NUVEC *to, NUVEC *way, float size);
extern int qrand_(void) asm("qrand");
extern void NuVecRotateX_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateX");
extern void NuVecRotateZ_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateZ");
extern void NuMtxTranslate_(NUMTX *m, NUVEC *t) asm("NuMtxTranslate");
extern void NuVecAdd_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecAdd");
extern void NuVecMtxRotate_(NUVEC *out, NUVEC *v, NUMTX *m) asm("NuVecMtxRotate");
extern void NuMtxRotateZ(NUMTX *m, int angle) asm("fn_8000E540");
extern void NuMtxRotateY(NUMTX *m, int angle) asm("fn_8000E3C0");
extern void NuMtxSetRotationX_(NUMTX *m, int angle) asm("fn_8000DD40");
extern void NuVecSub_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecSub");
extern NUMTX *NuSpecialGetDrawMtx(NUHSPECIAL *handle);
extern int PlaySfxById(int sfx, NUVEC *position) asm("fn_8006DE5C");
extern int AddFiniteShotPART(int type, NUVEC *position, int shots) asm("fn_80074D14");
extern int AddGameDebris(APIDEBRISSYS *all, int index, NUVEC *position);

void ProcessBlowUpObjects(BLOWUP *blow_up, NUVEC *pos, NUHSPECIAL *special) {
    NUVEC least;
    NUVEC most;
    NUVEC extent;
    NUVEC offset;
    NUVEC velocity;
    NUMTX mtx;
    NUMTX *turned;
    float scale;
    float base;
    int flags;
    int i;

    if (blow_up->debris != -1) {
        AddGameDebris(WORLD->debris, blow_up->debris, pos);
    }
    if (blow_up->part != -1) {
        AddFiniteShotPART(blow_up->part, pos, 1);
    }
    if (blow_up->sfx != -1) {
        PlaySfxById(blow_up->sfx, pos);
    }

    if (blow_up->within_bounds > 0.0f) {
        turned = NuSpecialGetDrawMtx(special);
        NuSpecialGetBounds(special, &least, &most);
        NuVecSub_(&extent, &most, &least);
        scale = blow_up->within_bounds;
        base = (1.0f - scale) * 0.5f;
    } else {
        turned = 0;
        scale = 1.0f;
        base = 1.0f;
    }
    for (i = 0; i < blow_up->count; i++) {
        if ((blow_up->pieces[i].flags & (BLOWUPPIECEF_OFF | BLOWUPPIECEF_ON | BLOWUPPIECEF_OBSTACLE_TRIGGER | BLOWUPPIECEF_FORCE_TRIGGER)) == 0) {
            NuMtxSetRotationX_(&mtx, qrand_());
            NuMtxRotateY(&mtx, qrand_());
            NuMtxRotateZ(&mtx, qrand_());

            if (blow_up->within_bounds > 0.0f) {
                offset.x = least.x + (extent.x * base) + (extent.x * (qrand_() * (1.0f / 65535.0f)) * scale);
                offset.y = least.y + (extent.y * base) + (extent.y * (qrand_() * (1.0f / 65535.0f)) * scale);
                offset.z = least.z + (extent.z * base) + (extent.z * (qrand_() * (1.0f / 65535.0f)) * scale);
                NuVecMtxRotate_(&offset, &offset, turned);
                NuVecAdd_((NUVEC *)&mtx._30, &offset, pos);
            } else {
                NuMtxTranslate_(&mtx, pos);
            }
            if (blow_up->flags & BLOWUPF_SPHERE) {
                velocity.x = velocity.z = 0.0f;
                velocity.y = 2.0f * (qrand_() * (1.0f / 65535.0f));
                NuVecRotateZ_(&velocity, &velocity, qrand_());
                NuVecRotateX_(&velocity, &velocity, qrand_());
            } else {
                MakePartVector(&velocity, &v010, blow_up->magnitude);
            }

            if (blow_up->flags & BLOWUPF_NO_TERRAIN) {
                flags = PART_FLAGS_LIE;
            } else {
                flags = PART_FLAGS_BOUNCE;
            }
            {
                ADDPART_s part = Default_ADDPART;

                part.mtx = &mtx;
                part.velocity = &velocity;
                part.radius = 0.075f;
                part.hit_radius = 0.075f;
                part.gravity = blow_up->gravity;
                part.gobj = 0;
                part.special = &blow_up->pieces[i].special;
                part.flags = flags;
                part.time = FRAMETIME;
                part.stop_fn = PartStop_Flickerer;
                part.draw_fn = PartDraw_Flickerer;
                part.impact_fn = PartImpact_Brick;
                AddPart2(&part);
            }
        }
    }
}

extern uint64 LevForceBlownUp[6] asm("lbl_803ED4B0");
extern void UpdateExplosion_Bang(EXPLOSION *blast);
extern void AddExplosion(NUVEC *position, float radius, float duration, GameObject_s *owner, int debris,
    void (*update)(EXPLOSION *), int push);
extern void PickupMiniPiece(NUVEC *pos);
extern BLOWUP *FindForceBlowUp(worldinfo_s *world, force_s *force, int *number) asm("fn_801276E4");
extern NUVEC v000 asm("lbl_801D5964");
extern int ReleaseHearts_(void) asm("ReleaseHearts");
extern void AddCoins(int count, int hearts, NUVEC *position, NUVEC *direction, float unused, int player, float speed,
    float floor, GameObject_s *target, int random) asm("fn_8013CBAC");
extern int VehicleArea asm("lbl_8040AFB8");

static inline void AddForceCoins(force_s *force, int player_ix) {
    int count;

    if (!(VehicleArea && (int)((LevForceBlownUp[force->index / 64] >> (force->index & 63)) & 1)) && !force->paid) {
        if (force->info->coins > 0 || force->info->hearts) {
            count = force->info->coins;
            AddCoins(count, ReleaseHearts_(), &force->centre, &force->info->coin_dir.x, 5.0f, player_ix,
                force->info->coin_speed, NO_GROUND,
                0, force->info->coins_random);
        }
        force->paid = 1;
    }
}

void BlowUpForceObject(force_s *force, int effects, int player_ix) {
    NUMTX mtx;
    NUVEC velocity;
    NUVEC push;
    NUVEC offset;
    NUVEC least;
    NUVEC most;
    NUVEC extent;
    BLOWUP *blow_up;
    int number = -1;
    NUMTX *turned = 0;
    float base = 0.0f;
    float scale = 0.0f;
    int index;
    int was_blown_up;
    int part_flags;
    int flags = force->flags;
    int i;

    if (WORLD->no_force) {
        return;
    }

    index = force->index;
    was_blown_up = LevForceBlownUp[index / 64] & ((int64)1 << (index & 63));
    WORLD->progress->blown_up_force[force->index / 64] |= (int64)1 << (force->index % 64);
    NuSpecialSetVisibility_(&force->special, 0);
    force->flags = (force->flags & ~(FORCEOBJ_MOVING | FORCEOBJ_USED)) | FORCEOBJ_DONE | FORCEOBJ_FINISHED;

    if (NuSpecialExists_(&force->decal)) {
        NuSpecialSetVisibility_(&force->decal, 1);
        force->decal_time = 0.1f;
        *INSTANCE_PLACE(&force->decal) = v000;
    }
    if (force->user) {
        push = force->user->api.velocity;
    } else {
        push = v000;
    }
    blow_up = FindForceBlowUp(WORLD, force, &number);
    if (blow_up) {

        if (effects) {
            if (blow_up->debris != -1) {
                AddGameDebris(WORLD->debris, blow_up->debris, &force->pos);
            }
            if (blow_up->part != -1) {
                AddFiniteShotPART(blow_up->part, &blow_up->force->pos, 1);
            }
            if (blow_up->sfx != -1) {
                PlaySfxById(blow_up->sfx, &blow_up->force->pos);
            }
            if (blow_up->within_bounds > 0.0f) {
                turned = NuSpecialGetDrawMtx(&force->special);
                NuSpecialGetBounds(&force->special, &least, &most);
                NuVecSub_(&extent, &most, &least);
                scale = blow_up->within_bounds;
                base = (1.0f - scale) * 0.5f;
            }
        }
        for (i = 0; i < blow_up->count; i++) {
            if ((blow_up->pieces[i].flags & (BLOWUPPIECEF_OBSTACLE_TRIGGER | BLOWUPPIECEF_FORCE_TRIGGER)) == 0) {

                if (blow_up->pieces[i].flags & (BLOWUPPIECEF_OFF | BLOWUPPIECEF_ON)) {
                    if (NuSpecialExists_(&blow_up->pieces[i].special)) {
                        NuSpecialSetVisibility_(&blow_up->pieces[i].special,
                            !(blow_up->pieces[i].flags & BLOWUPPIECEF_OFF));
                    }
                } else if (effects) {

                    NuMtxSetRotationX_(&mtx, qrand_());
                    NuMtxRotateY(&mtx, qrand_());
                    NuMtxRotateZ(&mtx, qrand_());
                    if (blow_up->within_bounds > 0.0f) {
                        offset.x = least.x + (extent.x * base) + (extent.x * (qrand_() * (1.0f / 65535.0f)) * scale);
                        offset.y = least.y + (extent.y * base) + (extent.y * (qrand_() * (1.0f / 65535.0f)) * scale);
                        offset.z = least.z + (extent.z * base) + (extent.z * (qrand_() * (1.0f / 65535.0f)) * scale);
                        NuVecMtxRotate_(&offset, &offset, turned);
                        NuVecAdd_((NUVEC *)&mtx._30, &offset, &force->pos);
                    } else {
                        NuMtxTranslate_(&mtx, &force->pos);
                    }
                    if (blow_up->flags & BLOWUPF_SPHERE) {
                        velocity.x = velocity.z = 0.0f;
                        velocity.y = 2.0f * (qrand_() * (1.0f / 65535.0f));
                        NuVecRotateZ_(&velocity, &velocity, qrand_());
                        NuVecRotateX_(&velocity, &velocity, qrand_());
                    } else if (blow_up->magnitude != 1.0f) {
                        MakePartVector(&velocity, &force->info->coin_dir, blow_up->magnitude);
                    } else {
                        MakePartVector(&velocity, &force->info->coin_dir, force->info->coin_speed);
                    }

                    if (blow_up->player_speed != 0.0f) {
                        velocity.x += push.x * blow_up->player_speed;
                        velocity.y += push.y * blow_up->player_speed;
                        velocity.z += push.z * blow_up->player_speed;
                    }
                    if (blow_up->flags & BLOWUPF_NO_TERRAIN) {
                        part_flags = PART_FLAGS_LIE;
                    } else {
                        part_flags = PART_FLAGS_BOUNCE;
                    }

                    {
                        ADDPART_s part = Default_ADDPART;

                        part.mtx = &mtx;
                        part.velocity = &velocity;
                        part.radius = 0.075f;
                        part.hit_radius = 0.075f;
                        part.gravity = blow_up->gravity;
                        part.gobj = 0;
                        part.special = &blow_up->pieces[i].special;
                        part.flags = part_flags;
                        part.time = FRAMETIME;
                        part.stop_fn = PartStop_Flickerer;
                        part.draw_fn = PartDraw_Flickerer;
                        part.impact_fn = PartImpact_Brick;
                        AddPart2(&part);
                    }
                }
            }
        }

        if (effects) {
            if (!was_blown_up && (blow_up->flags & BLOWUPF_MINIKIT) && !(flags & (FORCEOBJ_DONE | FORCEOBJ_FINISHED))) {
                PickupMiniPiece(&blow_up->force->pos);
            }
            if (blow_up->flags & BLOWUPF_EXPLOSION) {
                AddExplosion(&blow_up->force->pos, blow_up->explode_radius, 0.5f, 0, -1, UpdateExplosion_Bang,
                    blow_up->flags & BLOWUPF_PUSH_EXPLOSION);
            }
            if (force->complete_sfx != -1) {
                PlaySfxById(force->complete_sfx, &force->centre);
            }
        }
        if ((blow_up->flags & BLOWUPF_MINIKIT) && number != -1) {
            WORLD->progress->minikits |= 1 << number;
        }
    }

    if (effects) {
        AddForceCoins(force, player_ix);
    }
    LevForceBlownUp[index / 64] |= (int64)1 << (index & 63);
}

void DrawBlowUpMiniKits(NUFORCESCENE *scene)
{
    NUFORCEENTRY *entry;
    s32 i;
    u16 phase;
    u16 angle;

    if (lbl_8040AFB8 != 0 && scene->unk57C == 0 && (entry = scene->entries) != NULL) {
        i = 0;
        phase = (s32)(NuFmod(lbl_803E8394[0], 4.0f) * 0.25f * 65536.0f);
        angle = (s32)(NuSinApprox(phase * 2) * 1.82e+03f);
        for (; i < scene->entryCount; i++, entry = (NUFORCEENTRY *)((u8 *)entry + entry->size)) {
            if (entry->flags & 8) {
                NUFORCEOBJECT *object = entry->object;

                if ((object->flags & 0x101) == 0 && object->unkC0 != 0) {
                    Draw3DObject(0xea, &object->position, angle, phase, 0,
                                lbl_80409978, lbl_80409978, lbl_80409978, 2);
                }
            }
        }
    }
}

extern u8 lbl_8040052C[0xC0];
extern void fn_80013268(struct nuhspecial_s *, s32);
extern void fn_80126E74(s32);

static inline void ForceDetachObject(NUFORCEOBJECT *object) {
    if (object != NULL) {
        if (object->actor != NULL) {
            if (!(object->flags & 0x80) && (object->actor->flags20C & 0x01000000) && !(object->flags & 1)) {
                NewBuzz(*object->actor->player->unk61C, 0.1f);
            }
            EndForce(object->actor, 0);
            object->actor->player->object = NULL;
            object->actor = NULL;
        }
        object->flags &= ~2;
        object->flags &= ~8;
        object->flags &= ~0x10;
        object->flags &= ~0x20;
        object->flags &= ~0x40;
        object->flags &= ~0x80;
        object->flags |= 1;
    }
}

void fn_8012184C(s32 pad0, NUFORCEOBJECT *object) {
    s16 sp8[0x180];
    s32 sp308[0x180];
    struct NUFORCEGROUP_s *group;
    struct nuinstanim_s *anim;
    s32 i = 0;
    NUFORCEOBJECT *child = NULL;
    s32 doneCount;

    if (NuSpecialGetVisibility(&object->special) != 0) {
        group = object->group;
        anim = NuSpecialGetInstAnim(&object->special);
        memset(sp8, 0, sizeof(sp8));
        memset(sp308, 0, sizeof(sp308));
        if (object->params->unk34 & 0x90000000) {
            lbl_8040052C[object->params->index] = 1;
        }
        if (anim != NULL && group->count > 0) {
            if (object->flags & 1) {
                if (object->actor != NULL) {
                    if ((object->actor->player->unk61C[1] & 0x80) || object->actor->player->state == 9) {
                        return;
                    }
                } else if (object->flags & 2) {
                    object->flags &= ~3;
                }
                if (!(object->flags & 2)) {
                    fn_80126E74((s32)object);
                }
                if (object->params->unk20 > 0.0f) {
                    doneCount = 0;
                    for (i = 0; i < group->count; i++) {
                        child = group->items[i];
                        if (sp308[(s16)child->unkAC] == 0) {
                            child->timer -= lbl_80408E9C;
                            sp308[(s16)child->unkAC] = 1;
                            if (child->timer <= 0.0f) {
                                doneCount++;
                            }
                        }
                    }
                    if (doneCount == group->count) {
                        for (i = 0; i < group->count; i++) {
                            child = group->items[i];
                            ForceDetachObject(child);
                            child->flags &= 0xFEFE;
                            anim = NuSpecialGetInstAnim(&child->special);
                            if (anim != NULL) {
                                anim->flags |= 0x80000000;
                                anim->tfactor = -*(f32 *)((u8 *)anim + 0x54);
                                child->rate = 0.0f;
                            }
                        }
                    }
                } else {
                    for (i = 0; i < group->count; i++) {
                        child = group->items[i];
                        ForceDetachObject(child);
                        child->flags &= 0xFEFE;
                        anim = NuSpecialGetInstAnim(&child->special);
                        if (anim != NULL) {
                            anim->flags |= 0x80000000;
                            anim->tfactor = -*(f32 *)((u8 *)anim + 0x54);
                            child->rate = 0.0f;
                        }
                    }
                }
            } else if ((object->params->unk34 & 0x90000000) && !(object->flags & 3)) {
                if ((anim->flags & 0x80000000) == 0 && anim->ltime > 1.0f && object->actor == NULL) {
                    for (i = 0; i < group->count; i++) {
                        child = group->items[i];
                        anim = NuSpecialGetInstAnim(&child->special);
                        if (anim != NULL) {
                            child->flags &= ~1;
                            anim->flags |= 0x80000000;
                            anim->tfactor = -*(f32 *)((u8 *)anim + 0x54);
                            child->rate = -1.0f;
                        }
                    }
                } else if ((anim->flags & 0x80000000) == 0) {
                    if (!(object->flags & 0x4000) && anim->ltime <= 1.0f) {
                        object->flags |= 0x4000;
                        if (object->slotIds[2] != -1) {
                            fn_8006DE5C(object->slotIds[2], (u8 *)object + 0xD4);
                        }
                        lbl_804005EC[(s16)object->unkAC] = 0;
                        lbl_80400BEC[(s16)object->unkAC] = 0;
                    }
                    {
                        s32 validCount;
                        doneCount = 0;
                        validCount = 0;
                        for (i = 0; i < group->count; i++) {
                            child = group->items[i];
                            if (NuSpecialGetVisibility(&child->special) != 0) {
                                validCount++;
                            }
                            anim = NuSpecialGetInstAnim(&child->special);
                            if (anim != NULL && anim->ltime > 1.0f) {
                                doneCount++;
                            }
                        }
                        anim = NuSpecialGetInstAnim(&child->special);
                        if (doneCount == validCount && validCount != 0) {
                            if (!(group->items[0]->flags & 2)) {
                                for (i = 0; i < group->count; i++) {
                                    child = group->items[i];
                                    anim->flags |= 0x80000000;
                                    anim->tfactor = -*(f32 *)((u8 *)anim + 0x54);
                                    child->rate = 0.0f;
                                }
                            } else {
                                for (i = 0; i < group->count; i++) {
                                    child = group->items[i];
                                    child->flags &= ~3;
                                    anim = NuSpecialGetInstAnim(&child->special);
                                    if (anim != NULL) {
                                        f32 *data = child->special.scene->instanim_data[anim->anim_ix];
                                        if (data != NULL) {
                                            if (anim->ltime >= *data) {
                                                ForceDetachObject(child);
                                            }
                                            anim->tfactor = -*(f32 *)((u8 *)anim + 0x54);
                                        }
                                    }
                                    child->rate = 0.0f;
                                }
                            }
                        }
                    }
                } else if ((NuSpecialGetInstAnim(&object->special)->flags & 0x80000000) != 0) {
                    for (i = 0; i < group->count; i++) {
                        child = group->items[i];
                        if (sp8[(s16)child->unkAC] == 0) {
                            anim = NuSpecialGetInstAnim(&child->special);
                            if (anim != NULL && (anim->flags & 0x80000000) != 0) {
                                fn_80013268(&child->special, 1);
                            } else {
                                fn_80013268(&child->special, 0);
                            }
                            if (!(child->flags & 3) && anim != NULL && (anim->flags & 0x80000000) != 0) {
                                if (SCENE_G->unk198 == 0x39 && lbl_803EAEC4[0] != NULL
                                    && object->params->index == lbl_803EAEC4[0]->params->index) {
                                    if (child->rate > 0.0f) {
                                        child->rate = 0.0f;
                                    } else {
                                        if (child->rate > -1.0f) {
                                            child->rate -= lbl_80408E9C * 5.0f;
                                            if (child->rate < -1.0f) {
                                                child->rate = -1.0f;
                                            }
                                        } else if (child->rate < -1.0f) {
                                            child->rate += lbl_80408E9C * 5.0f;
                                            if (child->rate > -1.0f) {
                                                child->rate = -1.0f;
                                            }
                                        }
                                    }
                                } else {
                                    if (child->rate > -1.0f) {
                                        child->rate -= lbl_80408E9C * 5.0f;
                                        if (child->rate < -1.0f) {
                                            child->rate = -1.0f;
                                        }
                                    } else if (child->rate < -1.0f) {
                                        child->rate += lbl_80408E9C * 5.0f;
                                        if (child->rate > -1.0f) {
                                            child->rate = -1.0f;
                                        }
                                    }
                                }
                                anim->tfactor = *(f32 *)((u8 *)anim + 0x54) * child->rate;
                                sp8[(s16)child->unkAC] = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}

void UpdateProximityObject(void *unused, NUFORCEOBJECT *object)
{
    struct nuhspecial_s *special;
    struct NUFORCEACTOR_s *actor;
    s32 judder = 0;
    f32 amount = 0.0f;

    if ((object->flags & 0x100) == 0) {
        special = &object->special;

        if (NuSpecialExists(special) != 0 && NuSpecialGetInstAnim(special) != NULL) {
            struct nuinstanim_s *anim = NuSpecialGetInstAnim(special);
            f32 limit = *object->special.scene->instanim_data[anim->anim_ix];

            if (anim->ltime >= limit) {
                actor = object->actor;
                if (actor != NULL) {
                    goto hasActor;
                }
                goto noActor;
            } else {
                f32 normalRate = 1.0f;
                f32 rate;

                anim->flags |= 0x80000000;
                rate = object->rate;
                if (rate > normalRate) {
                    object->rate = rate - lbl_80408E9C * 5.0f;
                    if (object->rate < normalRate) {
                        object->rate = normalRate;
                    }
                } else if (rate < normalRate) {
                    object->rate = lbl_80408E9C * 5.0f + rate;
                    if (object->rate > normalRate) {
                        object->rate = normalRate;
                    }
                }
                *(f32 *)((u8 *)anim + 0x40) = *(f32 *)((u8 *)anim + 0x54) * object->rate;
            }
        } else {
            f32 zero = 0.0f;

            if (object->params->unk20 > zero) {
                s32 index;

                object->timer -= lbl_80408E9C;
                if (object->timer <= zero) {
                    actor = object->actor;
                    if (actor != NULL) {
hasActor:
                        index = actor->unk284;
                    } else {
noActor:
                        index = -1;
                    }
                    BlowUpForceObject(object, 1, index);
                    judder = 1;
                }
            } else {
                s32 index = object->actor != NULL ? object->actor->unk284 : -1;

                BlowUpForceObject(object, 1, index);
                judder = 1;
            }
        }
    }
    if (judder) {
        if (lbl_8040AFB8 != 0) {
            amount = -0.4f;
        } else {
            amount = -0.2f;
        }
        JudderGameCamera(MenuHeader, 2, 0, amount);
    }
}

/* Pool of asm-only fn_8012228C (retail .rodata 0x801ACC80..0x801ACCA0). */
static const u32 unk_801ACC80[8] = { 0, 0x41200000, 0x3F800000, 0x40A00000, 0xBF800000, 0x3F000000, 0x43300000, 0x80000000 };

void fn_801236A8(s32 slot, NUFORCEOBJECT *object, s16 *done) {
    s32 sound = SCENE_G->sounds[object->params->soundBits >> 28];

    if (sound != -1) {
        if (fn_8006DEB8(sound) != 0) {
            if (done[object->params->index] != 0) {
                return;
            }
            fn_8006DE5C(SCENE_G->sounds[object->params->soundBits >> 28], FORCE_SOUND_POS(object));
        } else {
            if (lbl_804005EC[slot] != 0) {
                return;
            }
            fn_8006DE5C(SCENE_G->sounds[object->params->soundBits >> 28], FORCE_SOUND_POS(object));
            lbl_804005EC[slot] = 1;
            return;
        }
    } else {
        if (done[object->params->index] != 0) {
            return;
        }
        fn_8006DCD4((const char *)(s32 *)"LegoForm", object->unkC1 + 0x13);
    }
    done[object->params->index] = 1;
}

s32 fn_801237E4(s32 slot, NUFORCEOBJECT *object, s16 *done) {
    struct nuinstanim_s *anim;
    s32 sound;
    s32 isSmash = object->params->unk4 == 0x19;

    if (!isSmash && ((object->params->unk34 & 0x90000000) == 0 || (object->params->unk14 & 0x400000) != 0)) {
        return 0;
    }
    anim = NuSpecialGetInstAnim(&object->special);
    if (anim != NULL || object->params->unk4 == 0x19) {
        s32 id = object->slotIds[0];
        sound = id;
        if (id != -1) {
            if ((anim != NULL && anim->flags < 0) || isSmash == 1) {
                if ((anim != NULL && anim->ltime > 1.0f) || isSmash == 1) {
                    if (fn_8006DEB8(sound) != 0) {
                        if (object->params->unk4 == 8) {
                            if (done[object->params->index] == 0) {
                                fn_8006DE5C(object->slotIds[0], FORCE_SOUND_POS(object));
                                done[object->params->index] = 1;
                            }
                        } else {
                            fn_8006DE5C(object->slotIds[0], (void *)(object->unkC1 + 0x13));
                        }
                    } else if (object->params->unk4 == 8) {
                        if (lbl_80400BEC[object->params->index] == 0) {
                            fn_8006DE5C(object->slotIds[0], FORCE_SOUND_POS(object));
                            lbl_80400BEC[object->params->index] = 1;
                        }
                    } else if (lbl_804005EC[slot] == 0) {
                        fn_8006DE5C(object->slotIds[0], (void *)(object->unkC1 + 0x13));
                        lbl_804005EC[slot] = 1;
                    }
                }
            } else if (anim != NULL) {
                sound = anim->flags < 0;
                if (sound == 0) {
                    if (object->params->unk4 == 8) {
                        lbl_80400BEC[object->params->index] = sound;
                    } else {
                        lbl_804005EC[slot] = sound;
                    }
                }
            }
        } else {
            u32 bits = object->params->soundBits;
            if ((bits & 0xF0000000) != 0x30000000 && anim != NULL) {
                sound = anim->flags < 0;
                if (sound != 0) {
                    if (anim->ltime > 1.0f) {
                        if (object->params->unk4 == 8) {
                            fn_801236A8(slot, object, done);
                        } else if (SCENE_G->sounds[bits >> 28] != -1) {
                            if (fn_8006DEB8(SCENE_G->sounds[bits >> 28]) != 0) {
                                fn_8006DE5C(SCENE_G->sounds[object->params->soundBits >> 28], (void *)(object->unkC1 + 0x13));
                            } else if (lbl_804005EC[slot] == 0) {
                                fn_8006DE5C(SCENE_G->sounds[object->params->soundBits >> 28], (void *)(object->unkC1 + 0x13));
                                lbl_804005EC[slot] = 1;
                            }
                        } else {
                            fn_8006DCD4((const char *)(s32 *)"LegoForm", (void *)(object->unkC1 + 0x13));
                        }
                    }
                } else {
                    if (object->params->unk4 == 8) {
                        lbl_80400BEC[object->params->index] = sound;
                    } else {
                        lbl_804005EC[slot] = sound;
                    }
                }
            }
        }
    }
    return 1;
}

void fn_80123B34(NUFORCEOBJECT *arg0) {
    NUFORCEOBJECT *object;
    struct nuinstanim_s *anim;
    struct NUFORCEGROUP_s *group;
    f32 step;
    f32 end;
    f32 value;
    s32 i = 0;
    s32 played = 0;

    group = arg0->group;
    if (i < group->count) {
        do {
            object = group->items[i];
            if (arg0->flags & 2) {
                object->flags = object->flags | 0x1002;
            } else {
                object->flags = object->flags & 0xEFFD;
            }
            anim = NuSpecialGetInstAnim(&object->special);
            if (anim != NULL) {
                f32 zero = 0.0f;
                end = anim->ltime;
                lbl_80409980 = (1.0f / (*object->special.scene->instanim_data[anim->anim_ix] - 1.0f))
                    * (end - 1.0f);
                if ((object->params->unk34 & 0xB0000000) && anim->flags >= 0 && end > 1.0f) {
                    if (!(object->flags & 1)) {
                        value = object->params->unk20;
                        if (value > zero) {
                            object->timer = value;
                        }
                        if (!(object->params->unk14 & 0x100000)) {
                            if (object != NULL) {
                                if (object->actor != NULL) {
                                    if (!(object->flags & 0x80) && (object->actor->flags20C & 0x01000000)
                                        && !(object->flags & 1)) {
                                        NewBuzz(*object->actor->player->unk61C, 0.1f);
                                    }
                                    EndForce(object->actor, 0);
                                    object->actor->player->object = NULL;
                                    object->actor = NULL;
                                }
                                object->flags = (object->flags & 0xFF05) | 1;
                            }
                            if (object->params->unk20 == zero) {
                                object->flags = object->flags | 0x100;
                            }
                        } else {
                            object->flags = object->flags | 1;
                        }
                        if (lbl_8040AFB8 == 0 || !((u32)(lbl_803ED4B0[(s16)object->unkAC >> 6] >> (object->unkAC & 0x3F)) & 1)) {
                            if (object->unkAF == 0) {
                                if (object->params->unk24 > 0 || object->params->unk28 != 0) {
                                    fn_8013CBAC(object->params->unk24, ReleaseHearts(), (u8 *)object + 0xD4,
                                                (u8 *)object->params + 0x38, -1, 0,
                                                (object->params->unk14 >> 0x13) & 1, 5.0f,
                                                object->params->unk44, 2.0e+06f);
                                }
                                object->unkAF = 1;
                            }
                        }
                        if (arg0->slotIds[1] != -1 && played == 0) {
                            played = 1;
                            fn_8006DE5C(arg0->slotIds[1], (u8 *)arg0 + 0xD4);
                        }
                    }
                } else if (!(object->flags & 1)) {
                    step = 5.0f;
                    object->flags = object->flags & 0xBFFF;
                    anim->flags |= 0x80000000;
                    if (SCENE_G->unk198 == 0x39 && lbl_803EAEC4[0] != NULL && arg0 == lbl_803EAEC4[0]) {
                        object->rate = 1.0f;
                    } else {
                        value = object->rate;
                        if (value > 1.0f) {
                            object->rate = value - lbl_80408E9C * step;
                            if (object->rate < 1.0f) {
                                object->rate = 1.0f;
                            }
                        } else if (value < 1.0f) {
                            object->rate = lbl_80408E9C * step + value;
                            if (object->rate > 1.0f) {
                                object->rate = 1.0f;
                            }
                        }
                    }
                    anim->tfactor = *(f32 *)((u8 *)anim + 0x54) * object->rate;
                }
            }
            i++;
        } while (i < group->count);
    }
}

extern f32 lbl_8040998C;
void IncStackHeight(NUFORCEOBJECT *object, NUFORCESLOT *slots, s32 index, s32 mode);
void DecStackHeight(NUFORCEOBJECT *object, NUFORCESLOT *slots, s32 index, s32 mode);

extern f32 lbl_80409988;
extern s16 lbl_8040049C[][8];
extern s16 lbl_8040051C[];
extern f32 lbl_80409984;

static inline void ForceResetGroup(NUFORCEOBJECT *arg0)
{
    s32 count;
    s32 i;
    register struct NUFORCEOBJECTPARAMS_s *params asm("r10");
    arg0->unkBE[0] = 0;
    params = arg0->params;
    count = 0;
    /* The loop index starts as a copy of the zero count. */
    asm("" : "+r"(count));
    i = count;
    for (; i < lbl_8040051C[arg0->params->index]; i++, params = arg0->params) {
        NUFORCEOBJECT *obj = &SCENE_G->objects[lbl_8040049C[params->index][i]];
        if (obj != NULL && obj->unkBE[0] == 0) {
            count++;
        }
    }
    if (count == ((NUFORCESLOT *)SCENE_G->groups)[arg0->params->index].unk2) {
        ((NUFORCESLOT *)SCENE_G->groups)[arg0->params->index].state = 0;
    }
    ((NUFORCESLOT *)SCENE_G->groups)[arg0->params->index].unk10 = 0;
}

void fn_80123E98(NUFORCEOBJECT *arg0, f32 *arg1) {
    struct nuinstanim_s *anim;
    f32 end;
    f32 ltime;
    f32 val = 0.0f;
    s16 idx;

    anim = NuSpecialGetInstAnim(&arg0->special);
    idx = *(s16 *)((s8 *)arg0->params + 0xA);
    end = *arg0->special.scene->instanim_data[anim->anim_ix];
    if (idx > -1) {
        if (arg0->flags & 0x80) {
            val = arg0->savedTimer;
        } else {
            val = ((NUFORCESLOT *)SCENE_G->groups)[idx].timer;
        }
    }
    ltime = anim->ltime;
    lbl_80409984 = (1.0f / (end - 1.0f)) * (ltime - 1.0f);
    if (anim->flags >= 0 && ltime > 1.0f) {
        if (!(arg0->flags & 1)) {
            s32 mode = arg0->params->unk4;
            if (mode == 0xA || mode == 0x14 || mode == 0x15 || mode == 0x16 || mode == 0x17 || mode == 0x18) {
                IncStackHeight(arg0, (NUFORCESLOT *)SCENE_G->groups, (s32)idx, arg0->params->unk4);
            } else {
                arg0->timer = arg0->params->unk20;
            }
            if (!(arg0->params->unk14 & 0x100000)) {
                if (arg0 != NULL) {
                    if (arg0->actor != NULL) {
                        if (!(arg0->flags & 0x80) && (arg0->actor->flags20C & 0x01000000) && !(arg0->flags & 1)) {
                            NewBuzz(*arg0->actor->player->unk61C, 0.1f);
                        }
                        EndForce(arg0->actor, 0);
                        arg0->actor->player->object = NULL;
                        arg0->actor = NULL;
                    }
                    arg0->flags = (arg0->flags & 0xFF05) | 1;
                }
                if (lbl_8040AFB8 == 0 || !((u32)(lbl_803ED4B0[(s16)arg0->unkAC / 64] >> (arg0->unkAC & 0x3F)) & 1)) {
                    if (arg0->unkAF == 0) {
                        if (arg0->params->unk24 > 0 || arg0->params->unk28 != 0) {
                            fn_8013CBAC(arg0->params->unk24, ReleaseHearts(), (u8 *)arg0 + 0xD4,
                                        (u8 *)arg0->params + 0x38, -1, 0,
                                        (arg0->params->unk14 >> 0x13) & 1, 5.0f,
                                        arg0->params->unk44, 2.0e+06f);
                        }
                        arg0->unkAF = 1;
                    }
                }
                if (arg0->slotIds[1] != -1) {
                    fn_8006DE5C(arg0->slotIds[1], &arg0->unkC1[0x13]);
                }
            }
            ForceResetGroup(arg0);
        }
        arg0->flags &= 0xFFFD;
        return;
    }
    if (!(arg0->flags & 1)) {
        f32 rate;
        anim->flags |= 0x80000000;
        rate = arg0->rate;
        if (rate > 1.0f) {
            arg0->rate = rate - lbl_80408E9C * 5.0f;
            if (arg0->rate < 1.0f) {
                arg0->rate = 1.0f;
            }
        } else if (rate < 1.0f) {
            arg0->rate = lbl_80408E9C * 5.0f + rate;
            if (arg0->rate > 1.0f) {
                arg0->rate = 1.0f;
            }
        }
        *arg1 = 0.0f;
        {
            s32 mode = arg0->params->unk4;
            if (mode == 0xA || mode == 0x14 || mode == 0x15 || mode == 0x16 || mode == 0x17 || mode == 0x18) {
                *arg1 = lbl_80409984 * val;
            }
        }
        anim->tfactor = *(f32 *)((s8 *)anim + 0x54) * arg0->rate;
        if (NuSpecialExists((struct nuhspecial_s *)arg0->unk34) != 0) {
            anim = NuSpecialGetInstAnim((struct nuhspecial_s *)arg0->unk34);
            if (anim != NULL) {
                s32 mode;
                anim->flags |= 0x80000000;
                anim->tfactor = *(f32 *)((s8 *)anim + 0x54) * arg0->rate;
                mode = arg0->params->unk4;
                if (mode != 0xA && mode != 0x16) {
                    NUFORCEPOSOBJ *posObj = (NUFORCEPOSOBJ *)fn_80013550((s32)arg0->unk34);
                    s32 mode2 = arg0->params->unk4;
                    f32 offset = *arg1;
                    posObj->pos = *(struct nuvec_s *)(arg0->unk34 + 0xC);
                    switch (mode2) {
                    case 20:
                        posObj->pos.x += offset;
                        break;
                    case 21:
                        posObj->pos.x -= offset;
                        break;
                    case 10:
                        posObj->pos.y += offset;
                        break;
                    case 22:
                        posObj->pos.y -= offset;
                        break;
                    case 23:
                        posObj->pos.z += offset;
                        break;
                    case 24:
                        posObj->pos.z -= offset;
                        break;
                    }
                }
            }
        }
        arg0->unkBE[0] = 1;
        arg0->flags &= 0xBFFF;
        ((NUFORCESLOT *)SCENE_G->groups)[arg0->params->index].state = 3;
    }
}

void fn_80124438(NUFORCEOBJECT *arg0, f32 *arg1) {
    struct nuinstanim_s *anim;
    f32 end;
    f32 ltime;
    f32 val = 0.0f;
    s16 idx;

    anim = NuSpecialGetInstAnim(&arg0->special);
    idx = *(s16 *)((s8 *)arg0->params + 0xA);
    end = *arg0->special.scene->instanim_data[anim->anim_ix];
    if (idx > -1) {
        if (arg0->flags & 0x80) {
            val = arg0->savedTimer;
        } else {
            val = ((NUFORCESLOT *)SCENE_G->groups)[idx].timer;
        }
    }
    ltime = anim->ltime;
    lbl_80409988 = (1.0f / (end - 1.0f)) * (ltime - 1.0f);
    if (anim->flags >= 0 && ltime <= 1.0f) {
        if (!(arg0->flags & 1)) {
            s32 mode = arg0->params->unk4;
            if (mode == 0xA || mode == 0x14 || mode == 0x15 || mode == 0x16 || mode == 0x17 || mode == 0x18) {
                DecStackHeight(arg0, (NUFORCESLOT *)SCENE_G->groups, (s32)idx, arg0->params->unk4);
                *(s8 *)&arg0->savedCount = -1;
            } else {
                arg0->timer = arg0->params->unk20;
            }
            if (!(arg0->params->unk14 & 0x100000)) {
                if (arg0 != NULL) {
                    if (arg0->actor != NULL) {
                        if (!(arg0->flags & 0x80) && (arg0->actor->flags20C & 0x01000000) && !(arg0->flags & 1)) {
                            NewBuzz(*arg0->actor->player->unk61C, 0.1f);
                        }
                        EndForce(arg0->actor, 0);
                        arg0->actor->player->object = NULL;
                        arg0->actor = NULL;
                    }
                    arg0->flags = (arg0->flags & 0xFF05) | 1;
                }
                arg0->flags &= 0xFFFE;
                if (arg0->slotIds[1] != -1) {
                    fn_8006DE5C(arg0->slotIds[1], &arg0->unkC1[0x13]);
                }
            }
            ForceResetGroup(arg0);
        }
        arg0->flags &= 0xFFFD;
        return;
    }
    if (!(arg0->flags & 1)) {
        f32 rate;
        anim->flags |= 0x80000000;
        rate = arg0->rate;
        if (rate > -1.0f) {
            arg0->rate = rate - lbl_80408E9C * 5.0f;
            if (arg0->rate < -1.0f) {
                arg0->rate = -1.0f;
            }
        } else if (rate < -1.0f) {
            arg0->rate = lbl_80408E9C * 5.0f + rate;
            if (arg0->rate > -1.0f) {
                arg0->rate = -1.0f;
            }
        }
        *arg1 = 0.0f;
        {
            s32 mode = arg0->params->unk4;
            if (mode == 0xA || mode == 0x14 || mode == 0x15 || mode == 0x16 || mode == 0x17 || mode == 0x18) {
                *arg1 = lbl_80409988 * val;
            }
        }
        anim->tfactor = *(f32 *)((s8 *)anim + 0x54) * arg0->rate;
        if (NuSpecialExists((struct nuhspecial_s *)arg0->unk34) != 0) {
            anim = NuSpecialGetInstAnim((struct nuhspecial_s *)arg0->unk34);
            if (anim != NULL) {
                s32 mode;
                anim->flags |= 0x80000000;
                anim->tfactor = *(f32 *)((s8 *)anim + 0x54) * arg0->rate;
                mode = arg0->params->unk4;
                if (mode != 0xA && mode != 0x16) {
                    NUFORCEPOSOBJ *posObj = (NUFORCEPOSOBJ *)fn_80013550((s32)arg0->unk34);
                    s32 mode2 = arg0->params->unk4;
                    f32 offset = *arg1;
                    posObj->pos = *(struct nuvec_s *)(arg0->unk34 + 0xC);
                    switch (mode2) {
                    case 20:
                        posObj->pos.x += offset;
                        break;
                    case 21:
                        posObj->pos.x -= offset;
                        break;
                    case 10:
                        posObj->pos.y += offset;
                        break;
                    case 22:
                        posObj->pos.y -= offset;
                        break;
                    case 23:
                        posObj->pos.z += offset;
                        break;
                    case 24:
                        posObj->pos.z -= offset;
                        break;
                    }
                }
            }
        }
        arg0->unkBE[0] = 1;
        arg0->flags &= 0x7FFF;
        ((NUFORCESLOT *)SCENE_G->groups)[arg0->params->index].state = 3;
    }
}

void ProcessGeneralObject(NUFORCEOBJECT *arg0, f32 *arg1) {
    struct nuinstanim_s *anim;
    f32 end;
    f32 ltime;
    f32 val = 0.0f;
    s16 idx;

    anim = NuSpecialGetInstAnim(&arg0->special);
    idx = *(s16 *)((s8 *)arg0->params + 0xA);
    end = *arg0->special.scene->instanim_data[anim->anim_ix];
    if (!(arg0->flags & 0x80)) {
        if (idx > -1) {
            val = ((NUFORCESLOT *)SCENE_G->groups)[idx].timer;
        }
        ltime = anim->ltime;
        lbl_8040998C = (1.0f / (end - 1.0f)) * (ltime - 1.0f);
        if (anim->flags >= 0 && ltime >= end) {
            if (!(arg0->flags & 1)) {
                s32 mode = arg0->params->unk4;
                if (mode == 0xA || mode == 0x14 || mode == 0x15 || mode == 0x16 || mode == 0x17 || mode == 0x18) {
                    IncStackHeight(arg0, (NUFORCESLOT *)SCENE_G->groups, (s32)idx, arg0->params->unk4);
                } else {
                    arg0->timer = arg0->params->unk20;
                }
                if (!(arg0->params->unk14 & 0x100000)) {
                    if (arg0 != NULL) {
                        if (arg0->actor != NULL) {
                            if (!(arg0->flags & 0x80) && (arg0->actor->flags20C & 0x01000000) && !(arg0->flags & 1)) {
                                NewBuzz(*arg0->actor->player->unk61C, 0.1f);
                            }
                            EndForce(arg0->actor, 0);
                            arg0->actor->player->object = NULL;
                            arg0->actor = NULL;
                        }
                        arg0->flags = (arg0->flags & 0xFF05) | 1;
                    }
                } else {
                    arg0->flags |= 1;
                }
                if (lbl_8040AFB8 == 0 || !((u32)(lbl_803ED4B0[(s16)arg0->unkAC / 64] >> (arg0->unkAC & 0x3F)) & 1)) {
                    if (arg0->unkAF == 0) {
                        if (arg0->params->unk24 > 0 || arg0->params->unk28 != 0) {
                            fn_8013CBAC(arg0->params->unk24, ReleaseHearts(), (u8 *)arg0 + 0xD4,
                                        (u8 *)arg0->params + 0x38, -1, 0,
                                        (arg0->params->unk14 >> 0x13) & 1, 5.0f,
                                        arg0->params->unk44, 2.0e+06f);
                        }
                        arg0->unkAF = 1;
                    }
                }
                if (arg0->slotIds[1] != -1) {
                    if (lbl_804011EC[(s16)arg0->unkAC] == 0) {
                        lbl_804011EC[(s16)arg0->unkAC] = 1;
                        fn_8006DE5C(arg0->slotIds[1], &arg0->unkC1[0x13]);
                    }
                }
            }
            if (!(arg0->params->unk14 & 0x100000)) {
                arg0->flags &= 0xFFFD;
            }
        } else if (!(arg0->flags & 1)) {
            f32 rate;
            anim->flags |= 0x80000000;
            rate = arg0->rate;
            if (rate > 1.0f) {
                arg0->rate = rate - lbl_80408E9C * 5.0f;
                if (arg0->rate < 1.0f) {
                    arg0->rate = 1.0f;
                }
            } else if (rate < 1.0f) {
                arg0->rate = lbl_80408E9C * 5.0f + rate;
                if (arg0->rate > 1.0f) {
                    arg0->rate = 1.0f;
                }
            }
            *arg1 = 0.0f;
            {
                s32 mode = arg0->params->unk4;
                if (mode == 0xA || mode == 0x14 || mode == 0x15 || mode == 0x16 || mode == 0x17 || mode == 0x18) {
                    *arg1 = lbl_8040998C * val;
                }
            }
            anim->tfactor = *(f32 *)((s8 *)anim + 0x54) * arg0->rate;
            if (NuSpecialExists((struct nuhspecial_s *)arg0->unk34) != 0) {
                anim = NuSpecialGetInstAnim((struct nuhspecial_s *)arg0->unk34);
                if (anim != NULL) {
                    s32 mode;
                    anim->flags |= 0x80000000;
                    anim->tfactor = *(f32 *)((s8 *)anim + 0x54) * arg0->rate;
                    mode = arg0->params->unk4;
                    if (mode != 0xA && mode != 0x16) {
                        NUFORCEPOSOBJ *posObj = (NUFORCEPOSOBJ *)fn_80013550((s32)arg0->unk34);
                        s32 mode2 = arg0->params->unk4;
                        f32 offset = *arg1;
                        posObj->pos = *(struct nuvec_s *)(arg0->unk34 + 0xC);
                        switch (mode2) {
                        case 20:
                            posObj->pos.x += offset;
                            break;
                        case 21:
                            posObj->pos.x -= offset;
                            break;
                        case 10:
                            posObj->pos.y += offset;
                            break;
                        case 22:
                            posObj->pos.y -= offset;
                            break;
                        case 23:
                            posObj->pos.z += offset;
                            break;
                        case 24:
                            posObj->pos.z -= offset;
                            break;
                        }
                    }
                }
            }
            lbl_804011EC[(s16)arg0->unkAC] = 0;
        }
    } else if (anim->ltime > 1.0f && !(arg0->flags & 1)) {
        f32 rate;
        anim->flags |= 0x80000000;
        *arg1 = val;
        {
            s32 mode = arg0->params->unk4;
            if (mode == 0xA || mode == 0x14 || mode == 0x15 || mode == 0x16 || mode == 0x17 || mode == 0x18) {
                if (idx > -1) {
                    val = ((NUFORCESLOT *)SCENE_G->groups)[idx].timer;
                }
                lbl_8040998C = (1.0f / (end - 1.0f)) * (anim->ltime - 1.0f);
                *arg1 = lbl_8040998C * val;
            }
        }
        rate = arg0->rate;
        if (rate > -1.0f) {
            arg0->rate = rate - lbl_80408E9C * 5.0f;
            if (arg0->rate < -1.0f) {
                arg0->rate = -1.0f;
            }
        } else if (rate < -1.0f) {
            arg0->rate = lbl_80408E9C * 5.0f + rate;
            if (arg0->rate > -1.0f) {
                arg0->rate = -1.0f;
            }
        }
        anim->tfactor = *(f32 *)((s8 *)anim + 0x54) * arg0->rate;
        {
            NUFORCEPOSOBJ *posObj = (NUFORCEPOSOBJ *)fn_80013550((s32)&arg0->special);
            s32 mode2 = arg0->params->unk4;
            f32 offset = *arg1;
            posObj->pos = arg0->origin;
            switch (mode2) {
            case 20:
                posObj->pos.x += offset;
                break;
            case 21:
                posObj->pos.x -= offset;
                break;
            case 10:
                posObj->pos.y += offset;
                break;
            case 22:
                posObj->pos.y -= offset;
                break;
            case 23:
                posObj->pos.z += offset;
                break;
            case 24:
                posObj->pos.z -= offset;
                break;
            }
        }
        if (NuSpecialExists((struct nuhspecial_s *)arg0->unk34) != 0) {
            anim = NuSpecialGetInstAnim((struct nuhspecial_s *)arg0->unk34);
            if (anim != NULL) {
                s32 mode;
                anim->flags |= 0x80000000;
                anim->tfactor = *(f32 *)((s8 *)anim + 0x54) * arg0->rate;
                mode = arg0->params->unk4;
                if (mode != 0xA && mode != 0x16) {
                    NUFORCEPOSOBJ *posObj = (NUFORCEPOSOBJ *)fn_80013550((s32)arg0->unk34);
                    s32 mode2 = arg0->params->unk4;
                    f32 offset = *arg1;
                    posObj->pos = *(struct nuvec_s *)(arg0->unk34 + 0xC);
                    switch (mode2) {
                    case 20:
                        posObj->pos.x += offset;
                        break;
                    case 21:
                        posObj->pos.x -= offset;
                        break;
                    case 10:
                        posObj->pos.y += offset;
                        break;
                    case 22:
                        posObj->pos.y -= offset;
                        break;
                    case 23:
                        posObj->pos.z += offset;
                        break;
                    case 24:
                        posObj->pos.z -= offset;
                        break;
                    }
                }
            }
        }
    }
}

extern void RattleForce_(force_s *force, float x, float y, float z) asm("RattleForce");
extern void SetForceOriginPos(force_s *force) asm("fn_80126E74");
extern void ProcessAnimGroup(force_s *force, float *distance) asm("fn_80123B34");
extern void ProcessStackBackward(force_s *force, float *moved) asm("fn_80124438");
extern void ProcessStackForward(force_s *force, float *moved) asm("fn_80123E98");
extern void ProcessGeneralObject_(force_s *force, float *moved) asm("ProcessGeneralObject");
extern void NewBuzz_(NUPAD *pad, float time) asm("NewBuzz");
extern void EndForce_(GameObject_s *obj, int unused) asm("EndForce");

static inline void FinishForceObject(force_s *force) {
    if (force) {
        if (force->user) {
            if (!(force->flags & FORCEOBJ_UNSTACK) && force->user->api.is_player && !(force->flags & FORCEOBJ_DONE)) {
                NewBuzz_(force->user->packet->controller->pad, 0.1f);
            }
            EndForce_(force->user, 0);
            force->user->packet->force_object = 0;
            force->user = 0;
        }
        force->flags = (force->flags & ~(FORCEOBJ_MOVING | FORCEOBJ_HIT_BOLT | FORCEOBJ_HIT_SABRE | FORCEOBJ_HIT_OTHER | FORCEOBJ_HELD
            | FORCEOBJ_UNSTACK)) | FORCEOBJ_DONE;
    }
}

static inline void SetForceOffset_(NUMTX *mtx, NUVEC *origin, float distance, int type) {
    *(NUVEC *)&mtx->_30 = *origin;
    switch (type) {
    case FORCE_PART_XPLUS:
        mtx->_30 += distance;
        break;
    case FORCE_PART_XMINUS:
        mtx->_30 -= distance;
        break;
    case FORCE_PART_UP:
        mtx->_31 += distance;
        break;
    case FORCE_PART_DOWN:
        mtx->_31 -= distance;
        break;
    case FORCE_PART_ZPLUS:
        mtx->_32 += distance;
        break;
    case FORCE_PART_ZMINUS:
        mtx->_32 -= distance;
        break;
    }
}

void ProcessForceObject(force_s *force) {
    NUINSTANIM *anim = 0;
    float *distance;

    if (force->flags & FORCEOBJ_FINISHED) {
        return;
    }

    switch (force->info->type) {
    case FORCE_PART_XPLUS:
    case FORCE_PART_XMINUS:
        distance = &force->offset.x;
        force->offset.y = 0.0f;
        force->offset.z = 0.0f;
        break;
    case FORCE_PART_ZPLUS:
    case FORCE_PART_ZMINUS:
        force->offset.x = 0.0f;
        force->offset.y = 0.0f;
        distance = &force->offset.z;
        break;
    case FORCE_PART_UP:
    case FORCE_PART_DOWN:
        force->offset.x = 0.0f;
        distance = &force->offset.y;
        force->offset.z = 0.0f;
        break;
    default:
        force->offset.x = 0.0f;
        distance = &force->offset.y;
        force->offset.z = 0.0f;
        break;
    }

    if (force->flags & FORCEOBJ_TWIN) {
        if (NuSpecialGetVisibility_(&force->special)) {
            NuSpecialSetVisibility_(&force->special, 0);
            force->wait_time = force->info->wait_time;
            AddForceCoins(force, -1);
            if (force->user) {
                NewBuzz_(force->user->packet->controller->pad, 0.1f);
            }
            force->flags |= FORCEOBJ_FINISHED;
            force->flags &= ~FORCEOBJ_USED;
            if (force->complete_sfx != -1) {
                PlaySfxById(force->complete_sfx, &force->centre);
            }
        }
    } else if (force->info->type == FORCE_BLOWUP || (force->flags & FORCEOBJ_BREAK)) {

        BlowUpForceObject_(force, 1, force->user ? force->user->api.player_number : -1);
    } else {
        switch (force->info->type) {
        case 5:
        case FORCE_RETURN:
            anim = NuSpecialGetInstAnim_(&force->special);
            if (anim) {
                ProcessGeneralObject_(force, distance);
            }
            break;
        case FORCE_PART_UP:
        case FORCE_PART_XPLUS:
        case FORCE_PART_XMINUS:
        case FORCE_PART_DOWN:
        case FORCE_PART_ZPLUS:
        case FORCE_PART_ZMINUS:
            anim = NuSpecialGetInstAnim_(&force->special);
            if (anim) {
                if (WORLD->forcestacks[force->info->i_group].state != FORCESTACK_MOVING) {
                    WORLD->forcestacks[force->info->i_group].state = FORCESTACK_MOVING;
                    WORLD->forcestacks[force->info->i_group].packet = force->user->packet;
                } else if (WORLD->forcestacks[force->info->i_group].packet != force->user->packet) {
                    break;
                }
                if (!(force->flags & FORCEOBJ_UNSTACK)) {
                    ProcessStackForward(force, distance);
                } else {
                    ProcessStackBackward(force, distance);
                }
            }
            break;
        case FORCE_GROUP:
            anim = NuSpecialGetInstAnim_(&force->special);
            if (anim) {
                ProcessAnimGroup(force, distance);
            }
            break;
        }
    }
    if (force->flags & FORCEOBJ_FINISHED) {
        return;
    }

    if (force->user && force->user->packet && force->user->packet->rattle_time <= 0.0f) {
        force->user->packet->rattle_time = force->info->rattle_time;
    }

    if (IS_PART(force->info->type) && ((anim && anim->playing) || (force->flags & FORCEOBJ_DONE))) {
        SetForceOffset_(NuSpecialGetInstanceMtx(&force->special), &force->origin, *distance, force->info->type);
    } else if (force->flags & FORCEOBJ_MOVING) {
        if ((force->flags & FORCEOBJ_HIT_BOLT) || (force->flags & FORCEOBJ_HIT_SABRE)
            || (force->flags & FORCEOBJ_HIT_OTHER)) {
            if (force->rattle_time > 0.0f) {
                force->rattle_time -= FRAMETIME;
                if (force->rattle_time <= 0.0f) {
                    SetForceOffset_(NuSpecialGetInstanceMtx(&force->special), &force->origin, *distance,
                        force->info->type);
                    force->flags ^= FORCEOBJ_MOVING;
                }
            } else {
                force->rattle_time = 0.0f;
                SetForceOriginPos(force);
            }
        } else if (force->info->type == FORCE_PLAIN) {

            RattleForce_(force, 0.0f, 0.0f, 0.0f);
            force->user->packet->rattle_time -= FRAMETIME;
            if (force->user && force->user->packet->rattle_time <= 0.0f) {
                AddForceCoins(force, -1);
                FinishForceObject(force);
                if (force->complete_sfx != -1) {
                    PlaySfxById(force->complete_sfx, &force->centre);
                }
                force->flags |= FORCEOBJ_FINISHED;
            }
        }
    }
}

void fn_801258B4(void) {
    NUFORCEOBJECT *object;
    struct nuhspecial_s special;
    f32 value;
    s32 i;

    if (SCENE_G->unk57C == 0) {
        i = 0;
        object = SCENE_G->objects;
        if (i < SCENE_G->objectCount) {
            value = 0.0f;
            do {
                if (object->params->unk4 == 0x19 && (object->flags & 0x101) != 0) {
                    special.display = NULL;
                    special.special = NULL;
                } else if ((object->flags & 0x104) == 0x104) {
                    special = object->alt;
                } else {
                    special = object->special;
                }
                if (NuSpecialExists(&special) != 0 && fn_80013310(&special) != 0 && NuSpecialGetVisibility(&special) != 0) {
                    NuCameraTransformClip(object->clipBox, &object->position, 1, 0);
                    object->unkC0 = 1;
                } else {
                    object->clipValue = value;
                    object->unkC0 = 0;
                }
                i++;
                object++;
            } while (i < SCENE_G->objectCount);
        }
    }
}

s32 fn_801259EC(void) {
    char pad[0x80];

    return 0;
}

void SmashForce(void *arg0, NUFORCEOBJECT *object, s32 arg2, s32 arg3, s32 arg4) {
    struct SMASHSRC_s *src = (struct SMASHSRC_s *)arg3;
    struct NUFORCEACTOR_s *actor = arg0;
    if (object->params->unk4 == 0x19 || (object->params->unk14 & 0x40000) || (object->params->unk34 & 0x60000000)) {
        s32 hit = 0;
        s32 ok = 1;
        NUFORCEENTRY *entry = SmashFindEntry(SCENE_G, object);
        s32 i;

        if (entry != NULL) {
            struct SMASHENTRY_s *se = (struct SMASHENTRY_s *)entry;

            for (i = 0; i < se->count; i++) {
                struct SMASHITEM_s *item = &se->items[i];

                if (item->flags & 4) {
                    struct SMASHPART_s *part = item->ptr;

                    if (part->unk22 != 0x200) {
                        if (*(u8 *)&part->unk22 == 1 && (part->unk18 & 0x20) == 0) {
                            ok = 0;
                        }
                    } else {
                        ok = 0;
                    }
                } else if (item->flags & 8) {
                    if ((((struct SMASHPART_s *)item->ptr)->unk20 & 0x101) == 0) {
                        ok = 0;
                    }
                }
                if (ok == 0) {
                    break;
                }
            }
        }
        if (ok != 0) {
            object->flags = object->flags | 2;
            object->unk70 = object->params->unk1C;
            if (actor != NULL && *(s16 *)((u8 *)actor + 0x1074) == 0x71) {
                fn_8006DCD4("Grv_GuardImpact", &object->position);
            } else {
                fn_8006DCD4("SaberSmack01", &object->position);
            }
            if (arg4 == 2) {
                if (object->params->unk4 == 0) {
                    object->flags = object->flags | 0x100;
                }
                object->flags = object->flags | 8;
                if (object->params->unk14 & 0x40000) {
                    object->flags = object->flags | 0x180A;
                    ProcessForceObject(object);
                }
                NewRumble(*actor->player->unk61C, 0.7f);
                SmashFinish(object, actor);
                hit = 1;
            } else if (arg2 != 0) {
                if (object->params->unk34 & 0x20000000) {
                    s32 index;

                    if (object->params->unk4 == 0) {
                        object->flags = object->flags | 0x100;
                    }
                    object->flags = object->flags | 8;
                    if (object->params->unk14 & 0x40000) {
                        object->flags = object->flags | 0x180A;
                        ProcessForceObject(object);
                    }
                    if (src->actor->flags20C & 0x01000000) {
                        f32 amount;

                        if (src->unkE4 == 1) {
                            amount = 0.4f;
                        } else {
                            amount = 0.7f;
                        }
                        NewRumble(*src->actor->player->unk61C, amount);
                    }
                    index = src->actor->unk284;
                    SmashFinish2(object, index);
                    hit = 1;
                }
            } else {
                if (object->params->unk34 & 0x40000000) {
                    if (object->params->unk4 == 0) {
                        object->flags = object->flags | 0x100;
                    }
                    object->flags = object->flags | 0x10;
                    if (object->params->unk14 & 0x40000) {
                        object->flags = object->flags | 0x1812;
                        ProcessForceObject(object);
                    }
                    NewRumble(*actor->player->unk61C, 0.7f);
                    SmashFinish2(object, -1);
                    hit = 1;
                }
            }
            if (hit != 0) {
                f32 amount;

                if (lbl_8040AFB8 != 0) {
                    amount = -0.4f;
                } else {
                    amount = -0.2f;
                }
                JudderGameCamera(MenuHeader, 2, 0, amount);
            }
        }
    }
}

extern void SmashForce_(GameObject_s *obj, force_s *force, int by_bolt, bolt_s *bolt, int mode) asm("SmashForce");
extern float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta) asm("fn_8000CD08");
extern int SphereSphereOverlap_(NUVEC *a, float radius, NUVEC *b, float other) asm("SphereSphereOverlap");
extern void NuSpecialGetRadius_(NUHSPECIAL *handle, NUVEC *centre, float *radius) asm("NuSpecialGetRadius");

static inline int HitForceReject(force_s *force) {
    NUINSTANIM *anim;

    if (force->flags & FORCEOBJ_MOVING) {
        return 1;
    }
    if (IS_PART(force->info->type)) {
        return 1;
    }
    if (force->rattle_time > 0.0f) {
        return 1;
    }
    anim = NuSpecialGetInstAnim_(&force->special);
    if (anim && anim->playing) {
        return 1;
    }
    return 0;
}

force_s *HitForce(GameObject_s *obj, NUVEC *points, int count, float radius, NUVEC *least, NUVEC *most, int by_bolt,
    bolt_s *bolt, int mode) {
    force_s *best;
    force_s *force;
    NUVEC centre;
    float force_radius;
    float nearest;
    float distance;
    int i;
    int j;

    if (WORLD->no_force) {
        return 0;
    }
    force = WORLD->forces;
    best = 0;
    nearest = 1000000.0f;
    for (i = 0; i < WORLD->nforces; i++, force++) {

        if (!force->on_screen) {
            continue;
        }
        if (by_bolt) {
            if (force->plat_id != -1) {
                continue;
            }
        } else if (HitForceReject(force)) {
            continue;
        }
        if (mode == SMASH_BOLT && !(force->info->uses & FORCEUSE_BOLT)) {
            continue;
        }
        if (mode == SMASH_BLAST && force->info->type != FORCE_BLOWUP) {
            continue;
        }

        if (most->x < force->low.x || least->x > force->high.x || most->z < force->low.z || least->z > force->high.z
            || most->y < force->low.y
            || least->y > force->high.y) {
            continue;
        }
        for (j = count - 1; j >= 0; j--) {
            NuSpecialGetRadius_(&force->special, &centre, &force_radius);
            if (SphereSphereOverlap_(&force->pos, force_radius, &points[j], radius)) {
                distance = NuVecDistSqr(obj ? &obj->api.middle : &points[j], &force->pos, 0);
                if (distance < nearest) {
                    best = force;
                    nearest = distance;
                }
                break;
            }
        }
    }
    if (best) {
        if (!by_bolt || !HitForceReject(best)) {
            SmashForce_(obj, best, by_bolt, bolt, mode);
        }
    }
    return best;
}

/* RattleForce's sound name: retail emits it here, ahead of its float pool. */
static const char rattle_force_sound[] = "LegShakeL";

void ReleaseForce(struct NUFORCEACTOR_s *actor, s32 arg1) {
    switch (actor->player->state) {
    case 9: {
        NUFORCEOBJECT *object;

        if (actor->flags20C & 0x01000000) {
            BlendGameCamera(MenuHeader, 1.0f, 0.0f);
        }
        object = actor->player->object;
        if (object != NULL) {
            if (object->params->unk4 == 8) {
                s32 i;

                for (i = 0; i < actor->player->object->group->count; i++) {
                    NUFORCEOBJECT *child = actor->player->object->group->items[i];

                    if (child->flags & 2) {
                        child->flags ^= 2;
                    }
                }
            } else if (object->flags & 2) {
                object->flags ^= 2;
            }
        }
        EndForce(actor, arg1);
        break;
    }
    case 31: {
        struct NUFORCEACTOR_s *other = actor->player->other678;

        if (other != NULL) {
            if (other->player->state == 0x20) {
                other->player->state = -1;
                other->player->other678 = NULL;
            }
            actor->player->other678 = NULL;
        }
        EndForce(actor, arg1);
        break;
    }
    case 33:
        if (actor->player->link != NULL) {
            actor->player->link->unk1EA &= ~(1 << actor->unk284);
            if (actor->player->link->unk1EA == 0) {
                actor->player->link->unk1EA = -1;
            }
            actor->player->link->unkE8 = lbl_80409710;
            actor->player->link = NULL;
        }
        actor->player->state = -1;
        EndForce(actor, arg1);
        break;
    case 34:
        if (actor->player->other650 != NULL) {
            actor->player->other650->player->state = -1;
            actor->player->other650 = NULL;
        }
        actor->player->unk73C = 0.0f;
        EndForce(actor, arg1);
        /* fallthrough */
    case 39:
        actor->player->unk654 = 0;
        EndForce(actor, arg1);
        break;
    case 40:
        actor->player->state = -1;
        actor->player->unk6E8 = 0.0f;
        break;
    }
    actor->player->other650 = NULL;
}

NUFORCEOBJECT *FindForcePlatID(s32 id) {
    NUFORCEOBJECT *object;
    f32 limit;
    s32 i;

    if (SCENE_G->unk57C != 0) {
        return NULL;
    }
    i = 0;
    object = SCENE_G->objects;
    if (i < SCENE_G->objectCount) {
        limit = 0.0f;
        do {
            if (!(object->flags & 2)) {
                s32 type = object->params->unk4;

                if (type != 0xA && type != 0x14 && type != 0x15 && type != 0x16 && type != 0x17 && type != 0x18
                    && !(object->unk70 > limit)
                    && (NuSpecialGetInstAnim(&object->special) == NULL || NuSpecialGetInstAnim(&object->special)->flags >= 0)
                    && object->id == id) {
                    return object;
                }
            }
            i++;
            object++;
        } while (i < SCENE_G->objectCount);
    }
    return NULL;
}

NUFORCEOBJECT *fn_80126584(s32 arg0, struct nuvec_s *arg1, f32 farg0) {
    struct nuvec_s sp8;
    NUFORCEOBJECT *best;
    NUFORCEOBJECT *object;
    f32 bestDist;
    f32 dist;
    f32 dot;
    f32 limitA;
    f32 nearLimit;
    f32 midLimit;
    s32 i;
    s32 angle;
    s32 type;
    s32 skip;
    struct nuinstanim_s *anim;

    if (SCENE_G->unk57C != 0) {
        return NULL;
    }
    best = NULL;
    object = SCENE_G->objects;
    bestDist = 1.0e+08f;
    i = 0;
    if (i < SCENE_G->objectCount) {
        limitA = 0.0f;
        nearLimit = 0.25f;
        midLimit = 1.0f;
        do {
            if (object->unkC0 != 0 && (object->params->unk34 & 0x20000000)) {
                if ((object->flags & 0x101) == 0) {
                    if ((object->flags & 2) || (type = object->params->unk4) == 0xA || type == 0x14 || type == 0x15
                        || type == 0x16 || type == 0x17 || type == 0x18 || object->unk70 > limitA
                        || ((anim = NuSpecialGetInstAnim(&object->special)), skip = 0, anim != NULL && anim->flags < 0)) {
                        skip = 1;
                    }
                    if (skip == 0) {
                        dist = fn_8000CD08(&object->position, (void *)arg0, &sp8);
                        if (dist < farg0) {
                            NuVecNorm(&sp8, &sp8);
                            dot = NuVecDot(&sp8, arg1);
                            if (dist < nearLimit) {
                                angle = 0x38E3;
                            } else {
                                angle = dist < midLimit ? 0x238E : 0xE38;
                            }
                            if (dot > NuCosApprox(angle) && dist < bestDist) {
                                bestDist = dist;
                                best = object;
                            }
                        }
                    }
                }
            }
            i++;
            object++;
        } while (i < SCENE_G->objectCount);
    }
    return best;
}

/* Stripped retail pool word (retail .rodata 0x801ACD80). */
static const u32 unk_801ACD80[1] __attribute__((section(".rodata"))) = { 0x3F800000 };

void CheckStackOrder(s32 index) {
    NUFORCEOBJECT *head;
    NUFORCELEVELGROUP *group;
    s32 i;

    if (lbl_803EAF84[index] == 0) {
        if (ForceGroupReady(SCENE_G, lbl_803EAEC4[0])) {
            group = &SCENE_G->groups[lbl_803EAEC4[0]->params->index];
            if (group != NULL) {
                head = group->head;
                i = group->count - 1;
                while (head != NULL && i >= 0 && head == lbl_803EAEC4[i]) {
                    head = head->next;
                    i--;
                }
                if (i < 0) {
                    lbl_803EAF84[index] = 1;
                    NewPickupDebris(index);
                }
            }
        }
    }
}

void CompleteForceObjects(NUFORCEOBJECT *object) {
    struct NUFORCEGROUP_s *group;
    NUFORCEOBJECT **items;
    NUFORCEOBJECT *child;
    void *null_actor;
    s32 i;
    void *cleared;

    if (object != NULL) {
        if (object->params->unk4 == 8) {
            group = object->group;
            i = 0;
            if (i < group->count) {
                null_actor = NULL;
                items = group->items;
                do {
                    child = *items;
                    items++;
                    child->flags = (child->flags | 0x100) & 0xEFFF;
                    if (child->actor != null_actor) {
                        child->actor->player->object = null_actor;
                        EndForce(child->actor, 0);
                        cleared = null_actor;
                        child->actor = cleared;
                    }
                    i++;
                } while (i < group->count);
            }
        } else {
            object->flags = (object->flags | 0x100) & 0xEFFF;
            if (object->actor != NULL) {
                object->actor->player->object = NULL;
                EndForce(object->actor, 0);
                object->actor = NULL;
            }
        }
    }
}

void InitForceOnScreenTab(void) {
    NUFORCEOBJECT *object;
    s32 i;

    memset(lbl_803FFE9C, 0, 0x600);
    lbl_8040B23C = 0;
    object = ((NUFORCESCENE *)lbl_80409410)->objects;
    for (i = 0; i < ((NUFORCESCENE *)lbl_80409410)->objectCount; i++, object++) {
        if (object->unkC0 != 0 || object->params->unk4 == 0x1A) {
            lbl_803FFE9C[lbl_8040B23C] = (s32)object;
            lbl_8040B23C++;
        }
    }
}

void ResetForceStack(void *arg0) {
    s32 var_ctr;
    void *var_r3;

    var_r3 = arg0;
    var_ctr = 8;
    do {
        (*(s8 *)((s8 *)(var_r3) + (1))) = 0;
        (*(s8 *)((s8 *)(var_r3) + (2))) = 0;
        (*(s8 *)((s8 *)(var_r3) + (3))) = 0;
        (*(f32 *)((s8 *)(var_r3) + (4))) = (f32) 0.0f;
        var_r3 += 0x14;
        var_ctr -= 1;
    } while (var_ctr != 0);
}

void IncStackHeight(NUFORCEOBJECT *object, NUFORCESLOT *slots, s32 index, s32 mode) {
    f32 step = 0.0f;
    NUFORCESLOT *slot;

    if (slots[index].flag == 0) {
        switch (mode) {
        case 20:
        case 21:
            step = object->stepA;
            break;
        case 10:
        case 22:
            step = object->stepB;
            break;
        case 23:
        case 24:
            step = object->stepC;
            break;
        }
        slot = (NUFORCESLOT *)(index * 0x14 + (s32)slots);
        object->savedCount = slot->count;
        slot->count++;
        if (slot->count == slot->unk2) {
            slot->flag = 1;
        }
        object->next = slot->src;
        slot->src = object;
        object->savedTimer = slot->timer;
        slot->timer += step;
        slots->state = 1;
    }
}

void DecStackHeight(NUFORCEOBJECT *object, NUFORCESLOT *slots, s32 index, s32 mode) {
    f32 step = 0.0f;
    NUFORCESLOT *slot;
    s32 remaining;

    if (slots[index].count != 0) {
        switch (mode) {
        case 20:
        case 21:
            step = object->stepA;
            break;
        case 10:
        case 22:
            step = object->stepB;
            break;
        case 23:
        case 24:
            step = object->stepC;
            break;
        }
        slot = (NUFORCESLOT *)(index * 0x14 + (s32)slots);
        slot->flag = 0;
        remaining = slot->count - 1;
        slot->timer -= step;
        slot->count = remaining;
        slot->src = (u8)remaining ? slot->src->next : 0;
        slots->state = 2;
    }
}

#define NuSpecialGetInstAnim ((void *(*)(void *))NuSpecialGetInstAnim)
#define lbl_80409410 (*(void *(*))&lbl_80409410)

void StartForceUnstack(void *arg0) {
    void *temp_r30;
    void *temp_r3;
    void *temp_r9;

    temp_r9 = ((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x4C)))) + (8))) * 0x14) + (*(s32 *)((s8 *)(lbl_80409410) + (0x594)));
    temp_r30 = (*(void **)((s8 *)(temp_r9) + (8)));
    (*(u16 *)((s8 *)(temp_r30) + (0x20))) = (u16) ((*(u16 *)((s8 *)(temp_r30) + (0x20))) & 0xFFFE);
    temp_r3 = NuSpecialGetInstAnim(temp_r30 + 4);
    (*(s32 *)((s8 *)(temp_r3) + (0x50))) = (s32) ((*(s32 *)((s8 *)(temp_r3) + (0x50))) | 0x80000000);
    (*(f32 *)((s8 *)(temp_r30) + (0x1C))) = (f32) 0.0f;
    (*(u16 *)((s8 *)(temp_r30) + (0x20))) = (u16) (((*(u16 *)((s8 *)(temp_r30) + (0x20))) | 0x80) & 0xFEFF);
}

#undef NuSpecialGetInstAnim
#undef lbl_80409410

void fn_80126C6C(void) {
    NUFORCESCENE *scene;
    s32 i;

    scene = SCENE_G;
    i = 0;

    if (scene->unk57C == 0 && i < scene->specialCount) {
        do {
            if (NuSpecialGetVisibility(&scene->specials[i]->special) == 0) {
                NUFORCEOBJECT *object = SCENE_G->specials[i];

                if (object->flags & 0x100) {
                    NuSpecialDrawAt(&object->alt, (void *)fn_80013550((s32)&object->special));
                }
            }
            i++;
            scene = SCENE_G;
        } while (i < scene->specialCount);
    }
}

void RattleForce(NUFORCEOBJECT *object, f32 dx, f32 dy, f32 dz) {
    NUFORCEPOSOBJ *target = fn_80013550((s32)&object->special);
    f32 a, b, c;
    target->pos.x = object->origin.x + ((f32)qrand() * (a = 1.5259022e-05f) * (b = 0.05f) - (c = 0.025f)) + dx;
    target->pos.y = object->origin.y + ((f32)qrand() * a * b - c) + dy;
    target->pos.z = object->origin.z + ((f32)qrand() * a * b - c) + dz;
    if (object->slotIds[0] != -1) {
        fn_8006DE5C(object->slotIds[0], &object->position);
    } else {
        fn_8006DCD4(rattle_force_sound, &object->position);
    }
}

/* Unreferenced trailing alignment word at 0x801ACDAC. */
static const u32 unk_801ACDAC[1] __attribute__((section(".rodata"))) = { 0 };

void fn_80126E74(s32 arg0) {
    s32 temp_r29;
    void *temp_r30;
    void *temp_r3;

    temp_r29 = arg0 + 4;
    temp_r30 = fn_80013550(temp_r29);
    temp_r3 = fn_800133E4(temp_r29);
    (*(f32 *)((s8 *)(temp_r30) + (0x30))) = (f32) (*(f32 *)((s8 *)(temp_r3) + (0x30)));
    (*(f32 *)((s8 *)(temp_r30) + (0x34))) = (f32) (*(f32 *)((s8 *)(temp_r3) + (0x34)));
    (*(f32 *)((s8 *)(temp_r30) + (0x38))) = (f32) (*(f32 *)((s8 *)(temp_r3) + (0x38)));
}

void SetForceOffset(NUFORCEPOSOBJ *obj, struct nuvec_s *src, s32 mode, f32 amount) {
    obj->pos = *src;
    switch (mode) {
    case 20:
        obj->pos.x += amount;
        break;
    case 21:
        obj->pos.x -= amount;
        break;
    case 10:
        obj->pos.y += amount;
        break;
    case 22:
        obj->pos.y -= amount;
        break;
    case 23:
        obj->pos.z += amount;
        break;
    case 24:
        obj->pos.z -= amount;
        break;
    }
}

void ResetForceLineOfSight(void *arg0) {
    void *temp_r3;

    temp_r3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if ((void *) (*(void **)((s8 *)(temp_r3) + (0x81C))) != NULL) {
        memset(temp_r3 + 0x7EC, 0xFF, 0x30);
        memset((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x81C))), 0, 0x600);
    }
}

void InitForce(void *arg0) {
    NUFORCESCENE *scene = arg0;
    s32 i;

    if (scene->unk57C == 0) {
        for (i = 0; i < 0x180; i++) {
            scene->objects[i].slotIds[0] = -1;
            scene->objects[i].slotIds[1] = -1;
            scene->objects[i].slotIds[2] = -1;
        }
        SetupForceGlobalArray();
        memset(lbl_804005EC, 0, 0x600);
        memset(lbl_80400BEC, 0, 0x600);
        memset(lbl_804011EC, 0, 0x600);
    }
}

u16 fn_8012708C(struct nuvec_s *arg0, s32 arg1) {
    struct nuhspecial_s *special = (struct nuhspecial_s *)(arg1 + 4);
    struct nuvec_s *pos;
    u8 *inst;

    inst = (u8 *)NuSpecialGetInstAnim(special);
    if (inst != NULL) {
        pos = (struct nuvec_s *)(inst + 0x30);
    } else {
        pos = (struct nuvec_s *)((u8 *)fn_80013550((s32)special) + 0x30);
    }
    return fn_8000ABDC(pos->x - arg0->x, pos->z - arg0->z);
}
