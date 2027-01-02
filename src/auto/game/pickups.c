#include "game/pickups.h"
#include "numath/VuMath.h"

#include "lsw/aiscript.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/nudlisttypes.h"

extern s32 lbl_804093C8;
extern f32 lbl_80409A08;

extern u32 lbl_803E04B4[];
extern f32 lbl_80408E9C;
struct PickupFadeView { char unk0[0x144]; f32 fade144; };
struct PickupFadeOwner { char unk0[0xeec]; struct PickupFadeView* view; };
extern s32 lbl_80409488;
void *AddGameMessage(char* fmt, s32 value, s32 a, s32 r, s32 g, s32 b, s32 alpha, f32 x, f32 y, f32 z);
struct PickupMtx { f32 m[16]; };
struct PickupVec { f32 x, y, z; };
struct PickupGlobalView { char unk0[0x19C]; s32 mode19C; };
extern struct PickupGlobalView* lbl_80409410;
extern f32 lbl_80409A10;
extern f32 lbl_80409A1C;
extern f32 lbl_80409A20;
extern f32 lbl_80409A24;
void NuMtxPreScale(struct PickupMtx* mtx, struct PickupVec* scale);
extern f32 lbl_80409A28;
f32 fn_8000CB50(void* pos);
void NuCosApprox(s32 value);
void fn_8006DD1C(char* name, void* pos);
struct PickupCollectDef { char unk0[0x14]; f32 height14; char unk18[4]; s32 award; char unk20[2]; u8 flags; char unk23[0xd]; f32 radius; };
extern struct PickupCollectDef lbl_801E15E8[];
struct PickupHeight { f32 height; char unk4[0x30]; };
extern struct PickupHeight lbl_801E1614[];
extern s32 lbl_80348074[];
extern u16 lbl_8040B05C;
extern u16 lbl_8040B05E;
extern struct PickupHeight lbl_801E15FC[];
extern void NuVecSub(void *, void *, void *);
extern f32 fn_8000ED40(f32);
extern f32 fn_8005A470(void *, s32, f32, f32);
extern s32 FindAnglesZX(s32 *, s32, s32);
struct PickupMaskBits { char unk0[0x50]; u64 bits[4]; u16 mask70; };
struct PickupMaskPool {
    char unk0[0x1b4];
    struct PickupMaskBits *bits;
    char unk1b8[0x558];
    s32 state710;
    struct NUPICKUP_s *listA;
    char unk718[0x18];
    struct NUPICKUP_s *listB;
    char unk734[0x14];
    s32 countB;
    s32 countA;
};
extern s32 fn_8013D550(struct NUPICKUPPOOL_s *);
extern void NuVecAdd(struct PickupVec *, struct PickupVec *, void *);
extern void NuVecScale(struct PickupVec *, struct PickupVec *, f32);
extern void fn_8006DCD4(char *, struct PickupVec *);
extern void AddGameDebris(void *, s32, void *);
static inline void pickup_expand(struct PickupVec *out, struct PickupVec *in, f32 r)
{
    out->x = in->x + r;
    out->y = in->y + r;
    out->z = in->z + r;
}
static inline void pickup_contract(struct PickupVec *out, struct PickupVec *in, f32 r)
{
    out->x = in->x - r;
    out->y = in->y - r;
    out->z = in->z - r;
}
struct PickupFindActor {
    char unk0[0x90];
    char collision[0x2c];
    f32 valueBC;
    char unkC0[0xc8];
    struct PickupVec min, max;
    char unk1A0[0x50];
    f32 value1F0;
};
extern s32 SphereSphereOverlapScaleY(void *, f32, f32, f32, f32, void *);
extern u8 lbl_803EAF84[];
struct PickupCollectOwner { char unk0[0x61c]; s32 *handle; };
struct PickupCollectActor { char unk0[0xeec]; struct PickupCollectOwner *owner; };
extern void fn_8013DF98(struct NUPICKUP_s *, void *, s32);
extern void PickupHitPoint(void *, struct NUPICKUP_s *);
extern void PickupMiniPiece(struct NUPICKUP_s *);
extern void NewBuzz(s32, f32);
extern f32 lbl_801AED54[];
static inline s32 pickup_collect(struct NUPICKUP_s *p, struct PickupFindActor *actor)
{
    s32 collected = 1;
    switch (p->kind3E) {
    case 0: case 1: case 2:
        fn_8013DF98(p, actor, lbl_801E15E8[p->kind3E].award);
        break;
    case 4:
        PickupHitPoint(actor, p);
        break;
    case 5:
        PickupMiniPiece(p);
        NewBuzz(*((struct PickupCollectActor *)actor)->owner->handle, lbl_801AED54[0]);
        break;
    }
    return collected;
}
struct PickupHeartOwner {
    char unk0[0x61c];
    s32 *handle;
    char unk620[0xe8];
    f32 value708;
    char unk70c[0x24];
    f32 value730;
    char unk734[0xa3];
    u8 hearts;
};
struct PickupHeartActor {
    char unk0[0x78];
    struct PickupVec velocity;
    char unk84[0x57d];
    s8 state601;
    char unk602[0x22];
    u16 rotX, rotY;
    char unk628[0x8c4];
    struct PickupHeartOwner *owner;
    char unkef0[0x194];
    u8 total;
    s8 held;
};
struct PickupEffectOwner { char unk0[8]; struct PickupEffectSub *sub8; };
struct PickupEffectSub { char unk0[0x474]; s32 sound474; };
struct PickupLoopPool { char unk0[0x1b8]; void *effect1B8; char unk1BC[0x554]; s32 state710; };
extern u8 lbl_801D59D6[];
extern f32 lbl_803E04B0[];
extern u8 lbl_803EAF84[];
extern s32 NuRndrHackWaterLevel[];
extern s32 gCameraState[];
extern f32 lbl_80408F00;
extern f32 lbl_80409A30;
extern s16 lbl_80409A34;
extern f32 lbl_80409A38;
extern f32 NuFmod(f32, f32);
extern f32 NuSinApprox(s32);
extern f32 fn_8000CD08(void *, s32 *, s32);
extern s32 fn_80063E40(s32, void *, s32, s32, s32);
extern s32 ParticlesPerSecond(f32, f32);
extern void AddGameDebrisMom(void *, s32, struct NUPICKUP_s *, s32, struct PickupVec *);
extern f32 NuVecDot(struct PickupVec *, struct PickupVec *);
extern void NuVecRotateX(struct PickupVec *, struct PickupVec *, u16);
extern void NuVecRotateY(struct PickupVec *, struct PickupVec *, u16);
extern void AddGameDebrisMom(void *, s32, struct NUPICKUP_s *, s32,
                        struct PickupVec *);
