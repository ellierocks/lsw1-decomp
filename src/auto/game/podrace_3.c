#include "types.h"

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


































































































































































































































































































































































static const u32 unk_801AF9B8[19] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100,
};

void fn_8014BEB0(u32 alpha)
{
    u16 glyphs[132];
    f32 y;
    f32 scale;

    if (lbl_803DEE58[0] != NULL) {
        switch (lbl_8040B100) {
        case 2:
        case 6:
            y = 0.14f;
            scale = 0.5f;
            break;
        case 1:
            y = 0.125f;
            scale = 0.45f;
            break;
        case 4:
            y = 0.155f;
            scale = 0.55f;
            break;
        case 5:
            y = 0.16f;
            scale = 0.6f;
            break;
        default:
            y = lbl_80409C6C;
            scale = lbl_80409C64;
            break;
        }

        SetQFont2D();
        /* Keep the font load ahead of the float load. */
        do {
            fn_800203A4(lbl_80408C7C, lbl_80409C68);
        } while (0);
        fn_8007BD64(lbl_803DEE58[0], glyphs);
        fn_8002043C(-(lbl_80409C60 * 0.5f), y, 1.0f, scale, scale, lbl_80409C60,
                    1.0f, lbl_80408C7C, glyphs, (alpha << 24) | 0x007F5F00, 0);
    }
}

void fn_8014BFEC(s32 *arg0, void *arg1, void *arg2) {
    char sp8[0x100];
    s32 sp10C;
    volatile s32 sp108;
    s32 temp_r0;
    s32 temp_r29;
    s32 temp_r31;
    s32 temp_r3;
    s32 var_r3;
    s32 var_r9;

    temp_r29 = lbl_80408F8C;
    sp10C = temp_r29 + 0xFFC00000;
    NuStrCpy(sp8, "stuff\\");
    if ((s32) lbl_80408FE0 != 0) {
        NuStrCat(sp8, "legal");
    } else {
        temp_r31 = lbl_8040B100;
        switch (temp_r31) {                         /* irregular */
        default:
            NuStrCat(sp8, "legal_CUBE_US");
            break;
        case 1:
            NuStrCat(sp8, "legal_CUBE_french");
            lbl_80409C70 = temp_r31;
            break;
        case 2:
            NuStrCat(sp8, "legal_CUBE_english");
            lbl_80409C70 = temp_r31;
            break;
        case 3:
            NuStrCat(sp8, "legal_CUBE_italian");
            break;
        case 4:
            NuStrCat(sp8, "legal_CUBE_spanish");
            break;
        case 5:
            NuStrCat(sp8, "legal_CUBE_danish");
            break;
        case 6:
            NuStrCat(sp8, "legal_CUBE_dutch");
            break;
        case 7:
            NuStrCat(sp8, "legal_CUBE_jap");
            break;
        }
    }
    NuStrCat(sp8, ".gsc");
    sp108 = temp_r29;
    *arg0 = fn_8002A4B0(&sp10C, &sp108, sp8);
    memset(arg1, 0, 0xC);
    temp_r3 = *arg0;
    if (temp_r3 != 0) {
        NuSpecialFind(temp_r3, arg1, (s32 *) "legal", 1);
        if (NuSpecialExists(arg1) != 0) {
            *(PodStruct40 *) arg2 = *(PodStruct40 *) NuSpecialGetDrawMtx(arg1);
        }
    }
}

static const char str_Path_LegoIco[] = "stuff\\lego.ico";
static const char str_Path_LegoFont06[] = "stuff\\lego_font_06";

extern void *memset(void *, s32, u32);

void AXFXSetHooks(s32, s32, f32);
s32 Menu_Open(s32, s32, s32);
s32 NuCameraCalcFrustrumPlanes(void *);
s32 NuRndrFootPrints(s32);
s32 fn_800272A0(void *, void *, f32);
s32 fn_800274BC(s32);
s32 fn_80027564(void);
void fn_8002A3A8(s32);
s32 fn_80042E20(s32 *, s32);
s32 fn_80044D4C(void);
s32 fn_80076B94(s32);
s32 fn_8007AC0C(void);
s32 fn_8009D000(void);
s32 fn_8009D0AC(void);
s32 fn_8009D238(s32);
s32 fn_8009D414(void);
s32 ReadPads(void);
s32 fn_800B203C(s32 *);
s32 UpdateTimer(void *);
s32 fn_800E2944(void);
s32 fn_800E3300(s32 *, s32 *, s32 *);
void *memset();
extern s32 gMenuDepth;
struct pod_mtx64_s {
    s32 w[16];
};
struct pod_spec12_s {
    s32 a, b, c;
};
struct pod_e8394_s {
    s32 a, b;
    f32 unk8;
};
extern struct pod_mtx64_s lbl_801B0F08;
extern s32 lbl_803D9A58[];
extern struct pod_e8394_s lbl_803E8394;
extern s32 lbl_80408210;
extern s32 lbl_804086E8;
extern s32 lbl_80408C50;
extern s32 lbl_80408C54;
extern s32 lbl_80408E64;
extern f32 lbl_80408E98;
extern s32 lbl_80408F6C;
extern s32 lbl_80408F70;
extern void *lbl_80409128;
extern s32 lbl_80409C58;
extern f32 lbl_80409C5C;
extern s32 lbl_8040AF10;
extern void *lbl_8040AF5C;

