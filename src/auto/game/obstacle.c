#include "types.h"

#include "game/gamemenu.h"

#include "lsw/aiscript.h"
#include "lsw/gametypes.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/panel.h"
#include "lsw/status.h"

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

extern s32 lbl_802E1C74[];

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
extern u8 gSuperkitTotal[]; /* byte 2 of lbl_803E0298, not in .sbss */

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
extern struct Fn800DF1ACEntry lbl_801DCFC8[2];
/* retail relocations name the entries' own symbol, lbl_801DCFC8 (lbl_801DCF5C + 0x6C) */
#define lbl_801DCF5C_e ((struct Fn800DF1ACData *)((u8 *)lbl_801DCFC8 - 0x6C))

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
#define SIN16_(angle) NuSinApprox_((int)(angle))
#define COS16_(angle) NuCosApprox_((int)(angle))

extern worldinfo_s *WORLD asm("lbl_80409410");
extern int DrawPanel3DObjectMtxNoAlpha(NUHSPECIAL *special, NUMTX *mtx);
extern float PANEL3DMULY asm("lbl_8040B094");
extern float PANEL3DMULX asm("lbl_8040B098");
extern TIMER_s GameTimer asm("NuRndrHackWaterLevel");
extern float NuFmod_(float x, float y) asm("NuFmod");
extern float NuSinApprox_(int angle) asm("NuSinApprox");
extern void NuMtxRotateX(NUMTX *m, int angle) asm("fn_8000E250");
extern void NuMtxRotateZ(NUMTX *m, int angle) asm("fn_8000E540");
extern void NuMtxRotateY(NUMTX *m, int angle) asm("fn_8000E3C0");
extern int currentsuperkit asm("lbl_8040B1F0");
extern void NuMtxScale(NUMTX *m, NUVEC *scale);
extern float NuCosApprox_(int angle) asm("NuCosApprox");
extern float slideseek asm("lbl_8040B1F8");
extern NUVEC v000 asm("lbl_801D5964");
extern int SUPERKITPIECES asm("lbl_8040B0FC");
extern float jibberdist asm("lbl_80409644");

void DrawStatusSuperKit(float x, float y, float z, float size, float new_size, int count, STATUSPACKET_s *packet,
    float shake) {
    NUMTX matrix;
    NUVEC scale;
    NUVEC new_scale;
    NUVEC rest;
    NUVEC offset;
    float slide;
    int i;

    if (WORLD->superkit.scene) {
        scale.x = scale.y = scale.z = size;
        new_scale.x = new_scale.y = new_scale.z = new_size;

        offset = v000;
        switch (WORLD->superkit.parts[currentsuperkit].side) {
        case KITSIDE_NEG_X:
            offset.x += jibberdist * SIN16_(shake * NU_HALF_TURN);
            break;
        case KITSIDE_POS_X:
            offset.x -= jibberdist * SIN16_(shake * NU_HALF_TURN);
            break;
        case KITSIDE_NEG_Y:
            offset.y += jibberdist * SIN16_(shake * NU_HALF_TURN);
            break;
        case KITSIDE_POS_Y:
            offset.y -= jibberdist * SIN16_(shake * NU_HALF_TURN);
            break;
        case KITSIDE_NEG_Z:
            offset.z -= jibberdist * SIN16_(shake * NU_HALF_TURN);
            break;
        case KITSIDE_POS_Z:
            offset.z += jibberdist * SIN16_(shake * NU_HALF_TURN);
            break;
        }
        for (i = 0; i < SUPERKITPIECES; i++) {
            if (i >= SUPERKITPIECES || i >= count) {
                return;
            }
            matrix = WORLD->superkit.parts[i].mtx;

            if (i >= currentsuperkit) {
                NuMtxScale(&matrix, &new_scale);
                rest = v000;
                slide = i == currentsuperkit ? slideseek : 1.0f;
                slide = COS16_(slide * NU_QUARTER_TURN + NU_THREE_QUARTERS);
                switch (WORLD->superkit.parts[i].side) {
                case KITSIDE_NEG_X:
                    matrix._30 -= (WORLD->superkit.parts[i].number * 0.025f + 0.25f) * slide;
                    break;
                case KITSIDE_POS_X:
                    matrix._30 += (WORLD->superkit.parts[i].number * 0.025f + 0.25f) * slide;
                    break;
                case KITSIDE_NEG_Y:
                    matrix._31 -= (WORLD->superkit.parts[i].number * 0.025f + 0.25f) * slide;
                    break;
                case KITSIDE_POS_Y:
                    matrix._31 += (WORLD->superkit.parts[i].number * 0.025f + 0.25f) * slide;
                    break;
                case KITSIDE_NEG_Z:
                    matrix._32 += (WORLD->superkit.parts[i].number * 0.025f + 0.25f) * slide;
                    break;
                case KITSIDE_POS_Z:
                    matrix._32 -= (WORLD->superkit.parts[i].number * 0.025f + 0.25f) * slide;
                    break;
                }
            } else {
                NuMtxScale(&matrix, &scale);
            }
            if (i <= currentsuperkit) {
                matrix._30 += offset.x;
                matrix._31 += offset.y;
                matrix._32 += offset.z;
            }

            NuMtxRotateY(&matrix, (NuFmod_(GameTimer.time, 2.0f) / 2.0f) * NU_TURN);
            NuMtxRotateZ(&matrix, SIN16_((NuFmod_(GameTimer.time, 2.24f) / 2.24f) * NU_TURN) * 2730.0f);
            NuMtxRotateX(&matrix, SIN16_((NuFmod_(GameTimer.time, 1.87f) / 1.87f) * NU_TURN) * 2730.0f - 5461.0f);
            matrix._30 += x * PANEL3DMULX;
            matrix._31 += y * PANEL3DMULY;
            matrix._32 += z;
            DrawPanel3DObjectMtxNoAlpha(&WORLD->superkit.parts[i].obj, &matrix);
        }
    }
}

