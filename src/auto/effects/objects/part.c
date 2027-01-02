#include "types.h"
#include "game/gamemenu.h"
#include "numath/numath.h"
#include "numath/VuMath.h"

#include "lsw/aiscript.h"
#include "lsw/gameflags.h"
#include "lsw/nugcutscntypes.h"
#include "lsw/gameobject.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nutrig.h"
#include "lsw/parttypes.h"

extern s32 lbl_8040889C;

extern s32 lbl_803D9020[];
extern s32 lbl_804088B0;

typedef struct {
    struct nuvec_s position;
    s32 id;
    char name[16];
    f32 lastEmission;
    f32 periodStart;
    f32 periodEnd;
    s16 rotation[3];
    u8 unk32;
    u8 unk33;
    s32 shotsRemaining;
    f32 unk38;
    u8 unk3C;
    u8 unk3D;
    u8 unk3E[2];
    f32 unk40;
    s16 unk44;
    s16 unk46;
    u8 unk48[0x6C - 0x48];
} Entry6C;
extern Entry6C lbl_803D8280[];

typedef struct {
    char name[16];
    s16 effectIds[8];
    s8 kinds[8];
    u8 numEffects;
    u8 unk29;
    s8 page;
    u8 unk2B;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 emissionRate;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 emissionPeriod;
    f32 emissionPeriodRandom;
    f32 emissionPause;
    f32 emissionPauseRandom;
    s16 unk68[6];
    s32 flags;
    s32 unk78;
    s32 unk7C;
    f32 unk80;
    f32 unk84;
    s32 unk88;
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    s32 unk98[4];
    u8 unkA8[4];
    f32 unkAC;
} PartType;

s32 NuStrNCmp(char *a, char *b, s32 n);
extern PartType lbl_803D5680[];

extern s32 lbl_804088AC;
extern void *memset();
extern void (*NuErrorProlog(char* file, s32 line))(char* message, ...);
extern s32 lbl_803D9000[8];
extern s32 lbl_80408888;
extern s32 lbl_8040888C;
extern s32 lbl_804088A8;
extern void* lbl_8040AEFC;
extern s32 lbl_8040AF00;
void fn_80071E9C(s32 count, u32* buffer, u32* end)
{
    void* allocation;
    s32 size;
    s32 i;

    size = count * 0x1F4;
    allocation = (void*)((*buffer + 15) & ~15);
    lbl_80408888 = count;
    *buffer = (u32)allocation;
    lbl_8040AEFC = allocation;
    *buffer = (u32)allocation + size;
    if (allocation != NULL) {
        memset(allocation, 0, size);
    }
    {
        u32 cursor = *buffer;
        u32 limit = *end;
        lbl_8040888C = 0;
        if (cursor > limit) {
            NuErrorProlog("../gameapi.legogc/effects/objects/ngc_obj/../part.c", 0x151)(
                "InitParts - buffer is too small by %d bytes", *buffer - *end);
        }
    }
    memset(lbl_803D5680, 0, 64 * 0xB0);
    {
        s32 offset = 0;
        s32 count = 64;
        do {
            s8* flags = (s8*)lbl_803D5680 + offset + 0x20;
            s16* parts = (s16*)((u8*)lbl_803D5680 + offset + 0x10);
            s32 left = 8;
            do {
                *parts++ = -1;
                *flags++ = -1;
            } while (--left != 0);
            offset += 0xB0;
        } while (--count > 0);
    }
    lbl_804088A8 = 0;
    memset(lbl_803D8280, 0, 32 * sizeof(Entry6C));
    for (i = 31; i >= 0; i--) {
        lbl_803D8280[i].id = -1;
    }
    lbl_804088AC = 0;
    for (i = 0; i < 8; i++) {
        lbl_803D9000[i] = 0;
        lbl_803D9020[i] = 0;
    }
    lbl_8040AF00 = 0;
}

/* Retail .rodata 0x80199A64..0x80199A70 (stripped/unmatched pool). */
static const u32 unk_80199A64[3] = { 0x3F000000, 0, 0x3F866666 };

extern s32 lbl_804088AC;

int sprintf(char *, const char *, ...);
extern s32 lbl_80408234;
extern s32 lbl_80408A54;
extern char *lbl_80408B4C;
extern char *lbl_80408B50;
extern void (*lbl_80408C70)(void);

