#include "types.h"

#include "lsw/audio.h"
#include "lsw/gametypes.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/main.h"
#include "lsw/menutypes.h"
#include "lsw/nudlisttypes.h"
#include "lsw/shop.h"
#include "lsw/text.h"
#include "lsw/text3d.h"
#include "lsw/texts.h"

static const u32 unk_801AF708[28] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100, 0x7368656C, 0x665F746F, 0x70000000, 0x7368656C, 0x665F626F,
    0x74746F6D, 0, 0x7368656C, 0x665F3600,
};

extern s32 lbl_8040B2BC;

extern s32 lbl_8040B2B8;

extern s32 lbl_8040A80C;

extern s32 lbl_8040B2CC;

void DrawTopShelf(int unused);

extern s32 gShopCurrentCategory;
extern s32 lbl_80409B98;
void DrawSubItems(void);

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
extern s32 str_Assert_Podrace_NotWorking[];
extern s32 str_SourceFile_Podrace[];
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
extern f32 lbl_801AFF48[];
extern s32 lbl_80409CFC;
extern s32 lbl_8040A820;
extern s32 lbl_8040A824;
s32 NuSpecialDrawAt(s32 *, s32);
s32 NuSpecialGetDrawMtx(void *);
extern s32 lbl_80407184[];
extern PodSnd12 lbl_80407190[];
f32 AIParamToFloat(s32, s32);
s32 NuStrIStr(s32, s32 *);
extern f32 lbl_801AFF70[];
extern s32 str_Podrace_AttemptsPerIncrement[];
extern s32 str_Podrace_Increment[];
extern s32 str_Podrace_LapTime[];
extern s32 str_Podrace_MaxLapTime[];
f32 AIParamToFloat(s32, s32);
s32 NuStrIStr(s32, s32 *);
extern f32 lbl_80409D00;
extern f32 lbl_80409D04;
extern f32 lbl_80409D08;
extern f32 lbl_80409D0C;
extern f32 lbl_80409D14;
extern s32 str_Podrace_MaxTimeAvailable[];
extern s32 str_Podrace_TimeAvailable[];
extern s32 str_Podrace_TimeIncrement[];
extern s32 str_Podrace_TriggerCollapse[];
extern s32 str_Podrace_TriggerCrash[];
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
extern f32 lbl_801AFEA4[];
extern f32 lbl_801AFEA8[];
extern f32 lbl_801AFEAC[];
extern f32 lbl_803E01C4[];
extern u8 lbl_803E03C1[];
extern f32 lbl_80408E9C;
extern void *lbl_80409CF8;
extern f32 lbl_80409D10;
void DrawPlayerIconPrompts(u8, s32, f32, s32, s32, u8, s32, f32, s32, s32);
int IsShopItemBuyable(void);

int CodeMenu(MENU *menu);

s32 ItemMenu(void *);
int SubItemMenu(MENU *menu);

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
extern f32 lbl_801AFF50[];
extern f32 lbl_801AFF54[];
extern f32 lbl_801AFF58[];
extern f32 lbl_801AFF5C[];
extern f32 lbl_801AFF60[];
extern f32 lbl_801AFF64[];
extern f32 lbl_801AFF68[];
void AddGameDebris(s32, s32, s32);
void fn_80074D14(s32, s32, s32);
extern u8 lbl_804072F4[];
extern s32 lbl_80409C90;
s32 PodRaceSnipersReset();
extern f32 lbl_801AFF4C[];
extern s32 lbl_80409C98;
extern s32 lbl_8040A810;
extern s32 lbl_8040B068;
int sprintf(void *, void *, ...);
extern s32 lbl_803E04F0[];
extern u8 lbl_803EACDE[];
extern s32 lbl_804091F8;
extern s32 str_Podrace_Boost[];
s32 FindCutSceneInst(void *, s32);
s32 fn_8003AD00(void);
extern f32 lbl_801AFEA0[];
extern s32 str_Podrace_CollapsingMush[];
f32 NuFmod(f32, f32);
void Text3DEx(void *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8, u8);
void DrawPanel3DObject(f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, void *, s32);
extern f32 lbl_801AFDD0[];
extern f32 lbl_801AFDD4[];
extern f32 lbl_801AFDD8[];
extern f32 lbl_801AFDDC[];
extern f32 lbl_801AFDE0[];
extern f32 lbl_8040953C;
extern f32 lbl_80409CE8;
extern f32 lbl_80409CEC;
extern f32 lbl_80409CF0;
extern f32 lbl_8040A814;
extern f32 lbl_8040A818;
extern f32 lbl_8040A81C;
extern s32 str_Format_Int[];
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
/* .bss: retail range, address order (tools/bss_promote.py) */
s32 gShopUpdateCallbackStack[0xC / sizeof(s32)] __attribute__((section(".bss")));
s32 gShopDrawCallbackStack[0xC / sizeof(s32)] __attribute__((section(".bss")));
static u8 lbl_802E9B68[0x10] __attribute__((section(".bss")));
static u8 lbl_802E9B78[0x10] __attribute__((section(".bss")));
static u8 lbl_802E9B88[0x4] __attribute__((section(".bss")));
static u8 lbl_802E9B8C[0x4] __attribute__((section(".bss")));
static u8 lbl_802E9B90[0x4] __attribute__((section(".bss")));
static u8 lbl_802E9B94[0x4] __attribute__((section(".bss")));
static u8 lbl_802E9B98[0x18] __attribute__((section(".bss")));
static u8 lbl_802E9BB0[0x18] __attribute__((section(".bss")));
static u8 lbl_802E9BC8[0x18] __attribute__((section(".bss")));
static u8 lbl_802E9BE0[0x10] __attribute__((section(".bss")));
static u8 lbl_802E9BF0[0x10] __attribute__((section(".bss")));
static u8 lbl_802E9C00[0x4] __attribute__((section(".bss")));
static u8 lbl_802E9C04[0x4] __attribute__((section(".bss")));
static u8 lbl_802E9C08[0x4] __attribute__((section(".bss")));
static u8 lbl_802E9C0C[0x4] __attribute__((section(".bss")));
static u8 lbl_802E9C10[0xC] __attribute__((section(".bss")));
static u8 lbl_802E9C1C[0x4] __attribute__((section(".bss")));
static u8 lbl_802E9C20[0x4] __attribute__((section(".bss")));
static u8 lbl_802E9C24[0x4] __attribute__((section(".bss")));
extern f32 gShopMenuTransitionTimer;
extern s32 gShopPreviousSelection;
extern s32 gShopUpdateCallbackDepth;
extern f32 lbl_80409BE4;
extern f32 lbl_80409BE8;
extern f32 lbl_80409BFC;
extern f32 lbl_8040A7DC;
extern f32 lbl_8040A7E0;
extern f32 lbl_8040B0D4;
void DrawItemMenu2D(void);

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
s32 ProcessRacePod(void *);
extern void *gPlayerPointers[];
extern f32 lbl_80408F00;
extern s32 lbl_80409004;
extern f32 lbl_8040AFE8;
extern s8 str_Podrace_EngStartup1[];
extern s8 str_Podrace_EngStartup2[];
extern s8 str_Podrace_Go[];
extern s8 str_Podrace_Light[];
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
extern f32 lbl_801AFE14[];
extern f32 lbl_801AFE18[];
extern s32 lbl_8040B2DC;
s32 AISysFindArea(s32, void *);
s16 FindGameDebris(s32, s32 *);
s32 PARTLookupType(s32 *);
f32 NuSpecialGetOriginRadius(void *);
extern s32 str_Format_NoMine[];
extern s32 str_Podrace_Mine[];
extern s32 str_Podrace_MinePart[];
extern s32 str_Podrace_MinePop[];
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
extern f32 lbl_801AFDF8[];
extern f32 lbl_801AFDFC[];
extern f32 lbl_801AFE00[];
extern f32 lbl_801AFE04[];
extern f32 lbl_801AFE08[];
extern f32 lbl_801AFE0C[];
extern f32 lbl_801AFE10[];
extern f32 lbl_803E04B0[];
extern s32 lbl_80408F20;
extern s32 lbl_8040948C;
extern f32 lbl_80409CF4;
extern f32 lbl_8040AFA4;
s32 NuVecAdd(f32 *, f32 *, void *);
void NuVecRotateY(void *, void *, s32);
extern f32 fn_8000C038(void);
s32 CreatePodRaceMine(f32 *);
extern char MenuHeader[];
#define MENUF(o) (*(f32 *)(mh + (o)))
#define P2F4F(o) (*(f32 *)(pp + (o)))
extern f32 lbl_801AFCFC[];
extern f32 lbl_801AFD00[];
extern f32 lbl_801AFD04[];
extern f32 lbl_801AFD08[];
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

