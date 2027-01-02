#include "types.h"

#include "numath/numath.h"

#include "lsw/debris.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nuhgobjtypes.h"
#include "lsw/nutrig.h"

/* Retail .rodata 0x80195408..0x801954A4 (stripped/unmatched pool). */
static const u32 unk_80195408[39] = {
    0x49F42400, 0x3F800000, 0x49F42400, 0x3F800000, 0, 0, 0, 0x399D4952,
    0x3F800000, 0, 0x399D4952, 0x399D4952, 0, 0, 0x3F400000, 0x3E800000,
    0, 0, 0, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763,
    0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69,
    0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100,
};

extern u8 lbl_802B1504[];

extern f32 lbl_80195760[];

extern f32 lbl_80195764[];

extern f32 lbl_80195768[];

extern f32 lbl_804083AC;

extern f32 lbl_804083C8;

extern s32 lbl_804083DC;

extern s32 lbl_8040840C;

extern s32 lbl_80408410;

extern s32 lbl_8040A5D0;

extern f32 lbl_8040A600;

extern s32 lbl_8040AE4C;

extern s32 lbl_80408404;

void fn_8005EF6C(s32, f32);

extern s32 lbl_80408404;

extern s32 lbl_80408404;

void *fn_8005A8E4(void *, void *, f32);

s32 NuScratchAlloc32(s32);

s32 NuScratchRelease();

extern s32 lbl_8040A588;

extern s32 lbl_8040A5A4;

extern s32 lbl_8040A5C4;

extern s32 lbl_8040A5E4;

extern s32 lbl_8040A5E8;

extern s32 lbl_8040AE4C;

extern s32 lbl_8040AE5C;

extern f32 lbl_80195740[];

extern s32 lbl_80408404;

s32 fn_80027510(s32, s32, s32);

s32 fn_800275E0(s32);

s32 fn_80043F9C(s32);

s32 DebrisDraw(s32, s32);

extern s32 lbl_80408428;

extern s32 lbl_8040AE94;

extern s16 lbl_8040A5D4;

void fn_8005FF74(s32, void *, s32, s16, s16, void *);

s32 LookupDebrisEffectPageIgnore(char *, s8, s32);

s32 LookupDebrisEffectPageIgnore(char *, s8, s32);

s32 AddFiniteShotDebrisEffect2(void *, s32, void *, void *, void *, s32);

s32 TerrainInitEx(s32, void *, void *, s32, void *, void *, s32, s32, s32, s32);

struct DebBits_8005A6F4 { u32 flag : 1; u32 rest : 31; };

extern s32 lbl_804083F0;

s32 DebFreeInstantly(s32 *);

extern const f32 lbl_80195420[];

int DebrisSingleTorusCollisionCheckScaleYFlag(int key, NUVEC *position, float radius, float scale, unsigned char bits);

extern s32 lbl_8040AEA0;

extern s32 lbl_8040AEA4;

s32 DebrisSingleCollisionCheckScaleYFlag(s32, void *, f32, f32, u8);

extern s32 lbl_8040AE9C;

extern s32 lbl_8040AEA8;

s32 fn_80027348();

void AddVariableShotDebrisEffectTimed4(int kind, NUVEC *position, NUVEC *velocity, int count, float time, NUMTX *mtx,
    NUMTX *mtx2, unsigned short priority, char dynamic);

extern f32 lbl_8019570C[];

extern f32 lbl_80195710[];

extern s32 lbl_804083FC;

extern s32 lbl_8040A5AC;

extern s32 lbl_8040A5A8;

extern f32 lbl_80195744[];

extern s32 rand(void);

extern const f32 lbl_8019576C[];

extern const f32 lbl_80195770[];

extern const f32 lbl_80195780[];

extern const f32 lbl_80195784[];

struct deb_lifetime_params {
    u8 unk00[0xA4];
    f32 lifetime;
};

struct deb_particle_motion {
    struct nuvec_s position;
    f32 unk0C;
    struct nuvec_s momentum;
    f32 inverseLifetime;
};

s32 NuPortalWhichRoom(s32, s32);

extern f32 lbl_80195700[];

extern f32 lbl_80195704[];

extern f32 lbl_80195708[];

extern const f32 lbl_80195724[];

struct deb_effect_kind {
    u8 unk00[0x2E];
    s8 kind;
};

void DebReAlloc2(debkeydatatype *instance);

extern s32 lbl_8038E714[];

extern s32 lbl_8040A5C8;

struct V3_8005A7A4 { s32 x, y, z; };

extern struct V3_8005A7A4 lbl_802B1568;

extern u8 lbl_802B1574[];

void fn_8000E540(struct numtx_s *, s32);

void fn_8000E3C0(struct numtx_s *, s32);

extern struct numtx_s lbl_801B0F08[];

extern f32 lbl_80195640[];

extern f32 lbl_80195644[];

extern f32 lbl_80195648[];

extern const f32 lbl_80195720[];

static inline void DebInitDispatchTransform(struct numtx_s *transform)
{
    *transform = lbl_801B0F08[0];
}

extern const f32 lbl_8019572C[];

struct deb_transform_slot {
    u8 unk00[0x80];
    struct numtx_s transform80;
    struct numtx_s transformC0;
    u8 unk100[2];
    s16 definition;
    u8 unk104[0xC];
    struct nuvec_s pos;
    u8 unk11C[0x154];
    s16 unk270;
    s16 portalRoom;
    u8 unk274[3];
    u8 visible;
    u8 unk278[4];
    s32 portal;
    f32 unk280;
    struct nuvec_s boundsMin;
    struct nuvec_s boundsMax;
    struct numtx_s boundsMtx;
    f32 unk2DC;
    u8 unk2E0[0xC];
};

static inline void DebInitTransform80(s32 slot)
{
    ((struct deb_transform_slot *)lbl_80408404)[slot].transform80 = lbl_801B0F08[0];
}

extern const f32 lbl_80195730[];

extern const f32 lbl_80195734[];

static inline void DebCopyTransform80(s32 slot, const struct numtx_s *source)
{
    ((struct deb_transform_slot *)lbl_80408404)[slot].transform80 = *source;
}

void fn_8000E250(struct numtx_s *, s32);

extern const f32 lbl_80195738[];

static inline void DebInitTransformC0(s32 slot)
{
    ((struct deb_transform_slot *)lbl_80408404)[slot].transformC0 = lbl_801B0F08[0];
}

extern f32 lbl_801956E8[];

struct deb_definition_flags {
    u8 unk00[0x2EE];
    u8 flags;
};

struct deb_scan_hit {
    s32 slot;
    s32 flags;
};

static inline s32 DebSlotIsMissing(s16 id)
{
    return ((struct deb_definition_flags **)lbl_804083FC)[id] == NULL;
}

static inline u8 DebFlagForSlot(s32 i)
{
    return ((struct deb_definition_flags **)lbl_804083FC)
           [((struct deb_transform_slot *)lbl_80408404)[i].definition]->flags;
}

static inline void DebAppendScan(s32 table, s32 *count, s32 i)
{
    s32 index = *count;
    s32 offset = index * 8;
    struct deb_scan_hit *hit = (struct deb_scan_hit *)(offset + (s32)table);
    hit->slot = i;
    hit->flags = DebFlagForSlot(i);
    *count = index + 1;
}

typedef struct debrisnode_s {
    s32 unk00;
    void *obj;
    s8 *deb;
    struct numtx_s mtx;
    struct nuvec_s pos;
    struct debrisnode_s *prev;
    struct debrisnode_s *next;
    u16 unk60;
} debrisnode_s;

extern debrisnode_s *lbl_8038E6D8[];

extern s32 lbl_80408414;

extern s32 lbl_80408418;

void DebFreeChunksInstantly(s32 *);

extern s16 *lbl_804083E0;

extern s32 lbl_8040AEB4;

typedef struct debris_eb80_s {
    u8 pad00[0x102];
    s16 unk102;
    u8 pad104[0x1e8];
} debris_eb80_s;

typedef struct debrisinfo_s {
    u8 pad00[0x3c8];
    s16 unk3c8[8];
} debrisinfo_s;

void AddDebrisEffect(int *key, int effect, float x, float y, float z);

extern f32 lbl_804083BC;

typedef struct debris_f114_s {
    u8 pad00[0x104];
    s16 unk104;
    u8 pad106[0x22];
    f32 unk128;
    f32 unk12c;
    f32 unk130;
    f32 unk134;
    f32 unk138;
    f32 unk13c;
    u8 pad140[0x14];
    s32 unk154;
    s16 unk158;
    u8 pad15a[6];
    f32 unk160;
    f32 unk164;
    u8 pad168[0x178];
    f32 unk2e0;
    f32 unk2e4;
    u8 pad2e8[4];
} debris_f114_s;

f32 NuRandIntSeeded(s32 *);

extern f32 lbl_804083C0;

typedef struct debrisdef_ef6c_s {
    u8 pad00[0x1c];
    f32 unk1c;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    u8 unk2c;
    u8 pad2d[0x23];
    f32 unk50;
    f32 unk54;
    u8 pad58[0x295];
    u8 unk2ed;
} debrisdef_ef6c_s;

typedef struct debris_ef6c_s {
    u8 pad00[0x102];
    s16 unk102;
    u8 pad104[0x4c];
    s16 unk150;
    s16 unk152;
    u8 pad154[8];
    f32 unk15c;
    f32 unk160;
    f32 unk164;
} debris_ef6c_s;

typedef struct debriscmd_s {
    void *obj;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    struct debriscmd_s *next;
    s32 unk14;
    f32 unk18;
    u16 unk1c;
    s16 unk1e;
    s16 unk20;
    u8 pad22[2];
    f32 unk24;
    f32 unk28;
} debriscmd_s;

typedef struct debristrash2_s {
    void *obj;
    void *owner;
    s32 state;
    u8 pad0c[0x4c];
    struct debristrash2_s *prev;
    struct debristrash2_s *next;
    u8 pad60[4];
} debristrash2_s;

extern debriscmd_s *lbl_8038E5D8[2][32];

extern s32 lbl_804083CC;

extern s32 lbl_804083D0;

extern s32 lbl_8040AE74;

extern debriscmd_s **lbl_8040AE78;

extern s32 lbl_8040AE7C[2];

extern debristrash2_s *lbl_8040AE90;

static inline void cmd_unlink(debriscmd_s **head, debriscmd_s *node) {
    while (*head != NULL) {
        if (*head == node) {
            *head = node->next;
            break;
        }
        head = &(*head)->next;
    }
    node->next = NULL;
}

static inline void cmd_append(debriscmd_s **head, debriscmd_s *node) {
    while (*head != NULL) {
        head = &(*head)->next;
    }
    *head = node;
    node->next = NULL;
}

typedef struct debris_e80c_s {
    void *objs[0x20];
    u8 pad80[0x80];
    s16 count;
    s16 type;
    s16 unk104;
    s16 unk106;
    u8 pad108[0x16e];
    u8 unk276;
    u8 pad277[0x75];
} debris_e80c_s;

void fn_8006E3E0(void *);

typedef struct debparticle_s {
    struct nuvec_s pos;
    f32 time;
    struct nuvec_s vel;
    f32 inv_life;
} debparticle_s;

typedef struct debchunk_s {
    u8 pad00[0x20];
    debparticle_s particles[32];
} debchunk_s;

typedef struct debinst_s {
    debchunk_s *chunks[0x20];
    u8 pad80[0x40];
    struct numtx_s mtx;
    s16 unk100;
    s16 unk102;
    s16 unk104;
    s16 unk106;
    s16 unk108;
    s16 unk10a;
    u8 pad10c[0x10];
    struct nuvec_s pos_off;
    struct nuvec_s vel_off;
    u8 pad134[0x10];
    void (*cb)(struct debinst_s *, void *, debparticle_s *);
    u8 pad148[8];
    s16 unk150;
    s16 unk152;
    u8 pad154[0xc];
    f32 unk160;
    u8 pad164[0xfa];
    s16 unk25e;
    f32 unk260;
    f32 unk264;
    u8 pad268[0x78];
    f32 start_time;
    f32 last_time;
    u8 pad2e8[4];
} debinst_s;

typedef struct debdef_s {
    u8 pad00[0x2e];
    u8 unk2e;
    u8 pad2f[0x19];
    f32 unk48;
    f32 unk4c;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5c;
    f32 unk60;
    struct nuvec_s unk64;
    u8 pad70[0x30];
    f32 gravity;
    f32 life;
    u8 pada8[0x200];
    s32 unk2a8;
    u8 pad2ac[0x15c];
    s16 repeat_count;
    s16 unk40a;
    f32 repeat_dt;
    f32 ramp_time;
    f32 unk414;
} debdef_s;

s32 fn_8000AEC4(f32);

f32 NuSinApprox(s32);

char *strcpy(char *, const char *);

struct DebSetVec_8038E840 { f32 a, b, c; };

struct DebSet_8038E840 {
    s32 unk0;
    s32 count2;
    s32 count1;
    s32 unk0C;
    s32 unk10;
    f32 unk14;
    f32 unk18;
    char names2[8][16];
    s32 a2[8];
    s32 b2[8];
    s32 c2[8];
    struct DebSetVec_8038E840 v2[8];
    s16 unk15C[8];
    s16 unk16C[8];
    f32 unk17C;
    char names1[8][16];
    s32 x1[8];
    s32 y1[8];
    f32 f1[8];
    struct DebSetVec_8038E840 v1[8];
    s32 handle2C0;
    f32 unk2C4;
    f32 unk2C8;
    f32 unk2CC;
    s8 group2D0;
    u8 pad2D1[3];
};

extern struct DebSet_8038E840 lbl_8038E840[];

int strcmp(const char *, const char *);

extern s32 lbl_804083F4;

extern s32 lbl_8038E820[8];

struct deb_named_def {
    char name[0x11];
    s8 group;
};

extern const f32 lbl_8019571C[];

struct DebSpecial { void *scene; void *special; void *display; };

struct DebScene { u8 pad0[0x20]; s32 numspecial; };

extern struct DebScene *lbl_80408488;

extern s32 lbl_8040AEBC;

extern s32 lbl_8040AEC8;

extern struct nuvec_s lbl_80399D80;

extern const f32 lbl_80195808[];

void fn_80021738(struct DebSpecial *, struct DebScene *, s32);

void *fn_800133E4(struct DebSpecial *);