extern s32 lbl_80408A48;
extern f32 lbl_80408A50;

s32 Menu_Open(s32, s32, s32);
extern s32 lbl_8040821C;
extern s32 lbl_80408A3C;
extern s32 lbl_80408A44;
extern s32 lbl_80408C4C;

extern char *lbl_80408B34;
extern char *lbl_80408B40;
extern s32 lbl_80408A68;
extern s32 lbl_80408C50;
extern char *lbl_80408B78;
extern char *lbl_80408B84;
extern f32 lbl_8040AF18;
extern f32 lbl_80408A84;
extern char *lbl_80408AB0;
extern char *lbl_80408B18;
extern u8 lbl_80408A57;
void DrawMenuEntryEx(void *, char *, u32);

extern char *lbl_80408B44;
extern char *lbl_80408B30;

extern char *lbl_80408B54;
extern char *lbl_80408B58;
extern char *lbl_80408B5C;

extern char *lbl_80408B48;

extern char lbl_803D992C[];
extern const char *lbl_80408AC8;
extern s32 lbl_8040A618, lbl_8040A61C, lbl_8040A620;
extern s32 lbl_80408AA0, lbl_80408AAC;
extern char *lbl_80408B68, *lbl_80408B6C;
void NuStrCpy(char *, const char *);

extern s32 lbl_80408A38;
extern s32 lbl_80408AA4;
extern char *lbl_80408B04, *lbl_80408B08;

extern char *lbl_80408B38, *lbl_80408B3C;

extern s32 lbl_80408C00, lbl_80408BFC, lbl_80408C04;
extern f32 lbl_80408C20;
extern s32 lbl_80408B8C;
extern char *lbl_80408AE8, *lbl_80408AFC, *lbl_80408AE0;

extern const char *lbl_80408AD0;
extern s32 lbl_80408BF4, lbl_80408BF8;
extern f32 lbl_80408C28;
extern s32 lbl_80408B90;
extern char *lbl_80408AE4, *lbl_80408ADC;

extern s32 lbl_80408C10, lbl_80408C0C, lbl_80408C14;
extern f32 lbl_80408C24;
extern s32 lbl_80408B94;
extern char *lbl_80408B60, *lbl_80408B2C, *lbl_80408B64;

extern const char *lbl_80408ACC;
extern s32 lbl_80408BC0, lbl_80408BC4, lbl_80408BC8, lbl_80408BCC;
extern f32 lbl_80408C18;
extern s32 lbl_80408BA0;
extern char *lbl_80408B24, *lbl_80408AF4, *lbl_80408AF0, *lbl_80408AD8;

extern s32 lbl_80408A3C, lbl_80408A20;
extern f32 lbl_8040945C, lbl_8040AF1C;
extern char *lbl_80408B0C;
extern s32 lbl_80408B80;

extern void *memset();
extern void *lbl_8040AEFC;
extern s32 lbl_80408888;
extern s32 lbl_8040888C;

typedef struct Part {
    u8 unk000[0x30];
    struct nuvec_s position;
    u8 unk03C[0x80 - 0x3C];
    struct nuvec_s velocity;
    struct nuvec_s boundsMin;
    struct nuvec_s boundsMax;
    struct nuvec_s hitPos;
    struct nuvec_s hitNormal;
    u8 unk0BC[0xD4 - 0xBC];
    void *owner;
    u8 unk0D8[0xDC - 0xD8];
    f32 radius;
    f32 hitRadius;
    u8 unk0E4[0xE8 - 0xE4];
    f32 gravity;
    u8 unk0EC[0xF4 - 0xEC];
    f32 step;
    f32 age;
    u8 unk0FC[0x104 - 0xFC];
    u32 flags;
    u8 unk108[0x114 - 0x108];
    s32 rotationRates[2];
    u8 unk11C[0x126 - 0x11C];
    u8 rotationAxes[2];
    u32 state;
    u8 special[0xC];
    s32 specialName;
    u8 unk13C[0x140 - 0x13C];
    u8 unk140[0xC];
    u8 unk14C[0xC];
    u8 unk158[0xC];
    u8 unk164[0xC];
    u8 unk170[0xC];
    u8 unk17C[0xC];
    u8 unk188[0x1A8 - 0x188];
    void (*kill)(struct Part *, s32);
    u8 unk1AC[0x1B8 - 0x1AC];
    s32 (*canReset)(struct Part *);
    u8 unk1BC[0x1C0 - 0x1BC];
    s32 *unk1C0;
    s32 *unk1C4;
    u8 unk1C8[0x1DC - 0x1C8];
    s32 unk1DC;
    u8 unk1E0[0x1E4 - 0x1E0];
    s32 debris;
    u8 unk1E8[0x1F4 - 0x1E8];
} Part;