s32 memset();

s32 (*NuErrorProlog(s32 *, s32))();

s32 memset();

void LoadShelfSplines(void) {
    s16 n0;
    s16 n1;
    s16 n2;
    s32 i;
    lbl_8040A7E8 = NuSplineFind(*(void **)((s8 *)lbl_80409410 + 0x1C0), lbl_801AF754);
    lbl_8040A7EC = NuSplineFind(*(void **)((s8 *)lbl_80409410 + 0x1C0), lbl_801AF760);
    lbl_8040A7F0 = NuSplineFind(*(void **)((s8 *)lbl_80409410 + 0x1C0), lbl_801AF770);
    if (lbl_8040A7E8 != NULL && lbl_8040A7EC != NULL && lbl_8040A7F0 != NULL) {
        n0 = ((ShopSpline *)lbl_8040A7E8)->count;
        n1 = lbl_8040A7EC->count;
        n2 = lbl_8040A7F0->count;
        memset(lbl_80401810, 0, 0x54);
        memset(lbl_80401864, 0, 0x30);
        memset(lbl_80401894, 0, 0x48);
        for (i = 0; i < n0; i++) {
            lbl_80401864[i] = *(PodV12 *)(((ShopSpline *)lbl_8040A7E8)->data + i * ((ShopSpline *)lbl_8040A7E8)->stride);
        }
        for (i = 0; i < n1; i++) {
            lbl_80401810[i] = *(PodV12 *)(lbl_8040A7EC->data + i * lbl_8040A7EC->stride);
        }
        for (i = 0; i < n2; i++) {
            lbl_80401894[i] = *(PodV12 *)(lbl_8040A7F0->data + i * lbl_8040A7F0->stride);
        }
    }
}

void InitExtraList(void) {
    char buf[32];
    s32 i;

    for (i = 0; i <= 9; i++) {
        NuStrCpy(ExtraItems[i].name, lbl_803DED88[lbl_801D5994[i].nameIdx]);
        NuStrCpy(ExtraItems[i].modelName, lbl_801D5994[i].model);
        NuSpecialFind(*(void **)((s8 *)lbl_80409410 + 0x1C0), &ExtraItems[i].special, ExtraItems[i].modelName, 1);
        ExtraItems[i].id = i;
        ExtraItems[i].type = 3;
        ExtraItems[i].unlocked = 0;
        if ((lbl_803E0298.extraUnlocked >> i) & 1) {
            ExtraItems[i].unlocked = 1;
            lbl_803E0298.extraPurchased |= 1 << i;
        }
        ExtraItems[i].price = lbl_801D5994[i].price;
    }
    gShopExtraItemCount = 10;
    for (i = 0; i < gShopExtraItemCount; i++) {
        NuStrCpy(buf, GameMenu[i].name);
        NuStrCat(buf, "b");
        NuSpecialFind(*(void **)((s8 *)lbl_80409410 + 0x1C0), &lbl_804021DC[i], buf, 1);
    }
}

/* Retail .rodata 0x801AF77C..0x801AF884 (stripped/unmatched pool). */
static const u32 unk_801AF77C[66] = {
    0x73686F70, 0x5F256300, 0x48696E74, 0, 0x696E666F, 0, 0x43686172, 0,
    0x7061646D, 0x655F6765, 0x6F5F6963, 0x6F6E0000, 0x45787472, 0x61000000, 0x746F6F6C, 0x5F626F78,
    0, 0x436F6465, 0, 0x73686F70, 0x5F717565, 0x7374696F, 0x6E000000, 0x69636F6E,
    0x5F626163, 0x6B5F6E65, 0x75747261, 0x6C000000, 0x696E666F, 0x5F626C61, 0x6E6B0000, 0x746F6F6C,
    0x5F626C61, 0x6E6B0000, 0x636F6465, 0x5F626C61, 0x6E6B0000, 0x71756573, 0x74696F6E, 0x5F69636F,
    0x6E000000, 0x73686F70, 0x5F617272, 0x6F773100, 0x73686F70, 0x5F617272, 0x6F773200, 0x73686F70,
    0x5F617272, 0x6F773300, 0x73686F70, 0x5F617272, 0x6F773400, 0x73686F70, 0x5F63616D, 0,
    0x3ECCCCCD, 0x3F800000, 0, 0x3D4CCCCD, 0x3CA3D70A, 0x3F4CCCCD, 0x53686F70, 0x5F427579,
    0x43686561, 0x74000000,
};

void Shop_InitCodeChars(void) {
    char buf[16];
    s8 c;
    s32 i;

    c = 'a';
    i = 0;
    for (; c <= 'z'; c++, i++) {
        memset(buf, 0, 16);
        sprintf(buf, str_Format_ShopChar, c);
        NuSpecialFind(*(void **)((s8 *)lbl_80409410 + 0x1C0), &atoz0to9icon[i], buf, 1);
    }
    for (c = '0'; c <= '9'; c++, i++) {
        memset(buf, 0, 16);
        sprintf(buf, str_Format_ShopChar, c);
        NuSpecialFind(*(void **)((s8 *)lbl_80409410 + 0x1C0), &atoz0to9icon[i], buf, 1);
    }
}

s32 BuyShopItem(ShopItem *items, s32 index, s32 charge)
{
    ShopItem *item = (ShopItem *)((s32)(index * sizeof(ShopItem)) + (s32)items);
    u64 *purchased;

    if (item->type == 1) {
        purchased = lbl_803E0458;
    } else if (item->type == 0) {
        purchased = lbl_803E0460;
    } else if (item->type == 3) {
        purchased = NULL;
        if (index >= 0 && index <= gShopExtraItemCount) {
            lbl_803E0298.extraUnlocked |= 1U << index;
        }
    } else {
        purchased = NULL;
    }

    if (purchased != NULL) {
        purchased[index / 64] |= 1ULL << (index % 64);
    }
    if (charge) {
        lbl_803E0298.studs -= items[index].price;
    }
    items[index].unlocked = 1;
    lbl_8040A7D8 = lbl_80409BA4;
    if (charge) {
        fn_8006DCD4(str_Shop_BuyCheat, lbl_80401834);
    }
    return 1;
}

s32 SelectShopItem(ShopItem *items, s32 index) {
    s32 bought = 0;
    ShopItem *item = (ShopItem *)((s32)(index * sizeof(ShopItem)) + (s32)items);

    switch (item->type) {
    case 0:
        if (item->unlocked == 1) return 0;
        if (gTotalStudsBalance[0] < item->price) return -1;
        {
            s32 id = item->id;
            if (id >= 0) {
                if (id <= 0x84) {
                    if (!CollectIDUnlocked(id)) return -1;
                    bought = fn_800AAE44(id);
                }
            }
        }
        break;
    case 1:
        if (item->unlocked == 1) return 1;
        if (item->price == 0) return 1;
        if (gTotalStudsBalance[0] < item->price) return -1;
        bought = 1;
        break;
    case 3:
        if (lbl_803E0298.studs < item->price) return -1;
        if ((lbl_803E0298.extraPurchased >> item->id) & 1) return 0;
        bought = 1;
        lbl_803E0298.extraPurchased |= 1 << item->id;
        break;
    default:
        return -1;
    }
    if (bought) BuyShopItem(items, index, 1);
    return 1;
}

void CancelHint(void);
f32 NuCosApprox(s32);
void BlendGameCamera(void *, f32, f32);
extern s32 DrawCodeMenu3D[];
void DrawSubItemMenu2D(void);

extern s32 gShopOpenSubMenuPending;
extern s32 gShopSecretCodeBuffer;
extern s8 gShopSecretCodeCursor;
extern s32 gShopSubMenuTransitionState;
typedef struct { u8 pad0[0x72]; u8 type; u8 pad73[0x90 - 0x73]; } ShopCat;
extern ShopCat kamino_e[];
extern s32 lbl_80409C0C;
extern s32 lbl_80409C14;
extern f32 lbl_8040A7B4;
extern f32 lbl_8040A7D0;
extern s32 lbl_8040B2A4;
extern s32 str_Shop_MenuBack[];
extern s32 str_Shop_MenuMove[];
extern s32 str_Shop_MenuSelect[];

