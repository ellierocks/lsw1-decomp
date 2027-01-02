#include "game/ai.h"
#include "game/creature.h"

#include "lsw/aiscript.h"
#include "lsw/contexts.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/nudlisttypes.h"
#include "lsw/pad_buttons.h"

struct fn_8012CD28_s {
    s32 x;
    s32 y;
    s32 z;
};
extern struct fn_8012CD28_s lbl_804017EC[];
extern s32 lbl_8040B010;

extern void *lbl_80408DF0;
s32 fn_80083A3C(s32 *);
s32 fn_80083A44(s32 *);
s32 fn_8008F224(s32 *);
s32 fn_8008F22C(s32 *);
s32 fn_8008F234(s32 *);
s32 fn_8008F23C(s32 *);
s32 fn_8008F244(s32 *);
struct gaiv3;
s32 fn_8008F254(s32 *);
s32 fn_8008F25C(s32 *);
s32 fn_8008F264(s32 *);
s32 fn_8008F26C(s32 *);
s32 fn_8008F274(s32 *);
s32 fn_8008F27C(s32 *);
s32 fn_8008F284(s32 *);
s32 fn_8008F28C(s32 *);
s32 fn_8008F434(s32 *);
s32 fn_8008F43C(s32 *);
s32 fn_8008F444(s32 *);
s32 fn_8008F44C(s32 *);
s32 fn_8008F454(s32 *);
extern s32 ClearAICreatures[];
void GameAILoad(u8 *w, s32 mode);
s32 fn_8012A2EC(u8 *c);
s32 fn_8012A3F4();
int MidSpecialMove(void *sys, AIPACKET_s *packet, APIOBJECT_s *api);

int PreparingForSpecialMove(AIPACKET_s *packet, APIOBJECT_s *api, int arrive);

u8 LevelCharacterTypeID(char *name);
s32 GlobalCharacterName(s32 arg0);
u8 LevelCharacterGlobalID(s32 arg0);
u8 GlobalCharacterTypeID(char *name);
void GlobalCharacterRender(const struct gaiv3 *, s32, s32, s32);
s32 GlobalCharacterHGobj(s32 arg0);
s32 GameAIActionParseSpeed(char *name, u8 *out);
extern s32 GetCharacterGoalSpeed[];
extern s32 GetViewRange[];
extern s32 GetHearDistance[];
extern s32 GetMaxViewHeight[];
extern s32 GetMinViewHeight[];
extern s32 lbl_801E0D08[];
extern s32 lbl_801E1158[];
extern f32 lbl_80408CDC;
extern s8 lbl_80408CE0;
extern s8 lbl_80408CE1;
extern s8 lbl_80408CE2;
extern f32 lbl_80408CE4;
extern f32 lbl_80408CE8;
extern s32 lbl_804093EC;
void *AISysBufferAlloc(void *, void *, u32);
void fn_8012CB04(void *);
extern void *memset();
f32 fn_8000CD08(void *, void *, s32 *);
struct forceobj_s {
    char *name;
    u8 id[0x1C];
    u16 flags;
    s16 index;
    u8 pad24[0x28];
    struct force_params_s {
        u8 pad0[0x34];
        u32 flags;
    } *params;
    u8 pad50[0x24];
    f32 radius;
    f32 position[3];
    u8 pad84[0x70];
};
struct force_world_s {
    u8 pad0[0x57C];
    s32 disabled;
    u8 pad580[0xC];
    struct forceobj_s *objects;
    s32 count;
};
extern s32 NuStrICmp(const char *a, const char *b);
extern s32 fn_80013890(void *a, void *b);
void fn_80007610(void *, void *);
struct aipath_s {
    s32 count;
    u8 *items;
    u8 a[8];
    u8 b[0xA8];
};
s32 IsCatagory(void *, s32);
struct gai7fbc_s { s32 a; s32 b; u8 pad[0x48]; };
struct gai_rec { s32 id; s32 _4; u16 size; u8 _a; u8 flags; };
s32 NuSpecialExists(void *);
void NuSpecialSetVisibility(void *, s32);
struct g7518_ent { u8 a[0xC]; u8 flags; u8 _d[3]; };
struct g7518_owner { u8 _0[0x20]; u16 flags; };
struct g7518 { struct g7518_owner *owner; u8 _4[6]; u8 count; u8 _b[0x19]; struct g7518_ent ents[1]; };
void *NuSpecialGetInstAnim(void *);
struct cba8_s {
    u8 _0[0xC];
    u8 *xC;
    u8 _10[8];
    u8 *x18;
    u8 _1c[8];
    u32 bits[32];
};
f32 NuFmod(f32, f32);
void MiniKitDetector(f32 *);
extern u8 lbl_801D59D6[];
extern f32 lbl_803E04B0[];
extern f32 lbl_80408F00;
extern void *lbl_80409410;
extern s32 lbl_8040AFB8;
void NuVecSub(void *, void *, void *);
void NuVecRotateY(void *, void *, s32);
struct gaibox_s {
    u8 _0[0x10];
    f32 pos[3];
    f32 x;
    f32 y;
    f32 z;
    s16 yrot;
    u8 flags;
    u8 unk2B[5];
    u64 objectMask;
};
void StartBigJump(void *, void *, s32, f32);
s32 fn_800A3224(void *);
struct gaiv3 { f32 x, y, z; };
extern struct gaiv3 lbl_801D5964;
void AIScriptProcessorInit(void *, void *, void *, s32, char *, s32, s32, void *, void *);
s32 AISysSetLevelPath(void *, char *);
void ResetAICreatures(void *);
void InitAICreatures(void *);
int sprintf(char *, const char *, ...);
struct gaiproc_s { u8 _0[0x50]; };
struct gaisys_s { u8 _0[0x2EC]; s32 nprocs; struct gaiproc_s procs[8]; };
s32 EdFileReadInt(void);
s32 EdFileReadChar(void);
void EdFileRead(char *, s32);
struct a138_e { s32 _0; s32 a[2]; s32 b[2]; u8 _14[0x14]; };
struct a138_i { u8 _0[0x12]; u16 n; u8 _14[0x68]; struct a138_e *e; };
struct a138_l { u8 count; u8 _1[3]; struct a138_i **items; };
f32 fn_8000ED40(f32);
s32 NuSpecialExists(void *);
s32 NuSpecialGetVisibility(void *);
extern f32 lbl_804099C4;
struct gaihandle { s32 a; s32 b; u8 *obj; };
struct gaigroup { s16 n; s16 size; struct gaihandle h[1]; };
extern struct NUGAMEOBJECT_s *lbl_80409430;
extern s32 lbl_8040B058;
struct gameai_special_s {
    void *scene;
    s32 index;
    s32 unk8;
};
struct gameai_controller_flags_s {
    u32 reverse : 1;
    u32 unk : 31;
};
struct gameai_controller_s {
    u8 links[8];
    void *connection;
    struct gameai_special_s special;
    s32 cutscene;
    u8 unk1C[0x88];
    struct gameai_controller_flags_s flags;
};
struct gameai_controller_system_s {
    s32 capacity;
    s32 unk4;
    u8 available[8];
    u8 active[8];
};
s32 FindCutScene(char *);
s32 NuSpecialFind(void *, struct gameai_special_s *, char *, s32);
void fn_80007680(void *, void *);
void *fn_800076C4(void *);
void (*NuErrorProlog(const char *, s32))(const char *, ...);
u8 *AIPAthFindPathCnx(void *, void *, char *, char *, s32 *);
s32 FindCutSceneInst(void *, s32);
struct gameai_path_bits_s {
    u32 words[8];
};
struct gameai_update_node_s {
    u32 unk0;
    struct gaiv3 position;
    u8 unk10[0x2C];
    struct gameai_special_s special;
    u8 unk48[0x10];
};
struct gameai_update_connection_s {
    u8 first;
    u8 second;
    u8 unk2[0x26];
};
struct gameai_update_path_s {
    u8 unk0[0x12];
    u16 connectionCount;
    u8 unk14[4];
    struct gameai_path_bits_s updatedNodes;
    struct gameai_path_bits_s previousInsideNodes;
    struct gameai_path_bits_s insideNodes;
    struct gameai_update_node_s *nodes;
    struct gameai_update_connection_s *connections;
};
struct gameai_update_paths_s {
    u8 count;
    struct gameai_update_path_s **paths;
};
struct gameai_update_system_s {
    u8 unk0[0xC];
    struct gameai_update_paths_s *pathSystem;
    u8 unk10[0x18];
    s32 boxCount;
    struct gaibox_s *boxes;
    u8 unk30[0x1348];
    u8 nextBox;
};
void AIPathNodeUpdatePos(struct gameai_update_system_s *, struct gameai_update_path_s *, struct gameai_update_node_s *);
s32 AIScriptProcess(void *, void *, void *, void *, f32);
extern f32 lbl_80408E9C;
struct gameai_joint_model_s {
    u8 unk0[0xA0];
    u32 jointMask;
};
struct gameai_model_entry_s {
    u8 unk0[0x20];
    struct gameai_joint_model_s *model;
    u8 unk24[0x24];
};
struct gameai_joint_object_s {
    u8 unk0[0x60];
    f32 unk60;
    f32 unk64;
};
struct gameai_joint_entry_s {
    u32 unk0;
    struct gameai_joint_object_s *object;
    u8 unk8[0x4C];
};
struct gameai_joint_table_s {
    u8 unk0[0x18];
    struct gameai_joint_entry_s *joints;
    s16 *jointIndices;
    struct gameai_model_entry_s *models;
};
s32 NuAngAdd(s32, s32);
void fn_8000DC80(void *, const struct gaiv3 *);
void fn_8000E498(void *, s32);
void fn_80027404(struct gameai_joint_object_s *, void *, s32, s16 *);
s32 MakeLayerList(struct gameai_joint_entry_s *, s16 *, u32);
extern s32 lbl_804093AC;
struct gameai_position_state_s {
    u8 unk0[0x6C];
    struct gaiv3 position;
};
struct gameai_position_object_s {
    u8 unk0[0x78];
    struct gaiv3 unk78;
    u8 unk84[0xC];
    struct gaiv3 position;
    struct gaiv3 unk9C;
    struct gaiv3 unkA8;
    u8 unkB4[0x13C];
    f32 radius;
    u8 unk1F4[0x14];
    u32 motionFlags;
    u8 unk20C[0x80];
    u8 drawResult;
    u8 unk28D[0x63];
    struct gameai_position_state_s *state;
    u8 unk2F4[0x53];
    u8 unk347;
    u8 unk348[0xBA4];
    void *playerPacket;
    u8 unkEF0[0x34];
    u32 flagsF24;
    u8 unkF28[0xC];
    f32 unkF34;
    u8 unkF38[0x152];
    u8 unk108A;
    u8 unk108B;
    f32 unk108C;
};
struct numtx_s;
s32 NuCameraClipTestBoundingSphere(struct gaiv3 *, struct numtx_s *, f32);
void InitPlayerShadow(void *);
s32 SetPlayerOnSurface(void *, s32);
s32 ClearPlayerContext(void *);
void ResetPlayerContexts(void *);
extern struct gaiv3 lbl_803E04C4;
extern struct numtx_s lbl_801B0F08;
extern f32 lbl_804099AC;
extern f32 lbl_804099B0;
void CheckAIArea(struct gaibox_s *box);
s32 LevelCharacterName(s32 arg0);