extern struct PickupVec lbl_801D5970[];
extern s32 lbl_8040AFB8;
struct PickupCoinDef {
    char unk0[0x20];
    s16 effect;
    char unk22[0x12];
};
struct PickupCoinPool {
    char unk0[0x774];
    s32 handles[1][4];
};
struct PickupCoinOwner {
    char unk0[0x140];
    s32 award;
    char unk144[0x4d8];
    s32 *handle;
};
struct PickupCoinActor {
    char unk0[0x284];
    s8 player;
    char unk285[0xc67];
    struct PickupCoinOwner *owner;
};
struct PickupCoinEffect {
    char unk0[0x93];
    u8 mode;
};
extern void *gPlayerPointers[];
extern s32 lbl_8040948C, lbl_80409490, lbl_80409494;
extern f32 lbl_804094AC, lbl_804094B0, lbl_804094B8, lbl_804094D0, lbl_80409504;
extern f32 lbl_80409518[], lbl_80409A0C, lbl_8040B0D0, lbl_8040B1C4;
static inline void pickup_coin_sound(s32 *handle, f32 value) {
    NewBuzz(*handle, value);
}
struct PickupLoadRecord {
    struct PickupVec pos, oldPos;
    s32 link18, link1C;
    f32 baseY;
    char unk24[0xe];
    u16 room32, room34;
    s16 room36;
    u8 flags, active, value3a;
    char unk3b[3];
    s8 kind;
    char unk3f;
};
struct PickupLoadPool {
    char unk0[0x714];
    struct PickupLoadRecord *data;
    s32 buffer718;
    struct NUPICKUP_s *groups[6];
    s32 counts[6];
    s32 count;
};
extern void NuStrCat(char *, char *);
extern s32 EdFileOpen(char *, s32);
extern void EdFileClose(void);
extern f32 EdFileReadFloat(void);
extern s32 EdFileReadInt(void);
extern s16 EdFileReadShort(void);
extern s8 EdFileReadChar(void);
extern void fn_8006F7E0(s32);
extern void fn_8006F8A8();
extern s32 lbl_80408FE0;
extern f32 lbl_80409A2C;
struct PickupPlayerView {
    char unk0[0x28F];
    u8 flag28F;
    char unk290[0xDF4];
    u8 count1084;
    s8 count1085;
};
struct PickupForceView {
    char unk0[0x122];
    s16 kind122;
    char unk124[4];
    s32 flag128;
    char unk12C[0xC8];
};
extern struct PickupPlayerView *gPlayer1Pointer[];
extern u8 gDifficulty[];
extern s32 lbl_80408888;
extern struct PickupForceView *lbl_8040AEFC;
extern s32 lbl_8040AFB8;
extern s32 qrand(void);
struct PickupDrawDef { char unk0[0x22]; u8 flags; char unk23; void *special; char unk28[0xc]; };
struct PickupDrawCtx { f32 m[12]; };
struct PickupDrawSub { char unk0[0x42]; u8 alpha; };
struct PickupDrawView { char unk0[0x1a8]; struct PickupDrawSub *sub; };
extern f32 MenuHeader[];
extern s32 lbl_80408EA8;
extern u8 *lbl_80408F94;
extern f32 lbl_8040904C;
extern s32 NuSpecialExists(void *);
extern void fn_8000DDD0(void *, s32);
extern void fn_8000DD40(void *, s32);
extern void fn_8000E3C0(void *, s32);
extern void NuMtxTranslate(void *, void *);
extern s8 NuSpecialDrawAt(void *, void *);
extern void fn_80027C58(struct PickupVec *, s32, s32, s32, s32, f32);
struct PickupFlagPlayer { char unk0[0x20C]; s32 flags20C; };
struct PickupDropActor { char unk0[0x30]; f32 pos[3]; char unk3C[0xE6]; s16 kind122; char unk124[4]; s32 flags128; };
#define gFlagPlayers ((struct PickupFlagPlayer **)gPlayer1Pointer)
static inline s32 pickup_player_ready(struct PickupFlagPlayer *pl)
{
    s32 r = 0;
    if (pl != NULL && (pl->flags20C & 0x1000000))
        r = 1;
    return r;
}
struct PickupVec3 { f32 x, y, z; };
extern s8 NuPortalWhichRoom(void *, void *);
struct PickupCoin {
    struct PickupVec3 pos;
    struct PickupVec3 posC;
    s32 link18;
    s32 link1C;
    f32 baseY;
    f32 previousY;
    f32 value28;
    f32 value2C;
    u16 angle30;
    u16 word32;
    u16 word34;
    s16 kind36;
    u8 flags38;
    u8 active39;
    u8 unk3A;
    u8 unk3B;
    u8 enabled3C;
    u8 unk3D;
    s8 kind3E;
    s8 room3F;
};
struct PickupStopActor { char unk0[0x30]; struct PickupVec3 pos; char unk3C[0xE6]; s16 kind122; char unk124[4]; u32 flags128; };
#define COIN_POOL ((struct NUPICKUPPOOL_s *)lbl_80409410)
#define COIN_PORTAL (*(void **)((u8 *)lbl_80409410 + 0x1C0))
void MiniKitDetector(s32 value);

void InitPickups(struct NUPICKUPPOOL_s* pool)
{
    s32 i = 0, j;
    if (pool->state710 == 0) {
        for (; i < 6; i++) {
            for (j = 0; j < pool->counts[i]; j++) {
                pool->groups[i][j].active39 = 1;
                pool->groups[i][j].flags38 |= 0x1c;
                pool->groups[i][j].value2C = 0.0f;
            }
        }
        if (lbl_804093C8 == 3)
            lbl_80409A08 = 128.0f;
        else
            lbl_80409A08 = 16.0f;
    }
}