#define SHOP_CLAMP01(x) (((x) < 1.0f ? (x) : 1.0f) < 0.0f ? 0.0f : ((x) < 1.0f ? (x) : 1.0f))

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define LIMIT_TO_1(part) part = MAX(0.0f, MIN(part, 1.0f))

extern float SubNormCharPush asm("lbl_8040A7E0");
extern float SubBigCharPush asm("lbl_8040A7DC");
extern float subpush[3] asm("lbl_802E9C1C");
extern float scalenorm asm("lbl_8040A7BC");
extern float scalepicked asm("lbl_8040A7C0");
extern float scale4 asm("lbl_8040A7CC");
extern float scale3 asm("lbl_8040A7C8");
extern NUVEC SubShelfPos[SHELF_PLACES] asm("lbl_80401810");
extern float slidetimerstart asm("lbl_80409BFC");
extern float slidetimer asm("gShopMenuTransitionTimer");
extern unsigned char moveitems asm("gShopSubMenuScrollDirection");
extern float scale2 asm("lbl_8040A7C4");
extern float NuCosApprox_(int angle) asm("NuCosApprox");

static inline float ease(float part) {
    return 1.0f - (NuCosApprox_(part * NU_HALF_TURN) + 1.0f) * 0.5f;
}

int MoveSubItemsRight(int *ids, NUVEC *at, int count) {
    float t;
    int i;

    if (slidetimer <= 0.0f) {
        for (i = 0; i < SHELF_PLACES - 1; i++) {
            ids[i] = ids[i + 1];
        }
        ids[SHELF_PLACES - 1]++;
        if (ids[SHELF_PLACES - 1] >= count) {
            ids[SHELF_PLACES - 1] = 0;
        }
        for (i = 0; i < SHELF_PLACES; i++) {
            at[i] = SubShelfPos[i];
        }
        slidetimer = 0.0f;
        scale2 = scalenorm;
        scale3 = scalepicked;
        scale4 = scalenorm;
        subpush[0] = SubNormCharPush;
        subpush[1] = SubBigCharPush;
        subpush[2] = SubNormCharPush;
        moveitems = 0;
        return 1;
    } else {
        t = 1.0f - slidetimer / slidetimerstart;
        t = ease(t);
        for (i = 1; i < SHELF_PLACES; i++) {
            LIMIT_TO_1(t);
            at[i].x = SubShelfPos[i].x + (SubShelfPos[i - 1].x - SubShelfPos[i].x) * t;
            at[i].y = SubShelfPos[i].y + (SubShelfPos[i - 1].y - SubShelfPos[i].y) * t;
            at[i].z = SubShelfPos[i].z + (SubShelfPos[i - 1].z - SubShelfPos[i].z) * t;
        }
        LIMIT_TO_1(t);
        scale3 = scalepicked + (scalenorm - scalepicked) * t;
        LIMIT_TO_1(t);
        scale4 = scalenorm + (scalepicked - scalenorm) * t;
        LIMIT_TO_1(t);
        subpush[1] = SubBigCharPush + (SubNormCharPush - SubBigCharPush) * t;
        LIMIT_TO_1(t);
        subpush[2] = SubNormCharPush + (SubBigCharPush - SubNormCharPush) * t;
        return 0;
    }
}

int MoveSubItemsLeft(int *ids, NUVEC *at, int count) {
    float t;
    int i;

    if (slidetimer <= 0.0f) {
        for (i = SHELF_PLACES - 1; i > 0; i--) {
            ids[i] = ids[i - 1];
        }
        ids[0]--;
        if (ids[0] < 0) {
            ids[0] = count - 1;
        }
        for (i = 0; i < SHELF_PLACES; i++) {
            at[i] = SubShelfPos[i];
        }
        slidetimer = 0.0f;
        scale2 = scalenorm;
        scale3 = scalepicked;
        scale4 = scalenorm;
        subpush[0] = SubNormCharPush;
        subpush[1] = SubBigCharPush;
        subpush[2] = SubNormCharPush;
        moveitems = 0;
        return 1;
    } else {
        t = 1.0f - slidetimer / slidetimerstart;
        t = ease(t);
        for (i = SHELF_PLACES - 2; i >= 0; i--) {
            LIMIT_TO_1(t);
            at[i].x = SubShelfPos[i].x + (SubShelfPos[i + 1].x - SubShelfPos[i].x) * t;
            at[i].y = SubShelfPos[i].y + (SubShelfPos[i + 1].y - SubShelfPos[i].y) * t;
            at[i].z = SubShelfPos[i].z + (SubShelfPos[i + 1].z - SubShelfPos[i].z) * t;
        }
        LIMIT_TO_1(t);
        scale2 = scalenorm + (scalepicked - scalenorm) * t;
        LIMIT_TO_1(t);
        scale3 = scalepicked + (scalenorm - scalepicked) * t;
        LIMIT_TO_1(t);
        subpush[0] = SubNormCharPush + (SubBigCharPush - SubNormCharPush) * t;
        LIMIT_TO_1(t);
        subpush[1] = SubBigCharPush + (SubNormCharPush - SubBigCharPush) * t;
        return 0;
    }
}

#define BETWEEN(part, from, to) (((part) * ((to) - (from))) + (from))

extern int scrollkeyhit asm("lbl_8040A7B8");
extern float ShopNameAlpha asm("lbl_8040B0D4");
extern GameCamera GameCam asm("MenuHeader");
extern void BlendGameCamera_(GameCamera *camera, float time, float wait) asm("BlendGameCamera");
extern int lastitem asm("gShopPreviousSelection");
extern int easesubin asm("gShopSubMenuTransitionState");
extern int ExitMenu asm("gShopBackPending");
extern int PlaySfx(char *name, NUVEC *position) asm("fn_8006DCD4");
extern float hintdrawwait asm("lbl_8040A7B4");
extern int item_movesfxlock asm("gShopScrollMoveSoundLatch");
extern int MoveSubItemsRight(int *ids, NUVEC *at, int count);
extern int MoveSubItemsLeft(int *ids, NUVEC *at, int count);
extern float inoutscale asm("lbl_8040A7D0");
extern float FRAMETIME asm("lbl_80408E9C");
extern int extracount asm("gShopExtraItemCount");
extern shopitem_s ExtraItems_[] asm("ExtraItems");
extern NUVEC ExtraCurPos[SHELF_PLACES];
extern int ExtraShelfIds[SHELF_PLACES] asm("ExtraItemRingIndices");
extern int picked asm("gShopCurrentCategory");
extern int charcount asm("gShopCharacterItemCount");
extern shopitem_s CharItems[] asm("CharacterItems");
extern NUVEC CharCurPos[SHELF_PLACES] asm("CharacterCurPos");
extern int CharShelfIds[SHELF_PLACES] asm("CharacterItemRingIndices");
extern void CancelHint_(void) asm("CancelHint");
extern int HintTab[] asm("lbl_801E1894");
extern void SetHint_(int hint, int force) asm("SetHint");
extern int hintcount asm("gShopHintItemCount");
extern NUVEC HintCurPos[SHELF_PLACES];
extern shopitem_s HintItems[];
extern int HintShelfIds[SHELF_PLACES] asm("HintItemRingIndices");
extern int SelectShopItem_(shopitem_s *items, int index) asm("SelectShopItem");

static inline void SelectSubItem(void) {
    shopitem_s *items;
    int index;
    int result = 0;

    switch (picked) {
    case SHELF_HINTS:
        items = HintItems;
        index = HintShelfIds[SHELF_CHOSEN];
        break;
    case SHELF_CHARACTERS:
        items = CharItems;
        index = CharShelfIds[SHELF_CHOSEN];
        break;
    case SHELF_EXTRAS:
        items = ExtraItems_;
        index = ExtraShelfIds[SHELF_CHOSEN];
        break;
    default:
        items = 0;
        index = -1;
        break;
    }
    if (items && index != -1) {
        result = SelectShopItem_(items, index);
    }
    if (result == -1) {
        PlaySfx("Shop_NotEnufMuny", &SubShelfPos[SHELF_CHOSEN]);
    }
    if (result == 1) {
        ShopNameAlpha = 0.0f;
    }
    return result;
}

