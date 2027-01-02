#include "types.h"

#include "game/gamemenu.h"

#include "lsw/aiscript.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/game_obj.h"
#include "lsw/gameids.h"
#include "lsw/musicids.h"
#include "lsw/sfx.h"

static const u32 unk_801A5D68[29] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100, 0x436F756E, 0x74646F77, 0x6E54696D, 0x65725469, 0x636B0000,
    0x436F756E, 0x74646F77, 0x6E54696D, 0x6572546F, 0x636B0000,
};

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

extern s32 lbl_802E231C[];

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

/* .bss: retail range, address order (tools/bss_promote.py) */
struct Fn800E6338Entry lbl_802E18F4[0x20] __attribute__((section(".bss")));
s32 lbl_802E1C74[0x68 / sizeof(s32)] __attribute__((section(".bss")));

extern f32 lbl_801A9A0C[];

extern f32 lbl_80408E9C;

s32 ApplyGravity(s32, s32, s32, f32, f32);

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

s32 ApplyGravity(s32, s32, s32, f32, f32);

s32 ResetCode(u8 *obj);

extern f32 lbl_801A9AE4[];

s32 ApplyGravity(s32, s32, s32, f32, f32);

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

extern Fn8010439CList lbl_802E1D1C;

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

int ProcessCutSpecialChanges(void);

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
    ApplyGravity((s32)actor, 0, 0,
                 MotionTimerZero(entry),
                 MotionGravityLimit(entry));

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
    ApplyGravity((s32)actor, 0, 0, variant ? lbl_801A9968[0] : lbl_801A9960[0],
                 variant ? lbl_801A9968[0] : lbl_801A9960[0]);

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

void UpdateRepeatSfx(void) {
    struct Fn800E6338Entry *e = lbl_802E18F4;
    s32 i;

    for (i = 0; i < 0x20; i++, e++) {
        switch (e->state) {
        case 0:
            break;
        case 1:
            if (e->t8 > 0.0f) {
                e->t8 -= lbl_80408E9C;
            } else {
                e->state = 2;
            }
            break;
        case 2:
            fn_8006DE5C(e->i4, e->x18);
            if (--e->countC > 0) {
                e->state = 3;
                e->t8 = e->t10;
            } else {
                memset(e, 0, sizeof(*e));
                e->state = 0;
            }
            break;
        case 3:
            if (e->t8 > 0.0f) {
                e->t8 -= lbl_80408E9C;
            } else {
                e->state = 2;
            }
            break;
        }
    }
}

/* Retail .rodata 0x801A5DE0..0x801A67F8 (stripped/unmatched pool). */
static const u32 unk_801A5DE0[646] = {
    0x4A705F4F, 0x515F4A75, 0x6D700000, 0x4A705F4F, 0x515F444A, 0x756D7000, 0x47726965, 0x764A756D,
    0x70536C61, 0x6D000000, 0x4A756D70, 0x4C756E67, 0x65000000, 0x47726965, 0x76583253, 0x6C616D00,
    0x4A756D70, 0x536C616D, 0, 0x47726965, 0x76526F6C, 0x6C426163, 0x6B000000, 0x4A705F4F,
    0x515F4261, 0x636B4600, 0x4A705F41, 0x6D695F4A, 0x756D7000, 0x4A656469, 0x4C756E67, 0x65000000,
    0x4A656469, 0x536C616D, 0, 0x4772765F, 0x47726965, 0x76416E67, 0x72794A75, 0x6D700000,
    0x46535F44, 0x4C616E64, 0x4D000000, 0x46535F44, 0x4C616E64, 0x53000000, 0x46535F4A, 0x4C616E64,
    0x4D000000, 0x46535F4A, 0x4C616E64, 0x53000000, 0x46535F57, 0x61746572, 0x57616465, 0,
    0x46535F50, 0x57616C6B, 0x4D000000, 0x4B61735F, 0x57616C6B, 0x65725F46, 0x53000000, 0x46535F43,
    0x72656152, 0x756E0000, 0x46535F44, 0x57616C6B, 0x4D000000, 0x46535F44, 0x57616C6B, 0x53000000,
    0x46535F4A, 0x57616C6B, 0x4D000000, 0x46535F4A, 0x57616C6B, 0x53000000, 0x4090F5C3, 0x506F6458,
    0x5F437261, 0x73680000, 0x47435F47, 0x756E7368, 0x69704465, 0x61746800, 0x416D695F, 0x44656174,
    0x68000000, 0x4F62695F, 0x44656174, 0x68000000, 0x43335F44, 0x65617468, 0, 0x44726F69,
    0x64446965, 0x30310000, 0x46616C6C, 0x41706172, 0x74303100, 0x4472645F, 0x52526F67, 0x65720000,
    0x4472645F, 0x55684F68, 0, 0x5342445F, 0x41726D4F, 0x75740000, 0x5342445F, 0x41726D55,
    0x70000000, 0x53424442, 0x6C617374, 0, 0x54726169, 0x6E44726F, 0x69644D6F, 0x76650000,
    0x54726169, 0x6E44726F, 0x6964426C, 0x61737400, 0x56616465, 0x72427265, 0x61746865, 0x4C700000,
    0x47726965, 0x76537069, 0x6E426C6F, 0x636B0000, 0x4772765F, 0x47756172, 0x64576561, 0x706F6E4C,
    0x70000000, 0x4772765F, 0x47756172, 0x64496D70, 0x61637400, 0x43686577, 0x7949646C, 0x65000000,
    0x43686577, 0x79487572, 0x74000000, 0x43686577, 0x79446561, 0x74680000, 0x43686577, 0x79426F77,
    0x63000000, 0x596F6461, 0x5F496E74, 0x6F486F76, 0x65720000, 0x596F6461, 0x5F4F7574, 0x486F7665,
    0x72000000, 0x596F6461, 0x5F486F76, 0x65724C70, 0, 0x47656F6E, 0x57696E67, 0x734C7000,
    0x47656F6E, 0x48757274, 0, 0x47656F6E, 0x44656174, 0x68000000, 0x53746174, 0x75734177,
    0x61726400, 0x53746174, 0x75735F47, 0x6F6C6442, 0x61724465, 0x63000000, 0x4B616D5F, 0x54757272,
    0x65744F6E, 0, 0x4B616D5F, 0x44697363, 0x6F464669, 0x656C644F, 0x66660000, 0x4D4B2D50,
    0x616E656C, 0, 0x506F6458, 0x5F507572, 0x70437279, 0x73486974, 0, 0x4570315F,
    0x355F5761, 0x6C6C4C69, 0x6768744F, 0x6E000000, 0x4C65676F, 0x436C6963, 0x6B730000, 0x53686F70,
    0x5F427579, 0x43686561, 0x74000000, 0x4578706C, 0x6F646531, 0, 0x4A705F41, 0x6E615F4A,
    0x756D7000, 0x5069636B, 0x7570436F, 0x696E0000, 0x56616465, 0x72427265, 0x61746865, 0x35734600,
    0x506F6458, 0x5F547573, 0x6B656E42, 0x6C617374, 0, 0x506F645F, 0x5475736B, 0x48697400,
    0x506F6458, 0x5F456E67, 0x53656275, 0x6C62615F, 0x4C700000, 0x506F6458, 0x5F456E67, 0x416E616B,
    0x696E5F4C, 0x70000000, 0x506F6458, 0x5F456E67, 0x47656E65, 0x72696331, 0x5F4C7000, 0x506F6458,
    0x5F456E67, 0x47656E65, 0x72696332, 0x5F4C7000, 0x506F6458, 0x5F456E67, 0x47656E65, 0x72696333,
    0x5F4C7000, 0x506F6458, 0x5F456E67, 0x53746172, 0x74757031, 0, 0x506F6458, 0x5F456E67,
    0x53746172, 0x74757032, 0, 0x506F645F, 0x52616365, 0x5F476F00, 0x506F645F, 0x52616365,
    0x5F4C6967, 0x68740000, 0x506F6458, 0x5F436F6C, 0x6C696465, 0, 0x506F6458, 0x5F426F6F,
    0x73746572, 0, 0x46616342, 0x5F42656C, 0x744C7000, 0x4661635F, 0x5374616D, 0x70487964,
    0x726F7300, 0x4661635F, 0x5374616D, 0x70496D70, 0x61637473, 0, 0x47435F47, 0x756E7368,
    0x6970426C, 0x61737465, 0x72466972, 0x65000000, 0x47435F47, 0x756E7368, 0x6970456E, 0x67696E65,
    0x4C700000, 0x47435F4C, 0x61736572, 0x4265616D, 0, 0x4B61735F, 0x57616C6B, 0x65725F46,
    0x69726500, 0x4E656741, 0x5F436F69, 0x6E4D446F, 0x6F725570, 0, 0x4E656741, 0x5F436F69,
    0x6E4D446F, 0x6F72446E, 0, 0x46466965, 0x6C640000, 0x4E656743, 0x5F437261, 0x74650000,
    0x4E656743, 0x5F4D6167, 0x6E657443, 0x6F696C00, 0x4E656743, 0x5F4D6167, 0x6E657443, 0x6F696C48,
    0, 0x4E656743, 0x5F4D6167, 0x6E657443, 0x6F696C53, 0, 0x47756E41, 0x5F547265,
    0x6546616C, 0x6C000000, 0x496B6F70, 0x6947726F, 0x776C0000, 0x4B616164, 0x75426172, 0x6B000000,
    0x4B616164, 0x7547726F, 0x776C0000, 0x52657358, 0x5F4D6172, 0x62436F6C, 0x4C700000, 0x52657358,
    0x5F506F6C, 0x654C6966, 0x745F5269, 0x73650000, 0x52657358, 0x5F506F6C, 0x654C6966, 0x745F4C6F,
    0x77657200, 0x52657358, 0x5F506F72, 0x7443756C, 0x4C700000, 0x52657358, 0x5F506F72, 0x7443756C,
    0x456E6400, 0x4570315F, 0x355F4F75, 0x74646F6F, 0x72506C61, 0x74666F72, 0x6D000000, 0x4570315F,
    0x375F4244, 0x726F6964, 0x506C6174, 0x66000000, 0x4570315F, 0x375F5346, 0x506F7765, 0x72557000,
    0x4570315F, 0x375F5346, 0x486F7665, 0x724C7000, 0x4570315F, 0x375F5346, 0x54616B65, 0x4F666600,
    0x4570315F, 0x375F466C, 0x6F617450, 0x6C617452, 0x69736500, 0x4B616D5F, 0x536C6176, 0x6531426C,
    0x61737465, 0x72466972, 0x65000000, 0x4B616D5F, 0x536C6176, 0x6531456E, 0x674C7000, 0x4B616D5F,
    0x44697363, 0x6F466C6F, 0x6F725061, 0x6E656C4F, 0x6E000000, 0x4B616D5F, 0x44697363, 0x6F466C6F,
    0x6F725061, 0x6E656C44, 0x6F6E6500, 0x4B616D5F, 0x53706172, 0x6B4C7000, 0x4B616D5F, 0x466F7263,
    0x65466965, 0x6C644C70, 0, 0x4B616D5F, 0x466F7263, 0x65466965, 0x6C644F66, 0x66000000,
    0x4661635F, 0x4275636B, 0x65744765, 0x61725544, 0, 0x4661635F, 0x4275636B, 0x65744177,
    0x61794642, 0, 0x4661635F, 0x4275636B, 0x65744C70, 0, 0x4661635F, 0x4275636B,
    0x65744172, 0x72697665, 0x4C6F636B, 0, 0x4661635F, 0x4275636B, 0x65744F70, 0x656E7300,
    0x4661635F, 0x426F6E75, 0x7343796C, 0x55700000, 0x4661635F, 0x426F6E75, 0x73426565, 0x70000000,
    0x4661635F, 0x4C617365, 0x72476174, 0x654C6F6F, 0x70000000, 0x4661635F, 0x4F626952, 0x65737472,
    0x61696E74, 0x4C6F6F70, 0, 0x446F6F6B, 0x755F4C69, 0x6768746E, 0x696E674C, 0x70000000,
    0x4570335F, 0x315F5374, 0x61724465, 0x7374456E, 0x674C7000, 0x4570335F, 0x315F5072, 0x6F746F58,
    0x57696E67, 0x4D697373, 0x696C6500, 0x4570335F, 0x315F4578, 0x706C6F73, 0x696F6E4D, 0,
    0x4570335F, 0x315F4578, 0x706C6F73, 0x696F6E58, 0x584C0000, 0x446F675F, 0x54757272, 0x65744669,
    0x72650000, 0x446F675F, 0x436C6F6E, 0x65415243, 0x31373047, 0x756E0000, 0x446F675F, 0x4A656469,
    0x53744669, 0x67687465, 0x7247756E, 0, 0x446F675F, 0x4A656469, 0x53744669, 0x67687465,
    0x7247756E, 0x32000000, 0x446F675F, 0x4A656469, 0x53744669, 0x67687465, 0x7247756E, 0x33000000,
    0x446F675F, 0x4A656469, 0x53744669, 0x67687465, 0x72456E67, 0x4C700000, 0x446F675F, 0x436C6F6E,
    0x65415243, 0x31373045, 0x6E674C70, 0, 0x446F675F, 0x44726F69, 0x64466967, 0x68746572,
    0x426C6173, 0x74000000, 0x446F675F, 0x54726946, 0x69676874, 0x65724775, 0x6E730000, 0x446F675F,
    0x54726946, 0x69676874, 0x65724775, 0x6E733200, 0x446F675F, 0x44726F69, 0x64466967, 0x68746572,
    0x456E674C, 0x70000000, 0x446F675F, 0x54726946, 0x69676874, 0x6572456E, 0x674C7000, 0x446F675F,
    0x44726F69, 0x64466967, 0x68746572, 0x48697400, 0x446F675F, 0x54726946, 0x69676874, 0x65724869,
    0x74000000, 0x446F675F, 0x48756765, 0x4265616D, 0x47756E46, 0x69726500, 0x446F675F, 0x48756765,
    0x4265616D, 0x47756E4C, 0x70000000, 0x446F675F, 0x53657053, 0x6869656C, 0x64507772, 0x446F776E,
    0, 0x446F675F, 0x53686970, 0x42726561, 0x6B457870, 0x6C6F0000, 0x446F675F, 0x53686970,
    0x446F6F72, 0x4F70656E, 0, 0x446F675F, 0x53744465, 0x73745475, 0x72726574, 0x5370696E,
    0x73000000, 0x446F675F, 0x546F7765, 0x72427265, 0x616B4578, 0x706C6F00, 0x4372755F, 0x48756765,
    0x57616C6C, 0x4D6F7665, 0x4C700000, 0x4B61735F, 0x426F756C, 0x6465724C, 0x6F6F7000, 0x4B61735F,
    0x426F756C, 0x64657245, 0x78706C6F, 0, 0x53686F70, 0x5F4E6F74, 0x456E7566, 0x4D756E79,
    0, 0x4465785F, 0x57616974, 0x426F744D, 0x6F76654C, 0x70000000,
};