extern KITPART_s KitPart[MAX_KITPARTS] asm("lbl_802E0C94");
extern int currentminikit asm("lbl_8040B1E8");

void DrawStatusMiniKit(float x, float y, float z, float size, float new_size, int count, STATUSPACKET_s *packet,
    float shake) {
    NUMTX matrix;
    NUVEC scale;
    NUVEC new_scale;
    NUVEC rest;
    NUVEC offset;
    float slide;
    int i;

    if (WORLD->minikit.scene) {
        scale.x = scale.y = scale.z = size;
        new_scale.x = new_scale.y = new_scale.z = new_size;

        offset = v000;
        switch (WORLD->minikit.parts[currentminikit].side) {
        case KITSIDE_NEG_X:
            offset.x += jibberdist * SIN16_(shake * NU_HALF_TURN);
            break;
        case KITSIDE_POS_X:
            offset.x -= jibberdist * SIN16_(shake * NU_HALF_TURN);
            break;
        case KITSIDE_NEG_Y:
            offset.y += jibberdist * SIN16_(shake * NU_HALF_TURN);
            break;
        case KITSIDE_POS_Y:
            offset.y -= jibberdist * SIN16_(shake * NU_HALF_TURN);
            break;
        case KITSIDE_NEG_Z:
            offset.z -= jibberdist * SIN16_(shake * NU_HALF_TURN);
            break;
        case KITSIDE_POS_Z:
            offset.z += jibberdist * SIN16_(shake * NU_HALF_TURN);
            break;
        }
        for (i = 0; i < packet->minikits; i++) {
            if (i >= WORLD->minikit.nparts || i >= count) {
                return;
            }
            matrix = WORLD->minikit.parts[i].mtx;

            if (i >= currentminikit) {
                NuMtxScale(&matrix, &new_scale);
                rest = v000;
                slide = i == currentminikit ? slideseek : 1.0f;
                slide = COS16_(slide * NU_QUARTER_TURN + NU_THREE_QUARTERS);
                switch (WORLD->minikit.parts[i].side) {
                case KITSIDE_NEG_X:
                    matrix._30 -= (WORLD->minikit.parts[i].number * 0.025f + 0.25f) * slide;
                    break;
                case KITSIDE_POS_X:
                    matrix._30 += (WORLD->minikit.parts[i].number * 0.025f + 0.25f) * slide;
                    break;
                case KITSIDE_NEG_Y:
                    matrix._31 -= (WORLD->minikit.parts[i].number * 0.025f + 0.25f) * slide;
                    break;
                case KITSIDE_POS_Y:
                    matrix._31 += (WORLD->minikit.parts[i].number * 0.025f + 0.25f) * slide;
                    break;
                case KITSIDE_NEG_Z:
                    matrix._32 += (WORLD->minikit.parts[i].number * 0.025f + 0.25f) * slide;
                    break;
                case KITSIDE_POS_Z:
                    matrix._32 -= (WORLD->minikit.parts[i].number * 0.025f + 0.25f) * slide;
                    break;
                }
            } else {
                NuMtxScale(&matrix, &scale);
            }
            if (i <= currentminikit) {
                matrix._30 += offset.x;
                matrix._31 += offset.y;
                matrix._32 += offset.z;
            }

            NuMtxRotateY(&matrix, (NuFmod_(GameTimer.time, 2.0f) / 2.0f) * NU_TURN);
            NuMtxRotateZ(&matrix, SIN16_((NuFmod_(GameTimer.time, 2.24f) / 2.24f) * NU_TURN) * 2730.0f);
            NuMtxRotateX(&matrix, SIN16_((NuFmod_(GameTimer.time, 1.87f) / 1.87f) * NU_TURN) * 2730.0f - 5461.0f);
            matrix._30 += x * PANEL3DMULX;
            matrix._31 += y * PANEL3DMULY;
            matrix._32 += z;

            if (i < MAX_KITPARTS) {
                KitPart[i].mtx = matrix;
                KitPart[i].special = &WORLD->minikit.parts[i].obj;
                KitPart[i].active = 1;
            }
            DrawPanel3DObjectMtxNoAlpha(&WORLD->minikit.parts[i].obj, &matrix);
        }
    }
}

