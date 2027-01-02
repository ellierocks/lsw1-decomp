#include "types.h"

#include "lsw/aiscript.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/gameids.h"
#include "lsw/nucameratypes.h"
#include "lsw/nudlisttypes.h"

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
void DrawCameraPoints(SOCKSYS *sys, SOCKSPOT *place, int spacing, int kind, int count);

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
int CollideBoltStarFighter(bolt_s *bolt, starfighter_s *ship, VUVEC4 *pos, VUVEC4 *velocity);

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
void fn_801508F4(void)
{

}

extern s32 (*gShopDrawAltCallback)();

extern s32 (*gShopDrawCallback)();

s32 (*NuErrorProlog(s32 *, s32))();

s32 memset();

s32 (*NuErrorProlog(s32 *, s32))();

s32 memset();

s32 ShipDropCoins(void *arg0) {
    s32 i;
    i = 0;
    for (; i < SHOP()->count; i++) {
        if (SHOP()->pairs[i].id == ID && SHOP()->pairs[i].val == VAL) return 0;
    }
    if (i <= 0xFF) {
    SHOP()->pairs[i].id = ID; SHOP()->pairs[i].val = VAL; SHOP()->count++; return 1;
    }
    return 0;
}

#define SHIP_SOUND_RANGE 200.0f
#define IS_JEDI_LINE(line) ((line)->type == CHAR_JEDI_STARFIGHTER_RED_EP3 || (line)->type == CHAR_JEDI_STARFIGHTER_YELLOW_EP3)

extern int PlaySfx(char *name, NUVEC *position) asm("fn_8006DCD4");
extern NUCAMERA global_camera asm("lbl_80313268");
extern int PARTLookupType_(char *name) asm("PARTLookupType");
extern int AddFiniteShotPART(int type, NUVEC *position, int shots) asm("fn_80074D14");
extern int ReleaseHearts(void);
extern void AddCoins(int count, int hearts, NUVEC *position, NUVEC *direction, float unused, int player, float speed,
    float floor, GameObject_s *target, int random) asm("fn_8013CBAC");
extern int ShipDropCoins_(starfighter_s *ship) asm("ShipDropCoins");
extern void BoltDebris(bolt_s *bolt, NUVEC *positions, int which, NUVEC *direction);
extern float FRAMETIME asm("lbl_80408E9C");
extern float NuFsqrt(float x);
extern float STARFIGHTERRADIUS asm("lbl_80409B14");
extern void NuVecScale(NUVEC *out, NUVEC *v, float scale);
extern float NuVecMagSqr(NUVEC *v);
extern float NuVecDot(NUVEC *a, NUVEC *b);

static inline void vu_add(VUVEC4 *result, VUVEC4 *a, VUVEC4 *b) {
    __asm__ __volatile__("psq_l 1,0(%1),0,0\n\tpsq_l 3,0(%2),0,0\n\tpsq_l 2,8(%1),1,0\n\tpsq_l 4,8(%2),1,0\n\t"
        "ps_add 1,1,3\n\tps_add 2,2,4\n\tpsq_st 1,0(%0),0,0\n\tpsq_st 2,8(%0),1,0"
        : : "b"(result), "b"(a), "b"(b) : "fr1", "fr2", "fr3", "fr4", "memory");
}

static inline void vu_scale(VUVEC4 *result, VUVEC4 *a, float s) {
    NuVecScale((NUVEC *)result, (NUVEC *)a, s);
}

static inline float vu_square(VUVEC4 *a) {
    return NuVecMagSqr((NUVEC *)a);
}

static inline float vu_dot(VUVEC4 *a, VUVEC4 *b) {
    return NuVecDot((NUVEC *)a, (NUVEC *)b);
}

static inline void vu_sub(VUVEC4 *result, VUVEC4 *a, VUVEC4 *b) {
    __asm__ __volatile__("psq_l 1,0(%1),0,0\n\tpsq_l 3,0(%2),0,0\n\tpsq_l 2,8(%1),1,0\n\tpsq_l 4,8(%2),1,0\n\t"
        "ps_sub 1,1,3\n\tps_sub 2,2,4\n\tpsq_st 1,0(%0),0,0\n\tpsq_st 2,8(%0),1,0"
        : : "b"(result), "b"(a), "b"(b) : "fr1", "fr2", "fr3", "fr4", "memory");
}