void PlayJumpSfx(void *arg0, s32 arg1) {
    s32 temp_r9;

    temp_r9 = (*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4)));
    if (!(temp_r9 & 0x40)) {
        if (temp_r9 & 0x02000008) {
            switch (arg1) {                         /* irregular */
            case 0:
                fn_8006DCD4(lbl_801A5DE0, arg0 + 0x1AC);
                return;
            case 1:
                fn_8006DCD4(lbl_801A5DEC, arg0 + 0x1AC);
                return;
            case 3:
                if ((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x4A) {
                    fn_8006DCD4(lbl_801A5DF8, arg0 + 0x1AC);
                    return;
                }
                fn_8006DCD4(lbl_801A5E08, arg0 + 0x1AC);
                return;
            case 4:
                if ((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x4A) {
                    fn_8006DCD4(lbl_801A5E14, arg0 + 0x1AC);
                    return;
                }
                fn_8006DCD4(lbl_801A5E20, arg0 + 0x1AC);
                return;
            case 2:
                if ((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0x4A) {
                    fn_8006DCD4(lbl_801A5E2C, arg0 + 0x1AC);
                    return;
                }
                fn_8006DCD4(lbl_801A5E3C, arg0 + 0x1AC);
                return;
            }
        } else {
            fn_8006DCD4(lbl_801A5E48, arg0 + 0x6C);
        }
    }
}

void PlayFootStepSfx(void *arg0) {
    s32 *var_r3;
    s32 *var_r3_2;
    s16 temp_r11;
    s32 var_r10;

    if (((*(s32 *)((s8 *)(lbl_80409410) + (0x198))) == 0x45) && ((s32) (*(u8 *)((s8 *)(arg0) + (0x601))) == 1)) {
        var_r10 = 1;
    } else if (((*(s32 *)((s8 *)(lbl_80409410) + (0x198))) == 0x46) && ((s32) (*(u8 *)((s8 *)(arg0) + (0x601))) == 8) && ((*(f32 *)((s8 *)(arg0) + (0x62C))) > lbl_801A5F18[0])) {
        var_r10 = 1;
    } else if ((*(s32 *)((s8 *)(lbl_80409410) + (0x19C))) == 7) {
        var_r10 = 1;
    } else {
        var_r10 = (*(s32 *)((s8 *)((*(void **)((s8 *)(lbl_80409410) + (0x1A8)))) + (4))) & 0x20000;
    }
    if ((s32) (*(u16 *)((s8 *)(arg0) + (0x28A))) != 0) {
        fn_8006DCD4(lbl_801A5EB0, arg0 + 0x1AC);
        return;
    }
    temp_r11 = (*(s16 *)((s8 *)(arg0) + (0x1074)));
    if (temp_r11 == 0x2B) {
        fn_8006DCD4(lbl_801A5EC0, arg0 + 0x1AC);
        return;
    }
    if (temp_r11 == 0x5D) {
        fn_8006DCD4(lbl_801A5ECC, arg0 + 0x1AC);
        return;
    }
    if ((temp_r11 == 0x2E) || (temp_r11 == 0x34)) {
        fn_8006DCD4(lbl_801A5EDC, arg0 + 0x1AC);
        return;
    }
    if (((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x10) || (temp_r11 == 0x4A)) {
        if (var_r10 != 0) {
            var_r3 = lbl_801A5EE8;
        } else {
            var_r3 = lbl_801A5EF4;
        }
        fn_8006DCD4(var_r3, arg0 + 0x1AC);
        return;
    }
    if (var_r10 != 0) {
        var_r3_2 = lbl_801A5F00;
    } else {
        var_r3_2 = lbl_801A5F0C;
    }
    fn_8006DCD4(var_r3_2, arg0 + 0x1AC);
}

void PlayDieSfx(void *arg0) {
    s32 flags;
    s8 kind;
    s16 text;
    void *temp_r11;
    void *temp_r9;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0x64)));
    temp_r11 = (*(void **)((s8 *)(temp_r9) + (0x20)));
    text = (*(s16 *)((s8 *)(temp_r11) + (0xBC)));
    if (text != -1) {
        fn_8006DE5C(text, (s32) (arg0 + 0x90));
        return;
    }
    flags = (*(s32 *)((s8 *)(temp_r9) + (4)));
    if (flags & 0x20000) {
        fn_8006DCD4(lbl_801A5F1C, arg0 + 0x90);
        return;
    }
    kind = (*(s8 *)((s8 *)(temp_r11) + (0xE5)));
    if (kind == 8) {
        fn_8006DCD4(lbl_801A5F28, arg0 + 0x90);
    } else if (kind == 1) {
        fn_8006DCD4(lbl_801A5F38, arg0 + 0x90);
    } else if (kind == 0) {
        fn_8006DCD4(lbl_801A5F44, arg0 + 0x90);
    } else if (flags & 0x20) {
        fn_8006DCD4(lbl_801A5F50, arg0 + 0x90);
    } else if (flags & 0x4010) {
        fn_8006DCD4(lbl_801A5F5C, arg0 + 0x90);
    } else {
        fn_8006DCD4(lbl_801A5F68, arg0 + 0x90);
    }
}

void fn_800E3928(struct ObstacleSfxList *list, struct ObstacleSfxPosition *position, const char *soundName, s32 id)
{
    s32 i;

    if (id == -1) {
        if (soundName != NULL) {
            id = PauseMenu_HandleEntry1(soundName);
        }
        if (id == -1) {
            return;
        }
    }

    i = 0;
    while (i < list->size && list->entries[i].id != id) {
        i++;
    }

    if (i < list->size) {
        if (list->entries[i].count < 255) {
            list->entries[i].count++;
        }
    } else if (list->size < 64) {
        if (position != NULL) {
            list->entries[list->size].position = *position;
        } else {
            list->entries[list->size].position = lbl_801B0ECC;
        }
        list->entries[list->size].id = id;
        list->entries[list->size].count = 1;
        list->size++;
    }
}