void fn_8014C20C(void) {
    struct pod_spec12_s sp8;
    struct pod_mtx64_s sp18;
    s32 sp58;
    f32 var_f30;
    f32 var_f31;
    f32 temp_f11;
    f32 temp_f0;
    s32 temp_r3;
    s32 var_r31;
    void *temp_r23;

    var_f31 = 0.0f;
    sp58 = 0;
    memset(&sp8, 0, 0xCU);
    fn_800E3300((s32 *)str_Path_LegoFont06, &lbl_80408F6C, &lbl_80408F70);
    *(struct pod_mtx64_s *)lbl_8040AF5C = lbl_801B0F08;
    NuCameraCalcFrustrumPlanes(lbl_8040AF5C);
    temp_r23 = lbl_80409410;
    lbl_80409128 = NULL;
    lbl_80409410 = NULL;
    lbl_80408E9C = lbl_80408E98;
    var_f30 = 0.0f;
    lbl_80408C50 = 3;
    var_r31 = 0;
    lbl_80408C54 = 0;
    do {
        ReadPads();
        fn_8007AC0C();
        NuCameraCalcFrustrumPlanes(lbl_8040AF5C);
        switch (var_r31) {
        case 0:
            if (lbl_80408FE0 == 0) {
                fn_800E2944();
                if (lbl_80408E64 != 0) {
                    lbl_80408F6C = (lbl_80408F6C + 0x3F) & ~0x3F;
                    temp_r3 = fn_80042E20((s32 *)str_Path_LegoIco, lbl_80408F6C);
                    lbl_80408F6C += temp_r3;
                    lbl_80408C50 = (temp_r3 + 0x3FF) / 0x400 + 7;
                    lbl_80408C54 = 2;
                }
                var_r31 = 1;
            } else {
                fn_800E2944();
                if (lbl_80408E64 != 0) {
                    lbl_80408F6C = (lbl_80408F6C + 0x3F) & ~0x3F;
                    temp_r3 = fn_80042E20((s32 *)str_Path_LegoIco, lbl_80408F6C);
                    lbl_80408F6C += temp_r3;
                    lbl_80408C50 = (temp_r3 + 0x3FF) / 0x400 + 7;
                    lbl_80408C54 = 2;
                }
                var_r31 = 2;
                fn_8014BFEC(&sp58, &sp8, &sp18);
            }
            var_f30 = 0.0f;
            break;
        case 1:
            if (lbl_80409C58 == 0) {
                if (lbl_80408210 == 1) {
                    lbl_80409C58 = 1;
                    Menu_Open(0x3FA, 0, -1);
                }
            } else if (gMenuDepth != 0) {
                fn_800B203C(lbl_803D9A58);
            } else {
                var_r31 = 2;
                fn_8014BFEC(&sp58, &sp8, &sp18);
                var_f30 = 0.0f;
            }
            break;
        case 2:
            temp_f11 = var_f30;
            var_f30 += lbl_80408E9C;
            if (var_f30 < 0.5f) {
                var_f31 = 2.0f * var_f30;
            } else {
                temp_f0 = lbl_80409C5C - 0.5f;
                if (var_f30 < temp_f0) {
                    if (temp_f11 < 0.6f && var_f30 >= 0.6f) {
                        fn_8009D000();
                        var_f30 = lbl_80409C5C - 0.6f;
                        var_f30 -= 3.0f;
                        if (var_f30 < 0.6f) {
                            var_f30 = 0.6f;
                        }
                    }
                    var_f31 = 1.0f;
                } else if (var_f30 < lbl_80409C5C) {
                    var_f31 = 1.0f - (2.0f * (var_f30 - temp_f0));
                } else if (var_f30 < (lbl_80409C5C + 0.1f)) {
                    var_f31 = 0.0f;
                } else if (fn_8009D414() == 0) {
                    if (sp58 != 0) {
                        fn_8002A3A8(sp58);
                    }
                    var_r31 = 3;
                    var_f30 = 0.0f;
                }
            }
            break;
        case 3:
            var_f30 += lbl_80408E9C;
            if (var_f30 >= 1.8f) {
                var_r31 = 4;
            }
            break;
        }
        UpdateTimer(&lbl_803E8394);
        lbl_8040AF10 = NuFmod(lbl_803E8394.unk8, 0.2f) < 0.1f;
        if (lbl_804086E8 == 0) {
            fn_80044D4C();
        }
        if (fn_800274BC(-1) != 0) {
            AXFXSetHooks(0xB00, 0, 1.0f);
            SetQFont2D();
            switch (var_r31) {
            case 2:
                if (sp58 != 0 && NuSpecialExists(&sp8) != 0 && var_f31 > 0.0f) {
                    fn_800272A0(&sp8, &sp18, var_f31);
                }
                break;
            case 1:
                fn_80076B94(0);
                break;
            case 3:
            case 4:
                var_f31 = 2.0f * var_f30;
                if (var_f31 > 1.0f) {
                    var_f31 = 1.0f;
                }
                fn_8014BEB0((u32)(s32)(var_f31 * 128.0f));
                break;
            }
            fn_80027564();
        }
        NuRndrFootPrints(-1);
        fn_8009D238(0x78);
    } while (var_r31 != 4);
    fn_8009D0AC();
    while (fn_8009D414() != 0) {
        AXFXSetHooks(0xB00, 0, 1.0f);
        SetQFont2D();
        fn_800274BC(-1);
        fn_8014BEB0(0x80U);
        fn_80027564();
        NuRndrFootPrints(-1);
    }
    lbl_80409410 = temp_r23;
}