int SubItemMenu(MENU *menu) {
    int *ids;
    shopitem_s *items;
    NUVEC *at;
    int *count;
    float t;
    int started = 0;

    if (hintdrawwait > 0.0f) {
        hintdrawwait -= FRAMETIME;
        ShopNameAlpha = 0.0f;
    }
    if (ExitMenu) {
        ShopNameAlpha = 0.0f;
    }
    if (picked == SHELF_HINTS) {
        ids = HintShelfIds;
        items = HintItems;
        at = HintCurPos;
        count = &hintcount;
        if (hintdrawwait <= 0.0f && (items[ids[SHELF_CHOSEN]].bought == 1 || items[ids[SHELF_CHOSEN]].price == 0)) {
            SetHint_(HintTab[items[ids[SHELF_CHOSEN]].id], 1);
        } else {
            CancelHint_();
        }
    } else if (picked == SHELF_CHARACTERS) {
        ids = CharShelfIds;
        at = CharCurPos;
        items = CharItems;
        count = &charcount;
    } else if (picked == SHELF_EXTRAS) {
        ids = ExtraShelfIds;
        at = ExtraCurPos;
        items = ExtraItems_;
        count = &extracount;
    } else {
        ids = 0;
        items = 0;
        at = 0;
        count = 0;
    }

    if (slidetimer >= 0.0f) {
        slidetimer -= FRAMETIME;
        if (slidetimer < 0.0f) {
            ShopNameAlpha = 0.0f;
        }
    }

    if (easesubin) {
        t = 1.0f - slidetimer / slidetimerstart;
        t = ease(t);
        if (easesubin == 1) {
            t = MAX(0.0f, MIN(t, 1.0f));
            inoutscale = BETWEEN(t, 0.0f, 1.0f);
        } else if (easesubin == -1) {
            t = MAX(0.0f, MIN(t, 1.0f));
            inoutscale = BETWEEN(t, 1.0f, 0.0f);
        }
    }
    if (moveitems) {
        if (!item_movesfxlock) {
            item_movesfxlock = 1;
            PlaySfx("MenuMove", at);
        }
        if (moveitems == SHELF_MOVE_LEFT) {
            if (MoveSubItemsLeft(ids, at, *count) && items && items[ids[SHELF_CHOSEN]].kind == SHOPITEM_HINT) {
                if (items[ids[SHELF_CHOSEN]].bought == 1) {
                    SelectSubItem();
                }
            }
        } else if (moveitems == SHELF_MOVE_RIGHT) {
            if (MoveSubItemsRight(ids, at, *count) && items && items[ids[SHELF_CHOSEN]].kind == SHOPITEM_HINT) {
                if (items[ids[SHELF_CHOSEN]].bought == 1) {
                    SelectSubItem();
                }
            }
        }
    } else {
        item_movesfxlock = 0;
    }

    if (slidetimer < 0.0f) {
        int left = menu->left_held;

        easesubin = 0;
        if (left) {
            moveitems = SHELF_MOVE_LEFT;
            slidetimer = slidetimerstart;
            started = 1;
            hintdrawwait = 0.2f;
        } else if (menu->right_held) {
            moveitems = SHELF_MOVE_RIGHT;
            slidetimer = slidetimerstart;
            started = 1;
            hintdrawwait = 0.2f;
        } else if (menu->accept) {
            SelectSubItem();
        } else if (menu->cancel) {
            easesubin = -1;
            slidetimer = slidetimerstart;
            ExitMenu = 1;
            PlaySfx("MenuBack", 0);
        }
    }

    if (ExitMenu && slidetimer < 0.0f) {
        ExitMenu = 0;
        easesubin = -1;
        lastitem = -1;
        slidetimer = slidetimerstart;
        BlendGameCamera_(&GameCam, 0.5f, 0.0f);
        ShopNameAlpha = 0.0f;
        return SHOPMENU_BACK;
    }
    scrollkeyhit = started;
    return 0;
}

/* Retail .rodata 0x801AF8E4..0x801AF8F0 (stripped/unmatched pool). */
static const u32 unk_801AF8E4[3] = { 0x4D656E75, 0x53656C65, 0x63740000 };

s32 ItemMenu(void *arg0) {
    s32 prevCat = gShopCurrentCategory;

    if (gShopMenuTransitionTimer >= 0.0f) {
        lbl_8040B0D4 = 0.0f;
        gShopMenuTransitionTimer -= lbl_80408E9C;
    }
    if (gShopBackPending != 0) {
        lbl_8040B0D4 = 0.0f;
    }
    lbl_80409C0C = 0;
    CancelHint();
    lbl_8040A7B4 = 0.2f;
    if (gShopMenuTransitionTimer < 0.0f) {
        s32 left = *(s32 *)((s8 *)arg0 + 0x60);
        lbl_80409C14 = 0;
        if (left != 0) {
            gShopOpenSubMenuPending = 0;
            gShopPreviousSelection = gShopCurrentCategory;
            gShopCurrentCategory--;
            if (gShopCurrentCategory < 0) {
                gShopCurrentCategory = 0;
            } else {
                lbl_80409C0C = 1;
            }
            gShopMenuTransitionTimer = lbl_80409BFC;
            if (lbl_80409C14 == 0) {
                lbl_80409C14 = 1;
                ((s32(*)(void *, void *))fn_8006DCD4)(str_Shop_MenuMove, lbl_80401834);
            }
        } else if (*(s32 *)((s8 *)arg0 + 0x64) != 0) {
            gShopOpenSubMenuPending = 0;
            gShopPreviousSelection = gShopCurrentCategory;
            gShopCurrentCategory++;
            if (gShopCurrentCategory > 2) {
                gShopCurrentCategory = 3;
            } else {
                lbl_80409C0C = 1;
            }
            gShopMenuTransitionTimer = lbl_80409BFC;
            if (lbl_80409C14 == 0) {
                lbl_80409C14 = 1;
                ((s32(*)(void *, void *))fn_8006DCD4)(str_Shop_MenuMove, lbl_80401834);
            }
        }
        if (*(s32 *)((s8 *)arg0 + 0x68) != 0) {
            gShopPreviousSelection = gShopCurrentCategory;
            gShopMenuTransitionTimer = lbl_80409BFC;
            gShopCurrentCategory = -1;
            gShopOpenSubMenuPending = 1;
            ((s32(*)(void *, void *))fn_8006DCD4)(str_Shop_MenuSelect, NULL);
        } else if (*(s32 *)((s8 *)arg0 + 0x6C) != 0) {
            gShopPreviousSelection = gShopCurrentCategory;
            gShopMenuTransitionTimer = lbl_80409BFC;
            gShopCurrentCategory = -1;
            gShopBackPending = 1;
            ((s32(*)(void *, void *))fn_8006DCD4)(str_Shop_MenuBack, NULL);
        }
    }
    if (gShopCurrentCategory != prevCat) {
        lbl_8040B0D4 = 0.0f;
        BlendGameCamera(MenuHeader, 0.3f, 0.0f);
    }
    if (gShopMenuTransitionTimer >= 0.0f && gShopPreviousSelection != gShopCurrentCategory) {
        f32 t = gShopMenuTransitionTimer / lbl_80409BFC;
        f32 a = 1.0f - t;
        a = 1.0f - (NuCosApprox((s32)(a * 32768.0f)) + 1.0f) * 0.5f;
        t = 1.0f - (NuCosApprox((s32)(t * 32768.0f)) + 1.0f) * 0.5f;
        if (gShopPreviousSelection != -1) {
            a = SHOP_CLAMP01(a);
            ((f32 *)lbl_802E9B88)[gShopPreviousSelection] = ((f32 *)lbl_802E9B78)[gShopPreviousSelection] + (((f32 *)lbl_802E9B68)[gShopPreviousSelection] - ((f32 *)lbl_802E9B78)[gShopPreviousSelection]) * a;
            t = SHOP_CLAMP01(t);
            ((f32 *)lbl_802E9C00)[gShopPreviousSelection] = ((f32 *)lbl_802E9BF0)[gShopPreviousSelection] + (((f32 *)lbl_802E9BE0)[gShopPreviousSelection] - ((f32 *)lbl_802E9BF0)[gShopPreviousSelection]) * t;
        }
        if (gShopCurrentCategory != -1) {
            f32 ca = SHOP_CLAMP01(a);
            f32 cb;
            ((f32 *)lbl_802E9B88)[gShopCurrentCategory] = ((f32 *)lbl_802E9B68)[gShopCurrentCategory] + (((f32 *)lbl_802E9B78)[gShopCurrentCategory] - ((f32 *)lbl_802E9B68)[gShopCurrentCategory]) * ca;
            cb = SHOP_CLAMP01(t);
            ((f32 *)lbl_802E9C00)[gShopCurrentCategory] = ((f32 *)lbl_802E9BE0)[gShopCurrentCategory] + (((f32 *)lbl_802E9BF0)[gShopCurrentCategory] - ((f32 *)lbl_802E9BE0)[gShopCurrentCategory]) * cb;
        }
    }
    if (gShopOpenSubMenuPending != 0 && gShopMenuTransitionTimer <= 0.0f) {
        ShopCat *cat;
        gShopOpenSubMenuPending = 0;
        gShopCurrentCategory = gShopPreviousSelection;
        cat = &kamino_e[gShopCurrentCategory];
        if (cat->type == 2) {
            gShopUpdateCallbackStack[++gShopUpdateCallbackDepth] = (s32)gShopUpdateCallback;
            gShopSecretCodeCursor = 0;
            lbl_8040B2A4 = 0xB;
            gShopPreviousSelection = -1;
            gShopUpdateCallback = (s32)CodeMenu;
            memset(&gShopSecretCodeBuffer, 0x41, 6);
            gShopDrawCallbackStack[++gShopDrawCallbackDepth] = (s32)gShopDrawCallback;
            lbl_8040A7D0 = 0.0f;
            gShopSubMenuTransitionState = 1;
            gShopMenuTransitionTimer = lbl_80409BFC;
            gShopDrawCallback = (s32)DrawCodeMenu;
            gShopDrawAltCallback = (s32)DrawCodeMenu3D;
        } else {
            gShopSubMenuTransitionState = 1;
            lbl_8040A7D0 = 0.0f;
            gShopUpdateCallbackStack[++gShopUpdateCallbackDepth] = (s32)gShopUpdateCallback;
            gShopMenuTransitionTimer = lbl_80409BFC;
            gShopUpdateCallback = (s32)SubItemMenu;
            gShopDrawCallbackStack[++gShopDrawCallbackDepth] = (s32)gShopDrawCallback;
            gShopDrawCallback = (s32)DrawSubItemMenu2D;
            gShopDrawAltCallback = (s32)DrawSubItemMenu3D;
        }
    }
    if (gShopBackPending != 0 && gShopMenuTransitionTimer < 0.0f) {
        gShopUpdateCallback = 0;
        return 5;
    }
    return 7;
}
#undef SHOP_CLAMP01