void SetCharacterSfxBits(s32 *out, s32 *count, s32 id)
{

    if ((*(s16 **)(lbl_80408DF0 + 0x1C))[id] == -1) {
        return;
    }
    switch (id) {
    case 0x3F:
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A5F74);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A5F80);
        break;
    case 0x3E:
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A5F8C);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A5F98);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A5FA4);
        break;
    case 0x5E:
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A5FB0);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A5FC0);
        break;
    case 0x4E:
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A5FD0);
        break;
    case 0x4A:
        out[(*count)++] = PauseMenu_HandleEntry1((const char *)lbl_801A5E2C);
        out[(*count)++] = PauseMenu_HandleEntry1((const char *)lbl_801A5DF8);
        out[(*count)++] = PauseMenu_HandleEntry1((const char *)lbl_801A5E14);
        out[(*count)++] = PauseMenu_HandleEntry1((const char *)lbl_801A5E6C);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A5FE0);
        break;
    case 0x71:
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A5FE0);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A5FF0);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A6004);
        break;
    case 0x48:
    case 0x63:
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A6014);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A6020);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A602C);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A6038);
        break;
    case 0xF:
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A6044);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A6054);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A6064);
        break;
    case 0x43:
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A6074);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A6080);
        out[(*count)++] = PauseMenu_HandleEntry1(lbl_801A608C);
        break;
    }
}

struct LevelSfxEntry { s16 id; u8 pad[0xE]; };
struct LevelSfxWorld {
    u8 pad0[0x198];
    s32 level_id;
    s32 area_type;
    u8 pad1A0[8];
    void *area_info;
    u8 pad1AC[0x19A4 - 0x1AC];
    struct LevelSfxEntry sfx[63];
    u8 pad1D94[4];
    s32 sfx_count;
    u8 tail[4];
};
void fn_8006DB3C(void *, void *);
void fn_8006DB8C(void *);
s32 fn_8006DC1C(s32 *, void *);
extern s32 fn_8006DA58[];
extern const char lbl_801A6098[];
extern const char lbl_801A60A4[];
extern const char lbl_801A60B8[];
extern const char lbl_801A60C8[];
extern const char lbl_801A60DC[];
extern const char lbl_801A60E8[];
extern const char lbl_801A60FC[];
extern const char lbl_801A6110[];
extern const char lbl_801A611C[];
extern const char lbl_801A612C[];
extern const char lbl_801A6138[];
extern const char lbl_801A6144[];
extern const char lbl_801A6150[];
extern const char lbl_801A6160[];
extern const char lbl_801A6174[];
extern const char lbl_801A6180[];
extern const char lbl_801A6194[];
extern const char lbl_801A61A8[];
extern const char lbl_801A61BC[];
extern const char lbl_801A61D0[];
extern const char lbl_801A61E4[];
extern const char lbl_801A61F8[];
extern const char lbl_801A620C[];
extern const char lbl_801A6218[];
extern const char lbl_801A6228[];
extern const char lbl_801A6238[];
extern const char lbl_801A6248[];
extern const char lbl_801A6254[];
extern const char lbl_801A6264[];
extern const char lbl_801A6278[];
extern const char lbl_801A6290[];
extern const char lbl_801A62A4[];
extern const char lbl_801A62B4[];
extern const char lbl_801A62C4[];
extern const char lbl_801A62D8[];
extern const char lbl_801A62EC[];
extern const char lbl_801A62F4[];
extern const char lbl_801A6300[];
extern const char lbl_801A6310[];
extern const char lbl_801A6324[];
extern const char lbl_801A6338[];
extern const char lbl_801A6348[];
extern const char lbl_801A6354[];
extern const char lbl_801A6360[];
extern const char lbl_801A636C[];
extern const char lbl_801A637C[];
extern const char lbl_801A6390[];
extern const char lbl_801A63A4[];
extern const char lbl_801A63B4[];
extern const char lbl_801A63C4[];
extern const char lbl_801A63DC[];
extern const char lbl_801A63F0[];
extern const char lbl_801A6400[];
extern const char lbl_801A6410[];
extern const char lbl_801A6420[];
extern const char lbl_801A6434[];
extern const char lbl_801A644C[];
extern const char lbl_801A645C[];
extern const char lbl_801A6474[];
extern const char lbl_801A648C[];
extern const char lbl_801A6498[];
extern const char lbl_801A64AC[];
extern const char lbl_801A64C0[];
extern const char lbl_801A64D4[];
extern const char lbl_801A64E8[];
extern const char lbl_801A64F8[];
extern const char lbl_801A6510[];
extern const char lbl_801A6520[];
extern const char lbl_801A6530[];
extern const char lbl_801A6540[];
extern const char lbl_801A6554[];
extern const char lbl_801A656C[];
extern const char lbl_801A6580[];
extern const char lbl_801A6594[];
extern const char lbl_801A65AC[];
extern const char lbl_801A65C0[];
extern const char lbl_801A65D4[];
extern const char lbl_801A65E4[];
extern const char lbl_801A65F8[];
extern const char lbl_801A6610[];
extern const char lbl_801A6628[];
extern const char lbl_801A6640[];
extern const char lbl_801A6658[];
extern const char lbl_801A6670[];
extern const char lbl_801A6688[];
extern const char lbl_801A669C[];
extern const char lbl_801A66B0[];
extern const char lbl_801A66C8[];
extern const char lbl_801A66DC[];
extern const char lbl_801A66F0[];
extern const char lbl_801A6704[];
extern const char lbl_801A6718[];
extern const char lbl_801A672C[];
extern const char lbl_801A6744[];
extern const char lbl_801A6758[];
extern const char lbl_801A676C[];
extern const char lbl_801A6784[];
extern const char lbl_801A6798[];
extern const char lbl_801A67AC[];
extern const char lbl_801A67BC[];
extern const char lbl_801A67D0[];
extern const char lbl_801A67E4[];

void SetLevelSfxBits(struct LevelSfxWorld *arg0) {
    s32 sp8[1024];
    s32 sp1008;
    s32 i;
    sp1008 = 0;
    for (i = 0; i < arg0->sfx_count; i++) {
        sp8[sp1008++] = arg0->sfx[i].id;
    }
    if (*(s32 *)((u8 *)arg0->area_info + 4) & 0x4000) {
        sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6098);
        sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A60A4);
        sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A60B8);
        sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A60C8);
        sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A60DC);
        sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A60E8);
        sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A60FC);
        sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6110);
        sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A611C);
        sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A612C);
        sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6138);
        sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6144);
        if ((s32) arg0->level_id == 0x7A) {
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6150);
        }
    } else {
        switch (arg0->area_type) {                        /* switch 1; irregular */
        case 3:                                     /* switch 1 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6160);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6174);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6180);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6194);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A61A8);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A61BC);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A61D0);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A61E4);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A61F8);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A620C);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6218);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6228);
            sp8[sp1008++] = PauseMenu_HandleEntry1((const char *)lbl_801A5F1C);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6238);
            sp8[sp1008++] = PauseMenu_HandleEntry1((const char *)lbl_801A5DB4);
            sp8[sp1008++] = PauseMenu_HandleEntry1((const char *)lbl_801A5DC8);
            break;
        case 8:                                     /* switch 1 */
            if ((s32) arg0->level_id == 0x42) {
                sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6248);
                sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6254);
                sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6264);
            break;
            }
            break;
        case 10:                                    /* switch 1 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6278);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6290);
            sp8[sp1008++] = PauseMenu_HandleEntry1((const char *)lbl_801A5F28);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A62A4);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A612C);
            break;
        case 16:                                    /* switch 1 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A62B4);
            sp8[sp1008++] = PauseMenu_HandleEntry1((const char *)lbl_801A5ECC);
            break;
        }
        switch (arg0->level_id) {                        /* switch 2; irregular */
        case 0x2:                                   /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A62C4);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A62D8);
            break;
        case 0x3:                                   /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A62EC);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A62F4);
            break;
        case 0x4:                                   /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6300);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6310);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6324);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A62EC);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A62F4);
            break;
        case 0x8:                                   /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6338);
            sp8[sp1008++] = PauseMenu_HandleEntry1((const char *)lbl_801A5EDC);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6348);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6354);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6360);
            break;
        case 0x13:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A636C);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A637C);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6390);
            break;
        case 0x25:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A636C);
            break;
        case 0x26:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A63A4);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A63B4);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A63C4);
            break;
        case 0x27:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A63C4);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A63A4);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A63B4);
            break;
        case 0x2D:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A63DC);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A63F0);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6400);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6410);
            break;
        case 0x2F:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6420);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A62F4);
            break;
        case 0x39:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6434);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A644C);
            break;
        case 0x37:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A645C);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6474);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A648C);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A648C);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6498);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A64AC);
            break;
        case 0x43:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A64C0);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A64D4);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A64E8);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A64F8);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6510);
            break;
        case 0x42:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6520);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6530);
            break;
        case 0x45:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6540);
            break;
        case 0x46:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6554);
            break;
        case 0x4D:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1((const char *)lbl_801A5DB4);
            sp8[sp1008++] = PauseMenu_HandleEntry1((const char *)lbl_801A5DC8);
            break;
        case 0x51:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A656C);
            break;
        case 0x56:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6580);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6594);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A65AC);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A65C0);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A65D4);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A65E4);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A65F8);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6610);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6628);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6640);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6658);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6670);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6688);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A669C);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A66B0);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A66C8);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A66DC);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A66F0);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6704);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6718);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A672C);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6744);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6758);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A676C);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6784);
            break;
        case 0x5B:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6798);
            break;
        case 0x5E:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A62C4);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A62D8);
            break;
        case 0x67:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A67AC);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A67BC);
            break;
        case 0x70:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1((const char *)lbl_801A5DB4);
            sp8[sp1008++] = PauseMenu_HandleEntry1((const char *)lbl_801A5DC8);
            break;
        case 0x7B:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A611C);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A67D0);
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A67E4);
            break;
        case 0x7D:                                  /* switch 2 */
            sp8[sp1008++] = PauseMenu_HandleEntry1(lbl_801A6098);
            break;
        }
    }
    SetCharacterSfxBits(sp8, &sp1008, 0x3F);
    SetCharacterSfxBits(sp8, &sp1008, 0x3E);
    SetCharacterSfxBits(sp8, &sp1008, 0x5E);
    SetCharacterSfxBits(sp8, &sp1008, 0x4E);
    SetCharacterSfxBits(sp8, &sp1008, 0x4A);
    SetCharacterSfxBits(sp8, &sp1008, 0x71);
    SetCharacterSfxBits(sp8, &sp1008, 0x48);
    SetCharacterSfxBits(sp8, &sp1008, 0x63);
    SetCharacterSfxBits(sp8, &sp1008, 0xF);
    SetCharacterSfxBits(sp8, &sp1008, 0x43);
    sp8[sp1008] = -1;
    if (sp1008 > 0) {
        fn_8006DC1C(sp8, fn_8006DA58);
    }
    fn_8006DB8C(lbl_802E1C74);
    fn_8006DB3C(lbl_802E1C74, arg0->tail);
}