s32 DebFreeInstantly(s32 *);
void rtlDynamicFree(s32);
void AddFiniteShotDebrisEffect(s32 *, s32, struct nuvec_s *, s32);

u32 NuRandInt(void);
f32 fn_8000C038(void);

f32 NuRandIntSeeded(s32 *);
extern s32 lbl_804088A0;
extern f32 lbl_804088A4;

extern s32 lbl_80408218;
extern s32 lbl_80408220;
extern s32 lbl_8040822C;
extern u16 lbl_80408BAA;
extern s32 lbl_8040AE0C;

s32 fn_80079050();

extern s32 lbl_803D9000[];
extern void (*lbl_80407B1C)(void);
extern void (*lbl_80407B20)(void);
extern s32 lbl_804088A8;

extern s32 lbl_8034705C[];
extern s32 lbl_80408A30;
extern s32 lbl_80408A4C;
extern s32 lbl_80408BB4;

static inline void MenuFrame_ResetRange(MenuFrame *m) {
    m->max10 = lbl_80408BAA - 1;
    m->max12 = 1;
    lbl_80408C4C = 0;
    lbl_80408A30 = 0;
}

extern s32 lbl_80408224;
extern s32 lbl_80408230;
extern s32 lbl_80408BF4;
extern f32 lbl_80408C3C;

void fn_800385A4(void);
extern s32 lbl_80408210;

extern f32 lbl_8019B110[];
extern f32 lbl_8019B114[];
extern f32 lbl_8019B120[];
extern void (*lbl_80408A60)(MenuFrame *);
extern void (*lbl_80408A64)(void);
extern s32 lbl_80408BE0;
extern f32 lbl_80408BE4;
extern f32 lbl_80408BE8;

extern void (*NuDebugMsgProlog(char *, int))(char *, ...);
extern s32 gRegisteredMenuDefinitionCount;
extern s32 lbl_80408A28;
extern s32 lbl_80408A58;
extern s32 lbl_80408A5C;
extern f32 lbl_80409458;

extern s32 lbl_80408BD0, lbl_80408BD4, lbl_80408BD8;
extern f32 lbl_80408C1C;
extern s32 lbl_80408B98;
extern char *lbl_80408AEC, *lbl_80408B20, *lbl_80408AF8, *lbl_80408B28, *lbl_80408AD4;

extern s32 lbl_80408B9C;
extern f32 lbl_80408C30;
extern char *lbl_80408AA8;

extern char *lbl_80408AB4;
extern char *lbl_80408AB8;
extern char *lbl_80408ABC;
extern char *lbl_80408AC0;
extern s32 lbl_80408BA8;
extern s32 lbl_80408C54;
extern s32 lbl_8040AF10;

extern struct nuvec_s lbl_803D9060;
extern Entry6C *lbl_804088C0;
extern PartType *lbl_804088C4;
extern s32 lbl_8040AF0C;

s32 NuSpecialDrawAt(void *, struct numtx_s *);
void fn_8002D9E8(void *, void *, void *, void *, void *, void *);
void fn_8002DAD0(void *);

typedef struct {
    u8 unk00[0xB4];
    char *name;
    u8 unkB8[0xD0 - 0xB8];
} PartSceneItem;

typedef struct {
    u8 unk00[0x6C];
    s32 count;
    PartSceneItem *items;
} PartSceneTable;

typedef struct {
    u8 unk00[0x1A0];
    PartSceneTable *table;
} PartScene;

void EdFileRead(char *buf, s32 len);
s32 EdFileReadChar(void);
f32 EdFileReadFloat(void);
s32 EdFileReadShort(void);
s32 EdFileReadUnsignedInt(void);
s32 LookupDebrisEffect(void *arg0);
s32 GetSfxIdN(char *name, s32 len);
extern PartScene *lbl_8040848C;
extern char lbl_801BB51C[];