int CollideBoltStarFighter(bolt_s *bolt, starfighter_s *ship, VUVEC4 *pos, VUVEC4 *velocity) {
    VUVEC4 offset;
    VUVEC4 path;
    VUVEC4 step;
    float a;
    float b;
    float c;
    float d;
    float root;
    float first;
    float last;
    int hit = 0;
    int count;

    vu_sub(&offset, pos, &ship->rows[3]);
    vu_sub(&path, velocity, &ship->velocity);
    a = vu_square(&path);
    b = 2.0f * vu_dot(&path, &offset);
    c = vu_square(&offset) - STARFIGHTERRADIUS;

    if (a > 0.0f) {
        d = b * b - 4.0f * a * c;
        if (d >= 0.0f) {
            root = NuFsqrt(d);
            last = (-b + root) / (2.0f * a);
            first = (-b - root) / (2.0f * a);
            if (last >= -FRAMETIME && first <= 0.0f) {
                if (first < -FRAMETIME) {
                    first = -FRAMETIME;
                }
                vu_scale(&step, &path, first);
                vu_add(pos, pos, &step);
                hit = 1;
            }
        }
    } else if (c <= 0.0f) {
        hit = 1;
    }
    if (hit) {

        if (!ship->spline || !IS_JEDI_LINE(ship->spline)) {
            BoltDebris(bolt, pos, 0, &ship->velocity);
            bolt->active = 0;
            if (ShipDropCoins_(ship)) {
                count = ship->type == -OBJ_DTF ? 500 : 1000;
            } else {
                count = 0;
            }
            AddCoins(count, ReleaseHearts(), (NUVEC *)&ship->rows[3], 0, 2.0f,
                bolt->owner ? bolt->owner->api.player_number : -1, 1.0f,
                NO_GROUND, 0, 1);
            AddFiniteShotPART(PARTLookupType_("DogBits"), (NUVEC *)&ship->rows[3], 1);
            if (((ship->rows[3].f[0] - global_camera.mtx.m[3][0]) * (ship->rows[3].f[0] - global_camera.mtx.m[3][0])) +
                ((ship->rows[3].f[1] - global_camera.mtx.m[3][1]) * (ship->rows[3].f[1] - global_camera.mtx.m[3][1])) +
                ((ship->rows[3].f[2] - global_camera.mtx.m[3][2]) * (ship->rows[3].f[2] - global_camera.mtx.m[3][2])) < SHIP_SOUND_RANGE * SHIP_SOUND_RANGE) {
                if (ship->hit_points > 0) {
                    switch (ship->type) {
                    case -OBJ_BVD:
                    case -OBJ_VD:
                        PlaySfx("Dog_DroidFighterHit", (NUVEC *)&ship->rows[3]);
                        break;
                    case -OBJ_DTF:
                        PlaySfx("Dog_TriFighterHit", (NUVEC *)&ship->rows[3]);
                        break;
                    }
                } else {
                    PlaySfx("Ep3_1_ExplosionXXL", (NUVEC *)&ship->rows[3]);
                }
            }
        }
        ship->hits++;
        return 1;
    }
    return 0;
}

#define RAIL_POINT(line, number) PLACE_OF(line, number)

extern float MovementY asm("lbl_80409B78");
extern float MovementX asm("lbl_80409B74");
extern float NuVecMag(NUVEC *v) asm("fn_8000CB50");

static inline float vu_length(VUVEC4 *a) {
    return NuVecMag((NUVEC *)a);
}

