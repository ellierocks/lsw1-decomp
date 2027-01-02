#include "types.h"

#include "lsw/aiscript.h"
#include "lsw/apimenu.h"
#include "lsw/contexts.h"
#include "lsw/gametypes.h"
#include "lsw/world.h"
#include "lsw/effects.h"
#include "lsw/game.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/main.h"
#include "lsw/nucameratypes.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nutexanm.h"
#include "lsw/pad_buttons.h"
#include "lsw/rippletypes.h"

/* Retail .rodata 0x8019E608..0x8019E7D8 (stripped pools / extern-referenced strings). */
static const u32 unk_8019E608[116] = {
    0x5B544147, 0x5D000000, 0x5B545249, 0x414E474C, 0x455D0000, 0x5B545D00, 0x7E30C3BF, 0x7E7E0000,
    0x5B414354, 0x494F4E5D, 0, 0x5B535155, 0x4152455D, 0, 0x5B535D00, 0x7E30C3BB,
    0x7E7E0000, 0x5B535045, 0x4349414C, 0x5D000000, 0x5B434952, 0x434C455D, 0, 0x5B4F5D00,
    0x7E30C3BE, 0x7E7E0000, 0x5B4A554D, 0x505D0000, 0x5B43524F, 0x53535D00, 0x5B585D00, 0x7E30C3BD,
    0x7E7E0000, 0x5B544F47, 0x474C454C, 0x4546545D, 0, 0x4C000000, 0x5B544F47, 0x474C4552,
    0x49474854, 0x5D000000, 0x52000000, 0x4E6F7420, 0x696D706C, 0x656D656E, 0x7465642E, 0,
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100, 0x63686172, 0x735C6368, 0x61727374, 0x78742E66, 0x706B0000,
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E7533,
    0x642F6E75, 0x646C6973, 0x745F6765, 0x6E2E6800, 0x44697370, 0x6C617920, 0x6C697374, 0x20627566,
    0x66657220, 0x6F766572, 0x666C6F77, 0x2E000000, 0x73747566, 0x665C6C65, 0x676F6963, 0x6F6E0000,
    0x4241534C, 0x55532D32, 0x31303833, 0,
};

extern s32 lbl_80408E84;
extern s32 lbl_8040A624;

extern f32 lbl_8019EA00[];
extern f32 lbl_8019EA04[];
extern f32 lbl_8019EA08[];
extern f32 lbl_80408E9C;
extern f32 lbl_80408F00;
extern f32 lbl_80408F04;
extern s32 lbl_80408F08;
extern s32 lbl_80408F14;

s32 ReadPad(s32);
extern s32 lbl_80408FA0;

void *fn_80024C18(s32);
void fn_80024CD4(void *);
extern void *lbl_8040AF8C;

s32 fn_800CA018(s32);
extern s32 lbl_80408E84;

void *fn_80024BF0(s32);
void *fn_80024C18(s32);
void fn_80024CD4(void *);
extern void *lbl_8040AF68;
extern void *lbl_8040AF6C;
extern void *lbl_8040AF70;

s32 NuFilePakLoad(void *, void *, void *, s32);

s32 PauseGame(s32);
s32 GetMenuID(void);
s32 CutSkippable(s32);
extern f32 lbl_8019EAEC[];
extern s32 lbl_803D9A58[];
extern u8 lbl_803E028C[];
extern s32 lbl_80408EA8;
extern f32 lbl_80408F00;
extern s32 lbl_80408FE0;
extern s32 lbl_80409118;
extern s32 lbl_8040912C;
extern s32 lbl_8040913C;
extern s32 lbl_804093B0;
extern void *lbl_80409410;
extern s32 lbl_8040AFA8;
extern s32 lbl_8040AFAC;
extern s32 lbl_8040AFB0;
extern s32 lbl_8040AFB4;

void MenuReset(void);
s32 fn_8006DCD4(void *, void *);
void fn_8006DF18(void);
void RestoreGameCut(void);
void MenuRememberCursor(void *);
extern s32 gMenuDepth;
extern s32 gMenuStack[];
extern s32 lbl_8019EACC[];
extern s32 lbl_8040912C;

void AXFXSetHooks(s32, s32, f32);
void NuRndrFootPrints(s32);
s32 fn_800274BC(s32);
void fn_80027564(void);
void DrawPauseScreen(void);
extern f32 lbl_8019EB90[];
extern s32 lbl_80408ED0;

void fn_8002A3A8(s32);

extern s32 lbl_8019E714[];
extern s32 lbl_80408E88;
extern s32 lbl_80408F8C;

s32 TerrainInitEx(s32, void *, s32, s32, void *, s32, s32, s32, s32, s32);
s32 terraininit(s32, void *, s32, s32, void *, s32, s32);

void fn_8002823C(s32, s32, s32, f32, f32);
extern f32 lbl_8019EB28[];
extern s32 lbl_804093C8;

