#include "types.h"

#include "game/gamemenu.h"

extern s32 lbl_80409700;

extern s32 lbl_8040B204;

extern s32 lbl_8040B20C;

extern s32 lbl_804096FC;

extern f32 lbl_801A9A44[];

extern f32 lbl_801A9A48[];

extern f32 lbl_80409798;

struct Lbl803FFE2CEntry {
    void *obj;     /* 0x00 */
    f32 pos[3][3]; /* 0x04 */
    f32 t[3];      /* 0x28 */
    f32 timer;     /* 0x34 */
};

extern struct Lbl803FFE2CEntry lbl_803FFE2C[];

extern s32 lbl_8040973C;

extern f32 lbl_8040A720;

extern f32 lbl_8040A724;

extern s32 lbl_8040B100;

extern u8* lbl_80409410;

extern s32 NuStrICmp(const char*, const char*);

static inline u8* scene_find(u8* scene, const char* name)
{
    u8* entry = *(u8**)(scene + 0x238);
    s32 i;
    if (entry) {
        for (i = 0; i < *(s32*)(scene + 0x23c); i++) {
            if (NuStrICmp((char*)entry, name) == 0) return entry;
            entry += *(u16*)(entry + 0x1c);
        }
    }
    return 0;
}

void NuMtxTranslate(s32 *, s32 *);

s32 fn_8000DD40(s32 *, u16);

s32 fn_8000E3C0(s32 *, u16);

void fn_8000E540(s32 *, s32);

extern f32 lbl_801A5D64[];

extern s32 lbl_801DD100[];

extern s32 lbl_802E18B4[];

extern s32 lbl_80408C88;

extern f32 lbl_80408CA0;

extern u16 lbl_804096B8;

extern u16 lbl_804096BA;

extern u16 lbl_804096BC;

void fn_8006DCD4(s32 *, void *);

extern s32 lbl_801A5DE0[];

extern s32 lbl_801A5DEC[];

extern s32 lbl_801A5DF8[];

extern s32 lbl_801A5E08[];

extern s32 lbl_801A5E14[];

extern s32 lbl_801A5E20[];

extern s32 lbl_801A5E2C[];

extern s32 lbl_801A5E3C[];

extern s32 lbl_801A5E48[];

s32 fn_8006DBB8(s32 *);

extern s32 lbl_802E1C74[];

extern f32 lbl_801A9A0C[];

extern f32 lbl_80408E9C;

void ApplyGravity(u8 *, f32 *, f32, f32, f32 *);

s32 ResetCode(u8 *obj);

extern f32 lbl_801A9A14[];

s32 NewPartRotation(void *);

s32 ParticlesPerFrame(f32, f32);

s32 AddGameDebrisMom(s32, s32, s32, s32, void *);

s32 fn_800A5C64();

extern f32 lbl_801A9AA0[];

extern f32 lbl_80408E9C;

s32 fn_800A5C64(void *);

s32 MoveAnim_Manage(void *, s32, s32);

extern f32 lbl_801A9AB4[];

void ApplyGravity(u8 *, f32 *, f32, f32, f32 *);

s32 ResetCode(u8 *obj);

extern f32 lbl_801A9AE4[];

void ApplyGravity(u8 *, f32 *, f32, f32, f32 *);

s32 ResetCode(u8 *obj);

extern f32 lbl_801A9AEC[];

void *fn_80105DEC();

extern s32 lbl_801A5DB4[];

extern s32 lbl_801A5DC8[];

extern s32 lbl_804096E8;

extern f32 lbl_801A9640[];

extern f32 lbl_801A9644[];

extern f32 lbl_801A9648[];

extern f32 lbl_8040987C;

s32 MoveAnim_Check();

extern f32 lbl_801A9AC4[];

s32 MoveAnim_Check();

extern f32 lbl_801A9AD4[];

s32 MoveAnim_Check();

extern f32 lbl_801A9AD8[];

s32 MoveAnim_Check();

extern f32 lbl_801A9ADC[];

void fn_8006DCD4(s32 *, void *);

s32 fn_800A5C64(void *);

extern s32 lbl_801A9998[];

extern f32 lbl_801A9AF0[];

s32 MoveAnim_Check();

extern f32 lbl_801A9ACC[];

void fn_8006DCD4(s32 *, void *);

s32 ParticlesPerSecond(f32, f32);

s32 AddGameDebrisRot(s32, s32, void *, s32, s32, u16, void *);

extern s32 lbl_801A965C[];

extern f32 lbl_80408E9C;

extern f32 lbl_80409884;

s32 fn_800A5C64(void *);

s32 MoveAnim_Manage(void *, s32, s32);

s32 MoveAnim_Check(void *);

void JumpAnimCode(void *);

s32 LandAnimCode(void *);

extern f32 lbl_801A96F4[];

extern f32 lbl_80408E9C;

extern u8 *const lbl_80409740;

void fn_8006DCD4(s32 *, void *);

s32 fn_8006DD1C(s32 *, void *, f32);

s32 ParticlesPerFrame(f32, f32);

s32 AddGameDebrisRot(s32, s32, void *, s32, s32, u16, void *);

extern s32 lbl_801A9720[];

extern s32 lbl_801A972C[];

extern f32 lbl_801A9734[];

extern f32 lbl_801A9738[];

extern f32 lbl_801A973C[];

extern f32 lbl_801A9740[];

extern f32 lbl_80408E9C;

s32 fn_800A5C64(void *);

s32 MoveAnim_Manage(void *, s32, s32);

s32 MoveAnim_Check(void *);

extern f32 lbl_801A974C[];

extern f32 lbl_80408E9C;

extern u8 *const lbl_80409740;

s32 fn_800A5C64(void *);

s32 MoveAnim_Manage(void *, s32, s32);

s32 MoveAnim_Check(void *);

void JumpAnimCode(void *);

s32 LandAnimCode(void *);

extern f32 lbl_801A97B4[];

extern f32 lbl_80408E9C;

extern u8 *const lbl_80409740;

s32 fn_800A5C64(void *);

s32 MoveAnim_Manage(void *, s32, s32);

s32 MoveAnim_Check(void *);

void JumpAnimCode(void *);

s32 LandAnimCode(void *);

extern f32 lbl_801A9994[];

extern f32 lbl_80408E9C;

extern u8 *const lbl_80409740;

void BlendGameCamera(void *, f32, f32);

extern char MenuHeader[];

extern f32 lbl_801A99EC[];

extern f32 lbl_804097C0;

extern void *gPlayer1Pointer[];

extern f32 lbl_801A9A30[];

extern f32 lbl_801A9A40[];

extern f32 lbl_8040AFE8;

f32 AnimDuration(s16, s32, f32, f32, s32);

void ResetAnimPacket(void *, s32);

extern f32 lbl_801A9A58[];

f32 AnimDuration(s16, s32, f32, f32, s32);

void ResetAnimPacket(void *, s32);

extern f32 lbl_801A9A5C[];

s32 ObjHitObj(s32, void *, s32);

s32 TakeHitRumble(void *, f32);

extern f32 lbl_801A9A60[];

extern f32 lbl_801A9A64[];

extern const f32 lbl_80409890;

s32 AddGameDebris(s32, s32, s32);

void NewRumbleAllPlayers(f32, f32);

void JudderGameCamera(void *, s32, s32, f32);

s32 PartKill(s32, s32);

extern char MenuHeader[];

extern f32 lbl_801A9A88[];

extern f32 lbl_801A9A8C[];

extern f32 lbl_801A9A90[];

s32 fn_800A5C64(void *);

s32 MoveAnim_Manage(void *, s32, s32);

extern f32 lbl_801A9AC0[];

extern u8 *const lbl_80409740;

s32 ResetCode(u8 *obj);

s32 ForceCode(void *, s32, s32, s32, s32);

extern f32 lbl_801A9AD0[];

extern f32 lbl_80408E9C;

extern f32 lbl_801A9AE8[];

s32 ResetCode(u8 *obj);

s32 ForceCode(void *, s32, s32, s32, s32);

s32 ShootCode(void *, s32, s32, s32, s32, s32);

s32 HeadMovement(void *);

s32 HeadMovement2(void *);

extern f32 lbl_801A9970[];

extern f32 lbl_80408E9C;

s32 MenuReset();

extern s32 lbl_801A5890[];

extern f32 lbl_801A5A28[];

struct MenuResetView { char unk0[8]; s32 flags8; char unkC[0x50]; };

extern struct MenuResetView lbl_803D9A58[];

extern s32 lbl_8040B0A8;

extern u8 lbl_8040B0DC[2];

extern f32 lbl_8040B178;

extern f32 lbl_8040B17C;

void fn_8006DE5C(s32, s32);

extern s32 lbl_801A5F1C[];

extern s32 lbl_801A5F28[];

extern s32 lbl_801A5F38[];

extern s32 lbl_801A5F44[];

extern s32 lbl_801A5F50[];

extern s32 lbl_801A5F5C[];

extern s32 lbl_801A5F68[];

extern s32 lbl_801A5E54[];

extern s32 lbl_801A5E60[];

extern s32 lbl_801A5E6C[];

extern s32 lbl_801A5E80[];

extern s32 lbl_801A5E8C[];

extern s32 lbl_801A5E98[];

extern s32 lbl_801A5EA4[];

s32 ObjHitObj(s32, void *, s32);

extern f32 lbl_801A97D8[];

extern f32 lbl_801A97DC[];

extern f32 lbl_801A97E0[];

extern f32 lbl_801A97E4[];

extern f32 lbl_803E8420[];

extern const f32 lbl_80409890;

extern f32 lbl_80409894;

extern f32 lbl_8040A71C;

void fn_8006DCD4(s32 *, void *);

s32 fn_800A5C64(void *);

extern s32 lbl_801A97CC[];

extern f32 lbl_801A9AB8[];

extern f32 lbl_801A9ABC[];

s32 ResetCode(u8 *obj);

s32 ForceCode(void *, s32, s32, s32, s32);

s32 ShootCode(void *, s32, s32, s32, s32, s32);

extern f32 lbl_801A9AC8[];

extern f32 lbl_80408E9C;

struct Fn80108930Entry { void *ptr; char unk4[0x20]; u8 flags24; char unk25[0xF]; };

struct Fn80108930Obj { char unk0[0x1E]; u8 count1E; char unk1F[0x95]; struct Fn80108930Entry entries[1]; };

extern void* memset();

struct nulist_s;

struct nulnode_s;

void fn_80007610(struct nulist_s *, struct nulnode_s *);

struct socksys_b_s;

struct socksys_b_s *AnimPlaying(struct socksys_b_s *, s32, s32, s32);

s32 ForcedBackCode(void *);

void SetProtocolDroidDeactivatedAction(void *);

extern f32 lbl_801A9924[];

extern f32 lbl_801A9928[];

extern f32 lbl_804098AC;

extern f32 lbl_801A9758[];

extern f32 lbl_801A995C[];

s32 CurrentAnim(void *);

extern const f32 lbl_801A9108[];

extern const f32 lbl_801A910C[];

extern f32 lbl_801A9764[];

extern f32 lbl_801A9768[];

extern f32 lbl_801A97C0[];

extern f32 lbl_801A9950[];

extern s32 lbl_801A5EB0[];

extern s32 lbl_801A5EC0[];

extern s32 lbl_801A5ECC[];

extern s32 lbl_801A5EDC[];

extern s32 lbl_801A5EE8[];

extern s32 lbl_801A5EF4[];

extern s32 lbl_801A5F00[];

extern s32 lbl_801A5F0C[];

extern f32 lbl_801A5F18[];

s32 CurrentAnim(void *);

extern const s32 lbl_801A95B8[];

extern const s32 lbl_801A95C4[];

extern const f32 lbl_801A95D0[];

extern const f32 lbl_801A95D4[];

s32 CurrentAnim(void *);

extern s32 lbl_801A95D8[];

extern f32 lbl_801A95E4[];

extern f32 lbl_801A95E8[];

extern f32 lbl_801A95EC[];

s32 ClearPlayerContext(void *);

s32 NewRumble(s32, f32);

s32 qrand();

s32 KillRumble(void *);

s32 CurrentHintId();

s32 CancelHint();

void SetHeadTarget(void *, void *, s32, f32, f32, f32);

s32 ReleaseForce(void *, s32);

extern f32 lbl_801A93D0[];

extern f32 lbl_801A93D4[];

extern f32 lbl_801A93D8[];

extern f32 lbl_801A93DC[];

extern s32 lbl_80409008;

extern f32 lbl_804097CC;

extern f32 lbl_804097D0;

extern f32 lbl_804097D4;

extern f32 lbl_804097D8;

struct Fn80103680Vec {
    s32 x, y, z;
};

s32 TagCode(void *, void *);

struct Fn800EC9B8Flags {
    u32 pad : 7;
    u32 bit24 : 1;
    u32 rest : 24;
};

#define FN_800EC9B8_BIT(p) (((struct Fn800EC9B8Flags *)((s8 *)(p) + 0x20C))->bit24)

#define FN_800EC9B8_OK(p) ((p) != NULL && (*(u32 *)((s8 *)(p) + 0x20C) & 0x80080000) == 0x80080000 && \
    (p) != arg0 && *(u8 *)((s8 *)(p) + 0x28F) == 0 && !(*(u32 *)((s8 *)(p) + 0x20C) & 0x01000000) && \
    !(*(s32 *)((s8 *)(p) + 0xF24) & 8))

s32 fn_80013890(s32, void *);

struct Fn80105194Obj {
    u8 pad0[0x4C];
    f32 f4C; /* 0x4C */
    s32 flags; /* 0x50 */
};

struct Fn80105194Entry {
    u8 pad0[0xC];
    struct Fn80105194Obj *obj; /* 0xC */
    u8 pad10[0x20];
    u8 flags; /* 0x30 */
    u8 pad31[3];
};

struct Fn80105194Self {
    u8 pad0[0x1E];
    u8 count; /* 0x1E */
    u8 pad1F[0x89];
    struct Fn80105194Entry entries[1]; /* 0xA8 */
};

s32 ObstacleChainPhase(void *, s32);

struct Fn8010443CEntry {
    u8 *instance;
    u8 *obj; /* 0x4 */
    u8 flag; /* 0x8 */
    s8 a; /* 0x9 */
    s8 b; /* 0xA */
    u8 padB;
};

struct Fn800F10B4Tbl {
    u8 pad0[0xD2];
    s8 e[1][2]; /* 0xD2 */
};

struct Fn800F10B4Arr {
    u8 pad0[0x14];
    s32 v[1]; /* 0x14 */
};

extern f32 lbl_80408E9C;

struct Fn800DF25CArg {
    u8 pad0[0x44];
    f32 f44; /* 0x44 */
    f32 f48; /* 0x48 */
};

extern s32 lbl_8040B1E8;

extern f32 lbl_8040B1F8;

extern f32 lbl_804095A8;

extern f32 lbl_804095AC;

struct Fn800E2770Player {
    u8 pad0[0x20C];
    u32 b20C_0 : 7;
    u32 b20C_7 : 1; /* 0x20C bit 7 */
    u32 b20C_8 : 24;
    u8 pad210[0xE64];
    s16 s1074; /* 0x1074 */
};

extern void *gPlayer1Pointer[];

struct Fn800E2770Pair {
    s16 h[2]; /* 0x0 */
    u8 b[2]; /* 0x4, also referenced as lbl_8040B0DC */
};

extern struct Fn800E2770Pair lbl_8040B0D8;

struct Fn800E27CCA {
    u8 pad0[0x44];
    s8 idx; /* 0x44 */
    u8 pad45[0x63];
};

struct Fn800E27CCB {
    s16 *x0;
    u8 pad4[0x28];
    s16 x2C;
    u8 pad2E[2];
    s16 x30;
    u8 flags; /* 0x32 */
    u8 pad33[8];
    s8 x3B;
    s8 x3C;
    u8 pad3D[0x2B];
};

struct Fn800E27CCC {
    u8 pad0[2];
    u8 superkitTotal; /* 0x2, also referenced as gSuperkitTotal */
    u8 pad3[0x10E];
    u8 e[1][8]; /* 0x111 */
    u8 pad119[0xEF];
    u32 bits[1]; /* 0x208 */
};

extern s32 lbl_8040B1B0;

extern struct Fn800E27CCA lbl_801D68E0[];

extern struct Fn800E27CCB lbl_801DC074[];

extern struct Fn800E27CCC lbl_803E0298;

extern s32 lbl_8040B1FC;

extern s32 lbl_8040A6DC;

extern f32 lbl_804098A0;

extern f32 lbl_804098A4;

extern f32 lbl_804098A8;

struct Fn800DF1ACEntry {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    u8 b10; /* 0x10 */
    u8 pad11[3];
};

struct Fn800DF1ACData {
    u8 pad0[2];
    u8 x2;
    u8 pad3[2];
    u8 x5;
    s8 x6;
    u8 pad7[5];
    s16 xC;
    s16 xE;
    u8 pad10[0x3C];
    u8 flags[0x20]; /* 0x4C */
    struct Fn800DF1ACEntry e[2]; /* 0x6C, also referenced as lbl_801DCFC8 */
};

extern struct Fn800DF1ACData lbl_801DCF5C;

extern s32 lbl_8040B1F0;

s32 LoadGameFont(s32, s32, s32, s32, s32);

extern s32 lbl_80408C98;

extern s32 lbl_80409698;

struct Fn800E6338Entry {
    s8 state;
    u8 pad1[3];
    s32 i4; /* 0x4 */
    f32 t8;
    s8 countC;
    u8 padD[3];
    f32 t10;
    u8 pad14[4];
    s32 x18;
};

extern struct Fn800E6338Entry lbl_802E18F4[0x20];

extern s32 lbl_8040A718;

void NuSpecialSetVisibility(void *, s32);

s32 RotDiff(s32, s32);

extern u16 gCameraAngles[];

typedef struct Fn800ED36CVec { f32 x, y, z; } Fn800ED36CVec;

typedef struct Fn800ED36CNode { Fn800ED36CVec v; u8 pad[0x34]; } Fn800ED36CNode;

typedef struct Fn800ED36CEec { u8 pad[0x1C4]; Fn800ED36CNode nodes[8]; } Fn800ED36CEec;

typedef struct Fn800ED36CList { u8 pad[0x14]; void *items[8]; } Fn800ED36CList;

extern void* memset();

typedef struct Fn800E333CState {
    s32 a;
    s32 b;
    s32 c;
    void *d;
    s32 e;
    s32 f;
    void *g;
    s32 h;
    s32 i;
    u8 pad[0x1380 - 0x24];
} Fn800E333CState;

extern Fn800E333CState lbl_803DED88;

extern s32 lbl_8040969C;

extern s32 lbl_804096A0;

extern s32 lbl_804096A4;

extern s32 lbl_804096A8;

extern s32 lbl_804096AC;

extern s32 lbl_804096B0;

extern s32 lbl_804096B4;

extern u8 lbl_801DD000[];

extern u8 lbl_801DD080[];

typedef struct Fn801039DCMtx { f32 m[16]; } Fn801039DCMtx;

void fn_8000E498(Fn801039DCMtx *, u32);

extern s32 lbl_801A997C[];

extern s32 lbl_8040AFB8;

extern u8 lbl_801D5988[];

void NuVecRotateY(f32 *, void *, s32);

s32 qrand();

typedef struct Fn801034C4Entry { u8 pad[0x10]; } Fn801034C4Entry;

typedef struct Fn801034C4Eec { u8 pad0[0x650]; s32 x650; u8 pad654[0x18B]; u8 x7DF; } Fn801034C4Eec;

extern s32 lbl_804091F8;

extern Fn801034C4Entry *lbl_804097DC;

extern Fn801034C4Entry lbl_801DCB5C[];

Fn801034C4Entry *FindHint(s32);

void SetHint(s32, s32);

s32 PauseMenu_HandleEntry1(const char *);
extern const char lbl_801A9668[];
extern const char lbl_801A967C[];
extern const char lbl_801A9688[];

void RememberPlayerIDs(s32, s32, s32);

void fn_80044FD4(void);

extern s32 lbl_804093B0;

extern s32 lbl_80408F1C;

extern s32 lbl_80408F18;

extern s32 lbl_80408F2C;

extern s32 lbl_804093FC;

extern u8 *lbl_80408DF0;

extern f32 lbl_80409760[2];

extern f32 lbl_80409768[];

extern f32 lbl_80409770[2];

f32 fn_800215F0(void *);

typedef struct Fn800E2BA4Out {
    char *x0;
    char *x4;
    char *x8;
    char *xC;
} Fn800E2BA4Out;

extern s16 lbl_801DC9C4[][8];

typedef struct Fn800E2BA4Strs { char *s[0x4E0]; } Fn800E2BA4Strs;

extern char lbl_801A5D2C[];

extern int sprintf();

void NuStrUpr(char *, char *);

u16 SeekRot(u16, u16, f32);

f32 *PlayerStartPos(void *);

typedef struct { u8 pad0[0x78]; f32 x78; f32 x7C; f32 x80; u8 pad84[0xF3C - 0x84]; f32 xF3C; f32 xF40; f32 xF44; } Fn800EA4B4Obj;

void *AISysBufferAlloc(void *, void *, s32);

typedef struct Fn8010439CEntry {
    void *obj;
    f32 v[3];
    u8 x10[4];
    s16 x14;
    u8 pad16[2];
} Fn8010439CEntry;

typedef struct Fn8010439CList {
    Fn8010439CEntry e[64];
    s32 count;
} Fn8010439CList;

/* .bss: retail range, address order (tools/bss_promote.py) */
static u8 lbl_802E1CDC[0x40] __attribute__((section(".bss")));
Fn8010439CList lbl_802E1D1C __attribute__((section(".bss")));

void NuSpecialGetRadius(void *, f32 *, void *);

void *NuSpecialGetDrawMtx(void *);

void NuVecMtxTransform(f32 *, f32 *, void *);

extern f32 lbl_8040B000;

void NuVecRotateX(f32 *, f32 *, s32);

void NuVecAdd(f32 *, f32 *, f32 *);

s32 fn_8000ABDC(f32, f32);

void ResetPlayerContexts(void *);

extern f32 lbl_804097BC;

s32 NuSpecialExists(void *);

void fn_8000DC80(void *, f32 *);

void NuMtxPreScale(void *, f32 *);

extern f32 lbl_8040904C;

void ResetGameCamera(char *);

void *NuSpecialGetDrawPos(void *);

void GameCameraMakeMiniCut2(void *, void *, f32, f32, f32, f32, s32, s32);

void GameCameraMakeMiniCut(void *, s32, f32, f32, f32, f32);

extern f32 lbl_80409878;

extern f32 lbl_80409874;

s32 NewBuzz(s32, f32);

extern s32 lbl_801A9620[];

f32 fn_8000CD08(void *, void *, void *);

extern f32 lbl_801A9478[];

extern f32 lbl_801A947C[];

s32 qrand(void);

void GameObjectNearFloor(void *, void *);

void rtlDynamicEnable(s32, s32);

extern const f32 lbl_801A8E40[];

extern const f32 lbl_801A8E44[];

extern const f32 lbl_801A8E48[];

extern const f32 lbl_801A8E4C[];

extern f32 lbl_804097B0;

extern const f32 lbl_801A9088[];

extern const f32 lbl_801A908C[];

extern u8 *lbl_80409430;

extern f32 lbl_8040A72C;

extern s32 lbl_8040B058;

s32 StartHGobjAnim(void *);

void fn_800D4E70(void *);

extern const f32 lbl_801A9B64[];

struct TrigVec { s32 x, y, z; };

struct TrigEntry { u8 pad0[0x10]; struct TrigVec pos; u8 pad1C[0x14]; u8 flags; u8 hit; u8 pad32[2]; };

void CommunicateCode(u8 *, s32);

extern f32 lbl_801A9744[];

extern const f32 lbl_801A9748[];

extern s32 lbl_8040A700[2];

void fn_800DFAB0(s32, s32);

extern s32 lbl_8040A6E8;

extern f32 lbl_8040A6EC;

extern f32 lbl_8040A6F0;

struct ObstacleSfxPosition {
    f32 x, y, z;
};

struct ObstacleSfxEntry {
    struct ObstacleSfxPosition position;
    s16 id;
    u8 count;
    u8 pad;
};

struct ObstacleSfxList {
    u8 pad0[0x1998];
    struct ObstacleSfxEntry entries[64];
    s32 size;
};

extern struct ObstacleSfxPosition lbl_801B0ECC;

s32 ProcessMusicSpecialChanges(void);

s32 ProcessCutSpecialChanges(void);

void fn_8006C9E0(s32);

void fn_8006D4F0(s32);

s32 fn_8006E2C0(void);

s32 MusicSeeking(void);

void ResetPreSeek(void);

void SetPreSeekStartPoint(f32);

struct Fn800E5714Target {
    u8 pad0[0x28F];
    u8 flags28F;
};

struct Fn800E5714Player {
    u8 pad0[0x2F4];
    struct Fn800E5714Target *target;
    f32 f2F8;
    u8 pad2FC[8];
    s32 flags304;
};

struct ObstacleAudioCue {
    s16 id0, id2;
    s32 count;
    f32 times[5];
};

extern void *gPlayerPointers[];

extern struct ObstacleAudioCue lbl_801DD10C[];

extern s32 lbl_804096F4;

extern s32 lbl_8040B208;

extern s32 lbl_8040B210;

extern s32 lbl_8040B214;

extern s32 lbl_8040B218;

extern s32 lbl_8040B21C;

extern s32 lbl_8040B220;

extern f32 lbl_8040B224;

extern s32 lbl_8040B234;

f32 NuFmod(f32 value, f32 period);

f32 NuSinApprox(s32 angle);

void Text3DEx(char *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8, u8);

void DrawPanel3DObjectNoAlpha(f32, f32, f32, f32, f32, f32, u16, u16, u16, void *, s32);

extern f32 lbl_803E8394[];

extern f32 lbl_80409380;

extern f32 lbl_80409ACC;

extern f32 lbl_80409AD0;

extern f32 lbl_80409AD4;

extern f32 lbl_80409AD8;

s32 NuStrLen(char *s);

s32 NuStrCpy(char *, char *);

void DrawBuildUpBar(s32, s32, f32, f32, f32, f32);

extern char lbl_801A59EC[];

extern f32 lbl_801A59F4[];

extern f32 lbl_801A59F8[];

extern f32 lbl_801A59FC[];

extern f32 lbl_801A5A00[];

extern f32 lbl_80409384;

extern f32 lbl_80409388;

extern f32 lbl_8040938C;

extern u8 lbl_80409393;

extern u8 lbl_80409397;

extern u8 lbl_8040939B;

extern f32 lbl_80409690;

#include "nucore/nufpar.h"

struct numem_req_s;

void NuFParDestroy(struct numem_req_s *);

s32 fn_80006398(struct nufpar_s *);

s32 NuAToI(char *);

extern char lbl_801A5AB0[];

extern char lbl_801A5AC4[];

extern char lbl_801A5AD8[];

extern char lbl_801A5AEC[];

extern char lbl_801A5B00[];

extern char lbl_801A5B14[];

extern char lbl_801A5B28[];

extern char lbl_801A5B38[];

extern char *lbl_80408F6C;

extern char *lbl_8040B200;

struct NULOCALIZEDSTRING_s {
    char **dest;
    s32 id;
};

struct NULOCALIZEDSTRINGS_s {
    struct NULOCALIZEDSTRING_s entries[60];
};

extern struct NULOCALIZEDSTRINGS_s lbl_801A5B4C;

struct nugscn_s;

struct nuhspecial_s;

s32 NuSpecialFind(struct nugscn_s *, struct nuhspecial_s *, char *, s32);

struct NUMINIKITMODEL_s {
    u32 special[3];
    Fn801039DCMtx matrix;
    u8 pad4C[0x18];
    s8 orientation;
    u8 pad65[3];
};

struct NUMINIKITLEVEL_s {
    struct nugscn_s *scene;
    struct NUMINIKITMODEL_s *models;
    u8 count;
    s8 number;
    u8 padA[2];
};

struct NUMINIKITMAP_s {
    u8 pad0[0x1C0];
    struct nugscn_s *scene;
    u8 pad1C4[0x58];
    struct NUMINIKITLEVEL_s **miniKits;
};

extern char lbl_801A5974[];

extern char lbl_801A5980[];

extern char lbl_801E17A0[6][5];

#include "game/gamemenu.h"

void TubeCode(void *arg0);

extern char lbl_801A5A04[];

extern f32 lbl_801A5A0C[];

extern f32 lbl_801A5A10[];

extern f32 lbl_801A5A14[];

extern f32 lbl_801A5A18[];

extern const char lbl_801A5F74[];

extern const char lbl_801A5F80[];

extern const char lbl_801A5F8C[];

extern const char lbl_801A5F98[];

extern const char lbl_801A5FA4[];

extern const char lbl_801A5FB0[];

extern const char lbl_801A5FC0[];

extern const char lbl_801A5FD0[];

extern const char lbl_801A5FE0[];

extern const char lbl_801A5FF0[];

extern const char lbl_801A6004[];

extern const char lbl_801A6014[];

extern const char lbl_801A6020[];

extern const char lbl_801A602C[];

extern const char lbl_801A6038[];

extern const char lbl_801A6044[];

extern const char lbl_801A6054[];

extern const char lbl_801A6064[];

extern const char lbl_801A6074[];

extern const char lbl_801A6080[];

extern const char lbl_801A608C[];

f32 NuCosApprox(s32);

f32 NuSinApprox(s32);

void DrawPlayerIcon(s32, f32, f32, f32, s32, f32, f32, f32, s32);

s32 DrawPlayerIconPrompts(u8, s32, f32, s32, s32, u8, s32, f32, s32, s32);

void Map_DrawSelectModeMenu(s32, f32);

extern f32 lbl_801A58D4[];

extern f32 lbl_801A58D8[];

extern f32 lbl_801A58DC[];

extern f32 lbl_801A58E0[];

extern f32 lbl_801A58E4[];

extern f32 lbl_80408F00;

extern f32 lbl_804094A8;

extern f32 lbl_804094D0;

extern f32 lbl_804094D8;

extern f32 lbl_804094DC;

extern f32 lbl_8040A6E0;

extern f32 lbl_8040A6E4;

extern f32 lbl_8040AF74;

extern s16 lbl_8040B0DA;

extern u8 lbl_8040B0DD;

extern s32 lbl_8040B174;

extern const f32 lbl_801A58B8[];

extern const f32 lbl_801A58BC[];

extern u8 lbl_80408A88;

extern u8 lbl_80408A89;

extern u8 lbl_80408A8A;

extern u8 lbl_80408A8B;

extern u8 lbl_80408A8C;

extern u8 lbl_80408A8D;

extern u8 lbl_80408A8E;

extern u8 lbl_80408A8F;

extern u8 lbl_80408A90;

extern f32 lbl_80409664;

extern s32 lbl_8040AF10;

struct socksys_list_s;

f32 AnimListFrame(struct socksys_list_s *list, s32 item, s32 component);

extern s32 lbl_801A909C[];

extern s32 lbl_801A90C8[];

extern s32 lbl_801A90D4[];

extern f32 lbl_801A91D8[];

extern s32 lbl_801A90B0[];

extern s32 lbl_801A90A8[];

extern s32 lbl_801A90BC[];

u8 *PlayerOpponent(u8 *actor, s32 flags, f32 distanceLimit);

extern f32 lbl_801A9098[];

extern f32 lbl_8040A730;

extern f32 lbl_8040A734;

f32 NuVecXZDist(void *, void *, void *);

f32 NuFsqrt(f32);

void SetHintComplete(s32);

#define ZIP_P(a) (*(u8 **)((a) + 0xEEC))

#define ZIP_PATH(a) (**(u8 ***)(ZIP_P(a) + 0x62C))

void NuVecScale(void *, void *, f32);

void NuVecSub(void *, void *, void *);

s32 AddExplosion(void *, void *, s8, void *, s32, f32, f32);

extern s32 UpdateExplosion_Slam[];

struct BigJumpFlags {
    u32 hi : 17;
    u32 bigJump : 1;
    u32 lo : 14;
};

extern const f32 lbl_801A9090[];

extern const f32 lbl_801A9094[];

u8 *FindLock(u8 *, s32);

s32 OpenDoorObstacle(s32, u8 *, s32, s32, f32);

s32 IsCatagory(u8 *, s32);

s32 fn_80107A6C(u8 *, s32);

extern s32 lbl_801A9574[];

extern s32 lbl_801A9580[];

extern s32 lbl_801A958C[];

extern const f32 lbl_801A9598[];

extern const f32 lbl_801A959C[];

extern const f32 lbl_801A95A0[];

extern s32 lbl_801A9554[];

f32 *AnimListFrameArray(struct socksys_list_s *, s32);

extern const f32 lbl_801A95AC[];

extern const f32 lbl_801A95B0[];

extern const f32 lbl_801A95B4[];

extern f32 lbl_80409854;

void DeactivatePlayer(void *, f32);

s32 fn_8000ABDC(f32, f32);

void *AddGameMessage(void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

extern s32 lbl_801A9530[];

extern s32 lbl_801A9538[];

extern f32 NuVecNorm(void *, void *);

extern void fn_8000DCE0(s32 *, f32 *);

extern void fn_8000EFE0(s32 *, s32 *, s32 *);

extern s32 fn_800272A0(s32 *, s32 *, f32);

extern f32 NuRndrHackWaterLevel[];

extern f32 lbl_801A9438[], lbl_801A943C[], lbl_801A9440[], lbl_801A9444[], lbl_801A9448[];

extern s32 lbl_803E0158[];

extern u8 *lbl_8040AF5C;

void JetPackCode(u8 *, s32, s32, s32);

extern s32 lbl_801A993C[];

extern f32 lbl_804098B0;

extern f32 lbl_801A9948[];

extern f32 lbl_801A994C[];

extern f32 lbl_801A98D0[];

extern const f32 lbl_801A98D4[];

void NewBuzzFrames(s32, s32);

extern f32 lbl_801A98D8[];

extern const f32 lbl_801A98DC[];

/* The entry points share the retail instruction sequence but use separate float constants. */

static inline void UpdateMotionTimer(u8 *actor, s32 variant)
{
    f32 timer;
    f32 reset;
    f32 zero;
    s32 *pad;
    s32 pressed;
    s32 held;
    s32 trigger;
    s32 one;
    u8 *motion;
    u8 *modeMotion;
    u8 *resetMotion;
    u8 *toggleMotion;
    u8 mode;

    pad = *(s32 **)(*(u8 **)(actor + 0xEEC) + 0x61C);
    pressed = pad[2] & 0x40;
    held = pad[1] & 0x40;
    ResetCode(actor);
    motion = *(u8 **)(actor + 0xEEC);
    timer = *(f32 *)(motion + 0x6E0);
    zero = variant ? lbl_801A98DC[0] : lbl_801A98D4[0];
    reset = variant ? lbl_801A98D8[0] : lbl_801A98D0[0];
    if (timer > zero) {
        *(f32 *)(motion + 0x6E0) = timer - lbl_80408E9C;
    }

    modeMotion = *(u8 **)(actor + 0xEEC);
    mode = modeMotion[0x7E0];
    if (mode == 6 && actor[0x28F] == 0) {
        trigger = pressed != 0 || (held != 0 && *(f32 *)((*(u8 **)(actor + 0xEEC)) + 0x6E0) <= zero);
        if (trigger) {
            one = 1;
            NewBuzzFrames((*(s32 **)((*(u8 **)(actor + 0xEEC)) + 0x61C))[0], 1);
            (*(u8 **)(actor + 0xEEC))[0x7BC] = one;
            (*(u8 **)(actor + 0xEEC))[0x7C5] = one;
            *(s32 *)(actor + 0xF24) |= 0x80000;
            resetMotion = *(u8 **)(actor + 0xEEC);
            *(f32 *)(resetMotion + 0x6E0) = reset;
            toggleMotion = *(u8 **)(actor + 0xEEC);
            toggleMotion[0x7DC] = toggleMotion[0x7DC] == 0;
        }
    }

    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
}

void InterfaceCode(u8 *, s32, s32);

extern f32 lbl_801A97B8[];

extern f32 lbl_801A97BC[];

extern f32 lbl_801A9750[];

extern f32 lbl_801A9754[];

extern f32 lbl_801A96EC[];

extern f32 lbl_801A96F0[];

extern f32 lbl_801A9700[];

extern f32 lbl_801A9704[];

extern f32 lbl_801A98C8[];

extern f32 lbl_801A98CC[];

extern f32 lbl_801A991C[];

extern f32 lbl_801A9920[];

extern f32 lbl_801A992C[];

extern f32 lbl_801A9930[];

extern f32 lbl_801A98B0[];

extern f32 lbl_801A98B4[];

extern f32 lbl_801A9954[];

extern f32 lbl_801A9958[];

typedef enum {
    MOTION_FN_800FF014,
    MOTION_PROTOCOL,
    MOTION_FN_801016E8,
    MOTION_KAADU,
    MOTION_ASTROMECH,
    MOTION_FN_80100C38,
    MOTION_FN_801013FC,
    MOTION_FN_800FE2A0,
    MOTION_FN_80101F04
} MotionTimerEntry;

static inline f32 MotionTimerZero(MotionTimerEntry entry)
{
    if (entry == MOTION_PROTOCOL) {
        return lbl_801A97B8[0];
    }
    if (entry == MOTION_FN_801016E8) {
        return lbl_801A992C[0];
    }
    if (entry == MOTION_KAADU) {
        return lbl_801A98B0[0];
    }
    if (entry == MOTION_ASTROMECH) {
        return lbl_801A9700[0];
    }
    if (entry == MOTION_FN_80100C38) {
        return lbl_801A98C8[0];
    }
    if (entry == MOTION_FN_801013FC) {
        return lbl_801A991C[0];
    }
    if (entry == MOTION_FN_800FE2A0) {
        return lbl_801A96EC[0];
    }
    if (entry == MOTION_FN_80101F04) {
        return lbl_801A9954[0];
    }
    return lbl_801A9750[0];
}

static inline f32 MotionGravityLimit(MotionTimerEntry entry)
{
    if (entry == MOTION_PROTOCOL) {
        return lbl_801A97BC[0];
    }
    if (entry == MOTION_FN_801016E8) {
        return lbl_801A9930[0];
    }
    if (entry == MOTION_KAADU) {
        return lbl_801A98B4[0];
    }
    if (entry == MOTION_ASTROMECH) {
        return lbl_801A9704[0];
    }
    if (entry == MOTION_FN_80100C38) {
        return lbl_801A98CC[0];
    }
    if (entry == MOTION_FN_801013FC) {
        return lbl_801A9920[0];
    }
    if (entry == MOTION_FN_800FE2A0) {
        return lbl_801A96F0[0];
    }
    if (entry == MOTION_FN_80101F04) {
        return lbl_801A9958[0];
    }
    return lbl_801A9754[0];
}

/* The wrappers use distinct retail constants for the same motion sequence. */
static inline void UpdateMotionTimers(u8 *actor, MotionTimerEntry entry)
{
    f32 timer19;
    f32 timer1B;
    f32 timer26;
    s16 animation;
    u8 *refreshed19;
    u8 *motion26;
    u8 *motion1B;
    u8 *motion19;
    u8 *refreshed26;
    u8 *updated1B;
    u8 *refreshed1B;

    ResetCode(actor);
    ApplyGravity(actor, NULL,
                 MotionTimerZero(entry),
                 MotionGravityLimit(entry), NULL);

    motion19 = *(u8 **)(actor + 0xEEC);
    if (motion19[0x7DF] == 0x19) {
        *(f32 *)(motion19 + 0x714) -= lbl_80408E9C;
        refreshed19 = *(u8 **)(actor + 0xEEC);
        timer19 = *(f32 *)(refreshed19 + 0x714);
        if (timer19 <= MotionTimerZero(entry)) {
            ((s8 *)refreshed19)[0x7DF] = -1;
        }
    }

    motion26 = *(u8 **)(actor + 0xEEC);
    if (motion26[0x7DF] == 0x26) {
        f32 zero;
        timer26 = *(f32 *)(motion26 + 0x714);
        zero = MotionTimerZero(entry);
        do {
            if (timer26 > zero) {
                *(f32 *)(motion26 + 0x714) = timer26 - lbl_80408E9C;
            }
        } while (0);
        refreshed26 = *(u8 **)(actor + 0xEEC);
        if (*(f32 *)(refreshed26 + 0x714) <= zero && actor[0x285] != 0) {
            ((s8 *)refreshed26)[0x7DF] = -1;
            if (entry == MOTION_ASTROMECH || entry == MOTION_FN_80100C38 ||
                entry == MOTION_FN_801013FC || entry == MOTION_FN_800FE2A0) {
                *(f32 *)(actor + 0x80) = *(f32 *)(actor + 0x78) = zero;
            } else {
                *(f32 *)(actor + 0x78) = zero;
                *(f32 *)(actor + 0x80) = zero;
            }
        }
    }

    ForcedBackCode(actor);
    TubeCode(actor);
    if (entry == MOTION_KAADU || entry == MOTION_FN_80100C38 || entry == MOTION_FN_801013FC ||
        entry == MOTION_FN_800FE2A0) {
        return;
    }
    motion1B = *(u8 **)(actor + 0xEEC);
    if (motion1B[0x7DF] == 0x1B) {
        animation = *(s16 *)(motion1B + 0x7A6);
        if ((*(s32 **)(*(u8 **)(actor + 0x60) + 0xC))[animation] == 0 ||
            AnimPlaying(actor + 8, animation, 1, 0) != 0) {
            updated1B = *(u8 **)(actor + 0xEEC);
            *(f32 *)(updated1B + 0x714) -= lbl_80408E9C;
            refreshed1B = *(u8 **)(actor + 0xEEC);
            timer1B = *(f32 *)(refreshed1B + 0x714);
            if (timer1B <= MotionTimerZero(entry)) {
                ((s8 *)refreshed1B)[0x7DF] = -1;
            } else if ((u32)(*(u16 *)(actor + 0x1074) - 0x1D) <= 1) {
                SetProtocolDroidDeactivatedAction(actor);
            }
        }
    }
}

void ZapCode(u8 *, s32);

void JumpCode(u8 *, s32, s32, s32, s32, s32, s32);

extern s32 lbl_801A96F8[];

extern f32 lbl_8040988C;

extern f32 lbl_801A97C4[];

extern f32 lbl_801A97C8[];

extern s32 lbl_801A9898[];

extern s32 lbl_801A98A4[];

extern f32 lbl_801A98C0[];

extern f32 lbl_801A98C4[];

extern f32 lbl_801A9934[];

extern f32 lbl_801A9938[];

extern s32 lbl_801A976C[];

extern s32 lbl_801A9784[];

extern f32 lbl_801A9794[];

extern f32 lbl_801A9798[];

extern f32 lbl_801A979C[];

extern f32 lbl_801A97A0[];

extern f32 lbl_801A97A4[];

extern f32 lbl_801A97A8[];

extern s32 lbl_8040B068;

extern f32 lbl_801A97AC[];

extern f32 lbl_801A97B0[];

void TeleportCode(u8 *, s32);

extern f32 lbl_804098B4;

extern f32 lbl_801A9974[];

extern f32 lbl_801A9960[];

extern f32 lbl_801A9964[];

extern f32 lbl_801A9968[];

extern f32 lbl_801A996C[];

/* Both entry points use the same sequence with separate retail constants. */
static inline void UpdateFlaggedMotionTimer(u8 *actor, s32 variant)
{
    u8 *initialMotion;
    const volatile s32 *input;
    s32 held;
    s32 pressed;
    s32 held40;
    s32 pressed40;
    f32 zero;
    u8 *timerMotion;
    f32 timer;
    f32 resetTimer;
    u8 *switchMotion;
    u8 *triggerMotion;
    u8 *flagMotion;
    u8 *stateMotion;
    u8 *resetMotion;
    u8 *toggleMotion;
    u8 *animationMotion;
    u8 *refreshedMotion;
    s32 activate;
    s32 one;

    initialMotion = *(u8 **)(actor + 0xEEC);
    input = *(const volatile s32 **)(initialMotion + 0x61C);
    /* Sample the held and pressed words in retail order. */
    held = input[1];
    pressed = input[2];
    initialMotion[0x7B4] = 1;
    held40 = held & 0x40;
    pressed40 = pressed & 0x40;
    *(s32 *)(actor + 0xF24) |= 0x10000000;
    ResetCode(actor);
    ApplyGravity(actor, NULL, variant ? lbl_801A9968[0] : lbl_801A9960[0],
                 variant ? lbl_801A9968[0] : lbl_801A9960[0], NULL);

    timerMotion = *(u8 **)(actor + 0xEEC);
    timer = *(f32 *)(timerMotion + 0x6E0);
    zero = variant ? lbl_801A9968[0] : lbl_801A9960[0];
    resetTimer = variant ? lbl_801A996C[0] : lbl_801A9964[0];
    if (timer > zero) {
        *(f32 *)(timerMotion + 0x6E0) = timer - lbl_80408E9C;
    }

    switchMotion = *(u8 **)(actor + 0xEEC);
    if (switchMotion[0x7E0] == 6 && actor[0x28F] == 0) {
        activate = 0;
        if (pressed40 != 0 || (held40 != 0 && *(f32 *)(switchMotion + 0x6E0) <= zero)) {
            activate = 1;
        }
        if (activate != 0) {
            one = 1;
            triggerMotion = *(u8 **)(actor + 0xEEC);
            NewBuzzFrames(**(s32 **)(triggerMotion + 0x61C), 1);
            flagMotion = *(u8 **)(actor + 0xEEC);
            flagMotion[0x7BC] = one;
            stateMotion = *(u8 **)(actor + 0xEEC);
            stateMotion[0x7C5] = one;
            *(s32 *)(actor + 0xF24) |= 0x80000;
            resetMotion = *(u8 **)(actor + 0xEEC);
            *(f32 *)(resetMotion + 0x6E0) = resetTimer;
            toggleMotion = *(u8 **)(actor + 0xEEC);
            toggleMotion[0x7DC] = toggleMotion[0x7DC] == 0;
        }
    }

    animationMotion = *(u8 **)(actor + 0xEEC);
    if (animationMotion[0x7DF] == 0x19) {
        *(f32 *)(animationMotion + 0x714) -= lbl_80408E9C;
        refreshedMotion = *(u8 **)(actor + 0xEEC);
        if (*(f32 *)(refreshedMotion + 0x714) <= (variant ? lbl_801A9968[0] : lbl_801A9960[0])) {
            ((s8 *)refreshedMotion)[0x7DF] = -1;
        }
    }
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
}

struct nuhspecial_s {
    struct nugscn_s *scene;
    void *special;
    void *display;
};

struct ObstacleController {
    u8 pad0[8];
    struct nuhspecial_s special;
};

void fn_80007680(struct nulist_s *, struct nulnode_s *);

s32 fn_800076C4(s32 *);

void ObjectControllerDestroy(s32, s32);

void (*NuErrorProlog(char *, s32))(char *, ...);

extern char lbl_801A9C48[];

extern char lbl_801A9C60[];

/* The loop advances a separate cursor beginning at each entry's flags byte. */
struct ObstacleFlagEntry {
    u8 flags;
    u8 pad[0x33];
};

extern s32 fn_800AC304(s32);

extern s32 CollectIndex(s32);

extern u8 lbl_801D2DD4[];

extern f32 lbl_801A9034[];

void fn_801093A4(u8 *, u8 *);

void *fn_80105DEC(u8 *, const char *);

static inline u8 *FindObstacleState(u8 *world, s32 group, s32 state)
{
    u8 *entry = *(u8 **)(world + 0x238);
    s32 i;

    if (entry != NULL) {
        for (i = 0; i < *(s32 *)(world + 0x23C); i++) {
            if ((s8)entry[0x71] == group && (s8)entry[0x72] == state) {
                return entry;
            }
            entry += *(u16 *)(entry + 0x1C);
        }
    }
    return NULL;
}

static inline void SetObstacleStateVisibility(u8 *obstacle, s32 visible)
{
    s32 i = 0;

    if (i < obstacle[0x1E]) {
        u8 *object = obstacle + 0xA8;
        struct ObstacleFlagEntry *flags = (void *)(obstacle + 0xD8);

        do {
            if ((flags++->flags & 0x18) == 0) {
                NuSpecialSetVisibility(object, visible);
            }
            i++;
            object += 0x34;
        } while (i < obstacle[0x1E]);
    }
}

void SetGadgetOn(u8 *, u8 *, const char *);

struct nuvec_s {
    f32 x, y, z;
};

struct NUOBSTACLETRAJECTORY_s {
    u8 pad0[0x78];
    struct nuvec_s velocity;
    u8 pad84[0xC];
    struct nuvec_s position;
};

void NuVecScaleAccum(struct nuvec_s *, struct nuvec_s *,
                     struct nuvec_s *, f32);

f32 fn_8000CB50(struct nuvec_s *);

extern const f32 lbl_801A9A20[];

extern f32 lbl_801A9A24[];

extern const f32 lbl_801A9A28[];

extern f32 lbl_801A9A2C[];

extern s32 lbl_801A9BB0[];

extern s32 lbl_801A9BBC[];

extern const f32 lbl_801A9BC8[];

extern const f32 lbl_801A9BCC[];

extern const f32 lbl_801A9BD0[];

extern const f32 lbl_801A9B48[];

extern const f32 lbl_801A9B4C[];

extern const f32 lbl_801A9BF4[];

struct ObstacleDoorGroup {
    u8 *door;
    u16 size;
    u8 partCount;
    u8 flags;
    u8 required;
    u8 pad[3];
    u8 *conditions[2];
    u8 *parts[0];
};

void *NuSpecialGetInstAnim(void *);

extern f32 lbl_801A8FDC[];

extern f32 lbl_801A8FE0[];

extern s32 lbl_8040A728;

extern const f32 lbl_801A9BF0[];

extern f32 lbl_801A998C[];

extern f32 lbl_801A9990[];

extern u8 lbl_801D59B6[];

void ForceGlowCode(u8 *, s32);

void CloakMovement(u8 *);

void HairMovement(u8 *);

s32 fn_800076CC(s32 *, s32 *);

s32 NuSpecialGetVisibility(struct nuhspecial_s *);

extern f32 lbl_801A9BD4[];

extern f32 lbl_801A9BD8[];

extern f32 lbl_80409864;

extern f32 lbl_80409868;

extern f32 lbl_8040986C;

extern f32 lbl_80409870;

typedef struct {
    f32 angle;
    u8 pad04[0x1C];
    s16 maxAngle;
    u8 pad22[0x4];
    s16 minAngle;
    u8 bone;
    u8 flags;
    u8 pad2A[0xA];
} RotEntry_FC1BC;

typedef struct {
    u8 pad00[0x45];
    u8 unk45;
    u8 pad46[0x2];
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x18];
    u8 *unk64;
    u8 pad68[0xF00];
    RotEntry_FC1BC rot[3];
    u8 pad1004[0x7F];
    u8 rotCount;
} Actor_FC1BC;

extern f32 lbl_8040985C;

extern f32 lbl_80409860;

f32 fn_8000ED40(f32);

s32 fn_8006DD70(const char *, void *, f32);

void NewBuzzFrames(s32, s32);

f32 NuSinApprox(s32);

f32 NuCosApprox(s32);

extern f32 lbl_801A98F8[];

extern f32 lbl_80409898;

extern f32 lbl_8040989C;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_Gunship;

f32 NuAtan2(f32, f32);

void NuVecInvMtxTransform(void *, void *, void *);

extern f32 lbl_80409858;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_FBB08;

typedef struct {
    f32 roll;
    f32 pitch;
    f32 yaw;
    u8 pad0C[0x1A];
    s16 maxPitch;
    s16 maxYaw;
    u8 pad2A[0x2];
    s16 minPitch;
    s16 minYaw;
    u8 bone;
    u8 flags;
    u8 pad32[0x2];
} RotEntry_FBB08;

typedef struct {
    u8 pad00[0x45];
    u8 unk45;
    u8 pad46[0x2];
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x14];
    u8 *unk60;
    u8 *unk64;
    u8 pad68[0xE84];
    u8 *unkEEC;
    u8 padEF0[0x38];
    u32 unkF28;
    u8 padF2C[0x34];
    RotEntry_FBB08 rot[3];
    s32 lookActive;
    Vec3_FBB08 lookPos;
    f32 lookTimer;
    f32 lookDelay;
    u8 pad1014[0x6F];
    u8 rotCount;
    u8 pad1084[0x4];
    u8 unk1088;
} Actor_FBB08;

s32 fn_8006DE88(s32, void *, f32);

extern f32 lbl_80409888;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_FDDF4;

void ForcePushCode(u8 *, s32, s32, s32);

void LightSabreLightCode(u8 *);

void SwipeCode(u8 *, s32, s32);

void GetJediDebris(s32, s32 *, s32 *, s32);

s32 AnakinGreenSabre(u8 *);

void ComboRotateCode(u8 *, s32);

void BlockCode(u8 *, s32, s32, s32);

void fn_800F13BC(u8 *, s32, s32);

void fn_800F22E4(u8 *, s32, s32, s32, s32);

void ForceDeflectCode(u8 *, s32, s32, s32);

void ForceThrowCode(u8 *, s32, s32);

void ForceLightningCode(u8 *, s32, s32);

extern f32 lbl_801A9694[];

extern f32 lbl_801A91DC[];

extern f32 lbl_801A91E0[];

extern f32 lbl_801A91E4[];

extern s32 lbl_801A90FC[];

extern f32 lbl_801A8E7C[];

extern f32 lbl_801A8E80[];

extern f32 lbl_801A8E84[];

extern u8 lbl_803E8310[];

extern u8 lbl_803E8328[];

extern u8 lbl_803E8340[];

extern u8 lbl_803E8358[];

extern s32 OnOrInsidePlane(u8 *, u8 *, u8 *, s32, f32 *, f32);

/* Forward declarations for retail .text order */
void FinishStatusPacket(s32 arg0);

void NewStatusRumbleBuzz(s32 arg0, f32 arg1, f32 arg2, s32 arg3);

s32 fn_800DF25C(struct Fn800DF25CArg *arg0);

s32 fn_800DF2D4(struct Fn800DF25CArg *arg0);

void Map_DrawSelectMode(void);

void Map_FixUpMiniKits(struct NUMINIKITMAP_s *map, u8 **cursor);

void fn_800E2220(s32 current, s32 total, f32 x, f32 fade);

void Map_DrawAreaStats(s32 index, f32 fade);

void Map_DrawMiniKitPanel(s32 index, f32 fade);

void MakeMapPacket(void);

void Map_InitSelectMode(void);

void fn_800E283C(void);

void Map_UpdateKit(void);

void fn_800E2944(void);

void fn_800E2BA4(s32 arg0, s32 *arg1, Fn800E2BA4Out *out, char *buf1, char *buf2);

void fn_800E3278(s32 arg0);

void fn_800E32F8(s32 a);

void fn_800E3300(s32 arg0, s32 arg1, s32 arg2);

void fn_800E333C(void);

void fn_800E33CC(char *source, char *dest);

void UpdateRepeatSfx(void);

void PlayJumpSfx(void *arg0, s32 arg1);

void PlayFootStepSfx(void *arg0);

void PlayDieSfx(void *arg0);

void fn_800E3928(struct ObstacleSfxList *list, struct ObstacleSfxPosition *position, const char *soundName, s32 id);

void SetCharacterSfxBits(s32 *out, s32 *count, s32 id);

void ProcessMusicChanges(void);

void PlayLandSfx(void *arg0, s32 arg1);

void fn_800E631C(void);

void fn_800E6320(void);

void ResetRepeatSfx(void);

void PlayRepeatSfx(s32 *arg0, s32 arg1, f32 arg2, s32 arg3, f32 arg4);

void TickTockSfx(void);

void fn_800E64DC(void *arg0);

void fn_800E6504(void);

s32 fn_800E652C(void *arg0);

void CatchUpCode(void *arg0, s32 arg1, f32 arg2, f32 arg3);

void KeepVehicleOnScreen(u8 *p);

void ResetPodStuff(void);

void MovePlayer_PIVOT(void *arg0);

u8 *FindTeleport(u8 *actor);

void ZipUpCode(u8 *actor, s32 attach);

void DrawZipUps(u8 *world);

void NewTransfer(void *arg0, void *arg1);

s32 TagCharacter(void *arg0, void *arg1);

u8 *ComboOpponent(u8 *obj, f32 range);

s32 SetComboOpponent(u8 *actor, f32 distanceLimit, s32 updateAngle, s32 mode);

void WeaponScalingCode(void *arg0);

void fn_800ED36C(void *arg0, Fn800ED36CVec *pos, Fn800ED36CVec *out);

void BackFlipCode(void *arg0, s32 arg1);

void StartBigJump(u8 *actor, Fn800ED36CVec *target, s32 flag, f32 height);

void BigJumpCode(u8 *actor);

void WeaponOutCode(u8 *actor);

void WeaponInCode(u8 *actor);

s32 fn_800F10B4(u8 *arg0, s32 *arg1, s32 arg2, s32 *arg3);

void ForceFreezeCode(void *arg0);

void DrawForceGlowSprite(f32 *origin, s32 index, f32 radius, f32 opacity);

void RocketCode(u8 *actor, s32 enabled);

void RollCode(void *arg0);

void ShieldCode(void *arg0);

void PodBoostCode(void *arg0);

void fn_800FC4F4(void *arg0);

void FallLandCode(void *arg0);

void PostAnimate_JANGOFETT(void *arg0);

void Move_JEDI(u8 *arg0);

void Animate_YODA(u8 *arg0);

void fn_800FE2A0(u8 *actor);

void Animate_GUNGAN(void *arg0);

void Move_ASTROMECH(u8 *actor);

void PostAnimate_ASTROMECH(void *arg0);

void fn_800FEBEC(s32 arg0);

void Animate_BATTLEDROID(void *arg0);

void fn_800FF014(u8 *actor);

void Animate_PKDROID(void *arg0);

void Animate_DROIDEKA(void *arg0);

void Move_JEDISTARFIGHTER(u8 *actor);

void fn_800FF9FC(u8 *actor);

void Animate_BOY(void *arg0);

void Move_PROTOCOL(u8 *actor);

void Animate_PROTOCOL(void *arg0);

void Move_STAP(u8 *actor);

void PodCollisionCode(void *arg0);

void Move_KAADU(u8 *actor);

void fn_80100C38(u8 *actor);

void fn_80100D5C(u8 *actor);

void fn_80100E94(u8 *actor);

void Move_REPUBLICGUNSHIP(u8 *arg0);

void fn_801013FC(u8 *actor);

void Move_KAMINOANDROID(void *arg0);

void fn_801016E8(u8 *actor);

void Animate_SUPERBATTLEDROID(u8 *actor);

void Move_GEONOSIAN(u8 *actor);

void Animate_GEONOSIAN(void *arg0);

void fn_80101F04(u8 *actor);

void Animate_GONKDROID(void *arg0);

void fn_80102258(u8 *actor);

void fn_80102400(u8 *actor);

void Move_CLONEWALKER(void *arg0);

void Move_TRAININGREMOTE(u8 *actor);

void fn_8010286C(u8 *actor);

void Animate_PALPATINE(void *arg0);

s32 UsingForceFreeze(u8 *arg0);

void SetForceFreezeTarget(void *arg0, s32 arg1);

void EndForce(void *arg0);

void SeekMom(f32 *arg0, f32 *arg1, f32 *arg2);

void SeekVec(void *arg0, void *arg1, void *arg2, f32 farg0);

f32 SeekValF(f32 a, f32 b, f32 t);

s32 UnderWater(u8 *arg0);

s32 IntersectWater(u8 *arg0);

void Move_DEFAULT(s32 arg0);

void Animate_DEFAULT(u8* a);

void fn_801039DC(void *arg0, Fn801039DCMtx *arg1);

void fn_80103A78(struct nuvec_s *out, struct nuvec_s *start, struct NUOBSTACLETRAJECTORY_s *target, f32 speed, f32 gravity);

void fn_80103BC8(struct nuvec_s *out, struct nuvec_s *start, struct nuvec_s *position, struct nuvec_s *velocity, f32 speed, f32 gravity);

void fn_80103D18(void);

void NewBlockAction(void *arg0);

void ResetForceGlow(u8* a);

void StartRecoil(void *arg0, f32 *arg1);

void fn_80103F64(void);

void SetForceBack(f32 x, s32 a);

void DrawForceBackEffect(void *obj);

void ResetTransfers(void);

void StartDropIn(void *arg0);

void StartDropOut(void *arg0);

void PodLoseSpeed(void *arg0, s32 arg1, s32 arg2);

s32 MovingBackwards(u8 *arg0);

f32 FindGunshipHoverHeight(u8 *arg0);

f32 ForceAlongSock(void *arg0);

void ShoveObjectSysReset(void);

void AddShoveObject(void *obj, s16 arg1);

void UpdateZipUps(u8 *arg0);

void JangoRocket_Kill(s32 arg0, s32 arg1);

void JangoRocket_Deflect(void *arg0);

void SetProtocolDroidInterfaceAction(void *arg0);

void Animate_JEDISTARFIGHTER(void *arg0);

void Animate_STAP(void *arg0);

void fn_80104738(void *arg0);

void Animate_FALUMPASET(void *arg0);

void fn_80104858(void *arg0);

void fn_80104880(void *arg0);

void Animate_REPUBLICGUNSHIP(void *arg0);

void fn_801048FC(void *arg0);

void Animate_KAMINOANDROID(void *arg0);

void fn_80104A58(void *arg0);

void fn_80104AC4(void *arg0);

void fn_80104BB4(void *arg0);

void fn_80104C20(void *arg0);

void fn_80104CCC(void *arg0);

void fn_80104D38(void *arg0);

void Animate_CLONEWALKER(void *arg0);

void Animate_TRAININGREMOTE(void *arg0);

void fn_80104EB4(s32 arg0);

void Animate_DEXTER(void *arg0);

void fn_80104F50(s32 arg0);

void Animate_WA7(void *arg0);

void InitObstacleChains(void *world);

s32 fn_80105194(struct Fn80105194Self *arg0);

void UpdateObstacleChains(u8 *world);

void SetObstacleChainPhase(u8 *world, s32 group, s32 state);

void InitObstaclesOnce(u8 *world);

void StartObstacleCamera(void *arg0);

void TriggerObstacle(u8 *obj, u8 *player);

void UpdateObstacles(u8 *world);

void CloseDoorObstacle(const char *name, u8 *door);

void UpdateDoorObstacleAllPlayers(u8 *door);

void OpenAllDoors(void *world);

void CheckDoorTriggers(u8 *world);

void fn_8010859C(void *controllerPool);

void ResetObstacleBits(u8* a);

void LockDoor(const char* name, u8* entry);

void UnLockDoor(const char* name, u8* entry);

void SetDoorOpenedObstacle(struct Fn80105194Self *arg0);

void SetDoorClosedObstacle(void);

void FreeObstacleChainAnims(struct Fn80108930Obj *arg0, s32 arg1, s32 arg2);

void SetObstacleVisibility(struct Fn80105194Self *arg0, s32 arg1);

void *ObjectControlSysCreate(void *arg0, void *arg1, s32 arg2, s32 arg3);

void ObjectControlSysReset(void *arg0);

void *ObjectControllerCreate(void *pool, char *name);
extern f32 lbl_80409880;
extern f32 lbl_801A9650[];
extern f32 lbl_801A9654[];
struct NUOBSTACLEINPUT_s {
    s32 unk0;
    s32 held;
    s32 pressed;
};
static inline void GetHeldInputMasks(s32 held, s32 *held20, s32 *held40)
{
    *held40 = held & 0x40;
    *held20 = held & 0x20;
}
extern const f32 lbl_801A9C10[];
extern const f32 lbl_801A9C14[];
extern u8 lbl_803EACC4[];
struct NUFORCEOBJECT_s;
struct CutSceneState;
struct gcut_instance_view;
void CompleteForceObjects(struct NUFORCEOBJECT_s *);
struct gcut_instance_view *FindCutSceneInst(struct CutSceneState *, s32);
void NuAnimDataFixPtrs(struct gcut_instance_view *);
struct ObstaclePartAnim {
    u8 pad[0x4C];
    f32 frame;
    u32 flags;
};
struct ObstacleActivationPart {
    struct NUFORCEOBJECT_s *force;
    u8 pad04[4];
    struct ObstaclePartAnim *animation;
    u8 pad0C[0x20];
    u8 flags;
    u8 pad2D[7];
};

static const u32 unk_801A8DA8[19] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100,
};

s32 fn_800E652C(void *arg0) {
    u8 *p = arg0;
    f32 v[3];
    f32 h;
    f32 d;

    if (lbl_8040AFB8 == 0 && (*(s32 *)(p + 0x20C) & 0x01000000) &&
        *(f32 *)(*(u8 **)(*(u8 **)(p + 0xEEC) + 0x61C) + 0x28) > 0.0f &&
        !(*(u8 *)(p + 0x285) & 2) && *(u8 *)(p + 0x107C) != 0) {
        h = *(f32 *)(p + 0x1F0) / 0.21f;
        d = *(f32 *)(p + 0x18C) - *(f32 *)(p + 0x220);
        if (d > h * 0.035f && d < h * 0.125f) {
            NuVecRotateY(v, lbl_801D5988, *(u16 *)(p + 0x1068));
            if ((*(f32 *)(p + 0x638) - *(f32 *)(p + 0x6C)) * v[0] +
                    (*(f32 *)(p + 0x640) - *(f32 *)(p + 0x74)) * v[2] > 0.0f) {
                return 1;
            }
        }
    }
    return 0;
}

extern f32 lbl_80409744;
extern f32 lbl_80409748;

void ApplyGravity(u8 *obj, f32 *gravity, f32 hover_height, f32 seek_rate, f32 *ground_height) {
    s32 falling_hover;
    s32 hold_jump;
    f32 accel;
    s8 ctx;

    ctx = *(s8 *)(*(u8 **)(obj + 0xEEC) + 0x7DF);
    falling_hover = 0;
    if (ctx == 0x23) {
        hover_height = lbl_80409744;
        seek_rate = 8.0f;
    } else if (ctx == 0x28) {
        hover_height = lbl_80409748;
        seek_rate = 8.0f;
    }

    if ((*(s32 *)(obj + 0x20C) & 0x20000000) || (*(s32 *)(obj + 0xF28) & 0x20000000)) {
        return;
    }

    if (*(f32 *)(obj + 0x1058) != 3.4028235e38f) {
        hover_height = *(f32 *)(obj + 0x1058);
    }

    if (hover_height != 0.0f && *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x750) > 0.0f) {
        if (*(s32 *)((u8 *)lbl_80409410 + 0x19C) == 0xA) {
            hover_height = 0.0f;
        } else if (*(s16 *)(obj + 0x1074) == 7 && (*(s32 *)(obj + 0x20C) & 0x01000000)) {
            if (*(f32 *)(*(u8 **)(obj + 0xEEC) + 0x780) != 2000000.0f) {
                falling_hover = 2;
                if (*(f32 *)(*(u8 **)(obj + 0xEEC) + 0x750) >= 0.6f) {
                    *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x780) -= lbl_80408E9C * 3.0f;
                }
            }
        } else {
            hover_height -= *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x750) * 0.5f;
        }
    }

    if ((*(s8 *)(obj + 0x285) & 1) && *(u8 *)(obj + 0x107C) == 0 && *(f32 *)(obj + 0x7C) == 0.0f &&
        *(f32 *)(obj + 0xF4C) > NuCosApprox(0x38E)) {
        *(s8 *)(obj + 0x285) &= ~1;
    }

    if (hover_height == 0.0f && !(*(s32 *)(*(u8 **)(obj + 0x64) + 4) & 0x1000) && (*(s8 *)(obj + 0x285) & 1)) {
        *(f32 *)(obj + 0x7C) = 0.0f;
        return;
    }

    if ((*(s32 *)(*(u8 **)((u8 *)lbl_80409410 + 0x1A8) + 4) & 0x20) && gravity == NULL &&
        *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x64) + 0x20) + 0x20) == 0.0f) {
        return;
    }

    if (*(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7E5) == 4) {
        return;
    }
    if (*(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7DF) == 0x14 || *(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7DF) == 0x15) {
        return;
    }

    hold_jump = 0;
    if (gravity != NULL) {
        accel = *gravity;
    } else {
        if (hover_height != 0.0f && *(f32 *)(obj + 0x220) != 2000000.0f) {
            if (*(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7D5) == 0) {
                if (falling_hover == 2) {
                    f32 target_vel;
                    *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x738) = 0.0f;
                    target_vel = (*(f32 *)(obj + 0x70) - *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x780)) *
                                 *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x64) + 0x20) + 0x20) * 0.333f;
                    *(f32 *)(obj + 0x7C) = SeekValF(*(f32 *)(obj + 0x7C), target_vel, seek_rate);
                    return;
                } else {
                    f32 floor;
                    f32 y;
                    if (ground_height != NULL && *ground_height != 2000000.0f) {
                        floor = *ground_height;
                    } else {
                        floor = *(f32 *)(obj + 0x220);
                    }
                    if (*(f32 *)(obj + 0x224) != 2000000.0f && *(f32 *)(obj + 0x224) > floor && *(u8 *)(obj + 0x287) != 5) {
                        floor = *(f32 *)(obj + 0x224);
                    }
                    y = *(f32 *)(obj + 0x1BC);
                    if (*(s32 *)((u8 *)lbl_80409410 + 0x19C) == 3
                            ? !(lbl_803E8420[0] >= 1.0f && y > floor + 2.0f)
                            : !(lbl_803E8420[0] >= 1.0f && y > hover_height * 3.0f + floor)) {
                        f32 target_vel;
                        *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x738) = hover_height;
                        target_vel = (y - (floor + hover_height)) *
                                     *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x64) + 0x20) + 0x20) * 0.333f;
                        *(f32 *)(obj + 0x7C) = SeekValF(*(f32 *)(obj + 0x7C), target_vel, seek_rate);
                        return;
                    }
                }
            }
        } else if (*(u8 **)(obj + 0xEEC) != NULL && *(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7DF) == 0 &&
                   *(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7BE) == 3) {
            accel = *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x64) + 0x20) + 0x28);
            goto apply_accel;
        } else if (*(u8 **)(obj + 0xEEC) != NULL && *(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7DF) == 0 &&
                   *(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7BE) == 4) {
            accel = *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x64) + 0x20) + 0x2C);
            goto apply_accel;
        } else if (*(u8 **)(obj + 0xEEC) != NULL && *(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7DF) == 0 &&
                   *(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7BE) == 5) {
            if (*(u8 *)(obj + 0x289) == 0x1A) {
                *(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7CB) = 3;
                goto clear_timer;
            }
            if (*(s32 *)(*(u8 **)(*(u8 **)(obj + 0xEEC) + 0x61C) + 4) & 0x20) {
                if (*(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7CB) == 3) {
                    accel = *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x64) + 0x20) + 0x30);
                    goto apply_accel;
                } else if (*(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7CB) == 2) {
                    *(f32 *)(obj + 0x7C) = 0.0f;
                    return;
                } else {
                    hold_jump = 1;
                }
            } else {
clear_timer:
                if (*(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7CB) == 2) {
                    *(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7CB) = 3;
                }
                *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x6FC) = 0.0f;
            }
        }
        accel = *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x64) + 0x20) + 0x20);
        if (*(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7D5) == 3) {
            accel = -accel;
        } else if (*(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7D5) == 2) {
            accel = -2.0f;
        } else if (fn_800E652C(obj) != 0) {
            accel *= 2.0f;
        }
    }
apply_accel:
    {
        f32 prev_vy = *(f32 *)(obj + 0x7C);
        if (*(s8 *)(obj + 0x285) == 0 || *(s8 *)(obj + 0x285) == 2) {
            *(f32 *)(obj + 0x7C) = accel * lbl_80408E9C + prev_vy;
        }
        if (hold_jump != 0 && prev_vy > 0.0f && *(f32 *)(obj + 0x7C) <= 0.0f) {
            if (*(f32 *)(*(u8 **)(*(u8 **)(obj + 0x64) + 0x20) + 0x64) > 0.0f) {
                *(f32 *)(obj + 0x7C) = 0.0f;
                *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x6FC) = *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x64) + 0x20) + 0x64);
                if (!(*(s32 *)(obj + 0x20C) & 0x01000000)) {
                    *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x6FC) *= 1.5f;
                }
                *(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7CB) = 2;
            } else {
                *(u8 *)(*(u8 **)(obj + 0xEEC) + 0x7CB) = 3;
            }
        }
    }
}

s32 ResetCode(u8 *obj)
{
    u8 *e;
    f32 t;
    s16 type;

    (*(u8 **)(obj + 0xEEC))[0x7C2] = 0;
    *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x5D4) = (f32)qrand() * lbl_801A8E40[0] * lbl_801A8E44[0] - lbl_801A8E48[0];
    *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x5D8) = (f32)qrand() * lbl_801A8E40[0] * lbl_801A8E44[0] - lbl_801A8E48[0];
    *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x5DC) = (f32)qrand() * lbl_801A8E40[0] * lbl_801A8E44[0] - lbl_801A8E48[0];
    *(s32 *)(*(u8 **)(obj + 0xEEC) + 0x684) = 0;
    *(s32 *)(*(u8 **)(obj + 0xEEC) + 0x680) = 0;
    *(s32 *)(*(u8 **)(obj + 0xEEC) + 0x644) = 0;
    (*(u8 **)(obj + 0xEEC))[0x7BC] = 0;
    (*(s8 **)(obj + 0xEEC))[0x7E1] = -1;
    *(u32 *)(*(u8 **)(obj + 0xEEC) + 0x7B0) &= ~0x08000000;
    *(u32 *)(*(u8 **)(obj + 0xEEC) + 0x7B0) &= ~0x20000000;
    (*(u8 **)(obj + 0xEEC))[0x7D0] = 1;
    (*(u8 **)(obj + 0xEEC))[0x7DA] = 0;
    *(s32 *)(*(u8 **)(obj + 0xEEC) + 0x6A4) = 0;
    *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x738) = lbl_801A8E4C[0];
    {
    s8 *q = *(s8 **)(obj + 0xEEC);
    q[0x7EB] = -1;
    q[0x7EA] = -1;
    q[0x7E9] = -1;
    q[0x7E8] = -1;
    }
    *(s16 *)(obj + 0x5A) = -1;
    type = *(s16 *)(obj + 0x1074);
    if (type != 7 && type != 0x43 && type != 0xF) {
        if (!(*(s32 *)(*(u8 **)(obj + 0x64) + 4) & 0x40)) {
            (*(u8 **)(obj + 0xEEC))[0x7CB] = 0;
        }
    }
    if (obj[0x285] != 0) {
        *(f32 *)(*(u8 **)(obj + 0xEEC) + 0x6E8) = lbl_804097B0;
    } else {
        e = *(u8 **)(obj + 0xEEC);
        t = *(f32 *)(e + 0x6E8);
        if (t > lbl_801A8E4C[0]) {
            *(f32 *)(e + 0x6E8) = t - lbl_80408E9C;
        }
    }
    GameObjectNearFloor(obj, *(u8 **)(obj + 0xEEC) + 0x760);
    if (*(s32 *)(*(u8 **)(obj + 0xEEC) + 0x820) != -1) {
        rtlDynamicEnable(*(s32 *)(*(u8 **)(obj + 0xEEC) + 0x820), 0);
    }
}

/* Retail .rodata 0x801A8E40..0x801A8E60 (stripped/unmatched pool). */
static const u32 unk_801A8E40[8] = {
    0x37800080, 0x3CF5C28F, 0x3C75C28F, 0, 0, 0x40400000, 0xBF800000, 0x3F800000,
};

void CatchUpCode(void *arg0, s32 arg1, f32 arg2, f32 arg3) {
    u8 *p = arg0;
    u8 *other;
    u8 *tbl;
    s32 team;
    u8 wrap;
    f32 off;
    f32 f;
    f32 d;

    if (*(s8 *)(p + 0x284) == -1) {
        return;
    }
    off = 0.0f;
    *(f32 *)(*(u8 **)(p + 0xEEC) + 0x724) = off;
    team = *(s8 *)(p + 0x601);
    if (team == -1) {
        return;
    }
    tbl = *(u8 **)(lbl_80409410 + 0x2DC);
    if (tbl == NULL) {
        return;
    }
    if (arg1 != 0 && !(*(s32 *)(p + 0x20C) & 0x01000000)) {
        return;
    }
    wrap = *(u8 *)(*(u8 **)tbl + team * 0x104 + 0x2F);
    other = NULL;
    if (p == gPlayer1Pointer[0]) {
        other = gPlayer1Pointer[1];
        if (other == NULL) {
            return;
        }
        if (!(*(s32 *)(p + 0x20C) & 0x01000000) || (*(s32 *)(other + 0x20C) & 0x01000000)) {
            goto check;
        }
        return;
    } else if (p == gPlayer1Pointer[1]) {
        other = gPlayer1Pointer[0];
        if (other == NULL) {
            return;
        }
        if ((*(s32 *)(p + 0x20C) & 0x01000000) && !(*(s32 *)(other + 0x20C) & 0x01000000)) {
            return;
        }
    }
check:
    if (other == NULL) {
        return;
    }
    if (*(s8 *)(other + 0x601) != team) {
        return;
    }
    if (arg1 != 0 && !(*(s32 *)(other + 0x20C) & 0x01000000)) {
        return;
    }
    f = *(f32 *)(other + 0x630);
    if (off > 0.0f) {
        f += off;
        if (f >= 1.0f) {
            if (wrap) {
                f -= 1.0f;
            } else {
                f = 1.0f;
            }
        }
    }
    d = *(f32 *)(p + 0x630) - f;
    if (wrap) {
        if (d >= 0.5f) {
            d -= 1.0f;
        } else if (d <= -0.5f) {
            d += 1.0f;
        }
    }
    if (d < 0.0f) {
        *(f32 *)(*(u8 **)(p + 0xEEC) + 0x724) = -d / arg2;
        if (*(f32 *)(*(u8 **)(p + 0xEEC) + 0x724) > arg3) {
            *(f32 *)(*(u8 **)(p + 0xEEC) + 0x724) = arg3;
        }
    }
}

void KeepVehicleOnScreen(u8 *p)
{
    f32 dist;
    f32 limit;
    f32 k;
    f32 s;
    f32 old;
    s32 a;

    if (lbl_803E8420[0] < lbl_801A8E7C[0]) {
        return;
    }
    a = *(s32 *)(lbl_80409410 + 0x19C);
    if (a != 3 && *(s32 *)(lbl_80409410 + 0x198) != 0x4D && a != 0xD) {
        return;
    }
    if (*(s32 *)(lbl_80409410 + 0x19C) == 0xD) {
        limit = lbl_801A8E80[0];
    } else {
        limit = lbl_801A8E7C[0];
    }
    OnOrInsidePlane(p + 0x90, lbl_803E8310, lbl_803E8310 + 0xC, 0, &dist, lbl_801A8E84[0]);
    if (dist < limit) {
        k = -((dist - limit) / limit);
        old = *(f32 *)(p + 0xF3C);
        s = *(f32 *)(*(u8 **)(*(u8 **)(p + 0x64) + 0x20) + 0x18);
        goto apply1;
    }
    OnOrInsidePlane(p + 0x90, lbl_803E8328, lbl_803E8328 + 0xC, 0, &dist, lbl_801A8E84[0]);
    if (dist < limit) {
        k = -((dist - limit) / limit);
        old = *(f32 *)(p + 0xF3C);
        s = -*(f32 *)(*(u8 **)(*(u8 **)(p + 0x64) + 0x20) + 0x18);
    apply1:
        s = s * (k + k) + old;
        *(f32 *)(p + 0xF3C) = s;
    }
    OnOrInsidePlane(p + 0x90, lbl_803E8340, lbl_803E8340 + 0xC, 0, &dist, lbl_801A8E84[0]);
    if (dist < limit) {
        k = -((dist - limit) / limit);
        old = *(f32 *)(p + 0xF40);
        s = -*(f32 *)(*(u8 **)(*(u8 **)(p + 0x64) + 0x20) + 0x18);
        goto apply2;
    }
    OnOrInsidePlane(p + 0x90, lbl_803E8358, lbl_803E8358 + 0xC, 0, &dist, lbl_801A8E84[0]);
    if (dist < limit) {
        k = -((dist - limit) / limit);
        old = *(f32 *)(p + 0xF40);
        s = *(f32 *)(*(u8 **)(*(u8 **)(p + 0x64) + 0x20) + 0x18);
    apply2:
        s = s * (k + k) + old;
        *(f32 *)(p + 0xF40) = s;
    }
}

/* Retail .rodata 0x801A8E70..0x801A8EC4 (stripped/unmatched pool). */
static const u32 unk_801A8E70[21] = {
    0, 0x3F800000, 0x41000000, 0x3F800000, 0x3F000000, 0, 0x41000000, 0,
    0x3F800000, 0xBF800000, 0x3FC00000, 0x3ECCCCCD, 0x3F000000, 0, 0x43300000, 0x80000000,
    0x41000000, 0, 0x43300000, 0x80000000, 0x3F800000,
};

void ResetPodStuff(void) {
    f32 len;
    s32 i;
    void *x;

    i = *(s16 *)(*(u8 **)(lbl_80408DF0 + 0x1C) + 0x44);
    if (i != -1 &&
        (x = *(void **)(*(u8 **)(*(u8 **)(lbl_80408DF0 + 0x18) + i * 0x54 + 0xC) + 4)) != NULL) {
        len = fn_800215F0(x);
    } else {
        len = 0.0f;
    }
    for (i = 0; i < 2; i++) {
        lbl_80409760[i] = 0.0f;
        lbl_80409768[i] = 0.0f;
        lbl_80409770[i] = 1.0f;
        if (len > 0.0f) {
            lbl_80409770[i] += (f32)qrand() * 1.5259022e-05f * (len - 1.0f);
        }
    }
}

struct e83e4_ctrl_s {
    u8 pad0[0x28];
    f32 unk28;
    f32 unk2C;
};

struct e83e4_eec_s {
    u8 pad0[0x14E];
    u16 unk14E;
    u8 pad150[0x61C - 0x150];
    struct e83e4_ctrl_s *ctrl;
    u8 pad620[0x708 - 0x620];
    f32 unk708;
    u8 pad70C[0x724 - 0x70C];
    f32 unk724;
    u8 pad728[0x7B0 - 0x728];
    u32 unk7B0;
};

struct e83e4_sub20_s {
    u8 pad0[0x18];
    f32 unk18;
    u8 pad1C[0x4C - 0x1C];
    f32 unk4C;
};

struct e83e4_sub64_s {
    u8 pad0[0x20];
    struct e83e4_sub20_s *unk20;
};

struct e83e4_obj_s {
    u8 pad0[0x64];
    struct e83e4_sub64_s *unk64;
    u8 pad68[4];
    struct nuvec_s pos;
    struct nuvec_s vel;
    u8 pad84[0x18C - 0x84];
    f32 unk18C;
    u8 pad190[0x220 - 0x190];
    f32 unk220;
    u8 pad224[0x27C - 0x224];
    u16 rotX;
    u16 rotY;
    u16 rotZ;
    u8 pad282[2];
    s8 unk284;
    u8 pad285[0x601 - 0x285];
    s8 unk601;
    u8 pad602[0x624 - 0x602];
    u16 unk624;
    u16 unk626;
    u8 pad628[4];
    f32 unk62C;
    u8 pad630[0xEEC - 0x630];
    struct e83e4_eec_s *eec;
    u8 padEF0[0xF3C - 0xEF0];
    struct nuvec_s targetVel;
    struct nuvec_s unkF48;
    u8 padF54[0x1066 - 0xF54];
    u16 unk1066;
    u16 unk1068;
    u8 pad106A[0x107E - 0x106A];
    u8 unk107E;
};

extern f32 lbl_80409778;
extern f32 lbl_8040977C;
extern u16 lbl_8040B05C;
extern u16 lbl_8040B05E;
extern f32 lbl_80409758;
extern s32 lbl_8040AFA8;
void FindAnglesZX(void *, s32, s32);
void MoveInactiveVehicle(void *, s32);

static inline f32 MovePlayer_DampF32(f32 cur, f32 target, f32 rate) {
    rate *= lbl_80408E9C;
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    return cur + (target - cur) * rate;
}

static inline f32 MovePlayer_AddWind(void *arg0) {
    u8 *p = arg0;
    f32 v[3];

    if (*(s8 *)(p + 0x601) != -1) {
        f32 r = 0.0f;
        if (lbl_8040B000 != 0.0f) {
            r = lbl_8040B000 * lbl_8040AFE8;
            r *= *(f32 *)(*(u8 **)(p + 0xEEC) + 0x724) + 1.0f;
            v[1] = 0.0f;
            v[0] = 0.0f;
            v[2] = r;
            NuVecRotateX(v, v, *(u16 *)(p + 0x624));
            NuVecRotateY(v, v, *(u16 *)(p + 0x626));
            NuVecAdd((f32 *)(p + 0xF3C), (f32 *)(p + 0xF3C), v);
        }
        return r;
    }
    return 0.0f;
}

void MovePlayer_POD(void *arg0) {
    struct e83e4_obj_s *o = arg0;
    struct e83e4_eec_s *eec = o->eec;
    struct e83e4_ctrl_s *ctrl = eec->ctrl;
    f32 stick = ctrl->unk2C;
    u16 rot = 0;
    s32 playerIdx;
    u16 angX;
    u16 angZ;
    struct nuvec_s rate;

    if (eec->unk708 == 0.0f) {
        return;
    }

    if (o->unk284 != -1 && *(s32 *)(lbl_80409410 + 0x198) == 0x1B && lbl_8040B068 != 1) {
        if ((lbl_80408F00 != -0.1f || lbl_8040AFA8 != 0) && o->unk601 != -1 && o->unk62C < 20.0f) {
            stick = -0.625f;
        }
    }

    playerIdx = o->unk284;
    if (playerIdx <= 1) {
        f32 step = lbl_80408E9C * lbl_80409778 * fn_8000ED40(stick);
        if (lbl_80409760[playerIdx] > stick) {
            lbl_80409760[playerIdx] -= step;
            if (lbl_80409760[playerIdx] < stick) {
                lbl_80409760[playerIdx] = stick;
            }
        } else if (lbl_80409760[playerIdx] < stick) {
            lbl_80409760[playerIdx] += step;
            if (lbl_80409760[playerIdx] > stick) {
                lbl_80409760[playerIdx] = stick;
            }
        }
        if (lbl_80409760[playerIdx] > 0.0f) {
            lbl_80409760[playerIdx] -= lbl_80408E9C * lbl_8040977C;
            if (lbl_80409760[playerIdx] < 0.0f) {
                lbl_80409760[playerIdx] = 0.0f;
            }
        } else if (lbl_80409760[playerIdx] < 0.0f) {
            lbl_80409760[playerIdx] += lbl_80408E9C * lbl_8040977C;
            if (lbl_80409760[playerIdx] > 0.0f) {
                lbl_80409760[playerIdx] = 0.0f;
            }
        }
        (*(f32 *)((u8 *)lbl_80409768 + playerIdx * 4)) = MovePlayer_DampF32(
            *(f32 *)((u8 *)lbl_80409768 + playerIdx * 4), lbl_80409760[playerIdx], 8.0f);
    }

    o->unk107E = 2;
    if (o->unk601 != -1) {
        rot = o->eec->unk14E;
    }

    if (o->unk220 != 2000000.0f) {
        f32 w = o->unk18C - o->unk220;
        if (w < 0.5f) {
            w = 1.0f;
        } else if (w < 1.5f) {
            w = 1.0f - (w - 0.5f);
        } else {
            w = 0.0f;
        }
        FindAnglesZX(&o->unkF48, 0, 0);
        angX = (u16)(s32)((f32)RotDiff(0, lbl_8040B05C) * w);
        angZ = (u16)(s32)((f32)RotDiff(0, lbl_8040B05E) * w);
    } else {
        angZ = 0;
        angX = 0;
    }

    o->rotX = SeekRot(o->rotX, angX, 8.0f);
    o->rotZ = SeekRot(o->rotZ, angZ, 8.0f);

    if (o->eec->unk7B0 & 0x04000000) {
        MoveInactiveVehicle(o, 1);
    } else {
        o->targetVel.z = 0.0f;
        o->targetVel.y = 0.0f;
        o->targetVel.x = 0.0f;
        if (o->unk601 != -1) {
            if (playerIdx <= 1) {
                o->targetVel.x = lbl_80409768[playerIdx] * o->unk64->unk20->unk18;
            } else {
                o->targetVel.x = stick * ctrl->unk28;
            }
            o->targetVel.y = 0.0f;
        }
        ((void (*)(void *, s32))KeepVehicleOnScreen)(o, 0);
        if (o->targetVel.x != 0.0f || o->targetVel.y != 0.0f || o->targetVel.z != 0.0f) {
            NuVecRotateY((f32 *)&o->targetVel, &o->targetVel, rot);
        }
        MovePlayer_AddWind(o);
        rate.z = o->unk64->unk20->unk4C;
        rate.y = rate.z;
        rate.x = rate.z;
        o->vel.x = MovePlayer_DampF32(o->vel.x, o->targetVel.x, rate.x);
        o->vel.z = MovePlayer_DampF32(o->vel.z, o->targetVel.z, rate.z);
    }

    o->unk1068 = fn_8000ABDC(o->targetVel.x, o->targetVel.z);
    o->unk1066 = o->rotY = SeekRot(o->unk1066, o->unk1068, lbl_80409758);
}

/* Retail .rodata 0x801A8F08..0x801A8F6C (stripped/unmatched pool). */
static const u32 unk_801A8F08[25] = {
    0, 0x41000000, 0x3F800000, 0, 0x41000000,
    0x3E4CCCCD, 0x41200000, 0x40400000, 0x40A00000, 0x40000000, 0x3F000000, 0x3F800000, 0x3F333333,
    0x40C00000, 0x3F19999A, 0x3E99999A, 0x43300000, 0x80000000, 0x37800080, 0x42700000, 0x42000000,
    0x3F4CCCCD, 0x40800000, 0x3F666666, 0x3DCCCCCD,
};

void MovePlayer_PIVOT(void *arg0) {
    u8 *p = arg0;
    u8 *q;
    Fn800EA4B4Obj *o = arg0;
    f32 *v;
    f32 k[3];
    f32 t;
    f32 dt;
    f32 a, b, c, d;

    q = *(u8 **)(*(u8 **)(p + 0xEEC) + 0x61C);
    *(u8 *)(p + 0x107E) = 3;
    *(u16 *)(p + 0x27C) = SeekRot(*(u16 *)(p + 0x27C), (s32)(*(f32 *)(q + 0x30) * 5461.0f), 8.0f);
    *(u16 *)(*(u8 **)(p + 0xEEC) + 0x7AE) =
        SeekRot(*(u16 *)(*(u8 **)(p + 0xEEC) + 0x7AE), (s32)(*(f32 *)(q + 0x2C) * 5461.0f), 8.0f);
    if (*(f32 *)(p + 0x210) != 0.0f || *(f32 *)(p + 0x218) != 0.0f) {
        o->xF3C = *(f32 *)(p + 0x210);
        o->xF44 = *(f32 *)(p + 0x218);
        *(f32 *)(p + 0x218) = 0.0f;
        *(f32 *)(p + 0x210) = 0.0f;
    } else {
        v = PlayerStartPos(p);
        o->xF3C = (v[0] - *(f32 *)(p + 0x6C)) * 5.0f;
        o->xF44 = (v[2] - *(f32 *)(p + 0x74)) * 5.0f;
    }
    k[2] = 10.0f;
    k[1] = 10.0f;
    k[0] = 10.0f;
    dt = lbl_80408E9C;
    a = o->x78;
    b = o->xF3C;
    t = dt * k[0];
    if (t > 1.0f) {
        t = 1.0f;
    }
    c = o->x80;
    d = o->xF44;
    o->x78 = (b - a) * t + a;
    t = dt * k[2];
    if (t > 1.0f) {
        t = 1.0f;
    }
    o->x80 = (d - c) * t + c;
}

u8 *FindTeleport(u8 *actor)
{
    u8 *scene;
    register u8 *currentScene asm("r9");
    register f32 bestDistanceSquared asm("fr30");
    f32 radiusSquared;
    f32 excludedFrame;
    s32 index;
    s32 bestIndex;
    s32 count;
    u8 *entry;

    currentScene = lbl_80409410;
    entry = *(u8 **)(currentScene + 0x220);
    scene = currentScene;
    if (entry != NULL) {
        radiusSquared = 2.0f * *(f32 *)(actor + 0xBC);
        radiusSquared *= radiusSquared;
        index = 0;
        bestDistanceSquared = lbl_801A8FDC[0];
        asm("" : "+f"(bestDistanceSquared));
        bestIndex = -1;
        if (index < *(s32 *)(scene + 0x224)) {
            excludedFrame = lbl_801A8FE0[0];
            do {
                void *special = entry + 0x10;
                u8 *animation;

                if (NuSpecialExists(special) == 0 ||
                    (animation = NuSpecialGetInstAnim(special)) == NULL ||
                    (*(s32 *)(animation + 0x50) >= 0 && *(f32 *)(animation + 0x4C) != excludedFrame)) {
                    s32 useEntryRange = entry[0xC] & 2;
                    f32 distanceSquared = fn_8000CD08(actor + 0x90, *(u8 **)(*(u8 **)entry + 8), NULL);

                    if (useEntryRange) {
                        if (distanceSquared < *(f32 *)(entry + 8)) {
                            goto check_first;
                        }
                    } else if (distanceSquared < radiusSquared) {
check_first:
                        if (bestIndex == -1 || distanceSquared < bestDistanceSquared) {
                            bestDistanceSquared = distanceSquared;
                            lbl_8040A728 = 0;
                            bestIndex = index;
                        }
                    }
                    if (!(entry[0xC] & 1)) {
                        u8 *path = *(u8 **)entry;
                        distanceSquared = fn_8000CD08(actor + 0x90,
                                              *(u8 **)(path + 8) + (*(s16 *)path - 1) * *(s16 *)(path + 2),
                                              NULL);
                        if (useEntryRange) {
                            if (distanceSquared < *(f32 *)(entry + 8)) {
                                goto check_last;
                            }
                        } else if (distanceSquared < radiusSquared) {
check_last:
                            if (bestIndex == -1 || distanceSquared < bestDistanceSquared) {
                                bestDistanceSquared = distanceSquared;
                                lbl_8040A728 = 1;
                                bestIndex = index;
                            }
                        }
                    }
                }
                index++;
                entry += 0x1C;
                currentScene = lbl_80409410;
                count = *(s32 *)(currentScene + 0x224);
                scene = currentScene;
            } while (index < count);
        }
        if (bestIndex != -1) {
            goto found;
        }
    }
    return NULL;

found:
    return *(u8 **)(scene + 0x220) + bestIndex * 0x1C;
}

/* Retail .rodata 0x801A8F84..0x801A8FA4 (pool of MovePlayer_ROTATIONAL). */
struct rot_player_s {
    u8 pad0[0x601];
    s8 unk601;
    u8 pad602[0x624 - 0x602];
    u16 unk624;
    u16 unk626;
};

struct rot_eec_s {
    u8 pad0[0x61C];
    struct rot_ctrl_s {
        u8 pad0[0x2C];
        f32 unk2C;
        f32 unk30;
    } *ctrl;
    u8 pad620[0x730 - 0x620];
    f32 unk730;
    u8 pad734[0x7AA - 0x734];
    u16 unk7AA;
};

struct rot_sub20_s {
    u8 pad0[0xC];
    f32 unkC;
};

struct rot_sub64_s {
    u8 pad0[0x20];
    struct rot_sub20_s *unk20;
};

struct rot_obj_s {
    u8 pad0[0x64];
    struct rot_sub64_s *unk64;
    u8 pad68[4];
    struct nuvec_s pos;
    struct nuvec_s vel;
    u8 pad84[0x27C - 0x84];
    u16 rotX;
    u16 rotY;
    u8 pad280[0x440 - 0x280];
    s32 flags440;
    u8 pad444[0x45C - 0x444];
    f32 unk45C;
    u8 pad460[0xEEC - 0x460];
    struct rot_eec_s *eec;
    u8 padEF0[0xF04 - 0xEF0];
    f32 unkF04;
    u8 padF08[0xF24 - 0xF08];
    s32 flagsF24;
    u8 padF28[0xF3C - 0xF28];
    struct nuvec_s targetVel;
    u8 padF48[0x1066 - 0xF48];
    u16 unk1066;
    u16 unk1068;
    u8 pad106A[0x107E - 0x106A];
    u8 unk107E;
};

struct rot_sock_entry_s {
    u8 pad0[0x6C];
    f32 unk6C;
    u8 pad70[0x104 - 0x70];
};

struct rot_sock_s {
    struct rot_sock_entry_s *entries;
};

extern struct rot_player_s *lbl_80409004;
extern s32 lbl_80409780;

static inline void MovePlayer_ApplyDamping(struct nuvec_s *vel, struct nuvec_s *target, struct nuvec_s *rate) {
    struct nuvec_s s;
    s.x = rate->x * lbl_80408E9C;
    if (s.x > 1.0f) {
        s.x = 1.0f;
    }
    s.y = rate->y * lbl_80408E9C;
    if (s.y > 1.0f) {
        s.y = 1.0f;
    }
    s.z = rate->z * lbl_80408E9C;
    if (s.z > 1.0f) {
        s.z = 1.0f;
    }
    if (target != NULL) {
        vel->x += (target->x - vel->x) * s.x;
        vel->y += (target->y - vel->y) * s.y;
        vel->z += (target->z - vel->z) * s.z;
    } else {
        vel->x -= vel->x * s.x;
        vel->y -= vel->y * s.y;
        vel->z -= vel->z * s.z;
    }
}

static inline f32 MovePlayer_GetSockSpeed(struct rot_player_s *pl) {
    struct rot_sock_s *sock = *(struct rot_sock_s **)((s8 *)lbl_80409410 + 0x2DC);
    if (sock == NULL) {
        return sock->entries[pl->unk601].unk6C * lbl_80408E9C;
    }
    return 0.0f;
}

void MovePlayer_ROTATIONAL(void *arg0) {
    struct rot_obj_s *o = arg0;
    struct rot_ctrl_s *ctrl;
    struct nuvec_s rate;
    struct nuvec_s v2;
    f32 spd;

    ctrl = o->eec->ctrl;
    o->unk107E = 3;
    o->rotX = SeekRot(o->rotX, (u16)(s32)(ctrl->unk30 * 16384.0f), 3.0f);
    o->unk1068 += (s32)(ctrl->unk2C * 32768.0f * lbl_80408E9C);
    o->unk1066 = o->rotY = SeekRot(o->rotY, o->unk1068, 8.0f);
    o->eec->unk7AA = SeekRot(o->eec->unk7AA, (u16)(s32)(ctrl->unk2C * 8192.0f), 8.0f);

    o->targetVel.y = 0.0f;
    o->targetVel.x = 0.0f;
    if (lbl_80409780 != 0 && lbl_80409004 != NULL) {
        o->targetVel.z = o->unk64->unk20->unkC;
    } else if (o->flags440 & 0x1000) {
        o->targetVel.z = 0.0f;
    } else if (o->flagsF24 & 0x400) {
        spd = o->eec->unk730 * o->unkF04;
        o->targetVel.z = spd;
        if (spd < 0.0f) {
            o->targetVel.z = -spd;
        }
    } else if (o->unk45C > 0.0f) {
        spd = o->unk45C;
        o->targetVel.z = spd;
        if (spd < 0.0f) {
            o->targetVel.z = -spd;
        }
    } else {
        o->targetVel.z = o->unk64->unk20->unkC;
    }

    NuVecRotateX(&o->targetVel, &o->targetVel, o->rotX);
    NuVecRotateY(&o->targetVel, &o->targetVel, o->rotY);

    rate.z = 10.0f;
    rate.y = 10.0f;
    rate.x = 10.0f;
    MovePlayer_ApplyDamping(&o->vel, &o->targetVel, &rate);

    if (lbl_80409780 != 0 && lbl_80409004 != NULL) {
        v2.x = 0.0f;
        v2.y = 0.0f;
        v2.z = MovePlayer_GetSockSpeed(lbl_80409004);
        NuVecRotateX(&v2, &v2, lbl_80409004->unk624);
        NuVecRotateY(&v2, &v2, lbl_80409004->unk626);
        NuVecAdd(&o->pos, &o->pos, &v2);
    }
}

struct circle_ctrl_s {
    u8 pad0[0x26];
    u16 unk26;
    f32 unk28;
    f32 unk2C;
};

struct circle_eec_s {
    u8 pad0[0x61C];
    struct circle_ctrl_s *ctrl;
    u8 pad620[0x792 - 0x620];
    u16 unk792;
    u8 pad794[0x7AA - 0x794];
    u16 unk7AA;
    u8 pad7AC[0x7B0 - 0x7AC];
    u32 unk7B0;
    u8 pad7B4[0x7C4 - 0x7B4];
    u8 unk7C4;
    u8 pad7C5[0x7DD - 0x7C5];
    u8 unk7DD;
    u8 pad7DE;
    u8 unk7DF;
    u8 pad7E0[5];
    u8 unk7E5;
};

struct circle_sub20_s {
    u8 pad0[0x18];
    f32 unk18;
    u8 pad1C[0x4C - 0x1C];
    f32 unk4C;
};

struct circle_sub64_s {
    u8 pad0[0x20];
    struct circle_sub20_s *unk20;
};

struct circle_obj_s {
    u8 pad0[0x64];
    struct circle_sub64_s *unk64;
    u8 pad68[4];
    struct nuvec_s pos;
    struct nuvec_s vel;
    u8 pad84[0x210 - 0x84];
    f32 unk210;
    f32 unk214;
    f32 unk218;
    u8 pad21C[0x27C - 0x21C];
    u16 rotX;
    u16 rotY;
    u8 pad280[0x601 - 0x280];
    s8 unk601;
    u8 pad602[0x626 - 0x602];
    u16 unk626;
    u8 pad628[0xEEC - 0x628];
    struct circle_eec_s *eec;
    u8 padEF0[0xF3C - 0xEF0];
    struct nuvec_s targetVel;
    u8 padF48[0x1044 - 0xF48];
    f32 unk1044;
    u8 pad1048[0x1066 - 0x1048];
    u16 unk1066;
    u16 unk1068;
    u8 pad106A[0x107E - 0x106A];
    u8 unk107E;
};

struct circle_sock_entry_s {
    u8 pad0[0x68];
    u8 unk68;
    u8 pad69;
    u16 unk6A;
    f32 unk6C;
    u8 pad70[0x104 - 0x70];
};

struct circle_sock_s {
    struct circle_sock_entry_s *entries;
};

extern s32 lbl_8040974C;
void ForceTowardsMid(void *);

s32 MovePlayer_CIRCLE(void *arg0) {
    struct circle_obj_s *o = arg0;
    struct circle_eec_s *eec = o->eec;
    struct circle_ctrl_s *ctrl = eec->ctrl;
    struct circle_sock_s *sock = *(struct circle_sock_s **)((s8 *)lbl_80409410 + 0x2DC);
    struct nuvec_s rate;
    u16 ang;
    f32 rotRate;

    if (sock == NULL || eec->unk7E5 != 3 || o->unk601 == -1 || sock->entries[o->unk601].unk68 != 3) {
        return 0;
    }

    o->unk107E = 3;
    rotRate = 8.0f;
    ang = o->unk626 + (*(struct circle_sock_s **)((s8 *)lbl_80409410 + 0x2DC))->entries[o->unk601].unk6A;
    eec->unk792 = ang + ctrl->unk26;
    o->eec->unk7C4 = 1;
    o->unk1068 = ang;
    o->rotY = o->unk1066 = SeekRot(o->unk1066, ang, rotRate);
    o->eec->unk7AA = SeekRot(o->eec->unk7AA, (u16)(s32)(ctrl->unk2C * (f32)((lbl_8040974C << 16) / 360)), rotRate);

    rate.z = o->unk64->unk20->unk4C;
    rate.y = rate.z;
    rate.x = rate.z;
    if (o->eec->unk7DF == 0x29 || o->eec->unk7DF == 0x2A) {
        o->targetVel.z = 0.0f;
        o->targetVel.y = 0.0f;
        o->targetVel.x = 0.0f;
        o->vel.x = MovePlayer_DampF32(o->vel.x, 0.0f, rate.x);
        o->vel.z = MovePlayer_DampF32(o->vel.z, 0.0f, rate.z);
    } else if (o->eec->unk7B0 & 0x04000000) {
        MoveInactiveVehicle(o, 0);
    } else {
        o->targetVel.y = 0.0f;
        if (o->unk210 != 0.0f || o->unk218 != 0.0f) {
            o->targetVel.x = o->unk210;
            o->targetVel.z = o->unk218;
            o->unk218 = 0.0f;
            o->unk210 = 0.0f;
        } else {
            f32 mag = ctrl->unk28;
            if (mag > 0.0f) {
                o->targetVel.x = ctrl->unk2C * mag;
                o->targetVel.z = 0.0f;
            } else {
                o->targetVel.x = 0.0f;
                o->targetVel.z = 0.0f;
            }
            if (o->unk1044 > 0.0f && o->eec->unk7DD != 0) {
                f32 maxSpd = o->unk64->unk20->unk18 * 1.5f;
                f32 t = o->unk1044 / 0.4f;
                if (o->eec->unk7DD == 3) {
                    o->targetVel.x = o->targetVel.x * 0.5f - maxSpd * t;
                    if (o->targetVel.x < -maxSpd) {
                        o->targetVel.x = -maxSpd;
                    }
                } else if (o->eec->unk7DD == 4) {
                    o->targetVel.x = o->targetVel.x * 0.5f + maxSpd * t;
                    if (o->targetVel.x > maxSpd) {
                        o->targetVel.x = maxSpd;
                    }
                }
            }
            ((void (*)(void *, s32))KeepVehicleOnScreen)(o, 0);
            NuVecRotateY((f32 *)&o->targetVel, &o->targetVel, ang);
        }
        ForceTowardsMid(o);
        o->vel.x = MovePlayer_DampF32(o->vel.x, o->targetVel.x, rate.x);
        o->vel.z = MovePlayer_DampF32(o->vel.z, o->targetVel.z, rate.z);
    }
    return 1;
}

/* Retail .rodata 0x801A8FC4..0x801A9010 (stripped/unmatched pool). */
static const u32 unk_801A8FC4[19] = {
    0x41000000, 0, 0x40400000, 0x43300000, 0x80000000, 0x3F800000, 0x4CBEBC20, 0x3F800000,
    0x416E616B, 0x696E4F56, 0x656E7400, 0x4D656E75, 0x4E6F456E, 0x74727900, 0, 0x3F000000,
    0x49F42400, 0x3F800000, 0x40A00000,
};

void ZipUpCode(u8 *actor, s32 attach) {
    s8 mode = ZIP_P(actor)[0x7DF];

    if (mode == 0x14) {
        u8 *pos = actor + 0x6C;
        if (fn_8000CD08(pos, *(u8 **)(ZIP_PATH(actor) + 8) + *(s16 *)(ZIP_PATH(actor) + 2), NULL) < 0.010000001f) {
            ZIP_P(actor)[0x7DF] = 0;
            *(s16 *)(ZIP_P(actor) + 0x7A0) = -1;
            actor[0x285] = 0;
            *(s16 *)(actor + 0x1064) = 0;
            ZIP_P(actor)[0x7BE] = 6;
            *(f32 *)(ZIP_P(actor) + 0x768) = 0.0f;
            *(f32 *)(actor + 0x7C) = *(f32 *)(*(u8 **)(*(u8 **)(actor + 0x64) + 0x20) + 0x34);
            *(f32 *)(ZIP_P(actor) + 0x6C8) = 0.0f;
            ZIP_P(actor)[0x7C3] = 1;
            *(f32 *)(ZIP_P(actor) + 0x728) = 0.0f;
            ZIP_P(actor)[0x7D8] = 0;
            ZIP_P(actor)[0x7BD] = 1;
            PlayJumpSfx(actor, 0);
            *(f32 *)(ZIP_P(actor) + 0x6F0) =
                NuVecXZDist(pos, *(u8 **)(ZIP_PATH(actor) + 8) + *(s16 *)(ZIP_PATH(actor) + 2) * 2, NULL) /
                *(f32 *)(*(u8 **)(*(u8 **)(actor + 0x64) + 0x20) + 0x38);
            return;
        }
        *(f32 *)(ZIP_P(actor) + 0x714) += lbl_80408E9C;
        return;
    }
    if (mode == -1 || (lbl_80409740[mode] & 4) || mode == 7 || mode == 8) {
        u8 **best;
        u8 **link;
        u8 **entry = *(u8 ***)(lbl_80409410 + 0x228);
        if (entry == NULL) {
            best = NULL;
        } else {
            f32 range;
            f32 bestDist;
            s32 i;
            u8 **cand;
            range = *(f32 *)(actor + 0xBC) + 0.25f;
            bestDist = 1e+06f;
            range = range * range;
            cand = NULL;
            for (i = 0; i < *(s32 *)(lbl_80409410 + 0x22C); i++) {
                if (((u8 *)entry)[8] != 0) {
                    f32 d = fn_8000CD08(actor + 0x6C, *(u8 **)(entry[0] + 8), NULL);
                    if (d < range && (cand == NULL || d < bestDist)) {
                        bestDist = d;
                        cand = entry;
                    }
                }
                entry = (u8 **)((u8 *)entry + 0xC);
            }
            best = cand;
        }
        *(u8 ***)(ZIP_P(actor) + 0x62C) = best;
        link = *(u8 ***)(ZIP_P(actor) + 0x62C);
        if (link != NULL) {
            if (attach != 0) {
                u8 *path;
                f32 *start;
                f32 *end;
                f32 dx;
                f32 dz;
                f32 dy;
                s32 ang;
                s32 pitch;
                if (*(s32 *)(actor + 0x20C) & 0x01000000) {
                    SetHintComplete(0x274);
                    if (CurrentHintId() == 0x274) {
                        CancelHint();
                    }
                }
                ZIP_P(actor)[0x7DF] = 0x14;
                path = **(u8 ***)(ZIP_P(actor) + 0x62C);
                start = *(f32 **)(path + 8);
                end = (f32 *)((u8 *)start + *(s16 *)(path + 2) * 2);
                *(s16 *)(actor + 0x1068) = fn_8000ABDC(end[0] - start[0], end[2] - start[2]);
                *(f32 *)(actor + 0x7C) = 0.0f;
                if (*(s16 *)(actor + 0x1074) != 7) {
                    u8 *p;
                    ZIP_P(actor)[0x7B4] = 1;
                    p = ZIP_P(actor);
                    if (*(f32 *)(p + 0x6BC) < 1.0f) {
                        p[0x7CC] = 1;
                    } else {
                        p[0x7CC] = 0;
                    }
                }
                *(f32 *)(ZIP_P(actor) + 0x714) = 0.0f;
                fn_8006DCD4((s32 *)"ZipUp", actor + 0x90);
                PlayJumpSfx(actor, 0);
                ZIP_P(actor)[0x7CB] = 0;
                end = (f32 *)(*(u8 **)(ZIP_PATH(actor) + 8) + *(s16 *)(ZIP_PATH(actor) + 2));
                dx = end[0] - start[0];
                dz = end[2] - start[2];
                dy = end[1] - start[1];
                ang = fn_8000ABDC(dy, NuFsqrt(dx * dx + dz * dz));
                pitch = 0x4000 - (ang < 0 ? -ang : ang);
                if (ang < 0) {
                    pitch = -pitch;
                }
                *(s16 *)(ZIP_P(actor) + 0x794) = pitch;
                return;
            }
            SetHeadTarget(actor, *(u8 **)(*link + 8) + *(s16 *)(*link + 2), 3, 2.0f, 1.0f, 2.0f);
        }
    }
}

void DrawZipUps(u8 *world)
{
    s32 matrix[16];
    struct Fn8010443CEntry *entry;
    s32 available;
    void **players;
    s32 i;
    u32 offset;
    s16 id;
    u8 *player;
    u8 *level;
    u8 *flags;

    if (world == NULL || *(s32 *)(world + 0x1754) == 0) {
        return;
    }
    entry = *(struct Fn8010443CEntry **)(world + 0x228);
    if (entry == NULL) {
        return;
    }

    available = 0;
    players = gPlayer1Pointer;
    i = 0;
    do {
        player = *players;
        if (player != NULL && (*(u32 *)(*(u8 **)(player + 0x64) + 4) & 0x01000000)) {
            available = 1;
        } else {
            players++;
            i++;
        }
    } while (!available && i < 8);

    if (!available && lbl_804091F8 != 0) {
        level = lbl_80408DF0;
        i = 0;
        if (i < *(s32 *)(level + 0x10)) {
            offset = 0;
            flags = lbl_801D2DD4;
            do {
                id = *(s16 *)(offset + (u32)*(u8 **)(level + 0x18));
                if (CollectIndex(id) != -1 && fn_800AC304(id) != 0 &&
                    (*(u32 *)(flags + id * 0x48) & 0x01000000)) {
                    available = 1;
                } else {
                    offset += 0x54;
                    i++;
                }
                if (available) {
                    break;
                }
                level = lbl_80408DF0;
            } while (i < *(s32 *)(level + 0x10));
        }
    }

    if (available) {
        for (i = 0; i < *(s32 *)(world + 0x22C); i++, entry++) {
            if (entry->flag != 0) {
                fn_8000DC80(matrix, *(f32 **)(entry->instance + 8));
                fn_800272A0((s32 *)(world + 0x174C), matrix, lbl_801A9034[0]);
            }
        }
    }
}

void TubeCode(void *arg0) {
    void *e;
    s8 *p;
    s32 i;
    f32 dz;
    f32 dx;

    e = *(void **)((s8 *)arg0 + 0xEEC);
    if (*(u8 *)((s8 *)e + 0x7DF) == 0x15) {
        p = *(s8 **)(lbl_80409410 + 0x230) + *(u8 *)((s8 *)e + 0x7CF) * 0x30;
        if (*(f32 *)((s8 *)arg0 + 0x198) < *(f32 *)(p + 0x18)) {
            *(s8 *)((s8 *)e + 0x7DF) = -1;
            return;
        }
        if (*(f32 *)((s8 *)arg0 + 0x18C) > *(f32 *)(p + 0x1C)) {
            *(s8 *)((s8 *)e + 0x7DF) = -1;
            return;
        }
        dz = *(f32 *)((s8 *)arg0 + 0x98) - *(f32 *)(p + 0x14);
        dx = *(f32 *)((s8 *)arg0 + 0x90) - *(f32 *)(p + 0x10);
        if (dx * dx + dz * dz > *(f32 *)(p + 0x20)) {
            *(s8 *)((s8 *)e + 0x7DF) = -1;
        }
    } else {
        p = *(s8 **)(lbl_80409410 + 0x230);
        if (p != NULL) {
            for (i = 0; i < *(s32 *)(lbl_80409410 + 0x234); i++) {
                if (*(u8 *)(p + 0x2C) != 0 && !(*(f32 *)((s8 *)arg0 + 0x198) < *(f32 *)(p + 0x18)) &&
                    !(*(f32 *)((s8 *)arg0 + 0x18C) > *(f32 *)(p + 0x1C))) {
                    dz = *(f32 *)((s8 *)arg0 + 0x98) - *(f32 *)(p + 0x14);
                    dx = *(f32 *)((s8 *)arg0 + 0x90) - *(f32 *)(p + 0x10);
                    if (dx * dx + dz * dz < *(f32 *)(p + 0x20)) {
                        *(u8 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x7DF) = 0x15;
                        *(u8 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x7CF) = i;
                        return;
                    }
                }
                p += 0x30;
            }
        }
    }
}

/* Retail .rodata 0x801A9030..0x801A9038 (stripped/unmatched pool). */
static const u32 __attribute__((section(".rodata"))) unk_801A9030[2] = {
    0x3E4CCCCD, 0x3F800000,
};

void NewTransfer(void *arg0, void *arg1) {
    s32 i;
    f32 t;
    s8 *v;

    lbl_803FFE2C[*(s8 *)((s8 *)arg1 + 0x284)].obj = arg0;
    lbl_803FFE2C[*(s8 *)((s8 *)arg1 + 0x284)].timer = 0.0f;
    for (i = 0; i < 3; i++) {
        lbl_803FFE2C[*(s8 *)((s8 *)arg1 + 0x284)].t[i] = (f32)qrand() * 1.5259022e-05f * 0.4f + 0.4f;
        t = lbl_803FFE2C[*(s8 *)((s8 *)arg1 + 0x284)].t[i];
        v = (s8 *)(i * 12 + *(s8 *)((s8 *)arg1 + 0x284) * 0x38);
        v += (s32)lbl_803FFE2C[0].pos;
        *(f32 *)(v + 0) = *(f32 *)((s8 *)arg0 + 0x90);
        *(f32 *)(v + 8) = *(f32 *)((s8 *)arg0 + 0x98);
        *(f32 *)(v + 4) = (*(f32 *)((s8 *)arg0 + 0x198) - *(f32 *)((s8 *)arg0 + 0x18C)) * t + *(f32 *)((s8 *)arg0 + 0x18C);
    }
}

s32 TagCharacter(void *arg0, void *arg1) {
    s32 i;
    void *p;
    u32 a;
    u32 b;

    if (!FN_800EC9B8_OK(arg1)) {
        arg1 = NULL;
    }
    if (arg1 == NULL) {
        for (i = 0; i < 8; i++) {
            p = gPlayer1Pointer[i];
            if (FN_800EC9B8_OK(p)) {
                arg1 = p;
                break;
            }
        }
    }
    if (arg1 != NULL) {
        a = FN_800EC9B8_BIT(arg0);
        b = FN_800EC9B8_BIT(arg1);
        if (TagCode(arg0, arg1) != 0) {
            FN_800EC9B8_BIT(arg1) = a;
            FN_800EC9B8_BIT(arg0) = b;
            return 1;
        }
    }
    return 0;
}

u8 *ComboOpponent(u8 *obj, f32 range)
{
    f32 dir[3];
    f32 d[3];
    f32 r2 = range * range;
    s32 *tbl;
    u8 *ent;
    u16 ang;
    s8 idx;
    u8 *best;
    s32 i;
    f32 bestd;
    u8 *p;
    f32 dist;

    tbl = *(s32 **)(lbl_80409410 + 0x2DC);
    if (tbl != NULL && (idx = obj[0x601]) != -1 &&
        (ent = (u8 *)(idx * 0x104 + *tbl), *(u16 *)(ent + 0x64) & 0x40)) {
        ang = *(u16 *)(obj + 0x626) + *(u16 *)(ent + 0x6A);
    } else {
        ang = gCameraAngles[0];
    }
    best = NULL;
    i = 0;
    NuVecRotateY(dir, lbl_801D5988, *(u16 *)(*(u8 **)(*(u8 **)(obj + 0xEEC) + 0x61C) + 0x26) + ang);
    bestd = lbl_801A9088[0];
    for (p = lbl_80409430; i < lbl_8040B058; i++, p += 0x1098) {
        if (p != obj && (*(u32 *)(p + 0x20C) & 0x80080000) == 0x80080000 && p[0x28F] == 0 &&
            (*(s32 *)(p + 0x208) & 1)) {
            dist = fn_8000CD08(p + 0x6C, obj + 0x6C, d);
            if (dist < r2 && dir[0] * d[0] + dir[2] * d[2] < lbl_801A908C[0] && dist < bestd) {
                bestd = dist;
                best = p;
            }
        }
    }
    lbl_8040A72C = bestd;
    return best;
}

u8 *PlayerOpponent(u8 *actor, s32 flags, f32 distanceLimit) {
    f32 dir[3];
    f32 d[3];
    f32 r2 = distanceLimit * distanceLimit;
    s32 *tbl;
    u8 *ent;
    u16 ang;
    s8 idx;
    u8 *best;
    s32 i;
    f32 bestd;
    u8 *p;
    f32 dist;
    s32 diff;

    if (*(f32 *)(*(u8 **)(ZIP_P(actor) + 0x61C) + 0x28) > lbl_801A9090[0]) {
        tbl = *(s32 **)(lbl_80409410 + 0x2DC);
        if (tbl != NULL && (idx = actor[0x601]) != -1 &&
            (ent = (u8 *)(idx * 0x104 + *tbl), *(u16 *)(ent + 0x64) & 0x40)) {
            ang = *(u16 *)(actor + 0x626) + *(u16 *)(ent + 0x6A);
        } else {
            ang = gCameraAngles[0];
        }
        NuVecRotateY(dir, lbl_801D5988, *(u16 *)(*(u8 **)(ZIP_P(actor) + 0x61C) + 0x26) + ang);
    }
    best = NULL;
    bestd = lbl_801A9094[0];
    for (p = lbl_80409430, i = 0; i < lbl_8040B058; i++, p += 0x1098) {
        if (p != actor && (*(u32 *)(p + 0x20C) & 0x80080000) == 0x80080000 && p[0x28F] == 0 &&
            !(*(s32 *)(p + 0x208) & 1)) {
            dist = fn_8000CD08(p + 0x6C, actor + 0x6C, d);
            if (dist < r2 &&
                (!(*(f32 *)(*(u8 **)(ZIP_P(actor) + 0x61C) + 0x28) > lbl_801A9090[0]) ||
                 !(dir[0] * d[0] + dir[2] * d[2] < lbl_801A9090[0])) &&
                (flags == 0 ||
                 ((ang = fn_8000ABDC(*(f32 *)(p + 0x6C) - *(f32 *)(actor + 0x6C),
                                          *(f32 *)(p + 0x74) - *(f32 *)(actor + 0x74)),
                   diff = RotDiff(*(u16 *)(actor + 0x1068), ang)) >= -flags &&
                  diff <= flags)) &&
                dist < bestd) {
                bestd = dist;
                best = p;
            }
        }
    }
    lbl_8040A730 = bestd;
    return best;
}

s32 SetComboOpponent(u8 *actor, f32 distanceLimit, s32 updateAngle, s32 mode)
{
    f32 delta[3];
    f32 distance;
    f32 alternateDistance;
    f32 zero;
    f32 alternateZero;
    f32 bestDistance;
    s16 rowId;
    s16 alternateRowId;
    s32 result;
    s32 index;
    s32 alternateIndex;
    u8 **adjacent;
    u8 *activeState;
    u8 *resultSlot;
    u8 *bestRow;
    u8 *alternateBestRow;
    u8 *row;
    u8 *alternateRow;

    result = 0;
    *(u8 **)(*(u8 **)(actor + 0xEEC) + 0x678) = NULL;
    *(u8 **)(*(u8 **)(actor + 0xEEC) + 0x640) = NULL;
    if ((*(s32 *)(actor + 0x20C) & 0x01000000) && mode == 0 &&
         *(f32 *)(*(u8 **)(*(u8 **)(actor + 0xEEC) + 0x61C) + 0x28) > lbl_801A9098[0]) {
        *(u8 **)(*(u8 **)(actor + 0xEEC) + 0x678) = ComboOpponent(actor, distanceLimit);
        if (*(u8 **)(*(u8 **)(actor + 0xEEC) + 0x678) != NULL) {
            result = 2;
            goto check_current;
        }
        goto check_adjacent;
    }
check_current:
    if (*(u8 **)(*(u8 **)(actor + 0xEEC) + 0x678) == NULL) {
check_adjacent:
        adjacent = *(u8 ***)(actor + 0x2F4);
        if (adjacent != NULL && *(f32 *)(actor + 0x2F8) < distanceLimit) {
            result = 1;
            *(u8 **)(*(u8 **)(actor + 0xEEC) + 0x678) = *adjacent;
            lbl_8040A72C = *(f32 *)(actor + 0x2F8);
        } else {
            goto scan_rows;
        }
    } else {
scan_rows:
        if (*(s32 *)(actor + 0x20C) & 0x01000000) {
            bestRow = NULL;
            bestDistance = distanceLimit * distanceLimit;
            index = 0;
            row = *(u8 **)(lbl_80409410 + 0x58C);
            if (index < *(s32 *)(lbl_80409410 + 0x590)) {
                zero = lbl_801A9098[0];
                do {
                    if (!(*(u16 *)(row + 0x20) & 2) &&
                        (*(s32 *)(*(u8 **)(row + 0x4C) + 0x34) & 0x40000000) &&
                        (!(*(s32 *)(actor + 0x20C) & 0x01000000) || row[0xC0] != 0) &&
                        ((rowId = *(s16 *)(row + 0x22), rowId == -1) ||
                         rowId != *(s16 *)(actor + 0x282))) {
                        distance = fn_8000CD08(actor + 0x90, row + 0x78, delta);
                        if (distance < bestDistance &&
                            (mode == 2 || (NuVecRotateY(delta, delta, -(s32)*(u16 *)(actor + 0x1068)),
                                           delta[2] < zero))) {
                            bestDistance = distance;
                            bestRow = row;
                        }
                    }
                    index += 1;
                    row += 0xF4;
                } while (index < *(s32 *)(lbl_80409410 + 0x590));
            }
            resultSlot = *(u8 **)(actor + 0xEEC) + 0x640;
            lbl_8040A734 = bestDistance;
            *(u8 **)resultSlot = bestRow;
            if (*(u8 **)(*(u8 **)(actor + 0xEEC) + 0x640) == NULL) {
                *(u8 **)(*(u8 **)(actor + 0xEEC) + 0x678) = PlayerOpponent(actor, 0x2000, distanceLimit);
                if (*(u8 **)(*(u8 **)(actor + 0xEEC) + 0x678) != NULL) {
                    result = 2;
                    lbl_8040A72C = lbl_8040A730;
                }
            } else {
                goto set_row_result;
            }
        } else {
            if (*(s32 *)(actor + 0xF24) & 0x02000000) {
                alternateBestRow = NULL;
                bestDistance = distanceLimit * distanceLimit;
                alternateIndex = 0;
                alternateRow = *(u8 **)(lbl_80409410 + 0x58C);
                if (alternateIndex < *(s32 *)(lbl_80409410 + 0x590)) {
                    alternateZero = lbl_801A9098[0];
                    do {
                        if (!(*(u16 *)(alternateRow + 0x20) & 2) &&
                            (*(s32 *)(*(u8 **)(alternateRow + 0x4C) + 0x34) & 0x40000000) &&
                            (!(*(s32 *)(actor + 0x20C) & 0x01000000) || alternateRow[0xC0] != 0) &&
                            ((alternateRowId = *(s16 *)(alternateRow + 0x22), alternateRowId == -1) ||
                             alternateRowId != *(s16 *)(actor + 0x282))) {
                            alternateDistance = fn_8000CD08(actor + 0x90, alternateRow + 0x78, delta);
                            if (alternateDistance < bestDistance &&
                                (mode == 2 || (NuVecRotateY(delta, delta, -(s32)*(u16 *)(actor + 0x1068)),
                                               delta[2] < alternateZero))) {
                                bestDistance = alternateDistance;
                                alternateBestRow = alternateRow;
                            }
                        }
                        alternateIndex += 1;
                        alternateRow += 0xF4;
                    } while (alternateIndex < *(s32 *)(lbl_80409410 + 0x590));
                }
                resultSlot = *(u8 **)(actor + 0xEEC) + 0x640;
                lbl_8040A734 = bestDistance;
                *(u8 **)resultSlot = alternateBestRow;
                if (*(u8 **)(*(u8 **)(actor + 0xEEC) + 0x640) != NULL) {
set_row_result:
                    lbl_8040A72C = bestDistance;
                    result = 3;
                }
            }
        }
    }
    if (updateAngle != 0) {
        activeState = *(u8 **)(actor + 0xEEC);
        if (*(u8 **)(activeState + 0x678) == NULL &&
            *(f32 *)(*(u8 **)(activeState + 0x61C) + 0x28) > lbl_801A9098[0] &&
             (*(u8 *)(activeState + 0x7C4) != 0)) {
            *(u16 *)(actor + 0x1068) = *(u16 *)(activeState + 0x792);
        }
    }
    return result;
}

/* Retail .rodata 0x801A9050..0x801A90E0 (stripped/unmatched pool). */
static const u32 unk_801A9050[36] = {
    0x46800000, 0x3F800000, 0x47800000, 0x3BA3D70A, 0x47000000, 0x3C23D70A, 0x43340000, 0,
    0x43300000, 0x80000000, 0, 0, 0x40000000, 0x3DCCCCCD, 0x4CBEBC20, 0,
    0, 0x4CBEBC20, 0, 0x5342445F, 0x41726D55, 0x70000000, 0x53616265, 0x724F6E00,
    0x5342445F, 0x41726D4F, 0x75740000, 0x4A67426C, 0x61737444, 0, 0x53616265, 0x724F6666,
    0, 0x4A67426C, 0x61737448, 0,
};

void WeaponScalingCode(void *arg0) {
    void *e = *(void **)((s8 *)arg0 + 0xEEC);
    void *e2;
    void *e3;
    f32 v;

    switch (*(u8 *)((s8 *)e + 0x7CC)) {
    case 1:
        v = *(f32 *)((s8 *)e + 0x6BC);
        if (v > 1.0f) {
            *(f32 *)((s8 *)e + 0x6BC) = v - lbl_80408E9C * 5.0f;
            if (*(f32 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x6BC) < 1.0f) {
                *(f32 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x6BC) = 1.0f;
            }
        } else if (v < 1.0f) {
            *(f32 *)((s8 *)e + 0x6BC) = lbl_80408E9C * 5.0f + v;
            if (*(f32 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x6BC) > 1.0f) {
                *(f32 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x6BC) = 1.0f;
            }
        }
        e2 = *(void **)((s8 *)arg0 + 0xEEC);
        if (*(f32 *)((s8 *)e2 + 0x6BC) >= 1.0f) {
            *(u8 *)((s8 *)e2 + 0x7CC) = 0;
            *(s8 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x7B4) = 1;
        }
        break;
    case 2:
        v = *(f32 *)((s8 *)e + 0x6BC);
        if (v > 0.0f) {
            *(f32 *)((s8 *)e + 0x6BC) = v - lbl_80408E9C * 5.0f;
            if (*(f32 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x6BC) < 0.0f) {
                *(f32 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x6BC) = 0.0f;
            }
        } else if (v < 0.0f) {
            *(f32 *)((s8 *)e + 0x6BC) = lbl_80408E9C * 5.0f + v;
            if (*(f32 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x6BC) > 0.0f) {
                *(f32 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x6BC) = 0.0f;
            }
        }
        e3 = *(void **)((s8 *)arg0 + 0xEEC);
        if (*(f32 *)((s8 *)e3 + 0x6BC) <= 0.0f) {
            *(u8 *)((s8 *)e3 + 0x7CC) = 0;
            *(s8 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x7B4) = 0;
        }
        break;
    }
}

void fn_800ED36C(void *arg0, Fn800ED36CVec *pos, Fn800ED36CVec *out) {
    u8 *p = arg0;
    s32 i;

    if (*(s16 *)(p + 0x1074) == 0x4A) {
        pos->x = *(f32 *)(p + 0x90);
        pos->z = *(f32 *)(p + 0x98);
    } else {
        i = *(s8 *)(*(u8 **)(*(u8 **)(p + 0x64) + 0x20) + 0xD2);
        if (i != -1 && *(u8 *)(p + 0x290) != 0 && *(Fn800ED36CList **)(p + 0x60) != NULL &&
            (*(Fn800ED36CList **)(p + 0x60))->items[i] != NULL) {
            pos->x = (*(Fn800ED36CEec **)(p + 0xEEC))->nodes[i].v.x;
            pos->z = (*(Fn800ED36CEec **)(p + 0xEEC))->nodes[i].v.z;
        } else {
            pos->x = *(f32 *)(p + 0x6C);
            pos->z = *(f32 *)(p + 0x74);
        }
    }
    pos->y = *(f32 *)(p + 0x220);
    if (out == NULL) {
        return;
    }
    i = *(s8 *)(*(u8 **)(*(u8 **)(p + 0x64) + 0x20) + 0xD3);
    if (i != -1 && *(u8 *)(p + 0x290) != 0 && *(Fn800ED36CList **)(p + 0x60) != NULL &&
        (*(Fn800ED36CList **)(p + 0x60))->items[i] != NULL) {
        *out = ((Fn800ED36CNode *)(*(u8 **)(p + 0xEEC) + 0x1C4))[i].v;
    } else {
        *out = *pos;
    }
}

void BackFlipCode(void *arg0, s32 arg1) {
    f32 temp_f31;
    s16 var_r11;
    u8 temp_r30;
    void *temp_r11;
    void *temp_r11_2;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *temp_r9_4;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if ((s32) (*(u8 *)((s8 *)(temp_r9) + (0x7DF))) == 0x25) {
        if (((s32) (*(u8 *)((s8 *)(temp_r9) + (0x7C3))) != 0) && (arg1 == 0)) {
            (*(u8 *)((s8 *)(temp_r9) + (0x7C3))) = (u8) arg1;
        }
        if ((((s32) *(s32 *)(((*(s16 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7A6))) * 4) + (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) == 0) || (CurrentAnim(arg0 + 8) == (s16) (*(s16 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7A6))))) && (temp_r11 = (*(void **)((s8 *)(arg0) + (0xEEC))), temp_f31 = lbl_801A9108[0], (*(f32 *)((s8 *)(temp_r11) + (0x714))) = (f32) ((*(f32 *)((s8 *)(temp_r11) + (0x714))) - lbl_80408E9C), temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC))), ((*(f32 *)((s8 *)(temp_r9_2) + (0x714))) <= temp_f31))) {
            (*(s8 *)((s8 *)(temp_r9_2) + (0x7DF))) = -1;
            if (arg1 != 0) {
                temp_r9_3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
                temp_r30 = (*(u8 *)((s8 *)(temp_r9_3) + (0x7C3)));
                if ((s32) temp_r30 == 0) {
                    (*(u8 *)((s8 *)(temp_r9_3) + (0x7DF))) = 0x25U;
                    ResetAnimPacket(arg0 + 8, -1);
                    temp_r9_4 = (*(void **)((s8 *)(arg0) + (0xEEC)));
                    var_r11 = 0x57;
                    if ((s32) (*(u8 *)((s8 *)(temp_r9_4) + (0x7B4))) != 0) {
                        var_r11 = 0xE;
                    }
                    (*(s16 *)((s8 *)(temp_r9_4) + (0x7A6))) = var_r11;
                    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x714))) = AnimDuration((*(s16 *)((s8 *)(arg0) + (0x1074))), (*(s16 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7A6))), temp_f31, temp_f31, 1);
                    temp_r11_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
                    if ((*(f32 *)((s8 *)(temp_r11_2) + (0x714))) <= temp_f31) {
                        (*(f32 *)((s8 *)(temp_r11_2) + (0x714))) = (f32) lbl_801A910C[0];
                    }
                    (*(s16 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7A0))) = -1;
                    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x6C8))) = temp_f31;
                    (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7C3))) = 1U;
                    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x728))) = temp_f31;
                    (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7D8))) = temp_r30;
                    PlayJumpSfx(arg0, 2);
                    return;
                }
            }
            (*(f32 *)((s8 *)(arg0) + (0x78))) = (f32) lbl_801A9108[0];
            (*(f32 *)((s8 *)(arg0) + (0x80))) = (f32) lbl_801A9108[0];
        }
    }
}

/* Retail .rodata 0x801A90EC..0x801A91A8 (stripped/unmatched pool). */
static const u32 unk_801A90EC[47] = {
    0x53616265, 0x72536162, 0x65723031, 0, 0x53616265, 0x724D6F76, 0x65303100, 0,
    0x3F800000, 0x46535F57, 0x61746572, 0x4F757400, 0, 0x3E99999A, 0x41C80000, 0x41A00000,
    0, 0x43300000, 0x80000000, 0x37800080, 0x3DCCCCCD, 0x40400000, 0x3F19999A, 0x3F000000,
    0x3F400000, 0x3E4CCCCD, 0x4CBEBC20, 0x40800000, 0xBFA00000, 0xC0000000, 0x3F800000, 0x3FC00000,
    0x3E19999A, 0x3E800000, 0x596F6461, 0x5F4F7574, 0x486F7665, 0x72000000, 0x596F6461, 0x5F496E74,
    0x6F486F76, 0x65720000, 0, 0xBFA00000, 0x41900000, 0x3F800000, 0x49F42400,
};

void StartBigJump(u8 *actor, Fn800ED36CVec *target, s32 flag, f32 height) {
    if (!(*(s32 *)(*(u8 **)(actor + 0x64) + 4) & 0x04000000)) {
        u8 *anim;
        u8 *p;
        s32 ang;
        ClearPlayerContext(actor);
        ResetPlayerContexts(ZIP_P(actor));
        *(s16 *)(ZIP_P(actor) + 0x7A0) = -1;
        *(s16 *)(ZIP_P(actor) + 0x7A2) = -1;
        ZIP_P(actor)[0x7DF] = 0x24;
        ZIP_P(actor)[0x7DB] = 1;
        anim = *(u8 **)(*(u8 **)(actor + 0x60) + 0xC);
        if (*(s32 *)(anim + 0x50) != 0) {
            *(s16 *)(ZIP_P(actor) + 0x7A6) = 0x14;
        } else if (*(s32 *)(anim + 0x2C) != 0) {
            *(s16 *)(ZIP_P(actor) + 0x7A6) = 0xB;
        } else {
            *(s16 *)(ZIP_P(actor) + 0x7A6) = 7;
        }
        *(f32 *)(ZIP_P(actor) + 0x718) = AnimDuration(*(s16 *)(actor + 0x1074), *(s16 *)(ZIP_P(actor) + 0x7A6), 0.0f, 0.0f, 1);
        p = ZIP_P(actor);
        if (*(f32 *)(p + 0x718) == 0.0f) {
            *(f32 *)(p + 0x718) = 1.0f;
            *(s16 *)(ZIP_P(actor) + 0x7A6) = 6;
        } else {
            ResetAnimPacket(actor + 8, -1);
        }
        *(f32 *)(ZIP_P(actor) + 0x714) = 0.0f;
        *(Fn800ED36CVec *)(ZIP_P(actor) + 0x5EC) = *(Fn800ED36CVec *)(actor + 0x6C);
        *(Fn800ED36CVec *)(ZIP_P(actor) + 0x5F8) = *target;
        if (*(s16 *)(actor + 0x1074) == 0xF) {
            *(f32 *)(ZIP_P(actor) + 0x5FC) -= *(f32 *)(actor + 0x101C) * *(f32 *)(actor + 0xB8);
        }
        {
            u8 *q = ZIP_P(actor);
            ang = fn_8000ABDC(target->x - *(f32 *)(q + 0x5EC), target->z - *(f32 *)(q + 0x5F4));
        }
        ((struct BigJumpFlags *)(actor + 0xF28))->bigJump = flag;
        *(s16 *)(actor + 0x1068) = ang;
        *(s16 *)(actor + 0x1066) = ang;
        *(s16 *)(actor + 0x27E) = ang;
        PlayJumpSfx(actor, 2);
        *(f32 *)(actor + 0xF30) = height;
        *(s32 *)(actor + 0x440) |= 0x20;
        if (height < 0.0f) {
            *(f32 *)(actor + 0xF30) = 0.0f;
        }
    }
}

void BigJumpCode(u8 *actor) {
    u8 *p = ZIP_P(actor);

    if (p[0x7DF] == 0x24) {
        u8 phase;
        *(f32 *)(actor + 0x1E8) = 0.0f;
        phase = p[0x7DB];
        if (phase == 2) {
            u8 *q;
            *(f32 *)(p + 0x714) += lbl_80408E9C;
            q = ZIP_P(actor);
            if (*(f32 *)(q + 0x714) >= *(f32 *)(q + 0x718)) {
                *(s8 *)(q + 0x7DF) = -1;
            }
        } else if (phase == 1) {
            *(f32 *)(p + 0x714) = *(f32 *)(p + 0x714) + lbl_80408E9C;
            p = ZIP_P(actor);
            if (*(f32 *)(p + 0x714) >= *(f32 *)(p + 0x718)) {
                if (*(s16 *)(p + 0x7A6) == 6) {
                    *(s8 *)(p + 0x7DF) = -1;
                } else {
                    u8 *anim;
                    ResetAnimPacket(actor + 8, -1);
                    if (*(s16 *)(ZIP_P(actor) + 0x7A0) == 0x14) {
                        *(u16 *)(actor + 0x1066) += 0x8000;
                        *(u16 *)(actor + 0x1068) += 0x8000;
                        *(u16 *)(actor + 0x27E) += 0x8000;
                    }
                    ZIP_P(actor)[0x7DB] = 2;
                    anim = *(u8 **)(*(u8 **)(actor + 0x60) + 0xC);
                    if (*(s32 *)(anim + 0x54) != 0) {
                        *(s16 *)(ZIP_P(actor) + 0x7A6) = 0x15;
                    } else if (*(s32 *)(anim + 0x30) != 0) {
                        *(s16 *)(ZIP_P(actor) + 0x7A6) = 0xC;
                    } else {
                        *(s16 *)(ZIP_P(actor) + 0x7A6) = 8;
                    }
                    *(f32 *)(ZIP_P(actor) + 0x718) = AnimDuration(*(s16 *)(actor + 0x1074), *(s16 *)(ZIP_P(actor) + 0x7A6), 0.0f, 0.0f, 1);
                    p = ZIP_P(actor);
                    if (*(f32 *)(p + 0x718) == 0.0f) {
                        *(f32 *)(p + 0x718) = 1.0f;
                    }
                    *(f32 *)(ZIP_P(actor) + 0x714) = 0.0f;
                    if ((*(s32 *)(actor + 0xF24) & 2) || (*(s32 *)(actor + 0xF28) & 0x4000)) {
                        JudderGameCamera(MenuHeader, 0, 0, -0.3f);
                        PlayLandSfx(actor, 3);
                    } else {
                        PlayLandSfx(actor, 0);
                    }
                    NewRumbleAllPlayers(0.6f, 0.0f);
                    *(f32 *)(actor + 0x80) = 0.0f;
                    *(f32 *)(actor + 0x7C) = 0.0f;
                    *(f32 *)(actor + 0x78) = 0.0f;
                    *(Fn800ED36CVec *)(ZIP_P(actor) + 0x5EC) = *(Fn800ED36CVec *)(actor + 0x6C);
                    if (*(s32 *)(actor + 0xF28) & 0x4000) {
                        Fn800ED36CVec pos;
                        fn_800ED36C(actor, &pos, NULL);
                        AddExplosion(&pos, actor, ZIP_P(actor)[0x7E1], UpdateExplosion_Slam, 0, 2.0f, 0.4f);
                    }
                }
            } else {
                f32 t = *(f32 *)(p + 0x714) / *(f32 *)(p + 0x718);
                f32 *vel = (f32 *)(actor + 0x78);
                *(f32 *)(actor + 0x6C) = (*(f32 *)(p + 0x5F8) - *(f32 *)(p + 0x5EC)) * t + *(f32 *)(p + 0x5EC);
                *(f32 *)(actor + 0x70) = (*(f32 *)(p + 0x5FC) - *(f32 *)(p + 0x5F0)) * t + *(f32 *)(p + 0x5F0);
                *(f32 *)(actor + 0x74) = (*(f32 *)(p + 0x600) - *(f32 *)(p + 0x5F4)) * t + *(f32 *)(p + 0x5F4);
                *(f32 *)(actor + 0x70) = 2.0f * (NuSinApprox((s32)(t * 32768.0f)) * *(f32 *)(*(u8 **)(*(u8 **)(actor + 0x64) + 0x20) + 0x48)) * *(f32 *)(actor + 0xF30) + *(f32 *)(actor + 0x70);
                NuVecSub(vel, actor + 0x6C, actor + 0x9C);
                NuVecScale(vel, vel, 1.0f / lbl_80408E9C);
            }
        }
        if (*(s8 *)(ZIP_P(actor) + 0x7DF) != -1) {
            *(s32 *)(actor + 0x440) |= 0x20;
        }
    }
}

void WeaponOutCode(u8 *actor)
{
    f32 *frame;
    f32 previousWeight;
    f32 remaining;
    f32 currentFrame;
    f32 oldWeight;
    f32 minFrame;
    f32 endFrame;
    f32 startFrame;
    s32 flags;
    u8 *state;
    u8 *timerState;
    u8 *updatedState;
    u8 *durationState;
    f32 duration;

    state = *(u8 **)(actor + 0xEEC);
    if (state[0x7DF] == 8) {
        if (*(f32 *)(*(u8 **)(state + 0x61C) + 0x28) > 0.0f) {
            state[0x7CC] = 1;
            previousWeight = *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC);
            if (previousWeight <= 0.0f) {
                flags = *(s32 *)(*(u8 **)(actor + 0x64) + 4);
                if (flags & 8) {
                    if (*(s32 *)(lbl_80409410 + 0x19C) != 9 || (s8)actor[0x284] != -1) {
                        fn_8006DCD4(lbl_801A90A8, actor + 0x90);
                    }
                } else if (*(s16 *)(actor + 0x1074) == 0x3E) {
                    fn_8006DCD4(lbl_801A90B0, actor + 0x90);
                } else if (flags & 0x80) {
                    fn_8006DCD4(lbl_801A90BC, actor + 0x90);
                }
            }
            *(s8 *)(*(u8 **)(actor + 0xEEC) + 0x7DF) = -1;
            return;
        }

        if (actor[0x45] != 0) {
            if (*(s16 *)(actor + 0x48) != 0x13) {
                goto zero_weight;
            }
            goto decrement_timer;
        }
        if (*(s16 *)(actor + 0x4A) != 0x13) {
zero_weight:
            *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC) = 0.0f;
            return;
        }

decrement_timer:
        timerState = *(u8 **)(actor + 0xEEC);
        *(f32 *)(timerState + 0x6B8) -= lbl_80408E9C;
        updatedState = *(u8 **)(actor + 0xEEC);
        remaining = *(f32 *)(updatedState + 0x6B8);
        if (remaining <= 0.0f) {
            *(s8 *)(updatedState + 0x7DF) = -1;
            (*(u8 **)(actor + 0xEEC))[0x7B4] = 1;
            *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC) = 1.0f;
            return;
        }

        oldWeight = *(f32 *)(updatedState + 0x6BC);
        startFrame = AnimListFrame(*(struct socksys_list_s **)(actor + 0x60), 0x13, 0);
        minFrame = 1.0f;
        if (startFrame < minFrame) {
            startFrame = minFrame;
        }
        endFrame = AnimListFrame(*(struct socksys_list_s **)(actor + 0x60), 0x13, 1);
        if (endFrame < minFrame) {
            endFrame = minFrame;
        }
        if (endFrame <= minFrame || endFrame < startFrame) {
            endFrame = fn_800215F0(*(void **)(*(u8 **)(*(u8 **)(actor + 0x60) + 0xC) + 0x4C));
        }
        if (startFrame >= 1.0f && endFrame > 1.0f && *(s16 *)(actor + 0x4E) == 0x13) {
            frame = (f32 *)(actor + 8);
            if (actor[0x45] != 0) {
                frame = (f32 *)(actor + 0x1C);
            }
            currentFrame = *frame;
            if (currentFrame < startFrame) {
                *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC) = 0.0f;
            } else if (currentFrame < endFrame) {
                *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC) =
                    (currentFrame - startFrame) / (endFrame - startFrame);
            } else {
                *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC) = 1.0f;
            }
        } else {
            duration = AnimDuration(*(s16 *)(actor + 0x1074), 0x13, 0.0f, 0.0f, 1);
            durationState = *(u8 **)(actor + 0xEEC);
            *(f32 *)(durationState + 0x6BC) = 1.0f - *(f32 *)(durationState + 0x6B8) / duration;
        }
        if (oldWeight <= 0.0f && *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC) > 0.0f) {
            if (*(s32 *)(*(u8 **)(actor + 0x64) + 4) & 8) {
                if (*(s32 *)(lbl_80409410 + 0x19C) != 9 || (s8)actor[0x284] != -1) {
                    fn_8006DCD4(lbl_801A90A8, actor + 0x90);
                }
            } else {
                fn_8006DCD4(lbl_801A90BC, actor + 0x90);
            }
        }
    }
}

void WeaponInCode(u8 *actor)
{
    f32 *frame;
    f32 previousWeight;
    f32 remaining;
    f32 currentFrame;
    f32 oldWeight;
    f32 minFrame;
    f32 endFrame;
    f32 startFrame;
    s32 flags;
    u8 *state;
    u8 *timerState;
    u8 *updatedState;
    u8 *durationState;
    f32 duration;

    state = *(u8 **)(actor + 0xEEC);
    if (state[0x7DF] == 7) {
        if (*(f32 *)(*(u8 **)(state + 0x61C) + 0x28) > 0.0f) {
            state[0x7CC] = 2;
            previousWeight = *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC);
            if (previousWeight >= lbl_801A91D8[0]) {
                flags = *(s32 *)(*(u8 **)(actor + 0x64) + 4);
                if (flags & 8) {
                    if (*(s32 *)(lbl_80409410 + 0x19C) != 9 || (s8)actor[0x284] != -1) {
                        fn_8006DCD4(lbl_801A90C8, actor + 0x90);
                    }
                } else if (*(s16 *)(actor + 0x1074) == 0x3E) {
                    fn_8006DCD4(lbl_801A909C, actor + 0x90);
                } else if (flags & 0x80) {
                    fn_8006DCD4(lbl_801A90D4, actor + 0x90);
                }
            }
            *(s8 *)(*(u8 **)(actor + 0xEEC) + 0x7DF) = -1;
            return;
        }

        if (actor[0x45] != 0) {
            if (*(s16 *)(actor + 0x48) != 0x12) {
                goto full_weight;
            }
            goto decrement_timer;
        }
        if (*(s16 *)(actor + 0x4A) != 0x12) {
full_weight:
            *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC) = 1.0f;
            return;
        }

decrement_timer:
        timerState = *(u8 **)(actor + 0xEEC);
        *(f32 *)(timerState + 0x6B8) -= lbl_80408E9C;
        updatedState = *(u8 **)(actor + 0xEEC);
        remaining = *(f32 *)(updatedState + 0x6B8);
        if (remaining <= 0.0f) {
            *(s8 *)(updatedState + 0x7DF) = -1;
            (*(u8 **)(actor + 0xEEC))[0x7B4] = 0;
            *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC) = 0.0f;
            return;
        }

        oldWeight = *(f32 *)(updatedState + 0x6BC);
        startFrame = AnimListFrame(*(struct socksys_list_s **)(actor + 0x60), 0x12, 0);
        minFrame = 1.0f;
        if (startFrame < minFrame) {
            startFrame = minFrame;
        }
        endFrame = AnimListFrame(*(struct socksys_list_s **)(actor + 0x60), 0x12, 1);
        if (endFrame < minFrame) {
            endFrame = minFrame;
        }
        if (endFrame <= minFrame || endFrame < startFrame) {
            endFrame = fn_800215F0(*(void **)(*(u8 **)(*(u8 **)(actor + 0x60) + 0xC) + 0x48));
        }
        if (startFrame >= 1.0f && endFrame > 1.0f && *(s16 *)(actor + 0x4E) == 0x12) {
            frame = (f32 *)(actor + 8);
            if (actor[0x45] != 0) {
                frame = (f32 *)(actor + 0x1C);
            }
            currentFrame = *frame;
            if (currentFrame < startFrame) {
                *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC) = 1.0f;
            } else if (currentFrame < endFrame) {
                *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC) =
                    1.0f - (currentFrame - startFrame) / (endFrame - startFrame);
            } else {
                *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC) = 0.0f;
            }
        } else {
            duration = AnimDuration(*(s16 *)(actor + 0x1074), 0x12, 0.0f, 0.0f, 1);
            durationState = *(u8 **)(actor + 0xEEC);
            *(f32 *)(durationState + 0x6BC) = *(f32 *)(durationState + 0x6B8) / duration;
        }
        if (oldWeight >= 1.0f && *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x6BC) < 1.0f) {
            if (*(s32 *)(*(u8 **)(actor + 0x64) + 4) & 8) {
                if (*(s32 *)(lbl_80409410 + 0x19C) != 9 || (s8)actor[0x284] != -1) {
                    fn_8006DCD4(lbl_801A90C8, actor + 0x90);
                }
            } else {
                fn_8006DCD4(lbl_801A90D4, actor + 0x90);
            }
        }
    }
}

void ComboRotateCode(u8 *arg0, s32 arg1) {
    u8 *p = arg0;
    u8 *e = *(u8 **)(p + 0xEEC);
    u8 *e2;
    f32 scale;

    if (e[0x7DF] != 0xA) {
        return;
    }
    *(f32 *)(e + 0x6D0) += lbl_80408E9C;
    e = *(u8 **)(p + 0xEEC);
    if (*(f32 *)(e + 0x6D0) >= *(f32 *)(e + 0x6D4)) {
        if (arg1 != 0) {
            s32 opts[3];
            s32 n = 0;
            s32 v;
            u8 *dest;

            e[0x7DF] = 0x1C;
            if (*(s32 *)(*(u8 **)(*(u8 **)(p + 0x60) + 0xC) + 0x74) != 0) {
                opts[n++] = 0x1D;
            }
            if (*(s32 *)(*(u8 **)(*(u8 **)(p + 0x60) + 0xC) + 0x78) != 0) {
                opts[n++] = 0x1E;
            }
            if (*(s32 *)(*(u8 **)(*(u8 **)(p + 0x60) + 0xC) + 0x7C) != 0) {
                opts[n++] = 0x1F;
            }
            if (n > 1) {
            retry:
                v = opts[qrand() / (0xFFFF / n + 1)];
                if (v == *(s16 *)(*(u8 **)(p + 0xEEC) + 0x796)) {
                    goto retry;
                }
            } else {
                v = opts[0];
            }
            dest = p + 0x90;
            *(s16 *)(*(u8 **)(p + 0xEEC) + 0x796) = (s16)v;
            *(f32 *)(*(u8 **)(p + 0xEEC) + 0x6F4) = lbl_801A91DC[0];
            fn_8006DCD4(lbl_801A90FC, dest);
        } else {
            *(s8 *)(e + 0x7DF) = -1;
        }
        scale = lbl_801A91E0[0];
    } else {
        scale = *(f32 *)(e + 0x6D0) / *(f32 *)(e + 0x6D4);
    }
    e2 = *(u8 **)(p + 0xEEC);
    if (e2[0x7B9] == 1) {
        *(u16 *)(p + 0x27E) = *(u16 *)(e2 + 0x78C) + (s32)(scale * lbl_801A91E4[0]);
    } else {
        *(u16 *)(p + 0x27E) = *(u16 *)(e2 + 0x78C) - (s32)(scale * lbl_801A91E4[0]);
    }
    *(u16 *)(p + 0x1068) = *(u16 *)(p + 0x27E);
    *(u16 *)(p + 0x1066) = *(u16 *)(p + 0x27E);
}

s32 fn_800F10B4(u8 *arg0, s32 *arg1, s32 arg2, s32 *arg3) {
    s32 local;
    u8 *q;
    s8 st;
    s32 *out;

    if (*(u8 *)(arg0 + 0x290) == 0) return 0;
    q = *(u8 **)(arg0 + 0xEEC);
    if (*(u8 *)(q + 0x7DE) == 0) return 0;
    if (arg3 == NULL) {
        out = &local;
    } else {
        out = arg3;
    }
    if (*(s16 *)(arg0 + 0x1074) == 8 &&
        (((st = *(s8 *)(q + 0x7DF)) == 5 &&
          (*(s16 *)(q + 0x798) == 0x33 || *(s16 *)(q + 0x798) == 0x34 || *(s16 *)(q + 0x798) == 0x36 ||
           *(s16 *)(q + 0x798) == 0x37 || *(s16 *)(q + 0x798) == 0x38 || *(s16 *)(q + 0x798) == 0x39 ||
           *(s16 *)(q + 0x798) == 0x3B || *(s16 *)(q + 0x798) == 0x3D || *(s16 *)(q + 0x798) == 0x3E ||
           *(s16 *)(q + 0x798) == 0x41)) ||
         (st == 0 && *(u8 *)(q + 0x7BE) == 4))) {
        if (arg2 == 1) {
            *out = 0;
        } else {
            *out = 1;
        }
    } else {
        *out = arg2;
    }
    arg1[0] = ((struct Fn800F10B4Tbl *)*(u8 **)(*(u8 **)(arg0 + 0x64) + 0x20))->e[*out][0];
    if (arg1[0] == -1 || (*(struct Fn800F10B4Arr **)(arg0 + 0x60))->v[arg1[0]] == 0) return 0;
    arg1[1] = ((struct Fn800F10B4Tbl *)*(u8 **)(*(u8 **)(arg0 + 0x64) + 0x20))->e[*out][1];
    if (arg1[1] == -1 || (*(struct Fn800F10B4Arr **)(arg0 + 0x60))->v[arg1[1]] == 0) return 0;
    return 1;
}

/* Retail .rodata 0x801A91DC..0x801A9208 (stripped/unmatched pool). */
static const u32 unk_801A91DC[11] = {
    0x3E99999A, 0x3F800000, 0x47000000, 0x3E99999A, 0x3DCCCCCD, 0, 0x3F800000, 0x3E4CCCCD,
    0x3E99999A, 0x3F400000, 0x3F800000,
};

struct f1220_cfg_s {
    u8 pad0[0xE4];
    s8 bE4;
};

struct f1220_d64_s {
    u8 pad0[0x20];
    struct f1220_cfg_s *cfg;
};

struct f1220_mtx_s {
    f32 m[16];
};

struct f1220_pl_s {
    u8 pad0[0x194];
    struct f1220_mtx_s mtx[1];
};

struct f1220_obj_s {
    u8 pad0[0x64];
    struct f1220_d64_s *d64;
    u8 pad68[0xEEC - 0x68];
    struct f1220_pl_s *pl;
    u8 padEF0[0xF28 - 0xEF0];
    u32 flagsF28;
    u8 padF2C[0x1074 - 0xF2C];
    s16 id;
};

void fn_800F1220(struct f1220_obj_s *arg0) {
    s32 joints[2];
    s32 sp34;
    s32 sp30;
    struct nuvec_s pts[3];
    s32 count;
    s32 i;
    s32 j;

    sp30 = arg0->d64->cfg->bE4;
    if (arg0->id == 0x75) {
        GetJediDebris(0x75, &sp30, &sp34, (arg0->flagsF28 >> 18) & 1);
    }
    if (arg0->id == 0x4A) {
        count = 4;
    } else if (arg0->id == 8) {
        count = 2;
    } else {
        count = 1;
    }
    for (i = 0; i < count; i++) {
        if (arg0->id == 0x4A) {
            sp30 = (i == 0 || i == 3) ? 2 : 1;
        }
        if (fn_800F10B4((u8 *)arg0, joints, i, NULL) != 0) {
            pts[0] = *(struct nuvec_s *)&arg0->pl->mtx[joints[0]].m[12];
            pts[2] = *(struct nuvec_s *)&arg0->pl->mtx[joints[1]].m[12];
            NuVecAdd(&pts[1], &pts[0], &pts[2]);
            NuVecScale(&pts[1], &pts[1], 0.5f);
            for (j = 0; j < 3; j++) {
                AddGameDebris(*(s32 *)((s8 *)lbl_80409410 + 0x1B8), sp30, (s32)&pts[j]);
            }
        }
    }
}

/* Retail .rodata 0x801A920C..0x801A9250 (stripped/unmatched pool). */
static const u32 unk_801A920C[17] = {
    0x53616265, 0x72537061, 0x726B7300, 0x3F800000,
    0x49F42400, 0x3F000000, 0x3E800000, 0x3FC00000, 0x49742400, 0, 0, 0x43300000,
    0x80000000, 0x37800080, 0x41200000, 0x3E99999A, 0x3F400000,
};

extern void rtlDynamicSetPos(s32, struct nuvec_s *);
extern void rtlDynamicSetRadii(s32, f32, f32);
extern void rtlDynamicSetColours(s32, struct nuvec_s *, s32);
extern struct nuvec_s lbl_801D5964;
extern u8 lbl_803E05F0[];

struct ls_mtx_s {
    f32 m[12];
    struct nuvec_s pos;
    f32 w;
};

struct ls_eec_s {
    u8 pad0[0x194];
    struct ls_mtx_s mtx[20];
    u8 pad694[0x6BC - 0x694];
    f32 unk6BC;
    u8 pad6C0[0x7D0 - 0x6C0];
    u8 unk7D0;
    u8 pad7D1[0x820 - 0x7D1];
    s32 lightId;
};

struct ls_sub20_s {
    u8 pad0[0xC5];
    u8 r;
    u8 g;
    u8 b;
};

struct ls_sub64_s {
    u8 pad0[0x20];
    struct ls_sub20_s *unk20;
};

struct ls_obj_s {
    u8 pad0[0x64];
    struct ls_sub64_s *unk64;
    u8 pad68[0xB8 - 0x68];
    f32 scale;
    u8 padBC[0xEEC - 0xBC];
    struct ls_eec_s *eec;
    u8 padEF0[0x1074 - 0xEF0];
    s16 charId;
};

void LightSabreLightCode(u8 *arg0) {
    struct nuvec_s avgPos;
    struct nuvec_s midPos;
    struct nuvec_s col1;
    struct nuvec_s col2;
    s32 pair[2];
    struct ls_obj_s *o = (struct ls_obj_s *)arg0;
    s32 lightId;
    f32 range;
    s32 i;
    f32 count;

    lightId = o->eec->lightId;
    if (lightId != -1) {
        if (o->eec->unk6BC <= 0.0f || o->charId == 0x71) {
            rtlDynamicEnable(lightId, 0);
            return;
        }
        if (o->charId == 8 || o->charId == 0x4A) {
            range = 2.0f;
        } else {
            range = 1.0f;
        }
        range *= o->scale;
        rtlDynamicSetRadii(o->eec->lightId, range * 0.0f, o->eec->unk6BC * 1.25f * range);

        if (lbl_801D59B6[0] != 0) {
            col1.x = (f32)(u32)lbl_803E05F0[0x2109] / 255.0f;
            col1.y = (f32)(u32)lbl_803E05F0[0x210A] / 255.0f;
            col1.z = (f32)(u32)lbl_803E05F0[0x210B] / 255.0f;
        } else if (o->charId == 0x4A) {
            f32 t;
            col1.x = 30.0f / 255.0f;
            col1.y = 191.0f / 255.0f;
            col1.z = 15.0f / 255.0f;
            col2.x = 0.0f;
            col2.y = 191.0f / 255.0f;
            col2.z = 1.0f;
            t = (NuSinApprox((s32)(NuFmod(NuRndrHackWaterLevel[0], 2.0f) * 0.5f * 65536.0f)) + 1.0f) * 0.5f;
            col1.x += (col2.x - col1.x) * t;
            col1.y += (col2.y - col1.y) * t;
            col1.z += (col2.z - col1.z) * t;
        } else {
            col1.x = (f32)(u32)o->unk64->unk20->r / 255.0f;
            col1.y = (f32)(u32)o->unk64->unk20->g / 255.0f;
            col1.z = (f32)(u32)o->unk64->unk20->b / 255.0f;
        }

        rtlDynamicSetColours(o->eec->lightId, &col1, 0);

        if (o->eec->unk7D0 != 0) {
            avgPos = lbl_801D5964;
            count = 0.0f;
            for (i = 0; i < 4; i++) {
                if (i > 0) {
                    if (o->charId == 0x4A) {
                        if (i == 1 || i == 2) {
                            continue;
                        }
                    } else if (o->charId != 8 || i > 1) {
                        continue;
                    }
                }
                if (fn_800F10B4(arg0, pair, i, NULL) != 0) {
                    count += 1.0f;
                    NuVecAdd(&midPos,
                             &o->eec->mtx[pair[0]].pos,
                             &o->eec->mtx[pair[1]].pos);
                    NuVecScale(&midPos, &midPos, 0.5f);
                    NuVecAdd(&avgPos, &avgPos, &midPos);
                }
            }
            if (count > 0.0f) {
                NuVecScale(&avgPos, &avgPos, 1.0f / count);
                rtlDynamicEnable(o->eec->lightId, 1);
                rtlDynamicSetPos(o->eec->lightId, &avgPos);
            }
        }
    }
}

static const u32 unk_801A9280[40] = {
    0x436F6D62, 0x6F536162, 0x65723200, 0x436F6D62, 0x6F536162, 0x65723100, 0x3F800000,
    0x3F000000, 0x3EB33333, 0x3F19999A, 0, 0x3E99999A, 0x3F333333, 0x3E4CCCCD, 0x3DCCCCCD,
    0x3F800000, 0, 0x3E99999A, 0x3F19999A, 0x3F4F5C28, 0x3EFAE147, 0x3ECCCCCD, 0x4A466F72,
    0x63655573, 0x65000000, 0, 0x3F800000, 0x3E4CCCCD, 0xBF59999A, 0x3F59999A, 0x43300000,
    0x80000000, 0x37800080, 0x3F000000, 0x3E99999A, 0x49742400, 0x40000000, 0x40A00000, 0x41200000,
    0x3F333333,
};

void *FindIncomingPart(void *, void *, s32, f32, f32);
s32 Boulder_Kill(void *, s32);
extern void JangoRocket_Move(void);
extern void Boulder_Move(void);
extern void *lbl_803ED320[];
extern f32 lbl_804097C4;
extern f32 lbl_804097C8;

struct f4e8c_proj_s {
    u8 pad0[0x30];
    struct nuvec_s v30;
    u8 pad3C[0x80 - 0x3C];
    struct nuvec_s vel;
    u8 pad8C[0xD4 - 0x8C];
    void *unkD4;
    u8 padD8[0xE8 - 0xD8];
    f32 fE8;
    u8 padEC[0x104 - 0xEC];
    s32 flags104;
    u8 pad108[0x198 - 0x108];
    void *fn198;
    s32 unk19C;
    u8 pad1A0[0x1EA - 0x1A0];
    u8 b1EA;
};

struct f4e8c_pl_s {
    u8 pad0[0x61C];
    s32 *padPtr;
    u8 pad620[0x640 - 0x620];
    s32 unk640;
    u8 pad644[0x64C - 0x644];
    struct f4e8c_proj_s *proj;
    u8 pad650[0x678 - 0x650];
    void *target;
    u8 pad67C[0x6A4 - 0x67C];
    void *unk6A4;
    u8 pad6A8[0x714 - 0x6A8];
    f32 f714;
    f32 f718;
    u8 pad71C[0x7B3 - 0x71C];
    s8 b7B3;
    u8 pad7B4[0x7CB - 0x7B4];
    u8 b7CB;
    u8 pad7CC[0x7DA - 0x7CC];
    s8 b7DA;
    u8 pad7DB[4];
    s8 b7DF;
};

struct f4e8c_obj_s {
    u8 pad0[0x90];
    struct nuvec_s pos;
    u8 pad9C[0x1EC - 0x9C];
    f32 f1EC;
    f32 f1F0;
    u8 pad1F4[0x20C - 0x1F4];
    s32 flags20C;
    u8 pad210[0x284 - 0x210];
    s8 b284;
    u8 b285;
    u8 pad286[0xEEC - 0x286];
    struct f4e8c_pl_s *pl;
    u8 padEF0[0xF28 - 0xEF0];
    s32 flagsF28;
    u8 padF2C[0x1066 - 0xF2C];
    u16 u1066;
    u8 pad1068[0x1074 - 0x1068];
    s16 s1074;
};

static inline f32 f4e8c_seek_f(f32 cur, f32 goal, f32 t) {
    t *= lbl_80408E9C;
    if (t > 1.0f) {
        t = 1.0f;
    }
    return cur + (goal - cur) * t;
}

static inline void f4e8c_seek_vec(struct nuvec_s *cur, struct nuvec_s *goal, f32 t) {
    t *= lbl_80408E9C;
    if (t > 1.0f) {
        t = 1.0f;
    }
    cur->x += (goal->x - cur->x) * t;
    cur->y += (goal->y - cur->y) * t;
    cur->z += (goal->z - cur->z) * t;
}

void ForceDeflectCode(u8 *arg0_u8, s32 arg1, s32 arg2, s32 arg3) {
    struct f4e8c_obj_s *arg0 = (struct f4e8c_obj_s *)arg0_u8;
    struct nuvec_s dir;
    struct nuvec_s goalVel;
    struct f4e8c_proj_s *forced = NULL;

    if ((u8)arg0->pl->b7DF == 0x21) {
        arg0->pl->b7DA = 1;
        arg0->pl->f714 += lbl_80408E9C;
        if (arg0->flags20C & 0x01000000) {
            NewRumble(*arg0->pl->padPtr, (f32)(f64)qrand() * 1.5259022e-05f * 0.6f);
        }
        if (arg0->pl->proj != NULL) {
            if (arg0->pl->proj->fn198 != (void *)Boulder_Move) {
                if (arg0->pl->f714 < 0.2f) {
                    arg0->pl->proj->vel.y = f4e8c_seek_f(arg0->pl->proj->vel.y, lbl_804097C4 * 0.5f, 2.0f * lbl_804097C8);
                }
                {
                    struct f4e8c_proj_s *p = arg0->pl->proj;
                    struct f4e8c_obj_s *owner = (struct f4e8c_obj_s *)p->unkD4;
                    if (owner != NULL && owner->b284 == -1) {
                        NuVecSub(&dir, &owner->pos, &p->v30);
                        NuVecNorm(&dir, &dir);
                    } else {
                        NuVecRotateY(&dir, (struct nuvec_s *)lbl_801D5988, arg0->u1066);
                    }
                }
                NuVecScale(&goalVel, &dir, lbl_804097C4);
                f4e8c_seek_vec(&arg0->pl->proj->vel, &goalVel, lbl_804097C8);
            }
            arg0->pl->unk6A4 = arg0->pl->proj;
            arg0->pl->b7B3 = 2;
            SetHeadTarget(arg0, &arg0->pl->proj->v30, 1, 1.0f, 0.0f, 0.0f);
            if (arg0->pl->proj->fn198 == (void *)JangoRocket_Move) {
                arg0->pl->proj->fn198 = NULL;
                arg0->pl->proj->unk19C = 0;
                arg0->pl->proj->flags104 &= ~0x4000;
                arg0->pl->proj->flags104 |= 0x80;
                NewPartRotation(arg0->pl->proj);
            } else if (arg0->pl->proj->fn198 == (void *)Boulder_Move) {
                if (arg0->pl->f714 >= 0.5f) {
                    Boulder_Kill(arg0->pl->proj, 0);
                    BlendGameCamera(MenuHeader, lbl_804097C0, 0.0f);
                }
            }
        }
        if ((arg2 != 0 || (arg0->flagsF28 & 0x80000)) && arg0->pl->proj != NULL && arg0->pl->f718 >= 0.2f && arg0->pl->f714 < 1.0f) {
            arg0->pl->f718 -= lbl_80408E9C;
            if (arg0->pl->f718 <= 0.2f) {
                arg0->pl->f718 = 0.2f;
            }
        } else {
            arg0->pl->f718 -= lbl_80408E9C;
            if (arg0->pl->f718 <= 0.0f) {
                ReleaseForce(arg0, 0);
            }
        }
    } else {
        if (!(arg0->flags20C & 0x01000000)) {
            if ((arg0->flagsF28 & 0x80000) && lbl_80409004 != NULL) {
                forced = ((struct f4e8c_obj_s *)lbl_80409004)->pl->proj;
            }
        }
        if ((arg0->flags20C & 0x01000000) || forced != NULL) {
            if ((arg0->b285 != 0 || (arg0->s1074 == 0xF && arg0->pl->b7CB == 1))
                && (arg0->pl->b7DF == -1 || (lbl_80409740[arg0->pl->b7DF] & 4) || arg0->pl->b7DF == 7 || arg0->pl->b7DF == 8)) {
                struct f4e8c_proj_s *target;
                if (forced == NULL) {
                    target = (struct f4e8c_proj_s *)FindIncomingPart(arg0, &arg0->pos, 0x800A, (arg0->f1F0 > arg0->f1EC) ? arg0->f1F0 : arg0->f1EC, 4.0f);
                } else {
                    target = forced;
                }
                if (target != NULL) {
                    arg0->pl->b7DA = 1;
                    arg0->pl->unk6A4 = target;
                    arg0->pl->b7B3 = 2;
                    SetHeadTarget(arg0, &target->v30, 1, 1.0f, 0.0f, 0.0f);
                    if (arg1 != 0 || forced != NULL) {
                        s32 idx = -1;
                        if (*(s32 *)((s8 *)lbl_80409410 + 0x198) == 0x67) {
                            if (target == lbl_803ED320[0]) {
                                idx = 0;
                            } else if (target == lbl_803ED320[1]) {
                                idx = 1;
                            } else if (target == lbl_803ED320[2]) {
                                idx = 2;
                            }
                        }
                        if (idx != -1) {
                            arg0->pl->proj = target;
                            arg0->pl->b7DF = 0x21;
                            arg0->pl->f714 = 0.0f;
                            arg0->pl->f718 = 0.3f;
                            arg0->pl->target = NULL;
                            arg0->pl->unk640 = 0;
                            BlendGameCamera(MenuHeader, lbl_804097C0, 0.0f);
                        } else {
                            struct f4e8c_proj_s *p;
                            arg0->pl->proj = target;
                            arg0->pl->proj->fE8 = 0.0f;
                            arg0->pl->proj->flags104 |= 0x10000;
                            arg0->pl->target = NULL;
                            arg0->pl->unk640 = 0;
                            arg0->pl->b7DF = 0x21;
                            arg0->pl->f714 = 0.0f;
                            arg0->pl->f718 = 0.3f;
                            p = arg0->pl->proj;
                            {
                                s32 mask = 1 << arg0->b284;
                                if ((s8)p->b1EA != -1) {
                                    p->b1EA |= mask;
                                } else {
                                    p->b1EA = mask;
                                }
                            }
                            BlendGameCamera(MenuHeader, lbl_804097C0, 0.0f);
                        }
                        fn_8006DCD4((s32 *)"JForcePush", &arg0->pos);
                    }
                }
            }
        }
    }
}

extern s32 lbl_801A9320[];

struct fp_pl_s;
struct fp_obj_s;

struct fp_mask_s {
    u8 pad0[8];
    u64 mask[1];
};

struct fp_grp_s {
    void *items[0x80];
    s32 count;
    u8 pad204[0xC];
};

struct fp_obj_s {
    u8 pad0[0x8];
    u8 unk8[0x58];
    void *unk60;
    void *unk64;
    u8 pad68[0x90 - 0x68];
    f32 pos[3];
    u8 pad9C[0x20C - 0x9C];
    s32 flags20C;
    u8 pad210[0x284 - 0x210];
    s8 b284;
    u8 b285;
    u8 pad286[0x28C - 0x286];
    u8 b28C;
    u8 pad28D[2];
    u8 b28F;
    u8 pad290;
    u8 b291;
    u8 pad292[0x648 - 0x292];
    f32 f648;
    u8 pad64C[0xEEC - 0x64C];
    struct fp_pl_s *pl;
    u8 padEF0[0xF54 - 0xEF0];
    f32 fF54;
    u8 padF58[4];
    f32 fF5C;
    u8 padF60[0x1074 - 0xF60];
    s16 s1074;
    u8 pad1076[0x107C - 0x1076];
    u8 b107C;
    u8 pad107D[0x1084 - 0x107D];
    u8 b1084;
    s8 b1085;
    u8 pad1086[0x1098 - 0x1086];
};

struct fp_pl_s {
    u8 pad0[0x61C];
    s32 *padPtr;
    void *unk620;
    u8 pad624[0x640 - 0x624];
    s32 unk640;
    u8 pad644[0x678 - 0x644];
    struct fp_obj_s *target;
    u8 pad67C[0x6A0 - 0x67C];
    s32 unk6A0;
    struct fp_obj_s *unk6A4;
    u8 pad6A8[0x714 - 0x6A8];
    f32 f714;
    f32 f718;
    u8 pad71C[0x7B3 - 0x71C];
    s8 b7B3;
    u8 pad7B4[0x7DA - 0x7B4];
    s8 b7DA;
    u8 pad7DB[4];
    s8 b7DF;
};

void ForcePushCode(u8 *arg0_u8, s32 arg1, s32 arg2, s32 pad3) {
    struct fp_obj_s *arg0 = (struct fp_obj_s *)arg0_u8;
    f32 sp8[3];
    struct fp_obj_s *obj;
    struct fp_obj_s *best;

    if (arg0->pl->b7DF == 0x1F) {
        arg0->pl->b7DA = 1;
        obj = arg0->pl->target;
        if (obj != NULL && (obj->flags20C >= 0 || !(obj->flags20C & 0x80000) || obj->b28F != 0 || (u8)obj->pl->b7DF != 0x20)) {
            arg0->pl->target = NULL;
            if (obj->flags20C < 0 && (u8)obj->pl->b7DF == 0x20) {
                s32 i;
                obj->pl->target = NULL;
                i = 0;
                if (obj != NULL && obj->pl != NULL) {
                    void *m = obj->pl->unk620;
                    if (m != NULL) {
                        void *sub = *(void **)((s8 *)m + 0x4C);
                        if (*(s32 *)((s8 *)sub + 4) == 8) {
                            struct fp_grp_s *grp = &(*(struct fp_grp_s **)((s8 *)lbl_80409410 + 0x598))[*(s32 *)((s8 *)sub + 8)];
                            for (; i < grp->count; i++) {
                                void *e = grp->items[i];
                                *(u16 *)((s8 *)e + 0x20) &= 0xEFBC;
                            }
                        } else {
                            *(u16 *)((s8 *)m + 0x20) &= 0xEFBC;
                        }
                    }
                    obj->pl->unk6A0 = 0;
                    obj->pl->b7DA = 0;
                    obj->pl->unk6A4 = NULL;
                    obj->pl->b7DF = -1;
                }
                BlendGameCamera(MenuHeader, lbl_804097C0, 0.0f);
            }
        }
        {
            struct fp_obj_s *t = arg0->pl->target;
            if (t != NULL) {
                best = t;
                arg0->pl->unk6A4 = best;
                arg0->pl->b7B3 = 1;
                SetHeadTarget(arg0, best->pos, 1, 1.0f, 0.0f, 0.0f);
                if (*(s32 *)(*(s8 **)((s8 *)best->unk60 + 0xC) + 0xBC) == 0 || CurrentAnim(best->unk8) == 0x2F) {
                    arg0->pl->f714 += lbl_80408E9C;
                }
                NewRumble(*arg0->pl->padPtr, (f32)(f64)qrand() * 1.5259022e-05f * 0.4f);
                if (arg0->pl->f714 >= ((obj->s1074 == 0x5E) ? 0.5f : 0.8f)
                    || (arg0->pl->f714 >= 0.2f && obj->b107C != 0
                        && (obj->s1074 == 0x5E || fn_8000ED40(obj->f648) < NuCosApprox(0x2AAA)))) {
                    if (t->s1074 == 0x4D || t->b1084 > 1) {
                        DeactivatePlayer(t, 8.0f);
                        NewBuzz(*arg0->pl->padPtr, 0.1f);
                    } else if (ObjHitObj((s32)arg0, t, t->b1085) == 2) {
                        KillRumble(arg0);
                    }
                    arg0->pl->f718 = 0.0f;
                }
            }
        }
        if (arg0->pl->f718 >= 0.2f && arg2 != 0 && arg0->pl->target != NULL) {
            arg0->pl->f718 -= lbl_80408E9C;
            if (arg0->pl->f718 <= 0.2f) {
                arg0->pl->f718 = 0.2f;
            }
        } else {
            arg0->pl->f718 -= lbl_80408E9C;
            if (arg0->pl->f718 <= 0.0f) {
                best = arg0->pl->target;
                if (arg0->pl->f714 >= 0.4f && best != NULL && best->flags20C < 0 && best->b28F == 0) {
                    s16 id = best->s1074;
                    if (id == 2 || id == 0x40 || id == 0x41 || id == 0x2B || id == 0x4D || id == 0x3C) {
                        DeactivatePlayer(best, 4.0f);
                        NewRumble(*arg0->pl->padPtr, 0.5f);
                    }
                }
                ReleaseForce(arg0, 0);
            }
        }
    } else if ((arg0->flags20C & 0x01000000) && arg0->b285 != 0
               && (arg0->pl->b7DF == -1 || (lbl_80409740[arg0->pl->b7DF] & 4) || arg0->pl->b7DF == 7 || arg0->pl->b7DF == 8)) {
        f32 bestDist;
        s32 i;
        best = NULL;
        obj = (struct fp_obj_s *)lbl_80409430;
        bestDist = 1.5625f;
        for (i = 0; i < lbl_8040B058; i++, obj++) {
            if ((obj->flags20C & 0x80080000) == 0x80080000 && obj->b284 == -1 && obj->b28F == 0 && obj->b28C != 0) {
                s16 id = obj->s1074;
                if (id != 0x1F && (u8)obj->pl->b7DF != 0x1B
                    && *(s32 *)(*(s8 **)((s8 *)obj->unk60 + 0xC) + 0xBC) != 0
                    && (((*(s32 *)((s8 *)obj->unk64 + 4) & 0x80010) == 0x10)
                        || id == 0x2B || id == 0x4D || id == 0x43
                        || (id == 0x21 && ((*(s32 *)((s8 *)arg0->unk64 + 4) & 0xC) == 0xC)))) {
                    f32 d = fn_8000CD08(arg0->pos, obj->pos, sp8);
                    if (d < bestDist && (sp8[0] * arg0->fF54 + sp8[2] * arg0->fF5C) < 0.0f) {
                        if (obj->s1074 == 0x2B || obj->s1074 == 0x4D
                            || (((u32)((*(struct fp_mask_s **)((s8 *)lbl_80409410 + 0x2E0))->mask[arg0->b291] >> obj->b291)) & 1)) {
                            bestDist = d;
                            best = obj;
                        }
                    }
                }
            }
        }
        if (best != NULL) {
            arg0->pl->b7DA = 1;
            arg0->pl->unk6A4 = best;
            arg0->pl->b7B3 = 1;
            SetHeadTarget(arg0, best->pos, 1, 1.0f, 0.0f, 0.0f);
            if (arg1 != 0) {
                arg0->pl->target = best;
                arg0->pl->unk640 = 0;
                arg0->pl->b7DF = 0x1F;
                arg0->pl->f714 = 0.0f;
                arg0->pl->f718 = 0.3f;
                BlendGameCamera(MenuHeader, lbl_804097C0, 0.0f);
                obj = arg0->pl->target;
                obj->pl->target = arg0;
                obj->pl->b7DF = 0x20;
                fn_8006DCD4(lbl_801A9320, arg0->pos);
            }
        }
    }
}

static const u32 unk_801A9390[12] = {
    0, 0, 0x43300000, 0x80000000, 0x37800080, 0x3F000000, 0x3F800000, 0x40000000,
    0x40A00000, 0x41200000, 0x3E19999A, 0x49742400,
};

void ForceFreezeCode(void *arg0) {
    f32 temp_f13;
    f32 temp_f31;
    f32 var_f30;
    f32 var_f31;
    s32 temp_r30;
    s32 temp_r30_2;
    u8 temp_r0;
    void *temp_r10;
    void *temp_r11;
    void *temp_r11_2;
    void *temp_r11_3;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *temp_r9_4;
    void *temp_r9_5;
    void *temp_r9_6;
    void *temp_r9_7;
    void *temp_r9_8;
    void *temp_r9_9;

    if ((s32) lbl_80409008 != 0) {
        var_f31 = lbl_804097D4;
        var_f30 = lbl_804097D8;
    } else {
        var_f31 = lbl_804097CC;
        var_f30 = lbl_804097D0;
    }
    temp_r9 = (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x650)));
    if ((temp_r9 != NULL) && ((s32) (*(u8 *)((s8 *)(temp_r9) + (0x28F))) != 0)) {
        ClearPlayerContext(arg0);
    }
    temp_r11 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if ((s32) (*(u8 *)((s8 *)(temp_r11) + (0x7DF))) == 0x22) {
        (*(s8 *)((s8 *)(temp_r11) + (0x7DA))) = 1;
        temp_r11_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(void **)((s8 *)(temp_r11_2) + (0x6A4))) = (void *) (*(void **)((s8 *)(temp_r11_2) + (0x650)));
        (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7B3))) = 1;
        SetHeadTarget(arg0, (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x650))) + 0x90, 1, 1.0f, 0.0f, 0.0f);
        temp_r30 = *(s32 *)(*(s32 **)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x650)))) + (0xEEC)))) + (0x61C)));
        NewRumble(temp_r30, (f32) (f64) qrand() * lbl_801A93D0[0] * lbl_801A93D4[0]);
        temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        temp_f31 = 0.0f;
        temp_f13 = (*(f32 *)((s8 *)(temp_r9_2) + (0x718)));
        if (temp_f13 > temp_f31) {
            (*(f32 *)((s8 *)(temp_r9_2) + (0x718))) = (f32) (temp_f13 - lbl_80408E9C);
            temp_r9_3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
            if ((*(f32 *)((s8 *)(temp_r9_3) + (0x718))) <= temp_f31) {
                if (ObjHitObj(arg0, (*(void **)((s8 *)(temp_r9_3) + (0x650))), 1) == 2) {
                    KillRumble((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x650))));
                }
                (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF))) = -1;
                (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x73C))) = temp_f31;
                (*(s8 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x650)))) + (0xEEC)))) + (0x7DF))) = -1;
                (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x650))) = NULL;
            }
        } else {
            (*(f32 *)((s8 *)(temp_r9_2) + (0x714))) = (f32) ((*(f32 *)((s8 *)(temp_r9_2) + (0x714))) + lbl_80408E9C);
            temp_r9_4 = (*(void **)((s8 *)(arg0) + (0xEEC)));
            if (((*(f32 *)((s8 *)(temp_r9_4) + (0x714))) >= var_f30) || (temp_r9_5 = (*(void **)((s8 *)(temp_r9_4) + (0x650))), (((s32) (*(u8 *)((s8 *)(temp_r9_5) + (0x28F))) == 0) == 0)) || ((s32) (*(u8 *)((s8 *)((*(void **)((s8 *)(temp_r9_5) + (0xEEC)))) + (0x7DF))) != 0x23)) {
                (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x718))) = (f32) lbl_801A93D8[0];
            }
        }
    } else {
        temp_r9_6 = (*(void **)((s8 *)(temp_r11) + (0x650)));
        if (temp_r9_6 != NULL) {
            temp_r30_2 = *(s32 *)(*(s32 **)((s8 *)((*(void **)((s8 *)(temp_r9_6) + (0xEEC)))) + (0x61C)));
            NewRumble(temp_r30_2, (f32) (f64) qrand() * lbl_801A93D0[0] * lbl_801A93DC[0]);
            (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DA))) = 1;
            temp_r11_3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
            (*(void **)((s8 *)(temp_r11_3) + (0x6A4))) = (void *) (*(void **)((s8 *)(temp_r11_3) + (0x650)));
            (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7B3))) = 1;
            SetHeadTarget(arg0, (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x650))) + 0x90, 1, 1.0f, 0.0f, 0.0f);
            temp_r9_7 = (*(void **)((s8 *)(arg0) + (0xEEC)));
            (*(f32 *)((s8 *)(temp_r9_7) + (0x73C))) = (f32) ((*(f32 *)((s8 *)(temp_r9_7) + (0x73C))) + lbl_80408E9C);
            temp_r9_8 = (*(void **)((s8 *)(arg0) + (0xEEC)));
            if (((*(f32 *)((s8 *)(temp_r9_8) + (0x73C))) >= var_f31) && ((s32) (*(u8 *)((s8 *)(arg0) + (0x285))) != 0) && ((temp_r0 = (*(u8 *)((s8 *)(temp_r9_8) + (0x7DF))), (((s8) temp_r0 == -1) != 0)) || (lbl_80409740[(s8) temp_r0] & 4) || ((s8) temp_r0 == 7) || ((s8) temp_r0 == 8)) && ((temp_r10 = (*(void **)((s8 *)(arg0) + (0xEEC))), temp_r9_9 = (*(void **)((s8 *)(temp_r10) + (0x650))), (((s32) (*(u8 *)((s8 *)(temp_r9_9) + (0x285))) == 0) == 0)) || ((s32) (*(u8 *)((s8 *)((*(void **)((s8 *)(temp_r9_9) + (0xEEC)))) + (0x7CB))) == 1))) {
                (*(u8 *)((s8 *)(temp_r10) + (0x7DF))) = 0x22U;
                (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x714))) = (f32) 0.0f;
                (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x718))) = (f32) 0.0f;
                ReleaseForce((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x650))), 0);
                (*(s8 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x650)))) + (0xEEC)))) + (0x7DF))) = 0x23;
                (*(s8 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x650)))) + (0xEEC)))) + (0x7CB))) = 0;
                if (CurrentHintId() == 0x26B) {
                    CancelHint();
                }
            }
        } else {
            (*(f32 *)((s8 *)(temp_r11) + (0x73C))) = (f32) 0.0f;
        }
    }
}

/* Retail .rodata 0x801A93D0..0x801A9410 (stripped/unmatched pool). */
static const u32 unk_801A93D0[16] = {
    0x37800080, 0x3F19999A, 0x3E4CCCCD, 0x3ECCCCCD, 0x446F6F6B, 0x755F4C69, 0x6768746E, 0x696E674C,
    0x70000000, 0x3E800000, 0x3F000000, 0, 0x43300000, 0x80000000, 0x3F800000, 0x3F000000,
};

struct f72b8_mtx_s {
    f32 m[12];
    struct nuvec_s pos;
    f32 w;
};

struct f72b8_part_init_s {
    struct f72b8_mtx_s *mtx;  /* 0x00 (0x18) */
    s32 unk04;                /* 0x04 (0x1C) */
    struct nuvec_s *dir;      /* 0x08 (0x20) */
    void *owner;              /* 0x0C (0x24) */
    void *target;             /* 0x10 (0x28) */
    f32 unk14;                /* 0x14 (0x2C) */
    f32 unk18;                /* 0x18 (0x30) */
    f32 unk1C;                /* 0x1C (0x34) */
    s32 unk20;                /* 0x20 (0x38) */
    struct nuhspecial_s *spec;/* 0x24 (0x3C) */
    s32 unk28;                /* 0x28 (0x40) */
    s32 unk2C;                /* 0x2C (0x44) */
    s32 unk30;                /* 0x30 (0x48) */
    s32 unk34;                /* 0x34 (0x4C) */
    void *cb1;                /* 0x38 (0x50) */
    s32 unk3C;                /* 0x3C (0x54) */
    s32 unk40;                /* 0x40 (0x58) */
    void *cbCollide;          /* 0x44 (0x5C) */
    void *cbKill;             /* 0x48 (0x60) */
    u8 pad4C[0x58 - 0x4C];
    void *cb2;                /* 0x58 (0x70) */
    u8 pad5C[0x8C - 0x5C];
    f32 dt;                   /* 0x8C (0xA4) */
    u8 pad90[0xA4 - 0x90];
};

struct f72b8_sub20_s {
    u8 pad0[0xCC];
    s8 unkCC;
    s8 unkCD;
};

struct f72b8_sub64_s {
    u8 pad0[0x20];
    struct f72b8_sub20_s *unk20;
};

struct f72b8_sub60_s {
    u8 pad0[0x14];
    void *ptrs[1];
};

struct f72b8_obj_s;

struct f72b8_eec_s {
    u8 pad0[0x194];
    struct f72b8_mtx_s locMtx[16];
    u8 pad594[0x654 - 0x594];
    struct f72b8_obj_s *unk654;
    u8 pad658[0x714 - 0x658];
    f32 unk714;
    u8 pad718[0x7DB - 0x718];
    u8 unk7DB;
    u8 pad7DC[3];
    s8 unk7DF;
};

struct f72b8_obj_s {
    u8 pad0[0x60];
    struct f72b8_sub60_s *unk60;
    struct f72b8_sub64_s *unk64;
    u8 pad68[0x90 - 0x68];
    struct nuvec_s unk90;
    u8 pad9C[0x285 - 0x9C];
    u8 unk285;
    u8 pad286[0x28F - 0x286];
    u8 unk28F;
    u8 unk290;
    u8 pad291[0xEEC - 0x291];
    struct f72b8_eec_s *eec;
};

extern f32 lbl_804097FC;
extern f32 lbl_804097E0;
extern struct f72b8_part_init_s lbl_801BB478;
extern s32 lbl_80408888;
extern u8 *lbl_8040AEFC;
f32 NuVecDist(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
f32 NuFdiv(f32, f32);
void ForceLightning_Move(void);
void ForceLightning_Draw(void);
void PartCollide(void);
u8 *AddPart2(struct f72b8_part_init_s *);

static inline void GetLocatorPos_F72B8(struct f72b8_obj_s *o, struct nuvec_s *out) {
    *out = o->unk90;
    if (o->unk290 != 0) {
        struct f72b8_sub20_s *sub20 = o->unk64->unk20;
        s32 loc[2];
        loc[0] = sub20->unkCC;
        if (loc[0] != -1 && o->unk60->ptrs[loc[0]] != NULL) {
            loc[1] = sub20->unkCD;
            if (loc[1] != -1 && o->unk60->ptrs[loc[1]] != NULL) {
                NuVecAdd((f32 *)out, (f32 *)&o->eec->locMtx[loc[0]].pos, (f32 *)&o->eec->locMtx[loc[1]].pos);
                NuVecScale(out, out, 0.5f);
            } else {
                *out = *(struct nuvec_s *)((u8 *)o->eec + 0x1C4 + (loc[0] << 6));
            }
        }
    }
}

void ForceLightningCode(u8 *arg0, s32 arg1, s32 arg2) {
    struct f72b8_obj_s *o = (struct f72b8_obj_s *)arg0;
    s8 mode = o->eec->unk7DF;

    if (mode == 0x27) {
        o->eec->unk714 += lbl_80408E9C;
        switch (o->eec->unk7DB) {
        case 1:
            if (o->eec->unk714 >= lbl_804097FC) {
                struct nuhspecial_s spec;
                struct f72b8_part_init_s partInit;
                struct nuvec_s pos1;
                struct nuvec_s pos2;
                struct nuvec_s dir;
                struct f72b8_mtx_s mtx;
                u8 *part;

                NuSpecialFind(*(struct nugscn_s **)(lbl_80409410 + 0x1C0), &spec, "target_a2", 1);
                GetLocatorPos_F72B8(o, &pos1);
                GetLocatorPos_F72B8(o->eec->unk654, &pos2);
                {
                    f32 dist = NuVecDist(&pos2, &pos1, &dir);
                    NuVecScale(&dir, &dir, NuFdiv(lbl_804097E0, dist));
                }
                fn_8000DC80(&mtx, (f32 *)&pos1);

                partInit = lbl_801BB478;
                partInit.mtx = &mtx;
                partInit.dir = &dir;
                partInit.unk14 = 0.15f;
                partInit.unk18 = 0.15f;
                partInit.unk1C = 0.0f;
                if (NuSpecialExists(&spec) != 0) {
                    partInit.unk28 = 0;
                    partInit.spec = &spec;
                }
                partInit.owner = o;
                partInit.unk30 = 0x29B;
                partInit.target = o->eec->unk654;
                partInit.cb1 = (void *)ForceLightning_Move;
                partInit.cb2 = (void *)ForceLightning_Draw;
                partInit.cbCollide = (void *)PartCollide;
                partInit.cbKill = (void *)PartKill;
                partInit.dt = lbl_80408E9C;

                part = AddPart2(&partInit);
                if (part != NULL) {
                    part[0x1EA] = 8;
                    o->eec->unk7DB = 2;
                } else {
                    o->eec->unk7DF = -1;
                    o->eec->unk654 = NULL;
                }
            }
            break;
        case 2: {
            struct f72b8_obj_s *target = o->eec->unk654;
            s32 i;
            if (target == NULL || target->unk28F != 0) {
                i = lbl_80408888;
            } else {
                for (i = 0; i < lbl_80408888; i++) {
                    if (*(s32 *)(lbl_8040AEFC + i * 0x1F4 + 0x128) < 0 &&
                        *(s8 *)(lbl_8040AEFC + i * 0x1F4 + 0x1EA) != -1 &&
                        (lbl_8040AEFC[i * 0x1F4 + 0x1EA] & 8)) {
                        break;
                    }
                }
            }
            if (i >= lbl_80408888) {
                o->eec->unk7DF = -1;
                o->eec->unk654 = NULL;
            }
            break;
        }
        }
    } else if (o->eec->unk654 != NULL && o->unk285 != 0) {
        if (mode == -1 || (lbl_80409740[mode] & 4) || mode == 7 || mode == 8) {
            o->eec->unk7DF = 0x27;
            o->eec->unk714 = 0.0f;
            o->eec->unk7DB = 1;
        }
    }
}

s32 ForcedBackCode(void *arg0) {
    u8 *p = arg0;
    f32 d;
    s32 ok;
    f32 r;

    if (lbl_8040973C != 0) {
        d = fn_8000CD08(p + 0x90, (u8 *)lbl_8040973C + 0x90, NULL);
    } else {
        d = 1000000.0f;
    }
    if (*(u8 *)(*(u8 **)(p + 0xEEC) + 0x7DF) == 0x28) {
        if (*(f32 *)(*(u8 **)(p + 0xEEC) + 0x714) > 0.0f) {
            *(f32 *)(*(u8 **)(p + 0xEEC) + 0x714) -= lbl_80408E9C;
            if (*(f32 *)(*(u8 **)(p + 0xEEC) + 0x714) < 0.0f) {
                *(f32 *)(*(u8 **)(p + 0xEEC) + 0x714) = 0.0f;
            }
        }
        if (lbl_8040973C != 0) {
            r = lbl_8040A720 + 0.2f;
            ok = 0;
            if (d > r * r) {
                ok = 1;
            }
        } else {
            ok = 1;
        }
        if (ok && *(f32 *)(*(u8 **)(p + 0xEEC) + 0x714) <= 0.0f) {
            *(s8 *)(*(u8 **)(p + 0xEEC) + 0x7DF) = -1;
            *(f32 *)(*(u8 **)(p + 0xEEC) + 0x6E8) = 0.0f;
        }
    } else if (lbl_8040973C != 0 && (s32)p != lbl_8040973C) {
        r = lbl_8040A720 - 0.2f;
        if (d < r * r) {
        ClearPlayerContext(p);
        ResetPlayerContexts(*(void **)(p + 0xEEC));
        *(u8 *)(*(u8 **)(p + 0xEEC) + 0x7DF) = 0x28;
        *(f32 *)(*(u8 **)(p + 0xEEC) + 0x714) = 0.5f;
        }
    }
}

void DrawForceGlowSprite(f32 *origin, s32 index, f32 radius, f32 opacity)
{
    s32 matrix[16];
    u8 *entryFlags;
    f32 offset[3];
    f32 scale[3];
    f32 position[3];
    f32 *offsetPtr;
    f32 *scalePtr;
    f32 length;
    f32 reduction;
    f32 angleScale;
    f32 angle;
    f32 halfGap;

    NuVecSub(offset, origin, lbl_8040AF5C + 0x30);

    length = NuFsqrt(offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2]);
    NuVecNorm(offset, offset);
    halfGap = lbl_801A9438[0];
    if (radius < length - halfGap) {
        reduction = radius;
    } else if (length < halfGap) {
        reduction = lbl_801A943C[0];
    } else {
        reduction = length - halfGap;
    }
    offsetPtr = offset;
    NuVecScale(offsetPtr, offsetPtr, reduction);
    NuVecSub(&position, origin, offsetPtr);
    if (reduction == lbl_801A943C[0]) {
        scale[2] = radius;
        scale[1] = radius;
        scale[0] = radius;
    } else {
        f32 adjusted = radius * (length - reduction) / length;
        scale[2] = adjusted;
        scale[1] = adjusted;
        scale[0] = adjusted;
    }
    scalePtr = scale;
    fn_8000DCE0(matrix, scalePtr);
    angle = NuFmod(NuRndrHackWaterLevel[0], lbl_801A9440[0]);
    angleScale = lbl_801A9444[0];
    fn_8000E540(matrix, (s32)-((angle / lbl_801A9440[0]) * angleScale));
    fn_8000EFE0(matrix, matrix, lbl_803E0158);
    NuMtxTranslate(matrix, (s32 *)position);
    fn_800272A0((s32 *)(lbl_80409410 + (index * 16 + 0x76C)), matrix, opacity);

    index++;
    entryFlags = lbl_80409410 + 0x774;
    if (*(s32 *)(entryFlags + (index << 4)) != 0) {
        fn_8000DCE0(matrix, scalePtr);
        angle = NuFmod(NuRndrHackWaterLevel[0], lbl_801A9448[0]);
        fn_8000E540(matrix, (s32)((angle / lbl_801A9448[0]) * angleScale));
        fn_8000EFE0(matrix, matrix, lbl_803E0158);
        NuMtxTranslate(matrix, (s32 *)position);
        fn_800272A0((s32 *)(lbl_80409410 + (index * 16 + 0x76C)), matrix, opacity);
    }
}

s32 MoveAnim_Manage(void *arg0, s32 arg1, s32 arg2)
{
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f13;
  f32 temp_f13_2;
  s32 var_r6;
  void *temp_r11;
  void *temp_r11_2;
  void *temp_r7;
  void *temp_r8;
  void *temp_r9;
  var_r6 = 0;
  if (((s16) (*((s16 *) (((s8 *) arg0) + 0x1074)))) == 0x4A)
  {
    var_r6 = (*((u8 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0xEEC)))) + 0x7B4))) == 0;
  }
  temp_r7 = *((void **) (((s8 *) arg0) + 0xEEC));
  temp_r8 = *((void **) (((s8 *) arg0) + 0x64));
  if (arg1 != 0)
  {
    temp_r11 = *((void **) (((s8 *) temp_r8) + 0x20));
    temp_f13 = *((f32 *) (((s8 *) (*((void **) (((s8 *) temp_r7) + 0x61C)))) + 0x28));
    temp_f0 = ((*((f32 *) (((s8 *) temp_r11) + 0x10))) + (*((f32 *) (((s8 *) temp_r11) + 0x14)))) * lbl_801A9478[0];
    if (temp_f13 <= temp_f0)
    {
      if ((var_r6 != 0) && (((s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x60)))) + 0xC)))) + 0x144)))) != 0))
      {
        *((s16 *) (((s8 *) arg0) + 0x4E)) = 0x51;
        return;
      }
      if (((arg2 != 0) && ((*((f32 *) (((s8 *) temp_r7) + 0x6BC))) == lbl_801A947C[0])) && (((s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x60)))) + 0xC)))) + 0x114)))) != 0))
      {
        *((s16 *) (((s8 *) arg0) + 0x4E)) = 0x45;
        return;
      }
      *((s16 *) (((s8 *) arg0) + 0x4E)) = 5;
      return;
    }
  }
  temp_r9 = *((void **) (((s8 *) temp_r8) + 0x20));
  temp_f13_2 = *((f32 *) (((s8 *) (*((void **) (((s8 *) temp_r7) + 0x61C)))) + 0x28));
  temp_f0_2 = ((*((f32 *) (((s8 *) temp_r9) + 0x14))) + (*((f32 *) (((s8 *) temp_r9) + 0x18)))) * lbl_801A9478[0];
  if (temp_f13_2 <= temp_f0_2)
  {
    ;
    if ((var_r6 != 0) && (((s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x60)))) + 0xC)))) + 0x148)))) != 0))
    {
      *((s16 *) (((s8 *) arg0) + 0x4E)) = 0x52;
      return;
    }
    if (((arg2 != 0) && ((*((f32 *) (((s8 *) temp_r7) + 0x6BC))) == lbl_801A947C[0])) && (((s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x60)))) + 0xC)))) + 0x118)))) != 0))
    {
      *((s16 *) (((s8 *) arg0) + 0x4E)) = 0x46;
      return;
    }
    if ((((s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x60)))) + 0xC)))) + 0x17C)))) != 0) && ((*((s32 *) (((s8 *) arg0) + 0xF28))) & 0x2000))
    {
      *((s16 *) (((s8 *) arg0) + 0x4E)) = 0x5F;
      return;
    }
    *((s16 *) (((s8 *) arg0) + 0x4E)) = 0;
    return;
  }
  if ((var_r6 != 0) && (((s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x60)))) + 0xC)))) + 0x14C)))) != 0))
  {
    *((s16 *) (((s8 *) arg0) + 0x4E)) = 0x53;
    return;
  }
  if (((arg2 != 0) && ((*((f32 *) (((s8 *) temp_r7) + 0x6BC))) == lbl_801A947C[0])) && (((s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x60)))) + 0xC)))) + 0x68)))) != 0))
  {
    *((s16 *) (((s8 *) arg0) + 0x4E)) = 0x1A;
    return;
  }
  *((s16 *) (((s8 *) arg0) + 0x4E)) = 4;
}

/* Retail .rodata 0x801A9438..0x801A944C (stripped/unmatched pool). */
static const u32 unk_801A9438[5] = {
    0x3E4CCCCD, 0, 0x41A00000, 0x47800000, 0x4186374C,
};

extern f32 lbl_80409800;
extern f32 lbl_80409804;
extern f32 lbl_80409808;
void NuSpecialGetBounds(void *, struct nuvec_s *, struct nuvec_s *);
void NuVecMtxRotate(struct nuvec_s *, struct nuvec_s *, void *);

struct f7b44_item_s {
    s32 unk00;
    u8 pad04[0x0C];
};

struct f7b44_world_s {
    u8 pad000[0x598];
    struct f7b44_group_s *groups;
    u8 pad59C[0x774 - 0x59C];
    struct f7b44_item_s items[32];
};

struct f7b44_obj_info_s {
    u8 pad00[0x04];
    s32 type;
    s32 groupIdx;
    u8 pad0C[0x08];
    u32 flags14;
    u8 pad18[0x1C];
    u32 flags34;
};

struct f7b44_obj_s {
    u8 pad00[0x04];
    u8 animData[0x48];
    struct f7b44_obj_info_s *info;
};

struct f7b44_group_s {
    struct f7b44_obj_s *objs[0x80];
    s32 count;
    u8 pad204[0x0C];
};

struct f7b44_eec_s {
    u8 pad000[0x604];
    struct nuvec_s unk604;
    u8 pad610[0x90];
    void *unk6A0;
    void *unk6A4;
    u8 pad6A8[0x98];
    f32 unk740;
    f32 unk744;
    f32 unk748;
    f32 unk74C;
    u8 pad750[0x38];
    f32 unk788;
    u8 pad78C[0x1C];
    s16 unk7A8;
    u8 pad7AA[0x08];
    u8 unk7B2;
    u8 unk7B3;
    u8 pad7B4[0x2B];
    u8 unk7DF;
};

struct f7b44_actor_s {
    u8 pad000[0x08];
    u8 anim8[0x204];
    u32 flags20C;
    u8 pad210[0x7F];
    u8 unk28F;
    u8 pad290[0xC5C];
    struct f7b44_eec_s *eec;
};

static inline void f7b44_reset(struct f7b44_eec_s *eec) {
    eec->unk740 = 0.0f;
    eec->unk744 = 0.0f;
    eec->unk788 = 0.0f;
    eec->unk6A0 = NULL;
    eec->unk6A4 = NULL;
    eec->unk748 = 0.2f;
}

void ForceGlowCode(u8 *arg0, s32 arg1) {
    struct f7b44_actor_s *actor = (struct f7b44_actor_s *)arg0;
    struct nuvec_s center;
    struct nuvec_s bmin;
    struct nuvec_s bmax;
    struct nuvec_s gmin;
    struct nuvec_s gmax;
    struct nuvec_s avg;
    struct nuvec_s tmin;
    struct nuvec_s tmax;
    struct nuvec_s mins[128];
    struct nuvec_s maxs[128];
    struct nuvec_s pos[128];
    s32 skip[128];
    s32 isGroup = 0;
    f32 target;
    f32 prev;
    struct nuvec_s *basePos;
    void *mtx;
    struct f7b44_obj_s *obj;

    memset(&avg, 0, sizeof(avg));
    if (actor->unk28F != 0 || lbl_80408F00 != -0.1f) {
        f7b44_reset(actor->eec);
        return;
    }

    if (actor->eec->unk748 > 0.0f) {
        actor->eec->unk748 -= lbl_80408E9C;
        return;
    }

    if (actor->eec->unk740 == 0.0f) {
        actor->eec->unk6A0 = actor->eec->unk6A4;
        actor->eec->unk7B2 = actor->eec->unk7B3;
    }

    if (actor->eec->unk6A0 != NULL && actor->eec->unk6A0 == actor->eec->unk6A4) {
        if ((actor->flags20C & 0x01000000) == 0 && actor->eec->unk7B2 == 0 && actor->eec->unk7DF != 9 &&
            AnimPlaying((struct socksys_b_s *)(arg0 + 8), 0xD, 1, 1) == NULL &&
            AnimPlaying((struct socksys_b_s *)(arg0 + 8), 0x2B, 1, 1) == NULL) {
            target = 0.0f;
        } else {
            target = lbl_80409808;
        }
    } else {
        if (actor->eec->unk740 == lbl_80409808 && actor->eec->unk788 > 0.0f) {
            target = lbl_80409808;
            actor->eec->unk788 -= lbl_80408E9C;
        } else {
            target = 0.0f;
        }
    }

    prev = actor->eec->unk740;
    if (prev == actor->eec->unk744) {
        actor->eec->unk744 = target;
    } else {
        if (actor->eec->unk744 < prev) {
            actor->eec->unk740 = prev - lbl_80408E9C * 0.5f;
            if (actor->eec->unk740 < 0.0f) {
                actor->eec->unk740 = 0.0f;
            }
        } else {
            actor->eec->unk740 = prev + lbl_80408E9C;
            if (actor->eec->unk740 > actor->eec->unk744) {
                actor->eec->unk740 = actor->eec->unk744;
            }
        }
        if (actor->eec->unk740 == lbl_80409808 && prev != lbl_80409808) {
            actor->eec->unk788 = lbl_80409804;
        }
    }

    if (actor->eec->unk740 > 0.0f && actor->eec->unk6A0 == NULL) {
        f7b44_reset(actor->eec);
    }

    if (actor->eec->unk740 > 0.0f) {
        actor->eec->unk74C = 0.0f;
        if (arg1 != -1 && ((struct f7b44_world_s *)lbl_80409410)->items[arg1].unk00 != 0) {
            f32 dx, dy, dz;
            f32 size;
            obj = NULL;

            switch (actor->eec->unk7B2) {
            default:
                obj = (struct f7b44_obj_s *)actor->eec->unk6A0;
                mtx = NuSpecialGetDrawMtx(&obj->animData);
                NuSpecialGetBounds(&obj->animData, &bmin, &bmax);
                basePos = (struct nuvec_s *)((u8 *)mtx + 0x30);
                break;
            case 1:
                {
                    u8 *p = (u8 *)actor->eec->unk6A0;
                    NuVecSub(&bmin, p + 0x188, p + 0x90);
                    NuVecSub(&bmax, p + 0x194, p + 0x90);
                    basePos = (struct nuvec_s *)(p + 0x90);
                    mtx = NULL;
                }
                break;
            case 2:
                {
                    u8 *p = (u8 *)actor->eec->unk6A0;
                    NuVecSub(&bmin, p + 0x8C, p + 0x30);
                    NuVecSub(&bmax, p + 0x98, p + 0x30);
                    basePos = (struct nuvec_s *)(p + 0x30);
                    mtx = NULL;
                }
                break;
            }

            if (obj != NULL && obj->info->type == 8) {
                s32 i;
                s32 validCount = 0;
                s32 count;
                struct f7b44_obj_s *sub;

                memset(skip, 0, sizeof(skip));
                count = ((struct f7b44_group_s *)(*(u8 **)(lbl_80409410 + 0x598)))[obj->info->groupIdx].count;
                for (i = 0; i < count; i++) {
                    sub = ((struct f7b44_group_s *)(*(u8 **)(lbl_80409410 + 0x598)))[obj->info->groupIdx].objs[i];
                    if ((sub->info->flags34 & 0x90000000) != 0 && (sub->info->flags14 & 0x400000) == 0) {
                        u8 *subMtx = (u8 *)NuSpecialGetDrawMtx(&sub->animData);
                        pos[i] = *(struct nuvec_s *)(subMtx + 0x30);
                        avg.x += pos[i].x;
                        avg.y += pos[i].y;
                        avg.z += pos[i].z;
                        if (sub->info->flags14 & 0x20000) {
                            isGroup = 1;
                        }
                        skip[i] = 0;
                        validCount++;
                    } else {
                        skip[i] = 1;
                    }
                }

                if (isGroup != 0) {
                    f32 fcnt = (f32)validCount;
                    basePos = &avg;
                    avg.x /= fcnt;
                    avg.y /= fcnt;
                    avg.z /= fcnt;

                    for (i = 0; i < count; i++) {
                        if (skip[i] == 0) {
                            pos[i].x -= avg.x;
                            pos[i].y -= avg.y;
                            pos[i].z -= avg.z;
                        }
                    }

                    for (i = 0; i < count; i++) {
                        sub = ((struct f7b44_group_s *)(*(u8 **)(lbl_80409410 + 0x598)))[obj->info->groupIdx].objs[i];
                        if (skip[i] == 0) {
                            NuSpecialGetBounds(&sub->animData, &bmin, &bmax);
                            mins[i] = bmin;
                            maxs[i] = bmax;
                        }
                    }

                    gmin.x = 10000.0f;
                    gmin.y = 10000.0f;
                    gmin.z = 10000.0f;
                    gmax.x = -10000.0f;
                    gmax.y = -10000.0f;
                    gmax.z = -10000.0f;

                    for (i = 0; i < count; i++) {
                        if (skip[i] == 0) {
                            tmin.x = pos[i].x + mins[i].x;
                            tmin.y = pos[i].y + mins[i].y;
                            tmin.z = pos[i].z + mins[i].z;
                            tmax.x = pos[i].x + maxs[i].x;
                            tmax.y = pos[i].y + maxs[i].y;
                            tmax.z = pos[i].z + maxs[i].z;

                            if (tmin.x < gmin.x) {
                                gmin.x = tmin.x;
                            }
                            if (tmin.y < gmin.y) {
                                gmin.y = tmin.y;
                            }
                            if (tmin.z < gmin.z) {
                                gmin.z = tmin.z;
                            }
                            if (tmax.x > gmax.x) {
                                gmax.x = tmax.x;
                            }
                            if (tmax.y > gmax.y) {
                                gmax.y = tmax.y;
                            }
                            if (tmax.z > gmax.z) {
                                gmax.z = tmax.z;
                            }
                        }
                    }

                    bmin = gmin;
                    bmax = gmax;
                }
            }

            dx = bmax.x - bmin.x;
            dy = bmax.y - bmin.y;
            dz = bmax.z - bmin.z;
            center.x = bmin.x + dx * 0.5f;
            center.y = bmin.y + dy * 0.5f;
            center.z = bmin.z + dz * 0.5f;

            if (mtx != NULL && isGroup == 0) {
                NuVecMtxRotate(&center, &center, mtx);
            }
            NuVecAdd((f32 *)&center, (f32 *)&center, (f32 *)basePos);

            if (dx > dy) {
                f32 t = dx;
                dx = dy;
                dy = t;
            }
            if (dy > dz) {
                f32 t = dy;
                dy = dz;
                dz = t;
            }
            if (dx > dy) {
                f32 t = dx;
                dx = dy;
                dy = t;
            }

            if (dz > dy * 3.0f) {
                size = (dx + dy + dz) / 3.0f;
            } else {
                size = dz;
            }
            size *= lbl_80409800;
            if (size > 1.0f) {
                size = 1.0f;
            }

            actor->eec->unk74C = size;
            actor->eec->unk7A8 = arg1;
            actor->eec->unk604 = center;
        }
    }
}

/* Retail .rodata 0x801A9478..0x801A9480 (stripped/unmatched pool). */
static const u32 unk_801A9478[2] __attribute__((section(".rodata"))) = {
    0x3F000000, 0x3F800000,
};

s32 MoveAnim_Check(void *arg0) {
    u16 t;
    void *e;
    void *e2;

    if (fn_80094F98() != 1) {
        if (!(*(s16 *)((s8 *)arg0 + 0x4E) == 5 || *(s16 *)((s8 *)arg0 + 0x4E) == 0x45 ||
              *(s16 *)((s8 *)arg0 + 0x4E) == 0 || *(s16 *)((s8 *)arg0 + 0x4E) == 0x46 ||
              *(s16 *)((s8 *)arg0 + 0x4E) == 4 || *(s16 *)((s8 *)arg0 + 0x4E) == 0x1A)) {
            *(f32 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x6C4) =
                *(f32 *)((s8 *)*(void **)((s8 *)*(void **)((s8 *)arg0 + 0x64) + 0x20) + 0x50);
        }
        if ((*(s16 *)((s8 *)arg0 + 0x4E) == 5 || *(s16 *)((s8 *)arg0 + 0x4E) == 0x45 ||
             *(s16 *)((s8 *)arg0 + 0x4E) == 0 || *(s16 *)((s8 *)arg0 + 0x4E) == 0x46 ||
             *(s16 *)((s8 *)arg0 + 0x4E) == 4 || *(s16 *)((s8 *)arg0 + 0x4E) == 0x1A ||
             *(s16 *)((s8 *)arg0 + 0x4E) == 1 || *(s16 *)((s8 *)arg0 + 0x4E) == 0x1C) &&
            (*(s16 *)((s8 *)arg0 + 0x4C) == 5 || *(s16 *)((s8 *)arg0 + 0x4C) == 0x45 ||
             *(s16 *)((s8 *)arg0 + 0x4C) == 0 || *(s16 *)((s8 *)arg0 + 0x4C) == 0x46 ||
             *(s16 *)((s8 *)arg0 + 0x4C) == 4 || *(s16 *)((s8 *)arg0 + 0x4C) == 0x1A)) {
            e = *(void **)((s8 *)arg0 + 0xEEC);
            if (*(s16 *)((s8 *)e + 0x79E) != -1) {
                *(f32 *)((s8 *)e + 0x72C) = *(f32 *)((s8 *)e + 0x72C) - lbl_80408E9C;
                e2 = *(void **)((s8 *)arg0 + 0xEEC);
                if (*(f32 *)((s8 *)e2 + 0x72C) <= 0.0f) {
                    *(s16 *)((s8 *)e2 + 0x79E) = -1;
                } else {
                    *(s16 *)((s8 *)arg0 + 0x4E) = *(s16 *)((s8 *)e2 + 0x79E);
                }
            } else {
                *(f32 *)((s8 *)e + 0x72C) = 0.1f;
                t = *(s16 *)((s8 *)arg0 + 0x4C);
                if (((s16)t == 4 || (s16)t == 0x1A) && *(s16 *)((s8 *)arg0 + 0x4E) != 4 && (s16)t != 0x1A) {
                    *(s16 *)((s8 *)arg0 + 0x4E) = t;
                    *(s16 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x79E) = t;
                }
            }
        } else {
            *(s16 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x79E) = -1;
            *(f32 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x72C) = 0.1f;
        }
    }
}

/* Retail .rodata 0x801A9488..0x801A953C (stripped/unmatched pool). */
static const u32 unk_801A9488[45] = {
    0x446F675F, 0x4A656469, 0x53744669, 0x67687465, 0x7247756E, 0, 0x3FC00000, 0x47800000,
    0x43B40000, 0x46AFC800, 0x3F000000, 0x3F800000, 0x43300000, 0x80000000, 0x477FFF00, 0x37800080,
    0, 0x41000000, 0x43300000, 0x80000000, 0x3F800000, 0, 0x3F000000, 0x40800000,
    0x40A00000, 0x3E4CCCCD, 0, 0x3F800000, 0x3DCCCCCD, 0x42C80000, 0x43300000, 0x80000000,
    0x37800080, 0, 0x3F800000, 0, 0x43300000, 0x80000000, 0x37800080, 0x3E99999A,
    0x3F333333, 0x3E4CCCCD, 0x52325A61, 0x70000000, 0x58000000,
};

void ZapCode(u8 *actor, s32 pressed)
{
    f32 position[3];
    f32 delta[3];
    f32 *frame;
    u8 *origin;
    u8 *effect;
    f32 frameValue;
    f32 timer;
    f32 trigger;
    f32 x;
    f32 z;
    f32 distance;
    f32 nearest;
    s32 index;
    u16 id;
    u16 angle;
    u8 action;
    u8 joint;
    u8 candidateAction;
    u8 *state;
    u8 *effectState;
    u8 *timerState;
    u8 *target;
    u8 *updatedState;
    u8 *animations;
    u8 *candidate;

    state = *(u8 **)(actor + 0xEEC);
    action = *(u8 *)(state + 0x7DF);
    if ((s8)action == 0x1A) {
        frame = (f32 *)AnimPlaying((struct socksys_b_s *)(actor + 8), 0x19, 1, 0);
        if (frame != NULL) {
            if (*(u8 *)(*(u8 **)(actor + 0xEEC) + 0x7D2) == 0) {
                trigger = AnimListFrame(*(struct socksys_list_s **)(actor + 0x60), 0x19, 0);

                if (!(trigger >= 1.0f) || (frameValue = *frame, frameValue >= trigger)) {
                    *(u8 *)(*(u8 **)(actor + 0xEEC) + 0x7D2) = 1;
                }

                effectState = *(u8 **)(actor + 0xEEC);
                if (*(u8 *)(effectState + 0x7D2) != 0) {
                    target = *(u8 **)(effectState + 0x678);
                    joint = *(u8 *)(*(u8 **)(*(u8 **)(actor + 0x64) + 0x20) + 0xCC);

                    if ((s8)joint != -1 && *(u8 *)(actor + 0x28C) != 0) {
                        origin = actor + 0x90;
                        effect = (u8 *)(((s8)joint * 64) + (s32)effectState) + 0x1C4;
                    } else {
                        origin = actor + 0x90;
                        effect = origin;
                    }

                    AddGameDebris(*(s32 *)((u8 *)lbl_80409410 + 0x1B8), 2, (s32)effect);
                    NewBuzz(**(s32 **)(*(u8 **)(actor + 0xEEC) + 0x61C), 0.1f);
                    fn_8006DCD4(lbl_801A9530, origin);

                    if (target != NULL) {
                        angle = fn_8000ABDC(*(f32 *)(actor + 0x90) - *(f32 *)(target + 0x90),
                                               *(f32 *)(actor + 0x98) - *(f32 *)(target + 0x98));
                        x = NuSinApprox(angle) * *(f32 *)(target + 0xBC) + *(f32 *)(target + 0x90);
                        position[0] = x;
                        position[1] = *(f32 *)(target + 0x94);
                        z = NuCosApprox(angle) * *(f32 *)(target + 0xBC) + *(f32 *)(target + 0x98);
                        position[2] = z;
                        AddGameDebris(*(s32 *)((u8 *)lbl_80409410 + 0x1B8), 2, (s32)position);
                        AddGameMessage(lbl_801A9538, (s32)position, 0, 0xFF, 0xFF, 0xFF, 0x87, 0.25f, 0.0f, 0.0f);
                        DeactivatePlayer(*(u8 **)(*(u8 **)(actor + 0xEEC) + 0x678), 8.0f);
                    }
                }
            }

            timerState = *(u8 **)(actor + 0xEEC);

            *(f32 *)(timerState + 0x714) -= lbl_80408E9C;
            updatedState = *(u8 **)(actor + 0xEEC);
            timer = *(f32 *)(updatedState + 0x714);
            if (timer <= 0.0f) {
                *(s8 *)(updatedState + 0x7DF) = -1;
            }
        }
    } else if (pressed != 0 && *(u8 *)(actor + 0x285) != 0 && (s8)action == -1 &&
               *(s32 *)(*(u8 **)(*(u8 **)(actor + 0x60) + 0xC) + 0x64) != 0) {
        *(u8 **)(state + 0x678) = NULL;
        nearest = 0.36f;
        index = 0;
        NuVecRotateY(position, lbl_801D5988, *(u16 *)(actor + 0x1068));
        candidate = lbl_80409430;

        if (index < lbl_8040B058) {
            do {
                if (candidate != actor && (*(s32 *)(candidate + 0x20C) & 0x80000) &&
                    *(u8 *)(candidate + 0x28F) == 0 && (*(s32 *)(*(u8 **)(candidate + 0x64) + 4) & 0x10) &&
                    ((id = *(u16 *)(candidate + 0x1074)) == 0x5E ||
                     *(s32 *)(*(u8 **)(*(u8 **)(candidate + 0x60) + 0xC) + 0x11C) != 0) &&
                    ((u32)(id - 0x1D) > 1 ||
                     ((animations = *(u8 **)(*(u8 **)(candidate + 0x60) + 0xC)),
                      *(s32 *)(animations + 0x120) != 0 && *(s32 *)(animations + 0x124) != 0 &&
                      *(s32 *)(animations + 0x128) != 0))) {
                    candidateAction = *(u8 *)(*(u8 **)(candidate + 0xEEC) + 0x7DF);
                    if ((s8)candidateAction != 0x19 && (s8)candidateAction != 0x1B) {
                        distance = fn_8000CD08(candidate + 0x90, actor + 0x90, delta);
                        if (distance < nearest && delta[0] * position[0] + delta[2] * position[2] > 0.0f) {
                            nearest = distance;
                            *(u8 **)(*(u8 **)(actor + 0xEEC) + 0x678) = candidate;
                        }
                    }
                }

                index += 1;
                candidate += 0x1098;
            } while (index < lbl_8040B058);
        }

        *(u8 *)(*(u8 **)(actor + 0xEEC) + 0x7DF) = 0x1A;
        *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x714) =
            AnimDuration(*(s16 *)(actor + 0x1074), 0x19, 0.0f, 0.0f, 1);
        *(u8 *)(*(u8 **)(actor + 0xEEC) + 0x7D2) = 0;
    }
}

void RocketCode(u8 *actor, s32 enabled)
{
    u8 *state = ZIP_P(actor);
    u8 mode = state[0x7DF];
    u8 *nextState;

    if ((s8)mode == 0x18) {
        f32 *actionFrame = (f32 *)AnimPlaying((struct socksys_b_s *)(actor + 8),
                                                    *(s16 *)(state + 0x79C), 1, 0);
        if (actionFrame != NULL) {
            u8 *actionState = ZIP_P(actor);
            u8 *timerState;
            if (actionState[0x7BA] == 0) {
                f32 triggerFrame = AnimListFrame(*(struct socksys_list_s **)(actor + 0x60),
                                              *(s16 *)(actionState + 0x79C), 0);
                if (triggerFrame >= 1.0f && *actionFrame >= triggerFrame) {
                    u8 *flagState;
                    ZIP_P(actor)[0x7BA] = 1;
                    flagState = ZIP_P(actor);
                    *(s32 *)(flagState + 0x7B0) |= 0x08000000;
                    fn_8006DCD4("JgRocket", actor + 0x90);
                }
            }
            timerState = ZIP_P(actor);
            *(f32 *)(timerState + 0x714) = *(f32 *)(timerState + 0x714) - lbl_80408E9C;
            nextState = ZIP_P(actor);
            if (*(f32 *)(nextState + 0x714) <= 0.0f) {
                *(s8 *)(nextState + 0x7DF) = -1;
            }
        }
    } else if (enabled != 0 && (s8)mode == -1 && (s8)actor[0x284] == -1) {
        s16 action = 0x5C;
        u8 *actionState;

        if (actor[0x285] != 0) {
            action = 3;
        }
        *(s16 *)(state + 0x79C) = action;
        actionState = ZIP_P(actor);
        *(f32 *)(ZIP_P(actor) + 0x714) = AnimDuration(*(s16 *)(actor + 0x1074),
                                                      *(s16 *)(actionState + 0x79C),
                                                      0.0f, 0.0f, 1);
        ZIP_P(actor)[0x7BA] = 0;
        nextState = ZIP_P(actor);
        if (*(f32 *)(nextState + 0x714) > 0.0f) {
            *(s8 *)(nextState + 0x7DF) = 0x18;
        }
    }
}

void InterfaceCode(u8 *actor, s32 enabled, s32 lockType)
{
    u8 *initialState = ZIP_P(actor);
    f32 zero = lbl_801A9598[0];
    f32 cooldown = *(f32 *)(initialState + 0x758);
    u8 *state;
    u8 mode;

    if (cooldown > zero) {
        *(f32 *)(initialState + 0x758) = cooldown - lbl_80408E9C;
    }

    state = ZIP_P(actor);
    mode = state[0x7DF];
    if ((s8)mode == 0xC) {
        s16 action = *(s16 *)(state + 0x7A6);
        if (((s32 *)*(u8 **)(*(u8 **)(actor + 0x60) + 0xC))[action] == 0 ||
            AnimPlaying((struct socksys_b_s *)(actor + 8), action, 1, 0) != 0) {
            u8 *timerState = ZIP_P(actor);
            u8 *lockState;
            f32 timer;

            *(f32 *)(timerState + 0x714) = *(f32 *)(timerState + 0x714) - lbl_80408E9C;
            lockState = ZIP_P(actor);
            timer = *(f32 *)(lockState + 0x714);
            if (timer <= zero) {
                u8 *lock = *(u8 **)(lockState + 0x68C);
                if (lock != NULL) {
                    if (lock[0x22] == 1) {
                        s32 flags = *(s32 *)(lock + 0x18);
                        if (flags & 8) {
                            *(s32 *)(lock + 0x18) = flags ^ 8;
                        }
                        if (!(*(s32 *)(lock + 0x18) & 0x04000000)) {
                            OpenDoorObstacle(0, lock, 1, 0, zero);
                            *(s32 *)(lock + 0x18) |= 0x20;
                        }
                    } else {
                        fn_80107A6C(lock, 0);
                    }
                    NewBuzz(**(s32 **)(ZIP_P(actor) + 0x61C), lbl_801A959C[0]);
                } else {
                    NewRumble(**(s32 **)(lockState + 0x61C), lbl_801A95A0[0]);
                }
                *(s8 *)(ZIP_P(actor) + 0x7DF) = -1;
                return;
            }
            if ((u32)(*(u16 *)(actor + 0x1074) - 0x1D) <= 1) {
                SetProtocolDroidInterfaceAction(actor);
            }
        }
    } else if (enabled != 0 && (s8)mode == -1 && lockType != 0) {
        u8 *lock;
        u8 *lockState;

        *(u8 **)(ZIP_P(actor) + 0x68C) = FindLock(actor, lockType);
        lockState = ZIP_P(actor);
        lock = *(u8 **)(lockState + 0x68C);
        if (lock != NULL) {
            u8 *path = *(u8 **)(lock + 0x68);
            u8 *start = *(u8 **)(path + 8);
            s16 offset = *(s16 *)(path + 2);
            f32 startZ = *(f32 *)(start + 8);
            f32 endZ = *(f32 *)(start + offset + 8);
            f32 startX = *(f32 *)start;
            f32 endX = *(f32 *)(start + offset);

            *(s16 *)(actor + 0x1068) = fn_8000ABDC(endX - startX, endZ - startZ);
            ZIP_P(actor)[0x7DF] = 0xC;
            *(f32 *)(ZIP_P(actor) + 0x714) = AnimDuration(*(s16 *)(actor + 0x1074), 0x1B, zero, zero, 1);
            *(s16 *)(ZIP_P(actor) + 0x7A6) = 0x1B;
            if ((u32)(*(u16 *)(actor + 0x1074) - 0x1D) <= 1) {
                SetProtocolDroidInterfaceAction(actor);
                fn_8006DCD4(lbl_801A9574, actor + 0x90);
            } else {
                fn_8006DCD4(lbl_801A9580, actor + 0x90);
            }
            *(f32 *)(ZIP_P(actor) + 0x758) = lbl_801A9598[0];
            if (*(s32 *)(actor + 0x20C) & 0x01000000) {
                if (IsCatagory(actor, 6) != 0) {
                    SetHintComplete(0x276);
                    if (CurrentHintId() == 0x276) {
                        CancelHint();
                    }
                } else if (IsCatagory(actor, 7) != 0) {
                    SetHintComplete(0x25E);
                    if (CurrentHintId() == 0x25E) {
                        CancelHint();
                    }
                }
            }
        } else if ((*(s32 *)(actor + 0x20C) & 0x01000000) &&
                   (u32)(*(u16 *)(actor + 0x1074) - 0x1D) <= 1) {
            if (*(f32 *)(lockState + 0x758) <= zero) {
                fn_8006DCD4(lbl_801A958C, actor + 0x90);
                *(f32 *)(ZIP_P(actor) + 0x758) = lbl_801A95A0[0];
            }
        }
    }
}

/* Retail .rodata 0x801A9568..0x801A95A4 (stripped/unmatched pool). */
static const u32 unk_801A9568[15] = {
    0x3E800000, 0x4CBEBC20, 0, 0x54433134, 0x5F564C41, 0, 0x52324432, 0x5F564C41,
    0, 0x54433134, 0x5F564C4E, 0, 0, 0x3DCCCCCD, 0x3F000000,
};

void CommunicateCode(u8 *actor, s32 enabled)
{
    u8 *state = ZIP_P(actor);
    u8 mode = state[0x7DF];

    if ((s8)mode == 0x1E) {
        f32 *actionFrame = (f32 *)AnimPlaying((struct socksys_b_s *)(actor + 8), 0x1B, 1, 0);
        if (actionFrame != NULL) {
            f32 *frames = AnimListFrameArray(*(struct socksys_list_s **)(actor + 0x60), 0x1B);
            u8 *timerState;
            u8 *nextState;
            f32 timer;
            f32 zero;

            if (frames != NULL) {
                f32 riseStart = frames[0];
                f32 riseEnd;
                f32 fallStart;
                f32 fallEnd;

                if (riseStart >= 1.0f &&
                    (riseEnd = frames[1]) >= 1.0f &&
                    (fallStart = frames[2]) >= 1.0f &&
                    (fallEnd = frames[3]) >= 1.0f) {
                    f32 frame = *actionFrame;

                    if (frame <= riseStart) {
                        *(f32 *)(ZIP_P(actor) + 0x6B4) = 0.0f;
                    } else if (frame < riseEnd) {
                        *(f32 *)(ZIP_P(actor) + 0x6B4) = (frame - riseStart) / (riseEnd - riseStart);
                    } else if (frame < fallStart) {
                        *(f32 *)(ZIP_P(actor) + 0x6B4) = 1.0f;
                    } else if (frame < fallEnd) {
                        *(f32 *)(ZIP_P(actor) + 0x6B4) = 1.0f - (frame - fallStart) / (fallEnd - fallStart);
                    } else {
                        *(f32 *)(ZIP_P(actor) + 0x6B4) = 0.0f;
                    }
                }
            }
            timerState = ZIP_P(actor);
            *(f32 *)(timerState + 0x714) = *(f32 *)(timerState + 0x714) - lbl_80408E9C;
            nextState = ZIP_P(actor);
            timer = *(f32 *)(nextState + 0x714);
            zero = 0.0f;
            if (timer <= zero) {
                *(s8 *)(nextState + 0x7DF) = -1;
                *(f32 *)(ZIP_P(actor) + 0x6B4) = zero;
            }
        }
    } else if (enabled != 0 && (s8)mode == -1 &&
               ((s32 *)*(u8 **)(*(u8 **)(actor + 0x60) + 0xC))[0x1B] != 0) {
        state[0x7DF] = 0x1E;
        *(f32 *)(ZIP_P(actor) + 0x714) = AnimDuration(*(s16 *)(actor + 0x1074), 0x1B, 0.0f, 0.0f, 1);
    }
}

void JumpAnimCode(void *actorPtr)
{
    u8 *actor = actorPtr;
    u8 *state;
    u16 override;
    u8 mode;

    if (*(s16 *)(actor + 0x1074) == 0x4A) {
        u8 *initialState = ZIP_P(actor);
        if (initialState[0x7D8] == 0) {
            goto select_action;
        }
        if (initialState[0x7B4] == 0 &&
            ((s32 *)*(u8 **)(*(u8 **)(actor + 0x60) + 0xC))[0x54] != 0) {
            *(u16 *)(actor + 0x4E) = 0x54;
            return;
        }
    }
    if (ZIP_P(actor)[0x7D8] != 0 &&
        ((s32 *)*(u8 **)(*(u8 **)(actor + 0x60) + 0xC))[6] != 0) {
        *(u16 *)(actor + 0x4E) = 6;
        return;
    }

select_action:
    state = ZIP_P(actor);
    override = *(u16 *)(state + 0x7A0);
    if ((s16)override != -1) {
        *(u16 *)(actor + 0x4E) = override;
    } else {
        mode = state[0x7BE];
        if (mode == 3) {
            *(u16 *)(actor + 0x4E) = 0x23;
        } else if (mode == 4) {
            *(u16 *)(actor + 0x4E) = 0x25;
        } else if (mode == 2) {
            if (state[0x7BF] != 0) {
                *(u16 *)(actor + 0x4E) = 0xE;
            } else {
                *(u16 *)(actor + 0x4E) = 0x14;
            }
        } else if (mode == 1) {
            *(u16 *)(actor + 0x4E) = 0xE;
        } else if (state[0x7BD] > 1) {
            if (state[0x7CE] != 0 &&
                ((s32 *)*(u8 **)(*(u8 **)(actor + 0x60) + 0xC))[0x10] != 0) {
                *(u16 *)(actor + 0x4E) = 0x10;
            } else {
                *(u16 *)(actor + 0x4E) = 0xB;
            }
        } else {
            u8 variant = state[0x7D4];
            if (variant == 1) {
                *(u16 *)(actor + 0x4E) = 4;
            } else if (variant == 2) {
                *(u16 *)(actor + 0x4E) = 0x1A;
            } else if (variant == 3) {
                *(u16 *)(actor + 0x4E) = 0x21;
            } else {
                *(u16 *)(actor + 0x4E) = 7;
            }
        }
    }

    {
        u8 *stateAddress = ZIP_P(actor);
        u8 flag = stateAddress[0x7D8];
        u8 *timerState = stateAddress;
        u8 timerMode;
        if (flag != 0) {
            return;
        }
        stateAddress = timerState + 0x7A0;
        if (*(s16 *)stateAddress == 0x4F) {
            return;
        }
        timerMode = timerState[0x7BE];
        if (timerMode > 1 && timerMode != 6) {
            return;
        }
        if (actor[0x45] == 0 && *(s16 *)(actor + 0x4A) == *(s16 *)(actor + 0x4E) &&
            (actor[0x44] & 1)) {
            if (lbl_80409854 > lbl_801A95AC[0]) {
                *(f32 *)(timerState + 0x728) = *(f32 *)(timerState + 0x728) + lbl_80408E9C;
            } else {
                timerState[0x7D8] = 1;
            }
        } else {
            *(f32 *)(timerState + 0x728) = lbl_801A95AC[0];
        }
        if (lbl_80409854 > lbl_801A95AC[0]) {
            u8 *finalState = ZIP_P(actor);
            f32 value;
            if (*(f32 *)(finalState + 0x728) >= lbl_80409854 &&
                ((value = *(f32 *)(finalState + 0x760)) == lbl_801A95B0[0] ||
                value > lbl_801A95B4[0])) {
                finalState[0x7D8] = 1;
            }
        }
    }
}

s32 LandAnimCode(void *arg0) {
    u8 *q;
    u16 v;
    s8 s;
    q = *(u8 **)((u8 *)arg0 + 0xEEC);
    v = *(u16 *)(q + 0x7A2);
    if ((s16)v != -1) {
        *(s16 *)((u8 *)arg0 + 0x4E) = v;
    } else {
        s = *(s8 *)(q + 0x7DF);
        if (s == 1) {
            *(s16 *)((u8 *)arg0 + 0x4E) = 8;
        } else if (s == 0x1D) {
            *(s16 *)((u8 *)arg0 + 0x4E) = 0x50;
        } else if (s == 2) {
            if (*(u8 *)(q + 0x7CE) != 0 && *(s32 *)(*(u8 **)(*(u8 **)((u8 *)arg0 + 0x60) + 0xC) + 0x5C) != 0) {
                *(s16 *)((u8 *)arg0 + 0x4E) = 0x17;
            } else {
                *(s16 *)((u8 *)arg0 + 0x4E) = 0xC;
            }
        } else if (s == 3) {
            *(s16 *)((u8 *)arg0 + 0x4E) = 0xF;
        } else if (s == 0xE) {
            *(s16 *)((u8 *)arg0 + 0x4E) = 0x24;
        } else if (s == 0xF) {
            *(s16 *)((u8 *)arg0 + 0x4E) = 0x26;
        } else if (s == 4) {
            if (*(u8 *)(q + 0x7BF) != 0) {
                *(s16 *)((u8 *)arg0 + 0x4E) = 0xF;
            } else {
                *(s16 *)((u8 *)arg0 + 0x4E) = 0x15;
            }
        } else {
            return 0;
        }
    }
    return 1;
}

void RollCode(void *arg0) {
    f32 temp_f31;
    s8 temp_r0;
    void *temp_r30;
    void *temp_r3;
    void *temp_r7;

    temp_r7 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    temp_r0 = (*(s8 *)((s8 *)(temp_r7) + (0x7DF)));
    if (temp_r0 == 0x11) {
        (*(f32 *)((s8 *)(temp_r7) + (0x714))) = (f32) ((*(f32 *)((s8 *)(temp_r7) + (0x714))) - lbl_80408E9C);
        temp_r3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        if ((*(f32 *)((s8 *)(temp_r3) + (0x714))) <= lbl_801A95D0[0]) {
            (*(s8 *)((s8 *)(temp_r3) + (0x7DF))) = -1;
        }
    } else if (temp_r0 == 0x10) {
        temp_r30 = arg0 + 0x90;
        fn_8006DCD4(lbl_801A95B8, temp_r30);
        if (((s16) (*(s16 *)((s8 *)(arg0) + (0x4A))) == 4) && ((s32) (*(u8 *)((s8 *)(arg0) + (0x45))) == 0)) {
            temp_f31 = lbl_801A95D0[0];
            if ((*(f32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C)))) + (0x28))) == temp_f31) {
                ResetAnimPacket(arg0 + 8, -1);
                if (((s32) (*(u8 *)((s8 *)(arg0) + (0x285))) != 0) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x9C))) != 0)) {
                    (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF))) = 0x11U;
                    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x714))) = AnimDuration((*(s16 *)((s8 *)(arg0) + (0x1074))), 0x27, temp_f31, temp_f31, 1);
                    fn_8006DCD4(lbl_801A95C4, temp_r30);
                } else {
                    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF))) = -1;
                }
            }
        }
    } else if (temp_r0 == -1) {
        if ((s32) (*(u8 *)((s8 *)(arg0) + (0x285))) != 0) {
            if ((*(f32 *)((s8 *)((*(void **)((s8 *)(temp_r7) + (0x61C)))) + (0x28))) >= ((*(f32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (0x20)))) + (0x18))) - lbl_801A95D4[0])) {
                (*(u8 *)((s8 *)(temp_r7) + (0x7DF))) = 0x10U;
            } else if (CurrentAnim(arg0 + 8) == 6) {
                (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF))) = 0x11U;
                (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x714))) = AnimDuration((*(s16 *)((s8 *)(arg0) + (0x1074))), 0x27, lbl_801A95D0[0], lbl_801A95D0[0], 1);
                fn_8006DCD4(lbl_801A95C4, arg0 + 0x90);
            }
        }
    }
}

void ShieldCode(void *arg0) {
    f32 temp_f12;
    f32 var_f31;
    s32 temp_r3;
    void *temp_r11;

    var_f31 = lbl_801A95E4[0];
    if (((s32) (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7D6))) != 0) && ((temp_r3 = CurrentAnim(arg0 + 8), ((s32) (*(u8 *)((s8 *)(arg0) + (0x285))) != 0)) || ((*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x6E8))) > var_f31)) && (temp_r3 != 4) && (temp_r3 != 0x27) && (temp_r3 != 6) && ((*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF))) != 0x10) && ((*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF))) != 0x11) && ((*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF))) != 0x1B)) {
        var_f31 = lbl_801A95E8[0];
    }
    temp_r11 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    temp_f12 = (*(f32 *)((s8 *)(temp_r11) + (0x6AC)));
    if (temp_f12 > var_f31) {
        (*(f32 *)((s8 *)(temp_r11) + (0x6AC))) = (f32) (temp_f12 - (lbl_80408E9C * lbl_801A95EC[0]));
        if ((*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x6AC))) < var_f31) {
            (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x6AC))) = var_f31;
        }
    } else if (temp_f12 < var_f31) {
        (*(f32 *)((s8 *)(temp_r11) + (0x6AC))) = (f32) ((lbl_80408E9C * lbl_801A95EC[0]) + temp_f12);
        if ((*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x6AC))) > var_f31) {
            (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x6AC))) = var_f31;
        }
    }
    if (((temp_f12 == lbl_801A95E4[0]) && ((*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x6AC))) > lbl_801A95E4[0])) || ((temp_f12 == lbl_801A95E8[0]) && ((*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x6AC))) < lbl_801A95E8[0]))) {
        fn_8006DCD4(lbl_801A95D8, arg0 + 0x90);
    }
}

/* Retail .rodata 0x801A95AC..0x801A95FC (stripped/unmatched pool). */
static const u32 unk_801A95AC[20] = {
    0, 0x49F42400, 0x3EB33333, 0x4444656B, 0x61526F6C, 0x6C000000, 0x4444656B, 0x61466F6C,
    0x64000000, 0, 0x3DCCCCCD, 0x4444656B, 0x6153684F, 0x6E000000, 0, 0x3F800000,
    0x40A00000, 0, 0x3F800000, 0x4622F983,
};

s32 HeadMovement2(void *arg0) {
    Actor_FBB08 *actor = (Actor_FBB08 *)arg0;
    Vec3_FBB08 localPos;
    f32 targetPitch;
    f32 targetYaw;
    f32 rate;
    f32 invRate;
    s16 anim;

    if (actor->rotCount <= 2U) {
        if (*(s8 *)(*(u8 **)(actor->unk64 + 0x20) + 0xC9) != -1) {
            targetYaw = 0.0f;
            targetPitch = 0.0f;
            actor->unkF28 |= 0x1000;
            if (actor->lookActive != 0) {
                if (actor->lookTimer >= actor->lookDelay &&
                    *(s8 *)(*(u8 **)(actor->unk64 + 0x20) + 0xDE) != -1) {
                    if (actor->unk45 != 0) {
                        anim = actor->unk48;
                    } else {
                        anim = actor->unk4A;
                    }
                    if (anim < 0 || anim >= *(s32 *)((u8 *)lbl_80408DF0 + 8) ||
                        ((s32 *)(*(u8 **)(actor->unk60 + 0xC)))[anim] == 0 ||
                        ((*(u16 *)(((u8 **)(*(u8 **)(actor->unk60 + 8)))[anim] + 8)) & 0x40) == 0) {
                        NuVecInvMtxTransform(
                            &localPos,
                            &actor->lookPos,
                            actor->unkEEC + ((*(s8 *)(*(u8 **)(actor->unk64 + 0x20) + 0xDE) << 6) + 0x194)
                        );
                        if (localPos.z < 0.0f) {
                            f32 limit;
                            f32 yawAngle;
                            targetPitch = actor->rot[actor->rotCount].pitch -
                                          NuAtan2(-localPos.y, NuFsqrt(localPos.x * localPos.x + localPos.z * localPos.z));
                            limit = *(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x74);
                            if (targetPitch >= limit) {
                                targetPitch = limit;
                            } else if (targetPitch <= -limit) {
                                targetPitch = -limit;
                            }
                            yawAngle = -NuAtan2(-localPos.x, -localPos.z);
                            targetYaw = actor->rot[actor->rotCount].yaw - yawAngle;
                            limit = *(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x70);
                            if (targetYaw >= limit) {
                                targetYaw = limit;
                            } else if (targetYaw <= -limit) {
                                targetYaw = -limit;
                            } else {
                                actor->unkF28 &= ~0x1000;
                            }
                        }
                    }
                }
            }
            actor->rot[actor->rotCount].bone = *(u8 *)(*(u8 **)(actor->unk64 + 0x20) + 0xC9);
            actor->rot[actor->rotCount].flags = 0;
            rate = lbl_80408E9C * *(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x78);
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            invRate = 1.0f - rate;
            actor->rot[actor->rotCount].roll = 0.0f;
            actor->rot[actor->rotCount].pitch = targetPitch * rate + actor->rot[actor->rotCount].pitch * invRate;
            actor->rot[actor->rotCount].maxPitch = (s16)(s32)(*(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x74) * 10430.3779296875f);
            actor->rot[actor->rotCount].minPitch = -(s16)(s32)(*(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x74) * 10430.3779296875f);
            actor->rot[actor->rotCount].yaw = targetYaw * rate + actor->rot[actor->rotCount].yaw * invRate;
            actor->rot[actor->rotCount].maxYaw = (s16)(s32)(*(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x70) * 10430.3779296875f);
            actor->rot[actor->rotCount].minYaw = -(s16)(s32)(*(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x70) * 10430.3779296875f);
            if (actor->rot[actor->rotCount].pitch > lbl_80409858 ||
                actor->rot[actor->rotCount].pitch < -lbl_80409858 ||
                actor->rot[actor->rotCount].yaw > lbl_80409858 ||
                actor->rot[actor->rotCount].yaw < -lbl_80409858) {
                actor->rot[actor->rotCount].flags = 1;
                if (actor->rot[actor->rotCount].pitch != 0.0f) {
                    actor->rot[actor->rotCount].flags |= 0x10;
                }
                if (actor->rot[actor->rotCount].yaw != 0.0f) {
                    actor->rot[actor->rotCount].flags |= 0x20;
                }
            }
            if (actor->lookActive != 0) {
                actor->lookTimer -= lbl_80408E9C;
                if (actor->lookTimer < 0.0f) {
                    actor->unk1088 = actor->lookActive = 0;
                    actor->lookDelay = actor->lookTimer = 0.0f;
                }
            }
            actor->rotCount++;
        }
    }
}

void CloakMovement(u8 *arg0) {
    Actor_FC1BC *actor = (Actor_FC1BC *)arg0;
    f32 t;

    if (actor->rotCount <= 2U) {
        if (*(s8 *)(*(u8 **)(actor->unk64 + 0x20) + 0xCA) != -1) {
            t = NuFsqrt((actor->rot[actor->rotCount].angle - *(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x80)) /
                        (*(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x7C) - *(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x80)));
            if (actor->unk45 != 0 ? (actor->unk48 == 6) : (actor->unk4A == 6)) {
                t += lbl_80408E9C * lbl_8040985C;
                if (t > 1.0f) {
                    t = 1.0f;
                }
            } else {
                t -= lbl_80408E9C * lbl_80409860;
                if (t < 0.0f) {
                    t = 0.0f;
                }
            }
            t *= t;
            actor->rot[actor->rotCount].bone = *(u8 *)(*(u8 **)(actor->unk64 + 0x20) + 0xCA);
            actor->rot[actor->rotCount].angle =
                *(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x7C) * t +
                *(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x80) * (1.0f - t);
            if (actor->rot[actor->rotCount].angle != 0.0f) {
                actor->rot[actor->rotCount].flags = 0x21;
                if (*(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x80) > *(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x7C)) {
                    actor->rot[actor->rotCount].maxAngle = (s16)(s32)(*(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x80) * 10430.3779296875f);
                    actor->rot[actor->rotCount].minAngle = (s16)(s32)(*(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x7C) * 10430.3779296875f);
                } else {
                    actor->rot[actor->rotCount].maxAngle = (s16)(s32)(*(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x7C) * 10430.3779296875f);
                    actor->rot[actor->rotCount].minAngle = (s16)(s32)(*(f32 *)(*(u8 **)(actor->unk64 + 0x20) + 0x80) * 10430.3779296875f);
                }
            } else {
                actor->rot[actor->rotCount].flags = 0;
            }
            actor->rotCount++;
        }
    }
}

void HairMovement(u8 *arg0) {
    Actor_FC1BC *actor = (Actor_FC1BC *)arg0;
    f32 t;

    if (actor->rotCount <= 2U) {
        if (*(s8 *)(*(u8 **)(actor->unk64 + 0x20) + 0xCB) != -1) {
            t = NuFsqrt((actor->rot[actor->rotCount].angle - lbl_80409864) / (lbl_80409868 - lbl_80409864));
            if (actor->unk45 != 0 ? (actor->unk48 == 6) : (actor->unk4A == 6)) {
                t += lbl_80408E9C * lbl_8040986C;
                if (t > 1.0f) {
                    t = 1.0f;
                }
            } else {
                t -= lbl_80408E9C * lbl_80409870;
                if (t < 0.0f) {
                    t = 0.0f;
                }
            }
            t *= t;
            actor->rot[actor->rotCount].bone = *(u8 *)(*(u8 **)(actor->unk64 + 0x20) + 0xCB);
            actor->rot[actor->rotCount].angle = lbl_80409868 * t + lbl_80409864 * (1.0f - t);
            if (actor->rot[actor->rotCount].angle != 0.0f) {
                actor->rot[actor->rotCount].flags = 0x21;
                if (lbl_80409864 > lbl_80409868) {
                    actor->rot[actor->rotCount].maxAngle = (s16)(s32)(lbl_80409864 * 10430.3779296875f);
                    actor->rot[actor->rotCount].minAngle = (s16)(s32)(lbl_80409868 * 10430.3779296875f);
                } else {
                    actor->rot[actor->rotCount].maxAngle = (s16)(s32)(lbl_80409868 * 10430.3779296875f);
                    actor->rot[actor->rotCount].minAngle = (s16)(s32)(lbl_80409864 * 10430.3779296875f);
                }
            }
            actor->rotCount++;
        }
    }
}

void PodBoostCode(void *arg0) {
    u8 *p = arg0;

    if (*(s8 *)(p + 0x284) == -1) {
        return;
    }
    if (!(*(u32 *)(*(u8 **)(p + 0xEEC) + 0x7B0) & 0x4000000) && *(u8 *)(p + 0x289) == 0x11 &&
        *(f32 *)(p + 0x18C) - *(f32 *)(p + 0x220) < lbl_80409878) {
        NewBuzz(**(s32 **)(*(u8 **)(p + 0xEEC) + 0x61C), 0.1f);
        NewRumble(**(s32 **)(*(u8 **)(p + 0xEEC) + 0x61C), 0.5f);
        *(f32 *)(*(u8 **)(p + 0xEEC) + 0x708) = lbl_80409874;
        *(f32 *)(*(u8 **)(p + 0xEEC) + 0x774) = 1.0f;
        if (*(s32 *)(*(u8 **)(p + 0xEEC) + 0x7B0) >= 0) {
            fn_8006DCD4("PodX_Booster", p + 0x90);
            *(u32 *)(*(u8 **)(p + 0xEEC) + 0x7B0) |= 0x80000000;
        }
    } else {
        *(u32 *)(*(u8 **)(p + 0xEEC) + 0x7B0) &= ~0x80000000;
        if (*(f32 *)(*(u8 **)(p + 0xEEC) + 0x774) > 0.0f) {
            *(f32 *)(*(u8 **)(p + 0xEEC) + 0x774) -= lbl_80408E9C;
            if (*(f32 *)(*(u8 **)(p + 0xEEC) + 0x774) < 0.0f) {
                *(f32 *)(*(u8 **)(p + 0xEEC) + 0x774) = 0.0f;
            }
        }
    }
    if (*(f32 *)(*(u8 **)(p + 0xEEC) + 0x708) > 1.0f) {
        NewRumble(**(s32 **)(*(u8 **)(p + 0xEEC) + 0x61C), *(f32 *)(*(u8 **)(p + 0xEEC) + 0x708) - 1.0f);
    }
}

/* Retail .rodata 0x801A9640..0x801A964C (stripped/unmatched pool). */
static const u32 unk_801A9640[3] = {
    0, 0x49F42400, 0x3E800000,
};

void fn_800FC4F4(void *arg0)
{
  f32 temp_f13;
  s16 temp_r0_2;
  u8 temp_r0;
  void *temp_r10;
  temp_r10 = *((void **) (((s8 *) arg0) + 0xEEC));
  *((s16 *) (((s8 *) arg0) + 0x4E)) = 6;
  if (((((s32) (*((u8 *) (((s8 *) temp_r10) + 0x7D5)))) == 0) && (((((temp_r0, (((s32) (*((u8 *) (((s8 *) arg0) + 0x285)))) == 0) == 0)) || ((*((f32 *) (((s8 *) temp_r10) + 0x6E8))) > lbl_801A9640[0])) || (((s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x60)))) + 0xC)))) + 0x18)))) == 0)) || (((((*((f32 *) (((s8 *) temp_r10) + 0x778))) < lbl_8040987C) && ((temp_f13 = *((f32 *) (((s8 *) temp_r10) + 0x760)), (temp_f13 == lbl_801A9644[0]) == 0))) && (temp_f13 < lbl_801A9648[0])) && ((*((f32 *) (((s8 *) arg0) + 0x7C))) < lbl_801A9640[0])))) && (((((temp_r0_2 = *((s16 *) (((s8 *) arg0) + 0x1074)), (temp_r0_2 == 7) == 0)) && (temp_r0_2 != 0x43)) || (((s32) (*((u8 *) (((s8 *) arg0) + 0x285)))) != 0)) || (((s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x60)))) + 0xC)))) + 0x18)))) == 0)))
  {
    *((s16 *) (((s8 *) arg0) + 0x4E)) = 1;
  }
}

void FallLandCode(void *arg0) {
    u8 *p = arg0;
    u8 *e = *(u8 **)(p + 0xEEC);

    if (*(s8 *)(e + 0x7DF) == -1 && *(u8 *)(e + 0x7CB) == 0 && *(u8 *)(p + 0x285) != 0 &&
        *(u8 *)(p + 0x286) == 0 && *(f32 *)(*(u8 **)(e + 0x61C) + 0x28) == 0.0f &&
        *(f32 *)(e + 0x778) >= lbl_8040987C) {
        PlayLandSfx(p, 0);
        if (*(s16 *)(p + 0x1074) == 0x4A && *(u8 *)(*(u8 **)(p + 0xEEC) + 0x7B4) == 0) {
            *(s16 *)(*(u8 **)(p + 0xEEC) + 0x7A2) = 0x59;
        } else if (*(s16 *)(p + 0x1074) != 7 && *(s32 *)(*(u8 **)(*(u8 **)(p + 0x60) + 0xC) + 0x30) != 0) {
            *(s16 *)(*(u8 **)(p + 0xEEC) + 0x7A2) = 0xC;
        } else {
            *(s16 *)(*(u8 **)(p + 0xEEC) + 0x7A2) = 8;
        }
        if (*(s16 *)(*(u8 **)(p + 0xEEC) + 0x7A2) != -1 &&
            (*(s32 **)(*(u8 **)(p + 0x60) + 0xC))[*(s16 *)(*(u8 **)(p + 0xEEC) + 0x7A2)] == 0) {
            *(s16 *)(*(u8 **)(p + 0xEEC) + 0x7A2) = -1;
            return;
        }
        *(u8 *)(*(u8 **)(p + 0xEEC) + 0x7DF) = 1;
        ResetAnimPacket(p + 8, -1);
        *(f32 *)(*(u8 **)(p + 0xEEC) + 0x778) = 0.0f;
        *(f32 *)(*(u8 **)(p + 0xEEC) + 0x6E4) =
            AnimDuration(*(s16 *)(p + 0x1074), *(s16 *)(*(u8 **)(p + 0xEEC) + 0x7A2), 0.0f, 0.0f, 1);
    }
}

void PostAnimate_JANGOFETT(void *arg0)
{
  s32 temp_r30;
  u8 temp_r0;
  void *temp_r9;
  if ((((((s32) (*((u8 *) (((s8 *) arg0) + 0x28F)))) == 0) && (((((temp_r9 = *((void **) (((s8 *) arg0) + 0xEEC)), temp_r0 = *((u8 *) (((s8 *) temp_r9) + 0x7DF)), (((s8) temp_r0) == (-1)) != 0)) || ((((s8) temp_r0) == 0x19) && (((s16) (*((s16 *) (((s8 *) temp_r9) + 0x7A6)))) == 0x44))) || ((((s8) temp_r0) == 0x18) && (((s16) (*((s16 *) (((s8 *) temp_r9) + 0x79C)))) == 0x5C))) || ((((s8) temp_r0) == 0xB) && (((s16) (*((s16 *) (((s8 *) temp_r9) + 0x79C)))) == 0x42)))) && (((s32) (*((u8 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0xEEC)))) + 0x7CB)))) == 1)) && (((s32) (*((u8 *) (((s8 *) arg0) + 0x290)))) != 0))
  {
    temp_r30 = ParticlesPerSecond(lbl_80409884, lbl_80408E9C);
    if (((s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x60)))) + 0x30)))) != 0)
    {
      AddGameDebrisRot(*((s32 *) (((s8 *) lbl_80409410) + 0x1B8)), 0x19, (*((void **) (((s8 *) arg0) + 0xEEC))) + 0x384, temp_r30, 0, *((u16 *) (((s8 *) arg0) + 0x1066)), lbl_80409410);
    }
    if (((s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x60)))) + 0x34)))) != 0)
    {
      AddGameDebrisRot(*((s32 *) (((s8 *) lbl_80409410) + 0x1B8)), 0x19, (*((void **) (((s8 *) arg0) + 0xEEC))) + 0x3C4, temp_r30, 0, *((u16 *) (((s8 *) arg0) + 0x1066)), lbl_80409410);
    }
    fn_8006DCD4(lbl_801A965C, arg0 + 0x90);
  }
}


/* Retail .rodata 0x801A9650..0x801A9694 (stripped/unmatched pool). */
static const u32 unk_801A9650[17] = {
    0, 0x41000000, 0, 0x4A675468, 0x72757374, 0, 0x4772765F, 0x47756172,
    0x64576561, 0x706F6E4C, 0x70000000, 0x53616265, 0x724C6F6F, 0x70420000, 0x53616265, 0x724C6F6F,
    0x704A0000,
};

void Move_JEDI(u8 *arg0) {
    s32 hitEffect;
    s32 glowModel;
    u8 flags[2];
    s32 *pad;
    s32 pressedSpecial;
    s32 pressedAction;
    s32 pressedJump;
    s32 heldSpecial;
    s32 heldAction;
    s32 heldJump;
    s32 special2;
    u8 *ai;
    u8 saberFlags;
    u8 hasSwing;
    s32 hasGlow;
    s32 i;

    pad = *(s32 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C);
    pressedAction = pad[2] & 0x40;
    pressedJump = pad[2] & 0x20;
    pressedSpecial = pad[2] & 0x80;
    heldAction = pad[1] & 0x40;
    heldJump = pad[1] & 0x20;
    heldSpecial = pad[1] & 0x80;

    ResetCode(arg0);
    ApplyGravity(arg0, NULL, 0.0f, 8.0f, NULL);

    if (*(s16 *)(arg0 + 0x1074) == 0x71) {
        (*(u8 **)(arg0 + 0xEEC))[0x7B4] = 1;
        *(u32 *)(arg0 + 0xF24) |= 0x10000000;
    }

    if (lbl_801D59B6[0] != 0) {
        hitEffect = 3;
        glowModel = 0xF2;
    } else if (*(s16 *)(arg0 + 0x1074) == 0x75) {
        GetJediDebris(0x75, &hitEffect, &glowModel, (*(u32 *)(arg0 + 0xF28) >> 18) & 1);
    } else if (AnakinGreenSabre(arg0) != 0) {
        hitEffect = 1;
        glowModel = 0xEC;
    } else {
        u8 *cdata = *(u8 **)(arg0 + 0x64);
        hitEffect = *(s8 *)(*(u8 **)(cdata + 0x20) + 0xE4);
        if (*(s16 *)(arg0 + 0x1074) != 0x4A) {
            glowModel = *(s16 *)(*(u8 **)(cdata + 0x20) + 0xC0);
        } else {
            glowModel = -1;
        }
    }

    if ((*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0x19) {
        *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) -= lbl_80408E9C;
        if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) <= lbl_801A9694[0]) {
            *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) = -1;
        }
    }

    if ((*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0x26) {
        if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) > 0.0f) {
            *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) -= lbl_80408E9C;
        }
        if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) <= 0.0f && arg0[0x285] != 0) {
            *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) = -1;
            *(f32 *)(arg0 + 0x78) = 0.0f;
            *(f32 *)(arg0 + 0x80) = 0.0f;
        }
    }

    ForcedBackCode(arg0);
    TubeCode(arg0);

    if (*(s16 *)(arg0 + 0x1074) == 0x4A) {
        BackFlipCode(arg0, heldJump);
    }

    if (*(s16 *)(arg0 + 0x1074) == 0x71) {
        JumpCode(arg0, pressedJump, heldJump, 0, pressedAction, heldAction, hitEffect);
    } else {
        JumpCode(arg0, pressedJump, heldJump, 0xB, pressedAction, heldAction, hitEffect);
    }

    if (*(s16 *)(arg0 + 0x1074) != 0x4A && *(s16 *)(arg0 + 0x1074) != 0x71 && *(s16 *)(arg0 + 0x1074) != 0x75) {
        if (*(u32 *)(*(u8 **)(arg0 + 0x64) + 4) & 4) {
            ForceLightningCode(arg0, pressedSpecial, glowModel);
        }
        ((void (*)(u8 *, s32, s32, s32))ForceFreezeCode)(arg0, pressedSpecial, heldSpecial, glowModel);
        ForceDeflectCode(arg0, pressedSpecial, heldSpecial, glowModel);
        ForcePushCode(arg0, pressedSpecial, heldSpecial, glowModel);
        ForceThrowCode(arg0, pressedSpecial, glowModel);
    }

    if (*(s16 *)(arg0 + 0x1074) != 0x75) {
        ((void (*)(u8 *, s32, s32, s32, s32))ForceCode)(
            arg0, pressedSpecial, heldSpecial, glowModel,
            *(s16 *)(arg0 + 0x1074) != 0x4A && *(s16 *)(arg0 + 0x1074) != 0x71
        );
        ForceGlowCode(arg0, glowModel);
    }

    ComboRotateCode(arg0, heldAction);
    if (*(s16 *)(arg0 + 0x1074) != 0x71) {
        WeaponOutCode(arg0);
        WeaponInCode(arg0);
        WeaponScalingCode(arg0);
    }

    if ((*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0x1C) {
        if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x6F4) > 0.0f) {
            *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x6F4) -= lbl_80408E9C;
        } else if (heldAction == 0) {
            *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) = -1;
        }
    }

    BlockCode(arg0, pressedAction, heldAction, pressedJump);
    SwipeCode(arg0, pressedAction, heldAction);
    fn_800F22E4(arg0, pressedAction, heldAction, pressedJump, pressedSpecial);
    FallLandCode(arg0);

    special2 = 0;
    {
        s16 id = *(s16 *)(arg0 + 0x1074);
        if ((id == 0x23 || id == 0x53 || id == 0x4A || id == 0xE || id == 6) &&
            (*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0 && (*(u8 **)(arg0 + 0xEEC))[0x7BE] == 3) {
            (*(u8 **)(arg0 + 0xEEC))[0x7D0] |= 2;
        } else if (*(s16 *)(arg0 + 0x1074) == 0x4A &&
                   (*(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0x1C || *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0xD) &&
                   *(s16 *)(*(u8 **)(arg0 + 0xEEC) + 0x796) == 0x1D) {
            special2 = 1;
            (*(u8 **)(arg0 + 0xEEC))[0x7D0] |= 2;
        } else if (*(s16 *)(arg0 + 0x1074) == 0x71 &&
                   (*(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0x1C || *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0xD) &&
                   (*(s16 *)(*(u8 **)(arg0 + 0xEEC) + 0x796) == 0x1D || *(s16 *)(*(u8 **)(arg0 + 0xEEC) + 0x796) == 0x1E)) {
            (*(u8 **)(arg0 + 0xEEC))[0x7D0] |= 2;
        }
    }

    flags[0] = (*(u8 **)(arg0 + 0xEEC))[0x7D0];
    flags[1] = (*(u8 **)(arg0 + 0xEEC))[0x7D0];
    ai = *(u8 **)(arg0 + 0xEEC);
    saberFlags = ai[0x7D0];
    hasSwing = saberFlags & 4;
    hasGlow = saberFlags & 2;

    switch (*(s16 *)(arg0 + 0x1074)) {
    default:
        fn_800F13BC(arg0, 0, hitEffect);
        break;
    case 0x8:
        fn_800F13BC(arg0, 0, hitEffect);
        (*(u8 **)(arg0 + 0xEEC))[0x7D0] = 1;
        fn_800F13BC(arg0, 1, hitEffect);
        break;
    case 0x4A: {
        s32 s2 = -1;
        s32 s1 = -1;
        if (hasSwing) {
            s8 st = *(s8 *)(ai + 0x7DF);
            if (st == 0xE) {
                s1 = 0;
                s2 = 2;
            } else if (st == 0x13) {
                s1 = 2;
                s2 = 3;
            } else {
                switch (*(s16 *)(ai + 0x798)) {
                case 0x33:
                    s1 = 0;
                    break;
                case 0x34:
                    s1 = 3;
                    break;
                case 0x35:
                    s1 = 3;
                    break;
                case 0x36:
                    s1 = 0;
                    s2 = 2;
                    break;
                case 0x37:
                    s1 = 0;
                    s2 = 2;
                    break;
                case 0x38:
                    s1 = 0;
                    s2 = 2;
                    break;
                case 0x39:
                    s1 = 0;
                    s2 = 2;
                    break;
                case 0x3B:
                    s1 = 0;
                    s2 = 1;
                    break;
                case 0x3C:
                    s1 = 2;
                    s2 = 3;
                    break;
                case 0x3D:
                    s1 = 2;
                    s2 = 3;
                    break;
                case 0x3E:
                    s1 = 2;
                    break;
                case 0x3F:
                    s1 = 2;
                    break;
                case 0x40:
                    s1 = 2;
                    break;
                case 0x41:
                    s1 = 2;
                    break;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (special2 && i == 2) {
                hasGlow = 0;
            }
            (*(u8 **)(arg0 + 0xEEC))[0x7D0] = hasGlow | 1;
            if (hasSwing && (i == s1 || i == s2)) {
                (*(u8 **)(arg0 + 0xEEC))[0x7D0] = (u8)hasSwing | (*(u8 **)(arg0 + 0xEEC))[0x7D0];
            }
            if ((*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0x13) {
                if (i == 2 || i == 3) {
                    (*(u8 **)(arg0 + 0xEEC))[0x7D0] |= 2;
                } else {
                    (*(u8 **)(arg0 + 0xEEC))[0x7D0] &= ~2;
                }
            }
            fn_800F13BC(arg0, i, hitEffect);
        }
        break;
    }
    case 0x71: {
        s8 st = *(s8 *)(ai + 0x7DF);
        if (st == 5) {
            if (hasSwing) {
                if (ai[0x7E2] == 2) {
                    flags[0] &= ~4;
                    flags[1] |= 4;
                } else {
                    flags[0] |= 4;
                    flags[1] &= ~4;
                }
            }
        } else if (st == 0 && ai[0x7BE] == 4) {
            flags[0] |= 2;
            flags[1] |= 2;
        }
        for (i = 0; i < 2; i++) {
            (*(u8 **)(arg0 + 0xEEC))[0x7D0] = flags[i];
            fn_800F13BC(arg0, i, hitEffect);
        }
        break;
    }
    }

    LightSabreLightCode(arg0);
    arg0[0x1083] = 0;
    if (*(u32 *)(*(u8 **)(arg0 + 0x64) + 4) & 0x100000) {
        HeadMovement2(arg0);
    } else {
        HeadMovement(arg0);
    }
    CloakMovement(arg0);
    HairMovement(arg0);
}

/* Retail .rodata 0x801A969C..0x801A96C8 (stripped/unmatched pool). */
static const u32 unk_801A969C[11] = {
    0x56616465, 0x72427265, 0x61746865, 0x4C700000, 0x47726965, 0x76537069, 0x6E426C6F, 0x636B0000,
    0, 0x49F42400, 0x3E800000,
};

extern f32 lbl_801A96C8[];

void Move_YODA(u8 *arg0) {
    s32 disabled;
    s32 hitEffect;
    s32 glowModel;
    s32 heldSpecial;
    s32 heldAction;
    s32 heldJump;
    s32 pressedSpecial;
    s32 pressedAction;
    s32 pressedJump;
    u8 *ai;
    s32 *pad;
    s8 state;
    f32 hoverHeight;

    disabled = 0;
    ai = *(u8 **)(arg0 + 0xEEC);
    pad = *(s32 **)(ai + 0x61C);
    pressedAction = pad[2] & 0x40;
    pressedJump = pad[2] & 0x20;
    pressedSpecial = pad[2] & 0x80;
    heldAction = pad[1] & 0x40;
    heldJump = pad[1] & 0x20;
    heldSpecial = pad[1] & 0x80;

    state = *(s8 *)(ai + 0x7DF);
    if ((state == 0 && *(s16 *)(ai + 0x7A0) == 0x4F) || state == 0x1D || state == 7 ||
        ai[0x7B4] == 0 || ai[0x7CC] == 2) {
        disabled = 1;
    }

    if (lbl_801D59B6[0] != 0) {
        hitEffect = 3;
        glowModel = 0xF2;
    } else {
        u8 *cdata = *(u8 **)(*(u8 **)(arg0 + 0x64) + 0x20);
        glowModel = *(s16 *)(cdata + 0xC0);
        hitEffect = *(s8 *)(cdata + 0xE4);
    }

    ResetCode(arg0);

    if (disabled &&
        ((*(u8 **)(arg0 + 0xEEC))[0x7CB] == 1 ||
         ((*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0x17 && AnimPlaying(arg0 + 8, 0x4E, 1, 0) != 0))) {
        hoverHeight = lbl_80409888;
    } else {
        hoverHeight = 0.0f;
    }
    ApplyGravity(arg0, NULL, hoverHeight, 8.0f, NULL);

    if ((*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0x19) {
        *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) -= lbl_80408E9C;
        if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) <= lbl_801A96C8[0]) {
            *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) = -1;
        }
    }

    if ((*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0x26) {
        if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) > 0.0f) {
            *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) -= lbl_80408E9C;
        }
        if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) <= 0.0f && arg0[0x285] != 0) {
            *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) = -1;
            *(f32 *)(arg0 + 0x78) = 0.0f;
            *(f32 *)(arg0 + 0x80) = 0.0f;
        }
    }

    ForcedBackCode(arg0);
    TubeCode(arg0);

    if (disabled) {
        JetPackCode(arg0, pressedJump, pressedAction, pressedSpecial);
    } else {
        JumpCode(arg0, pressedJump, heldJump, 0x18, pressedAction, heldAction, 1);
    }

    ((void (*)(u8 *, s32, s32, s32))ForceFreezeCode)(arg0, pressedSpecial, heldSpecial, glowModel);
    ForceDeflectCode(arg0, pressedSpecial, heldSpecial, glowModel);
    ForcePushCode(arg0, pressedSpecial, heldSpecial, glowModel);
    ForceThrowCode(arg0, pressedSpecial, glowModel);
    ((void (*)(u8 *, s32, s32, s32, s32))ForceCode)(arg0, pressedSpecial, heldSpecial, glowModel, 1);
    ForceGlowCode(arg0, glowModel);
    ComboRotateCode(arg0, heldAction);
    WeaponOutCode(arg0);
    WeaponInCode(arg0);
    WeaponScalingCode(arg0);

    if ((*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0x1C) {
        if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x6F4) > 0.0f) {
            *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x6F4) -= lbl_80408E9C;
        } else if (heldAction == 0) {
            *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) = -1;
        }
    }

    BlockCode(arg0, pressedAction, heldAction, pressedJump);
    SwipeCode(arg0, pressedAction, heldAction);
    fn_800F22E4(arg0, pressedAction, heldAction, pressedJump, pressedSpecial);

    if ((*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0 && (*(u8 **)(arg0 + 0xEEC))[0x7BE] == 3) {
        (*(u8 **)(arg0 + 0xEEC))[0x7D0] |= 2;
    }

    fn_800F13BC(arg0, 0, hitEffect);
    LightSabreLightCode(arg0);
    FallLandCode(arg0);
    arg0[0x1083] = 0;

    if (*(u32 *)(*(u8 **)(arg0 + 0x64) + 4) & 0x100000) {
        HeadMovement2(arg0);
    } else {
        HeadMovement(arg0);
    }
    CloakMovement(arg0);
    HairMovement(arg0);
}

void Animate_YODA(u8 *arg0) {
    u8 *ai;
    s16 anim;

    ai = *(u8 **)(arg0 + 0xEEC);
    if (*(s8 *)(ai + 0x7DF) == 0x19) {
        *(u16 *)(arg0 + 0x4E) = *(u16 *)(ai + 0x7A6);
    } else if (*(s8 *)(ai + 0x7DF) == 0x20) {
        *(u16 *)(arg0 + 0x4E) = 0x2F;
    } else {
        s8 st;
        fn_800FC4F4(arg0);
        st = *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF);
        if (st == 0) {
            JumpAnimCode(arg0);
        } else if (st == 0x17) {
            *(u16 *)(arg0 + 0x4E) = 0x4E;
        } else {
            s32 hasBlock = 0;
            if ((lbl_80409740[st] & 8) &&
                *(s32 *)(*(u8 **)(*(u8 **)(arg0 + 0x60) + 0xC) + 0x18) != 0) {
                hasBlock = 1;
            }
            if (hasBlock) {
                *(u16 *)(arg0 + 0x4E) = 6;
            } else if (LandAnimCode(arg0) == 0) {
                if (*(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0x1F || *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0x27) {
                    if ((*(u8 **)(arg0 + 0xEEC))[0x7CB] == 1) {
                        *(u16 *)(arg0 + 0x4E) = 0x5D;
                    } else {
                        u16 a = 0xD;
                        if (*(s32 *)(*(u8 **)(*(u8 **)(arg0 + 0x60) + 0xC) + 0xAC) != 0) {
                            a = 0x2B;
                        }
                        *(u16 *)(arg0 + 0x4E) = a;
                    }
                } else if (*(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0x21 || *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0x22 ||
                           *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0x16 || *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 9) {
                    u8 *ai3 = *(u8 **)(arg0 + 0xEEC);
                    if (ai3[0x7CB] == 1) {
                        *(u16 *)(arg0 + 0x4E) = 0x5D;
                    } else if (ai3[0x7B4] != 0 && *(s32 *)(*(u8 **)(*(u8 **)(arg0 + 0x60) + 0xC) + 0xAC) != 0) {
                        *(u16 *)(arg0 + 0x4E) = 0x2B;
                    } else {
                        *(u16 *)(arg0 + 0x4E) = 0xD;
                    }
                } else if (*(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0xD || *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0x1C) {
                    *(u16 *)(arg0 + 0x4E) = *(u16 *)(*(u8 **)(arg0 + 0xEEC) + 0x796);
                } else if (*(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 8) {
                    *(u16 *)(arg0 + 0x4E) = 0x13;
                } else if (*(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 7) {
                    *(u16 *)(arg0 + 0x4E) = 0x12;
                } else if (*(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0xA) {
                    *(u16 *)(arg0 + 0x4E) = 0x1C;
                } else if (*(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 5) {
                    *(u16 *)(arg0 + 0x4E) = *(u16 *)(*(u8 **)(arg0 + 0xEEC) + 0x798);
                } else if (*(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == 0x13) {
                    *(u16 *)(arg0 + 0x4E) = *(u16 *)(*(u8 **)(arg0 + 0xEEC) + 0x7A6);
                } else if (*(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) == -1 && (*(u8 **)(arg0 + 0xEEC))[0x7CB] == 1) {
                    if (*(f32 *)(*(u8 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C) + 0x28) > 0.0f) {
                        *(u16 *)(arg0 + 0x4E) = 0x29;
                    } else {
                        *(u16 *)(arg0 + 0x4E) = 0x11;
                    }
                } else if (*(s16 *)(arg0 + 0x4E) != 6) {
                    u8 *pad = *(u8 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C);
                    if (!(*(u32 *)(pad + 0x58) & 0x4000) && *(f32 *)(pad + 0x28) > 0.0f) {
                        *(u16 *)(arg0 + 0x4E) = 5;
                    } else if ((*(u8 **)(arg0 + 0xEEC))[0x7B4] != 0) {
                        *(u16 *)(arg0 + 0x4E) = 0x1C;
                    }
                }
            }
        }
        MoveAnim_Check(arg0);
    }
    fn_800A5C64(arg0);
    anim = *(s16 *)(arg0 + 0x4E);
    if (anim == 6 ||
        ((*(u32 *)(*(u8 **)(arg0 + 0x64) + 4) & 0x20) && (anim == 0x2C || anim == 0x5A || anim == 0x5B)) ||
        (*(s16 *)(arg0 + 0x1074) == 0x4A && (*(u8 **)(arg0 + 0xEEC))[0x7B4] == 0 && anim == 0x54)) {
        *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x778) += lbl_80408E9C;
    } else {
        *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x778) = 0.0f;
    }

    if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x6BC) > 0.0f &&
        (*(s32 *)((u8 *)lbl_80409410 + 0x19C) != 9 || *(s8 *)(arg0 + 0x284) != -1)) {
        s32 sfx;
        if (*(s16 *)(arg0 + 0x1074) == 0x71) {
            sfx = PauseMenu_HandleEntry1(lbl_801A9668);
        } else if (*(u32 *)(*(u8 **)(arg0 + 0x64) + 4) & 4) {
            sfx = PauseMenu_HandleEntry1(lbl_801A967C);
        } else {
            sfx = PauseMenu_HandleEntry1(lbl_801A9688);
        }
        fn_8006DE88(sfx, arg0 + 0x90, *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x6BC));
    }

    if (arg0[0x28F] == 0 && (*(u8 **)(arg0 + 0xEEC))[0x7D5] == 0) {
        if ((arg0[0x45] == 0 &&
             (*(s16 *)(arg0 + 0x4A) == 0x11 || *(s16 *)(arg0 + 0x4A) == 0x4E ||
              *(s16 *)(arg0 + 0x4A) == 0x5D || *(s16 *)(arg0 + 0x4A) == 0x29)) ||
            (arg0[0x45] != 0 &&
             (*(s16 *)(arg0 + 0x46) == 0x11 || *(s16 *)(arg0 + 0x46) == 0x4E ||
              *(s16 *)(arg0 + 0x46) == 0x5D || *(s16 *)(arg0 + 0x46) == 0x29))) {
            Vec3_FDDF4 emitPos;
            Vec3_FDDF4 pos;
            pos.x = *(f32 *)(arg0 + 0x1AC);
            pos.y = *(f32 *)(arg0 + 0x1B0) - lbl_80409888 * 0.75f;
            pos.z = *(f32 *)(arg0 + 0x1B4);
            emitPos = pos;
            AddGameDebrisMom(
                *(s32 *)((u8 *)lbl_80409410 + 0x1B8),
                0x33,
                (s32)&emitPos,
                ParticlesPerSecond(96.0f, lbl_80408E9C),
                NULL
            );
            fn_8006DCD4((s32 *)"Yoda_HoverLp", arg0 + 0x90);
        }
    }
}

void fn_800FE2A0(u8 *actor)
{
    u8 *motion = *(u8 **)(actor + 0xEEC);
    u8 *pad = *(u8 **)(motion + 0x61C);
    s32 pressed = *(s32 *)(pad + 8);
    s32 held = *(s32 *)(pad + 4);
    s32 held40 = held & 0x40;
    s32 pressed40 = pressed & 0x40;
    s32 pressed20 = pressed & 0x20;
    s32 held20 = held & 0x20;

    UpdateMotionTimers(actor, MOTION_FN_800FE2A0);
    JumpCode(actor, pressed20, held20, 9, pressed40, held40, -1);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
    FallLandCode(actor);
}

void Animate_GUNGAN(void *arg0) {
    s16 temp_r11_2;
    s32 var_r10;
    u8 temp_r0;
    s8 temp_r0_2;
    void *temp_r10;
    void *temp_r11;
    void *temp_r9;
    void *temp_r9_2;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    temp_r0 = (*(u8 *)((s8 *)(temp_r9) + (0x7DF)));
    if ((s8) temp_r0 == 0x19) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else if ((s8) temp_r0 == 0x20) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2FU;
    } else {
        fn_800FC4F4(arg0);
        temp_r0_2 = (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF)));
        if (temp_r0_2 == 0) {
            JumpAnimCode(arg0);
        } else {
            var_r10 = 0;
            if ((lbl_80409740[temp_r0_2] & 8) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x18))) != 0)) {
                var_r10 = 1;
            }
            if (var_r10 != 0) {
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6U;
            } else if ((LandAnimCode(arg0) == 0) && ((s16) (*(u16 *)((s8 *)(arg0) + (0x4E))) != 6)) {
                temp_r11 = (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C)));
                if (!((*(s32 *)((s8 *)(temp_r11) + (0x58))) & 0x4000) && ((*(f32 *)((s8 *)(temp_r11) + (0x28))) > lbl_801A96F4[0])) {
                    MoveAnim_Manage(arg0, 1, 0);
                }
            }
        }
        MoveAnim_Check(arg0);
    }
    fn_800A5C64(arg0);
    temp_r11_2 = (s16) (*(u16 *)((s8 *)(arg0) + (0x4E)));
    if ((temp_r11_2 == 6) || (((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x20) && ((temp_r11_2 == 0x2C) || (temp_r11_2 == 0x5A) || (temp_r11_2 == 0x5B))) || ((temp_r10 = (*(void **)((s8 *)(arg0) + (0xEEC))), (((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x4A) != 0)) && ((s32) (*(u8 *)((s8 *)(temp_r10) + (0x7B4))) == 0) && (temp_r11_2 == 0x54))) {
        temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(f32 *)((s8 *)(temp_r9_2) + (0x778))) = (f32) ((*(f32 *)((s8 *)(temp_r9_2) + (0x778))) + lbl_80408E9C);
        return;
    }
    (*(f32 *)((s8 *)(temp_r10) + (0x778))) = (f32) lbl_801A96F4[0];
}

/* Retail .rodata 0x801A96EC..0x801A9708 (stripped/unmatched pool). */
static const u32 unk_801A96EC[7] = {
    0, 0x41000000, 0, 0x52324432, 0x30310000, 0, 0x41000000,
};

void Move_ASTROMECH(u8 *actor)
{
    f32 timer;
    f32 zero;
    s32 pressed;
    s32 held;
    s32 heldJump;
    s32 actionButtons;
    s32 pressedJump;
    u8 *motion = *(u8 **)(actor + 0xEEC);
    u8 *timerMotion;
    u8 *pad = *(u8 **)(motion + 0x61C);

    pressed = *(s32 *)(pad + 8);
    held = *(s32 *)(pad + 4);
    motion[0x7B4] = 0;
    heldJump = held & 0x20;
    pressedJump = pressed & 0x20;
    actionButtons = pressed & 0xC0;
    *(s32 *)(actor + 0xF24) &= ~0x10000000;

    UpdateMotionTimers(actor, MOTION_ASTROMECH);
    JumpCode(actor, pressedJump, heldJump, 4, 0, 0, -1);
    InterfaceCode(actor, actionButtons, 0x10);
    ZapCode(actor, actionButtons);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
    FallLandCode(actor);

    timerMotion = *(u8 **)(actor + 0xEEC);
    zero = lbl_801A9700[0];
    timer = *(f32 *)(timerMotion + 0x77C);
    if (timer > zero) {
        *(f32 *)(timerMotion + 0x77C) = timer - lbl_80408E9C;
        if (!(*(f32 *)(*(u8 **)(actor + 0xEEC) + 0x77C) <= zero)) {
            return;
        }
        fn_8006DCD4(lbl_801A96F8, actor + 0x90);
    }
    *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x77C) = (f32)qrand() * 1.5259022e-05f * 10.0f + 20.0f;
}

void PostAnimate_ASTROMECH(void *arg0) {
    f32 var_f1;
    s32 temp_r3;
    void *temp_r9;
    void *temp_r9_2;

    if ((s32) (*(u8 *)((s8 *)(arg0) + (0x28F))) == 0) {
        temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        if (((s32) (*(u8 *)((s8 *)(temp_r9) + (0x7DF))) == 0) && ((s32) (*(u8 *)((s8 *)(arg0) + (0x28C))) != 0) && ((s32) (*(u8 *)((s8 *)(arg0) + (0x290))) != 0)) {
            if ((s32) (*(u8 *)((s8 *)(temp_r9) + (0x7CB))) == 3) {
                if ((*(s32 *)((s8 *)((*(void **)((s8 *)(temp_r9) + (0x61C)))) + (4))) & 0x20) {
                    var_f1 = lbl_801A9734[0];
                    goto block_8;
                }
                goto block_17;
            }
            var_f1 = lbl_801A9738[0];
block_8:
            temp_r3 = ParticlesPerFrame(var_f1, lbl_80408E9C);
            if (temp_r3 > 0) {
                if ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0x1C))) != 0) {
                    AddGameDebrisRot((*(s32 *)((s8 *)(lbl_80409410) + (0x1B8))), 0xA, (*(void **)((s8 *)(arg0) + (0xEEC))) + 0x244, temp_r3, 0x71C7, (*(u16 *)((s8 *)(arg0) + (0x1066))), lbl_80409410);
                }
                if ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0x20))) != 0) {
                    AddGameDebrisRot((*(s32 *)((s8 *)(lbl_80409410) + (0x1B8))), 0xA, (*(void **)((s8 *)(arg0) + (0xEEC))) + 0x284, temp_r3, 0x8E38, (*(u16 *)((s8 *)(arg0) + (0x1066))), lbl_80409410);
                }
            }
            fn_8006DD1C(lbl_801A9720, arg0 + 0x90, ((s32) (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7CB))) == 3) ? lbl_801A973C[0] : lbl_801A9738[0]);
            return;
        }
    }
block_17:
    if ((s32) (*(u8 *)((s8 *)(arg0) + (0x285))) != 0) {
        temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        if (((s8) (*(u8 *)((s8 *)(temp_r9_2) + (0x7DF))) == -1) && ((*(f32 *)((s8 *)((*(void **)((s8 *)(temp_r9_2) + (0x61C)))) + (0x28))) > lbl_801A9740[0])) {
            fn_8006DCD4(lbl_801A972C, arg0 + 0x90);
        }
    }
}

void fn_800FEBEC(s32 arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f13;
    s16 temp_r4_2;
    void *temp_r11;
    void *temp_r11_2;
    void *temp_r11_3;
    void *temp_r4;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;

    ResetCode((u8 *)arg0);
    ApplyGravity((u8 *)arg0, NULL, lbl_801A9744[0], lbl_801A9748[0], NULL);
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7B4))) = 1;
    temp_r11 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    (*(s32 *)((s8 *)(arg0) + (0xF24))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0xF24))) | 0x10000000);
    if ((s32) (*(u8 *)((s8 *)(temp_r11) + (0x7DF))) == 0x19) {
        (*(f32 *)((s8 *)(temp_r11) + (0x714))) = (f32) ((*(f32 *)((s8 *)(temp_r11) + (0x714))) - lbl_80408E9C);
        temp_r11_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        temp_f0 = (*(f32 *)((s8 *)(temp_r11_2) + (0x714)));
        if ((temp_f0 <= lbl_801A9744[0])) {
            *(s8 *)((s8 *)temp_r11_2 + 0x7DF) = -1;
        }
    }
    temp_r11_3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if (*(u8 *)((s8 *)temp_r11_3 + 0x7DF) == 0x26) {
        f32 zero;
        temp_f13 = *(f32 *)((s8 *)temp_r11_3 + 0x714);
        zero = lbl_801A9744[0];
        do {
            if (temp_f13 > zero) {
                *(f32 *)((s8 *)temp_r11_3 + 0x714) = temp_f13 - lbl_80408E9C;
            }
        } while (0);
        temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        if (*(f32 *)((s8 *)temp_r9 + 0x714) <= zero && *(u8 *)((s8 *)arg0 + 0x285) != 0) {
            *(s8 *)((s8 *)temp_r9 + 0x7DF) = -1;
            *(f32 *)((s8 *)arg0 + 0x78) = zero;
            *(f32 *)((s8 *)arg0 + 0x80) = zero;
        }
    }
    ForcedBackCode((void *) arg0);
    TubeCode((void *) arg0);
    temp_r4 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if (*(u8 *)((s8 *)temp_r4 + 0x7DF) == 0x1B) {
        temp_r4_2 = *(s16 *)((s8 *)temp_r4 + 0x7A6);
        if (((s32 *)*(s32 *)((s8 *)*(void **)((s8 *)arg0 + 0x60) + 0xC))[temp_r4_2] == 0 || AnimPlaying((struct socksys_b_s *)(arg0 + 8), temp_r4_2, 1, 0) != 0) {
            temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
            *(f32 *)((s8 *)temp_r9_2 + 0x714) = *(f32 *)((s8 *)temp_r9_2 + 0x714) - lbl_80408E9C;
            temp_r9_3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
            if (*(f32 *)((s8 *)temp_r9_3 + 0x714) <= lbl_801A9744[0]) {
                *(s8 *)((s8 *)temp_r9_3 + 0x7DF) = -1;
            } else if ((u32)(*(u16 *)((s8 *)arg0 + 0x1074) - 0x1D) <= 1U) {
                SetProtocolDroidDeactivatedAction((void *)arg0);
            }
        }
    }
    ShootCode((void *) arg0, (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C)))) + (8))) & 0x40, 0, 0, 0, 0);
    if ((s16) (*(u16 *)((s8 *)(arg0) + (0x1074))) == 0x3F) {
        CommunicateCode((u8 *)arg0, (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C)))) + (8))) & 0x80);
    }
    if ((*(s32 *)((s8 *)(arg0) + (0x20C))) & 0x01000000) {
        ForceCode((void *) arg0, 0, 0, -1, 0);
    }
    FallLandCode((void *) arg0);
}

void Animate_BATTLEDROID(void *arg0) {
    s16 temp_r11_2;
    s32 var_r10;
    u8 temp_r0;
    s8 temp_r0_2;
    u8 temp_r0_3;
    void *temp_r10;
    void *temp_r11;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *temp_r9_4;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    temp_r0 = (*(u8 *)((s8 *)(temp_r9) + (0x7DF)));
    if (((s8) temp_r0 == 0x19) || ((s8) temp_r0 == 0x1B)) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else if ((s8) temp_r0 == 0x1E) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x1BU;
    } else if (((s8) temp_r0 == 0x20) || (((s32) (*(s32 *)((s8 *)(arg0) + (0xEF8))) != 0) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0xBC))) != 0))) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2FU;
    } else {
        fn_800FC4F4(arg0);
        temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        temp_r0_2 = (*(s8 *)((s8 *)(temp_r9_2) + (0x7DF)));
        if (temp_r0_2 == 0xB) {
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9_2) + (0x79C)));
        } else {
            var_r10 = 0;
            if ((lbl_80409740[temp_r0_2] & 8) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x18))) != 0)) {
                var_r10 = 1;
            }
            if (var_r10 != 0) {
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6U;
            } else {
                temp_r9_3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
                temp_r0_3 = (*(u8 *)((s8 *)(temp_r9_3) + (0x7DF)));
                if ((s8) temp_r0_3 == 8) {
                    (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x13U;
                } else if ((s8) temp_r0_3 == 7) {
                    (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x12U;
                } else if ((s16) (*(u16 *)((s8 *)(arg0) + (0x4E))) != 6) {
                    temp_r11 = (*(void **)((s8 *)(temp_r9_3) + (0x61C)));
                    if (!((*(s32 *)((s8 *)(temp_r11) + (0x58))) & 0x4000) && ((*(f32 *)((s8 *)(temp_r11) + (0x28))) > lbl_801A974C[0])) {
                        MoveAnim_Manage(arg0, 1, 0);
                    }
                }
            }
        }
        MoveAnim_Check(arg0);
    }
    fn_800A5C64(arg0);
    temp_r11_2 = (s16) (*(u16 *)((s8 *)(arg0) + (0x4E)));
    if ((temp_r11_2 == 6) || (((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x20) && ((temp_r11_2 == 0x2C) || (temp_r11_2 == 0x5A) || (temp_r11_2 == 0x5B))) || ((temp_r10 = (*(void **)((s8 *)(arg0) + (0xEEC))), (((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x4A) != 0)) && ((s32) (*(u8 *)((s8 *)(temp_r10) + (0x7B4))) == 0) && (temp_r11_2 == 0x54))) {
        temp_r9_4 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(f32 *)((s8 *)(temp_r9_4) + (0x778))) = (f32) ((*(f32 *)((s8 *)(temp_r9_4) + (0x778))) + lbl_80408E9C);
        return;
    }
    (*(f32 *)((s8 *)(temp_r10) + (0x778))) = (f32) lbl_801A974C[0];
}

void fn_800FF014(u8 *actor)
{
    UpdateMotionTimers(actor, MOTION_FN_800FF014);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
    FallLandCode(actor);
}

void Animate_PKDROID(void *arg0) {
    s16 temp_r11_2;
    s32 var_r10;
    s8 temp_r0;
    void *temp_r10;
    void *temp_r11;
    void *temp_r9;
    void *temp_r9_2;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    temp_r0 = (*(s8 *)((s8 *)(temp_r9) + (0x7DF)));
    if ((temp_r0 == 0x19) || (temp_r0 == 0x1B)) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else if (temp_r0 == 0x20) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2FU;
    } else {
        var_r10 = 0;
        if ((lbl_80409740[temp_r0] & 8) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x18))) != 0)) {
            var_r10 = 1;
        }
        if (var_r10 != 0) {
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6U;
        } else if (((*(s32 *)((s8 *)(arg0) + (0xEF8))) != 0) && ((*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0xBC))) != 0)) {
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2FU;
        } else {
            fn_800FC4F4(arg0);
            if ((s16) (*(u16 *)((s8 *)(arg0) + (0x4E))) != 6) {
                temp_r11 = (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C)));
                if (!((*(s32 *)((s8 *)(temp_r11) + (0x58))) & 0x4000) && ((*(f32 *)((s8 *)(temp_r11) + (0x28))) > lbl_801A9758[0])) {
                    MoveAnim_Manage(arg0, 1, 0);
                }
            }
            MoveAnim_Check(arg0);
        }
    }
    fn_800A5C64(arg0);
    temp_r11_2 = (s16) (*(u16 *)((s8 *)(arg0) + (0x4E)));
    if ((temp_r11_2 == 6) || (((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x20) && ((temp_r11_2 == 0x2C) || (temp_r11_2 == 0x5A) || (temp_r11_2 == 0x5B))) || ((temp_r10 = (*(void **)((s8 *)(arg0) + (0xEEC))), (((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x4A) != 0)) && ((s32) (*(u8 *)((s8 *)(temp_r10) + (0x7B4))) == 0) && (temp_r11_2 == 0x54))) {
        temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(f32 *)((s8 *)(temp_r9_2) + (0x778))) = (f32) ((*(f32 *)((s8 *)(temp_r9_2) + (0x778))) + lbl_80408E9C);
        return;
    }
    (*(f32 *)((s8 *)(temp_r10) + (0x778))) = (f32) lbl_801A9758[0];
}

void Animate_DROIDEKA(void *arg0) {
    f32 temp_f11;
    s16 temp_r11_3;
    s32 var_r10;
    s8 temp_r0;
    s8 temp_r0_2;
    s8 temp_r0_3;
    void *temp_r10;
    void *temp_r11;
    void *temp_r11_2;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *temp_r9_4;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    temp_r0 = (*(s8 *)((s8 *)(temp_r9) + (0x7DF)));
    if ((temp_r0 == 0x19) || (temp_r0 == 0x1B)) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else if (temp_r0 == 0x20) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2FU;
    } else if (((*(s32 *)((s8 *)(arg0) + (0xEF8))) != 0) && ((*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0xBC))) != 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2FU;
    } else {
        fn_800FC4F4(arg0);
        temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        temp_r0_2 = (*(s8 *)((s8 *)(temp_r9_2) + (0x7DF)));
        if (temp_r0_2 == 0xB) {
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9_2) + (0x79C)));
        } else {
            var_r10 = 0;
            if ((lbl_80409740[temp_r0_2] & 8) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x18))) != 0)) {
                var_r10 = 1;
            }
            if (var_r10 != 0) {
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6U;
            } else {
                temp_r9_3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
                temp_r0_3 = (*(s8 *)((s8 *)(temp_r9_3) + (0x7DF)));
                if (temp_r0_3 == 0x11) {
                    (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x27U;
                } else if (temp_r0_3 == 0x10) {
                    (*(u16 *)((s8 *)(arg0) + (0x4E))) = 4U;
                } else if ((s16) (*(u16 *)((s8 *)(arg0) + (0x4E))) != 6) {
                    temp_r11 = (*(void **)((s8 *)(temp_r9_3) + (0x61C)));
                    if (!((*(s32 *)((s8 *)(temp_r11) + (0x58))) & 0x4000)) {
                        temp_f11 = (*(f32 *)((s8 *)(temp_r11) + (0x28)));
                        if (temp_f11 > lbl_801A9764[0]) {
                            temp_r11_2 = (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (0x20)));
                            if (temp_f11 <= (((*(f32 *)((s8 *)(temp_r11_2) + (0x10))) + (*(f32 *)((s8 *)(temp_r11_2) + (0x14)))) * lbl_801A9768[0])) {
                                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 5U;
                            } else {
                                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0;
                            }
                        }
                    }
                }
            }
        }
        MoveAnim_Check(arg0);
    }
    fn_800A5C64(arg0);
    temp_r11_3 = (s16) (*(u16 *)((s8 *)(arg0) + (0x4E)));
    if ((temp_r11_3 == 6) || (((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x20) && ((temp_r11_3 == 0x2C) || (temp_r11_3 == 0x5A) || (temp_r11_3 == 0x5B))) || ((temp_r10 = (*(void **)((s8 *)(arg0) + (0xEEC))), (((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x4A) != 0)) && ((s32) (*(u8 *)((s8 *)(temp_r10) + (0x7B4))) == 0) && (temp_r11_3 == 0x54))) {
        temp_r9_4 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(f32 *)((s8 *)(temp_r9_4) + (0x778))) = (f32) ((*(f32 *)((s8 *)(temp_r9_4) + (0x778))) + lbl_80408E9C);
        return;
    }
    (*(f32 *)((s8 *)(temp_r10) + (0x778))) = (f32) lbl_801A9764[0];
}

void Move_JEDISTARFIGHTER(u8 *actor)
{
    u8 *motion;
    u8 *clamp_motion;
    u8 *state_motion;
    u8 *refreshed;
    u8 *timer_motion;
    u8 *mode_motion;
    u8 *reset_motion;
    u8 *toggle_motion;
    const volatile s32 *pad;
    u32 raw_held;
    u32 raw_pressed;
    s32 pressed;
    s32 held;
    s32 trigger;
    s32 one;
    f32 zero;
    f32 time19;
    f32 timer;
    f32 time708;
    f32 reset;
    f32 step;
    f32 limit;

    ResetCode(actor);
    ApplyGravity(actor, NULL, lbl_801A9794[0], lbl_801A9794[0], NULL);
    state_motion = *(u8 **)(actor + 0xEEC);
    if (state_motion[0x7DF] == 0x19) {
        *(f32 *)(state_motion + 0x714) -= lbl_80408E9C;
        refreshed = *(u8 **)(actor + 0xEEC);
        time19 = *(f32 *)(refreshed + 0x714);
        if (time19 <= lbl_801A9794[0]) {
            ((s8 *)refreshed)[0x7DF] = -1;
        }
    }

    timer_motion = *(u8 **)(actor + 0xEEC);
    pad = *(const volatile s32 **)(timer_motion + 0x61C);
    /* Sample the held and pressed words in the order used by the retail input path. */
    raw_held = pad[1];
    zero = lbl_801A9794[0];
    timer = *(f32 *)(timer_motion + 0x6E0);
    reset = lbl_801A9798[0];
    raw_pressed = pad[2];
    held = raw_held & 0x40;
    pressed = raw_pressed & 0x40;
    if (timer > zero) {
        *(f32 *)(timer_motion + 0x6E0) = timer - lbl_80408E9C;
    }

    mode_motion = *(u8 **)(actor + 0xEEC);
    if (mode_motion[0x7E0] == 6 && actor[0x28F] == 0) {
        trigger = 0;
        if (pressed != 0 || (held != 0 && *(f32 *)(mode_motion + 0x6E0) <= zero)) {
            trigger = 1;
        }
        if (trigger != 0) {
            one = 1;
            NewBuzzFrames((*(s32 **)(*(u8 **)(actor + 0xEEC) + 0x61C))[0], 1);
            (*(u8 **)(actor + 0xEEC))[0x7BC] = one;
            (*(u8 **)(actor + 0xEEC))[0x7C5] = one;
            *(s32 *)(actor + 0xF24) |= 0x80000;
            reset_motion = *(u8 **)(actor + 0xEEC);
            *(f32 *)(reset_motion + 0x6E0) = reset;
            toggle_motion = *(u8 **)(actor + 0xEEC);
            toggle_motion[0x7DC] = toggle_motion[0x7DC] == 0;
        }
    }

    if (*(s32 *)((u8 *)lbl_80409410 + 0x198) == 0x1D && lbl_8040B068 == 1) {
        step = lbl_80408E9C * lbl_801A979C[0];
    } else {
        step = lbl_80408E9C;
    }

    motion = *(u8 **)(actor + 0xEEC);
    limit = lbl_801A97A0[0];
    time708 = *(f32 *)(motion + 0x708);
    if (time708 > limit) {
        *(f32 *)(motion + 0x708) = time708 - step;
        clamp_motion = *(u8 **)(actor + 0xEEC);
        if (!(*(f32 *)(clamp_motion + 0x708) < limit)) {
            goto catch_up;
        }
        goto clamp;
    } else if (time708 < limit) {
        *(f32 *)(motion + 0x708) = time708 + step;
        clamp_motion = *(u8 **)(actor + 0xEEC);
        if (*(f32 *)(clamp_motion + 0x708) > limit) {
clamp:
            *(f32 *)(clamp_motion + 0x708) = limit;
        }
    }

catch_up:
    CatchUpCode(actor, 0, lbl_801A97A4[0], lbl_801A97A8[0]);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
        if (*(s32 *)(actor + 0x20C) & 0x01000000) {
            if (*(s32 *)((u8 *)lbl_80409410 + 0x198) == 0x56) {
                fn_8006DCD4(lbl_801A976C, actor + 0x90);
            } else {
                fn_8006DCD4(lbl_801A9784, actor + 0x90);
            }
        }
    }
}

void fn_800FF9FC(u8 *actor)
{
    f32 timer19;
    f32 timer26;
    u8 *refreshed19;
    u8 *motion26;
    u8 *motion19;
    u8 *refreshed26;

    u8 *motion = *(u8 **)(actor + 0xEEC);
    const s32 *pad = *(s32 **)(motion + 0x61C);
    s32 pressed = pad[2];
    s32 held = pad[1];
    s32 pressedAttack;
    s32 heldJump;
    s32 pressedJump;

    motion[0x7B4] = 0;
    heldJump = held & 0x20;
    pressedJump = pressed & 0x20;
    pressedAttack = pressed & 0xC0;
    *(u32 *)(actor + 0xF24) &= ~0x10000000u;
    ResetCode(actor);
    ApplyGravity(actor, NULL,
                 lbl_801A97AC[0],
                 lbl_801A97B0[0], NULL);

    motion19 = *(u8 **)(actor + 0xEEC);
    if (motion19[0x7DF] == 0x19) {
        *(f32 *)(motion19 + 0x714) -= lbl_80408E9C;
        refreshed19 = *(u8 **)(actor + 0xEEC);
        timer19 = *(f32 *)(refreshed19 + 0x714);
        if (timer19 <= lbl_801A97AC[0]) {
            ((s8 *)refreshed19)[0x7DF] = -1;
        }
    }

    motion26 = *(u8 **)(actor + 0xEEC);
    if (motion26[0x7DF] == 0x26) {
        f32 zero;
        timer26 = *(f32 *)(motion26 + 0x714);
        zero = lbl_801A97AC[0];
        do {
            if (timer26 > zero) {
                *(f32 *)(motion26 + 0x714) = timer26 - lbl_80408E9C;
            }
        } while (0);
        refreshed26 = *(u8 **)(actor + 0xEEC);
        if (*(f32 *)(refreshed26 + 0x714) <= zero && actor[0x285] != 0) {
            ((s8 *)refreshed26)[0x7DF] = -1;
            *(f32 *)(actor + 0x80) = *(f32 *)(actor + 0x78) = zero;
        }
    }

    ForcedBackCode(actor);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
    TubeCode(actor);
    JumpCode(actor, pressedJump, heldJump, 0, 0, 0, -1);
    TeleportCode(actor, pressedAttack);
    FallLandCode(actor);
}

void Animate_BOY(void *arg0) {
    s16 temp_r11_2;
    s32 var_r10;
    u8 temp_r0;
    s8 temp_r0_2;
    void *temp_r10;
    void *temp_r11;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    temp_r0 = (*(u8 *)((s8 *)(temp_r9) + (0x7DF)));
    if ((s8) temp_r0 == 0x19) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else if ((s8) temp_r0 == 0x20) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2FU;
    } else {
        fn_800FC4F4(arg0);
        temp_r0_2 = (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF)));
        if (temp_r0_2 == 0) {
            JumpAnimCode(arg0);
        } else {
            var_r10 = 0;
            if ((lbl_80409740[temp_r0_2] & 8) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x18))) != 0)) {
                var_r10 = 1;
            }
            if (var_r10 != 0) {
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6U;
            } else if (LandAnimCode(arg0) == 0) {
                temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
                if ((s32) (*(u8 *)((s8 *)(temp_r9_2) + (0x7DF))) == 0x12) {
                    if ((s32) (*(u8 *)((s8 *)(temp_r9_2) + (0x7CA))) == 1) {
                        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x30U;
                    } else {
                        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x31U;
                    }
                } else if ((s16) (*(u16 *)((s8 *)(arg0) + (0x4E))) != 6) {
                    temp_r11 = (*(void **)((s8 *)(temp_r9_2) + (0x61C)));
                    if (!((*(s32 *)((s8 *)(temp_r11) + (0x58))) & 0x4000) && ((*(f32 *)((s8 *)(temp_r11) + (0x28))) > lbl_801A97B4[0])) {
                        if ((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x35) {
                            (*(u16 *)((s8 *)(arg0) + (0x4E))) = 4U;
                        } else {
                            MoveAnim_Manage(arg0, 1, 0);
                        }
                    }
                }
            }
        }
        MoveAnim_Check(arg0);
    }
    fn_800A5C64(arg0);
    temp_r11_2 = (s16) (*(u16 *)((s8 *)(arg0) + (0x4E)));
    if ((temp_r11_2 == 6) || (((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x20) && ((temp_r11_2 == 0x2C) || (temp_r11_2 == 0x5A) || (temp_r11_2 == 0x5B))) || ((temp_r10 = (*(void **)((s8 *)(arg0) + (0xEEC))), (((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x4A) != 0)) && ((s32) (*(u8 *)((s8 *)(temp_r10) + (0x7B4))) == 0) && (temp_r11_2 == 0x54))) {
        temp_r9_3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(f32 *)((s8 *)(temp_r9_3) + (0x778))) = (f32) ((*(f32 *)((s8 *)(temp_r9_3) + (0x778))) + lbl_80408E9C);
        return;
    }
    (*(f32 *)((s8 *)(temp_r10) + (0x778))) = (f32) lbl_801A97B4[0];
}

void Move_PROTOCOL(u8 *actor)
{
    UpdateMotionTimers(actor, MOTION_PROTOCOL);
    InterfaceCode(actor, *(s32 *)(*(u8 **)(*(u8 **)(actor + 0xEEC) + 0x61C) + 8) & 0xC0, 0x410);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
    FallLandCode(actor);
}

void Animate_PROTOCOL(void *arg0) {
    s16 temp_r11_2;
    s32 var_r30;
    s32 var_r8;
    s8 temp_r0;
    void *temp_r10;
    void *temp_r10_2;
    void *temp_r11;
    void *temp_r9;
    void *temp_r9_2;

    var_r30 = 0;
    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    temp_r0 = (*(s8 *)((s8 *)(temp_r9) + (0x7DF)));
    if (temp_r0 == 0x19) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else if (temp_r0 == 0x1B) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else if (temp_r0 == 0x20) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2F;
    } else if ((*(s32 *)((s8 *)(arg0) + (0xEF8))) != 0) {
        switch ((*(u8 *)((s8 *)(temp_r9) + (0x7D7)))) {
        case 1:
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x5B;
            break;
        case 2:
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x5A;
            break;
        case 3:
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2C;
            break;
        default:
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6;
            break;
        }
    } else {
        fn_800FC4F4(arg0);
        if ((s16) (*(u16 *)((s8 *)(arg0) + (0x4E))) == 6) {
            switch ((*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7D7)))) {
            case 1:
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x5B;
                break;
            case 2:
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x5A;
                break;
            case 3:
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2C;
                break;
            default:
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6;
                break;
            }
            var_r30 = 1;
        } else {
            switch ((*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7D7)))) {
            case 1:
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0xA;
                break;
            case 2:
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x16;
                break;
            case 3:
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x11;
                break;
            default:
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 1;
                break;
            }
        }
        var_r8 = 0;
        if ((lbl_80409740[(*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF)))] & 8) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x18))) != 0)) {
            var_r8 = 1;
        }
        if (var_r8 != 0) {
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6;
        } else {
            temp_r11 = (*(void **)((s8 *)(arg0) + (0xEEC)));
            if ((s32) (*(u8 *)((s8 *)(temp_r11) + (0x7DF))) == 0xC) {
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = (*(u16 *)((s8 *)(temp_r11) + (0x7A6)));
            } else if (var_r30 == 0) {
                temp_r10 = (*(void **)((s8 *)(temp_r11) + (0x61C)));
                if (!((*(s32 *)((s8 *)(temp_r10) + (0x58))) & 0x4000) && ((*(f32 *)((s8 *)(temp_r10) + (0x28))) > lbl_801A97C0[0])) {
                    switch ((*(u8 *)((s8 *)(temp_r11) + (0x7D7)))) {
                    case 1:
                        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x21;
                        break;
                    case 2:
                        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x1A;
                        break;
                    case 3:
                        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 4;
                        break;
                    default:
                        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0;
                        break;
                    }
                }
            }
        }
    }
    fn_800A5C64(arg0);
    temp_r11_2 = (s16) (*(u16 *)((s8 *)(arg0) + (0x4E)));
    if ((temp_r11_2 == 6) || (((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x20) && ((temp_r11_2 == 0x2C) || (temp_r11_2 == 0x5A) || (temp_r11_2 == 0x5B))) || ((temp_r10_2 = (*(void **)((s8 *)(arg0) + (0xEEC))), (((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x4A) != 0)) && ((s32) (*(u8 *)((s8 *)(temp_r10_2) + (0x7B4))) == 0) && (temp_r11_2 == 0x54))) {
        temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(f32 *)((s8 *)(temp_r9_2) + (0x778))) = (f32) ((*(f32 *)((s8 *)(temp_r9_2) + (0x778))) + lbl_80408E9C);
        return;
    }
    (*(f32 *)((s8 *)(temp_r10_2) + (0x778))) = (f32) lbl_801A97C0[0];
}

void Move_STAP(u8 *actor)
{
    f32 timer19;
    f32 timer26;
    f32 remaining;
    f32 zero;
    s32 buttons;
    u8 state;
    s32 mask80;
    s32 mask40;
    u8 *motion;
    u8 *refreshedMotion;
    u8 *remainingMotion;
    u8 *pad;

    motion = *(u8 **)(actor + 0xEEC);
    pad = *(u8 **)(motion + 0x61C);
    buttons = *(s32 *)(pad + 8);
    mask40 = buttons & 0x40;
    mask80 = buttons & 0x80;
    ResetCode(actor);
    ApplyGravity(actor, NULL, lbl_8040988C, lbl_801A97C4[0], NULL);
    (*(u8 **)(actor + 0xEEC))[0x7B4] = 1;
    ;
    ;
    refreshedMotion = actor + 0xF24;
    *(s32 *)refreshedMotion |= 0x10000000;
    if ((*(u8 **)(actor + 0xEEC))[0x7DF] == 0x19) {
        *(f32 *)((*(u8 **)(actor + 0xEEC)) + 0x714) = *(f32 *)((*(u8 **)(actor + 0xEEC)) + 0x714) - lbl_80408E9C;
        refreshedMotion = *(u8 **)(actor + 0xEEC);
        timer19 = *(f32 *)(refreshedMotion + 0x714);
        if (timer19 <= lbl_801A97C8[0]) {
            ((s8 *)refreshedMotion)[0x7DF] = -1;
        }
    }
    motion = *(u8 **)(actor + 0xEEC);
    if (motion[0x7DF] == 0x26) {
        timer26 = *(f32 *)(motion + 0x714);
        zero = lbl_801A97C8[0];
        do {
            if (timer26 > zero) {
                *(f32 *)(motion + 0x714) = timer26 - lbl_80408E9C;
            }
        } while (0);
        remainingMotion = *(u8 **)(actor + 0xEEC);
        remaining = *(f32 *)(remainingMotion + 0x714);
        if (remaining <= zero && actor[0x285] != 0) {
            ((s8 *)remainingMotion)[0x7DF] = -1;
            *(f32 *)(actor + 0x78) = zero;
            *(f32 *)(actor + 0x80) = zero;
        }
    }
    ForcedBackCode(actor);
    timer26 = timer26;
    ShootCode(actor, mask40, mask80, 0, 0, 1);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
}

void PodCollisionCode(void *arg0) {
    f32 temp_f13;
    f32 temp_f13_2;
    void *temp_r11;
    void *temp_r3;
    void *temp_r9;

    if (!(lbl_803E8420[0] < lbl_801A97D8[0]) && ((s8) (*(u8 *)((s8 *)(arg0) + (0x284))) != -1) && ((*(s32 *)((s8 *)(arg0) + (0x20C))) & 0x01000000) && ((s32) (*(u8 *)((s8 *)(arg0) + (0x107C))) != 0)) {
        temp_f13 = (*(f32 *)((s8 *)(arg0) + (0x648)));
        if ((temp_f13 <= lbl_801A97DC[0]) && (temp_f13 >= lbl_801A97E0[0])) {
            temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
            temp_f13_2 = (lbl_801A97D8[0] / (*(f32 *)((s8 *)(temp_r9) + (0x824)))) * (*(f32 *)((s8 *)(temp_r9) + (0x828)));
            lbl_8040A71C = temp_f13_2;
            if (temp_f13_2 < lbl_801A97D8[0]) {
                if (temp_f13_2 < lbl_80409894) {
                    ObjHitObj(0, arg0, 1);
                }
                temp_r11 = (*(void **)((s8 *)(arg0) + (0xEEC)));
                (*(f32 *)((s8 *)(temp_r11) + (0x708))) = (f32) ((*(f32 *)((s8 *)(temp_r11) + (0x708))) * lbl_801A97E4[0]);
                temp_r3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
                if ((*(f32 *)((s8 *)(temp_r3) + (0x708))) < lbl_80409890) {
                    (*(f32 *)((s8 *)(temp_r3) + (0x708))) = (f32) lbl_80409890;
                }
            }
        }
    }
}

/* Retail .rodata 0x801A971C..0x801A97E8 (stripped/unmatched pool). */
static const u32 unk_801A971C[51] = {
    0, 0x52325468, 0x72757374, 0, 0x52324D6F, 0x76650000, 0x3E800000, 0x3F800000,
    0x3F000000, 0, 0, 0x41000000, 0, 0, 0x41000000, 0,
    0, 0x41000000, 0, 0x3F000000, 0x446F675F, 0x4A656469, 0x53744669, 0x67687465,
    0x72456E67, 0x4C700000, 0x46696768, 0x74657245, 0x6E67696E, 0x65000000, 0, 0x3E99999A,
    0x3E800000, 0x3F800000, 0x3C23D70A, 0x40000000, 0, 0x41000000, 0, 0,
    0x41000000, 0, 0x41000000, 0, 0x53746170, 0x456E674C, 0x70000000, 0x3F800000,
    0x3F12F1AA, 0xBF12F1AA, 0x3F000000,
};

extern f32 lbl_801A9860[];
extern s32 lbl_80313268[];
extern f32 lbl_80409754;
extern s32 lbl_8040AFA8;

void Move_POD(u8 *arg0) {
    f32 hover;
    f32 zero;

    ResetCode(arg0);

    if (arg0 == (u8 *)gPlayerPointers[0] &&
        (*(u32 *)((u8 *)gPlayer1Pointer[0] + 0x20C) & 0x01000000)) {
        f32 distSq = fn_8000CD08((u8 *)gPlayer1Pointer[0] + 0x6C, arg0 + 0x6C, NULL);
        if (distSq < 4.0f) {
            hover = NuSinApprox((s32)((1.0f - NuFsqrt(distSq) * 0.5f) * 16384.0f)) * 0.5f + lbl_80409754;
        } else {
            hover = lbl_80409754;
        }
    } else {
        hover = lbl_80409754;
    }
    ApplyGravity(arg0, NULL, hover, 8.0f, NULL);

    zero = 0.0f;
    (void)zero;
    if ((*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0x19) {
        *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) -= lbl_80408E9C;
        if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) <= lbl_801A9860[0]) {
            *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) = -1;
        }
    }

    {
        s32 heldJump = *(s32 *)(*(u8 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C) + 4) & 0x20;
        if (*(s8 *)(arg0 + 0x284) != -1) {
            f32 target;
            f32 step;
            if (heldJump || ((lbl_80408F00 != -0.1f || lbl_8040AFA8 != 0) && lbl_8040B068 != -1)) {
                target = 1.0f;
            } else {
                target = lbl_80409890;
            }
            target = (lbl_80409874 - target) * *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x774) + target;
            step = lbl_80408E9C * (heldJump ? 5.0f : 3.0f);
            if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x708) > target) {
                *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x708) -= step;
                if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x708) < target) {
                    *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x708) = target;
                }
            } else if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x708) < target) {
                *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x708) += step;
                if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x708) > target) {
                    *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x708) = target;
                }
            }
        }
    }

    PodBoostCode(arg0);
    CatchUpCode(arg0, 0, 0.025f, 3.0f);
    if (*(u32 *)(arg0 + 0x20C) & 0x01000000) {
        ForceCode(arg0, 0, 0, -1, 0);
    }
    PodCollisionCode(arg0);

    if ((*(u8 **)(*(u8 **)(arg0 + 0x64) + 0x20))[0xE5] == 6) {
        if (*(u32 *)(arg0 + 0x20C) & 0x01000000) {
            f32 pitch;
            pitch = -fn_8000ED40(NuSinApprox(*(u16 *)(*(u8 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C) + 0x26))) *
                    (*(f32 *)(*(u8 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C) + 0x28) - 6.0f) / 96.0f;
            pitch += (lbl_8040AFE8 < 1.1f) ? (lbl_8040AFE8 + 1.0f) : 2.0f;
            if (arg0 == (u8 *)gPlayer1Pointer[0]) {
                f32 *p = &lbl_80409898;
                *p += ((pitch * 0.5f - *p) * lbl_80408E9C) * 1.5f;
                fn_8006DD70("PodX_EngAnakin_Lp", arg0 + 0x90, *p);
            } else {
                f32 *p = &lbl_8040989C;
                *p += ((pitch * 0.5f - *p) * lbl_80408E9C) * 1.5f;
                fn_8006DD70("PodX_EngAnakin_Lp", arg0 + 0x90, *p);
            }
        }
    } else {
        f32 *cam = (f32 *)lbl_80313268;
        f32 dot = (*(f32 *)(arg0 + 0x90) - cam[12]) * cam[8] +
                  (*(f32 *)(arg0 + 0x94) - cam[13]) * cam[9] +
                  (*(f32 *)(arg0 + 0x98) - cam[14]) * cam[10];
        if (dot >= 0.0f) {
            switch (*(s16 *)(arg0 + 0x1074)) {
            case 0x28:
                fn_8006DCD4((s32 *)"PodX_EngSebulba_Lp", arg0 + 0x90);
                break;
            default:
                fn_8006DCD4((s32 *)"PodX_EngGeneric1_Lp", arg0 + 0x90);
                break;
            case 0x29:
            case 0x83:
                fn_8006DCD4((s32 *)"PodX_EngGeneric2_Lp", arg0 + 0x90);
                break;
            case 0x84:
                fn_8006DCD4((s32 *)"PodX_EngGeneric3_Lp", arg0 + 0x90);
                break;
            }
        } else {
            switch (*(s16 *)(arg0 + 0x1074)) {
            case 0x28:
                fn_8006DD70("PodX_EngSebulba_Lp", arg0 + 0x90, 0.7f);
                break;
            default:
                fn_8006DD70("PodX_EngGeneric1_Lp", arg0 + 0x90, 0.7f);
                break;
            case 0x29:
            case 0x83:
                fn_8006DD70("PodX_EngGeneric2_Lp", arg0 + 0x90, 0.7f);
                break;
            case 0x84:
                fn_8006DD70("PodX_EngGeneric3_Lp", arg0 + 0x90, 0.7f);
                break;
            }
        }
    }
}

/* Retail .rodata 0x801A988C..0x801A98B8 (stripped/unmatched pool). */
static const u32 unk_801A988C[11] = {
    0x41F00000, 0x3F800000, 0, 0x4B616164, 0x75426172, 0x6B000000, 0x4B616164, 0x7547726F,
    0x776C0000, 0, 0x41000000,
};

void Move_KAADU(u8 *actor)
{
    s32 *sound;
    f32 timer;
    f32 zero;
    s32 randomValue;
    u8 *motion;

    UpdateMotionTimers(actor, MOTION_KAADU);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }

    motion = *(u8 **)(actor + 0xEEC);
    zero = lbl_801A98B0[0];
    timer = *(f32 *)(motion + 0x77C);
    if (timer > zero) {
        *(f32 *)(motion + 0x77C) = timer - lbl_80408E9C;
        if (*(f32 *)(*(u8 **)(actor + 0xEEC) + 0x77C) <= zero) {
            if (qrand() <= 0x7FFF) {
                sound = lbl_801A9898;
            } else {
                sound = lbl_801A98A4;
            }
            fn_8006DCD4(sound, actor + 0x90);
            randomValue = qrand();
            *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x77C) =
                (f32)randomValue * lbl_801A98C0[0] * lbl_801A98C4[0] + lbl_801A98C4[0];
        }
    } else {
        randomValue = qrand();
        *(f32 *)(*(u8 **)(actor + 0xEEC) + 0x77C) = (f32)randomValue * lbl_801A98C0[0];
    }
}

void fn_80100C38(u8 *actor)
{
    UpdateMotionTimers(actor, MOTION_FN_80100C38);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
}

void fn_80100D5C(u8 *actor)
{
    UpdateMotionTimer(actor, 0);
}

void fn_80100E94(u8 *actor)
{
    UpdateMotionTimer(actor, 1);
}

/* Retail .rodata 0x801A98C0..0x801A98E0 (stripped/unmatched pool). */
static const u32 unk_801A98C0[8] = {
    0x37800080, 0x3FC00000, 0, 0x41000000, 0x3ECCCCCD, 0, 0x3ECCCCCD, 0,
};

void Move_REPUBLICGUNSHIP(u8 *arg0) {
    f32 hover;
    f32 speed;
    f32 zero;
    f32 timer;
    f32 reset;
    u8 *timer_motion;
    u8 *mode_motion;
    const volatile s32 *pad;
    s32 raw_held;
    s32 raw_pressed;
    s32 held;
    s32 pressed;
    s32 trigger;
    s32 one;

    ResetCode(arg0);
    hover = lbl_804098A0;
    if (*(s8 *)(arg0 + 0x284) <= 1) {
        if (*(s32 *)((u8 *)lbl_80409410 + 0x198) != 0x4C) {
            hover = lbl_804098A4;
        }
        if (gPlayer1Pointer[0] != NULL &&
            (*(u32 *)((u8 *)gPlayer1Pointer[0] + 0x20C) & 0x01000000) &&
            gPlayer1Pointer[1] != NULL &&
            (*(u32 *)((u8 *)gPlayer1Pointer[1] + 0x20C) & 0x01000000)) {
            if (arg0 == (u8 *)gPlayer1Pointer[0]) {
                hover += lbl_804098A8;
            } else {
                hover -= lbl_804098A8;
            }
        }
    }
    ApplyGravity(arg0, NULL, hover, 8.0f, NULL);

    if ((u8)((*(u8 **)(arg0 + 0xEEC))[0x7DF] - 0x29) <= 1U) {
        *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) -= lbl_80408E9C;
        if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) <= lbl_801A98F8[0]) {
            *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) = -1;
            if ((*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0x2A) {
                if (arg0 == (u8 *)gPlayer1Pointer[0]) {
                    *(Vec3_Gunship *)(arg0 + 0x6C) = *(Vec3_Gunship *)((u8 *)gPlayer1Pointer[1] + 0x6C);
                } else {
                    *(Vec3_Gunship *)(arg0 + 0x6C) = *(Vec3_Gunship *)((u8 *)gPlayer1Pointer[0] + 0x6C);
                }
            }
        }
    }

    if ((*(u8 **)(arg0 + 0xEEC))[0x7DF] == 0x19) {
        *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) -= lbl_80408E9C;
        if (*(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x714) <= lbl_801A98F8[0]) {
            *(s8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7DF) = -1;
        }
    }

    timer_motion = *(u8 **)(arg0 + 0xEEC);
    pad = *(const volatile s32 **)(timer_motion + 0x61C);
    raw_held = pad[1];
    zero = 0.0f;
    timer = *(f32 *)(timer_motion + 0x6E0);
    reset = 0.3f;
    raw_pressed = pad[2];
    held = raw_held & 0x40;
    pressed = raw_pressed & 0x40;
    if (timer > zero) {
        *(f32 *)(timer_motion + 0x6E0) = timer - lbl_80408E9C;
    }

    mode_motion = *(u8 **)(arg0 + 0xEEC);
    if (mode_motion[0x7E0] == 6 && arg0[0x28F] == 0) {
        trigger = 0;
        if (pressed != 0 || (held != 0 && *(f32 *)(mode_motion + 0x6E0) <= zero)) {
            trigger = 1;
        }
        if (trigger != 0) {
            one = 1;
            NewBuzzFrames((*(s32 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C))[0], 1);
            (*(u8 **)(arg0 + 0xEEC))[0x7BC] = one;
            (*(u8 **)(arg0 + 0xEEC))[0x7C5] = one;
            *(s32 *)(arg0 + 0xF24) |= 0x80000;
            *(f32 *)(*(u8 **)(arg0 + 0xEEC) + 0x6E0) = reset;
            (*(u8 **)(arg0 + 0xEEC))[0x7DC] = ((*(u8 **)(arg0 + 0xEEC))[0x7DC] == 0);
        }
    }

    if ((*(u32 *)(arg0 + 0x20C) & 0x01000000) &&
        (ForceCode(arg0, 0, 0, -1, 0), (*(u32 *)(arg0 + 0x20C) & 0x01000000))) {
        if (*(s32 *)((u8 *)lbl_80409410 + 0x198) == 0x4C) {
            f32 s = fn_8000ED40(NuSinApprox(*(u16 *)(*(u8 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C) + 0x26)));
            f32 c = NuCosApprox(*(u16 *)(*(u8 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C) + 0x26));
            f32 d = *(f32 *)(*(u8 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C) + 0x28) - 6.0f;
            speed = (s * d) / 48.0f + (c * d) / 12.0f;
        } else {
            speed = (fn_8000ED40(NuSinApprox(*(u16 *)(*(u8 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C) + 0x26))) *
                     (*(f32 *)(*(u8 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C) + 0x28) - 6.0f)) /
                    48.0f;
        }
        speed = speed * 0.25f + 0.7f;
        if (arg0 == (u8 *)gPlayer1Pointer[0]) {
            f32 *p = &lbl_80409898;
            *p += (((speed + 1.0f) * 0.5f - *p) * lbl_80408E9C) * 2.0f;
            fn_8006DD70("GC_GunshipEngineLp", arg0 + 0x90, *p);
        } else {
            f32 *p = &lbl_8040989C;
            *p += (((speed + 1.0f) * 0.5f - *p) * lbl_80408E9C) * 2.0f;
            fn_8006DD70("GC_GunshipEngineLp", arg0 + 0x90, *p);
        }
    }
}

void fn_801013FC(u8 *actor)
{
    UpdateMotionTimers(actor, MOTION_FN_801013FC);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
}

void Move_KAMINOANDROID(void *arg0) {
    f32 temp_f13;
    f32 var_f1;
    void *temp_r11;
    void *temp_r4;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *temp_r9_4;

    ((s32 (*)(void))ResetCode)();
    if ((s32) (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF))) != 0x1B) {
        var_f1 = lbl_804098AC;
    } else {
        var_f1 = lbl_801A9924[0];
    }
    ApplyGravity((u8 *)arg0, NULL, var_f1, lbl_801A9928[0], NULL);
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7B4))) = 1;
    temp_r11 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    (*(s32 *)((s8 *)(arg0) + (0xF24))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0xF24))) | 0x10000000);
    if ((s32) (*(u8 *)((s8 *)(temp_r11) + (0x7DF))) == 0x26) {
        f32 k = lbl_801A9924[0];
        temp_f13 = (*(f32 *)((s8 *)(temp_r11) + (0x714)));
        if (temp_f13 > k) {
            (*(f32 *)((s8 *)(temp_r11) + (0x714))) = (f32) (temp_f13 - lbl_80408E9C);
        }
        temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        if (((*(f32 *)((s8 *)(temp_r9) + (0x714))) <= k) && ((s32) (*(u8 *)((s8 *)(arg0) + (0x285))) != 0)) {
            (*(s8 *)((s8 *)(temp_r9) + (0x7DF))) = -1;
            (*(f32 *)((s8 *)(arg0) + (0x78))) = k;
            (*(f32 *)((s8 *)(arg0) + (0x80))) = k;
        }
    }
    ForcedBackCode(arg0);
    temp_r4 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if (((s32) (*(u8 *)((s8 *)(temp_r4) + (0x7DF))) == 0x1B) && (((s32) *(s32 *)(((*(s16 *)((s8 *)(temp_r4) + (0x7A6))) * 4) + (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) == 0) || (AnimPlaying((struct socksys_b_s *)(arg0 + 8), (*(s16 *)((s8 *)(temp_r4) + (0x7A6))), 1, 0) != 0))) {
        temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(f32 *)((s8 *)(temp_r9_2) + (0x714))) = (f32) ((*(f32 *)((s8 *)(temp_r9_2) + (0x714))) - lbl_80408E9C);
        temp_f13 = lbl_801A9924[0];
        temp_r9_3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        if ((*(f32 *)((s8 *)(temp_r9_3) + (0x714))) <= temp_f13) {
            (*(s8 *)((s8 *)(temp_r9_3) + (0x7DF))) = -1;
        } else if ((u32) ((*(u16 *)((s8 *)(arg0) + (0x1074))) - 0x1D) <= 1U) {
            SetProtocolDroidDeactivatedAction(arg0);
        }
    }
    temp_r9_4 = (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C)));
    ShootCode(arg0, (*(s32 *)((s8 *)(temp_r9_4) + (8))) & 0x40, 0, 0, 0, 1);
    if ((*(s32 *)((s8 *)(arg0) + (0x20C))) & 0x01000000) {
        ForceCode(arg0, 0, 0, -1, 0);
    }
}

void fn_801016E8(u8 *actor)
{
    u8 *motion = *(u8 **)(actor + 0xEEC);
    u8 *pad = *(u8 **)(motion + 0x61C);
    s32 buttons = *(s32 *)(pad + 8);
    s32 mask40 = buttons & 0x40;
    s32 mask80 = buttons & 0x80;

    UpdateMotionTimers(actor, MOTION_FN_801016E8);
    WeaponOutCode(actor);
    WeaponInCode(actor);
    WeaponScalingCode(actor);
    ShootCode(actor, mask40, mask80, 1, 0, 0);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
    FallLandCode(actor);
}

/* Retail .rodata 0x801A991C..0x801A9934 (stripped/unmatched pool). */
static const u32 unk_801A991C[6] = {
    0, 0x41000000, 0, 0x41000000, 0, 0x41000000,
};

void Animate_SUPERBATTLEDROID(u8 *actor)
{
    u8 *motion;
    u8 *initialMotion;
    u8 *updatedMotion;
    u8 *pad;
    u8 *thresholds;
    u8 *timerMotion;
    u8 *incrementMotion;
    s8 state;
    s8 updatedState;
    u16 nextAnimation;
    s16 animation;
    s32 hasStateAnimation;
    f32 magnitude;
    f32 midpoint;

    initialMotion = *(u8 **)(actor + 0xEEC);
    state = ((s8 *)initialMotion)[0x7DF];
    if (state == 0x19 || state == 0x1B) {
        *(u16 *)(actor + 0x4E) = *(u16 *)(initialMotion + 0x7A6);
        goto updateTimer;
    }
    if (state == 0x20 ||
        (*(s32 *)(actor + 0xEF8) != 0 &&
         *(s32 *)(*(u8 **)(*(u8 **)(actor + 0x60) + 0xC) + 0xBC) != 0)) {
        *(u16 *)(actor + 0x4E) = 0x2F;
        goto updateTimer;
    }

    fn_800FC4F4(actor);
    updatedMotion = *(u8 **)(actor + 0xEEC);
    updatedState = ((s8 *)updatedMotion)[0x7DF];
    if (updatedState == 0xB) {
        nextAnimation = *(u16 *)(updatedMotion + 0x79C);
        goto setAnimation;
    }
    if (updatedState == 8) {
        nextAnimation = 0x13;
        goto setAnimation;
    }
    if (updatedState == 7) {
        nextAnimation = 0x12;
        goto setAnimation;
    }

    hasStateAnimation = 0;
    if ((lbl_80409740[updatedState] & 8) &&
        *(s32 *)(*(u8 **)(*(u8 **)(actor + 0x60) + 0xC) + 0x18) != 0) {
        hasStateAnimation = 1;
    }
    if (hasStateAnimation != 0) {
        *(u16 *)(actor + 0x4E) = 6;
        goto applyAnimation;
    }
    if (*(s16 *)(actor + 0x4E) == 6) {
        goto applyAnimation;
    }

    motion = *(u8 **)(actor + 0xEEC);
    pad = *(u8 **)(motion + 0x61C);
    if (!(*(s32 *)(pad + 0x58) & 0x4000)) {
        magnitude = *(f32 *)(pad + 0x28);
        if (magnitude > 0.0f) {
            thresholds = *(u8 **)(*(u8 **)(actor + 0x64) + 0x20);
            midpoint = (*(f32 *)(thresholds + 0x14) + *(f32 *)(thresholds + 0x18)) *
                       0.5f;
            if (magnitude <= midpoint) {
                nextAnimation = motion[0x7B4];
                if (nextAnimation != 0 || *(f32 *)(motion + 0x6BC) > 0.0f) {
                    nextAnimation = 0x46;
                }
            } else if (motion[0x7B4] != 0 || *(f32 *)(motion + 0x6BC) > 0.0f) {
                nextAnimation = 0x1A;
            } else {
                nextAnimation = 4;
            }
            goto setAnimation;
        }
    }
    if ((*(u8 **)(actor + 0xEEC))[0x7B4] == 0 ||
        *(s32 *)(*(u8 **)(*(u8 **)(actor + 0x60) + 0xC) + 0x70) == 0) {
        goto applyAnimation;
    }
    nextAnimation = 0x1C;

setAnimation:
    *(u16 *)(actor + 0x4E) = nextAnimation;

applyAnimation:
    MoveAnim_Check(actor);

updateTimer:
    fn_800A5C64(actor);
    animation = *(s16 *)(actor + 0x4E);
    if (animation == 6 ||
        ((*(s32 *)(*(u8 **)(actor + 0x64) + 4) & 0x20) &&
         (animation == 0x2C || animation == 0x5A || animation == 0x5B)) ||
        ((timerMotion = *(u8 **)(actor + 0xEEC)), *(s16 *)(actor + 0x1074) == 0x4A &&
         timerMotion[0x7B4] == 0 && animation == 0x54)) {
        incrementMotion = *(u8 **)(actor + 0xEEC);
        *(f32 *)(incrementMotion + 0x778) += lbl_80408E9C;
        return;
    }
    *(f32 *)(timerMotion + 0x778) = 0.0f;
}

void Move_GEONOSIAN(u8 *actor)
{
    f32 timer19;
    f32 timer26;
    f32 remaining;
    f32 zero;
    f32 gravity;
    s32 buttons;
    s32 mask80;
    s32 mask40;
    s32 mask20;
    u8 *motion;
    u8 *refreshedMotion;
    u8 *remainingMotion;
    u8 *pad;

    motion = *(u8 **)(actor + 0xEEC);
    pad = *(u8 **)(motion + 0x61C);
    buttons = *(s32 *)(pad + 8);
    mask40 = buttons & 0x40;
    mask20 = buttons & 0x20;
    mask80 = buttons & 0x80;
    ResetCode(actor);
    (*(u8 **)(actor + 0xEEC))[0x7B4] = 1;
    if ((*(u8 **)(actor + 0xEEC))[0x7CB] == 1) {
        gravity = lbl_804098B0;
    } else {
        gravity = 0.0f;
    }
    ApplyGravity(actor, NULL, gravity, 8.0f, NULL);

    motion = *(u8 **)(actor + 0xEEC);
    if (motion[0x7DF] == 0x19) {
        *(f32 *)(motion + 0x714) -= lbl_80408E9C;
        refreshedMotion = *(u8 **)(actor + 0xEEC);
        zero = lbl_801A9948[0];
        timer19 = *(f32 *)(refreshedMotion + 0x714);
        if (timer19 <= zero) {
            ((s8 *)refreshedMotion)[0x7DF] = -1;
        }
    }

    motion = *(u8 **)(actor + 0xEEC);
    if (motion[0x7DF] == 0x26) {
        timer26 = *(f32 *)(motion + 0x714);
        if (timer26 > 0.0f) {
            *(f32 *)(motion + 0x714) = timer26 - lbl_80408E9C;
        }
        remainingMotion = *(u8 **)(actor + 0xEEC);
        remaining = *(f32 *)(remainingMotion + 0x714);
        if (remaining <= 0.0f && actor[0x285] != 0) {
            ((s8 *)remainingMotion)[0x7DF] = -1;
            *(f32 *)(actor + 0x78) = 0.0f;
            *(f32 *)(actor + 0x80) = 0.0f;
        }
    }

    ForcedBackCode(actor);
    TubeCode(actor);
    JetPackCode(actor, mask20, 0, 0);
    ShootCode(actor, mask40, mask80, 0, 1, 0);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
    FallLandCode(actor);
    if ((*(u8 **)(actor + 0xEEC))[0x7CB] == 1) {
        fn_8006DCD4((s32 *)"GeonWingsLp", actor + 0x90);
    }
}

void Animate_GEONOSIAN(void *arg0) {
    s16 temp_r11_2;
    s32 var_r10;
    s8 temp_r0;
    s8 temp_r0_2;
    s8 temp_r0_3;
    void *temp_r10;
    void *temp_r11;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    temp_r0 = (*(s8 *)((s8 *)(temp_r9) + (0x7DF)));
    if (temp_r0 == 0x19) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else if (temp_r0 == 0x20) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2FU;
    } else {
        fn_800FC4F4(arg0);
        temp_r0_2 = (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF)));
        if (temp_r0_2 == 0x17) {
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x4E;
        } else {
            var_r10 = 0;
            if ((lbl_80409740[temp_r0_2] & 8) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x18))) != 0)) {
                var_r10 = 1;
            }
            if (var_r10 != 0) {
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6;
            } else if (LandAnimCode(arg0) == 0) {
                temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
                temp_r0_3 = (*(s8 *)((s8 *)(temp_r9_2) + (0x7DF)));
                if (temp_r0_3 == 0xB) {
                    (*(u16 *)((s8 *)(arg0) + (0x4E))) = (*(u16 *)((s8 *)(temp_r9_2) + (0x79C)));
                } else if (temp_r0_3 == 0x14) {
                    (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2E;
                } else if ((temp_r0_3 == -1) && ((s32) (*(u8 *)((s8 *)(temp_r9_2) + (0x7CB))) == 1)) {
                    if ((*(f32 *)((s8 *)((*(void **)((s8 *)(temp_r9_2) + (0x61C)))) + (0x28))) > lbl_801A9950[0]) {
                        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x29;
                    } else {
                        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x11;
                    }
                } else if ((s16) (*(u16 *)((s8 *)(arg0) + (0x4E))) != 6) {
                    temp_r11 = (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C)));
                    if (!((*(s32 *)((s8 *)(temp_r11) + (0x58))) & 0x4000) && ((*(f32 *)((s8 *)(temp_r11) + (0x28))) > lbl_801A9950[0])) {
                        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0;
                    }
                }
            }
        }
        MoveAnim_Check(arg0);
    }
    fn_800A5C64(arg0);
    temp_r11_2 = (s16) (*(u16 *)((s8 *)(arg0) + (0x4E)));
    if ((temp_r11_2 == 6) || (((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x20) && ((temp_r11_2 == 0x2C) || (temp_r11_2 == 0x5A) || (temp_r11_2 == 0x5B))) || ((temp_r10 = (*(void **)((s8 *)(arg0) + (0xEEC))), (((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x4A) != 0)) && ((s32) (*(u8 *)((s8 *)(temp_r10) + (0x7B4))) == 0) && (temp_r11_2 == 0x54))) {
        temp_r9_3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(f32 *)((s8 *)(temp_r9_3) + (0x778))) = (f32) ((*(f32 *)((s8 *)(temp_r9_3) + (0x778))) + lbl_80408E9C);
        return;
    }
    (*(f32 *)((s8 *)(temp_r10) + (0x778))) = (f32) lbl_801A9950[0];
}

void fn_80101F04(u8 *actor)
{
    UpdateMotionTimers(actor, MOTION_FN_80101F04);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
    FallLandCode(actor);
}

void Animate_GONKDROID(void *arg0) {
    s16 temp_r11_2;
    s32 var_r10;
    s8 temp_r0;
    void *temp_r10;
    void *temp_r11;
    void *temp_r9;
    void *temp_r9_2;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    temp_r0 = (*(s8 *)((s8 *)(temp_r9) + (0x7DF)));
    if ((temp_r0 == 0x19) || (temp_r0 == 0x1B)) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else if (temp_r0 == 0x20) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2FU;
    } else {
        var_r10 = 0;
        if ((lbl_80409740[temp_r0] & 8) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x18))) != 0)) {
            var_r10 = 1;
        }
        if (var_r10 != 0) {
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6U;
        } else if (((*(s32 *)((s8 *)(arg0) + (0xEF8))) != 0) && ((*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0xBC))) != 0)) {
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2FU;
        } else {
            fn_800FC4F4(arg0);
            if ((s16) (*(u16 *)((s8 *)(arg0) + (0x4E))) != 6) {
                temp_r11 = (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C)));
                if (!((*(s32 *)((s8 *)(temp_r11) + (0x58))) & 0x4000) && ((*(f32 *)((s8 *)(temp_r11) + (0x28))) > lbl_801A995C[0])) {
                    (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0;
                }
            }
            MoveAnim_Check(arg0);
        }
    }
    fn_800A5C64(arg0);
    temp_r11_2 = (s16) (*(u16 *)((s8 *)(arg0) + (0x4E)));
    if ((temp_r11_2 == 6) || (((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x20) && ((temp_r11_2 == 0x2C) || (temp_r11_2 == 0x5A) || (temp_r11_2 == 0x5B))) || ((temp_r10 = (*(void **)((s8 *)(arg0) + (0xEEC))), (((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x4A) != 0)) && ((s32) (*(u8 *)((s8 *)(temp_r10) + (0x7B4))) == 0) && (temp_r11_2 == 0x54))) {
        temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(f32 *)((s8 *)(temp_r9_2) + (0x778))) = (f32) ((*(f32 *)((s8 *)(temp_r9_2) + (0x778))) + lbl_80408E9C);
        return;
    }
    (*(f32 *)((s8 *)(temp_r10) + (0x778))) = (f32) lbl_801A995C[0];
}

void fn_80102258(u8 *actor)
{
    UpdateFlaggedMotionTimer(actor, 0);
}

void fn_80102400(u8 *actor)
{
    UpdateFlaggedMotionTimer(actor, 1);
}

void Move_CLONEWALKER(void *arg0) {
    void *temp_r11;
    void *temp_r11_2;
    void *temp_r9;

    ((s32 (*)(void))ResetCode)();
    ApplyGravity((u8 *)arg0, NULL, lbl_801A9970[0], lbl_801A9970[0], NULL);
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7B4))) = 1;
    (*(s8 *)((s8 *)(arg0) + (0x1083))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0xF24))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0xF24))) | 0x10000000);
    if ((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x100000) {
        HeadMovement2(arg0);
    } else {
        HeadMovement(arg0);
    }
    temp_r11 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if ((s32) (*(u8 *)((s8 *)(temp_r11) + (0x7DF))) == 0x19) {
        (*(f32 *)((s8 *)(temp_r11) + (0x714))) = (f32) ((*(f32 *)((s8 *)(temp_r11) + (0x714))) - lbl_80408E9C);
        temp_r11_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        if ((*(f32 *)((s8 *)(temp_r11_2) + (0x714))) <= lbl_801A9970[0]) {
            (*(s8 *)((s8 *)(temp_r11_2) + (0x7DF))) = -1;
        }
    }
    temp_r9 = (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C)));
    ShootCode(arg0, (*(s32 *)((s8 *)(temp_r9) + (8))) & 0x40, 0, 0, 0, 0);
    if ((*(s32 *)((s8 *)(arg0) + (0x20C))) & 0x01000000) {
        ForceCode(arg0, 0, 0, -1, 0);
    }
}

/* Retail .rodata 0x801A9950..0x801A9974 (stripped/unmatched pool). */
static const u32 unk_801A9950[9] = {
    0, 0, 0x41000000, 0, 0, 0x3E4CCCCD, 0, 0x3E4CCCCD,
    0,
};

void Move_TRAININGREMOTE(u8 *actor)
{
    f32 gravity;
    f32 timer;
    f32 zero;
    s16 animation;
    u8 *motion26;
    u8 *refreshed26;
    u8 *motion1B;
    u8 *updated1B;
    u8 *refreshed1B;
    u8 *inputMotion;
    u8 *input;

    ResetCode(actor);
    if ((*(u8 **)(actor + 0xEEC))[0x7DF] != 0x1B) {
        gravity = lbl_804098B4;
    } else {
        gravity = 0.0f;
    }
    ApplyGravity(actor, NULL, gravity, 8.0f, NULL);

    motion26 = *(u8 **)(actor + 0xEEC);
    if (motion26[0x7DF] == 0x26) {
        timer = *(f32 *)(motion26 + 0x714);
        zero = 0.0f;
        if (timer > zero) {
            *(f32 *)(motion26 + 0x714) = timer - lbl_80408E9C;
        }
        refreshed26 = *(u8 **)(actor + 0xEEC);
        if (*(f32 *)(refreshed26 + 0x714) <= zero && actor[0x285] != 0) {
            ((s8 *)refreshed26)[0x7DF] = -1;
            *(f32 *)(actor + 0x78) = zero;
            *(f32 *)(actor + 0x80) = zero;
        }
    }

    motion1B = *(u8 **)(actor + 0xEEC);
    if (motion1B[0x7DF] == 0x1B) {
        animation = *(s16 *)(motion1B + 0x7A6);
        if ((*(s32 **)(*(u8 **)(actor + 0x60) + 0xC))[animation] == 0 ||
            AnimPlaying(actor + 8, animation, 1, 0) != 0) {
            updated1B = *(u8 **)(actor + 0xEEC);
            *(f32 *)(updated1B + 0x714) -= lbl_80408E9C;
            refreshed1B = *(u8 **)(actor + 0xEEC);
            if (*(f32 *)(refreshed1B + 0x714) <= lbl_801A9974[0]) {
                ((s8 *)refreshed1B)[0x7DF] = -1;
            } else if ((u32)(*(u16 *)(actor + 0x1074) - 0x1D) <= 1) {
                SetProtocolDroidDeactivatedAction(actor);
            }
        }
    }

    inputMotion = *(u8 **)(actor + 0xEEC);
    input = *(u8 **)(inputMotion + 0x61C);
    ShootCode(actor, *(s32 *)(input + 8) & 0x40, 0, 0, 0, 1);
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
}

void fn_8010286C(u8 *actor)
{
    u8 *motion = *(u8 **)(actor + 0xEEC);
    const s32 *pad = *(s32 **)(motion + 0x61C);
    s32 pressed = pad[2];
    s32 held = pad[1];
    s32 heldAction;
    s32 heldJump;
    s32 pressedAction;
    s32 pressedJump;
    u8 *motion19;
    u8 *refreshed19;
    u8 *motion26;
    u8 *refreshed26;
    s32 animation = 0xEE;

    heldJump = held & 0x20;
    heldAction = held & 0x80;
    pressedJump = pressed & 0x20;
    pressedAction = pressed & 0x80;
    if (lbl_801D59B6[0] != 0) {
        animation = 0xF2;
    }

    ResetCode(actor);
    ApplyGravity(actor, NULL, lbl_801A998C[0], lbl_801A9990[0], NULL);

    motion19 = *(u8 **)(actor + 0xEEC);
    if (motion19[0x7DF] == 0x19) {
        f32 timer19;

        *(f32 *)(motion19 + 0x714) -= lbl_80408E9C;
        refreshed19 = *(u8 **)(actor + 0xEEC);
        timer19 = *(f32 *)(refreshed19 + 0x714);
        if (timer19 <= lbl_801A998C[0]) {
            ((s8 *)refreshed19)[0x7DF] = -1;
        }
    }

    motion26 = *(u8 **)(actor + 0xEEC);
    if (motion26[0x7DF] == 0x26) {
        f32 zero = lbl_801A998C[0];
        f32 timer26 = *(f32 *)(motion26 + 0x714);

        do {
            if (timer26 > zero) {
                *(f32 *)(motion26 + 0x714) = timer26 - lbl_80408E9C;
            }
        } while (0);
        refreshed26 = *(u8 **)(actor + 0xEEC);
        if (*(f32 *)(refreshed26 + 0x714) <= zero && actor[0x285] != 0) {
            ((s8 *)refreshed26)[0x7DF] = -1;
            *(f32 *)(actor + 0x80) = *(f32 *)(actor + 0x78) = zero;
        }
    }

    ForcedBackCode(actor);
    TubeCode(actor);
    JumpCode(actor, pressedJump, heldJump, 0, 0, 0, -1);
    if (*(u32 *)(actor + 0x20C) & 0x01000000) {
        register s32 forcePressed asm("r4") = pressedAction;
        register u8 *forceActor asm("r3") = actor;

        /* Prepare these arguments in the retail order before the remaining moves. */
        asm("" : "+r"(forcePressed), "+r"(forceActor));
        ForceCode(forceActor, forcePressed, heldAction, animation, 1);
        ForceGlowCode(actor, animation);
    }

    FallLandCode(actor);
    actor[0x1083] = 0;
    if (*(u32 *)(*(u8 **)(actor + 0x64) + 4) & 0x100000) {
        HeadMovement2(actor);
    } else {
        HeadMovement(actor);
    }
    CloakMovement(actor);
    HairMovement(actor);
}

void Animate_PALPATINE(void *arg0) {
    s16 temp_r11_2;
    s32 var_r10;
    s8 temp_r0;
    void *temp_r10;
    void *temp_r11;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if ((s32) (*(u8 *)((s8 *)(temp_r9) + (0x7DF))) == 0x19) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else {
        fn_800FC4F4(arg0);
        temp_r0 = (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF)));
        if (temp_r0 == 0) {
            JumpAnimCode(arg0);
        } else {
            var_r10 = 0;
            if ((lbl_80409740[temp_r0] & 8) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x18))) != 0)) {
                var_r10 = 1;
            }
            if (var_r10 != 0) {
                (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6U;
            } else if (LandAnimCode(arg0) == 0) {
                temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
                if ((s32) (*(u8 *)((s8 *)(temp_r9_2) + (0x7DF))) == 9) {
                    (*(u16 *)((s8 *)(arg0) + (0x4E))) = 1U;
                } else if ((s16) (*(u16 *)((s8 *)(arg0) + (0x4E))) != 6) {
                    temp_r11 = (*(void **)((s8 *)(temp_r9_2) + (0x61C)));
                    if (!((*(s32 *)((s8 *)(temp_r11) + (0x58))) & 0x4000) && ((*(f32 *)((s8 *)(temp_r11) + (0x28))) > lbl_801A9994[0])) {
                        MoveAnim_Manage(arg0, 1, 1);
                    }
                }
            }
        }
        MoveAnim_Check(arg0);
    }
    fn_800A5C64(arg0);
    temp_r11_2 = (s16) (*(u16 *)((s8 *)(arg0) + (0x4E)));
    if ((temp_r11_2 == 6) || (((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x20) && ((temp_r11_2 == 0x2C) || (temp_r11_2 == 0x5A) || (temp_r11_2 == 0x5B))) || ((temp_r10 = (*(void **)((s8 *)(arg0) + (0xEEC))), (((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x4A) != 0)) && ((s32) (*(u8 *)((s8 *)(temp_r10) + (0x7B4))) == 0) && (temp_r11_2 == 0x54))) {
        temp_r9_3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(f32 *)((s8 *)(temp_r9_3) + (0x778))) = (f32) ((*(f32 *)((s8 *)(temp_r9_3) + (0x778))) + lbl_80408E9C);
        return;
    }
    (*(f32 *)((s8 *)(temp_r10) + (0x778))) = (f32) lbl_801A9994[0];
}

s32 UsingForceFreeze(u8 *arg0) {
    u8 *q = *(u8 **)(arg0 + 0xEEC);
    if (*(u8 *)(q + 0x7DF) == 0x22) {
        return 2;
    }
    if (*(s32 *)(q + 0x650) != 0) {
        return 1;
    }
    return 0;
}

void SetForceFreezeTarget(void *arg0, s32 arg1) {
    Fn801034C4Eec *q = *(Fn801034C4Eec **)((u8 *)arg0 + 0xEEC);
    s32 idx;

    if (q->x7DF == 0x22 || q->x650 != 0) {
        return;
    }
    q->x650 = arg1;
    if (lbl_804091F8 != 0 || lbl_80409008 != 0) {
        return;
    }
    if (lbl_804097DC == NULL) {
        lbl_804097DC = FindHint(0x26B);
        if (lbl_804097DC == NULL) {
            return;
        }
    }
    idx = lbl_804097DC - lbl_801DCB5C;
    if (!((lbl_803E0298.bits[idx / 32] >> (idx & 31)) & 1)) {
        SetHint(0x26B, 0);
    }
}

void EndForce(void *arg0) {
    s32 var_r7;
    void **temp_r8;
    void **var_r10;
    void *temp_r11;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;

    var_r7 = 0;
    if (arg0 != NULL) {
        temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        if (temp_r9 != NULL) {
            temp_r9_2 = (*(void **)((s8 *)(temp_r9) + (0x620)));
            if (temp_r9_2 != NULL) {
                temp_r11 = (*(void **)((s8 *)(temp_r9_2) + (0x4C)));
                if ((s32) (*(s32 *)((s8 *)(temp_r11) + (4))) == 8) {
                    temp_r8 = (*(s32 *)((s8 *)(lbl_80409410) + (0x598))) + ((*(s32 *)((s8 *)(temp_r11) + (8))) * 0x210);
                    if (var_r7 < (s32) (*(s32 *)((s8 *)(temp_r8) + (0x200)))) {
                        var_r10 = temp_r8;
                        do {
                            temp_r9_3 = *var_r10;
                            var_r7 += 1;
                            var_r10 += 1;
                            (*(u16 *)((s8 *)(temp_r9_3) + (0x20))) = (u16) ((*(u16 *)((s8 *)(temp_r9_3) + (0x20))) & 0xEFBC);
                        } while (var_r7 < (s32) (*(s32 *)((s8 *)(temp_r8) + (0x200))));
                    }
                } else {
                    (*(u16 *)((s8 *)(temp_r9_2) + (0x20))) = (u16) ((*(u16 *)((s8 *)(temp_r9_2) + (0x20))) & 0xEFBC);
                }
            }
            (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x6A0))) = 0;
            (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DA))) = 0;
            (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x6A4))) = 0;
            (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF))) = -1;
        }
    }
    BlendGameCamera(MenuHeader, lbl_804097C0, lbl_801A99EC[0]);
}

/* Retail .rodata 0x801A997C..0x801A99F0 (stripped/unmatched pool). */
static const u32 unk_801A997C[29] = {
    0x54726169, 0x6E44726F, 0x69644D6F, 0x76650000, 0, 0x41000000, 0, 0x4465785F,
    0x57616974, 0x426F744D, 0x6F76654C, 0x70000000, 0x53774368, 0x61720000, 0, 0x40000000,
    0x7F7FFFFF, 0x3EFAE147, 0x3F800000, 0x3F000000, 0xBDCCCCCD, 0x3ECCCCCD, 0x3E4CCCCD, 0x3DCCCCCD,
    0x3A83126F, 0x3B03126F, 0, 0x3F34FDF4, 0,
};

void SetHeadTarget(void *arg0, void *arg1, s32 arg2, f32 base, f32 lo, f32 hi) {
    if (arg1 != NULL) {
        void *cur = *(void **)((s8 *)arg0 + 0xFFC);
        if (cur == NULL || (arg1 != cur && arg2 >= *(s8 *)((s8 *)arg0 + 0x1088))) {
            f32 t = (f32)qrand() * 1.5259022e-05f;
            f32 v;
            *(void **)((s8 *)arg0 + 0xFFC) = arg1;
            *(s8 *)((s8 *)arg0 + 0x1088) = arg2;
            v = hi * t + lo * (1.0f - t);
            *(f32 *)((s8 *)arg0 + 0x1010) = v;
            *(f32 *)((s8 *)arg0 + 0x100C) = base + v;
        }
        *(struct Fn80103680Vec *)((s8 *)arg0 + 0x1000) = **(struct Fn80103680Vec **)((s8 *)arg0 + 0xFFC);
        return;
    }
    *(void **)((s8 *)arg0 + 0xFFC) = NULL;
    *(s8 *)((s8 *)arg0 + 0x1088) = 0;
    *(f32 *)((s8 *)arg0 + 0x100C) = 0.0f;
    *(f32 *)((s8 *)arg0 + 0x1010) = 0.0f;
}

/* Retail .rodata 0x801A9A04..0x801A9A08 (stripped/unmatched pool). */
static const u32 __attribute__((section(".rodata"))) unk_801A9A04[1] = {
    0x3F800000,
};

void SeekMom(f32 *arg0, f32 *arg1, f32 *arg2) {
    f32 t[3];
    t[0] = arg2[0] * lbl_80408E9C;
    if (t[0] > 1.0f) {
        t[0] = 1.0f;
    }
    t[1] = arg2[1] * lbl_80408E9C;
    if (t[1] > 1.0f) {
        t[1] = 1.0f;
    }
    t[2] = arg2[2] * lbl_80408E9C;
    if (t[2] > 1.0f) {
        t[2] = 1.0f;
    }
    if (arg1 != NULL) {
        arg0[0] = (arg1[0] - arg0[0]) * t[0] + arg0[0];
        arg0[1] = (arg1[1] - arg0[1]) * t[1] + arg0[1];
        arg0[2] = (arg1[2] - arg0[2]) * t[2] + arg0[2];
    } else {
        arg0[0] = arg0[0] - arg0[0] * t[0];
        arg0[1] = arg0[1] - arg0[1] * t[1];
        arg0[2] = arg0[2] - arg0[2] * t[2];
    }
}

void SeekVec(void *arg0, void *arg1, void *arg2, f32 farg0) {
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 var_f1;

    var_f1 = farg0 * lbl_80408E9C;
    if (var_f1 > lbl_801A9A0C[0]) {
        var_f1 = lbl_801A9A0C[0];
    }
    temp_f13 = (*(f32 *)((s8 *)(arg1) + (0)));
    (*(f32 *)((s8 *)(arg0) + (0))) = (f32) ((((*(f32 *)((s8 *)(arg2) + (0))) - temp_f13) * var_f1) + temp_f13);
    temp_f13_2 = (*(f32 *)((s8 *)(arg1) + (4)));
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) ((((*(f32 *)((s8 *)(arg2) + (4))) - temp_f13_2) * var_f1) + temp_f13_2);
    temp_f13_3 = (*(f32 *)((s8 *)(arg1) + (8)));
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) ((((*(f32 *)((s8 *)(arg2) + (8))) - temp_f13_3) * var_f1) + temp_f13_3);
}

/* Retail .rodata 0x801A9A0C..0x801A9A10 (stripped/unmatched pool). */
static const u32 __attribute__((section(".rodata"))) unk_801A9A0C[1] = {
    0x3F800000,
};

f32 SeekValF(f32 a, f32 b, f32 t) {
    t *= lbl_80408E9C;
    if (t > 1.0f) {
        t = 1.0f;
    }
    return (b - a) * t + a;
}

s32 UnderWater(u8 *arg0) {
    if (*(u8 *)(arg0 + 0x287) != 1) {
        return 0;
    }
    return *(f32 *)(arg0 + 0x94) <= *(f32 *)(arg0 + 0x224);
}

s32 IntersectWater(u8 *arg0) {
    if (*(u8 *)(arg0 + 0x287) != 1) {
        return 0;
    }
    if (*(f32 *)(arg0 + 0x198) < *(f32 *)(arg0 + 0x224)) {
        return 0;
    }
    if (*(f32 *)(arg0 + 0x18C) > *(f32 *)(arg0 + 0x224)) {
        return 0;
    }
    return 1;
}

void Move_DEFAULT(s32 arg0) {
    ((s32 (*)(void))ResetCode)();
    ApplyGravity((u8 *)arg0, NULL, lbl_801A9A14[0], lbl_801A9A14[0], NULL);
}

void Animate_DEFAULT(u8* a)
{
    *(s16*)(a + 78) = 1;
}

void fn_801039DC(void *arg0, Fn801039DCMtx *arg1) {
    *arg1 = *(Fn801039DCMtx *)((u8 *)arg0 + 0xC8);
    fn_8000E498(arg1, 0x8000);
}

void fn_80103A78(struct nuvec_s *out, struct nuvec_s *start,
                 struct NUOBSTACLETRAJECTORY_s *target, f32 speed, f32 gravity)
{
    struct nuvec_s end;
    struct nuvec_s delta;
    struct nuvec_s flatStart;
    f32 time;
    f32 heightSpeed;
    f32 xSpeed;
    u16 angle;
    s32 i;

    end = target->position;
    for (i = 0; i < 3; i++) {
        flatStart.x = start->x;
        flatStart.z = start->z;
        flatStart.y = lbl_801A9A20[0];
        NuVecSub(&delta, &end, &flatStart);
        NuVecScaleAccum(&end, &target->position, &target->velocity, fn_8000CB50(&delta) / speed);
    }

    time = NuVecXZDist(&end, start, NULL) / speed;
    heightSpeed = (end.y - start->y) / (time + lbl_80408E9C) - gravity * lbl_801A9A24[0] * time;
    angle = fn_8000ABDC(end.x - start->x, end.z - start->z);
    xSpeed = NuSinApprox(angle) * speed;
    out->y = heightSpeed;
    out->x = xSpeed;
    out->z = NuCosApprox(angle) * speed;
}

void fn_80103BC8(struct nuvec_s *out, struct nuvec_s *start,
                 struct nuvec_s *position, struct nuvec_s *velocity,
                 f32 speed, f32 gravity)
{
    struct nuvec_s end;
    struct nuvec_s delta;
    struct nuvec_s flatStart;
    f32 time;
    f32 heightSpeed;
    f32 xSpeed;
    u16 angle;
    s32 i;

    end = *position;
    for (i = 0; i < 3; i++) {
        flatStart.x = start->x;
        flatStart.z = start->z;
        flatStart.y = lbl_801A9A28[0];
        NuVecSub(&delta, &end, &flatStart);
        NuVecScaleAccum(&end, position, velocity, fn_8000CB50(&delta) / speed);
    }

    time = NuVecXZDist(&end, start, NULL) / speed;
    heightSpeed = (end.y - start->y) / (time + lbl_80408E9C) - gravity * lbl_801A9A2C[0] * time;
    angle = fn_8000ABDC(end.x - start->x, end.z - start->z);
    xSpeed = NuSinApprox(angle) * speed;
    out->y = heightSpeed;
    out->x = xSpeed;
    out->z = NuCosApprox(angle) * speed;
}

/* Retail .rodata 0x801A9A14..0x801A9A34 (stripped/unmatched pool). */
static const u32 unk_801A9A14[8] = {
    0, 0, 0x3F800000, 0, 0x3F000000, 0, 0x3F000000, 0,
};

void fn_80103D18(void) {
    s32 i;
    s32 count;
    void *p;

    count = 0;
    lbl_8040AFE8 = lbl_801A9A30[0];
    for (i = 0; i < 2; i++) {
        p = gPlayer1Pointer[i];
        if ((p != NULL) && ((*(s32 *)((s8 *)(p) + (0x20C))) & 0x01000000)) {
            count += 1;
            lbl_8040AFE8 += (*(f32 *)((s8 *)((*(void **)((s8 *)(p) + (0xEEC)))) + (0x708)));
        }
    }
    if (count > 1) {
        lbl_8040AFE8 *= lbl_801A9A40[0] / (f32) count;
    }
}

void NewBlockAction(void *arg0) {
    u8 *p = arg0;
    s32 opts[3];
    s32 n = 0;
    s32 v;

    if (*(s32 *)(*(u8 **)(*(u8 **)(p + 0x60) + 0xC) + 0x74) != 0) {
        opts[n++] = 0x1D;
    }
    if (*(s32 *)(*(u8 **)(*(u8 **)(p + 0x60) + 0xC) + 0x78) != 0) {
        opts[n++] = 0x1E;
    }
    if (*(s32 *)(*(u8 **)(*(u8 **)(p + 0x60) + 0xC) + 0x7C) != 0) {
        opts[n++] = 0x1F;
    }
    if (n > 1) {
    retry:
        v = opts[qrand() / (0xFFFF / n + 1)];
        if (v == *(s16 *)(*(u8 **)(p + 0xEEC) + 0x796)) {
            goto retry;
        }
    } else {
        v = opts[0];
    }
    *(s16 *)(*(u8 **)(p + 0xEEC) + 0x796) = v;
}

void ResetForceGlow(u8* a)
{
    f32 k = lbl_801A9A44[0];
    f32 m = lbl_801A9A48[0];
    s32 z = 0;
    *(f32*)(a + 1856) = k;
    *(f32*)(a + 1860) = k;
    *(f32*)(a + 1928) = k;
    *(s32*)(a + 1696) = z;
    *(s32*)(a + 1700) = z;
    *(f32*)(a + 1864) = m;
}

/* Retail .rodata 0x801A9A40..0x801A9A54 (stripped/unmatched pool). */
static const u32 unk_801A9A40[5] = {
    0x3F800000, 0, 0x3E4CCCCD, 0, 0x3E4CCCCD,
};

void StartRecoil(void *arg0, f32 *arg1) {
    u8 *p = arg0;

    *(u16 *)(p + 0x1068) = fn_8000ABDC(arg1[0], arg1[2]) - 0x8000;
    *(f32 *)(p + 0x7C) = 2.0f;
    *(u8 *)(p + 0x285) = 0;
    *(u16 *)(p + 0x1064) = 0;
    ResetAnimPacket(p + 8, -1);
    ClearPlayerContext(p);
    ResetPlayerContexts(*(void **)(p + 0xEEC));
    *(u8 *)(*(u8 **)(p + 0xEEC) + 0x7DF) = 0x26;
    *(f32 *)(*(u8 **)(p + 0xEEC) + 0x714) = lbl_804097BC;
}

void fn_80103F64(void)
{
    lbl_8040973C = 0;
}

void SetForceBack(f32 x, s32 a)
{
    lbl_8040973C = a;
    lbl_8040A720 = x;
    lbl_8040A724 = (x * x);
}

void DrawForceBackEffect(void *obj) {
    f32 t[3];
    f32 s[3];
    u8 *q;
    void *m;

    if (obj != NULL && NuSpecialExists(obj) != 0) {
        if (lbl_8040973C != 0) {
            NuSpecialSetVisibility(obj, 1);
            m = NuSpecialGetDrawMtx(obj);
            q = (u8 *)lbl_8040973C;
            t[0] = *(f32 *)(q + 0x1AC);
            t[1] = *(f32 *)(q + 0x220) + lbl_8040904C;
            t[2] = *(f32 *)(q + 0x1B4);
            s[2] = lbl_8040A720;
            s[1] = lbl_8040A720;
            s[0] = lbl_8040A720;
            fn_8000DC80(m, t);
            NuMtxPreScale(m, s);
        } else {
            NuSpecialSetVisibility(obj, 0);
        }
    }
}

void ResetTransfers(void)
{
    f32 k = lbl_80409798;
    lbl_803FFE2C[0].timer = k;
    lbl_803FFE2C[1].timer = k;
}

void StartDropIn(void *arg0) {
    void *temp_r9;

    if ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0xC0))) != 0) {
        temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(s8 *)((s8 *)(temp_r9) + (0x7DF))) = 0x29;
        (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x714))) = AnimDuration((*(s16 *)((s8 *)(arg0) + (0x1074))), 0x30, lbl_801A9A58[0], lbl_801A9A58[0], 1);
        ResetAnimPacket(arg0 + 8, -1);
    }
}

void StartDropOut(void *arg0) {
    void *temp_r9;

    if ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0xC4))) != 0) {
        temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        (*(s8 *)((s8 *)(temp_r9) + (0x7DF))) = 0x2A;
        (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x714))) = AnimDuration((*(s16 *)((s8 *)(arg0) + (0x1074))), 0x31, lbl_801A9A5C[0], lbl_801A9A5C[0], 1);
        ResetAnimPacket(arg0 + 8, -1);
    }
}

void PodLoseSpeed(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r11;
    void *temp_r3;

    if (arg1 != 0) {
        ObjHitObj(0, arg0, 1);
        goto block_3;
    }
    if (arg2 != 0) {
block_3:
        TakeHitRumble(arg0, lbl_801A9A60[0]);
    }
    temp_r11 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    (*(f32 *)((s8 *)(temp_r11) + (0x708))) = (f32) ((*(f32 *)((s8 *)(temp_r11) + (0x708))) * lbl_801A9A64[0]);
    temp_r3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if ((*(f32 *)((s8 *)(temp_r3) + (0x708))) < lbl_80409890) {
        (*(f32 *)((s8 *)(temp_r3) + (0x708))) = (f32) lbl_80409890;
    }
}

/* Retail .rodata 0x801A9A58..0x801A9A6C (stripped/unmatched pool). */
static const u32 unk_801A9A58[5] = {
    0, 0, 0x3F333333, 0x3F000000, 0,
};

s32 MovingBackwards(u8 *arg0) {
    u8 *q;
    s32 d;
    q = *(u8 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C);
    if (*(s32 *)(q + 0x54) != 0 && *(f32 *)(q + 0x28) != 0.0f) {
        d = RotDiff((u16)(*(u16 *)(q + 0x26) + gCameraAngles[0]), *(u16 *)(arg0 + 0x27E));
        if (d < -0x4000 || d > 0x4000) {
            return 1;
        }
    }
    return 0;
}

f32 FindGunshipHoverHeight(u8 *arg0) {
    f32 r;
    r = lbl_804098A0;
    if ((s8)arg0[0x284] > 1) {
        return r;
    }
    if (*(s32 *)(lbl_80409410 + 0x198) != 0x4C) {
        r = lbl_804098A4;
    }
    if (gPlayer1Pointer[0] != NULL && (*(s32 *)((u8 *)gPlayer1Pointer[0] + 0x20C) & 0x01000000) &&
        gPlayer1Pointer[1] != NULL && (*(s32 *)((u8 *)gPlayer1Pointer[1] + 0x20C) & 0x01000000)) {
        if (arg0 == gPlayer1Pointer[0]) {
            r += lbl_804098A8;
        } else {
            r -= lbl_804098A8;
        }
    }
    return r;
}

/* Retail .rodata 0x801A9A70..0x801A9A7C (stripped/unmatched pool). */
static const u32 unk_801A9A70[3] = {
    0x3E19999A, 0x3E800000, 0x3F800000,
};

f32 ForceAlongSock(void *arg0) {
    u8 *p = arg0;
    f32 r = 0.0f;
    f32 v[3];

    if (*(s8 *)(p + 0x601) != -1 && lbl_8040B000 != 0.0f) {
        r = lbl_8040B000 * lbl_8040AFE8;
        r *= *(f32 *)(*(u8 **)(p + 0xEEC) + 0x724) + 1.0f;
        v[1] = 0.0f;
        v[0] = 0.0f;
        v[2] = r;
        NuVecRotateX(v, v, *(u16 *)(p + 0x624));
        NuVecRotateY(v, v, *(u16 *)(p + 0x626));
        NuVecAdd((f32 *)(p + 0xF3C), (f32 *)(p + 0xF3C), v);
    }
    return r;
}

void ShoveObjectSysReset(void)
{
    lbl_802E1D1C.count = 0;
}

void AddShoveObject(void *obj, s16 arg1) {
    void *m;

    if (lbl_802E1D1C.count < 0x40) {
        lbl_802E1D1C.e[lbl_802E1D1C.count].obj = obj;
        lbl_802E1D1C.e[lbl_802E1D1C.count].x14 = arg1;
        NuSpecialGetRadius(obj, lbl_802E1D1C.e[lbl_802E1D1C.count].v, lbl_802E1D1C.e[lbl_802E1D1C.count].x10);
        m = NuSpecialGetDrawMtx(obj);
        NuVecMtxTransform(lbl_802E1D1C.e[lbl_802E1D1C.count].v, lbl_802E1D1C.e[lbl_802E1D1C.count].v, m);
        lbl_802E1D1C.count++;
    }
}

void UpdateZipUps(u8 *arg0) {
    struct Fn8010443CEntry *e;
    s32 i;

    if (arg0 != NULL) {
        e = *(struct Fn8010443CEntry **)(arg0 + 0x228);
        if (e != NULL) {
            for (i = 0; i < *(s32 *)(arg0 + 0x22C); i++, e++) {
                if ((e->obj == NULL || (*(u16 *)(e->obj + 0x20) & 0x101) != 0) &&
                    (e->a == -1 || ObstacleChainPhase(arg0, e->a) == e->b)) {
                    e->flag = 1;
                } else {
                    e->flag = 0;
                }
            }
        }
    }
}

void SetProtocolDroidDeactivatedAction(void *arg0) {
    u8 *q = *(u8 **)((u8 *)arg0 + 0xEEC);
    if (*(u8 *)(q + 0x7D7) == 3) {
        *(s16 *)(q + 0x7A6) = 0x48;
    } else if (*(u8 *)(q + 0x7D7) == 2) {
        *(s16 *)(q + 0x7A6) = 0x49;
    } else if (*(u8 *)(q + 0x7D7) == 1) {
        *(s16 *)(q + 0x7A6) = 0x4A;
    }
}

void JangoRocket_Kill(s32 arg0, s32 arg1) {
    AddGameDebris((*(s32 *)((s8 *)(lbl_80409410) + (0x1B8))), 0x1A, arg0 + 0x30);
    JudderGameCamera(MenuHeader, 0, 0, lbl_801A9A88[0]);
    PartKill(arg0, arg1);
    NewRumbleAllPlayers(lbl_801A9A8C[0], lbl_801A9A90[0]);
}

void JangoRocket_Deflect(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x104))) = (s32) (((*(s32 *)((s8 *)(arg0) + (0x104))) | 0x80) & 0xFFFFBFFF);
    NewPartRotation(arg0);
}

void SetProtocolDroidInterfaceAction(void *arg0) {
    u8 *q = *(u8 **)((u8 *)arg0 + 0xEEC);
    if (*(u8 *)(q + 0x7D7) == 3) {
        *(s16 *)(q + 0x7A6) = 0x4B;
    } else if (*(u8 *)(q + 0x7D7) == 2) {
        *(s16 *)(q + 0x7A6) = 0x4C;
    } else if (*(u8 *)(q + 0x7D7) == 1) {
        *(s16 *)(q + 0x7A6) = 0x4D;
    }
}

void Animate_JEDISTARFIGHTER(void *arg0) {
    s32 temp_r30;

    (*(s16 *)((s8 *)(arg0) + (0x4E))) = 1;
    ((s32 (*)(void))fn_800A5C64)();
    if ((s32) (*(u8 *)((s8 *)(arg0) + (0x290))) != 0) {
        temp_r30 = ParticlesPerFrame(lbl_801A9AA0[0], lbl_80408E9C);
        if ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0x1C))) != 0) {
            AddGameDebrisMom((*(s32 *)((s8 *)(lbl_80409410) + (0x1B8))), 5, (*(s32 *)((s8 *)(arg0) + (0xEEC))) + 0x244, temp_r30, arg0 + 0x78);
        }
        if ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0x20))) != 0) {
            AddGameDebrisMom((*(s32 *)((s8 *)(lbl_80409410) + (0x1B8))), 5, (*(s32 *)((s8 *)(arg0) + (0xEEC))) + 0x284, temp_r30, arg0 + 0x78);
        }
    }
}

void Animate_STAP(void *arg0) {
    u16 var_r0;
    void *temp_r9;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if ((s32) (*(u8 *)((s8 *)(temp_r9) + (0x7DF))) == 0xB) {
        var_r0 = (*(u16 *)((s8 *)(temp_r9) + (0x79C)));
    } else {
        var_r0 = 1;
    }
    (*(u16 *)((s8 *)(arg0) + (0x4E))) = var_r0;
    fn_800A5C64(arg0);
    fn_8006DCD4(lbl_801A97CC, arg0 + 0x90);
}

void fn_80104738(void *arg0) {
    void *temp_r11;
    void *temp_r9;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if ((s32) (*(u8 *)((s8 *)(temp_r9) + (0x7DF))) == 0x19) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 1U;
        temp_r11 = (*(void **)((s8 *)(temp_r9) + (0x61C)));
        if (!((*(s32 *)((s8 *)(temp_r11) + (0x58))) & 0x4000) && ((*(f32 *)((s8 *)(temp_r11) + (0x28))) > lbl_801A9AB4[0])) {
            MoveAnim_Manage(arg0, 1, 0);
        }
    }
    fn_800A5C64(arg0);
}

void Animate_FALUMPASET(void *arg0) {
    f32 temp_f11;
    unsigned long var_r0;
    void *temp_r11;
    void *temp_r11_2;
    void *temp_r11_3;

    temp_r11 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    (*(u16 *)((s8 *)(arg0) + (0x4E))) = 1U;
    if ((s32) (*(u8 *)((s8 *)(temp_r11) + (0x7DF))) == 0x19) {
        var_r0 = (*(u16 *)((s8 *)(temp_r11) + (0x7A6)));
        goto block_6;
    }
    temp_r11_2 = (*(void **)((s8 *)(temp_r11) + (0x61C)));
    var_r0 = (*(s32 *)((s8 *)(temp_r11_2) + (0x58))) & 0x4000;
    if (var_r0 == 0) {
        temp_f11 = (*(f32 *)((s8 *)(temp_r11_2) + (0x28)));
        if (temp_f11 > lbl_801A9AB8[0]) {
            temp_r11_3 = (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (0x20)));
            if (!(temp_f11 <= (((*(f32 *)((s8 *)(temp_r11_3) + (0x14))) + (*(f32 *)((s8 *)(temp_r11_3) + (0x18)))) * lbl_801A9ABC[0]))) {
                var_r0 = 4;
            }
block_6:
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = var_r0;
        }
    }
    fn_800A5C64(arg0);
}

void fn_80104858(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x4E))) = 1;
    fn_800A5C64(arg0);
}

void fn_80104880(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x4E))) = 1;
    fn_800A5C64(arg0);
}

void Animate_REPUBLICGUNSHIP(void *arg0) {
    s16 var_r0;
    u8 temp_r0;

    (*(s16 *)((s8 *)(arg0) + (0x4E))) = 1;
    temp_r0 = (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF)));
    if ((s8) temp_r0 == 0x29) {
        var_r0 = 0x30;
        goto block_4;
    }
    if ((s8) temp_r0 == 0x2A) {
        var_r0 = 0x31;
block_4:
        (*(s16 *)((s8 *)(arg0) + (0x4E))) = var_r0;
    }
    fn_800A5C64(arg0);
}

void fn_801048FC(void *arg0) {
    s32 var_r10;
    void *temp_r11;
    void *temp_r9;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if ((s32) (*(u8 *)((s8 *)(temp_r9) + (0x7DF))) == 0x19) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 1U;
        var_r10 = 0;
        if ((lbl_80409740[(s8) (*(u8 *)((s8 *)(temp_r9) + (0x7DF)))] & 8) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x18))) != 0)) {
            var_r10 = 1;
        }
        if (var_r10 != 0) {
            (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6U;
        } else {
            temp_r11 = (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C)));
            if (!((*(s32 *)((s8 *)(temp_r11) + (0x58))) & 0x4000) && ((*(f32 *)((s8 *)(temp_r11) + (0x28))) > lbl_801A9AC0[0])) {
                MoveAnim_Manage(arg0, 0, 0);
            }
        }
    }
    fn_800A5C64(arg0);
}

void Animate_KAMINOANDROID(void *arg0) {
    u8 temp_r0;
    void *temp_r9;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    temp_r0 = (*(u8 *)((s8 *)(temp_r9) + (0x7DF)));
    if ((s8) temp_r0 == 0x1B) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = (u16) (*(u16 *)((s8 *)(temp_r9) + (0x7A6)));
    } else if ((s8) temp_r0 == 0x20) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2FU;
    } else if (((s8) temp_r0 == 0x23) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x18))) != 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 6U;
    } else if (((s32) (*(s32 *)((s8 *)(arg0) + (0xEF8))) == 0) || ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0xBC))) == 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 1U;
    } else {
        (*(u16 *)((s8 *)(arg0) + (0x4E))) = 0x2FU;
    }
}

void fn_80104A58(void *arg0)
{
  unsigned int temp_r0;
  void *temp_r11;
  void *new_var;
  void *temp_r9;
  temp_r9 = *((void **) (((s8 *) arg0) + 0xEEC));
  if (((s32) (*((u8 *) (((s8 *) temp_r9) + 0x7DF)))) == 0x19)
  {
    *((u16 *) (((s8 *) arg0) + 0x4E)) = (u16) (*((u16 *) (((s8 *) temp_r9) + 0x7A6)));
    return;
  }
  *((u16 *) (((s8 *) arg0) + 0x4E)) = 1U;
  new_var = *((void **) (((s8 *) temp_r9) + 0x61C));
  temp_r11 = new_var;
  temp_r0 = (*((s32 *) (((s8 *) temp_r11) + 0x58))) & 0x4000;
  if ((temp_r0 == 0) && ((*((f32 *) (((s8 *) temp_r11) + 0x28))) > lbl_801A9AC4[0]))
  {
    temp_r9 = arg0;
    *((u16 *) (((s8 *) temp_r9) + 0x4E)) = temp_r0;
  }
  ((s32 (*)(void))MoveAnim_Check)();
}

void fn_80104AC4(void *arg0) {
    s32 temp_r11;
    s32 temp_r29;
    s32 temp_r30;
    void *temp_r10;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;

    temp_r10 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    temp_r9 = (*(void **)((s8 *)(temp_r10) + (0x61C)));
    temp_r11 = (*(s32 *)((s8 *)(temp_r9) + (8)));
    (*(s8 *)((s8 *)(temp_r10) + (0x7B4))) = 1;
    temp_r30 = temp_r11 & 0x40;
    temp_r29 = temp_r11 & 0x80;
    (*(s32 *)((s8 *)(arg0) + (0xF24))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0xF24))) | 0x10000000);
    ((s32 (*)(void))ResetCode)();
    ApplyGravity((u8 *)arg0, NULL, lbl_801A9AC8[0], lbl_801A9AC8[0], NULL);
    temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if ((s32) (*(u8 *)((s8 *)(temp_r9_2) + (0x7DF))) == 0x19) {
        (*(f32 *)((s8 *)(temp_r9_2) + (0x714))) = (f32) ((*(f32 *)((s8 *)(temp_r9_2) + (0x714))) - lbl_80408E9C);
        temp_r9_3 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        if ((*(f32 *)((s8 *)(temp_r9_3) + (0x714))) <= lbl_801A9AC8[0]) {
            (*(s8 *)((s8 *)(temp_r9_3) + (0x7DF))) = -1;
        }
    }
    ShootCode(arg0, temp_r30, temp_r29, 0, 0, 0);
    if ((*(s32 *)((s8 *)(arg0) + (0x20C))) & 0x01000000) {
        ForceCode(arg0, 0, 0, -1, 0);
    }
}

void fn_80104BB4(void *arg0)
{
  unsigned int new_var;
  u16 temp_r0;
  void *temp_r11;
  void *temp_r9;
  temp_r9 = *((void **) (((s8 *) arg0) + 0xEEC));
  if (((s32) (*((u8 *) (((s8 *) temp_r9) + 0x7DF)))) == 0x19)
  {
    *((u16 *) (((s8 *) arg0) + 0x4E)) = (u16) (*((u16 *) (((s8 *) temp_r9) + 0x7A6)));
    return;
  }
  *((u16 *) (((s8 *) arg0) + 0x4E)) = 1U;
  temp_r11 = *((void **) (((s8 *) temp_r9) + 0x61C));
  new_var = *((s32 *) (((s8 *) temp_r11) + 0x58));
  temp_r0 = new_var & 0x4000;
  if ((temp_r0 == 0) && ((*((f32 *) (((s8 *) temp_r11) + 0x28))) > lbl_801A9ACC[0]))
  {
    *((u16 *) (((s8 *) arg0) + 0x4E)) = temp_r0;
  }
  ((s32 (*)(void))MoveAnim_Check)();
}

void fn_80104C20(void *arg0) {
    void *temp_r9;
    void *temp_r9_2;

    ((s32 (*)(void))ResetCode)();
    ApplyGravity((u8 *)arg0, NULL, lbl_801A9AD0[0], lbl_801A9AD0[0], NULL);
    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if ((s32) (*(u8 *)((s8 *)(temp_r9) + (0x7DF))) == 0x19) {
        (*(f32 *)((s8 *)(temp_r9) + (0x714))) = (f32) ((*(f32 *)((s8 *)(temp_r9) + (0x714))) - lbl_80408E9C);
        temp_r9_2 = (*(void **)((s8 *)(arg0) + (0xEEC)));
        if ((*(f32 *)((s8 *)(temp_r9_2) + (0x714))) <= lbl_801A9AD0[0]) {
            (*(s8 *)((s8 *)(temp_r9_2) + (0x7DF))) = -1;
        }
    }
    if ((*(s32 *)((s8 *)(arg0) + (0x20C))) & 0x01000000) {
        ForceCode(arg0, 0, 0, -1, 0);
    }
}

void fn_80104CCC(void *arg0)
{
  int temp_r0;
  void *temp_r11;
  void *temp_r9;
  temp_r9 = *((void **) (((s8 *) arg0) + 0xEEC));
  if (((s32) (*((u8 *) (((s8 *) temp_r9) + 0x7DF)))) == 0x19)
  {
    *((u16 *) (((s8 *) arg0) + 0x4E)) = (u16) (*((u16 *) (((s8 *) temp_r9) + 0x7A6)));
    return;
  }
  *((u16 *) (((s8 *) arg0) + 0x4E)) = 1U;
  temp_r11 = *((void **) (((s8 *) temp_r9) + 0x61C));
  temp_r0 = (*((s32 *) (((s8 *) temp_r11) + 0x58))) & 0x4000;
  if ((temp_r0 == 0) && ((*((f32 *) (((s8 *) temp_r11) + 0x28))) > lbl_801A9AD4[0]))
  {
    *((u16 *) (((s8 *) arg0) + 0x4E)) = temp_r0;
  }
  ((s32 (*)(void))MoveAnim_Check)();
}

void fn_80104D38(void *arg0)
{
  u16 temp_r0;
  void *temp_r11;
  void *temp_r9;
  int new_var;
  temp_r9 = *((void **) (((s8 *) arg0) + 0xEEC));
  if (((s32) (*((u8 *) (((s8 *) temp_r9) + 0x7DF)))) == 0x19)
  {
    *((u16 *) (((s8 *) arg0) + 0x4E)) = (u16) (*((u16 *) (((s8 *) temp_r9) + 0x7A6)));
    return;
  }
  *((u16 *) (((s8 *) arg0) + 0x4E)) = 1U;
  temp_r11 = *((void **) (((s8 *) temp_r9) + 0x61C));
  new_var = (*((s32 *) (((s8 *) temp_r11) + 0x58))) & 0x4000;
  temp_r0 = new_var;
  if ((temp_r0 == 0) && ((*((f32 *) (((s8 *) temp_r11) + 0x28))) > lbl_801A9AD8[0]))
  {
    *((u16 *) (((s8 *) arg0) + 0x4E)) = temp_r0;
  }
  ((s32 (*)(void))MoveAnim_Check)();
}

void Animate_CLONEWALKER(void *arg0)
{
  unsigned long var_r0;
  s8 *new_var;
  unsigned long long pad;
  void *temp_r11;
  s8 *new_var2;
  void *temp_r11_2;
  temp_r11 = *((void **) (((s8 *) arg0) + 0xEEC));
  if (((s32) (*((u8 *) (((s8 *) temp_r11) + 0x7DF)))) == 0x19)
  {
    *((u16 *) (((s8 *) arg0) + 0x4E)) = (u16) (*((u16 *) (((s8 *) temp_r11) + 0x7A6)));
    return;
  }
  *((u16 *) (((s8 *) arg0) + 0x4E)) = 1U;
  new_var2 = (s8 *) temp_r11;
  if (((s32) (*((u8 *) (new_var2 + 0x7DF)))) == 0xB)
  {
    var_r0 = *((u16 *) (temp_r11 + 0x79C));
    goto block_6;
  }
  temp_r11_2 = *((void **) (((s8 *) temp_r11) + 0x61C));
  new_var = ((s8 *) temp_r11_2) + 0x58;
  var_r0 = (*((s32 *) new_var)) & 0x4000;
  if ((var_r0 == 0) && ((*((f32 *) (((s8 *) temp_r11_2) + 0x28))) > lbl_801A9ADC[0]))
  {
    block_6:
    *((u16 *) (((s8 *) arg0) + 0x4E)) = var_r0;

  }
  ((s32 (*)(void))MoveAnim_Check)();
}

/* Retail .rodata 0x801A9A84..0x801A9AE0 (stripped/unmatched pool). */
static const u32 unk_801A9A84[23] = {
    0, 0x3E4CCCCD, 0x3F333333, 0x3DCCCCCD, 0, 0x3E800000, 0x3F800000, 0x3F800000,
    0x40800000, 0x3F000000, 0x3F800000, 0x46800000, 0, 0, 0x3F000000, 0,
    0, 0, 0, 0, 0, 0, 0,
};

void Animate_TRAININGREMOTE(void *arg0) {
    u8 *p = arg0;
    s8 s = *(s8 *)(*(u8 **)(p + 0xEEC) + 0x7DF);

    if (s == 0x1B) {
        *(s16 *)(p + 0x4E) = 0x47;
    } else if (s == 0x23 && *(s32 *)(*(u8 **)(*(u8 **)(p + 0x60) + 0xC) + 0x18) != 0) {
        *(s16 *)(p + 0x4E) = 6;
    } else {
        *(s16 *)(p + 0x4E) = 1;
    }
    if (*(f32 *)(*(u8 **)(*(u8 **)(p + 0xEEC) + 0x61C) + 0x28) > 0.0f) {
        fn_8006DCD4(lbl_801A997C, p + 0x90);
    }
}

void fn_80104EB4(s32 arg0) {
    ((s32 (*)(void))ResetCode)();
    ApplyGravity((u8 *)arg0, NULL, lbl_801A9AE4[0], lbl_801A9AE4[0], NULL);
}

void Animate_DEXTER(void *arg0) {
    unsigned long temp_r0;
    void *temp_r11;

    (*(s16 *)((s8 *)(arg0) + (0x4E))) = 1;
    temp_r11 = (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C)));
    temp_r0 = (*(s32 *)((s8 *)(temp_r11) + (0x58))) & 0x4000;
    if ((temp_r0 == 0) && ((*(f32 *)((s8 *)(temp_r11) + (0x28))) > lbl_801A9AE8[0])) {
        (*(s16 *)((s8 *)(arg0) + (0x4E))) = temp_r0;
    }
    fn_800A5C64(arg0);
}

void fn_80104F50(s32 arg0) {
    ((s32 (*)(void))ResetCode)();
    ApplyGravity((u8 *)arg0, NULL, lbl_801A9AEC[0], lbl_801A9AEC[0], NULL);
}

void Animate_WA7(void *arg0)
{
  unsigned long temp_r0;
  void *temp_r11;
  *((s16 *) (((s8 *) arg0) + 0x4E)) = 1;
  temp_r11 = *((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0xEEC)))) + 0x61C));
  temp_r0 = (*((s32 *) (((s8 *) temp_r11) + 0x58))) & 0x4000;
  if ((temp_r0 == 0) && ((*((f32 *) (((s8 *) temp_r11) + 0x28))) > lbl_801A9AF0[0]))
  {
    *((s16 *) (((s8 *) arg0) + 0x4E)) = temp_r0;
    fn_8006DCD4(lbl_801A9998, arg0 + 0x90);
  }
  fn_800A5C64(arg0);
}

void InitObstacleChains(void *world)
{
    u8 *obstacle = *(u8 **)((u8 *)world + 0x238);
    u8 *counts;
    s32 i;

    memset((u8 *)world + 0x250, 0, 0x40);
    memset((u8 *)world + 0x290, 0, 0x40);
    if (obstacle != NULL) {
        i = 0;
        if (i < *(s32 *)((u8 *)world + 0x23C)) {
            do {
                if ((s8)obstacle[0x71] != -1) {
                    if (obstacle[0x72] == 0) {
                        s32 j = 0;
                        counts = (u8 *)world + 0x290;
                        *(u32 *)(obstacle + 0x18) &= ~0x20000U;
                        if (j < obstacle[0x1E]) {
                            u8 *entry = obstacle + 0xA8;
                            struct ObstacleFlagEntry *flags = (void *)(obstacle + 0xD8);
                            do {
                                if ((flags++->flags & 0x18) == 0) {
                                    NuSpecialSetVisibility(entry, 1);
                                }
                                j++;
                                entry += 0x34;
                            } while (j < obstacle[0x1E]);
                        }
                    } else {
                        s32 j = 0;
                        counts = (u8 *)world + 0x290;
                        *(u32 *)(obstacle + 0x18) |= 0x20000U;
                        if (j < obstacle[0x1E]) {
                            u8 *entry = obstacle + 0xA8;
                            struct ObstacleFlagEntry *flags = (void *)(obstacle + 0xD8);
                            do {
                                if ((flags++->flags & 0x18) == 0) {
                                    NuSpecialSetVisibility(entry, 0);
                                }
                                j++;
                                entry += 0x34;
                            } while (j < obstacle[0x1E]);
                        }
                    }
                    {
                        u8 index = obstacle[0x71];
                        u8 state = obstacle[0x72];
                        if ((s8)state + 1 > counts[(s8)index]) {
                            counts[(s8)index] = state + 1;
                        }
                    }
                }
                i++;
                obstacle += *(u16 *)(obstacle + 0x1C);
            } while (i < *(s32 *)((u8 *)world + 0x23C));
        }
    }
}

/* Retail .rodata 0x801A9AE4..0x801A9B44 (stripped/unmatched pool). */
static const u32 unk_801A9AE4[24] = {
    0, 0, 0, 0, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65,
    0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74,
    0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100,
};

s32 fn_80105194(struct Fn80105194Self *arg0) {
    s32 n;
    s32 i;
    s32 j;
    char *p;
    struct Fn80105194Obj *obj;
    s32 fl;
    if (arg0 != NULL) {
        n = 0;
        for (i = 0; i < arg0->count; i++) {
            if ((arg0->entries[i].flags & 0x18) == 0) {
                obj = arg0->entries[i].obj;
                if (obj != NULL) {
                    fl = obj->flags;
                    if (!(fl & 0x10000000)) {
                        if (fl & 0x80000000) return 0;
                        if (obj->f4C <= 1.0f) return 0;
                    } else {
                        n++;
                    }
                } else {
                    j = 0;
                    p = *(char **)((char *)lbl_80409410 + 0x5D4);
                    while (p != 0 && j < *(s32 *)((char *)lbl_80409410 + 0x5D8)) {
                        if (fn_80013890(*(s32 *)p + 4, &arg0->entries[i]) != 0) {
                            if (!(*(u16 *)(*(char **)p + 0x20) & 0x100)) return 0;
                            p = 0;
                        } else {
                            j++;
                            p += *(u16 *)(p + 8);
                        }
                    }
                }
            }
        }
        if (n < arg0->count) return 1;
    }
    return 0;
}

void UpdateObstacleChains(u8 *world)
{
    u8 *obstacle = *(u8 **)(world + 0x238);
    s32 i;

    if (obstacle != NULL) {
        i = 0;
        if (i < *(s32 *)(world + 0x23C)) {
            do {
                if ((s8)obstacle[0x71] != -1 && !(*(u32 *)(obstacle + 0x18) & 0x20000) &&
                    fn_80105194((struct Fn80105194Self *)obstacle) != 0) {
                    s32 next = (s8)obstacle[0x73];
                    u8 *nextObstacle;

                    if (next == -1) {
                        next = (s8)obstacle[0x72] + 1;
                    }
                    nextObstacle = FindObstacleState(world, (s8)obstacle[0x71], next);
                    if (nextObstacle != NULL) {
                        u8 *states = world + 0x250;
                        u16 sound;
                        *(u32 *)(obstacle + 0x18) |= 0x20000;
                        SetObstacleStateVisibility(obstacle, 0);
                        sound = *(u16 *)(obstacle + 0x28);
                        if ((u16)(sound + 2) > 1) {
                            fn_8006DE5C((s16)sound, (s32)(obstacle + 0x38));
                        }
                        fn_80105DEC(obstacle, NULL);
                        *(u32 *)(nextObstacle + 0x18) &= ~0x20000U;
                        SetObstacleStateVisibility(nextObstacle, 1);
                        fn_801093A4(world, nextObstacle);
                        states[(s8)obstacle[0x71]] = next;
                    }
                }
                i++;
                obstacle += *(u16 *)(obstacle + 0x1C);
            } while (i < *(s32 *)(world + 0x23C));
        }
    }
}

void SetObstacleChainPhase(u8 *world, s32 group, s32 state)
{
    u8 *obstacle = *(u8 **)(world + 0x238);

    if (obstacle != NULL) {
        u8 *selected = NULL;
        s32 i = 0;

        if (i < *(s32 *)(world + 0x23C)) {
            do {
                if ((s8)obstacle[0x71] == group) {
                    fn_80105DEC(obstacle, NULL);
                    fn_801093A4(world, obstacle);
                    if ((s8)obstacle[0x72] == state) {
                        selected = obstacle;
                    } else {
                        *(u32 *)(obstacle + 0x18) |= 0x20000;
                        SetObstacleStateVisibility(obstacle, 0);
                    }
                }
                i++;
                obstacle += *(u16 *)(obstacle + 0x1C);
            } while (i < *(s32 *)(world + 0x23C));
        }
        if (selected != NULL) {
            *(u32 *)(selected + 0x18) &= ~0x20000U;
            SetObstacleStateVisibility(selected, 1);
            if (*(u32 *)(selected + 0x18) & 0x40000) {
                u8 *counts = world + 0x290;
                s32 index = (s8)selected[0x71];
                s32 stage = (s8)selected[0x72];

                if (stage + 1 == counts[index] && selected[0x22] == 2) {
                    SetGadgetOn(world, selected, 0);
                }
            }
        }
    }
}

void InitObstaclesOnce(u8 *world)
{
    struct nuvec_s origin;
    struct nuvec_s lo;
    struct nuvec_s hi;
    u8 *entry = *(u8 **)(world + 0x238);

    if (entry != NULL) {
        s32 count = *(s32 *)(world + 0x23C);
        s32 i = 0;
        if (i < count) {
            f32 extent = lbl_801A9B48[0];
            do {
                s32 next = i + 1;
                if (entry[0x22] == 1 && (*(u32 *)(entry + 0x18) & 0x10)) {
                    u8 *anchor = *(u8 **)(entry + 0x68);
                    if (anchor != NULL) {
                        struct nuvec_s *source = *(struct nuvec_s **)(anchor + 8);
                        u8 *closest = NULL;
                        s32 j = 0;
                        f32 best = lbl_801A9B4C[0];
                        u8 *candidate;
                        f32 originX, originY, originZ;

                        origin = *source;
                        originX = origin.x;
                        originY = origin.y;
                        originZ = origin.z;
                        lo.x = originX - extent;
                        lo.y = originY - extent;
                        lo.z = originZ - extent;
                        hi.x = originX + extent;
                        hi.y = originY + extent;
                        hi.z = originZ + extent;
                        candidate = *(u8 **)(world + 0x238);
                        if (j < count) {
                            do {
                                if (j != i) {
                                    f32 x = ((struct nuvec_s *)(candidate + 0x38))->x;
                                    if (x >= ((const volatile struct nuvec_s *)&lo)->x && x <= ((const volatile struct nuvec_s *)&hi)->x) {
                                        f32 y = ((struct nuvec_s *)(candidate + 0x38))->y;
                                        if (y >= ((const volatile struct nuvec_s *)&lo)->y && y <= ((const volatile struct nuvec_s *)&hi)->y) {
                                            f32 z = ((struct nuvec_s *)(candidate + 0x38))->z;
                                            if (z >= ((const volatile struct nuvec_s *)&lo)->z && z <= ((const volatile struct nuvec_s *)&hi)->z) {
                                                f32 distance = fn_8000CD08(candidate + 0x38, &origin, NULL);
                                                if (distance < best) {
                                                    best = distance;
                                                    closest = candidate;
                                                }
                                            }
                                        }
                                    }
                                }
                                j++;
                                candidate += *(u16 *)(candidate + 0x1C);
                            } while (j < *(s32 *)(world + 0x23C));
                        }

                        if (closest != NULL) {
                            *(u32 *)(closest + 0x18) |= 0x10000000;
                        }
                    }
                }
                i = next;
                entry += *(u16 *)(entry + 0x1C);
                count = *(s32 *)(world + 0x23C);
            } while (i < count);
        }
    }
}

/* Retail .rodata 0x801A9B48..0x801A9B58 (stripped/unmatched pool). */
static const u32 unk_801A9B48[4] = {
    0x3E4CCCCD, 0x3F800000, 0x40400000, 0x7F7FFFFF,
};

void NuAnimCurveSetApplyToMatrix(void *, void *, void *);
void *fn_800133E4(void *);
s32 NuSpecialGetInstanceix(void *);
void fn_80016944(void *, f32, void *);
s32 ResetHGobjAnim(void *);

struct Fn80105DEC_Mtx {
    f32 m[16];
};

struct Fn80105DEC_Inst {
    struct Fn80105DEC_Mtx mtx; /* 0x00 */
    u8 pad40[0x18];
    f32 time; /* 0x58 */
    u8 animIdx; /* 0x5C */
    u8 pad5D[3];
};

struct Fn80105DEC_Entry {
    u8 *scn; /* 0x00 */
    u8 pad04[0x2C];
    u8 flags; /* 0x30 */
    u8 unk31; /* 0x31 */
    s16 unk32; /* 0x32 */
};

struct Fn80105DEC_Obj {
    u8 pad00[0x18];
    u32 flags; /* 0x18 */
    u8 pad1C[2];
    u8 count; /* 0x1E */
    u8 unk1F; /* 0x1F */
    u8 unk20; /* 0x20 */
    u8 pad21[2];
    u8 unk23; /* 0x23 */
    u8 pad24[0x6C];
    f32 unk90; /* 0x90 */
    u8 pad94[0xC];
    s32 unkA0; /* 0xA0 */
    u8 padA4[4];
    struct Fn80105DEC_Entry entries[1]; /* 0xA8 */
};

struct Fn80105DEC_Force {
    u8 pad00[4];
    u8 spec[0x48]; /* 0x04 */
    u8 *info; /* 0x4C */
    u8 pad50[0xA4];
};

void *fn_80105DEC(u8 *arg0, const char *arg1) {
    struct Fn80105DEC_Obj *obj = (struct Fn80105DEC_Obj *)arg0;
    s32 i;

    if (obj == NULL) {
        u8 *found = scene_find(lbl_80409410, arg1);
        obj = (struct Fn80105DEC_Obj *)found;
    }
    if (obj != NULL) {
        obj->flags &= ~0x20;
        obj->unk1F = 0;
        obj->unk20 = 0;
        obj->unk23 = 0;
        obj->unk90 = 0.0f;
        obj->unkA0 = 0;

        for (i = 0; i < obj->count; i++) {
            if ((obj->entries[i].flags & 0x18) == 0) {
                s32 ok = 1;
                s32 j;
                for (j = 0; j < *(s32 *)(lbl_80409410 + 0x590); j++) {
                    if (fn_80013890((s32)(*(struct Fn80105DEC_Force **)(lbl_80409410 + 0x58C))[j].spec, &obj->entries[i]) != 0) {
                        s32 t = *(s32 *)((*(struct Fn80105DEC_Force **)(lbl_80409410 + 0x58C))[j].info + 4);
                        if (t == 0x19 || t == 0x1A) {
                            ok = 0;
                            break;
                        }
                    }
                }
                if (ok != 0 && ResetHGobjAnim(&obj->entries[i]) != 0) {
                    struct Fn80105DEC_Inst *inst = (struct Fn80105DEC_Inst *)NuSpecialGetInstAnim(&obj->entries[i]);
                    if (inst != NULL) {
                        u8 *scn = obj->entries[i].scn;
                        u8 *anim = (*(u8 ***)(scn + 0x50))[inst->animIdx];
                        if (anim != NULL) {
                            struct Fn80105DEC_Mtx *pos = (struct Fn80105DEC_Mtx *)fn_800133E4(&obj->entries[i]);
                            s32 animTime[5];
                            fn_80016944(anim, 1.0f, animTime);
                            NuAnimCurveSetApplyToMatrix(**(void ***)((u8 *)(*(void ***)(anim + 0xC))[animTime[2]] + 8), animTime, inst);
                            inst->time = 1.0f;
                            (*(struct Fn80105DEC_Mtx **)(scn + 0x4C))[inst - *(struct Fn80105DEC_Inst **)(scn + 0x48)] = inst->mtx;
                            inst->mtx.m[12] += pos->m[12];
                            inst->mtx.m[13] += pos->m[13];
                            inst->mtx.m[14] += pos->m[14];
                        }
                    }
                }
                obj->entries[i].unk31 = 0;
            }
        }

        if (*(s32 *)(lbl_80409410 + 0x1C4) != 0) {
            for (i = 0; i < obj->count; i++) {
                obj->entries[i].unk32 = -1;
                if (NuSpecialExists(&obj->entries[i]) != 0) {
                    obj->entries[i].unk32 = NuSpecialGetInstanceix(&obj->entries[i]);
                }
            }
        }
        return obj;
    }
    return NULL;
}

void StartObstacleCamera(void *arg0) {
    u8 *p = arg0;
    s32 i;
    s32 found;
    u8 *e;
    u8 *h;
    void *d;

    if (*(void **)(p + 0x6C) != NULL && *(f32 *)(p + 0x7C) - *(f32 *)(p + 0x78) > 0.0f) {
        if (*(f32 *)(p + 0x78) == 0.0f && *(f32 *)(p + 0x80) == 0.0f) {
            ResetGameCamera(MenuHeader);
        }
        found = -1;
        h = *(u8 **)(p + 0x6C);
        for (i = 0; i < *(u8 *)(p + 0x1E) && found == -1;) {
            if (p[0xD8 + i * 0x34] & 0x20) {
                found = *(u8 *)(p + 0x1E);
            } else {
                i++;
            }
        }
        if (found != -1) {
            d = *(void **)(h + 8);
            GameCameraMakeMiniCut2(d, NuSpecialGetDrawPos(p + 0xA8 + i * 0x34), *(f32 *)(p + 0x78), *(f32 *)(p + 0x7C),
                        *(f32 *)(p + 0x80), *(f32 *)(p + 0x84), 1, 1);
        } else {
            GameCameraMakeMiniCut(h, 1, *(f32 *)(p + 0x78), *(f32 *)(p + 0x7C), *(f32 *)(p + 0x80), *(f32 *)(p + 0x84));
        }
    }
}

void TriggerObstacle(u8 *obj, u8 *player)
{
    s32 i;
    struct TrigEntry *t;
    u8 *e;

    obj[0x1F] = 1;
    for (i = 0; i < obj[0x1E]; i++) {
        t = (struct TrigEntry *)(obj + 0xA8) + i;
        if (!(t->flags & 0x18)) {
            *(struct TrigVec *)NuSpecialGetDrawPos(t) = t->pos;
            if (StartHGobjAnim(t) != 0) {
                t->hit = 1;
            }
            if ((u16)(*(u16 *)(obj + 0x24) + 2) > 1) {
                fn_8006DE5C(*(s16 *)(obj + 0x24), (s32)(obj + 0x38));
            }
            if (*(s16 *)(obj + 0x26) != -1) {
                fn_8006DE5C(*(s16 *)(obj + 0x26), (s32)(obj + 0x38));
            }
        }
    }
    StartObstacleCamera(obj);
    if (player != NULL) {
        e = *(u8 **)(player + 0xEEC);
        if (e != NULL) {
            if (obj[0x22] == 1) {
                NewRumble(**(s32 **)(e + 0x61C), lbl_801A9B64[0]);
            } else {
                fn_800D4E70(player);
            }
        } else {
            JudderGameCamera(MenuHeader, 0, 0, lbl_801A9B64[0]);
        }
    }
}

void UpdateObstacles(u8 *world)
{
    s32 notified[256];
    u8 *obstacle = *(u8 **)(world + 0x238);

    if (obstacle != NULL) {
        s32 index;
        /* Retail clears 0xFF bytes of the word-indexed table. */
        memset(notified, 0, 0xFF);
        for (index = 0; index < *(s32 *)(world + 0x23C); index++) {
            s32 pending = 0;
            if (!(*(u32 *)(obstacle + 0x18) & 0x20000)) {
                s32 finished;
                s32 i;
                if (obstacle[0x1F] != 0) {
                    i = 0;
                    if (i < obstacle[0x1E]) {
                        u32 complete = 2;
                        u8 *part = obstacle;
                        /* Materialize the state before copying the part cursor. */
                        asm("" : "+r"(part) : "r"(complete));
                        do {
                            if ((part[0xD8] & 0x18) == 0 && part[0xD9] == 1) {
                                pending++;
                                if (*(s32 *)(*(u8 **)(part + 0xB4) + 0x50) >= 0) {
                                    part[0xD9] = complete;
                                    obstacle[0x20]++;
                                }
                            }
                            i++;
                            part += 0x34;
                        } while (i < obstacle[0x1E]);
                    }
                    if (obstacle[0x20] == pending && obstacle[0x1F] != 2) {
                        u16 sound = *(u16 *)(obstacle + 0x28);
                        obstacle[0x1F] = 2;
                        if ((u16)(sound + 2) > 1) {
                            fn_8006DE5C((s16)sound, (s32)(obstacle + 0x38));
                        }
                    }
                }
                finished = 0;
                i = 0;
                if (finished < obstacle[0x1E]) {
                    u8 *object = obstacle + 0xA8;
                    u8 *part = obstacle;
                    do {
                        u8 flags = part[0xD8];
                        u32 mask = flags & 0x18;
                        /* Keep the mask separate from its test. */
                        asm("" : "+r"(mask));
                        if (mask == 0) {
                            u8 *animation = *(u8 **)(part + 0xB4);
                            if (animation != NULL && *(s32 *)(animation + 0x50) < 0) {
                                s16 next = *(s16 *)(part + 0xDA);
                                finished = 1;
                                if (next != -1 && (flags & 0x40)) {
                                    AddShoveObject(object, next);
                                }
                            }
                        }
                        i++;
                        object += 0x34;
                        part += 0x34;
                    } while (i < obstacle[0x1E]);
                }
                if (finished != 0 && notified[index] == 0) {
                    s16 sound;
                    notified[index] = 1;
                    sound = *(s16 *)(obstacle + 0x2C);
                    if (sound != -1 && !(*(u32 *)(obstacle + 0x18) & 0x08000000)) {
                        *(u32 *)(obstacle + 0x18) |= 0x08000000;
                        fn_8006DE5C(sound, (s32)(obstacle + 0x38));
                    }
                }
            }
            obstacle += *(u16 *)(obstacle + 0x1C);
        }
    }
}

void CloseDoorObstacle(const char *name, u8 *door)
{
    register u32 flags asm("r0");
    u32 savedFlags;
    s32 changed;
    s32 i;

    if (name != NULL) {
        door = scene_find(lbl_80409410, name);
    }
    if (door == NULL) {
        return;
    }

    flags = *(u32 *)(door + 0x18);
    savedFlags = flags;
    asm("" : "+r"(savedFlags) : "r"(flags));
    if (flags & 0x1000) {
        f32 timer = *(f32 *)(door + 0x90);
        if (timer > lbl_801A9BC8[0]) {
            *(f32 *)(door + 0x90) = timer - lbl_80408E9C;
            return;
        }
    }

    flags = (savedFlags | 0x80) ^ 0x80;
    flags &= ~0x1000;
    flags &= ~0x20;
    *(u32 *)(door + 0x18) = flags;
    changed = 0;
    i = 0;
    if (changed < door[0x1E]) {
        f32 end = lbl_801A9BCC[0];
        s32 offset = 0;
        struct ObstacleFlagEntry *entries = (void *)(door + 0xD8);

        do {
            if ((entries++->flags & 0x18) == 0) {
                u8 *part;
                u8 *base = door + 0xB4;
                register u8 *copy asm("r11") = base;
                asm("" : "+r"(base));
                part = *(u8 **)(base + offset);
                if (part != NULL) {
                    f32 speed;
                    if (*(s32 *)(part + 0x50) >= 0 && *(f32 *)(part + 0x4C) > end) {
                        speed = *(f32 *)(part + 0x54);
                        changed = 1;
                    } else if (*(u32 *)(door + 0x18) & 0x800) {
                        part = *(u8 **)(copy + offset);
                        if (!(*(f32 *)(part + 0x4C) > end)) {
                            goto nextPart;
                        }
                        speed = *(f32 *)(part + 0x54);
                    } else {
                        goto nextPart;
                    }
                    *(f32 *)(part + 0x40) = -speed;
                    part = *(u8 **)(copy + offset);
                    *(u32 *)(part + 0x50) |= 0x80000000;
                }
            }
nextPart:
            i++;
            offset += 0x34;
        } while (i < door[0x1E]);
    }

    if (changed != 0) {
        s16 sound;
        flags = *(u32 *)(door + 0x18);
        if (flags & 0x80) {
            return;
        }
        sound = *(s16 *)(door + 0x28);
        if (sound == -2) {
            return;
        }
        if (sound != -1) {
            fn_8006DE5C(sound, (s32)(door + 0x38));
        } else if (flags & 0x10000000) {
            fn_8006DCD4(lbl_801A9BB0, door + 0x38);
        } else if (!(flags & 0x40) || !(*(f32 *)(door + 0x48) < lbl_801A9BD0[0])) {
            fn_8006DCD4(lbl_801A9BBC, door + 0x38);
        }
    }
}

void UpdateDoorObstacleAllPlayers(u8 *door)
{
    f32 wide = *(f32 *)(door + 0x48);
    f32 radius;
    f32 margin;
    f32 farRadius;
    f32 nearRadius;
    s32 close;
    s32 nearCount;
    s32 open;
    s32 farCount;
    s32 eligible;
    u8 *player;
    s32 i;

    radius = wide > lbl_801A9BD4[0] ? wide : *(f32 *)(door + 0x44);

    close = 0;
    nearCount = 0;
    margin = radius * lbl_801A9BD8[0];
    open = 0;
    nearRadius = radius - margin;
    farCount = 0;
    farRadius = radius + margin;
    eligible = 0;
    nearRadius *= nearRadius;
    player = lbl_80409430;
    farRadius *= farRadius;
    i = 0;

    if (i < lbl_8040B058) {
        do {
            if (*(s32 *)(player + 0x20C) < 0 && ((s8 *)player)[0x284] != -1
                && (*(u32 *)(player + 0x105C) & 1)) {
                s8 room;

                eligible++;
                if ((*(u32 *)(door + 0x18) & 0x40) && player[0x285] == 0
                    && (*(u8 **)(player + 0xEEC))[0x7CB] != 1) {
                    close = 1;
                    break;
                }

                room = ((s8 *)door)[0x21];
                if (room != -1) {
                    if (!player[0x107C] || ((s8 *)player)[0x650] != room) {
                        close = 1;
                        break;
                    }
                } else {
                    f32 distance = fn_8000CD08(player + 0x6C, door + 0x38, NULL);

                    if (distance < nearRadius) {
                        nearCount++;
                    } else if (distance > farRadius) {
                        farCount++;
                    }
                }
            }
            i++;
            player += 0x1098;
        } while (i < lbl_8040B058);
    }

    if (!open && !close) {
        if (nearCount == eligible) {
            open = 1;
        } else if (farCount == eligible) {
            close = 1;
        }
    }

    if (open) {
        OpenDoorObstacle(0, door, 1, 0, lbl_801A9BD4[0]);
    } else if (close) {
        CloseDoorObstacle(NULL, door);
    }
}

void OpenAllDoors(void *world)
{
    u8 *obstacle = *(u8 **)((u8 *)world + 0x238);
    u8 *scene;
    s32 i;

    if (obstacle == NULL) {
        return;
    }

    scene = lbl_80409410;
    i = 0;
    if (i < *(s32 *)(scene + 0x23C)) {
        const f32 *endTime = lbl_801A9BF0;
        u8 *loopScene = scene;

        /* Keep the scene pointer copy after the outer guard. */
        asm("" : "+r"(loopScene));

        do {
            if (obstacle[0x22] == 1) {
                u32 flags = *(u32 *)(obstacle + 0x18);

                if (flags & 8) {
                    if (flags & 0x04000000) {
                        flags &= ~8U;
                    } else {
                        s32 j = 0;
                        if (j < obstacle[0x1E]) {
                            f32 time = *endTime;
                            struct ObstacleFlagEntry *entries = (void *)(obstacle + 0xD8);
                            s32 offset = 0;

                            do {
                                if ((entries++->flags & 0x18) == 0) {
                                    u8 *base = obstacle + 0xB4;
                                    u8 *part = *(u8 **)(base + offset);

                                    if (part != NULL) {
                                        *(u32 *)(part + 0x50) |= 0x80000000;
                                        part = *(u8 **)(base + offset);
                                        *(f32 *)(part + 0x4C) = time;
                                    }
                                }
                                j++;
                                offset += 0x34;
                            } while (j < obstacle[0x1E]);
                        }
                        flags = *(u32 *)(obstacle + 0x18) | 0xA8;
                    }
                    *(u32 *)(obstacle + 0x18) = flags;
                }
            }
            i++;
            obstacle += *(u16 *)(obstacle + 0x1C);
        } while (i < *(s32 *)(loopScene + 0x23C));
    }
}

void CheckDoorTriggers(u8 *world)
{
    struct ObstacleDoorGroup *group = *(struct ObstacleDoorGroup **)(world + 0x248);
    s32 i;

    if (group == NULL) {
        return;
    }

    for (i = 0; i < *(s32 *)(world + 0x24C); i++) {
        if (!(*(u32 *)(group->door + 0x18) & 0x20)) {
            register s32 j asm("r30") = 0;
            u32 lastCount;
            register u32 loadedCount asm("r0");
            u8 **condition;
            s32 required;
            u8 *door;
            u32 flags;

            /* The timer loop compares the raw count and carries a copy into both scans. */
            loadedCount = group->partCount;
            lastCount = loadedCount;
            asm("" : "+r"(lastCount) : "r"(loadedCount));
            if (j < (s32)loadedCount) {
                f32 frame = lbl_80408E9C;
                u8 **part = group->parts;
                f32 zero = lbl_801A9BF4[0];
                do {
                    *(f32 *)(*part + 0xA4) -= frame;
                    if (*(f32 *)(*part + 0xA4) < zero) {
                        *(f32 *)(*part + 0xA4) = zero;
                    }
                    j++;
                    part++;
                    loadedCount = group->partCount;
                    lastCount = loadedCount;
                    asm("" : "+r"(lastCount) : "r"(loadedCount));
                } while (j < (s32)loadedCount);
            }
            if (lbl_804091F8 != 0) {
                register u32 rawRequired asm("r0") = group->required;
                s32 marked;
                register u32 limited asm("r0");

                required = rawRequired;
                asm("" : "+r"(required) : "r"(rawRequired));
                if (rawRequired == 0) {
                    goto allParts;
                }
                limited = (u8)lastCount;
                asm("" : "+r"(limited));
                marked = 0;
                if (limited != 0) {
                    register s32 remaining asm("r30") = limited;
                    u8 **part = group->parts;
                    do {
                        if (*(u32 *)(*part++ + 0x18) & 0x80) {
                            marked++;
                        }
                        /* Keep the countdown in a GPR instead of CTR. */
                        asm("" : "+r"(remaining));
                    } while (--remaining != 0);
                }
                if (marked < required) {
                    goto nextGroup;
                }
            } else {
                register u32 limited asm("r0");
allParts:
                limited = (u8)lastCount;
                asm("" : "+r"(limited));
                j = 0;
                if (j < (s32)limited) {
                    s32 partCount = limited;
                    u8 **part;

                    asm("" : "+r"(partCount));
                    part = group->parts;
                    do {
                        if (!(*(u32 *)(*part++ + 0x18) & 0x80)) {
                            goto nextGroup;
                        }
                        j++;
                    } while (j < partCount);
                }
            }

            j = 0;
            condition = group->conditions;
            do {
                u8 *obstacle = *condition++;
                if (obstacle != NULL && !(*(u16 *)(obstacle + 0x20) & 1)) {
                    goto nextGroup;
                }
                j++;
            } while (j <= 1);

            door = group->door;
            flags = *(u32 *)(door + 0x18);
            if (flags & 8) {
                *(u32 *)(door + 0x18) = flags ^ 8;
            }
            if (!(group->flags & 1)) {
                *(u32 *)(group->door + 0x18) |= 0x20;
            }
            OpenDoorObstacle(0, group->door, 1, 0, lbl_801A9BF4[0]);
            if (!(group->flags & 1)) {
                j = 0;
                if (j < group->partCount) {
                    u8 **part = group->parts;
                    do {
                        *(u32 *)(*part + 0x18) |= 0x20;
                        j++;
                        OpenDoorObstacle(0, *part++, 1, 0, lbl_801A9BF4[0]);
                    } while (j < group->partCount);
                }
            }
        }
nextGroup:
        group = (struct ObstacleDoorGroup *)((u8 *)group + group->size);
    }
}

void fn_8010859C(void *controllerPool)
{
    register s32 *firstList asm("r3");
    s32 *activeList;
    u8 *entry;

    if (controllerPool == NULL) {
        return;
    }

    firstList = (s32 *)((u8 *)controllerPool + 0x10);
    /* Form the initial call argument before preserving the list cursor. */
    asm("" : : "r"(firstList));
    activeList = firstList;
    entry = (u8 *)fn_800076C4(firstList);
    if (entry != NULL) {
        do {
            struct nuhspecial_s *special = (void *)(entry + 8);
            u32 flags;
            u16 mask;
            s32 i;

            if (*(s32 *)(entry + 0x15C) < 0 && NuSpecialGetVisibility(special) == 0) {
                flags = 0;
            } else {
                u8 *animation = NuSpecialGetInstAnim(special);
                s32 frame;
                s32 index;
                s32 bit;
                u8 *frameMasks;

                if (animation != NULL) {
                    frame = (s32)*(f32 *)(animation + 0x4C);
                } else {
                    frame = 1;
                }
                if (frame <= 0) {
                    frame = 1;
                } else if (frame > 0x400) {
                    frame = 0x400;
                }

                frame--;
                bit = frame / 32;
                index = frame;
                frameMasks = entry + 0xDC;
                /* Each word holds the same frame offset from all groups of 32. */
                flags = *(u32 *)(frameMasks + ((index - bit * 32) << 2)) & (1U << bit);
            }
            if (flags != 0) {
                mask = *(u16 *)(entry + 0xD8);
            } else {
                mask = *(u16 *)(entry + 0xDA);
            }

            i = 0;
            if (i < *(s32 *)(entry + 0x14)) {
                struct nuhspecial_s *active = (void *)(entry + 0x18);
                struct nuhspecial_s *inactive = active;

                do {
                    if ((mask >> i) & 1) {
                        NuSpecialSetVisibility(active, 1);
                    } else {
                        NuSpecialSetVisibility(inactive, 0);
                    }
                    i++;
                    inactive++;
                    active++;
                } while (i < *(s32 *)(entry + 0x14));
            }

            entry = (u8 *)fn_800076CC(activeList, (s32 *)entry);
        } while (entry != NULL);
    }
}

void ResetObstacleBits(u8* a)
{
    *(s32*)(a + 16) = 0;
    *(s32*)(a + 20) = 0;
}

void LockDoor(const char* name, u8* entry)
{
    if (entry) *(u32*)(entry + 0x18) |= 8;
    else if (name) {
        entry = scene_find(lbl_80409410, name);
        if (entry) *(u32*)(entry + 0x18) |= 8;
    }
}

void UnLockDoor(const char* name, u8* entry)
{
    if (entry) *(u32*)(entry + 0x18) &= ~8;
    else if (name) {
        entry = scene_find(lbl_80409410, name);
        if (entry) *(u32*)(entry + 0x18) &= ~8;
    }
}

/* Retail .rodata 0x801A9B64..0x801A9CA0 (stripped/unmatched pool). */
static const u32 unk_801A9B64[79] = {
    0x3F000000, 0, 0x49F42400, 0x40066666, 0x3F2A7EFA, 0x43300000, 0x80000000, 0x3F800000,
    0x4450616E, 0x656C4163, 0x74000000, 0x53775050, 0x61640000, 0x446F6F72, 0x4F70656E, 0,
    0, 0x3F800000, 0x3E800000, 0x4450616E, 0x656C4469, 0x73000000, 0x446F6F72, 0x436C6F73,
    0x65000000, 0, 0x3F800000, 0x3E800000, 0, 0x3DCCCCCD, 0, 0x4CBEBC20,
    0x3DCCCCCD, 0x49742400, 0x3F800000, 0x7F7FFFFF, 0, 0, 0x4E656743, 0x5F4D6167,
    0x6E657443, 0x6F696C53, 0, 0x3F800000, 0x7F7FFFFF, 0x4E656743, 0x5F4D6167, 0x6E657443,
    0x6F696C00, 0x4E656743, 0x5F4D6167, 0x6E657443, 0x6F696C48, 0, 0, 0x3F800000,
    0x3DFAE147, 0x6E67635F, 0x6F626A2F, 0x2E2E2F6F, 0x62737461, 0x636C652E, 0x63000000, 0x4F626A65,
    0x6374436F, 0x6E74726F, 0x6C6C6572, 0x43726561, 0x74653A20, 0x496E6372, 0x65617365, 0x206E756D,
    0x62657220, 0x6F662063, 0x6F6E7472, 0x6F6C6C65, 0x72732066, 0x726F6D20, 0x25640000,
};

void SetDoorOpenedObstacle(struct Fn80105194Self *arg0) {
    s32 i;
    for (i = 0; i < arg0->count; i++) {
        if ((arg0->entries[i].flags & 0x18) == 0 && arg0->entries[i].obj != NULL) {
            arg0->entries[i].obj->flags |= 0x80000000;
            arg0->entries[i].obj->f4C = 3.4028235e38f;
        }
    }
    *(s32 *)((u8 *)arg0 + 0x18) |= 0xA8;
}

void SetDoorClosedObstacle(void) {
    void *temp_r3;

    temp_r3 = ((void *(*)(void))fn_80105DEC)();
    if (temp_r3 != NULL) {
        (*(s32 *)((s8 *)(temp_r3) + (0x18))) = (s32) (((*(s32 *)((s8 *)(temp_r3) + (0x18))) | 0x2008) & ~0x10A0);
    }
}

void FreeObstacleChainAnims(struct Fn80108930Obj *arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 j;
    s8 *e;
    s8 *found;

    if (arg0 == NULL) {
        e = (*(s8 **)((s8 *)(lbl_80409410) + (0x238)));
        if (e != NULL) {
            for (i = 0; i < (*(s32 *)((s8 *)(lbl_80409410) + (0x23C))); i++) {
                if (((*(s8 *)(e + 0x71)) == arg1) && ((*(s8 *)(e + 0x72)) == arg2)) {
                    found = e;
                    goto done;
                }
                e += (*(u16 *)(e + 0x1C));
            }
        }
        found = NULL;
    done:
        arg0 = (struct Fn80108930Obj *)found;
        if (arg0 == NULL) {
            return;
        }
    }
    for (j = 0; j < arg0->count1E; j++) {
        if ((arg0->entries[j].flags24 & 0x18) == 0) {
            if (arg0->entries[j].ptr != NULL) {
                (*(s32 *)((s8 *)(arg0->entries[j].ptr) + (0x50))) |= 0x80000000;
                (*(s32 *)((s8 *)(arg0->entries[j].ptr) + (0x50))) &= ~0x20000000;
                (*(s32 *)((s8 *)(arg0->entries[j].ptr) + (0x50))) &= ~0x10000000;
                (*(s32 *)((s8 *)(arg0->entries[j].ptr) + (0x50))) &= ~0x08000000;
            }
        }
    }
}

void SetObstacleVisibility(struct Fn80105194Self *arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < arg0->count; i++) {
        if ((arg0->entries[i].flags & 0x18) == 0) {
            NuSpecialSetVisibility(&arg0->entries[i], arg1);
        }
    }
}

void *ObjectControlSysCreate(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    u8 *p;

    p = AISysBufferAlloc(arg0, arg1, 0x1C);
    if (p != NULL && arg2 != 0) {
        memset(p, 0, 0x1C);
        *(void **)(p + 4) = AISysBufferAlloc(arg0, arg1, arg3 * 0x160);
        if (*(void **)(p + 4) != NULL) {
            *(s32 *)(p + 0x18) = arg2;
            *(s32 *)(p + 0) = arg3;
            ObjectControlSysReset(p);
        }
    }
    return p;
}

void ObjectControlSysReset(void *arg0) {
    s32 temp_r3;
    s32 var_r29;
    s32 var_r30;

    if (arg0 != NULL) {
        memset(arg0 + 8, 0, 0x160);
        var_r29 = 0;
        memset(arg0 + 0x10, 0, 0x160);
        memset((*(s32 *)((s8 *)(arg0) + (4))), 0, (*(s32 *)((s8 *)(arg0) + (0))) * 0x160);
        if (var_r29 < (s32) (*(s32 *)((s8 *)(arg0) + (0)))) {
            var_r30 = 0;
            do {
                var_r29 += 1;
                fn_80007610(arg0 + 8, (struct nulnode_s *)((*(s32 *)((s8 *)(arg0) + (4))) + var_r30));
                var_r30 += 0xA8;
            } while (var_r29 < (s32) (*(s32 *)((s8 *)(arg0) + (0))));
        }
    }
}

void *ObjectControllerCreate(void *pool, char *name)
{
    struct nuhspecial_s special;
    struct ObstacleController *controller = NULL;

    if (pool != NULL && name != NULL) {
        s32 *freeList = (s32 *)((u8 *)pool + 8);
        controller = (struct ObstacleController *)fn_800076C4(freeList);
        if (controller != NULL) {
            fn_80007680((struct nulist_s *)freeList, (struct nulnode_s *)controller);
            fn_80007610((struct nulist_s *)((u8 *)pool + 0x10), (struct nulnode_s *)controller);
            if (NuSpecialFind(*(struct nugscn_s **)((u8 *)pool + 0x18), &special, name, 1) != 0) {
                controller->special = special;
            } else {
                ObjectControllerDestroy((s32)pool, (s32)controller);
                return NULL;
            }
        } else {
            NuErrorProlog(lbl_801A9C48, 0xBCD)(lbl_801A9C60, *(s32 *)pool);
        }
    }
    return controller;
}









void SetGadgetOn(u8 *scene, u8 *obstacle, const char *name)
{
    s32 i;
    s32 index;

    if (obstacle == NULL) {
        obstacle = scene_find(scene, name);
        if (obstacle == NULL) {
            return;
        }
    }
    obstacle[0x23] = 1;
    i = 0;
    if (i < obstacle[0x1E]) {
        struct ObstacleActivationPart *part = (void *)(obstacle + 0xAC);
        s32 offset = 0;
        f32 start = lbl_801A9C10[0];
        f32 end = lbl_801A9C14[0];

        do {
            if (part->flags & 8) {
                struct NUFORCEOBJECT_s *force = part->force;
                if (force != NULL && (*(u32 *)(obstacle + 0x18) & 0x01000000)) {
                    CompleteForceObjects(force);
                }
            } else {
                struct ObstaclePartAnim *anim;
                register struct ObstaclePartAnim **firstSlot asm("r9") =
                    &((struct ObstacleActivationPart *)(obstacle + 0xAC))->animation;
                u8 *reloadBase = (u8 *)firstSlot;

                /* Preserve the indexed-load base for the later animation reloads. */
                asm("" : "+r"(firstSlot));
                anim = *(struct ObstaclePartAnim **)((u8 *)firstSlot + offset);
                if (anim != NULL) {
                    anim->flags |= 0x80000000;
                    if (obstacle[0x22] == 2 &&
                        ((anim = *(struct ObstaclePartAnim **)(reloadBase + offset))->flags & 0x10000000)) {
                        anim->frame = start;
                    } else {
                        (*(struct ObstaclePartAnim **)(reloadBase + offset))->frame = end;
                    }
                }
            }
            i++;
            part++;
            offset += sizeof(*part);
        } while (i < obstacle[0x1E]);
    }
    index = (s8)obstacle[0x70];
    if (index != -1) {
        struct gcut_instance_view *instance = FindCutSceneInst((struct CutSceneState *)scene, index);
        if (instance != NULL && obstacle[0x70] != 0x33) {
            NuAnimDataFixPtrs(instance);
        }
        lbl_803EACC4[(s8)obstacle[0x70]] = 1;
    }
}

void fn_800FC72C(u8 *actor)
{
    f32 timer19;
    f32 timer26;
    f32 remaining;
    f32 zero;
    f32 gravity;
    s32 buttons;
    s32 held;
    s32 mask10;
    s32 held20;
    s32 held40;
    s32 mask80;
    s32 mask40;
    s32 mask20;
    u8 *motion;
    u8 *refreshedMotion;
    u8 *remainingMotion;
    u8 *inputMotion = *(u8 **)(actor + 0xEEC);
    const struct NUOBSTACLEINPUT_s *pad = *(const struct NUOBSTACLEINPUT_s **)(inputMotion + 0x61C);

    buttons = pad->pressed;
    held = pad->held;
    GetHeldInputMasks(held, &held20, &held40);
    mask40 = buttons & 0x40;
    mask20 = buttons & 0x20;
    mask80 = buttons & 0x80;
    mask10 = buttons & 0x10;

    ResetCode(actor);
    if (*(s16 *)(actor + 0x1074) == 7 && (*(u8 **)(actor + 0xEEC))[0x7CB] == 1) {
        gravity = lbl_80409880;
    } else {
        gravity = lbl_801A9650[0];
    }
    ApplyGravity(actor, NULL, gravity, lbl_801A9654[0], NULL);

    motion = *(u8 **)(actor + 0xEEC);
    if (motion[0x7DF] == 0x19) {
        *(f32 *)(motion + 0x714) -= lbl_80408E9C;
        refreshedMotion = *(u8 **)(actor + 0xEEC);
        timer19 = *(f32 *)(refreshedMotion + 0x714);
        if (timer19 <= lbl_801A9650[0]) {
            ((s8 *)refreshedMotion)[0x7DF] = -1;
        }
    }

    motion = *(u8 **)(actor + 0xEEC);
    if (motion[0x7DF] == 0x26) {
        timer26 = *(f32 *)(motion + 0x714);
        zero = lbl_801A9650[0];
        do {
            if (timer26 > zero) {
                *(f32 *)(motion + 0x714) = timer26 - lbl_80408E9C;
            }
        } while (0);
        remainingMotion = *(u8 **)(actor + 0xEEC);
        remaining = *(f32 *)(remainingMotion + 0x714);
        if (remaining <= zero && actor[0x285] != 0) {
            ((s8 *)remainingMotion)[0x7DF] = -1;
            *(f32 *)(actor + 0x78) = zero;
            *(f32 *)(actor + 0x80) = zero;
        }
    }

    ForcedBackCode(actor);
    TubeCode(actor);
    if (*(s16 *)(actor + 0x1074) == 7) {
        JetPackCode(actor, mask20, 0, 0);
    } else {
        JumpCode(actor, mask20, held20, 0, mask40, held40, -1);
    }
    if (*(s32 *)(*(u8 **)(actor + 0x64) + 4) & 0x01000000) {
        ZipUpCode(actor, mask80);
    }
    if (*(s32 *)(actor + 0x20C) & 0x01000000) {
        ForceCode(actor, 0, 0, -1, 0);
    }
    WeaponOutCode(actor);
    WeaponInCode(actor);
    WeaponScalingCode(actor);
    ShootCode(actor, mask40, mask80, 1, 1, 0);
    if (*(s16 *)(actor + 0x1074) == 7) {
        RocketCode(actor, mask10);
    }
    FallLandCode(actor);
    actor[0x1083] = 0;
    if (*(s32 *)(*(u8 **)(actor + 0x64) + 4) & 0x100000) {
        HeadMovement2(actor);
    } else {
        HeadMovement(actor);
    }
    CloakMovement(actor);
    HairMovement(actor);
}

/* Retail .rodata 0x801A9CA4..0x801A9CA8 (stripped/unmatched pool). */
static const u32 __attribute__((section(".rodata"))) unk_801A9CA4[1] = {
    0x3F800000,
};

extern f32 lbl_801A9BF8[];
extern s32 lbl_8040B18C;
void NewCutScene(s32);

s32 fn_80107A6C(u8 *obstacle, s32 arg1)
{
    if (obstacle[0x23] == 0) {
        f32 limit = *(f32 *)(obstacle + 0x9C);

        if (limit > lbl_801A9BF8[0]) {
            *(f32 *)(obstacle + 0x8C) = limit;
            obstacle[0x23] = 1;
            return;
        }
    }
    {
        u8 count = obstacle[0x1E];

        obstacle[0x23] = 1;
        {
            s32 i = 0;

            if (i < count) {
                u8 *object = obstacle + 0xB4;
                u8 *special = obstacle + 0xA8;
                s32 offset = 0;

                do {
                    u8 flags = object[0x24];

                    if (flags & 8) {
                        if (NuSpecialExists(special) != 0 &&
                            (*(u32 *)(obstacle + 0x18) & 0x01000000)) {
                            CompleteForceObjects(*(void **)(object - 8));
                        }
                    } else {
                        void *anim = *(void **)object;
                        u8 *base;

                        /* Recompute the part base after the cursor advances. */
                        asm("" : "+r"(obstacle));
                        base = obstacle + 0xB4;
                        if (anim != NULL) {
                            if (arg1 == 0 || !(flags & 4)) {
                                *(u32 *)((u8 *)anim + 0x50) |= 0x80000000;
                            }
                            anim = *(void **)(base + offset);
                            *(f32 *)((u8 *)anim + 0x40) = *(f32 *)((u8 *)anim + 0x54);
                        }
                    }
                    i++;
                    object += 0x34;
                    special += 0x34;
                    offset += 0x34;
                } while (i < obstacle[0x1E]);
            }
        }
    }
    {
        s8 cue = (s8)obstacle[0x70];

        if (cue != -1) {
            if (cue == 0x33) {
                lbl_8040B18C = 1;
            } else {
                NewCutScene(cue);
            }
        }
    }
    StartObstacleCamera(obstacle);
    {
        u16 sound = *(u16 *)(obstacle + 0x24);

        if ((u16)(sound + 2) > 1) {
            fn_8006DE5C((s16)sound, (s32)(obstacle + 0x38));
        }
    }
    {
        s16 sound = *(s16 *)(obstacle + 0x26);

        if (sound != -1) {
            fn_8006DE5C(sound, (s32)(obstacle + 0x38));
        }
    }
    if (*(s32 *)(obstacle + 0x34) != 0) {
        *(s32 *)(obstacle + 0x10) = 0;
        *(s32 *)(obstacle + 0x14) = 0;
    }
}

extern f32 lbl_801A9B50[];
struct TrigVec *fn_80013350(u8 *);
s8 NuPortalWhichRoom(void *, void *);
struct TrigVec *fn_80013350(u8 *);
s8 NuPortalWhichRoom(void *, void *);

void InitObstacles(void *world)
{
    /* A one-byte step keeps the reset-timer address in r24 and the induction add in r25. */
    unsigned char step;
    u8 *entry = *(u8 **)((u8 *)world + 0x238);

    if (entry != NULL) {
        s32 i = 0;

        if (i < *(s32 *)((u8 *)world + 0x23C)) {
            step = 1;
            do {
                s32 j = 0;
                s32 next = i + step;

                if (j < entry[0x1E]) {
                    u8 *part = entry + 0xB8;
                    u8 *special = entry + 0xA8;
                    s32 offset = 0;

                    do {
                        u32 bits = part[0x20] & 0x18;

                        if (bits == 0) {
                            u8 *objects = entry + 0xB4;
                            void *obj = *(void **)(objects + offset);

                            if (obj != NULL) {
                                struct TrigVec *src = (struct TrigVec *)((u8 *)(*(void **)(objects + offset)) + 0x30);

                                *(struct TrigVec *)part = *src;
                                if (entry[0x22] == 1) {
                                    *(u32 *)(*(u8 **)(objects + offset) + 0x50) &= ~0x10000000u;
                                    *(u32 *)(*(u8 **)(objects + offset) + 0x50) &= ~0x08000000u;
                                }
                                *(u32 *)(*(u8 **)(objects + offset) + 0x50) &= ~0x80000000u;
                            } else {
                                *(struct TrigVec *)part = *fn_80013350(special);
                            }
                        }
                        j++;
                        part += 0x34;
                        special += 0x34;
                        offset += 0x34;
                    } while (j < entry[0x1E]);
                }
                {
                    f32 reset = lbl_801A9B50[0];

                    /* Keep the value live so the rodata HIGH stays beside the loop entry. */
                    asm("" : "+f"(reset));
                    *(f32 *)(entry + 0x88) = reset;
                }
                if (entry[0x22] == 2) {
                    void *portal = *(void **)((u8 *)world + 0x1C0);
                    void *marker;
                    s8 room;

                    if (portal != NULL && (marker = *(void **)(entry + 0x34)) != NULL) {
                        /* +8, written as a subtract so the addend is not folded into the load. */
                        room = NuPortalWhichRoom(portal, *(void **)((u8 *)marker - -8));
                    } else {
                        room = -1;
                    }
                    entry[0x30] = (u8)room;
                }
                {
                    u16 stride = *(u16 *)(entry + 0x1C);

                    i = next;
                    entry += stride;
                }
            } while (i < *(s32 *)((u8 *)world + 0x23C));
        }
    }
    InitObstacleChains(world);
}