void DrawCameraPoints(SOCKSYS *sys, SOCKSPOT *place, int spacing, int kind, int count) {
    VUVEC4 corner[4];
    VUVEC4 centre;
    VUVEC4 along;
    VUVEC4 across;
    VUVEC4 dx;
    VUVEC4 dy;
    SOCK *rail;
    float first_width;
    float first_height;
    float width;
    float height;
    float shift_x;
    float shift_y;
    int i;
    int k;
    VUVEC4 *point;
    float x;
    int start;
    int end;

    if (place->rail != -1 && kind == 5) {
        rail = &sys->rails[place->rail];
        *(NUVEC *)&corner[0] = *(NUVEC *)rail->a->pts;
        *(NUVEC *)&corner[1] = *(NUVEC *)rail->b->pts;
        *(NUVEC *)&corner[2] = *(NUVEC *)rail->c->pts;
        *(NUVEC *)&corner[3] = *(NUVEC *)rail->d->pts;

        vu_add(&dx, &corner[1], &corner[2]);
        vu_sub(&dx, &dx, &corner[0]);
        vu_sub(&dx, &dx, &corner[3]);
        first_width = vu_length(&dx);
        vu_add(&dy, &corner[0], &corner[1]);
        vu_sub(&dy, &dy, &corner[2]);
        vu_sub(&dy, &dy, &corner[3]);
        first_height = vu_length(&dy);
        start = place->frame - spacing * (count >> 1);
        end = start + spacing * count;

        for (i = start; i < end; i++) {
            *(NUVEC *)&corner[0] = *RAIL_POINT(rail->a, i);
            *(NUVEC *)&corner[1] = *RAIL_POINT(rail->b, i);
            *(NUVEC *)&corner[2] = *RAIL_POINT(rail->c, i);
            *(NUVEC *)&corner[3] = *RAIL_POINT(rail->d, i);
            vu_add(&centre, &corner[0], &corner[1]);
            vu_add(&centre, &centre, &corner[2]);
            vu_add(&centre, &centre, &corner[3]);
            vu_scale(&centre, &centre, 0.25f);
            vu_add(&along, &corner[1], &corner[2]);
            vu_sub(&along, &along, &corner[0]);
            vu_sub(&along, &along, &corner[3]);
            width = vu_length(&along);
            vu_scale(&along, &along, 1.0f / width);
            vu_add(&across, &corner[0], &corner[1]);
            vu_sub(&across, &across, &corner[2]);
            vu_sub(&across, &across, &corner[3]);
            height = vu_length(&across);
            vu_scale(&across, &across, 1.0f / height);
            width = rail->cam_lateral_ratio * width / first_width;
            height = rail->cam_lateral_ratio * height / first_height;
            if (width >= 0.95f) {
                width = 0.95f;
            }
            if (height >= 0.95f) {
                height = 0.95f;
            }
            shift_x = MovementX / (1.0f - width);
            shift_y = MovementY / (1.0f - height);
            vu_scale(&dx, &along, shift_x);
            vu_scale(&dy, &across, shift_y);
            vu_sub(&corner[0], &centre, &dx);
            vu_add(&corner[0], &corner[0], &dy);
            vu_add(&corner[1], &centre, &dx);
            vu_add(&corner[1], &corner[1], &dy);
            vu_add(&corner[2], &centre, &dx);
            vu_sub(&corner[2], &corner[2], &dy);
            vu_sub(&corner[3], &centre, &dx);
            vu_sub(&corner[3], &corner[3], &dy);

            for (k = 0; k < 4; k++) {
                point = &corner[k];
            }
        }
    }
}

/* Retail .rodata 0x801AF6D0..0x801AF6D4 (stripped/unmatched pool). */
static const u32 unk_801AF6D0[1] __attribute__((section(".rodata"))) = { 0 };

void CalcSplinePointFromDist(SplineKnots *s, f32 t) {
    s32 i;
    f32 lo;
    if (t >= s->len) {
        t = 1.0f;
    } else {
        for (i = 0; i < s->n; i++) {
            if (t < s->knots[i]) {
                if (i == 0) lo = 0.0f; else lo = s->knots[i - 1];
                t = (t - lo) / (s->knots[i] - lo);
                t = ((f32)i + t) / (f32)s->n;
                break;
            }
        }
    }
    CalcSplinePoint(s, t);
}

void SpaceAudioPoint(void) {
    SetPreSeekStartPoint(*(f32 *)(*(s8 **)((s8 *)lbl_80409410 + 0x1984) + 0x6371C));
}

void SpaceResetAudioPoint(void)
{
    f32 first = gPlayer1Pointer[0]->value62c;
    f32 second;

    if (first > 435.0f || (second = gPlayer1Pointer[1]->value62c) > 435.0f) {
        SetPreSeekStartPoint(133.1f);
    } else if (first > 196.0f || second > 196.0f) {
        SetPreSeekStartPoint(59.449684f);
    } else {
        SetPreSeekStartPoint(0.0f);
    }
}

/* Retail .rodata 0x801AF6FC..0x801AF778 (stripped/unmatched pool). */
static const u32 unk_801AF6FC[3] = {
    0x40400000, 0, 0x4105C28F,
};