s32 fn_8013C6EC(struct NUPICKUPVISUAL_s* visual)
{
    struct PickupMtx mtx;
    struct PickupVec scale;

    if (lbl_80409410->mode19C == 3)
        scale.x = lbl_80409A1C;
    else if (lbl_80409410->mode19C == 10)
        scale.x = lbl_80409A20;
    else
        scale.x = lbl_80409A24;
    scale.x *= 1.0f - visual->value100 / lbl_80409A10;
    if (scale.x > 0.0f) {
        scale.z = scale.x;
        scale.y = scale.x;
        mtx = *(struct PickupMtx*)visual;
        NuMtxPreScale(&mtx, &scale);
    }
    return 0;
}

#define NuCosApprox ((s32 (*)(s32))NuCosApprox)
#define fn_8000CB50 ((f32 (*)(s32))fn_8000CB50)
#define fn_8006DD1C ((s32 (*)(s32 *, void *))fn_8006DD1C)

/* PartImpact_Brick's pickup name: retail emits it ahead of every other string. */
static const char pickup_lego_single[] = "LegoSingle";

void PartImpact_Coin(void *arg0) {
    f32 temp_f31;
    f32 var_f1;

    if (((s32) lbl_8040AFB8 == 0) && (temp_f31 = 0.0f, ((lbl_80409A2C <= temp_f31))) && (var_f1 = fn_8000CB50(arg0 + 0x80), ((var_f1 > temp_f31) != 0))) {
        if (var_f1 > 1.5f) {
            var_f1 = 1.5f;
        }
        NuCosApprox((s32) (((1.5f - var_f1) / 1.5f) * 16384.0f));
        if ((s32) lbl_80408FE0 != 0) {
            fn_8006DD1C("PickupCoin", arg0 + 0x30);
            lbl_80409A2C = 0.1f;
            return;
        }
        if ((s16) (*(s16 *)((s8 *)(arg0) + (0x122))) == 0xDC) {
            fn_8006DD1C((s32 *)"CoinDropS", arg0 + 0x30);
            return;
        }
        fn_8006DD1C((s32 *)"CoinDropG", arg0 + 0x30);
    }
}

#define RANDOM_BELOW_(count) (qrand_() / (0xFFFF / (count) + 1))

extern PICKUPTYPE pickuptable[] asm("lbl_801E15E8");
extern void AddCoinEffects(pickup_s *pickup, GameObject_s *obj, int value) asm("fn_8013DF98");
extern GameObject_s *Player[MAX_PLAYERS] asm("gPlayer1Pointer");
extern int qrand_(void) asm("qrand");

void PartStolen_Coin(PART_s *part) {
    pickup_s pickup;
    int human[2];
    GameObject_s *obj;

    if (part->state.bits.seen) {
        human[0] = Player[0] && Player[0]->api.is_player;
        human[1] = Player[1] && Player[1]->api.is_player;
        if (human[0] && human[1]) {
            obj = Player[RANDOM_BELOW_(2)];
        } else if (human[0]) {
            obj = Player[0];
        } else if (human[1]) {
            obj = Player[1];
        } else {
            obj = 0;
        }
        if (obj) {
            if (part->i_obj == OBJ_SILVER_COIN1) {
                pickup.type = PICKUP_SILVER_COIN;
            } else if (part->i_obj == OBJ_GOLD_COIN1) {
                pickup.type = PICKUP_GOLD_COIN;
            } else {
                pickup.type = PICKUP_BLUE_COIN;
            }
            pickup.pos = *(NUVEC *)&part->mtx._30;
            AddCoinEffects(&pickup, obj, pickuptable[pickup.type].value);
        }
    }
}

void PartStop_Coin(struct PickupStopActor *actor) {
    struct NUPICKUPPOOL_s *pool = COIN_POOL;
    if (pool->state710 == 0) {
        struct PickupCoin *p;
        s16 k;
        s8 room;
        u32 zero;
        p = (struct PickupCoin *)pool->buffers[1] + pool->state750++;
        if (pool->state750 >= lbl_80408888)
            pool->state750 = 0;
        p->active39 = 1;
        k = actor->kind122;
        if (k == 0xDC)
            p->kind3E = 0;
        else if (k == 0xE0)
            p->kind3E = 1;
        else
            p->kind3E = 2;
        p->unk3A = 0;
        zero = 0;
        p->unk3D = zero;
        p->unk3B = zero;
        p->angle30 = zero;
        p->posC = p->pos = actor->pos;
        p->baseY = p->pos.y - lbl_801E15E8[p->kind3E].height14;
        p->enabled3C = 1;
        p->word32 = zero;
        p->word34 = zero;
        p->kind36 = -1;
        if (COIN_PORTAL != NULL)
            room = NuPortalWhichRoom(COIN_PORTAL, p);
        else
            room = -1;
        p->room3F = room;
        p->link18 = 0;
        p->previousY = p->pos.y;
        p->link1C = 0;
        p->value28 = 5.0f;
        p->flags38 = 0x1E;
        actor->flags128 &= 0x7FFFFFFF;
    }
}

/* Pool of asm-only fn_8013CBAC (retail .rodata 0x801AECB4..0x801AECCC). */
static const char unk_801AECB4[] = "CoinsLand";

static const u32 unk_801AECC0[3] = { 0x3F800000, 0xC0C00000, 0x3DCCCCCD };

struct NUPICKUP_s *fn_8013E190(struct PickupFindActor *actor, s32 entries, s32 n, s32 rooms, f32 radius)
{
    struct PickupVec max, min;
    s32 i = 0;
    s32 cursor = entries;
    pickup_expand(&max, &actor->max, radius);
    pickup_contract(&min, &actor->min, radius);
    for (; i < n; i++, cursor += 0x40) {
        struct NUPICKUP_s *p = (void *)cursor;
        struct PickupVec *pos = (void *)p;
        if (p->active39 && p->enabled3C && (!rooms || p->kind36 == -1 || lbl_803EAF84[p->kind36])) {
            if (pos->x < max.x && pos->x > min.x && pos->z < max.z && pos->z > min.z && pos->y < max.y && pos->y > min.y && SphereSphereOverlapScaleY(p, radius, radius, actor->valueBC, actor->value1F0, actor->collision)) {
                *(struct PickupVec *)((char *)p + 0xc) = *pos;
                if (p->link1C)
                    ((struct NUPICKUP_s *)p->link1C)->link18 = p->link18;
                if (p->link18)
                    ((struct NUPICKUP_s *)p->link18)->link1C = p->link1C;
                return p;
            }
        }
    }
    return 0;
}