static inline s32 Part_FindSceneEffect(char *name, PartScene *scene) {
    s32 i;

    if (*name == 0) {
        return -1;
    }
    if (NuStrNCmp(name, lbl_801BB51C, 0x10) == 0) {
        return 9999;
    }
    if (scene == NULL) {
        return -1;
    }
    for (i = 0; i < scene->table->count; i++) {
        if (NuStrNCmp(name, scene->table->items[i].name, 0x10) == 0) {
            return i;
        }
    }
    return -1;
}

#define PART_LOOKUP(dst, n, k, s) \
    if ((k) == 0) { (dst) = Part_FindSceneEffect(n, s); } \
    else if ((k) == 1) { (dst) = Part_FindSceneEffect(n, lbl_8040848C); } \
    else { (dst) = -1; }

void KillPart(Part *part, s32 reason);

/* The compiler pads the cast constant by four bytes. Use the retail label
 * for the final float so the following function starts at its retail offset. */
extern const f32 lbl_8019B7E8[];
extern int i_part asm("lbl_8040888C");
extern int part_count asm("lbl_80408888");
extern RTLSET *PartRTL asm("lbl_8040889C");
extern int rtlDynamicAllocTemplate(RTLSET *data, int id);
extern void DebrisPopulateInstance(int key, float time);
extern void AddDebrisEffect(int *key, int effect, float x, float y, float z);
extern float PARTSCALEUPTIME asm("lbl_80408898");
extern void NuMtxSetTranslation_(NUMTX *m, NUVEC *t) asm("fn_8000DC80");
extern NUANG NuAtan2D(float y, float x) asm("fn_8000ABDC");
extern void NuVecRotateY_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateY");
extern void NuVecMtxRotate_(NUVEC *out, NUVEC *v, NUMTX *m) asm("NuVecMtxRotate");
extern void KillPart_(PART_s *part, int reason) asm("KillPart");
extern PART_s *Part_ asm("lbl_8040AEFC");
extern unsigned long partseed asm("lbl_804088A0");
extern float NuRandFloatSeeded(unsigned long *seed) asm("NuRandIntSeeded");
extern float NuRandFloat(void) asm("fn_8000C038");
extern unsigned int NuRandInt_(void) asm("NuRandInt");

static inline void NewPartOrderedRotation(PART_s *part) {
    part->turn[0] = part->max_turn[0] * ((NuRandFloatSeeded(&partseed) * 2.0f) - 1.0f);
    part->turn[1] = part->max_turn[1] * ((NuRandFloatSeeded(&partseed) * 2.0f) - 1.0f);
    part->turn[2] = part->max_turn[2] * ((NuRandFloatSeeded(&partseed) * 2.0f) - 1.0f);
}

static inline void NewPartRotation_(PART_s *part) {
    int i;

    for (i = 0; i < 2; i++) {
        do {
            part->spin_axis[i] = NuRandInt_() % 0xFFFF / 0x5555 + 1;
        } while (i == 1 && part->spin_axis[1] == part->spin_axis[0]);
        part->spin[i] = (NuRandFloat() * 2.0f - 1.0f) * 65536.0f;
    }
}