s32 UpdateShop(void) {
    s32 z;
    s32 r;
    s32 d;
    s32 n;
    s32 o;

    if (lbl_8040B0D4 < 1.0f) {
        lbl_8040B0D4 += 2.0f * lbl_80408E9C;
        if (lbl_8040B0D4 > 1.0f) lbl_8040B0D4 = 1.0f;
    }
    lbl_8040A7E0 = lbl_80409BE4;
    lbl_8040A7DC = lbl_80409BE8;
    z = gShopUpdateCallback;
    if (z == 0) {
        gShopDrawCallbackStack[z] = z;
        gShopUpdateCallback = (s32)ItemMenu;
        gShopPreviousSelection = -1;
        gShopMenuTransitionTimer = lbl_80409BFC;
        gShopDrawCallback = DrawItemMenu2D;
        gShopUpdateCallbackStack[z] = z;
        gShopCurrentCategory = z;
        gShopUpdateCallbackDepth = z;
        gShopDrawCallbackDepth = z;
        gShopBackPending = z;
    }
    r = ((s32 (*)())gShopUpdateCallback)();
    switch (r) {
    case 5:
        d = 1;
        break;
    case 6:
        n = gShopUpdateCallbackDepth;
        o = gShopUpdateCallbackStack[n];
        gShopUpdateCallbackStack[n] = 0;
        gShopUpdateCallbackDepth = n - 1;
        gShopUpdateCallback = o;
        if (gShopUpdateCallbackDepth < 0) gShopUpdateCallbackDepth = 0;
        gShopDrawAltCallback = NULL;
        n = gShopDrawCallbackDepth;
        o = gShopDrawCallbackStack[n];
        gShopDrawCallbackStack[n] = 0;
        gShopDrawCallbackDepth = n - 1;
        gShopDrawCallback = o;
        if (gShopDrawCallbackDepth < 0) gShopDrawCallbackDepth = 0;
    default:
        d = 0;
        break;
    }
    r = 1;
    if (d == 0) r = 0;
    return r;
}

extern float pushbig asm("lbl_80409BE8");
extern signed char codecol asm("gShopSecretCodeCursor");
extern float codeshelfscale[CODE_LENGTH] asm("lbl_802E9B98");
extern float codebigscale[CODE_LENGTH] asm("lbl_802E9BB0");
extern float codemenuscale[CODE_LENGTH] asm("lbl_802E9BC8");
extern int code_movesfxlock asm("lbl_8040A79C");
extern int codecharix asm("gShopSecretCodeCharIndex");
extern int codevalid asm("gShopCodeChangedOrMatched");
extern char *cheatname asm("gShopUnlockedCodeItem");
extern float cheattimerlen asm("lbl_80409BF8");
extern float cheattimer asm("lbl_80409BF4");
extern float pickedbingtime asm("lbl_80409BA4");
extern float pickedbing asm("lbl_8040A7D8");
extern GAMESAVE Game asm("lbl_803E0298");
extern char extracheatix asm("gShopCodeEntryCount");
extern int StoryCollectCount asm("lbl_8040B054");
extern COLLECTID_s CollectIDList[] asm("lbl_801D53C8");
extern char charcheatix asm("gShopCharacterCodeCount");
extern char *codelist[MAX_CHEATCODES] asm("ShopCodeTable");
extern int NuStrCmp(char *a, char *b);
extern char usercode[CODE_LENGTH] asm("gShopSecretCodeBuffer");
extern char codechars[CODE_CHARS] asm("ShopCodeChars");
extern NUVEC CodePos[CODE_LENGTH] asm("lbl_80401894");
extern float inputtimer asm("lbl_80409C2C");
extern float code_inputtimer asm("lbl_8040A798");
extern int code_itemchanged asm("lbl_80409C28");