void SetupPickupList(struct NUPICKUP_s *base, s32 count, s32 offsets)
{
    s32 i = 0;
    if (!offsets) {
        for (; i < count; i++) {
            struct NUPICKUP_s *p = &base[i];
            if (p->link18 < 0) p->link18 = 0;
            else p->link18 = (s32)&base[p->link18];
            if (p->link1C < 0) p->link1C = 0;
            else p->link1C = (s32)&base[p->link1C];
        }
    } else {
        if (i < count) {
            s32 zero = 0;
            struct NUPICKUP_s *p = base;
            do {
                if (p->link18 < 0) p->link18 = zero;
                else p->link18 += (s32)base;
                if (p->link1C < 0) p->link1C = zero;
                else p->link1C += (s32)base;
                p++;
            } while (++i < count);
        }
    }
    if (base) {
        if ((u8)base->kind3E <= 2) {
            for (i = 0; i < count; i++, base++) {
                base->previousY = base->y;
                if (base->kind3E > 2) base->kind3E = 2;
            }
        } else {
            for (i = 0; i < count; i++, base++) base->previousY = base->y;
        }
    }
}

extern void *memset();

void SetupTypePointers(struct NUPICKUPPOOL_s* pool)
{
    s32 i = 0;
    s32 j;
    struct NUPICKUP_s* p;

    memset(pool->counts, 0, sizeof(pool->counts));
    *(s32*)((char*)pool + 0x74c) = i;
    for (; i < 0x100; i++) {
        s8 kind = *(s8*)((char*)((struct NUPICKUP_s*)pool->buffers[0] + i) + 0x3e);
        if (kind != -1) {
            pool->counts[kind]++;
            (*(s32*)((char*)pool + 0x74c))++;
        }
    }
    *(s32*)((char*)pool + 0x728) = 0;
    pool->groups[0] = (struct NUPICKUP_s*)pool->buffers[0];
    for (i = 0; i <= 5; i++) {
        p = (struct NUPICKUP_s*)pool->buffers[0];
        j = 0;
        while (*(s8*)((char*)p + 0x3e) != i && j < 0x100) {
            p++;
            j++;
        }
        if (j == 0x100 || p == NULL)
            pool->groups[i] = NULL;
        else
            pool->groups[i] = p;
    }
}

extern void *memset();

#define PICKUP_LOAD_RECORD                                                     \
    ((struct PickupLoadRecord *)(offset + (s32)pool->data))
s32 fn_8013D550(struct NUPICKUPPOOL_s *arg0) {
    s32 minimumVersion;
    struct PickupLoadPool *pool = (void *)arg0;
    char filename[0x8100];
    s32 version = -1, i, offset;
    s32 maximum = 0;
    memset(pool->data, -1, 0x4000);
    pool->count = maximum;
    for (i = 0; i < 0x100; i++)
        pool->groups[0][i].kind3E = -1;
    filename[0] = 0;
    NuStrCat(filename, (char *)pool + 0x80);
    maximum = 0x100;
    minimumVersion = 1;
    NuStrCat(filename, ".cns");
    fn_8006F8A8(1);
    fn_8006F7E0(1);
    if (EdFileOpen(filename, 0)) {
        version = EdFileReadInt();
        if (version > 8) {
            if (version < minimumVersion)
                goto invalid;
            if (version <= 9)
                goto read_records;
        invalid:
            {
                EdFileClose();
                fn_8006F8A8(0);
                return -1;
            }
        read_records:
            pool->count = EdFileReadInt();
            if (pool->count > 0x100)
                pool->count = maximum;
            maximum = 0;
            if (maximum < pool->count) {
                offset = 0;
                do {
                    PICKUP_LOAD_RECORD->active = EdFileReadChar();
                    PICKUP_LOAD_RECORD->kind = EdFileReadChar();
                    PICKUP_LOAD_RECORD->value3a = EdFileReadChar();
                    PICKUP_LOAD_RECORD->pos.x = EdFileReadFloat();
                    PICKUP_LOAD_RECORD->pos.y = EdFileReadFloat();
                    PICKUP_LOAD_RECORD->pos.z = EdFileReadFloat();
                    PICKUP_LOAD_RECORD->baseY = EdFileReadFloat();
                    PICKUP_LOAD_RECORD->room32 = EdFileReadShort();
                    PICKUP_LOAD_RECORD->room34 = EdFileReadShort();
                    PICKUP_LOAD_RECORD->link18 = EdFileReadInt();
                    PICKUP_LOAD_RECORD->link1C = EdFileReadInt();
                    PICKUP_LOAD_RECORD->room36 = EdFileReadShort();
                    PICKUP_LOAD_RECORD->flags = EdFileReadChar();
                    maximum++;
                    offset += 0x40;
                } while (maximum < pool->count);
            }
            SetupTypePointers((void *)pool);
        }
        EdFileClose();
    }
    offset = 0x10;
    SetupPickupList(pool->groups[0], pool->counts[0], 0);
    i = 2;
    SetupPickupList(pool->groups[1], pool->counts[1], 0);
    SetupPickupList(pool->groups[2], pool->counts[2], 0);
    {
        struct NUPICKUP_s **groups = pool->groups;
        s32 *counts = pool->counts;
        s32 offsets = version <= 7;

        do {
            SetupPickupList(*(struct NUPICKUP_s **)(offset + (s32)groups),
                        *(s32 *)(offset + (s32)counts), offsets);
            offset += 4;
        } while (--i);
    }
    fn_8006F8A8(0);
    return 1;
}

#undef PICKUP_LOAD_RECORD

extern unsigned short temp_zrot asm("lbl_8040B05E");
extern unsigned short temp_xrot asm("lbl_8040B05C");
extern NUVEC ShadNorm asm("lbl_80348074");
extern void FindAnglesZX_(NUVEC *vector, unsigned short *xrot, unsigned short *zrot) asm("FindAnglesZX");
extern float NewShadow(NUVEC *pos, float unused, float max_height, int mask) asm("fn_8005A470");
extern float NuFabs(float x) asm("fn_8000ED40");
extern void NuVecSub_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecSub");