PART_s *AddPart2(ADDPART_s *how) {
    NUVEC ahead = {0.0f, 0.0f, -1.0f};
    NUMTX matrix;
    PART_s *part;
    int i;

    if (!how->gobj && !how->special && how->i_obj != -1 && how->i_obj != NO_INSTANCE) {
        return 0;
    }

    for (i = 0; Part_[i_part].state.bits.used && (Part_[i_part].flags & PART_CANNOT_BE_STOLEN) && i < part_count; i++) {
        i_part++;
        if (i_part == part_count) {
            i_part = 0;
        }
    }
    if (i == part_count) {
        return 0;
    }
    part = &Part_[i_part];
    if (part->state.bits.used) {
        if (part->stolen_fn) {
            part->stolen_fn(part);
        }
        KillPart_(part, 0);
    }

    if (how->mtx) {
        part->mtx = *how->mtx;
        matrix = *how->mtx;
        NuVecMtxRotate_(&ahead, &ahead, &matrix);
        part->yrot = NuAtan2D(ahead.x, ahead.z);
        NuVecRotateY_(&ahead, &ahead, -part->yrot);
        part->xrot = -NuAtan2D(ahead.y, ahead.z);
    } else if (how->pos) {
        NuMtxSetTranslation_(&part->mtx, how->pos);
    } else {
        return 0;
    }
    part->start = *(NUVEC *)&part->mtx._30;
    part->owner = how->owner;
    part->target = how->target;
    part->velocity = *how->velocity;
    part->life = how->life;
    part->holders = -1;
    part->time = how->time;
    part->state.bits.phase = PART_GROWS;
    part->radius = how->radius;
    part->cast_radius = part->radius * (part->time / PARTSCALEUPTIME);
    part->hit_radius = how->hit_radius;
    part->gravity = how->gravity;
    part->bounce = how->bounce;
    part->floor = how->floor;
    part->i_obj = how->i_obj;
    part->state.bits.used = 1;
    part->state.bits.stopped = 0;
    part->flags = how->flags;
    if (how->lights) {
        part->lights.colours[0] = how->lights->colours[0];
        part->lights.directions[0] = how->lights->dirs[0];
        part->lights.colours[1] = how->lights->colours[1];
        part->lights.directions[1] = how->lights->dirs[1];
        part->lights.colours[2] = how->lights->colours[2];
        part->lights.directions[2] = how->lights->dirs[2];
        part->lights.ambient = how->lights->ambient;
        part->state.bits.lit = 1;
    } else {
        part->state.bits.lit = 0;
    }
    part->special_from = how->special;
    if (part->special_from) {
        part->special = *part->special_from;
    } else {
        memset(&part->special, 0, sizeof(part->special));
    }
    part->gobj = how->gobj;
    part->cast_time = 0.0f;
    part->state.bits.hit = 0;
    part->state.bits.on_platform = 0;

    part->low.x = part->mtx._30 - part->radius;
    part->high.x = part->mtx._30 + part->radius;
    part->low.y = part->mtx._31 - part->radius;
    part->high.y = part->mtx._31 + part->radius;
    part->low.z = part->mtx._32 - part->radius;
    part->high.z = part->mtx._32 + part->radius;
    part->extra_fn = how->extra_fn;
    part->move_fn = how->move_fn;
    part->deflect_fn = how->deflect_fn;
    part->impact_fn = how->impact_fn;
    part->collide_fn = how->collide_fn;
    part->kill_fn = how->kill_fn;
    part->update_fn = how->update_fn;
    part->stop_fn = how->stop_fn;
    part->stolen_fn = how->stolen_fn;
    part->draw_fn = how->draw_fn;
    part->max_turn[0] = how->max_turn_x;
    part->max_turn[1] = how->max_turn_y;
    part->max_turn[2] = how->max_turn_z;
    part->turn[0] = 0;
    part->turn[1] = 0;
    part->turn[2] = 0;
    part->spin[0] = 0;
    part->spin[1] = 0;
    if (part->flags & PART_ROTATE_RANDOMLY) {
        NewPartRotation_(part);
    }
    if (part->flags & PART_ROTATE_IN_LIMITS) {
        NewPartOrderedRotation(part);
    }
    if (how->debris != -1) {
        part->own_debris_id = -1;
        part->debris_id = &part->own_debris_id;
        AddDebrisEffect(&part->own_debris_id, how->debris, part->mtx._30, part->mtx._31, part->mtx._32);
        DebrisPopulateInstance(*part->debris_id, 0.0f);
    } else {
        part->debris_id = how->debris_id;
    }
    part->trail = how->trail;
    part->trail_rate = how->trail_rate;
    part->trail2 = how->trail2;
    part->trail2_rate = how->trail2_rate;
    part->hit_debris = how->hit_debris;
    part->hit_part = how->hit_part;
    part->kill_debris = how->kill_debris;
    part->old_mtx = part->mtx;
    part->unused1f0 = 0;
    part->character_id = how->character_id;
    part->hits = 1;
    part->state.bits.unused11 = 1;
    part->state.bits.unused12 = 1;

    if ((part->flags & PART_REAL_TIME_LIGHTING) && how->light_id && PartRTL) {
        part->light_id = how->light_id;
        *how->light_id = rtlDynamicAllocTemplate(PartRTL, how->light);
    }
    i_part++;
    if (i_part == part_count) {
        i_part = 0;
    }
    return part;
}