s32 PodSeekTuskanCutSound(void);
s32 PodSeekSubCutSound(void);
s32 PodSeekMushCutSound(void);
s32 KaminoInside(void);
s32 fn_8006DF50(void);
s32 KaminoInDiscoRoom(void);
s32 KaminoDiscoOn(void);
void SpaceResetAudioPoint(void);
s32 OutsideDexters(void);
void fn_8006D1BC(s32, s32);
extern u8 lbl_803E02A1[];
extern s32 lbl_8040AFA8;
extern s32 lbl_804096F0;
extern s32 lbl_80408D04;
extern s32 lbl_8040B228;

struct Fn800E4DF4Player {
    u8 pad0[0x70];
    f32 y70;
    u8 pad74[0x198];
    u32 flags20C;
};

s32 ProcessMusicSpecialChanges(void)
{
    switch (*(s32 *)(lbl_80409410 + 0x198)) {
    case 0x1B:
    case 0x1C:
    case 0x1D:
        if (fn_8006E2C0() == 0xB || fn_8006E2C0() == 0xC || fn_8006E2C0() == 0xD) {
            break;
        }
        if (PodSeekTuskanCutSound()) {
            fn_8006C9E0(0x8A);
        } else if (PodSeekSubCutSound()) {
            fn_8006C9E0(0x88);
        } else if (PodSeekMushCutSound()) {
            fn_8006C9E0(0x8E);
        } else {
            fn_8006C9E0(0x8C);
        }
        break;
    case 0x30:
        lbl_8040B214 = 0;
        return 1;
    case 0x58:
        if (lbl_8040B208 == -1) {
            return 1;
        }
        if (lbl_8040AFA8 != 0) {
            lbl_8040B214 = 1;
            return 1;
        }
        break;
    case 0x42:
        if (lbl_8040B208 == -1) {
            return 1;
        }
        if (lbl_803E02A1[0] != 0) {
            struct Fn800E4DF4Player *p;
            p = gPlayer1Pointer[0];
            if (p != NULL && (p->flags20C & 0x01000000) && p->y70 < -0.9f) {
                lbl_8040B208 = -1;
                SetPreSeekStartPoint(0.0f);
                fn_8006D1BC(0x40, 1);
                return 1;
            }
            p = gPlayerPointers[0];
            if (p != NULL && (p->flags20C & 0x01000000) && p->y70 < -0.9f) {
                lbl_8040B208 = -1;
                SetPreSeekStartPoint(0.0f);
                fn_8006D1BC(0x40, 1);
                return 1;
            }
        }
        break;
    case 0x36:
        if (KaminoInside()) {
            lbl_8040B20C = 0;
        } else if (lbl_8040B20C <= 0xF) {
            lbl_8040B20C++;
        }
        if (lbl_8040B20C == 0x10) {
            if (fn_8006DF50() != 0x30 && fn_8006DF50() != 0x34 && fn_8006DF50() != 0x32) {
                if (lbl_803E02A1[0] != 0) {
                    fn_8006D1BC(0x30, 1);
                    fn_8006C9E0(0x32);
                } else {
                    fn_8006D1BC(0x34, 1);
                }
            }
        } else {
            if (fn_8006DF50() != 0x36 && fn_8006DF50() != 0x3A && fn_8006DF50() != 0x38 && lbl_8040B204 != 0) {
                if (lbl_803E02A1[0] != 0) {
                    fn_8006D1BC(0x36, 1);
                    fn_8006C9E0(0x38);
                } else {
                    fn_8006D1BC(0x3A, 1);
                }
            }
        }
        break;
    case 0x37:
        if (lbl_803E02A1[0] != 0) {
            if (KaminoInDiscoRoom()) {
                lbl_8040B210 = 1;
                if (KaminoDiscoOn() && lbl_804096F0 != 0) {
                    lbl_8040B214 = 1;
                    return 1;
                }
                lbl_8040B214 = 0;
                if (fn_8006E2C0() == 4 && fn_8006DF50() == 0x36 && lbl_804096F0 == 0) {
                    ResetPreSeek();
                    fn_8006C9E0(0x3C);
                    lbl_804096F0 = 1;
                }
                return 1;
            }
            if (lbl_804096F0 != 0) {
                struct Fn800E5714Player *player;
                struct Fn800E5714Target *target;
                player = gPlayer1Pointer[0];
                if (player != NULL &&
                    (player->flags304 || ((target = player->target) != NULL &&
                                          !target->flags28F && player->f2F8 < 3.0f))) {
                    lbl_8040B214 = 1;
                } else {
                    player = gPlayerPointers[0];
                    if (player != NULL &&
                        (player->flags304 || ((target = player->target) != NULL &&
                                              !target->flags28F && player->f2F8 < 3.0f))) {
                        lbl_8040B214 = 1;
                    } else {
                        lbl_8040B214 = 0;
                    }
                }
                ResetPreSeek();
                if (lbl_8040B214 != 0) {
                    SetPreSeekStartPoint(lbl_801DD10C[lbl_8040B218].times[lbl_8040B21C]);
                    fn_8006D1BC(lbl_801DD10C[lbl_8040B218].id2, 1);
                    fn_8006C9E0(lbl_801DD10C[lbl_8040B218].id0);
                    lbl_8040B21C = (lbl_8040B21C + 1) % lbl_801DD10C[lbl_8040B218].count;
                } else {
                    fn_8006D1BC(lbl_801DD10C[lbl_8040B218].id0, 1);
                    fn_8006C9E0(lbl_801DD10C[lbl_8040B218].id2);
                }
                lbl_8040B220 = lbl_8040B214;
                lbl_8040B224 = 1.0f;
                lbl_8040B210 = 1;
                lbl_804096F0 = 0;
            }
        }
        break;
    case 0x56:
        if (fn_8006E2C0() == 0xB || fn_8006E2C0() == 0xC) {
            if (lbl_8040B228 != 0) {
                ResetPreSeek();
                SpaceResetAudioPoint();
                if (lbl_803E02A1[0] != 0) {
                    fn_8006C9E0(0x52);
                } else {
                    fn_8006C9E0(0x54);
                }
            }
        } else {
            fn_8006C9E0(0xCA);
        }
        break;
    case 0x4C:
    case 0x4D:
        if (fn_8006E2C0() != 0xB && fn_8006E2C0() != 0xC) {
            fn_8006C9E0(0xBC);
        }
        break;
    case 0x2F:
        if (lbl_8040B208 == -1) {
            return 1;
        }
        if (lbl_8040B220 != 0) {
            lbl_804096FC = 1;
        }
        if (lbl_804096FC != 0) {
            if (lbl_80408D04 > 1 || lbl_8040AFA8 != 0) {
                lbl_8040B214 = 1;
                return 1;
            }
            if (lbl_80408D04 == 1) {
                lbl_8040B214 = 0;
                return 1;
            }
        }
        break;
    case 0x7B:
        if (OutsideDexters()) {
            if (fn_8006DF50() != 8 && fn_8006DF50() != 0xA) {
                if (lbl_803E02A1[0] != 0) {
                    fn_8006D1BC(8, 1);
                } else {
                    fn_8006D1BC(0xA, 1);
                }
            }
        } else {
            if (fn_8006DF50() != 4 && fn_8006DF50() != 6) {
                if (lbl_803E02A1[0] != 0) {
                    fn_8006D1BC(4, 1);
                } else {
                    fn_8006D1BC(6, 1);
                }
            }
        }
        break;
    }
    return 0;
}

extern int MusicFindCut asm("lbl_8040B228");
extern MUSICPAIRRESTORE_s *MusicCutRestore asm("lbl_8040B230");
extern int MusicRestoreTrack asm("lbl_8040B22C");
extern int MusicActiveReset asm("lbl_8040B210");
extern int MusicPairIndex asm("lbl_8040B218");
extern MUSICPAIR_s MusicPairData[] asm("lbl_801DD10C");
extern void MusicPreSeek(int track) asm("fn_8006C9E0");
extern void ResetPreSeek_(void) asm("ResetPreSeek");
extern int PlayersUnderAttack asm("lbl_8040B214");
extern int MusicPlrsUnderAttack asm("lbl_8040B220");
extern float MusicSwapDelay asm("lbl_8040B224");
extern int GetCurrentMusicId(void) asm("fn_8006DF50");
extern int MusicActive asm("lbl_8040B208");
extern GAMESAVE Game asm("lbl_803E0298");
extern int MusicSeekIndex asm("lbl_8040B21C");
extern MUSICPAIRRESTORE_s MusicPairCutRestore[] asm("lbl_801DD2F8");
extern int GetOppMusicId(void) asm("fn_8006DF5C");
extern int MusicState(void) asm("fn_8006E2C0");