void fn_80146D34(void) {
    s32 i;
    for (i = 3; i >= 0; i--) {
        lbl_801E1830[i] = -1;
    }
}

void ChrisDogFightAInit(void)
{
    s32 i;
    s32 offset;
    PodraceSpaceEntry *entry;

    ResetSpaceLevel(((PodraceSpaceScene *)lbl_80409410)->space);
    for (i = 0, offset = 0; i < 256; ++i, offset += 0x530) {
        PodraceSpaceEntries *space = ((PodraceSpaceScene *)lbl_80409410)->space;
        PodraceSpaceEntries *offsetSpace = (PodraceSpaceEntries *)((u8 *)space + offset);
        offsetSpace->entries[0].word400 = 0;
    }

    if (((PodraceSpaceScene *)lbl_80409410)->level == 0x56) {
        FlightSpline_Init((s32)((PodraceSpaceScene *)lbl_80409410)->space->entries, 256);
    }

    entry = ((PodraceSpaceScene *)lbl_80409410)->space->entries;
    for (i = 0; i < 256; ++i, ++entry) {
        entry->value404 = entry->value408;
        entry->word518 = entry->word514;
    }
}

void ChrisDogFightAUpdate(void) {
    ProcessCurrentSpeed(lbl_80409410, lbl_801E184C);
    ProcessSpaceLevel((*(s32 *)((s8 *)(lbl_80409410) + (0x1984))));
    if (((s32) lbl_804093D0 == 0) && ((s32) lbl_8040B060[0] == 0) && ((s32) lbl_803E0411[0] == 0) && ((lbl_803E8420[0] >= lbl_801AF6FC[0]))) {
        SetHint(0x26A, 0);
        lbl_8040B060[0] = 1;
    }
}

void ChrisDogFightADraw(void) {
    DrawSpaceLevel(*(s32 *)((s8 *)lbl_80409410 + 0x1984));
    if (lbl_80409AE0 != 0 && lbl_8040B27C != 0) {
        DrawCameraPoints(*(s32 *)((s8 *)lbl_80409410 + 0x2DC), lbl_80409AE0, 4, 5, 8);
    }
    ((void (*)(void *))DrawBlowUps)(lbl_80409410);
}

void ChrisDogFightAReset(void) {
    ResetSpaceLevel((*(s32 *)((s8 *)(lbl_80409410) + (0x1984))));
}

void fn_80146F1C(void)
{

}

s32 ChrisExtraBoltCollision(void *arg0, void *arg1) {
    BoltVec b;
    BoltVec a;
    char *w;
    s32 i;
    s32 j;
    if (*(s32 *)((s8 *)lbl_80409410 + 0x1980) != 0) {
        w = *(char **)((s8 *)lbl_80409410 + 0x1984);
        if (w != NULL && (*(u16 *)((s8 *)arg0 + 0xE8) & 1)) {
            a = *(BoltVec *)((s8 *)arg1 + 0xC);
            b = *(BoltVec *)((s8 *)arg0 + 0x9C);
            for (i = 0; i < 8; i++) {
                if (*(s32 *)(w + 0x708 + i * 0x680) != 0) {
                    for (j = 0; j < 5; j++) {
                        if (*(s32 *)(w + 0x1F0 + i * 0x680 + j * 0x130) != 0 &&
                            CollideBoltStarFighter(arg0, w + 0xE0 + i * 0x680 + j * 0x130, &a, &b) != 0) {
                            return 1;
                        }
                    }
                }
            }
            for (j = 0; j < 96; j++) {
                if (*(s32 *)(w + 0x565E0 + j * 0x130) != 0 &&
                    CollideBoltStarFighter(arg0, w + 0x564D0 + j * 0x130, &a, &b) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void ChrisUnallocLevelStuff(void *arg0) {
    s32 old = lbl_80409AF8;
    *(s32 *)((s8 *)arg0 + 0x1984) = 0;
    if (old == *(s32 *)((s8 *)arg0 + 0x1988)) {
        lbl_80409AF8 = 0;
    }
    *(s32 *)((s8 *)arg0 + 0x1988) = 0;
}

void DrawBlowUps(void) {
    volatile s32 pad[4];
}

extern void *memset(void *, s32, u32);