/* Retail .rodata 0x80199A90..0x80199AE4 (stripped/unmatched pool). */
static const u32 unk_80199A90[21] = {
    0x3F800000, 0, 0x3A83126F, 0x47C34FF3, 0x477FFF00, 0, 0x43300000, 0x80000000,
    0x461C4000, 0x461C4000, 0x461C4000, 0x44610000, 0x44480000, 0x3F800000, 0x47800000, 0,
    0x43300000, 0x80000000, 0x3F000000, 0, 0x49F42400,
};

void DrawParts(s32 keep)
{
    struct numtx_s tmp;
    struct numtx_s *mtx;
    Part *part;
    s32 i;
    s32 found;

    for (i = 0, part = lbl_8040AEFC; i < lbl_80408888; i++, part++) {
        if ((s32)part->state < 0 && !(part->flags & 0x1000)
            && (part->canReset == NULL || part->canReset(part) != 0)) {
            if (part->state & 0x10000000) {
                fn_8002D9E8(part->unk164, part->unk140, part->unk170, part->unk14C, part->unk17C, part->unk158);
                fn_8002DAD0(part->unk188);
            }
            part->state &= ~0x400000;
            mtx = (struct numtx_s *)part;
            if ((u32)part & 0xF) {
                tmp = *(struct numtx_s *)part;
                mtx = &tmp;
            }
            if (part->specialName != 0 && NuSpecialDrawAt(part->special, mtx) != 0) {
                found = 1;
                part->state |= 0x600000;
            } else {
                found = 0;
            }
            if (found == 0 && keep == 0 && (!(part->flags & 0x10) || (part->state & 0x800000))) {
                KillPart(part, 0);
            }
        }
    }
}

void fn_8007452C(s32 index, f32 offset)
{
    Entry6C *emitter;
    PartType *type;
    f32 interval;

    if (index != -1) {
        emitter = &lbl_803D8280[index];
        if (emitter->id != -1) {
            type = &((PartType *)lbl_803D5680)[emitter->id];
            if (type->emissionPeriodRandom != 0.0f || type->emissionPauseRandom != 0.0f) {
                emitter->periodStart = lbl_804088A4;
                emitter->periodEnd = NuRandIntSeeded(&lbl_804088A0) * type->emissionPeriodRandom
                                   + (emitter->periodStart + type->emissionPeriod);
            } else {
                f32 duration = type->emissionPeriod;
                f32 cycle = duration + type->emissionPause;
                f32 time = lbl_804088A4;
                f32 start = cycle * (f32)(s32)(time / cycle) + offset;
                f32 end = start + duration;

                emitter->periodStart = start;
                emitter->periodEnd = emitter->periodStart + duration;
                if (lbl_804088A4 > start && lbl_804088A4 > end) {
                    do {
                        if (emitter->periodStart >= emitter->periodEnd) {
                            emitter->periodEnd = emitter->periodStart + type->emissionPeriod;
                        } else {
                            emitter->periodStart = emitter->periodEnd + type->emissionPause;
                        }
                    } while (lbl_804088A4 > emitter->periodStart && lbl_804088A4 > emitter->periodEnd);
                }
            }
            interval = 1.0f / type->emissionRate;
            if (emitter->periodEnd < lbl_804088A4) {
                emitter->lastEmission = emitter->periodStart - interval;
            } else {
                emitter->lastEmission = interval * (f32)(s32)(lbl_804088A4 / interval);
            }
            emitter->unk38 = lbl_804088A4;
        }
    }
}

/* Retail .rodata 0x80199AF4..0x80199AFC: asm fn_800746F8's pool (0.0f, 9999.9f). */
static const u32 unk_80199AF4[2] __attribute__((section(".rodata"))) = { 0, 0x461C3F9A };

void fn_8007483C(void)
{

}

void ResetParts(void)
{
    if (lbl_8040AEFC != NULL) {
        memset(lbl_8040AEFC, 0, lbl_80408888 * 0x1F4);
    }
    lbl_8040888C = 0;
}