void NuPortalInit();
void NuPortalVisibility(void *);
void fn_8002933C(void *);
void fn_80043328();
void fn_80043D8C();
void edobjRenderObjects(void *);
void *memset();
/* .bss: retail range, address order (tools/bss_promote.py) */
/* Thread stacks (0x10000, 0x800) passed by top byte (&stack[size - 1]) to OSCreateThread. */
static u8 lbl_802C4EF8[0x10000] __attribute__((aligned(8), section(".bss")));
static u8 lbl_802D4EF8[0x800] __attribute__((section(".bss")));
s32 lbl_802D56F8[0x318 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802D5A10[0x318 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802D5D28[0x20 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802D5D48[0xC / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802D5D54[0x40 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802D5D94[0x4184 / sizeof(s32)] __attribute__((section(".bss")));
s8 lbl_802D9F18[0x101] __attribute__((section(".bss")));
extern s8 *lbl_80408F94;
extern s32 lbl_8040AF9C;

typedef struct PortalEnt {
    u8 pad[0x10];
    u32 b0 : 2;
    u32 vis : 1;
    u32 rest : 29;
    u8 pad2[4];
} PortalEnt;

extern u8 *lbl_80408DF0;
extern u32 lbl_80408E50;
extern s32 lbl_80408F78;
extern s32 lbl_80408F7C;
extern s32 lbl_8040AF98;

void OSResumeThread(s32 *);
void OSSuspendThread(s32 *);

s32 NuFileExists(void *);
s32 fn_80065C14(char *, s32);
void fn_8006F8A8();
int sprintf(char *, const char *, ...);
extern char lbl_8019EAB4[];

s32 NuFileExists(void *);
void fn_80068F14(char *);
void fn_800698B8();
int sprintf(char *, const char *, ...);
extern char lbl_8019EAAC[];
extern s32 lbl_803E04F0[];

void fn_80037170(void);
extern f32 lbl_8019EB94[];
extern f32 lbl_8040A63C;

extern s32 lbl_8040AFC8;
extern s32 lbl_8040AFCC;
extern s32 lbl_8040AFD0;
extern s32 lbl_8040AFD4;

s32 (*NuDebugMsgProlog(s32 *, s32))();
s32 fn_80014EC0(s32, s32 *, s32 *, s32);
extern s32 lbl_8019E9B8[];
extern s32 lbl_801BC904[];
extern s32 lbl_80408F6C;
extern s32 lbl_80408F70;
extern s32 str_AnimatedTextureScript_LoadFailed[];

s32 OSCreateThread(void *, void *, s32, void *, s32, s32, s32);
void OSInitMessageQueue(s32 *, s32 *, s32);
void OSInitSemaphore(s32 *, s32);
void OSResumeThread(s32 *);
s32 fn_8009D41C(void);
s32 fn_8009D4CC(void);
extern s32 lbl_80408E78;

void OSSendMessage(void *, void *, s32);
void OSWaitSemaphore(void *);
void *memcpy();
extern s32 lbl_80408E7C;
extern s32 lbl_80408E80;

typedef struct NetMsg {
    s32 a;
    s32 b;
    u32 flags;
    s32 pad;
    u8 data[0x408];
} NetMsg;

static inline void *PostMsg(void *a, void *b, void *src, s32 len) {
    NetMsg *m;
    void *tok;

    OSWaitSemaphore(lbl_802D5D48);
    m = &((NetMsg *)lbl_802D5D94)[lbl_80408E7C];
    tok = lbl_802D5D54[lbl_80408E7C];
    lbl_80408E80++;
    if (++lbl_80408E7C > 15) {
        lbl_80408E7C = 0;
    }
    m->a = (s32)a;
    m->b = (s32)b;
    m->flags &= 0x3FFFFFFF;
    if (src != NULL && len != 0) {
        memcpy(m->data, src, len);
    }
    OSSendMessage(lbl_802D5D28, tok, 0);
    return m;
}

void LoadWorldInfo(void *);
s32 ResetWorldInfo(void *, s32);
typedef struct LevData { u8 pad[0x32]; u32 hi : 4; u32 flag : 1; u32 lo : 3; u8 pad2[0x35]; } __attribute__((packed)) LevData;
extern LevData lbl_801DC074[];
extern u8 lbl_803DB158[];
extern s32 lbl_804093BC;
extern void *lbl_80409414;
extern s32 lbl_8040AF60;
extern s32 lbl_8040AF64;

/* The 0xF00 calls also pass a third int argument in r5. */
#define AXFXSetHooks4 ((void (*)(s32, s32, s32, f32))AXFXSetHooks)
void NuCameraCalcFrustrumPlanes(void *);
void fn_80027668(s32, s32, s32, f32);
void DrawStarField(f32);
typedef struct Mtx44Blk { s32 m[16]; } Mtx44Blk;
extern f32 lbl_8019EB24[];
extern Mtx44Blk lbl_801B0F08;
extern s32 lbl_8040A628;
extern s32 lbl_8040A62C;
extern Mtx44Blk *lbl_8040AF5C;
extern f32 lbl_8040AF74;

void NuTexReadBitmapMMEx(s32);
void fn_800140EC(s32);
void fn_80014180(s32, s32);
s32 fn_800274BC(s32);
void fn_80027564();
void fn_800275E0(s32);
void fn_80027830();
void fn_80027C00(s32, s32 *);
void fn_80027C54(s32, s32 *, s32 *);
void fn_800282E0();
void SortDebrisRenderStack();
void UpdateDebrisRenderStackPriority();
void DebrisDraw(s32, s32);
void DebrisDrawGlass();
void fn_8006EB40();
void DrawParts(s32);
void DrawWorldScenes();
void ApplyFog();
void UpdateLocatorShadows();
void DrawLocatorShadows();
void fn_800A8FF4();
void DrawGameObjects();
void fn_800AFF54();
void DrawParallax();
void DrawStarField(f32);
void fn_800B7F70();
void SetSpotLightMode();
void DrawExplosions();
void DrawLevFadeHSpecials();
void DrawLevel();
void DrawZipUpLines();
void DrawZipUps(void *);
void fn_800F9374();
void DrawStreaks();
void BurnoutApply(s32);
void DrawCutScenes();
void DrawBlowUpMiniKits(void *);
void fn_801258B4();
void fn_801259EC(void *);
void fn_80126C6C();
void DrawPickups(void *, s32, s32);
void SetLevelLights();
void SetPanelLights();
void DrawRippleSet(s32);
extern s32 MenuHeader[];
extern f32 lbl_8019EB2C[];
extern f32 lbl_8019EB30[];
extern s32 lbl_801BC964[];
extern s32 lbl_801BC9E4[];
extern s32 lbl_8038E6FC[];
extern s32 lbl_803E04C4[];
extern s32 lbl_80408EB4;
extern f32 lbl_80408FE4;
extern f32 lbl_80408FE8;
extern f32 lbl_80408FEC;
extern s32 lbl_80409698;
extern f32 lbl_80409874;
extern s32 lbl_804098D8;
extern f32 lbl_8040A640;
extern s32 lbl_8040AF78;
extern s32 lbl_8040AF7C;
extern s32 lbl_8040AFE0;
extern s32 *lbl_8040AFE4;
extern f32 lbl_8040AFE8;
extern s32 lbl_8040AFEC;

void fn_80027690(s32, s32, s32, s32, f32, f32, f32, f32, u32 *, s32);
void fn_80027868(s32, s32, s32, s32, f32, f32, f32, f32, u32, s32);
extern f32 lbl_8019EA8C[];
extern f32 lbl_8019EA90[];
extern f32 lbl_8019EA94[];
extern s32 lbl_80408F40;
extern s32 lbl_80408F44;
extern s32 lbl_80408F48;
extern s32 lbl_80408F4C;
struct main_mtl_s {
    u8 pad0[0xB8];
    u8 fb8;
    u8 fb9;
    u8 padba;
    u8 fbb;
    u8 fbc;
    u8 padbd;
    u8 fbe;
    u8 fbf;
    u8 fc0;
    u8 padc1[0x2F];
    f32 ff0;
    s32 ff4;
    s16 ff8;
};

extern struct main_mtl_s *lbl_8040A630;
extern s32 lbl_8040AD20;
extern s32 lbl_8040AD24;

typedef struct AreaEnt { s32 pad; s32 flags; u8 pad2[0x3C]; s8 lev; u8 pad3[0x63]; } AreaEnt;
extern AreaEnt lbl_801D68E0[];
extern s32 lbl_804093AC;
extern s32 lbl_80408F30;
extern s32 lbl_80408F18;
extern s32 lbl_80408ED4;

s32 OSReceiveMessage(void *, void *, s32);
s32 OSSignalSemaphore(void *);
typedef struct NetJob {
    void (*volatile run)(struct NetJob *);
    void (*volatile done)(struct NetJob *);
    u8 state;
    u8 pad1[3];
    s32 pad;
    u8 data[0x408];
} NetJob;

s32 qrand();
extern f32 lbl_8019E9F8[];
extern f32 lbl_8019E9FC[];
extern s32 lbl_80408F0C;
extern s32 lbl_80408F10;

void NuStrCpy(char *, char *);
s32 NuStrICmp(char *, char *);
extern char lbl_8019E608[];
extern char lbl_8019E610[];
extern char lbl_8019E61C[];
extern char lbl_8019E620[];
extern char lbl_8019E628[];
extern char lbl_8019E634[];
extern char lbl_8019E640[];
extern char lbl_8019E644[];
extern char lbl_8019E64C[];
extern char lbl_8019E658[];
extern char lbl_8019E664[];
extern char lbl_8019E668[];
extern char lbl_8019E670[];
extern char lbl_8019E678[];
extern char lbl_8019E680[];
extern char lbl_8019E684[];
extern char lbl_8019E68C[];
extern char lbl_8019E69C[];
extern char lbl_8019E6A0[];
extern char lbl_8019E6B0[];

struct main_object_context_s {
    u8 pad0[0x6c];
    u32 flags;
};

struct main_object_slot_s {
    struct main_object_context_s *obj;
    u8 pad4[0x20];
    u8 state;
    u8 pad25[0x37];
};

struct main_player_sub_s {
    u8 pad0[0x61C];
    s32 *f61c;
    u8 pad620[0xD8];
    f32 f6f8;
    u8 pad6fc[0x68];
    f32 f764;
};

struct main_player_s {
    u8 pad0[0x90];
    u8 f90[0x17C];
    s32 f20c;
    u8 pad210[0xCDC];
    struct main_player_sub_s *sub;
};

s32 Menu_Open(s32, s32, s32);
s32 fn_80044FD4(void);
s32 fn_8006DEE4(s32);
s32 PauseGameCut(void);
s32 ResetTimer(s32 *, f32);
s32 MapResetPanel(void);

extern struct main_player_s *gPlayer1Pointer[];
extern struct main_player_s *gPlayerPointers[]; /* gPlayer1Pointer + 4 */
extern s32 lbl_8019EABC[];
extern s32 lbl_803E0108[];
extern s32 lbl_80408BF0;
extern s32 lbl_80408C48;
extern s32 lbl_80408F98;
extern f32 lbl_8040902C;
extern f32 lbl_80409578;
extern f32 lbl_8040AFA0;
extern f32 lbl_8040AFA4;

struct main_tex_s {
    s32 type;
    s32 width;
    s32 height;
    s32 pad[3];
};

s32 fn_80024F10(struct main_tex_s *);
void fn_80033FC8();
void fn_8007BF60(void);

extern s32 lbl_80408F20;
extern s32 lbl_80408F28;
extern struct main_mtl_s *lbl_8040A634;
extern struct main_mtl_s *lbl_8040A638;

void fn_80025C38(s32, s32, s32, s32, s32, struct main_mtl_s *);
extern f32 lbl_80408F34;
extern f32 lbl_80408F38;

struct main_pad_s {
    u8 pad0[0x5C];
    s32 f5c;
    s32 f60;
    s32 f64;
    u8 pad68[0x0F];
    u8 lx;
    u8 ly;
    u8 rx;
    u8 ry;
};

struct main_input_slot_s {
    struct main_pad_s *pad;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    u8 f24;
    u8 pad25[0x37];
};

struct main_area_info_s {
    s32 f00;
    s32 flags;
};

struct main_world_s {
    u8 pad0[0x198];
    s32 f198;
    s32 f19c;
    u8 pad1a0[0x08];
    struct main_area_info_s *f1a8;
};

s32 fn_800395E8(struct main_pad_s *);
extern struct main_pad_s *lbl_80408EB8;
extern s32 lbl_80409128;

struct main_load_req_s {
    s32 *arg1;
    s32 val;
    char path[0x200];
};

static inline void *main_enqueue_msg(s32 arg0, s32 arg1, void *src, s32 len)
{
    NetMsg *m;
    void *tok;

    OSWaitSemaphore(lbl_802D5D48);
    m = &((NetMsg *)lbl_802D5D94)[lbl_80408E7C];
    tok = (void *)lbl_802D5D54[lbl_80408E7C];
    lbl_80408E80++;
    if (++lbl_80408E7C > 15) {
        lbl_80408E7C = 0;
    }
    m->a = arg0;
    m->b = arg1;
    m->flags &= 0x3FFFFFFF;
    if (src != NULL && len != 0) {
        memcpy(m->data, src, len);
    }
    OSSendMessage(lbl_802D5D28, tok, 0);
    return tok;
}

struct main_menu_hdr_s {
    u8 pad0[0x40];
    Mtx44Blk mtx;
};

struct __attribute__((packed)) main_menu_entry_s {
    u8 pad0[0x14];
    s16 f14;
    u8 pad16[0xCA];
};

struct main_area_upd_s {
    s32 f00;
    s32 flags;
    u8 pad08[0x1C];
    void (*update)(void);
};

struct main_world_upd_s {
    u8 pad0[0x198];
    s32 f198;
    u8 pad19c[0x0C];
    struct main_area_upd_s *f1a8;
    u8 pad1ac[0x14];
    s32 f1c0;
    u8 pad1c4[0x124];
    s32 f2e8;
    u8 pad2ec[0x284];
    s32 f570;
    s32 f574;
    s32 f578;
    u8 pad57c[0x19C];
    s32 f718;
    s32 f71c;
    s32 f720;
    s32 f724;
    s32 f728;
    s32 f72c;
    s32 f730;
    s32 f734;
    s32 f738;
    s32 f73c;
    s32 f740;
    s32 f744;
    s32 f748;
    u8 pad74c[0x14];
    s32 f760;
};

void DoInput(void);

void NuTexAnimSetSignals(s32);
void UpdateBolts(void);
void NextCutScene(void);
void fn_80015EFC(void);
void fn_80024BB8(f32, s32);
void fn_80027BF8(s32);
void fn_80027D2C(s32);
void fn_80029050(s32, f32);
void fn_80030A0C(f32);
void fn_80030A20(void);
void NuFadeObjUpdateArray(void **);
void fn_800434C8(void **);
void fn_80044D4C(void);
void fn_80044F6C(s32, s32);
void fn_80045000(f32);
void fn_8004504C(u8, s32);
void fn_800451B4(s32);
void fn_8004D4D0(void);
void TerrainPlatformNewUpdate(void);
void Debris(s32);
void fn_80064E6C(f32);
void fn_80066524(f32);
void fn_8006D69C(f32);
void fn_80071848(s32, f32);
void fn_8007373C(f32);
void PlayerRumble(struct main_player_s *);
void fn_800AD4C4(void *, struct main_player_s *);
void SetCameraMatrices(void);
void fn_800B203C(void *);
void GameTiming(void);
void GameDisplaySettings(s32 *);
void UpdateStarField(f32);
void UpdateExplosions(void);
void fn_800CC0F8(void);
void UpdateLevel(void);
void fn_800D0964(void);
void UpdateGameObjects(void);
void GameObjectToCameraDistances(void);
void UpdateHints(void);
void UpdateRepeatSfx(void);
void ProcessMusicChanges(void);
void fn_800E631C(void);
void fn_800E6504(void);
void UpdateTransfers(void);
void ShoveObjectSysReset(void);
void UpdateZipUps(struct main_world_upd_s *);
void UpdateObstacleChains(struct main_world_upd_s *);
void UpdateObstacles(struct main_world_upd_s *);
void fn_801070BC();
void CheckDoorTriggers(struct main_world_upd_s *);
void UpdateGadgets(struct main_world_upd_s *);
void fn_8010859C(s32);
void UpdateTubes(struct main_world_upd_s *);
void DebrisKillPlayers(void);
void UpdateStreaks(f32);
void BurnoutUpdate(struct main_area_upd_s *, s32);
void UpdateCutScenes();
void UpdateCutBorders(void);
void fn_8012228C(struct main_world_upd_s *);
void fn_801275D4(struct main_world_upd_s *);
void GameAISysStartFrame(s32);
void AIPathCnxControlSysUpdate(s32);
void fn_8013E4DC(struct main_world_upd_s *, s32, s32);
void UpdateCoinPanel(struct main_player_s *);
void UpdateTurretSys(s32, f32);
void UpdateRippleSet(s32);

extern u8 lbl_803E029C[];
extern u8 lbl_803E029D[];
extern u8 lbl_803E04B9[];
extern s32 lbl_804086E8;
extern s32 lbl_80408EFC;
extern f32 lbl_80408F9C;
extern s32 lbl_80408FC4;
extern f32 lbl_80409734;
extern f32 lbl_80409A28;
extern f32 lbl_80409A2C;
extern s32 lbl_8040A628;
extern f32 lbl_8040AFD8[];

void NuCameraGet(void *);
f32 NuSinApprox(s32);
f32 fn_8000ED40(f32);
void SmartTextEx(char *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8, f32, s32, void *, s32, s32);
void Text3D(void *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8);
void SetQFont2D(void);
void DrawPlayerIcon(s32, f32, f32, f32, s32, f32, f32, f32, s32);
void fn_800E2BA4(s32, s32 *, char **, s32 *, s32 *);
void fn_8014BEB0(s32);

extern char *lbl_803DED88[];
extern f32 lbl_80408E98;
extern f32 lbl_80408EDC;
extern f32 lbl_80408EE0;
extern f32 lbl_80408EE4;
extern s32 lbl_80408EE8;
extern s32 lbl_80409074[];
extern s32 lbl_804094EC;

s32 fn_8009CD4C(char *name, char *out) {
    if (NuStrICmp(name, lbl_8019E608) == 0 || NuStrICmp(name, lbl_8019E610) == 0 || NuStrICmp(name, lbl_8019E61C) == 0) {
        NuStrCpy(out, lbl_8019E620);
        return 1;
    }
    if (NuStrICmp(name, lbl_8019E628) == 0 || NuStrICmp(name, lbl_8019E634) == 0 || NuStrICmp(name, lbl_8019E640) == 0) {
        NuStrCpy(out, lbl_8019E644);
        return 1;
    }
    if (NuStrICmp(name, lbl_8019E64C) == 0 || NuStrICmp(name, lbl_8019E658) == 0 || NuStrICmp(name, lbl_8019E664) == 0) {
        NuStrCpy(out, lbl_8019E668);
        return 1;
    }
    if (NuStrICmp(name, lbl_8019E670) == 0 || NuStrICmp(name, lbl_8019E678) == 0 || NuStrICmp(name, lbl_8019E680) == 0) {
        NuStrCpy(out, lbl_8019E684);
        return 1;
    }
    if (NuStrICmp(name, lbl_8019E68C) == 0) {
        NuStrCpy(out, lbl_8019E69C);
        return 1;
    }
    if (NuStrICmp(name, lbl_8019E6A0) == 0) {
        NuStrCpy(out, lbl_8019E6B0);
        return 1;
    }
    return 0;
}

void fn_8009CF2C(void)
{

}

void fn_8009CF30(void) {
    if (lbl_80409414 == lbl_80409410) {
        s32 i = lbl_804093C8;
        s32 ok = 1;
        if (i != -1) {
            LevData *p = &lbl_801DC074[i];
            ok = !p->flag;
        }
        if (ok) {
            u8 *w = lbl_803DB158;
            if (lbl_80409414 == w) {
                w += 0x1E18;
            }
            lbl_80409414 = w;
        }
    }
    if (ResetWorldInfo(lbl_80409414, lbl_8040AF60) != 0) {
        lbl_8040AF64 = lbl_8040AF60;
        LoadWorldInfo(lbl_80409414);
    }
    {
        s32 *cur = lbl_80409414;
        lbl_8040AF64 = -1;
        if (cur[0x64] != 0) {
            lbl_804093BC = 1;
        }
    }
}

void fn_8009CFF0()
{

}

void fn_8009CFF4()
{

}

s32 fn_8009CFF8(void)
{
    return 0;
}

void fn_8009D504(void *arg0);
void fn_8009D540(void);
void fn_8009D550(void);
void fn_8009D57C(void);

void fn_8009D000(void) {
    PostMsg(fn_8009D550, fn_8009D540, NULL, 0);
}

void fn_8009D0AC(void) {
    PostMsg(fn_8009D57C, fn_8009D540, NULL, 0);
}

s32 fn_8009D158(void)
{
    return lbl_8040A624;
}

void *fn_8009D160(s32 arg0, s32 arg1, void *src, s32 len) {
    NetMsg *m;
    void *tok;

    OSWaitSemaphore(lbl_802D5D48);
    m = &((NetMsg *)lbl_802D5D94)[lbl_80408E7C];
    tok = lbl_802D5D54[lbl_80408E7C];
    lbl_80408E80++;
    if (++lbl_80408E7C > 15) {
        lbl_80408E7C = 0;
    }
    m->a = arg0;
    m->b = arg1;
    m->flags &= 0x3FFFFFFF;
    if (src != NULL && len != 0) {
        memcpy(m->data, src, len);
    }
    OSSendMessage(lbl_802D5D28, tok, 0);
    return m;
}

void fn_8009D238(void)
{

}

void fn_8009D23C(void) {
    s32 i;

    if (lbl_80408E78 == 0) {
        lbl_80408E78 = 1;
        OSCreateThread(lbl_802D56F8, fn_8009D41C, 0, &lbl_802C4EF8[0xFFFF], 0x10000, 0x14, 0);
        OSCreateThread(lbl_802D5A10, fn_8009D4CC, 0, &lbl_802D4EF8[0x7FF], 0x800, 0x14, 0);
        OSInitMessageQueue(lbl_802D5D28, lbl_802D5D54, 0x10);
        OSInitSemaphore(lbl_802D5D48, 0x10);
        OSResumeThread(lbl_802D5A10);
        for (i = 15; i >= 0; i--) {
            lbl_802D5D54[i] = i;
        }
    }
}

s32 fn_8009D320(char *arg0, s32 *arg1, s32 *arg2)
{
    struct main_load_req_s req;
    s32 val = *arg2;

    NuStrCpy(req.path, arg0);
    req.arg1 = arg1;
    req.val = val;
    lbl_80408E84++;
    main_enqueue_msg((s32)fn_8009D504, (s32)fn_8009D540, &req, sizeof(req));
    return *arg1;
}

s32 fn_8009D414(void)
{
    return lbl_80408E84;
}

s32 fn_8009D41C(void) {
    s32 idx;

    for (;;) {
        OSReceiveMessage(lbl_802D5D28, &idx, 1);
        lbl_8040A624 = (s32)&((NetJob *)lbl_802D5D94)[idx];
        if ((NetJob *)lbl_8040A624 != NULL) {
            ((NetJob *)lbl_8040A624)->state |= 0x80;
            if (((NetJob *)lbl_802D5D94)[idx].run != NULL) {
                ((NetJob *)lbl_802D5D94)[idx].run((NetJob *)lbl_8040A624);
            }
            if (((NetJob *)lbl_8040A624)->done != NULL) {
                ((NetJob *)lbl_8040A624)->done((NetJob *)lbl_8040A624);
            }
            lbl_8040A624 = 0;
        }
        OSSignalSemaphore(lbl_802D5D48);
        lbl_80408E80--;
    }
}

s32 fn_8009D4CC(void) {
    u8 buf[0x28];
    OSResumeThread(lbl_802D56F8);
    OSSuspendThread(lbl_802D5A10);
    return 0;
}

void fn_8009D504(void *arg0) {
    s32 sp8;

    sp8 = (*(s32 *)((s8 *)(arg0) + (0x14)));
    NuFilePakLoad((s8 *)arg0 + 0x18, *(void **)((s8 *)arg0 + 0x10), &sp8, 0);
}

void fn_8009D540(void)
{
    lbl_80408E84 = (lbl_80408E84 + -1);
}

void fn_8009D550(void)
{
  s32 new_var;
  s32 temp_r9;
  temp_r9 = lbl_80408E84 + 1;
  lbl_80408E84 = temp_r9;
  fn_800CA018(new_var);
  new_var = temp_r9;
}

void fn_8009D57C(void) {
    volatile s32 sp8;
    s32 spC;

    lbl_80408E84++;
    spC = lbl_80408F8C - 0x100000;
    sp8 = lbl_80408F8C;
    lbl_80408E88 = NuFilePakLoad(lbl_8019E714, &spC, (s32 *)&sp8, 4);
}

void fn_8009D5D0(char *arg0, s32 arg1, f32 farg0)
{
    u8 cam[0x68];
    s32 a[16];
    s32 b[16];
    char *lines[4];
    s32 idx;
    f32 cur;
    f32 target;
    f32 step;
    s32 i;

    if (arg1 == 0) {
        cur = 0.0f;
        target = 1.0f;
    } else {
        cur = 1.0f;
        target = 0.0f;
    }
    if (farg0 == 0.0f) {
        farg0 = 0.1f;
    }
    step = lbl_80408E98 / fn_8000ED40(farg0);
    while (cur != target) {
        if (lbl_80408EE8 == 0) {
            if (cur > target) {
                cur -= step;
                if (cur < target) {
                    cur = target;
                }
            } else if (cur < target) {
                cur += step;
                if (cur > target) {
                    cur = target;
                }
            }
        }
        if (fn_800274BC(-1) != 0) {
            AXFXSetHooks(0xB00, 0, 1.0f);
            NuCameraGet(cam);
            NuCameraCalcFrustrumPlanes((Mtx44Blk *)cam);
            SetQFont2D();
            if (arg0 != NULL) {
                if (NuStrICmp(arg0, "icons") == 0) {
                    f32 x;
                    if (arg1 == 0) {
                        f32 start = lbl_80408EDC + 0.25f;
                        x = ((lbl_80408EDC - start) * NuSinApprox((s32)(cur * 16384.0f))) + start;
                    } else {
                        x = lbl_80408EDC;
                    }
                    lbl_804094EC = 1;
                    DrawPlayerIcon(lbl_80409074[0], -x, lbl_80408EE0, 0.0f, 0xC9, lbl_80408EE4, cur, cur, 1);
                    lbl_804094EC = 1;
                    DrawPlayerIcon(lbl_80409074[1], x, -lbl_80408EE0, 0.0f, 0xC8, lbl_80408EE4, cur, cur, 1);
                } else if (NuStrICmp(arg0, "crawl") == 0 && lbl_804093C8 != -1) {
                    f32 y = 0.75f;
                    fn_800E2BA4(lbl_804093C8, &idx, lines, a, b);
                    for (i = 0; i < 4; i++) {
                        if (lines[i] != NULL) {
                            Text3D(lines[i], 0.0f, y, 1.0f, 0.5f, 0.5f, 0.5f, 0, 0, 0xBF, 0xFF);
                            y -= 0.15f;
                        }
                    }
                    for (i = 0; i < 5; i++) {
                        if (lbl_803DED88[idx] != NULL) {
                            SmartTextEx(lbl_803DED88[idx], -0.85f, y, 1.0f, 0.5f, 0.5f, 0.5f, 3, 0, 0xBF, 0xFF, 1.7f, 3, NULL, 0, 0x80);
                            y -= 0.4f;
                        }
                        idx++;
                    }
                } else if (arg0 == lbl_803DED88[0xD0 / 4]) {
                    fn_8014BEB0((s32)(cur * 128.0f));
                } else {
                    Text3D(arg0, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, (u8)(s32)(cur * 0.0f), (u8)(s32)(cur * 191.0f), (u8)(s32)(cur * 255.0f));
                }
            }
            fn_80027564();
        }
        NuRndrFootPrints(-1);
    }
}

/* Retail .rodata 0x8019E820..0x8019EA20 (stripped pools / extern-referenced strings). */
static const u32 unk_8019E820[128] = {
    0x6174735C, 0x706C6179, 0x382E6174, 0x73000000, 0x6174735C, 0x73696469, 0x75732E61, 0x74730000,
    0x6174735C, 0x73656275, 0x6C626173, 0x706F642E, 0x61747300, 0x6174735C, 0x71756964, 0x69652E61,
    0x74730000, 0x6174735C, 0x6C696768, 0x74656E69, 0x6E67312E, 0x61747300, 0x6174735C, 0x686F6C6F,
    0x6772616D, 0x6E6F6973, 0x652E6174, 0x73000000, 0x6174735C, 0x686F6C6F, 0x6772616D, 0x312E6174,
    0x73000000, 0x6174735C, 0x68656C70, 0x6F62692E, 0x61747300, 0x6174735C, 0x67617367, 0x616E6F73,
    0x706F642E, 0x61747300, 0x6174735C, 0x636F6E74, 0x726F6C2E, 0x61747300, 0x6174735C, 0x636F696E,
    0x5F706175, 0x73652E61, 0x74730000, 0x6174735C, 0x636F696E, 0x2E617473, 0, 0x6174735C,
    0x626F6F73, 0x74342E61, 0x74730000, 0x6174735C, 0x626F6F73, 0x74332E61, 0x74730000, 0x6174735C,
    0x626F6F73, 0x74322E61, 0x74730000, 0x6174735C, 0x626F6F73, 0x74312E61, 0x74730000, 0x6174735C,
    0x626C696E, 0x6B5F3033, 0x2E617473, 0, 0x6174735C, 0x626C696E, 0x6B5F3032, 0x2E617473,
    0, 0x6174735C, 0x626C696E, 0x6B5F3031, 0x2E617473, 0, 0x6174735C, 0x616E616B,
    0x696E6B69, 0x6C6C696E, 0x672E6174, 0x73000000, 0x6174735C, 0x616E616B, 0x696E626F, 0x77732E61,
    0x74730000, 0x6174735C, 0x616E616B, 0x696E7370, 0x6F642E61, 0x74730000, 0x6E67635F, 0x6F626A2F,
    0x2E2E2F6D, 0x61696E2E, 0x63000000, 0x556E6162, 0x6C652074, 0x6F206C6F, 0x61642061, 0x6E696D61,
    0x74656420, 0x74657874, 0x75726520, 0x73637269, 0x70742022, 0x25732200, 0x40000000, 0x3F800000,
    0x3F800000, 0xBDCCCCCD, 0, 0, 0x43300000, 0x80000000, 0x3DCCCCCD, 0x3F800000,
};

void CreateFadeMtl(void)
{
  void *temp_r3;
  void *temp_r3_2;
  void *temp_r3_3;
  temp_r3 = fn_80024BF0(1);
  lbl_8040AF68 = temp_r3;
  *((s8 *) (((s8 *) temp_r3) + 0xBE)) = 3;
  *((s8 *) (((s8 *) lbl_8040AF68) + 0xB9)) = 1;
  *((s8 *) (((s8 *) lbl_8040AF68) + 0xBF)) = 2;
  *((s8 *) (((s8 *) lbl_8040AF68) + 0xBB)) = 1;
  *((s8 *) (((s8 *) lbl_8040AF68) + 0xBC)) = 1;
  *((s8 *) (((s8 *) lbl_8040AF68) + 0xC0)) = 1;
  *((s8 *) (((s8 *) lbl_8040AF68) + 0xB8)) = 3;
  fn_80024CD4(lbl_8040AF68);
  temp_r3_2 = fn_80024BF0(1);
  lbl_8040AF6C = temp_r3_2;
  *((s8 *) (((s8 *) temp_r3_2) + 0xBE)) = 3;
  *((s8 *) (((s8 *) lbl_8040AF6C) + 0xB9)) = 1;
  *((s8 *) (((s8 *) lbl_8040AF6C) + 0xBF)) = 2;
  *((s8 *) (((s8 *) lbl_8040AF6C) + 0xBB)) = 1;
  *((s8 *) (((s8 *) lbl_8040AF6C) + 0xBC)) = 1;
  *((s8 *) (((s8 *) lbl_8040AF6C) + 0xC0)) = 1;
  *((s8 *) (((s8 *) lbl_8040AF6C) + 0xB8)) = 1;
  fn_80024CD4(lbl_8040AF6C);
  temp_r3_3 = fn_80024C18(1);
  lbl_8040AF70 = temp_r3_3;
  *((s8 *) (((s8 *) temp_r3_3) + 0xBE)) = 3;
  *((s8 *) (((s8 *) lbl_8040AF70) + 0xB9)) = 1;
  *(((s8 *) lbl_8040AF70) + 0xBF) = 2;
  *((s8 *) (((s8 *) lbl_8040AF70) + 0xBB)) = 1;
  *((s8 *) (((s8 *) lbl_8040AF70) + 0xBC)) = 1;
  *((s8 *) (((s8 *) lbl_8040AF70) + 0xC0)) = 1;
  *((s8 *) (((s8 *) lbl_8040AF70) + 0xB8)) = 1;
  temp_r3_3 = lbl_8040AF70;
  *((s16 *) (((s8 *) temp_r3_3) + 0xF8)) = 0x64;
  fn_80024CD4(temp_r3_3);
}

void FadeOut(void) {
    s32 r;

    do {
        r = 1 << (qrand() / 0x4000);
        lbl_80408F0C = r;
    } while (r == lbl_80408F10);
    lbl_80408F10 = r;
    lbl_80408F04 = lbl_8019E9F8[0];
    if (lbl_8040913C != -1 ||
        (lbl_804093B0 != -1 &&
         ((lbl_804093C8 != -1 && lbl_801D68E0[lbl_804093B0].lev == lbl_804093C8) ||
          (lbl_801D68E0[lbl_804093AC].flags & 0x4000)))) {
        lbl_80408F00 = lbl_8019E9FC[0];
        if (lbl_801D68E0[lbl_804093AC].flags & 0x4000) {
            if (lbl_804093B0 == 0x7D) {
                lbl_80408F18 = 1;
                lbl_80408F14 = 0;
                return;
            }
            if (lbl_804093B0 == 0x7B) {
                lbl_80408F18 = 0;
                lbl_80408F14 = 0;
                return;
            }
        }
        lbl_80408F18 = 0;
        lbl_80408F14 = 1;
    }
}

void UpdateFade(void) {
    f32 temp_f0;
    f32 temp_f11;
    s32 var_r0;

    temp_f11 = lbl_80408F00;
    temp_f0 = (lbl_80408F04 * lbl_80408E9C) + temp_f11;
    lbl_80408F00 = temp_f0;
    if (temp_f0 > lbl_8019EA00[0]) {
        lbl_80408F00 = lbl_8019EA00[0];
    } else if (temp_f0 < lbl_8019EA04[0]) {
        lbl_80408F00 = lbl_8019EA04[0];
    }
    if ((temp_f11 < lbl_8019EA00[0]) && (lbl_80408F00 == lbl_8019EA00[0])) {
        var_r0 = 1;
        goto block_9;
    }
    if ((s32) lbl_80408F08 != 0) {
        var_r0 = lbl_80408F08 - 1;
block_9:
        lbl_80408F08 = var_r0;
    }
    if ((lbl_80408F00 == lbl_8019EA04[0]) || (lbl_80408F00 == lbl_8019EA00[0])) {
        lbl_80408F04 = lbl_8019EA08[0];
    }
    if ((lbl_80408F00 == lbl_8019EA04[0]) && (temp_f11 > lbl_8019EA04[0])) {
        lbl_80408F14 = 0;
    }
}

void InitPauseRender(void)
{
    struct main_tex_s tex;

    tex.type = 0xB;
    tex.width = 0x100;
    tex.height = 0x100;
    lbl_80408F28 = fn_80024F10(&tex);

    lbl_8040A630 = (struct main_mtl_s *)fn_80024BF0(1);
    lbl_8040A630->fbe = 3;
    lbl_8040A630->fbb = 1;
    lbl_8040A630->fbc = 1;
    lbl_8040A630->fb9 = 1;
    lbl_8040A630->fbf = 2;
    lbl_8040A630->fc0 = 1;
    lbl_8040A630->ff0 = 1.0f;
    lbl_8040A630->fb8 = 1;
    lbl_8040A630->ff8 = 0x7FFF;
    lbl_8040A630->ff4 = lbl_80408F28;
    fn_80024CD4(lbl_8040A630);
    fn_80024CD4(lbl_8040A630);
    fn_80033FC8(lbl_8040A630);

    lbl_80408F28 = 1;
    lbl_8040A634 = (struct main_mtl_s *)fn_80024BF0(1);
    lbl_8040A634->fbe = 3;
    lbl_8040A634->fbb = 1;
    lbl_8040A634->fbc = 1;
    lbl_8040A634->fb9 = 1;
    lbl_8040A634->fbf = 2;
    lbl_8040A634->fc0 = 1;
    lbl_8040A634->ff0 = 1.0f;
    lbl_8040A634->fb8 = 0;
    lbl_8040A634->ff4 = -1;
    lbl_8040A634->ff8 = 0x7FFE;

    lbl_8040A638 = (struct main_mtl_s *)fn_80024BF0(1);
    lbl_8040A638->fbe = 3;
    lbl_8040A638->fbb = 1;
    lbl_8040A638->fbc = 1;
    lbl_8040A638->fb9 = 1;
    lbl_8040A638->fbf = 2;
    lbl_8040A638->fc0 = 1;
    lbl_8040A638->ff0 = 1.0f;
    lbl_8040A638->fb8 = 1;
    lbl_8040A638->ff8 = 0x7FFE;
    lbl_8040A638->ff4 = 0;
    fn_80024CD4(lbl_8040A638);
    fn_8007BF60();
    lbl_80408F20 = 0;
}

void fn_8009E310(void) {
    s32 x, y, w, h;
    f32 u0, v0, u1, v1;
    s32 sw, sh;

    if (fn_800274BC(-1) != 0) {
        x = -0x20;
        y = -0xC;
        sw = 0x2814;
        sh = 0xE08;
        w = 0x2834;
        h = 0xE28;
        v0 = 0.0f;
        v1 = 1.0f;
        u0 = v0;
        u1 = v1;
        if (lbl_80408F0C & 3) {
            f32 fsw = (f32)sw;
            f32 fade = 0.1f;
            if (lbl_80408F0C & 1) {
                u32 col[4] = { 0x00808080, 0x80808080, 0x00808080, 0x80808080 };
                x = (s32)((1.0f - lbl_80408F00) * fsw);
                w = sw - x;
                u0 = 1.0f - lbl_80408F00;
                fn_80027690(x - 0x402, y, 0x402, h, u0 - fade, v0, u0, v1, col, (s32)lbl_8040A630);
            } else {
                u32 col[4] = { 0x80808080, 0x00808080, 0x80808080, 0x00808080 };
                w = (s32)(lbl_80408F00 * fsw);
                u1 = lbl_80408F00;
                fn_80027690(w - 0x20, y, 0x402, h, u1, v0, u1 + fade, v1, col, (s32)lbl_8040A630);
            }
        } else if (lbl_80408F0C & 0xC) {
            f32 fsh = (f32)sh;
            f32 fade = 0.1f;
            if (lbl_80408F0C & 4) {
                u32 col[4] = { 0x00808080, 0x00808080, 0x80808080, 0x80808080 };
                y = (s32)((1.0f - lbl_80408F00) * fsh);
                h = sh - y;
                v0 = 1.0f - lbl_80408F00;
                fn_80027690(x, y - 0x167, w, 0x167, u0, v0 - fade, u1, v0, col, (s32)lbl_8040A630);
            } else {
                u32 col[4] = { 0x80808080, 0x80808080, 0x00808080, 0x00808080 };
                h = (s32)(lbl_80408F00 * fsh);
                v1 = lbl_80408F00;
                fn_80027690(x, h - 0xC, w, 0x167, u0, v1, u1, v1 + fade, col, (s32)lbl_8040A630);
            }
        }
        fn_80027868(x, y, w, h, u0, v0, u1, v1, 0x80808080U, (s32)lbl_8040A630);
        fn_80027564();
    }
}

/* Retail .rodata 0x8019EA7C..0x8019EA98 (stripped pools / extern-referenced strings). */
static const u32 unk_8019EA7C[7] = {
    0x04020503, 0x00060107, 0x05030402, 0x01070006, 0x3F800000, 0x43000000, 0,
};

void WipeToNewLevel(void) {
    s32 lev;
    LevData *p;

    lbl_80408F30 = 0;
    lev = lbl_801D68E0[lbl_804093B0].lev;
    if ((lbl_801D68E0[lbl_804093AC].flags & 0x4000) && lbl_804093B0 != 0x7B
        && (lev == -1 || (p = &lbl_801DC074[lev], !(((u8 *)p)[0x32] & 4)))) {
        lbl_80408ED4 = 1;
        lbl_80408F18 = 1;
        return;
    }
    if (lbl_8040913C == -1 && lbl_804093B0 != -1) {
        if (lbl_801D68E0[lbl_804093AC].flags & 0x4000) {
            if (lbl_804093B0 != 0x7B) {
                lbl_80408F30 = 1;
            }
        } else if (lev != -1 && lev == lbl_804093C8) {
            lbl_80408F30 = 1;
        }
    }
}

void DrawPauseScreen(void) {
    u32 col[4];

    if (fn_800274BC(-1) != 0) {
        if (lbl_8040AF74 < lbl_8019EA8C[0]) {
            u32 c = ((s32)(lbl_8040AF74 * lbl_8019EA90[0]) << 24) | 0x808080;
            col[0] = c;
            col[1] = c;
            col[2] = c;
            col[3] = c;
            fn_80027690(lbl_80408F40, lbl_80408F44, lbl_80408F48, lbl_80408F4C, lbl_8019EA94[0], lbl_8019EA94[0], lbl_8019EA8C[0], lbl_8019EA8C[0], col, lbl_8040A630);
        } else {
            fn_80027868(0, 0, lbl_8040AD20 * 16, lbl_8040AD24 * 16, lbl_8019EA94[0], lbl_8019EA94[0], lbl_8019EA8C[0], lbl_8019EA8C[0], 0x80808080, lbl_8040A630);
        }
        fn_80027564();
    }
}

void DrawPauseFade(void)
{
    s32 alpha;
    u32 fade_dir;
    f32 tmp;
    f32 rate;

    if (lbl_80408EA8 == 0) {
        fade_dir = lbl_8040912C;
        alpha = (s32)((lbl_80408F38 * lbl_8040A63C) + ((1.0f - lbl_8040A63C) * 0.0f));
        lbl_8040A63C = (fade_dir != 0)
            ? ((rate = lbl_80408F34, tmp = (lbl_80408E9C * rate) + lbl_8040A63C) < 1.0f ? tmp : 1.0f)
            : ((tmp = lbl_8040A63C - (lbl_80408E9C * lbl_80408F34)) > 0.0f ? tmp : 0.0f);
        if (lbl_8040A63C != 0.0f) {
            fn_80025C38(0, 0, 0x2800, 0xE00, alpha << 24, lbl_8040A638);
        }
    }
}

/* Retail .rodata 0x8019EAA0..0x8019EAC8 (stripped pools / extern-referenced strings). */
static const u32 unk_8019EAA0[10] = {
    0x3F800000, 0xBDCCCCCD, 0, 0x25732E6F, 0x626A0000, 0x25732E61, 0x6E6D0000, 0x4D656E75,
    0x53656C65, 0x63740000,
};

void DrawWorldScenes(void) {
    s32 i;
    s32 n;
    void *temp_r31;
    PortalEnt *e;
    s8 *out;

    if (*(void **)((s8 *)lbl_80409410 + 0x1C0) != NULL) {
        if (lbl_8040AF9C == 0) {
            NuPortalInit();
            NuPortalVisibility(*(void **)((s8 *)lbl_80409410 + 0x1C0));
            temp_r31 = *(void **)((s8 *)lbl_80409410 + 0x1C0);
            lbl_802D9F18[0] = 1;
            memset(lbl_80408F94, 0, 0x100);
            if (temp_r31 != NULL) {
                n = *(s32 *)((s8 *)temp_r31 + 0x90);
                if (n > 0) {
                    e = *(PortalEnt **)((s8 *)temp_r31 + 0x94);
                    out = lbl_80408F94;
                    for (i = 0; i < n; i++) {
                        if (e->vis) {
                            *out = 1;
                        } else {
                            *out = e->vis;
                        }
                        e++;
                        out++;
                    }
                }
            }
        }
        fn_8002933C(*(void **)((s8 *)lbl_80409410 + 0x1C0));
        fn_80043D8C(*(void **)((s8 *)lbl_80409410 + 0x1C0));
        fn_80043328(*(void **)((s8 *)lbl_80409410 + 0x1C0));
        edobjRenderObjects(*(void **)((s8 *)lbl_80409410 + 0x1C0));
    }
}

s32 PauseGame(s32 arg0)
{
    s32 i;
    s32 temp_r3;

    lbl_8040912C = 1;
    if (lbl_80408C48 != 0 && lbl_80408BF0 != 0) {
        Menu_Open(0x3F3, 0, -1);
    } else {
        Menu_Open(2, 0, -1);
    }
    ResetTimer(lbl_803E0108, 0.0f);
    fn_8006DEE4(0);
    PauseGameCut();
    fn_8006DCD4(lbl_8019EABC, NULL);
    fn_80044FD4();
    lbl_80408F98 = arg0;
    lbl_8040AFA0 = 0.0f;
    lbl_80409578 = 0.0f;
    for (i = 0; i < 8; i++) {
        if (gPlayer1Pointer[i] != NULL) {
            gPlayer1Pointer[i]->sub->f6f8 = 0.0f;
            gPlayer1Pointer[i]->sub->f764 = lbl_8040902C;
        }
    }
    temp_r3 = MapResetPanel();
    lbl_8040AFA4 = 0.0f;
    return temp_r3;
}

static const char str_8019EACC[] = "MenuBack";

s32 ReadPad(s32 arg0)
{
    struct main_input_slot_s *slot;
    struct main_pad_s *pad;
    s32 mode;
    s32 res;
    f32 v;

    slot = &((struct main_input_slot_s *)lbl_803D9A58)[arg0];
    pad = slot->pad;
    if (lbl_80409118 != 0 || (lbl_80409410 != NULL && ((struct main_world_s *)lbl_80409410)->f19c == 0x15 && lbl_803E028C[0] == 5)) {
        mode = 0;
    } else if (lbl_80408FA0 != 0 || lbl_80409410 == NULL
               || ((struct main_world_s *)lbl_80409410)->f198 == 0x7C || ((struct main_world_s *)lbl_80409410)->f198 == 0x7E
               || (((struct main_world_s *)lbl_80409410)->f1a8->flags & 0x4000) || ((struct main_world_s *)lbl_80409410)->f198 == 0x7D) {
        mode = 1;
    } else {
        mode = 0;
        if (arg0 < lbl_80409128) {
            struct main_player_s *pl = gPlayer1Pointer[arg0];
            if (pl != NULL && pl->sub != NULL) {
                mode = 1;
                if (!(pl->f20c & 0x01000000)) {
                    mode = 2;
                }
            }
        }
    }
    res = 0;
    slot->f0c = 0;
    slot->f10 = 0;
    slot->f18 = 0;
    slot->f1c = 0;
    slot->f04 = 0;
    slot->f08 = 0;
    if (pad != NULL && fn_800395E8(pad) != 0 && mode > 0) {
        if (mode == 2) {
            res = 2;
            slot->f08 |= pad->f64 & 0x4000;
        } else {
            {
                f32 thresh = 85.0f;
                s32 cur;
                slot->f0c = 0;
                v = (f32)pad->rx - 127.5f;
                if (v < -thresh) {
                    slot->f0c = 4;
                } else if (v > thresh) {
                    slot->f0c = 8;
                }
                v = (f32)pad->ry - 127.5f;
                if (v < -thresh) {
                    slot->f0c |= 1;
                } else if (v > thresh) {
                    slot->f0c |= 2;
                }
                cur = slot->f0c;
                slot->f10 = cur & ~slot->f14;
                slot->f14 = cur;
                slot->f18 = 0;
            }
            {
                f32 thresh = 85.0f;
                v = (f32)pad->lx - 127.5f;
                if (v < -thresh) {
                    slot->f18 = 4;
                } else if (v > thresh) {
                    slot->f18 = 8;
                }
                v = (f32)pad->ly - 127.5f;
                if (v < -thresh) {
                    slot->f18 |= 1;
                } else if (v > thresh) {
                    slot->f18 |= 2;
                }
            }
            slot->f1c = slot->f18 & ~slot->f20;
            slot->f20 = slot->f18;
            slot->f24 = 1;
            res = 1;
            slot->f04 = pad->f5c;
            slot->f08 = pad->f64;
            lbl_80408EB8 = slot->pad;
        }
    }
    return res;
}

/* Retail .rodata 0x8019EAEC..0x8019EAF0 (stripped/unmatched pool). */
static const u32 unk_8019EAEC[1] __attribute__((section(".rodata"))) = { 0xBDCCCCCD };

void PadOutPause(s32 arg0)
{
  s32 temp_r3;
  s32 temp_r9;
  void *new_var;
  s32 var_r0;
  void *temp_r9_2;
  void *temp_r9_3;
  if (((s32) lbl_8040912C) == 0)
  {
    temp_r9 = arg0 * 0x5C;
    new_var = (s8 *) lbl_803D9A58;
    if (((((((s32) (*((u8 *) (((s8 *) (temp_r9 + new_var)) + 0x24)))) == 0) || ((temp_r9 = (*((s32 *) (((s8 *) (*((s32 *) (new_var + temp_r9)))) + 0x6C))) & 0x20000000, (temp_r9 == 0) == 0))) || (((s32) lbl_80408FE0) != 0)) || ((temp_r3 = GetMenuID(), (temp_r3 == 1) != 0))) || ((var_r0 = 1, (temp_r3 == 0x1A) != 0)))
    {
      var_r0 = 0;
    }
    new_var = (void *) 0;
    if (((((((((((((var_r0 != 0) && (((s32) lbl_8040913C) == (-1))) && (((s32) lbl_804093B0) == (-1))) && (lbl_80408F00 == lbl_8019EAEC[0])) && (((s32) lbl_80408EA8) == 0)) && (((s32) lbl_80409118) == 0)) && (((s32) lbl_8040AFA8) == 0)) && ((((s32) (*((s32 *) (((s8 *) lbl_80409410) + 0x19C)))) != 0x15) || (((s32) lbl_803E028C[0]) != 5))) && (((temp_r9_2 = *((void **) (((s8 *) lbl_80409410) + 0x1AC)), (temp_r9_2 == new_var) != 0)) || (!((*((u8 *) (((s8 *) temp_r9_2) + 0x32))) & 4)))) && (((temp_r9_3 = *((void **) (((s8 *) lbl_80409410) + 0x1A8)), (temp_r9_3 == new_var) != 0)) || (!((*((s32 *) (((s8 *) (*((void **) (((s8 *) lbl_80409410) + 0x1A8)))) + 4))) & 0x1000)))) && (GetMenuID() == (-1))) && ((((s32) lbl_8040AFAC) == 0) || (CutSkippable(lbl_8040AFB0) != 0))) && (((s32) lbl_8040AFB4) == 0))
    {
      PauseGame(arg0);
    }
  }
}

#define IN_MIDDLE_OF_SCREEN(character)                                                 \
    ((character)->packet->screen_x > -0.85f && (character)->packet->screen_x < 0.85f   \
        && (character)->packet->screen_y > -0.85f && (character)->packet->screen_y < 0.85f)
#define FLIES_BY_ITSELF(character)                                                                      \
    ((character)->packet->hover_phase == HOVERPHASE_HOVER                                               \
        && ((character)->character_id == CHAR_JANGOFETT || (character)->character_id == CHAR_YODA       \
            || (character)->character_id == CHAR_GEONOSIAN))

extern void PadOutPause_(int number) asm("PadOutPause");
extern int MiniCutCam asm("lbl_8040AFA8");
extern GAMESAVE Game asm("lbl_803E0298");
extern float GameSetMusicVolume(OptionsState *options);
extern float GameSetSoundVolume(OptionsState *options);
extern int new_screen_y asm("lbl_8040AFCC");
extern int new_screen_x asm("lbl_8040AFC8");
extern int PlaySfx(char *name, NUVEC *position) asm("fn_8006DCD4");
extern void RestoreGameCut_(void) asm("RestoreGameCut");
extern void ResumeGameAudio(void) asm("fn_8006DF18");
extern void MenuReset_(void) asm("MenuReset");
extern int GameMenuLevel asm("gMenuDepth");
extern MENU GameMenu[MENU_LEVELS] asm("gMenuStack");
extern void MenuRememberCursor_(MENU *menu) asm("MenuRememberCursor");
extern int Paused asm("lbl_8040912C");
extern int pause_i_pad asm("lbl_80408F98");
extern void PauseGame_(int pad) asm("PauseGame");
extern int ModeFrame asm("lbl_8040AFC4");
extern float memcard_autosavepredelay asm("lbl_80408BE4");
extern float memcard_autosavepostdelay asm("lbl_80408BE8");
extern int memcard_autosavestarted asm("lbl_80408BE0");
extern CUTINFO *CutStopInfo asm("lbl_8040AFB0");
extern int CutSkippable_(CUTINFO *info) asm("CutSkippable");
extern int CUTSTOPGAME asm("lbl_8040AFAC");
extern int CutSceneWaiting asm("lbl_8040AFB4");
extern int Level asm("lbl_804093AC");
extern TIMER_s GameTimer asm("NuRndrHackWaterLevel");
extern int editor_active asm("lbl_80408EA8");
extern float Fade asm("lbl_80408F00");
extern int new_level asm("lbl_804093B0");
extern int new_mode asm("lbl_8040913C");
extern GAMEPAD_s GamePad[MAX_GAMEPADS] asm("lbl_803D9A58");
extern float DROP_BACK_IN_TIME asm("lbl_804099A8");
extern float drop_back_in_timer asm("lbl_804099B0");
extern void StartDropIn(GameObject_s *obj);
extern int VehicleArea asm("lbl_8040AFB8");
extern GameCamera GameCam asm("MenuHeader");
extern void BlendGameCamera(GameCamera *camera, float time, float wait);
extern void ResetForceLineOfSight(GameObject_s *obj);
extern unsigned char PlayerHitPoints[] asm("lbl_8040AFBC");
extern void SetHitPoints(GameObject_s *creature, int points) asm("fn_800ABCAC");
extern float JoinInTime asm("lbl_8040AFA0");
extern void NuSoundStopRumble(void) asm("fn_80044FD4");
extern float TOGGLEHOLDTIME asm("lbl_8040902C");
extern int TagCharacter(GameObject_s *obj, GameObject_s *other);
extern GameObject_s *Player[MAX_PLAYERS] asm("gPlayer1Pointer");
extern int GetMenuID_(void) asm("GetMenuID");
extern int pad_record asm("lbl_80408EEC");
extern worldinfo_s *WORLD asm("lbl_80409410");
extern void SavePadRecord(char *name) asm("fn_80039CAC");
extern void *PadRecordData asm("lbl_80408EF8");
extern int newgamecam asm("lbl_80409118");
extern int ReadPad_(int number) asm("ReadPad");
extern float FRAMETIME asm("lbl_80408E9C");
extern void NewMenu(int id, int y, int x) asm("Menu_Open");
extern int MenuInMemoryCard(void) asm("fn_80078F68");
extern int memcard_autosavedisabled asm("lbl_80408BF0");
extern int memcard_autosaveenabled asm("lbl_80408C48");

void DoInput(void) {
    int kinds[2];
    NUPAD *pad;
    int asked;
    int all = 0;
    GameObject_s *creature;
    GameObject_s *other;
    int found;
    int i;
    int number;

    asked = 0;
    LOOK_FOR_PADS();

    if (memcard_autosaveenabled && memcard_autosavedisabled
        && !(WORLD->area_data && WORLD->area_data->flags & AREAFLAG_ENDING)
        && new_mode == -1 && new_level == -1 && Fade == FADE_NONE && !editor_active && !newgamecam
        && !(WORLD->area == AREA_MAP && GameCam.mode == CAMERA_DOOR_CUT) && (!CUTSTOPGAME || CutSkippable_(CutStopInfo))
        && !MiniCutCam && !CutSceneWaiting) {
        if (GameMenu[GameMenuLevel].kind != MENU_NONE && !MenuInMemoryCard()) {
            NewMenu(MENU_AUTOSAVE_CANCEL, 0, -1);
        } else if (!Paused) {
            for (number = 0; number < 2; number++) {
                creature = Player[number];
                if (creature && creature->packet && creature->api.is_player) {
                    PauseGame_(number);
                    break;
                }
            }
        }
    }

    if (!Paused && GetMenuID_() == MENU_NONE && drop_back_in_timer > 0.0f) {
        drop_back_in_timer -= FRAMETIME;
        if (drop_back_in_timer < 0.0f) {
            drop_back_in_timer = 0.0f;
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (Player[i] && Player[i]->dropped_in) {
                    all = 1;
                    break;
                }
            }
        }
    }
    for (number = 0; number < 2; number++) {
        creature = Player[number];
        pad = GamePad[number].pad;
        kinds[number] = ReadPad_(number);
        if (newgamecam || (WORLD && WORLD->area == AREA_MAP && GameCam.mode == CAMERA_DOOR_CUT)) {
            continue;
        }
        if (kinds[number] > 0) {

            if (number == 0 && PadRecordData && pad_record
                && (pad->paddata_db & PAD_SELECT || (creature && creature->api.dead))) {
                SavePadRecord(WORLD->path + 0x80);
                pad_record = 0;
            }

            if (((GamePad[number].pressed & PAD_START && !MiniCutCam) || drop_back_in_timer > 0.0f || all) && creature
                && !Paused && GetMenuID_() == MENU_NONE && !creature->api.is_player) {
                found = 0;

                if (VehicleArea
                    || (!CUTSTOPGAME && MiniCutCam != MINICUT_ON && !creature->not_taggable && !creature->cannot_drop_in
                        && creature->packet->context != CONTEXT_DROPOUT && creature->packet->context != CONTEXT_BIGJUMP
                        && ((creature->api.on_screen && IN_MIDDLE_OF_SCREEN(creature))
                            || all)
                        && (all || creature->api.on_ground || FLIES_BY_ITSELF(creature)))) {
                    found = 1;
                } else {

                    for (i = 2; i < MAX_PLAYERS; i++) {
                        if (Player[i]
                            && (VehicleArea
                                || (!CUTSTOPGAME && MiniCutCam != MINICUT_ON && !Player[i]->not_taggable &&
                                !Player[i]->cannot_drop_in
                                    && Player[i]->packet->context != CONTEXT_DROPOUT && Player[i]->packet->context !=
                                    CONTEXT_BIGJUMP
                                    && Player[i]->api.on_screen
                                    && (Player[i]->api.on_ground || FLIES_BY_ITSELF(Player[i]))
                                    && IN_MIDDLE_OF_SCREEN(Player[i])))) {
                            other = Player[i];
                            if (TagCharacter(creature, other)) {
                                creature = other;
                                found = 1;
                                break;
                            }
                        }
                    }
                }

                if (found) {
                    asked = 1;
                    creature->api.is_player = 1;
                    creature->packet->flash_time = 2.0f;
                    creature->packet->toggle_time = TOGGLEHOLDTIME;
                    NuSoundStopRumble();
                    JoinInTime = 0.0f;
                    if (Level != LEVEL_VADER_C) {
                        SetHitPoints(creature, PlayerHitPoints[number]);
                    }
                    ResetForceLineOfSight(creature);
                    creature->hidden_time = 0.0f;
                    creature->ray_blocked = 0;
                    creature->hidden = 0;
                    if (MiniCutCam != MINICUT_ON && !VehicleArea) {
                        BlendGameCamera(&GameCam, 1.0f, 0.0f);
                    }
                    if (VehicleArea) {
                        StartDropIn(creature);
                    }
                    creature->new_lights = 1;
                    all = 0;
                    PlaySfx("SwChar", &creature->api.middle);
                    drop_back_in_timer = 0.0f;
                } else {
                    if (drop_back_in_timer == 0.0f && !all) {
                        drop_back_in_timer = DROP_BACK_IN_TIME;
                    }
                    if (GamePad[number].pressed & PAD_START) {
                        creature->dropped_in = 1;
                    }
                }
            }

            if (!asked && !(creature && creature->packet
                && (!creature->api.is_player || creature->packet->context == CONTEXT_DROPIN))
                && pad->paddata_db & PAD_START && creature && new_mode == -1 && new_level == -1 && Fade == FADE_NONE
                && !editor_active && GameTimer.time > 0.0f && Level != LEVEL_TITLES) {
                if (!Paused && GameMenu[GameMenuLevel].kind == MENU_NONE && !CutSceneWaiting
                    && (!CUTSTOPGAME || CutSkippable_(CutStopInfo)) && !MiniCutCam && !memcard_autosavestarted
                    && !(memcard_autosavepostdelay > 0.0f) && !(memcard_autosavepredelay > 0.0f) && ModeFrame > 0) {
                    asked = 1;
                    PauseGame_(number);
                } else if (Paused && (pause_i_pad == -1 || number == pause_i_pad)) {
                    Paused = 0;
                    MenuRememberCursor_(&GameMenu[GameMenuLevel]);
                    MenuReset_();
                    ResumeGameAudio();
                    RestoreGameCut_();
                    PlaySfx(str_8019EACC, 0);
                    new_screen_x = Game.options.screen_x;
                    new_screen_y = Game.options.screen_y;
                    GameSetSoundVolume(&Game.options);
                    GameSetMusicVolume(&Game.options);
                }
            }
        } else if (creature && creature->api.is_player && !MiniCutCam) {
            PadOutPause_(number);
        }
    }
}

s32 MoveScreen(void) {
    s32 moved;

    moved = 0;
    {
        s32 d = lbl_8040AFC8 - lbl_8040AFD0;
        if (d != 0) {
            d /= 4;
            if (d != 0) {
                lbl_8040AFD0 += d;
            } else if (lbl_8040AFD0 < lbl_8040AFC8) {
                lbl_8040AFD0++;
            } else if (lbl_8040AFD0 > lbl_8040AFC8) {
                lbl_8040AFD0--;
            }
            moved = 1;
        }
    }
    {
        s32 d = lbl_8040AFCC - lbl_8040AFD4;
        if (d != 0) {
            d /= 4;
            if (d != 0) {
                lbl_8040AFD4 += d;
            } else if (lbl_8040AFD4 < lbl_8040AFCC) {
                lbl_8040AFD4++;
            } else if (lbl_8040AFD4 > lbl_8040AFCC) {
                lbl_8040AFD4--;
            }
            moved = 1;
        }
    }
    return moved;
}

extern void FadeOut_(void) asm("FadeOut");
extern int back_rgba[2] asm("lbl_8040A628");
extern void GameDisplaySettings_(unsigned int *colors) asm("GameDisplaySettings");
extern void UpdateFade_(void) asm("UpdateFade");
extern int MoveScreen_(void) asm("MoveScreen");
extern void GameTiming_(void) asm("GameTiming");
extern void NuWaterReset(void) asm("fn_80030A20");
extern void NuWaterSpeed(float speed) asm("fn_80030A0C");
extern void UpdateCutBorders_(void) asm("UpdateCutBorders");
extern void BurnoutUpdate_(LEVELDATA *level, int hold) asm("BurnoutUpdate");
extern void UpdateLevelLoad(void) asm("fn_800CC0F8");
extern void UpdateStarField_(float time) asm("UpdateStarField");
extern void VehicleMiniKitDetector(worldinfo_s *world) asm("fn_801275D4");
extern void UpdatePickups(worldinfo_s *world, pickup_s *list, int count) asm("fn_8013E4DC");
extern void UpdateStreaks_(float time) asm("UpdateStreaks");
extern void SetCameraMatrices_(void) asm("SetCameraMatrices");
extern void GameObjectToCameraDistances_(void) asm("GameObjectToCameraDistances");
extern void MoveGameCamera(GameCamera *camera, GameObject_s *player) asm("fn_800AD4C4");
extern void NuMtlAnimate(float dt, int plane_mask) asm("fn_80024BB8");
extern struct RIPPLESET_s *ripples asm("lbl_804098D8");
extern void UpdateRippleSet_(RIPPLESET *set) asm("UpdateRippleSet");
extern void DebrisKillPlayers_(void) asm("DebrisKillPlayers");
extern void Debris_(int paused) asm("Debris");
extern void LegoUpdateMenu(GAMEPAD_s *controller) asm("fn_800B203C");
extern void UpdateRepeatSfx_(void) asm("UpdateRepeatSfx");
extern void UpdateHints_(void) asm("UpdateHints");
extern void UpdateTransfers_(void) asm("UpdateTransfers");
extern void UpdateExplosions_(void) asm("UpdateExplosions");
extern float sabrerubwait asm("lbl_80409734");
extern float coinimpactwait asm("lbl_80409A2C");
extern float brickimpactwait asm("lbl_80409A28");
extern void UpdateParts(float time) asm("fn_8007373C");
extern void UpdateBolts_(void) asm("UpdateBolts");
extern void UpdateObstacleChains_(worldinfo_s *world) asm("UpdateObstacleChains");
extern void UpdateGadgets_(worldinfo_s *world) asm("UpdateGadgets");
extern void UpdateLevel_(void) asm("UpdateLevel");
extern void UpdateZipUps_(worldinfo_s *world) asm("UpdateZipUps");
extern void UpdateTubes_(worldinfo_s *world) asm("UpdateTubes");
extern void UpdateObstacles_(worldinfo_s *world) asm("UpdateObstacles");
extern void CheckDoorTriggers_(worldinfo_s *world) asm("CheckDoorTriggers");
extern void UpdateDoorObstacles() asm("fn_801070BC");
extern void ShoveObjectSysReset_(void) asm("ShoveObjectSysReset");
extern void PlayerRumble_(GameObject_s *obj) asm("PlayerRumble");
extern void UpdateGameObjects_(void) asm("UpdateGameObjects");
extern void ManageGameObjects(void) asm("fn_800D0964");
extern void TerrainPlatformNewUpdate_(void) asm("TerrainPlatformNewUpdate");
extern void rtlProcessLights(RTLSET *data, float time) asm("fn_80071848");
extern void NuFadeObjUpdateArray_(NUVEC **places) asm("NuFadeObjUpdateArray");
extern void NuWindUpdateArray(NUVEC **places) asm("fn_800434C8");
extern void edanimUpdateObjects(float time) asm("fn_80064E6C");
extern void edobjUpdateObjects(float step) asm("fn_80066524");
extern void NuGScnUpdate(NUGSCENE *scene, float time) asm("fn_80029050");
extern void ObjectControlSysUpdate(OBJECTCONTROLSYS_s *sys) asm("fn_8010859C");
extern void AIPathCnxControlSysUpdate_(AIPATHCNXCONTROLSYS_s *sys) asm("AIPathCnxControlSysUpdate");
extern void UpdateTurretSys_(TURRETSYS_s *sys, float dt) asm("UpdateTurretSys");
extern void UpdateForce(worldinfo_s *world) asm("fn_8012228C");
extern void TerrainPlatformOldUpdate(void) asm("fn_8004D4D0");
extern void UpdateCutScenes_() asm("UpdateCutScenes");
extern void NextCutScene_(void) asm("NextCutScene");
extern void NuTexAnimProcess(void) asm("fn_80015EFC");
extern unsigned int texanimbits asm("lbl_80408EFC");
extern void NuTexAnimSetSignals_(int signals) asm("NuTexAnimSetSignals");
extern void NuRndrGlobalFrameCountPause(int paused) asm("fn_80027D2C");
extern void UpdateCoinPanel_(GameObject_s *obj) asm("UpdateCoinPanel");
extern NUCAMERA *pNuCam asm("lbl_8040AF5C");
extern void NuCameraSet(NUCAMERA *camera) asm("NuCameraCalcFrustrumPlanes");
extern void ProcessMusicChanges_(void) asm("ProcessMusicChanges");
extern void SoundUpdate(float time) asm("fn_8006D69C");
extern void NuSoundUpdateRumble(float time) asm("fn_80045000");
extern void NuSoundSetRumblePads(void *first, void *second) asm("fn_80044F6C");
extern void NuSoundSetRumble(int on) asm("fn_800451B4");
extern void UpdateLevelSfx(void) asm("fn_800E6504");
extern void NuSoundUpdate(void) asm("fn_80044D4C");
extern void NuSoundSetDPL(int on, int force) asm("fn_8004504C");
extern OptionsState TempOptions asm("lbl_803E04B8");
extern int NOSOUND asm("lbl_804086E8");
extern void DoInput_(void) asm("DoInput");
extern float AddCoinDelay[] asm("lbl_8040AFD8");
extern void GameAISysStartFrame_(aisys_s *system) asm("GameAISysStartFrame");
extern void RestartGameMusic(void) asm("fn_800E631C");
extern int COMPLEXSHADOWS asm("lbl_80408FC4");
extern void NuRndrShadowOnOff(int on) asm("fn_80027BF8");
extern float PausedScale asm("lbl_80408F9C");

static inline void UpdatePause(void) {
    if (Paused) {
        if (PausedScale < 1.0f) {
            PausedScale += FRAMETIME * 2.0f;
            if (PausedScale > 1.0f) {
                PausedScale = 1.0f;
            }
        }
    } else {
        if (PausedScale > 0.0f) {
            PausedScale -= FRAMETIME * 2.0f;
            if (PausedScale < 0.0f) {
                PausedScale = 0.0f;
            }
        }
    }
}

void MainProcess(int *result) {
    NUVEC *places[MAX_PLAYERS];
    int i;
    int paused = Paused;

    NuRndrShadowOnOff(COMPLEXSHADOWS);
    RestartGameMusic();
    if (!Paused) {
        GameAISysStartFrame_(WORLD->aisys);
    }
    AddCoinDelay[0] = AddCoinDelay[1] = 0.0f;
    DoInput_();

    if (!NOSOUND) {
        if (Paused && GameMenu[GameMenuLevel].kind == MENU_OPTIONS) {
            NuSoundSetDPL(TempOptions.surround, 0);
        } else {
            NuSoundSetDPL(Game.options.surround, 0);
        }
        NuSoundUpdate();
        UpdateLevelSfx();
        if (Game.options.vibration) {
            NuSoundSetRumblePads(Player[0] && Player[0]->api.is_player ? Player[0]->packet->controller->pad : 0,
                Player[1] && Player[1]->api.is_player ? Player[1]->packet->controller->pad : 0);
            NuSoundSetRumble(1);
        } else {
            NuSoundSetRumble(0);
            NuSoundSetRumblePads(0, 0);
        }
        NuSoundUpdateRumble(FRAMETIME);
        SoundUpdate(FRAMETIME);
        ProcessMusicChanges_();
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (Player[i]) {
            places[i] = &Player[i]->api.middle;
        } else {
            places[i] = 0;
        }
    }

    if (Paused) {

        NuRndrGlobalFrameCountPause(1);
        pNuCam->mtx = GameCam.mtx;
        NuCameraSet(pNuCam);
        LegoUpdateMenu(GamePad);
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (Player[i] && Player[i]->api.is_player) {
                UpdateCoinPanel_(Player[i]);
            }
        }
        Debris_(1);
    } else {
        NuRndrGlobalFrameCountPause(0);
        NuTexAnimSetSignals_(texanimbits);
        NuTexAnimProcess();
        NextCutScene_();
        UpdateCutScenes_(Paused);

        if (WORLD->level_data->flags & LEVELFLAG_HAS_TERRAIN) {
            TerrainPlatformOldUpdate();
        }
        if (!CUTSTOPGAME) {
            UpdateForce(WORLD);
        }
        if (WORLD->turretsys) {
            UpdateTurretSys_(WORLD->turretsys, FRAMETIME);
        }
        if (WORLD->cnxcontrolsys) {
            AIPathCnxControlSysUpdate_(WORLD->cnxcontrolsys);
        }
        if (WORLD->objectcontrolsys) {
            ObjectControlSysUpdate(WORLD->objectcontrolsys);
        }
        if (WORLD->scene) {
            NuGScnUpdate(WORLD->scene, FRAMETIME * 60.0f);
        }
        edobjUpdateObjects(1.0f);
        edanimUpdateObjects(1.0f);
        NuWindUpdateArray(places);
        NuFadeObjUpdateArray_(places);
        rtlProcessLights(WORLD->lights, FRAMETIME);
        if (WORLD->level_data->flags & LEVELFLAG_HAS_TERRAIN) {
            TerrainPlatformNewUpdate_();
        }

        if (!CUTSTOPGAME) {
            ManageGameObjects();
            UpdateGameObjects_();
        } else {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (Player[i] && Player[i]->api.is_player && Player[i]->packet->controller->pad) {
                    PlayerRumble_(Player[i]);
                }
            }
        }
        ShoveObjectSysReset_();

        if (!CUTSTOPGAME) {
            UpdateDoorObstacles(WORLD);
            CheckDoorTriggers_(WORLD);
            UpdateObstacles_(WORLD);
            UpdateTubes_(WORLD);
            UpdateZipUps_(WORLD);
            UpdateLevel_();
            UpdateGadgets_(WORLD);
            UpdateObstacleChains_(WORLD);
            UpdateBolts_();
            UpdateParts(FRAMETIME);
            if (brickimpactwait > 0.0f) {
                brickimpactwait -= FRAMETIME;
            }
            if (coinimpactwait > 0.0f) {
                coinimpactwait -= FRAMETIME;
            }
            if (sabrerubwait > 0.0f) {
                sabrerubwait -= FRAMETIME;
            }
            UpdateExplosions_();
            UpdateTransfers_();
            UpdateHints_();
            UpdateRepeatSfx_();
        }

        if (WORLD->level_data->always_update) {
            WORLD->level_data->always_update();
        }
        LegoUpdateMenu(GamePad);
        Debris_(0);
        if (!CUTSTOPGAME) {
            DebrisKillPlayers_();
        }

        UpdateRippleSet_(ripples);
        NuMtlAnimate(FRAMETIME, 0xFFFF);
        if (Player[1] && Player[1]->api.is_player && !(Player[0] && Player[0]->api.is_player)) {
            MoveGameCamera(&GameCam, Player[1]);
        } else {
            MoveGameCamera(&GameCam, Player[0]);
        }
        GameObjectToCameraDistances_();
        SetCameraMatrices_();

        if (!CUTSTOPGAME) {
            UpdateStreaks_(FRAMETIME);
            UpdatePickups(WORLD, WORLD->pickups_of_kind[PICKUP_SILVER_COIN],
                WORLD->npickups_of_kind[PICKUP_SILVER_COIN]);
            UpdatePickups(WORLD, WORLD->pickups_of_kind[PICKUP_GOLD_COIN], WORLD->npickups_of_kind[PICKUP_GOLD_COIN]);
            UpdatePickups(WORLD, WORLD->pickups_of_kind[PICKUP_BLUE_COIN], WORLD->npickups_of_kind[PICKUP_BLUE_COIN]);
            UpdatePickups(WORLD, WORLD->pickups_of_kind[PICKUP_HEALTH], WORLD->npickups_of_kind[PICKUP_HEALTH]);
            UpdatePickups(WORLD, WORLD->pickups_of_kind[PICKUP_MINIKIT], WORLD->npickups_of_kind[PICKUP_MINIKIT]);
            UpdatePickups(WORLD, WORLD->loose_pickups, MAX_LOOSE_PICKUPS);
            VehicleMiniKitDetector(WORLD);
        }
        if (WORLD->level == LEVEL_TITLES || WORLD->level == LEVEL_MAP || (WORLD->level_data->flags & LEVELFLAG_STATUS)
            || WORLD->level == LEVEL_CREDITS) {
            UpdateStarField_(FRAMETIME);
        }
    }

    UpdateLevelLoad();
    BurnoutUpdate_(WORLD->level_data, Paused);
    UpdateCutBorders_();
    UpdatePause();
    if (Paused && !editor_active) {
        NuWaterSpeed(0.0f);
    } else {
        NuWaterSpeed(FRAMETIME / 0.016666668f);
    }
    NuWaterReset();
    GameTiming_();
    *result = MoveScreen_();
    UpdateFade_();
    GameDisplaySettings_(back_rgba);

    if ((new_mode != -1 || new_level != new_mode) && Fade == FADE_NONE) {
        FadeOut_();
    }
}

/* Retail .rodata 0x8019EB24..0x8019EBE4 (stripped/unmatched pool). */
static const u32 unk_8019EB24[48] = {
    0x3F800000, 0, 0x3F800000, 0, 0x41756469, 0x6F5C4175, 0x64696F2E, 0x63666700,
    0x4E65774C, 0x6576656C, 0, 0x4E65774D, 0x6F646500, 0x57697065, 0x53637265, 0x656E0000,
    0x66726D74, 0x6D720000, 0x3F800000, 0x3E99999A, 0, 0xC47A0000, 0xBDCCCCCD, 0xBF800000,
    0xC0000000, 0x43300000, 0x80000000, 0x3F800000, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65,
    0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74,
    0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100,
};

void fn_800A02A0(void) {
    *lbl_8040AF5C = lbl_801B0F08;
    NuCameraCalcFrustrumPlanes(lbl_8040AF5C);
    if (fn_800274BC(-1) != 0) {
        if (lbl_8040A628 == lbl_8040A62C) {
            AXFXSetHooks4(0xF00, lbl_8040A62C, lbl_8040A62C, lbl_8019EB24[0]);
        } else {
            fn_80027668(0xF00, lbl_8040A628, lbl_8040A62C, lbl_8019EB24[0]);
        }
        if (lbl_8040AF74 != lbl_8019EB24[0]) {
            DrawStarField(lbl_8019EB24[0] - lbl_8040AF74);
        }
        fn_80027564();
    }
}

void ApplyFog(void) {
    s32 temp_r11;
    s32 temp_r9;
    void *temp_r10;

    if ((void *) lbl_80409410 != NULL) {
        temp_r10 = (*(void **)((s8 *)(lbl_80409410) + (0x1A8)));
        temp_r11 = (*(s32 *)((s8 *)(temp_r10) + (4)));
        if (!(temp_r11 & 0x4000) && ((s32) lbl_804093C8 != -1) && ((s32) (temp_r11 & 0x44000) == 0x40000) && (((s32) lbl_8040AFAC == 0) || !((*(s32 *)((s8 *)((*(void **)((s8 *)(lbl_8040AFB0) + (8)))) + (0x3C))) & 0x40))) {
            temp_r9 = (*(u8 *)((s8 *)(temp_r10) + (0x59))) << 8;
            fn_8002823C(((*(u8 *)((s8 *)(temp_r10) + (0x5B))) << 0x18) | ((*(u8 *)((s8 *)(temp_r10) + (0x5A))) << 0x10) | temp_r9 | (*(u8 *)((s8 *)(temp_r10) + (0x58))), 0, 0, (*(f32 *)((s8 *)(temp_r10) + (0x50))), (*(f32 *)((s8 *)(temp_r10) + (0x54))));
            return;
        }
    }
    fn_8002823C(0, 0, 0, lbl_8019EB28[0], lbl_8019EB28[0]);
}

void MainRender(void) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f13;
    s32 temp_r11;
    s32 temp_r3;
    s32 var_r31;

    ApplyFog();
    SetLevelLights();
    SetSpotLightMode();
    lbl_8040AFE4 = MenuHeader;
    if ((s32) lbl_8040AFE0 == 0) {
        fn_800A8FF4(1);
    }
    temp_r3 = fn_800274BC(-1);
    if (temp_r3 != 0) {
        if (lbl_8040A628 == lbl_8040A62C) {
            AXFXSetHooks4(0xF00, lbl_8040A62C, lbl_8040A62C, lbl_8019EB2C[0]);
        } else {
            fn_80027668(0xF00, lbl_8040A628, lbl_8040A62C, lbl_8019EB2C[0]);
        }
        fn_801259EC(lbl_80409410);
    }
    if ((s32) lbl_8040AFE0 == 0) {
        DrawParts(lbl_8040912C);
        if ((s32) lbl_8040AFE0 == 0) {
            DrawGameObjects();
        }
    }
    SetLevelLights();
    if (((s32) lbl_80408EA8 == 0) && ((s32) lbl_8040912C == 0) && ((s32) lbl_8040AFAC == 0)) {
        if ((s32) lbl_8040AFE0 == 0) {
            UpdateLocatorShadows();
            fn_800F9374();
            goto block_15;
        }
    } else {
block_15:
        if ((s32) lbl_8040AFE0 == 0) {
            DrawLocatorShadows();
        }
    }
    if (((s32) (*(s32 *)((s8 *)(lbl_80409410) + (0x19C))) == 3) && ((s32) lbl_8040AFE0 == 0)) {
        temp_f13 = lbl_8040AFE8 / lbl_80409874;
        if (lbl_8040A640 > temp_f13) {
            lbl_8040A640 = lbl_8040A640 - (2.0f * lbl_80408E9C);
            if (lbl_8040A640 < temp_f13) {
                lbl_8040A640 = temp_f13;
            }
        } else if (lbl_8040A640 < temp_f13) {
            lbl_8040A640 = lbl_8040A640 + (2.0f * lbl_80408E9C);
            if (lbl_8040A640 > temp_f13) {
                lbl_8040A640 = temp_f13;
            }
        }
        fn_8009CFF0(lbl_80408FE8 * lbl_8040A640, lbl_80408FEC * lbl_8040A640);
        if (lbl_80408FE4 > lbl_8019EB30[0]) {
            fn_8009CFF4(0, lbl_80408FE4);
        }
    }
    if ((s32) lbl_80408EB4 != 0) {
        var_r31 = lbl_8040AF78;
    } else {
        var_r31 = lbl_8040912C;
    }
    if (((s32) (*(s32 *)((s8 *)(lbl_80409410) + (0x774))) != 0) && (((s32) lbl_8040AFE0 == 0) || ((s32) lbl_8040AFEC != 0))) {
        DrawParallax();
    }
    if (temp_r3 != 0) {
        if ((s32) lbl_8040AFE0 == 0) {
            DrawWorldScenes();
            fn_801258B4();
            DrawLevel();
            DrawLevFadeHSpecials();
            fn_80126C6C();
            DrawStreaks();
            fn_800B7F70();
            DrawExplosions();
            DrawZipUps(lbl_80409410);
            DrawZipUpLines();
            DrawPickups(lbl_80409410, (*(s32 *)((s8 *)(lbl_80409410) + (0x71C))), (*(s32 *)((s8 *)(lbl_80409410) + (0x734))));
            DrawPickups(lbl_80409410, (*(s32 *)((s8 *)(lbl_80409410) + (0x720))), (*(s32 *)((s8 *)(lbl_80409410) + (0x738))));
            DrawPickups(lbl_80409410, (*(s32 *)((s8 *)(lbl_80409410) + (0x724))), (*(s32 *)((s8 *)(lbl_80409410) + (0x73C))));
            DrawPickups(lbl_80409410, (*(s32 *)((s8 *)(lbl_80409410) + (0x72C))), (*(s32 *)((s8 *)(lbl_80409410) + (0x744))));
            SetPanelLights();
            DrawPickups(lbl_80409410, (*(s32 *)((s8 *)(lbl_80409410) + (0x730))), (*(s32 *)((s8 *)(lbl_80409410) + (0x748))));
            SetLevelLights();
            DrawPickups(lbl_80409410, (*(s32 *)((s8 *)(lbl_80409410) + (0x718))), 0x40);
            DrawBlowUpMiniKits(lbl_80409410);
            fn_80027C54(lbl_8038E6FC[0], lbl_801BC964, lbl_801BC9E4);
        }
        DrawCutScenes();
        NuTexReadBitmapMMEx(lbl_8040AF7C);
        fn_800282E0(var_r31);
        temp_r11 = (*(s32 *)((s8 *)(lbl_80409410) + (0x198)));
        if ((temp_r11 == 0x7C) || ((*(s32 *)((s8 *)((*(void **)((s8 *)(lbl_80409410) + (0x1A8)))) + (4))) & 0x4000) || (temp_r11 == 0x7D)) {
            DrawStarField(lbl_8019EB2C[0]);
        }
        if (lbl_8040AF74 != lbl_8019EB2C[0]) {
            DrawStarField(lbl_8019EB2C[0] - lbl_8040AF74);
        }
        if ((s32) lbl_80408EA8 != 0) {
            fn_800140EC(lbl_80409698);
            fn_80014180(0xC, 0xC);
            fn_8006EB40();
        }
        fn_80027830();
        DebrisDraw(var_r31 ^ lbl_80408EA8, 1);
        DrawRippleSet(lbl_804098D8);
        BurnoutApply(var_r31);
        fn_80027564();
        fn_80027C00(var_r31, lbl_803E04C4);
        fn_800274BC(-1);
        UpdateDebrisRenderStackPriority();
        SortDebrisRenderStack();
        DebrisDraw(var_r31 ^ lbl_80408EA8, 0);
        fn_800275E0(0);
        DebrisDrawGlass();
        if ((s32) lbl_80408EB4 == 0) {
            fn_800AFF54();
        }
    }
}

s32 NoPad(s32 index, s32 checkState)
{
    s32 mode, result;

    if ((checkState && !((struct main_object_slot_s *)((u8 *)lbl_803D9A58 + index * sizeof(struct main_object_slot_s)))->state)
        || (((struct main_object_context_s *)lbl_803D9A58[index * (sizeof(struct main_object_slot_s) / sizeof(s32))])->flags & 0x20000000)
        || lbl_80408FE0 != 0
        || (mode = GetMenuID(), mode == 1)
        || (result = 1, mode == 0x1a)) {
        result = 0;
    }
    return result;
}

void ReadPads(void) {
    s32 var_r31;

    var_r31 = 0;
    do {
        ReadPad(var_r31);
        var_r31 += 1;
    } while (var_r31 <= 1);
    lbl_80408FA0 = 0;
}

void ResumeGame(void) {
    lbl_8040912C = 0;
    MenuRememberCursor((gMenuDepth * 0xE0) + ((s8 *)gMenuStack));
    MenuReset();
    fn_8006DF18();
    RestoreGameCut();
    fn_8006DCD4(lbl_8019EACC, 0);
}

void FinishLoop(s32 arg0) {
    s32 var_r31;

    var_r31 = arg0;
    do {
        if ((s32) lbl_80408ED0 != 0) {
            DrawPauseScreen();
        } else if (fn_800274BC(-1) != 0) {
            AXFXSetHooks(0xB00, 0, lbl_8019EB90[0]);
            fn_80027564();
        }
        NuRndrFootPrints(-1);
        var_r31 -= 1;
    } while (var_r31 > 0);
    lbl_80408ED0 = 0;
}

/* retail keeps one copy of this table, lbl_8019EA7C, in HandlePauseRender's pool */
struct MainOrder16 {
    u8 b[16];
};
extern const struct MainOrder16 lbl_8019EA7C;

void fn_800A1CEC(void) {
    struct MainOrder16 order = lbl_8019EA7C;

    fn_80037170();
    lbl_8040A63C = lbl_8019EB94[0];
}

void LoadTerrainFile(void *arg0) {
    s32 type;
    s32 var_r3;

    *(s32 *)((s8 *)arg0 + 0x1C4) = 0;
    if (*(s32 *)((s8 *)*(void **)((s8 *)arg0 + 0x1A8) + 4) & 8) {
        *(s32 *)((s8 *)arg0 + 0x184) = (*(s32 *)((s8 *)arg0 + 0x184) + 0x3F) & ~0x3F;
        type = *(s32 *)((s8 *)arg0 + 0x198);
        if (type == 0x21) {
            var_r3 = TerrainInitEx(type, (s8 *)arg0 + 0x184, *(s32 *)((s8 *)arg0 + 0x188), 0, (s8 *)arg0 + 0x80, *(s32 *)((s8 *)arg0 + 0x1C0), 0, 0x100, 0x100, 0);
        } else {
            var_r3 = terraininit(type, (s8 *)arg0 + 0x184, *(s32 *)((s8 *)arg0 + 0x188), 0, (s8 *)arg0 + 0x80, *(s32 *)((s8 *)arg0 + 0x1C0), 0);
        }
        *(s32 *)((s8 *)arg0 + 0x1C4) = var_r3;
    }
}

void LoadObjectFile(void *arg0) {
    char buf[0x100];

    fn_800698B8();
    if (*(s32 *)((s8 *)*(void **)((s8 *)arg0 + 0x1A8) + 4) & 0x8000) {
        sprintf(buf, lbl_8019EAAC, (s8 *)arg0 + 0x80);
        if (NuFileExists(lbl_803E04F0) != 0) {
            fn_80068F14(buf);
        }
    }
}

void LoadObjectAnimFile(void *arg0) {
    char buf[0x100];

    if (*(s32 *)((s8 *)arg0 + 0x5E8) == -1) {
        sprintf(buf, lbl_8019EAB4, (s8 *)arg0 + 0x80);
        if (NuFileExists(buf) != 0) {
            fn_8006F8A8(1);
            *(s32 *)((s8 *)arg0 + 0x5E8) = fn_80065C14(buf, *(s32 *)((s8 *)arg0 + 0x1C0));
            fn_8006F8A8(0);
        }
    }
}

void fn_800A1EE8(s32 force)
{
    extern void *memset(void *, int, u32);

    if (force != 0 || lbl_804093C8 == -1 || lbl_804093C8 != lbl_8040AF98) {
        register s32 base asm("r0") = lbl_80408F78;
        u8 *level;
        s32 value;

        lbl_80408F7C = base;
        /* Keep the store before the move from r0 to the first argument. */
        asm("" : "+r"(base));
        memset((void *)base, 0, lbl_80408E50);

        level = lbl_80408DF0;
        value = *(s32 *)(level + 0x28);
        *(s32 *)(level + 0x30) = value;
        *(s32 *)(level + 0x10) = *(s32 *)(level + 0xC);
        *(s32 *)(level + 0x2C) = value;
    }
}

void DestroyWorldScenes(void *arg0) {
    if (*(s32 *)((s8 *)arg0 + 0x1C0) != 0) {
        fn_8002A3A8(*(s32 *)((s8 *)arg0 + 0x1C0));
    }
    *(s32 *)((s8 *)arg0 + 0x1C0) = 0;
}

s32 fn_800A1F94(void)
{
    return 0;
}

void CreateSolidMtl(void) {
    void *temp_r3;

    temp_r3 = fn_80024C18(1);
    lbl_8040AF8C = temp_r3;
    if (temp_r3 != NULL) {
        (*(s8 *)((s8 *)(temp_r3) + (0xBE))) = 0;
        (*(s8 *)((s8 *)(lbl_8040AF8C) + (0xB8))) = 0;
        (*(s8 *)((s8 *)(lbl_8040AF8C) + (0xC0))) = 1;
        fn_80024CD4(lbl_8040AF8C);
    }
}

void InitTexAnimScripts(void) {
    s32 sp8;
    s32 *p;

    p = lbl_801BC904;
    while (*p != 0) {
        sp8 = lbl_80408F70;
        {
            s32 *a = &lbl_80408F6C;
            *a = (*a + 0x3F) & ~0x3F;
        }
        if (fn_80014EC0(*p, &lbl_80408F6C, &sp8, 0x3C) == 0) {
            NuDebugMsgProlog(lbl_8019E9B8, 0xC0F)(str_AnimatedTextureScript_LoadFailed, *p);
        }
        p++;
    }
    {
        s32 *a = &lbl_80408F6C;
        *a = (*a + 0xF) & ~0xF;
    }
}

void PauseGameMusic(void);
void RestoreGameMusic(void);
void fn_8009E310(void);
extern f32 lbl_8019EAA0[];
extern f32 lbl_8019EAA4[];
extern f32 lbl_8019EAA8[];
extern s32 lbl_80408ECC;
extern s32 lbl_80408F24;
extern s32 lbl_80408F2C;
extern s32 lbl_80408F50;
extern s32 lbl_80408F54;
extern f32 lbl_8040993C;
extern s32 lbl_80409944;
extern s32 lbl_8040AF90;
extern s32 lbl_8040AF94;

static inline f32 main_reset_transition(void)
{
    struct MainOrder16 order = lbl_8019EA7C;

    fn_80037170();
    return lbl_8040A63C = lbl_8019EAA8[0];
}

void HandlePauseRender(void)
{
    s32 state = GetMenuID();
    s32 initialLevel;
    register s32 level asm("r9");
    s32 index;
    s32 active;
    s32 inLevel;
    f32 blend;
    f32 resetBlend;

    if (lbl_80408F20 != 0) {
        if (lbl_8040AF74 < lbl_8019EAA0[0]) {
            if (lbl_8040A628 == lbl_8040A62C) {
                AXFXSetHooks(0xF00, lbl_8040A62C, lbl_8019EAA0[0]);
            } else {
                fn_80027668(0xF00, lbl_8040A628, lbl_8040A62C, lbl_8019EAA0[0]);
            }
            if (lbl_80408F50 == 0) {
                DrawStarField(lbl_8019EAA0[0] - lbl_8040AF74);
            }
        } else {
            AXFXSetHooks(0x300, 0, lbl_8019EAA0[0]);
        }
    }
    if (lbl_80408F2C != 2) {
        if (lbl_80408F14 != 0 && lbl_80408F00 > lbl_8019EAA4[0] &&
            lbl_80408F04 < lbl_8019EAA8[0] && lbl_80408F28 != 0) {
            fn_8009E310();
        } else if (lbl_80408F20 != 0 && lbl_80408F28 != 0 && lbl_80408F54 == 0) {
            DrawPauseScreen();
        }
    }
    if ((lbl_8040912C != 0 && lbl_80408F24 == 0) || lbl_80408F2C != 0) {
        resetBlend = main_reset_transition();
        if (lbl_8040912C != 0) {
            PauseGameMusic();
        }
        if (lbl_80408F2C != 1) {
            lbl_80408F20 = 1;
        }
        if (lbl_80408ECC != 0) {
            lbl_8040993C = resetBlend;
        }
    }
    inLevel = lbl_8040912C;
    if (inLevel == 0 && lbl_80408F24 != 0) {
        lbl_80408F20 = inLevel;
        RestoreGameMusic();
    }
    lbl_80408F24 = lbl_8040912C;
    if (lbl_8040AF64 != -1 && (lbl_8040AF90 != 0 || lbl_80409944 != 0 || lbl_8040AF94 != 0)) {
        goto enable;
    }
    initialLevel = lbl_804093B0;
    level = initialLevel;
    /* Keep the first comparison on the original level load. */
    asm("" : "+r"(level));
    if (initialLevel == 0x7E) {
        goto enable;
    }
    if (level == 0x7D && lbl_8040AF98 != 0x14) {
        goto enable;
    }
    if (level == 0x7B) {
        index = *(s32 *)((u8 *)lbl_80409410 + 0x19C);
        if (index != -1 && (lbl_801DC074[index].lo & 4)) {
            goto enable;
        }
    }
    blend = lbl_8040AF74;
    if (blend > lbl_8019EAA8[0] && blend < lbl_8019EAA0[0]) {
        goto enable;
    }
    if ((u32)(state - 2) > 9) {
        active = 0;
        goto set_active;
    }
    if (lbl_8040912C == 0) {
        goto finish;
    }
enable:
    active = 1;
set_active:
    lbl_80408F20 = active;
finish:
    if (lbl_80408EB4 != 0) {
        lbl_80408F20 = 0;
    }
    lbl_80408F2C = 0;
}