int CodeMenu(MENU *menu) {
    char text[CODE_LENGTH + 1];
    int i = 0;
    int index;
    int valid;
    unsigned int id;
    float t;

    if (slidetimer >= 0.0f) {
        slidetimer -= FRAMETIME;
    }
    if (code_inputtimer >= 0.0f) {
        code_inputtimer -= FRAMETIME;
    }
    code_itemchanged = 0;
    if (easesubin) {
        t = 1.0f - slidetimer / slidetimerstart;
        t = ease(t);
        if (easesubin == 1) {
            t = MAX(0.0f, MIN(t, 1.0f));
            inoutscale = BETWEEN(t, 0.0f, 1.0f);
        } else if (easesubin == -1) {
            t = MAX(0.0f, MIN(t, 1.0f));
            inoutscale = BETWEEN(t, 1.0f, 0.0f);
        }
    }
    if (slidetimer <= 0.0f) {

        codevalid = 0;
        easesubin = 0;
        if (menu->left_held) {
            lastitem = codecol;
            codecol--;
            if (codecol < 0) {
                codecol = 0;
            }
            codevalid = 0;
            if (!usercode[codecol]) {
                codecharix = 0;
            } else {
                for (i = 0; i < CODE_CHARS; i++) {
                    if (usercode[codecol] == codechars[i]) {
                        codecharix = i;
                        break;
                    }
                }
            }
            if (lastitem != codecol) {
                slidetimer = slidetimerstart;
                if (!code_movesfxlock) {
                    code_movesfxlock = 1;
                    PLAY_SFX("MenuMove", &CodePos[2]);
                }
            }
        } else if (menu->right_held) {
            lastitem = codecol;
            codecol++;
            if (codecol >= CODE_LENGTH) {
                codecol = CODE_LENGTH - 1;
            }
            if (!usercode[codecol]) {
                codecharix = 0;
            } else {
                for (i = 0; i < CODE_CHARS; i++) {
                    if (usercode[codecol] == codechars[i]) {
                        codecharix = i;
                        break;
                    }
                }
            }
            if (lastitem != codecol) {
                slidetimer = slidetimerstart;
                if (!code_movesfxlock) {
                    code_movesfxlock = 1;
                    PLAY_SFX("MenuMove", &CodePos[2]);
                }
            }
        } else if (menu->down_held) {
            if (code_inputtimer <= 0.0f || menu->down) {
                code_inputtimer = inputtimer;
                codecharix--;
                if (codecharix < 0) {
                    codecharix = CODE_CHARS - 1;
                }
                usercode[codecol] = codechars[codecharix];
                codevalid = 0;
                code_movesfxlock = 0;
            }
            if (!code_movesfxlock) {
                code_movesfxlock = 1;
                PLAY_SFX("MenuMove", &CodePos[2]);
            }
        } else if (menu->up_held) {
            if (code_inputtimer <= 0.0f || menu->up) {
                code_inputtimer = inputtimer;
                codecharix++;
                if (codecharix >= CODE_CHARS) {
                    codecharix = 0;
                }
                usercode[codecol] = codechars[codecharix];
                codevalid = 0;
                code_movesfxlock = 0;
            }
            if (!code_movesfxlock) {
                code_movesfxlock = 1;
                PLAY_SFX("MenuMove", &CodePos[2]);
            }
        }

        if (menu->accept) {
            usercode[codecol] = codechars[codecharix];
            for (i = 0; i < CODE_LENGTH; i++) {
                text[i] = usercode[i];
            }
            text[i] = 0;
            for (i = 0; i < MAX_CHEATCODES; i++) {
                if (NuStrCmp(text, codelist[i]) == 0) {
                    valid = 1;
                    codevalid = valid;
                    break;
                }
            }
            if (i < MAX_CHEATCODES) {
                PLAY_SFX(str_Shop_BuyCheat, &SubShelfPos[SHELF_CHOSEN]);

                if (i < charcheatix) {
                    id = CollectIDList[i + StoryCollectCount].id;
                    Game.unlocked[id / 32] |= 1 << (id % 32);
                    cheatname = CharItems[i].name;
                } else if (i < extracheatix) {
                    index = i + SHOP_EXTRAS;
                    index -= extracheatix;
                    Game.extras |= 1 << index;
                    ExtraItems_[index].bought = valid;
                    cheatname = ExtraItems_[index].name;
                }
                pickedbing = pickedbingtime;
                cheattimer = cheattimerlen;
            } else {
                PLAY_SFX("Shop_NotEnufMuny", &SubShelfPos[SHELF_CHOSEN]);
                cheatname = 0;
            }
        } else if (menu->cancel) {
            codevalid = 0;
            codecharix = 0;
            easesubin = -1;
            slidetimer = slidetimerstart;
            ExitMenu = 1;
        }
    } else {
        code_movesfxlock = 0;
    }

    if (slidetimer >= 0.0f) {
        float part = slidetimer / slidetimerstart;

        t = 1.0f - part;
        t = ease(t);
        part = ease(part);
        if (lastitem != -1) {
            if (easesubin == 1) {
                t = MAX(0.0f, MIN(t, 1.0f));
                codemenuscale[lastitem] = codeshelfscale[lastitem] + (codebigscale[lastitem] - codeshelfscale[lastitem]) * t;
                t = MAX(0.0f, MIN(t, 1.0f));
                subpush[2] = SubNormCharPush + (SubBigCharPush - SubNormCharPush) * t;
            } else if (easesubin == -1) {
                t = MAX(0.0f, MIN(t, 1.0f));
                codemenuscale[lastitem] = codebigscale[lastitem] + (codeshelfscale[lastitem] - codebigscale[lastitem]) * t;
                t = MAX(0.0f, MIN(t, 1.0f));
                subpush[2] = SubBigCharPush + (SubNormCharPush - SubBigCharPush) * t;
            } else {
                t = MAX(0.0f, MIN(t, 1.0f));
                codemenuscale[lastitem] = codebigscale[lastitem] + (codeshelfscale[lastitem] - codebigscale[lastitem]) * t;
                t = MAX(0.0f, MIN(t, 1.0f));
                subpush[2] = SubBigCharPush + (SubNormCharPush - SubBigCharPush) * t;
            }
        }
        if (codecol != -1) {
            if (easesubin == 1) {
                t = MAX(0.0f, MIN(t, 1.0f));
                codemenuscale[codecol] = codeshelfscale[codecol] + (codebigscale[codecol] - codeshelfscale[codecol]) * t;
                t = MAX(0.0f, MIN(t, 1.0f));
                subpush[1] = SubNormCharPush + (SubBigCharPush - SubNormCharPush) * t;
            } else if (easesubin == -1) {
                t = MAX(0.0f, MIN(t, 1.0f));
                codemenuscale[codecol] = codebigscale[codecol] + (codeshelfscale[codecol] - codebigscale[codecol]) * t;
                t = MAX(0.0f, MIN(t, 1.0f));
                subpush[1] = SubBigCharPush + (SubNormCharPush - SubBigCharPush) * t;
            } else {
                t = MAX(0.0f, MIN(t, 1.0f));
                codemenuscale[codecol] = codeshelfscale[codecol] + (codebigscale[codecol] - codeshelfscale[codecol]) * t;
                t = MAX(0.0f, MIN(t, 1.0f));
                subpush[1] = SubNormCharPush + (SubBigCharPush - SubNormCharPush) * t;
            }
        }
    } else {
        lastitem = -1;
    }
    if (ExitMenu && slidetimer < 0.0f) {
        ExitMenu = 0;
        easesubin = -1;
        lastitem = -1;
        subpush[1] = pushbig;
        slidetimer = slidetimerstart;
        ShopNameAlpha = 0.0f;
        BlendGameCamera_(&GameCam, 0.5f, 0.0f);
        return SHOPMENU_BACK;
    }
    return SHOPMENU_STAY;
}

/* Retail .rodata 0x801AF91C..0x801AF920 (stripped/unmatched pool). */
static const u32 unk_801AF91C[1] __attribute__((section(".rodata"))) = { 0x25732100 };

void DrawCodeMenu(void)
{
    char text[256];

    sprintf(text, str_Format_StringExclaim, gShopUnlockedCodeItem);
    if (lbl_80409BF4 > 0.0f && gShopUnlockedCodeItem != NULL) {
        if (lbl_80409BF4 == lbl_80409BF8) {
            lbl_80409C38 = 0;
            lbl_80409C34 = lbl_80409C30;
        }
        if (lbl_80409C34 <= 0.0f) {
            lbl_80409C38 = !lbl_80409C38;
            lbl_80409C34 = lbl_80409C30;
        }
        if (lbl_80409C38) {
            SmartTextEx(text, 0.0f, -0.5f, 1.0f, 0.75f, 0.75f, 0.75f,
                        0, 255, 255, 255, 1.0f, 1, NULL, 0, 128);
        }
        lbl_80409BF4 -= lbl_80408E9C;
        lbl_80409C34 -= lbl_80408E9C;
    }
}

extern float push4 asm("lbl_80409C48");
extern float toppush[4] asm("lbl_802E9C00");
extern float topscale[4] asm("lbl_802E9B88");
extern NUVEC ShelfPos[4] asm("lbl_80401864");
extern shopitem_s TopShelf[4] asm("kamino_e");
extern NUHSPECIAL codeblank asm("lbl_80404B8C");
extern float push3 asm("lbl_80409C44");
extern float push2 asm("lbl_80409C40");
extern float push1 asm("lbl_80409C3C");
extern int NuSpecialDrawAtAlpha(NUHSPECIAL *special, NUMTX *mtx, float opacity) asm("fn_800272A0");
extern int NuSpecialDrawAt_(NUHSPECIAL *handle, NUMTX *m) asm("NuSpecialDrawAt");
extern void NuMtxScale(NUMTX *m, NUVEC *scale);
extern void NuMtxRotateZ(NUMTX *m, int angle) asm("fn_8000E540");
extern void NuMtxRotateY(NUMTX *m, int angle) asm("fn_8000E3C0");
extern void NuMtxRotateX(NUMTX *m, int angle) asm("fn_8000E250");
extern void NuMtxSetIdentity(NUMTX *m);
extern int NuSpecialExists_(NUHSPECIAL *handle) asm("NuSpecialExists");
extern NUHSPECIAL iconback asm("lbl_80404B5C");