void KillPart(Part *part, s32 reason)
{
    part->state &= 0x7FFFFFFF;
    if ((part->flags & 0x20000) != 0 && part->unk1C0 != NULL) {
        DebFreeInstantly(part->unk1C0);
    }
    if (part->unk1C4 != NULL) {
        rtlDynamicFree(*part->unk1C4);
        *part->unk1C4 = -1;
    }
    if (part->unk1DC != -1) {
        s32 handle = -1;

        AddFiniteShotDebrisEffect(&handle, part->unk1DC, &part->position, 1);
    }
    if (part->kill != NULL) {
        part->kill(part, reason);
    }
}

void NewPartRotation(Part *part)
{
    s32 i = 0;

    do {
        do {
            part->rotationAxes[i] = (NuRandInt() % 65535U) / 21845U + 1;
        } while (i == 1 && part->rotationAxes[1] == part->rotationAxes[0]);
        part->rotationRates[i] = (s32)((2.0f * fn_8000C038() - 1.0f) * 65536.0f);
        i++;
    } while (i < 2);
}

/* Remaining physics pools and the start of the particle editor data. */
static const u32 unk_80199B04[5] = { 0, 0x43300000, 0x80000000, 0x3F800000, 0x44480000 };

extern void NuVecSub_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecSub");

PART_s *HitParts(GameObject_s *owner, NUVEC *points, int count, float radius, NUVEC *low, NUVEC *high, int flags) {
    NUVEC offset;
    PART_s *part = Part_;
    float distance;
    int i;
    int j;

    for (i = 0; i < part_count; i++, part++) {
        if (part->state.bits.used && part->owner != owner && (part->flags & flags) == flags) {
            if (high->x < part->low.x || low->x > part->high.x || high->z < part->low.z || low->z > part->high.z
                || high->y < part->low.y || low->y > part->high.y) {
                continue;
            }
            for (j = count - 1; j >= 0; j--) {
                NuVecSub_(&offset, &points[j], (NUVEC *)&part->mtx._30);
                distance = part->radius + radius;
                if (offset.x * offset.x + offset.y * offset.y + offset.z * offset.z <= distance * distance) {
                    return part;
                }
            }
        }
    }
    return 0;
}

void fn_80074B80(s32 a)
{
    lbl_8040889C = a;
}

s32 PARTLookupType(char *name) {
    s32 i;
    char *p;

    if (*name == 0) return -1;
    {
        for (i = 0, p = (char *)lbl_803D5680; i < 0x40; i++, p += 0xB0) {
            if (NuStrNCmp(name, p, 0x10) == 0) {
                return i;
            }
        }
    }
    return -1;
}

s32 fn_80074C00(char *name, s32 page)
{
    s32 i;

    if (*name == 0) {
        return -1;
    }
    if ((u32)(page - 1) <= 6) {
        for (i = 0; i < 64; i++) {
            PartType *type = &((PartType *)lbl_803D5680)[i];

            if (type->page == page && NuStrNCmp(name, type->name, 16) == 0) {
                return i;
            }
        }
    }
    for (i = 0; i < 64; i++) {
        PartType *type = &((PartType *)lbl_803D5680)[i];

        if (type->page == 0 && NuStrNCmp(name, type->name, 16) == 0) {
            return i;
        }
    }
    return -1;
}

void RemovePARTEffect(s32 i) {
    if (i != -1) {
        if (lbl_803D8280[i].id != -1) {
            lbl_803D8280[i].id = -1;
            lbl_804088AC--;
        }
    }
}

s32 fn_800746F8(s32);

s32 fn_80074D14(s32 arg0, s32 pad1, s32 arg2)
{
    s32 res;

    if (arg0 == -1) {
        return -1;
    }
    if (lbl_803D5680[arg0].effectIds[0] == -1) {
        return -1;
    }
    res = fn_800746F8(arg0);
    if (res != -1) {
        lbl_803D8280[res].shotsRemaining = arg2;
        lbl_803D8280[res].periodStart = lbl_804088A4;
        {
            f32 r = NuRandIntSeeded(&lbl_804088A0);
            lbl_803D8280[res].periodEnd = (lbl_804088A4 + lbl_803D5680[arg0].emissionPeriod) + r * lbl_803D5680[arg0].emissionPeriodRandom;
            lbl_803D8280[res].lastEmission = lbl_804088A4;
        }
    }
    return res;
}