static inline void PickupOver(int self, NUVEC *pos, int *above_ix, int *below_ix, float radius, pickup_s *list,
    int count) {
    NUVEC offset;
    float below = 9999.9f;
    float above = 9999.9f;
    int down = -1;
    int up = -1;
    int i;
    float range;
    float distance;

    range = radius * radius;
    for (i = 0; i < count; i++) {
        if (self != i) {
            NuVecSub_(&offset, &list[i].pos, pos);
            if (offset.x * offset.x + offset.z * offset.z < range) {
                if (list[i].pos.y < pos->y && (distance = NuFabs(offset.y)) < below) {
                    below = distance;
                    down = i;
                } else if (list[i].pos.y > pos->y && (distance = NuFabs(offset.y)) < above) {
                    above = distance;
                    up = i;
                }
            }
        }
    }
    *above_ix = up;
    *below_ix = down;
}

void ResetPickupShadows(pickup_s *list, int count) {
    int up = -1;
    int down = -1;
    int i = 0;

    if (list) {
        for (i = 0; i < count; i++) {
            PickupOver(i, &list[i].pos, &up, &down, pickuptable[list[i].type].radius, list, count);
            if (down != -1) {
                list[i].below = &list[down];
            } else {
                list[i].below = 0;
            }
            if (up != -1) {
                list[i].above = &list[up];
            } else {
                list[i].above = 0;
            }
            list[i].ground = NewShadow(&list[i].pos, 0.0f, 5.0f, -1);
            if (list[i].ground == NO_GROUND) {
                list[i].ground = 0.0f;
            }
            FindAnglesZX_(&ShadNorm, 0, 0);
            list[i].shadow_xrot = temp_xrot;
            list[i].shadow_zrot = temp_zrot;
        }
    }
}

void ResetAllPickupShadows(struct NUPICKUPPOOL_s *pool, s32 update)
{
    s32 i = 0;
    s32 j;
    if (pool->state710 == 0) {
        for (; i < 6; i++) {
            if (update)
                ResetPickupShadows(pool->groups[i], pool->counts[i]);
            for (j = 0; j < pool->counts[i]; j++) {
                struct NUPICKUP_s *p = (struct NUPICKUP_s *)(j * sizeof(struct NUPICKUP_s) + (s32)pool->groups[i]);
                if (!(p->flags38 & 1)) {
                    f32 height = p->baseY + lbl_801E1614[p->kind3E].height;
                    if (p->y <= height || p->y > height)
                        p->y = height;
                }
                pool->groups[i][j].previousY = pool->groups[i][j].y;
            }
        }
    }
}

extern void ResetAllPickupShadows_(worldinfo_s *world, int links) asm("ResetAllPickupShadows");
extern worldinfo_s *WORLD asm("lbl_80409410");
extern int PLAYERCOUNT asm("lbl_80409128");
extern short NuPortalWhichRoom_(NUGSCENE *scene, NUVEC *pos) asm("NuPortalWhichRoom");
extern void NuSpecialGetBounds(NUHSPECIAL *handle, NUVEC *min, NUVEC *max);
extern int NuSpecialExists_(NUHSPECIAL *handle) asm("NuSpecialExists");

static inline void InitPickupProgress(int64 *taken, pickup_s *list, int count) {
    int i = 0;

    if (list) {
        for (i = 0; i < count; i++) {
            if (taken[i / 64] & ((uint64)1 << (i % 64))) {
                list[i].active = 0;
            }
        }
    }
}

static inline void InitPickupDefaults(worldinfo_s *world, pickup_s *list, int count) {
    int i = 0;

    if (world->no_pickups) {
        return;
    }
    for (; i < count; i++) {
        list[i].active = 1;
        list[i].angle = qrand_();
        list[i].on_screen = 0;
        list[i].room = world->scene ? NuPortalWhichRoom_(world->scene, &list[i]) : -1;
    }
}

static inline void SetPickupInfo(worldinfo_s *world, int i) {
    PICKUPTYPE *kind;
    NUVEC least;
    NUVEC most;

    if (world->no_pickups) {
        return;
    }
    kind = &pickuptable[i];
    if (kind && kind->height == 0.0f && kind->i_obj != -1 && NuSpecialExists_(&world->objects[kind->i_obj].obj)) {
        NuSpecialGetBounds(&world->objects[kind->i_obj], &least, &most);
        kind->height = most.y - least.y;
        kind->radius = most.x;
    }
    kind->double_height = kind->height * 2.0f;
    kind->half_height = kind->height * 0.5f;
    kind->hit_radius = kind->height * kind->hit_scale;
    kind->special = (NUHSPECIAL *)&world->objects[kind->i_obj];
}

void ResetCoins(worldinfo_s *world) {
    int i;
    int before;

    if (world->no_pickups) {
        return;
    }
    for (i = 0; i < PICKUP_TYPES; i++) {
        SetPickupInfo(world, i);
    }
    for (i = 0; i < PICKUP_TYPES; i++) {
        InitPickupDefaults(world, world->pickups_of_kind[i], world->npickups_of_kind[i]);
    }
    memset(world->loose_pickups, 0, MAX_LOOSE_PICKUPS * sizeof(pickup_s));
    for (i = 0; i < PLAYERCOUNT; i++) {
        if (Player[i]) {
            Player[i]->packet->coins.scale = 1.0f;
        }
    }
    if (world->progress) {

        for (i = 0, before = 0; i != PICKUP_MINIKIT; i++) {
            before += world->npickups_of_kind[i];
        }
        for (i = 0; i < world->npickups_of_kind[PICKUP_MINIKIT]; i++) {
            if (world->progress->minikits & (1 << i)) {
                world->progress->taken_pickups[(i + before) / 64] |= (int64)1 << ((i + before) % 64);
            }
        }
        InitPickupProgress(world->progress->taken_pickups, world->pickups, WORLD->npickups);
    }
    ResetAllPickupShadows_(world, 0);
}

/* fn_8013EF38's assert strings; retail emits them ahead of later pools. */
static const char pickup_file[] = "ngc_obj/../pickups.c";

static const char pickup_overflow_msg[] = "Buffer overflow - please save at least %i bytes.";