static inline void DrawShelfItemWithScale(shopitem_s *item, NUVEC *position, float scale, float alpha, int solid,
    float lift,
    unsigned short xrot, unsigned short yrot, unsigned short zrot, int silhouette) {
    NUMTX mtx;
    NUVEC size;

    if (item && position && NuSpecialExists_(&item->special)) {
        NuMtxSetIdentity(&mtx);
        size.z = scale;
        size.y = scale;
        size.x = scale;
        NuMtxRotateX(&mtx, xrot);
        NuMtxRotateY(&mtx, yrot);
        NuMtxRotateZ(&mtx, zrot);
        NuMtxScale(&mtx, &size);
        *(NUVEC *)&mtx._30 = *position;
        mtx._31 += lift;
        switch (item->kind) {
        case SHOPITEM_CHARACTER:
            if (solid) {
                if (!silhouette) {
                    NuSpecialDrawAt_((LEVELOBJECT *)&item->special, &mtx);
                } else {
                    NuSpecialDrawAt_((LEVELOBJECT *)&item->special1, &mtx);
                }
            } else if (!silhouette) {
                NuSpecialDrawAtAlpha((LEVELOBJECT *)&item->special, &mtx, alpha);
            } else {
                NuSpecialDrawAtAlpha((LEVELOBJECT *)&item->special1, &mtx, alpha);
            }
            break;
        default:
            if (solid) {
                NuSpecialDrawAt_((LEVELOBJECT *)&item->special, &mtx);
            } else {
                NuSpecialDrawAtAlpha((LEVELOBJECT *)&item->special, &mtx, alpha);
            }
            break;
        }
    }
}

static inline void DrawItem(NUHSPECIAL *special, NUVEC *position, float scale, float alpha, float lift,
    unsigned short xrot, unsigned short yrot, unsigned short zrot) {
    NUMTX mtx;
    NUVEC size;

    if (position && NuSpecialExists_(special)) {
        NuMtxSetIdentity(&mtx);
        size.z = scale;
        size.y = scale;
        size.x = scale;
        NuMtxRotateX(&mtx, xrot);
        NuMtxRotateY(&mtx, yrot);
        NuMtxRotateZ(&mtx, zrot);
        NuMtxScale(&mtx, &size);
        if (position) {
            *(NUVEC *)&mtx._30 = *position;
        }
        mtx._31 += lift;
        NuSpecialDrawAt_((LEVELOBJECT *)special, &mtx);
    }
}

static inline void DrawCharItemBackground(NUVEC *position, float scale, float alpha, float lift,
    unsigned short xrot, unsigned short yrot, unsigned short zrot) {
    NUMTX mtx;
    NUVEC size;

    if (position && NuSpecialExists_(&iconback)) {
        NuMtxSetIdentity(&mtx);
        size.z = scale;
        size.y = scale;
        size.x = scale;
        NuMtxRotateX(&mtx, xrot);
        NuMtxRotateY(&mtx, yrot);
        NuMtxRotateZ(&mtx, zrot);
        NuMtxScale(&mtx, &size);
        *(NUVEC *)&mtx._30 = *position;
        mtx._31 += lift;
        NuSpecialDrawAtAlpha((LEVELOBJECT *)&iconback, &mtx, alpha);
    }
}

void DrawTopShelf(int unused) {
    DrawShelfItemWithScale(&TopShelf[0], &ShelfPos[0], topscale[0], 1.0f, 1, toppush[0] + push1, 0, 0, 0, 0);
    DrawCharItemBackground(&ShelfPos[1], topscale[1], 1.0f, toppush[1] + push2, 0, 0, 0);
    DrawShelfItemWithScale(&TopShelf[1], &ShelfPos[1], topscale[1], 1.0f, 0, toppush[1] + push2, 0, 0, 0, 0);
    DrawShelfItemWithScale(&TopShelf[2], &ShelfPos[2], topscale[2], 1.0f, 1, toppush[2] + push3, 0, 0, 0, 0);
    DrawItem(&codeblank, &ShelfPos[3], topscale[3], 1.0f, toppush[3] + push4, 0, 0, 0);
    DrawShelfItemWithScale(&TopShelf[3], &ShelfPos[3], topscale[3], 1.0f, 0, toppush[3] + push4, 0, 0, 0, 0);
}

/* Retail .rodata 0x801AF934..0x801AF944 (stripped/unmatched pool). */
static const u32 unk_801AF934[4] = { 0, 0x3F800000, 0x3F000000, 0x47000000 };

extern NUHSPECIAL extrasils[SHOP_EXTRAS] asm("lbl_804021DC");
extern NUHSPECIAL toolblank asm("lbl_80404B80");
extern TIMER_s GameTimer asm("NuRndrHackWaterLevel");
extern float NuFmod_(float x, float y) asm("NuFmod");
extern COLLECTID_s *CollectIDUnlocked_(int kind) asm("CollectIDUnlocked");
extern float mytime asm("lbl_80409C54");
extern NUHSPECIAL infoblank asm("lbl_80404B74");
extern float bingsize asm("lbl_80409BA8");
extern float extrascale asm("lbl_80409BB0");
extern float charscale asm("lbl_80409BB4");
extern float hintscale asm("lbl_80409BAC");

void DrawSubItems(void) {
    float scale = 0.0f;
    float lift = 0.0f;
    float turn = 0.0f;
    shopitem_s *items = 0;
    int *list = 0;
    float base = 0.0f;
    float rest = 0.0f;
    NUVEC *positions = 0;
    float pulse;
    unsigned short angle;
    int i;

    if (pickedbing > 0.0f) {
        turn = pickedbing / pickedbingtime;
        pulse = 1.0f - turn;
        pickedbing -= FRAMETIME;
    } else {
        pickedbing = 0.0f;
        pulse = 1.0f;
    }
    pulse = ease(pickedbing);
    switch (picked) {
    case SHELF_HINTS:
        items = HintItems;
        list = HintShelfIds;
        positions = HintCurPos;
        base = hintscale;
        rest = SubNormCharPush;
        break;
    case SHELF_CHARACTERS:
        items = CharItems;
        list = CharShelfIds;
        positions = CharCurPos;
        base = charscale;
        rest = SubNormCharPush;
        break;
    case SHELF_EXTRAS:
        items = ExtraItems_;
        list = ExtraShelfIds;
        positions = ExtraCurPos;
        base = extrascale;
        rest = SubNormCharPush;
        break;
    }
    for (i = 0; i < SHELF_PLACES; i++) {

        if (moveitems == SHELF_MOVE_LEFT && i == SHELF_PLACES - 1) {
            continue;
        }
        if (moveitems == SHELF_MOVE_RIGHT && i == 0) {
            continue;
        }
        angle = 0;

        if (i < 2 || i > 4) {
            scale = base * inoutscale;
            lift = rest;
        } else if (i == 2) {
            scale = (scale2 * base) * inoutscale;
            lift = subpush[0];
        } else if (i == SHELF_CHOSEN) {
            if (pickedbing > 0.0f) {
                angle = ((-turn) * NU_TURN);
            }
            scale = (scale3 * base) * inoutscale + bingsize * pulse;
            lift = subpush[1];
        } else if (i == 4) {
            scale = (scale4 * base) * inoutscale;
            lift = subpush[2];
        }

        switch (picked) {
        case SHELF_HINTS:
            if (items[list[i]].bought == 1) {

                if (pickedbing > 0.0f) {
                    if (i == SHELF_CHOSEN) {
                        angle = angle + (NuFmod_(GameTimer.time, 4.0f) / 4.0f) * NU_TURN;
                    } else {
                        angle = (NuFmod_(GameTimer.time, 4.0f) / 4.0f) * NU_TURN;
                    }
                } else {
                    angle = (NuFmod_(GameTimer.time, 4.0f) / 4.0f) * NU_TURN;
                }
            }
            if (items[list[i]].bought == 1) {
                DrawItem(&TopShelf[0].special, &positions[i], scale, 1.0f, lift, 0, angle, 0);
            } else {
                DrawItem(&infoblank, &positions[i], scale, 1.0f, lift, 0, angle, 0);
                DrawItem(&TopShelf[3].special, &positions[i], scale, 1.0f, lift, 0, angle, 0);
            }
            break;
        case SHELF_CHARACTERS:
            angle = NuCosApprox_(NuFmod_(GameTimer.time, mytime) / mytime * NU_TURN) * 4369.0f;
            if (CollectIDUnlocked_(items[list[i]].id)) {
                if (items[list[i]].bought == 1) {
                    DrawCharItemBackground(&positions[i], scale, 1.0f, lift, 0, angle, 0);
                    DrawShelfItemWithScale(&items[list[i]], &positions[i], scale, 1.0f, 0, lift, 0, angle, 0, 0);
                } else {
                    DrawCharItemBackground(&positions[i], scale, 1.0f, lift, 0, 0, 0);
                    DrawShelfItemWithScale(&items[list[i]], &positions[i], scale, 1.0f, 0, lift, 0, 0, 0, 1);
                }
            } else {
                DrawCharItemBackground(&positions[i], scale, 0.5f, lift, 0, 0, 0);
                DrawShelfItemWithScale(&items[list[i]], &positions[i], scale, 0.5f, 0, lift, 0, 0, 0, 1);
            }
            break;
        case SHELF_EXTRAS:
            if (items[list[i]].bought == 1) {
                if (pickedbing > 0.0f) {
                    if (i == SHELF_CHOSEN) {
                        angle = angle + (NuFmod_(GameTimer.time, 4.0f) / 4.0f) * NU_TURN;
                    } else {
                        angle = (NuFmod_(GameTimer.time, 4.0f) / 4.0f) * NU_TURN;
                    }
                } else {
                    angle = (NuFmod_(GameTimer.time, 4.0f) / 4.0f) * NU_TURN;
                }
                DrawItem(&toolblank, &positions[i], scale, 1.0f, lift, 0, angle, 0);
                DrawShelfItemWithScale(&items[list[i]], &positions[i], scale, 1.0f, 1, lift, 0, angle, 0, 0);
            } else {
                DrawItem(&toolblank, &positions[i], scale, 1.0f, lift, 0, angle, 0);
                if (NuSpecialExists_(&extrasils[list[i]])) {
                    DrawItem(&extrasils[list[i]], &positions[i], scale, 1.0f, lift, 0, angle, 0);
                }
            }
            break;
        }
    }
}