struct forceobj_s *FindForceObject(void *world, char *name, void *id) {
    struct forceobj_s *obj = *(struct forceobj_s **)((s8 *)world + 0x58C);
    s32 i;

    if (*(s32 *)((s8 *)world + 0x57C) == 0) {
        for (i = 0; i < *(s32 *)((s8 *)world + 0x590); i++, obj++) {
            if (id != NULL) {
                if (fn_80013890(obj->id, id) != 0) return obj;
            } else if (NuStrICmp(obj->name, name) == 0) {
                return obj;
            }
        }
    }
    return NULL;
}

void *fn_801272FC(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    char sp8[0x10];
    f32 temp_f1;
    f32 var_f31;
    s16 temp_r9;
    s32 temp_r0;
    s32 var_r28;
    void *var_r27;
    void *var_r31;
    var_r27 = NULL;
    if ((s32) (*(s32 *)((s8 *)(arg0) + (0x57C))) != 0) {
        return NULL;
    }
    var_f31 = 3.4028235e+38f;
    var_r28 = 0;
    var_r31 = (*(void **)((s8 *)(arg0) + (0x58C)));
    if (var_r28 < (s32) (*(s32 *)((s8 *)(arg0) + (0x590)))) {
        do {
            if (!((*(u16 *)((s8 *)(var_r31) + (0x20))) & 3) && ((arg2 == 0) || ((temp_r0 = (*(s32 *)((s8 *)((*(void **)((s8 *)(var_r31) + (0x4C)))) + (0x34))), (((temp_r0 & 0x02000000) == 0) == 0)) && (temp_r0 & 0x10000000) && ((*(s32 *)((s8 *)((*(void **)((s8 *)(arg1) + (0x64)))) + (4))) & 4) && ((temp_r9 = (*(s16 *)((s8 *)(var_r31) + (0x22))), ((temp_r9 == -1) != 0)) || (temp_r9 != (s16) (*(s16 *)((s8 *)(arg1) + (0x282))))))) && ((temp_f1 = fn_8000CD08(var_r31 + 0x78, arg1 + 0x90, sp8), ((arg3 == 0) == 0)) || (temp_f1 < (*(f32 *)((s8 *)(var_r31) + (0x74))))) && (temp_f1 < var_f31)) {
                var_f31 = temp_f1;
                var_r27 = var_r31;
            }
            var_r28 += 1;
            var_r31 += 0xF4;
        } while (var_r28 < (*(s32 *)((s8 *)(arg0) + (0x590))));
    }
    return var_r27;
}

s32 fn_8012741C(struct force_world_s *world, struct NUGAMEOBJECT_s *actor, s32 filter, s32 ignoreDistance)
{
    s32 delta[3];
    register s32 count asm("r30") = 0;
    register s32 i asm("r27");
    struct forceobj_s *obj;

    if (world->disabled)
        return 0;
    obj = world->objects;
    i = 0;
    if (count < world->count) do {
        if (obj->flags & 3)
            continue;
        if (filter) {
            s32 flags = obj->params->flags;
            s16 id;
            if (!(flags & 0x02000000))
                continue;
            if (!(flags & 0x10000000))
                continue;
            if (!(actor->characterData->flags04 & 4))
                continue;
            id = obj->index;
            if (id != -1 && id == *(s16 *)((u8 *)actor + 0x282))
                continue;
        }
        if (ignoreDistance || fn_8000CD08(obj->position, (u8 *)actor + 0x90, delta) < obj->radius)
            count++;
    } while (i++, obj++, i < world->count);
    return count;
}

void fn_80127518(struct g7518 *p) {
    s32 i;
    u16 v;
    if (p != NULL) {
        for (i = 0; i < p->count; i++) {
            if ((*((u8 *)p + i * 16 + 0x30) & 0xC) == 0 && (*((u8 *)p + i * 16 + 0x30) & 3) && NuSpecialExists(&p->ents[i]) != 0) {
                if (*((u8 *)p + i * 16 + 0x30) & 1) v = p->owner->flags ^ 0x100; else v = p->owner->flags;
                NuSpecialSetVisibility(&p->ents[i], (v >> 8) & 1);
            }
        }
    }
}

void fn_801275D4(void *arg0) {
    f32 v[3];
    s32 i;
    struct gai_rec *r;
    f32 dy;

    if (lbl_8040AFB8 != 0 && lbl_80408F00 == -0.1f && lbl_801D59D6[0] != 0
        && NuFmod(lbl_803E04B0[0], 0.2f) < 0.1f) {
        r = *(struct gai_rec **)((u8 *)lbl_80409410 + 0x5D4);
        if (r != NULL) {
            i = 0;
            if (i < *(s32 *)((u8 *)arg0 + 0x5D8)) {
                dy = 0.6f;
                do {
                    if (r->flags & 8) {
                        if ((*(u16 *)(*(u8 **)r + 0x20) & 0x101) == 0) {
                            v[0] = *(f32 *)(*(u8 **)r + 0x78);
                            v[1] = *(f32 *)(*(u8 **)r + 0x7C) + dy;
                            v[2] = *(f32 *)(*(u8 **)r + 0x80);
                            MiniKitDetector(v);
                        }
                    }
                    r = (struct gai_rec *)((u8 *)r + r->size);
                } while (++i < *(s32 *)((u8 *)arg0 + 0x5D8));
            }
        }
    }
}

/* Stripped words, VuMath.h header copies, and asm-only edforLoadPage/GameCreatureOpponentSelection/fn_80128D58 pools (0x801ACDC4..0x801ACEB8). */
static const u32 unk_801ACDC4[3] = { 0, 0x3F800000, 0x3DCCCCCD };

