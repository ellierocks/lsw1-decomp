#include "types.h"

#include "lsw/aiscript.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/effects.h"
#include "lsw/game.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/nudlisttypes.h"

/* Pool of asm-only PodRaceSnipersReset, PodRaceSnipersUpdate (retail .rodata 0x801AFC9C..0x801AFCB4). */
/* Retail .rodata 0x801AFC50..0x801AFC9C (stripped/unmatched pool). */
static const u32 unk_801AFC50[19] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100,
};

extern s32 lbl_8040B2BC;

extern s32 lbl_8040B2B8;

extern s32 lbl_8040A80C;

extern s32 lbl_8040B2CC;

s32 DrawTopShelf(s32);
extern s32 gShopCurrentCategory;
extern s32 lbl_80409B98;
s32 DrawSubItems();
void fn_800203A4(void* font, f32 value);
void fn_8002043C(f32, f32, f32, f32, f32, f32, f32, void*, u16*, u32, s32);
void fn_8007BD64(u8* text, u16* glyphs);
void SetQFont2D(void);
extern u8* lbl_803DEE58[];
extern void* lbl_80408C7C;
extern f32 lbl_80409C60;
extern f32 lbl_80409C64;
extern f32 lbl_80409C68;
extern f32 lbl_80409C6C;
extern s32 lbl_8040B100;
s32 PodRaceUpdate();
void UpdatePodRaceMines(void);
void PodRaceMineGenerator(void);
void UpdatePacemakerDisplay(void);
extern s32 lbl_804093B8;
extern s32 lbl_8040B108;
s32 ResetSpaceLevel(void *);
extern void *lbl_80409410;
void InitPodRaceMines(void);
void PodKeyReset(void);
s32 FlightSpline_Init(s32, s32);
extern void *lbl_80409410;
extern s32 lbl_80409C94;
s32 ProcessSpaceLevel(s32);
s32 SetHint(s32, s32);
s32 ProcessCurrentSpeed(void *, s32 *);
extern f32 lbl_801AF6FC[];
extern s32 lbl_801E184C[];
extern u8 lbl_803E0411[];
extern f32 lbl_803E8420[];
extern s32 lbl_804093D0;
extern void *lbl_80409410;
extern u8 lbl_8040B060[];
s32 NuSpecialExists(void *);
s32 NuSpecialSetVisibility(void *, s32);
typedef struct { s32 a, b, c; } PodSnd12;
extern PodSnd12 lbl_80407154[];
s32 PodRaceUpdate();
s32 PodRaceSnipersUpdate();
void UpdatePacemakerDisplay(void);
extern PodSnd12 lbl_803EAD24[];
void InitPodRaceMines(void);
extern s32 lbl_80409CFC;
extern s32 lbl_8040A820;
extern s32 lbl_8040A824;
s32 NuSpecialDrawAt(s32 *, s32);
s32 NuSpecialGetDrawMtx(void *);
extern s32 lbl_80407184[];
extern PodSnd12 lbl_80407190[];
f32 AIParamToFloat(s32, s32);
s32 NuStrIStr(s32, s32 *);
f32 AIParamToFloat(s32, s32);
s32 NuStrIStr(s32, s32 *);
extern f32 lbl_80409D00;
extern f32 lbl_80409D04;
extern f32 lbl_80409D08;
extern f32 lbl_80409D0C;
extern f32 lbl_80409D14;
s32 FindForceObject(void *, s32 *, s32);
s32 FindObstacle(void *, s32);
s32 NuSpecialFind(s32, void *, s32 *, s32);
s32 qrand();
extern s32 lbl_801AFC08[];
extern s32 lbl_801AFC14[];
extern s32 *lbl_801E1924[];
extern s32 lbl_801E193C[];
extern s32 *lbl_801E1948[];
extern s32 *lbl_801E1954[];
extern s32 lbl_80407100[];
extern PodSnd12 lbl_8040710C[];
extern s32 lbl_80407178[];
extern s8 lbl_80409C8C;
extern s32 lbl_8040B2AC;
extern s32 lbl_8040B2B0;
extern s32 lbl_8040B2B4;
s32 PodRaceUpdate();
s32 NuSpecialGetDrawMtx(void *);
s32 NuSpecialClipTestExtents(void *, s32);
void NewCutScene(s32);
void UpdatePacemakerDisplay(void);
extern f32 NuRndrHackWaterLevel[];
extern f32 lbl_803E01C4[];
extern u8 lbl_803E03C1[];
extern f32 lbl_80408E9C;
extern void *lbl_80409CF8;
extern f32 lbl_80409D10;
void DrawPlayerIconPrompts(u8, s32, f32, s32, s32, u8, s32, f32, s32, s32);
s32 IsShopItemBuyable();
extern s32 CodeMenu[];
extern s32 ItemMenu[];
extern s32 SubItemMenu[];
extern s32 gShopUpdateCallback;
extern f32 lbl_801AF9A8[];
extern f32 lbl_801AF9AC[];
extern u8 lbl_8040B0DC;
extern u8 lbl_8040B0DD;
extern s32 lbl_80409AF8;
extern s32 lbl_801E1830[];
void SetPreSeekStartPoint(f32);
s32 DrawSpaceLevel(s32);
s32 DrawCameraPoints(s32, s32, s32, s32, s32);
extern s32 lbl_80409AE0;
extern s32 lbl_8040B27C;
void AddGameDebris(s32, s32, s32);
void fn_80074D14(s32, s32, s32);
extern u8 lbl_804072F4[];
extern s32 lbl_80409C90;
s32 PodRaceSnipersReset();
extern s32 lbl_80409C98;
extern s32 lbl_8040A810;
extern s32 lbl_8040B068;
int sprintf(void *, void *, ...);
extern s32 lbl_803E04F0[];
extern u8 lbl_803EACDE[];
extern s32 lbl_804091F8;
s32 FindCutSceneInst(void *, s32);
s32 fn_8003AD00(void);
f32 NuFmod(f32, f32);
void Text3DEx(void *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8, u8);
void DrawPanel3DObject(f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, void *, s32);
extern f32 lbl_8040953C;
extern f32 lbl_80409CE8;
extern f32 lbl_80409CEC;
extern f32 lbl_80409CF0;
extern f32 lbl_8040A814;
extern f32 lbl_8040A818;
extern f32 lbl_8040A81C;
extern void *lbl_8040A7E8;
extern void *lbl_8040B0A4;
typedef struct { s32 a, b, c; } PodV12;
typedef struct PodracePlayerTiming {
    u8 opaque[0x62c];
    f32 value62c;
} PodracePlayerTiming;
extern PodracePlayerTiming *gPlayer1Pointer[];
void SmartTextEx(char *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8, f32, s32, void *, s32, s32);
extern char str_Format_StringExclaim[];
extern char *gShopUnlockedCodeItem;
extern f32 lbl_80409BF4;
extern f32 lbl_80409BF8;
extern f32 lbl_80409C30;
extern f32 lbl_80409C34;
extern u8 lbl_80409C38;
typedef struct PodraceSpaceEntry {
    u8 opaque0[0x400];
    u32 word400;
    f32 value404;
    f32 value408;
    u8 opaque40c[0x108];
    u32 word514;
    u32 word518;
    u8 opaque51c[0x14];
} PodraceSpaceEntry;
typedef struct PodraceSpaceEntries {
    u8 opaque[0x34d0];
    PodraceSpaceEntry entries[256];
} PodraceSpaceEntries;
typedef struct PodraceSpaceScene {
    u8 opaque0[0x198];
    s32 level;
    u8 opaque19c[0x17e8];
    PodraceSpaceEntries *space;
} PodraceSpaceScene;
typedef struct ShopItem {
    char name[0x40];
    char modelName[0x30];
    u16 id;
    u8 type;
    u8 unlocked;
    s32 price;
    u8 opaque[0x18];
} ShopItem;
typedef struct ShopSaveView {
    u8 opaque0[0x1d0];
    u16 extraUnlocked;
    u8 opaque1d2[0x2e];
    u32 extraPurchased;
    s32 studs;
} ShopSaveView;
extern ShopSaveView lbl_803E0298;
extern u64 lbl_803E0458[];
extern u64 lbl_803E0460[];
extern s32 gShopExtraItemCount;
extern f32 lbl_80409BA4;
extern f32 lbl_8040A7D8;
extern char str_Shop_BuyCheat[];
extern u8 lbl_80401834[];
extern void fn_8006DCD4(char *, void *);
typedef struct { s32 id; f32 val; } ShopPair;
typedef struct { char pad[0x63734]; s32 count; ShopPair pairs[256]; } ShopData;
typedef struct { char pad[0x1984]; ShopData *shop; } ShopRoot;
#define SHOP() (((ShopRoot *)lbl_80409410)->shop)
#define ID (*(s32 *)(*(char **)((char *)arg0 + 0xD4) + 0x524))
#define VAL (*(f32 *)((char *)arg0 + 0xF8))
typedef struct { s32 w[3]; } ShopIcon;
extern ShopIcon atoz0to9icon[];
extern char str_Format_ShopChar[];
typedef struct { s32 x, y, z; } BoltVec;
typedef struct { char pad0[0xE0]; char obj[5][0x130]; } BoltRow;
extern s32 CollideBoltStarFighter(void *, void *, void *, void *);
typedef struct { s16 count; s16 stride; s32 pad4; char *data; } ShopSpline;
extern ShopSpline *NuSplineFind(void *, void *);
extern s32 lbl_801AF754[];
extern s32 lbl_801AF760[];
extern s32 lbl_801AF770[];
extern PodV12 lbl_80401810[];
extern PodV12 lbl_80401864[];
extern PodV12 lbl_80401894[];
extern ShopSpline *lbl_8040A7EC;
extern ShopSpline *lbl_8040A7F0;
extern s32 gShopBackPending;
extern s32 gShopDrawCallbackDepth;
extern s32 gShopDrawCallbackStack[];
extern f32 gShopMenuTransitionTimer;
extern s32 gShopPreviousSelection;
extern s32 gShopUpdateCallbackDepth;
extern s32 gShopUpdateCallbackStack[];
extern f32 lbl_80409BE4;
extern f32 lbl_80409BE8;
extern f32 lbl_80409BFC;
extern f32 lbl_8040A7DC;
extern f32 lbl_8040A7E0;
extern f32 lbl_8040B0D4;
extern s32 DrawItemMenu2D();
void *CollectIDUnlocked(s32);
s32 fn_800AAE44(s32);
extern s32 gTotalStudsBalance[];
typedef struct ShopExtraDef { u16 nameIdx; u8 pad2[6]; s32 price; char *model; } ShopExtraDef;
typedef struct ShopSpecial { s32 w[3]; } ShopSpecial;
typedef struct ShopExtraItem {
    char name[0x40];
    char modelName[0x30];
    u16 id;
    u8 type;
    u8 unlocked;
    s32 price;
    ShopSpecial special;
    u8 pad[0x0c];
} ShopExtraItem;
extern ShopExtraItem ExtraItems[];
extern ShopExtraItem GameMenu[];
extern ShopExtraDef lbl_801D5994[];
extern char *lbl_803DED88[];
extern ShopSpecial lbl_804021DC[];
extern s32 NuStrCpy(char *, char *);
extern void NuStrCat(char *, const char *);
typedef struct SplineKnots { u8 pad[0x400]; s32 n; u8 pad2[0xc]; f32 len; f32 knots[1]; } SplineKnots;
s32 CalcSplinePoint(void *, f32);
s32 TickTockSfx();
extern f32 NuRndrHackWaterLevel[];
extern f32 lbl_80408E9C;
extern f32 lbl_80408F00;
extern s32 lbl_8040912C;
extern void *lbl_80409410;
extern s32 lbl_8040A810;
extern f32 lbl_8040A814;
extern f32 lbl_8040A818;
extern f32 lbl_8040A81C;
extern s32 lbl_8040AFA8;
extern s32 lbl_8040AFAC;
s32 fn_8002A4B0(s32 *, s32 *, s8 *);
extern s32 lbl_80408F8C;
extern s32 lbl_80408FE0;
extern s32 lbl_80409C70;
extern s8 str_Extension_Gsc2[];
extern s8 str_Path_Legal[];
extern s8 str_Path_LegalCubeDanish[];
extern s8 str_Path_LegalCubeDutch[];
extern s8 str_Path_LegalCubeEnglish[];
extern s8 str_Path_LegalCubeFrench[];
extern s8 str_Path_LegalCubeItalian[];
extern s8 str_Path_LegalCubeJap[];
extern s8 str_Path_LegalCubeSpanish[];
extern s8 str_Path_LegalCubeUS[];
extern s8 str_Path_StuffDir[];
typedef struct { s32 w[16]; } PodStruct40;
typedef struct PodStartState {
    u8 pad[0xB000];
    f32 fB000, fB004, fB008, fB00C, fB010, fB014;
    s32 iB018, iB01C;
} PodStartState;
#define ST ((PodStartState *) lbl_80409C94)
s32 KillPlayer(void *, s32, s32, void *);
s32 LoseCoins(void *, s32);
int ProcessRacePod(PODRACER *pod);