extern float MAPEPISODESUBTITLEY asm("lbl_80409388");
extern float MAPEPISODETITLEY asm("lbl_80409380");
extern char *TTab[TTAB_SIZE] asm("lbl_803DED88");
extern void SmartTextEx_(unsigned char *text, float x, float y, float z, float scale_x, float scale_y, float scale_z,
    int align, unsigned char red, unsigned char green, unsigned char blue, float width, int limit, MESSAGEBOX *box,
    int measure, int alpha) asm("SmartTextEx");

void DrawItemMenu2D(void) {
    int n;

    if (ShopNameAlpha > 0.0f) {
        if (picked == SHELF_HINTS) {
            n = TXT_HINTS;
        } else if (picked == SHELF_CHARACTERS) {
            n = TXT_CHARACTERS;
        } else if (picked == SHELF_EXTRAS) {
            n = TXT_EXTRAS;
        } else {
            n = TXT_ENTER_CODE;
        }
        SmartTextEx_(TTab[n], 0.0f, (MAPEPISODETITLEY + MAPEPISODESUBTITLEY) * 0.5f, 1.0f, 0.8f, 0.8f, 0.8f, 0, 255,
            255, 255, 1.7f, 1, 0, 0,
            (int)(ShopNameAlpha * 128.0f));
    }
}

extern void CoinTotal_Draw(int total, float y, float size, int store, float opacity);

static inline FORCE_INLINE int selected_price(shopitem_s *items, int *ids) {
    switch (items[ids[SHELF_CHOSEN]].kind) {
    case SHOPITEM_CHARACTER:
        return items[CharShelfIds[SHELF_CHOSEN]].price;
    case SHOPITEM_HINT:
        return items[HintShelfIds[SHELF_CHOSEN]].price;
    case SHOPITEM_EXTRA:
        return items[ExtraShelfIds[SHELF_CHOSEN]].price;
    default:
        return items[CharShelfIds[SHELF_CHOSEN]].price;
    }
}

void DrawSubItemMenu2D(void) {
    shopitem_s *items;
    int *list;
    shopitem_s *item;
    int price = 0;
    int show = 0;
    float y;
    float size;

    if (picked == SHELF_HINTS) {
        items = HintItems;
        list = HintShelfIds;
    } else if (picked == SHELF_CHARACTERS) {
        items = CharItems;
        list = CharShelfIds;
    } else if (picked == SHELF_EXTRAS) {
        items = ExtraItems_;
        list = ExtraShelfIds;
    } else {
        items = 0;
        list = 0;
    }
    if (!items) {
        return;
    }
    item = &items[list[SHELF_CHOSEN]];

    if (items[list[SHELF_CHOSEN]].kind == SHOPITEM_CHARACTER) {
        if (items[list[SHELF_CHOSEN]].bought == 1) {
            show = 1;
            price = 0;
        } else if (CollectIDUnlocked_(items[list[SHELF_CHOSEN]].id)) {
            show = 1;
            price = 1;
        }
    } else if (items[list[SHELF_CHOSEN]].kind == SHOPITEM_HINT) {
        show = 0;
        if (items[list[SHELF_CHOSEN]].bought == 1) {
            price = 0;
        } else if (items[list[SHELF_CHOSEN]].price > 0) {
            price = 1;
        } else {
            price = 0;
        }
    } else if (items[list[SHELF_CHOSEN]].kind == SHOPITEM_EXTRA) {
        if (items[list[SHELF_CHOSEN]].bought == 1) {
            show = 1;
            price = 0;
        } else {
            show = 1;
            price = 1;
        }
    }
    if (ShopNameAlpha > 0.0f) {
        if (show) {
            if (price) {
                y = MAPEPISODETITLEY;
                size = 0.6f;
            } else {
                y = (MAPEPISODETITLEY + MAPEPISODESUBTITLEY) * 0.5f;
                size = 0.8f;
            }
            SmartTextEx_(item->name, 0.0f, y, 1.0f, size, size, size, 0, 255, 255, 255, 1.7f, 1, 0, 0,
                (int)(ShopNameAlpha * 128.0f));
        }
        if (price) {
            CoinTotal_Draw(selected_price(items, list), MAPEPISODESUBTITLEY, 1.2f, 0, ShopNameAlpha);
        }
    }
}

/* Retail .rodata 0x801AF9A8..0x801AF9B8 (stripped/unmatched pool). */
static const u32 unk_801AF9A8[4] = { 0x3F800000, 0x3F000000, 0, 0 };

int IsShopItemBuyable(void) {
    shopitem_s *item;
    int index;

    if (Game.coins >= 0) {
        switch (picked) {
        case SHELF_HINTS:
            index = HintShelfIds[SHELF_CHOSEN];
            item = &HintItems[index];
            if (item->bought != 1) {
                return 1;
            }
            break;
        case SHELF_CHARACTERS:
            index = CharShelfIds[SHELF_CHOSEN];
            item = &CharItems[index];
            if (CollectIDUnlocked_(item->id) && item->bought != 1) {
                return 1;
            }
            break;
        case SHELF_EXTRAS:
            index = ExtraShelfIds[SHELF_CHOSEN];
            item = &ExtraItems_[index];

            if ((Game.extras >> item->id) & 1) {
                if (item->bought != 1) {
                    return 1;
                }
                break;
            }
            return 0;
        }
    }
    return 0;
}

void DrawShop3D(void) {
    if (((s32 (*)()) gShopDrawAltCallback) != NULL) {
        gShopDrawAltCallback();
    }
    DrawTopShelf(gShopCurrentCategory);
}

void DrawShopPanel(void) {
    if (((s32) lbl_80409B98 != 0) && (((s32 (*)()) gShopDrawCallback) != NULL)) {
        gShopDrawCallback();
    }
}

void DrawShopPrompts(void) {
    f32 scale = lbl_801AF9A8[0];
    s32 a = -1;
    s32 b = -1;

    if (gShopUpdateCallback == (s32)ItemMenu) {
        a = 0x2D6;
        b = 0x2C5;
    } else if (gShopUpdateCallback == (s32)SubItemMenu) {
        a = 0x342;
        if (IsShopItemBuyable() == 0) {
            scale = lbl_801AF9AC[0];
        }
        b = 0x2D7;
    } else if (gShopUpdateCallback == (s32)CodeMenu) {
        a = 0x2D6;
        b = 0x2D7;
    }
    if (a != -1 || b != -1) {
        DrawPlayerIconPrompts(lbl_8040B0DC, a, scale, -1, b, lbl_8040B0DD, a, scale, -1, b);
    }
}

void GetShopCamLookPos(PodV12 *out) {
    if (gShopUpdateCallback == (s32)ItemMenu && lbl_8040A7E8 != NULL && gShopCurrentCategory != -1) {
        *out = *(PodV12 *)(*(s8 **)((s8 *)lbl_8040A7E8 + 8) + gShopCurrentCategory * *(s16 *)((s8 *)lbl_8040A7E8 + 2));
        return;
    }
    *out = *(PodV12 *)lbl_8040B0A4;
}

void DrawSubItemMenu3D(void) {
    DrawSubItems();
}

extern void *memset(void *, s32, u32);