static const char unk_801ACDD0[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_801ACDF8[] = "VuMtxInitRot NOT fully implemented!";

static const u32 unk_801ACE1C[7] = { 0, 0x3ECCCCCD, 0x42C80000, 0x3E800000, 0x40400000, 0x3F800000, 0 };

static const char unk_801ACE38[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_801ACE60[] = "VuMtxInitRot NOT fully implemented!";

void *fn_801276E4(void *arg0, s32 id, s32 *outIdx) {
    struct gai_rec *r = *(struct gai_rec **)((u8 *)arg0 + 0x5D4);
    s32 n, i;
    if (r != NULL) {
        n = 0;
        for (i = 0; i < *(s32 *)((u8 *)arg0 + 0x5D8); i++) {
            if (r->id == id) {
                if ((r->flags & 8) && outIdx != NULL) *outIdx = n;
                return r;
            }
            if (r->flags & 8) n++;
            r = (struct gai_rec *)((u8 *)r + r->size);
        }
    }
    if (outIdx != NULL) *outIdx = -1;
    return NULL;
}

void fn_80127FBC(void *arg0) {
    s32 i;
    for (i = 0; i < 0x180; i++) {
        (*(struct gai7fbc_s **)((u8 *)arg0 + 0x580))[i].a = -1;
        (*(struct gai7fbc_s **)((u8 *)arg0 + 0x580))[i].b = -1;
    }
    *(s32 *)((u8 *)arg0 + 0x584) = 0;
    *(s32 *)((u8 *)arg0 + 0x588) = 0;
}

#define IN_SET(set, id) (((set) & (uint64)1 << (id)) != 0)
#define knows(mind, id) IN_SET((mind)->known, id)
#define spares(walker, id) IN_SET((walker)->spared, id)
#define is_in(set, id) IN_SET(set, id)
#define may_know(walker, id) IN_SET(WORLD->objectsys->seen.of[(walker)->api.index], id)

static const float farthest = 3.40282347e+38f;

extern float NuVecDist(NUVEC *a, NUVEC *b, NUVEC *delta);
extern worldinfo_s *WORLD asm("lbl_80409410");
extern float current_opponent_bias asm("lbl_80409994");
extern GameObject_s *player2 asm("lbl_80409008");
extern GameObject_s *player asm("lbl_80409004");
extern float FRAMETIME asm("lbl_80408E9C");
extern GameObject_s *alert_obj asm("lbl_8040B010");
extern NUVEC alert_pos asm("lbl_804017EC");
extern int Level asm("lbl_804093AC");

static inline int CanSeeOrHearOpponent(APIOBJECT_s *walker, APIOBJECT_s *other, float distance, uint64 always, float x,
    float z) {
    if (is_in(always, other->index)) {
        return 1;
    }
    if (Level == LEVEL_MAP && other->player_number != -1) {
        return 0;
    }
    if (!IN_SET(WORLD->objectsys->seen.of[walker->index], other->index)) {
        return 0;
    }
    if (walker->can_see_behind) {
        return 1;
    }
    if (walker->object->facing.x * x + walker->object->facing.z * z >= 0.0f) {
        return 1;
    }
    if (distance < walker->hear_distance && other->object->noticed) {
        return 1;
    }
    return 0;
}

void GameCreatureOpponentSelection(aisys_s *system, int count, GameObject_s **all, int ngoodies, GameObject_s **goodies,
    int nbaddies,
    GameObject_s **baddies, uint64 always, float step) {
    GameObject_s *goody;
    GameObject_s *baddy;
    GameObject_s *best;
    GameObject_s *creature;
    float distance;
    float nearest;
    float near;
    int budget = 32;
    int done = 0;
    NUVEC between = {0.0f, 0.0f, 0.0f};
    int known;
    int64 bit;
    int i;
    int j;

    distance = 0.0f;
    if (system && ngoodies) {
        if (!nbaddies) {
            done = 1;
        }

        if (alert_obj && !(alert_obj->api.halves.low & (APIOBJF_BADDIE | APIOBJF_NEUTRAL))) {
            for (j = 0; j < nbaddies; j++) {
                int64 one = 1;

                baddy = baddies[j];
                if (knows(baddy->api.packet, alert_obj->api.index)) {
                    baddy->api.object->alerted_by = alert_obj;
                    baddy->api.object->alert_time = 5.0f;
                } else {
                    between.x = alert_pos.x - baddy->api.middle.x;
                    if (between.x < baddy->api.hear_distance) {
                        between.z = alert_pos.z - baddy->api.middle.z;
                        if (between.z < baddy->api.hear_distance) {
                            between.y = alert_pos.y - baddy->api.middle.y;
                            if (between.y < baddy->api.highest && between.y > baddy->api.lowest) {
                                distance = between.x * between.x + between.z * between.z;
                                if (distance < baddy->api.hear_distance * baddy->api.hear_distance) {
                                    baddy->api.object->alerted_by = alert_obj;
                                    baddy->api.packet->known |= one << alert_obj->api.index;
                                    baddy->api.object->alert_time = 5.0f;
                                }
                            }
                        }
                    }
                }
            }
            alert_obj = 0;
        }

        if (system->next_enemy >= ngoodies) {
            system->next_enemy = 0;
        }
        while (budget > 0 && !done) {
            while (system->next_enemy < ngoodies && budget > 0) {
                goody = goodies[system->next_enemy];
                best = 0;
                nearest = farthest;
                for (i = 0; i < nbaddies; i++) {
                    budget--;
                    baddy = baddies[i];
                    known = 0;

                    if (baddy->api.object->cannot_be_seen) {
                        goody->api.packet->known &= ~((uint64)1 << baddy->api.index);
                    } else {
                        bit = 1;
                        if (knows(goody->api.packet, baddy->api.index)) {
                            distance = NuVecDist(&baddy->api.position, &goody->api.position, &between);
                            known = 1;
                            if (distance >= goody->api.sight + baddy->api.attention_distance) {
                                goody->api.packet->known &= ~(bit << baddy->api.index);
                            }
                        } else if (may_know(goody, baddy->api.index)) {
                            distance = NuVecDist(&baddy->api.position, &goody->api.position, &between);
                            known = 1;
                            if (CanSeeOrHearOpponent(&goody->api, &baddy->api, distance, always, between.x,
                                between.z)) {
                                goody->api.packet->known |= (uint64)1 << baddy->api.index;
                            }
                        }
                    }

                    if (goody->api.object->cannot_be_seen) {
                        baddy->api.packet->known &= ~((uint64)1 << goody->api.index);
                    } else if (baddy->api.object->alerted_by == goody) {
                        if (!known) {
                            distance = NuVecDist(&baddy->api.position, &goody->api.position, &between);
                        }
                        baddy->api.packet->known |= (uint64)1 << goody->api.index;
                        if (distance < baddy->api.sight + goody->api.attention_distance) {
                            baddy->api.object->alert_time -= FRAMETIME;
                            if (baddy->api.object->alert_time < 0.0f) {
                                baddy->api.object->alerted_by = 0;
                                baddy->api.object->alert_time = 0.0f;
                            }
                        }
                    } else {
                        bit = 1;
                        if (knows(baddy->api.packet, goody->api.index)) {
                            if (!known) {
                                distance = NuVecDist(&baddy->api.position, &goody->api.position, &between);
                            }
                            known = 1;
                            if (distance >= baddy->api.sight + goody->api.attention_distance) {
                                baddy->api.packet->known &= ~(bit << goody->api.index);
                            }
                        } else if (may_know(baddy, goody->api.index)) {
                            if (!known) {
                                distance = NuVecDist(&baddy->api.position, &goody->api.position, &between);
                            }
                            known = 1;
                            if (CanSeeOrHearOpponent(&baddy->api, &goody->api, distance, always, -between.x,
                                -between.z)) {
                                baddy->api.packet->known |= (uint64)1 << goody->api.index;
                            }
                        }
                    }

                    if (knows(goody->api.packet, baddy->api.index) || knows(baddy->api.packet, goody->api.index)) {
                        if (!known) {
                            distance = NuVecDist(&baddy->api.position, &goody->api.position, &between);
                        }

                        if ((goody->api.character->flags & CDATA_UNTARGETABLE)
                            || (goody->api.object->character_id == CHAR_JARJARBINKS && !goody->api.is_player) ||
                            (goody->api.character->game->variant == VARIANT_BATTLE
                                && baddy->api.character->game->variant == VARIANT_BATTLE)) {
                            baddy->api.object->spared |= (uint64)1 << goody->api.index;
                        } else if (baddy->api.object->fights_players_only && goody->api.object != player && goody->api.object != player2) {
                            baddy->api.object->spared |= (uint64)1 << goody->api.index;
                        } else if (!spares(baddy->api.object, goody->api.index)) {
                            if (distance < baddy->api.packet->next_nearest_opponent_range) {
                                baddy->api.packet->next_nearest_opponent = goody;
                                baddy->api.packet->next_nearest_opponent_range = distance;
                            }
                            if (baddy->api.packet->opponent == goody) {
                                near = distance - current_opponent_bias;
                            } else {
                                near = distance;
                            }
                            if (knows(baddy->api.packet, goody->api.index)) {
                                if (baddy->api.packet->next_opponent) {
                                    if (goody->api.is_player && baddy->api.object->prefers_players) {
                                        if (!baddy->api.packet->next_opponent->is_player
                                            || near < baddy->api.packet->next_opponent_range) {
                                            nearest = distance;
                                            best = baddy;
                                        }
                                    }
                                } else if (!baddy->api.packet->requires_los || may_know(baddy,
                                    goody->api.index) || baddy->api.object->alerted_by == goody) {
                                    if (near < nearest) {
                                        nearest = distance;
                                        best = baddy;
                                    }
                                }
                            }
                        }
                        if (distance < goody->api.packet->next_nearest_opponent_range) {
                            goody->api.packet->next_nearest_opponent = baddy;
                            goody->api.packet->next_nearest_opponent_range = distance;
                        }
                        if (goody->api.packet->opponent == baddy) {
                            near = distance - current_opponent_bias;
                        } else {
                            near = distance;
                        }
                        if (knows(goody->api.packet, baddy->api.index)
                            && (!goody->api.packet->requires_los || may_know(goody, baddy->api.index)) &&
                            near < goody->api.packet->next_opponent_range) {
                            goody->api.packet->next_opponent = baddy;
                            goody->api.packet->next_opponent_range = distance;
                        }
                    }
                }

                if (best && best->api.packet->next_opponent != goody) {
                    best->api.packet->next_opponent = goody;
                    best->api.packet->next_opponent_range = nearest;
                    system->found_enemy = 1;
                    if (knows(goody->api.packet, best->api.index)) {
                        if (!goody->api.packet->next_opponent_is_threat
                            || nearest < goody->api.packet->next_opponent_range) {
                            goody->api.packet->next_opponent = best;
                            goody->api.packet->next_opponent_range = nearest;
                            goody->api.packet->next_opponent_is_threat = 1;
                        }
                    }
                }
                system->next_enemy++;
                if (system->next_enemy >= ngoodies) {
                    system->next_enemy = 0;
                    if (system->found_enemy) {
                        system->found_enemy = 0;
                        done = 0;
                    } else {
                        done = 1;
                    }
                }
            }
        }

        if (done) {
            system->next_enemy = 0;
            for (j = 0; j < count; j++) {
                creature = all[j];
                if (creature->api.object->packet->freeze_target) {
                    creature->api.packet->opponent = creature->api.object->packet->freeze_target;
                    creature->api.packet->opponent_range = NuVecDist(&creature->api.position,
                        &creature->api.packet->opponent->position, &between);
                    creature->api.packet->opponent_is_threat = 1;
                } else {
                    creature->api.packet->opponent = creature->api.packet->next_opponent;
                    creature->api.packet->opponent_range = creature->api.packet->next_opponent_range;
                    creature->api.packet->opponent_is_threat = creature->api.packet->next_opponent_is_threat;
                }
                creature->api.packet->nearest_opponent = creature->api.packet->next_nearest_opponent;
                creature->api.packet->nearest_opponent_range = creature->api.packet->next_nearest_opponent_range;
                creature->api.packet->next_nearest_opponent = 0;
                creature->api.packet->next_nearest_opponent_range = farthest;
                creature->api.packet->next_opponent = 0;
                creature->api.packet->next_opponent_range = farthest;
                creature->api.packet->next_opponent_is_threat = 0;
                if (is_in(always, creature->api.index)) {
                    creature->api.packet->draws_attention = 1;
                } else {
                    creature->api.packet->draws_attention = 0;
                }
                creature->api.object->noticed = 0;
                creature->api.object->spared = 0;
            }
        }
    }
}

/* Retail .rodata 0x801ACE90..0x801ACEB8 (stripped/unmatched pool). */
static const u32 unk_801ACE90[10] = {
    0, 0xBF59999A, 0x3F59999A, 0x7F7FFFFF, 0x3E800000, 0x3F800000, 0x3F000000, 0x3DCCCCCD,
    0x43300000, 0x80000000,
};

void GameAISysStartFrame(struct gameai_update_system_s *system)
{
    if (system != NULL) {
        s32 i;

        if (system->pathSystem != NULL) {
            for (i = 0; i < system->pathSystem->count; ++i) {
                struct gameai_update_path_s *path;
                memset(&system->pathSystem->paths[i]->updatedNodes, 0, 0x20);
                path = system->pathSystem->paths[i];
                path->previousInsideNodes = path->insideNodes;
                memset(&system->pathSystem->paths[i]->insideNodes, 0, 0x20);
            }
            for (i = 0; i < system->pathSystem->count; ++i) {
                s32 j;
                for (j = 0; j < system->pathSystem->paths[i]->connectionCount; ++j) {
                    struct gameai_update_path_s *path = system->pathSystem->paths[i];
                    struct gameai_update_connection_s *connection = &path->connections[j];
                    struct gameai_update_node_s *node = &path->nodes[connection->first];
                    if (NuSpecialExists(&node->special)) {
                        AIPathNodeUpdatePos(system, system->pathSystem->paths[i], node);
                    }

                    node = &system->pathSystem->paths[i]->nodes[connection->second];
                    if (NuSpecialExists(&node->special)) {
                        AIPathNodeUpdatePos(system, system->pathSystem->paths[i], node);
                    }
                }
            }
        }

        if (system->nextBox < system->boxCount) {
            CheckAIArea(&system->boxes[system->nextBox]);
            if (++system->nextBox >= system->boxCount) {
                system->nextBox = 0;
            }
        }

        for (i = 0; i < ((struct gaisys_s *)lbl_80409410)->nprocs; ++i) {
            struct gaisys_s *scripts = lbl_80409410;
            AIScriptProcess(system, NULL, NULL, &scripts->procs[i], lbl_80408E9C);
        }
    }
}
static const char str_Format_LevelNum[] __attribute__((section(".rodata"))) = "Level%d";
static const char str_GameVar_Level[] __attribute__((section(".rodata"))) = "Level";

void CheckAIArea(struct gaibox_s *box)
{
    struct NUGAMEOBJECT_s *object;
    s32 i;
    f32 offset[3];
    s32 flags;

    box->objectMask = 0;
    box->flags &= ~7;
    object = lbl_80409430;
    i = 0;
    if (i < lbl_8040B058) {
        f32 minValue = 0.0f;
        f32 minY = -0.1f;
        do {
            if ((object->flags20C & 0x80080000) == 0x80080000 &&
                object->playerPacket != NULL &&
                (object->unk28F == 0 || object->unk103C > minValue)) {
                NuVecSub(offset, object->position, box->pos);
                NuVecRotateY(offset, offset, -box->yrot);
                if (offset[0] >= -box->x && offset[1] >= minY &&
                    offset[2] >= -box->z && offset[0] <= box->x &&
                    offset[1] <= box->y && offset[2] <= box->z) {
                    box->objectMask |= 1ULL << object->maskIndex;
                    if (object->playerPacket != NULL && (object->flags20C & 0x01000000)) {
                        box->flags |= 1;
                    }
                    flags = object->motionFlags;
                    if (flags & 1) {
                        box->flags |= 4;
                    } else if (!(flags & 4)) {
                        box->flags |= 2;
                    }
                }
            }
            i++;
            object++;
        } while (i < lbl_8040B058);
    }
}

static const char str_GameVar_Everyone[] = "Everyone";
static const char str_MoveMode_RUN[] __attribute__((section(".rodata"))) = "RUN";
static const char str_MoveMode_WALK[] __attribute__((section(".rodata"))) = "WALK";
static const char str_MoveMode_TIPTOE[] __attribute__((section(".rodata"))) = "TIPTOE";

void GameAILoad(u8 *w, s32 mode) {
    char name[8];
    u8 tmp[8];
    s32 i, j, k;
    s32 f;
    s32 n;
    struct a138_i *it;
    struct a138_e *e;

    if (mode <= 11 && *(struct a138_l **)(w + 0xC) != NULL) {
        for (i = 0; i < (*(struct a138_l **)(w + 0xC))->count; i++) {
            it = (*(struct a138_l **)(w + 0xC))->items[i];
            for (j = 0; j < it->n; j++) {
                e = &it->e[j];
                for (k = 0; k < 2; k++) {
                    f = e->a[k];
                    e->a[k] = 0;
                    if (f & 1) e->a[k] = 1;
                    if (f & 2) e->a[k] |= 2;
                    if (f & 8) e->a[k] |= 0x40000000;
                    if (f & 0x10) e->a[k] |= 0x80000000;
                    if (f & 0x20) e->a[k] |= 4;
                    if (f & 0x40) e->a[k] |= 8;
                    if (f & 0x80) e->a[k] |= 0x10;
                    if (f & 0x100) e->a[k] |= 0x20;
                    e->b[k] = e->a[k];
                }
            }
        }
    }
    n = EdFileReadChar();
    if (n != 0 && n <= 8) {
        EdFileRead(name, n);
        if (NuStrICmp(name, "LEGO") == 0) {
            EdFileReadInt();
            *(void **)(w + 0x137C) = AISysBufferAlloc(tmp, w + 4, 4);
        }
    }
}

s32 fn_8012A2EC(u8 *c) {
    f32 thr = 2.0f;
    if (c[0x28F] == 0 && !(*(s32 *)(*(u8 **)(c + 4) + 0x118) & 0x8000) && (*(s32 *)(c + 0x20C) & 0x40000)) {
        s32 f = *(s32 *)(*(u8 **)(c + 0x64) + 4);
        if (!(f & 0x08000000) && *(f32 *)(c + 0x1E8) > thr) {
            if (!(f & 0x04000000)) {
                StartBigJump(*(void **)c, c + 0x1DC, 0, 0.5f);
            } else {
                *(struct gaiv3 *)(c + 0x9C) = *(struct gaiv3 *)(c + 0x1DC);
                *(struct gaiv3 *)(c + 0x6C) = *(struct gaiv3 *)(c + 0x9C);
                *(struct gaiv3 *)(c + 0x78) = lbl_801D5964;
                fn_800A3224(*(void **)c);
                *(f32 *)(c + 0x1E8) = 0.0f;
            }
        }
    }
    return 0;
}

s32 fn_8012A3F4(u8 *w, struct gaihandle *h) {
    struct gaigroup *g;
    s32 i, j, k;
    u8 *o;

    if (h != NULL && NuSpecialExists(h) != 0) {
        g = *(struct gaigroup **)((u8 *)lbl_80409410 + 0x2D0);
        if (g != NULL) {
            for (i = 0; i < *(s32 *)((u8 *)lbl_80409410 + 0x2D4); i++) {
                for (j = 0; j < g->n; j++) {
                    if (fn_80013890(h, &g->h[j]) != 0) {
                        for (k = 0; k < g->n; k++) {
                            if (NuSpecialGetVisibility(&g->h[k]) != 0) {
                                *h = g->h[k];
                                return 1;
                            }
                        }
                        return 0;
                    }
                }
                g = (struct gaigroup *)((u8 *)g + g->size);
            }
        }
        for (i = 0; i < *(s32 *)(*(u8 **)(*(u8 **)(w + 0x1388) + 0x1A0) + 0x6C); i++) {
            o = *(u8 **)(*(u8 **)(*(u8 **)(w + 0x1388) + 0x1A0) + 0x70) + i * 0xD0;
            if (o != h->obj && (*(s32 *)(o + 0xB8) & 2)
                && !(fn_8000ED40(*(f32 *)(o + 0x70) - *(f32 *)(h->obj + 0x70)) > lbl_804099C4)
                && !(fn_8000ED40(*(f32 *)(o + 0x74) - *(f32 *)(h->obj + 0x74)) > lbl_804099C4)
                && !(fn_8000ED40(*(f32 *)(o + 0x78) - *(f32 *)(h->obj + 0x78)) > lbl_804099C4)) {
                h->obj = o;
                return 1;
            }
        }
    }
    return 0;
}

void fn_8008F24C(void (*)(const struct gaiv3 *, s32, s32, s32));

void GameAISysInit(void)
{
  fn_80083A3C(lbl_801E1158);
  fn_80083A44(lbl_801E0D08);
  fn_8008F224(LevelCharacterTypeID);
  fn_8008F22C(GlobalCharacterName);
  fn_8008F234(LevelCharacterGlobalID);
  fn_8008F23C(GlobalCharacterTypeID);
  fn_8008F244(LevelCharacterName);
  fn_8008F24C(GlobalCharacterRender);
  fn_8008F254(GlobalCharacterHGobj);
  fn_8008F25C(ClearAICreatures);
  fn_8008F264(GetCharacterGoalSpeed);
  fn_8008F26C(GetViewRange);
  fn_8008F274(GetHearDistance);
  fn_8008F27C(GetMaxViewHeight);
  fn_8008F284(GetMinViewHeight);
  fn_8008F454(GameAILoad);
  fn_8008F434(PreparingForSpecialMove);
  fn_8008F43C(MidSpecialMove);
  fn_8008F444(GameAIActionParseSpeed);
  fn_8008F44C(fn_8012A2EC);
  fn_8008F28C(fn_8012A3F4);
  lbl_80408CE0 = 1;
  lbl_80408CDC = 0.2f;
  lbl_80408CE2 = (lbl_80408CE1 = 0);
  lbl_80408CE8 = (lbl_80408CE4 = 0.0f);
}

s32 fn_8012A718(struct gameai_position_object_s *object, struct gameai_update_node_s *node)
{
    u32 blocked = object->motionFlags & 0x400;

    if (!blocked &&
        (object->unkF34 >= lbl_804099AC ||
         (object->drawResult == 0 && !(object->flagsF24 & 8) && lbl_804099B0 > 0.0f))) {
        struct gaiv3 center = node->position;
        center.y += object->radius;
        if (NuCameraClipTestBoundingSphere(&center, &lbl_801B0F08, object->radius)) {
            object->state->position = node->position;
            object->unk9C = lbl_803E04C4 = object->position = object->unkA8 = object->state->position;
            object->unk78 = lbl_801D5964;
            InitPlayerShadow(object);
            SetPlayerOnSurface(object, 0);
            {
                f32 value = 0.0f;
                object->unk108A = blocked;
                object->unk108B = blocked;
                object->unk347 = blocked;
                object->unk108C = value;
            }
            ClearPlayerContext(object);
            ResetPlayerContexts(object->playerPacket);
            return 1;
        }
    }
    return 0;
}

enum {
    JUMPPHASE_NONE,
    JUMPPHASE_WALK_UP,
    JUMPPHASE_WAIT,
    JUMPPHASE_WATCH,
    JUMPPHASE_READY,
    JUMPPHASE_JUMP,
};

enum {
    LINKMOVE_NONE,
    LINKMOVE_ZIPUP,
    LINKMOVE_BIGJUMP,
};

extern int IsCatagory_(GameObject_s *obj, int category) asm("IsCatagory");
extern int NuSpecialGetInstanceix(NUHSPECIAL *handle);
extern TERRSET *CurTerr asm("lbl_8040AE4C");
extern void AIPathNodeUpdatePos_(aisys_s *system, AIPATH_s *path, AIPATHNODE_s *node) asm("AIPathNodeUpdatePos");
extern int NuSpecialExists_(NUHSPECIAL *handle) asm("NuSpecialExists");
extern int TryToTeleportToNextNode(GameObject_s *obj, AIPATHNODE_s *node) asm("fn_8012A718");

int MidSpecialMove(void *sys, AIPACKET_s *packet, APIOBJECT_s *api) {
    GameObject_s *obj = api->object;
    int flags;
    int near;
    float drop;
    int n;
    int platform;

    obj->link_wait -= FRAMETIME;
    if (obj->link_wait < 0.0f) {
        obj->link_wait = 0.0f;
    }
    if (obj->ai.special_move_node) {
        if (TryToTeleportToNextNode(obj, obj->ai.special_move_node)) {
            obj->ai.special_move_node = 0;
            return 0;
        }
        switch (obj->link_move) {
        case LINKMOVE_ZIPUP:

            switch (obj->link_phase) {
            case 0:
                if (obj->packet->context == CONTEXT_TELEPORT || obj->packet->context == CONTEXT_ZIPUP
                    || (obj->packet->context == CONTEXT_JUMP && obj->packet->jump_type == JUMPTYPE_ZIPUP)) {
                    obj->ai.move_position = obj->ai.special_move_node->position;
                    obj->ai.move_position_radius = 0.0f;
                    api->push_priority |= PUSH_IN_SPECIAL_MOVE;
                    return 1;
                }
                obj->link_phase = 1;
                obj->link_wait = 1.0f;
            case 1:
                obj->ai.move_position = obj->ai.special_move_node->position;
                obj->ai.move_position_radius = 0.0f;
                if (obj->ai.node == obj->ai.special_move_node - obj->ai.now.path->nodes
                    || obj->link_wait == obj->ai.move_position_radius) {
                    obj->ai.special_move_node = 0;
                    obj->link_move = LINKMOVE_NONE;
                    obj->link_phase = 0;
                    obj->link_wait = 1.0f;
                    break;
                }
                api->push_priority |= PUSH_IN_SPECIAL_MOVE;
                return 1;
            }
            return 0;
        case LINKMOVE_BIGJUMP:
            if (obj->packet->context == CONTEXT_BIGJUMP) {
                obj->packet->jump_to = obj->ai.special_move_node->position;
                if (obj->character_id == CHAR_YODA) {
                    drop = obj->bottom * obj->api.scale;
                    obj->packet->jump_to.y -= drop;
                }
                api->push_priority |= PUSH_IN_SPECIAL_MOVE;
                return 1;
            }
            obj->ai.special_move_node = 0;
            obj->link_move = LINKMOVE_NONE;
            obj->link_phase = 0;
            obj->link_wait = 1.0f;
            return 0;
        }

        flags = packet->now.connection->flags[packet->now.end] & packet->cnx_flags;
        if (packet->special_move_phase == JUMPPHASE_JUMP) {
            if (!obj->packet->context) {
                packet->special_move_phase = JUMPPHASE_NONE;
            } else {
                obj->packet->controller->pressed |= PAD_CROSS;
                api->push_priority |= PUSH_IN_SPECIAL_MOVE;
                return 1;
            }
        }

        if (NuSpecialExists_(&obj->ai.special_move_node->special)
            && (obj->ai.special_move_node->flags & NODEFLAG_MOVES)) {
            near = 1;
            if (obj->ai.now.path) {
                n = obj->ai.special_move_node - obj->ai.now.path->nodes;
                if (!(obj->ai.now.path->moved[n / 8] & (1 << (n % 8)))) {
                    AIPathNodeUpdatePos_(sys, obj->ai.now.path, (AIPATHNODE_s *)obj->ai.special_move_node);
                }
            }
            if (obj->api.on_ground && obj->api.platform != -1 && CurTerr) {
                platform = CurTerr->platforms[obj->api.platform].inst_id;
                if (NuSpecialGetInstanceix(&obj->ai.special_move_node->special) == platform) {
                    near = 0;
                }
            }
        } else {
            near = 0;
        }

        if (api->stuck_time > 2.0f) {
            obj->ai.special_move_node = 0;
        } else if (!near && obj->ai.node == obj->ai.special_move_node - obj->ai.now.path->nodes) {
            obj->ai.special_move_node = 0;
        } else if (obj->packet->context && obj->api.position.y < obj->ai.special_move_node->low) {
            obj->ai.special_move_node = 0;
        }
        if (obj->ai.special_move_node) {
            if (Level == LEVEL_FACTORY_B && (flags & CNXFLAG_OBSTACLE) && IsCatagory_(obj, CATAGORY_ASTROMECH)) {
                flags |= CNXFLAG_R2D2GLIDE;
            }

            if (!(flags & CNXFLAG_HOVERTUBE)) {
                if (flags & CNXFLAG_R2D2GLIDE) {
                    obj->packet->controller->held |= PAD_CROSS;
                    obj->packet->controller->pressed |= PAD_CROSS;
                } else if (obj->second_jump && obj->api.velocity.y < 0.0f) {
                    obj->packet->controller->pressed |= PAD_CROSS;
                    obj->second_jump = 0;
                }
            }
            obj->ai.move_position = obj->ai.special_move_node->position;
            obj->ai.move_position_radius = 0.0f;
            api->push_priority |= PUSH_IN_SPECIAL_MOVE;
            return 1;
        }
    }
    obj->link_move = LINKMOVE_NONE;
    obj->link_phase = 0;
    return 0;
}

extern float drop_back_in_timer asm("lbl_804099B0");
extern void StartBigJump_(GameObject_s *obj, NUVEC *goal, int slam, float factor) asm("StartBigJump");
extern float testjumpf asm("lbl_804099C8");
extern float NuVecXZDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta) asm("fn_8000CDFC");
extern int FreePlay asm("lbl_804091F8");
extern void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
extern void NuVecRotateY_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateY");
extern void NuVecScale(NUVEC *out, NUVEC *v, float scale);
extern float jumptol asm("lbl_804099D8");
extern int HIGHGAMEOBJECT asm("lbl_8040B058");
extern GameObject_s *Obj asm("lbl_80409430");
extern int NuSpecialIsSame(NUHSPECIAL *a, NUHSPECIAL *b) asm("fn_80013890");
extern float JUMPRANGE asm("lbl_804099CC");
extern float DBLJUMPRANGE asm("lbl_804099D0");
extern float JARJARJUMPRANGE asm("lbl_804099D4");
extern float jump_stuck_time asm("lbl_804099B8");

static inline void SetSpecialMove(GameObject_s *obj, AIPATHNODE_s *node, char move) {
    obj->ai.special_move_node = node;
    obj->link_move = move;
    obj->link_phase = 0;
    obj->link_wait = 0.0f;
}

static inline TUBE *tube_of(int index) {
    return &WORLD->tubes[index];
}

int PreparingForSpecialMove(AIPACKET_s *packet, APIOBJECT_s *api, int arrive) {
    GameObject_s *creature = api->object;
    AIPATHCNX_s *link = 0;
    int index = 0;
    int arrived = 0;
    AIPATHNODE_s *from = 0;
    AIPATHNODE_s *to = 0;
    int bits;
    int flags;
    int side;
    int i;
    GameObject_s *other;
    NUVEC diff;
    float length;
    float limit;
    float dist;
    float edge;

    bits = packet->now.connection->flags[packet->now.end];
    if (bits != 0 && (bits & CNXFLAG_NO_ENTRY) == 0) {
        flags = bits & packet->cnx_flags;

        if (flags == 0 || (bits & CNXFLAGS_CLOSED)) {
            packet->move_position = api->position;
            packet->move_position_radius = 0.0f;
            api->push_priority |= PUSH_BEFORE_SPECIAL_MOVE;
            return 1;
        }

        if (packet->now.on_path && (flags & CNXFLAG_R2D2GLIDE)) {
            link = packet->now.connection;
            from = &packet->now.path->nodes[link->ends[packet->now.end]];
            index = link->ends[packet->now.end == 0];
            to = &packet->now.path->nodes[index];
            if (bits & CNXFLAG_DONT_JUMP_NOW) {
                diff.x = to->position.x - from->position.x;
                diff.y = 0.0f;
                diff.z = to->position.z - from->position.z;
                length = from->radius - packet->move_radius;
                if (length < 0.0f) {
                    length = 0.0f;
                }
                NuVecScale(&diff, &diff, length / link->length);
                NuVecAdd(&packet->move_position, &from->position, &diff);
                packet->move_position_radius = 0.0f;
                packet->dont_jump_now = 1;
                api->push_priority |= PUSH_BEFORE_SPECIAL_MOVE;
                return 1;
            }
            dist = NuVecXZDistSqr(&api->position, &to->position, &diff);
            if (dist >= to->radius_squared) {
                if (TryToTeleportToNextNode(creature, to)) {
                    return 0;
                }
                packet->special_move_node = to;
                packet->special_move_phase = JUMPPHASE_NONE;
                creature->packet->controller->held |= PAD_CROSS;
                creature->packet->controller->pressed |= PAD_CROSS;
                packet->move_position = packet->special_move_node->position;
                packet->move_position_radius = 0.0f;
                api->push_priority |= PUSH_BEFORE_SPECIAL_MOVE;
                return 1;
            }
        }

        if (creature->character_id == CHAR_YODA) {
            if (flags & (CNXFLAG_JUMP | CNXFLAG_DBLJUMP | CNXFLAG_JARJARJUMP)) {
                flags |= CNXFLAG_BIGJUMP;
            }
        } else if (flags & (CNXFLAG_JUMP | CNXFLAG_DBLJUMP | CNXFLAG_JARJARJUMP)) {
            if (packet->now.on_path) {
                link = packet->now.connection;
                from = &packet->now.path->nodes[link->ends[packet->now.end]];
                index = link->ends[packet->now.end == 0];
                to = &packet->now.path->nodes[index];
                dist = NuVecXZDistSqr(&api->position, &to->position, &diff);

                if (dist < to->radius_squared) {
                    packet->special_move_phase = JUMPPHASE_NONE;
                } else if ((link->flags[packet->now.end] & CNXFLAG_NO_LANDING_TEST) == 0 && packet->node != index &&
                    (packet->now.path->last_reached[index / 8] & (1 << (index % 8)))) {
                    if (TryToTeleportToNextNode(creature, to)) {
                        return 0;
                    }
                    packet->special_move_phase = JUMPPHASE_WALK_UP;
                } else if (packet->special_move_phase == JUMPPHASE_NONE) {
                    dist = link->length * packet->now.along;
                    packet->special_move_phase = JUMPPHASE_WALK_UP;
                    if (packet->now.end) {
                        if (dist < from->radius) {
                            packet->special_move_phase = JUMPPHASE_NONE;
                        }
                    } else {
                        if (dist > link->length - to->radius) {
                            packet->special_move_phase = JUMPPHASE_NONE;
                        }
                    }
                }
            } else {
                packet->special_move_phase = JUMPPHASE_NONE;
            }
            if (packet->special_move_phase) {

                diff.x = to->position.x - from->position.x;
                diff.y = 0.0f;
                diff.z = to->position.z - from->position.z;
                length = from->radius;
                if (length < 0.0f) {
                    length = 0.0f;
                }
                NuVecScale(&diff, &diff, length / link->length);
                NuVecAdd(&packet->move_position, &from->position, &diff);
                dist = NuVecXZDistSqr(&api->position, &packet->move_position, &diff);
                if (arrive) {
                    if (dist < testjumpf * testjumpf || creature->api.stuck_time > jump_stuck_time) {
                        arrived = 1;
                        packet->move_position = api->position;
                    }
                }
                packet->move_position_radius = 0.0f;

                if (flags & CNXFLAG_JARJARJUMP) {
                    limit = JARJARJUMPRANGE;
                } else if (flags & CNXFLAG_DBLJUMP) {
                    limit = DBLJUMPRANGE;
                } else {
                    limit = JUMPRANGE;
                }
                if (packet->now.connection->flags[packet->now.end] & CNXFLAG_DONT_JUMP_NOW) {
                    packet->special_move_phase = JUMPPHASE_WALK_UP;
                    packet->dont_jump_now = 1;
                }
                switch (packet->special_move_phase) {
                case JUMPPHASE_WALK_UP:
                    if (arrived) {
                        if ((link->flags[packet->now.end] & CNXFLAG_NO_LANDING_TEST) == 0 && packet->node != index &&
                            (packet->now.path->last_reached[index / 8] & (1 << (index % 8)))) {
                            if (TryToTeleportToNextNode(creature, to)) {
                                return 0;
                            }
                        } else if ((packet->now.connection->flags[packet->now.end] & CNXFLAG_DONT_JUMP_NOW) == 0) {
                            if (packet->now.connection->flags[packet->now.end] & CNXFLAG_JUMP_NOW) {
                                packet->special_move_phase = JUMPPHASE_READY;
                            } else if (((from->flags | to->flags) & NODEFLAG_MOVES) && !NuSpecialIsSame(&from->special,
                                &to->special)) {
                                packet->special_move_phase = JUMPPHASE_WAIT;
                            } else {
                                packet->special_move_phase = JUMPPHASE_READY;
                            }
                        }
                    }
                    break;
                case JUMPPHASE_WAIT:
                    if (packet->now.connection->flags[packet->now.end] & CNXFLAG_JUMP_NOW) {
                        packet->special_move_phase = JUMPPHASE_READY;
                    } else {
                        dist = NuVecDist(&api->position, &to->position, &diff);
                        if (((from->flags | to->flags) & NODEFLAG_MOVES) == 0 || dist - to->radius > limit) {
                            packet->special_move_phase = JUMPPHASE_WATCH;
                            if ((to->flags & NODEFLAG_MOVES) == 0) {
                                creature->jump_dist = dist;
                            } else {
                                creature->jump_dist = 0.0f;
                            }
                        }
                    }
                    break;
                case JUMPPHASE_WATCH:
                    if (packet->now.connection->flags[packet->now.end] & CNXFLAG_JUMP_NOW) {
                        packet->special_move_phase = JUMPPHASE_READY;
                    } else {
                        dist = NuVecDist(&api->position, &to->position, &diff);
                        if (((from->flags | to->flags) & NODEFLAG_MOVES) == 0 || dist - to->radius < limit) {
                            if (((from->flags | to->flags) & NODEFLAG_MOVES) == 0) {
                                creature->jump_dist = 0.0f;
                            }
                            if (dist > creature->jump_dist) {
                                packet->special_move_phase = JUMPPHASE_READY;
                                creature->jump_dist = 0.0f;
                            } else {
                                creature->jump_dist = dist;
                            }
                        }
                    }
                    break;
                case JUMPPHASE_READY:
                    if (link->flags[packet->now.end] & (CNXFLAG_JARJARJUMP | CNXFLAG_DBLJUMP)) {
                        if (creature->packet->jump_wait <= 0.0f) {
                            packet->special_move_phase = JUMPPHASE_JUMP;
                            creature->second_jump = 1;
                        }
                        break;
                    }
                    packet->special_move_phase = JUMPPHASE_JUMP;
                    creature->second_jump = 0;
                case JUMPPHASE_JUMP:
                    if (TryToTeleportToNextNode(creature, to)) {
                        return 0;
                    }
                    if ((link->flags[packet->now.end] & CNXFLAG_NO_LANDING_TEST) == 0) {

                        other = Obj;
                        for (i = 0; i < HIGHGAMEOBJECT; i++, other++) {
                            if (other->api.exists && other != creature && other->api.active &&
                                other->api.dead == 0 && other->packet && (other == player ||
                                    other->ai.now.connection != packet->now.connection || other->ai.special_move_node
                                        || other->ai.special_move_phase >= packet->special_move_phase)) {
                                if (creature->api.box_min.y > to->position.y + jumptol) {
                                    if (other->api.box_min.y > to->position.y + jumptol) {
                                        continue;
                                    }
                                } else if (creature->api.box_min.y < to->position.y - jumptol &&
                                    other->api.box_min.y < to->position.y - jumptol) {
                                    continue;
                                }
                                length = other->ai.move_radius * 2.0f + packet->move_radius;
                                diff.x = other->api.position.x - to->position.x;
                                if (diff.x < length && diff.x > -length) {
                                    diff.z = other->api.position.z - to->position.z;

                                    if (diff.z < length && diff.x > -length &&
                                        other->api.box_max.y >= to->position.y && other->api.box_min.y <= to->position.y
                                        +
                                            creature->api.full_height) {
                                        dist = diff.x * diff.x + diff.z * diff.z;
                                        if (dist < length * length) {
                                            to = 0;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (to) {
                        packet->special_move_node = to;
                        creature->packet->controller->pressed |= PAD_CROSS;
                    } else {
                        packet->special_move_phase = JUMPPHASE_WALK_UP;
                    }
                    break;
                }
                api->push_priority |= PUSH_BEFORE_SPECIAL_MOVE;
                return 1;
            }
        }

        if (flags & (CNXFLAG_ZIPUP | CNXFLAG_USEHATCH)) {
            link = packet->now.connection;
            if (creature->link_wait == 0.0f) {
                to = &packet->now.path->nodes[link->ends[packet->now.end == 0]];
                if (creature->packet->context == CONTEXT_TELEPORT || creature->packet->context == CONTEXT_ZIPUP ||
                    (creature->packet->context == CONTEXT_JUMP && creature->packet->jump_type == JUMPTYPE_ZIPUP)) {
                    packet->move_position = to->position;
                    packet->move_position_radius = 0.0f;
                    SetSpecialMove(creature, to, LINKMOVE_ZIPUP);
                    api->push_priority |= PUSH_BEFORE_SPECIAL_MOVE;
                    return 1;
                }
                if (TryToTeleportToNextNode(creature, to)) {
                    return 0;
                }
                from = &packet->now.path->nodes[link->ends[packet->now.end]];
                packet->move_position = from->position;
                packet->move_position_radius = 0.0f;
                creature->packet->controller->held |= PAD_CIRCLE;
                creature->packet->controller->pressed |= PAD_CIRCLE;
                api->push_priority |= PUSH_BEFORE_SPECIAL_MOVE;
                return 1;
            }
            packet->move_position = api->position;
            packet->move_position_radius = 0.0f;
            api->push_priority |= PUSH_BEFORE_SPECIAL_MOVE;
            return 1;
        }

        if (flags & CNXFLAG_OBSTACLE) {
            link = packet->now.connection;
            if (packet->now.along > 0.5f) {
                side = 0;
            } else {
                side = 1;
            }
            from = &packet->now.path->nodes[link->ends[side == 0]];
            to = &packet->now.path->nodes[link->ends[side]];
            diff.x = to->position.x - from->position.x;
            diff.y = 0.0f;
            diff.z = to->position.z - from->position.z;
            length = from->radius - packet->move_radius;
            if (length < 0.0f) {
                length = 0.0f;
            }
            NuVecScale(&diff, &diff, length / link->length);
            NuVecAdd(&packet->move_position, &from->position, &diff);

            diff.x = packet->now.across;
            diff.y = 0.0f;
            diff.z = 0.0f;
            NuVecRotateY_(&diff, &diff, link->yaw);
            NuVecAdd(&packet->move_position, &packet->move_position, &diff);
            packet->move_position_radius = 0.0f;

            if (FreePlay && Level == LEVEL_FACTORY_B && api->character->game->run_speed <= 1.0f) {
                creature->ai.path_blocked = 1;
                creature->toggle_blocked_flags = 0;
                return 1;
            }
            dist = NuVecXZDistSqr(&api->position, &packet->move_position, &diff);
            if (dist < testjumpf * testjumpf) {
                if (packet->target_place.connection == link) {
                    edge = to->radius / link->length;
                    if (side) {
                        if (packet->target_place.along < 1.0f - edge) {
                            packet->special_move_phase = JUMPPHASE_NONE;
                            api->push_priority |= PUSH_BEFORE_SPECIAL_MOVE;
                            return 1;
                        }
                    } else {
                        if (packet->target_place.along > edge) {
                            packet->special_move_phase = JUMPPHASE_NONE;
                            api->push_priority |= PUSH_BEFORE_SPECIAL_MOVE;
                            return 1;
                        }
                    }
                }
                if (packet->now.end == side) {
                    return 0;
                }

                switch (packet->special_move_phase) {
                case 0:
                    if (link->open == 0) {
                        packet->special_move_phase = 1;
                    }
                    break;
                case 1:
                    if (link->open) {
                        packet->special_move_node = to;
                    }
                    break;
                }
            } else {
                packet->special_move_phase = JUMPPHASE_NONE;
            }
            api->push_priority |= PUSH_BEFORE_SPECIAL_MOVE;
            return 1;
        }

        if (flags & CNXFLAG_HOVERTUBE) {
            link = packet->now.connection;
            from = &packet->now.path->nodes[link->ends[packet->now.end]];
            index = link->ends[packet->now.end == 0];
            to = &packet->now.path->nodes[index];
            packet->move_position = from->position;
            packet->move_position_radius = 0.0f;
            if ((link->flags[packet->now.end] & CNXFLAG_NO_LANDING_TEST) == 0
                && (packet->now.path->last_reached[index / 8] & (1 << (index % 8)))) {
                if (TryToTeleportToNextNode(creature, to)) {
                    return 0;
                }
                packet->special_move_phase = JUMPPHASE_NONE;
            } else {
                if (packet->special_move_phase && TryToTeleportToNextNode(creature, to)) {
                    return 0;
                }

                switch (packet->special_move_phase) {
                case 0:
                    if (creature->packet->context != CONTEXT_TUBE) {
                        break;
                    }
                    packet->special_move_phase = 1;
                case 1:
                    if (creature->packet->context != CONTEXT_TUBE ||
                        (creature->api.box_min.y > tube_of(creature->packet->i_tube)->top
                            && creature->api.velocity.y > 0.0f)) {
                        packet->special_move_phase = 2;
                    } else {
                        break;
                    }
                case 2:
                    packet->special_move_phase = JUMPPHASE_NONE;
                    packet->special_move_node = to;
                    packet->move_position = to->position;
                    packet->move_position_radius = 0.0f;
                    break;
                }
            }
            api->push_priority |= PUSH_BEFORE_SPECIAL_MOVE;
            return 1;
        }

        if (flags & CNXFLAG_BIGJUMP) {
            link = packet->now.connection;
            from = &packet->now.path->nodes[link->ends[packet->now.end]];
            index = link->ends[packet->now.end == 0];
            to = &packet->now.path->nodes[index];
            if (link->flags[packet->now.end] & CNXFLAG_DONT_JUMP_NOW) {
                packet->move_position = from->position;
                packet->move_position_radius = 0.0f;
                packet->dont_jump_now = 1;
                api->push_priority |= PUSH_BEFORE_SPECIAL_MOVE;
                return 1;
            }
            if (TryToTeleportToNextNode(creature, to)) {
                return 0;
            }
            StartBigJump_(creature, &to->position, 0, 0.5f);
            SetSpecialMove(creature, to, LINKMOVE_BIGJUMP);
            return 0;
        }
    }

    if (packet->before_goal_cnx && creature->not_taggable == 0 && drop_back_in_timer > 0.0f &&
        (packet->now.connection->flags[packet->now.end] & (CNXFLAGS_CLOSED | CNXFLAG_NO_ENTRY)) == 0) {
        index = packet->now.connection->ends[packet->now.end == 0];
        if (TryToTeleportToNextNode(creature, &packet->now.path->nodes[index])) {
            return 0;
        }
    }
    return 0;
}

struct gameai_controller_s *AIPathCnxControllerCreate(
    struct gameai_controller_system_s *system, void *ai, void *path, char *from,
    char *to, char *object, char *cutscene)
{
    struct gameai_controller_s *controller = NULL;
    s32 cutsceneInstance = 0;
    void *connection;
    struct gameai_special_s special;
    s32 direction;

    if (system != NULL && from != NULL && to != NULL && (object != NULL || cutscene != NULL)) {
        if (cutscene != NULL) {
            s32 index;
            connection = AIPAthFindPathCnx(ai, path, from, to, &direction);
            index = FindCutScene(cutscene);
            if (index != -1) {
                cutsceneInstance = FindCutSceneInst(lbl_80409410, index);
            }
            if (connection != NULL && cutsceneInstance != 0) {
                u8 *available = system->available;
                controller = fn_800076C4(available);
                if (controller != NULL) {
                    fn_80007680(available, controller);
                    fn_80007610(system->active, controller);
                    controller->connection = connection;
                    controller->flags.reverse = direction;
                    controller->cutscene = cutsceneInstance;
                } else {
                    NuErrorProlog("ngc_obj/../gameai.c", 0xF6F)("AIPathCnxControllerCreate: Increase number of controllers from %d", system->capacity);
                }
            }
        } else {
            NuSpecialFind(*(void **)((u8 *)ai + 0x1388), &special, object, 1);
            connection = AIPAthFindPathCnx(ai, path, from, to, &direction);
            if (connection != NULL && NuSpecialExists(&special) != 0) {
                u8 *available = system->available;
                controller = fn_800076C4(available);
                if (controller != NULL) {
                    fn_80007680(available, controller);
                    fn_80007610(system->active, controller);
                    controller->connection = connection;
                    controller->flags.reverse = direction;
                    controller->special = special;
                } else {
                    NuErrorProlog("ngc_obj/../gameai.c", 0xF83)("AIPathCnxControllerCreate: Increase number of controllers from %d", system->capacity);
                }
            }
        }
    }
    return controller;
}

extern NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *link) asm("fn_800076CC");
extern NULISTLNK *NuListGetHead(NULISTHDR *list) asm("fn_800076C4");
extern NUINSTANIM *NuSpecialGetInstAnim_(NUHSPECIAL *handle) asm("NuSpecialGetInstAnim");
extern int NuSpecialGetVisibility_(NUHSPECIAL *handle) asm("NuSpecialGetVisibility");

static inline int controller_is_on(AIPATHCNXCONTROLLER_s *controller) {
    NUINSTANIM *anim;
    int frame;
    int last;

    if (controller->cut_scene) {
        last = controller->cut_scene->cutscene->duration;
        if (last > MAX_CONTROLLER_FRAMES) {
            last = MAX_CONTROLLER_FRAMES;
        }
        frame = controller->cut_scene->current_frame;
        if (frame <= 0) {
            frame = 1;
        } else if (frame > last) {
            frame = last;
        }
        frame--;
        return controller->open_frames[frame % 32] & (1 << (frame / 32));
    }
    if (controller->visible && !NuSpecialGetVisibility_(&controller->obj)) {
        return 0;
    }
    anim = (NUINSTANIM *)NuSpecialGetInstAnim_(&controller->obj);
    if (anim) {
        last = ((NUGSCENE *)controller->obj.scene)->instanimdata[anim->anim_ix]->time;
        if (last > MAX_CONTROLLER_FRAMES) {
            last = MAX_CONTROLLER_FRAMES;
        }
        frame = anim->ltime;
        if (frame <= 0) {
            frame = 1;
        } else if (frame > last) {
            frame = last;
        }
    } else {
        frame = 1;
    }
    frame--;
    return controller->open_frames[frame % 32] & (1 << (frame / 32));
}

void AIPathCnxControlSysUpdate(AIPATHCNXCONTROLSYS_s *sys) {
    AIPATHCNXCONTROLLER_s *controller;

    if (sys) {
        for (controller = NuListGetHead(&sys->used.head); controller; controller = NuListGetNext(&sys->used.head,
            controller)) {
            if (controller_is_on(controller)) {
                controller->cnx->open = controller->open_on;
                controller->cnx->flags[controller->reversed] &= ~controller->off;
                controller->cnx->flags[controller->reversed] |= controller->on;
                if (controller->both) {
                    controller->cnx->flags[controller->reversed ? 0 : 1] &= ~controller->off;
                    controller->cnx->flags[controller->reversed ? 0 : 1] |= controller->on;
                }
            } else {
                controller->cnx->open = controller->open_off;
                controller->cnx->flags[controller->reversed] &= ~controller->on;
                controller->cnx->flags[controller->reversed] |= controller->off;
                if (controller->both) {
                    controller->cnx->flags[controller->reversed ? 0 : 1] &= ~controller->on;
                    controller->cnx->flags[controller->reversed ? 0 : 1] |= controller->off;
                }
            }
        }
    }
}

extern void ResetCode(GameObject_s *obj);
extern void AIScriptProcessorInit_(aisys_s *system, void *unused, AISCRIPTPROCESS_s *processor, AICREATURE_s *from,
    char *name, char *state_name, int or_default, aiscript_s *script, aistate_s *state) asm("AIScriptProcessorInit");
extern void AISysGetCharacterPathPos(aisys_s *system, APIOBJECT_s *object, AIPACKET_s *packet, int most, int on_ground);
extern void AISysCharacterSetPathCnx(AIPACKET_s *packet, NUVEC *position, AIPATHCNX_s *connection, int end);
extern void AISysCharacterSetPath(AIPACKET_s *packet, AIPATH_s *path);
extern int reset_restart asm("lbl_80409158");
extern void PortalCreature(GameObject_s *creature, int on, int follow, short room);
extern int SetPlayerOnSurface_(GameObject_s *obj, int how) asm("SetPlayerOnSurface");
extern void InitPlayerShadow_(GameObject_s *obj) asm("InitPlayerShadow");
extern void CurrentStart(GameObject_s *obj, int always, int along_sock);
extern void NuVecRotateYValZ(NUVEC *out, float length, int angle) asm("NuVecRotateAxis");
extern void ComplexSockAngles(SOCKANGLES *angles);
extern void ComplexSockPosition(SOCKSYS *all, NUVEC *position, int index, int frame, SOCKPOSITION *place);
extern int DoorNextSock asm("lbl_804093DC");
extern int complexsockposition_forcesock asm("lbl_80408E3C");
extern void ResetLights(NUVEC *pos, RTLDATA *lights);
extern void ResetRumble(PADSHAKE *rumble);
extern void GameObjectDimensions(GameObject_s *obj);
extern void GetTopBot(GameObject_s *obj);
extern NUVEC v000 asm("lbl_801D5964");
extern NUVEC plr_lastpos asm("lbl_803E04C4");
extern void ResetPlayerMoves(GameObject_s *obj) asm("fn_800A3224");
extern void AddToAIGroup(AIGROUP_s *group, struct APIOBJECT_s *object);
extern void edobjResetAnimsToZero(void) asm("fn_80069810");
extern void InitPlayerAI(GameObject_s *obj);
extern APICHARACTERSYS *apicharsys asm("lbl_80408DF0");
extern GameObject_s *AddCreature(int kind, int is_player);
extern int NOAICREATURES asm("lbl_80408FB4");

GameObject_s *AddDynamicCreature(int id, NUVEC *pos, int yaw, char *script, AIPATHINFO_s *place, AIGROUP_s *formation,
    int in_air) {
    static const float farthest = 3.40282347e+38f;
    GameObject_s *creature;
    NUVEC offset;
    AIROW_s *slot;

    if (!pos) {
        return 0;
    }
    if (NOAICREATURES) {
        return 0;
    }
    creature = AddCreature(id, 0);
    if (creature) {

        creature->api.halves.low |= APIOBJF_CREATURE;
        if (apicharsys->data[id].flags & CDATA_NEUTRAL) {
            creature->api.halves.low |= APIOBJF_NEUTRAL;
        } else if (apicharsys->data[id].flags & CDATA_BADDIE) {
            creature->api.halves.low |= APIOBJF_BADDIE;
        }
        if (apicharsys->data[id].flags & CDATA_CAN_OPEN_DOORS) {
            creature->script_flags |= SCRIPTF_CAN_OPEN_DOORS;
        }
        if (apicharsys->data[id].flags & CDATA_CAN_SHOOT_OFFSCREEN) {
            creature->script_flags |= SCRIPTF_CAN_SHOOT_OFFSCREEN;
        }

        creature->api.sight = apicharsys->data[id].game->view_range;
        creature->api.hear_distance = apicharsys->data[id].game->hear_distance;
        creature->api.highest = apicharsys->data[id].game->max_view_height;
        creature->api.lowest = apicharsys->data[id].game->min_view_height;
        creature->ai.antinode_time = 0;
        creature->ai.next_opponent_range = creature->ai.next_nearest_opponent_range = farthest;
        creature->ai.nearest_opponent = 0;
        creature->ai.next_nearest_opponent = 0;
        creature->ai.opponent = 0;
        creature->ai.next_opponent = 0;
        creature->ai.known = 0;
        creature->alerted_by = 0;
        creature->alert_time = 0;
        creature->ai.next_opponent_is_threat = 0;
        creature->ai.draws_attention = 0;
        creature->last_hit = NO_LAST_HIT;
        creature->noticed = 0;
        creature->defend_time = 0;
        creature->last_hit_count = 0;
        creature->was_hit = 0;
        InitPlayerAI(creature);
        edobjResetAnimsToZero();

        creature->api.position = *pos;
        creature->api.yaw = yaw;
        creature->heading = yaw;
        creature->wanted_heading = yaw;
        if (formation) {
            AddToAIGroup(formation, &creature->api);
            offset.x = formation->column_gap * ((creature->ai.column + 1) / 2);
            if (creature->ai.column & 1) {
                offset.x = -offset.x;
            }
            offset.y = 0.0f;
            offset.z = -formation->row_gap * (float)creature->ai.row;
            NuVecRotateY_(&offset, &offset, yaw);
            NuVecAdd(&creature->api.position, &creature->api.position, &offset);
        }
        ResetPlayerMoves(creature);
        creature->api.before = plr_lastpos = creature->api.middle = creature->api.middle_before = creature->api.position;
        creature->api.velocity = v000;
        GetTopBot(creature);
        GameObjectDimensions(creature);
        ResetRumble(&creature->packet->controller->shake.power);
        ResetLights(&creature->api.position, &creature->lights);

        creature->sock.spot.rail = -1;
        creature->sock.spot.frame = -1;
        if (WORLD->socks) {
            if (DoorNextSock != -1 && WORLD->socks->rails[DoorNextSock].exists) {
                complexsockposition_forcesock = DoorNextSock;
            }
            ComplexSockPosition(WORLD->socks, &creature->api.position, creature->sock.spot.rail,
                creature->sock.spot.frame, &creature->sock);
            ComplexSockAngles(&creature->packet->sock_angles);
        }
        NuVecRotateYValZ(&creature->facing, 1.0f, creature->api.yaw);
        creature->packet->catch_up = 0;
        CurrentStart(creature, 0, 0);
        creature->api.on_screen = 1;
        creature->frames = 0;
        creature->api.drawn = 0;
        creature->seen_on_screen = 0;
        InitPlayerShadow_(creature);
        if (!in_air) {
            SetPlayerOnSurface_(creature, 0);
        }
        PortalCreature(creature, 1, 1, -1);
        if (reset_restart) {
            creature->hit_points = creature->max_hit_points = creature->api.character->game->hit_points;
            creature->packet->shield_hit_points = creature->api.character->game->shield_hit_points;
            creature->packet->hearts = PLAYER_HIT_POINTS;
        }
        creature->size = 1.0f;
        creature->api.dead = 0;
        creature->packet->kill_state = 0;
        creature->api.effect_flags = 0;
        creature->api.last_root_to_time = creature->api.last_root_time = farthest;
        creature->api.stopped = 0;
        creature->api.last_root_anim = 0;
        creature->api.last_root_to_anim = 0;
        creature->api.halves.low |= APIOBJF_ORIGIN_BY_LOCATOR;
        creature->api.halves.low ^= APIOBJF_ORIGIN_BY_LOCATOR;
        memset(&creature->ai.now, 0, sizeof(AIPATHINFO_s));
        creature->ai.node = -1;
        creature->ai.way = NO_WAY;
        creature->ai.next_way = 0;

        if (place) {
            AISysCharacterSetPath(&creature->ai, place->path);
            AISysCharacterSetPathCnx(&creature->ai, &creature->api.position, place->connection, place->end);
        } else {
            AISysGetCharacterPathPos(WORLD->aisys, &creature->api, &creature->ai, 255, creature->api.on_ground);
        }
        AIScriptProcessorInit_(WORLD->aisys, &creature->ai, &creature->ai, 0, script, 0, 1, 0, 0);
        creature->api.ground_before = NO_GROUND;

        if (creature->ai.group) {
            creature->ai.group->alive |= (uint64)1 << creature->ai.member;
            slot = &creature->ai.group->rows[creature->ai.row];
            slot->used |= (uint64)1 << (creature->ai.member - creature->ai.row * creature->ai.group->columns);
            if (!creature->ai.column) {
                slot->position = creature->api.position;
                slot->place = creature->ai.now;
                slot->yaw = creature->api.yaw;
                slot->turning = 0;
                slot->next = 0;
            }
        }
        ResetCode(creature);
        creature->api.safe_position = creature->api.position;
    }
    return creature;
}

void GameAISysReset(void *world) {
    char buf[0x20];
    s32 i;
    struct gaisys_s *sys;

    if (world != NULL) {
        AISysSetLevelPath(world, NULL);
        *(s32 *)((u8 *)lbl_80409410 + 0x2EC) = 0;
        for (i = 0; i <= 7; i++) {
            if (i != 0) {
                sprintf(buf, str_Format_LevelNum, i);
            } else {
                sprintf(buf, str_GameVar_Level);
            }
            if (AIScriptFind(*(void **)((u8 *)lbl_80409410 + 0x2E8), buf, 0, 1, 0) != 0) {
                sys = (struct gaisys_s *)lbl_80409410;
                AIScriptProcessorInit(world, NULL, &sys->procs[sys->nprocs++], 0, buf, 0, 0, NULL, NULL);
            }
        }
        fn_8012CB04(*(void **)((u8 *)lbl_80409410 + 0x570));
        InitAICreatures(world);
        ResetAICreatures(world);
    }
}

s32 CheckPosAIArea(struct gaibox_s *box, f32 *pos, f32 r) {
    f32 v[3];
    if (box != NULL && pos != NULL) {
        NuVecSub(v, pos, box->pos);
        NuVecRotateY(v, v, -box->yrot);
        if (v[0] + r >= -box->x && v[1] + r >= -0.1f && v[2] + r >= -box->z
            && v[0] - r <= box->x && v[1] - r <= box->y && v[2] - r <= box->z) {
            return 1;
        }
    }
    return 0;
}

void *AIPathCnxControlSysCreate(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = AISysBufferAlloc(arg0, arg1, 0x18);
    if (temp_r3 != NULL) {
        memset(temp_r3, 0, 0x18);
        temp_r3_2 = AISysBufferAlloc(arg0, arg1, arg2 * 0xA8);
        (*(void **)((s8 *)(temp_r3) + (4))) = temp_r3_2;
        if (temp_r3_2 != NULL) {
            (*(s32 *)((s8 *)(temp_r3) + (0))) = arg2;
            fn_8012CB04(temp_r3);
        }
    }
    return temp_r3;
}

void fn_8012CB04(void *pv) {
    struct aipath_s *p = pv;
    s32 i;
    if (p != NULL) {
        memset(p->a, 0, 0xA8);
        memset(p->b, 0, 0xA8);
        memset(p->items, 0, p->count * 0xA8);
        for (i = 0; i < p->count; i++) {
            fn_80007610(p->a, p->items + i * 0xA8);
        }
    }
}

void fn_8012CBA8(struct cba8_s *p, s32 first, s32 last) {
    s32 max;
    s32 i;
    u8 *t;
    if (p != NULL) {
        max = 1;
        if (p->x18 != NULL) {
            max = *(f32 *)(*(u8 **)(p->x18 + 0x58) + 8);
        } else {
            t = NuSpecialGetInstAnim(&p->xC);
            if (t != NULL) {
                max = **(f32 **)(*(u8 **)(p->xC + 0x50) + t[0x5C] * 4);
            }
        }
        if (max > 0x400) max = 0x400;
        if (first == -1) first = max;
        if (last == -1) last = max;
        if (first <= 0) first = 1;
        if (last > max) last = max;
        last--;
        for (i = first - 1; i <= last; i++) {
            p->bits[i % 32] |= 1 << (i / 32);
        }
    }
}

s32 CanFightLikeAJedi(void *arg0) {
    s16 t;
    if (IsCatagory(arg0, 0) != 0) {
        return 1;
    }
    t = *(s16 *)((u8 *)arg0 + 0x1074);
    if (t == 0x4A) {
        return 1;
    }
    return t == 0x71;
}
void AlertSurroundingCreatures(s32 a, struct fn_8012CD28_s* b)
{
    lbl_8040B010 = a;
    lbl_804017EC[0] = *b;
}

u8 LevelCharacterTypeID(char *name) {
    s32 i;
    if (NuStrICmp(name, str_GameVar_Everyone) == 0) {
        return 0x40;
    }
    if ((u8 *)lbl_804093EC != NULL) {
        for (i = 0; ((u8 *)lbl_804093EC)[i * 2] != 0xFF && i < 0x40; i++) {
            if (NuStrICmp(name, *(char **)(((u8 *)lbl_804093EC)[i * 2] * 0x48 + *(s32 *)((u8 *)lbl_80408DF0 + 0x20) + 0xC)) == 0) {
                return i;
            }
        }
    }
    return 0xFF;
}

s32 GlobalCharacterName(s32 arg0) {
    u8 temp_r3;

    if ((arg0 != 0xFF) && ((s32) lbl_804093EC != 0)) {
        temp_r3 = *(u8 *)(((arg0 * 2) + lbl_804093EC));
        if ((s32) temp_r3 != 0xFF) {
            return (*(s32 *)((s8 *)(((temp_r3 * 0x48) + (*(s32 *)((s8 *)(lbl_80408DF0) + (0x20))))) + (0xC)));
        }
    }
    return 0;
}

u8 LevelCharacterGlobalID(s32 arg0) {
    if ((arg0 != 0xFF) && ((s32) lbl_804093EC != 0)) {
        return *(u8 *)(((arg0 * 2) + lbl_804093EC));
    }
    return 0xFFU;
}

u8 GlobalCharacterTypeID(char *name) {
    u8 i;
    for (i = 0; i < *(s32 *)lbl_80408DF0; i++) {
        if (NuStrICmp(name, *(char **)(i * 0x48 + *(s32 *)((u8 *)lbl_80408DF0 + 0x20) + 0xC)) == 0) {
            return i;
        }
    }
    return 0xFF;
}

s32 LevelCharacterName(s32 arg0) {
    if ((arg0 != 0xFF) && (arg0 < (s32) (*(s32 *)((s8 *)(lbl_80408DF0) + (0))))) {
        return (*(s32 *)((s8 *)(((arg0 * 0x48) + (*(s32 *)((s8 *)(lbl_80408DF0) + (0x20))))) + (0xC)));
    }
    return 0;
}

void GlobalCharacterRender(const struct gaiv3 *position, s32 angle, s32 model, s32 adjust)
{
    f32 matrix[16];
    s16 joints[32];
    struct gaiv3 adjusted;
    struct gameai_joint_table_s *table = lbl_80408DF0;
    s16 index = table->jointIndices[model];
    if (index != -1) {
        struct gameai_joint_entry_s *entry = &table->joints[index];
        s32 count = MakeLayerList(entry, joints, table->models[model].model->jointMask);
        if (count > 0) {
            s16 adjustedAngle = NuAngAdd(angle, 0x8000);
            fn_8000DC80(matrix, position);
            fn_8000E498(matrix, adjustedAngle);
            if (lbl_804093AC == 0x4C) {
                if (!adjust) {
                    return;
                }
                fn_80027404(entry->object, matrix, count, joints);
            } else {
                fn_80027404(entry->object, matrix, count, joints);
            }
            if (adjust) {
                adjusted = *position;
                adjusted.y += entry->object->unk64 * 0.5f + entry->object->unk60;
            }
        }
    }
}

s32 GlobalCharacterHGobj(s32 arg0) {
    s16 temp_r3;

    if (arg0 != 0xFF) {
        temp_r3 = *(s16 *)(((arg0 * 2) + (*(s32 *)((s8 *)(lbl_80408DF0) + (0x1C)))));
        if (temp_r3 != -1) {
            return (*(s32 *)((s8 *)(((temp_r3 * 0x54) + (*(s32 *)((s8 *)(lbl_80408DF0) + (0x18))))) + (4)));
        }
    }
    return 0;
}

s32 GameAIActionParseSpeed(char *name, u8 *out) {
    if (NuStrICmp(name, str_MoveMode_RUN) == 0) {
        *out = 0;
        return 1;
    }
    if (NuStrICmp(name, str_MoveMode_WALK) == 0) {
        *out = 1;
        return 1;
    }
    if (NuStrICmp(name, str_MoveMode_TIPTOE) == 0) {
        *out = 2;
        return 1;
    }
    return 0;
}