#define RANDOM_BELOW_(count) (qrand_() / (0xFFFF / (count) + 1))

extern void SetPanelLights(void);
extern int AddGameDebris_(APIDEBRISSYS *all, int index, NUVEC *position) asm("AddGameDebris");
extern float COINMSGTIME asm("lbl_80409A0C");
extern float COINTOTAL_COINSIZE asm("lbl_80409504");
extern GAMEMESSAGE_s *AddGameMessage_(char *text, NUVEC *place, float size, NUVEC *goal, float goal_size,
    unsigned char red, unsigned char green, unsigned char blue, unsigned short flags, float time) asm("AddGameMessage");
extern int gamemsg_i_player asm("lbl_80409490");
extern float cointotal_x[] asm("lbl_80409518");
extern int qrand_(void) asm("qrand");
extern float gamemsg_delay asm("lbl_8040B1D4");
extern int gamemsg_score asm("lbl_80409494");
extern int gamemsg_i_obj asm("lbl_8040948C");
extern PART_s *AddPart2(ADDPART_s *how);
extern float FRAMETIME asm("lbl_80408E9C");
extern RTLIDATA KitPartRTL asm("lbl_803FFBE0");
extern ADDPART_s Default_ADDPART asm("lbl_801BB478");
extern void NuVecRotateZ(NUVEC *out, NUVEC *v, NUANG angle);
extern NUVEC panelamb asm("lbl_801E1768");
extern NUVEC paneldir[3] asm("lbl_801E1744");
extern NUVEC panelcol[3] asm("lbl_801E1720");
extern float STATSPOSY asm("lbl_804094D0");
extern PICKUPTYPE pickuptable[] asm("lbl_801E15E8");
extern STATUSPACKET_s StatusPacket asm("lbl_801DCF5C");

static inline void NewStatusRumbleBuzz_(int player, float rumble, float buzz, int frames) {
    PADSHAKE *p = StatusPacket.rumbles;
    int i;

    for (i = 0; i < 2; i++, p++) {
        if (StatusPacket.is_player[i] && (player == -1 || i == player)) {
            if (rumble > 0.0f && (p->rumble_time <= 0.0f ||
                rumble > p->power * (p->rumble_time / p->rumble_length))) {
                p->power = rumble;
                p->rumble_time = p->rumble_length = rumble;
            }
            if (buzz > p->buzz_time) {
                p->buzz_time = buzz;
            }
            if (frames > 0) {
                frames++;
                if (frames > p->buzz_frames) {
                    p->buzz_frames = frames;
                }
            }
        }
    }
}