static inline f32 DebSetDistSq(s32 set)
{
    struct nuvec_s d;
    struct DebSpecial special;
    struct nuvec_s *pos;

    fn_80021738(&special, lbl_80408488, lbl_8038E840[set].unk0);
    fn_800133E4(&special);
    NuVecSub(&d, &lbl_80399D80, pos);
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

struct DebTexDesc {
    s32 type;
    s32 width;
    s32 height;
    s32 pad0C[3];
};

struct DebMtl {
    u8 pad0[0xB8];
    u8 alphaMode;
    u8 unkB9;
    u8 unkBA;
    u8 unkBB;
    u8 unkBC;
    u8 unkBD;
    u8 unkBE;
    u8 unkBF;
    u8 unkC0;
    u8 padC1[0xD0 - 0xC1];
    f32 diffuse[3];
    u8 padDC[0xF0 - 0xDC];
    f32 unkF0;
    s32 unkF4;
};

s32 NuPower2(s32);

struct DebMtl *fn_80024BF0(s32);

void fn_80024CD4(struct DebMtl *);

s32 fn_80024F10(struct DebTexDesc *);

extern const f32 lbl_801956F8[];

extern const f32 lbl_801956FC[];

extern s32 lbl_80408408;

extern struct DebMtl *lbl_80408424;

extern f32 lbl_8040A60C;

extern f32 lbl_8040A610;

extern s32 lbl_8040AD4C;

extern s32 lbl_8040AD50;

extern const f32 lbl_801956E0[];

extern const f32 lbl_801956E4[];

extern struct nuvec_s lbl_8038E794;

struct deb_emitter_point {
    struct nuvec_s pos;
    struct nuvec_s vel;
    f32 time;
};

struct deb_emitter_slot {
    u8 unk00[0x102];
    s16 definition;
    u8 unk104[0x168 - 0x104];
    struct deb_emitter_point points[8];
    u8 unk248[0x2EC - 0x248];
};

struct deb_size_key {
    f32 t;
    f32 size;
};

struct deb_emitter_def {
    u8 unk00[0xA0];
    f32 gravity;
    f32 lifetime;
    u8 unkA8[0x2AC - 0xA8];
    struct deb_size_key sizes[8];
    s8 count;
    u8 unk2ED;
    u8 flags;
};

static inline f32 DebSubF(f32 a, f32 b)
{
    return a - b;
}

typedef struct deb_ring_s {
    u8 pad0[0x102];
    s16 type;
    u8 pad104[0x148 - 0x104];
    struct deb_ring_s *next;
    struct deb_ring_s *prev;
    u8 pad150[0x158 - 0x150];
    s16 delay;
    u8 pad15a[0x268 - 0x15A];
    s16 timers[4];
    u8 pad270[0x275 - 0x270];
    u8 has_timers;
} deb_ring_s;

extern s32 lbl_8040AEB0;

static inline void DebRingUnlink(deb_ring_s **head, deb_ring_s *node) {
    deb_ring_s *prev = node->prev;
    if (prev == NULL) {
        deb_ring_s *next = node->next;
        *head = next;
        if (next != NULL) {
            next->prev = prev;
        }
    } else {
        prev->next = node->next;
        if (node->next != NULL) {
            node->next->prev = node->prev;
        }
    }
    node->prev = NULL;
    node->next = NULL;
}

static inline void DebRingPush(deb_ring_s **head, deb_ring_s *node) {
    if (*head != NULL) {
        (*head)->prev = node;
    }
    node->next = *head;
    *head = node;
}

typedef struct deb_trail_pt_s {
    struct nuvec_s pos;
    struct nuvec_s v;
    f32 time;
} deb_trail_pt_s;

typedef struct deb_trail_src_s {
    struct nuvec_s pos;
    u8 pad0c[4];
    struct nuvec_s v;
} deb_trail_src_s;

typedef struct deb_trail_def_s {
    u8 pad00[0x12];
    s16 unk12;
    s16 unk14;
    u8 pad16[0x2E - 0x16];
    u8 unk2e;
    u8 pad2f[0xA4 - 0x2F];
    f32 unka4;
    u8 pada8[0x2EC - 0xA8];
    s8 unk2ec;
    u8 unk2ed;
} deb_trail_def_s;

typedef struct deb_trail_s {
    u8 pad00[0x100];
    s16 unk100;
    s16 unk102;
    s16 unk104;
    u16 unk106;
    u8 pad108[4];
    s16 unk10c;
    u16 unk10e;
    struct nuvec_s pos;
    u8 pad11c[0x140 - 0x11C];
    deb_trail_src_s *(*callback)(struct deb_trail_s *, deb_trail_def_s *, f32);
    u8 pad144[0x168 - 0x144];
    deb_trail_pt_s pts[8];
    s16 idx;
    s16 skip;
    f32 next_time;
    u8 pad250[0x2E4 - 0x250];
    f32 unk2e4;
} deb_trail_s;

extern f32 lbl_8019565C[];

extern f32 lbl_80195668[];

static inline void DebTrailSetCount(s8 *arg0, s32 arg1) {
    s8 *t;

    t = *(s8 **)(*(s16 *)(arg0 + 0x102) * 4 + lbl_804083FC);
    *(u16 *)(arg0 + 0x10E) = arg1;
    if (*(u8 *)(t + 0x2E) == 7) {
        *(s16 *)(arg0 + 0x10C) = (arg1 + 0xB) / 12;
    } else {
        *(s16 *)(arg0 + 0x10C) = (arg1 + 0x1F) / 32;
    }
    if (*(s16 *)(arg0 + 0x10C) > 0x20) {
        *(s16 *)(arg0 + 0x10C) = 0x20;
        if (*(u8 *)(t + 0x2E) == 7) {
            *(u16 *)(arg0 + 0x10E) = 0x180;
        } else {
            *(u16 *)(arg0 + 0x10E) = 0x400;
        }
    }
    if (*(s16 *)(arg0 + 0x10C) == *(s16 *)(arg0 + 0x100)) {
        *(u16 *)(arg0 + 0x106) = *(u16 *)(arg0 + 0x10E);
    } else {
        DebReAlloc2(arg0);
    }
}

f32 fn_8000ED40(f32);

extern f32 lbl_80195670[];

extern f32 lbl_80195674[];

extern f32 lbl_80195678[];

struct deb_bounds_def {
    u8 unk00[0x1C];
    f32 unk1C;
    f32 unk20;
    u8 unk24[0x24];
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    struct nuvec_s offset;
    struct nuvec_s angle;
    u8 unk70[0x30];
    f32 unkA0;
    f32 unkA4;
    u8 unkA8[0xA4];
    f32 unk14C;
};

#define DEB_MAX(a, b) ((a) > (b) ? (a) : (b))

void fn_80016660(s32, s32, s32 *);

s32 fn_800166C4(s32, s32);

s32 NuPortalClipTest(s32, struct nuvec_s *, s32, f32);

void *NuCameraGetViewMtx(void);

void fn_8000D134(struct numtx_s *, struct numtx_s *, struct numtx_s *);

void NuAnimCurveSetEval(void *);

s32 fn_80023628(struct nuvec_s *, struct nuvec_s *, struct numtx_s *, s32, f32);

void fn_80026F0C(s32, s32, s32, struct numtx_s *, s32, f32, f32, f32, f32, f32);

extern s32 lbl_8019567C[];

extern const f32 lbl_80195680[];

extern s32 lbl_8038E6EC[];

extern s32 lbl_804084A4;

struct deb_draw_obj {
    u8 unk00[0x2C];
    u8 unk2C;
    u8 unk2D;
    s8 unk2E;
    u8 unk2F[9];
    f32 unk38;
    f32 unk3C;
    u8 unk40[4];
    f32 unk44;
    u8 unk48[0xF8];
    f32 unk140;
    f32 unk144;
    u8 unk148[0x160];
    s32 unk2A8;
    u8 unk2AC[0x43];
    u8 unk2EF;
    u8 unk2F0[0xD8];
    s16 slots[8];
};

struct deb_slot_d9c0 {
    s32 unk00[32];
    u8 pad80[0x80];
    s16 unk100;
    s16 unk102;
    s16 unk104;
    s16 unk106;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    u8 pad110[0x162];
    s16 unk272;
    s8 unk274;
    s8 unk275;
    s8 unk276;
    s8 unk277;
    u8 pad278[4];
    s32 unk27C;
    u8 pad280[0x6C];
};

typedef union {
    void *voidptr;
    u32 intaddr;
} deb_variptr_u;

extern void (*NuErrorProlog(const char *, s32))(const char *, ...);

extern void *fn_80039E78(void *, s32 *);

extern void *fn_80039FAC(void *, s32 *);

extern void *fn_8003A134(void *, s32 *);

extern void *memset();

extern const char lbl_80195548[];

extern const char lbl_80195578[];

extern void **lbl_804083EC;

extern s32 lbl_804083F8;

extern debriscmd_s *lbl_8040AE84;

extern void **lbl_8040AE88;

extern void **lbl_8040AE8C;

extern s32 lbl_8040AE98;

/* Forward declarations for retail .text order */
void terraininit(s32 arg0, void *arg1, void *arg2, s32 arg3, void *arg4, void *arg5, s32 arg6);

void fn_8005A42C(s32 a);

s32 fn_8005A434(void);

s16 NewShadowOnPlatform(void);

void fn_8005A560(void);

s32 fn_8005A5B0(void);

s32 fn_8005A5C8(void);

s32 fn_8005A5E0(void);

s32 fn_8005A5F8(s32 arg0);

void PlatOnOff(s32 arg0, s32 arg1);

void UpdatePlatinst(s32 arg0, s32 arg1);

void PlatInstRotate(s32 arg0, s32 arg1);

void PlatInstBounce(s32 arg0, f32 farg0, f32 farg1, f32 farg2);

s32 PlatImpactInfo(struct V3_8005A7A4 *arg0, s32 *arg1, s32 *arg2);

void TerrainPlatGetMtx(s32 arg0, s32 *arg1, s32 *arg2);

s32 fn_8005A82C(void);

void NewTerrHitInfo(u8* a);

void FullReflect(void *arg0, void *arg1, void *arg2);

void fn_8005A8D4(f32 x);

void fn_8005A8DC(f32 x);

debparticle_s *fn_8005ACFC(debinst_s *inst, debdef_s *def, f32 time);

debparticle_s *fn_8005B0BC(debinst_s *inst, debdef_s *def, f32 time);

debparticle_s *fn_8005B56C(debinst_s *inst, debdef_s *def, f32 time);

debparticle_s *fn_8005B9DC(debinst_s *inst, debdef_s *def, f32 time);

debparticle_s *fn_8005C29C(debinst_s *inst, debdef_s *def, f32 time);

debparticle_s *fn_8005C6C8(debinst_s *inst, debdef_s *def, f32 time);

void DebrisTrashableSetup(deb_variptr_u *arg0, deb_variptr_u *arg1, s32 arg2);

void UpdateDebrisRenderStackPriority(void);

s16 DebAlloc(void);

void DebFreeOrphansInstantly(void *arg0);

void DebrisPopulateInstance(s32 arg0, f32 farg0);

void DebrisDrawCalculateClipBoxes(struct deb_bounds_def *def, struct deb_transform_slot *slot);

void DebrisProcessStackUpdate(void);

s32 LookupDebrisEffectPageOnly(char *name, s8 group);

s32 DebrisPreCheckCollisions(void *query, f32 value);

void fn_80063BCC(void);

void DebrisStatusAlwaysOff(s32 *arg0);

void DebFreeAllCreatedEffects(void);

void AddFiniteShotDebrisEffect(void *arg0, s32 arg1, void *arg2, s32 arg3);

void fn_80063E40(s32 arg0, void *arg1, s32 arg2, s16 arg3, s16 arg4);

void AddVariableShotDebrisEffectMtx2(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void AddVariableShotDebrisEffectMtx3(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

void AddVariableShotDebrisEffectTimed(s32 effect, s32 arg1, s32 arg2, f32 value, s32 angleZ, s32 angleY);

void AddVariableShotDebrisEffectTimed1(s32 effect, s32 arg1, s32 arg2, f32 value, s32 angleZ, s32 angleY, s32 arg5);

void AddVariableShotDebrisEffectTimed2(s32 effect, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 value);

void DebReAlloc(s8 *arg0, s32 arg1);

void DebrisOrientation(s32 slot, s16 angleZ, s16 angleY);

void DebrisOrientationMtx(s32 slot, struct numtx_s *source);

void DebrisPosOrientationMtx(s32 slot, struct numtx_s *source);

void DebrisEmitterOrientation(s32 slot, s16 angleZ, s16 angleY, s16 angleX);

void DebrisEmitterPos(s32 arg0, f32 farg0, f32 farg1, f32 farg2);

void DebrisReflectionOrientation(s32 arg0, s16 arg1, s16 arg2, f32 farg0, f32 farg1);

void DebrisStartOffset(s32 arg0, f32 farg0);

void DebrisSetTrigger(s32 arg0, s32 arg1, s32 arg2, f32 farg0);

void DebrisSetGroupID(s32 arg0, s16 arg1);

void DebrisSetRoomID(s32 arg0, s32 arg1);

void fn_8006497C(s32 a);

void DebrisDrawGlass(void);

void fn_800649FC(f32 x);

void fn_80064A04(char *arg0, s8 arg1);

s32 LookupDebrisEffect(char *arg0);

void fn_80064A50(s32 a);

f32 CameraEmitterDistance(struct nuvec_s *arg0);

s32 DebrisTorusCollisionCheckScaleY(s32 arg0, f32 farg0, f32 farg1);

s32 DebrisCollisionCheckScaleY(s32 arg0, f32 farg0, f32 farg1);

void fn_80064BEC(s32 a);

void **FindDebrisEffectStack(s32 arg0);

void RemoveDebrisEffectFromStack(void *arg0, void **arg1);

void AddChunkControlToStack(void *arg0, void **arg1);

void fn_80064CD4(void *a, void *b, f32 c);

void GenDebMomAdjFromPos(s32 pad0, s32 pad1, void *arg2);

void GenDebMomAdjFromPosAll(s32 a, s32 b, f32* c);

void GenDebMomAdjFromPosRev(s32 pad0, s32 pad1, void *arg2);

void GenDebMomAdjFromSplash(s32 a, s32 b, f32* c);

void GenDebMomAdjFromAshRock(s32 a, s32 b, f32* c);

void GenDebMomAdjFromPosRevTree(void *key, struct deb_lifetime_params *effect, struct deb_particle_motion *particle);

void fn_80065820(f32 minDist);

void fn_800659B8(s32 set, s32 index);

void fn_80065AE0(s32 set, s32 index);

void terraininit(s32 arg0, void *arg1, void *arg2, s32 arg3, void *arg4, void *arg5, s32 arg6) {
    s32 sp8;
    s32 spC;

    TerrainInitEx(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 0x1000, 0xC00, 0x100);
}

void fn_8005A42C(s32 a)
{
    lbl_8040AE4C = a;
}

s32 fn_8005A434(void)
{
    return lbl_8040AE4C;
}

s16 NewShadowOnPlatform(void) {
    void *temp_r11;

    if ((s16) lbl_8040A5D4 != -1) {
        temp_r11 = (lbl_8040A5D4 * 0x38) + *(s32 *)lbl_8040AE4C;
        if ((s32) (*(s32 *)((s8 *)(temp_r11) + (0x2C))) == 1) {
            return (*(s16 *)((s8 *)(temp_r11) + (0x30)));
        }
    }
    return -1;
}

void fn_8005A560(void)
{
  int new_var;
 do { lbl_8040A5E4 = 0; new_var = 0; lbl_8040A588 = new_var; lbl_8040A5E8 = new_var; lbl_8040A5A4 = 0; lbl_8040AE5C = NuScratchAlloc32(0x948); NuScratchRelease(); } while (0);
  lbl_8040A5C4 = new_var;
  lbl_8040AE4C = 0;
}

s32 fn_8005A5B0(void) {
    if (lbl_8040A5A4 != NULL) {
        return *(u8 *)((s8 *)lbl_8040A5A4 + 0x60);
    }
    return -1;
}

s32 fn_8005A5C8(void) {
    if (lbl_8040A5AC != NULL) {
        return *(u8 *)((s8 *)lbl_8040A5AC + 0x60);
    }
    return -1;
}

s32 fn_8005A5E0(void) {
    if (lbl_8040A5A8 != NULL) {
        return *(u8 *)((s8 *)lbl_8040A5A8 + 0x61);
    }
    return -1;
}

s32 fn_8005A5F8(s32 arg0) {
    s32 i;
    s32 r;
    s8 *g;
    s8 *p;

    if (arg0 == -1) {
        return -1;
    }
    r = -1;
    i = 0;
    g = (s8 *)lbl_8040AE4C;
    goto check;
next:
    i++;
check:
    if (i < *(s32 *)(g + 0xA59C)) {
        p = (s8 *)(i * 0x6C + *(s32 *)(g + 0x68));
        if (*(s32 *)(p + 0x40) == 0 || *(s16 *)(p + 0x4A) != arg0) {
            goto next;
        }
        r = i;
    }
    return r;
}

void PlatOnOff(s32 arg0, s32 arg1) {
    s8 *g;

    g = (s8 *)lbl_8040AE4C;
    if (g != NULL && arg0 >= 0 && arg0 < *(s32 *)(g + 0xA59C)) {
        if (arg1 != 0) {
            *(s32 *)(*(s16 *)(arg0 * 0x6C + *(s32 *)(g + 0x68) + 0x48) * 0x38 + *(s32 *)g + 0x2C) = 1;
        } else {
            *(s32 *)(*(s16 *)(arg0 * 0x6C + *(s32 *)(g + 0x68) + 0x48) * 0x38 + *(s32 *)g + 0x2C) = -1;
        }
    }
}

void UpdatePlatinst(s32 arg0, s32 arg1) {
    if ((arg0 >= 0) && (arg0 < (s32) (*(s32 *)((s8 *)(lbl_8040AE4C) + (0xA59C))))) {
        (*(s32 *)((s8 *)(((arg0 * 0x6C) + (*(s32 *)((s8 *)(lbl_8040AE4C) + (0x68))))) + (0x40))) = arg1;
    }
}

void PlatInstRotate(s32 arg0, s32 arg1) {
    if ((arg0 >= 0) && (arg0 < (*(s32 *)((s8 *)(lbl_8040AE4C) + (0xA59C))))) {
        ((struct DebBits_8005A6F4 *)((s8 *)((arg0 * 0x6C) + (*(s32 *)((s8 *)(lbl_8040AE4C) + (0x68)))) + 0x4C))->flag = arg1;
    }
}

void PlatInstBounce(s32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    if (arg0 >= 0 && arg0 < *(s32 *)((s8 *)lbl_8040AE4C + 0xA59C)) {
        s8 *g = (s8 *)lbl_8040AE4C;
        if (*(f32 *)(arg0 * 0x6C + *(s8 **)(g + 0x68) + 0x54) == lbl_80195420[0]) {
            *(f32 *)(arg0 * 0x6C + *(s8 **)(g + 0x68) + 0x58) = lbl_80195420[0];
            *(f32 *)(arg0 * 0x6C + *(s8 **)(g + 0x68) + 0x5C) = lbl_80195420[0];
        }
        g = (s8 *)lbl_8040AE4C;
        *(f32 *)(arg0 * 0x6C + *(s8 **)(g + 0x68) + 0x54) = farg0;
        *(f32 *)(arg0 * 0x6C + *(s8 **)(g + 0x68) + 0x60) = farg1;
        *(f32 *)(arg0 * 0x6C + *(s8 **)(g + 0x68) + 0x64) = farg2;
    }
}

s32 PlatImpactInfo(struct V3_8005A7A4 *arg0, s32 *arg1, s32 *arg2) {
    s32 r;

    if (lbl_8040A5C8 != -1) {
        *arg0 = lbl_802B1568;
        *arg1 = lbl_802B1574[0x60];
        *arg2 = lbl_802B1574[0x61];
    }
    r = lbl_8040A5C8;
    lbl_8040A5C8 = -1;
    return r;
}

void TerrainPlatGetMtx(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 temp_r11;

    if (arg0 >= 0) {
        temp_r11 = arg0 * 0x6C;
        *arg1 = (*(s32 *)((s8 *)(lbl_8040AE4C) + (0x68))) + temp_r11;
        *arg2 = (*(s32 *)((s8 *)((temp_r11 + (*(s32 *)((s8 *)(lbl_8040AE4C) + (0x68))))) + (0x40)));
    }
}

s32 fn_8005A82C(void)
{
    return lbl_8040A5D0;
}

void NewTerrHitInfo(u8* a)
{
    a[0] = lbl_802B1504[96];
    a[1] = lbl_802B1504[97];
    a[2] = lbl_802B1504[98];
    a[3] = lbl_802B1504[99];
}

void FullReflect(void *arg0, void *arg1, void *arg2) {
    f32 temp_f13;
    f32 temp_f8;
    f32 temp_f9;

    temp_f8 = (*(f32 *)((s8 *)(arg1) + (0)));
    temp_f13 = (*(f32 *)((s8 *)(arg0) + (0)));
    temp_f9 = ((*(f32 *)((s8 *)(arg0) + (8))) * -(*(f32 *)((s8 *)(arg1) + (8)))) + ((temp_f13 * -temp_f8) + ((*(f32 *)((s8 *)(arg0) + (4))) * -(*(f32 *)((s8 *)(arg1) + (4)))));
    (*(f32 *)((s8 *)(arg2) + (0))) = (f32) ((2.0f * (temp_f13 * temp_f9)) + temp_f8);
    (*(f32 *)((s8 *)(arg2) + (4))) = (f32) ((2.0f * ((*(f32 *)((s8 *)(arg0) + (4))) * temp_f9)) + (*(f32 *)((s8 *)(arg1) + (4))));
    (*(f32 *)((s8 *)(arg2) + (8))) = (f32) ((2.0f * ((*(f32 *)((s8 *)(arg0) + (8))) * temp_f9)) + (*(f32 *)((s8 *)(arg1) + (8))));
}

void fn_8005A8D4(f32 x)
{
    lbl_8040A600 = x;
}

void fn_8005A8DC(f32 x)
{
    lbl_804083AC = x;
}

void *fn_8005A8E4(void *arg0, void *arg1, f32 time) {
    debinst_s *inst = (debinst_s *)arg0;
    debdef_s *def = (debdef_s *)arg1;
    struct nuvec_s v;
    struct nuvec_s offset;
    debparticle_s *p;
    s32 i;

    if (inst->unk10a >= inst->unk106) {
        inst->unk10a = 0;
    }
    if (def->unk2e == 7) {
        p = inst->chunks[(s16)(inst->unk10a / 12)]->particles;
        p += (s16)(inst->unk10a % 12);
    } else {
        p = inst->chunks[inst->unk10a / 32]->particles;
        p += (s16)(inst->unk10a % 32);
    }
    inst->unk10a++;
    p->time = time;
    inst->last_time = time;
    p->inv_life = 64.0f / def->life;

    NuVecScale(&offset, &def->unk64, time - inst->unk160);

    v.x = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk58 - def->unk58;
    v.y = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk5c - def->unk5c;
    v.z = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk60 - def->unk60;
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->pos.x = v.x + offset.x;
    p->pos.y = v.y + offset.y;
    p->pos.z = v.z + offset.z;

    v.x = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk4c - def->unk4c;
    v.y = (2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk50 - def->unk50) + def->unk48;
    v.z = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk54 - def->unk54;
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->vel.x = v.x;
    p->vel.y = v.y;
    p->vel.z = v.z;

    if (inst->cb != NULL) {
        inst->cb(inst, def, p);
    }

    p->pos.x += inst->pos_off.x;
    p->pos.y += inst->pos_off.y;
    p->pos.z += inst->pos_off.z;
    p->vel.x += inst->vel_off.x;
    p->vel.y += inst->vel_off.y;
    p->vel.z += inst->vel_off.z;

    for (i = 0; i < def->repeat_count; i++) {
        debparticle_s *p2;
        if (inst->unk10a >= inst->unk106) {
            inst->unk10a = 0;
        }
        if (def->unk2e == 7) {
            p2 = inst->chunks[(s16)(inst->unk10a / 12)]->particles;
            p2 += (s16)(inst->unk10a % 12);
        } else {
            p2 = inst->chunks[inst->unk10a / 32]->particles;
            p2 += (s16)(inst->unk10a % 32);
        }
        inst->unk10a++;
        *p2 = *p;
        p2->time += (f32)(i + 1) * def->repeat_dt;
    }

    if (def->unk2a8 == 0) {
        fn_8006E3E0(def);
    }
    return p;
}

debparticle_s *fn_8005ACFC(debinst_s *inst, debdef_s *def, f32 time) {
    struct nuvec_s v;
    s16 idx;
    debparticle_s *p;
    s32 rot_y;
    s32 rot_z;
    f32 speed;
    s32 i;

    if (inst->unk10a >= inst->unk106) {
        inst->unk10a = 0;
    }
    if (def->unk2e == 7) {
        return NULL;
    }
    p = inst->chunks[inst->unk10a / 32]->particles;
    p += (s16)(inst->unk10a % 32);
    inst->unk10a++;
    p->time = time;
    inst->last_time = time;
    p->inv_life = 64.0f / def->life;

    rot_y = (s32)((2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk50 - def->unk50) + def->unk5c);
    rot_z = (s32)((2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk54 - def->unk54) + def->unk60);

    if (def->ramp_time != 0.0f && (lbl_804083BC - inst->start_time) < def->ramp_time) {
        v.y = def->unk58 * ((lbl_804083BC - inst->start_time) / def->ramp_time);
    } else {
        v.y = def->unk58;
    }

    v.z = 0.0f;
    v.x = 0.0f;
    NuVecRotateZ(&v, &v, rot_z);
    NuVecRotateY(&v, &v, rot_y);
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->pos.x = v.x;
    p->pos.y = v.y;
    p->pos.z = v.z;

    {
        f32 r = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk4c - def->unk4c;
        v.z = 0.0f;
        v.y = r + def->unk48;
        v.x = 0.0f;
    }
    NuVecRotateZ(&v, &v, rot_z);
    NuVecRotateY(&v, &v, rot_y);
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->vel.x = v.x;
    p->vel.y = v.y;
    p->vel.z = v.z;

    if (inst->cb != NULL) {
        inst->cb(inst, def, p);
    }

    p->pos.x += inst->pos_off.x;
    p->pos.y += inst->pos_off.y;
    p->pos.z += inst->pos_off.z;
    p->vel.x += inst->vel_off.x;
    p->vel.y += inst->vel_off.y;
    p->vel.z += inst->vel_off.z;

    for (i = 0; i < def->repeat_count; i++) {
        debparticle_s *p2;
        s32 chunk;
        s16 rem;
        debparticle_s *base;
        if (inst->unk10a >= inst->unk106) {
            inst->unk10a = 0;
        }
        base = inst->chunks[inst->unk10a / 32]->particles;
        p2 = &base[(s16)(inst->unk10a % 32)];
        inst->unk10a++;
        *p2 = *p;
        p2->time += (f32)(i + 1) * def->repeat_dt;
    }

    if (def->unk2a8 == 0) {
        fn_8006E3E0(def);
    }
    return p;
}

debparticle_s *fn_8005B0BC(debinst_s *inst, debdef_s *def, f32 time) {
    struct nuvec_s v;
    struct nuvec_s base;
    debparticle_s *p;
    s32 rot_y, rot_z;
    s32 i;

    if (inst->unk10a >= inst->unk106) {
        inst->unk10a = 0;
    }
    if (def->unk2e == 7) {
        return NULL;
    }
    p = inst->chunks[inst->unk10a / 32]->particles;
    p += (s16)(inst->unk10a % 32);
    inst->unk10a++;
    p->time = time;
    inst->last_time = time;
    p->inv_life = 64.0f / def->life;

    NuVecScale(&base, &def->unk64, time - inst->unk160);
    NuVecAdd(&base, &base, (struct nuvec_s *)&def->unk58);

    rot_y = (s32)((f32)inst->unk150 + base.y);
    rot_z = (s32)((f32)inst->unk152 + base.z);
    v.z = 0.0f;
    v.y = base.x;
    v.x = 0.0f;
    NuVecRotateZ(&v, &v, rot_z);
    NuVecRotateY(&v, &v, rot_y);
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->pos.x = v.x;
    p->pos.y = v.y;
    p->pos.z = v.z;

    {
        f32 r = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk4c - def->unk4c;
        v.z = 0.0f;
        v.y = r + def->unk48;
        v.x = 0.0f;
    }
    NuVecRotateZ(&v, &v, rot_z);
    NuVecRotateY(&v, &v, rot_y);
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->vel.x = v.x;
    p->vel.y = v.y;
    p->vel.z = v.z;

    if (inst->cb != NULL) {
        inst->cb(inst, def, p);
    }

    p->pos.x += inst->pos_off.x;
    p->pos.y += inst->pos_off.y;
    p->pos.z += inst->pos_off.z;
    p->vel.x += inst->vel_off.x;
    p->vel.y += inst->vel_off.y;
    p->vel.z += inst->vel_off.z;

    for (i = 0; i < def->repeat_count; i++) {
        debparticle_s *p2;
        if (inst->unk10a >= inst->unk106) {
            inst->unk10a = 0;
        }
        p2 = inst->chunks[inst->unk10a / 32]->particles;
        p2 += (s16)(inst->unk10a % 32);
        inst->unk10a++;
        *p2 = *p;
        p2->time += (f32)(i + 1) * def->repeat_dt;
    }

    if (def->unk2a8 == 0) {
        fn_8006E3E0(def);
    }

    if (def->unk50 == 0.0f) {
        inst->unk150 = 0;
    } else {
        inst->unk150 = (s16)((f32)inst->unk150 + def->unk50);
    }
    if (def->unk54 == 0.0f) {
        inst->unk152 = 0;
    } else {
        inst->unk152 = (s16)((f32)inst->unk152 + def->unk54);
    }
    return p;
}

debparticle_s *fn_8005B56C(debinst_s *inst, debdef_s *def, f32 time) {
    struct nuvec_s v;
    struct nuvec_s base;
    debparticle_s *p;
    f32 s0, s1;
    s32 rot_y, rot_z;
    s32 i;

    if (inst->unk10a >= inst->unk106) {
        inst->unk10a = 0;
    }
    if (def->unk2e == 7) {
        return NULL;
    }
    p = inst->chunks[inst->unk10a / 32]->particles;
    p += (s16)(inst->unk10a % 32);
    inst->unk10a++;
    p->time = time;
    inst->last_time = time;
    p->inv_life = 64.0f / def->life;

    NuVecScale(&base, &def->unk64, time - inst->unk160);
    NuVecAdd(&base, &base, (struct nuvec_s *)&def->unk58);

    rot_y = (s32)(NuRandIntSeeded(&lbl_80408410) * 65536.0f - 32768.0f);
    s0 = NuSinApprox((s32)(base.z - def->unk54));
    s1 = NuSinApprox((s32)(base.z + def->unk54));
    rot_z = fn_8000AEC4(NuRandIntSeeded(&lbl_80408410) * (s1 - s0) + s0);
    rot_y = (s32)((f32)rot_y * def->unk50 * (1.0f / 32768.0f));
    rot_y = (s32)((f32)rot_y + base.y);

    v.x = base.x;
    v.z = 0.0f;
    v.y = 0.0f;
    NuVecRotateZ(&v, &v, rot_z);
    NuVecRotateY(&v, &v, rot_y);
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->pos.x = v.x;
    p->pos.y = v.y;
    p->pos.z = v.z;

    {
        f32 spd = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk4c - def->unk4c;
        v.z = 0.0f;
        v.x = spd + def->unk48;
        v.y = 0.0f;
    }
    NuVecRotateZ(&v, &v, rot_z);
    NuVecRotateY(&v, &v, rot_y);
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->vel.x = v.x;
    p->vel.y = v.y;
    p->vel.z = v.z;

    if (inst->cb != NULL) {
        inst->cb(inst, def, p);
    }

    p->pos.x += inst->pos_off.x;
    p->pos.y += inst->pos_off.y;
    p->pos.z += inst->pos_off.z;
    p->vel.x += inst->vel_off.x;
    p->vel.y += inst->vel_off.y;
    p->vel.z += inst->vel_off.z;

    for (i = 0; i < def->repeat_count; i++) {
        debparticle_s *p2;
        if (inst->unk10a >= inst->unk106) {
            inst->unk10a = 0;
        }
        p2 = inst->chunks[inst->unk10a / 32]->particles;
        p2 += (s16)(inst->unk10a % 32);
        inst->unk10a++;
        *p2 = *p;
        p2->time += (f32)(i + 1) * def->repeat_dt;
    }

    if (def->unk2a8 == 0) {
        fn_8006E3E0(def);
    }
    return p;
}

debparticle_s *fn_8005B9DC(debinst_s *inst, debdef_s *def, f32 time) {
    struct nuvec_s v;
    struct numtx_s m;
    debparticle_s *p;
    s32 rot_y;
    s32 i;

    if (inst->unk10a >= inst->unk106) {
        inst->unk10a = 0;
    }
    if (def->unk2e == 7) {
        p = inst->chunks[(s16)(inst->unk10a / 12)]->particles;
        p += (s16)(inst->unk10a % 12);
    } else {
        p = inst->chunks[inst->unk10a / 32]->particles;
        p += (s16)(inst->unk10a % 32);
    }
    inst->unk10a++;
    p->time = time;
    inst->last_time = time;
    p->inv_life = 64.0f / def->life;

    v.x = NuFsqrt(NuRandIntSeeded(&lbl_80408410));
    v.z = 0.0f;
    v.y = 0.0f;
    rot_y = (s32)(NuRandIntSeeded(&lbl_80408410) * 65536.0f);
    NuVecRotateZ(&v, &v, fn_8000AEC4(2.0f * NuRandIntSeeded(&lbl_80408410) - 1.0f));
    NuVecRotateY(&v, &v, rot_y);
    NuMtxSetIdentity(&m);
    m._00 = def->unk58;
    m._11 = def->unk5c;
    m._22 = def->unk60;
    NuVecMtxTransform(&v, &v, &m);
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->pos.x = v.x;
    p->pos.y = v.y;
    p->pos.z = v.z;

    v.x = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk4c - def->unk4c;
    v.y = (2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk50 - def->unk50) + def->unk48;
    v.z = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk54 - def->unk54;
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->vel.x = v.x;
    p->vel.y = v.y;
    p->vel.z = v.z;

    if (inst->cb != NULL) {
        inst->cb(inst, def, p);
    }

    p->pos.x += inst->pos_off.x;
    p->pos.y += inst->pos_off.y;
    p->pos.z += inst->pos_off.z;
    p->vel.x += inst->vel_off.x;
    p->vel.y += inst->vel_off.y;
    p->vel.z += inst->vel_off.z;

    for (i = 0; i < def->repeat_count; i++) {
        debparticle_s *p2;
        if (inst->unk10a >= inst->unk106) {
            inst->unk10a = 0;
        }
        if (def->unk2e == 7) {
            p2 = inst->chunks[(s16)(inst->unk10a / 12)]->particles;
            p2 += (s16)(inst->unk10a % 12);
        } else {
            p2 = inst->chunks[inst->unk10a / 32]->particles;
            p2 += (s16)(inst->unk10a % 32);
        }
        inst->unk10a++;
        *p2 = *p;
        p2->time += (f32)(i + 1) * def->repeat_dt;
    }

    if (def->unk2a8 == 0) {
        fn_8006E3E0(def);
    }
    return p;
}

/* Retail .rodata 0x80195508..0x80195518 (stripped/unmatched pool). */
static const u32 unk_80195508[4] = {
    0x42800000, 0, 0x40800000, 0x42700000,
};

debparticle_s *fn_8005C29C(debinst_s *inst, debdef_s *def, f32 time) {
    struct nuvec_s v;
    struct nuvec_s dir = {1.0f, 0.0f, 0.0f};
    struct nuvec_s plane_pt;
    struct nuvec_s end_pos;
    struct nuvec_s d0;
    struct nuvec_s d1;
    debchunk_s *chunk;
    debparticle_s *p;
    f32 dot0, dot1;

    if (inst->unk10a >= inst->unk106) {
        inst->unk10a = 0;
    }
    if (def->unk2e == 7) {
        return NULL;
    }
    chunk = inst->chunks[inst->unk10a / 32];
    p = &chunk->particles[(s16)(inst->unk10a % 32)];
    p->time = time;
    inst->last_time = time;
    p->inv_life = 64.0f / def->life;

    v.x = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk58 - def->unk58;
    v.y = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk5c - def->unk5c;
    v.z = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk60 - def->unk60;
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->pos.x = v.x;
    p->pos.y = v.y;
    p->pos.z = v.z;

    v.x = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk4c - def->unk4c;
    v.y = (2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk50 - def->unk50) + def->unk48;
    v.z = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk54 - def->unk54;
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->vel.x = v.x;
    p->vel.y = v.y;
    p->vel.z = v.z;

    NuVecRotateY(&dir, &dir, inst->unk25e);
    NuVecScale(&plane_pt, &dir, inst->unk260);
    end_pos.x = p->pos.x + def->life * p->vel.x;
    end_pos.y = 0.0f;
    end_pos.z = p->pos.z + def->life * p->vel.z;
    NuVecSub(&d0, &plane_pt, &p->pos);
    NuVecSub(&d1, &plane_pt, &end_pos);
    dot0 = d0.x * dir.x + d0.z * dir.z;
    dot1 = d1.x * dir.x + d1.z * dir.z;
    if ((dot0 < 0.0f && dot1 > 0.0f) || (dot0 > 0.0f && dot1 < 0.0f)) {
        f32 t = def->life * ((0.0f - dot0) / (dot1 - dot0));
        if (lbl_8040AE74 < lbl_804083CC + lbl_804083D0) {
            lbl_8040AE78[lbl_8040AE74]->obj = chunk;
            lbl_8040AE78[lbl_8040AE74]->unk04 = (s32)(t * 60.0f);
            lbl_8040AE78[lbl_8040AE74]->unk08 = 6;
            lbl_8040AE78[lbl_8040AE74]->unk0c = 0;
            lbl_8040AE78[lbl_8040AE74]->unk1c = inst->unk102;
            lbl_8040AE78[lbl_8040AE74]->unk20 = inst->unk25e;
            lbl_8040AE78[lbl_8040AE74]->unk1e = 0;
            lbl_8040AE78[lbl_8040AE74]->unk24 = inst->unk260;
            lbl_8040AE78[lbl_8040AE74]->unk28 = inst->unk264;
            lbl_8040AE78[lbl_8040AE74]->unk14 = (s16)(inst->unk10a % 32);
            lbl_8040AE78[lbl_8040AE74]->unk18 = t;
            AddChunkControlToStack(lbl_8040AE78[lbl_8040AE74], (void **)&lbl_8038E5D8[0][lbl_8040AE7C[0]]);
            lbl_8040AE74++;
        }
    }

    if (inst->cb != NULL) {
        inst->cb(inst, def, p);
    }
    inst->unk10a++;

    p->pos.x += inst->pos_off.x;
    p->pos.y += inst->pos_off.y;
    p->pos.z += inst->pos_off.z;
    p->vel.x += inst->vel_off.x;
    p->vel.y += inst->vel_off.y;
    p->vel.z += inst->vel_off.z;

    if (def->unk2a8 == 0) {
        fn_8006E3E0(def);
    }
    return p;
}

debparticle_s *fn_8005C6C8(debinst_s *inst, debdef_s *def, f32 time) {
    struct nuvec_s v;
    debparticle_s *p;
    s32 rot_y, rot_z;
    s32 step;
    f32 scale;
    s32 i;

    if (inst->unk10a >= inst->unk106) {
        inst->unk10a = 0;
    }
    if (def->unk2e == 7) {
        return NULL;
    }
    p = inst->chunks[inst->unk10a / 32]->particles;
    p += (s16)(inst->unk10a % 32);
    inst->unk10a++;
    p->time = time;
    inst->last_time = time;
    p->inv_life = 64.0f / def->life;

    rot_y = (s32)((2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk50 - def->unk50) + def->unk5c);
    rot_z = (s32)((2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk54 - def->unk54) + def->unk60);

    if (def->ramp_time != 0.0f && (lbl_804083BC - inst->start_time) < def->ramp_time) {
        v.y = def->unk58 * ((lbl_804083BC - inst->start_time) / def->ramp_time);
    } else {
        v.y = def->unk58;
    }

    step = 0x10000 / def->unk40a;
    scale = 1.0f - NuSinApprox((s32)(((f32)((rot_y + 0x10000) % step) / (f32)step) * 32768.0f));
    scale = (1.0f - def->unk414) * scale + def->unk414;
    v.z = 0.0f;
    v.x = 0.0f;
    v.y *= scale;
    NuVecRotateZ(&v, &v, rot_z);
    NuVecRotateY(&v, &v, rot_y);
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->pos.x = v.x;
    p->pos.y = v.y;
    p->pos.z = v.z;

    {
        f32 r = 2.0f * NuRandIntSeeded(&lbl_80408410) * def->unk4c - def->unk4c;
        v.z = 0.0f;
        v.y = r + def->unk48;
        v.x = 0.0f;
    }
    NuVecRotateZ(&v, &v, rot_z);
    NuVecRotateY(&v, &v, rot_y);
    NuVecMtxTransform(&v, &v, &inst->mtx);
    p->vel.x = v.x;
    p->vel.y = v.y;
    p->vel.z = v.z;

    if (inst->cb != NULL) {
        inst->cb(inst, def, p);
    }

    p->pos.x += inst->pos_off.x;
    p->pos.y += inst->pos_off.y;
    p->pos.z += inst->pos_off.z;
    p->vel.x += inst->vel_off.x;
    p->vel.y += inst->vel_off.y;
    p->vel.z += inst->vel_off.z;

    for (i = 0; i < def->repeat_count; i++) {
        debparticle_s *p2;
        if (inst->unk10a >= inst->unk106) {
            inst->unk10a = 0;
        }
        p2 = inst->chunks[inst->unk10a / 32]->particles;
        p2 += (s16)(inst->unk10a % 32);
        inst->unk10a++;
        *p2 = *p;
        p2->time += (f32)(i + 1) * def->repeat_dt;
    }

    if (def->unk2a8 == 0) {
        fn_8006E3E0(def);
    }
    return p;
}

/* Retail .rodata 0x80195548..0x801955B8 (stripped/unmatched pool). */
static const u32 unk_80195548[28] = {
    0x2E2E2F67, 0x616D6561, 0x70692E6C, 0x65676F67, 0x632F6761, 0x6D656C69, 0x622F6E67, 0x635F6F62,
    0x6A2F2E2E, 0x2F646562, 0x7269732E, 0x63000000, 0x44656272, 0x69735472, 0x61736861, 0x626C6553,
    0x65747570, 0x202D2074, 0x72617368, 0x20627566, 0x66657220, 0x69732074, 0x6F6F2073, 0x6D616C6C,
    0x20627920, 0x25642062, 0x79746573, 0,
};

void DebrisTrashableSetup(deb_variptr_u *arg0, deb_variptr_u *arg1, s32 arg2) {
    s32 size;
    s32 i;
    s32 rem;
    u32 cur;
    u32 end = arg1->intaddr;

    lbl_804083CC = arg2;
    memset(lbl_8040AE84, 0, (arg2 + lbl_804083D0) * 2 * sizeof(debriscmd_s));
    memset(lbl_8040AE78, 0, (lbl_804083CC + lbl_804083D0) * 2 * sizeof(debriscmd_s *));
    memset(lbl_8040AE88, 0, lbl_804083CC * sizeof(void *));
    memset(lbl_8040AE8C, 0, lbl_804083D0 * sizeof(void *));
    memset(lbl_8040AE90, 0, (lbl_804083CC + lbl_804083D0) * sizeof(debristrash2_s));

    arg0->intaddr = (arg0->intaddr + 0xF) & ~0xF;
    cur = arg0->intaddr;
    rem = lbl_804083CC * 0x430;
    for (i = 0; i < lbl_804083CC; i++) {
        size = rem;
        lbl_8040AE88[i] = fn_80039E78((void *)cur, &size);
        cur += size;
        rem -= size;
    }

    rem = lbl_804083D0 * 0x1B0;
    for (i = 0; i < lbl_804083D0; i++) {
        size = rem;
        lbl_8040AE8C[i] = fn_80039FAC((void *)cur, &size);
        cur += size;
        rem -= size;
    }

    lbl_8040AE98 = 0;
    lbl_8040AE94 = 0;
    for (i = 0; i < lbl_804083F8; i++) {
        lbl_804083EC[i] = fn_8003A134((void *)cur, &size);
        cur += size;
    }

    arg0->intaddr = cur;
    if (cur > end) {
        NuErrorProlog(lbl_80195548, 0x9D0)(lbl_80195578, arg0->intaddr - end);
    }

    for (i = 0; i < 32; i++) {
        lbl_8038E5D8[0][i] = NULL;
        lbl_8038E5D8[1][i] = NULL;
    }
    lbl_8040AE7C[0] = 0;
    lbl_8040AE7C[1] = 0;

    for (i = 0; i < (lbl_804083CC + lbl_804083D0) * 2; i++) {
        lbl_8040AE78[i] = &lbl_8040AE84[i];
    }
    lbl_8040AE74 = 0;

    for (i = 0; i < lbl_804083CC + lbl_804083D0; i++) {
        lbl_8040AE90[i].obj = NULL;
        lbl_8040AE90[i].owner = NULL;
        lbl_8040AE90[i].state = 0;
        lbl_8040AE90[i].prev = NULL;
        lbl_8040AE90[i].next = NULL;
    }

    for (i = 4; i >= 0; i--) {
        lbl_8038E6D8[i] = NULL;
    }
}

extern int debris_emitter_stack_index asm("lbl_8040AEB0");
extern debkeydatatype *debris_emitter_stack[] asm("lbl_8038E714");
extern debkeydatatype *debkeydata asm("lbl_80408404");
extern int maxdebkeys asm("lbl_804083F0");
extern short *freedebkeys asm("lbl_804083E0");
extern void DebrisTrashableSetup_(variptr_t *heap, variptr_t end, int count) asm("DebrisTrashableSetup");
extern int freeDmaDebType asm("lbl_8040AEAC");
extern debinftype *effecttypes asm("lbl_80408400");
extern int EDPP_MAX_TYPES asm("lbl_804083F4");
extern debinftype **debtab asm("lbl_804083FC");
extern NUMTL *DebMat[9] asm("lbl_8038E6EC");
extern void NuMtlUpdate(NUMTL *mtl) asm("fn_80024CD4");
extern NUMTL *NuMtlCreateEx(int count, int plane) asm("fn_80024C40");
extern NUMTL *CreateAlphaBlendTexture(variptr_t *buff, variptr_t end, char *filename, int uvmode, int alpha,
    int sort_pri, int zmode) asm("fn_80040A88");
extern int numspherecolldata asm("lbl_8040AEA8");
extern int numtoruscolldata asm("lbl_8040AEA4");
extern int edpp_types_used asm("lbl_804085D8");
extern debinftype nulleffecttype asm("lbl_801BAFC0");
extern DEBRIS_COLLIDE *toruscolldata asm("lbl_8040AEA0");
extern DEBRIS_COLLIDE *spherecolldata asm("lbl_8040AE9C");
extern int max_dma_types asm("lbl_804083F8");
extern PartHeader **DmaDebTypes asm("lbl_804083EC");
extern int debrischunksglass asm("lbl_804083D0");
extern int debrischunks asm("lbl_804083CC");
extern PARTICLE_CHUNK_TO_RENDER_TYPE *ParticleChunkToRender asm("lbl_8040AE90");
extern uv1debdata **freedebchunksglass asm("lbl_8040AE8C");
extern uv1debdata **freedebchunks asm("lbl_8040AE88");
extern DebChunkControl **freechunkcontrols asm("lbl_8040AE78");
extern DebChunkControl *debris_chunk_controls asm("lbl_8040AE84");
extern int Debris_Init asm("lbl_804083D8");
extern NUMTL *NuMtlCreate(int count) asm("fn_80024C18");

static inline NUMTL *CreateCopyMat(NUMTL *other, int uvmode, int alpha, int zmode, int filter) {
    NUMTL *mtl;

    if (!other) {
        return 0;
    }
    mtl = NuMtlCreate(1);
    mtl->diffuse.r = 1.0f;
    mtl->diffuse.g = 1.0f;
    mtl->diffuse.b = 1.0f;
    mtl->attrib.cull = PS2_CULLMODE_CCW;
    mtl->attrib.zmode = zmode;
    mtl->attrib.filter = filter;
    mtl->alpha = MTL_OPAQUE;
    mtl->attrib.alpha = alpha;
    if (uvmode) {
        mtl->attrib.uvmode = 1;
    }
    mtl->attrib.utc = MTL_CLAMP;
    mtl->attrib.vtc = MTL_CLAMP;
    mtl->tid = other->tid;
    mtl->sort_pri = other->sort_pri;
    mtl->attrib.afail = MTL_FAIL_FRAME;
    NuMtlUpdate(mtl);
    return mtl;
}

void DebrisSetup2(variptr_t *heap, variptr_t heap_end, variptr_t *trash, variptr_t end, char *name, int count,
    int instances, int kinds) {
    int i;
    int j;

    debrischunks = count;
    maxdebkeys = instances;
    EDPP_MAX_TYPES = kinds;
    Debris_Init = 1;
    if (!trash) {
        trash = heap;
    }

    debris_chunk_controls = (DebChunkControl *)heap->bytes;
    heap->bytes += (debrischunks + debrischunksglass) * 2 * sizeof(DebChunkControl);
    freechunkcontrols = (DebChunkControl **)heap->bytes;
    heap->bytes += (debrischunks + debrischunksglass) * 2 * sizeof(DebChunkControl *);
    freedebchunks = (uv1debdata **)heap->bytes;
    heap->bytes += debrischunks * sizeof(uv1debdata *);
    freedebchunksglass = (uv1debdata **)heap->bytes;
    heap->bytes += debrischunksglass * sizeof(uv1debdata *);
    ParticleChunkToRender = (PARTICLE_CHUNK_TO_RENDER_TYPE *)heap->bytes;
    heap->bytes += (debrischunks + debrischunksglass) * sizeof(PARTICLE_CHUNK_TO_RENDER_TYPE);
    debkeydata = (debkeydatatype *)heap->bytes;
    heap->bytes += maxdebkeys * sizeof(debkeydatatype);
    freedebkeys = (short *)heap->bytes;
    heap->bytes += maxdebkeys * sizeof(short);
    effecttypes = (debinftype *)heap->bytes;
    heap->bytes += EDPP_MAX_TYPES * sizeof(debinftype);
    debtab = (debinftype **)heap->bytes;
    heap->bytes += EDPP_MAX_TYPES * sizeof(debinftype *);
    DmaDebTypes = (PartHeader **)heap->bytes;
    heap->bytes += max_dma_types * sizeof(PartHeader *);
    spherecolldata = (DEBRIS_COLLIDE *)heap->bytes;
    heap->bytes += maxdebkeys * sizeof(DEBRIS_COLLIDE);
    toruscolldata = (DEBRIS_COLLIDE *)heap->bytes;
    heap->bytes += maxdebkeys * sizeof(DEBRIS_COLLIDE);
    memset(freedebkeys, 0, maxdebkeys * sizeof(short));
    memset(debkeydata, 0, maxdebkeys * sizeof(debkeydatatype));
    memset(effecttypes, 0, EDPP_MAX_TYPES * sizeof(debinftype));
    memset(debtab, 0, EDPP_MAX_TYPES * sizeof(debinftype *));

    for (i = 0; i < maxdebkeys; i++) {
        spherecolldata[i].key = i;
        spherecolldata[i].damage_flags = DEBRIS_DAMAGE_GOOD | DEBRIS_DAMAGE_EVIL;
        toruscolldata[i].key = i;
        toruscolldata[i].damage_flags = DEBRIS_DAMAGE_GOOD | DEBRIS_DAMAGE_EVIL;
    }

    effecttypes[0] = nulleffecttype;
    debtab[0] = &effecttypes[0];
    edpp_types_used = 1;
    numtoruscolldata = numspherecolldata = maxdebkeys;

    DebMat[DEBMAT_ADDITIVE] = CreateAlphaBlendTexture(heap, heap_end, name, 1, MTL_ALPHA_ADD, 0x100, PS2_ZMODE_CMPUPD);
    DebMat[DEBMAT_ADDITIVE]->attrib.zmode = PS2_ZMODE_CMP;
    DebMat[DEBMAT_ADDITIVE]->attrib.atst = MTL_TEST_ALWAYS;
    NuMtlUpdate(DebMat[DEBMAT_ADDITIVE]);
    DebMat[1] = CreateCopyMat(DebMat[DEBMAT_ADDITIVE], 0, MTL_ALPHA_NONE, PS2_ZMODE_DISABLED, MTL_FILTER_NEAREST);
    DebMat[DEBMAT_MODULATIVE] = CreateCopyMat(DebMat[DEBMAT_ADDITIVE], 1, MTL_ALPHA_BLEND, PS2_ZMODE_CMP,
        MTL_FILTER_LINEAR);
    DebMat[DEBMAT_SUBTRACTIVE] = CreateCopyMat(DebMat[DEBMAT_ADDITIVE], 1, MTL_ALPHA_SUB, PS2_ZMODE_CMP,
        MTL_FILTER_LINEAR);
    DebMat[DEBMAT_FOOTPRINT] = CreateCopyMat(DebMat[DEBMAT_ADDITIVE], 0, MTL_ALPHA_BLEND, PS2_ZMODE_CMP,
        MTL_FILTER_LINEAR);
    DebMat[5] = CreateCopyMat(DebMat[DEBMAT_ADDITIVE], 0, MTL_ALPHA_ADD, PS2_ZMODE_CMP, MTL_FILTER_LINEAR);
    DebMat[6] = CreateCopyMat(DebMat[DEBMAT_ADDITIVE], 0, MTL_ALPHA_NONE, PS2_ZMODE_CMPUPD, MTL_FILTER_LINEAR);
    DebMat[DEBMAT_GLASS] = NuMtlCreateEx(1, 1);
    DebMat[DEBMAT_GLASS]->diffuse.r = 1.0f;
    DebMat[DEBMAT_GLASS]->diffuse.g = 1.0f;
    DebMat[DEBMAT_GLASS]->diffuse.b = 1.0f;
    DebMat[DEBMAT_GLASS]->attrib.cull = PS2_CULLMODE_CCW;
    DebMat[DEBMAT_GLASS]->attrib.zmode = PS2_ZMODE_CMP;
    DebMat[DEBMAT_GLASS]->attrib.filter = MTL_FILTER_NEAREST;
    DebMat[DEBMAT_GLASS]->attrib.lighting = MTL_UNLIT;
    DebMat[DEBMAT_GLASS]->attrib.colour = 1;
    DebMat[DEBMAT_GLASS]->attrib.utc = MTL_CLAMP;
    DebMat[DEBMAT_GLASS]->attrib.vtc = MTL_CLAMP;
    DebMat[DEBMAT_GLASS]->alpha = MTL_OPAQUE;
    DebMat[DEBMAT_GLASS]->attrib.alpha = MTL_ALPHA_BLEND;
    DebMat[DEBMAT_GLASS]->attrib.afail = MTL_FAIL_FRAME;
    DebMat[DEBMAT_GLASS]->tid = -1;
    DebMat[DEBMAT_GLASS]->sort_pri = 0x80;
    DebMat[DEBMAT_GLASS]->fx1 = 0.25f;
    DebMat[DEBMAT_GLASS]->fxid = NU_MTL_FX_GLASS_COPY;
    NuMtlUpdate(DebMat[DEBMAT_GLASS]);
    DebMat[8] = CreateCopyMat(DebMat[DEBMAT_ADDITIVE], 0, MTL_ALPHA_SCALE_DST, PS2_ZMODE_CMPUPD, MTL_FILTER_LINEAR);

    for (i = 0; debtab[i]; i++) {
        if (debtab[i]->rate == 0) {
            debtab[i]->rate = 1;
        }
        debtab[i]->uvanim = debtab[i]->uw * 60 / debtab[i]->rate;

        *(int *)&debtab[i]->uvanim = (*(int *)&debtab[i]->uvanim & 0xFFFFF800) + (debtab[i]->uw * (debtab[i]->frames -
        1) & 0x3FF);
        debtab[i]->alpslot[0].value /= debtab[i]->etime;
        debtab[i]->u1 += DEBRIS_UV_BASE;
        debtab[i]->u2 += DEBRIS_UV_BASE;
        debtab[i]->v1 += DEBRIS_UV_BASE;
        debtab[i]->v2 += DEBRIS_UV_BASE;
    }
    for (i = 0; i < EDPP_MAX_TYPES; i++) {
        effecttypes[i].DmaDebTypePointer = 0;
    }
    freeDmaDebType = 0;
    DebrisTrashableSetup_(trash, end, count);

    for (j = 0; j < maxdebkeys; j++) {
        freedebkeys[j] = j;
    }
    for (j = 0; j < maxdebkeys; j++) {
        debkeydata[j].active = 0;
        debkeydata[j].pointer = 0;
        debkeydata[j].rotory = 0;
        debkeydata[j].rotorz = 0;
        debkeydata[j].instances = 0;
        debkeydata[j].type = 0;
    }
    for (j = 0; j < DEBRIS_CONTROL_FRAMES; j++) {
        debris_emitter_stack[j] = 0;
    }
    debris_emitter_stack_index = 0;
}

void SortDebrisRenderStack(void) {
    debrisnode_s *null_next;
    debrisnode_s *found = NULL;
    s32 start = lbl_80408414;
    debrisnode_s *node;
    debrisnode_s **head;
    debrisnode_s *cur;
    debrisnode_s *next;

    while (lbl_8038E6D8[lbl_80408414] == NULL) {
        lbl_80408414++;
        if (lbl_80408414 > 4) {
            lbl_80408414 = 0;
        }
        if (lbl_80408414 == start) {
            break;
        }
    }
    if (lbl_8038E6D8[lbl_80408414] == NULL) {
        return;
    }

    null_next = NULL;
    node = lbl_8038E6D8[lbl_80408414];
    while (node != NULL && node->next != NULL) {
        if (node->unk60 < node->next->unk60) {
            found = node->next;
            break;
        }
        node = node->next;
    }
    if (found == NULL) {
        return;
    }

    head = &lbl_8038E6D8[lbl_80408414];
    if (*head == found) {
        next = found->next;
        *head = next;
        if (next != NULL) {
            next->prev = NULL;
        }
    } else if (found->prev != NULL) {
        found->prev->next = found->next;
        if (found->next != NULL) {
            found->next->prev = found->prev;
        }
    }
    found->prev = NULL;
    found->next = null_next;

    head = &lbl_8038E6D8[lbl_80408414];
    /* Keep the address expression for ProDG's indexed operand order. */
    if (*(&lbl_8038E6D8[lbl_80408414]) == NULL) {
        *(&lbl_8038E6D8[lbl_80408414]) = found;
        return;
    }
    cur = *head;
    next = cur->next;
    if (cur->unk60 < found->unk60) {
        found->next = cur;
        cur->prev = found;
        *head = found;
        return;
    }
    while (next != NULL && next->unk60 > found->unk60) {
        cur = next;
        next = next->next;
    }

    cur->next = found;
    found->prev = cur;
    if (next != NULL) {
        found->next = next;
        next->prev = found;
    }
}

void UpdateDebrisRenderStackPriority(void) {
    s32 start = lbl_80408418;
    debrisnode_s *node;
    while (lbl_8038E6D8[lbl_80408418] == NULL) {
        lbl_80408418++;
        if (lbl_80408418 > 4) {
            lbl_80408418 = 0;
        }
        if (lbl_80408418 == start) {
            break;
        }
    }
    if (lbl_8038E6D8[lbl_80408418] != NULL) {
        node = lbl_8038E6D8[lbl_80408414];
        while (node != NULL) {
            s8 *deb = node->deb;
            if (deb != NULL && *(u8 *)(deb + 0x278) != 0) {
                f32 v = *(f32 *)(deb + 0x2dc) * 500.0f + (f32)(s32)*(u16 *)(deb + 0x2e8);
                if (v > 65535.0f) {
                    v = 65535.0f;
                }
                node->unk60 = (s16)v;
            }
            node = node->next;
        }
    }
}

s16 DebAlloc(void) {
    s16 slot;
    s32 i;
    struct deb_slot_d9c0 *p;

    if (lbl_8040AEB4 >= lbl_804083F0) {
        return -1;
    }
    slot = lbl_804083E0[lbl_8040AEB4];
    lbl_8040AEB4++;
    for (i = 31; i >= 0; i--) {
        ((struct deb_slot_d9c0 *)lbl_80408404)[slot].unk00[i] = 0;
    }
    p = (struct deb_slot_d9c0 *)(slot * 0x2EC + lbl_80408404);
    p->unk100 = 0;
    p->unk10A = 0;
    p->unk106 = 0;
    p->unk10C = 0;
    p->unk10E = 0;
    p->unk108 = 0;
    p->unk272 = -1;
    p->unk27C = 0;
    p->unk274 = 1;
    ((struct deb_slot_d9c0 *)lbl_80408404)[slot].unk276 = 1;
    ((struct deb_slot_d9c0 *)lbl_80408404)[slot].unk277 = 1;
    return slot;
}

#define DEBRIS_FRAME_RATE 60.0f
#define DEBRIS_ETIME_UNUSED 32768.0f

extern void LinkDmaParticalSets(uv1debdata **sets, int count) asm("fn_8003A0E0");
extern PARTICLE_CHUNK_TO_RENDER_TYPE *ParticleChunkRenderStack[DEBRIS_RENDER_STACKS] asm("lbl_8038E6D8");
extern int freechunkcontrolsptr asm("lbl_8040AE74");
extern int debris_chunk_control_stack_index[2] asm("lbl_8040AE7C");
extern DebChunkControl *debris_chunk_control_stack[2][32] asm("lbl_8038E5D8");
extern void AddChunkControlToStack_(DebChunkControl *chunk, DebChunkControl **list) asm("AddChunkControlToStack");
extern int freedebchkptr asm("lbl_8040AE98");
extern int freedebchkptrg asm("lbl_8040AE94");

static inline void AddChunkToRenderStack(PARTICLE_CHUNK_TO_RENDER_TYPE *entry, PARTICLE_CHUNK_TO_RENDER_TYPE **list) {
    PARTICLE_CHUNK_TO_RENDER_TYPE *other;
    PARTICLE_CHUNK_TO_RENDER_TYPE *next;

    entry->next = 0;
    entry->prev = 0;
    if (!*list) {
        *list = entry;
    } else {
        other = *list;
        next = other->next;
        if (other->priority < entry->priority) {
            entry->next = other;
            other->prev = entry;
            *list = entry;
        } else {
            while (next && next->priority > entry->priority) {
                other = next;
                next = next->next;
            }
            other->next = entry;
            entry->prev = other;
            if (next) {
                entry->next = next;
                next->prev = entry;
            }
        }
    }
}

void DebReAlloc2(debkeydatatype *instance) {
    debinftype *kind;
    int count;
    DebChunkControl *control;
    int lane;
    int i;
    int j;

    kind = debtab[instance->type];
    count = instance->reqcount - instance->count;
    if (count == 0) {
        return;
    }

    if (count > 0) {
        if (kind->mat == DEBMAT_GLASS) {
            if (count + freedebchkptrg >= debrischunksglass) {
                return;
            }
            for (i = 0; i < count; i++) {
                instance->chunk[i + instance->count] = freedebchunksglass[i + freedebchkptrg];
                for (j = 0; j < DEBRIS_GLASS_PIECES; j++) {
                    instance->chunk[i + instance->count]->debris[j].time = 0.0f;
                    instance->chunk[i + instance->count]->debris[j].etime = DEBRIS_ETIME_UNUSED;
                }
            }

            if (instance->count == 0) {
                for (i = 0; i < debrischunks + debrischunksglass; i++) {
                    if (!ParticleChunkToRender[i].chunk) {
                        ParticleChunkToRender[i].chunk = instance->chunk[0];
                        ParticleChunkToRender[i].debinfo = kind;
                        ParticleChunkToRender[i].debdata = instance;
                        ParticleChunkToRender[i].priority = instance->priority;
                        if (instance->rendered != 0) {
                            AddChunkToRenderStack(&ParticleChunkToRender[i], &ParticleChunkRenderStack[kind->drawflag]);
                        }
                        break;
                    }
                }
            }
            instance->count += count;
            if (instance->count == instance->reqcount) {
                instance->debcount = instance->reqdebcount;
            } else {
                instance->debcount += DEBRIS_GLASS_PIECES;
            }
            freedebchkptrg += count;
            LinkDmaParticalSets(instance->chunk, instance->count);
        } else {
            if (count + freedebchkptr >= debrischunks) {
                return;
            }
            for (i = 0; i < count; i++) {
                instance->chunk[i + instance->count] = freedebchunks[i + freedebchkptr];
                for (j = 0; j < DEBRIS_PIECES; j++) {
                    instance->chunk[i + instance->count]->debris[j].time = 0.0f;
                    instance->chunk[i + instance->count]->debris[j].etime = DEBRIS_ETIME_UNUSED;
                }
            }
            if (instance->count == 0) {
                for (i = 0; i < debrischunks + debrischunksglass; i++) {
                    if (!ParticleChunkToRender[i].chunk) {
                        ParticleChunkToRender[i].chunk = instance->chunk[0];
                        ParticleChunkToRender[i].debinfo = kind;
                        ParticleChunkToRender[i].debdata = instance;
                        ParticleChunkToRender[i].priority = instance->priority;
                        if (instance->rendered != 0) {
                            AddChunkToRenderStack(&ParticleChunkToRender[i], &ParticleChunkRenderStack[kind->drawflag]);
                        }
                        break;
                    }
                }
            }
            instance->count += count;
            if (instance->count == instance->reqcount) {
                instance->debcount = instance->reqdebcount;
            } else {
                instance->debcount += DEBRIS_PIECES;
            }
            freedebchkptr += count;
            LinkDmaParticalSets(instance->chunk, instance->count);
        }
    } else {

        if (freechunkcontrolsptr - count > (debrischunks + debrischunksglass) * 2) {
            return;
        }
        for (i = count; i < 0; i++) {
            freechunkcontrols[freechunkcontrolsptr]->chunk = instance->chunk[i + instance->count];
            freechunkcontrols[freechunkcontrolsptr]->frames = (debtab[instance->type]->etime +
                debtab[instance->type]->numghosts * debtab[instance->type]->ghosttime) * DEBRIS_FRAME_RATE;
            if (kind->mat == DEBMAT_GLASS) {
                freechunkcontrols[freechunkcontrolsptr]->type = CHUNK_STOP_DRAWING_GLASS;
            } else {
                freechunkcontrols[freechunkcontrolsptr]->type = CHUNK_STOP_DRAWING;
            }
            lane = kind->drawflag == DRAWFLAG_PANEL;
            control = freechunkcontrols[freechunkcontrolsptr];
            AddChunkControlToStack_(control,
                &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
            freechunkcontrolsptr++;
            LinkDmaParticalSets(&instance->chunk[i + instance->count], 1);

            if (i == -instance->count) {
                for (j = 0; j < debrischunks + debrischunksglass; j++) {
                    if (ParticleChunkToRender[j].chunk == instance->chunk[0]) {
                        ParticleChunkToRender[j].debinfo = debtab[instance->type];
                        ParticleChunkToRender[j].debdata = 0;
                        ParticleChunkToRender[j].rotmtx = instance->rotmtx;
                        ParticleChunkToRender[j].pos.x = instance->pos.x;
                        ParticleChunkToRender[j].pos.y = instance->pos.y;
                        ParticleChunkToRender[j].pos.z = instance->pos.z;
                        ParticleChunkToRender[j].priority = instance->priority;
                        break;
                    }
                }
            } else {
                for (j = 0; j < debrischunks + debrischunksglass; j++) {
                    if (!ParticleChunkToRender[j].chunk) {
                        ParticleChunkToRender[j].chunk = instance->chunk[i + instance->count];
                        ParticleChunkToRender[j].debinfo = debtab[instance->type];
                        ParticleChunkToRender[j].debdata = 0;
                        ParticleChunkToRender[j].rotmtx = instance->rotmtx;
                        ParticleChunkToRender[j].pos.x = instance->pos.x;
                        ParticleChunkToRender[j].pos.y = instance->pos.y;
                        ParticleChunkToRender[j].pos.z = instance->pos.z;
                        ParticleChunkToRender[j].priority = instance->priority;
                        if (instance->rendered != 0) {
                            AddChunkToRenderStack(&ParticleChunkToRender[j],
                                &ParticleChunkRenderStack[debtab[instance->type]->drawflag]);
                        }
                        break;
                    }
                }
            }
            instance->chunk[i + instance->count] = 0;
        }
        instance->count = instance->reqcount;
        instance->debcount = instance->reqdebcount;
        if (instance->debcount != 0) {
            LinkDmaParticalSets(instance->chunk, instance->count);
        }
    }
}

void DebFreeChunksInstantly(s32 *arg0) {
    debris_e80c_s *d = (debris_e80c_s *)((*arg0) * 0x2ec + lbl_80408404);
    s16 type = d->type;
    if (type != 0) {
        s8 *def = ((s8 **)lbl_804083FC)[type];
        if (d->count != 0) {
            s32 i;
            s32 total;
            for (i = 0; i < ((debris_e80c_s *)lbl_80408404)[*arg0].count; i++) {
                s32 q, slot;
                debriscmd_s *cmd;
                s32 qidx, bidx;
                void *obj = ((debris_e80c_s *)((*arg0) * 0x2ec + lbl_80408404))->objs[i];

                for (q = 0; q < 2; q++) {
                    for (slot = 0; slot < 32; slot++) {
                        debriscmd_s *cur = lbl_8038E5D8[q][slot];
                        while (cur != NULL) {
                            debriscmd_s *nxt = cur->next;
                            if (cur->obj == obj) {
                                cmd_unlink(&lbl_8038E5D8[q][slot], cur);
                                lbl_8040AE78[--lbl_8040AE74] = cur;
                                cur->obj = NULL;
                            }
                            cur = nxt;
                        }
                    }
                }

                lbl_8040AE78[lbl_8040AE74]->obj = ((debris_e80c_s *)lbl_80408404)[*arg0].objs[i];
                lbl_8040AE78[lbl_8040AE74]->unk04 = 0;
                if (*(u8 *)(def + 0x2e) == 7) {
                    lbl_8040AE78[lbl_8040AE74]->unk08 = 9;
                } else {
                    lbl_8040AE78[lbl_8040AE74]->unk08 = 2;
                }
                lbl_8040AE78[lbl_8040AE74]->unk0c = 0;

                cmd = lbl_8040AE78[lbl_8040AE74];
                qidx = (*(u8 *)(def + 0x2ed) == 4);
                bidx = (lbl_8040AE7C[qidx] + 4) & 31;
                cmd_append(&lbl_8038E5D8[qidx][bidx], cmd);
                lbl_8040AE74++;
            }

            total = lbl_804083CC + lbl_804083D0;
            {
                s32 j;
                for (j = 0; j < total; j++) {
                    debristrash2_s *tr = &lbl_8040AE90[j];
                    if (tr->obj == ((debris_e80c_s *)lbl_80408404)[*arg0].objs[0]) {
                        if (((debris_e80c_s *)lbl_80408404)[*arg0].unk276 != 0) {
                            s32 list_idx = *(s8 *)(def + 0x2ed);
                            if ((debristrash2_s *)lbl_8038E6D8[list_idx] == tr) {
                                debristrash2_s *nxt = tr->next;
                                lbl_8038E6D8[list_idx] = (debrisnode_s *)nxt;
                                if (nxt != NULL) {
                                    nxt->prev = NULL;
                                }
                            } else if (tr->prev != NULL) {
                                tr->prev->next = tr->next;
                                if (tr->next != NULL) {
                                    tr->next->prev = tr->prev;
                                }
                            }
                            tr->prev = NULL;
                            tr->next = NULL;
                        }
                        tr->obj = NULL;
                        tr->owner = NULL;
                    }
                }
            }

            for (i = 0; i < ((debris_e80c_s *)lbl_80408404)[*arg0].count; i++) {
                ((debris_e80c_s *)lbl_80408404)[*arg0].objs[i] = NULL;
            }
            {
                debris_e80c_s *d2 = (debris_e80c_s *)((*arg0) * 0x2ec + lbl_80408404);
                d2->unk106 = 0;
                d2->count = 0;
            }
        }
    }
}

s32 DebFreeInstantly(s32 *arg0) {
    s32 i;
    s16 type;
    if (*arg0 != -1) {
        for (i = lbl_8040AEB4; i < lbl_804083F0; i++) {
            if (lbl_804083E0[i] == *arg0) {
                *arg0 = -1;
                return;
            }
        }
        type = *(s16 *)((s8 *)lbl_80408404 + (*arg0) * 0x2ec + 0x102);
        if (type != 0) {
            debrisinfo_s *info = ((debrisinfo_s **)lbl_804083FC)[type];
            void **p;
            DebFreeChunksInstantly(arg0);
            p = FindDebrisEffectStack(lbl_80408404 + (*arg0) * 0x2ec);
            if (p != NULL) {
                RemoveDebrisEffectFromStack((void *)(lbl_80408404 + (*arg0) * 0x2ec), p);
            }
            for (i = 0; i < 8; i++) {
                if (info->unk3c8[i] == *arg0) {
                    info->unk3c8[i] = -1;
                }
            }
            ((debris_eb80_s *)lbl_80408404)[*arg0].unk102 = 0;
            lbl_8040AEB4--;
            lbl_804083E0[lbl_8040AEB4] = *arg0;
            *arg0 = -1;
        }
    }
}

void DebFreeOrphansInstantly(void *arg0) {
    s32 i;
    for (i = 0; i < lbl_804083CC + lbl_804083D0; i++) {
        if (lbl_8040AE90[i].state == 0 && lbl_8040AE90[i].owner == arg0) {
            s32 q, slot;
            debriscmd_s *cmd;
            s32 qidx, bidx;
            debristrash2_s *tr;
            s32 list_idx;
            void *obj = lbl_8040AE90[i].obj;

            for (q = 0; q < 2; q++) {
                for (slot = 0; slot < 32; slot++) {
                    debriscmd_s *cur = lbl_8038E5D8[q][slot];
                    while (cur != NULL) {
                        debriscmd_s *nxt = cur->next;
                        if (cur->obj == obj) {
                            cmd_unlink(&lbl_8038E5D8[q][slot], cur);
                            lbl_8040AE78[--lbl_8040AE74] = cur;
                            cur->obj = NULL;
                        }
                        cur = nxt;
                    }
                }
            }

            lbl_8040AE78[lbl_8040AE74]->obj = lbl_8040AE90[i].obj;
            lbl_8040AE78[lbl_8040AE74]->unk04 = 0;
            if (*(u8 *)((s8 *)arg0 + 0x2e) == 7) {
                lbl_8040AE78[lbl_8040AE74]->unk08 = 9;
            } else {
                lbl_8040AE78[lbl_8040AE74]->unk08 = 2;
            }
            lbl_8040AE78[lbl_8040AE74]->unk0c = 0;

            cmd = lbl_8040AE78[lbl_8040AE74];
            qidx = (*(u8 *)((s8 *)arg0 + 0x2ed) == 4);
            bidx = (lbl_8040AE7C[qidx] + 4) & 31;
            cmd_append(&lbl_8038E5D8[qidx][bidx], cmd);
            lbl_8040AE74++;

            tr = (debristrash2_s *)(i * 0x64 + (u32)lbl_8040AE90);
            list_idx = *(s8 *)((s8 *)arg0 + 0x2ed);
            if ((debristrash2_s *)lbl_8038E6D8[list_idx] == tr) {
                debristrash2_s *nxt = tr->next;
                lbl_8038E6D8[list_idx] = (debrisnode_s *)nxt;
                if (nxt != NULL) {
                    nxt->prev = NULL;
                }
            } else if (tr->prev != NULL) {
                tr->prev->next = tr->next;
                if (tr->next != NULL) {
                    tr->next->prev = tr->prev;
                }
            }
            tr->prev = NULL;
            tr->next = NULL;
            lbl_8040AE90[i].obj = NULL;
            lbl_8040AE90[i].owner = NULL;
        }
    }
}

typedef struct debris_e2ec_s {
    void *objs[32];
    struct numtx_s mat80;
    u8 padC0[0x40];
    s16 unk100;
    s16 unk102;
    u8 pad104[0x0C];
    struct nuvec_s vec110;
    u8 pad11C[0x1D0];
} debris_e2ec_s;

typedef struct debrisinfo_e2ec_s {
    u8 pad00[0x2E];
    s8 unk2e;
    u8 pad2f[0x75];
    f32 unkA4;
    u8 padA8[0x245];
    u8 unk2ed;
    u8 pad2ee[0xDA];
    s16 unk3c8[8];
    u8 pad3d8[0x30];
    s16 unk408;
    u8 pad40a[2];
    f32 unk40c;
} debrisinfo_e2ec_s;

typedef struct debristrash_e2ec_s {
    void *obj;
    void *owner;
    s32 state;
    struct numtx_s mat0c;
    struct nuvec_s vec4c;
    struct debristrash_e2ec_s *prev;
    struct debristrash_e2ec_s *next;
    u8 pad60[4];
} debristrash_e2ec_s;

void DebFree(s32 *arg0) {
    s32 i;
    s16 type;
    if (*arg0 != -1) {
        for (i = lbl_8040AEB4; i < lbl_804083F0; i++) {
            if (lbl_804083E0[i] == *arg0) {
                *arg0 = -1;
                return;
            }
        }
        type = ((debris_e2ec_s *)lbl_80408404)[*arg0].unk102;
        if (type != 0) {
            debrisinfo_e2ec_s *info = ((debrisinfo_e2ec_s **)lbl_804083FC)[type];
            void **p;
            if (((debris_e2ec_s *)lbl_80408404)[*arg0].unk100 != 0) {
                for (i = 0; i < ((debris_e2ec_s *)lbl_80408404)[*arg0].unk100; i++) {
                    s32 q, slot;
                    debriscmd_s *cmd;
                    s32 qidx;
                    debrisinfo_e2ec_s *info2;
                    void *obj = ((debris_e2ec_s *)lbl_80408404)[*arg0].objs[i];
                    for (q = 0; q < 2; q++) {
                        for (slot = 0; slot < 32; slot++) {
                            debriscmd_s *cur = lbl_8038E5D8[q][slot];
                            while (cur != NULL) {
                                debriscmd_s *nxt = cur->next;
                                if (cur->obj == obj) {
                                    cmd_unlink(&lbl_8038E5D8[q][slot], cur);
                                    lbl_8040AE78[--lbl_8040AE74] = cur;
                                    cur->obj = NULL;
                                }
                                cur = nxt;
                            }
                        }
                    }
                    lbl_8040AE78[lbl_8040AE74]->obj = ((debris_e2ec_s *)lbl_80408404)[*arg0].objs[i];
                    info2 = ((debrisinfo_e2ec_s **)lbl_804083FC)[((debris_e2ec_s *)lbl_80408404)[*arg0].unk102];
                    lbl_8040AE78[lbl_8040AE74]->unk04 = (s32)((info2->unk408 * info2->unk40c + info2->unkA4) * 60.0f);
                    if (info->unk2e == 7) {
                        lbl_8040AE78[lbl_8040AE74]->unk08 = 7;
                    } else {
                        lbl_8040AE78[lbl_8040AE74]->unk08 = 0;
                    }
                    lbl_8040AE78[lbl_8040AE74]->unk0c = 0;
                    cmd = lbl_8040AE78[lbl_8040AE74];
                    qidx = (info->unk2ed == 4);
                    cmd_append(&lbl_8038E5D8[qidx][lbl_8040AE7C[qidx]], cmd);
                    lbl_8040AE74++;
                }
                for (i = 0; i < lbl_804083CC + lbl_804083D0; i++) {
                    debristrash_e2ec_s *tr = &((debristrash_e2ec_s *)lbl_8040AE90)[i];
                    if (tr->obj == ((debris_e2ec_s *)lbl_80408404)[*arg0].objs[0]) {
                        tr->state = 0;
                        tr->owner = info;
                        tr->mat0c = ((debris_e2ec_s *)lbl_80408404)[*arg0].mat80;
                        tr->vec4c.x = ((debris_e2ec_s *)lbl_80408404)[*arg0].vec110.x;
                        tr->vec4c.y = ((debris_e2ec_s *)lbl_80408404)[*arg0].vec110.y;
                        tr->vec4c.z = ((debris_e2ec_s *)lbl_80408404)[*arg0].vec110.z;
                        break;
                    }
                }
            }
            p = FindDebrisEffectStack(lbl_80408404 + (*arg0) * 0x2ec);
            if (p != NULL) {
                RemoveDebrisEffectFromStack((void *)(lbl_80408404 + (*arg0) * 0x2ec), p);
            }
            for (i = 0; i < 8; i++) {
                if (info->unk3c8[i] == *arg0) {
                    info->unk3c8[i] = -1;
                }
            }
            for (i = 0; i < ((debris_e2ec_s *)lbl_80408404)[*arg0].unk100; i++) {
                ((debris_e2ec_s *)lbl_80408404)[*arg0].objs[i] = NULL;
            }
            ((debris_e2ec_s *)lbl_80408404)[*arg0].unk100 = 0;
            ((debris_e2ec_s *)lbl_80408404)[*arg0].unk102 = 0;
            lbl_8040AEB4--;
            lbl_804083E0[lbl_8040AEB4] = *arg0;
            *arg0 = -1;
        }
    }
}

void fn_8005EF6C(s32 arg0, f32 farg0) {
    debris_ef6c_s *deb = (debris_ef6c_s *)arg0;
    s32 frames = (s32)(farg0 * 60.0f);
    if (deb != NULL) {
        debrisdef_ef6c_s *def = ((debrisdef_ef6c_s **)lbl_804083FC)[deb->unk102];
        f32 t;
        if (def->unk2ed == 4) {
            t = lbl_804083C0;
        } else {
            t = lbl_804083BC;
        }
        if (def->unk20 != 0.0f || def->unk28 != 0.0f) {
            deb->unk160 = t;
        } else {
            f32 period = def->unk1c + def->unk24;
            f32 base = period * (f32)(s32)(t / period);
            if (def->unk2c == 7 && def->unk24 == 0.0f) {
                deb->unk150 = (s16)((f32)frames * def->unk50);
                deb->unk152 = (s16)((f32)frames * def->unk54);
                deb->unk160 = base + period;
            } else {
                deb->unk160 = base + farg0 + period;
            }
            while (deb->unk160 > t) {
                deb->unk160 -= period;
            }
        }
        deb->unk164 = NuRandIntSeeded(&lbl_80408410) * def->unk20 + (deb->unk160 + def->unk1c);
        deb->unk15c = -10.0f;
    }
}

s32 AddFiniteShotDebrisEffect2(void *arg0, s32 arg1, void *arg2, void *arg3, void *arg4, s32 arg5) {
    s32 *handle = (s32 *)arg0;
    f32 *pos = (f32 *)arg2;
    f32 *v3 = (f32 *)arg3;
    f32 *v4 = (f32 *)arg4;
    AddDebrisEffect(handle, arg1, pos[0], pos[1], pos[2]);
    if (*handle != -1) {
        f32 diff;
        ((debris_f114_s *)lbl_80408404)[*handle].unk154 = arg5;
        ((debris_f114_s *)lbl_80408404)[*handle].unk158 = 0;
        diff = ((debris_f114_s *)lbl_80408404)[*handle].unk160 - lbl_804083BC;
        ((debris_f114_s *)lbl_80408404)[*handle].unk160 -= diff;
        ((debris_f114_s *)lbl_80408404)[*handle].unk164 -= diff;
        ((debris_f114_s *)lbl_80408404)[*handle].unk2e4 = ((debris_f114_s *)lbl_80408404)[*handle].unk2e0;
        ((debris_f114_s *)lbl_80408404)[*handle].unk104 = 1;
        if (v3 != NULL) {
            f32 x = v3[0];
            f32 y = v3[1];
            f32 z = v3[2];
            s32 idx = *handle;
            if (idx != -1) {
                ((debris_f114_s *)lbl_80408404)[idx].unk134 = x;
                ((debris_f114_s *)lbl_80408404)[idx].unk138 = y;
                ((debris_f114_s *)lbl_80408404)[idx].unk13c = z;
            }
        }
        if (v4 != NULL) {
            f32 x = v4[0];
            f32 y = v4[1];
            f32 z = v4[2];
            s32 idx = *handle;
            if (idx != -1) {
                ((debris_f114_s *)lbl_80408404)[idx].unk128 = x;
                ((debris_f114_s *)lbl_80408404)[idx].unk12c = y;
                ((debris_f114_s *)lbl_80408404)[idx].unk130 = z;
            }
            return idx;
        }
    }
}

#define DEBRIS_MAX_CATCH_UP 100

extern DEBRIS_CODE_FN gencodetab[] asm("lbl_801BB40C");
extern DEBRIS_GEN_FN gensorttab[] asm("lbl_801BB3D8");
extern int DebAlloc_(void) asm("DebAlloc");
extern int freedebkeyptr asm("lbl_8040AEB4");
extern float CameraEmitterDistance_(NUVEC *pos) asm("CameraEmitterDistance");
extern float globaltime asm("lbl_804083BC");
extern float panelglobaltime asm("lbl_804083C0");
extern NUMTX numtx_identity asm("lbl_801B0F08");
extern int render_debris_enabled asm("lbl_804083B8");

static inline void AddChunkControlToStack_inline(DebChunkControl *chunk, DebChunkControl **list) {
    while (*list) {
        list = &(*list)->next;
    }
    *list = chunk;
    chunk->next = 0;
}

static inline void UnlinkChunkControl(DebChunkControl *chunk, DebChunkControl **list) {
    while (*list) {
        if (*list == chunk) {
            *list = chunk->next;
            break;
        }
        list = &(*list)->next;
    }
    chunk->next = 0;
}

static inline void DebrisProcessSpheres(uv1deb *start, float time, debinftype *kind, debkeydatatype *instance,
    int follow) {
    if (time >= instance->sphere_time) {
        if (instance->sphere_next_emit > 0) {
            instance->sphere_next_emit--;
        } else {
            instance->spheres[instance->sphere_next].t = time;
            instance->spheres[instance->sphere_next].pos.x = start->pos.x + instance->pos.x;
            instance->spheres[instance->sphere_next].pos.y = start->pos.y + instance->pos.y;
            instance->spheres[instance->sphere_next].pos.z = start->pos.z + instance->pos.z;
            instance->spheres[instance->sphere_next].vel = start->vel;
            instance->sphere_next++;
            if (instance->sphere_next >= kind->numspheres) {
                instance->sphere_next = 0;
            }
            if (follow) {
                instance->sphere_next_emit = instance->sphere_next;
            }
            instance->sphere_time = time + kind->etime / kind->numspheres;
        }
    }
}

static inline void DebrisEmitterOrientationMtx(int key, NUMTX *mtx) {
    if (key != -1) {
        debkeydata[key].emitrotmtx = *mtx;
        debkeydata[key].emitrotmtx.m[3][0] = 0.0f;
        debkeydata[key].emitrotmtx.m[3][1] = 0.0f;
        debkeydata[key].emitrotmtx.m[3][2] = 0.0f;
        debkeydata[key].reach = 0.0f;
    }
}

static inline void DebrisEmitterPos_(int handle, float x, float y, float z) {
    if (handle != -1) {
        debkeydata[handle].pos.x = x;
        debkeydata[handle].pos.y = y;
        debkeydata[handle].pos.z = z;
        debkeydata[handle].reach = 0;
    }
}

void AddVariableShotDebrisEffectTimed4(int kind, NUVEC *position, NUVEC *velocity, int count, float time, NUMTX *mtx,
    NUMTX *mtx2, unsigned short priority, char dynamic) {
    debinftype *definition;
    debkeydatatype *instance;
    uv1deb *start;
    DebChunkControl *chunk;
    DebChunkControl *control;
    DebChunkControl *found = 0;
    float step = 1.0f / count;
    float now;
    float end;
    float begin;
    float when;
    float distance;
    int stack_idx = 0;
    int chosen;
    int lane;
    int shots;
    int wanted;
    int more;
    int made;
    int i;
    int j;

    if (render_debris_enabled == 0) {
        return;
    }
    if (kind == -1 || kind == 0) {
        return;
    }
    definition = debtab[kind];
    if (!definition) {
        return;
    }
    if (!mtx) {
        mtx = &numtx_identity;
    }
    if (!mtx2) {
        mtx2 = &numtx_identity;
    }
    if (definition->drawflag == DRAWFLAG_PANEL) {
        now = panelglobaltime;
        lane = 1;
    } else {
        now = globaltime;
        lane = 0;
    }
    end = now + time;
    distance = CameraEmitterDistance_(position);
    if (distance < definition->cuton) {
        return;
    }
    if (definition->cutoff > 0.0f && distance >= definition->cutoff) {
        return;
    }

    begin = step * (int)(now / step);
    shots = 0;
    i = 0;
    when = begin + step;
    while (when < end && ++i < DEBRIS_MAX_CATCH_UP) {
        shots++;
        when += step;
    }
    shots *= definition->numghosts + 1;
    instance = 0;

    chosen = -1;
    for (i = 0; i < DEBRIS_KIND_KEYS; i++) {
        if (definition->variable_keys[i] != -1) {
            instance = &debkeydata[definition->variable_keys[i]];
            if (definition->mat == DEBMAT_GLASS) {
                if (instance->debcount + shots <= DEBRIS_CHUNKS * DEBRIS_GLASS_PIECES) {
                    chosen = i;
                    break;
                }
            } else {
                if (instance->debcount + shots <= DEBRIS_CHUNKS * DEBRIS_PIECES) {
                    chosen = i;
                    break;
                }
            }
        } else if (freedebkeyptr < maxdebkeys) {
            definition->variable_keys[i] = DebAlloc_();
            instance = &debkeydata[definition->variable_keys[i]];
            instance->type = kind;
            instance->instances = 0;
            instance->genptr = gensorttab[definition->gensort];
            instance->gencode = gencodetab[definition->gencode];
            instance->rotmtx = *mtx2;
            instance->rotmtx.m[3][0] = 0.0f;
            instance->rotmtx.m[3][1] = 0.0f;
            instance->rotmtx.m[3][2] = 0.0f;
            DebrisEmitterPos_(definition->variable_keys[i], 0.0f, 0.0f, 0.0f);
            instance->priority = priority;
            instance->dynamic_priority = dynamic;
            chosen = i;
            break;
        }
    }
    if (!instance) {
        return;
    }

    if (definition->mat == DEBMAT_GLASS) {
        if (instance->debcount + shots > instance->count * DEBRIS_GLASS_PIECES) {
            if (instance->count < 0) {
                instance->count = 0;
            }
            wanted = (instance->debcount + shots + DEBRIS_GLASS_PIECES - 1) / DEBRIS_GLASS_PIECES;
            more = wanted - instance->count;
            if (freedebchkptrg + more >= debrischunksglass) {
                return;
            }
            if (wanted > DEBRIS_CHUNKS) {
                return;
            }
            for (i = 0; i < more; i++) {
                instance->chunk[instance->count] = freedebchunksglass[freedebchkptrg++];
                for (j = 0; j < DEBRIS_GLASS_PIECES; j++) {
                    instance->chunk[instance->count]->debris[j].time = 0.0f;
                    instance->chunk[instance->count]->debris[j].etime = DEBRIS_ETIME_UNUSED;
                }
                instance->count++;
            }
            instance->count = wanted;
            LinkDmaParticalSets(instance->chunk, wanted);

            if (wanted == more) {
                for (i = 0; i < debrischunks + debrischunksglass; i++) {
                    if (!ParticleChunkToRender[i].chunk) {
                        ParticleChunkToRender[i].chunk = instance->chunk[0];
                        ParticleChunkToRender[i].debinfo = definition;
                        ParticleChunkToRender[i].debdata = instance;
                        ParticleChunkToRender[i].priority = priority;
                        AddChunkToRenderStack(&ParticleChunkToRender[i],
                            &ParticleChunkRenderStack[definition->drawflag]);
                        break;
                    }
                }
            }
        }
    } else {
        if (instance->debcount + shots > instance->count * DEBRIS_PIECES) {
            if (instance->count < 0) {
                instance->count = 0;
            }
            wanted = (instance->debcount + shots + DEBRIS_PIECES - 1) / DEBRIS_PIECES;
            more = wanted - instance->count;
            if (freedebchkptr + more >= debrischunks) {
                return;
            }
            if (wanted > DEBRIS_CHUNKS) {
                return;
            }
            for (i = 0; i < more; i++) {
                instance->chunk[instance->count] = freedebchunks[freedebchkptr++];
                for (j = 0; j < DEBRIS_PIECES; j++) {
                    instance->chunk[instance->count]->debris[j].time = 0.0f;
                    instance->chunk[instance->count]->debris[j].etime = DEBRIS_ETIME_UNUSED;
                }
                instance->count++;
            }
            instance->count = wanted;
            LinkDmaParticalSets(instance->chunk, wanted);
            if (wanted == more) {
                for (i = 0; i < debrischunks + debrischunksglass; i++) {
                    if (!ParticleChunkToRender[i].chunk) {
                        ParticleChunkToRender[i].chunk = instance->chunk[0];
                        ParticleChunkToRender[i].debinfo = definition;
                        ParticleChunkToRender[i].debdata = instance;
                        ParticleChunkToRender[i].priority = priority;
                        AddChunkToRenderStack(&ParticleChunkToRender[i],
                            &ParticleChunkRenderStack[definition->drawflag]);
                        break;
                    }
                }
            }
        }
    }

    instance->debcount += shots;
    instance->toff.x = position->x;
    instance->toff.y = position->y;
    instance->toff.z = position->z;
    if (velocity) {
        instance->toffm.x = velocity->x;
        instance->toffm.y = velocity->y;
        instance->toffm.z = velocity->z;
    } else {
        instance->toffm.x = 0.0f;
        instance->toffm.y = 0.0f;
        instance->toffm.z = 0.0f;
    }
    DebrisEmitterOrientationMtx(definition->variable_keys[chosen], mtx);

    made = 0;
    instance->emit_time = begin;
    while ((when = instance->emit_time + step) < end && ++made < DEBRIS_MAX_CATCH_UP) {
        start = instance->genptr(instance, definition, when);
        if (definition->numspheres != 0 && made == 1 && start) {
            DebrisProcessSpheres(start, when, definition, instance, 1);
        }
    }

    if (instance->disposed < instance->count) {
        for (i = instance->disposed; i < instance->count; i++) {
            if (freechunkcontrolsptr < (debrischunks + debrischunksglass) * 2) {
                freechunkcontrols[freechunkcontrolsptr]->chunk = instance->chunk[i];
                freechunkcontrols[freechunkcontrolsptr]->frames = (definition->etime + definition->numghosts * definition->ghosttime) * DEBRIS_FRAME_RATE;
                freechunkcontrols[freechunkcontrolsptr]->type = CHUNK_LEAVE_INSTANCE;
                freechunkcontrols[freechunkcontrolsptr]->debdata = instance;
                chunk = freechunkcontrols[freechunkcontrolsptr];
                AddChunkControlToStack_inline(chunk,
                    &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
                freechunkcontrolsptr++;
                instance->disposed++;
            }
        }
    }

    if (instance->disposed == instance->count) {
        for (j = 0; j < DEBRIS_CONTROL_FRAMES; j++) {
            for (control = debris_chunk_control_stack[lane][j]; control; control = control->next) {
                if (control->chunk == instance->chunk[instance->count - 1]) {
                    found = control;
                    stack_idx = j;
                    break;
                }
            }
            if (found) {
                break;
            }
        }
        if (found) {
            found->frames = (definition->etime + definition->numghosts * definition->ghosttime) * DEBRIS_FRAME_RATE;
            if (stack_idx != debris_chunk_control_stack_index[lane]) {
                UnlinkChunkControl(found, &debris_chunk_control_stack[lane][stack_idx]);
                AddChunkControlToStack_inline(found,
                    &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
            }
        }
    }
    instance->reqdebcount = instance->debcount;
    instance->reqcount = instance->count;
}

/* Retail .rodata 0x80195640..0x8019564C (stripped/unmatched pool). */
static const u32 unk_80195640[3] = { 0, 0x3CA3D70A, 0x3C888889 };

void fn_8005FF74(s32 effect, void *arg1, s32 arg2, s16 angleZ, s16 angleY, void *arg5)
{
    struct numtx_s matrix = lbl_801B0F08[0];
    struct nuvec_s zero;
    struct numtx_s *transform;
    struct nuvec_s *offset;
    s8 *definition;
    s32 duration;

    fn_8000E540(&matrix, angleZ);
    fn_8000E3C0(&matrix, angleY);
    offset = &zero;
    transform = &matrix;
    zero.z = lbl_80195640[0];
    zero.y = lbl_80195640[0];
    zero.x = lbl_80195640[0];

    if (effect >= 0 && (definition = ((s8 **)lbl_804083FC)[effect]) != NULL) {
        switch (definition[0x2E]) {
        case 2:
            duration = 50000;
            break;
        case 3:
            duration = 40000;
            break;
        case 7:
            duration = 20000;
            break;
        case 0:
        default:
            duration = 30000;
            break;
        }
        if (fn_80027348() == 0) {
            AddVariableShotDebrisEffectTimed4(effect, (s32)arg1, (s32)offset, arg2 * 50, lbl_80195644[0],
                (s32)transform, (s32)arg5, duration, 0);
        } else {
            AddVariableShotDebrisEffectTimed4(effect, (s32)arg1, (s32)offset, arg2 * 60, lbl_80195648[0],
                (s32)transform, (s32)arg5, duration, 0);
        }
    }
}

#define DEBRIS_FAR_AWAY 999999.0f

extern void DebrisInstanceStartOffset(debkeydatatype *instance, float offset) asm("fn_8005EF6C");
extern void NuMtxRotateY(NUMTX *m, int angle) asm("fn_8000E3C0");
extern void NuMtxRotateZ(NUMTX *m, int angle) asm("fn_8000E540");
extern void NuMtxRotateX(NUMTX *m, int angle) asm("fn_8000E250");

static inline void AddDebrisEffectToStack(debkeydatatype *instance, debkeydatatype **list) {
    if (*list) {
        (*list)->prev = instance;
    }
    instance->next = *list;
    *list = instance;
}

static inline void RemoveDebrisEffectFromStack_(debkeydatatype *instance, debkeydatatype **list) {
    if (!instance->prev) {
        *list = instance->next;
        if (*list) {
            (*list)->prev = 0;
        }
    } else {
        instance->prev->next = instance->next;
        if (instance->next) {
            instance->next->prev = instance->prev;
        }
    }
    instance->prev = 0;
    instance->next = 0;
}

static inline debkeydatatype **FindDebrisEffectStack_(debkeydatatype *instance) {
    debkeydatatype **link;
    int i;

    for (i = 0; i < DEBRIS_CONTROL_FRAMES; i++) {
        for (link = &debris_emitter_stack[i]; *link; link = &(*link)->next) {
            if (*link == instance) {
                return &debris_emitter_stack[i];
            }
        }
    }
    return 0;
}

static inline void DebrisSetTrigger_(int key, int type, int id, float var) {
    if (key != -1) {
        debkeydata[key].trigger_type = type;
        debkeydata[key].trigger_id = id;
        debkeydata[key].trigger_var = var;
    }
}

static inline void DebrisReflectionOrientation_(int key, short rotz, short roty, float refoff, float refbounce) {
    if (key != -1) {
        debkeydata[key].refrotz = rotz;
        debkeydata[key].refroty = roty;
        debkeydata[key].refoff = refoff;
        debkeydata[key].refbounce = refbounce;
    }
}

static inline void DebrisOrientation_(int key, short rotz, short roty) {
    if (key != -1) {
        debkeydata[key].rotmtx = numtx_identity;
        NuMtxRotateZ(&debkeydata[key].rotmtx, rotz);
        NuMtxRotateY(&debkeydata[key].rotmtx, roty);
        debkeydata[key].reach = 0;
    }
}

static inline void DebrisEmitterOrientation_(int key, short rotz, short roty, short rotx) {
    if (key != -1) {
        debkeydata[key].emitrotmtx = numtx_identity;
        NuMtxRotateZ(&debkeydata[key].emitrotmtx, rotz);
        NuMtxRotateY(&debkeydata[key].emitrotmtx, roty);
        NuMtxRotateX(&debkeydata[key].emitrotmtx, rotx);
        debkeydata[key].reach = 0;
    }
}

void AddDebrisEffect(int *key, int effect, float x, float y, float z) {
    debinftype *entry;
    debkeydatatype **list;
    float time;
    int fresh;
    int i;

    fresh = 0;
    if (effect == -1 || effect == 0) {
        return;
    }
    entry = debtab[effect];
    if (!entry) {
        return;
    }

    if (*key == -1) {
        *key = DebAlloc_();
        fresh = 1;
        if (*key == -1) {
            return;
        }
    }
    if (entry->drawflag == DRAWFLAG_PANEL) {
        time = panelglobaltime;
    } else {
        time = globaltime;
    }
    debkeydata[*key].type = effect;
    debkeydata[*key].active = 0;
    DebrisInstanceStartOffset(&debkeydata[*key], entry->ival_offset);
    debkeydata[*key].genptr = gensorttab[entry->gensort];
    debkeydata[*key].gencode = gencodetab[entry->gencode];
    debkeydata[*key].instances = 0;
    debkeydata[*key].rotory = 0;
    debkeydata[*key].rotorz = 0;
    debkeydata[*key].sphere_next = 0;
    debkeydata[*key].sphere_time = 0.0f;
    for (i = 0; i < debtab[effect]->numspheres; i++) {
        debkeydata[*key].spheres[i].t = -1.0f;
    }
    debkeydata[*key].toff.x = 0.0f;
    debkeydata[*key].toff.y = 0.0f;
    debkeydata[*key].toff.z = 0.0f;
    debkeydata[*key].toffm.x = 0.0f;
    debkeydata[*key].toffm.y = 0.0f;
    debkeydata[*key].toffm.z = 0.0f;
    debkeydata[*key].toff_vel.x = 0.0f;
    debkeydata[*key].toff_vel.y = 0.0f;
    debkeydata[*key].toff_vel.z = 0.0f;

    debkeydata[*key].room_id = -1;
    debkeydata[*key].gscene = 0;
    debkeydata[*key].reach = 0.0f;
    debkeydata[*key].distance = DEBRIS_FAR_AWAY;
    debkeydata[*key].has_sound = 0;
    debkeydata[*key].start_time = time;
    debkeydata[*key].game_made = 1;
    if (debkeydata[*key].off_time < time) {
        debkeydata[*key].emit_time = debkeydata[*key].off_time;
    } else {
        debkeydata[*key].emit_time = time;
    }
    debkeydata[*key].delay = 0;

    switch (entry->mat) {
    case DEBMAT_MODULATIVE:
        debkeydata[*key].priority = DEBRIS_PRIORITY_MODULATIVE;
        break;
    case DEBMAT_SUBTRACTIVE:
        debkeydata[*key].priority = DEBRIS_PRIORITY_SUBTRACTIVE;
        break;
    case DEBMAT_GLASS:
        debkeydata[*key].priority = DEBRIS_PRIORITY_GLASS;
        break;
    case 1:
    default:
        debkeydata[*key].priority = DEBRIS_PRIORITY;
        break;
    }

    for (i = 0; i < DEBRIS_SOUNDS; i++) {
        debkeydata[*key].sound_next[i] = DEBRIS_NO_SOUND;
        if (entry->sounds[i].id != -1) {
            if (entry->sounds[i].type == DEBRIS_SOUND_CONTINUOUS
                || entry->sounds[i].type == DEBRIS_SOUND_PER_PARTICLE) {
                debkeydata[*key].sound_next[i] = 1;
            }
            debkeydata[*key].has_sound = 1;
        }
    }
    DebrisEmitterPos_(*key, x, y, z);
    DebrisEmitterOrientation_(*key, 0, 0, 0);
    DebrisOrientation_(*key, 0, 0);
    DebrisReflectionOrientation_(*key, 0, 0, 0.0f, 0.9f);
    DebrisSetTrigger_(*key, DEBRIS_TRIGGER_NONE, -1, 0.0f);

    if (!fresh) {
        list = FindDebrisEffectStack_(&debkeydata[*key]);
        if (list) {
            RemoveDebrisEffectFromStack_(&debkeydata[*key], list);
        }
    }
    AddDebrisEffectToStack(&debkeydata[*key], &debris_emitter_stack[debris_emitter_stack_index]);
}

void DebrisPopulateInstance(s32 arg0, f32 farg0) {
    deb_trail_s *deb;
    deb_trail_def_s *def;
    f32 start;
    f32 end;
    f32 step;
    f32 t;
    s32 i;

    if (farg0 < 0.0f || arg0 == -1) {
        return;
    }
    deb = (deb_trail_s *)(lbl_80408404 + arg0 * 0x2EC);
    def = ((deb_trail_def_s **)lbl_804083FC)[deb->unk102];
    if (farg0 == 0.0f) {
        farg0 = def->unka4;
    }
    if (def->unk2ed == 4) {
        start = lbl_804083C0 - farg0;
        end = lbl_804083C0 + lbl_804083C8;
    } else {
        start = lbl_804083BC - farg0;
        end = lbl_804083BC + lbl_804083C8;
    }

    if (deb->unk10c == 0) {
        DebTrailSetCount((s8 *)deb, def->unk12);
    }
    deb->unk104 = 1;
    if (deb->unk100 > 0) {
        step = 1.0f / (f32)def->unk14;
        deb->unk2e4 = start;
        t = start + step;
        if (t < end) {
            i = 1;
            while (1) {
            deb_trail_src_s *p = deb->callback(deb, def, t);
            if (def->unk2ec != 0 && p != NULL) {
                s32 zero = 0;
                if (t >= deb->next_time) {
                if (deb->skip > 0) {
                    deb->skip--;
                } else {
                    deb->pts[deb->idx].time = t;
                    deb->pts[deb->idx].pos.x = p->pos.x + deb->pos.x;
                    deb->pts[deb->idx].pos.y = p->pos.y + deb->pos.y;
                    deb->pts[deb->idx].pos.z = p->pos.z + deb->pos.z;
                    deb->pts[deb->idx].v = p->v;
                    deb->idx++;
                    if (deb->idx >= def->unk2ec) {
                        deb->idx = zero;
                    }
                    deb->next_time = t + def->unka4 / (f32)def->unk2ec;
                }
                }
            }
            t = deb->unk2e4 + step;
            if (!(t < end)) {
                break;
            }
            if (++i > 999) {
                break;
            }
            }
        }
    }
}

/* Retail .rodata 0x8019566C..0x80195684 (stripped/unmatched pool). */
static const u32 unk_8019566C[6] = { 0, 0, 0x461C4000, 0x3E4CCCCD, 0x64656200, 0 };

void DebrisDrawCalculateClipBoxes(struct deb_bounds_def *def, struct deb_transform_slot *slot) {
    struct numtx_s mtx;
    struct nuvec_s min;
    struct nuvec_s max;
    f32 pad;
    f32 a;
    f32 zero;

    mtx = slot->transform80;
    NuMtxTranslate(&mtx, &slot->pos);
    max.x = fn_8000ED40(def->angle.x) * (def->unk1C + def->unk20) + def->unk4C * def->unkA4 + def->offset.x;
    max.y = fn_8000ED40(def->angle.y) * (def->unk1C + def->unk20) + (fn_8000ED40(def->unk48) + def->unk50) * def->unkA4 + def->offset.y;
    max.z = fn_8000ED40(def->angle.z) * (def->unk1C + def->unk20) + def->unk54 * def->unkA4 + def->offset.z;
    NuVecMtxRotate(&max, &max, &slot->transformC0);
    zero = lbl_80195670[0];
    if (max.x < zero) {
        max.x = -max.x;
    }
    if (max.y < zero) {
        max.y = -max.y;
    }
    if (max.z < zero) {
        max.z = -max.z;
    }
    pad = def->unk14C / lbl_80195674[0];
    max.x = max.x + pad + lbl_80195678[0];
    max.y = max.y + pad + lbl_80195678[0];
    max.z = max.z + pad + lbl_80195678[0];
    min.x = -max.x;
    min.y = -max.y;
    min.z = -max.z;
    a = def->unkA0;
    if (a > zero) {
        max.y += a * def->unkA4 * def->unkA4;
    } else if (a < zero) {
        min.y += a * def->unkA4 * def->unkA4;
    }
    slot->unk280 = DEB_MAX(DEB_MAX(max.x, max.z), DEB_MAX(max.y, -min.y));
    slot->boundsMin = min;
    slot->boundsMax = max;
    slot->boundsMtx = mtx;
}

s32 DebrisDraw(s32 arg0, s32 list) {
    struct numtx_s mtx;
    struct nuvec_s pos;
    struct nuvec_s min;
    struct nuvec_s max;
    debrisnode_s *node;
    struct deb_draw_obj *obj;
    struct deb_transform_slot *slot;
    s32 draw;
    s32 found;
    s32 i;
    f32 scale;
    f32 radius;

    fn_80016660(0, 0xC, lbl_8019567C);
    node = lbl_8038E6D8[list];
    if (node != NULL) {
        do {
            if (node->unk00 != 0) {
                obj = node->obj;
                slot = (struct deb_transform_slot *)node->deb;
                if (obj->unk2A8 == 0) {
                    fn_8006E3E0(obj);
                    if (obj->unk2A8 == 0) {
                        goto next;
                    }
                }
                draw = 1;
                if (node->deb != NULL) {
                    found = 0;
                    for (i = 0; i <= 7; i++) {
                        if (obj->slots[i] != -1 && (struct deb_transform_slot *)(lbl_80408404 + obj->slots[i] * 0x2EC) == slot) {
                            found = 1;
                            break;
                        }
                    }
                    if (!found && obj->unk3C > lbl_80195680[0] && obj->unk2EF == 0 && slot->unk2DC > obj->unk3C) {
                        draw = 0;
                    }
                    if (slot->visible == 0) {
                        draw = 0;
                    }
                    if (draw && obj->unk2C == 0 && obj->unk2EF == 0 && !found) {
                        if (slot->unk280 == lbl_80195680[0] || lbl_804084A4 != 0) {
                            DebrisDrawCalculateClipBoxes(obj, slot);
                        }
                        radius = slot->unk280;
                        min = slot->boundsMin;
                        max = slot->boundsMax;
                        mtx = slot->boundsMtx;
                        if (lbl_804084A4 == 0 && slot->portal != 0 && slot->portalRoom != -1 &&
                            NuPortalClipTest(slot->portal, &slot->pos, slot->portalRoom, radius) == 0) {
                            draw = 0;
                        }
                        if (fn_80023628(&min, &max, &mtx, 0, *lbl_80195680) == 0) {
                            draw = 0;
                        }
                    }
                    if (draw) {
                        mtx = ((struct deb_transform_slot *)node->deb)->transform80;
                        pos.x = ((struct deb_transform_slot *)node->deb)->pos.x;
                        pos.y = ((struct deb_transform_slot *)node->deb)->pos.y;
                        pos.z = ((struct deb_transform_slot *)node->deb)->pos.z;
                    }
                } else {
                    if (obj->unk3C > lbl_80195680[0] && obj->unk2EF == 0 && CameraEmitterDistance(&node->pos) > obj->unk3C) {
                        draw = 0;
                    }
                    if (draw) {
                        mtx = node->mtx;
                        pos.x = node->pos.x;
                        pos.y = node->pos.y;
                        pos.z = node->pos.z;
                    }
                }
                if (draw) {
                    NuMtxTranslate(&mtx, &pos);
                    if (list == 4) {
                        fn_8000D134(&mtx, &mtx, NuCameraGetViewMtx());
                        scale = lbl_804083C0;
                    } else {
                        scale = lbl_804083BC;
                    }
                    if (obj->unk2E == 7) {
                        fn_80026F0C(node->unk00, ((struct deb_draw_obj *)node->obj)->unk2A8,
                                    lbl_8038E6EC[((struct deb_draw_obj *)node->obj)->unk2E], &mtx, 4, scale,
                                    obj->unk140, obj->unk144, obj->unk38, obj->unk44);
                    } else if (obj->unk2EF != 0) {
                        NuAnimCurveSetEval(obj->unk2F0);
                        fn_80026F0C(node->unk00, ((struct deb_draw_obj *)node->obj)->unk2A8,
                                    lbl_8038E6EC[((struct deb_draw_obj *)node->obj)->unk2E], &mtx, 6, scale,
                                    obj->unk140, obj->unk144, obj->unk38, obj->unk44);
                    } else {
                        fn_80026F0C(node->unk00, ((struct deb_draw_obj *)node->obj)->unk2A8,
                                    lbl_8038E6EC[((struct deb_draw_obj *)node->obj)->unk2E], &mtx, 0, scale,
                                    obj->unk140, obj->unk144, obj->unk38, obj->unk44);
                    }
                }
            }
next:
            node = node->next;
        } while (node != NULL);
    }
    return fn_800166C4(0, 0xC);
}

#define DEBRIS_ETIME_FREED 128.0f

extern void NuVecRotateY_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateY");
extern NUVEC debris_wall_norm asm("lbl_80195518");
extern DebChunkControl *g_current_chunk asm("lbl_8040AEB8");
extern float NuFsqrt_(float x) asm("NuFsqrt");

static inline void UnlinkRenderChunk(PARTICLE_CHUNK_TO_RENDER_TYPE *entry, PARTICLE_CHUNK_TO_RENDER_TYPE **list) {
    if (*list == entry) {
        *list = entry->next;
        if (*list) {
            (*list)->prev = 0;
        }
    } else if (entry->prev) {
        entry->prev->next = entry->next;
        if (entry->next) {
            entry->next->prev = entry->prev;
        }
    }
    entry->prev = 0;
    entry->next = 0;
}

static inline int SolveQuadratic(float a, float b, float c, float *first, float *second) {
    float square;
    float product;
    float root;

    if (a == 0.0f) {
        if (b == 0.0f) {
            return 0;
        }
        *first = *second = -c / b;
        return 1;
    }
    square = b * b;
    product = 4.0f * a * c;
    if (product > square) {
        return 0;
    }
    if (product == square) {
        *first = *second = -b / (2.0f * a);
        return 1;
    }
    root = NuFsqrt_(square - product);
    *first = (-b - root) / (2.0f * a);
    *second = (-b + root) / (2.0f * a);
    return 1;
}

void DebrisProcessControlChunks(int lane) {
    DebChunkControl *chunk;
    DebChunkControl *next;
    debinftype *kind;
    debinftype *thrown;
    uv1deb *piece;
    NUVEC normal;
    float first;
    float second;
    float fall;
    float speed;
    float before;
    float across;
    float along;
    float x;
    float z;
    int again;
    int chunk_idx;
    int i;

    for (chunk = debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]; chunk; chunk = next) {
        g_current_chunk = chunk;
        next = chunk->next;
        if (chunk->frames == 0) {

            if (chunk->type == CHUNK_BOUNCE_Y) {
                thrown = debtab[chunk->debtype];
                piece = &chunk->chunk->debris[chunk->index];
                again = 0;
                fall = chunk->time * thrown->grav * 2.0f;
                before = piece->vel.y * chunk->time;
                piece->vel.y = -chunk->refbounce * (piece->vel.y + fall) - fall;
                piece->pos.y -= piece->vel.y * chunk->time - before;

                if (SolveQuadratic(thrown->grav, piece->vel.y, piece->pos.y - chunk->refoff, &first, &second)) {
                    if (MAX(first, second) < thrown->etime) {
                        chunk->frames = (MAX(first, second) - chunk->time) * DEBRIS_FRAME_RATE;
                        chunk->time = MAX(first, second);
                        if (chunk->frames == 0) {
                            if (first != second) {
                                piece->pos.y = chunk->refoff;
                                piece->vel.y = 0.0f;
                            }
                        } else {
                            if (chunk->frames >= DEBRIS_CONTROL_FRAMES) {
                                chunk->frames -= DEBRIS_CONTROL_FRAMES;
                            } else {
                                UnlinkChunkControl(chunk,
                                    &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
                                AddChunkControlToStack_inline(chunk,
                                    &debris_chunk_control_stack[lane][(debris_chunk_control_stack_index[lane] + chunk->frames) & (DEBRIS_CONTROL_FRAMES - 1)]);
                                chunk->frames = 0;
                            }
                            again = 1;
                        }
                    }
                }
                if (!again) {
                    UnlinkChunkControl(chunk,
                        &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
                    freechunkcontrols[--freechunkcontrolsptr] = chunk;
                    chunk->chunk = 0;
                }
            } else if (chunk->type == CHUNK_BOUNCE_XZ) {

                normal = debris_wall_norm;
                piece = &chunk->chunk->debris[chunk->index];
                NuVecRotateY_(&normal, &normal, chunk->refroty);
                x = piece->vel.x * chunk->time;
                z = piece->vel.z * chunk->time;
                speed = (piece->vel.x * normal.x + piece->vel.z * normal.z) * -(chunk->refbounce + 1.0f);
                piece->vel.x += speed * normal.x;
                piece->vel.z += speed * normal.z;
                across = piece->vel.x * chunk->time;
                along = piece->vel.z * chunk->time;
                piece->pos.x -= across - x;
                piece->pos.z -= along - z;
                UnlinkChunkControl(chunk, &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
                freechunkcontrols[--freechunkcontrolsptr] = chunk;
                chunk->chunk = 0;
            } else if (chunk->type == CHUNK_FREE) {

                freedebchunks[--freedebchkptr] = chunk->chunk;
                for (i = 0; i < DEBRIS_PIECES; i++) {
                    chunk->chunk->debris[i].time = 1.0e10f;
                    chunk->chunk->debris[i].etime = DEBRIS_ETIME_FREED;
                }
                UnlinkChunkControl(chunk, &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
                freechunkcontrols[--freechunkcontrolsptr] = chunk;
                chunk->chunk = 0;
            } else if (chunk->type == CHUNK_FREE_GLASS) {
                freedebchunksglass[--freedebchkptrg] = chunk->chunk;
                for (i = 0; i < DEBRIS_GLASS_PIECES; i++) {
                    chunk->chunk->debris[i].time = 1.0e10f;
                    chunk->chunk->debris[i].etime = DEBRIS_ETIME_FREED;
                }
                UnlinkChunkControl(chunk, &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
                freechunkcontrols[--freechunkcontrolsptr] = chunk;
                chunk->chunk = 0;
            } else if (chunk->type == CHUNK_UNLINK) {

                LinkDmaParticalSets(&chunk->chunk, 1);
                UnlinkChunkControl(chunk, &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
                AddChunkControlToStack_inline(chunk,
                    &debris_chunk_control_stack[lane][(debris_chunk_control_stack_index[lane] + 4) & (DEBRIS_CONTROL_FRAMES - 1)]);
                chunk->frames = 0;
                chunk->type = CHUNK_FREE;
            } else if (chunk->type == CHUNK_UNLINK_GLASS) {
                LinkDmaParticalSets(&chunk->chunk, 1);
                UnlinkChunkControl(chunk, &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
                AddChunkControlToStack_inline(chunk,
                    &debris_chunk_control_stack[lane][(debris_chunk_control_stack_index[lane] + 4) & (DEBRIS_CONTROL_FRAMES - 1)]);
                chunk->frames = 0;
                chunk->type = CHUNK_FREE_GLASS;
            } else if (chunk->type == CHUNK_STOP_DRAWING || chunk->type == CHUNK_STOP_DRAWING_GLASS) {

                for (i = 0; i < debrischunks + debrischunksglass; i++) {
                    if (ParticleChunkToRender[i].chunk == chunk->chunk) {
                        UnlinkRenderChunk(&ParticleChunkToRender[i],
                            &ParticleChunkRenderStack[ParticleChunkToRender[i].debinfo->drawflag]);
                        ParticleChunkToRender[i].chunk = 0;
                        ParticleChunkToRender[i].debinfo = 0;
                        ParticleChunkToRender[i].debdata = 0;
                        break;
                    }
                }
                UnlinkChunkControl(chunk, &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
                AddChunkControlToStack_inline(chunk,
                    &debris_chunk_control_stack[lane][(debris_chunk_control_stack_index[lane] + 4) & (DEBRIS_CONTROL_FRAMES - 1)]);
                chunk->frames = 0;
                if (chunk->type == CHUNK_STOP_DRAWING) {
                    chunk->type = CHUNK_UNLINK;
                } else if (chunk->type == CHUNK_STOP_DRAWING_GLASS) {
                    chunk->type = CHUNK_UNLINK_GLASS;
                }
            } else if (chunk->type == CHUNK_LEAVE_INSTANCE) {

                kind = debtab[chunk->debdata->type];
                chunk_idx = 0;
                for (i = 0; i < chunk->debdata->count; i++) {
                    if (chunk->debdata->chunk[i] == chunk->chunk) {
                        chunk_idx = i;
                        break;
                    }
                }
                for (i = chunk_idx; i < chunk->debdata->count - 1; i++) {
                    chunk->debdata->chunk[i] = chunk->debdata->chunk[i + 1];
                }
                chunk->debdata->chunk[chunk->debdata->count - 1] = 0;
                chunk->debdata->count--;
                chunk->debdata->reqcount--;
                chunk->debdata->disposed--;
                if (chunk->debdata->count > 0) {
                    if (kind->mat == DEBMAT_GLASS) {
                        chunk->debdata->debcount -= DEBRIS_GLASS_PIECES;
                        chunk->debdata->reqdebcount -= DEBRIS_GLASS_PIECES;
                        if (chunk->debdata->pointer > (chunk_idx + 1) * DEBRIS_GLASS_PIECES) {
                            chunk->debdata->pointer -= DEBRIS_GLASS_PIECES;
                        }
                    } else {
                        chunk->debdata->debcount -= DEBRIS_PIECES;
                        chunk->debdata->reqdebcount -= DEBRIS_PIECES;
                        if (chunk->debdata->pointer > (chunk_idx + 1) * DEBRIS_PIECES) {
                            chunk->debdata->pointer -= DEBRIS_PIECES;
                        }
                    }
                } else {
                    chunk->debdata->debcount = 0;
                    chunk->debdata->reqdebcount = 0;
                }

                if (chunk->debdata->count > 0) {
                    LinkDmaParticalSets(chunk->debdata->chunk, chunk->debdata->count);
                } else {
                    for (i = 0; i < DEBRIS_KIND_KEYS; i++) {
                        if (kind->variable_keys[i] != -1 && &debkeydata[kind->variable_keys[i]] == chunk->debdata) {
                            chunk->debdata->type = 0;
                            freedebkeys[--freedebkeyptr] = kind->variable_keys[i];
                            kind->variable_keys[i] = -1;
                        }
                    }
                    chunk->debdata->chunk[0] = 0;
                }

                if (chunk_idx == 0) {
                    for (i = 0; i < debrischunks + debrischunksglass; i++) {
                        if (ParticleChunkToRender[i].chunk == chunk->chunk) {
                            ParticleChunkToRender[i].chunk = chunk->debdata->chunk[0];
                            if (chunk->debdata->count == 0) {
                                UnlinkRenderChunk(&ParticleChunkToRender[i], &ParticleChunkRenderStack[kind->drawflag]);
                                ParticleChunkToRender[i].debinfo = 0;
                                ParticleChunkToRender[i].debdata = 0;
                            }
                            break;
                        }
                    }
                }
                UnlinkChunkControl(chunk, &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
                AddChunkControlToStack_inline(chunk,
                    &debris_chunk_control_stack[lane][(debris_chunk_control_stack_index[lane] + 4) & (DEBRIS_CONTROL_FRAMES - 1)]);
                chunk->frames = 0;
                if (kind->mat == DEBMAT_GLASS) {
                    chunk->type = CHUNK_UNLINK_GLASS;
                } else {
                    chunk->type = CHUNK_UNLINK;
                }
            }
        } else if (chunk->frames >= DEBRIS_CONTROL_FRAMES) {

            chunk->frames -= DEBRIS_CONTROL_FRAMES;
        } else {
            UnlinkChunkControl(chunk, &debris_chunk_control_stack[lane][debris_chunk_control_stack_index[lane]]);
            AddChunkControlToStack_inline(chunk,
                &debris_chunk_control_stack[lane][(debris_chunk_control_stack_index[lane] + chunk->frames) & (DEBRIS_CONTROL_FRAMES - 1)]);
            chunk->frames = 0;
        }
    }
    debris_chunk_control_stack_index[lane] = (debris_chunk_control_stack_index[lane] + 1) & (DEBRIS_CONTROL_FRAMES - 1);
}

extern unsigned char object_switches[] asm("lbl_8038E7A0");

void DebrisProcessTriggers(void) {
    debkeydatatype *instance;
    debkeydatatype *next;
    float passed;

    for (instance = debris_emitter_stack[debris_emitter_stack_index]; instance; instance = next) {
        next = instance->next;
        switch (instance->trigger_type) {
        case DEBRIS_TRIGGER_NONE:
            break;
        case DEBRIS_TRIGGER_SWITCH:
            if (instance->active == DEBRIS_ACTIVE_ONCE) {
                break;
            }
            if (instance->trigger_id != -1) {
                switch (object_switches[instance->trigger_id]) {
                case DEBRIS_SWITCH_OFF:
                    instance->active = 0;
                    break;
                case DEBRIS_SWITCH_ON:
                    instance->active = 1;
                    break;
                case DEBRIS_SWITCH_START:
                    instance->active = DEBRIS_ACTIVE_ONCE;
                    object_switches[instance->trigger_id] = DEBRIS_SWITCH_STARTED;
                    break;
                case DEBRIS_SWITCH_RESTART:
                    instance->active = DEBRIS_ACTIVE_ONCE;
                    object_switches[instance->trigger_id] = DEBRIS_SWITCH_OFF;
                    break;
                case DEBRIS_SWITCH_STARTED:
                    object_switches[instance->trigger_id] = DEBRIS_SWITCH_OFF;
                    break;
                }
            }

            if (instance->active == DEBRIS_ACTIVE_ONCE) {
                DebrisInstanceStartOffset(instance, 0.0f);
                instance->emit_time = globaltime;
                instance->delay = 0;
                passed = instance->on_time - globaltime;
                instance->on_time -= passed;
                instance->off_time -= passed;
            }
            break;
        }
    }
}

extern int debris_render_group asm("lbl_8040840C");
extern int PlaySfxByIdEx(int sfx, NUVEC *position, float volume, float pitch) asm("fn_8006B328");
extern unsigned long debrisseed asm("lbl_80408410");
extern float NuRandFloatSeeded(unsigned long *seed) asm("NuRandIntSeeded");
extern float timeincrement asm("lbl_804083C8");
extern void SetSfxBit_On(int sfx) asm("fn_8006DA58");
extern void DebReAlloc2_(debkeydatatype *instance) asm("DebReAlloc2");
extern void DebFree_(int *key) asm("DebFree");

static inline void DebReAlloc_(debkeydatatype *instance, int debcount) {
    debinftype *debinfo;

    debinfo = debtab[instance->type];
    instance->reqdebcount = debcount;
    if (debinfo->mat == DEBMAT_GLASS) {
        instance->reqcount = (debcount + DEBRIS_GLASS_PIECES - 1) / DEBRIS_GLASS_PIECES;
    } else {
        instance->reqcount = (debcount + DEBRIS_PIECES - 1) / DEBRIS_PIECES;
    }
    if (instance->reqcount > DEBRIS_CHUNKS) {
        instance->reqcount = DEBRIS_CHUNKS;
        if (debinfo->mat == DEBMAT_GLASS) {
            instance->reqdebcount = DEBRIS_CHUNKS * DEBRIS_GLASS_PIECES;
        } else {
            instance->reqdebcount = DEBRIS_CHUNKS * DEBRIS_PIECES;
        }
    }
    if (instance->reqcount == instance->count) {
        instance->debcount = instance->reqdebcount;
    } else {
        DebReAlloc2_(instance);
    }
}

static inline void DebFreeWithoutKey(debkeydatatype *instance) {
    int handle;
    int i;

    for (i = 0; i < maxdebkeys; i++) {
        if (&debkeydata[i] == instance) {
            handle = i;
            DebFree_(&handle);
            break;
        }
    }
}

void DebrisProcessGeneration(void) {
    debkeydatatype *instance;
    debkeydatatype *next;
    debinftype *kind;
    uv1deb *start;
    float time;
    float now;
    float step;
    float wait;
    float reach;
    float loud;
    int count;
    int i;

    for (instance = debris_emitter_stack[debris_emitter_stack_index]; instance; instance = next) {
        step = 0.0f;
        count = 0;
        loud = 1.0f;
        next = instance->next;
        kind = debtab[instance->type];
        if (kind->drawflag == DRAWFLAG_PANEL) {
            time = panelglobaltime;
        } else {
            time = globaltime;
        }

        if (instance->delay != 0) {
            continue;
        }
        instance->distance = CameraEmitterDistance_(&instance->pos);

        if (instance->active != 0) {
            if ((instance->distance < kind->cuton || (kind->cutoff > 0.0f && instance->distance > kind->cutoff))
                && kind->repeat == 0 &&
                kind->drawflag != 4) {
                instance->active = 0;
            }
            if (debris_render_group != 0 && instance->group_id != 0 && instance->group_id != debris_render_group) {
                instance->active = 0;
            }
        }

        if (kind->soundcutoff == 0.0f) {
            if (kind->drawcutoff == 0.0f) {
                reach = kind->cutoff;
            } else {
                reach = kind->drawcutoff;
            }
        } else {
            reach = kind->soundcutoff;
        }
        if (instance->distance < reach) {
            for (i = 0; i < DEBRIS_SOUNDS; i++) {
                if (kind->sounds[i].id != -1) {
                    SetSfxBit_On(kind->sounds[i].id);
                }
            }
            loud = (reach - instance->distance) / reach;
        }
        if (instance->has_sound != 0 && instance->active != 0 && instance->distance < reach) {
            for (i = 0; i < DEBRIS_SOUNDS; i++) {
                if (kind->sounds[i].id != -1 && kind->sounds[i].type == DEBRIS_SOUND_CONTINUOUS) {
                    PlaySfxByIdEx(kind->sounds[i].id, &instance->pos, loud, 1.0f);
                }
            }
        }

        if (instance->status == DEBRIS_ALWAYS_OFF) {
            instance->active = 0;
        }
        if (instance->status == DEBRIS_ACTIVE) {
            instance->active = 1;
        }
        if (instance->active != 0 && instance->reqcount == 0) {
            DebReAlloc_(instance, kind->debnum);
        }
        instance->toff.x = instance->toff_vel.x * (time - instance->start_time);
        instance->toff.y = instance->toff_vel.y * (time - instance->start_time);
        instance->toff.z = instance->toff_vel.z * (time - instance->start_time);

        if (kind->generate > 0.0f) {
            step = 1.0f / kind->generate;
        }
        now = instance->emit_time + step;
        while (now < time + timeincrement && ++count < DEBRIS_MAX_CATCH_UP) {
            wait = 0.0f;

            if (now > instance->off_time && now > instance->on_time) {
                if (instance->on_time >= instance->off_time) {
                    instance->off_time = instance->on_time + kind->ival_on + NuRandFloatSeeded(&debrisseed) * kind->ival_on_ran;
                    if (instance->has_sound != 0 && instance->active != 0 && instance->distance < reach) {
                        for (i = 0; i < DEBRIS_SOUNDS; i++) {
                            if (kind->sounds[i].id != -1 && kind->sounds[i].type == DEBRIS_SOUND_ON_EDGE) {
                                PlaySfxByIdEx(kind->sounds[i].id, &instance->pos, loud, 1.0f);
                            }
                        }
                    }

                    if (instance->instances != 0 && --instance->instances == 0) {
                        DebFreeWithoutKey(instance);
                        instance->delay = 33;
                        now += 99999.0f;
                    }
                } else {
                    instance->last_on_time = instance->on_time;
                    wait = kind->ival_off + NuRandFloatSeeded(&debrisseed) * kind->ival_off_ran;
                    instance->on_time = instance->off_time + wait;
                    if (instance->active == DEBRIS_ACTIVE_ONCE) {
                        instance->active = 0;
                    }
                    if (instance->has_sound != 0 && instance->active != 0 && instance->distance < reach) {
                        for (i = 0; i < DEBRIS_SOUNDS; i++) {
                            if (kind->sounds[i].id != -1 && kind->sounds[i].type == DEBRIS_SOUND_OFF_EDGE) {
                                PlaySfxByIdEx(kind->sounds[i].id, &instance->pos, loud, 1.0f);
                            }
                        }
                    }
                }
            }
            if (wait > 0.0f) {
                now += wait;
            } else if (instance->count > 0 && instance->active != 0) {

                start = instance->genptr(instance, kind, now);
                if (kind->numspheres != 0 && count == 1 && start) {
                    DebrisProcessSpheres(start, now, kind, instance, 0);
                }
                if (instance->has_sound != 0 && instance->distance < reach) {
                    for (i = 0; i < DEBRIS_SOUNDS; i++) {
                        if (kind->sounds[i].id != -1 && kind->sounds[i].type == DEBRIS_SOUND_PER_PARTICLE) {
                            PlaySfxByIdEx(kind->sounds[i].id, &instance->pos, loud, 1.0f);
                        }
                    }
                }
            }
            instance->emit_time = now;
            now += step;
        }

        if (instance->active == 0) {
            if (instance->trigger_id == -1 && instance->distance >= kind->cuton
                && (kind->cutoff == 0.0f || instance->distance <= kind->cutoff) &&
                (debris_render_group == 0 || instance->group_id == 0 || instance->group_id == debris_render_group)) {
                instance->active = 1;
            }
            if (instance->active == 0 && instance->reqcount != 0) {
                DebReAlloc_(instance, 0);
            }
        }
    }
}

void DebrisProcessStackUpdate(void) {

    deb_ring_s *node = ((deb_ring_s **)lbl_8038E714)[lbl_8040AEB0];
    if (node != NULL) {
        do {
            deb_ring_s *next = node->next;
            if (((u8 *)((s32 *)lbl_804083FC)[node->type])[0x2EC] != 0) {
                DebRingUnlink(&((deb_ring_s **)lbl_8038E714)[lbl_8040AEB0], node);
                DebRingPush(&((deb_ring_s **)lbl_8038E714)[(lbl_8040AEB0 + 1) & 0x1F], node);
                node->delay--;
                if (node->has_timers) {
                    s32 i;
                    for (i = 0; i < 4; i++) {
                        if (node->timers[i] > 0 && node->timers[i] != 9999) {
                            node->timers[i]--;
                        }
                    }
                }
            } else if (node->delay > 0x1F) {
                node->delay -= 0x20;
                if (node->has_timers) {
                    s32 i;
                    for (i = 0; i < 4; i++) {
                        if (node->timers[i] > 0 && node->timers[i] != 9999) {
                            node->timers[i] -= 0x20;
                        }
                    }
                }
            } else {
                DebRingUnlink(&((deb_ring_s **)lbl_8038E714)[lbl_8040AEB0], node);
                DebRingPush(&((deb_ring_s **)lbl_8038E714)[(lbl_8040AEB0 + node->delay) & 0x1F], node);
                if (node->has_timers) {
                    s32 i;
                    for (i = 0; i < 4; i++) {
                        if (node->timers[i] > 0 && node->timers[i] != 9999) {
                            node->timers[i] -= node->delay;
                        }
                    }
                }
                node->delay = 0;
            }
            node = next;
        } while (node != NULL);
    }
    lbl_8040AEB0 = (lbl_8040AEB0 + 1) & 0x1F;
}

void DebrisTimeSlip(int panel) {
    int i;
    int j;
    int k;
    int glass;

    if (panel == 0) {
        globaltime -= DEBRIS_CLOCK_SLIP;
    } else if (panel == 1) {
        panelglobaltime -= DEBRIS_CLOCK_SLIP;
    }
    for (i = 0; i < maxdebkeys; i++) {
        if ((debtab[debkeydata[i].type]->drawflag == DRAWFLAG_PANEL && panel == 1) ||
            (debtab[debkeydata[i].type]->drawflag != DRAWFLAG_PANEL && panel == 0)) {
            if (debtab[debkeydata[i].type]->mat == DEBMAT_GLASS) {
                glass = 1;
            } else {
                glass = 0;
            }
            debkeydata[i].start_time -= DEBRIS_CLOCK_SLIP;
            debkeydata[i].emit_time -= DEBRIS_CLOCK_SLIP;
            debkeydata[i].on_time -= DEBRIS_CLOCK_SLIP;
            debkeydata[i].last_on_time -= DEBRIS_CLOCK_SLIP;
            debkeydata[i].off_time -= DEBRIS_CLOCK_SLIP;
            for (j = 0; j < DEBRIS_CHUNKS; j++) {
                if (debkeydata[i].chunk[j] != 0) {
                    if (glass) {
                        for (k = 0; k < DEBRIS_GLASS_PIECES; k++) {
                            debkeydata[i].chunk[j]->debris[k].time -= DEBRIS_CLOCK_SLIP;
                        }
                    } else {
                        for (k = 0; k < DEBRIS_PIECES; k++) {
                            debkeydata[i].chunk[j]->debris[k].time -= DEBRIS_CLOCK_SLIP;
                        }
                    }
                }
            }
        }
    }
    for (i = 1; i < EDPP_MAX_TYPES; i++) {
        if (debtab[i]) {
            if ((debtab[i]->drawflag == DRAWFLAG_PANEL && panel == 1)
                || (debtab[i]->drawflag != DRAWFLAG_PANEL && panel == 0)) {
                if (debtab[i]->DmaDebTypePointer) {
                    debtab[i]->DmaDebTypePointer->gtime -= DEBRIS_CLOCK_SLIP;
                }
            }
        }
    }
}

extern void DebrisProcessControlChunks(int lane);
extern void DebrisProcessStackUpdate_(void) asm("DebrisProcessStackUpdate");
extern void DebrisProcessGeneration(void);
extern void DebrisProcessTriggers(void);
extern int globalframes asm("lbl_804083C4");
extern void DebrisTimeSlip(int panel);
extern int dma_type_next asm("lbl_80408420");
extern int dma_type_wait asm("lbl_8040841C");

static inline void DebrisFreeUnusedTypes(void) {
    if (++dma_type_wait > 5) {
        dma_type_wait = 0;
        if (debtab[dma_type_next] && debtab[dma_type_next]->DmaDebTypePointer) {
            DmaDebTypes[--freeDmaDebType] = debtab[dma_type_next]->DmaDebTypePointer;
            debtab[dma_type_next]->DmaDebTypePointer = 0;
        }
        if (++dma_type_next >= EDPP_MAX_TYPES) {
            dma_type_next = 0;
        }
    }
}

static inline void DebrisProcessTimings(void) {
    debkeydatatype *instance;
    debkeydatatype *next;
    debinftype *kind;

    for (instance = debris_emitter_stack[debris_emitter_stack_index]; instance; instance = next) {
        next = instance->next;
        kind = debtab[instance->type];
        if (instance->delay == 0) {
            if (instance->active != 0) {
                instance->delay = 1;
            } else if (kind->ival_off != 0.0f && kind->ival_off_ran == 0.0f) {
                instance->delay = 1;
            } else {
                instance->delay = 1;
            }
        }
    }
}

static inline void DebrisProcessAllocation(void) {
    debkeydatatype *instance;
    debkeydatatype *next;

    for (instance = debris_emitter_stack[debris_emitter_stack_index]; instance; instance = next) {
        next = instance->next;
        if (instance->reqdebcount != instance->debcount) {
            DebReAlloc2_(instance);
        }
    }
}

void Debris(int paused) {
    if (render_debris_enabled != 0) {
        panelglobaltime += timeincrement;
        if (panelglobaltime > DEBRIS_CLOCK_MAX) {
            DebrisTimeSlip(1);
        }
        DebrisProcessControlChunks(1);
        if (paused == 0) {
            globaltime += timeincrement;
            if (globaltime > DEBRIS_CLOCK_MAX) {
                DebrisTimeSlip(0);
            }
            globalframes++;
            DebrisProcessTriggers();
            DebrisProcessAllocation();
            DebrisProcessGeneration();
            DebrisProcessTimings();
            DebrisProcessStackUpdate_();
            DebrisProcessControlChunks(0);
            DebrisFreeUnusedTypes();
        }
    }
}

/* Retail .rodata 0x801956C0..0x801956D8 (stripped/unmatched pool). */
static const u32 unk_801956C0[6] = { 0, 0x3F800000, 0, 0x3F800000, 0x3F000000, 0x40333333 };

s32 LookupDebrisEffectPageIgnore(char *name, s8 group, s32 skip) {
    s32 i;
    struct deb_named_def *def;

    if (group >= 0 && group < 8 && lbl_8038E820[group] != 0) {
        for (i = 1; i < lbl_804083F4; i++) {
            if (i != skip) {
                def = ((struct deb_named_def **)lbl_804083FC)[i];
                if (def != NULL && def->group == group && strcmp(def->name, name) == 0) {
                    return i;
                }
            }
        }
    }
    for (i = 1; i < lbl_804083F4; i++) {
        if (i != skip && ((struct deb_named_def **)lbl_804083FC)[i] != NULL
            && ((((struct deb_named_def **)lbl_804083FC)[i]->group == 0 && lbl_8038E820[0] != 0)
                || (((struct deb_named_def **)lbl_804083FC)[i]->group == 1 && lbl_8038E820[1] != 0))
            && strcmp(((struct deb_named_def **)lbl_804083FC)[i]->name, name) == 0) {
            return i;
        }
    }
    for (i = 1; i < lbl_804083F4; i++) {
        if (i != skip) {
            def = ((struct deb_named_def **)lbl_804083FC)[i];
            if (def != NULL && lbl_8038E820[def->group] != 0 && strcmp(def->name, name) == 0) {
                return i;
            }
        }
    }
    return -1;
}

s32 LookupDebrisEffectPageOnly(char *name, s8 group) {
    s32 i;
    struct deb_named_def *def;

    if (group >= 0 && group < 8 && lbl_8038E820[group] != 0) {
        for (i = 1; i < lbl_804083F4; i++) {
            def = ((struct deb_named_def **)lbl_804083FC)[i];
            if (def != NULL && def->group == group && strcmp(def->name, name) == 0) {
                return i;
            }
        }
    }
    for (i = 1; i < lbl_804083F4; i++) {
        if (((struct deb_named_def **)lbl_804083FC)[i] != NULL
            && ((((struct deb_named_def **)lbl_804083FC)[i]->group == 0 && lbl_8038E820[0] != 0)
                || (((struct deb_named_def **)lbl_804083FC)[i]->group == 1 && lbl_8038E820[1] != 0))
            && strcmp(((struct deb_named_def **)lbl_804083FC)[i]->name, name) == 0) {
            return i;
        }
    }
    return -1;
}

extern NUVEC debris_collide_pt asm("lbl_8038E794");
extern void NuVecScale_(NUVEC *out, NUVEC *v, float scale) asm("NuVecScale");
extern float NuVecNorm_(NUVEC *out, NUVEC *v) asm("NuVecNorm");

int DebrisSingleTorusCollisionCheckScaleYFlag(int key, NUVEC *position, float radius, float scale, unsigned char bits) {
    debinftype *kind;
    float time;
    float t;
    float ring;
    float width;
    float height;
    float x;
    float y;
    float z;
    int i;
    float past;
    float span;
    float change;

    if (debkeydata[key].type == 0 || debkeydata[key].type == -1) {
        return 0;
    }
    kind = debtab[debkeydata[key].type];
    if (!kind) {
        return 0;
    }
    if ((kind->damage_flags & bits) == 0) {
        return 0;
    }
    if (kind->torus_life == 0.0f) {
        return 0;
    }
    ring = 0.0f;
    width = 0.0f;
    height = 0.0f;

    if (globaltime > debkeydata[key].on_time) {
        time = globaltime - debkeydata[key].on_time;
    } else {
        time = globaltime - debkeydata[key].last_on_time;
    }
    if (time > 0.0f) {
        if (time < kind->torus_life) {

            t = time / kind->torus_life;
            for (i = 0; i < DEBRIS_SLOTS - 1; i++) {
                if (kind->torus_major_slot[i].t <= t && kind->torus_major_slot[i + 1].t >= t) {
                    span = kind->torus_major_slot[i + 1].t - kind->torus_major_slot[i].t;
                    past = t - kind->torus_major_slot[i].t;
                    ring = kind->torus_major_slot[i].value + (past / span) * (kind->torus_major_slot[i + 1].value - kind->torus_major_slot[i].value);
                    break;
                }
            }
            for (i = 0; i < DEBRIS_SLOTS - 1; i++) {
                if (kind->torus_minor1_slot[i].t <= t && kind->torus_minor1_slot[i + 1].t >= t) {
                    span = kind->torus_minor1_slot[i + 1].t - kind->torus_minor1_slot[i].t;
                    past = t - kind->torus_minor1_slot[i].t;
                    width = kind->torus_minor1_slot[i].value + (past / span) * (kind->torus_minor1_slot[i + 1].value - kind->torus_minor1_slot[i].value);
                    break;
                }
            }
            for (i = 0; i < DEBRIS_SLOTS - 1; i++) {
                if (kind->torus_minor2_slot[i].t <= t && kind->torus_minor2_slot[i + 1].t >= t) {
                    span = kind->torus_minor2_slot[i + 1].t - kind->torus_minor2_slot[i].t;
                    past = t - kind->torus_minor2_slot[i].t;
                    height = kind->torus_minor2_slot[i].value + (past / span) * (kind->torus_minor2_slot[i + 1].value - kind->torus_minor2_slot[i].value);
                    break;
                }
            }
            ring *= kind->torus_major;
            width *= kind->torus_minor;
            height *= kind->torus_minor;

            debris_collide_pt.x = position->x - debkeydata[key].pos.x;
            debris_collide_pt.y = 0.0f;
            debris_collide_pt.z = position->z - debkeydata[key].pos.z;
            NuVecNorm_(&debris_collide_pt, &debris_collide_pt);
            NuVecScale_(&debris_collide_pt, &debris_collide_pt, ring);
            debris_collide_pt.x += debkeydata[key].pos.x;
            debris_collide_pt.y += debkeydata[key].pos.y;
            debris_collide_pt.z += debkeydata[key].pos.z;
            x = position->x - debris_collide_pt.x;
            y = position->y - debris_collide_pt.y;
            z = position->z - debris_collide_pt.z;

            if (scale != 1.0f || width != height) {
                y *= (width + radius) / (height + radius * scale);
            }
            if (x * x + y * y + z * z < (width + radius) * (width + radius)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Retail .rodata 0x801956E0..0x801956F0 (stripped/unmatched pool). */
static const u32 unk_801956E0[4] = { 0, 0x3F800000, 0x3F800000, 0 };

s32 DebrisSingleCollisionCheckScaleYFlag(s32 slot, void *arg1, f32 radius, f32 yscale, u8 mask)
{
    struct nuvec_s *target = arg1;
    struct deb_emitter_slot *s;
    struct deb_emitter_def *def;
    s32 i;
    s32 j;
    u16 id;
    f32 t;
    f32 size;
    f32 frac;
    f32 r;
    f32 dx;
    f32 dy;
    f32 dz;

    s = (struct deb_emitter_slot *)(slot * 0x2EC + lbl_80408404);
    id = s->definition;
    if ((u16)(id + 1) > 1U) {
        def = ((struct deb_emitter_def **)lbl_804083FC)[(s16)id];
        if (def != NULL && (def->flags & mask) && def->count != 0) {
            for (i = 0; i < def->count; i++) {
                size = lbl_801956E0[0];
                t = lbl_804083BC - ((struct deb_emitter_slot *)lbl_80408404)[slot].points[i].time;
                if (t >= size && t <= def->lifetime) {
                    lbl_8038E794.x = ((struct deb_emitter_slot *)lbl_80408404)[slot].points[i].vel.x * t;
                    lbl_8038E794.y = ((struct deb_emitter_slot *)lbl_80408404)[slot].points[i].vel.y * t;
                    lbl_8038E794.z = ((struct deb_emitter_slot *)lbl_80408404)[slot].points[i].vel.z * t;
                    lbl_8038E794.y += def->gravity * (t * t);
                    lbl_8038E794.x += ((struct deb_emitter_slot *)lbl_80408404)[slot].points[i].pos.x;
                    lbl_8038E794.y += ((struct deb_emitter_slot *)lbl_80408404)[slot].points[i].pos.y;
                    lbl_8038E794.z += ((struct deb_emitter_slot *)lbl_80408404)[slot].points[i].pos.z;
                    frac = t / def->lifetime;
                    for (j = 0; j < 7; j++) {
                        if (def->sizes[j].t <= frac && def->sizes[j + 1].t >= frac) {
                            size = (frac - def->sizes[j].t) / DebSubF(def->sizes[j + 1].t, def->sizes[j].t)
                                 * (def->sizes[j + 1].size - def->sizes[j].size) + def->sizes[j].size;
                            break;
                        }
                    }
                }
                if (size <= lbl_801956E0[0]) {
                    continue;
                }
                r = size + radius;
                dx = DebSubF(target->x, lbl_8038E794.x);
                dy = DebSubF(target->y, lbl_8038E794.y);
                dz = DebSubF(target->z, lbl_8038E794.z);
                if (yscale != lbl_801956E4[0]) {
                    dy *= r / (radius * yscale + size);
                }
                if (dx * dx + dy * dy + dz * dz < r * r) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 DebrisPreCheckCollisions(void *query, f32 value)
{
    s32 i;
    s32 slot;
    u16 id;
    struct deb_transform_slot *slots;

    lbl_8040AEA8 = 0;
    lbl_8040AEA4 = 0;
    for (i = 0; i < lbl_804083F0; i++) {
        slots = (struct deb_transform_slot *)lbl_80408404;
        id = (u16)slots[i].definition;
        if ((u16)(id + 1) > 1U) {
            if (DebSlotIsMissing((s16)id)) {
                slot = i;
                DebFreeInstantly(&slot);
            } else {
                if (DebrisSingleCollisionCheckScaleYFlag(i, query, value, lbl_801956E8[0], 3) != 0) {
                    DebAppendScan(lbl_8040AE9C, &lbl_8040AEA8, i);
                }
                if (DebrisSingleTorusCollisionCheckScaleYFlag(i, (s32)query, value, lbl_801956E8[0], 3) != 0) {
                    DebAppendScan(lbl_8040AEA0, &lbl_8040AEA4, i);
                }
            }
        }
    }
    return lbl_8040AEA8 + lbl_8040AEA4;
}

void fn_80063BCC(void)
{
    struct DebTexDesc tex;
    struct DebMtl *mtl;
    f32 width;
    f32 height;

    if (lbl_80408428 != 0) {
        return;
    }
    if (lbl_80408408 == 0) {
        tex.type = 0xF;
        tex.width = lbl_8040AD4C;
        tex.height = lbl_8040AD50;
        lbl_80408408 = fn_80024F10(&tex);
    }
    width = NuPower2(lbl_8040AD4C);
    lbl_8040A60C = ((f32)lbl_8040AD4C - lbl_801956F8[0]) / width;
    height = NuPower2(lbl_8040AD50);
    lbl_8040A610 = ((f32)lbl_8040AD50 - lbl_801956F8[0]) / height;
    if (lbl_80408424 == NULL) {
        mtl = fn_80024BF0(1);
        lbl_80408424 = mtl;
        mtl->unkBB = 1;
        mtl->diffuse[2] = mtl->diffuse[1] = mtl->diffuse[0] = lbl_801956F8[0];
        lbl_80408424->unkBC = 1;
        lbl_80408424->unkBD = 2;
        lbl_80408424->unkBE = 3;
        lbl_80408424->unkB9 = 0;
        lbl_80408424->unkBF = 2;
        lbl_80408424->unkC0 = 1;
        lbl_80408424->unkF0 = lbl_801956FC[0];
        lbl_80408424->alphaMode = 0;
        lbl_80408424->unkF4 = -1;
        fn_80024CD4(lbl_80408424);
    }
    lbl_80408428 = 1;
}

/* Retail .rodata 0x801956F8..0x80195778 (stripped/unmatched pool). */
static const u32 unk_801956F8[32] = {
    0x3F800000, 0x3F7FBE77, 0, 0x3CA3D70A, 0x3C888889, 0x3CA3D70A, 0x3C888889, 0x3CA3D70A,
    0x3C888889, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000,
    0, 0x40800000, 0x40ACCCCD, 0x40800000, 0x41800000, 0xBF19999A, 0x3ECCCCCD, 0,
};

void DebrisStatusAlwaysOff(s32 *arg0) {
    s32 temp_r3;

    temp_r3 = *arg0;
    if (temp_r3 != -1) {
        (*(s8 *)((s8 *)(((temp_r3 * 0x2EC) + lbl_80408404)) + (0x274))) = 0;
    }
}

void DebFreeAllCreatedEffects(void) {
    s32 sp8;
    s32 i;

    for (i = 0; i < lbl_804083F0; i++) {
        s8 *p = (s8 *)(i * 0x2EC + lbl_80408404);
        if (*(s16 *)(p + 0x102) != 0 && *(u8 *)(p + 0x279) != 0) {
            sp8 = i;
            DebFreeInstantly(&sp8);
        }
    }
}

void AddFiniteShotDebrisEffect(void *arg0, s32 arg1, void *arg2, s32 arg3) {
    AddFiniteShotDebrisEffect2(arg0, arg1, arg2, 0, 0, arg3);
}

void fn_80063E40(s32 arg0, void *arg1, s32 arg2, s16 arg3, s16 arg4) {
    fn_8005FF74(arg0, arg1, arg2, arg3, arg4, 0);
}

void AddVariableShotDebrisEffectMtx2(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 v[3];
    f32 *pv;
    s32 var_r31;
    u8 temp_r0;
    void *temp_r9;

    pv = v;
    v[2] = lbl_80195700[0];
    v[1] = lbl_80195700[0];
    v[0] = lbl_80195700[0];
    if ((arg0 >= 0) && (temp_r9 = *(s32 *)((arg0 * 4) + lbl_804083FC), ((temp_r9 == NULL) == 0))) {
        temp_r0 = (*(u8 *)((s8 *)(temp_r9) + (0x2E)));
        switch ((s8) temp_r0) {
        case 2:
            var_r31 = 0xC350;
            break;
        case 3:
            var_r31 = 0x9C40;
            break;
        case 7:
            var_r31 = 0x4E20;
            break;
        case 0:
        default:
            var_r31 = 0x7530;
            break;
        }
        if (fn_80027348() == 0) {
            AddVariableShotDebrisEffectTimed4(arg0, arg1, (s32)pv, arg2 * 0x32, lbl_80195704[0], arg3, arg4, var_r31,
                0);
            return;
        }
        AddVariableShotDebrisEffectTimed4(arg0, arg1, (s32)pv, arg2 * 0x3C, lbl_80195708[0], arg3, arg4, var_r31, 0);
    }
}

void AddVariableShotDebrisEffectMtx3(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 var_r31;
    u8 temp_r0;
    void *temp_r9;

    if ((arg0 >= 0) && (temp_r9 = *(s32 *)((arg0 * 4) + lbl_804083FC), ((temp_r9 == NULL) == 0))) {
        temp_r0 = (*(u8 *)((s8 *)(temp_r9) + (0x2E)));
        switch ((s8) temp_r0) {                     /* irregular */
        case 2:
            var_r31 = 0xC350;
            break;
        case 3:
            var_r31 = 0x9C40;
            break;
        case 7:
            var_r31 = 0x4E20;
            break;
        case 0:
        default:
            var_r31 = 0x7530;
            break;
        }
        if (fn_80027348() == 0) {
            AddVariableShotDebrisEffectTimed4(arg0, arg1, arg2, arg3 * 0x32, lbl_8019570C[0], arg4, arg5, var_r31, 0);
            return;
        }
        AddVariableShotDebrisEffectTimed4(arg0, arg1, arg2, arg3 * 0x3C, lbl_80195710[0], arg4, arg5, var_r31, 0);
    }
}

void AddVariableShotDebrisEffectTimed(s32 effect, s32 arg1, s32 arg2, f32 value, s32 angleZ, s32 angleY)
{
    typedef s32 (*DebDispatch)(s32, s32, s32, s32, f32, s32, s32, s32, s32);
    struct numtx_s transform;
    struct nuvec_s offset;
    struct numtx_s *transformPtr;
    struct nuvec_s *offsetPtr;
    struct deb_effect_kind *definition;
    s32 amount;

    DebInitDispatchTransform(&transform);
    fn_8000E540(&transform, angleZ);
    fn_8000E3C0(&transform, angleY);
    transformPtr = &transform;
    offsetPtr = &offset;
    offset.z = lbl_8019571C[0];
    offset.y = lbl_8019571C[0];
    offset.x = lbl_8019571C[0];
    if (effect >= 0 && (definition = ((struct deb_effect_kind **)lbl_804083FC)[effect]) != NULL) {
        switch (definition->kind) {
        case 2:
            amount = 50000;
            break;
        case 3:
            amount = 40000;
            break;
        case 7:
            amount = 20000;
            break;
        case 0:
        default:
            amount = 30000;
            break;
        }
        ((DebDispatch)AddVariableShotDebrisEffectTimed4)(effect, arg1, (s32)offsetPtr, arg2, value,
                                  (s32)transformPtr, 0, amount, 0);
    }
}

void AddVariableShotDebrisEffectTimed1(s32 effect, s32 arg1, s32 arg2, f32 value, s32 angleZ, s32 angleY, s32 arg5)
{
    typedef s32 (*DebDispatch)(s32, s32, s32, s32, f32, s32, s32, s32, s32);
    struct numtx_s transform;
    struct nuvec_s offset;
    struct numtx_s *transformPtr;
    struct nuvec_s *offsetPtr;
    struct deb_effect_kind *definition;
    s32 amount;

    DebInitDispatchTransform(&transform);
    fn_8000E540(&transform, angleZ);
    fn_8000E3C0(&transform, angleY);
    transformPtr = &transform;
    offsetPtr = &offset;
    offset.z = lbl_80195720[0];
    offset.y = lbl_80195720[0];
    offset.x = lbl_80195720[0];
    if (effect >= 0 && (definition = ((struct deb_effect_kind **)lbl_804083FC)[effect]) != NULL) {
        switch (definition->kind) {
        case 2:
            amount = 50000;
            break;
        case 3:
            amount = 40000;
            break;
        case 7:
            amount = 20000;
            break;
        case 0:
        default:
            amount = 30000;
            break;
        }
        /* The float occupies f1 independently of the integer arguments. */
        ((DebDispatch)AddVariableShotDebrisEffectTimed4)(effect, arg1, (s32)offsetPtr, arg2, value,
                                  (s32)transformPtr, arg5, amount, 0);
    }
}

void AddVariableShotDebrisEffectTimed2(s32 effect, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 value)
{
    struct nuvec_s offset;
    struct nuvec_s *offsetPtr = &offset;
    struct deb_effect_kind *definition;
    s32 amount;

    offset.z = lbl_80195724[0];
    offset.y = lbl_80195724[0];
    offset.x = lbl_80195724[0];
    if (effect >= 0 && (definition = ((struct deb_effect_kind **)lbl_804083FC)[effect]) != NULL) {
        switch (definition->kind) {
        case 2:
            amount = 50000;
            break;
        case 3:
            amount = 40000;
            break;
        case 7:
            amount = 20000;
            break;
        case 0:
        default:
            amount = 30000;
            break;
        }
        AddVariableShotDebrisEffectTimed4(effect, arg1, (s32)offsetPtr, arg2, value, arg3, arg4, amount, 0);
    }
}

void DebReAlloc(s8 *arg0, s32 arg1) {
    s8 *t;

    t = *(s8 **)(*(s16 *)(arg0 + 0x102) * 4 + lbl_804083FC);
    *(u16 *)(arg0 + 0x10E) = arg1;
    if (*(u8 *)(t + 0x2E) == 7) {
        *(s16 *)(arg0 + 0x10C) = (arg1 + 0xB) / 12;
    } else {
        *(s16 *)(arg0 + 0x10C) = (arg1 + 0x1F) / 32;
    }
    if (*(s16 *)(arg0 + 0x10C) > 0x20) {
        *(s16 *)(arg0 + 0x10C) = 0x20;
        if (*(u8 *)(t + 0x2E) == 7) {
            *(u16 *)(arg0 + 0x10E) = 0x180;
        } else {
            *(u16 *)(arg0 + 0x10E) = 0x400;
        }
    }
    if (*(s16 *)(arg0 + 0x10C) == *(s16 *)(arg0 + 0x100)) {
        *(u16 *)(arg0 + 0x106) = *(u16 *)(arg0 + 0x10E);
    } else {
        DebReAlloc2(arg0);
    }
}

void DebrisOrientation(s32 slot, s16 angleZ, s16 angleY)
{
    struct deb_transform_slot *effects;
    struct deb_transform_slot *effect;
    s32 base;

    if (slot != -1) {
        DebInitTransform80(slot);
        base = lbl_80408404;
        effects = (struct deb_transform_slot *)base;
        effect = &effects[slot];
        fn_8000E540(&effect->transform80, angleZ);
        base = lbl_80408404;
        effects = (struct deb_transform_slot *)base;
        effect = &effects[slot];
        fn_8000E3C0(&effect->transform80, angleY);
        effects = (struct deb_transform_slot *)lbl_80408404;
        effects[slot].unk280 = lbl_8019572C[0];
    }
}

void DebrisOrientationMtx(s32 slot, struct numtx_s *source)
{
    if (slot != -1) {
        struct deb_transform_slot *effect;
        u32 offset;

        DebCopyTransform80(slot, source);
        offset = slot * sizeof(struct deb_transform_slot);
        effect = (struct deb_transform_slot *)(offset + (u32)lbl_80408404);
        effect->transform80._30 = lbl_80195730[0];
        effect->transform80._31 = lbl_80195730[0];
        effect->transform80._32 = lbl_80195730[0];
        effect->unk280 = lbl_80195730[0];
    }
}

void DebrisPosOrientationMtx(s32 slot, struct numtx_s *source)
{
    if (slot != -1) {
        struct deb_transform_slot *effect;
        u32 offset;

        DebCopyTransform80(slot, source);
        offset = slot * sizeof(struct deb_transform_slot);
        effect = (struct deb_transform_slot *)(offset + (u32)lbl_80408404);
        effect->pos.x = source->_30;
        effect->pos.y = source->_31;
        effect->pos.z = source->_32;
        effect->transform80._30 = lbl_80195734[0];
        effect->transform80._31 = lbl_80195734[0];
        effect->transform80._32 = lbl_80195734[0];
        effect->unk280 = lbl_80195734[0];
    }
}

void DebrisEmitterOrientation(s32 slot, s16 angleZ, s16 angleY, s16 angleX)
{
    struct deb_transform_slot *effects;
    struct deb_transform_slot *effect;
    s32 base;

    if (slot != -1) {
        DebInitTransformC0(slot);
        base = lbl_80408404;
        effects = (struct deb_transform_slot *)base;
        effect = &effects[slot];
        fn_8000E540(&effect->transformC0, angleZ);
        base = lbl_80408404;
        effects = (struct deb_transform_slot *)base;
        effect = &effects[slot];
        fn_8000E3C0(&effect->transformC0, angleY);
        base = lbl_80408404;
        effects = (struct deb_transform_slot *)base;
        effect = &effects[slot];
        fn_8000E250(&effect->transformC0, angleX);
        effects = (struct deb_transform_slot *)lbl_80408404;
        effects[slot].unk280 = lbl_80195738[0];
    }
}

void DebrisEmitterPos(s32 arg0, f32 farg0, f32 farg1, f32 farg2)
{
  void *temp_r11;
  if (arg0 != (-1))
  {
 do { temp_r11 = (arg0 * 0x2EC) + lbl_80408404; *((f32 *) (((s8 *) temp_r11) + 0x280)) = (f32) lbl_80195740[0]; *((f32 *) (((s8 *) temp_r11) + 0x110)) = farg0; } while (0);
    *((f32 *) (((s8 *) temp_r11) + 0x114)) = farg1;
    *((f32 *) (((s8 *) temp_r11) + 0x118)) = farg2;
  }
}

void DebrisReflectionOrientation(s32 arg0, s16 arg1, s16 arg2, f32 farg0, f32 farg1) {
    void *temp_r9;

    if (arg0 != -1) {
        temp_r9 = (arg0 * 0x2EC) + lbl_80408404;
        (*(s16 *)((s8 *)(temp_r9) + (0x25C))) = arg1;
        (*(s16 *)((s8 *)(temp_r9) + (0x25E))) = arg2;
        (*(f32 *)((s8 *)(temp_r9) + (0x260))) = farg0;
        (*(f32 *)((s8 *)(temp_r9) + (0x264))) = farg1;
    }
}

void DebrisStartOffset(s32 arg0, f32 farg0) {
    fn_8005EF6C(lbl_80408404 + (arg0 * 0x2EC), farg0);
}

void DebrisSetTrigger(s32 arg0, s32 arg1, s32 arg2, f32 farg0) {
    void *temp_r9;

    if (arg0 != -1) {
        temp_r9 = (arg0 * 0x2EC) + lbl_80408404;
        (*(s32 *)((s8 *)(temp_r9) + (0x250))) = arg1;
        (*(s32 *)((s8 *)(temp_r9) + (0x254))) = arg2;
        (*(f32 *)((s8 *)(temp_r9) + (0x258))) = farg0;
    }
}

void DebrisSetGroupID(s32 arg0, s16 arg1) {
    if (arg0 != -1) {
        (*(s16 *)((s8 *)(((arg0 * 0x2EC) + lbl_80408404)) + (0x270))) = arg1;
    }
}

void DebrisSetRoomID(s32 arg0, s32 arg1) {
    s32 room;
    s32 off;
    s8 *p;
    s8 *q;

    if (arg1 != 0) {
        off = arg0 * 0x2EC;
        room = NuPortalWhichRoom(arg1, lbl_80408404 + off + 0x110);
        p = (s8 *)(off + lbl_80408404);
        *(s16 *)(p + 0x272) = room;
        if ((s16)room == -1) {
            *(s32 *)(p + 0x27C) = 0;
            return;
        }
        *(s32 *)(p + 0x27C) = arg1;
        return;
    }
    q = (s8 *)(arg0 * 0x2EC + lbl_80408404);
    *(s16 *)(q + 0x272) = -1;
    *(s32 *)(q + 0x27C) = arg1;
}

void fn_8006497C(s32 a)
{
    lbl_8040840C = a;
}

void DebrisDrawGlass(void) {
    s32 saved_reg_r31;
    s32 var_r9;

    if ((s32) lbl_80408428 != 0) {
        fn_80027510(-1, -2, 1);
        var_r9 = 0;
        if ((s32) lbl_8040AE94 > 0) {
            var_r9 = 1;
        }
        if (var_r9 != 0) {
            DebrisDraw(0, 2);
        }
        fn_80043F9C(saved_reg_r31);
        fn_800275E0(0);
    }
}

void fn_800649FC(f32 x)
{
    lbl_804083C8 = x;
}

void fn_80064A04(char *arg0, s8 arg1) {
    LookupDebrisEffectPageIgnore(arg0, arg1, 0);
}

s32 LookupDebrisEffect(char *arg0) {
    return LookupDebrisEffectPageIgnore(arg0, 0, 0);
}

void fn_80064A50(s32 a)
{
    lbl_804083DC = a;
}

f32 CameraEmitterDistance(struct nuvec_s *arg0) {
    f32 d;

    if (lbl_804083DC != 0) {
        d = NuVecDist(arg0, (struct nuvec_s *)lbl_804083DC, NULL);
    } else {
        d = lbl_80195744[0];
    }
    return d;
}

s32 DebrisTorusCollisionCheckScaleY(s32 arg0, f32 farg0, f32 farg1) {
    s32 var_r30;
    s32 var_r31;

    var_r30 = 0;
    if (var_r30 < (s32) lbl_8040AEA4) {
        var_r31 = 0;
loop_2:
        if (((*(s32 *)((s8 *)((var_r31 + lbl_8040AEA0)) + (4))) & 3) && (DebrisSingleTorusCollisionCheckScaleYFlag(*(s32 *)(var_r31 + lbl_8040AEA0), arg0, farg0, farg1, 3) != 0)) {
            return *(s32 *)(var_r31 + lbl_8040AEA0);
        }
        var_r30 += 1;
        var_r31 += 8;
        if (var_r30 >= (s32) lbl_8040AEA4) {
            goto block_6;
        }
        goto loop_2;
    }
block_6:
    return -1;
}

s32 DebrisCollisionCheckScaleY(s32 arg0, f32 farg0, f32 farg1) {
    s32 var_r30;
    s32 var_r31;

    var_r30 = 0;
    if (var_r30 < (s32) lbl_8040AEA8) {
        var_r31 = 0;
loop_2:
        if (((*(s32 *)((s8 *)((var_r31 + lbl_8040AE9C)) + (4))) & 3) && (DebrisSingleCollisionCheckScaleYFlag(*(s32 *)(var_r31 + lbl_8040AE9C), arg0, farg0, farg1, 3) != 0)) {
            return *(s32 *)(var_r31 + lbl_8040AE9C);
        }
        var_r30 += 1;
        var_r31 += 8;
        if (var_r30 >= (s32) lbl_8040AEA8) {
            goto block_6;
        }
        goto loop_2;
    }
block_6:
    return -1;
}

void fn_80064BEC(s32 a)
{
    lbl_80408410 = a;
}

void **FindDebrisEffectStack(s32 arg0) {
    s32 i;
    void **pp;

    for (i = 0; i < 32; i++) {
        pp = (void **)&lbl_8038E714[i];
        while (*pp != NULL) {
            if ((s32)*pp == arg0) {
                return (void **)&lbl_8038E714[i];
            }
            pp = (void **)((s8 *)*pp + 0x148);
        }
    }
    return NULL;
}

void RemoveDebrisEffectFromStack(void *arg0, void **arg1)
{
  void *temp_r9;
  void *temp_r9_2;
  void *temp_r11;
  temp_r11 = *((void **) (((s8 *) arg0) + 0x14C));
  if (temp_r11 == ((void *) 0))
  {
    temp_r9 = *((void **) (((s8 *) arg0) + 0x148));
    *arg1 = temp_r9;
    if (temp_r9 != ((void *) 0))
    {
      *((void **) (((s8 *) temp_r9) + 0x14C)) = temp_r11;
    }
  }
  else
  {
    *((void **) (((s8 *) temp_r11) + 0x148)) = (void *) (*((void **) (((s8 *) arg0) + 0x148)));
    temp_r9_2 = *((void **) (((s8 *) arg0) + 0x148));
    if (temp_r9_2 != ((void *) 0))
    {
      *((void **) (((s8 *) temp_r9_2) + 0x14C)) = (void *) (*((void **) (((s8 *) arg0) + 0x14C)));
    }
  }
  *((void **) (((s8 *) arg0) + 0x14C)) = (void *) 0;
  *((void **) (((s8 *) arg0) + 0x148)) = (void *) 0;
}

void AddChunkControlToStack(void *arg0, void **arg1) {
    s32 temp_r0;
    void **var_r4;
    void *temp_r9;

    var_r4 = arg1;
    if ((void *) *var_r4 != NULL) {
        do {
            temp_r9 = *var_r4;
            temp_r0 = (*(s32 *)((s8 *)(temp_r9) + (0x10)));
            var_r4 = temp_r9 + 0x10;
        } while (temp_r0 != 0);
    }
    *var_r4 = arg0;
    (*(s32 *)((s8 *)(arg0) + (0x10))) = 0;
}

void fn_80064CD4(void *a, void *b, f32 c) {
    fn_8005A8E4(a, b, c);
}

void GenDebMomAdjFromPos(s32 pad0, s32 pad1, void *arg2) {
    (*(f32 *)((s8 *)(arg2) + (0x10))) = (f32) (2.0f * (*(f32 *)((s8 *)(arg2) + (0))));
    (*(f32 *)((s8 *)(arg2) + (0x18))) = (f32) (2.0f * (*(f32 *)((s8 *)(arg2) + (8))));
}

void GenDebMomAdjFromPosAll(s32 a, s32 b, f32* c)
{
    f32 k = lbl_80195760[0];
    c[4] = c[0] * k;
    c[5] = c[1] * k;
    c[6] = c[2] * k;
}

void GenDebMomAdjFromPosRev(s32 pad0, s32 pad1, void *arg2) {
    (*(f32 *)((s8 *)(arg2) + (0x10))) = (f32) -(*(f32 *)((s8 *)(arg2) + (0)));
    (*(f32 *)((s8 *)(arg2) + (0x18))) = (f32) -(*(f32 *)((s8 *)(arg2) + (8)));
}

void GenDebMomAdjFromSplash(s32 a, s32 b, f32* c)
{
    f32 k = lbl_80195764[0];
    c[4] = c[0] * k;
    c[6] = c[2] * k;
}

void GenDebMomAdjFromAshRock(s32 a, s32 b, f32* c)
{
    f32 k = lbl_80195768[0];
    c[4] = c[0] * k;
    c[6] = c[2] * k;
}

void GenDebMomAdjFromPosRevTree(void *key, struct deb_lifetime_params *effect,
                               struct deb_particle_motion *particle)
{
    f32 x;
    f32 z;
    f32 distance;
    f32 random;
    f32 lifetime;

    x = particle->position.x;
    particle->momentum.x += x * lbl_8019576C[0];
    z = particle->position.z;
    particle->momentum.z += z * lbl_8019576C[0];
    distance = NuFsqrt(x * x + z * z);
    particle->position.y -= distance * lbl_80195770[0];
    random = (f32)rand();
    lifetime = effect->lifetime;
    particle->inverseLifetime = lbl_80195784[0] / (lifetime + lifetime * random / lbl_80195780[0]);
}

/* Retail .rodata 0x80195780..0x801969F8 (stripped/unmatched pool). */
static const u32 unk_80195780[1182] = {
    0x4EB33333, 0x42800000, 0x3F800000, 0x3F7FBE77, 0x43300000, 0x80000000, 0, 0,
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100, 0x42480000, 0x42700000, 0x3F800000, 0, 0,
    0x43300000, 0x80000000, 0, 0, 0, 0, 0x42480000, 0x3FC90FF9,
    0x3F800000, 0, 0xBF800000, 0x3F7D70A4, 0, 0x3F800000, 0x496E666F, 0x20426F78,
    0, 0x43757272, 0x20537063, 0x6C3A203C, 0x6E6F6E65, 0x3E000000, 0x43757272, 0x20537063,
    0x6C3A2025, 0x73000000, 0x50617261, 0x6D733A20, 0x4E6F0000, 0x50617261, 0x6D733A20, 0x59657300,
    0x50617274, 0x69636C65, 0x733A2025, 0x6420284D, 0x61782025, 0x64290000, 0x53656C65, 0x63742054,
    0x7970653A, 0x203C6E6F, 0x6E653E00, 0x53656C65, 0x63742054, 0x7970653A, 0x20257300, 0x536F756E,
    0x64733A20, 0x25642028, 0x4D617820, 0x25642900, 0x25352E32, 0x66000000, 0x3F000000, 0,
    0x3EC00000, 0x80000000, 0x80FF0000, 0x80808080, 0x80404040, 0x53776974, 0x63682054, 0x79706500,
    0x4E6F6E65, 0, 0x53776974, 0x63680000, 0x53776974, 0x6368204F, 0x6E652043, 0x79636C65,
    0, 0x53776974, 0x63682043, 0x6F6E7469, 0x6E756F75, 0x73000000, 0x50726F78, 0x696D6974,
    0x79000000, 0x50726F78, 0x696D6974, 0x79204F6E, 0x65204379, 0x636C6500, 0x50726F78, 0x696D6974,
    0x7920436F, 0x6E74696E, 0x756F7573, 0, 0x54657272, 0x61696E00, 0x54657272, 0x61696E20,
    0x4F6E6520, 0x4379636C, 0x65000000, 0x54657272, 0x61696E20, 0x436F6E74, 0x696E756F, 0x75730000,
    0x4F766572, 0x72696465, 0x204E6F41, 0x6E696D00, 0x4F766572, 0x72696465, 0x20506C61, 0x79000000,
    0x4F766572, 0x72696465, 0x20506C61, 0x79436F6E, 0x74000000, 0x53776974, 0x6368204D, 0x656E7500,
    0x53776974, 0x63682054, 0x7970652E, 0x2E2E0000, 0x53776974, 0x63682049, 0x44000000, 0x53776974,
    0x63682044, 0x656C6179, 0, 0x53776974, 0x63682056, 0x61720000, 0, 0x41A00000,
    0x426F756E, 0x63696E65, 0x73730000, 0x506C6179, 0x65722047, 0x72617600, 0x54656E73, 0x696F6E00,
    0x44616D70, 0x696E6700, 0xBDCCCCCD, 0x3E4CCCCD, 0, 0x3F800000, 0x50617274, 0x69636C65,
    0x20547970, 0x65000000, 0x4E4F4E45, 0, 0x48696768, 0x6C696768, 0x74656420, 0x50617274,
    0x69636C65, 0x20547970, 0x65000000, 0x48696768, 0x6C696768, 0x74656420, 0x50617274, 0x69636C65,
    0x20536574, 0x74696E67, 0x73000000, 0x48696768, 0x6C696768, 0x74656420, 0x50617274, 0x69636C65,
    0x20547970, 0x652E2E2E, 0, 0x50617274, 0x69636C65, 0x73205065, 0x72205365, 0x63000000,
    0x4F6E6C79, 0x204F6E20, 0x4D6F7669, 0x6E670000, 0x41747461, 0x63686564, 0x20506172, 0x7469636C,
    0x65730000, 0x50617274, 0x69636C65, 0x20547970, 0x652E2E2E, 0, 0x48696768, 0x6C696768,
    0x74656420, 0x50746C20, 0x53657474, 0x696E6773, 0x2E2E2E00, 0x536F756E, 0x64205479, 0x70650000,
    0x48696768, 0x6C696768, 0x74656420, 0x536F756E, 0x64205479, 0x70650000, 0x48696768, 0x6C696768,
    0x74656420, 0x536F756E, 0x64205365, 0x7474696E, 0x67730000, 0x48696768, 0x6C696768, 0x74656420,
    0x536F756E, 0x64205479, 0x70652E2E, 0x2E000000, 0x52657065, 0x6174696E, 0x6720536F, 0x756E6400,
    0x52657065, 0x61742045, 0x76657279, 0, 0x536F756E, 0x64205472, 0x69676765, 0x72205469,
    0x6D650000, 0x2825312E, 0x30316629, 0, 0x3F800000, 0x3DCCCCCD, 0x41747461, 0x63686564,
    0x20536F75, 0x6E647300, 0x536F756E, 0x64205479, 0x70652E2E, 0x2E000000, 0x48696768, 0x6C696768,
    0x74656420, 0x536E6420, 0x53657474, 0x696E6773, 0x2E2E2E00, 0x2E000000, 0x616E696D, 0x73000000,
    0x616E6D00, 0x25735C25, 0x732E2573, 0, 0x53617665, 0x64204F4B, 0, 0x46696C65,
    0x20536176, 0x65204572, 0x726F7200, 0x4C6F6164, 0x6564204F, 0x4B000000, 0x46696C65, 0x204C6F61,
    0x64204572, 0x726F7200, 0x50726573, 0x656E7400, 0x4E6F7420, 0x50726573, 0x656E7400, 0x50533220,
    0x43617264, 0, 0x4E6F7420, 0x61205053, 0x32204361, 0x72640000, 0x466F726D, 0x61747465,
    0x64000000, 0x4E6F7420, 0x466F726D, 0x61747465, 0x64000000, 0x53706163, 0x65203D20, 0x25303564,
    0, 0x536C6F74, 0x73205573, 0x6564203D, 0x20253032, 0x64000000, 0x54686973, 0x20697320,
    0x736C6F74, 0x20256400, 0x53617665, 0x20457272, 0x6F720000, 0x4C6F6164, 0x20457272, 0x6F720000,
    0x44656C65, 0x7465204F, 0x4B000000, 0x44656C65, 0x74652045, 0x72726F72, 0, 0x556E666F,
    0x726D6174, 0x204F4B00, 0x556E666F, 0x726D6174, 0x20466169, 0x6C000000, 0x466F726D, 0x6174204F,
    0x4B000000, 0x466F726D, 0x61742046, 0x61696C00, 0x4B657943, 0x61726420, 0x57726974, 0x65204F4B,
    0, 0x4B657943, 0x61726420, 0x57726974, 0x65204661, 0x696C0000, 0x4B657943, 0x61726420,
    0x43686563, 0x6B204F4B, 0, 0x4B657943, 0x61726420, 0x43686563, 0x6B204661, 0x696C0000,
    0x4D656D6F, 0x72792043, 0x61726420, 0x54657374, 0x204D656E, 0x75000000, 0x43617264, 0x20507265,
    0x73656E74, 0x20546573, 0x74000000, 0x43617264, 0x20547970, 0x65205465, 0x73740000, 0x43617264,
    0x20466F72, 0x6D617420, 0x54657374, 0, 0x43617264, 0x20467265, 0x65205370, 0x61636500,
    0x43617264, 0x20536C6F, 0x74732055, 0x73656400, 0x43617264, 0x20536176, 0x6520536C, 0x6F742030,
    0, 0x43617264, 0x204C6F61, 0x6420536C, 0x6F742030, 0, 0x43617264, 0x2044656C,
    0x65746520, 0x536C6F74, 0x20300000, 0x43617264, 0x20536176, 0x6520536C, 0x6F742031, 0,
    0x43617264, 0x204C6F61, 0x6420536C, 0x6F742031, 0, 0x43617264, 0x2044656C, 0x65746520,
    0x536C6F74, 0x20310000, 0x466F726D, 0x61742043, 0x61726400, 0x556E666F, 0x726D6174, 0x20436172,
    0x64000000, 0x57726974, 0x65204B65, 0x79436172, 0x64000000, 0x43686563, 0x6B204B65, 0x79436172,
    0x64000000, 0x4F707469, 0x6F6E7300, 0x41747461, 0x63686564, 0x20506172, 0x7469636C, 0x65732E2E,
    0x2E000000, 0x41747461, 0x63686564, 0x20536F75, 0x6E64732E, 0x2E2E0000, 0x426F756E, 0x63696E65,
    0x73732E2E, 0x2E000000, 0x53776974, 0x63682050, 0x726F7065, 0x72746965, 0x732E2E2E, 0,
    0x53617665, 0x20506172, 0x616D7300, 0x4C6F6164, 0x20506172, 0x616D7300, 0x44756D70, 0x20437562,
    0x65204D61, 0x70000000, 0x4D656D6F, 0x72792043, 0x61726420, 0x54657374, 0x20426564, 0x2E2E2E00,
    0x3F000000, 0x3F800000, 0x3E800000, 0x3E800000, 0x3F000000, 0x416E696D, 0x20456469, 0x746F7200,
    0, 0x3F800000, 0x42480000, 0x3F800000, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763,
    0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69,
    0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0xBF800000,
    0xBF800000, 0x3F800000, 0x3F800000, 0xBF800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000,
    0xBF800000, 0x3F800000, 0x3F800000, 0xBF800000, 0xBF800000, 0x3F800000, 0xBF800000, 0xBF800000,
    0xBF800000, 0x3F800000, 0xBF800000, 0xBF800000, 0x3F800000, 0x3F800000, 0xBF800000, 0xBF800000,
    0x3F800000, 0xBF800000, 0xBF800000, 0xBF800000, 0xBF800000, 0xBF800000, 0xBF800000, 0x3F800000,
    0xBF800000, 0xBF800000, 0xBF800000, 0xBF800000, 0x3F800000, 0xBF800000, 0xBF800000, 0x3F800000,
    0x3F800000, 0xBF800000, 0xBF800000, 0x3F800000, 0x3F800000, 0xBF800000, 0x3F800000, 0x3F800000,
    0xBF800000, 0xBF800000, 0x3F800000, 0x3F800000, 0xBF800000, 0x3F800000, 0x3F800000, 0x3F800000,
    0x3F800000, 0xBF800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0xBF800000, 0x3F800000,
    0x3F800000, 0x3F800000, 0xBF800000, 0x3F800000, 0xBF800000, 0xBF800000, 0x3F800000, 0x3F800000,
    0, 0, 0, 0x3F800000, 0, 0, 0, 0x3F800000,
    0, 0x2E2E2F67, 0x616D6561, 0x70692E6C, 0x65676F67, 0x632F6761, 0x6D656C69, 0x622F6E67,
    0x635F6F62, 0x6A2F2E2E, 0x2F656462, 0x6974732E, 0x63000000, 0x65646269, 0x74734761, 0x6D65536F,
    0x756E6420, 0x7461626C, 0x65206861, 0x73206F76, 0x6572666C, 0x6F776564, 0x202D2069, 0x6E637265,
    0x61736520, 0x45445F4D, 0x41585F53, 0x4F554E44, 0x5320696E, 0x20656462, 0x6974732E, 0x68202863,
    0x75727265, 0x6E746C79, 0x20256400, 0x3F000000, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763,
    0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69,
    0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x3F800000,
    0x2E000000, 0x62726964, 0x67650000, 0x62726900, 0x25735C25, 0x732E2573, 0, 0x53617665,
    0x64204F4B, 0, 0x46696C65, 0x20536176, 0x65204572, 0x726F7200, 0x4C6F6164, 0x6564204F,
    0x4B000000, 0x506F7374, 0x2053656C, 0x65637400, 0x4E6F6E65, 0, 0x506C616E, 0x6B205365,
    0x6C656374, 0, 0x506C616E, 0x6B20436F, 0x756E7400, 0x506F7374, 0x20496E74, 0x65727661,
    0x6C000000, 0x526F7065, 0x20436F6C, 0x6F757200, 0x43300000, 0x80000000, 0x437F0000, 0x42726964,
    0x67652050, 0x726F7065, 0x72746965, 0x73000000, 0x54656E73, 0x696F6E00, 0x44616D70, 0,
    0x47726176, 0x69747900, 0x506C7277, 0x65696768, 0x74000000, 0x526F7065, 0x20486569, 0x67687400,
    0x53746162, 0x696C6974, 0x79000000, 0x526F7065, 0x20436F6C, 0x6F75722E, 0x2E2E0000, 0,
    0x3F800000, 0xBDCCCCCD, 0x3E4CCCCD, 0x41200000, 0x40000000, 0x44706164, 0x204D6F64, 0x65000000,
    0x42726964, 0x6765204F, 0x7269656E, 0x74000000, 0x42726964, 0x67652053, 0x697A6500, 0x4F707469,
    0x6F6E7300, 0x506C616E, 0x6B20496E, 0x7374616E, 0x63652E2E, 0x2E000000, 0x506F7374, 0x20496E73,
    0x74616E63, 0x652E2E2E, 0, 0x506C616E, 0x6B20436F, 0x756E7473, 0x2E2E2E00, 0x44706164,
    0x204D6F64, 0x652E2E2E, 0, 0x42726964, 0x67652050, 0x726F7065, 0x72746965, 0x732E2E2E,
    0, 0x53617665, 0x20427269, 0x64676573, 0, 0x4C6F6164, 0x20427269, 0x64676573,
    0, 0, 0, 0x3E3851EC, 0x3DCCCCCD, 0xBC23D70A, 0x40800000, 0x3F000000,
    0x496E666F, 0x20426F78, 0, 0x506C616E, 0x6B20496E, 0x73743A20, 0x3C6E6F6E, 0x653E0000,
    0x506C616E, 0x6B20496E, 0x73743A20, 0x25730000, 0x506F7374, 0x20496E73, 0x743A203C, 0x6E6F6E65,
    0x3E000000, 0x506F7374, 0x20496E73, 0x743A2025, 0x73000000, 0x506C616E, 0x6B732028, 0x496E7465,
    0x7276616C, 0x293A2025, 0x64202825, 0x64290000, 0x55736564, 0x3A202564, 0x2F256400, 0x25352E32,
    0x66000000, 0x3F000000, 0, 0xBF800000, 0x43300000, 0, 0x451C4000, 0x3DCCCCCD,
    0x41A00000, 0x459C4000, 0x40A00000, 0x3F000000, 0x3F800000, 0x42726964, 0x67652045, 0x6469746F,
    0x72000000, 0x3F800000, 0x437F0000, 0x3E000000, 0x3F800000, 0, 0x2E2E2F6E, 0x75326170,
    0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0,
    0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74,
    0x65642100, 0, 0x3FC00000, 0x3F800000, 0x43300000, 0x80000000, 0x3FA00000, 0x3E800000,
    0x3F99999A, 0x3FE1999A, 0x46800000, 0x80000000, 0x80FF0000, 0x80808080, 0x80404040, 0x496E7374,
    0x616E6365, 0x2053656C, 0x65637400, 0x4E6F6E65, 0, 0x436C756D, 0x70205369, 0x7A657300,
    0x4D696E20, 0x4D6F6465, 0x6C205369, 0x7A650000, 0x4D617820, 0x4D6F6465, 0x6C205369, 0x7A650000,
    0x42656E64, 0x20486569, 0x67687400, 0, 0x40A00000, 0x3DCCCCCD, 0x411E6666, 0x436C756D,
    0x70204172, 0x65612054, 0x79706500, 0x4C656761, 0x63790000, 0x43697263, 0x6C650000, 0x53717561,
    0x72650000, 0x47726964, 0, 0x436C756D, 0x70204469, 0x73747269, 0x62757469, 0x6F6E0000,
    0x52616E64, 0x6F6D0000, 0x4C696E65, 0x61720000, 0x42656C6C, 0x20437572, 0x76650000, 0x436C756D,
    0x70204661, 0x64696E67, 0, 0x53746172, 0x74206F66, 0x20466164, 0x65000000, 0x2825312E,
    0x30316629, 0, 0x456E6420, 0x6F662046, 0x61646500, 0, 0x42C80000, 0x3DCCCCCD,
    0x436C756D, 0x70205465, 0x72726169, 0x6E696E67, 0, 0x436C756D, 0x70205469, 0x6C74696E,
    0x67000000, 0x54657272, 0x61696E69, 0x6E67204F, 0x66667365, 0x74000000, 0xBF800000, 0x40000000,
    0x436C756D, 0x70205072, 0x6F706572, 0x74696573, 0, 0x436C756D, 0x70205369, 0x7A65732E,
    0x2E2E0000, 0x436C756D, 0x70204172, 0x65612054, 0x7970652E, 0x2E2E0000, 0x436C756D, 0x70204469,
    0x73747269, 0x62757469, 0x6F6E2E2E, 0x2E000000, 0x436C756D, 0x70204661, 0x64696E67, 0x2E2E2E00,
    0x436C756D, 0x70205465, 0x72726169, 0x6E696E67, 0x2E2E2E00, 0x57696E64, 0, 0x436F6C6C,
    0x69646520, 0x77697468, 0x20506C61, 0x79657200, 0x3C23D70A, 0x3FFEB852, 0x436C756D, 0x70204D6F,
    0x64650000, 0x57696E64, 0x204D6F64, 0x65000000, 0x46616465, 0x64205374, 0x61746963, 0x204D6F64,
    0x65000000, 0x496E6469, 0x76696475, 0x616C2046, 0x53204D6F, 0x64650000, 0x44706164, 0x204D6F64,
    0x65000000, 0x436C756D, 0x70205369, 0x7A650000, 0x436C756D, 0x70205469, 0x6C740000, 0,
    0, 0x3F800000, 0x3E4CCCCD, 0x3F800000, 0, 0x41700000, 0x41C80000, 0x2E2E2F67,
    0x616D6561, 0x70692E6C, 0x65676F67, 0x632F6761, 0x6D656C69, 0x622F6E67, 0x635F6F62, 0x6A2F2E2E,
    0x2F656467, 0x72612E63, 0, 0x496E7375, 0x66666963, 0x69656E74, 0x20627566, 0x66657220,
    0x73706163, 0x6520746F, 0x206C6F61, 0x64206772, 0x61737320, 0x64617461, 0, 0x3F800000,
    0x3E4CCCCD, 0x3FE1999A, 0x41700000, 0x41C80000, 0, 0x41A00000, 0x3D4CCCCD, 0x2E000000,
    0x67726173, 0x73000000, 0x67726100, 0x25735C25, 0x732E2573, 0, 0x53617665, 0x64204F4B,
    0, 0x46696C65, 0x20536176, 0x65204572, 0x726F7200, 0x4C6F6164, 0x6564204F, 0x4B000000,
    0x4F707469, 0x6F6E7300, 0x436C756D, 0x70204D6F, 0x64652E2E, 0x2E000000, 0x436C756D, 0x70205072,
    0x6F706572, 0x74696573, 0x2E2E2E00, 0x44706164, 0x204D6F64, 0x652E2E2E, 0, 0x436F7079,
    0x20436C75, 0x6D700000, 0x44697363, 0x61726420, 0x436F7079, 0, 0x53617665, 0x20477261,
    0x73730000, 0x4C6F6164, 0x20477261, 0x73730000, 0xBF800000, 0, 0x43300000, 0,
    0x459C4000, 0x3F800000, 0x3DCCCCCD, 0x41200000, 0x496E666F, 0x20426F78, 0, 0x436F7079,
    0x20436C75, 0x6D70204D, 0x6F646500, 0x43757272, 0x20496E73, 0x743A203C, 0x6E6F6E65, 0x3E000000,
    0x43757272, 0x20496E73, 0x743A2025, 0x73000000, 0x436C756D, 0x70205369, 0x7A653A20, 0x25642F25,
    0x64000000, 0x436C756D, 0x70205369, 0x7A653A20, 0x2D000000, 0x42617365, 0x2053697A, 0x653A2025,
    0x302E3266, 0, 0x436C756D, 0x70205369, 0x7A653A20, 0x25640000, 0x55736564, 0x3A202564,
    0x2F25642C, 0x25642F25, 0x64000000, 0x44706164, 0x204D6F64, 0x653A2053, 0x697A6500, 0x44706164,
    0x204D6F64, 0x653A2054, 0x696C7400, 0x25352E32, 0x66000000, 0x3F000000, 0, 0x3E000000,
    0, 0x42756666, 0x6572204F, 0x76657266, 0x6C6F7700, 0x3F000000, 0x3F800000, 0x47726173,
    0x73204564, 0x69746F72, 0, 0x3F000000, 0x3F800000, 0,
};

void fn_80065820(f32 minDist)
{
    s32 i;
    f32 dist;

    if (lbl_80408488 == NULL) {
        return;
    }
    if (lbl_8040AEC8 != -1) {
        dist = DebSetDistSq(lbl_8040AEC8);
        if (dist == lbl_80195808[0]) {
            return;
        }
    }
    lbl_8040AEC8 = -1;
    lbl_8040AEBC = -1;
    for (i = 0; i < lbl_80408488->numspecial; i++) {
        dist = DebSetDistSq(i);
        if (minDist < lbl_80195808[0] || dist < minDist) {
            lbl_8040AEC8 = i;
            minDist = dist;
        }
    }
    if (lbl_8040AEC8 != -1) {
        for (i = 0; i < 64; i++) {
            if (lbl_8038E840[i].unk0 == lbl_8040AEC8) {
                lbl_8040AEBC = i;
                break;
            }
        }
    }
}

void fn_800659B8(s32 set, s32 index) {
    s32 i;

    for (i = index; i < lbl_8038E840[set].count1 - 1; i++) {
        lbl_8038E840[set].x1[i] = lbl_8038E840[set].x1[i + 1];
        lbl_8038E840[set].f1[i] = lbl_8038E840[set].f1[i + 1];
        lbl_8038E840[set].v1[i] = lbl_8038E840[set].v1[i + 1];
        strcpy(lbl_8038E840[set].names1[i], lbl_8038E840[set].names1[i + 1]);
    }
    lbl_8038E840[set].count1--;
}

void fn_80065AE0(s32 set, s32 index) {
    s32 i;

    for (i = index; i < lbl_8038E840[set].count2 - 1; i++) {
        lbl_8038E840[set].a2[i] = lbl_8038E840[set].a2[i + 1];
        lbl_8038E840[set].b2[i] = lbl_8038E840[set].b2[i + 1];
        lbl_8038E840[set].c2[i] = lbl_8038E840[set].c2[i + 1];
        lbl_8038E840[set].v2[i] = lbl_8038E840[set].v2[i + 1];
        strcpy(lbl_8038E840[set].names2[i], lbl_8038E840[set].names2[i + 1]);
    }
    lbl_8038E840[set].count2--;
}