int ProcessCutSpecialChanges(void) {
    int n;
    int i;

    if (MusicState() == MUSIC_CUT || MusicState() == MUSIC_CUT_ALONE) {

        if (MusicFindCut) {
            MusicFindCut = 0;
            MusicRestoreTrack = 1;
            MusicCutRestore = 0;
            for (n = 0; MusicPairCutRestore[n].cut != -1; n++) {
                if (MusicPairCutRestore[n].cut == GetOppMusicId()) {
                    MusicCutRestore = &MusicPairCutRestore[n];
                    ResetPreSeek_();
                    if (Game.options.music) {
                        if (MusicPairCutRestore[n].under_attack) {
                            MusicPreSeek(MusicPairCutRestore[n].action);
                        } else {
                            MusicPreSeek(MusicPairCutRestore[n].quiet);
                        }
                    } else {
                        MusicPreSeek(MusicPairCutRestore[n].ambient);
                    }
                    if (MusicPairCutRestore[n].quiet != -1) {
                        for (i = 0; MusicPairData[i].quiet != -1
                            && MusicPairData[i].quiet != MusicPairCutRestore[n].quiet; i++) {
                        }
                        if (MusicPairData[i].quiet == MusicPairCutRestore[n].quiet) {
                            MusicActive = MusicPairData[i].action;
                            MusicSwapDelay = 5.0f;
                            MusicPlrsUnderAttack = PlayersUnderAttack = MusicPairCutRestore[n].under_attack;
                            MusicActiveReset = 1;
                            MusicSeekIndex = 1;
                            MusicPairIndex = i;
                        } else {
                            MusicActive = -1;
                            return 1;
                        }
                    } else {
                        MusicActive = -1;
                        return 1;
                    }
                    break;
                }
            }
        }
        return 1;
    }

    if (Game.options.music) {
        if (MusicCutRestore) {
            if (1 - MusicCutRestore->under_attack) {
                if (MusicCutRestore->action != -1) {
                    MusicPreSeek(MusicCutRestore->action);
                }
            } else if (MusicCutRestore->quiet != -1) {
                MusicPreSeek(MusicCutRestore->quiet);
            }
            if (MusicCutRestore->flag) {
                *MusicCutRestore->flag = 1;
            }
        } else if (MusicRestoreTrack && MusicActive != -1) {
            if (GetCurrentMusicId() == MusicPairData[MusicPairIndex].quiet) {
                MusicSwapDelay = 1.0f;
                MusicPlrsUnderAttack = PlayersUnderAttack = 0;
                ResetPreSeek_();
                MusicPreSeek(MusicPairData[MusicPairIndex].action);
            } else if (GetCurrentMusicId() == MusicPairData[MusicPairIndex].action) {
                MusicSwapDelay = 1.0f;
                MusicPlrsUnderAttack = PlayersUnderAttack = 1;
                ResetPreSeek_();
                MusicPreSeek(MusicPairData[MusicPairIndex].quiet);
            }
            MusicActiveReset = 1;
        }
    } else if (MusicCutRestore) {
        if (MusicCutRestore->flag) {
            *MusicCutRestore->flag = 1;
        }
    }
    MusicRestoreTrack = 0;
    MusicCutRestore = 0;
    MusicFindCut = 1;
    return 0;
}

void ProcessMusicChanges(void)
{
    struct Fn800E5714Player *player;
    struct Fn800E5714Target *target;
    s32 mode;

    if (ProcessMusicSpecialChanges()) {
        if (lbl_8040B208 < 0) {
            return;
        }
    } else {
        if (ProcessCutSpecialChanges() || lbl_8040B208 == -1) {
            return;
        }

        player = gPlayer1Pointer[0];
        if (player != NULL &&
            (player->flags304 || ((target = player->target) != NULL &&
                                  !target->flags28F && player->f2F8 < 3.0f))) {
            lbl_8040B214 = 1;
        } else {
            player = gPlayerPointers[0];
            if (player != NULL &&
                (player->flags304 || ((target = player->target) != NULL &&
                                      !target->flags28F && player->f2F8 < 3.0f))) {
                lbl_8040B214 = 1;
            } else {
                lbl_8040B214 = 0;
            }
        }
    }

    if (!lbl_8040B214 && lbl_8040B234) {
        lbl_8040B214 = 1;
    } else {
        lbl_8040B234 = 0;
    }

    if (lbl_804096F4) {
        if (lbl_8040B224 > 0.0f) {
            lbl_8040B224 -= lbl_80408E9C;
            return;
        }

        if (lbl_8040B220 != lbl_8040B214 && MusicSeeking() == 0) {
            mode = 2;
            if (lbl_8040B214) {
                mode = 3;
            }
            fn_8006D4F0(mode);
            lbl_8040B220 = lbl_8040B214;
            if (lbl_8040B214) {
                lbl_8040B210 = 0;
                lbl_8040B224 = 6.0f;
            }
        } else if (!lbl_8040B220 && fn_8006E2C0() == 4 && !MusicSeeking() && !lbl_8040B210) {
            lbl_8040B210 = 1;
            ResetPreSeek();
            SetPreSeekStartPoint(lbl_801DD10C[lbl_8040B218].times[lbl_8040B21C]);
            fn_8006C9E0(lbl_8040B208);
            lbl_8040B21C = (lbl_8040B21C + 1) % lbl_801DD10C[lbl_8040B218].count;
        }
    }
}