extern void *gPlayerPointers[];
extern f32 lbl_80408F00;
extern s32 lbl_80409004;
extern f32 lbl_8040AFE8;
typedef struct PodSpecEnt {
    s32 active;
    f32 pos[4];
    f32 scale;
    u16 rotY;
    u16 rotX;
} PodSpecEnt;
void NuMtxTranslate(void *, void *);
void fn_8000DCE0(void *, void *);
void fn_8000E318(void *, s32);
void fn_8000E498(void *, s32);
extern s32 lbl_8040B2DC;
s32 AISysFindArea(s32, void *);
s16 FindGameDebris(s32, s32 *);
s32 PARTLookupType(s32 *);
f32 NuSpecialGetOriginRadius(void *);
typedef struct PodMineData {
    u8 special[0xC];
    PodSpecEnt ents[0x40];
    f32 unk70C;
    f32 unk710;
    s32 mines[10];
    s16 mineCount;
    s16 debris;
    s32 part;
    f32 unk744;
} PodMineData;
#define MINE ((PodMineData *)lbl_804072F4)
void *AddGameMessage(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
f32 NuSinApprox(s32);
extern f32 lbl_803E04B0[];
extern s32 lbl_80408F20;
extern s32 lbl_8040948C;
extern f32 lbl_80409CF4;
extern f32 lbl_8040AFA4;
void NuVecAdd(void *, void *, void *);
void NuVecRotateY(void *, void *, s32);
extern f32 fn_8000C038(void);
s32 CreatePodRaceMine(f32 *);
extern char MenuHeader[];
#define MENUF(o) (*(f32 *)(mh + (o)))
#define P2F4F(o) (*(f32 *)(pp + (o)))
extern f32 lbl_801E1960[];
extern f32 lbl_80409CB0;
extern f32 lbl_80409CB4;
extern f32 lbl_80409CB8;
extern s32 lbl_8040B108;
s32 CloseDoorObstacle(s32, s32);
s32 ProcessForceObject(s32);
s32 LockDoor(s32, s32);
s32 UpdatePaintAnim();
extern s8 lbl_801AFC2C[];
extern s8 lbl_801AFC3C[];
extern f32 lbl_801AFC4C[];
extern s32 lbl_804093AC;
extern f32 lbl_80409C88;
extern s32 lbl_8040A800;
extern s32 lbl_8040A804;
extern s32 lbl_8040A808;
extern s32 lbl_8040B2C0;
extern s32 lbl_8040B2C4;
extern s32 lbl_8040B2D0;
extern s32 lbl_8040B2D4;
#define PAIRID(a, b, r) \
    if (((a) == 0 && (b) == 1) || ((a) == 1 && (b) == 0)) { r = 3; } \
    else if (((a) == 2 && (b) == 1) || ((a) == 1 && (b) == 2)) { r = 4; } \
    else if (((a) == 0 && (b) == 2) || ((a) == 2 && (b) == 0)) { r = 5; } \
    else { r = -1; }
static inline s32 PodPairId(s32 a, s32 b) {
    if ((a == 0 && b == 1) || (a == 1 && b == 0)) {
        return 3;
    } else if ((a == 2 && b == 1) || (a == 1 && b == 2)) {
        return 4;
    } else if ((a == 0 && b == 2) || (a == 2 && b == 0)) {
        return 5;
    }
    return -1;
}
/* Forward declarations for retail .text order */
s32 ShipDropCoins(void *arg0);
void CalcSplinePointFromDist(SplineKnots *s, f32 t);
void SpaceAudioPoint(void);
void SpaceResetAudioPoint(void);
void fn_80146D34(void);
void ChrisDogFightAInit(void);
void ChrisDogFightAUpdate(void);
void ChrisDogFightADraw(void);
void ChrisDogFightAReset(void);
void fn_80146F1C(void);
s32 ChrisExtraBoltCollision(void *arg0, void *arg1);
void ChrisUnallocLevelStuff(void *arg0);
void DrawBlowUps(void);
void LoadShelfSplines(void);
void InitExtraList(void);
void Shop_InitCodeChars(void);
s32 BuyShopItem(ShopItem *items, s32 index, s32 charge);
s32 SelectShopItem(ShopItem *items, s32 index);
s32 UpdateShop(void);
void DrawCodeMenu(void);
void DrawShop3D(void);
void DrawShopPanel(void);
void DrawShopPrompts(void);
void GetShopCamLookPos(PodV12 *out);
void DrawSubItemMenu3D(void);
void fn_8014BEB0(u32 alpha);
void fn_8014BFEC(s32 *arg0, void *arg1, void *arg2);
void InitPaintPuzzle(void *arg0);
void UpdatePaintPuzzle(void);
void fn_8014CF8C(void);
void DrawPaintPuzzle(void);
void TurnOnPaintPanel(u32 arg0);
void PodRacePanel(void);
void UpdatePodRaceLapDisplay(void);
void PodRaceAReset(void);
s32 Action_MushroomCollapse(s32 pad0, s32 pad1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 PodRaceBReset(void);
void PodRaceBUpdate(void);
void PodRaceCInit(void);
void PodRaceAInit(void);
void PodRaceAUpdate(void);
void fn_8014FDC8(void);
void PodRaceAAlwaysUpdate(void);
void PodRaceBInit(void);
void PodRaceCReset(void);
void PodRaceCUpdate(void);
s32 PodSeekMushCutSound(void);
s32 PodSeekSubCutSound(void);
s32 PodSeekTuskanCutSound(void);
void Mine_Kill(s32 arg0);
s32 Action_SetLapTime(s32 pad0, s32 pad1, s32 arg2, s32 *arg3, s32 arg4, s32 arg5);
extern void *lbl_80409430;
extern f32 lbl_80408E9C;
extern f32 lbl_80409CBC;
extern f32 lbl_80409CC0;
extern s32 lbl_8040B2DC;
extern void *lbl_80409410;
extern f32 gCameraState[];
extern void NuVecSub(void *, void *, void *);
extern void PodLoseSpeed(void *, s32, s32);
struct pod_vec_s { f32 x, y, z; };
struct pod_menu_s {
    u8 pad0[0xD0];
    struct pod_vec_s fwd;
};
struct pod_mine_full_s {
    u8 pad0[0xC];
    PodSpecEnt ents[0x40];
    f32 unk70C;
    f32 unk710;
    s32 mines[10];
    s16 mineCount;
    s16 debris;
    s32 part;
    f32 unk744;
};
struct pod_char_s {
    u8 pad0[0x90];
    struct pod_vec_s pos;
    u8 pad9C[0x150];
    f32 radius;
    u8 pad1F0[0x1C];
    u32 flags;
    u8 pad210[0x74];
    s8 b284;
    u8 pad285[0xA];
    u8 b28F;
    u8 pad290[0x1098 - 0x290];
};
extern void NuVecInvMtxRotate(void *, void *, void *);
extern void NuVecRotateZ(void *, void *, s32);
extern void NuVecRotateX(void *, void *, s32);
extern s32 fn_8000ABDC(f32, f32);
extern void fn_8000E608(void *, s32);
struct pod_vec4_s {
    struct pod_vec_s xyz;
    f32 w;
};
struct pod_bank_s {
    u8 transform[0x5C];
    f32 field5C;
    u8 pad60[0x10];
    s32 pitch;
    s32 yaw;
};

extern s32 (*gShopDrawAltCallback)();

extern s32 (*gShopDrawCallback)();

s32 (*NuErrorProlog(s32 *, s32))();

extern void *memset();

s32 (*NuErrorProlog(s32 *, s32))();

extern void *memset();

/* Pool of asm-only PodRaceSnipersReset, PodRaceSnipersUpdate (retail .rodata 0x801AFC9C..0x801AFCB4). */

struct sniper_s {
    struct pod_vec_s pos;
    struct pod_vec_s target_pos;
    f32 timer;
    f32 lock_timer;
};

struct sniper_mtx_s {
    f32 m[16];
};

extern s32 lbl_8040B2D8;
extern struct sniper_s lbl_804071B4[];
extern f32 lbl_80409CA8;
extern f32 lbl_80409CA4;
extern f32 lbl_80409CA0;
extern f32 lbl_80409C9C;
extern s32 lbl_80409CAC;
extern f32 lbl_804091B8;
extern f32 lbl_804091BC;
extern u16 lbl_8040B120;
extern u16 lbl_8040B05C;
extern s32 lbl_80409008;
void CalculateInterceptVector(struct pod_vec_s *, struct pod_vec_s *, struct pod_vec_s *, f32, struct pod_vec_s *);
f32 NuVecDist(struct pod_vec_s *, struct pod_vec_s *, struct pod_vec_s *);
void fn_8000DD40(struct sniper_mtx_s *, u16);
void fn_8000E3C0(struct sniper_mtx_s *, u16);
s32 AddBolt(void *, struct pod_vec_s *, struct sniper_mtx_s *, f32, f32, f32, f32, s8, u16);
u32 NuRandInt(void);

s32 PodRaceSnipersReset(void) {
    char name[16];
    ShopSpline *spline;
    s32 i;

    lbl_8040B2D8 = 0;
    if (lbl_8040B108 != 0) {
        sprintf(name, "Sniper%d", lbl_8040B108);
        spline = NuSplineFind(*(void **)((s8 *)lbl_80409410 + 0x1C0), name);
        if (spline != NULL) {
            for (i = 0; i < spline->count && lbl_8040B2D8 < 10; i += 2) {
                lbl_804071B4[lbl_8040B2D8].pos = *(struct pod_vec_s *)(spline->data + i * spline->stride);
                lbl_804071B4[lbl_8040B2D8].target_pos = *(struct pod_vec_s *)(spline->data + (i + 1) * spline->stride);
                lbl_804071B4[lbl_8040B2D8].timer = lbl_80409C9C * 0.5f + fn_8000C038() * lbl_80409C9C;
                lbl_804071B4[lbl_8040B2D8].lock_timer = 0.0f;
                lbl_8040B2D8++;
            }
        }
    }
}

s32 PodRaceSnipersUpdate(void) {
    struct pod_vec_s d;
    struct pod_vec_s aim;
    struct sniper_mtx_s mtx;
    struct sniper_s *s = lbl_804071B4;
    s32 i;
    s32 j;
    u8 *pl;

    for (i = 0; i < lbl_8040B2D8; i++, s++) {
        s32 in_range = 0;
        for (j = 0; j < 2; j++) {
            pl = (u8 *)gPlayer1Pointer[j];
            if (pl != NULL && (*(u32 *)(pl + 0x20C) & 0x80080000) == 0x80080000) {
                f32 dsq;
                d.x = *(f32 *)(pl + 0x90) - s->target_pos.x;
                d.z = *(f32 *)(pl + 0x98) - s->target_pos.z;
                dsq = d.x * d.x + d.z * d.z;
                if (dsq < lbl_80409CA8 * lbl_80409CA8) {
                    in_range = 1;
                    if (dsq < lbl_80409CA4 * lbl_80409CA4) {
                        s->lock_timer = lbl_80409CA0;
                    }
                }
            }
        }
        lbl_804071B4[i].timer += lbl_80408E9C;
        if (in_range && lbl_804071B4[i].timer >= lbl_80409C9C) {
            f32 dist;
            lbl_804071B4[i].timer = 0.0f;
            if (s->lock_timer > 0.0f) {
                if (lbl_80409008 != 0) {
                    lbl_80409CAC = (lbl_80409CAC == 0);
                } else {
                    lbl_80409CAC = 0;
                }
                if (lbl_80409CAC != 0) {
                    pl = (u8 *)lbl_80409008;
                } else {
                    pl = (u8 *)lbl_80409004;
                }
                CalculateInterceptVector(&s->pos, (struct pod_vec_s *)(pl + 0x90), (struct pod_vec_s *)(pl + 0x78), lbl_804091B8, &aim);
                NuVecAdd(&aim, &aim, &s->pos);
                s->lock_timer -= lbl_80408E9C;
                if (s->lock_timer < 0.0f) {
                    s->lock_timer = 0.0f;
                }
            } else {
                aim.x = 0.0f;
                aim.y = 0.0f;
                aim.z = lbl_80409CA4 * fn_8000C038();
                NuVecRotateY(&aim, &aim, NuRandInt());
                NuVecAdd(&aim, &aim, &lbl_804071B4[i].target_pos);
            }
            dist = NuVecDist(&aim, &lbl_804071B4[i].pos, &d);
            lbl_8040B120 = fn_8000ABDC(d.x, d.z);
            lbl_8040B05C = fn_8000ABDC(-d.y, dist);
            fn_8000DD40(&mtx, lbl_8040B05C);
            fn_8000E3C0(&mtx, lbl_8040B120);
            AddBolt(NULL, &lbl_804071B4[i].pos, &mtx, lbl_804091B8, lbl_804091BC, 0.0f, 0.0f, 6, 0);
        }
    }
}

void InitPodRaceMines(void) {
    s32 *mines;
    s32 i;
    s32 r;
    s32 buf[8];

    memset(MINE, 0, 0x748);
    r = NuSpecialFind(*(s32 *)((s8 *)lbl_80409410 + 0x1C8), MINE, (s32 *)"mine", 1);
    if (r != 0) {
        MINE->unk70C = NuSpecialGetOriginRadius(MINE);
        mines = MINE->mines;
        for (i = 0; i <= 9; i++) {
            sprintf(buf, (s32 *)"nomine_%d", i);
            r = AISysFindArea(*(s32 *)((s8 *)lbl_80409410 + 0x2E8), buf);
            mines[MINE->mineCount] = r;
            if (mines != NULL) {
                MINE->mineCount++;
            }
        }
        MINE->debris = FindGameDebris(*(s32 *)((s8 *)lbl_80409410 + 0x1B8), (s32 *)"MINE_POP");
        MINE->part = PARTLookupType((s32 *)"POD_MINE_PART");
    }
}

extern void *memset();

/* CreatePodRaceMine emits its own .rodata pool (0x801AFCE4..0x801AFCF8). */

f32 fn_8005A470(struct pod_vec_s *, s32, f32, f32);
s32 CheckPosAIArea(void *, struct pod_vec_s *, f32);
f32 NuVecXZDist(struct pod_vec_s *, struct pod_vec_s *, struct pod_vec_s *);
void NuVecScale(struct pod_vec_s *, struct pod_vec_s *, f32);
s32 QuickNewRayCast(struct pod_vec_s *, struct pod_vec_s *, s32, f32, f32);
u32 NuRandInt(void);
extern f32 lbl_80409CC4;
extern u32 lbl_80409CC8;

struct d5a0_state_s {
    u8 pad0[0x70C];
    f32 scale;
    u8 pad710[4];
    void *boxes[10];
    s16 count;
};

struct d5a0_ent_s {
    s32 active;
    struct pod_vec_s pos;
    f32 f10;
    f32 f14;
    u16 f18;
    u16 f1A;
};

s32 CreatePodRaceMine(f32 *arg0) {
    struct pod_vec_s start;
    struct pod_vec_s delta;
    struct pod_vec_s pos;
    f32 ground_y;
    s32 i;
    f32 dist;
    struct d5a0_ent_s *ent;

    ground_y = fn_8005A470((struct pod_vec_s *)arg0, -1, 0.0f, 5.0f);
    if (ground_y == 2000000.0f) {
        ground_y = arg0[1];
    }

    pos.x = arg0[0];
    pos.y = ground_y + lbl_80409CC4 * ((struct d5a0_state_s *)lbl_804072F4)->scale;
    pos.z = arg0[2];

    for (i = 0; i < ((struct d5a0_state_s *)lbl_804072F4)->count; i++) {
        if (CheckPosAIArea(((struct d5a0_state_s *)lbl_804072F4)->boxes[i], &pos, ((struct d5a0_state_s *)lbl_804072F4)->scale * lbl_80409CC0) != 0) {
            return 0;
        }
    }

    dist = NuVecXZDist(&pos, (struct pod_vec_s *)((u8 *)lbl_80409004 + 0x90), &delta);
    if (dist > 0.0f) {
        NuVecScale(&delta, &delta, 1.0f / dist);
        start = *(struct pod_vec_s *)((u8 *)lbl_80409004 + 0x90);
        start.y += 100.0f;
        if (QuickNewRayCast(&start, &delta, 0, 0.0f, MINE->unk70C * lbl_80409CC0 + dist) != 0) {
            return 0;
        }
    }

    ent = (struct d5a0_ent_s *)MINE->ents;
    for (i = 0; i < 0x40; i++, ent++) {
        if (ent->active == 0) {
            ent->active = 1;
            ent->pos = pos;
            ent->f14 = 0.0f;
            if (lbl_80409CC8 != 0) {
                ent->f18 = NuRandInt() % lbl_80409CC8;
            }
            ent->f1A = NuRandInt();
            lbl_8040B2DC++;
            return (s32)ent;
        }
    }
    return 0;
}

void UpdatePodRaceMines(void)
{
    struct pod_vec_s diff;
    struct pod_char_s *chars[0x40];
    struct pod_char_s *ch;
    PodSpecEnt *ent;
    s32 count;
    s32 i, j;

    count = 0;
    ch = (struct pod_char_s *)lbl_80409430;
    for (i = 0; i < 0x40; i++) {
        if (ch != NULL && (ch->flags & 0x80080000) == 0x80080000 && ch != (struct pod_char_s *)lbl_80409C90) {
            chars[count++] = ch;
        }
        ch++;
    }

    ent = ((struct pod_mine_full_s *)lbl_804072F4)->ents;
    for (i = 0; i < 0x40; i++, ent++) {
        if (ent->active != 0) {
            struct pod_menu_s *mh = (struct pod_menu_s *)MenuHeader;
            NuVecSub(&diff, ent->pos, gCameraState);
            if (diff.x * mh->fwd.x + diff.y * mh->fwd.y + diff.z * mh->fwd.z < 0.0f) {
                memset(ent, 0, sizeof(PodSpecEnt));
                lbl_8040B2DC--;
            } else {
                f32 rad;
                ent->pos[3] += lbl_80408E9C;
                ent->scale = (lbl_80409CC0 * ent->pos[3]) / lbl_80409CBC;
                if (ent->scale > lbl_80409CC0) {
                    ent->scale = lbl_80409CC0;
                }
                rad = ((struct pod_mine_full_s *)lbl_804072F4)->unk70C * ent->scale;
                for (j = 0; j < count; j++) {
                    ch = chars[j];
                    if (ch != NULL) {
                        f32 r;
                        diff.x = ch->pos.x - ent->pos[0];
                        diff.z = ch->pos.z - ent->pos[2];
                        r = rad + ch->radius;
                        if (diff.x * diff.x + diff.z * diff.z < r * r) {
                            if (ch->b284 == -1) {
                                KillPlayer(ch, 3, 1, NULL);
                                chars[j] = NULL;
                            } else {
                                if (MINE->debris != -1) {
                                    AddGameDebris(*(s32 *)((u8 *)lbl_80409410 + 0x1B8), MINE->debris, ent->pos);
                                }
                                if (MINE->part != -1) {
                                    fn_80074D14(MINE->part, ent->pos, 1);
                                }
                                PodLoseSpeed(ch, 1, 1);
                                memset(ent, 0, sizeof(PodSpecEnt));
                                lbl_8040B2DC--;
                                if (ch->b28F != 0) {
                                    chars[j] = NULL;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void PodRaceMineGenerator(void) {
    f32 v[3];

    if (lbl_8040B108 <= 3 && lbl_8040AFA8 == 0) {
        u8 *pp = lbl_804072F4;
        char *mh;

        P2F4F(0x744) = P2F4F(0x744) + lbl_80408E9C;
        if (P2F4F(0x744) > 1.0f) {
            if (P2F4F(0x710) == 3.4028235e+38f) {
                { char *m0 = MenuHeader; P2F4F(0x710) = *(f32 *)(m0 + 0xAC); }
            }
            mh = MenuHeader;
            if (MENUF(0xAC) < lbl_80409CB8 && MENUF(0xAC) >= P2F4F(0x710)) {
                v[0] = 2.0f * lbl_80409CB0 * (0.5f - fn_8000C038());
                v[1] = 0.0f;
                v[2] = lbl_80409CB4;
                NuVecRotateY(v, v, *(u16 *)((u8 *)lbl_80409004 + 0x626));
                NuVecAdd(v, v, (u8 *)lbl_80409004 + 0x90);
                if (CreatePodRaceMine(v) != 0) {
                    P2F4F(0x710) = MENUF(0xAC) + lbl_801E1960[lbl_8040B108];
                }
            }
        }
    }
}

void RacePodAlign(struct pod_bank_s *fighter, struct pod_vec_s *direction, s32 fixedBank, f32 weight)
{
    struct pod_vec4_s localDirection, axis;
    struct pod_vec_s *local = &localDirection.xyz;
    struct pod_vec_s *rotation;
    struct pod_vec4_s *axisPtr;
    s32 yaw, pitch;
    s16 turn;
    f32 zero, one, bank;

    NuVecInvMtxRotate(local, direction, &fighter->transform);
    yaw = (s16)fn_8000ABDC(localDirection.xyz.x, localDirection.xyz.z);
    fighter->yaw = yaw;
    NuVecRotateY(local, local, -yaw);
    pitch = (s16)fn_8000ABDC(localDirection.xyz.y, localDirection.xyz.z);
    fighter->pitch = pitch;
    fn_8000E498(&fighter->transform, yaw);
    fn_8000E318(&fighter->transform, -pitch);

    if (fixedBank) {
        fn_8000E608(&fighter->transform, 0x200);
        return;
    }

    axisPtr = &axis;
    rotation = &axisPtr->xyz;
    yaw = (s16)fn_8000ABDC(direction->x, direction->z);
    NuVecRotateY(rotation, direction, -yaw);
    pitch = (s16)fn_8000ABDC(axis.xyz.y, axis.xyz.z);

    one = 1.0f;
    zero = 0.0f;
    axis.xyz.x = one;
    axisPtr->xyz.y = zero;
    axisPtr->xyz.z = zero;
    axisPtr->w = zero;
    NuVecRotateZ(rotation, rotation, (s16)fighter->field5C + 0x4000);
    NuVecRotateX(rotation, rotation, -pitch);
    NuVecRotateY(rotation, rotation, yaw);
    NuVecInvMtxRotate(rotation, rotation, &fighter->transform);

    turn = (s16)fn_8000ABDC(axis.xyz.x, axis.xyz.y);
    if ((f32)turn > lbl_80408E9C * 24000.0f) {
        turn = (s16)(lbl_80408E9C * 24000.0f);
    }
    if ((f32)turn < lbl_80408E9C * -24000.0f) {
        turn = (s16)(lbl_80408E9C * -24000.0f);
    }
    bank = turn;
    if (weight > 2.0f) {
        bank = zero;
    } else if (weight > one) {
        bank *= 2.0f - weight;
    }
    fn_8000E608(&fighter->transform, -(s16)bank);
}

extern float NuRandFloat(void) asm("fn_8000C038");
extern float dthrow_time asm("lbl_80409CD0");
extern float throw_time asm("lbl_80409CCC");
extern PART_s *AddPart2_(ADDPART_s *how) asm("AddPart2");
extern float FRAMETIME asm("lbl_80408E9C");
extern void Mine_Kill_(PART_s *part) asm("Mine_Kill");
extern void PartCollide_(PART_s *object) asm("PartCollide");
extern MINESYS_s minesys asm("lbl_804072F4");
extern float SebulbaThrowGravity asm("lbl_80409CD8");
extern float NuSpecialGetOriginRadius_(NUHSPECIAL *handle) asm("NuSpecialGetOriginRadius");
extern ADDPART_s Default_ADDPART asm("lbl_801BB478");
extern void NuMtxSetTranslation(NUMTX *m, NUVEC *t) asm("fn_8000DC80");
extern float SebulbaThrowSpeed asm("lbl_80409CD4");
extern void MakeThrowVector2(NUVEC *speed, NUVEC *from, NUVEC *to, NUVEC *motion, float rate,
    float gravity) asm("fn_80103BC8");
extern void NuVecAdd_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecAdd");
extern float max_mine_throw_dist asm("lbl_80409CDC");
extern void NuVecScale_(NUVEC *out, NUVEC *v, float scale) asm("NuVecScale");
extern float NuVecNorm(NUVEC *out, NUVEC *v);
extern void NuVecRotateY_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateY");
extern float CurrentSpeed asm("lbl_8040B000");
extern GameObject_s *player asm("lbl_80409004");
extern float mine_aim_ahead asm("lbl_80409CE0");
extern float mine_aim_dx asm("lbl_80409CE4");
extern float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta) asm("fn_8000CD08");
extern int NuSpecialExists_(NUHSPECIAL *handle) asm("NuSpecialExists");
extern int Level asm("lbl_804093AC");
extern float SHIPSPLINEDIST asm("lbl_80409B38");
extern void RacePodAlign_(PODRACER *pod, VUVEC4 *direction, float distance, int spin) asm("RacePodAlign");
extern int Lap asm("lbl_8040B108");
extern worldinfo_s *WORLD asm("lbl_80409410");
extern PODRACELEVEL *PodRace asm("lbl_80409C94");
extern float NuFsqrt(float x);
extern void CalcSplinePoint_(flightspline_s *spline, VUVEC4 *point, float t) asm("CalcSplinePoint");
extern float PODRACE_SPLINEINC asm("lbl_80409B1C");
extern float NuVecDot(NUVEC *a, NUVEC *b);
extern float NuVecMagSqr(NUVEC *v);

static inline void vu_add(VUVEC4 *result, VUVEC4 *a, VUVEC4 *b) {
    __asm__ __volatile__("psq_l 1,0(%1),0,0\n\tpsq_l 3,0(%2),0,0\n\tpsq_l 2,8(%1),1,0\n\tpsq_l 4,8(%2),1,0\n\t"
        "ps_add 1,1,3\n\tps_add 2,2,4\n\tpsq_st 1,0(%0),0,0\n\tpsq_st 2,8(%0),1,0"
        : : "b"(result), "b"(a), "b"(b) : "fr1", "fr2", "fr3", "fr4", "memory");
}

static inline void vu_scale(VUVEC4 *result, VUVEC4 *a, float s) {
    NuVecScale_((NUVEC *)result, (NUVEC *)a, s);
}

static inline float vu_dot_apart(VUVEC4 *a, VUVEC4 *b) {
    return NuVecDot((NUVEC *)a, (NUVEC *)b);
}

static inline float vu_square(VUVEC4 *a) {
    return NuVecMagSqr((NUVEC *)a);
}

static inline void vu_sub(VUVEC4 *result, VUVEC4 *a, VUVEC4 *b) {
    __asm__ __volatile__("psq_l 1,0(%1),0,0\n\tpsq_l 3,0(%2),0,0\n\tpsq_l 2,8(%1),1,0\n\tpsq_l 4,8(%2),1,0\n\t"
        "ps_sub 1,1,3\n\tps_sub 2,2,4\n\tpsq_st 1,0(%0),0,0\n\tpsq_st 2,8(%0),1,0"
        : : "b"(result), "b"(a), "b"(b) : "fr1", "fr2", "fr3", "fr4", "memory");
}

int ProcessRacePod(PODRACER *pod) {
    VUVEC4 away;
    NUVEC at;
    NUVEC dir;
    NUVEC between;
    NUVEC goal;
    NUVEC move;
    NUMTX matrix;
    ADDPART_s shot;
    GameObject_s *target;
    float distance;
    float ahead;
    float ratio;
    float speed;
    float apart;
    float size;

    if (pod->spline) {
        if (!pod->creature || !pod->creature->api.exists || pod->creature->api.dead) {
            memset(pod, 0, sizeof(PODRACER));
        } else {

            if (PodRace->countdown > 0.0f) {
                goto standing;
            }
            vu_sub(&away, &pod->goal, (VUVEC4 *)&pod->mtx._30);
            distance = vu_square(&away);
            ahead = (vu_dot_apart(&away, (VUVEC4 *)&pod->mtx._20));

            if (pod->along >= 1.0f) {
                goto measured;
            }
            while (distance < 1.0f || ahead < 0.0f) {
                pod->along += PODRACE_SPLINEINC;
                if (pod->along > 1.0f) {
                    pod->along = 1.0f;
                    break;
                }
                CalcSplinePoint_((flightspline_s *)pod->spline, &pod->goal, pod->along);
                vu_sub(&away, &pod->goal, (VUVEC4 *)&pod->mtx._30);
                distance = vu_square(&away);
                ahead = vu_dot_apart(&away, (VUVEC4 *)&pod->mtx._20);
            }
        measured:
            distance = NuFsqrt(distance);
            if (pod->along >= 1.0f) {
                vu_scale(&away, &pod->velocity, FRAMETIME);
                vu_add((VUVEC4 *)&pod->mtx._30, (VUVEC4 *)&pod->mtx._30, &away);
                RacePodAlign_(pod, &away, distance / SHIPSPLINEDIST, 0);
                pod->movement = away;
            } else if (distance != 0.0f) {

                speed = pod->speed;
                ratio = PodRace->time / PodRace->lap_time;
                if (ratio > 1.0f) {
                    ratio = 1.0f;
                }
                if (WORLD->level == LEVEL_PODRACE_B && Lap == 1) {
                    speed /= 0.995f;
                    if (ratio < 0.01f) {
                        speed = speed * ratio / 0.01f;
                    } else {
                        speed = speed * 1.5f - speed * (ratio - 0.01f);
                    }
                } else {
                    speed = speed * 1.5f - speed * ratio;
                }
                vu_scale(&pod->velocity, &away, speed / distance);
                vu_scale(&away, &pod->velocity, FRAMETIME);
                vu_add((VUVEC4 *)&pod->mtx._30, (VUVEC4 *)&pod->mtx._30, &away);
                RacePodAlign_(pod, &away, distance / SHIPSPLINEDIST, 0);
                pod->movement = away;
            }

            if (Level == LEVEL_PODRACE_A && pod->creature && pod->character == CHAR_SEBULBAS_POD
                && NuSpecialExists_(&minesys.obj)) {
                pod->creature->link_wait -= FRAMETIME;
                if (pod->creature->link_wait < 0.0f) {
                    at.x = pod->creature->api.position.x;
                    at.y = pod->creature->api.position.y + 1.0f;
                    at.z = pod->creature->api.position.z;
                    target = player;
                    if (target) {
                        apart = NuVecDistSqr(&target->api.middle, &pod->creature->api.middle, &between);
                        if (apart > mine_aim_ahead * 4.0f * mine_aim_ahead) {
                            goal.x = mine_aim_dx - mine_aim_dx * 2.0f * NuRandFloat();
                            goal.y = 0.0f;
                            goal.z = mine_aim_ahead;
                            NuVecRotateY_(&goal, &goal, target->sock.mid_angles.y);
                            NuVecAdd_(&goal, &goal, &player->api.middle);
                            move.x = 0.0f;
                            move.y = 0.0f;
                            move.z = CurrentSpeed;
                            NuVecRotateY_(&move, &move, target->sock.mid_angles.y);
                            MakeThrowVector2(&dir, &at, &goal, &move, SebulbaThrowSpeed, SebulbaThrowGravity);
                            if (apart > max_mine_throw_dist * max_mine_throw_dist) {
                                dir.y = 0.0f;
                                NuVecNorm(&dir, &dir);
                                NuVecScale_(&dir, &dir, max_mine_throw_dist);
                                NuVecAdd_(&goal, &at, &dir);
                                move.x = 0.0f;
                                move.y = 0.0f;
                                move.z = 0.0f;
                                MakeThrowVector2(&dir, &at, &goal, &move, SebulbaThrowSpeed, SebulbaThrowGravity);
                            }
                        }
                        NuMtxSetTranslation(&matrix, &at);
                        shot = Default_ADDPART;
                        shot.mtx = &matrix;
                        shot.velocity = &dir;
                        size = NuSpecialGetOriginRadius_((NUHSPECIAL *)&minesys);
                        shot.radius = size;
                        shot.hit_radius = size;
                        shot.gravity = SebulbaThrowGravity;
                        shot.gobj = 0;
                        shot.special = &minesys.obj;
                        shot.flags = PART_COLLIDE_CHARACTERS | PART_DAMAGE_CHARACTERS | PART_KEEP_OFF_SCREEN | PART_ROTATE_RANDOMLY | PART_CANNOT_BE_STOLEN;
                        shot.collide_fn = PartCollide_;
                        shot.kill_fn = Mine_Kill_;
                        shot.time = FRAMETIME;
                        shot.life = 5.0f;
                        AddPart2_(&shot);
                        pod->creature->link_wait = throw_time - dthrow_time + dthrow_time * 2.0f * NuRandFloat();
                    }
                }
            }
        standing:
            pod->mtx.m[3][3] = 1.0f;
            if (pod->creature) {
                pod->creature->packet->twist_mtx = pod->mtx;
                pod->creature->api.position = *(NUVEC *)&pod->creature->packet->twist_mtx._30;
            }
            return 1;
        }
    }
    return 0;
}

/* Retail emits these before PodRaceUpdate' strings, though only later functions use them. */
static const char str_SourceFile_Podrace[] = "ngc_obj/../podrace.c";

static const char str_Assert_Podrace_NotWorking[] = "Podrace not working.";

s32 PodRaceUpdate(void) {
    PodracePlayerTiming **var_r10;
    PodracePlayerTiming *temp_r9;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f31;
    s32 temp_r11;
    s32 temp_r8;
    PodStartState *p;
    s32 temp_r9_2;
    s32 var_r29;
    s32 var_r30;
    s32 var_r31;
    s32 var_r3;

    temp_f31 = ST->fB000;
    if (temp_f31 > 0.0f) {
        var_r10 = gPlayer1Pointer;
        ST->fB008 = (f32) ST->fB00C;
        lbl_8040AFE8 = 0.0f;
        do {
            temp_r9 = *var_r10;
            var_r10 += 1;
            if ((temp_r9 != NULL) && ((*(s32 *)((s8 *)(temp_r9) + (0x20C))) & 0x01000000)) {
                (*(f32 *)((s8 *)((*(void **)((s8 *)(temp_r9) + (0xEEC)))) + (0x708))) = (f32) 0.0f;
            }
        } while ((s32) var_r10 <= (s32) (gPlayer1Pointer + 1));
        if (lbl_80408F00 == -0.1f) {
            ST->fB000 = (f32) (ST->fB000 - lbl_80408E9C);
        }
        if ((ST->fB000 < 2.9f) && ((temp_f31 >= 2.9f))) {
            fn_8006DCD4("PodX_EngStartup1", NULL);
        }
        if ((ST->fB000 < 1.5f) && ((temp_f31 >= 1.5f))) {
            fn_8006DCD4("PodX_EngStartup2", NULL);
        }
        temp_f13 = ST->fB000;
        if ((temp_f13 <= 0.0f)) {
            fn_8006DCD4("Pod_Race_Go", NULL);
        } else if ((s32) temp_f13 != (s32) temp_f31) {
            fn_8006DCD4("Pod_Race_Light", NULL);
        }
    } else {
        p = ST;
        temp_f12 = p->fB00C;
        temp_f0 = p->fB004 + lbl_80408E9C;
        p->fB004 = temp_f0;
        if (temp_f12 > 0.0f) {
            temp_f0_2 = temp_f12 - temp_f0;
            p->fB008 = temp_f0_2;
            if (temp_f0_2 < 0.0f) {
                p->fB008 = 0.0f;
                if ((PodracePlayerTiming *) *gPlayer1Pointer != NULL) {
                    temp_r8 = (*(s32 *)((s8 *)(*gPlayer1Pointer) + (0x20C))) & 0x01000000;
                    if (temp_r8 != 0) {
                        LoseCoins(*gPlayer1Pointer, 1);
                    }
                }
                if (((void *) gPlayerPointers[0] != NULL) && ((*(s32 *)((s8 *)(gPlayerPointers[0]) + (0x20C))) & 0x01000000)) {
                    LoseCoins(gPlayerPointers[0], 1);
                }
                lbl_80409C98 = 1;
                KillPlayer(lbl_80409004, 3, 1, 0);
                p = ST;
                temp_f12_2 = p->fB00C;
                temp_f13_2 = p->fB010;
                temp_r9_2 = p->iB01C + 1;
                p->iB01C = temp_r9_2;
                if (temp_f12_2 < temp_f13_2) {
                    temp_r11 = p->iB018;
                    if ((temp_r11 != 0) && (temp_r9_2 == (s32) ((temp_r9_2 / temp_r11) * temp_r11))) {
                        temp_f0_3 = temp_f12_2 + p->fB014;
                        p->fB00C = temp_f0_3;
                        if (temp_f0_3 > temp_f13_2) {
                            p->fB00C = temp_f13_2;
                        }
                    }
                }
            }
        }
    }
    var_r29 = 0;
    var_r31 = 0xA600;
    var_r30 = 0x10;
    do {
        var_r3 = lbl_80409C94;
        if ((s32) (*(s32 *)((s8 *)((var_r3 + var_r29)) + (0xA694))) != 0) {
            var_r3 = ProcessRacePod(var_r3 + var_r31);
        }
        var_r31 += 0xA0;
        var_r29 += 0xA0;
        var_r30 -= 1;
    } while (var_r30 != 0);
    return var_r3;
}

void PodRacePanel(void) {
    s32 off;
    s8 *b;
    f32 t;
    f32 s;

    if (lbl_8040A814 > 0.0f) {
        off = (lbl_8040B108 + 0xD1) * 0x10;
        b = (s8 *)lbl_80409410 + 0x774;
        if (*(s32 *)(b + off) != 0) {
            DrawPanel3DObject(0.0f, lbl_8040953C, 1.0f, lbl_80409CE8, lbl_80409CE8, lbl_80409CE8, lbl_8040A814, 0, 0, 0, (s8 *)lbl_80409410 + (off + 0x76C), 0);
        }
    }
    if (lbl_8040A818 > 0.0f && *(f32 *)((s8 *)lbl_80409C94 + 0xB008) > 0.0f) {
        sprintf(lbl_803E04F0, (s32 *)"%i", (s32)*(f32 *)((s8 *)lbl_80409C94 + 0xB008) + 1);
        t = NuFmod(*(f32 *)((s8 *)lbl_80409C94 + 0xB008), 1.0f);
        if (t >= 0.7f) {
            s = (t - 0.7f) / 0.3f + 1.0f;
        } else {
            s = 1.0f;
        }
        s *= lbl_80409CF0;
        Text3DEx(lbl_803E04F0, 0.0f, lbl_80409CEC, 1.0f, s, s, s, 0, 0xFF, 0x3F, 0, lbl_8040A818 * 128.0f);
    }
    if (lbl_8040A81C != 0.0f && *(f32 *)((s8 *)lbl_80409C94 + 0xB000) > 0.0f) {
        sprintf(lbl_803E04F0, (s32 *)"%i", (s32)*(f32 *)((s8 *)lbl_80409C94 + 0xB000) + 1);
        t = NuFmod(*(f32 *)((s8 *)lbl_80409C94 + 0xB000), 1.0f);
        if (t >= 0.7f) {
            s = (t - 0.7f) / 0.3f + 1.0f;
        } else {
            s = 1.0f;
        }
        s *= lbl_80409CF0;
        Text3DEx(lbl_803E04F0, 0.0f, lbl_80409CEC, 1.0f, s, s, s, 0, 0, 0xFF, 0, lbl_8040A81C * 128.0f);
    }
}

void UpdatePodRaceLapDisplay(void) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f13;
    f32 var_f12;
    s32 prev;

    if ((lbl_80408F00 != -0.1f) || ((s32) lbl_8040AFA8 != 0) || ((s32) lbl_8040AFAC != 0)) {
        lbl_8040A814 = 0.0f;
        lbl_8040A818 = 0.0f;
        lbl_8040A81C = 0.0f;
    } else {
        if (((s32) lbl_8040912C != 0) || (((s32) (*(s32 *)((s8 *)(lbl_80409410) + (0x198))) == 0x1B) && ((NuRndrHackWaterLevel[0] >= 1.0f)) && (NuRndrHackWaterLevel[0] < 6.0f))) {
            var_f12 = 1.0f;
        } else {
            var_f12 = 0.0f;
        }
        if (lbl_8040A814 > var_f12) {
            temp_f0 = lbl_8040A814 - (2.0f * lbl_80408E9C);
            lbl_8040A814 = temp_f0;
            if (temp_f0 < var_f12) {
                lbl_8040A814 = var_f12;
            }
        } else if (lbl_8040A814 < var_f12) {
            temp_f0_2 = lbl_8040A814 + (2.0f * lbl_80408E9C);
            lbl_8040A814 = temp_f0_2;
            if (temp_f0_2 > var_f12) {
                lbl_8040A814 = var_f12;
            }
        }
    }
    prev = lbl_8040A810;
    if (((s32) lbl_8040912C == 0) && ((void *) lbl_80409C94 != NULL) && (temp_f13 = (*(f32 *)((s8 *)(lbl_80409C94) + (0xB008))), ((temp_f13 < 1e+01f) != 0))) {
        lbl_8040A810 = (s32) temp_f13;
        if (lbl_8040A818 < 1.0f) {
            temp_f0_3 = lbl_8040A818 + (2.0f * lbl_80408E9C);
            lbl_8040A818 = temp_f0_3;
            if (temp_f0_3 > 1.0f) {
                lbl_8040A818 = 1.0f;
            }
        }
    } else {
        lbl_8040A818 = 0.0f;
    }
    if (((s32) lbl_8040A810 > 0) && ((s32) lbl_8040A810 != prev)) {
        TickTockSfx();
    }
    if (((s32) lbl_8040912C == 0) && ((void *) lbl_80409C94 != NULL) && ((*(f32 *)((s8 *)(lbl_80409C94) + (0xB000))) > 0.0f) && (lbl_8040A81C < 1.0f)) {
        temp_f0_4 = lbl_8040A81C + (2.0f * lbl_80408E9C);
        lbl_8040A81C = temp_f0_4;
        if (temp_f0_4 > 1.0f) {
            lbl_8040A81C = 1.0f;
        }
    }
}

void UpdatePacemakerDisplay(void) {
    u8 *obj;
    f32 var;

    if (lbl_80409C90 != 0) {
        if (lbl_80408F00 == -0.1f && lbl_80408F20 == 0) {
            lbl_8040AFA4 = lbl_8040AFA4 + 2.0f * lbl_80408E9C;
            if (lbl_8040AFA4 > 1.0f) {
                lbl_8040AFA4 = 1.0f;
            }
            if (NuFmod(lbl_803E04B0[0], 0.2f) < 0.1f) {
                var = lbl_80409CF4;
                lbl_8040948C = 0xD1;
                obj = AddGameMessage(0, lbl_80409C90 + 0x1A0, 0, 0xFF, 0x3F, 0x3F, 0x8083, var, 0.0f, 0.0f);
                if (obj != NULL) {
                    obj[0x90] = (s32)(NuSinApprox((s32)(lbl_8040AFA4 * 16384.0f)) * 128.0f);
                }
            }
        } else {
            lbl_8040AFA4 = 0.0f;
        }
    }
}

void PodRaceAReset(void) {
    s8 *p = (s8 *)lbl_80409C94;
    u8 *q;

    *(f32 *)(p + 0xB004) = 0.0f;
    memset(p + 0xA600, 0, 0xA00);
    lbl_80409C98 = 0;
    lbl_8040A810 = -1;
    switch (lbl_8040B108) {
    case 1:
        lbl_8040B068 = 3;
        break;
    case 2:
        lbl_8040B068 = 6;
        break;
    case 3:
        lbl_8040B068 = 9;
        break;
    }
    lbl_80409C90 = 0;
    memset(MINE->ents, 0, 0x700);
    q = (u8 *)MINE->ents - 0xC;
    *(f32 *)(q + 0x710) = 3.4028235e+38f;
    *(f32 *)(q + 0x744) = 0.0f;
    lbl_8040B2DC = 0;
}

s32 Action_MushroomCollapse(s32 pad0, s32 pad1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 var_r28;
    s32 var_r29;

    if ((arg5 != 0) && ((s32) lbl_80409CFC == 0)) {
        for (var_r28 = 0; var_r28 < arg4; var_r28++) {
            var_r29 = var_r28 * 4;
            {
                temp_r3 = NuStrIStr(*(s32 *)(var_r29 + arg3), (s32 *)"trigger_crash=");
                if (temp_r3 != 0) {
                    lbl_80409D00 = AIParamToFloat(arg2, temp_r3 + 0xE);
                } else {
                    temp_r3_2 = NuStrIStr(*(s32 *)(var_r29 + arg3), (s32 *)"trigger_collapse=");
                    if (temp_r3_2 != 0) {
                        lbl_80409D04 = AIParamToFloat(arg2, temp_r3_2 + 0x11);
                    } else {
                        temp_r3_3 = NuStrIStr(*(s32 *)(var_r29 + arg3), (s32 *)"max_time_available=");
                        if (temp_r3_3 != 0) {
                            lbl_80409D0C = AIParamToFloat(arg2, temp_r3_3 + 0x13);
                        } else {
                            temp_r3_4 = NuStrIStr(*(s32 *)(var_r29 + arg3), (s32 *)"time_available=");
                            if (temp_r3_4 != 0) {
                                lbl_80409D08 = AIParamToFloat(arg2, temp_r3_4 + 0xF);
                            } else {
                                temp_r3_5 = NuStrIStr(*(s32 *)(var_r29 + arg3), (s32 *)"time_increment=");
                                if (temp_r3_5 != 0) {
                                    lbl_80409D14 = AIParamToFloat(arg2, temp_r3_5 + 0xF);
                                } else {
                                    temp_r3_6 = NuStrIStr(*(s32 *)(var_r29 + arg3), (s32 *)"nattempts_per_increment=");
                                    if (temp_r3_6 != 0) {
                                        lbl_8040A824 = (s32) AIParamToFloat(arg2, temp_r3_6 + 0x18);
                                    }
                                }
                            }
                        }
                    }
                }
                if (lbl_80409D0C < lbl_80409D08) {
                    lbl_80409D0C = lbl_80409D08;
                }
            }
        }
        lbl_80409CFC = 1;
    }
    return 1;
}

s32 PodRaceBReset(void) {
    s32 r;
    s8 *p = (s8 *)lbl_80409C94;

    *(f32 *)(p + 0xB004) = 0.0f;
    memset(p + 0xA600, 0, 0xA00);
    lbl_80409C98 = 0;
    lbl_8040A810 = -1;
    switch (lbl_8040B108) {
    case 1:
        lbl_8040B068 = 1;
        break;
    case 2:
        lbl_8040B068 = 4;
        break;
    case 3:
        lbl_8040B068 = 7;
        break;
    }
    lbl_80409C90 = 0;
    lbl_8040B060[0] = 0;
    lbl_8040B060[1] = 0;
    lbl_80409CF8 = (void *)FindCutSceneInst(lbl_80409410, 0x17);
    r = NuSpecialFind(*(s32 *)((s8 *)lbl_80409410 + 0x1C0), lbl_803EAD24, (s32 *)"collapsing_mush", 1);
    if (lbl_8040B108 <= 2) {
        r = FindCutSceneInst(lbl_80409410, 0x18);
        if (r != 0) {
            r = fn_8003AD00();
        }
    }
    return r;
}

void PodRaceBUpdate(void) {
    if (lbl_8040B108 == 2 && *(f32 *)((s8 *)lbl_80409C94 + 0xB004) > 1.0f && lbl_80409CFC != 0) {
        switch (lbl_8040B060[1]) {
        case 0:
            if (lbl_803E01C4[0] > lbl_80409D00) {
                NewCutScene(0x17);
                lbl_8040B060[1] = 1;
            }
            break;
        case 1:
            if (lbl_80409CF8 != NULL && (*(s32 *)((s8 *)lbl_80409CF8 + 0x88) & 0x80000)) {
                NewCutScene(0x18);
                lbl_8040B060[1] = 2;
                lbl_80409D10 = lbl_80409D08;
            }
            break;
        case 2:
            lbl_80409D10 -= lbl_80408E9C;
            if (lbl_80409D10 < 0.0f) {
                NewCutScene(0x19);
                lbl_8040A820++;
                if (lbl_8040A824 > 0 && lbl_8040A820 % lbl_8040A824 == 0) {
                    lbl_80409D08 += lbl_80409D14;
                    if (lbl_80409D08 > lbl_80409D0C) {
                        lbl_80409D08 = lbl_80409D0C;
                    }
                }
                lbl_8040B060[1] = 4;
            } else if (lbl_803E01C4[0] > lbl_80409D04) {
                lbl_8040B060[1] = 3;
            }
            break;
        case 3:
            if (NuSpecialExists(lbl_803EAD24) != 0 && NuSpecialClipTestExtents(lbl_803EAD24, NuSpecialGetDrawMtx(lbl_803EAD24)) == 0) {
                lbl_8040B060[1] = 4;
            }
            break;
        case 4:
            break;
        }
    }
    UpdatePacemakerDisplay();
    PodRaceUpdate();
    if (lbl_8040B108 == 1 && lbl_8040B060[0] == 0 && lbl_803E03C1[0] == 0 && NuRndrHackWaterLevel[0] >= 3.0f) {
        SetHint(0x27E, 0);
        lbl_8040B060[0] = 1;
    }
}

/* Pool of asm-only ProcessRacePod (retail .rodata 0x801AFD2C..0x801AFD48). */

void PodRaceCInit(void) {
    s32 i;
    s32 temp_r0;

    temp_r0 = *(s32 *)((s8 *)lbl_80409410 + 0x198C);
    lbl_80409C94 = temp_r0;
    if (temp_r0 == 0) {
        NuErrorProlog((s32 *)str_SourceFile_Podrace, 0x326)((s32 *)str_Assert_Podrace_NotWorking);
    }
    memset(lbl_80409C94, 0, 0xB020);
    FlightSpline_Init(lbl_80409C94, 0x20);
    InitPodRaceMines();
    PodKeyReset();
    lbl_8040B060[0] = 0;
    for (i = 0; i < 10; i++) {
        sprintf(lbl_803E04F0, (s32 *)"boost0%i", i + 1);
        NuSpecialFind(*(s32 *)((s8 *)lbl_80409410 + 0x1C0), &lbl_803EAD24[i], lbl_803E04F0, 1);
    }
    if (lbl_804091F8 != 0 || lbl_803EACDE[0] != 0) {
        for (i = 0; i < 10; i++) {
            if (NuSpecialExists(&lbl_803EAD24[i]) != 0) {
                NuSpecialSetVisibility(&lbl_803EAD24[i], 1);
            }
        }
        lbl_8040B060[0] = 2;
        return;
    }
    for (i = 0; i < 17; i++) {
        if (NuSpecialExists(&lbl_803EAD24[i]) != 0) {
            NuSpecialSetVisibility(&lbl_803EAD24[i], 0);
        }
    }
}

static const char str_Podrace_MaxLapTime[] = "maxlaptime=";

static const char str_Podrace_LapTime[] = "laptime=";

static const char str_Podrace_Increment[] = "increment=";

extern GameObject_s *pod_pacemaker asm("lbl_80409C90");
extern GameObject_s *AddDynamicCreature(int id, NUVEC *pos, int yaw, char *script, AIPATHINFO_s *place,
    AIGROUP_s *formation, int in_air);
extern void NuMtxSetIdentity(NUMTX *m);
extern void CalcSplinePointFromDist_(flightspline_s *spline, VUVEC4 *point, float dist) asm("CalcSplinePointFromDist");
extern int NuStrICmp(char *a, char *b);
extern float AIParamToFloat_(AISCRIPTPROCESS_s *processor, char *text) asm("AIParamToFloat");
extern char *NuStrIStr_(char *text, char *pattern) asm("NuStrIStr");
extern unsigned char (*LevelCharacterGlobalIDFn)(unsigned char kind) asm("lbl_80408D10");
extern unsigned char (*LevelCharacterTypeIDFn)(char *name) asm("lbl_80408D08");

static inline PODRACER *FindEmptyRacePod(void) {
    int i;

    for (i = 0; i < POD_RACERS; i++) {
        if (!PodRace->racers[i].active) {
            return &PodRace->racers[i];
        }
    }
    return 0;
}

static inline void vu_set(VUVEC4 *result, float x, float y, float z, float w) {
    result->f[0] = x;
    result->f[1] = y;
    result->f[2] = z;
    result->f[3] = w;
}

int Action_CreatePod(void *system, void *processor, void *packet, char **params, int count, int first) {
    VUVEC4 from;
    VUVEC4 to;
    VUVEC4 along;
    int id = -1;
    int pacemaker = 0;
    int damaged = 0;
    float start = 0.0f;
    float end = 1.0f;
    unsigned char type = NO_CHARACTER;
    float factor;
    float time;
    float part;
    flightspline_s *line;
    PODRACER *racer;
    char *found;
    int i;

    if (first) {
        factor = 1.0f;
        for (i = 0; i < count; i++) {
            if ((found = NuStrIStr_(params[i], "spline_id=")) != 0) {
                id = AIParamToFloat_(packet, found + 10);
            } else if ((found = NuStrIStr_(params[i], "type=")) != 0) {
                found += 5;
                if (LevelCharacterTypeIDFn && LevelCharacterGlobalIDFn) {
                    type = LevelCharacterTypeIDFn(found);
                    if (type != NO_CHARACTER) {
                        type = LevelCharacterGlobalIDFn(type);
                    }
                }
            } else if ((found = NuStrIStr_(params[i], "spline_start=")) != 0) {
                start = AIParamToFloat_(packet, found + 13);
            } else if ((found = NuStrIStr_(params[i], "spline_end=")) != 0) {
                end = AIParamToFloat_(packet, found + 11);
            } else if ((found = NuStrIStr_(params[i], "time_factor=")) != 0) {
                factor = AIParamToFloat_(packet, found + 12);
            } else if (NuStrICmp(params[i], "pacemaker") == 0) {
                pacemaker = 1;
            } else if (NuStrICmp(params[i], "damaged") == 0) {
                damaged = 1;
            }
        }
        if (id >= 0 && id < POD_SPLINES && type != NO_CHARACTER) {

            for (i = 0; i < POD_SPLINES; i++) {
                line = &PodRace->splines[i];
                if (PodRace->splines[i].type == id) {
                    line = &PodRace->splines[i];
                    break;
                }
            }

            if (start < 0.0f) {
                start = 0.0f;
            } else if (start > 1.0f) {
                start = 1.0f;
            }
            if (end < 0.0f) {
                end = 0.0f;
            } else if (end > 1.0f) {
                end = 1.0f;
            }
            if (line && line->count && start != end) {
                racer = FindEmptyRacePod();
                if (racer) {
                    racer->active = 1;
                    racer->spline = line;
                    racer->along = start;
                    racer->character = type;

                    part = end - start;
                    time = PodRace->lap_time * factor;
                    if (time > 0.0f) {
                        racer->speed = (line->length * part) / time;
                    } else {
                        racer->speed = 1.0f;
                    }

                    CalcSplinePointFromDist_(line, &from, start * line->length);
                    CalcSplinePointFromDist_(line, &to, (start + PODRACE_SPLINEINC) * line->length);
                    vu_identity(racer->rows);
                    racer->rows[3] = from;
                    vu_sub(&along, &to, &from);
                    RacePodAlign_(racer, &along, 1.0f, 0);
                    vu_origin(&racer->velocity);
                    racer->goal = from;
                    racer->first_start = start;
                    racer->creature = AddDynamicCreature(racer->character, line->points, 0, 0, 0, 0, 1);
                    if (racer->creature) {
                        racer->creature->pod = 1;
                        racer->creature->rotation_mode = ROTATION_TWIST_ONLY;
                        if (pacemaker) {
                            pod_pacemaker = racer->creature;
                        }
                        if (damaged) {
                            racer->creature->pod_damaged = 1;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

void PodRaceAInit(void) {
    s32 temp_r0;

    temp_r0 = (*(s32 *)((s8 *)(lbl_80409410) + (0x198C)));
    lbl_80409C94 = temp_r0;
    if (temp_r0 == 0) {
        NuErrorProlog((s32 *)str_SourceFile_Podrace, 0x326)((s32 *)str_Assert_Podrace_NotWorking);
    }
    memset(lbl_80409C94, 0, 0xB020);
    FlightSpline_Init(lbl_80409C94, 0x20);
    InitPodRaceMines();
    PodKeyReset();
}

void PodRaceAUpdate(void) {
    UpdatePacemakerDisplay();
    PodRaceUpdate();
    PodRaceMineGenerator();
    UpdatePodRaceMines();
}

void fn_8014FDC8(void) {
    s32 mtx[0x10];
    f32 scale[3];
    PodSpecEnt *e;
    s32 i;

    if (NuSpecialExists(lbl_804072F4) != 0) {
        e = MINE->ents;
        i = 0x40;
        do {
            if (e->active != 0) {
                scale[2] = e->scale;
                scale[1] = e->scale;
                scale[0] = e->scale;
                fn_8000DCE0(mtx, scale);
                NuMtxTranslate(mtx, e->pos);
                fn_8000E318(mtx, e->rotY);
                fn_8000E498(mtx, e->rotX);
                NuSpecialDrawAt((s32 *)lbl_804072F4, (s32)mtx);
            }
            e++;
        } while (--i != 0);
    }
}

void PodRaceAAlwaysUpdate(void) {
    s32 var_r9;

    var_r9 = 0x1B;
    if ((s32) lbl_8040B108 > 2) {
        var_r9 = 0x1E;
    }
    lbl_804093B8 = var_r9;
}

extern const f32 lbl_801AFF70[];

inline s32 Action_SetLapTime(s32 pad0, s32 pad1, s32 arg2, s32 *arg3, s32 arg4, s32 arg5) {
    s32 p;
    s32 i;

    if ((arg5 != 0) && ((*(f32 *)((s8 *)(lbl_80409C94) + (0xB00C))) == lbl_801AFF70[0])) {
        for (i = 0; i < arg4; i++) {
            if ((p = NuStrIStr(arg3[i], (s32 *)str_Podrace_MaxLapTime)) != 0) {
                (*(f32 *)((s8 *)(lbl_80409C94) + (0xB010))) = AIParamToFloat(arg2, p + 0xB);
            } else if ((p = NuStrIStr(arg3[i], (s32 *)str_Podrace_LapTime)) != 0) {
                (*(f32 *)((s8 *)(lbl_80409C94) + (0xB00C))) = AIParamToFloat(arg2, p + 8);
            } else if ((p = NuStrIStr(arg3[i], (s32 *)"nattempts_per_increment=")) != 0) {
                (*(s32 *)((s8 *)(lbl_80409C94) + (0xB018))) = (s32) AIParamToFloat(arg2, p + 0x18);
            } else if ((p = NuStrIStr(arg3[i], (s32 *)str_Podrace_Increment)) != 0) {
                (*(f32 *)((s8 *)(lbl_80409C94) + (0xB014))) = AIParamToFloat(arg2, p + 0xA);
            }
        }
        if ((*(f32 *)((s8 *)(lbl_80409C94) + (0xB010))) == lbl_801AFF70[0]) {
            (*(f32 *)((s8 *)(lbl_80409C94) + (0xB010))) = (*(f32 *)((s8 *)(lbl_80409C94) + (0xB00C)));
        }
    }
    return 1;
}

static u8 lbl_802E9C28[0xC] __attribute__((section(".bss")));

struct mine_vec_s {
    f32 x, y, z;
};

struct mine_mtx_s {
    f32 m[16];
};

struct mine_ai_s {
    u8 pad0[0x40];
    f32 timer;
};

struct mine_sock_s {
    s32 f0;
    s32 f4;
    struct mine_vec_s rail_point;
    u8 pad14[0x24];
};

struct mine_part_s {
    struct mine_mtx_s *mtx;
    s32 f4;
    struct mine_vec_s *vel;
    s32 fC;
    s32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    s32 f20;
    void *f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x10];
    void *collide;
    u8 pad48[0x44];
    f32 f8C;
    u8 pad90[0x14];
};

extern char str_Podrace_Mine[];
extern s32 lbl_80409008;
extern f32 lbl_804099FC;
extern f32 lbl_80409D34;
extern f32 lbl_80409D1C;
extern f32 lbl_80409D20;
extern f32 lbl_80409D24;
extern f32 lbl_80409D28;
extern f32 lbl_80409D18;
extern f32 lbl_80409D30;
extern s32 lbl_80409D2C;
extern f32 lbl_80409CD4;
extern f32 lbl_80409CD8;
extern struct mine_part_s lbl_801BB478;
void MoveSockPosition(void *, void *, f32, void *);
f32 MidDistanceFromSockStart(void *, void *);
void fn_80103BC8(struct mine_vec_s *, struct mine_vec_s *, struct mine_vec_s *, struct mine_vec_s *, f32, f32);
void fn_8000DC80(struct mine_mtx_s *, struct mine_vec_s *);
void PartCollide(void);
void AddPart2(struct mine_part_s *);
void AIMoveInstruction(void *, struct mine_vec_s *, void *, s32, f32, f32);

s32 Action_Sebulba(void *ctx, struct mine_ai_s *ai, u8 *obj, s32 p3, s32 p4, s32 init) {
    struct mine_sock_s sock;
    struct mine_vec_s target;
    struct mine_vec_s d0;
    struct mine_vec_s d1;
    struct mine_vec_s hit;
    struct mine_vec_s dir;
    struct mine_vec_s from;
    struct mine_mtx_s mtx;
    struct mine_part_s part;
    u8 *pod;
    u8 *closest = NULL;
    u8 *p1;
    u8 *p2;

    if (obj == NULL || *(u8 **)(obj + 0x50) == NULL || (pod = **(u8 ***)(obj + 0x50)) == NULL) {
        return 1;
    }

    if (init != 0) {
        NuSpecialFind(*(s32 *)((u8 *)lbl_80409410 + 0x1C8), lbl_802E9C28, (s32 *)str_Podrace_Mine, 1);
        *(*(u8 **)(pod + 0xEEC) + 0x7E6) = 1;
        *(u8 *)(pod + 0x351) = 1;
        *(f32 *)(pod + 0xF04) = 1.0f;
        *(u32 *)(pod + 0xF24) |= 0x4400;
    }

    p1 = (u8 *)lbl_80409004;
    if (p1 != NULL) {
        p2 = (u8 *)lbl_80409008;
        if (p2 == NULL) {
            closest = p1;
        } else {
            f32 dx = *(f32 *)(pod + 0x6C) - *(f32 *)(p1 + 0x6C);
            f32 dz = *(f32 *)(pod + 0x74) - *(f32 *)(p1 + 0x74);
            f32 dist1 = dx * dx + dz * dz;
            dx = *(f32 *)(pod + 0x6C) - *(f32 *)(p2 + 0x6C);
            dz = *(f32 *)(pod + 0x74) - *(f32 *)(p2 + 0x74);
            closest = p2;
            if (dist1 < dx * dx + dz * dz) {
                closest = p1;
            }
        }
    }

    MoveSockPosition(*(void **)((u8 *)lbl_80409410 + 0x2DC), pod + 0x600, lbl_804099FC, &sock);
    if (closest != NULL) {
        f32 dist;
        f32 desired;
        s32 can_fire;
        dist = MidDistanceFromSockStart(*(void **)((u8 *)lbl_80409410 + 0x2DC), closest + 0x600)
             - MidDistanceFromSockStart(*(void **)((u8 *)lbl_80409410 + 0x2DC), pod + 0x600)
             + lbl_80409D34;
        if (MidDistanceFromSockStart(*(void **)((u8 *)lbl_80409410 + 0x2DC), pod + 0x600)
            > MidDistanceFromSockStart(*(void **)((u8 *)lbl_80409410 + 0x2DC), closest + 0x600)) {
            can_fire = 1;
        } else {
            can_fire = 1;
        }
        desired = (dist / lbl_80409D1C + 1.0f) * lbl_8040AFE8;
        if (*(f32 *)(pod + 0xF04) > desired) {
            *(f32 *)(pod + 0xF04) -= lbl_80409D20;
            if (*(f32 *)(pod + 0xF04) < desired) {
                *(f32 *)(pod + 0xF04) = desired;
            }
        } else if (*(f32 *)(pod + 0xF04) < desired) {
            *(f32 *)(pod + 0xF04) += lbl_80409D20;
            if (*(f32 *)(pod + 0xF04) > desired) {
                *(f32 *)(pod + 0xF04) = desired;
            }
        }
        if (*(f32 *)(pod + 0xF04) > lbl_80409D24) {
            *(f32 *)(pod + 0xF04) = lbl_80409D24;
        } else if (*(f32 *)(pod + 0xF04) < lbl_80409D28) {
            *(f32 *)(pod + 0xF04) = lbl_80409D28;
        }

        NuVecSub(&d0, closest + 0x6C, closest + 0x608);
        NuVecRotateY(&d0, &d0, -(s32)*(u16 *)(closest + 0x626));
        NuVecSub(&d1, pod + 0x6C, pod + 0x608);
        NuVecRotateY(&d1, &d1, -(s32)*(u16 *)(pod + 0x626));

        target.x = d1.x * lbl_80409D18 + d0.x * (1.0f - lbl_80409D18);
        target.z = 0.0f;
        target.y = 0.0f;
        NuVecAdd(&target, &target, &sock.rail_point);

        ai->timer += lbl_80408E9C;
        if (ai->timer > lbl_80409D30) {
            if (can_fire) {
                if (lbl_80409D2C != 0) {
                    if (CreatePodRaceMine((f32 *)(pod + 0x1AC)) != 0) {
                        ai->timer = 0.0f;
                    }
                } else if (NuSpecialExists(lbl_802E9C28) != 0) {
                    from.x = *(f32 *)(pod + 0x6C);
                    from.y = *(f32 *)(pod + 0x70) + 1.0f;
                    from.z = *(f32 *)(pod + 0x74);
                    NuVecSub(&dir, closest + 0x78, pod + 0x78);
                    fn_80103BC8(&hit, &from, (struct mine_vec_s *)(closest + 0x90), &dir, lbl_80409CD4, lbl_80409CD8);
                    NuVecAdd(&hit, &hit, pod + 0x78);
                    fn_8000DC80(&mtx, &from);
                    part = lbl_801BB478;
                    part.mtx = &mtx;
                    part.vel = &hit;
                    part.f14 = 0.1f;
                    part.f18 = 0.1f;
                    part.f1C = lbl_80409CD8;
                    part.f28 = 0;
                    part.f24 = lbl_802E9C28;
                    part.f30 = 0x29B;
                    part.collide = (void *)PartCollide;
                    part.f8C = lbl_80408E9C;
                    AddPart2(&part);
                    ai->timer = 0.0f;
                }
            }
        }
    } else {
        *(f32 *)(pod + 0xF04) = 1.0f;
        target = sock.rail_point;
    }

    AIMoveInstruction(obj, &target, NULL, 1, 0.0f, 0.0f);
    return 0;
}

void PodRaceBInit(void) {
    void *temp_r0;

    temp_r0 = (*(void **)((s8 *)(lbl_80409410) + (0x198C)));
    lbl_80409C94 = temp_r0;
    if (temp_r0 == NULL) {
        NuErrorProlog((s32 *)str_SourceFile_Podrace, 0x326)((s32 *)str_Assert_Podrace_NotWorking);
    }
    memset(lbl_80409C94, 0, 0xB020);
    FlightSpline_Init(lbl_80409C94, 0x20);
    InitPodRaceMines();
    PodKeyReset();
    lbl_80409CFC = 0;
    lbl_8040A820 = 0;
    lbl_8040A824 = 1;
    if ((s32) lbl_8040B108 <= 1) {
        (*(f32 *)((s8 *)(lbl_80409C94) + (0xB000))) = (f32) 3.0f;
    }
}

void PodRaceCReset(void) {
    s8 *p = (s8 *)lbl_80409C94;

    *(f32 *)(p + 0xB004) = 0.0f;
    memset(p + 0xA600, 0, 0xA00);
    lbl_80409C98 = 0;
    lbl_8040A810 = -1;
    switch (lbl_8040B108) {
    case 1:
        lbl_8040B068 = 2;
        break;
    case 2:
        lbl_8040B068 = 5;
        break;
    case 3:
        lbl_8040B068 = 8;
        break;
    }
    lbl_80409C90 = 0;
    PodRaceSnipersReset();
}

void PodRaceCUpdate(void) {
    s32 i;

    UpdatePacemakerDisplay();
    PodRaceUpdate();
    PodRaceSnipersUpdate();
    if ((s32) lbl_8040B060[0] == 1) {
        for (i = 0; i < 10; i++) {
            if (NuSpecialExists(&lbl_803EAD24[i]) != 0) {
                NuSpecialSetVisibility(&lbl_803EAD24[i], 1);
            }
        }
        lbl_8040B060[0] = 2;
    }
}

s32 PodSeekMushCutSound(void) {
    if (*(s32 *)((s8 *)lbl_80409410 + 0x198) == 0x1B && lbl_8040B108 == 2 &&
        *(f32 *)((s8 *)lbl_80409C94 + 0xB004) > 1.0f && lbl_80409CFC != 0 &&
        lbl_803E01C4[0] > lbl_80409D00 - 15.0f && lbl_803E01C4[0] <= lbl_80409D00 + 5.0f) {
        return 1;
    }
    return 0;
}

s32 PodSeekSubCutSound(void) {
    if ((s32) (*(s32 *)((s8 *)(lbl_80409410) + (0x198))) == 0x1C && (s32) lbl_8040B108 == 3 && lbl_803E01C4[0] > 195.0f && (*(f32 *)((s8 *)(lbl_80409C94) + (0xB004))) < ((((*(f32 *)((s8 *)(lbl_80409C94) + (0xB00C))) - 2.8f) + lbl_803E01C4[0]) - 195.0f)) {
        return 1;
    }
    return 0;
}

s32 PodSeekTuskanCutSound(void) {
    if ((s32) (*(s32 *)((s8 *)(lbl_80409410) + (0x198))) == 0x1B && (s32) lbl_8040B108 == 1 && lbl_803E01C4[0] > 182.0f && (*(f32 *)((s8 *)(lbl_80409C94) + (0xB004))) < ((((*(f32 *)((s8 *)(lbl_80409C94) + (0xB00C))) - 2.8f) + lbl_803E01C4[0]) - 182.0f)) {
        return 1;
    }
    return 0;
}

/* Retail .rodata 0x801AFF6C..0x801AFF78: unreferenced word, Action_SetLapTime 0.0f, and 8-alignment tail pad. */
static const u32 __attribute__((section(".rodata"))) unk_801AFF6C[3] = { 0, 0, 0 };

void Mine_Kill(s32 arg0) {
    u8 *p = lbl_804072F4;

    if (*(s16 *)(p + 0x73E) != -1) {
        AddGameDebris(*(s32 *)((s8 *)lbl_80409410 + 0x1B8), *(s16 *)(p + 0x73E), arg0 + 0x30);
    }
    if (*(s32 *)(p + 0x740) != -1) {
        fn_80074D14(*(s32 *)(p + 0x740), arg0 + 0x30, 1);
    }
}