void AddStatusMiniKitParts(void) {
    ADDPART_s object;
    NUVEC speed;
    NUVEC goal;
    GAMEMESSAGE_s *message;
    float time;
    int i;
    int j;
    PICKUPTYPE *kind = &pickuptable[PICKUP_BLUE_COIN];

    time = 0.0f;
    goal.x = 0.0f;
    goal.y = STATSPOSY;
    goal.z = 1.0f;
    KitPartRTL.colours[0] = panelcol[0];
    KitPartRTL.dirs[0] = paneldir[0];
    KitPartRTL.colours[1] = panelcol[1];
    KitPartRTL.dirs[1] = paneldir[1];
    KitPartRTL.colours[2] = panelcol[2];
    KitPartRTL.dirs[2] = paneldir[2];
    KitPartRTL.ambient = panelamb;
    for (i = 0; i < MAX_KITPARTS; i++) {
        if (KitPart[i].active) {

            speed.x = speed.z = 0.0f;
            speed.y = ((((float)qrand_()) * (1.0f / 65535.0f)) * 0.25f) + 0.25f;
            NuVecRotateZ(&speed, &speed, qrand_());
            object = Default_ADDPART;
            object.mtx = &KitPart[i].mtx;
            object.velocity = &speed;
            object.lights = &KitPartRTL;
            object.gravity = 0.0f;
            object.gobj = 0;
            object.special = KitPart[i].special;
            object.flags = PART_ROTATE_RANDOMLY | PART_IGNORE_TERRAIN;
            object.time = FRAMETIME;
            AddPart2(&object);

            for (j = 0; j < 5; j++) {
                gamemsg_i_obj = kind->i_obj;
                gamemsg_score = kind->value;
                gamemsg_delay = time;
                gamemsg_i_player = RANDOM_BELOW_(2);
                goal.x = cointotal_x[gamemsg_i_player];
                message = AddGameMessage_(0, (NUVEC *)KitPart[i].mtx.m[3], 0.75f, &goal, COINTOTAL_COINSIZE, 0, 0, 0,
                    GAMEMSG_IN_LEVEL
                    | GAMEMSG_LEVEL_SIZE | GAMEMSG_TO_GOAL | GAMEMSG_TO_GOAL_SIZE | GAMEMSG_EASE_IN | GAMEMSG_KEEP, COINMSGTIME);
                if (message) {
                    message->id = GAMEMSGID_COINS;
                }
                if (time == 0.0f) {
                    NewStatusRumbleBuzz_(-1, 0.0f, 0.0f, 1);
                    AddGameDebris_(WORLD->debris, GAMEDEB_BLUETRAIL, (NUVEC *)KitPart[i].mtx.m[3]);
                }
                time += 0.1f;
            }
        }
    }
    SetPanelLights();
}

void FinishStatusPacket(s32 arg0) {
    struct Fn800DF1ACData *d = &lbl_801DCF5C;

    RememberPlayerIDs(1, d->xC, d->xE);
    if (d->x5 == 0x14) {
        if (d->x2 != 0) {
            lbl_804093B0 = 0x7B;
        } else {
            lbl_804093B0 = 0x7D;
            lbl_80408F18 = 1;
            lbl_80408F1C = 1;
        }
    } else {
        lbl_804093B0 = 0x7B;
        if (arg0 == 0 && d->x6 != -1) {
            lbl_804093B0 = *lbl_801DC074[d->x6].x0;
            if (lbl_801DC074[d->x6].flags & 4) {
                lbl_80408F2C = 1;
            } else {
                lbl_804093FC = 1;
            }
        }
    }
    fn_80044FD4();
}

extern void DrawHint(void);
extern void SmartTextEx(char *text, f32 x, f32 y, f32 scale, f32 r, f32 g, f32 b, s32 a7, u8 u8_0, u8 u8_1, u8 u8_2, f32 f6, s32 i8, void *p, s32 i10, s32 i11);
extern f32 lbl_80409650;
extern f32 lbl_80409648;
extern f32 lbl_8040964C;
extern Fn801034C4Entry *lbl_80409570;
extern f32 lbl_80409578;
extern s32 lbl_8040A6D8;

struct fn_800DCFC4_cfg_s {
    u8 pad0[2];
    u8 f2;
    u8 pad3;
    u8 f4;
    s8 f5;
    u8 pad6[0x62];
    u8 f68;
};