void StoreProgressCoins(struct PickupMaskPool *pool)
{
    s32 i;
    if (pool->state710 == 0) {
        if (pool->bits != NULL) {
            memset(pool->bits->bits, 0, 0x20);
            pool->bits->mask70 = 0;
            for (i = 0; i < pool->countA; i++) {
                if (pool->listA[i].active39 == 0)
                    pool->bits->bits[i / 64] |= 1ULL << (i % 64);
            }
            for (i = 0; i < pool->countB; i++) {
                if (pool->listB[i].active39 == 0)
                    pool->bits->mask70 |= 1 << i;
            }
        }
    }
}

void fn_8013DF98(struct NUPICKUP_s *p, void *arg1, s32 award) {
    struct PickupCoinActor *actor = arg1;
    s8 kind;
    struct PickupVec position;
    f32 value;
    s16 effect;
    struct PickupCoinEffect *result;
    if (actor->player == -1) {
        actor->owner->award += award;
        return;
    }
    if (p->kind3E == 2) {
        pickup_coin_sound(actor->owner->handle, 0.1f);
    }
    kind = p->kind3E;
    if (kind == 2)
        fn_8006DCD4("PickupCoinB", (void *)p);
    else
        fn_8006DCD4("PickupCoin", (void *)p);
    if (lbl_80409410->mode19C == 21) {
        if (actor->player <= 1)
            position.x = lbl_80409518[actor->player];
        else
            position.x = 0.0f;
        position.y = lbl_804094D0;
        value = lbl_80409504;
        lbl_8040B0D0 = lbl_80409A0C + 1.0f;
    } else {
        if (actor == gPlayerPointers[0])
            position.x = lbl_804094AC;
        else
            position.x = -lbl_804094AC;
        position.y = lbl_804094D0 + lbl_804094B0;
        value = lbl_804094B8;
        lbl_8040B1C4 = lbl_80409A0C + 1.0f;
    }
    position.z = 1.0f;
    effect = ((struct PickupCoinDef *)lbl_801E15E8)[p->kind3E].effect;
    if (effect != -1 &&
        ((struct PickupCoinPool *)lbl_80409410)->handles[effect][0]) {
        lbl_8040948C = effect;
        lbl_80409490 = actor->player;
        lbl_80409494 = award;
        result = AddGameMessage(0, (s32)p, (s32)&position, 0, 0, 0, 0x12d,
                             position.z, value, lbl_80409A0C);
        if (result && lbl_80409410->mode19C == 21)
            result->mode = 5;
    }
}

/* pickup_collect's rumble strength. The inline reads it through the extern
 * declaration (retail hoists its address out of fn_8013E34C's loop); this
 * definition gives the label its retail bytes and position. */
static const f32 pickup_collect_rumble[1] __asm__("lbl_801AED54") __attribute__((section(".rodata"))) = { 0.2f };

s32 fn_8013E34C(struct PickupFindActor *actor)
{
    struct NUPICKUPPOOL_s *pool = (void *)lbl_80409410;
    s32 i;
    struct NUPICKUP_s *p;
    if (pool->state710 == 0) {
        for (i = 0; i < 6; i++) {
            p = fn_8013E190(actor,
                (s32)((struct NUPICKUPPOOL_s *)lbl_80409410)->groups[i],
                ((struct NUPICKUPPOOL_s *)lbl_80409410)->counts[i],
                lbl_801E15E8[i].flags & 1, lbl_801E15E8[i].radius);
            if (p) {
                s32 collected = pickup_collect(p, actor);
                if (collected) p->active39 = 0;
                goto yes;
            }
        }
        p = fn_8013E190(actor,
            (s32)((struct NUPICKUPPOOL_s *)lbl_80409410)->buffers[1],
            0x40, 0, lbl_801E15E8[0].radius);
        if (p) goto final;
    }
    return 0;
final:
    p->active39 = 0;
    fn_8013DF98(p, actor, lbl_801E15E8[p->kind3E].award);
yes:
    return 1;
}

void fn_8013E4DC(struct PickupLoopPool *pool, struct NUPICKUP_s *first, s32 count)
{
    struct PickupVec v;
    f32 vol = 0.0f;
    struct NUPICKUP_s *nearest = NULL;
    struct NUPICKUP_s *p;
    s32 i;
    s32 sound;
    s32 flag;
    f32 best;
    f32 dist;
    f32 t;
    f32 nt;
    f32 zero;
    u8 fl2;
    s32 ownerSound;
    u8 kind;
    u32 fl;
    if (pool->state710 == 0) {
        best = 1.0e+05f;
        p = first;
        if (p != NULL) {
            ownerSound = ((struct PickupEffectOwner *)pool->effect1B8)->sub8->sound474;
            if (lbl_80408F00 != -0.1f || p->kind3E != 5 || lbl_801D59D6[0] == 0
                || (flag = 1, !(NuFmod(lbl_803E04B0[0], 0.2f) < 0.1f)))
                flag = 0;
            for (i = 0; i < count; i++) {
                if (p->active39 != 0) {
                    if (flag != 0) {
                        v.x = ((struct PickupVec *)p)->x;
                        v.y = p->y + 0.2f;
                        v.z = ((struct PickupVec *)p)->z;
                        MiniKitDetector((s32)&v);
                    }
                    if (!(lbl_801E15E8[p->kind3E].flags & 1) || p->kind36 == -1 || lbl_803EAF84[p->kind36] != 0) {
                        kind = p->kind3E;
                        if (kind == 2) {
                            sound = ownerSound;
                            vol = lbl_80409A30 * 0.5f;
                        } else {
                            sound = -1;
                        }
                        fl = p->flags38;
                        if (fl & 2) {
                            t = p->value28;
                            if (t <= 2.0f) {
                                if (t <= 0.0f) {
                                    p->active39 = 0;
                                } else {
                                    if ((u32)NuRndrHackWaterLevel[3] % 6 <= 2)
                                        p->flags38 = fl | 4;
                                    else
                                        p->flags38 = fl & 0xfb;
                                    if (sound != -1)
                                        vol *= 0.5f;
                                }
                            }
                            p->value28 = p->value28 - lbl_80408E9C;
                        }
                        if (p->enabled3C != 0) {
                            fl2 = p->flags38;
                            if ((fl2 & 0x10) && (fl2 & 1))
                                p->y = NuSinApprox(p->angle30 + i * (((lbl_80409A34 + i) << 16) / 360)) * lbl_80409A38 + p->previousY;
                            if (p->flags38 & 8)
                                p->angle30 = (s32)((f32)(s32)p->angle30 + lbl_80408E9C * 16384.0f);
                            if ((lbl_801E15E8[p->kind3E].flags & 0x20) && (p->flags38 & 1))
                                AddGameDebrisMom(pool->effect1B8, 0x10, p, ParticlesPerSecond(25.0f, lbl_80408E9C), 0);
                            if (sound != -1) {
                                s32 n = ParticlesPerSecond(vol, lbl_80408E9C);
                                if (n > 0)
                                    fn_80063E40(sound, p, n, 0, 0);
                            }
                        }
                        if (p->active39 != 0 && p->kind3E == 5) {
                            dist = fn_8000CD08(p, gCameraState, 0);
                            if (dist < best) {
                                best = dist;
                                nearest = p;
                            }
                        }
                    }
                } else {
                    t = p->value2C;
                    zero = 0.0f;
                    if (t > zero) {
                        nt = t - lbl_80408E9C;
                        p->value2C = nt;
                        if (nt <= zero)
                            p->active39 = 1;
                    }
                }
                p++;
            }
            if (nearest != NULL)
                fn_8006DCD4("MK-Loop", (struct PickupVec *)nearest);
        }
    }
}