void PlayLandSfx(void *arg0, s32 arg1) {
    s32 *var_r3;
    s32 *var_r3_2;
    s32 var_r0;

    if (arg1 == 1) {
        fn_8006DCD4(lbl_801A5E54, arg0 + 0x90);
    } else if (arg1 == 2) {
        fn_8006DCD4(lbl_801A5E60, arg0 + 0x90);
    } else if (arg1 == 3) {
        fn_8006DCD4(lbl_801A5E6C, arg0 + 0x90);
    } else if ((*(u16 *)((s8 *)(arg0) + (0x28A))) == 0) {
        if ((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x10) {
            if ((*(s32 *)((s8 *)((*(void **)((s8 *)(lbl_80409410) + (0x1A8)))) + (4))) & 0x20000) {
                var_r3 = lbl_801A5E80;
            } else {
                var_r3 = lbl_801A5E8C;
            }
            fn_8006DCD4(var_r3, arg0 + 0x1AC);
        } else if (arg1 == 0) {
            if ((*(s32 *)((s8 *)(lbl_80409410) + (0x19C))) == 7) {
                var_r0 = 1;
            } else {
                var_r0 = (*(s32 *)((s8 *)((*(void **)((s8 *)(lbl_80409410) + (0x1A8)))) + (4))) & 0x20000;
            }
            if (var_r0 != 0) {
                var_r3_2 = lbl_801A5E98;
            } else {
                var_r3_2 = lbl_801A5EA4;
            }
            fn_8006DCD4(var_r3_2, arg0 + 0x1AC);
        }
    }
}

void fn_800E631C(void)
{

}

void fn_800E6320(void)
{
    lbl_8040B204 = 0;
    lbl_8040B20C = 0;
    lbl_804096FC = 0;
    lbl_80409700 = 0;
}

void ResetRepeatSfx(void) {
    s32 i;
    memset(lbl_802E18F4, 0, sizeof(lbl_802E18F4));
    lbl_8040A718 = 0;
    for (i = 0; i < 0x20; i++) {
        lbl_802E18F4->i4 = -1;
    }
}

struct ObstacleAudioPair {
    s16 a;
    s16 b;
};

extern struct ObstacleAudioPair lbl_801DD294[];
extern s32 lbl_804096F8;
extern s32 lbl_8040B22C;

void PlayMusicPair(s32 track)
{
    s32 cueIdx;
    s32 pairIdx;

    if (track == 0x72) {
        if (lbl_80409700 != 0) {
            track = 0x70;
        }
        if (track == 0x72) {
            lbl_80409700 = 1;
        }
    }
    ResetPreSeek();
    lbl_804096F4 = lbl_803E02A1[0];

    cueIdx = 0;
    while (lbl_801DD10C[cueIdx].id0 != -1 &&
           lbl_801DD10C[cueIdx].id0 != track &&
           lbl_801DD10C[cueIdx].id2 != track) {
        cueIdx++;
    }

    pairIdx = 0;
    while (lbl_801DD294[pairIdx].a != -1 &&
           lbl_801DD294[pairIdx].a != track) {
        pairIdx++;
    }

    lbl_8040B218 = -1;
    lbl_804096F8 = -1;
    if (lbl_801DD294[pairIdx].a == track && track != -1) {
        lbl_804096F8 = pairIdx;
        if (lbl_804096F4 == 0) {
            if (fn_8006E2C0() == 0xB || fn_8006E2C0() == 0xC || fn_8006E2C0() == 0xD) {
                fn_8006C9E0(lbl_801DD294[pairIdx].b);
            } else {
                fn_8006D1BC(lbl_801DD294[pairIdx].b, 1);
            }
            if ((lbl_801DD10C[cueIdx].id0 == track || lbl_801DD10C[cueIdx].id2 == track) && track != -1) {
                lbl_8040B218 = cueIdx;
                if (lbl_801DD10C[cueIdx].id0 == track) {
                    lbl_8040B220 = 0;
                    lbl_8040B234 = 0;
                } else {
                    lbl_8040B234 = 1;
                    lbl_8040B220 = 1;
                }
                lbl_8040B208 = lbl_801DD10C[cueIdx].id2;
                lbl_8040B224 = 1.0f;
                lbl_8040B210 = 1;
                lbl_8040B21C = 1;
                lbl_8040B22C = 0;
            }
            return;
        }
    }

    lbl_8040B228 = 1;
    if (fn_8006E2C0() == 0xB || fn_8006E2C0() == 0xC || fn_8006E2C0() == 0xD) {
        if (track != -1) {
            fn_8006C9E0(track);
        }
        if ((lbl_801DD10C[cueIdx].id0 == track || lbl_801DD10C[cueIdx].id2 == track) && track != -1) {
            lbl_8040B218 = cueIdx;
            if (lbl_801DD10C[cueIdx].id0 == track) {
                lbl_8040B220 = 0;
                lbl_8040B234 = 0;
            } else {
                lbl_8040B234 = 1;
                lbl_8040B220 = 1;
            }
            lbl_8040B208 = lbl_801DD10C[cueIdx].id2;
            lbl_8040B224 = 1.0f;
            lbl_8040B210 = 1;
            lbl_8040B21C = 1;
            lbl_8040B22C = 0;
        }
    } else {
        if (track != -1) {
            fn_8006D1BC(track, 1);
        }
        if ((lbl_801DD10C[cueIdx].id0 == track || lbl_801DD10C[cueIdx].id2 == track) && track != -1) {
            lbl_8040B218 = cueIdx;
            ResetPreSeek();
            SetPreSeekStartPoint(0.0f);
            if (lbl_801DD10C[cueIdx].id0 == track) {
                lbl_8040B220 = 0;
                lbl_8040B234 = 0;
                fn_8006C9E0(lbl_801DD10C[cueIdx].id2);
            } else {
                lbl_8040B234 = 1;
                lbl_8040B220 = 1;
                fn_8006C9E0(lbl_801DD10C[cueIdx].id0);
            }
            lbl_8040B208 = lbl_801DD10C[cueIdx].id2;
            lbl_8040B224 = 1.0f;
            lbl_8040B210 = 1;
            lbl_8040B21C = 1;
            lbl_8040B22C = 0;
        } else {
            lbl_8040B208 = -1;
        }
    }
}

#define IS_FIGHTING(p) \
    ((p) && ((p)->ai.opponent || \
        ((p)->ai.nearest_opponent && !(p)->ai.nearest_opponent->dead && (p)->ai.nearest_opponent_range < 3.0f)))

extern int MusicOnFlag asm("lbl_804096F4");
extern int MusicAmbientIndex asm("lbl_804096F8");
extern AMBIENTMUSIC_s AmbientList[] asm("lbl_801DD294");
extern void MusicSeekOffset(int track, float time) asm("fn_8006CC1C");
extern int MusicPlrsHoldAttack asm("lbl_8040B234");
extern GameObject_s *Player[MAX_PLAYERS] asm("gPlayer1Pointer");
extern int OutsideDexters_(void) asm("OutsideDexters");
extern int KaminoDiscoOn_(void) asm("KaminoDiscoOn");
extern int KaminoDiscoSet asm("lbl_804096F0");
extern int KaminoInDiscoRoom_(void) asm("KaminoInDiscoRoom");
extern int KaminoInside_(void) asm("KaminoInside");
extern void SpaceAudioPoint(void);
extern worldinfo_s *WORLD asm("lbl_80409410");

void SfxCheckMusicOnOff(void) {
    int playing = 0;

    if (MusicOnFlag != Game.options.music) {
        ResetPreSeek_();
        switch (WORLD->level) {
        case LEVEL_DOGFIGHT_A:
            SpaceAudioPoint();
            PlayersUnderAttack = 0;
            if (Game.options.music) {
                MusicSeekOffset(TRACK_EP3_1_ACTION, -1.0f);
            } else {
                MusicSeekOffset(TRACK_EP3_1_AMBIENCE, -1.0f);
            }
            break;
        case LEVEL_FACTORY_B:

            MusicPlrsUnderAttack = 0;
            if (Game.options.music) {
                if ((Player[0] && IS_PLAYER(Player[0]) && Player[0]->api.position.y < -0.9f) ||
                    (Player[1] && IS_PLAYER(Player[1]) && Player[1]->api.position.y < -0.9f)) {
                    MusicSeekOffset(TRACK_EP3_2_ACTION, 0.0f);
                } else {
                    MusicSeekOffset(TRACK_EP3_2_QUIET, 0.0f);
                }
            } else {
                MusicSeekOffset(TRACK_EP3_2_AMBIENCE, 0.0f);
            }
            break;
        case LEVEL_KAMINO_A:
            PlayersUnderAttack = 0;
            if (Game.options.music) {
                if (KaminoInside_()) {
                    MusicSeekOffset(TRACK_EP2_1_QUIET_B_E, 0.0f);
                    MusicPreSeek(TRACK_EP2_1_ACTION_B_E);
                    playing = 1;
                } else {
                    MusicSeekOffset(TRACK_EP2_1_QUIET_A_F, 0.0f);
                    MusicPreSeek(TRACK_EP2_1_ACTION_A_F);
                    playing = 1;
                }
            } else {
                if (KaminoInside_()) {
                    MusicSeekOffset(TRACK_EP2_1_AMBIENCE_B_E, 0.0f);
                } else {
                    MusicSeekOffset(TRACK_EP2_1_AMBIENCE_A_F, 0.0f);
                }
            }
            break;
        case LEVEL_KAMINO_C:
            if (Game.options.music) {
                if (KaminoInDiscoRoom_()) {
                    KaminoDiscoSet = 1;
                    if (KaminoDiscoOn_()) {
                        PlayersUnderAttack = 1;
                        MusicSeekOffset(TRACK_EP2_1_STAR_WARS_DISCO, 0.0f);
                        MusicPreSeek(MusicPairData[MusicPairIndex].quiet);
                    } else {
                        PlayersUnderAttack = 0;
                        MusicSeekOffset(MusicPairData[MusicPairIndex].quiet, 0.0f);
                        MusicPreSeek(TRACK_EP2_1_STAR_WARS_DISCO);
                    }
                } else {
                    if (IS_FIGHTING(Player[0])) {
                        PlayersUnderAttack = 1;
                    } else if (IS_FIGHTING(Player[1])) {
                        PlayersUnderAttack = 1;
                    } else {
                        PlayersUnderAttack = 0;
                    }
                    if (!PlayersUnderAttack && MusicPlrsHoldAttack) {
                        PlayersUnderAttack = 1;
                    }
                    if (MusicActive) {
                        if (PlayersUnderAttack) {
                            MusicSeekOffset(MusicPairData[MusicPairIndex].action, 0.0f);
                            MusicPreSeek(MusicPairData[MusicPairIndex].quiet);
                            playing = 1;
                        } else {
                            MusicSeekOffset(MusicPairData[MusicPairIndex].quiet, 0.0f);
                            MusicPreSeek(MusicPairData[MusicPairIndex].action);
                            playing = 1;
                        }
                    } else {
                        MusicSeekOffset(AmbientList[MusicAmbientIndex].music, 0.0f);
                    }
                }
            } else {
                PlayersUnderAttack = 0;
                MusicSeekOffset(AmbientList[MusicAmbientIndex].ambient, 0.0f);
            }
            break;
        case LEVEL_MAP:
            PlayersUnderAttack = 0;
            if (OutsideDexters_()) {
                if (Game.options.music) {
                    MusicSeekOffset(TRACK_DEX_OUTSIDE, 0.0f);
                } else {
                    MusicSeekOffset(TRACK_DEX_OUTSIDE_AMBIENCE, 0.0f);
                }
            } else {
                if (Game.options.music) {
                    MusicSeekOffset(TRACK_DEX_INSIDE, 0.0f);
                } else {
                    MusicSeekOffset(TRACK_DEX_INSIDE_AMBIENCE, 0.0f);
                }
            }
            break;
        default:
            if (MusicAmbientIndex != -1) {
                if (IS_FIGHTING(Player[0])) {
                    PlayersUnderAttack = 1;
                } else if (IS_FIGHTING(Player[1])) {
                    PlayersUnderAttack = 1;
                } else {
                    PlayersUnderAttack = 0;
                }
                if (!PlayersUnderAttack && MusicPlrsHoldAttack) {
                    PlayersUnderAttack = 1;
                }
                if (Game.options.music) {
                    if (MusicPairIndex != -1) {
                        if (PlayersUnderAttack) {
                            MusicSeekOffset(MusicPairData[MusicPairIndex].action, 0.0f);
                            MusicPreSeek(MusicPairData[MusicPairIndex].quiet);
                            playing = 1;
                        } else {
                            MusicSeekOffset(MusicPairData[MusicPairIndex].quiet, 0.0f);
                            MusicPreSeek(MusicPairData[MusicPairIndex].action);
                            playing = 1;
                        }
                    } else {
                        MusicSeekOffset(AmbientList[MusicAmbientIndex].music, 0.0f);
                    }
                } else {
                    MusicSeekOffset(AmbientList[MusicAmbientIndex].ambient, 0.0f);
                }
            }
            break;
        }
        if (!playing) {
            ResetPreSeek_();
        }
        MusicOnFlag = Game.options.music;
        MusicPlrsUnderAttack = PlayersUnderAttack;
        MusicSwapDelay = 1.0f;
        MusicActiveReset = 1;
        MusicSeekIndex = 1;
        MusicRestoreTrack = 0;
    }
}

/* Retail .rodata 0x801A6838..0x801A8DA0 (stripped/unmatched pool). */
static const u32 unk_801A6838[2394] = {
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x345F414E,
    0x6577486F, 0x70654F75, 0x74726F5F, 0x52000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x345F414E, 0x6577486F, 0x70654F75, 0x74726F5F, 0x4C000000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x345F414E,
    0x6577486F, 0x7065496E, 0x74726F5F, 0x52000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x345F414E, 0x6577486F, 0x7065496E, 0x74726F5F, 0x4C000000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F4F75,
    0x74726F5F, 0x52000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x335F4F75, 0x74726F5F, 0x4C000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x335F5661, 0x6465724F, 0x7574726F, 0x53686F72, 0x745F5200,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F5661,
    0x6465724F, 0x7574726F, 0x53686F72, 0x745F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x335F5661, 0x6465724F, 0x7574726F, 0x45787465, 0x6E646564,
    0x5F520000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570,
    0x335F5661, 0x6465724F, 0x7574726F, 0x45787465, 0x6E646564, 0x5F4C0000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F5661, 0x64657246, 0x69676874,
    0x325F5200, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570,
    0x335F5661, 0x64657246, 0x69676874, 0x325F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x335F5661, 0x64657246, 0x69676874, 0x315F5200, 0x41756469,
    0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F5661, 0x64657246,
    0x69676874, 0x315F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x335F5661, 0x64657249, 0x6E74726F, 0x5F520000, 0x41756469, 0x6F5C5F43, 0x75745363,
    0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F5661, 0x64657249, 0x6E74726F, 0x5F4C0000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F5275,
    0x696E4F75, 0x74726F5F, 0x52000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D,
    0x65437562, 0x655C4570, 0x335F5275, 0x696E4F75, 0x74726F5F, 0x4C000000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F5275, 0x696E496E, 0x74726F5F,
    0x52000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570,
    0x335F5275, 0x696E496E, 0x74726F5F, 0x4C000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x335F4B61, 0x73684F75, 0x74726F5F, 0x52000000, 0x41756469,
    0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F4B61, 0x73684F75,
    0x74726F5F, 0x4C000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x335F4B61, 0x73684F72, 0x64657236, 0x365F5200, 0x41756469, 0x6F5C5F43, 0x75745363,
    0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F4B61, 0x73684F72, 0x64657236, 0x365F4C00,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F4B61,
    0x7368496E, 0x74726F5F, 0x52000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D,
    0x65437562, 0x655C4570, 0x335F4B61, 0x7368496E, 0x74726F5F, 0x4C000000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F4772, 0x65764F75, 0x74726F5F,
    0x52000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570,
    0x335F4772, 0x65764F75, 0x74726F5F, 0x4C000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x335F4772, 0x6576496E, 0x74726F5F, 0x52000000, 0x41756469,
    0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F4772, 0x6576496E,
    0x74726F5F, 0x4C000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x335F4372, 0x75697365, 0x724F7574, 0x726F5F52, 0, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F4372, 0x75697365, 0x724F7574,
    0x726F5F4C, 0, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x335F4372, 0x75697365, 0x724D6565, 0x74477265, 0x765F5200, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F4372, 0x75697365, 0x724D6565,
    0x74477265, 0x765F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x335F4372, 0x75697365, 0x72446566, 0x65617444, 0x6F6F6B75, 0x5F520000, 0x41756469,
    0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F4372, 0x75697365,
    0x72446566, 0x65617444, 0x6F6F6B75, 0x5F4C0000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x335F4372, 0x75697365, 0x72456E74, 0x6572446F, 0x6F6B755F,
    0x52000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570,
    0x335F4372, 0x75697365, 0x72456E74, 0x6572446F, 0x6F6B755F, 0x4C000000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F4372, 0x75697365, 0x72496E74,
    0x726F5F52, 0, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x335F4372, 0x75697365, 0x72496E74, 0x726F5F4C, 0, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F446F, 0x67666967, 0x68744F75,
    0x74726F5F, 0x52000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x335F446F, 0x67666967, 0x68744F75, 0x74726F5F, 0x4C000000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F446F, 0x67666967, 0x68744469,
    0x655F5200, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570,
    0x335F446F, 0x67666967, 0x68744469, 0x655F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x335F446F, 0x67666967, 0x6874496E, 0x74726F5F, 0x52000000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x335F446F,
    0x67666967, 0x6874496E, 0x74726F5F, 0x4C000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x325F4F75, 0x74726F5F, 0x52000000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4F75, 0x74726F5F, 0x4C000000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F446F,
    0x6F6B754F, 0x7574726F, 0x5F520000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D,
    0x65437562, 0x655C4570, 0x325F446F, 0x6F6B754F, 0x7574726F, 0x5F4C0000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F446F, 0x6F6B7559, 0x6F646141,
    0x72725F52, 0, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x325F446F, 0x6F6B7559, 0x6F646141, 0x72725F4C, 0, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F446F, 0x6F6B7546, 0x69676874,
    0x5F520000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570,
    0x325F446F, 0x6F6B7546, 0x69676874, 0x5F4C0000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x325F446F, 0x6F6B7549, 0x6E74726F, 0x5F520000, 0x41756469,
    0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F446F, 0x6F6B7549,
    0x6E74726F, 0x5F4C0000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x325F4775, 0x6E736869, 0x70457870, 0x6C6F6465, 0x5F520000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4775, 0x6E736869, 0x70457870,
    0x6C6F6465, 0x5F4C0000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x325F4775, 0x6E736869, 0x70436176, 0x4F757472, 0x6F5F5200, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4775, 0x6E736869, 0x70436176,
    0x4F757472, 0x6F5F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x325F4775, 0x6E736869, 0x70436176, 0x4D696E69, 0x44535F52, 0, 0x41756469,
    0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4775, 0x6E736869,
    0x70436176, 0x4D696E69, 0x44535F4C, 0, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x325F4775, 0x6E736869, 0x70436176, 0x496E7472, 0x6F5F5200,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4775,
    0x6E736869, 0x70436176, 0x496E7472, 0x6F5F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x325F4A65, 0x64694261, 0x74746C65, 0x4F757472, 0x6F5F5200,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4A65,
    0x64694261, 0x74746C65, 0x4F757472, 0x6F5F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x325F4A65, 0x64694261, 0x74746C65, 0x4D69645F, 0x52000000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4A65,
    0x64694261, 0x74746C65, 0x4D69645F, 0x4C000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x325F4A65, 0x64694261, 0x74746C65, 0x496E7472, 0x6F5F5200,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4A65,
    0x64694261, 0x74746C65, 0x496E7472, 0x6F5F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x325F4472, 0x6F696446, 0x6163744F, 0x7574726F, 0x5F520000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4472,
    0x6F696446, 0x6163744F, 0x7574726F, 0x5F4C0000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x325F4472, 0x6F696446, 0x61637449, 0x6E74726F, 0x5F520000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4472,
    0x6F696446, 0x61637449, 0x6E74726F, 0x5F4C0000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x325F4B61, 0x6D696E6F, 0x4F757472, 0x6F5F5200, 0x41756469,
    0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4B61, 0x6D696E6F,
    0x4F757472, 0x6F5F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x325F4A61, 0x6E676F49, 0x6E74726F, 0x5F520000, 0x41756469, 0x6F5C5F43, 0x75745363,
    0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4A61, 0x6E676F49, 0x6E74726F, 0x5F4C0000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4B61,
    0x6D696E6F, 0x4D696474, 0x726F5F52, 0, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x325F4B61, 0x6D696E6F, 0x4D696474, 0x726F5F4C, 0,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4A61,
    0x6E676F4D, 0x696E6573, 0x5F520000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D,
    0x65437562, 0x655C4570, 0x325F4A61, 0x6E676F4D, 0x696E6573, 0x5F4C0000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4469, 0x73636F76, 0x65724A61,
    0x6E676F5F, 0x52000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x325F4469, 0x73636F76, 0x65724A61, 0x6E676F5F, 0x4C000000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4B61, 0x6D696E6F, 0x52657665,
    0x616C436C, 0x6F6E6573, 0x5F520000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D,
    0x65437562, 0x655C4570, 0x325F4B61, 0x6D696E6F, 0x52657665, 0x616C436C, 0x6F6E6573, 0x5F4C0000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x325F4B61,
    0x6D696E6F, 0x496E7472, 0x6F5F5200, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D,
    0x65437562, 0x655C4570, 0x325F4B61, 0x6D696E6F, 0x496E7472, 0x6F5F4C00, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F436F, 0x6D706C65, 0x74655F52,
    0, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570,
    0x315F436F, 0x6D706C65, 0x74655F4C, 0, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x315F4461, 0x7274684D, 0x61756C4F, 0x7574726F, 0x5F520000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F4461,
    0x7274684D, 0x61756C4F, 0x7574726F, 0x5F4C0000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x315F4461, 0x7274684D, 0x61756C49, 0x6E74726F, 0x5F520000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F4461,
    0x7274684D, 0x61756C49, 0x6E74726F, 0x5F4C0000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x315F416E, 0x6973466C, 0x69676874, 0x4F757472, 0x6F5F5200,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F416E,
    0x6973466C, 0x69676874, 0x4F757472, 0x6F5F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x315F416E, 0x6973466C, 0x69676874, 0x496E7472, 0x6F5F5200,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F416E,
    0x6973466C, 0x69676874, 0x496E7472, 0x6F5F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x315F5265, 0x74616B65, 0x506C635F, 0x4F757472, 0x6F5F5200,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F5265,
    0x74616B65, 0x506C635F, 0x4F757472, 0x6F5F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x315F5265, 0x74616B65, 0x506C635F, 0x496E7472, 0x6F5F5200,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F5265,
    0x74616B65, 0x506C635F, 0x496E7472, 0x6F5F4C00, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x315F4D61, 0x77686F6E, 0x69634372, 0x6173685F, 0x52000000,
    0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F4D61,
    0x77686F6E, 0x69634372, 0x6173685F, 0x4C000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573,
    0x5C47616D, 0x65437562, 0x655C4570, 0x315F416E, 0x616B696E, 0x506F6445, 0x78706C6F, 0x64655F52,
    0, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570,
    0x315F416E, 0x616B696E, 0x506F6445, 0x78706C6F, 0x64655F4C, 0, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F506F, 0x64526163, 0x655F5475,
    0x736B656E, 0x5F520000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x315F506F, 0x64526163, 0x655F5475, 0x736B656E, 0x5F4C0000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F506F, 0x64526163, 0x655F5365,
    0x62756C62, 0x615F5200, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x315F506F, 0x64526163, 0x655F5365, 0x62756C62, 0x615F4C00, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F506F, 0x64526163, 0x654F7574,
    0x726F5F52, 0, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x315F506F, 0x64526163, 0x654F7574, 0x726F5F4C, 0, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F506F, 0x64526163, 0x65496E74,
    0x726F5F52, 0, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x315F506F, 0x64526163, 0x65496E74, 0x726F5F4C, 0, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F5265, 0x73637565, 0x516E5F4F,
    0x7574726F, 0x5F520000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x315F5265, 0x73637565, 0x516E5F4F, 0x7574726F, 0x5F4C0000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F5265, 0x73637565, 0x516E5F49,
    0x6E74726F, 0x5F520000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x315F5265, 0x73637565, 0x516E5F49, 0x6E74726F, 0x5F4C0000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F4775, 0x6E67616E, 0x43697479,
    0x4F757472, 0x6F5F5200, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x315F4775, 0x6E67616E, 0x43697479, 0x4F757472, 0x6F5F4C00, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F496E, 0x764E6162, 0x6F6F4F75,
    0x74726F5F, 0x52000000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x315F496E, 0x764E6162, 0x6F6F4F75, 0x74726F5F, 0x4C000000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F4775, 0x6E67616E, 0x43697479,
    0x496E7472, 0x6F5F5200, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x315F4775, 0x6E67616E, 0x43697479, 0x496E7472, 0x6F5F4C00, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F4661, 0x696C6564, 0x4E65674F,
    0x7574726F, 0x5F520000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x315F4661, 0x696C6564, 0x4E65674F, 0x7574726F, 0x5F4C0000, 0x41756469, 0x6F5C5F43,
    0x75745363, 0x656E6573, 0x5C47616D, 0x65437562, 0x655C4570, 0x315F4661, 0x696C6564, 0x4E656749,
    0x6E74726F, 0x5F520000, 0x41756469, 0x6F5C5F43, 0x75745363, 0x656E6573, 0x5C47616D, 0x65437562,
    0x655C4570, 0x315F4661, 0x696C6564, 0x4E656749, 0x6E74726F, 0x5F4C0000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457034, 0x5F426F6E, 0x75735F41, 0x6D626965, 0x6E63655F, 0x52000000, 0x41756469,
    0x6F5C5F4D, 0x75736963, 0x5C457034, 0x5F426F6E, 0x75735F41, 0x6D626965, 0x6E63655F, 0x4C000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457034, 0x5F426F6E, 0x75735F41, 0x6374696F, 0x6E5F5200,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457034, 0x5F426F6E, 0x75735F41, 0x6374696F, 0x6E5F4C00,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457034, 0x5F426F6E, 0x75735F51, 0x75696574, 0x5F520000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457034, 0x5F426F6E, 0x75735F51, 0x75696574, 0x5F4C0000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F365F41, 0x6D626965, 0x6E63655F, 0x52000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F365F41, 0x6D626965, 0x6E63655F, 0x4C000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F365F41, 0x6374696F, 0x6E5F5200, 0x41756469,
    0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F365F41, 0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457033, 0x5F355F41, 0x6D626965, 0x6E63655F, 0x52000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457033, 0x5F355F41, 0x6D626965, 0x6E63655F, 0x4C000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457033, 0x5F355F41, 0x6374696F, 0x6E5F5200, 0x41756469, 0x6F5C5F4D, 0x75736963,
    0x5C457033, 0x5F355F41, 0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033,
    0x5F355F51, 0x75696574, 0x5F520000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F355F51,
    0x75696574, 0x5F4C0000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F345F41, 0x6D626965,
    0x6E63655F, 0x52000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F345F41, 0x6D626965,
    0x6E63655F, 0x4C000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F345F41, 0x6374696F,
    0x6E5F5200, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F345F41, 0x6374696F, 0x6E5F4C00,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F345F51, 0x75696574, 0x5F520000, 0x41756469,
    0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F345F51, 0x75696574, 0x5F4C0000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457033, 0x5F335F41, 0x6D626965, 0x6E63655F, 0x52000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457033, 0x5F335F41, 0x6D626965, 0x6E63655F, 0x4C000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457033, 0x5F335F41, 0x6374696F, 0x6E5F5200, 0x41756469, 0x6F5C5F4D, 0x75736963,
    0x5C457033, 0x5F335F41, 0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033,
    0x5F325F41, 0x6D626965, 0x6E63655F, 0x52000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033,
    0x5F325F41, 0x6D626965, 0x6E63655F, 0x4C000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033,
    0x5F325F41, 0x6374696F, 0x6E5F5200, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F325F41,
    0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F325F51, 0x75696574,
    0x5F520000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F325F51, 0x75696574, 0x5F4C0000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F315F41, 0x6D626965, 0x6E63655F, 0x52000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F315F41, 0x6D626965, 0x6E63655F, 0x4C000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F315F41, 0x6374696F, 0x6E5F5200, 0x41756469,
    0x6F5C5F4D, 0x75736963, 0x5C457033, 0x5F315F41, 0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457032, 0x5F355F41, 0x6D626965, 0x6E63655F, 0x52000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457032, 0x5F355F41, 0x6D626965, 0x6E63655F, 0x4C000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457032, 0x5F355F41, 0x6374696F, 0x6E5F5200, 0x41756469, 0x6F5C5F4D, 0x75736963,
    0x5C457032, 0x5F355F41, 0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032,
    0x5F355F51, 0x75696574, 0x5F520000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F355F51,
    0x75696574, 0x5F4C0000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F345F41, 0x6D626965,
    0x6E63655F, 0x52000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F345F41, 0x6D626965,
    0x6E63655F, 0x4C000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F345F41, 0x6374696F,
    0x6E5F5200, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F345F41, 0x6374696F, 0x6E5F4C00,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F335F41, 0x6D626965, 0x6E63655F, 0x52000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F335F41, 0x6D626965, 0x6E63655F, 0x4C000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F335F41, 0x6374696F, 0x6E5F5200, 0x41756469,
    0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F335F41, 0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457032, 0x5F325F41, 0x6D626965, 0x6E63655F, 0x52000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457032, 0x5F325F41, 0x6D626965, 0x6E63655F, 0x4C000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457032, 0x5F325F41, 0x6374696F, 0x6E5F5200, 0x41756469, 0x6F5C5F4D, 0x75736963,
    0x5C457032, 0x5F325F41, 0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032,
    0x5F325F51, 0x75696574, 0x5F520000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F325F51,
    0x75696574, 0x5F4C0000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F315F53, 0x74617257,
    0x61727344, 0x6973636F, 0x5F520000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F315F53,
    0x74617257, 0x61727344, 0x6973636F, 0x5F4C0000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032,
    0x5F315F41, 0x6D626965, 0x6E636542, 0x5F455F52, 0, 0x41756469, 0x6F5C5F4D, 0x75736963,
    0x5C457032, 0x5F315F41, 0x6D626965, 0x6E636542, 0x5F455F4C, 0, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457032, 0x5F315F41, 0x6374696F, 0x6E425F45, 0x5F520000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457032, 0x5F315F41, 0x6374696F, 0x6E425F45, 0x5F4C0000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457032, 0x5F315F51, 0x75696574, 0x425F455F, 0x52000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457032, 0x5F315F51, 0x75696574, 0x425F455F, 0x4C000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457032, 0x5F315F41, 0x6D626965, 0x6E636541, 0x5F465F52, 0, 0x41756469,
    0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F315F41, 0x6D626965, 0x6E636541, 0x5F465F4C, 0,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F315F41, 0x6374696F, 0x6E415F46, 0x5F520000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F315F41, 0x6374696F, 0x6E415F46, 0x5F4C0000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F315F51, 0x75696574, 0x415F465F, 0x52000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457032, 0x5F315F51, 0x75696574, 0x415F465F, 0x4C000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F375F41, 0x6D626965, 0x6E63655F, 0x52000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F375F41, 0x6D626965, 0x6E63655F, 0x4C000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F375F41, 0x6374696F, 0x6E5F5200, 0x41756469,
    0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F375F41, 0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457031, 0x5F375F51, 0x75696574, 0x5F520000, 0x41756469, 0x6F5C5F4D, 0x75736963,
    0x5C457031, 0x5F375F51, 0x75696574, 0x5F4C0000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031,
    0x5F355F41, 0x6D626965, 0x6E63655F, 0x52000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031,
    0x5F355F41, 0x6D626965, 0x6E63655F, 0x4C000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031,
    0x5F355F41, 0x6374696F, 0x6E5F5200, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F355F41,
    0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F355F51, 0x75696574,
    0x5F520000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F355F51, 0x75696574, 0x5F4C0000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F345F41, 0x6D626965, 0x6E63655F, 0x52000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F345F41, 0x6D626965, 0x6E63655F, 0x4C000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F345F41, 0x6374696F, 0x6E5F5200, 0x41756469,
    0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F345F41, 0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457031, 0x5F335F41, 0x6D626965, 0x6E63655F, 0x52000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457031, 0x5F335F41, 0x6D626965, 0x6E63655F, 0x4C000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457031, 0x5F335F41, 0x6374696F, 0x6E5F5200, 0x41756469, 0x6F5C5F4D, 0x75736963,
    0x5C457031, 0x5F335F41, 0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031,
    0x5F335F51, 0x75696574, 0x5F520000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F335F51,
    0x75696574, 0x5F4C0000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F325F41, 0x6D626965,
    0x6E63655F, 0x52000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F325F41, 0x6D626965,
    0x6E63655F, 0x4C000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F325F41, 0x6374696F,
    0x6E5F5200, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F325F41, 0x6374696F, 0x6E5F4C00,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F325F51, 0x75696574, 0x5F520000, 0x41756469,
    0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F325F51, 0x75696574, 0x5F4C0000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457031, 0x5F315F41, 0x6D626965, 0x6E63655F, 0x52000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457031, 0x5F315F41, 0x6D626965, 0x6E63655F, 0x4C000000, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C457031, 0x5F315F41, 0x6374696F, 0x6E5F5200, 0x41756469, 0x6F5C5F4D, 0x75736963,
    0x5C457031, 0x5F315F41, 0x6374696F, 0x6E5F4C00, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031,
    0x5F315F51, 0x75696574, 0x5F520000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C457031, 0x5F315F51,
    0x75696574, 0x5F4C0000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C537461, 0x74757353, 0x63726565,
    0x6E5F5200, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C537461, 0x74757353, 0x63726565, 0x6E5F4C00,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C446578, 0x4F757473, 0x6964655F, 0x416D6269, 0x656E6365,
    0x5F520000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C446578, 0x4F757473, 0x6964655F, 0x416D6269,
    0x656E6365, 0x5F4C0000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C446578, 0x4F757473, 0x6964655F,
    0x52000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C446578, 0x4F757473, 0x6964655F, 0x4C000000,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C446578, 0x496E7369, 0x64655F41, 0x6D626965, 0x6E63655F,
    0x52000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C446578, 0x496E7369, 0x64655F41, 0x6D626965,
    0x6E63655F, 0x4C000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C446578, 0x496E7369, 0x64655F52,
    0, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C446578, 0x496E7369, 0x64655F4C, 0,
    0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C437265, 0x64697473, 0x326D5F52, 0, 0x41756469,
    0x6F5C5F4D, 0x75736963, 0x5C437265, 0x64697473, 0x326D5F4C, 0, 0x41756469, 0x6F5C5F4D,
    0x75736963, 0x5C546974, 0x6C65735F, 0x52000000, 0x41756469, 0x6F5C5F4D, 0x75736963, 0x5C546974,
    0x6C65735F, 0x4C000000,
};

void PlayRepeatSfx(s32 *arg0, s32 arg1, f32 arg2, s32 arg3, f32 arg4) {
    if (arg1 == 1 && arg2 == 0.0f) {
        fn_8006DE5C(PauseMenu_HandleEntry1((const char *)arg0), arg3);
        return;
    }
    if (arg2 > 0.0f) {
        lbl_802E18F4[lbl_8040A718].state = 1;
    } else {
        lbl_802E18F4[lbl_8040A718].state = 2;
    }
    lbl_802E18F4[lbl_8040A718].i4 = PauseMenu_HandleEntry1((const char *)arg0);
    lbl_802E18F4[lbl_8040A718].t8 = arg2;
    lbl_802E18F4[lbl_8040A718].countC = arg1;
    lbl_802E18F4[lbl_8040A718].t10 = arg4;
    lbl_802E18F4[lbl_8040A718].x18 = arg3;
    lbl_8040A718 = (lbl_8040A718 + 1) & 0x1F;
}

/* Retail .rodata 0x801A8DA4..0x801A8DA8: the word after PlayRepeatSfx's 0.0f pool.
 * Four bytes or fewer would land in .sdata2 and leave this TU short of 0x801A8DA8. */
static const u32 unk_801A8DA4[1] __attribute__((section(".rodata"))) = {
    0,
};

void TickTockSfx(void) {
    s32 var_r0;

    if ((s32) lbl_804096E8 != 0) {
        fn_8006DCD4(lbl_801A5DB4, 0);
        var_r0 = 0;
    } else {
        fn_8006DCD4(lbl_801A5DC8, 0);
        var_r0 = 1;
    }
    lbl_804096E8 = var_r0;
}

void fn_800E64DC(void *arg0) {
    s16 *var_r9;
    s32 var_ctr;

    var_ctr = 0x40;
    var_r9 = (s16 *)((s8 *)arg0 + 0x1D94);
    do {
        *var_r9 = -1;
        var_r9 -= 8;
        var_ctr -= 1;
    } while (var_ctr != 0);
    (*(s32 *)((s8 *)(arg0) + (0x1D98))) = 0;
}

void fn_800E6504(void) {
    fn_8006DBB8(lbl_802E1C74);
}