void Status_DrawPromptMenu(struct fn_800DCFC4_cfg_s *cfg, s32 sel, f32 alpha)
{
    s32 ids[2];
    s32 count;
    s32 i;
    f32 spacing;
    f32 y;

    ids[1] = -1;
    if (cfg->f2 != 0) {
        ids[0] = 0x37;
    } else {
        ids[0] = 0x39;
        if (cfg->f4 != 0) {
            ids[1] = 0x37;
        }
    }

    spacing = lbl_80409650;
    if (ids[1] == -1) {
        y = lbl_80409648;
        count = 1;
    } else {
        if (cfg->f68 != 0 && cfg->f5 == 0) {
            Fn801034C4Entry *entry = FindHint(0x2AA);
            if (entry != NULL) {
                lbl_80409570 = entry;
                lbl_80409578 = alpha;
                DrawHint();
                lbl_80409570 = NULL;
                lbl_80409578 = 0.0f;
            }
            y = lbl_8040964C;
        } else {
            y = lbl_80409648;
        }
        count = 2;
        y -= spacing * 0.5f;
    }

    for (i = 0; i < count; i++) {
        u8 r, g, b;
        if (sel != 0 && lbl_8040A6D8 == i) {
            if (lbl_8040AF10 != 0) {
                r = lbl_80408A8B;
                g = lbl_80408A8C;
                b = lbl_80408A8D;
            } else {
                r = lbl_80408A8E;
                g = lbl_80408A8F;
                b = lbl_80408A90;
            }
        } else {
            r = lbl_80408A88;
            g = lbl_80408A89;
            b = lbl_80408A8A;
        }
        SmartTextEx(((char **)&lbl_803DED88)[ids[i]], 0.0f, y, 1.0f, 0.7f, 0.7f, 0.7f, 0, r, g, b, 1.7f, 1, NULL, 0, (s32)(alpha * 128.0f));
        y += spacing;
    }
}

/* Retail .rodata 0x801A5780..0x801A5824 (stripped/unmatched pool). */
static const u32 unk_801A5780[41] = {
    0x25690000, 0x3F000000,
    0x2569202F, 0x20256900, 0x25692525, 0, 0x31303025, 0, 0x506F6458, 0x5F507572,
    0x70437279, 0x73486974, 0, 0x4570315F, 0x355F5761, 0x6C6C4C69, 0x6768744F, 0x6E000000,
    0x24000000, 0x25692F25, 0x69000000, 0xBDCCCCCD, 0x3F000000, 0xBF400000, 0, 0x3F800000,
    0x47000000, 0x46800000, 0x43000000, 0x3EAA7EFA, 0x3E800000, 0x47400000, 0x42800000, 0x3ECCCCCD,
    0x40000000, 0x3FD9999A, 0x40600000, 0x40900000, 0x3EDD2F1B, 0x47800000, 0x3C23D70A,
};

void NewStatusRumbleBuzz(s32 arg0, f32 arg1, f32 arg2, s32 arg3) {
    s32 i;
    struct Fn800DF1ACEntry *e;
    e = lbl_801DCF5C_e->e;
    for (i = 0; i < 2; i++, e++) {
        if (lbl_801DCF5C_e->flags[i] != 0 && (arg0 == -1 || i == arg0)) {
            if (arg1 > 0.0f && (e->f4 <= 0.0f || arg1 > e->f0 * (e->f4 / e->f8))) {
                e->f0 = arg1;
                e->f8 = arg1;
                e->f4 = arg1;
            }
            if (arg2 > e->fC) {
                e->fC = arg2;
            }
            if (arg3 > 0) {
                arg3++;
                if (arg3 > e->b10) {
                    e->b10 = arg3;
                }
            }
        }
    }
}

s32 fn_800DF25C(struct Fn800DF25CArg *arg0) {
    f32 lim;
    if (arg0->f44 > arg0->f48) {
        arg0->f44 = 0.0f;
        lbl_8040B1E8++;
        lbl_8040B1F8 = 1.0f;
        return 1;
    }
    lim = arg0->f48 - lbl_804095A8;
    if (arg0->f44 > lim - lbl_804095AC && arg0->f44 <= lim) {
        lbl_8040B1F8 = (arg0->f48 - arg0->f44 - lbl_804095A8) / lbl_804095AC;
    }
    return 0;
}

s32 fn_800DF2D4(struct Fn800DF25CArg *arg0) {
    f32 lim;
    if (lbl_8040B1F0 == gSuperkitTotal[0]) {
        return 1;
    }
    if (arg0->f44 > arg0->f48) {
        arg0->f44 = 0.0f;
        lbl_8040B1F0++;
        lbl_8040B1F8 = 1.0f;
    } else {
        lim = arg0->f48 - lbl_804095A8;
        if (arg0->f44 > lim - lbl_804095AC && arg0->f44 <= lim) {
            lbl_8040B1F8 = (arg0->f48 - arg0->f44 - lbl_804095A8) / lbl_804095AC;
        }
    }
    return 0;
}

/* .bss: retail range, address order (tools/bss_promote.py) */
static u8 lbl_802E0C94[0x30] __attribute__((section(".bss")));
static u8 lbl_802E0CC4[0x10] __attribute__((section(".bss")));
static u8 lbl_802E0CD4[0x4] __attribute__((section(".bss")));
static u8 lbl_802E0CD8[0x28C] __attribute__((section(".bss")));