void PickupHitPoint(void *arg0, struct NUPICKUP_s *p) {
    struct PickupHeartActor *actor = arg0;
    struct PickupVec velocity, projected, direction;
    if (actor->held > 0 && actor->held < actor->total)
        actor->held++;
    if (actor->owner->hearts <= 3)
        actor->owner->hearts++;
    if (lbl_8040AFB8) {
        NuVecScale(&velocity, &actor->velocity, 0.5f);
        if (lbl_80409410->mode19C != 10) {
            f32 zero = 0.0f;
            if (actor->owner->value730 != zero && actor->state601 != -1) {
                NuVecRotateX(&direction, lbl_801D5970, actor->rotX);
                NuVecRotateY(&direction, &direction, actor->rotY);
                projected.x = NuVecDot(&velocity, &direction);
                projected.y = zero;
                projected.z = actor->owner->value730 * actor->owner->value708;
                NuVecRotateX(&projected, &projected, actor->rotX);
                NuVecRotateY(&velocity, &projected, actor->rotY);
            }
        }
        AddGameDebrisMom(((struct NUPICKUPPOOL_s *)lbl_80409410)->effect1B8, 14, p,
                    15, &velocity);
    } else
        AddGameDebris(((struct NUPICKUPPOOL_s *)lbl_80409410)->effect1B8, 13, p);
    fn_8006DCD4("PickupHeart", (struct PickupVec *)p);
    NewBuzz(*actor->owner->handle, 0.1f);
}
#undef NuCosApprox
#undef fn_8000CB50
#undef fn_8006DD1C

/* MiniKitDetector's format string; retail emits it after PickupHitPoint's pool. */
static const char pickup_hash[] __attribute__((section(".rodata"))) = "#";

extern void NuRndrAddShadow(NUVEC *centre, float radius, int shade, int angle_x, int angle_y,
    int angle_z) asm("fn_80027C58");
extern float SHADOWLIFTHACK asm("lbl_8040904C");
extern int NuSpecialDrawAt_(NUHSPECIAL *handle, NUMTX *m) asm("NuSpecialDrawAt");
extern void NuMtxTranslate_(NUMTX *m, NUVEC *t) asm("NuMtxTranslate");
extern void NuMtxSetRotationY(NUMTX *m, int angle) asm("fn_8000DDD0");
extern void NuMtxRotateY(NUMTX *m, int angle) asm("fn_8000E3C0");
extern float NuSinApprox_(int angle) asm("NuSinApprox");
extern void NuMtxSetRotationX(NUMTX *m, int angle) asm("fn_8000DD40");
extern int editor_active asm("lbl_80408EA8");
extern GameCamera GameCam asm("MenuHeader");
extern unsigned char LevPickupFlag[128] asm("lbl_803EAF84");
extern unsigned char *RoomVisible asm("lbl_80408F94");
extern float pickupclipdist asm("lbl_80409A08");

void DrawPickups(worldinfo_s *world, pickup_s *list, int count) {
    NUVEC pos;
    NUMTX16 mtx;
    float range = pickupclipdist * pickupclipdist;
    float distance;
    NUHSPECIAL *special;
    float scale;
    pickup_s *pickup;
    int i = 0;

    if (world->no_pickups || !count) {
        return;
    }
    pickup = list;
    NuMtxSetRotationY((NUMTX *)&mtx, 0);
    for (i = 0; i < count; i++, pickup++) {
        if (!editor_active) {
            if (!pickup->active || !RoomVisible[pickup->room] || !(pickup->flags & PICKUPF_VISIBLE)) {
                continue;
            }
            if ((pickuptable[pickup->type].flags & PICKUPTYPEF_LEVEL_FLAG) && pickup->level_flag != -1
                && !LevPickupFlag[pickup->level_flag]) {
                continue;
            }
            special = pickuptable[pickup->type].special;
            if (!NuSpecialExists_(special)) {
                return;
            }
        }

        distance = (GameCam.pos.x - pickup->pos.x) * (GameCam.pos.x - pickup->pos.x)
            + (GameCam.pos.z - pickup->pos.z) * (GameCam.pos.z - pickup->pos.z);
        if (editor_active || distance < range) {
            mtx._30 = pickup->pos.x;
            mtx._31 = pickup->pos.y;
            mtx._32 = pickup->pos.z;
            if (pickup->type == PICKUP_MINIKIT) {
                NuMtxSetRotationX((NUMTX *)&mtx, (int)(NuSinApprox_(pickup->angle * 2) * 1820.0f));
                NuMtxRotateY((NUMTX *)&mtx, pickup->angle);
                NuMtxTranslate_((NUMTX *)&mtx, &pickup->pos);
            } else if (pickup->type == PICKUP_HEALTH) {
                NuMtxSetRotationY((NUMTX *)&mtx, pickup->angle);
                NuMtxTranslate_((NUMTX *)&mtx, &pickup->pos);
            }
            pickup->on_screen = NuSpecialDrawAt_(pickuptable[pickup->type].special, (NUMTX *)&mtx);

            if (!pickup->below && distance < 25.0f) {
                pos = pickup->pos;
                pos.y = pickup->ground + SHADOWLIFTHACK;
                scale = 1.0f - distance / 25.0f;
                if (pickup->type == PICKUP_MINIKIT) {
                    NuRndrAddShadow(&pos, pickuptable[PICKUP_MINIKIT].radius,
                        (int)(WORLD->level_data->blob_shadow_alpha * scale),
                        (unsigned short)pickup->shadow_xrot, 0,
                        (unsigned short)pickup->shadow_zrot);
                } else {
                    NuRndrAddShadow(&pos, 0.045f, (int)(WORLD->level_data->blob_shadow_alpha * scale),
                        (unsigned short)pickup->shadow_xrot, 0,
                        (unsigned short)pickup->shadow_zrot);
                }
            }
        }
    }
}

s32 ReleaseHearts(void)
{
    struct PickupPlayerView **pp = gPlayer1Pointer;
    s32 a = 0, b = 0;
    do {
        struct PickupPlayerView *p = *pp++;
        if (p != NULL && p->count1084 != 0 && p->flag28F == 0) {
            b += p->count1084;
            a += p->count1084 - p->count1085;
        }
    } while ((s32)pp <= (s32)&gPlayer1Pointer[1]);
    if (a > 0 && lbl_80408888 > 0) {
        struct PickupForceView *f = lbl_8040AEFC;
        s32 n = lbl_80408888;
        do {
            if (f->flag128 < 0 && f->kind122 == 0xE8)
                a--;
            f++;
        } while (--n != 0);
    }
    {
        s32 t;
        s32 gd = gDifficulty[0];
        if ((u32)gd <= 5U) {
            t = a + 8;
            a = t - gd;
        } else {
            t = a + 9;
            a = t - gd;
        }
    }
    if (a > b)
        a = b;
    else if (a < 0)
        a = 0;
    if (*(s32 *)((u8 *)lbl_80409410 + 0x198) == 0x49)
        a *= 2;
    else if (lbl_80409410->mode19C == 10)
        a *= 3;
    if (b != 0) {
        s32 r = qrand();
        if (lbl_8040AFB8 != 0 ? r < (a << 14) / b : r < (a << 16) / b)
            return 1;
    }
    return 0;
}

void fn_8013EF38(struct NUPICKUPPOOL_s *pool)
{
    s32 base, next, end, overflow;
    if (pool->state710 == 0) {
        pool->state750 = 0;
        base = (pool->buffer184 + 3) & ~3;
        next = base + 0x4000;
        end = base + 0x5000;
        overflow = end - pool->bufferEnd188;
        pool->buffer184 = end;
        pool->groups[0] = (void *)base;
        pool->groups[4] = (void *)next;
        pool->buffers[1] = next;
        pool->buffers[0] = base;
        if (overflow > 0)
            NuErrorProlog(pickup_file, 0x7cd)(pickup_overflow_msg, overflow);
        fn_8013D550(pool);
    }
}

/* NewPickupDebris's sound name; retail emits it before UpdateCoinPanel's pool. */
static const char pickup_mk_appear[] = "MK-Appear";

void UpdateCoinPanel(struct PickupFadeOwner* owner)
{
    struct PickupFadeView* view = owner->view;
    f32 target = 1.0f;
    f32 v = view->fade144;
    if (v > target) {
        view->fade144 = v - lbl_80408E9C * 3.0f;
        if (owner->view->fade144 < target)
            owner->view->fade144 = target;
    } else if (v < target) {
        view->fade144 = lbl_80408E9C * 3.0f + v;
        if (owner->view->fade144 > target)
            owner->view->fade144 = target;
    }
}

void MiniKitDetector(s32 value)
{
    lbl_80409488 = 4;
    AddGameMessage(pickup_hash, value, 0, 0xff, 0xff, 0xff, 0x83, 0.4f, 0.0f, 0.0f);
}

void NewPickupDebris(s32 id)
{
    struct PickupVec sum;
    f32 count;
    f32 unit;
    f32 zero;
    s32 i;
    struct NUPICKUP_s *p;
    struct NUPICKUPPOOL_s *pool = (void *)lbl_80409410;
    i = 0;
    zero = 0.0f;
    sum.z = zero;
    sum.y = zero;
    sum.x = zero;
    count = zero;
    p = pool->groups[5];
    if (i < pool->counts[5]) {
        unit = 1.0f;
        do {
            if (p->active39 && p->kind36 == id) {
                count += unit;
                AddGameDebris(pool->effect1B8, 0x12, p);
                NuVecAdd(&sum, &sum, p);
            }
            pool = (void *)lbl_80409410;
            i++;
            p++;
        } while (i < pool->counts[5]);
    }
    if (count > 0.0f) {
        if (count > 1.0f) NuVecScale(&sum, &sum, 1.0f / count);
        fn_8006DCD4(pickup_mk_appear, &sum);
    }
}

void fn_8013F1B0(struct NUPICKUPVISUAL_s* visual)
{
    f32 value = 5.0f;
    visual->value100 = value;
    if (visual->kind122 != 0xe8)
        visual->value100 = value * 0.5f;
}

s32 fn_8013F1DC(struct NUPICKUPVISUAL_s* visual)
{
    f32 value = visual->value100;
    if (value > 0.0f && lbl_803E04B4[0] % 6 > 2) {
        f32 limit = 2.0f;
        if (visual->kind122 != 0xe8)
            limit *= 0.5f;
        if (value < limit)
            return 0;
    }
    return 1;
}

void PartImpact_Brick(struct NUPICKUPVISUAL_s* visual)
{
    f32 minDist;
    f32 dist;

    if (lbl_80409410->mode19C != 10) {
        minDist = 0.0f;
        if (lbl_80409A28 <= minDist) {
            dist = fn_8000CB50(visual->unk0 + 0x80);
            if (dist > minDist) {
                if (dist > 1.0f)
                    dist = 1.0f;
                NuCosApprox((s32)((1.0f - dist) * 16384.0f));
                fn_8006DD1C(pickup_lego_single, visual->unk0 + 0x30);
                lbl_80409A28 = 0.1f;
            }
        }
    }
}
