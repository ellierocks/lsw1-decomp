#include "game/levels.h"

#include "numath/VuMath.h"

#include "lsw/aiscript.h"
#include "lsw/apimenu.h"
#include "lsw/contexts.h"
#include "lsw/gametypes.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/effects.h"
#include "lsw/game.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/levels.h"
#include "lsw/main.h"
#include "lsw/nucameratypes.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nurndr.h"
#include "lsw/nutexanm.h"
#include "lsw/pad_buttons.h"
#include "lsw/text.h"
#include "lsw/texts.h"

void ViewCamSetActive(s32, s32);

s32 DebugMenu_ToggleOption2(void);

void AICreatureResumeScript(void *);

void UpdateRumble(void *);

s32 fn_800AC304(s32);

struct levels_ac698_s;

void DestroyCharacterScenes(struct levels_ac698_s *);

static const u32 unk_801A1A64[22] = {
    0x50726F74, 0x6F636F6C, 0, 0x41737472, 0x6F6D6563, 0x68000000, 0x54656C65, 0x706F7274,
    0, 0x48696768, 0x4A756D70, 0, 0x5A697055, 0x70000000, 0x426C6173, 0x74657200,
    0x4A656469, 0x42616464, 0x69650000, 0x4A656469, 0, 0,
};

extern f32 lbl_8019FEDC[];

extern f32 lbl_801A4EC0[];

extern s32 lbl_8040B170;

extern f32 lbl_8040A6B8;

extern s32 lbl_8040A6B0;

extern f32 lbl_8040A6B4;

struct fn_800CF198_s {
    u8 pad0[0x52];
    u16 h52;
    s16 h54;
    s16 count;
    f32 f58;
    u8 *partner;
    u8 pad60[4];
    void *caller;
    u8 pad68[4];
    s32 f6c;
    s32 ids[4];
    s32 vals[4];
    s32 table[1];
};

extern struct fn_800CF198_s lbl_803ED35C[];

extern f32 lbl_801A4F18[];

extern s32 gTotalStudsBalance[];

extern f32 lbl_801A4EDC[];

extern s32 lbl_801D5744[];

extern s32 lbl_801D5768[];

extern u8 lbl_801DC964[];

struct levelstate_c6900_0_s {
    u8 pad0[0x28];
    f32 unk28;
};

/* Level state block at lbl_802E0BE4 as read by VaderCUpdate. */
struct levelstate_c6900_s {
    struct levelstate_c6900_0_s *unk0;
    void *unk4;                   /* nuvec_s at +0x10 */
    struct nuhspecial_s unk8[10];
    s16 unk80[10];
    u8 unk94;
    u8 pad95[0x98 - 0x95];
};

struct kaminoc_s {
    s32 unk0;
    s32 specialA[16][3];
    s32 specialB[32][3];
    s32 specialC[16][3];
    s32 obstacle304;
    s32 obstacle308;
    u8 unk30C[0x10];
    s8 count;
    u8 unk31D;
    s8 unk31E;
    s8 unk31F;
    f32 unk320;
    s32 msg324;
    s32 msg328;
};

extern s32 lbl_804093B8;

extern s32 lbl_804093D8;

extern s32 lbl_804093DC;

extern f32 lbl_8040B0C8;

extern s32 lbl_8040B164;

extern void SetMusicVolume(f32);

extern void fn_8006DEB0(f32);

s32 Map_UpdateKit();

s32 Map_DrawSelectMode();

s32 fn_800DFC04();

s32 Map_InitSelectMode();

s32 Map_UpdateSelectMode();

s32 fn_800E0790();

s32 DrawCredits(s32, f32);

extern f32 lbl_8040B0E0;

extern s32 lbl_8040B0EC;

s32 fn_800DD1C8();

s32 fn_800DA478();

s32 RestoreOptions();

void MenuDrawPauseRestart(void *);

extern s32 gPlayer1Pointer[];

extern void *gPlayerPointers[];

extern void *lbl_80409004;

extern void *lbl_80409008;

extern s32 lbl_804091F8;

s32 fn_80028238(s32);

extern s32 lbl_80409134;

s32 NuRandSetSeed(s32, s32);

s32 fn_80064BEC(s32);

s32 srand(s32);

extern s32 lbl_80409134;

s32 NuSpecialExists();

void *NuSpecialGetInstAnim(s32);

s32 NuSpecialFind(s32, s32 *, s32 *, s32);

s32 FindForceObject(void *, s32 *, s32);

s32 fn_801276E4(void *, s32, s32);

extern s32 lbl_801A1F2C[];

extern s32 lbl_801A1F38[];

extern s32 lbl_801A1F44[];

extern s32 lbl_801A1F50[];

extern s32 lbl_801A1F58[];

/* .bss: retail range, address order (tools/bss_promote.py) */
s32 lbl_802DA1E8[0x10 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802DA1F8[0xC / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802DA204[0xC / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802DA210[0x48 / sizeof(s32)] __attribute__((section(".bss")));
f32 lbl_802DA258[0xC / sizeof(f32)] __attribute__((section(".bss")));
s32 lbl_802DA264[0xC / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802DA270[0xC / sizeof(s32)] __attribute__((section(".bss")));
static u8 lbl_802DA27C[0x104] __attribute__((section(".bss")));
static u8 lbl_802DA380[0x8] __attribute__((section(".bss")));
static u8 lbl_802DA388[0xC] __attribute__((section(".bss")));
static u8 lbl_802DA394[0xC] __attribute__((section(".bss")));
struct kaminoc_s lbl_802DA3A0 __attribute__((section(".bss")));
static u8 lbl_802DA6CC[0xC] __attribute__((section(".bss")));
s32 lbl_802DA6D8[0x78 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802DA750[0xC / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802DA75C[0xC / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802DA768[0xC / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802DA774[0xC / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802DA780[0xC / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802DA78C[0xC / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802DA798[0x630C / sizeof(s32)] __attribute__((section(".bss")));
static u8 lbl_802E0AA4[0x4] __attribute__((section(".bss")));
static u8 lbl_802E0AA8[0x90] __attribute__((section(".bss")));
static u8 lbl_802E0B38[0x3C] __attribute__((section(".bss")));
f32 lbl_802E0B74[0x14 / sizeof(f32)] __attribute__((section(".bss")));
s32 lbl_802E0B88[0x4 / sizeof(s32)] __attribute__((section(".bss")));
void * lbl_802E0B8C[0x10 / sizeof(void *)] __attribute__((section(".bss")));
s32 lbl_802E0B9C[0x14 / sizeof(s32)] __attribute__((section(".bss")));
struct nuhspecial_s lbl_802E0BB0 __attribute__((section(".bss")));
s32 lbl_802E0BBC[0x8 / sizeof(s32)] __attribute__((section(".bss")));
static u8 lbl_802E0BC4[0x18] __attribute__((section(".bss")));
void * lbl_802E0BDC[0x8 / sizeof(void *)] __attribute__((section(".bss")));
struct levelstate_c6900_s lbl_802E0BE4 __attribute__((section(".bss")));
static u8 lbl_802E0C7C[0x4] __attribute__((section(".bss")));

extern s32 lbl_803EAD24[];

extern s32 lbl_803EAD30[];

extern s32 lbl_803EB044[];

extern s32 lbl_803EB048[];

extern s32 lbl_803EB04C[];

s32 NuSpecialFind(s32, s32 *, s32 *, s32);

s32 CheckAIMessage(s32, s32 *, s32);

s32 FindForceObject(void *, s32 *, s32);

extern s32 lbl_801A20AC[];

extern s32 lbl_801A20B4[];

extern s32 lbl_801A20C0[];

extern s32 lbl_801A20D0[];

extern s32 lbl_801A20E0[];

extern s32 lbl_801A20F0[];

extern s32 lbl_801A2100[];

extern s32 lbl_801A2110[];

extern s32 lbl_801A2120[];

extern s32 lbl_801A2130[];

extern s32 lbl_801A2140[];

extern s32 lbl_803EAD24[];

extern s32 lbl_803EAD30[];

extern s32 lbl_803EAD3C[];

extern s32 lbl_803EAD48[];

extern s32 lbl_803EAD54[];

extern s32 lbl_803EAD60[];

extern s32 lbl_803EAEC4[];

extern s32 lbl_80408F58;

extern s32 lbl_80409240;

extern s32 lbl_80409244;

extern s32 lbl_8040B154;

s32 ConfigureAllCharacters(s32);

s32 CheckStackOrder(s32);

s32 CheckAIMessage(s32, s32 *, s32);

extern s32 lbl_801A1E5C[];

extern s32 lbl_801A1E68[];

extern s32 lbl_80408F58;

extern s32 lbl_80409224;

extern s32 lbl_80409228;

s32 fn_80127518(s32);

extern s32 lbl_803EB044[];

s32 AddRainDropRipples();

s32 FindGameObject(s32, s32, s32);

s32 DrawBossHitPoints();

extern f32 lbl_801A4ED0[];

s32 DrawPaintPuzzle();

extern s32 lbl_804091F8;

extern s32 lbl_804093B8;

void fn_800C3A24(s32 *);

extern s32 lbl_801D6648[];

void DrawTimer(s32, s32, s32);

extern f32 lbl_801A4EE4[];

extern u8 lbl_8040B060[];

extern f32 lbl_8040B168;

s32 FindGameObject(s32, s32, s32);

s32 DrawBossHitPoints();

extern f32 lbl_801A4EEC[];

extern s32 lbl_804091F8;

extern s32 lbl_804093B8;

s32 NuSpecialExists(s32 *);

void NuSpecialSetVisibility(s32 *, s32);

extern s32 lbl_803EAD24[];

extern s32 lbl_803EAD30[];

extern u8 lbl_8040B060[];

s32 CheckAIMessage(s32, s32 *, s32);

extern s32 lbl_801A20B4[];

extern s32 lbl_80408F58;

extern s32 lbl_80409344;

extern s32 lbl_80409348;

extern f32 lbl_801A4F0C[];

extern s32 lbl_80408F2C;

extern void *lbl_80409368;

extern s32 lbl_804093B0;

extern s32 lbl_8040AF64;

extern s32 lbl_8040AF94;

s32 CheckAIMessage(s32, s32 *, s32);

extern s32 lbl_801A2E90[];

extern s32 lbl_80408F58;

extern s32 lbl_8040A6A8;

s32 DrawShop3D();

s32 Map_DrawMiniKits();

s32 ResetPlayerContexts(void *);

s32 ClearPlayerContext(void *);

s32 NewBuzz(s32, f32);

s32 SetProtocolDroidDeactivatedAction(void *);

extern f32 lbl_801A5258[];

extern f32 lbl_801A553C[];

extern f32 lbl_801A5540[];

extern void *lbl_80409570;

extern f32 lbl_8040B1E4;

s32 FindObstacle(s32, s32 *);

extern s32 lbl_801A2080[];

extern s32 lbl_801A2084[];

extern s32 lbl_801A2088[];

extern s32 lbl_801A208C[];

extern s32 lbl_801A2090[];

extern s32 lbl_801A2094[];

extern s32 lbl_801A2098[];

extern s32 lbl_801A209C[];

extern s32 lbl_801A20A0[];

extern s32 lbl_801A20A4[];

extern s32 lbl_803EAE44[];

s32 NewRumbleAllPlayers(f32, f32);

void UpdatePulses(PULSE_s *list);

void SetLastDoor();

void *FindDoor(struct lbl_80409410_s *, char *);

extern void *gPlayerPointers[];

extern s32 lbl_801A29B8[];

extern f32 lbl_801A29C8[];

extern f32 lbl_801A29CC[];

extern f32 lbl_801A29D0[];

extern s32 lbl_801D6648[];

extern u8 lbl_8040B060[];

s32 FindObstacle(s32, s32 *);

extern s32 lbl_801A1C90[];

extern s32 lbl_801A1C98[];

extern s32 lbl_801A1CA0[];

extern s32 lbl_801A1CA8[];

extern s32 lbl_803EAE44[];

extern s32 lbl_801A1CBC[];

extern s32 lbl_801A1CC8[];

extern s32 lbl_801A1CD4[];

extern s32 lbl_803EAEC4[];

s32 FindObstacle(s32, s32 *);

extern s32 lbl_801A1D64[];

extern s32 lbl_801A1D70[];

extern s32 lbl_801A1D80[];

extern s32 lbl_803EAE44[];

s32 FindObstacle(s32, s32 *);

extern s32 lbl_801A1E78[];

extern s32 lbl_803EAE44[];

s32 FindGameObject(s32, s32, s32);

s32 DrawBossHitPoints();

extern f32 lbl_801A4ECC[];

extern s32 lbl_801A2220[];

extern s32 lbl_803EAEC4[];

extern s32 lbl_801A2470[];

extern s32 lbl_803EAEC4[];

s32 InitPaintPuzzle(s32);

s32 CheckAIMessage(s32, s32 *, s32);

s32 fn_8014CF8C(s32);

extern s32 lbl_801A25B8[];

extern s32 lbl_80408F58;

extern s32 lbl_8040B19C;

extern s32 lbl_801A2628[];

extern s32 lbl_801A2630[];

extern s32 lbl_801A2638[];

extern s32 lbl_801A2640[];

extern s32 lbl_803EAEC4[];

extern s32 lbl_804092C4;

extern s32 lbl_801A2B7C[];

extern s32 lbl_801A2B84[];

extern s32 lbl_803EAEC4[];

extern s32 lbl_801A1BA8[];

extern s32 lbl_803EAEC4[];

extern s32 lbl_8040B154;

extern s32 lbl_801A2BA8[];

extern s32 lbl_803EAEC4[];

s32 CheckAIMessage(s32, s32 *, s32);

s32 FindCutSceneInst(s32, s32);

extern s32 lbl_801A2BB8[];

extern s32 lbl_801A2BC8[];

extern s32 lbl_80408F58;

extern s32 lbl_8040934C;

extern s32 lbl_80409350;

extern s32 lbl_80409354;

extern s32 lbl_801A2C08[];

extern s32 lbl_803EAEC4[];

extern s32 lbl_801A2CE0[];

extern s32 lbl_801A2CEC[];

extern s32 lbl_801A2CFC[];

extern s32 lbl_801A2D0C[];

extern s32 lbl_801A2D1C[];

extern s32 lbl_803EAEC4[];

extern s32 lbl_801A2D30[];

extern s32 lbl_803EAEC4[];

extern f32 lbl_801A4F14[];

extern s32 lbl_80408F2C;

extern s32 lbl_804093B0;

extern s32 lbl_8040AF64;

extern s32 lbl_8040AF94;

extern s32 lbl_803FD4E0[];

extern s32 lbl_80409484;

s32 NuSpecialFind(s32, s32 *, s32 *, s32);

s32 FindForceObject(void *, s32 *, s32);

extern s32 lbl_801A2EA4[];

extern s32 lbl_801A2EA8[];

extern s32 lbl_801A2EAC[];

extern s32 lbl_801A2EB0[];

extern s32 lbl_801A2EB4[];

extern s32 lbl_801A2EB8[];

extern s32 lbl_801A2EBC[];

extern s32 lbl_801A2EC0[];

extern s32 lbl_801A2EC4[];

extern s32 lbl_801A2EC8[];

extern s32 lbl_801A2ECC[];

extern s32 lbl_801A2ED0[];

extern s32 lbl_801A2ED4[];

extern s32 lbl_801A2ED8[];

extern s32 lbl_801A2EDC[];

extern s32 lbl_801A2EE0[];

extern s32 lbl_801A2EE4[];

extern s32 lbl_801A2EE8[];

extern s32 lbl_801A2EEC[];

extern s32 lbl_801A2EF0[];

extern s32 lbl_801A2EF4[];

extern s32 lbl_803EAEC4[];

extern s32 lbl_803ED350[];

extern s8 lbl_8040936C;

extern s8 lbl_8040A6AC;

s32 NuAnimDataFixPtrs();

extern s32 lbl_801A1AEC[];

extern s32 lbl_801A1AF8[];

extern s32 lbl_801A1B08[];

extern s32 lbl_801A1B18[];

extern s32 lbl_801A1B28[];

extern s32 lbl_801A1B38[];

extern s32 lbl_801A1B48[];

extern s32 lbl_801A1B58[];

extern s32 lbl_801A1B68[];

extern s32 lbl_801A1B78[];

extern s32 lbl_801A1B88[];

extern s32 lbl_801A1B98[];

extern u8 lbl_803EACC9[];

extern s32 lbl_801A1D90[];

extern s32 lbl_801A1D98[];

extern s32 lbl_801A1DA4[];

extern s32 lbl_801A1DB0[];

extern s32 lbl_801A1DBC[];

extern s32 lbl_801A1DC8[];

extern s32 lbl_801A1DD4[];

extern s32 lbl_801A1DE0[];

extern s32 lbl_801A1DEC[];

extern s32 lbl_801A1DF8[];

extern s32 lbl_801A1E04[];

extern s32 lbl_801A1E10[];

extern s32 lbl_801A1E1C[];

extern s32 lbl_801A1E28[];

extern s32 lbl_801A1E34[];

extern s32 lbl_801A1E40[];

extern s32 lbl_801A1E4C[];

extern s32 lbl_803EB038[];

extern s32 lbl_803EB050[];

extern s32 lbl_803EB054[];

extern s32 lbl_803EB058[];

extern s32 lbl_803EB05C[];

extern s32 lbl_803EB060[];

extern s32 lbl_803EB064[];

extern s32 lbl_803EB068[];

extern s32 lbl_803EB06C[];

extern s32 lbl_803EB070[];

extern s32 lbl_803EB074[];

extern s32 lbl_803EB078[];

extern s32 lbl_803EB07C[];

s32 NuSpecialGetDrawMtx(s32 *);

s32 fn_8006DCD4(s32 *, s32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

/* Shared by the level exit callbacks: the side of the scene spline (world +0x1974) that the
 * players' average position (or `pos`) lies on picks `yes` or `no`. */
static inline void exit_by_spline(struct nuvec_s *pos, s32 yes, s32 no) {
    struct nuvec_s tmp;
    struct nuvec_s *p;
    struct nugspline_s *spl;
    s8 *pts;
    s16 size;

    p = NULL;
    spl = lbl_80409410->unk1974;
    if (spl != NULL) {
        if (pos != NULL) {
            tmp = *pos;
            p = &tmp;
        } else if (AveragePlayerPos(&tmp, NULL) != 0) {
            p = &tmp;
        }
        if (p != NULL) {
            pts = spl->pts;
            size = spl->ptsize;
            if (InsideLineXZ(tmp.x, tmp.z, (*(f32 *)((s8 *)(pts) + (0))), (*(f32 *)((s8 *)(pts) + (8))), (*(f32 *)((s8 *)(&pts[size]) + (0))), (*(f32 *)((s8 *)(&pts[size]) + (8)))) != 0) {
                lbl_804093B8 = yes;
            } else {
                lbl_804093B8 = no;
            }
        }
    }
}

extern s32 lbl_801A1D04[];

extern s32 lbl_803EB038[];

extern s32 lbl_801A1EC4[];

extern s32 lbl_801A1ED4[];

extern s32 lbl_801A1EE4[];

extern f32 lbl_801A1EFC[];

extern s32 lbl_803EB084[];

extern s32 lbl_803EB090[];

extern s32 lbl_803EB09C[];

extern s32 lbl_803EB0A8[];

extern s32 lbl_8040A670;

extern f32 lbl_801A1F28[];

extern s32 lbl_803EB0B4[];

extern s32 lbl_803EB0C0[];

extern s32 lbl_803EB0CC[];

extern s32 lbl_8040922C;

extern s32 lbl_80409230;

extern s32 lbl_80409234;

s32 NuSpecialGetVisibility(s32 *);

/* Retake_D (exit) and Retake_E (update) lifts: each special's instance animation plays
 * a start sound once while running (flags < 0) and a stop sound at its end frame. Live in
 * Retake_E (2026-11-08): the specials are lift_r2_lift*, end frame 64, ltime 1 at rest. */
#define NuSpecialExistsFn ((s32 (*)(struct nuhspecial_s *))NuSpecialExists)

extern s32 lbl_801A25D4[];

extern s32 lbl_801A25DC[];

extern s32 lbl_801A25E4[];

extern s32 lbl_801A25EC[];

extern s32 lbl_801A25F4[];

extern s32 lbl_801A25FC[];

extern s32 lbl_801A2604[];

extern s32 lbl_801A260C[];

extern s32 lbl_803EB12C[];

extern s32 lbl_803EB138[];

extern s32 lbl_803EB144[];

extern s32 lbl_803EB150[];

extern s32 lbl_803EB15C[];

extern s32 lbl_803EB168[];

extern s32 lbl_803EB174[];

extern s32 lbl_803EB180[];

extern s8 lbl_8040A68C;

s32 PauseMenu_HandleEntry1(s32 *);

s32 NuSpecialGetDrawMtx(s32 *);

extern s32 lbl_801A1BD0[];

extern s32 lbl_801A1BE4[];

extern s32 lbl_8040A658;

extern s32 lbl_8040A65C;

s32 PauseMenu_HandleEntry1(s32 *);

s32 NuSpecialGetDrawMtx(s32 *);

extern s32 lbl_801A1BE4[];

extern s32 lbl_801A1BEC[];

extern s32 lbl_8040A660;

extern s32 lbl_8040A664;

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

extern s32 lbl_801A269C[];

extern s32 lbl_801A26A4[];

extern s32 lbl_801A26AC[];

extern s32 lbl_801A26B4[];

extern s32 lbl_801A26BC[];

extern s32 lbl_801A26C4[];

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

extern s32 lbl_801A2B00[];

extern s32 lbl_801A2B10[];

extern u8 lbl_803EAD09[];

extern f32 lbl_801A4EF4[];

extern f32 lbl_801A4EF8[];

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

extern f32 lbl_801A4EFC[];

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

s32 SetObstacleChainPhase(struct lbl_80409410_s *, s8, s32, s32);

extern s32 lbl_801A307C[];

extern s16 lbl_803ED3AC[];

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

void fn_8000CBF4(void *, void *, void *, void *);

extern f32 lbl_801A4C28[];

extern const f32 lbl_801A4C2C[];

extern const f32 lbl_8019FEE0[];

extern f32 lbl_80408E9C;

extern f32 lbl_801A1A08[];

s32 NewCutScene(s32);

/* Maul_F: the first three blocks track force-object lifts (lbl_803EAEC4 entries hold a
 * nuhspecial_s at +4; confirmed live) and the last three track special lifts. The
 * duplicated 0x7E fallback keeps the retail placement of the r29-r31 re-`lis`. */
extern s32 lbl_801A2150[];

extern s32 lbl_801A2164[];

extern s32 lbl_801A2170[];

extern f32 lbl_801A217C[];

extern f32 lbl_801A2180[];

extern s32 lbl_801D68E4[];

extern s32 lbl_803EAD48[];

extern s32 lbl_803EAD54[];

extern s32 lbl_803EAD60[];

extern s32 lbl_803EAEC4[];

extern s32 lbl_80408F2C;

extern s32 lbl_80408FE0;

extern s32 lbl_804091F8;

extern s32 lbl_80409240;

extern s32 lbl_804093B0;

extern s32 lbl_8040AF64;

extern s32 lbl_8040AF94;

extern u8 lbl_8040B060[];

extern s32 lbl_8040B154;

extern s32 lbl_803EAEC8[];

extern s32 lbl_803EAECC[];

extern s32 lbl_801A2194[];

extern s32 lbl_803EB120[];

extern u8 lbl_8040A67E;

extern s32 lbl_8040B158;

extern s32 lbl_801A21A8[];

extern s32 lbl_801A21B4[];

extern s32 lbl_801A21C0[];

extern s32 lbl_801A21CC[];

extern s32 lbl_801A21D8[];

extern s32 lbl_801A21E4[];

extern s32 lbl_801A21F0[];

extern s32 lbl_801A21FC[];

extern s32 lbl_803EAEC4[];

extern s8 lbl_8040A683;

extern s32 lbl_8038E7A0[];

extern u8 lbl_803E0199[];

extern s32 lbl_8040AFAC;

extern s32 lbl_801A1EA4[];

extern s32 lbl_801A1EAC[];

extern s32 lbl_801A1EB4[];

extern s32 lbl_801A1EBC[];

extern s32 lbl_803EB084[];

extern s32 lbl_803EB090[];

extern s32 lbl_803EB09C[];

extern s32 lbl_803EB0A8[];

extern s32 lbl_8040A668;

extern s32 lbl_8040A66C;

extern s32 lbl_8040A670;

extern s32 lbl_801A1F00[];

extern s32 lbl_801A1F10[];

extern s32 lbl_801A1F20[];

extern s32 lbl_803EB0B4[];

extern s32 lbl_803EB0C0[];

extern s32 lbl_803EB0CC[];

extern s32 lbl_8040922C;

extern s32 lbl_80409230;

extern s32 lbl_80409234;

s32 fn_8006DCD4(s32 *, s32);

s32 UpdatePaintPuzzle();

extern s32 lbl_801A25C8[];

extern f32 lbl_801A4ED4[];

extern f32 lbl_801A4ED8[];

extern s32 lbl_8040B18C;

extern void *memset();

extern s32 lbl_803EAAA0[];

extern s32 lbl_804091E0;

extern void *memset();

extern s32 lbl_803E8690[];

extern s32 lbl_8040A64C;

extern void *memset();

s32 APIObjectDestroyAll(s32);

extern void *lbl_80409430;

extern s32 lbl_8040B058;

void StoreProgressAICharacter(void);

s32 StoreProgressObstacles(s32);

s32 StoreProgressForce(s32);

s32 StoreProgressCoins(s32, ...);

s32 StoreProgressTurrets(s32);

extern s32 lbl_803E8284[];

extern u8 NuTimeBar_DefaultColours[];

s32 fn_8002B3A0(s32);

extern void *lbl_80408DF0;

extern f32 lbl_8019FF08[];

extern f32 lbl_8019FF0C[];

extern s32 lbl_8040AF5C;

s32 Menu_CloseCurrent();

s32 GoThroughDoor(s32, s32);

s32 Menu_CloseCurrent();

extern s32 lbl_804090E0;

extern s32 lbl_804090F4;

extern s32 lbl_804093B0;

extern s32 lbl_8040AFF0;

extern s32 lbl_8040AFF8;

s32 RemoveGameObject(void *);

extern void *lbl_80409430;

extern s32 lbl_8040B058;

s32 NuSpecialGetVisibility(s32 *);

void fn_8006DE5C(s32, s32);

extern s32 lbl_80408FE0;

s32 InsideLineXZ(f32, f32, f32, f32, f32, f32);

extern f32 lbl_8019FE90[];

extern f32 lbl_8019FE94[];

extern f32 lbl_8019FE98[];

extern const f32 lbl_801A5268[];

extern const f32 lbl_801A526C[];

extern const f32 lbl_801A5270[];

void Menu_Open(s32, s32, s32);

extern s8 gDifficulty[];

void *AISysFindArea(void *, void *);

extern s32 lbl_801A1CB0[];

extern s32 lbl_803EB004[];

s32 ReleaseForce(void *, s32);

f32 NuFsqrt(f32);

s16 fn_8000ABDC(f32, f32);

extern u16 lbl_8040B05C;

extern s16 lbl_8040B120;

/* These retail symbols overlap. The halfword read follows the word store. */
extern volatile s32 lbl_8040B124;

extern volatile u16 lbl_8040B126;

f32 fn_8000ED40(f32);

typedef struct { char pad[0x130]; f32 f130; f32 f134; char pad2[0x176-0x138]; s8 b176; s8 b177; } AFFD8Obj;

void JudderGameCamera(AFFD8Obj *, s8, s8, f32);

s32 NuSpecialExists(s32 *);

s32 GetMenuID();

extern f32 lbl_801A1AD4[];

extern f32 lbl_801A1AD8[];

extern s32 lbl_803EAD24[];

extern f32 lbl_80408E9C;

extern f32 lbl_8040B14C;

extern f32 lbl_8040B150;

static inline void fn_800BB6D8_approach(f32 *v, f32 t) {
    if (*v > t) {
        *v -= 2.0f * lbl_80408E9C;
        if (*v < t) {
            *v = t;
        }
    } else if (*v < t) {
        *v += 2.0f * lbl_80408E9C;
        if (*v > t) {
            *v = t;
        }
    }
}

s32 fn_8006D1BC(s16, s32);

s32 fn_8006DCD4(s32 *, s32);

void ResetTimer(f32 *, f32);

s32 fn_8010CA18(s32, s32 *, s32 *);

extern f32 NuRndrHackWaterLevel[];

extern const f32 lbl_801A0414[];

extern const f32 lbl_801A0418[];

extern s32 lbl_804086E8;

extern s32 lbl_804086EC;

extern s32 lbl_80408F7C;

extern s32 lbl_80408F80;

extern s32 lbl_80408FE0;

extern f32 lbl_804090EC;

extern s32 lbl_804091F8;

extern s32 lbl_804091FC;

extern s32 lbl_804093B0;

extern const s32 str_Confirm[];

extern s32 lbl_801A2614[];

extern s32 lbl_801D6524[];

extern s32 lbl_801D6530[];

s32 FindForceObject(void *, s32 *, s32);

extern s32 lbl_801A23CC[];

extern s32 lbl_801A23E0[];

extern s32 lbl_801A23F4[];

extern s32 lbl_801A2408[];

extern s32 lbl_801A241C[];

extern s32 lbl_801A2430[];

extern s32 lbl_801A2444[];

extern s32 lbl_801A244C[];

extern s32 lbl_801A2460[];

extern s32 lbl_803EAE44[];

extern s32 lbl_803EAEC4[];

extern s32 lbl_8040B15C;

extern s32 lbl_8040B160;

f32 NuSinApprox(s32);

void DrawMenuEntryEx(void *, s32, s32);

extern f32 NuRndrHackWaterLevel[];

extern f32 lbl_801A0178[];

extern f32 lbl_801A017C[];

extern f32 lbl_801A0180[];

extern f32 lbl_801A0184[];

extern char *lbl_803DED88[];

extern s32 lbl_80408A30;

extern s32 lbl_80408A54;

extern f32 lbl_804090E8;

extern f32 lbl_8040B0BC;

extern f32 str_MenuSelect[];

s32 NuSpecialFind(s32, s32 *, s32 *, s32);

s32 NuSpecialExists(s32 *);

void NuSpecialSetVisibility(s32 *, s32);

s32 SetObstacleVisibility(s32, s32);

s32 FindForceObject(void *, s32 *, s32);

extern s32 lbl_801A29D4[];

extern s32 lbl_801A29DC[];

extern s32 lbl_801A29E4[];

extern s32 lbl_801A29EC[];

extern s32 lbl_801A29F8[];

extern s32 lbl_801A2A04[];

extern s32 lbl_801A2A10[];

extern s32 lbl_801A2A1C[];

extern s32 lbl_801A2A28[];

extern s32 lbl_801A2A34[];

extern s32 lbl_801A2A40[];

extern s32 lbl_801A2A4C[];

extern s32 lbl_801A2A58[];

extern s32 lbl_801A2A64[];

extern s32 lbl_801A2A70[];

extern s32 lbl_801A2A78[];

extern s32 lbl_801A2A80[];

extern s32 lbl_801A2A88[];

extern s32 lbl_801A2A90[];

extern s32 lbl_801A2A98[];

extern s32 lbl_801A2AA0[];

extern s32 lbl_801A2AA8[];

extern s32 lbl_801D6774[];

extern s32 lbl_803EAD24[];

extern s32 lbl_803EAE14[];

extern s32 lbl_803EAE20[];

extern s32 lbl_803EAE44[];

extern s32 lbl_803EAEC4[];

typedef struct {
    s32 *name;
    char pad[0xE];
    s16 flag;
} LevelSpecialEntry;

void UpdatePodRaceLapDisplay(void);

extern s32 gPlayer1Pointer[];

extern s32 gPlayerTotalStuds;

extern s32 gTrueJediTotal;

extern f32 lbl_801A5354[];

extern f32 lbl_801A5358[];

extern f32 lbl_801A535C[];

extern f32 lbl_801A5360[];

extern f32 lbl_801A5364[];

extern u8 lbl_803E028C[];

extern f32 lbl_80408E9C;

extern f32 lbl_80408F00;

extern s32 lbl_80409118;

extern s32 lbl_8040912C;

extern s32 lbl_804091F8;

extern f32 lbl_8040A6BC;

extern f32 lbl_8040A6C0;

extern f32 lbl_8040A6C4;

extern s32 lbl_8040AFAC;

extern f32 lbl_8040B0D0;

extern f32 lbl_8040B1BC;

extern f32 lbl_8040B1C0;

extern f32 lbl_8040B1C4;

extern f32 lbl_8040B1D8;

extern f32 lbl_8040B1DC;

extern f32 lbl_8040B1E0;

static inline void fn_800D64B0_approach(f32 *v, f32 t) {
    if (*v > t) {
        *v -= lbl_80408E9C;
        if (*v < t) {
            *v = t;
        }
    } else if (*v < t) {
        *v += lbl_80408E9C;
        if (*v > t) {
            *v = t;
        }
    }
}

#define FN_800D64B0_APPROACHK(v, k)                     \
    if ((v) > lbl_801A5358[0]) {                        \
        (v) -= lbl_80408E9C * (k);                      \
        if ((v) < lbl_801A5358[0]) {                    \
            (v) = lbl_801A5358[0];                      \
        }                                               \
    } else if ((v) < lbl_801A5358[0]) {                 \
        (v) += lbl_80408E9C * (k);                      \
        if ((v) > lbl_801A5358[0]) {                    \
            (v) = lbl_801A5358[0];                      \
        }                                               \
    }

extern f32 lbl_804094D0;

extern f32 lbl_804094F0;

extern f32 lbl_804094F4;

extern f32 lbl_804094F8;

extern f32 lbl_804094FC;

s32 fn_8009CD4C(char *name, char *out);

void Text3DEx(char *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8, u8);

void Text3D(char *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8);

void SmartTextEx(char *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8, f32, s32, void *, s32, s32);

void *NuCameraGetViewMtx(void);

void fn_8000D134(struct numtx_s *, struct numtx_s *, void *);

void fn_8000DCE0(struct numtx_s *, struct nuvec_s *);

s32 fn_800272A0(s32 *, s32, f32);

void fn_800D0374(s32, s32, s32, s32, s32);

extern f32 lbl_8040B094;

extern f32 lbl_8040B098;

static inline void LevelsDrawSpecial(f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, s32 arg0, s32 arg1,
                                     s32 arg2, void *special, s32 arg4, f32 alpha) {
    struct numtx_s mtx;
    struct nuvec_s scale;
    f32 zero = 0.0f;

    if (alpha > zero && special != NULL && NuSpecialExists((s32 *)special) != 0
        && (sx != zero || sy != zero || sz != zero)) {
        scale.x = sx;
        scale.y = sy;
        scale.z = sz;
        fn_8000DCE0(&mtx, &scale);
        fn_800D0374((s32)&mtx, arg4, arg0, arg1, arg2);
        mtx._30 = x * lbl_8040B098;
        mtx._31 = y * lbl_8040B094;
        mtx._32 = z;
        fn_8000D134(&mtx, &mtx, NuCameraGetViewMtx());
        fn_800272A0((s32 *)special, (s32)&mtx, alpha);
    }
}

f32 NuFmod(f32, f32);

extern f32 lbl_801A0500[];

extern f32 lbl_801A0504[];

extern f32 lbl_801A0508[];

extern f32 lbl_803E0108[];

extern f32 NuRndrHackWaterLevel[];

extern f32 lbl_803EAB60[];

extern f32 lbl_803EAB70[];

extern f32 lbl_803E8640[];

extern f32 lbl_803E8420[];

extern f32 lbl_803E8394[];

extern f32 lbl_803E8650[];

extern f32 lbl_80408E9C;

extern s32 lbl_80408F20;

extern f32 lbl_8040AFA0;

extern s32 lbl_80409138;

extern s32 lbl_8040AF10;

extern f32 lbl_8040AF74;

extern f32 lbl_8040AF88;

extern f32 lbl_803E839C[];

void UpdateGameMessages(void);

inline static void LevelAdvanceClock(f32 *clock)
{
    f32 previous = clock[0];
    f32 step = lbl_80408E9C;
    f32 phase = clock[2] + step;
    f32 period = lbl_801A0500[0];

    clock[0] = previous + step;
    clock[1] = previous;
    clock[2] = phase;
    if (phase >= period) {
        f32 wrap = period;
        asm("" : "+f"(wrap));
        do {
            phase -= wrap;
        } while (phase >= wrap);
        clock[2] = phase;
    }
    ++(*(s32 *)&clock[3]);
}

extern f32 lbl_803E839C[];

extern s32 lbl_80409520;

extern f32 lbl_80409524;

extern f32 lbl_80409528;

extern f32 lbl_8040952C;

void KillBossCompleteLevel(s32, s32, f32);

s32 NewCutScene(s32);

extern f32 lbl_801A2BA4[];

extern f32 lbl_80408E9C;

extern s32 lbl_804091F8;

extern u8 lbl_8040B060[];

extern f32 lbl_8040B0C8;

extern s32 lbl_801A1F60[];

extern s32 lbl_801A1F74[];

extern s32 lbl_801A1F88[];

extern s32 lbl_801A1F98[];

extern s32 lbl_801A1FA8[];

extern s32 lbl_801A1FB4[];

extern s32 lbl_801A1FC0[];

extern s32 lbl_801A1FD0[];

extern s32 lbl_801A1FE0[];

extern s32 lbl_803EAED0[];

extern s32 lbl_803EB0D8[];

extern s32 lbl_803EB0E4[];

extern s32 lbl_803EB0F0[];

extern s32 lbl_803EB0FC[];

extern s32 lbl_803EB108[];

extern s32 lbl_803EB114[];

extern s32 lbl_80409238;

extern s32 lbl_8040923C;

extern s8 lbl_8040A674;

extern s8 lbl_8040A675;

extern s8 lbl_8040A676;

extern s8 lbl_8040A677;

extern s8 lbl_8040A678;

extern s8 lbl_8040A679;

extern s8 lbl_8040A67A;

extern s8 lbl_8040A67B;

extern s8 lbl_8040A67C;

extern s8 lbl_8040A67D;

s32 AddPartDebris(s32, s32, s32);

s32 AddGameDebris(s32, s32, s32);

extern f32 lbl_801A206C[];

extern f32 lbl_801A2070[];

extern f32 lbl_801A2074[];

extern f32 lbl_801A2078[];

extern f32 lbl_801A207C[];

extern s32 lbl_801A1FE8[];

extern s32 lbl_801A1FF4[];

extern s32 lbl_801A2000[];

extern s32 lbl_801A2014[];

extern s32 lbl_801A2024[];

extern s32 lbl_801A2034[];

extern s32 lbl_801A2048[];

extern s32 lbl_801A205C[];

extern s32 lbl_803EAEC4[];

s32 fn_8000E250(s32, s32);

s32 fn_8000E3C0(s32, s32);

s32 fn_8000E540(s32, s32);

void NewRumble(s32, f32);

s32 NewBuzz(s32, f32);

s32 ReleaseForce(void *, s32);

extern s32 gPlayer1Pointer[];

extern f32 lbl_801A19A0[];

extern f32 lbl_801A19A4[];

extern void *lbl_80409430;

extern s32 lbl_8040B058;

f32 NuCosApprox(s32);

f32 fn_8000CD08(void *, s32, struct nuvec_s *);

void PartKill_ForceThrow(s32 arg0);

void Boulder_Move(void *);

extern const f32 lbl_801A19D4[];

extern const f32 lbl_801A19D8[];

extern s32 lbl_80408888;

extern void *lbl_8040AEFC;

s32 OpenDoorObstacle(s32, s32, s32, s32, f32);

s32 NewPickupDebris(s32);

extern f32 lbl_801A20A8[];

extern u8 lbl_803EAF8E[];

s32 NuSplineFind(s32, s32);

s32 NuStrCat(s32 *, s32 *);

s32 NuStrCpy(s32 *, s32);

s32 Shop_Init();

void InitMapAI(void);

s32 Map_InitMiniKits();

s32 Map_LockUnlockDoors();

extern s32 lbl_801A3000[];

extern s32 lbl_801A3008[];

extern s32 lbl_801A300C[];

extern s32 lbl_801A3010[];

extern s32 lbl_801A3014[];

extern s32 lbl_801A3018[];

extern s32 lbl_801A3024[];

extern s32 lbl_801A3030[];

extern s32 lbl_801A303C[];

extern s32 lbl_801A3048[];

extern s32 lbl_801A3058[];

extern s32 lbl_801A3068[];

extern f32 lbl_801A3078[];

struct Fn800CA388Ep {
    s16 *levels;
    void *x4;
    u8 pad8[0x60];
};
extern struct Fn800CA388Ep lbl_801DC074[];

s32 NuSpecialFind(s32, s32 *, s32 *, s32);

s32 fn_8002A4B0(s32 *, s32 *, s32 *);

extern s32 lbl_801A161C[];

extern s32 lbl_801A1630[];

extern s32 lbl_801A1638[];

extern s32 lbl_801A1640[];

extern s32 lbl_801A1648[];

extern s32 lbl_803E8660[];

extern s32 lbl_80408F64;

extern s32 lbl_80408F6C;

extern s32 lbl_80408F70;

s32 DrawBossHitPoints(void *);

extern f32 lbl_801A4F00[];

extern s32 lbl_80409348;

void DrawPlayerIcon(s32, f32, f32, f32, s32, f32, f32, f32, s32);

void DrawHitPoints(u8 *, s32, f32, f32, f32);

extern f32 lbl_801A54FC[];

extern f32 lbl_801A5500[];

extern f32 lbl_801A5504[];

extern f32 lbl_80408F00;

extern f32 lbl_80409534;

extern f32 lbl_80409538;

extern f32 lbl_8040953C;

extern f32 lbl_80409540;

s32 NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *);

void *NuCameraGetViewMtx(void);

void fn_8000D134(struct numtx_s *, struct numtx_s *, void *);

void fn_8000DCE0(struct numtx_s *, struct nuvec_s *);

extern f32 lbl_801A54F4[];

extern f32 lbl_8040B094;

extern f32 lbl_8040B098;

s32 NuStrLen(char *);

s32 fn_8009CD4C(char *name, char *out);

s32 fn_800272A0(s32 *, s32, f32);

extern f32 lbl_801A54F0[];

extern s32 lbl_801A2184[];

extern s32 lbl_801A218C[];

s32 Menu_CloseCurrent();

s32 PauseMenu_HandleEntry1(s32 *);

s32 NewGameMode(s32);

s32 InitPositions(s32);

extern s32 lbl_80409158;

extern s32 lbl_8040915C;

extern s32 lbl_8040AFF4;

extern const s32 str_Cancel[];

extern const s32 str_Confirm[];

extern s32 lbl_801A1CE0[];

extern s32 lbl_801A1CEC[];

extern s32 lbl_801A1CF8[];

extern s32 lbl_803EB014[];

extern s32 lbl_803EB020[];

extern s32 lbl_803EB02C[];

extern s32 lbl_80409214;

extern s32 lbl_80409218;

extern s32 lbl_8040921C;

extern s32 lbl_80409220;

extern s32 lbl_801A2B98[];

extern s32 lbl_803EACC4[];

int sprintf(void *, void *, ...);

extern s32 lbl_801A2C14[];

extern s32 lbl_801A2C1C[];

extern s32 lbl_801A2C24[];

extern s32 lbl_801A2C2C[];

extern s32 lbl_801A2C38[];

extern s32 lbl_801A2C44[];

extern s32 lbl_801A2C50[];

extern s32 lbl_801A2C5C[];

extern f32 lbl_801A2C68[];

extern s32 lbl_802DA1E8[];

extern s32 lbl_803E04F0[];

extern s32 lbl_803EAD24[];

extern s32 lbl_803EAD9C[];

extern s32 lbl_803EADD8[];

extern s32 lbl_803EADE4[];

extern s32 lbl_803EADF0[];

extern s32 lbl_803EADFC[];

extern s32 lbl_803EAE44[];

extern s32 lbl_803EAEC4[];

extern s32 lbl_803ED320[];

extern s32 lbl_8040935C;

extern f32 lbl_8040A6A4;

s32 SetAIMessage(s32, s32 *, s32, f32);

s32 CheckAIMessage(s32, s32 *, s32);

extern s32 lbl_801A20B4[];

extern s32 lbl_801A2AE4[];

extern s32 lbl_801A2AF0[];

extern f32 lbl_801A4EE8[];

extern s32 lbl_80408F58;

s32 CloseDoorObstacle(s32, void *);

typedef struct {
    char pad[0x28];
    s8 *a[4];
    s32 n;
    s8 *b[4];
} C0438Tbl;

extern f32 lbl_801A5530[];

extern f32 lbl_801A5534[];

extern f32 lbl_80409A70;

extern f32 lbl_8040A6BC;

extern f32 lbl_8040A6C4;

extern f32 lbl_8040B0D0;

extern f32 lbl_8040B1BC;

extern f32 lbl_8040B1C0;

extern f32 lbl_8040B1C4;

extern f32 lbl_8040B1D8;

extern f32 lbl_8040B1DC;

extern f32 lbl_8040B1E0;

extern s32 lbl_801A2DE8[];

extern f32 lbl_801A4F08[];

extern f32 lbl_801A5248[];

extern f32 lbl_801A524C[];

extern f32 lbl_801A5250[];

extern f32 lbl_801A5240[];

extern f32 lbl_801A5244[];

void VaderAStartCollapseStage(void);

void DrawTimer(s32, s32, s32);

s32 fn_80127518(s32);

extern s32 lbl_803EB044[];

extern u8 lbl_801D53C8[];

s32 ResetForceObject(void *);

extern s32 lbl_8038E7A0[];

extern u8 lbl_803E0199[];

extern s32 lbl_8040AFAC;

extern f32 lbl_801A5538[];

extern s16 lbl_801DCB5C[];

s32 KillParts(void *, s32, s32, s32);

extern s32 lbl_80409444;

s32 fn_80044F28(s32, s32, f32, f32, f32);

extern f32 lbl_8019FEEC[];

s32 Map_LockUnlockDoors();

extern s32 lbl_803E0298[];

extern s32 lbl_804093E0;

typedef struct DMH1Ent { u8 a; u8 b; u8 pad[6]; } DMH1Ent;

typedef struct DMH1Tbl { u8 pad[0x110]; DMH1Ent e[0x16]; } DMH1Tbl;

typedef struct D4Tbl { u8 pad[0x14]; s32 a[8]; } D4Tbl;

extern f32 lbl_801A523C[];

s16 NuPortalWhichRoom(void *, void *);

typedef struct AC728Flags { u32 pad : 25; u32 b40 : 1; u32 b20 : 1; u32 lo : 5; } AC728Flags;

s32 NuSpecialExists(s32 *);

extern f32 lbl_801A4EE0[];

extern s32 lbl_801D6774[];

extern f32 lbl_801A4F10[];

extern f32 lbl_801A4EF0[];

/* AI path locator (OpenSaga AIPathFindLocator result): position, then a u16 direction. */
struct ailocator_s {
    u8 pad0[0x10];
    struct nuvec_s position;
    u8 pad1C[2];
    u16 direction;
};

/* CruiserC level state (lbl_802E0B9C, cleared by CruiserCReset). */
struct cruiserc_s {
    f32 *dookuFight;              /* AI message "DookuFight" */
    s32 countDooku;
    f32 *freePalpatine;           /* AI message "FreePalpatine"; value at +0x28 */
    s8 *palpatine;
    struct ailocator_s *palpatineLocator;
};

#define cruiser_c (*(struct cruiserc_s *)lbl_802E0B9C)

struct ailocator_s *AIPathFindLocator(s32, s32 *);

extern s32 lbl_801A2B20[];

extern s32 lbl_801A2B30[];

extern f32 lbl_801A2B3C[];

s32 StartDoorPositions();

extern s32 lbl_8040B110;

extern s32 lbl_8040B190;

extern f32 lbl_801A4F9C[];

extern f32 lbl_80408E9C;

extern f32 lbl_801A511C[];

extern f32 lbl_801A5120[];

extern void *lbl_80408DF0;

extern void *lbl_804093A8;

extern s32 lbl_8040AFC4;

extern f32 lbl_8019FEF8[];

extern f32 lbl_8019FEFC[];

extern s32 lbl_8040913C;

extern s32 lbl_804093C0;

extern s16 lbl_803ED3AC[];

void MenuReset(void);

s32 UpdateShop();

void MenuRememberCursor(void *);

s32 fn_8007AC44();

int memcmp(void *, void *, u32);

extern s32 gMenuDepth;

extern s32 gMenuStack[];

extern f32 lbl_801A03B0[];

extern f32 lbl_801A03B4[];

extern f32 lbl_801A03B8[];

extern s32 lbl_803E8430[];

extern s32 lbl_80409124;

extern s32 lbl_80409B98;

extern f32 lbl_8040AFA0;

extern f32 lbl_8040B0C8;

extern s32 lbl_8040B0CC;

extern f32 lbl_8040B0D0;

extern f32 lbl_8040B0D4;

extern s32 str_menuBack2[];

extern const f32 lbl_8019FEC0[];

extern const f32 lbl_8019FED0[];

extern const f32 lbl_8019FED4[];

extern const f32 lbl_8019FED8[];

void ScaleGameObject(void *);

extern s32 MenuHeader[];

extern s32 lbl_80409088;

extern f32 lbl_8040993C;

extern s32 lbl_8040B06C;

extern f32 lbl_8040B070;

extern f32 lbl_8040B074;

extern f32 lbl_8040B078;

extern f32 lbl_8040B07C;

extern f32 lbl_8040B088;

extern s32 lbl_8040B08C;

extern s32 lbl_801A1D14[];

extern s32 lbl_801A1D28[];

extern f32 lbl_801A1D3C[];

extern f32 lbl_801A1D40[];

extern f32 lbl_801A1D44[];

extern f32 lbl_801A1D48[];

extern f32 lbl_801A1D4C[];

extern f32 lbl_801A1D50[];

extern f32 lbl_801A1D54[];

extern f32 lbl_801A1D58[];

extern f32 lbl_801A1D5C[];

extern f32 lbl_801A1D60[];

extern f32 lbl_801A5274[];

static inline s16 *LevelsFindEntry(s32 arg0) {
    s16 *p;
    p = lbl_801DCB5C;
    while (*p != -1) {
        if (*p == arg0) {
            return p;
        }
        p += 8;
    }
    return NULL;
}

typedef struct LvBits { u8 pad[0x208]; s32 bits[1]; } LvBits;

static inline void LevelsSetBit(s32 n) {
    ((LvBits *)lbl_803E0298)->bits[n / 32] |= 1 << (n & 0x1F);
}

static inline s32 LevelsGetBit(s32 n) {
    return ((u32)((LvBits *)lbl_803E0298)->bits[n / 32] >> (n & 0x1F)) & 1;
}

extern f32 lbl_804094CC;

extern f32 lbl_803E8394[];

void NuMtxTranslate(struct numtx_s *, struct nuvec_s *);

extern f32 lbl_801A541C[];

extern f32 lbl_801A5420[];

extern f32 lbl_801A5424[];

extern f32 lbl_801A5428[];

extern f32 lbl_801A542C[];

extern char lbl_801A5418[];

extern f32 lbl_80409554;

extern f32 lbl_80409558;

extern f32 lbl_8040955C;

void Text3DEx(char *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8, u8);

struct fn_800CCA80_area {
    s32 id;
    u32 flags;
    u8 pad8[4];
    char *unkC;
    void *unk10;
    u8 pad14[0x30];
    s8 key;
    s8 chapter;
    u8 pad46[0xA8 - 0x46];
};

extern struct fn_800CCA80_area lbl_801D68E0[];

extern s32 lbl_80408EB4;

extern s32 lbl_8040AF78;

extern s32 gDebugPanelEnabled;

extern s32 gDebugStreamingDisplayEnabled;

extern s32 gDebugFpsDisplayEnabled;

extern s32 lbl_8040AF90;

extern s32 lbl_8040AFE0;

extern s32 lbl_80408EA8;

extern f32 lbl_8040B01C;

extern f32 lbl_804094D4;

extern f32 lbl_804094E0;

extern f32 lbl_8040950C;

extern void *lbl_8040AFE4;

extern char *lbl_803DF940[];

extern char *lbl_803DFA50[];

extern char lbl_801A5430[];

extern char str_LoadingFormat[];

extern char str_DebugMenu_FpsFormat[];

void SetQFont2D(void);

void TransformGameMessages(void);

s32 fn_8009D158(void);

s32 NoPad(s32, s32);

s32 fn_80078FA4(void);

void fn_80076B94(s32);

void DrawGameMessages(void);

void DebrisDraw(s32, s32);

void DrawStats(s32);

void CoinTotal_Draw(s32, s32, f32, f32, f32);

s32 NuCameraCalcFrustrumPlanes(void *);

void DrawHint(void);

extern f32 lbl_801A54A0[];

extern f32 lbl_801A54A4[];

extern f32 lbl_80409578;

extern s16 *lbl_80409574;

extern s32 lbl_8040AFA8;

void UpdateMiniHint(void);

extern f32 lbl_80409560;

extern f32 lbl_80409564;

extern f32 lbl_80409568;

extern f32 lbl_8040956C;

extern s32 lbl_8040957C;

extern s32 lbl_80409580;

extern s32 lbl_80409584;

extern s32 lbl_80409588;

extern s32 lbl_8040958C;

extern s32 lbl_80409590;

extern f32 lbl_80409594;

extern f32 lbl_804094DC;

extern f32 lbl_8040AF2C;

static inline void LevelsDrawWaterSpecial(f32 x, struct nuvec_s *pos) {
    struct numtx_s mtx;
    struct nuvec_s scale;
    struct nuhspecial_s *special;
    f32 s;
    u16 angle;

    f32 y;
    f32 z;

    angle = (s32)(NuFmod(NuRndrHackWaterLevel[0], 2.5f) / 2.5f * 65536.0f);
    y = pos->y;
    z = pos->z;
    special = (struct nuhspecial_s *)((u8 *)lbl_80409410 + 0x161C);
    s = lbl_8040956C;
    if (special != NULL && NuSpecialExists((s32 *)special) != 0 && s != 0.0f) {
        scale.x = s;
        scale.y = s;
        scale.z = s;
        fn_8000DCE0(&mtx, &scale);
        fn_800D0374((s32)&mtx, 2, 0, angle, 0);
        mtx._30 = x * lbl_8040B098;
        mtx._31 = y * lbl_8040B094;
        mtx._32 = z;
        fn_8000D134(&mtx, &mtx, NuCameraGetViewMtx());
        NuSpecialDrawAt(special, &mtx);
    }
}

extern f32 lbl_801A5278[];

extern f32 lbl_801A5524[];

extern f32 lbl_801A5528[];

extern f32 lbl_801A552C[];

extern f32 lbl_80409450;

extern f32 lbl_80409454;

extern f32 lbl_8040B094;

extern f32 lbl_8040B098;

extern f32 lbl_801A4F98[];

extern u16 lbl_8040B05E;

typedef struct { s32 v[3]; } DbgVec;

extern void *lbl_80409004;

typedef struct {
    u8 pad0[0xA];
    s16 selA;
    u8 padC[2];
    s16 minE;
    u8 pad10[2];
    s16 max12;
    s16 id;
    u8 pad16[0x94 - 0x16];
    f32 unk94;
    u8 pad98[4];
    f32 unk9C;
    u8 padA0[8];
    f32 unkA8;
    u8 padAC[0xE0 - 0xAC];
} MenuFrame;

extern s32 gRegisteredMenuDefinitions[];

extern f32 lbl_8019FEA8[];

extern f32 lbl_80408E9C;

extern f32 lbl_801A50F0[];

extern f32 lbl_801A50F4[];

extern f32 lbl_801A50F8[];

extern f32 lbl_801A1E58[];

void CompleteForceObjects(s32);

static inline s32 ForceObjsReady(s32 count)
{
    s32 *p = lbl_803EAEC4;
    s32 o;

    do {
        o = *p++;
        if (o == 0 || (*(u16 *)(o + 0x20) & 0x101) == 0) {
            return 0;
        }
    } while (--count > 0);
    return 1;
}

/* Each level's intro timer compares against its own copy of the 0.0f literal. */
#define DEFINE_INTRO_UPDATE(name, zero)                                  \
    static inline s32 name(s32 count, f32 time)                          \
    {                                                                    \
        s32 i;                                                           \
                                                                         \
        switch (lbl_8040B060[0]) {                                       \
        case 0:                                                          \
            if (ForceObjsReady(count)) {                                 \
                for (i = 0; i < count; i++) {                            \
                    CompleteForceObjects(lbl_803EAEC4[i]);                        \
                }                                                        \
                if (time <= zero[0]) {                                   \
                    goto done;                                           \
                }                                                        \
                lbl_8040B060[0] = 1;                                     \
            }                                                            \
            break;                                                       \
        case 1:                                                          \
            lbl_8040B0C8 += lbl_80408E9C;                                \
            if (lbl_8040B0C8 >= time) {                                  \
            done:                                                        \
                lbl_8040B060[0] = 2;                                     \
                return 1;                                                \
            }                                                            \
            break;                                                       \
        }                                                                \
        return 0;                                                        \
    }

extern u8 lbl_803EAF86[];

extern f32 lbl_801A2C10[];

extern u8 lbl_803EAF84[];

extern f32 lbl_801A2BD8[];

s32 FinishForceCompleteLevel(s32, s32, s32, f32);

void StartBoulder(s32);

extern f32 lbl_801A2CA8[];

extern f32 lbl_801A2CAC[];

extern f32 lbl_801A2CB0[];

void *NuSpecialGetInstAnim(s32);

s32 fn_8006DCD4(s32 *, s32);

extern s32 lbl_801A1BB4[];

extern f32 lbl_801A2B94[];

extern f32 lbl_8040933C;

extern u8 lbl_80409340;

extern u8 lbl_80409341;

void DrawForceBackEffect(void *);

extern f32 lbl_801A2AFC[];

void AIScriptProcessorInit(void *, void *, void *, s32, s32, s32, s32, void *, void *);

extern s32 lbl_801D5994[];

extern u32 lbl_803E0498[];

extern s32 str_Enabled[];

typedef struct {
    u8 pad0[2];
    u8 on;
    u8 pad3[0xD];
} MenuToggle;

s32 NuHGobjRndrMtxDwa(s32, s32, f32, f32);

extern f32 lbl_801A03EC[];

extern f32 lbl_801A03F0[];

extern f32 lbl_80409104;

extern f32 lbl_80409108;

s32 fn_80039CB0(s32, s32, s32);

extern f32 lbl_801A55A4[];

extern f32 lbl_801A55A8[];

extern s32 lbl_801DCFC8[];

extern s32 lbl_803D9A58[];

extern s32 lbl_801D5AA0[];

/* Fields BlendGameCamera reads and writes (MenuHeader-shaped: GameCameraMakeMiniCut uses the same
 * 0x138/0x13C pair on MenuHeader). */
struct levels_fade_s {
    u8 pad0[0xE8];
    struct nuvec_s vE8;
    u8 padF4[0x138 - 0xF4];
    f32 f138;
    f32 f13C;
    f32 f140;
    u8 pad144[0x168 - 0x144];
    u16 h168;
    u16 h16A;
    u16 h16C;
    u16 h16E;
    u16 h170;
    u16 h172;
    u8 pad174;
    u8 b175;
    u8 pad176[2];
    u8 b178;
};

void BlendGameCamera(struct levels_fade_s *, f32, f32);

void fn_8002A3A8(void *);

struct levels_ac698_s {
    u8 pad0[0x1CC];
    void *p1CC;
    u8 pad1D0[0x8];
    void *p1D8;
    u8 pad1DC[0x8];
    void *p1E4;
    u8 pad1E8[0x8];
    void *p1F0;
    u8 pad1F4[0x8];
    void *p1FC;
};

extern f32 lbl_8019FF18[];

extern s32 lbl_80409000;

struct levels_ac7ac_s {
    u8 pad0[0x270];
    f32 x;
    f32 y;
    f32 z;
};

extern char lbl_8019FD44[];

s32 fn_800AAE44(s32);

extern s32 lbl_803E0470[];

extern s32 lbl_8040B044;

s32 APILoadCharacterModels(void *, s32, void *, void *, s32);

extern s32 lbl_80408DF4;

extern s32 lbl_8040907C;

extern u8 lbl_8040907F;

extern s32 lbl_80409080;

struct levels_ac85c_s {
    u8 b0;
    u8 b1;
    s16 h2;
};

void AISysGetCharacterPathPos(void *, void *, void *, s32, s32);

extern const f32 lbl_8019FE9C[];

struct levels_abb94_s {
    u8 pad0[0x2A0];
    u8 path2A0[0xA0];
    s16 h340;
    s16 h342;
    s16 h344;
    u8 pad346[0x66];
    u8 arr3AC[0x18];
    u8 pad3C4[0x14];
    s32 f3D8;
    u8 pad3DC[0x8];
    s32 f3E4;
    s32 f3E8;
    u8 pad3EC[0x1E];
    u8 b40A;
    u8 b40B;
    u8 pad40C[0x34];
    u32 f440;
    u8 pad444[0xC];
    s32 f450;
    u8 pad454[0xAD4];
    u32 bfF28_0 : 26;
    u32 bfF28_26 : 1;
    u32 bfF28_27 : 5;
    s32 fF2C;
    u8 padF30[0x15A];
    u8 b108A;
    u8 b108B;
    f32 f108C;
};

struct levels_turretmask_s {
    u8 pad0[8];
    u64 mask;
};

extern const f32 lbl_8019FF84[];

extern void *lbl_804093A8;

s32 NuCameraCalcFrustrumPlanes(void *);

s32 fn_800AA92C(void);

extern f32 lbl_80313268[];

extern f32 lbl_80408FF8;

extern f32 lbl_80408FFC;

extern s32 lbl_8040AFB8;

extern const f32 lbl_801A0120[];

extern const f32 lbl_801A0124[];

extern s32 lbl_803DF8DC[];

extern s32 lbl_803DF8E4[];

extern u8 lbl_803E029C[];

extern u8 lbl_803E04B8[];

extern u8 lbl_803E04C0[];

extern u8 lbl_80408A57;

extern f32 lbl_80408A98;

extern s32 lbl_8040AF10;

extern s32 str_Off[];

extern s32 str_On[];

struct levels_menu4_s {
    u8 pad0[0xA];
    s16 hA;
    u8 padC[0x84];
    s32 f90;
    f32 f94;
    u8 pad98[4];
    f32 f9C;
    u8 padA0[8];
    f32 fA8;
};

s32 NewRayCast(struct nuvec_s *, struct nuvec_s *, f32, void *);

extern struct nuvec_s gCameraState[];

extern f32 lbl_804090D4;

struct levels_skin_p_s {
    u8 pad0[0x90];
    struct nuvec_s pos90;
    u8 pad9C[0x150];
    f32 f1EC;
    f32 f1F0;
    u8 pad1F4[0x18];
    s32 f20C;
    u8 pad210[0x7F];
    u8 b28F;
    u8 pad290[0xC5C];
    void *pEEC;
    u8 padEF0[0x30];
    f32 fF20;
    u8 padF24[4];
    u32 bf_top : 24;
    u32 bf_bit7 : 1;
    u32 bf_bit6 : 1;
    u32 bf_low : 6;
};

struct levels_water_s {
    f32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
};

void DrawShopPrompts(void);

extern f32 lbl_801A044C[];

extern f32 lbl_801A0450[];

extern f32 lbl_804094A8;

extern f32 lbl_804094D0;

extern f32 lbl_804094D8;

extern f32 lbl_804094DC;

extern s16 lbl_8040B0D8;

extern s16 lbl_8040B0DA;

extern u8 lbl_8040B0DC;

extern u8 lbl_8040B0DD;

void DrawPlayerIconPrompts(u8, s32, f32, s32, s32, u8, s32, f32, s32, s32);

extern f32 lbl_801A03BC[];

extern f32 lbl_801A03C0[];

void SoundKillAll(void);

extern f32 lbl_801A03D0[];

extern f32 lbl_80409920;

extern f32 lbl_8040B0E4;

extern f32 lbl_8040B0E8;

extern s32 str_Select[];

void ResumeGame(void);

s32 Menu_OpenFromRegistry(f32, s32, s32, s32, s32, s32, s32, s32, s32);

s32 fn_80078FA4(void);

void fn_8007AC0C(void);

s32 NoPad(s32, s32);

struct MenuPlayerFlags {
    u8 pad0[0x4C];
    u8 flags[2];
};

extern struct MenuPlayerFlags lbl_801DCF5C[];

extern s32 lbl_803D9AB4[];

extern s32 lbl_80408EA8;

extern s32 lbl_80408F98;

extern s32 lbl_804093CC;

extern u8 lbl_8040B02C[];

extern f32 str_ExitDemo[];

extern s32 str_menuBack[];

extern s32 gDebugFpsDisplayEnabled;

extern s32 gDebugLevelStreamingEnabled;

extern s32 gDebugLiftPlayerEnabled;

extern s32 gDebugPanelEnabled;

extern s32 gDebugStreamingDisplayEnabled;

extern f32 lbl_80408A84;

extern f32 lbl_80408A94;

extern s32 str_DebugMenu_BuyAllShopCharacters[];

extern s32 str_DebugMenu_CollectAllCharacters[];

extern s32 str_DebugMenu_CollectAllMinikits[];

extern s32 str_DebugMenu_CollectAllSuperkitPieces[];

extern s32 str_DebugMenu_CollectStoryCharacters[];

extern s32 str_DebugMenu_Difficulty[];

extern s32 str_DebugMenu_FpsDisplay[];

extern s32 str_DebugMenu_FreePlay[];

void OpenAllDoors(void);

void DebugMenu_HandleEntry3(struct lbl_80409410_s *);

void CollectAllMiniKits(void);

void PauseMenu_HandleEntry2(s32, s32);

void CollectAllSuperKitPieces(void);

extern s32 lbl_8040B050;

extern s32 lbl_8040B054;

extern s32 lbl_804093AC;

struct DebugMenuSelection {
    u8 pad0[0x34];
    s32 entry;
    u8 pad38[0x30];
    s32 activate;
    s32 close;
};

extern s32 str_DebugMenu_GameMode[];

extern s32 str_DebugMenu_GoToDoor[];

extern s32 str_DebugMenu_GoToLevel[];

extern s32 str_DebugMenu_GoToScene[];

extern s32 str_DebugMenu_LevelStreaming[];

extern s32 str_DebugMenu_LiftPlayer[];

extern s32 str_DebugMenu_OpenAllDoors[];

extern s32 str_DebugMenu_OpenAllLevels[];

extern s32 str_DebugMenu_Panel[];

extern s32 str_DebugMenu_Restart[];

extern s32 str_DebugMenu_Story[];

extern s32 str_DebugMenu_StreamingDisplay[];

extern s32 str_DebugMenu_UnlockAllCheats[];

extern s32 str_FPS[];

extern s32 str_Mode[];

extern s32 str_On[];

extern s32 str_Player[];

extern s32 str_DebugMenu_DifficultyValue[];

extern s32 str_menuMove[];

extern char lbl_801A04A4[];

extern char lbl_801A04B8[];

extern char lbl_801A04C8[];

extern char lbl_801A04D8[];

extern char lbl_801A04E0[];

extern char lbl_801A04E8[];

extern f32 lbl_801A04EC[];

extern f32 lbl_801A04F0[];

extern f32 lbl_801A04F4[];

extern f32 lbl_801A04F8[];

extern f32 lbl_801A04FC[];

extern f32 lbl_801A018C[];

extern f32 lbl_801A0190[];

extern s32 lbl_8040AFA8;

extern s32 lbl_804093C8;

extern s32 gLegoOptionsMenuEnabled;

extern s32 lbl_803DEE64[];

extern s32 lbl_803DF89C[];

extern s32 lbl_803DF8B8[];

extern s32 lbl_803DFA54[];

extern s32 str_PauseMenu_LegoOptions[];

void DropOut(s32, s32);

struct socksys_fx_s;

s32 ParticlesPerFrame(f32, f32);

s32 AddGameDebrisMom(struct socksys_fx_s *, s32, const struct nuvec_s *, s32, const struct nuvec_s *);

extern f32 lbl_801A17A8[];

extern f32 lbl_801A1780[];

extern f32 lbl_801A1784[];

extern f32 lbl_80409160;

extern f32 lbl_80409164;

extern f32 lbl_80409168;

extern f32 lbl_8040916C;

extern f32 lbl_80409170;

extern f32 lbl_80409174;

extern u8 lbl_804091C4;

extern u8 lbl_804091C5;

extern u8 lbl_804091C6;

extern u8 lbl_804091C7;

extern u8 lbl_804091C8;

extern u8 lbl_804091C9;

extern u8 lbl_804091CA;

extern u8 lbl_804091CB;

extern u8 lbl_804091CC;

extern u8 lbl_804091CD;

extern u8 lbl_804091CE;

extern u8 lbl_804091CF;

extern u8 lbl_804091D0;

extern u8 lbl_804091D1;

extern u8 lbl_804091D2;

extern u8 lbl_804091D3;

struct bolt_hit_flags_s {
    u32 pad0 : 10;
    u32 mode : 2;
    u32 padC : 20;
};

s32 SmashForce(s32, s32, s32, void *, s32);

s32 KaminoE_CheckPlatHit(void *);

s32 FindForcePlatID(s16);

void HitTurret(struct NUTURRET_s *, char *, void *, s32);

char *FindTurretPlatID(struct NUTURRET_s *, s32);

extern s32 lbl_801A17AC[];

extern f32 lbl_801A17B8[];

extern s32 lbl_804093AC;

void KillPart(void *, s32);

extern s32 lbl_801A17AC[];

void BoltDebris(u8 *bolt, struct nuvec_s *positions, s32 index, const struct nuvec_s *direction);

s32 SphereSphereOverlapScaleY(f32 *a, f32 *b, f32 f1, f32 f2, f32 f3, f32 f4);

void Boulder_Kill(void *arg0);

extern f32 lbl_801A1818[];

extern u8 lbl_803E029F[];

extern f32 lbl_80408284;

extern f32 lbl_80408288;

extern const f32 lbl_801A165C[];

extern const f32 lbl_801A1660[];

extern const f32 lbl_801A1664[];

extern const f32 lbl_801A1668[];

extern const f32 lbl_801A166C[];

extern const f32 lbl_801A1670[];

extern const f32 lbl_801A1674[];

s32 fn_800272A0(s32 *, s32, f32);

extern f32 lbl_801A1650[];

extern f32 lbl_801A1654[];

extern f32 lbl_801A1658[];

typedef struct {
    s32 word0;
    s32 word1;
    s32 word2;
} MenuResetWords;

typedef struct {
    s32 unk0;
    MenuResetWords saved;
} MenuResetPrefix;

void fn_800AC384(void);

void fn_800E32F8(s32);

extern u8 lbl_801DC9C8[];

extern s32 lbl_80409074[];

extern s32 lbl_8040B100;

void Text3D(char *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8);

extern f32 lbl_801A041C[], lbl_801A0420[], lbl_801A0424[], lbl_801A0428[];

extern char *lbl_803DF930[];

extern f32 lbl_80409120;

extern f32 lbl_801A0448[];

extern f32 lbl_80408A98;

extern f32 lbl_804090E4;

void Text3DEx(char *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8, u8);

extern f32 lbl_801A0364[];

extern f32 lbl_801A0368[];

extern s32 lbl_803DEE68[];

extern s32 lbl_803DF898[];

extern s32 lbl_803DF8A0[];

extern s32 lbl_803DF8A4[];

void fn_8000DCE0(struct numtx_s *, struct nuvec_s *);

s32 NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *);

extern f32 lbl_801A1614[], lbl_801A1618[];

extern s32 lbl_80409154;

extern void *lbl_8040AFE4;

void fn_80029050(s32, f32);

extern f32 lbl_801A1A04[];

f32 NuFmod(f32, f32);

extern f32 lbl_801A19B4[];

void NewStatusBackColours(void);

extern f32 lbl_801A19CC[];

extern f32 lbl_801A19D0[];

extern f32 lbl_80409178;

extern f32 lbl_8040917C;

extern f32 lbl_80409180;

extern f32 lbl_80409184;

extern f32 lbl_80409188;

extern f32 lbl_8040918C;

extern f32 lbl_80409190;

void ResetParts(void);

void ResetStreaks(void);

void ResetForce(void *);

void ResetCoins(void *);

extern f32 lbl_801A19FC[];

extern s32 lbl_80409158;

extern s32 lbl_8040B128;

extern f32 lbl_8040B12C;

extern s32 lbl_8040B130;

extern f32 lbl_8040B134;

extern s32 lbl_8040B138;

extern s32 lbl_8040B13C;

extern s32 lbl_8040B140;

void NuSpecialGetInstanceix(void *);

s32 fn_8005A5F8(void);

typedef struct LevelSpecialSlot {
    s32 unk0[3];
    s32 unkC;
} LevelSpecialSlot;

typedef struct LevelTimedEffect {
    s32 unk0;
    s32 unk4;
    void *owner;
    void (*callback)(struct LevelTimedEffect *);
    struct nuvec_s pos;
    f32 unk1C;
    f32 time;
    f32 duration;
    u16 seed;
    s8 unk2A;
    s8 unk2B;
    s32 unk2C;
} LevelTimedEffect;

typedef struct LevelEffectOwner {
    u8 pad0[0x20C];
    u32 active : 1;
    u32 rest : 31;
} LevelEffectOwner;

typedef struct LevelSpecialItem {
    s32 unk0;
    s32 unk4;
    s32 active;
    s32 unkC;
} LevelSpecialItem;

typedef struct LevelSpecialTable {
    u8 pad0[0x76C];
    LevelSpecialItem specials[287];
} LevelSpecialTable;

extern s32 lbl_801A1AC0[];

extern struct numtx_s lbl_803EAF44;

f32 fn_8000CB50(struct nuvec_s *);

s32 LineIntersectSphere(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *, f32);

extern s32 lbl_8040AF64;

extern s32 lbl_8040AF94;

extern s32 lbl_801A2208[];

extern u8 lbl_8040A680[4];

extern f32 lbl_801A1E84[];

extern f32 lbl_801A1E88[];

extern f32 lbl_801A2874[];

extern f32 lbl_801A2878[];

typedef struct { char pad[0x6304]; s16 a; s16 b; f32 c; } C2F20Tbl;

extern s32 lbl_801A2318[];

extern s32 lbl_801A2328[];

extern s32 lbl_801A2338[];

extern s32 lbl_801A2344[];

extern f32 lbl_801A2350[];

s32 SetAIMessage(s32, s32 *, s32, f32);

s32 fn_80107A6C(s32, s32);

extern f32 lbl_801D640C[];

s32 FindGameObject(s32, s32, s32);

void TriggerObstacle(s32, s8 *);

void SetHint(s32, s32);

s16 CurrentHintId(void);

void CancelHint(void);

void SetHintComplete(s32);

extern f32 lbl_801A2734[];

extern f32 lbl_801A2738[];

extern f32 lbl_801A273C[];

extern f32 lbl_801A2740[];

f32 NuFsqrt(f32);

f32 fn_8005A470(struct nuvec_s *, s32, f32, f32);

void AISysGetPathPos(void *, struct nuvec_s *, void *, s32, s32);

/* Circular blocker in the AI system: x, z and radius used. */
struct jedib_blocker_s {
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
    u8 pad10[0x4C - 0x10];
};

struct jedib_locator_s {
    u8 pad0[0x10];
    struct nuvec_s pos;
    s32 id;
    struct {
        void *path;
        void *cnx;
        u8 direction;
        u8 pad9[3];
        u32 next : 16;
        u32 onpath : 1;
        u32 pad : 15;
    } info;
    u8 pad30[0x3C - 0x30];
};

void Slave1Update(void);

extern f32 lbl_801A25B0[];

extern f32 lbl_801A25B4[];

extern u8 lbl_803EACF1[];

typedef struct {
    s8 *p0;
    char pad[0x24];
    s8 *a[4];
    s8 *c;
    s8 *b[4];
} C0EC0Tbl;

typedef struct {
    char pad[0x28];
    s8 *a[4];
    s8 *sel;
    s8 *b[4];
    char pad2[0x76 - 0x4C];
    s16 id;
} C03BCTbl;

extern const f32 lbl_801A2868[];

extern f32 lbl_801A286C[];

extern f32 lbl_801A2870[];

struct c2d14_ent { char pad[0x5C]; u32 flags; };

struct c2d14_s {
    struct c2d14_ent ents[0x108];
    s16 count;
    s16 unk6302;
    s16 state;
    s16 unk6306;
    f32 timer;
    char pad630C[0x63B0 - 0x630C];
    f32 *unk63B0;
    f32 *unk63B4;
    char pad63B8[0x63D0 - 0x63B8];
    u8 done[6];
    char pad63D6[2];
    s8 *unk63D8;
    f32 unk63DC;
};

extern const f32 lbl_801A282C[];

extern const f32 lbl_801A2830[];

f32 fn_8000C038(void);

struct c267c_ent {
    char pad0[0x10];
    s32 unk10;
    s32 unk14;
    char pad18[0x58 - 0x18];
    s32 unk58;
    u32 flags;
};

struct c267c_s {
    struct c267c_ent ents[0x100];
    struct c267c_ent ents2[8];
    s16 count;
    s16 count2;
    char pad6304[0x63C4 - 0x6304];
    s16 ids[6];
    u8 done[6];
    char pad63D6[0x63DC - 0x63D6];
    f32 unk63DC;
    char pad63E0[0x63E8 - 0x63E0];
    u32 unk63E8;
};

extern s32 lbl_801A2B40[];

extern s32 lbl_8040A694;

extern s32 lbl_8040A698;

extern s32 lbl_8040A69C;

extern struct nuinstanim_s *lbl_8040A6A0;

extern f32 lbl_801A2B8C[];

extern f32 lbl_801A2B90[];

struct aimessage_s {
    u8 links[8];
    char name[0x20];
    f32 value;
};

f32 *NuSpecialGetDrawPos(struct nuhspecial_s *);

s32 KillGameObject(s32, s32);

extern s32 lbl_801A2B58[];

extern f32 lbl_801A2B6C[];

extern f32 lbl_801A2B78[];

extern f32 lbl_8040932C;

extern s32 lbl_80409330;

extern f32 lbl_80409334;

extern s32 lbl_80409338;

extern struct aimessage_s *lbl_8040A690;

struct gameaiscript_level_s {
    u8 unk0[0x1D0];
    u32 beenTo : 1;
    u32 unk1D0 : 31;
    u8 unk1D4[4];
};

extern s32 lbl_801A2B48[];

extern f32 lbl_801A2B54[];

extern struct gameaiscript_level_s lbl_803EB190[];

void DrawMeleeTargets(s16 *, u8 *, s32);

extern f32 lbl_801A2BE8[];

struct c38e8_ent {
    char pad0[0x12];
    s16 id;
    s32 obj;
    char pad18[0x60 - 0x18];
};

struct c38e8_s {
    char pad0[0x6000];
    struct c38e8_ent ents[8];
    char pad6300[2];
    s16 count;
    s16 state;
    s16 mode;
    char pad6308[0x63C4 - 0x6308];
    s16 ids[6];
    u8 done[6];
    char pad63D6[2];
    s8 *unk63D8;
};

extern f32 lbl_801A2D2C[];

void *AIAntindodeCreate(f32 *, f32);

void AIAntindodeDestroy(void *);

extern f32 lbl_801A2C04[];

extern struct nuhspecial_s lbl_803ED2C0[6];

extern void *lbl_803ED308[6];

extern f32 lbl_80409358;

/* Kashyyyk_D thrown part: lbl_803ED320[i] are the three live parts, each following
 * special lbl_803EAD24[i] (instance animation lbl_802DA1E8[i]). */
struct forcepart_s {
    struct numtx_s mtx;           /* row 3 is the position */
    u8 pad40[0x80 - 0x40];
    struct nuvec_s vel;
    u8 pad8C[0xFC - 0x8C];
    f32 unkFC;
    u8 pad100[0x128 - 0x100];
    s32 unk128;
};

void KillPart(void *, s32);

extern s32 lbl_801A2C6C[];

extern const f32 lbl_801A2C7C[];

extern struct nuvec_s lbl_801D5964;

extern struct nuvec_s lbl_803ED32C[3];

/* Emitter request handed to ProcessBlowUpObjects. lbl_803EAD9C is lbl_803EAD24[10]: retail loads
 * the scene word through lbl_803EAD24 + 0x78 and the other two through lbl_803EAD9C. */
struct partemit_entry_s {
    struct nuhspecial_s sp;
    u8 flag;
};

struct partemit_s {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 count;
    u8 unkB;
    s16 sfx;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    struct partemit_entry_s e[61];
    u8 pad3F4[0xC];               /* frame is 0x420: 0x400 bytes of locals */
};

s32 ProcessBlowUpObjects(struct partemit_s *, struct nuvec_s *, s32 *);

extern s32 lbl_801A2C80[];

extern f32 lbl_801A2C94[];

extern f32 lbl_801A2C98[];

extern f32 lbl_801A2C9C[];

extern f32 lbl_801A2CA0[];

/* Part spawn template (gameaiscript.c's gameaiscript_part_s, lbl_801BB478). */
struct levelpart_s {
    void *mtx;
    u32 unk4;
    void *dir;
    u32 unkC;
    u32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    u32 unk20;
    void *special;
    s32 unk28;
    u32 unk2C;
    s32 unk30;
    u32 unk34;
    void (*update)(void *);
    u32 unk3C[2];
    void *collide;
    void (*kill)(void *);
    u32 unk4C[16];
    f32 unk8C;
    u32 unk90[5];
};

s32 AddPart2(struct levelpart_s *);

extern s32 PartCollide[];

extern struct levelpart_s lbl_801BB478;

extern s32 lbl_801B0F08[];

extern const f32 lbl_801A2CA4[];

extern f32 lbl_80409360;

s32 NuStrICmp(char *, char *);

extern void *lbl_8040AE4C;

extern const f32 lbl_801A2E88[];

extern const f32 lbl_801A2E8C[];

extern char lbl_801A2E7C[];

#define LS (&lbl_802E0BE4)

struct levelnames_c67b8_s {
    char *name[10];
};

extern const struct levelnames_c67b8_s lbl_801A2E48;

extern char lbl_801A2E70[];

extern s32 lbl_801A2D3C[];

extern s32 lbl_8040B16C;

s32 NuSpecialFindMulti(s32, struct nuhspecial_s *, char *, s32, s32);

struct levelflags_s {
    s32 count;
    u32 flags[1];
};

struct levelflags_s *AIPAthFindPathCnx(void *, s32, char *, char *, s32 *);

extern char lbl_801A2D48[];

extern char lbl_801A2D68[];

extern char lbl_801A2D74[];

extern char lbl_801A2D80[];

extern char lbl_801A2D90[];

extern char lbl_801A2D98[];

extern char lbl_801A2DA0[];

extern char lbl_801A2DA8[];

extern char lbl_801A2DB0[];

extern const f32 lbl_801A2DB8[];

extern f32 lbl_801D687C[];

/* Vader A collapse state at lbl_802E0BBC (VaderAStartCollapseStage, VaderAUpdate). */
struct vadera_s {
    s32 msg;
    f32 timer;
    s16 stage;
    s16 hit;
    u8 padC[0x10 - 0xC];
    s32 force[4];
    u8 pad20[0x24 - 0x20];
    s32 surface;
};

#define VA ((struct vadera_s *)lbl_802E0BBC)

s32 SetPlayerOnSurface(void *, s32);

void *NuCameraGetViewMtx(void);

s32 TickTockSfx();

void GameCameraMakeMiniCut2(void *, void *, f32, f32, f32, f32, s32, s32);

extern f32 lbl_80409364;

extern char lbl_801A2DBC[];

extern char lbl_801A2DCC[];

extern const f32 lbl_801A2DDC[];

extern const f32 lbl_801A2DE0[];

extern const f32 lbl_801A2DE4[];

extern s32 lbl_801D6888[];

extern s32 lbl_801D6894[];

static inline s32 levels_alldone(s32 *list, s32 n)
{
    s32 o;

    do {
        o = *list++;
        if (o == 0 || (*(u16 *)(o + 0x20) & 0x101) == 0) {
            return 0;
        }
    } while (--n > 0);
    return 1;
}

struct fn_800CC6FC_ent {
    u8 flag;
    u8 pad1[7];
};

struct fn_800CC6FC_row {
    u8 pad0[4];
    s8 ids[8];
    u8 count;
    u8 pad0D[3];
};

extern struct fn_800CC6FC_row lbl_801DC9C4[];

extern struct fn_800CC6FC_ent lbl_803E03A8[];

extern struct fn_800CC6FC_ent lbl_803E03A9[];

struct fn_800CCA04_ent {
    char name[0x80];
    s16 level;
    u8 pad82;
    u8 flags;
    u8 pad84[0x94 - 0x84];
};

extern s32 NuStrICmp(char *, char *);

extern f32 lbl_801A4FC8[];

extern f32 lbl_801A4FB0[];

struct pathlen_s {
    s16 count;
    s16 stride;
    s32 pad4;
    u8 *data;
};

extern f32 lbl_801A4FB8[];

extern f32 lbl_801A4FBC[];

struct fn_800CD608_p_s {
    u8 pad0[0x1084];
    u8 b1084;
    s8 b1085;
};

extern f32 lbl_801A4EC8[];

f32 AnimDuration(s16, s32, f32, f32, s32);

s32 ResetAnimPacket(void *, s32);

extern f32 lbl_801A510C[];

extern f32 lbl_801A5110[];

f32 NuFmod(f32, f32);

f32 NuSinApprox(s32);

f32 NuCosApprox(s32);

s32 DrawPanel3DObject(f32, f32, f32, f32, f32, f32, s32, s32, s32, void *, s32, f32);

extern f32 lbl_803E8650[];

s32 ResetPlayer(s32, s32, s32, s32);

void ResetRepeatSfx(void);

void ResetPodStuff(void);

void fn_80103D18(void);

void fn_80103F64(void);

void ResetTransfers(void);

struct LevelsMenuSeedEntry {
    u8 reserved[0x20];
    u16 value;
    u8 reserved22[0x12];
};

extern f32 lbl_801A05F0[];

extern f32 lbl_801A05F4[];

extern struct LevelsMenuSeedEntry lbl_801E15E8[];

extern f32 lbl_803E0108[];

extern f32 lbl_803E8420[];

extern s32 lbl_80409138;

extern s32 lbl_80409148;

extern s32 lbl_8040B104;

extern f32 lbl_8040947C;

extern s32 lbl_804093C8;

extern s32 lbl_8040AF98;

struct fn_800D5420_mat_s {
    u8 pad0[6];
    u16 flags;
};

extern struct fn_800D5420_mat_s lbl_801DCA34[];

extern u16 lbl_8040B1B4;

extern u16 lbl_8040B1B6;

extern u8 gExtrasFlags[];

extern f32 lbl_804099A4;

static inline s8 *fn_800D50B8_find(s32 id) {
    s32 i;
    s8 *p;

    for (i = 0; i < 8; i++) {
        p = (s8 *)gPlayer1Pointer[i];
        if (p != NULL && (*(s32 *)(p + 0x20C) & 0x80080000) == 0x80080000 && *(s16 *)(p + 0x1074) == id) {
            return p;
        }
    }
    return NULL;
}

s32 FindGameDebris(void *, char *);

s32 PARTLookupType(char *);

void fn_80074D14(s32, void *, s32);

extern void *lbl_80408F74;

extern char lbl_801A5028[];

extern char lbl_801A5034[];

extern char lbl_801A5040[];

struct fn_800D5264_vec_s {
    f32 x;
    f32 y;
    f32 z;
};

struct fn_800D5264_cam_s {
    u8 pad0[0xDC];
    struct fn_800D5264_vec_s pos;
};

/* lbl_80409410->unk2E0: u64 bitmasks indexed by a player's 0x291 byte, after an 8-byte header. */
struct fn_800D4A50_mask_s {
    u8 pad0[8];
    u64 mask[1];
};

s32 ResetGameCamera(s32 *);

s32 StartDropOut(void *);

extern u8 lbl_8040AFBC[];

s16 NewShadowOnPlatform(void);

s32 fn_8005A5B0(void);

s32 fn_8005A5C8(void);

s32 fn_8005A5E0(void);

struct fn_800D2C5C_w3_s {
    s32 a;
    s32 b;
    s32 c;
};

extern struct fn_800D2C5C_w3_s lbl_801D597C;

extern struct fn_800D2C5C_w3_s lbl_80348074;

extern f32 lbl_8040943C;

extern f32 lbl_8040AE64;

extern f32 lbl_8040AE68;

void APIObjectCollisions(s32, void **, struct nuvec_s *, struct nuvec_s *, void *);

s32 APIObjectCollision2D(void *, void *);

void APIObjectCollision(void);

s32 PodCollision(void *, void *);

void NuCameraTransformClip(struct nuvec_s *, struct nuvec_s *, s32, struct numtx_s *);

extern f32 lbl_804094A0;

void AlertSurroundingCreatures(void *, void *);

extern s32 lbl_801A5160[];

extern s32 lbl_801A5170[];

extern s32 lbl_801A51F4[];

extern s32 lbl_801A5204[];

extern f32 lbl_8040972C;

void PodLoseSpeed(void *, s32, s32);

extern f32 lbl_801A50D4[];

extern f32 lbl_801A50E0[];

extern f32 lbl_801A50E4[];

extern struct fn_800D5420_mat_s lbl_801DCB24[];

extern s32 lbl_80409434;

struct fn_800D1174_cam_s {
    u8 pad0[0x138];
    f32 f138;
    f32 f13C;
};

s32 NewStatusRumbleBuzz(s32, s32, f32, f32);

extern s32 lbl_801A52F0[];

extern s32 lbl_801A52F8[];

extern s32 lbl_80409510[];

extern f32 lbl_80409A0C;

extern s32 lbl_8040B104;

/* lbl_803E0298 as seen by the counter/minikit panel update: 30 8-byte
   entries from +0x114 whose first byte caps lbl_8040B104, then a total at +0x204. */
struct fn_800D59F0_ent_s {
    u8 max;
    u8 pad1[7];
};

struct fn_800D59F0_tbl_s {
    u8 pad0[0x114];
    struct fn_800D59F0_ent_s ent[30];
    s32 total;
};

/* 64-byte entries at +0x1C4 of the player's +0xEEC context, position first. */
struct fn_800D3814_ent_s {
    struct nuvec_s pos;
    u8 padC[0x34];
};

struct fn_800D3814_ctx_s {
    u8 pad0[0x1C4];
    struct fn_800D3814_ent_s ent[1];
};

struct fn_800D3814_list_s {
    u8 pad0[0x14];
    s32 ptr[1];
};

extern f32 lbl_801A1A10[];

extern f32 lbl_801A1A14[];

extern s32 Move_DEFAULT[];

extern s32 lbl_801D2CE4[];

extern s32 lbl_801D2DD0[];

extern s32 lbl_801D63A4[];

s32 fn_80013890(s32, s32);

extern f32 lbl_801A19A8[];

extern f32 lbl_801A19AC[];

extern f32 lbl_801A19B0[];

extern f32 lbl_801A1AB8[];

void CompleteForceObjects(s32);

static inline s32 ForceObjsReadyAt(s32 off, s32 count)
{
    s32 *p;
    s32 o;

    if (count > 0) {
        p = &lbl_803EAEC4[off];
        do {
            o = *p++;
            if (o == 0 || (*(u16 *)(o + 0x20) & 0x101) == 0) {
                return 0;
            }
        } while (--count > 0);
    }
    return 1;
}

static inline s32 IntroUpdateAt(s32 arg0, s32 arg1, s32 arg2, f32 farg0) {
    s32 i;

    switch (arg0[lbl_8040B060]) {
    case 0:
        if (ForceObjsReadyAt(arg1, arg2)) {
            for (i = 0; i < arg2; i++) {
                CompleteForceObjects(lbl_803EAEC4[arg1 + i]);
            }
            if (farg0 <= lbl_801A1AB8[0]) {
                goto done;
            }
            arg0[lbl_8040B060] = 1;
        }
        break;
    case 1:
        lbl_8040B0C8 += lbl_80408E9C;
        if (lbl_8040B0C8 >= farg0) {
        done:
            arg0[lbl_8040B060] = 2;
            return 1;
        }
        break;
    }
    return 0;
}

extern struct nuvec_s lbl_803E83E4[2];

struct levels_vector_pair {
    s16 count;
    s16 stride;
    u8 pad4[4];
    struct nuvec_s *vectors;
};

extern struct levels_vector_pair lbl_803E8414;

void fn_80044D20(void);

extern u8 lbl_803E02A1[];

extern s32 lbl_80408234;

extern s32 lbl_80408C48;

extern s32 lbl_80409014;

extern f32 lbl_8040911C;

extern f32 lbl_8040A648;

extern s32 lbl_8040AFC8;

extern s32 lbl_8040AFCC;

extern s32 lbl_8040B0C0;

struct levels_menu1_state {
    f32 transition;
    u8 pad4[0x34 - 4];
    s32 selection;
    u8 pad38[0x50 - 0x38];
    s32 status;
    u8 pad54[0x68 - 0x54];
    s32 active;
};

struct levels_menu1_input {
    const u32 *state;
    u32 bits4;
    u8 pad8[4];
    u32 bitsC;
    u8 pad10[0x24 - 0x10];
    u8 enabled;
    u8 pad25[0x5C - 0x25];
};

struct levels_state_preset {
    u8 byte0;
    u8 byte1;
    u8 byte2;
    u8 byte3;
    u8 byte4;
    u8 byte5;
    u8 byte6;
    u8 pad7;
};

struct levels_state_short {
    u8 byte0;
    u8 byte1;
    s8 byte2;
    u8 pad3[5];
};

extern struct levels_state_preset lbl_8040B048[];

extern struct levels_state_short lbl_8040B024[];

char *NuStrIStr(char *, char *);

s32 NuAToI(char *);

extern s32 lbl_801A2F78[];

s32 NuRand(s32);

extern s16 lbl_803E82A4[];

extern s32 lbl_801A2F80[];

extern void DestroySuperKit(void);

extern void DestroyMiniKit(void *);

extern void DestroyCutScenes(void *);

extern void DestroyWorldScenes(void *);

extern void edppStopPage(s8);

extern void fn_8006B03C(s8);

extern void fn_80075CD8(s8);

extern void fn_80075B44(s8);

extern void fn_800663D8(s32);

extern void fn_800663F0(s32);

extern void fn_80024C64(void *);

extern void ChrisUnallocLevelStuff(void *);

extern s32 lbl_803B6DD8[];

extern s32 lbl_803D9020[];

struct levels_cbf60_item_s {
    u8 pad0[0x28];
    void *unk28;
};

struct levels_cbf60_s {
    u8 pad0[0x1C8];
    void *unk1C8;
    u8 pad1CC[0x5E0 - 0x1CC];
    s32 unk5E0;
    s32 unk5E4;
    s32 unk5E8;
    u8 pad5EC[0x758 - 0x5EC];
    struct levels_cbf60_item_s *unk758;
    s32 unk75C;
};

struct levels_cf238_spline_s {
    s16 len;
    s16 ptsize;
    void *name;
    s8 *pts;
};

extern void fn_8000DC80(struct numtx_s *, void *);

struct levels_d07b0_part_s {
    u8 pad0[0x198];
    s32 unk198;
    u8 pad19C[0x1B8 - 0x19C];
    s32 unk1B8;
    u8 pad1BC[0x1EC - 0x1BC];
    f32 unk1EC;
};

struct levels_d07b0_arg_s {
    u8 pad0[0x90];
    struct numtx_s unk90;
    u8 padD0[0x20C - 0xD0];
    u32 unk20C;
    u8 pad210[0x40C - 0x210];
    s8 unk40C;
};

extern s32 lbl_801A2D58[];

extern s32 lbl_801A2D60[];

extern const f32 lbl_801A4F04[];

s32 MoveSplinePosition(s32 *, f32);

extern const f32 lbl_801A4FB4[];

s32 fn_8013CBAC(s32, s32, struct nuvec_s *, struct nuvec_s *, s32, f32, f32, s32, s32, f32);

s32 ReleaseHearts(void);

extern const f32 lbl_801A2248[];

extern const f32 lbl_801A2260[];

extern const f32 lbl_801A2264[];

extern const f32 lbl_801A2268[];

extern struct { f32 time; s32 id; } lbl_801D648C[];

extern f32 lbl_8040A684;

s32 AIScriptSetStateByName(u8 *, s32 *);

extern s32 lbl_801A2F4C[];

extern s32 lbl_801A2F8C[];

extern const f32 lbl_801A2FA4[];

/* Forward declarations for retail .text order */
void MenuDrawOptions(struct levels_menu4_s *arg0);

void MenuUpdateExtras(void *arg0);

void Menu_Unknown1_HandleSelection(struct levels_menu1_state *menu);

void MenuDrawNewGame(void *arg0);

void MenuUpdatePauseExit(void *menu);

void MenuUpdateLEGOOptions(struct DebugMenuSelection *menu);

void MenuDrawLEGOOptions(void *menu);

void MenuUpdateGotoArea(void *menu);

void fn_800B203C(s32 *input);

void MenuUpdatePauseMain(void *menu);

void MenuDrawPauseMain(void *menu);

void Menu_Unknown12_HandleSelection(void);

void MenuDrawKit(void);

void MenuUpdateCredits(void *menu);

void DrawGameSlots(void *arg0, f32 farg0);

s32 GetParentMenuID(void);

void MenuEnterOptions(void);

void Menu_Unknown4_Close(void);

void MenuUpdatePauseRestart(void *arg0);

void MenuUpdateDifficulty(void *arg0);

void MenuUpdateGotoLevel(void *arg0);

void MenuUpdateGotoDoor(void *arg0);

void MenuUpdateTitles(void *arg0);

void MenuDrawTitles(void);

void MenuDrawPauseExit(void *menu);

void MenuDrawDifficulty(void *menu);

void MenuDrawGotoDoor(MenuFrame *menu);

void MenuDrawShop(void);

void MenuUpdateKit(void);

void MenuInitSelectMode(void);

void MenuUpdateSelectMode(void);

void MenuDrawSelectMode(void);

void Menu_Unknown15_Enter(void);

void MenuUpdateFreePlay(void);

void MenuDrawFreePlay(void);

void MenuDrawCredits(void);

void MenuUpdateStatusScreen(void);

void MenuDrawStatusScreen(void);

void MakeTime(s32 showHours, s32 showMinutes, s32 showFraction, char *buffer, f32 time);

void GameTiming(void);

void NewGame(void);

void Menu_NavigateForward(void);

void DrawParallax(void);

void DrawStarField(f32 intensity);

void DaveSetSoundFadeDist(void);

void fn_800B5948(void);

void BoltHitPlat(u8 *bolt);

s32 BoltHitParts(u8 *arg0, struct nuvec_s *arg1, void *arg2, void *arg3, f32 farg0);

void PartKill(void *arg0, s32 arg1);

void UpdateTimer(void *arg0);

void *FindIncomingPart(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);

void ResetStarFieldColours(void);

void SetSpotLightMode(void);

void *TargetPart(s32 arg0, struct nuvec_s *arg1, f32 farg0);

f32 GameSetMusicVolume(u8* settings);

f32 GameSetSoundVolume(u8* settings);

void ResetThings(s32 arg0);

u16 qrand(void);

void ResetSeeds(void);

s32 Draw3DObjectMtx(s32 arg0, struct numtx_s *arg1);

void InitStarField(void);

void UpdateStarField(f32 farg0);

s32 StartHGobjAnim(s32 arg0);

s32 ResetHGobjAnim(s32 *arg0);

void ResetExplosions(void);

void UpdateExplosions(void);

void DrawExplosions(void);

void ResetBolts(void);

void *FindIncomingBolt(void *arg0);

void CalculateInterceptVector(struct nuvec_s *a, struct nuvec_s *b, struct nuvec_s *c, f32 scale, struct nuvec_s *out);

void InitObjectTable(s32 arg0);

void fn_800BA6AC(void *arg0);

s32 fn_800BA734(void);

s32 fn_800BA740(s32);

s32 RandomIDFromFlags(s32 arg0);

void TitlesInit(void);

void TitlesUpdate(void);

void TitlesDraw(void);

s32 NegotiationsAInit(void);

void NegotiationsAAlwaysUpdate(void);

void NegotiationsCAlwaysUpdate(void);

void GunganBUpdate(void);

void RescueCAlwaysUpdate(void);

void RetakeBInit(void);

void RetakeBUpdate(void);

void RetakeBAlwaysUpdate(void);

void RetakeGUpdate(void);

void RetakeFInit(void);

void MaulAInit(void);

void MaulAUpdate(void);

void MaulBInit(void);

void MaulBUpdate(void);

void MaulFInit(void);

void MaulDAlwaysUpdate(void);

void MaulEInit(void);

void MaulEUpdate(void);

void KaminoAUpdate(void);

void KaminoCReset(void);

void KaminoDInit(void);

void KaminoE_ResetTurrets(void);

void KaminoEUpdate(void);

void KaminoEAlwaysUpdate(void);

void FactoryFInit(void);

void FactoryFAlwaysUpdate(void);

s32 JediBInitLocator(struct nuvec_s *pos, s32 id, struct jedib_locator_s *loc, f32 range);

void JediBKilledCallback(s32 arg0);

void JediB_UpdatePhase(void);

void fn_800C2F20(void);

void JediBPanel(void);

void GunshipAUpdate(void);

void GunshipBInit(void);

void DookuCUpdate(void);

void CruiserCUpdate(void);

void CruiserDInit(void);

void CruiserDReset(void);

void CruiserDUpdate(void);

void CruiserFUpdate(void);

void CruiserGUpdate(void);

void GrievousAUpdate(void);

void KashyyykAUpdate(void);

void KashyyykAPanel(void);

void KashyyykBUpdate(void);

void KashyyykCUpdate(void);

void KashyyykDInit(void);

void KashyyykDUpdate(void);

void TempleCUpdate(void);

void TempleCAlwaysUpdate(void);

void VaderAUpdate(void);

void VaderCInit(void);

void VaderCUpdate(void);

void BonusBInit(void);

s32 GetTableLocator(void);

s32 GetCounterLocator(s32 arg);

void CallDexter(void *arg0);

void MapEInit(void);

void InitDoors(void);

void DumpWorldInfo(struct levels_cbf60_s *arg0);

void SceneSelect_HandleEntry(void);

void CompleteLevel(void);

void InitLevFadeHSpecials(void);

s32 KaminoInside(void);

s32 KaminoInDiscoRoom(void);

s32 KaminoDiscoOn(void);

void MapResetPanel(void);

s32 OutsideDexters(void);

s32 CountOpenEpisodeAreas(s32 row);

s32 EpisodeComplete(s32 row);

void OpenAllLevels(void);

s16 NextPlayLevel(s16 level);

void LoadPerm2(void);

void UpdateLevel(void);

void DrawLevel(void);

void *FindDoorToArea(struct lbl_80409410_s *obj, s32 key);

void StoreLevelProgress(s32 arg0);

void NegotiationsBInit(void);

void NegotiationsBAlwaysUpdate(void);

void NegotiationsCInit(void);

void GunganBInit(void);

void GunganBReset(void);

void GunganEInit(void);

void GunganEUpdate(void);

void GunganBAlwaysUpdate(void);

void GunganCAlwaysUpdate(void);

void GunganEAlwaysUpdate(void);

void RescueBAlwaysUpdate(void);

void RescueCInit(void);

void RescueEInit(void);

void RescueEAlwaysUpdate(void);

void RetakeBReset(void);

void RetakeGReset(void);

void RetakeGInit(void);

void RetakeDInit(void);

void RetakeEInit(void);

void RetakeEAlwaysUpdate(void);

void RetakeFReset(void);

void RetakeFAlwaysUpdate(void);

void RetakeGAlwaysUpdate(void);

void MaulAPanel(void);

s32 MaulFPanel(void);

void MaulBAlwaysUpdate(void);

void MaulDInit(void);

void MaulEAlwaysUpdate(void);

void KaminoAInit(void);

void KaminoAAlwaysUpdate(void);

void KaminoEInit(void);

void KaminoFUpdate(void);

s32 KaminoEPanel(void);

void KaminoDAlwaysUpdate(void);

void KaminoCAlwaysUpdate(void);

void KaminoFAlwaysUpdate(void);

void FactoryBInit(void);

void FactoryBReset(void);

void FactoryBUpdate(void);

void fn_800CDC64(void);

void FactoryGInit(void);

void FactoryGReset(void);

void FactoryBAlwaysUpdate(void);

void FactoryDInit(void);

void FactoryDAlwaysUpdate(void);

void FactoryEAlwaysUpdate(void);

void FactoryGAlwaysUpdate(void);

void JediBAlwaysUpdate(void);

void GunshipAInit(void);

void fn_800CE11C(void);

void fn_800CE144(void);

void GunshipBPanel(void);

void DookuCReset(void);

s32 DookuCPanel(void);

void DookuCAlwaysUpdate(void);

void CruiserAInit(void);

void CruiserAUpdate(void);

void CruiserCReset(void);

void CruiserCPanel(void);

void CruiserFInit(void);

void CruiserBAlwaysUpdate(void);

void CruiserCAlwaysUpdate(void);

void CruiserDAlwaysUpdate(void);

void CruiserEAlwaysUpdate(void);

void CruiserFAlwaysUpdate(void);

void CruiserGAlwaysUpdate(void);

void CruiserGInit(void);

void GrievousAInit(void);

void GrievousAReset(void);

void GrievousAPanel(void);

void KashyyykAInit(void);

void KashyyykAReset(void);

void KashyyykCInit(void);

void KashyyykBAlwaysUpdate(void);

void KashyyykCAlwaysUpdate(void);

void KashyyykDAlwaysUpdate(void);

void TempleCInit(void);

void TempleBAlwaysUpdate(void);

void TempleBInit(void);

void TempleBReset(void);

void VaderAInit(void);

void VaderAReset(void);

void VaderAPanel(void);

void VaderBReset(void);

void VaderBUpdate(void);

void VaderCReset(void);

void VaderCPanel(void);

void VaderCAlwaysUpdate(void);

void BonusAReset(void);

void BonusAUpdate(void);

void BonusAAlwaysUpdate(void);

void MapEKilledCallback(void);

void MapEReset(void);

void MapEDraw(void);

void fn_800CF238(struct levels_cf238_spline_s *spline, s32 index, s32 loop, s16 *xrot, s16 *yrot);

s32 FindAnglesZX(struct nuvec_s *vec, s16 *outFirst, s16 *outSecond);

void FindAnglesXY(void *arg0, u16 *arg1, s16 *arg2);

s32 SphereSphereOverlap(void *arg0, void *arg1, f32 farg0, f32 farg1);

s32 RotDiff(s32 arg0, s32 arg1);

u16 SeekRot(s32 arg0, s32 arg1, f32 farg0);

f32 SplineLength(struct pathlen_s *path, s32 open);

void InitSplinePosition(s32 *arg0, void *arg1, f32 farg0, s8 arg2);

s32 OnOrInsidePlane(struct nuvec_s *a, struct nuvec_s *plane, struct nuvec_s *dir, struct nuvec_s *out, f32 *outDot, f32 t);

void SpawnCreatureFromCrate(struct levels_d07b0_arg_s *arg0, f32 farg0, f32 farg1);

void UpdateLastSafePosition(s8 *p);

void fn_800D2AF0(void);

void GetSurfaceInfo(void *arg0, s32 arg1, f32 farg0);

void GameObjectRotation(void *arg0, s32 arg1);

void PlayerTakeHit(void *arg0);

void GameObjectOrigin(void *arg0);

void GameObjectToCameraCode(void *arg0);

void ObjHitShield(void *obj, void *pl, s32 dmg);

void *TargetGameObject(void *arg0, s32 arg1, struct nuvec_s *arg2, f32 farg0);

void DumpCharacterModels(s32 arg0);

void ClearGameObjects(void);

void GameObjectDimensions(void *arg0);

void CloseGameObjects(void);

void fn_800D4E70(void *arg0);

void TakeHitRumble(void *arg0, f32 arg1);

void KillRumble(void *arg0);

s32 KillPlayer(void *arg0, s32 arg1, s32 arg2);

void DeactivatePlayer(void *arg0, f32 farg0);

void GetTopBot(void *arg0);

void FindPlayerAndSetWeapon(s32 arg0, s8 arg1);

s32 GameObjectNearFloor(void *arg0, f32 *arg1);

void GameObjectToCameraDistances(void);

void InstantKillParts(void *arg0, s32 arg1);

s32 LoseCoins(void *arg0, s32 arg1);

s32 CannotKill(void *arg0);

void InitSurfaceInfo(void);

void CreatureCrate_Stop(void *arg0);

void fn_800D5530(void *arg0, f32 farg0);

s32 fn_800D5560(void *arg0);

void fn_800D5580(void);

void UpdateStats(void);

void DrawBuildUpBar(s32 cur, s32 max, f32 x, f32 y, f32 size, f32 scale);

void DrawPanel(void);

s32 HintAvailable(s32 arg0);

void UpdateHints(void);

void ExpandHintMessage(char *src, char *dst);

s32 DrawPanel3DObjectNoAlpha(f32 x, s32 arg0, f32 y, s32 arg1, f32 z, s32 arg2, f32 sx, struct nuhspecial_s *special, f32 sy, s32 arg4, f32 sz);

s32 DrawPanel3DObjectMtxNoAlpha(struct nuhspecial_s *special, struct numtx_s *mtx);

void InitPanel(void);

void ResetPanelPositions(void);

void ResetGameMessages(void);

s32 FindGameMsgsWithID(s32 arg0, s32 arg1);

s16 *FindHint(s32 arg0);

void ResetHints(void);

s32 HintComplete(u32 arg0);

void StatusRumble(void);
struct haze_node_s {
    u8 pad0[0xB0];
    struct haze_node_s *next;
};
struct haze_slot_s {
    u8 pad0[3];
    u8 ready;
    u8 pad4[4];
    struct haze_node_s *head;
    u8 padC[8];
};
struct haze_sys_s {
    u8 pad0[0x50];
    struct haze_slot_s slots[4];
};
struct haze_anim_s {
    u8 pad0[0x40];
    f32 cur;
    u8 pad44[8];
    f32 time;
    u32 flags;
    f32 start;
};
extern s8 lbl_8040A6AC;
extern char lbl_801A2480[];
extern char lbl_801A248C[];
extern char lbl_801A2494[];
extern char lbl_801A24A0[];
extern char lbl_801A24D8[];
extern char lbl_801A2508[];
extern char lbl_801A2514[];
extern char lbl_801A2524[];
extern char lbl_801A2534[];
extern char str_KaminoEReset_CannotFindTurret[];
extern char str_KaminoEReset_CannotFindDoor[];
extern s32 FindTurret(void *, char *);
extern void (*NuErrorProlog(char *, s32))(char *, ...);
struct kaminoe_ent_s {
    s32 a, b, c, d;
    u8 pad10;
    u8 type;
    u16 pad12;
    s32 e;
};
struct kaminoe_lvl_s {
    u8 pad0[0x64C];
    struct kaminoe_ent_s ents[8];
    s32 ent_count;
};
struct kaminoe_state_s {
    s32 msg[3];
    s32 chk[2];
    struct kaminoe_ent_s *ent;
    void *area;
    u8 spec[0xC];
    s32 turrets[5];
    s32 doors[5];
    u8 pad50[0x26];
    s16 s76;
};
#define KAM ((struct kaminoe_state_s *)lbl_802DA6D8)
#define KAMLVL ((struct kaminoe_lvl_s *)lbl_80409410)
struct Fn800C3A24Entry {
    const char *name;
    u8 pad04[8];
    f32 phase;
    s16 state10;
    s16 state12;
};

#define Menu_CloseCurrent ((void (*)(void))Menu_CloseCurrent)

#define fn_8006DCD4 ((s32(*)(void *, s32))fn_8006DCD4)

#undef Menu_CloseCurrent

#undef fn_8006DCD4

#define Menu_Open ((s32 (*)(s32, s32, s32))Menu_Open)

#undef Menu_Open

#define LOAD_BOLT_PACK_BYTES(HIGH, NEXT, THIRD, LOW)                            \
    do {                                                                        \
        high = (HIGH);                                                          \
        next = (NEXT);                                                          \
        third = (THIRD);                                                        \
        __asm__ volatile("" : "+r"(high), "+r"(next), "+r"(third));             \
        high <<= 24;                                                            \
        next <<= 16;                                                            \
        __asm__ volatile("" : "+r"(high), "+r"(next), "+r"(third) : : "memory");\
        low = (LOW);                                                            \
    } while (0)

#undef LOAD_BOLT_PACK_BYTES

s32 FinishForceCompleteLevel(s32 arg0, s32 arg1, s32 arg2, f32 farg0) {
    struct episode_s *area;
    s32 i;
    s32 n;

    if (IntroUpdateAt(arg0, arg1, arg2, farg0)) {
        lbl_80408F2C = 1;
        lbl_804093B0 = 0x7B;
        if (lbl_80408FE0 == 0) {
            area = (struct episode_s *)lbl_80409410->unk1AC;
            if (area != NULL) {
                i = 0;
                n = -1;
                if (i < area->count) {
                    do {
                        n = area->levels[i];
                        if (!(lbl_801D68E4[n * 0xA8 / 4] & 0x4000)) {
                            n = -1;
                            i++;
                        }
                    } while (i < area->count && n == -1);
                }
                if (n != -1) {
                    lbl_804093B0 = n;
                }
            } else {
                lbl_804093B0 = 0x7E;
            }
        } else {
            lbl_804093B0 = 0x7E;
        }
        if (lbl_8040AF64 != -1) {
            lbl_8040AF94 = 1;
        }
    }
}

void KillBossCompleteLevel(s32 arg0, s32 arg1, f32 farg0)
{
    s32 triggered;

    switch (*(arg1 + lbl_8040B060)) {
    case 0: {
        s8 *p = (s8 *)FindGameObject(arg0, 1, 1);
        if (p == NULL || !(*(s32 *)(p + 0xF24) & 2) ||
            (*(u8 *)(p + 0x28F) == 0 && *(u8 *)(p + 0x1085) != 0)) {
            p = NULL;
        }
        if (p != NULL) {
            if (!(farg0 <= 0.0f)) {
                *(arg1 + lbl_8040B060) = 1;
                goto not_triggered;
            }
            goto set_triggered;
        }
        goto not_triggered;
    }
    case 1:
        lbl_8040B0C8 += lbl_80408E9C;
        if (lbl_8040B0C8 >= farg0) {
        set_triggered:
            *(arg1 + lbl_8040B060) = 2;
            triggered = 1;
        } else {
        default:
        not_triggered:
            triggered = 0;
        }
        break;
    }

    if (triggered) {
        lbl_80408F2C = 1;
        lbl_804093B0 = 0x7B;
        if (lbl_80408FE0 == 0 && lbl_80409410->unk1AC != NULL) {
            s8 *hdr = (s8 *)lbl_80409410->unk1AC;
            s32 i = 0;
            s16 found = -1;
            while (i < *(u8 *)(hdr + 0x3A) && found == -1) {
                found = (*(s16 **)hdr)[i];
                if (!(*(s32 *)((s8 *)lbl_801D68E4 + found * 0xA8) & 0x4000)) {
                    found = -1;
                    i++;
                }
            }
            if (found != -1) {
                lbl_804093B0 = found;
            }
        } else {
            lbl_804093B0 = 0x7E;
        }
        if (lbl_8040AF64 != -1) {
            lbl_8040AF94 = 1;
        }
    }
}

static const char levels_title[] __asm__("lbl_801A1AC0") __attribute__((section(".rodata"))) = "title";

void TitlesInit(void)
{
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EAD24, lbl_801A1AC0, 1);
    lbl_8040B14C = 1.0f;
    if (NuSpecialExists(lbl_803EAD24) != 0) {
        lbl_803EAF44 = *(struct numtx_s *)NuSpecialGetDrawMtx(lbl_803EAD24);
        NuSpecialSetVisibility(lbl_803EAD24, 0);
        lbl_802DA258[0] = lbl_803EAF44._30;
        lbl_802DA258[1] = 0.0f;
        lbl_802DA258[2] = lbl_803EAF44._32 - 0.5f;
    }
    lbl_8040B150 = 1.0f;
}

/* Retail .rodata 0x801A1AD4..0x801A1AE4 (stripped/unmatched pool). */
static const u32 unk_801A1AD4[2] __attribute__((section(".rodata"))) = {
    0x3F800000, 0,
};

void TitlesUpdate(void) {
    f32 t;
    s32 m;

    if (NuSpecialExists(lbl_803EAD24) != 0) {
        m = GetMenuID();
        if (m == -1 || m == 0 || m == 1 || m == 4) {
            t = lbl_801A1AD4[0];
        } else {
            t = lbl_801A1AD8[0];
        }
        fn_800BB6D8_approach(&lbl_8040B14C, t);
    }
    fn_800BB6D8_approach(&lbl_8040B150, lbl_801A1AD4[0]);
}

void TitlesDraw(void)
{
    struct numtx_s mtx;

    if (NuSpecialExists(lbl_803EAD24) != 0 && lbl_8040B14C > 0.0f) {
        mtx = lbl_803EAF44;
        if (NuRndrHackWaterLevel[0] < 3.0f) {
            f32 s = NuSinApprox((s32)((NuRndrHackWaterLevel[0] / 3.0f) * 16384.0f));
            mtx._30 = (lbl_803EAF44._30 - lbl_802DA258[0]) * s + lbl_802DA258[0];
            mtx._31 = (lbl_803EAF44._31 - lbl_802DA258[1]) * s + lbl_802DA258[1];
            mtx._32 = (lbl_803EAF44._32 - lbl_802DA258[2]) * s + lbl_802DA258[2];
        }
        fn_800272A0(lbl_803EAD24, (s32)&mtx,
                    lbl_8040B0BC * lbl_8040B150 * (1.0f - NuCosApprox((s32)(lbl_8040B14C * 16384.0f))));
    }
}

static const char levels_handle_lod4[] __asm__("lbl_801A1AEC") __attribute__((section(".rodata"))) = "handle_lod4";

/* Retail .rodata 0x801A1AF8..0x801A1BB4 (stripped/unmatched pool). */
static const u32 unk_801A1AF8[47] = {
    0x68616E64, 0x6C655F6C, 0x6F643239, 0, 0x68616E64, 0x6C655F6C, 0x6F643131, 0,
    0x68616E64, 0x6C655F6C, 0x6F643331, 0, 0x68616E64, 0x6C655F6C, 0x6F643137, 0,
    0x68616E64, 0x6C655F6C, 0x6F643333, 0, 0x68616E64, 0x6C655F6C, 0x6F643336, 0,
    0x68616E64, 0x6C655F6C, 0x6F643335, 0, 0x68616E64, 0x6C655F6C, 0x6F643338, 0,
    0x68616E64, 0x6C655F6C, 0x6F643337, 0, 0x68616E64, 0x6C655F6C, 0x6F643430, 0,
    0x68616E64, 0x6C655F6C, 0x6F643339, 0, 0x636F696E, 0x5F646F6F, 0x72000000,
};

s32 NegotiationsAInit(void) {
    s32 var_r3;

    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0))) = FindForceObject(lbl_80409410, lbl_801A1AEC, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (4))) = FindForceObject(lbl_80409410, lbl_801A1AF8, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (8))) = FindForceObject(lbl_80409410, lbl_801A1B08, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0xC))) = FindForceObject(lbl_80409410, lbl_801A1B18, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x10))) = FindForceObject(lbl_80409410, lbl_801A1B28, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x14))) = FindForceObject(lbl_80409410, lbl_801A1B38, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x18))) = FindForceObject(lbl_80409410, lbl_801A1B48, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x1C))) = FindForceObject(lbl_80409410, lbl_801A1B58, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x20))) = FindForceObject(lbl_80409410, lbl_801A1B68, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x24))) = FindForceObject(lbl_80409410, lbl_801A1B78, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x28))) = FindForceObject(lbl_80409410, lbl_801A1B88, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x2C))) = FindForceObject(lbl_80409410, lbl_801A1B98, 0);
    var_r3 = FindForceObject(lbl_80409410, lbl_801A1BA8, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x30))) = var_r3;
    lbl_8040B154 = 1;
    if ((s32) lbl_803EACC9[0] != 0) {
        var_r3 = FindCutSceneInst((s32) lbl_80409410, 5);
        if (var_r3 != 0) {
            var_r3 = NuAnimDataFixPtrs();
        }
    }
    return var_r3;
}

/* Negotiations_A exit (level table +0x24): on socks 3, 7 and 8 the side of the
 * spline picks Negotiations_C (4) or Negotiations_B (3); any other sock leads to _B. */
extern force_s *LevForce[32] asm("lbl_803EAEC4");
extern NUINSTANIM *NuSpecialGetInstAnim_(NUHSPECIAL *handle) asm("NuSpecialGetInstAnim");
extern int PlaySfx(char *name, NUVEC *position) asm("fn_8006DCD4");
extern int sfxlockbits asm("lbl_8040B154");
extern unsigned char nega_canunlock asm("lbl_80409208");
extern unsigned char nega_hasunlocked asm("lbl_80409209");
extern float nega_coinmachstart asm("lbl_80409204");
extern void NewPickupDebris_(int group) asm("NewPickupDebris");
extern unsigned char LevPickupFlag[128] asm("lbl_803EAF84");
extern unsigned char LevFlag[] asm("lbl_8040B060");
extern float LevTime asm("lbl_8040B0C8");
extern float FRAMETIME asm("lbl_80408E9C");
extern void CompleteForceObjects_(force_s *force) asm("CompleteForceObjects");

static inline int LevForceFinished(int first, int count) {
    for (; count > 0; first++, count--) {
        if (!LevForce[first] || !(LevForce[first]->flags & (FORCEOBJ_DONE | FORCEOBJ_FINISHED))) {
            return 0;
        }
    }
    return 1;
}

static inline int FinishForce(int which, int first, int count, float delay) {
    int i;

    switch (*(LevFlag + which)) {
    case 0:
        if (LevForceFinished(first, count)) {
            for (i = 0; i < count; i++) {
                CompleteForceObjects_(LevForce[first + i]);
            }
            if (delay <= 0.0f) {
                goto finished;
            }
            *(LevFlag + which) = 1;
        }
        break;
    case 1:
        LevTime += FRAMETIME;
        if (LevTime >= delay) {
finished:
            *(LevFlag + which) = 2;
            return 1;
        }
        break;
    }
    return 0;
}

void NegotiationsAUpdate(void) {
    NUINSTANIM *state;

    if (!LevPickupFlag[0] && FinishForce(0, 0, 6, 0.0f)) {
        LevPickupFlag[0] = 1;
        NewPickupDebris_(0);
    }
    if (!LevPickupFlag[1] && FinishForce(1, 6, 6, 0.0f)) {
        LevPickupFlag[1] = 1;
        NewPickupDebris_(1);
    }
    if (LevForce[12]) {
        state = NuSpecialGetInstAnim_(&LevForce[12]->special);
        if (state->playing) {
            if (state->ltime >= nega_coinmachstart && state->ltime < nega_coinmachstart + 1.0f) {
                if (!nega_hasunlocked) {
                    nega_hasunlocked = nega_canunlock = 1;
                } else {
                    nega_canunlock = 0;
                }
            } else if (state->ltime < nega_coinmachstart) {
                nega_hasunlocked = 0;
                nega_canunlock = 0;
            } else {
                nega_canunlock = 0;
            }
            if (nega_canunlock) {
                sfxlockbits &= ~SFXLOCK(0);
            }
            if (!(sfxlockbits & SFXLOCK(0))) {
                sfxlockbits |= SFXLOCK(0);
                PlaySfx("NegA_CoinMDoorUp", (NUVEC *)&NuSpecialGetInstAnim_(&LevForce[12]->special)->mtx._30);
            }
        }
    }
}

/* Retail .rodata 0x801A1BD0..0x801A1BF8 (stripped/unmatched pool). */
static const u32 unk_801A1BD0[10] = {
    0x666F7263, 0x655F6669, 0x656C645F, 0x6D6F7665, 0x5F610000, 0x46466965, 0x6C640000, 0x7061645F,
    0x67617465, 0x31630000,
};

void NegotiationsAAlwaysUpdate(void) {
    struct nuvec_s pos;
    struct sockposition_s sp;

    if ((AveragePlayerPos(&pos, &sp) != 0) && (sp.sock != -1)) {
        if ((sp.sock == 3) || (sp.sock == 7) || (sp.sock == 8)) {
            exit_by_spline(&pos, 4, 3);
        } else {
            lbl_804093B8 = 3;
        }
    }
}

void NegotiationsCAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s16 temp_r0_2;
    s32 var_r29;
    s8 *temp_r9;
    s8 *temp_r9_2;
    struct nugspline_s *temp_r31;
    struct nugspline_s *temp_r31_2;
    struct nuvec_s *var_r30;
    struct nuvec_s *var_r30_2;

    if ((s32) lbl_80408FE0 == 2) {
        lbl_804093B8 = lbl_80408FE0;
    } else if ((s32) lbl_80408FE0 == 1) {
        var_r30 = NULL;
        temp_r31 = lbl_80409410->unk1974;
        if (temp_r31 != NULL) {
            if (AveragePlayerPos(&sp8, NULL) != 0) {
                var_r30 = &sp8;
            }
            if (var_r30 != NULL) {
                temp_r9 = temp_r31->pts;
                temp_r0 = temp_r31->ptsize;
                if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) == 0) {
                    lbl_804093B8 = 5;
                } else {
                    goto block_16;
                }
            }
        }
    } else {
        var_r29 = 5;
        if ((s32) lbl_804091F8 != 0) {
            var_r29 = 6;
        }
        var_r30_2 = NULL;
        temp_r31_2 = lbl_80409410->unk1974;
        if (temp_r31_2 != NULL) {
            if (AveragePlayerPos(&sp8, NULL) != 0) {
                var_r30_2 = &sp8;
            }
            if (var_r30_2 != NULL) {
                temp_r9_2 = temp_r31_2->pts;
                temp_r0_2 = temp_r31_2->ptsize;
                if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9_2) + (0))), (*(f32 *)((s8 *)(temp_r9_2) + (8))), (*(f32 *)((s8 *)(&temp_r9_2[temp_r0_2]) + (0))), (*(f32 *)((s8 *)(&temp_r9_2[temp_r0_2]) + (8)))) != 0) {
block_16:
                    lbl_804093B8 = 2;
                } else {
                    lbl_804093B8 = var_r29;
                }
            }
        }
    }
    if ((NuSpecialExists(lbl_802DA270) != 0) && (NuSpecialGetVisibility(lbl_802DA270) == 0) && ((s32) lbl_8040A660 != -1) && ((s32) lbl_8040A664 != 0)) {
        fn_8006DE5C(lbl_8040A660, lbl_8040A664);
    }
}

extern NUHSPECIAL treelift asm("lbl_802DA394");
extern worldinfo_s *WORLD asm("lbl_80409410");
extern int NuSpecialFind_(NUGSCENE *scene, NUHSPECIAL *handle, char *name, int warn) asm("NuSpecialFind");
extern int treefallsfxlock asm("lbl_80409210");
extern NUHSPECIAL treespecial asm("lbl_802DA388");
extern GUNGAN_A gungan_a asm("lbl_802DA27C");
extern AILOCATOR_s *AIPathFindLocator_(aisys_s *system, char *name) asm("AIPathFindLocator");
extern force_s *FindForceObject_(worldinfo_s *world, char *name, NUHSPECIAL *special) asm("FindForceObject");

void GunganAInit(void) {
    char name[32];
    int i;

    LevForce[0] = FindForceObject_(WORLD, "target_a1", 0);
    LevForce[1] = FindForceObject_(WORLD, "trunk2_exp2", 0);
    memset(&gungan_a, 0, sizeof(gungan_a));
    for (i = 0; i < 32; i++) {
        sprintf(name, "origin_%d", i);
        gungan_a.places[i] = AIPathFindLocator_(WORLD->aisys, name);
        sprintf(name, "target_%d", i);
        gungan_a.goals[i] = AIPathFindLocator_(WORLD->aisys, name);
        if (!gungan_a.places[i] || !gungan_a.goals[i]) {
            break;
        }
        gungan_a.place_count++;
    }
    NuSpecialFind_(WORLD->scene, &treespecial, "branch1", 1);
    treefallsfxlock = 0;
    LevFlag[0] = 0;
    NuSpecialFind_(WORLD->scene, &treelift, "treebit_1a", 1);
    sfxlockbits = 0;
}

/* Retail .rodata 0x801A1C3C..0x801A1E8C (stripped/unmatched pool). */
static const u32 unk_801A1C3C[148] = {
    0x57696C64, 0x6C696665, 0, 0x53544150, 0, 0x42617474, 0x6C656472, 0x6F696400,
    0x47756E41, 0x5F547265, 0x6546616C, 0x6C000000, 0x47756E41, 0x5F547265, 0x654C6966, 0x74000000,
    0, 0x43710000, 0x43A10000, 0x3E99999A, 0x3F4CCCCD, 0x636F6C75, 0x6D6E3100, 0x636F6C75,
    0x6D6E3200, 0x636F6C75, 0x6D6E3300, 0x636F6C75, 0x6D6E3400, 0x4A61724A, 0x61724869, 0x6E740000,
    0x73746174, 0x75655F61, 0, 0x73746174, 0x75655F62, 0, 0x73746174, 0x75655F63,
    0, 0x72696E67, 0x5F706C61, 0x74336300, 0x67617465, 0x5F6C6966, 0x74316100, 0x67617465,
    0x5F6C6966, 0x74326100, 0x52657358, 0x5F4D6172, 0x62436F6C, 0x4C700000, 0x52657358, 0x5F506F6C,
    0x654C6966, 0x745F5269, 0x73650000, 0x52657358, 0x5F506F6C, 0x654C6966, 0x745F4C6F, 0x77657200,
    0x40C00000, 0x41D80000, 0x42180000, 0x426C0000, 0x3F800000, 0x40A00000, 0x42700000, 0x42800000,
    0x41E00000, 0x42140000, 0x6C656674, 0x5F6E6970, 0x706C6500, 0x6D696464, 0x6C655F6E, 0x6970706C,
    0x65000000, 0x72696768, 0x745F6E69, 0x70706C65, 0, 0x73746174, 0x75650000, 0x73687574,
    0x74657232, 0, 0x77696E64, 0x6F775F61, 0x31340000, 0x77696E64, 0x6F775F61, 0x31350000,
    0x77696E64, 0x6F775F61, 0x31370000, 0x77696E64, 0x6F775F62, 0x31340000, 0x77696E64, 0x6F775F62,
    0x31350000, 0x77696E64, 0x6F775F62, 0x31370000, 0x77696E64, 0x6F775F65, 0x31340000, 0x77696E64,
    0x6F775F65, 0x31350000, 0x77696E64, 0x6F775F65, 0x31370000, 0x77696E64, 0x6F775F66, 0x31340000,
    0x77696E64, 0x6F775F66, 0x31350000, 0x77696E64, 0x6F775F66, 0x31370000, 0x77696E64, 0x6F775F67,
    0x31340000, 0x77696E64, 0x6F775F67, 0x31350000, 0x77696E64, 0x6F775F67, 0x31370000, 0,
    0x546F7461, 0x6C477561, 0x72647300, 0x47756172, 0x6473546F, 0x52657363, 0x75650000, 0x72325F64,
    0x6F6F725F, 0x30310000, 0, 0x40400000,
};

void GunganBUpdate(void) {
    s32 i;
    s32 j;
    s8 *pl;
    s8 *area;
    s8 *other;
    u64 mask;

    for (i = 0; i < 4; i++) {
        if (lbl_803EAE44[i] != 0) {
            for (j = 0; j < 2 && *(u8 *)(lbl_803EAE44[i] + 0x1F) == 0; j++) {
                pl = (s8 *)gPlayer1Pointer[j];
                if (pl != NULL && (*(s32 *)(pl + 0x20C) & 0x01000000) && *(u8 *)(pl + 0x601) == 1 &&
                    *(f32 *)(pl + 0x62C) > lbl_801D640C[i]) {
                    TriggerObstacle(lbl_803EAE44[i], pl);
                }
            }
        }
    }
    if (lbl_804091F8 == 0 && lbl_803EB004[0] != 0) {
        if (*(u8 *)(lbl_803EAE44[0] + 0x1F) == 0) {
            other = (s8 *)FindGameObject(9, 0, 1);
            if (other != NULL) {
                area = (s8 *)lbl_803EB004[0];
                mask = (u64)1 << *(u8 *)(other + 0x291);
                if (*(u64 *)(area + 0x30) & mask) {
                    SetHint(0x275, 0);
                }
            }
        } else if (CurrentHintId() == 0x275) {
            CancelHint();
            SetHintComplete(0x275);
        }
    }
}

void RescueCAlwaysUpdate(void)
{
  struct nuvec_s sp8;
  f32 temp_f31;
  f32 temp_f31_3;
  s16 temp_r0;
  s8 *temp_r9;
  struct nugspline_s *temp_r31;
  struct nuvec_s *var_r30;
  void *temp_r3;
  void *temp_r3_2;
  void *temp_r3_3;
  var_r30 = (void *) 0;
  temp_r31 = lbl_80409410->unk1974;
  if (temp_r31 != ((void *) 0))
  {
    if (AveragePlayerPos(&sp8, (void *) 0) != 0)
    {
      var_r30 = &sp8;
    }
    if (var_r30 != ((void *) 0))
    {
      temp_r9 = temp_r31->pts;
      temp_r0 = temp_r31->ptsize;
      if (InsideLineXZ(*((f32 *) (&sp8)), sp8.z, *((f32 *) (((s8 *) temp_r9) + 0)), *((f32 *) (((s8 *) temp_r9) + 8)), *((f32 *) (((s8 *) (&temp_r9[temp_r0])) + 0)), *((f32 *) (((s8 *) (&temp_r9[temp_r0])) + 8))) != 0)
      {
        lbl_804093B8 = 0x12;
      }
      else
      {
        lbl_804093B8 = 0x14;
      }
    }
  }
  if (NuSpecialExists(lbl_803EB014) != 0)
  {
    temp_r3 = NuSpecialGetInstAnim((s32) lbl_803EB014);
    if ((temp_r3 != ((void *) 0)) && ((((temp_f31 = *((f32 *) (((s8 *) temp_r3) + 0x4C)), temp_f31 >= lbl_801A1D3C[0])) && (temp_f31 <= lbl_801A1D40[0])) || ((temp_f31 >= lbl_801A1D44[0]) && (temp_f31 <= lbl_801A1D48[0]))))
    {
      fn_8006DCD4(lbl_801A1D04, NuSpecialGetDrawMtx(lbl_803EB014) + 0x30);
    }
  }
  if (NuSpecialExists(lbl_803EB020) != 0)
  {
    temp_r3_2 = NuSpecialGetInstAnim((s32) lbl_803EB020);
    if (temp_r3_2 != ((void *) 0))
    {
      temp_f31 = *((f32 *) (((s8 *) temp_r3_2) + 0x4C));
      if (((temp_f31 >= lbl_801A1D4C[0]) && (temp_f31 <= lbl_801A1D50[0])) || ((temp_f31 >= lbl_801A1D54[0]) && (temp_f31 <= lbl_801A1D58[0])))
      {
        lbl_80409214 = 0;
      }
      if ((temp_f31 >= lbl_801A1D5C[0]) && (temp_f31 <= lbl_801A1D60[0]))
      {
        lbl_80409218 = 0;
      }
      if (((((s32) lbl_80409214) == 0) && (temp_f31 >= lbl_801A1D3C[0])) && (temp_f31 <= lbl_801A1D40[0]))
      {
        fn_8006DCD4(lbl_801A1D14, NuSpecialGetDrawMtx(lbl_803EB020) + 0x30);
        lbl_80409214 = 1;
      }
      if (((((s32) lbl_80409218) == 0) && (temp_f31 >= lbl_801A1D44[0])) && (temp_f31 <= lbl_801A1D48[0]))
      {
        fn_8006DCD4(lbl_801A1D28, NuSpecialGetDrawMtx(lbl_803EB020) + 0x30);
        lbl_80409218 = 1;
      }
    }
  }
  if (NuSpecialExists(lbl_803EB02C) != 0)
  {
    temp_r3_3 = NuSpecialGetInstAnim((s32) lbl_803EB02C);
    if (temp_r3_3 != ((void *) 0))
    {
      temp_f31_3 = *((f32 *) (((s8 *) temp_r3_3) + 0x4C));
      if (((temp_f31_3 >= lbl_801A1D4C[0]) && (temp_f31_3 <= lbl_801A1D50[0])) || ((temp_f31_3 >= lbl_801A1D54[0]) && (temp_f31_3 <= lbl_801A1D58[0])))
      {
        lbl_8040921C = 0;
      }
      if ((temp_f31_3 >= lbl_801A1D5C[0]) && (temp_f31_3 <= lbl_801A1D60[0]))
      {
        lbl_80409220 = 0;
      }
      if (((((s32) lbl_8040921C) == 0) && (temp_f31_3 >= lbl_801A1D3C[0])) && (temp_f31_3 <= lbl_801A1D40[0]))
      {
        fn_8006DCD4(lbl_801A1D14, NuSpecialGetDrawMtx(lbl_803EB02C) + 0x30);
        lbl_8040921C = 1;
      }
      if (((((s32) lbl_80409220) == 0) && (temp_f31_3 >= lbl_801A1D44[0])) && (temp_f31_3 <= lbl_801A1D48[0]))
      {
        fn_8006DCD4(lbl_801A1D28, NuSpecialGetDrawMtx(lbl_803EB02C) + 0x30);
        lbl_80409220 = 1;
      }
    }
  }
}

void RetakeBInit(void) {
    s32 temp_r3;
    s32 temp_r3_10;
    s32 temp_r3_11;
    s32 temp_r3_12;
    s32 temp_r3_13;
    s32 temp_r3_14;
    s32 temp_r3_15;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r3_8;
    s32 temp_r3_9;

    *lbl_803EAEC4 = FindForceObject(lbl_80409410, lbl_801A1D90, 0);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB038, lbl_801A1D98, 1);
    temp_r3 = FindForceObject(lbl_80409410, lbl_801A1DA4, 0);
    if (temp_r3 != 0) {
        *lbl_803EB044 = fn_801276E4(lbl_80409410, temp_r3, 0);
    }
    temp_r3_2 = FindForceObject(lbl_80409410, lbl_801A1DB0, 0);
    if (temp_r3_2 != 0) {
        *lbl_803EB048 = fn_801276E4(lbl_80409410, temp_r3_2, 0);
    }
    temp_r3_3 = FindForceObject(lbl_80409410, lbl_801A1DBC, 0);
    if (temp_r3_3 != 0) {
        *lbl_803EB04C = fn_801276E4(lbl_80409410, temp_r3_3, 0);
    }
    temp_r3_4 = FindForceObject(lbl_80409410, lbl_801A1DC8, 0);
    if (temp_r3_4 != 0) {
        lbl_803EB050[0] = fn_801276E4(lbl_80409410, temp_r3_4, 0);
    }
    temp_r3_5 = FindForceObject(lbl_80409410, lbl_801A1DD4, 0);
    if (temp_r3_5 != 0) {
        lbl_803EB054[0] = fn_801276E4(lbl_80409410, temp_r3_5, 0);
    }
    temp_r3_6 = FindForceObject(lbl_80409410, lbl_801A1DE0, 0);
    if (temp_r3_6 != 0) {
        lbl_803EB058[0] = fn_801276E4(lbl_80409410, temp_r3_6, 0);
    }
    temp_r3_7 = FindForceObject(lbl_80409410, lbl_801A1DEC, 0);
    if (temp_r3_7 != 0) {
        lbl_803EB05C[0] = fn_801276E4(lbl_80409410, temp_r3_7, 0);
    }
    temp_r3_8 = FindForceObject(lbl_80409410, lbl_801A1DF8, 0);
    if (temp_r3_8 != 0) {
        lbl_803EB060[0] = fn_801276E4(lbl_80409410, temp_r3_8, 0);
    }
    temp_r3_9 = FindForceObject(lbl_80409410, lbl_801A1E04, 0);
    if (temp_r3_9 != 0) {
        lbl_803EB064[0] = fn_801276E4(lbl_80409410, temp_r3_9, 0);
    }
    temp_r3_10 = FindForceObject(lbl_80409410, lbl_801A1E10, 0);
    if (temp_r3_10 != 0) {
        lbl_803EB068[0] = fn_801276E4(lbl_80409410, temp_r3_10, 0);
    }
    temp_r3_11 = FindForceObject(lbl_80409410, lbl_801A1E1C, 0);
    if (temp_r3_11 != 0) {
        lbl_803EB06C[0] = fn_801276E4(lbl_80409410, temp_r3_11, 0);
    }
    temp_r3_12 = FindForceObject(lbl_80409410, lbl_801A1E28, 0);
    if (temp_r3_12 != 0) {
        lbl_803EB070[0] = fn_801276E4(lbl_80409410, temp_r3_12, 0);
    }
    temp_r3_13 = FindForceObject(lbl_80409410, lbl_801A1E34, 0);
    if (temp_r3_13 != 0) {
        lbl_803EB074[0] = fn_801276E4(lbl_80409410, temp_r3_13, 0);
    }
    temp_r3_14 = FindForceObject(lbl_80409410, lbl_801A1E40, 0);
    if (temp_r3_14 != 0) {
        lbl_803EB078[0] = fn_801276E4(lbl_80409410, temp_r3_14, 0);
    }
    temp_r3_15 = FindForceObject(lbl_80409410, lbl_801A1E4C, 0);
    if (temp_r3_15 != 0) {
        lbl_803EB07C[0] = fn_801276E4(lbl_80409410, temp_r3_15, 0);
    }
}

DEFINE_INTRO_UPDATE(IntroUpdate_800BCD9C, lbl_801A1E58)

void RetakeBUpdate(void)
{
    if (lbl_803EAF8E[0] == 0 && IntroUpdate_800BCD9C(1, lbl_801A1E58[0])) {
        lbl_803EAF8E[0] = 1;
        NewPickupDebris(10);
    }
}

void RetakeBAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x24;
            } else {
                lbl_804093B8 = 0x26;
            }
        }
    }
    if ((NuSpecialExists(lbl_803EB038) != 0) && ((s32) (*(s32 *)((s8 *)(NuSpecialGetInstAnim((s32) lbl_803EB038)) + (0x50))) < 0)) {
        fn_8006DCD4(lbl_801A1D04, NuSpecialGetDrawMtx(lbl_803EB038) + 0x30);
    }
}

void RetakeGUpdate(void) {
    f32 temp_f0;
    s16 *var_r10;
    s16 var_r11;
    s32 var_r8;
    u8 temp_r0;
    u8 temp_r11;
    void *temp_r9;
    struct episode_s *area;
    s32 i;
    s32 n;

    temp_r11 = *lbl_8040B060;
    switch ((s32) temp_r11) {                       /* irregular */
    case 0:
        if (((s32) *lbl_803EAE44 != 0) && ((*(s32 *)((s8 *)(*lbl_803EAE44) + (0x18))) & 0x20)) {
            *lbl_8040B060 = 1;
            lbl_8040B0C8 = lbl_801A1E84[0];
            return;
        }
        return;
    case 1:
        temp_f0 = lbl_8040B0C8 + lbl_80408E9C;
        lbl_8040B0C8 = temp_f0;
        if (temp_f0 >= lbl_801A1E88[0]) {
            *lbl_8040B060 = 2;
            if ((s32) lbl_804091F8 != 0) {
                lbl_80408F2C = (s32) temp_r11;
                lbl_804093B0 = 0x7B;
                if (lbl_80408FE0 == 0 && (area = (struct episode_s *)lbl_80409410->unk1AC) != NULL) {
                    i = 0;
                    n = -1;
                    if (i < area->count) {
                        do {
                            n = area->levels[i];
                            if (!(lbl_801D68E4[n * 0xA8 / 4] & 0x4000)) {
                                n = -1;
                                i++;
                            }
                        } while (i < area->count && n == -1);
                    }
                    if (n != -1) {
                        lbl_804093B0 = n;
                    }
                } else {
                    lbl_804093B0 = 0x7E;
                }
                if ((s32) lbl_8040AF64 != -1) {
                    lbl_8040AF94 = 1;
                    return;
                }
            } else {
                lbl_804093B0 = 0x2A;
                lbl_80408F2C = (s32) temp_r11;
                if ((s32) lbl_8040AF64 != -1) {
                    lbl_8040AF94 = (s32) temp_r11;
                    return;
                }
            }
        }
        break;
    }
}

#define NuSpecialGetName ((struct nuinstanim_s *(*)(struct nuhspecial_s *))NuSpecialGetInstAnim)

#define fn_800133FC_ ((s32 (*)(struct nuhspecial_s *))NuSpecialGetDrawMtx)

#define SPECIAL(x) ((struct nuhspecial_s *)(x))

#define RETAKE_LIFT_FLAG(sp, bit) \
    if (NuSpecialExistsFn(SPECIAL(sp)) != 0) { \
        ia = NuSpecialGetName(SPECIAL(sp)); \
        if (ia != NULL) { \
            end = *SPECIAL(sp)->scene->instanim_data[ia->anim_ix]; \
            if (ia->flags < 0) { \
                fn_8006DCD4(lbl_801A1EC4, fn_800133FC_(SPECIAL(sp)) + 0x30); \
            } else if (ia->ltime >= end && !(lbl_8040B154 & bit)) { \
                lbl_8040B154 |= bit; \
                fn_8006DCD4(lbl_801A1ED4, fn_800133FC_(SPECIAL(sp)) + 0x30); \
            } else if (ia->ltime <= lbl_801A1EFC[0]) { \
                lbl_8040B154 &= ~bit; \
            } \
        } \
    }

extern void DrawMeleeTargets_(short *kinds, char *beaten, int total) asm("DrawMeleeTargets");
extern AIMESSAGE_s *retake_g_guardstorescue_msg asm("lbl_80409228");
extern AIMESSAGE_s *retake_g_totalguards_msg asm("lbl_80409224");

void RetakeGPanel(void) {
    short kinds[6] = { CHAR_ROYAL_GUARD, CHAR_ROYAL_GUARD, CHAR_ROYAL_GUARD, CHAR_ROYAL_GUARD, CHAR_ROYAL_GUARD,
        CHAR_ROYAL_GUARD };
    char missing[6] = { 1, 1, 1, 1, 1, 1 };
    int total;
    int rescued;
    int i;

    if (retake_g_totalguards_msg && retake_g_totalguards_msg->value > 0.0f) {
        total = retake_g_totalguards_msg->value;
        if (total > 6) {
            total = 6;
        }
        if (retake_g_guardstorescue_msg && retake_g_guardstorescue_msg->value > 0.0f) {
            rescued = retake_g_guardstorescue_msg->value;
            if (rescued > 6) {
                rescued = 6;
            }
            for (i = 0; i < rescued; i++) {
                missing[i] = 0;
            }
            DrawMeleeTargets_(kinds, missing, total);
        }
    }
}

/* Retail .rodata 0x801A1EA4..0x801A2228 (stripped/unmatched pool). */
static const u32 unk_801A1EA4[225] = {
    0x67617465, 0, 0x67617465, 0x31000000, 0x67617465, 0x32000000, 0x72325F6C, 0x69667400,
    0x52657358, 0x5F506F72, 0x7443756C, 0x4C700000, 0x52657358, 0x5F506F72, 0x7443756C, 0x456E6400,
    0x4570315F, 0x355F4F75, 0x74646F6F, 0x72506C61, 0x74666F72, 0x6D000000, 0x3F800000, 0x6C696674,
    0x5F72325F, 0x6C696674, 0x31000000, 0x6C696674, 0x5F72325F, 0x6C696674, 0x32000000, 0x73687574,
    0x74657200, 0x3F800000, 0x706C6174, 0x666F726D, 0x31000000, 0x706C6174, 0x666F726D, 0x32000000,
    0x706C6174, 0x666F726D, 0x33000000, 0x72617932, 0x61000000, 0x72617933, 0x61000000, 0x72696768,
    0x745F6472, 0x6F69645F, 0x7261636B, 0x5F620000, 0x6C656674, 0x5F64726F, 0x69645F72, 0x61636B5F,
    0x62000000, 0x73746172, 0x66696768, 0x7465725F, 0x33620000, 0x73746172, 0x66696768, 0x7465725F,
    0x33630000, 0x646F6F72, 0x5F6C6566, 0x74360000, 0x646F6F72, 0x5F726967, 0x68743600, 0x73746172,
    0x66696768, 0x7465725F, 0x31000000, 0x4D61756C, 0x4F6E5468, 0x6552756E, 0, 0x48697473,
    0, 0x656E6769, 0x6E655F31, 0x62000000, 0x656E6769, 0x6E655F32, 0x62000000, 0x4570315F,
    0x375F4244, 0x726F6964, 0x506C6174, 0x66000000, 0x4570315F, 0x375F5346, 0x506F7765, 0x72557000,
    0x4570315F, 0x375F5346, 0x486F7665, 0x724C7000, 0x4570315F, 0x375F4269, 0x67446F75, 0x626C6544,
    0x6F6F7200, 0x4570315F, 0x375F4269, 0x446F7562, 0x6C65446F, 0x6F720000, 0x4570315F, 0x375F5346,
    0x54616B65, 0x4F666600, 0, 0x40000000, 0x42A00000, 0x41C00000, 0x3F800000, 0x61320000,
    0x61330000, 0x61340000, 0x61350000, 0x61380000, 0x61390000, 0x61313200, 0x61313300, 0x61313600,
    0x61313700, 0, 0x53746167, 0x65000000, 0x53686F77, 0x48656172, 0x74730000, 0x7468726F,
    0x775F6F62, 0x6A656374, 0x31000000, 0x7468726F, 0x775F6F62, 0x6A656374, 0x32000000, 0x7468726F,
    0x775F6F62, 0x6A656374, 0x33000000, 0x666F726D, 0x5F706970, 0x655F315F, 0x635F3100, 0x666F726D,
    0x5F706970, 0x655F325F, 0x635F3100, 0x666F726D, 0x5F706970, 0x655F335F, 0x635F3100, 0x666F726D,
    0x5F706970, 0x655F315F, 0x625F3100, 0x666F726D, 0x5F706970, 0x655F325F, 0x625F3100, 0x666F726D,
    0x5F706970, 0x655F335F, 0x625F3100, 0x4570315F, 0x375F5374, 0x65616D50, 0x69706542, 0x656E6400,
    0x4C65676F, 0x466F726D, 0, 0x4C65676F, 0x436C6963, 0x6B730000, 0x40400000, 0x3F800000,
    0x70617468, 0x5F316100, 0x70617468, 0x5F316200, 0x4570315F, 0x375F466C, 0x6F617450, 0x6C617452,
    0x69736500, 0x706F745F, 0x73686F74, 0, 0x706F745F, 0x73686F74, 0x38000000, 0x706F745F,
    0x73686F74, 0x31000000, 0x706F745F, 0x73686F74, 0x39000000, 0x706F745F, 0x73686F74, 0x32000000,
    0x706F745F, 0x73686F74, 0x31300000, 0x706F745F, 0x73686F74, 0x33000000, 0x706F745F, 0x73686F74,
    0x31310000, 0x4570315F, 0x375F5265, 0x644C6173, 0x65724761, 0x74654C70, 0, 0x62727573,
    0x68340000,
};

void RetakeDAlwaysUpdate(void) {
    struct nuinstanim_s *ia;
    f32 end;

    exit_by_spline(NULL, 0x25, 0x27);
    RETAKE_LIFT_FLAG(lbl_803EB084, 1)
    RETAKE_LIFT_FLAG(lbl_803EB090, 2)
    RETAKE_LIFT_FLAG(lbl_803EB09C, 4)
    if (NuSpecialExistsFn(SPECIAL(lbl_803EB0A8)) != 0) {
        ia = NuSpecialGetName(SPECIAL(lbl_803EB0A8));
        if (ia != NULL) {
            end = *SPECIAL(lbl_803EB0A8)->scene->instanim_data[ia->anim_ix];
            if (ia->flags < 0 && lbl_8040A670 == 0) {
                lbl_8040A670 = 1;
                fn_8006DCD4(lbl_801A1EE4, fn_800133FC_(SPECIAL(lbl_803EB0A8)) + 0x30);
            } else if (ia->ltime <= lbl_801A1EFC[0] || ia->ltime >= end) {
                lbl_8040A670 = 0;
            }
        }
    }
}

#undef NuSpecialGetName

#undef fn_800133FC_

#undef SPECIAL

#undef RETAKE_LIFT_FLAG

#define NuSpecialGetName ((struct nuinstanim_s *(*)(struct nuhspecial_s *))NuSpecialGetInstAnim)

#define fn_800133FC_ ((s32 (*)(struct nuhspecial_s *))NuSpecialGetDrawMtx)

#define SPECIAL(x) ((struct nuhspecial_s *)(x))

#define RETAKE_LIFT_FLAG(sp, bit) \
    if (NuSpecialExistsFn(SPECIAL(sp)) != 0) { \
        ia = NuSpecialGetName(SPECIAL(sp)); \
        if (ia != NULL) { \
            end = *SPECIAL(sp)->scene->instanim_data[ia->anim_ix]; \
            if (ia->flags < 0) { \
                fn_8006DCD4(lbl_801A1EC4, fn_800133FC_(SPECIAL(sp)) + 0x30); \
            } else if (ia->ltime >= end && !(lbl_8040B154 & bit)) { \
                lbl_8040B154 |= bit; \
                fn_8006DCD4(lbl_801A1ED4, fn_800133FC_(SPECIAL(sp)) + 0x30); \
            } else if (ia->ltime <= lbl_801A1EFC[0]) { \
                lbl_8040B154 &= ~bit; \
            } \
        } \
    }

#define fn_800131B8_ ((s32 (*)(struct nuhspecial_s *))NuSpecialGetVisibility)

void RetakeEUpdate(void) {
    struct nuinstanim_s *ia;
    f32 end;
    s32 r;

    if (NuSpecialExistsFn(SPECIAL(lbl_803EB0B4)) != 0) {
        ia = NuSpecialGetName(SPECIAL(lbl_803EB0B4));
        if (ia != NULL) {
            end = *SPECIAL(lbl_803EB0B4)->scene->instanim_data[ia->anim_ix];
            if (ia->flags < 0 && lbl_8040922C == 0) {
                lbl_8040922C = 1;
                fn_8006DCD4(lbl_801A1EE4, fn_800133FC_(SPECIAL(lbl_803EB0B4)) + 0x30);
            } else if (ia->ltime <= lbl_801A1F28[0] || ia->ltime >= end) {
                lbl_8040922C = 0;
            }
        }
    }
    if (NuSpecialExistsFn(SPECIAL(lbl_803EB0C0)) != 0) {
        r = fn_800131B8_(SPECIAL(lbl_803EB0C0));
        if (r == 1) {
            ia = NuSpecialGetName(SPECIAL(lbl_803EB0C0));
            if (ia != NULL) {
                end = *SPECIAL(lbl_803EB0C0)->scene->instanim_data[ia->anim_ix];
                if (ia->flags < 0 && lbl_80409230 == 0) {
                    lbl_80409230 = r;
                    fn_8006DCD4(lbl_801A1EE4, fn_800133FC_(SPECIAL(lbl_803EB0C0)) + 0x30);
                } else if (ia->ltime <= lbl_801A1F28[0] || ia->ltime >= end) {
                    lbl_80409230 = 0;
                }
            }
        }
    }
    if (NuSpecialExistsFn(SPECIAL(lbl_803EB0CC)) != 0) {
        ia = NuSpecialGetName(SPECIAL(lbl_803EB0CC));
        if (ia != NULL) {
            end = *SPECIAL(lbl_803EB0CC)->scene->instanim_data[ia->anim_ix];
            if (ia->flags < 0) {
                fn_8006DCD4(lbl_801A1EC4, fn_800133FC_(SPECIAL(lbl_803EB0CC)) + 0x30);
            } else if (lbl_80409234 == 0 && ia->ltime >= end) {
                lbl_80409234 = 1;
                fn_8006DCD4(lbl_801A1ED4, fn_800133FC_(SPECIAL(lbl_803EB0CC)) + 0x30);
            }
        }
    }
}

#undef NuSpecialGetName

#undef fn_800133FC_

#undef SPECIAL

#undef RETAKE_LIFT_FLAG

#undef fn_800131B8_

void RetakeFInit(void) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;

    temp_r3 = FindForceObject(lbl_80409410, lbl_801A1F2C, 0);
    if (temp_r3 != 0) {
        lbl_803EB044[0] = fn_801276E4(lbl_80409410, temp_r3, 0);
    }
    temp_r3_2 = FindForceObject(lbl_80409410, lbl_801A1F38, 0);
    if (temp_r3_2 != 0) {
        lbl_803EB048[0] = fn_801276E4(lbl_80409410, temp_r3_2, 0);
    }
    temp_r3_3 = FindForceObject(lbl_80409410, lbl_801A1F44, 0);
    if (temp_r3_3 != 0) {
        lbl_803EB04C[0] = fn_801276E4(lbl_80409410, temp_r3_3, 0);
    }
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EAD24, lbl_801A1F50, 1);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_802DA1F8, lbl_801A1F50, 1);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EAD30, lbl_801A1F58, 1);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_802DA204, lbl_801A1F58, 1);
}

void MaulAInit(void) {
    lbl_8040A674 = 0;
    lbl_8040A675 = 0;
    lbl_8040A676 = 0;
    lbl_8040A677 = 0;
    lbl_8040A678 = 0;
    lbl_8040A679 = 0;
    lbl_8040A67A = 0;
    lbl_8040A67B = 0;
    lbl_8040A67C = 0;
    lbl_8040A67D = 0;
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB0D8, lbl_801A1F60, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB0E4, lbl_801A1F74, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB0F0, lbl_801A1F88, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB0FC, lbl_801A1F98, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB108, lbl_801A1FA8, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB114, lbl_801A1FB4, 1);
    lbl_803EAED0[0] = FindForceObject(lbl_80409410, lbl_801A1FC0, 0);
    lbl_80409238 = CheckAIMessage(lbl_80408F58, lbl_801A1FD0, 0);
    lbl_8040923C = CheckAIMessage(lbl_80408F58, lbl_801A1FE0, 0);
}

#define NuSpecialExistsFn ((s32 (*)(struct nuhspecial_s *))NuSpecialExists)

#define NuSpecialGetName ((struct nuinstanim_s *(*)(struct nuhspecial_s *))NuSpecialGetInstAnim)

#define NuSpecialGetMtx ((s8 *(*)(struct nuhspecial_s *))NuSpecialGetDrawMtx)

#define PlaySfxAt ((s32 (*)(s32 *, void *))fn_8006DCD4)

#define SPECIAL(x) ((struct nuhspecial_s *)(x))

/* Maul_A update (level table +0x20): a cutscene timer (lbl_8040B060 state 0 -> 1 -> 2)
 * that, once lbl_8040B0C8 reaches its end, enables the two force objects, then one-shot
 * sounds keyed to the six specials found by MaulAInit and the lbl_803EAED0 object. */
void MaulAUpdate(void) {
    struct nuinstanim_s *ia;
    struct nuinstanim_s *t;
    f32 start;
    f32 end;
    s32 i;
    s32 *fo;
    s32 a;
    s32 b;

    start = lbl_801A206C[0];
    switch (lbl_8040B060[0]) {
    case 0:
        if ((void *)lbl_80409238 != NULL && *(f32 *)(lbl_80409238 + 0x28) != start) {
            lbl_8040B0C8 = start;
            lbl_8040B060[0] = 1;
        }
        break;
    case 1:
        fo = lbl_803EAEC4; /* unused, but keeps the retail lis/addi/mr placement */
        lbl_8040B0C8 += lbl_80408E9C;
        if (lbl_8040B0C8 >= lbl_801A2070[0]) {
            lbl_8040B060[0] = 2;
            SetObstacleChainPhase(lbl_80409410, 1, 10, 1);
            SetObstacleChainPhase(lbl_80409410, 5, 10, 1);
            lbl_803EAEC4[0] = FindForceObject(lbl_80409410, lbl_801A1FE8, 0);
            lbl_803EAEC4[1] = FindForceObject(lbl_80409410, lbl_801A1FF4, 0);
            for (i = 0; i < 2; i++) {
                if (lbl_803EAEC4[i] != 0) {
                    AddPartDebris(lbl_80409410->unk1BC, 1, lbl_803EAEC4[i] + 0x78);
                    AddGameDebris(lbl_80409410->unk1B8, 0x2E, lbl_803EAEC4[i] + 0x78);
                }
            }
        }
        break;
    }

    if (NuSpecialExistsFn(SPECIAL(lbl_803EB0D8)) != 0) {
        ia = NuSpecialGetName(SPECIAL(lbl_803EB0D8));
        if (ia != NULL && ia->flags < 0 && ia->ltime >= lbl_801A2074[0] && lbl_8040A674 == 0) {
            lbl_8040A674 = 1;
            PlaySfxAt(lbl_801A2000, NuSpecialGetMtx(SPECIAL(lbl_803EB0D8)) + 0x30);
        }
    }
    if (NuSpecialExistsFn(SPECIAL(lbl_803EB0E4)) != 0) {
        ia = NuSpecialGetName(SPECIAL(lbl_803EB0E4));
        if (ia != NULL && ia->flags < 0 && ia->ltime >= lbl_801A2074[0] && lbl_8040A675 == 0) {
            lbl_8040A675 = 1;
            PlaySfxAt(lbl_801A2000, NuSpecialGetMtx(SPECIAL(lbl_803EB0E4)) + 0x30);
        }
    }

    {
        s32 *sp = lbl_803EB0F0;
        end = lbl_801A2078[0];
        if (NuSpecialExistsFn(SPECIAL(sp)) != 0 && (t = NuSpecialGetName(SPECIAL(sp))) != NULL
            && t->flags < 0) {
            b = 1;
            if (t->ltime >= end) {
                b = 2;
            }
        } else {
            b = 0;
        }
    }
    if (b > 0 && lbl_8040A676 == 0) {
        lbl_8040A676 = 1;
        PlaySfxAt(lbl_801A2014, NuSpecialGetMtx(SPECIAL(lbl_803EB0F0)) + 0x30);
    }
    if (b == 2 && lbl_8040A677 == 0) {
        lbl_8040A677 = 1;
    }
    if (lbl_8040A677 != 0) {
        PlaySfxAt(lbl_801A2024, NuSpecialGetMtx(SPECIAL(lbl_803EB0F0)) + 0x30);
    }

    {
        s32 *sp = lbl_803EB108;
        if (NuSpecialExistsFn(SPECIAL(sp)) != 0 && (t = NuSpecialGetName(SPECIAL(sp))) != NULL
            && t->flags < 0) {
            a = 1;
        } else {
            a = 0;
        }
    }
    {
        s32 *sp = lbl_803EB114;
        if (NuSpecialExistsFn(SPECIAL(sp)) != 0 && (t = NuSpecialGetName(SPECIAL(sp))) != NULL
            && t->flags < 0) {
            b = 1;
        } else {
            b = 0;
        }
    }
    if (lbl_8040A678 == 0 && a == 1) {
        lbl_8040A678 = a;
        PlaySfxAt(lbl_801A2034, NuSpecialGetMtx(SPECIAL(lbl_803EB108)) + 0x30);
    }
    if (lbl_8040A679 == 0 && b == 1) {
        lbl_8040A679 = b;
        PlaySfxAt(lbl_801A2048, NuSpecialGetMtx(SPECIAL(lbl_803EB114)) + 0x30);
    }
    if (lbl_8040A678 == 1 && a == 0 && lbl_8040A679 == 1 && b == 0 && lbl_8040A67C == 0) {
        lbl_8040A677 = 0;
        lbl_8040A67C = 1;
        PlaySfxAt(lbl_801A205C, NuSpecialGetMtx(SPECIAL(lbl_803EB0FC)) + 0x30);
    }

    if (lbl_803EAED0[0] != 0 && lbl_8040A67B == 0) {
        t = NuSpecialGetName(SPECIAL(lbl_803EAED0[0] + 4));
        if (t != NULL && t->flags >= 0 && t->ltime > lbl_801A207C[0]) {
            lbl_8040A67B = 1;
        }
    }
    if (lbl_8040A67B == 1 && lbl_803EAED0[0] != 0 && ia->flags >= 0) {
        lbl_8040A67D = 1;
    }
    if (lbl_8040A67D == 1 && lbl_803EAED0[0] != 0) {
        PlaySfxAt(lbl_801A2024, NuSpecialGetMtx(SPECIAL(lbl_803EAED0[0] + 4)) + 0x30);
    }
}

#undef NuSpecialExistsFn

#undef NuSpecialGetName

#undef NuSpecialGetMtx

#undef PlaySfxAt

#undef SPECIAL

void MaulBInit(void) {
    (*(s32 *)((s8 *)(lbl_803EAE44) + (0))) = FindObstacle(lbl_80409410, lbl_801A2080);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (4))) = FindObstacle(lbl_80409410, lbl_801A2084);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (8))) = FindObstacle(lbl_80409410, lbl_801A2088);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (0xC))) = FindObstacle(lbl_80409410, lbl_801A208C);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (0x10))) = FindObstacle(lbl_80409410, lbl_801A2090);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (0x14))) = FindObstacle(lbl_80409410, lbl_801A2094);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (0x18))) = FindObstacle(lbl_80409410, lbl_801A2098);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (0x1C))) = FindObstacle(lbl_80409410, lbl_801A209C);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (0x20))) = FindObstacle(lbl_80409410, lbl_801A20A0);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (0x24))) = FindObstacle(lbl_80409410, lbl_801A20A4);
}

void MaulBUpdate(void) {
    s32 i;
    s32 all;

    all = 1;
    if (lbl_803EAF8E[0] == 0) {
        for (i = 0; i < 10; i++) {
            if (lbl_803EAE44[i] != 0 && !(*(s32 *)(lbl_803EAE44[i] + 0x18) & 0x1000)) {
                all = 0;
            }
        }
        if (all) {
            for (i = 0; i < 10; i++) {
                if (lbl_803EAE44[i] != 0) {
                    OpenDoorObstacle(0, lbl_803EAE44[i], 1, 1, lbl_801A20A8[0]);
                }
            }
            lbl_803EAF8E[0] = 1;
            NewPickupDebris(0xA);
        }
    }
}

void MaulFInit(void) {
    lbl_80409240 = CheckAIMessage(lbl_80408F58, lbl_801A20AC, 0);
    lbl_80409244 = CheckAIMessage(lbl_80408F58, lbl_801A20B4, 0);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EAD24, lbl_801A20C0, 1);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EAD30, lbl_801A20D0, 1);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EAD3C, lbl_801A20E0, 1);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0))) = FindForceObject(lbl_80409410, lbl_801A20F0, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (4))) = FindForceObject(lbl_80409410, lbl_801A2100, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (8))) = FindForceObject(lbl_80409410, lbl_801A2110, 0);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EAD48, lbl_801A2120, 1);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EAD54, lbl_801A2130, 1);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EAD60, lbl_801A2140, 1);
    lbl_8040B154 = 0;
}

#define NuSpecialExistsFn ((s32 (*)(struct nuhspecial_s *))NuSpecialExists)

#define NuSpecialGetName ((struct nuinstanim_s *(*)(struct nuhspecial_s *))NuSpecialGetInstAnim)

#define PlaySfxAt ((s32 (*)(s32 *, void *))fn_8006DCD4)

#define FindPlayer ((s8 *(*)(s32, s32, s32))FindGameObject)

#define MAULF_FORCE(force, bit) \
    if ((force) != 0) { \
        ia = NuSpecialGetName((struct nuhspecial_s *)((force) + 4)); \
        if (ia != NULL) { \
            if (ia->flags < 0) { \
                if (!(lbl_8040B154 & bit)) { \
                    lbl_8040B154 |= bit; \
                    PlaySfxAt(lbl_801A2150, &ia->pad0[0x30]); \
                } \
            } else if (ia->ltime <= lbl_801A2180[0]) { \
                lbl_8040B154 &= ~bit; \
            } \
        } \
    }

#define MAULF_SPECIAL(sp, bit) \
    if (NuSpecialExistsFn((struct nuhspecial_s *)sp) != 0) { \
        ia = NuSpecialGetName((struct nuhspecial_s *)sp); \
        if (ia != NULL) { \
            if (ia->flags < 0) { \
                PlaySfxAt(lbl_801A2164, &ia->pad0[0x30]); \
            } else if (ia->ltime > lbl_801A2180[0] && !(lbl_8040B154 & bit)) { \
                lbl_8040B154 |= bit; \
                PlaySfxAt(lbl_801A2170, &ia->pad0[0x30]); \
            } \
        } \
    }

void MaulFUpdate(void) {
    struct nuinstanim_s *ia;
    s8 *p;
    struct episode_s *area;
    s32 i;
    s32 n;

    if ((void *)lbl_80409240 != NULL && *(f32 *)(lbl_80409240 + 0x28) == lbl_801A217C[0] && lbl_8040B060[0] == 0) {
        p = FindPlayer(8, 1, 1);
        if (p == NULL || !(*(s32 *)(p + 0xF24) & 2) || (*(u8 *)(p + 0x28F) == 0 && *(u8 *)(p + 0x1085) != 0)) {
            p = NULL;
        }
        if (p != NULL) {
            lbl_8040B060[0] = 1;
            if (lbl_804091F8 != 0) {
                lbl_80408F2C = 1;
                lbl_804093B0 = 0x7B;
                if (lbl_80408FE0 == 0) {
                    area = (struct episode_s *)lbl_80409410->unk1AC;
                    if (area != NULL) {
                        i = 0;
                        n = -1;
                        if (i < area->count) {
                            do {
                                n = area->levels[i];
                                if (!(lbl_801D68E4[n * 0xA8 / 4] & 0x4000)) {
                                    n = -1;
                                    i++;
                                }
                            } while (i < area->count && n == -1);
                        }
                        if (n != -1) {
                            lbl_804093B0 = n;
                        }
                    } else {
                        lbl_804093B0 = 0x7E;
                    }
                } else {
                    lbl_804093B0 = 0x7E;
                }
                if (lbl_8040AF64 != -1) {
                    lbl_8040AF94 = 1;
                }
            } else {
                NewCutScene(0x25);
            }
        }
    }
    MAULF_FORCE(lbl_803EAEC4[0], 1)
    MAULF_FORCE(lbl_803EAEC8[0], 2)
    MAULF_FORCE(lbl_803EAECC[0], 4)
    MAULF_SPECIAL(lbl_803EAD48, 8)
    MAULF_SPECIAL(lbl_803EAD54, 0x10)
    MAULF_SPECIAL(lbl_803EAD60, 0x20)
}

#undef NuSpecialExistsFn

#undef NuSpecialGetName

#undef PlaySfxAt

#undef FindPlayer

#undef MAULF_FORCE

#undef MAULF_SPECIAL

void MaulDAlwaysUpdate(void)
{
  struct nuvec_s sp8;
  s32 *new_var;
  s16 temp_r0;
  s32 var_r9;
  s8 *temp_r9;
  struct nugspline_s *temp_r31;
  struct nuvec_s *var_r30;
  void *temp_r3;
  var_r30 = (void *) 0;
  temp_r31 = lbl_80409410->unk1974;
  if (temp_r31 != ((void *) 0))
  {
    if (AveragePlayerPos(&sp8, (void *) 0) != 0)
    {
      var_r30 = &sp8;
    }
    if (var_r30 != ((void *) 0))
    {
      temp_r9 = temp_r31->pts;
      temp_r0 = temp_r31->ptsize;
      if (InsideLineXZ(*((f32 *) (&sp8)), sp8.z, *((f32 *) (((s8 *) temp_r9) + 0)), *((f32 *) (((s8 *) temp_r9) + 8)), *((f32 *) (((s8 *) (&temp_r9[temp_r0])) + 0)), *((f32 *) (((s8 *) (&temp_r9[temp_r0])) + 8))) != 0)
      {
        lbl_804093B8 = 0x2E;
      }
      else
      {
        lbl_804093B8 = 0x30;
      }
    }
  }
  new_var = lbl_803EB120;
  if (((NuSpecialExists(new_var) == 0) || ((temp_r3 = NuSpecialGetInstAnim((s32) lbl_803EB120), (temp_r3 == ((void *) 0)) != 0))) || ((var_r9 = 1, (((s32) (*((s32 *) (((s8 *) temp_r3) + 0x50)))) < 0) == 0)))
  {
    var_r9 = 0;
  }
  if ((var_r9 != 0) && (((s32) lbl_8040A67E) == 0))
  {
    lbl_8040A67E = 1;
    fn_8006DCD4(lbl_801A2194, lbl_8040B158);
  }
}

void MaulEInit(void)
{
  int new_var2;
  s32 var_ctr;
  long new_var;
  s8 *var_r9;
  new_var2 = 1;
  var_ctr = 4;
  var_r9 = &lbl_8040A683;
  do
  {
    *var_r9 = new_var2;
    var_r9 -= new_var2;
    var_ctr -= new_var2;
  }
  while (var_ctr != 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0)) = FindForceObject(lbl_80409410, lbl_801A21A8, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 4)) = FindForceObject(lbl_80409410, lbl_801A21B4, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 8)) = FindForceObject(lbl_80409410, lbl_801A21C0, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0xC)) = FindForceObject(lbl_80409410, lbl_801A21CC, 0);
  new_var = 0;
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x10)) = FindForceObject(lbl_80409410, lbl_801A21D8, new_var);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x14)) = FindForceObject(lbl_80409410, lbl_801A21E4, new_var);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x18)) = FindForceObject(lbl_80409410, lbl_801A21F0, new_var);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x1C)) = FindForceObject(lbl_80409410, lbl_801A21FC, new_var);
}

void MaulEUpdate(void) {
    s32 i;
    s32 p;
    s32 *q;
    s32 n;

    n = 4;
    i = 0;
    q = lbl_803EAEC4;
    do {
        if ((*(u16 *)(q[0] + 0x20) & 1) && (*(u16 *)(q[1] + 0x20) & 1) && lbl_8040A680[i] == 1) {
            lbl_8040A680[i] = 0;
        }
        q += 2;
        i++;
    } while (--n != 0);
    i = 0;
    p = (s32)lbl_803EAEC4;
    do {
        if (lbl_8040A680[i] != 0) {
            fn_8006DCD4(lbl_801A2208, NuSpecialGetDrawMtx((s32 *)(*(s32 *)p + 4)) + 0x30);
        }
        do { p += 8; } while (0);
        i++;
    } while (p <= (s32)(lbl_803EAEC4 + 7));
}

extern f32 lbl_80409248;
extern f32 lbl_8040924C;
extern f32 lbl_80409250;
extern s32 lbl_804098D8;
extern u8 lbl_8040B1A1[];

void BuildRippleMtx(struct numtx_s *, void *, struct nuvec_s *, s32, s32);
void fn_80141158(s32, struct numtx_s *, s32 *, s32 *, u16, f32, f32, f32, s32, void *, f32);

struct be9b0_entry_s {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u8 pad14[0x28 - 0x14];
    s32 unk28;
};

s32 AddRainDropRipples(void) {
    struct numtx_s mtx;
    struct nuvec_s pos;
    struct nuvec_s base;
    struct nuvec_s dir;
    s32 id0;
    s32 id1;
    f32 y;
    f32 half;

    half = -lbl_80409248 * 0.5f;
    pos.x = ((f32)(s32)qrand() * (lbl_80409248 / 65535.0f)) + half;
    pos.y = ((f32)(s32)qrand() * (lbl_80409248 / 65535.0f)) + half;
    pos.z = ((f32)(s32)qrand() * (lbl_80409248 / 65535.0f)) + half;
    NuVecRotateY(&pos, &pos, MenuHeader[0x160 / 4]);
    if (lbl_8040AFAC != 0) {
        base = *(struct nuvec_s *)&MenuHeader[0x70 / 4];
        dir = *(struct nuvec_s *)&MenuHeader[0x60 / 4];
        NuVecScale(&dir, &dir, lbl_80409250);
        base.x += dir.x;
        base.y += dir.y;
        base.z += dir.z;
    } else {
        AveragePlayerPos(&base, NULL);
        pos.y += base.y;
    }
    pos.x += base.x;
    pos.z += base.z;
    y = fn_8005A470(&pos, -1, 0.0f, 5.0f);
    if (y != 2000000.0f) {
        u32 mat = (u32)(fn_8005A5B0() - 0x18);
        if (mat <= 1U) {
            fn_8005A5E0();
            if (lbl_8040AE64 == 2000000.0f) {
                s32 idx;
                pos.y = y + lbl_8040924C;
                BuildRippleMtx(&mtx, &lbl_80348074, &pos, 0, 0);
                idx = lbl_8040B1A1[0];
                id0 = ((struct be9b0_entry_s *)(*(u8 **)((s8 *)lbl_80409410 + 0x758)))[idx].unk0;
                id1 = ((struct be9b0_entry_s *)(*(u8 **)((s8 *)lbl_80409410 + 0x758)))[idx].unk4;
                fn_80141158(lbl_804098D8, &mtx, &id0, &id1, 0xF,
                            ((struct be9b0_entry_s *)(*(u8 **)((s8 *)lbl_80409410 + 0x758)))[idx].unkC,
                            ((struct be9b0_entry_s *)(*(u8 **)((s8 *)lbl_80409410 + 0x758)))[idx].unk10,
                            ((struct be9b0_entry_s *)(*(u8 **)((s8 *)lbl_80409410 + 0x758)))[idx].unk8,
                            ((struct be9b0_entry_s *)(*(u8 **)((s8 *)lbl_80409410 + 0x758)))[idx].unk28,
                            &lbl_801D5964, 0.0f);
            }
        }
    }
}

static const u32 unk_801A2248[2] __attribute__((section(".rodata"))) = { 0x3DCCCCCD, 0 };

void KaminoAUpdate(void)
{
    struct nuvec_s sp8;
    struct nuvec_s sp18;
    s32 i;

    AddRainDropRipples();
    if (lbl_803EAEC4[0] != 0 && lbl_802DA1E8[0] != 0) {
        for (i = 0; i < 10; i++) {
            if (lbl_8040A684 < lbl_801D648C[i].time && *(f32 *)((s8 *)lbl_802DA1E8[0] + 0x4C) >= lbl_801D648C[i].time) {
                s32 r;
                lbl_8040A684 = lbl_801D648C[i].time;
                sp8 = *(struct nuvec_s *)NuSpecialGetDrawPos(lbl_803EAEC4[0] + 4);
                sp8.y = lbl_801A2248[0];
                sp18.x = (f32)(s32)qrand() * (1.0f / 65535.0f) * 2.0f - 1.0f;
                sp18.y = (f32)(s32)qrand() * (1.0f / 65535.0f) * 2.0f + lbl_801A2260[0];
                sp18.z = (f32)(s32)qrand() * (1.0f / 65535.0f) * 2.0f - 1.0f;
                r = ReleaseHearts();
                fn_8013CBAC(lbl_801D648C[i].id, r, &sp8, &sp18, -1, lbl_801A2264[0], 1.0f, 0, 1, lbl_801A2268[0]);
            }
        }
    }
}

static const u32 unk_801A2260[1] __attribute__((section(".rodata"))) = { 0x40400000 };

/* Retail .rodata 0x801A2264..0x801A226C (stripped/unmatched pool). */
static const u32 unk_801A2264[2] __attribute__((section(".rodata"))) = { 0x40A00000, 0x49F42400 };

extern NUHSPECIAL jangofield asm("lbl_802DA6CC");
extern NUVEC *last asm("lbl_8040A688");
extern NUHSPECIAL LevFadeHSpecial[8] asm("lbl_802DA1F8");
extern AIAREA_s *AISysFindArea_(aisys_s *system, char *name) asm("AISysFindArea");
extern KAMINO_DISCO kaminodisco asm("lbl_802DA3A0");
extern int NuSpecialExists_(NUHSPECIAL *handle) asm("NuSpecialExists");

void KaminoCInit(void) {
    char name[32];

    memset(&kaminodisco, 0, sizeof(kaminodisco));
    for (kaminodisco.count = 0; kaminodisco.count < 16; kaminodisco.count++) {
        if (kaminodisco.count < 9) {
            sprintf(name, "dot_off_0%d", kaminodisco.count + 1);
        } else {
            sprintf(name, "dot_off_%d", kaminodisco.count + 1);
        }
        NuSpecialFind_(WORLD->scene, &kaminodisco.dot_off[kaminodisco.count], name, 1);
        if (kaminodisco.count < 9) {
            sprintf(name, "dot_flash_0%d", kaminodisco.count + 1);
        } else {
            sprintf(name, "dot_flash_%d", kaminodisco.count + 1);
        }
        NuSpecialFind_(WORLD->scene, &kaminodisco.dot_flash[kaminodisco.count], name, 1);
        if (kaminodisco.count < 9) {
            sprintf(name, "dot_select_0%d", kaminodisco.count + 1);
        } else {
            sprintf(name, "dot_select_%d", kaminodisco.count + 1);
        }
        NuSpecialFind_(WORLD->scene, &kaminodisco.dot_select[kaminodisco.count], name, 1);
        if (kaminodisco.count < 9) {
            sprintf(name, "dot_on_0%d", kaminodisco.count + 1);
        } else {
            sprintf(name, "dot_on_%d", kaminodisco.count + 1);
        }
        NuSpecialFind_(WORLD->scene, &kaminodisco.dot_on[kaminodisco.count], name, 1);
        if (!NuSpecialExists_(&kaminodisco.dot_off[kaminodisco.count])
            || !NuSpecialExists_(&kaminodisco.dot_flash[kaminodisco.count])
            || !NuSpecialExists_(&kaminodisco.dot_select[kaminodisco.count]) || !NuSpecialExists_(&kaminodisco.dot_on[kaminodisco.count])) {
            break;
        }
    }
    kaminodisco.area = AISysFindArea_(WORLD->aisys, "DISCO");
    NuSpecialFind_(WORLD->scene, &LevFadeHSpecial[0], "fade_window", 1);
    LevForce[0] = FindForceObject_(WORLD, "turret01", 0);
    LevForce[1] = FindForceObject_(WORLD, "turret02", 0);
    sfxlockbits = 0;
    last = 0;
    NuSpecialFind_(WORLD->scene, &jangofield, "jangofield02", 1);
}

/* Retail .rodata 0x801A2318..0x801A2354 (stripped/unmatched pool). */
static const u32 unk_801A2318[15] = {
    0x4E657874, 0x44697363, 0x6F54696C, 0x65000000, 0x44697363, 0x6F436F6D, 0x706C6574, 0x65000000,
    0x64697363, 0x6F5F6F66, 0x66000000, 0x64697363, 0x6F5F6F6E, 0, 0,
};

void KaminoCReset(void) {
    s32 i;
    u8 *p;

    p = lbl_802DA3A0.unk30C;
    memset(p, 0, 0x10);
    lbl_802DA3A0.unk31D = 0;
    lbl_802DA3A0.unk320 = lbl_801A2350[0];
    lbl_802DA3A0.unk31F = lbl_802DA3A0.unk31E = -1;
    for (i = 0; i < lbl_802DA3A0.count; i++) {
        NuSpecialSetVisibility(lbl_802DA3A0.specialA[i], 1);
        NuSpecialSetVisibility(lbl_802DA3A0.specialB[i], 0);
        NuSpecialSetVisibility(lbl_802DA3A0.specialC[i], 0);
    }
    lbl_802DA3A0.msg324 = SetAIMessage(lbl_80408F58, lbl_801A2318, 0, lbl_801A2350[0]);
    lbl_802DA3A0.msg328 = SetAIMessage(lbl_80408F58, lbl_801A2328, 0, lbl_801A2350[0]);
    lbl_802DA3A0.obstacle304 = FindObstacle((s32)lbl_80409410, lbl_801A2338);
    lbl_802DA3A0.obstacle308 = FindObstacle((s32)lbl_80409410, lbl_801A2344);
    if (lbl_802DA3A0.obstacle304 != 0) {
        SetObstacleChainPhase(lbl_80409410, *(s8 *)(lbl_802DA3A0.obstacle304 + 0x71), *(s8 *)(lbl_802DA3A0.obstacle304 + 0x72), 0);
        fn_80107A6C(lbl_802DA3A0.obstacle304, 0);
    }
}

void KaminoDInit(void) {
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0))) = FindForceObject(lbl_80409410, lbl_801A23CC, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (4))) = FindForceObject(lbl_80409410, lbl_801A23E0, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (8))) = FindForceObject(lbl_80409410, lbl_801A23F4, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0xC))) = FindForceObject(lbl_80409410, lbl_801A2408, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x10))) = FindForceObject(lbl_80409410, lbl_801A241C, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x14))) = FindForceObject(lbl_80409410, lbl_801A2430, 0);
    lbl_8040B15C = 0;
    lbl_8040B160 = AISysFindArea(((s32 *)lbl_80409410)[0xBA], lbl_801A2444);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x18))) = FindForceObject(lbl_80409410, lbl_801A244C, 0);
    lbl_803EAE44[0] = FindObstacle(lbl_80409410, lbl_801A2460);
}

extern void *fn_80013350(void *);
extern f32 lbl_80409254;
extern f32 lbl_80409258;
extern s32 lbl_8040A688;

struct kaminoc_flags_s {
    u8 f0;
    u8 f1;
    u8 f2;
};

struct kaminoc_arr_s {
    s32 unk0;
    s32 specialA[16][3];
    s32 specialB[32][3];
    s32 specialC[16][3];
    s32 obstacle304;
    s32 obstacle308;
    u8 unk30C[0x10];
    s8 count;
    u8 unk31D;
    s8 active[2];
    f32 unk320;
    s32 msg324;
    s32 msg328;
};

#define KC (*(struct kaminoc_arr_s *)&lbl_802DA3A0)

static inline s32 KaminoCPickTile(s32 state, s32 exclude) {
    s32 candidates[16];
    s32 i;
    s32 count = 0;

    for (i = 0; i < KC.count; i++) {
        if (i != exclude && KC.unk30C[i] == state) {
            candidates[count] = i;
            count++;
        }
    }
    if (count != 0) {
        i = NuRand(0) % count;
        return candidates[i];
    }
    return -1;
}

#define KAMINO_IN_AREA(p) \
    ((p) != NULL && ((_area = KC.unk0), (_bit = 1ULL << *(u8 *)((u8 *)(p) + 0x291)), (*(u64 *)((u8 *)_area + 0x30) & _bit) != 0))

void KaminoCUpdate(void) {
    s32 on[2];
    s32 i;
    s32 _area;
    u64 _bit;

    SetAIMessage(lbl_80408F58, lbl_801A2318, KC.msg324, 0.0f);
    SetAIMessage(lbl_80408F58, lbl_801A2328, KC.msg328, 0.0f);

    switch ((s8)KC.unk31D) {
    case 0:
        if (KAMINO_IN_AREA(lbl_80409004) || KAMINO_IN_AREA(lbl_80409008)) {
            KC.unk31D = 1;
            KC.unk320 = 0.0f;
            KC.active[0] = KaminoCPickTile(0, -1);
            KC.active[1] = KaminoCPickTile(0, KC.active[0]);
            if (KC.active[0] != -1 && KC.active[1] != -1) {
                for (i = 0; i < 2; i++) {
                    KC.unk30C[KC.active[i]] = 1;
                }
            }
        }
        break;
    case 1: {
        s32 p1Tile = -1;
        for (i = 0; i < 2; i++) {
            s8 prev;
            struct nuvec_s *pos;
            s32 j;

            on[i] = 0;
            prev = KC.unk30C[KC.active[i]];
            KC.unk30C[KC.active[i]] = 1;
            pos = (struct nuvec_s *)fn_80013350(KC.specialB[KC.active[i]]);
            for (j = 0; j < 8; j++) {
                u8 *p = (u8 *)gPlayer1Pointer[j];
                if (p != NULL && (*(u32 *)(p + 0x20C) & 0x80080000) == 0x80080000 && *(u8 *)(p + 0x285) != 0) {
                    f32 dx = pos->x - *(f32 *)(p + 0x6C);
                    f32 dy = pos->y - *(f32 *)(p + 0x70);
                    f32 dz = pos->z - *(f32 *)(p + 0x74);
                    if (dx * dx + dy * dy + dz * dz < lbl_80409254 * lbl_80409254) {
                        on[i] = 1;
                        KC.unk30C[KC.active[i]] = 2;
                        if (p == (u8 *)lbl_80409004) {
                            p1Tile = KC.active[i];
                        }
                        break;
                    }
                }
            }
            if (prev != (s8)KC.unk30C[KC.active[i]]
                && (s8)KC.unk30C[KC.active[i]] == 2) {
                lbl_8040A688 = NuSpecialGetDrawMtx(KC.specialC[KC.active[i]]) + 0x30;
                fn_8006DCD4((s32 *)"Kam_DiscoFloorPanelOn", lbl_8040A688);
            }
        }
        if (on[0] != 0 && on[1] != 0) {
            KC.unk320 = 0.0f;
            for (i = 0; i < 2; i++) {
                KC.unk30C[KC.active[i]] = 3;
            }
            KC.active[0] = KaminoCPickTile(0, -1);
            KC.active[1] = KaminoCPickTile(0, KC.active[0]);
            if (KC.active[0] == -1 || KC.active[1] == -1) {
                KC.unk31D = 2;
                for (i = 0; i < KC.count; i++) {
                    KC.unk30C[i] = 0;
                }
                if (KC.obstacle308 != 0) {
                    SetObstacleChainPhase(lbl_80409410, *(s8 *)(KC.obstacle308 + 0x71), *(s8 *)(KC.obstacle308 + 0x72), 0);
                    fn_80107A6C(KC.obstacle308, 0);
                    if (lbl_8040A688 != 0) {
                        fn_8006DCD4((s32 *)"Kam_DiscoFloorPanelDone", lbl_8040A688);
                    }
                }
                if (lbl_803EAF84[0xA] == 0) {
                    lbl_803EAF84[0xA] = 1;
                    NewPickupDebris(0xA);
                }
            } else {
                for (i = 0; i < 2; i++) {
                    KC.unk30C[KC.active[i]] = 1;
                }
            }
        } else {
            KC.unk320 += lbl_80408E9C;
            if (KC.unk320 > lbl_80409258) {
                KC.unk320 = 0.0f;
                for (i = 0; i < 2; i++) {
                    s32 tile = KaminoCPickTile(3, -1);
                    if (tile != -1) {
                        KC.unk30C[tile] = 0;
                    }
                }
            }
            if (lbl_80409008 == NULL) {
                s32 ai;
                if (lbl_80409004 == (void *)gPlayer1Pointer[0]) {
                    ai = gPlayer1Pointer[1];
                } else {
                    ai = gPlayer1Pointer[0];
                }
                if (ai != 0) {
                    if (p1Tile == KC.active[0]) {
                        SetAIMessage(lbl_80408F58, lbl_801A2318, KC.msg324, (f32)(KC.active[1] + 1));
                    } else if (p1Tile == KC.active[1]) {
                        SetAIMessage(lbl_80408F58, lbl_801A2318, KC.msg324, (f32)(KC.active[0] + 1));
                    }
                }
            }
        }
        break;
    }
    case 2:
        SetAIMessage(lbl_80408F58, lbl_801A2328, KC.msg328, 1.0f);
        if (!KAMINO_IN_AREA(lbl_80409004) && !KAMINO_IN_AREA(lbl_80409008)) {
            KaminoCReset();
            return;
        }
        break;
    }

    for (i = 0; i < KC.count; i++) {
        NuSpecialSetVisibility(KC.specialA[i], 0);
        NuSpecialSetVisibility(KC.specialB[i], 0);
        NuSpecialSetVisibility(KC.specialB[i + 16], 0);
        NuSpecialSetVisibility(KC.specialC[i], 0);
        switch ((s8)KC.unk30C[i]) {
        case 0:
            NuSpecialSetVisibility(KC.specialA[i], 1);
            break;
        case 1:
            NuSpecialSetVisibility(KC.specialB[i], 1);
            break;
        case 2:
            NuSpecialSetVisibility(KC.specialB[i + 16], 1);
            break;
        case 3:
            NuSpecialSetVisibility(KC.specialC[i], 1);
            break;
        }
    }

    ((struct kaminoc_flags_s *)lbl_8038E7A0)->f2 = (lbl_803EAEC4[0] != 0 && (*(u16 *)(lbl_803EAEC4[0] + 0x20) & 0x101) != 0);
    ((struct kaminoc_flags_s *)lbl_8038E7A0)->f1 = (lbl_803EAEC8[0] != 0 && (*(u16 *)(lbl_803EAEC8[0] + 0x20) & 0x101) != 0);
    if (lbl_803EAEC4[0] != 0 && (*(u16 *)(lbl_803EAEC4[0] + 0x20) & 0x100) && !(lbl_8040B154 & 1)) {
        lbl_8040B154 |= 1;
        fn_8006DCD4((s32 *)"Kam_ForceFieldOff", NuSpecialGetDrawMtx((s32 *)lbl_802DA6CC) + 0x30);
    }
    if (NuSpecialExists((s32 *)lbl_802DA6CC) != 0
        && ((lbl_803EAEC4[0] != 0 && !(*(u16 *)(lbl_803EAEC4[0] + 0x20) & 0x100))
            || (lbl_803EAEC4[1] != 0 && !(*(u16 *)(lbl_803EAEC4[1] + 0x20) & 0x100)))) {
        fn_8006DCD4((s32 *)"Kam_ForceFieldLp", NuSpecialGetDrawMtx((s32 *)lbl_802DA6CC) + 0x30);
    }
    if (((struct kaminoc_flags_s *)lbl_8038E7A0)->f1 != 0) {
        fn_8006DCD4((s32 *)"Kam_SparkLp", NuSpecialGetDrawMtx((s32 *)(lbl_803EAEC4[0] + 4)) + 0x30);
    }
    if (((struct kaminoc_flags_s *)lbl_8038E7A0)->f2 != 0) {
        fn_8006DCD4((s32 *)"Kam_SparkLp", NuSpecialGetDrawMtx((s32 *)(lbl_803EAEC8[0] + 4)) + 0x30);
    }
}

/* Retail .rodata 0x801A23CC..0x801A246C (stripped/unmatched pool). */
static const u32 unk_801A23CC[40] = {
    0x6C696768, 0x746C6576, 0x65725F6F, 0x66665F30, 0x31000000, 0x6C696768, 0x746C6576, 0x65725F6F,
    0x66665F30, 0x32000000, 0x6C696768, 0x746C6576, 0x65725F6F, 0x66665F30, 0x33000000, 0x6C696768,
    0x746C6576, 0x65725F6F, 0x66665F30, 0x34000000, 0x6C696768, 0x746C6576, 0x65725F6F, 0x66665F30,
    0x35000000, 0x6C696768, 0x746C6576, 0x65725F6F, 0x66665F30, 0x36000000, 0x496E506F, 0x64730000,
    0x73776974, 0x63685F6C, 0x65766572, 0x5F303162, 0, 0x636C6F73, 0x655F7665, 0x6E747300,
};

#undef KC
#undef KAMINO_IN_AREA

extern unsigned char object_switches[] asm("lbl_8038E7A0");
extern OBSTACLE_s *LevObst[32] asm("lbl_803EAE44");
extern void LockDoor(char *name, OBSTACLE_s *obstacle);
extern void CloseDoorObstacle_(char *name, OBSTACLE_s *obstacle) asm("CloseDoorObstacle");
extern void OpenDoorObstacle_(char *name, OBSTACLE_s *obstacle, float time, int show, int stay) asm("OpenDoorObstacle");
extern void UnLockDoor(char *name, OBSTACLE_s *obstacle);
extern int kamino_d_block_teleports asm("lbl_8040B15C");
extern GameObject_s *Player[MAX_PLAYERS] asm("gPlayer1Pointer");
extern AIAREA_s *kamino_d_in_pods_area asm("lbl_8040B160");

void KaminoDUpdate(void) {
    if (!LevPickupFlag[15] && FinishForce(0, 0, 6, 0.0f)) {
        LevPickupFlag[15] = 1;
        NewPickupDebris_(15);
    }
    if (kamino_d_in_pods_area) {
        if (kamino_d_in_pods_area->inside || Player[0] && Player[0]->packet->context == CONTEXT_TELEPORT
            || Player[1] && Player[1]->packet->context == CONTEXT_TELEPORT) {
            kamino_d_block_teleports = 1;
        } else {
            kamino_d_block_teleports = 0;
        }
    } else {
        kamino_d_block_teleports = 0;
    }
    if (LevObst[0]) {
        if (kamino_d_block_teleports) {
            if (LevObst[0]->flags & (OBST_LOCKED | OBST_CLOSED)) {
                UnLockDoor(0, LevObst[0]);
                OpenDoorObstacle_(0, LevObst[0], 0.0f, 1, 1);
            }
        } else if (LevObst[0]->flags & OBST_OPEN) {
            CloseDoorObstacle_(0, LevObst[0]);
            LockDoor(0, LevObst[0]);
        }
    }
    object_switches[10] = LevForce[6] && LevForce[6]->flags & (FORCEOBJ_DONE | FORCEOBJ_FINISHED);
}

/* Retail .rodata 0x801A2470..0x801A2480 (stripped/unmatched pool). */
static const u32 unk_801A2470[4] = { 0x656E6462, 0x6C6F636B, 0x5F623038, 0 };

void KaminoEReset(void)
{
    char buf[0x10];
    s32 i;

    {
        struct kaminoe_state_s *p = KAM;
        memset(p, 0, sizeof(*p));
    }
    KAM->area = AISysFindArea((void *)lbl_80409410->unk2E8, "landing_pad");
    if (NuSpecialFind(lbl_80409410->unk1C0, KAM->spec, "slave1", 1) != 0) {
        NuSpecialGetInstanceix(KAM->spec);
        KAM->s76 = fn_8005A5F8();
    }
    for (i = 0; i < 4; i++) {
        sprintf(buf, "turret%d", i + 1);
        KAM->turrets[i] = FindTurret(lbl_80409410->turrets, buf);
        if (KAM->turrets[i] == 0) {
            NuErrorProlog("ngc_obj/../levels.c", 0x1C2B)("KaminoEReset: cannot find turret %s", buf);
        }
        sprintf(buf, "R4_door_2%d", i);
        KAM->doors[i] = FindObstacle((s32)lbl_80409410, buf);
        if (KAM->doors[i] == 0) {
            NuErrorProlog("ngc_obj/../levels.c", 0x1C2E)("KaminoEReset: cannot find door %s", buf);
        }
    }
    KAM->msg[0] = SetAIMessage(lbl_80408F58, "JangoFight", 0, 0.0f);
    KAM->msg[1] = SetAIMessage(lbl_80408F58, "Slave1CanFire", 0, 0.0f);
    KAM->msg[2] = SetAIMessage(lbl_80408F58, "ResetTurrets", 0, 0.0f);
    KAM->chk[0] = CheckAIMessage(lbl_80408F58, lbl_801A20B4, 0);
    KAM->chk[1] = CheckAIMessage(lbl_80408F58, "MiniCutStarted", 0);
    for (i = 0; i < KAMLVL->ent_count; i++) {
        if (KAMLVL->ents[i].type == 0x2D) {
            KAM->ent = &KAMLVL->ents[i];
            break;
        }
    }
}

/* Retail .rodata 0x801A2548..0x801A2580 (stripped/unmatched pool). */
static const u32 unk_801A2548[14] = {
    0x4B616D5F, 0x536C6176, 0x6531456E, 0x674C7000, 0x736C6176, 0x65315F64, 0x65627269, 0x73000000,
    0x4B616D5F, 0x536C6176, 0x6531426C, 0x61737465, 0x72466972, 0x65000000,
};

s32 KaminoE_CheckPlatHit(void *arg0) {
#define t ((C03BCTbl *)lbl_802DA6D8)
    s8 **q;
    s32 i;
    s8 *p;

    if (*(s16 *)((s8 *)arg0 + 0xE0) == t->id) {
        for (i = 0; i < 4; i++) {
            p = t->a[i];
            if (p != NULL && t->b[i] != NULL) {
                if ((*(u16 *)(p + 0x6E) & 0xC0) == 0 && ((*(u16 *)(p + 0x6E) & 1) == 0 && t->sel == NULL)) {
                    t->sel = p;
                }
            }
        }
        return 1;
    }
    return 0;
#undef t
}

void KaminoE_ResetTurrets(void) {
    s32 i;
    C0438Tbl *t;

    t = (C0438Tbl *)lbl_802DA6D8;
    t->n = 0;
    for (i = 0; i < 4; i++) {
        *(u16 *)(t->a[i] + 0x6E) &= 0xFF3F;
        *(u16 *)(t->a[i] + 0x6E) |= 1;
        *(s8 *)(t->a[i] + 0x73) = 0xA;
        CloseDoorObstacle(0, t->b[i]);
        *(s32 *)(t->b[i] + 0x18) = 0x18;
    }
}

void KaminoEUpdate(void) {
#define tb ((C0EC0Tbl *)lbl_802DA6D8)
    f32 t;
    s8 *p;
    s32 ok;
    s32 i;
    s8 *a;
    s8 *b;

    if (lbl_804091F8 != 0) {
        KillBossCompleteLevel(7, 0, lbl_801A25B0[0]);
    } else {
        t = lbl_801A25B0[0];
        switch (lbl_8040B060[0]) {
        case 0:
            p = (s8 *)FindGameObject(7, 1, 1);
            if (p == NULL || !(*(s32 *)(p + 0xF24) & 2) || (*(u8 *)(p + 0x28F) == 0 && *(u8 *)(p + 0x1085) != 0)) {
                p = NULL;
            }
            if (p == NULL) {
                goto none;
            }
            if (t <= lbl_801A25B0[0]) {
                goto two;
            }
            lbl_8040B060[0] = 1;
            goto none;
        case 1:
            lbl_8040B0C8 += lbl_80408E9C;
            if (lbl_8040B0C8 >= t) {
                goto two;
            }
            goto none;
        two:
            lbl_8040B060[0] = 2;
            ok = 1;
            break;
        default:
        none:
            ok = 0;
            break;
        }
        if (ok) {
            lbl_80408F2C = 1;
            lbl_804093B0 = 0x3B;
            if (lbl_8040AF64 != -1) {
                lbl_8040AF94 = 1;
            }
        }
    }
    if (*(f32 *)(tb->p0 + 0x28) == lbl_801A25B0[0] && lbl_804091F8 == 0 && lbl_803EACF1[0] != 0) {
        *(f32 *)(tb->p0 + 0x28) = lbl_801A25B4[0];
    }
    Slave1Update();
    if (tb->c != NULL && (*(u16 *)(tb->c + 0x6E) & 0xC0) != 0) {
        tb->c = NULL;
    }
    for (i = 0; i < 4; i++) {
        a = tb->a[i];
        if (a != NULL) {
            b = tb->b[i];
            if (b != NULL) {
                if (!(*(u16 *)(a + 0x6E) & 0xC0) && (*(u16 *)(a + 0x6E) & 1) && (*(s32 *)(b + 0x18) & 0x1000)) {
                    *(u16 *)(a + 0x6E) &= ~1;
                }
            }
        }
    }
#undef tb
}

void KaminoEAlwaysUpdate(void)
{
  struct nuvec_s sp8;
  s16 temp_r0;
  s32 var_r29;
  s8 *temp_r9;
  s8 var_r11;
  s32 *new_var;
  struct nugspline_s *temp_r31;
  struct nuvec_s *var_r30;
  var_r29 = 0x3B;
  if (((s32) lbl_804091F8) != 0)
  {
    var_r29 = 0x3D;
  }
  var_r30 = (void *) 0;
  temp_r31 = lbl_80409410->unk1974;
  if (temp_r31 != ((void *) 0))
  {
    if (AveragePlayerPos(&sp8, (void *) 0) != 0)
    {
      var_r30 = &sp8;
    }
    if (var_r30 != ((void *) 0))
    {
      temp_r9 = temp_r31->pts;
      temp_r0 = temp_r31->ptsize;
      if (InsideLineXZ(*((f32 *) (&sp8)), sp8.z, *((f32 *) (((s8 *) temp_r9) + 0)), *((f32 *) (((s8 *) temp_r9) + 8)), *((f32 *) (((s8 *) (&temp_r9[temp_r0])) + 0)), *((f32 *) (((s8 *) (&temp_r9[temp_r0])) + 8))) != 0)
      {
        lbl_804093B8 = 0x3A;
      }
      else
      {
        lbl_804093B8 = var_r29;
      }
    }
  }
  AddRainDropRipples();
  new_var = lbl_8038E7A0;
  var_r11 = 0;
  if ((((s32) lbl_8040AFAC) != 0) || (((s32) lbl_803E0199[0]) == 0x1E))
  {
    var_r11 = 1;
  }
  *((s8 *) (((s8 *) new_var) + 1)) = var_r11;
}

void FactoryFInit(void) {
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB12C, lbl_801A25D4, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB138, lbl_801A25DC, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB144, lbl_801A25E4, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB150, lbl_801A25EC, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB15C, lbl_801A25F4, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB168, lbl_801A25FC, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB174, lbl_801A2604, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB180, lbl_801A260C, 1);
    lbl_8040A68C = 0;
}

void FactoryFAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s32 i;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x44;
            } else {
                lbl_804093B8 = 0x46;
            }
        }
    }
    if ((s8) (u8) lbl_8040A68C != -1) {
        fn_8006DCD4(lbl_801A2614, (s32) lbl_801D6524);
        lbl_8040A68C = 0;
        for (i = 0; i < 8; i++) {
            if ((NuSpecialExists(&lbl_803EB12C[i * 3]) != 0) && (NuSpecialGetVisibility(&lbl_803EB12C[i * 3]) == 0)) {
                lbl_8040A68C++;
            }
        }
        if ((s32) (u8) lbl_8040A68C == 6) {
            lbl_8040A68C = -1;
        }
    } else {
        fn_8006DCD4(lbl_801A2614, (s32) lbl_801D6530);
    }
}

s32 AddBolt(void *, struct nuvec_s *, struct numtx_s *, f32, f32, s32, f32, f32, s32);
void fn_8000E318(struct numtx_s *, s32);
void fn_8000E498(struct numtx_s *, s32);
void SeekVec(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *, f32);
void SetTurretTarget(struct nuvec_s *);
extern s32 lbl_801A2548[];
extern s32 lbl_801A2558[];
extern s32 lbl_801A2568[];
extern struct nuvec_s lbl_801D64E4[];
extern struct nuvec_s lbl_801D64F0[];
extern s32 lbl_804091D8;
extern f32 lbl_8040925C;
extern s32 lbl_80409260;
extern s32 lbl_80409264;
extern s32 lbl_80409268;
extern f32 lbl_8040926C;
extern f32 lbl_80409270;
extern f32 lbl_80409274;
extern s32 lbl_80409278;
extern f32 lbl_8040927C;
extern s32 lbl_80409280;
extern s32 lbl_80409284;
extern u16 lbl_8040928A;
extern s32 lbl_8040928C;
extern u16 lbl_8040928E;
extern s32 lbl_80409290;
extern u16 lbl_80409292;
extern f32 lbl_80409294;
extern f32 lbl_80409298;
extern f32 lbl_8040929C;
extern f32 lbl_804092A0;
extern f32 lbl_804092A4;
extern f32 lbl_804092A8;
extern f32 lbl_804092AC;
extern f32 lbl_804092B0;
extern f32 lbl_804092B4;
extern f32 lbl_804092B8;

struct c04c4_trig_s {
    u8 pad0[0x28];
    f32 unk28;
};

struct c04c4_bolt_s {
    u8 pad0[0xE6];
    s8 unkE6;
    u8 padE7[0x110 - 0xE7];
};

struct c04c4_state_s {
    struct c04c4_trig_s *trig0; /* 0x00 */
    struct c04c4_trig_s *trig1; /* 0x04 */
    struct c04c4_trig_s *trig2; /* 0x08 */
    void *unk0C;                /* 0x0C */
    struct c04c4_trig_s *trig10;/* 0x10 */
    void *unk14;                /* 0x14 */
    void *unk18;                /* 0x18 */
    struct nuhspecial_s spec1C; /* 0x1C (lbl_802DA6F4) */
    u8 pad28[0x10];             /* 0x28 */
    u8 *unk38;                  /* 0x38 */
    u8 pad3C[0x10];             /* 0x3C */
    struct nuvec_s pos;         /* 0x4C (lbl_802DA724) */
    s32 rotX;                   /* 0x58 */
    s32 rotY;                   /* 0x5C */
    s32 unk60;                  /* 0x60 */
    s32 angX;                   /* 0x64 */
    s32 angY;                   /* 0x68 */
    f32 timer;                  /* 0x6C */
    f32 bobTimer;               /* 0x70 */
    s8 gunSide;                 /* 0x74 */
    s8 state;                   /* 0x75 */
};

#define C04C4_ST (*(struct c04c4_state_s *)lbl_802DA6D8)
#define C04C4_DEG_TO_ANG(d) ((s32)((d) * 182.04444885253906f))
#define C04C4_RAD_TO_ANG(r) ((s32)((r) * 10430.3779296875f))

void Slave1Update(void) {
    struct nuvec_s sp8;
    struct nuvec_s sp18;
    struct nuvec_s sp28;
    struct nuvec_s sp38;
    struct nuvec_s sp48;
    struct numtx_s sp58;
    struct numtx_s *mtx;
    f32 bestDist = 3.4028234663852886e38f;
    u8 *bestPlayer = NULL;
    s32 hasTarget;
    s32 aimY;
    s32 aimX;
    f32 f9;
    f32 dist;
    s32 i;

    if (C04C4_ST.trig2 != NULL && C04C4_ST.trig2->unk28 == 1.0f) {
        KaminoE_ResetTurrets();
        C04C4_ST.trig2->unk28 = 0.0f;
    }
    mtx = (struct numtx_s *)NuSpecialGetDrawMtx((s32 *)&C04C4_ST.spec1C);
    sp38.z = lbl_8040925C;
    sp38.x = 0.0f;
    sp38.y = 0.0f;
    NuVecRotateX(&sp38, &sp38, C04C4_ST.angX);
    NuVecRotateY(&sp38, &sp38, C04C4_ST.angY);
    NuVecAdd(&sp38, &sp38, &lbl_801D64E4[0]);
    C04C4_ST.bobTimer += lbl_80408E9C;
    f9 = (C04C4_ST.bobTimer * 360.0f) / lbl_804092B0;
    f9 = (NuSinApprox(C04C4_DEG_TO_ANG(f9)) + 1.0f) * 0.5f;
    sp38.y += lbl_804092A8 * f9;
    f9 = (C04C4_ST.bobTimer * 360.0f) / lbl_804092B4;
    f9 = (NuSinApprox(C04C4_DEG_TO_ANG(f9)) + 1.0f) * 0.5f;
    sp38.z += lbl_804092AC * f9;
    if (C04C4_ST.trig10 != NULL && C04C4_ST.trig10->unk28 > 0.0f) {
        NuSpecialSetVisibility((s32 *)&C04C4_ST.spec1C, 1);
    }
    if (C04C4_ST.state != 0) {
        fn_8006DCD4(lbl_801A2548, (s32)&C04C4_ST.pos);
    }
    switch (C04C4_ST.state) {
    case 0:
        if (C04C4_ST.trig0->unk28 > 0.0f) {
            s32 obs;
            C04C4_ST.timer = 0.0f;
            C04C4_ST.state = 1;
            obs = FindObstacle((s32)lbl_80409410, lbl_801A2558);
            if (obs != 0) {
                fn_80107A6C(obs, 0);
            }
        }
        C04C4_ST.pos = lbl_801D64E4[0];
        C04C4_ST.pos.y = lbl_8040927C;
        C04C4_ST.rotX = lbl_80409280;
        C04C4_ST.rotY = lbl_80409284;
        C04C4_ST.angX = lbl_80409260;
        C04C4_ST.angY = lbl_80409264;
        break;
    case 1:
        C04C4_ST.timer += lbl_80408E9C;
        if (C04C4_ST.timer < lbl_80409294) {
            f9 = C04C4_ST.timer / lbl_80409294;
            f9 = (f9 * 180.0f) - 90.0f;
            f9 = (NuSinApprox(C04C4_DEG_TO_ANG(f9)) + 1.0f) * 0.5f;
        } else {
            f9 = 1.0f;
            C04C4_ST.timer = 0.0f;
            C04C4_ST.state = 2;
        }
        C04C4_ST.pos.y = sp38.y * f9 + lbl_8040927C * (1.0f - f9);
        break;
    case 2:
        C04C4_ST.timer += lbl_80408E9C;
        if (C04C4_ST.timer < lbl_80409298) {
            C04C4_ST.rotX = SeekRot((u16)C04C4_ST.rotX, lbl_8040928A, C04C4_ST.timer);
        } else {
            C04C4_ST.rotX = SeekRot((u16)C04C4_ST.rotX, lbl_8040928A, lbl_80409298);
            C04C4_ST.timer = 0.0f;
            C04C4_ST.state = 3;
        }
        break;
    case 3:
        C04C4_ST.timer += lbl_80408E9C;
        if (C04C4_ST.timer < lbl_8040929C) {
            C04C4_ST.rotY = SeekRot((u16)C04C4_ST.rotY, lbl_8040928E, C04C4_ST.timer);
        } else {
            C04C4_ST.rotY = SeekRot((u16)C04C4_ST.rotY, lbl_8040928E, lbl_8040929C);
            C04C4_ST.timer = 0.0f;
            C04C4_ST.state = 4;
        }
        C04C4_ST.rotX = SeekRot((u16)C04C4_ST.rotX, lbl_8040928A, lbl_80409298);
        break;
    case 4:
        C04C4_ST.timer += lbl_80408E9C;
        if (C04C4_ST.timer < lbl_80409294) {
            f9 = C04C4_ST.timer / lbl_80409294;
            f9 = (f9 * 180.0f) - 90.0f;
            f9 = (NuSinApprox(C04C4_DEG_TO_ANG(f9)) + 1.0f) * 0.5f;
        } else {
            f9 = 1.0f;
            C04C4_ST.timer = 0.0f;
            C04C4_ST.state = 5;
        }
        C04C4_ST.pos.x = sp38.x * f9 + lbl_801D64E4[0].x * (1.0f - f9);
        C04C4_ST.pos.z = sp38.z * f9 + lbl_801D64E4[0].z * (1.0f - f9);
        C04C4_ST.rotX = SeekRot((u16)C04C4_ST.rotX, lbl_80409292, lbl_80409298);
        C04C4_ST.rotY = SeekRot((u16)C04C4_ST.rotY, lbl_8040928E, lbl_8040929C);
        break;
    case 5:
        hasTarget = 0;
        if (C04C4_ST.unk38 != NULL) {
            hasTarget = 1;
            sp48 = *(struct nuvec_s *)NuSpecialGetDrawPos((s32)(C04C4_ST.unk38 + 0x18));
            sp48.y += lbl_804092B8;
        } else if (C04C4_ST.trig1->unk28 == 1.0f) {
            for (i = 0; i < 8; i++) {
                u8 *pl = (u8 *)gPlayer1Pointer[i];
                if (pl != NULL && ((*(s32 *)(pl + 0x20C) & 0x80080000) == 0x80080000) && !(*(s32 *)(*(u8 **)(pl + 0x64) + 4) & 0x800000)) {
                    dist = fn_8000CD08((s32)(pl + 0x90), (s32)&mtx->_30, &sp8);
                    if (dist < bestDist) {
                        bestPlayer = (u8 *)gPlayer1Pointer[i];
                        bestDist = dist;
                    }
                }
            }
            if (bestPlayer != NULL) {
                hasTarget = 1;
                sp48.x = *(f32 *)(bestPlayer + 0x90);
                sp48.y = *(f32 *)(bestPlayer + 0x220) + 0.1f;
                sp48.z = *(f32 *)(bestPlayer + 0x98);
            }
        }
        C04C4_ST.angX = lbl_80409260;
        if (hasTarget != 0) {
            f9 = sp48.z - lbl_801D64E4[0].z;
            if (f9 > 2.5f) {
                f9 = 2.5f;
            } else if (f9 < -2.5f) {
                f9 = -2.5f;
            }
            f9 /= 2.5f;
            C04C4_ST.angY = lbl_80409264 + C04C4_DEG_TO_ANG(lbl_804092A0 * f9);
            sp28.x = 0.0f;
            sp28.y = -lbl_801D64F0[0].y;
            sp28.z = -lbl_801D64F0[0].z;
            NuVecMtxRotate(&sp28, &sp28, mtx);
            NuVecAdd(&sp28, &sp28, &sp48);
            NuVecSub(&sp8, &sp28, &C04C4_ST.pos);
            aimY = C04C4_RAD_TO_ANG(NuAtan2(sp8.x, sp8.z));
            dist = NuFsqrt(sp8.x * sp8.x + sp8.z * sp8.z);
            aimX = C04C4_RAD_TO_ANG(NuAtan2(-sp8.y, dist));
            C04C4_ST.timer += lbl_80408E9C;
            if (C04C4_ST.timer > lbl_80409274) {
                C04C4_ST.timer = 0.0f;
                for (i = 0; i < 2; i++) {
                    s32 boltIdx;
                    sp58 = *mtx;
                    NuVecMtxTransform(&sp18, &lbl_801D64F0[C04C4_ST.gunSide], mtx);
                    if (i == 0) {
                        dist = NuVecDist(&sp18, &sp48, NULL);
                    }
                    fn_8000E498(&sp58, C04C4_RAD_TO_ANG(NuAtan2(-lbl_801D64F0[C04C4_ST.gunSide].x, dist)));
                    lbl_804091D8 = 1;
                    boltIdx = AddBolt(NULL, &sp18, &sp58, lbl_8040926C, lbl_80409270, lbl_80409268, 0.0f, 0.0f, 0x78);
                    if (boltIdx != -1) {
                        ((struct c04c4_bolt_s *)lbl_803E8690)[boltIdx].unkE6 = 0x34;
                    }
                    C04C4_ST.gunSide = (C04C4_ST.gunSide == 0);
                    if (lbl_80409278 == 0) {
                        break;
                    }
                }
                fn_8006DCD4(lbl_801A2568, (s32)&sp18);
            }
        } else {
            aimY = lbl_8040928C;
            C04C4_ST.angY = lbl_80409264;
            aimX = lbl_80409290;
        }
        SeekVec(&C04C4_ST.pos, &C04C4_ST.pos, &sp38, lbl_804092A4);
        C04C4_ST.rotX = SeekRot((u16)C04C4_ST.rotX, (u16)aimX, lbl_804092A4);
        C04C4_ST.rotY = SeekRot((u16)C04C4_ST.rotY, (u16)aimY, lbl_804092A4);
        break;
    }
    fn_8000DC80(mtx, &C04C4_ST.pos);
    fn_8000E498(mtx, C04C4_ST.rotY);
    fn_8000E318(mtx, C04C4_ST.rotX);
    if (NuSpecialExists((s32 *)&C04C4_ST.spec1C) != 0) {
        SetTurretTarget((struct nuvec_s *)&mtx->_30);
    }
}

/* Retail .rodata 0x801A25B0..0x801A2718 (stripped/unmatched pool). */
static const u32 unk_801A25B0[90] = {
    0, 0x3F800000, 0x436F6E76, 0x65796F72, 0x53746F70, 0x70656400, 0x46616342, 0x5F42656C,
    0x744C7000, 0x6D617A65, 0x5F613100, 0x6D617A65, 0x5F623100, 0x6D617A65, 0x5F623200, 0x6D617A65,
    0x5F633100, 0x6D617A65, 0x5F633200, 0x6D617A65, 0x5F643100, 0x6D617A65, 0x5F643200, 0x6D617A65,
    0x5F653100, 0x4661635F, 0x4C617365, 0x72476174, 0x654C6F6F, 0x70000000, 0x70726973, 0x6F6E3100,
    0x70726973, 0x6F6E3200, 0x70726973, 0x6F6E3300, 0x70726973, 0x6F6E3400, 0x42E18A3D, 0x3F7D70A4,
    0xC12851EC, 0x41495F4F, 0x62695761, 0x6E000000, 0x4661635F, 0x4F626952, 0x65737472, 0x61696E74,
    0x4C6F6F70, 0, 0x40000000, 0, 0x42E1851F, 0x3F400000, 0xC1280000, 0x3F000000,
    0x47800000, 0x41F00000, 0x43360B61, 0x706F745F, 0x61000000, 0x706F745F, 0x62000000, 0x706F745F,
    0x61310000, 0x706F745F, 0x61320000, 0x706F745F, 0x61330000, 0x706F745F, 0x61340000, 0x4661635F,
    0x4275636B, 0x65744765, 0x61725544, 0, 0x4661635F, 0x4275636B, 0x65744172, 0x72697665,
    0x4C6F636B, 0, 0x4661635F, 0x4275636B, 0x65744C70, 0, 0x4661635F, 0x4275636B,
    0x65744F70, 0x656E7300,
};

s32 GetNamedGameObject(s32, s32 *, s32);
extern struct nuvec_s lbl_801A2648;
extern s32 lbl_801A2654[];
extern s32 lbl_801A2660[];
extern const f32 lbl_801A2678[];
extern const f32 lbl_801A267C[];
extern const f32 lbl_801A2680[];
extern const f32 lbl_801A2684[];
extern const f32 lbl_801A2688[];
extern const f32 lbl_801A268C[];
extern const f32 lbl_801A2690[];
extern const f32 lbl_801A2694[];
extern const f32 lbl_801A2698[];

DEFINE_INTRO_UPDATE(FactoryGIntroUpdate, lbl_801A267C)

void FactoryGUpdate(void) {
    struct nuvec_s pos = lbl_801A2648;
    s32 i;

    if (lbl_804091F8 != 0) {
        FinishForceCompleteLevel(0, 0, 4, lbl_801A2678[0]);
    } else if (FactoryGIntroUpdate(4, lbl_801A267C[0]) != 0) {
        NewCutScene(0x34);
    }
    if (lbl_8040B164 != 0 || (lbl_8040B164 = GetNamedGameObject(lbl_80409410->unk2E8, lbl_801A2654, 0)) != 0) {
        {
            s32 obj = lbl_8040B164;
            *(f32 *)((s8 *)obj + 0x6C) = lbl_801A2680[0];
            *(f32 *)((s8 *)obj + 0x70) = lbl_801A2684[0];
            *(f32 *)((s8 *)obj + 0x74) = lbl_801A2688[0];
        }
        *(s16 *)((s8 *)lbl_8040B164 + 0x27E) =
            (s16)((s32)(NuSinApprox((s32)(NuFmod(NuRndrHackWaterLevel[0], lbl_801A2678[0]) * lbl_801A268C[0] * lbl_801A2690[0])) * lbl_801A2694[0] * lbl_801A2698[0]) - 0x4000);
    }
    if (lbl_804092C4 != -1) {
        fn_8006DCD4(lbl_801A2660, (s32)&pos);
        lbl_804092C4 = 0;
        for (i = 0; i < 4; i++) {
            if ((*(u16 *)((s8 *)lbl_803EAEC4[i] + 0x20)) & 1) {
                lbl_804092C4++;
            }
        }
        if (lbl_804092C4 == 4) {
            lbl_804092C4 = -1;
        }
    }
}

extern s32 lbl_801A26CC[];
extern s32 lbl_801A26E0[];
extern s32 lbl_801A26F8[];
extern s32 lbl_801A2708[];
extern f32 lbl_804092C8;
extern f32 lbl_804092CC;
extern f32 lbl_804092D0;
extern f32 lbl_804092D4;
extern f32 lbl_804092D8;
extern f32 lbl_804092DC;
extern f32 lbl_804092E0;
/* Both status bytes (E4 and E6) are read back immediately after each store. */
extern volatile u8 lbl_804092E4;
extern u8 lbl_804092E5;
extern volatile u8 lbl_804092E6;
extern u8 lbl_804092E7;
extern f32 lbl_804092E8;
extern f32 lbl_804092EC;

#define SPECIAL(x) ((struct nuhspecial_s *)(x))
#define NuSpecialGetName ((struct nuinstanim_s *(*)(struct nuhspecial_s *))NuSpecialGetInstAnim)

static inline s32 anim_time_state(s32 *sp, f32 time)
{
    struct nuinstanim_s *ia;
    if (NuSpecialExists(sp) && (ia = NuSpecialGetName(SPECIAL(sp))) != NULL && ia->flags < 0) {
        return ia->ltime >= time ? 2 : 1;
    }
    return 0;
}

void FactoryDUpdate(void)
{
    struct nuinstanim_s *ia;
    struct nuhspecial_s *group;
    /* A second name for the handle: retail materializes its address again for this read. */
    extern struct nuhspecial_s door asm("lbl_802DA774");
    f32 end;
    s32 *sp;
    u8 active;

    if (!(lbl_8040B154 & 1) && NuSpecialExists(lbl_802DA750)) {
        if (anim_time_state(lbl_802DA750, 64.0f) == 2) {
            lbl_8040B154 |= 1;
            fn_8006DCD4(lbl_801A26CC, NuSpecialGetDrawMtx(lbl_802DA750) + 0x30);
        }
    }
    if ((lbl_8040B154 & 3) == 1 && NuSpecialGetName(SPECIAL(lbl_802DA750))->flags >= 0) {
        lbl_8040B154 |= 2;
        fn_8006DCD4(lbl_801A26E0, NuSpecialGetDrawMtx(lbl_802DA750) + 0x30);
    }
    if (NuSpecialExists(lbl_802DA75C) != 0) {
        ia = NuSpecialGetName(SPECIAL(lbl_802DA75C));
        if (ia->flags < 0) {
            if (ia->ltime < 2.0f) {
                lbl_8040B154 &= ~0x1FC;
            }
            sp = lbl_802DA75C;
            anim_time_state(sp, lbl_804092C8);
            if (ia->ltime >= lbl_804092C8 && !(lbl_8040B154 & 4)) {
                lbl_8040B154 |= 4;
                fn_8006DCD4(lbl_801A26CC, NuSpecialGetDrawMtx(sp) + 0x30);
            }
            if (!(lbl_8040B154 & 8)) {
                if (ia->ltime >= lbl_804092CC) {
                    lbl_8040B154 |= 8;
                    fn_8006DCD4(lbl_801A26E0, NuSpecialGetDrawMtx(lbl_802DA75C) + 0x30);
                }
            }
            if ((ia->ltime > lbl_804092D0 && ia->ltime <= lbl_804092D4) ||
                (ia->ltime >= 310.0f && ia->ltime < lbl_804092D8)) {
                fn_8006DCD4(lbl_801A26F8, NuSpecialGetDrawMtx(lbl_802DA75C) + 0x30);
            }
            if (ia->ltime >= lbl_804092D4 && !(lbl_8040B154 & 0x20)) {
                lbl_8040B154 |= 0x20;
                fn_8006DCD4(lbl_801A2708, NuSpecialGetDrawMtx(lbl_802DA75C) + 0x30);
            }
            if ((ia->ltime > lbl_804092D8) && !(lbl_8040B154 & 0x40)) {
                lbl_8040B154 |= 0x40;
                fn_8006DCD4(lbl_801A26E0, NuSpecialGetDrawMtx(lbl_802DA75C) + 0x30);
            }
            if (ia->ltime >= lbl_804092E0 && !(lbl_8040B154 & 0x80)) {
                lbl_8040B154 |= 0x80;
                fn_8006DCD4(lbl_801A26CC, NuSpecialGetDrawMtx(lbl_802DA75C) + 0x30);
            }
            if ((ia->ltime > lbl_804092DC) && !(lbl_8040B154 & 0x100)) {
                lbl_8040B154 |= 0x100;
                fn_8006DCD4(lbl_801A26E0, NuSpecialGetDrawMtx(lbl_802DA75C) + 0x30);
            }
        }
    }
    if (NuSpecialExists(lbl_802DA780) != 0) {
        ia = NuSpecialGetName(SPECIAL(lbl_802DA780));
        if (ia->flags < 0) {
            if (ia->ltime >= 1.0f && ia->ltime < 2.0f && (active = lbl_804092E5) == 0) {
                active++;
            } else {
                active = 0;
                lbl_804092E5 = 0;
            }
            lbl_804092E4 = active;
            if (lbl_804092E4 != 0 && lbl_804092E5 == 0) {
                lbl_804092E5 = 1;
                lbl_8040B154 &= ~0x200;
            }
            if (!(lbl_8040B154 & 0x200)) {
                lbl_8040B154 |= 0x200;
                fn_8006DCD4(lbl_801A26CC, NuSpecialGetDrawMtx(lbl_802DA780) + 0x30);
            }
        }
    }
    if (NuSpecialExists(lbl_802DA78C) != 0) {
        ia = NuSpecialGetName(SPECIAL(lbl_802DA78C));
        if (ia->flags < 0) {
            if (ia->ltime >= 127.0f && ia->ltime < 129.0f && (active = lbl_804092E7) == 0) {
                active++;
            } else {
                active = 0;
                lbl_804092E7 = 0;
            }
            lbl_804092E6 = active;
            if (lbl_804092E6 != 0 && lbl_804092E7 == 0) {
                lbl_804092E7 = 1;
                lbl_8040B154 &= ~0x400;
            }
            if (!(lbl_8040B154 & 0x400)) {
                lbl_8040B154 |= 0x400;
                fn_8006DCD4(lbl_801A26CC, NuSpecialGetDrawMtx(lbl_802DA78C) + 0x30);
            }
        }
    }
    if (NuSpecialExists(lbl_802DA768) != 0) {
        ia = NuSpecialGetName(SPECIAL(lbl_802DA768));
        /* Retail indexes the six adjacent handles from the first one here. */
        group = SPECIAL(lbl_802DA750);
        end = *group[2].scene->instanim_data[ia->anim_ix];
        if ((ia->ltime > (lbl_804092E8 + 42.0f)) && (ia->ltime < lbl_804092EC) && !(lbl_8040B154 & 0x800)) {
            lbl_8040B154 |= 0x800;
            fn_8006DCD4(lbl_801A26CC, NuSpecialGetDrawMtx((s32 *)&group[3]) + 0x30);
        }
        if ((ia->ltime >= 1.0f && ia->ltime < lbl_804092E8) ||
            (ia->ltime >= lbl_804092EC && ia->ltime < end)) {
            lbl_8040B154 &= ~0x800;
            fn_8006DCD4(lbl_801A26F8, NuSpecialGetDrawMtx(lbl_802DA768) + 0x30);
        }
    }
    if (NuSpecialExists(lbl_802DA774) != 0) {
        ia = NuSpecialGetName(SPECIAL(lbl_802DA774));
        end = *door.scene->instanim_data[ia->anim_ix];
        if ((ia->ltime > (lbl_804092E8 + 42.0f)) && (ia->ltime < lbl_804092EC) && !(lbl_8040B154 & 0x1000)) {
            lbl_8040B154 |= 0x1000;
            fn_8006DCD4(lbl_801A26CC, NuSpecialGetDrawMtx(lbl_802DA774) + 0x30);
        }
        if ((ia->ltime >= 1.0f && ia->ltime < lbl_804092E8) ||
            (ia->ltime >= lbl_804092EC && ia->ltime < end)) {
            lbl_8040B154 &= ~0x1000;
            fn_8006DCD4(lbl_801A26F8, NuSpecialGetDrawMtx(lbl_802DA774) + 0x30);
        }
    }
}

/* Retail .rodata 0x801A2734..0x801A2754 (stripped/unmatched pool). */
static const u32 unk_801A2734[8] = {
    0, 0x3F800000, 0x40A00000, 0x49F42400, 0x70686173, 0x655F6472, 0x6F696473, 0,
};

#undef NuSpecialGetName
#undef SPECIAL

s32 JediBInitLocator(struct nuvec_s *pos, s32 id, struct jedib_locator_s *loc, f32 range) {
    s8 *sys;
    struct jedib_blocker_s *b;
    s32 i;
    s32 n;
    f32 dx;
    f32 dz;
    f32 d2;
    f32 s;
    f32 r;
    f32 y;

    sys = *(s8 **)((s8 *)lbl_80409410 + 0x2E8);
    if (sys != NULL) {
        n = *(s32 *)(sys + 0x1370);
        b = *(struct jedib_blocker_s **)(sys + 0x1374);
        for (i = 0; i < n; i++, b++) {
            if (b->radius != lbl_801A2734[0]) {
                dx = pos->x - b->x;
                dz = pos->z - b->z;
                d2 = dx * dx + dz * dz;
                r = b->radius + lbl_801A2738[0];
                if (d2 < r * r) {
                    s = r / NuFsqrt(d2);
                    dx *= s;
                    dz *= s;
                    pos->x = dx + b->x;
                    pos->z = dz + b->z;
                    break;
                }
            }
        }
    }
    memset(loc, 0, sizeof(*loc));
    if (pos->x * pos->x + pos->z * pos->z < range * range) {
        y = fn_8005A470(pos, 0, lbl_801A2734[0], lbl_801A273C[0]);
        if (y != lbl_801A2740[0]) {
            pos->y = y;
        }
        AISysGetPathPos(*(void **)((s8 *)lbl_80409410 + 0x2E8), pos, &loc->info, 0, 0xFF);
        if (loc->info.onpath) {
            loc->pos = *pos;
            loc->id = id;
            return 1;
        }
    }
    return 0;
}

struct JediBEnt {
    u8 pad0[0x10];
    s32 unk10;
    s32 unk14;
    u8 pad18[0x44];
    u32 flags;
};

struct JediBResetState {
    struct JediBEnt ents[0x100];
    struct JediBEnt ents2[8];
    s16 count;
    s16 count2;
    u8 pad6304[0x63AC - 0x6304];
    s32 msg0;
    s32 msg1;
    s32 msg2;
    s32 msg3;
    s32 msg4;
    s32 msg5;
    u8 pad63C4[0x63D8 - 0x63C4];
    s32 unk63D8;
    u8 pad63DC[0x63E8 - 0x63DC];
    u32 flags;
};

struct JediBPillar {
    struct nuhspecial_s s0;
    struct nuhspecial_s s1;
    struct nuhspecial_s s2;
    struct nuhspecial_s s3;
};

struct JediBPillars {
    struct JediBPillar p[3];
    void *chars[3];
};

extern s32 lbl_801D6634[];
void ClearAICreatures(void);

static inline void JediBFindChar(s32 idx, u8 **players)
{
    s32 j;
    for (j = 0; j < 8; j++) {
        if (players[j] != NULL && *(s16 *)(players[j] + 0x1074) == lbl_801D6634[idx]) {
            ((struct JediBPillars *)lbl_802E0AA8)->chars[idx] = players[j];
            break;
        }
    }
}

extern JEDI_B jedi_b asm("lbl_802DA798");
extern float jedib_outer_r asm("lbl_80409300");
extern int JediBInitLocator_(NUVEC *position, int angle, AILOCATOR_s *to, float radius) asm("JediBInitLocator");
extern void NuVecAdd_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecAdd");
extern void NuVecRotateY_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateY");
extern NUANG NuAngAdd(NUANG a, NUANG b);
extern int jedib_min_baddies_per_goody asm("lbl_804092F8");
extern int jedib_max_baddies_per_goody asm("lbl_804092FC");
extern unsigned int NuRandIntSeeded(unsigned long *seed) asm("NuRandIntPtr");
extern float jedib_proximity asm("lbl_80409318");
extern float NewShadow(NUVEC *pos, float unused, float max_height, int mask) asm("fn_8005A470");
extern float jedib_inner asm("lbl_80409308");
extern float NuRandFloatSeeded(unsigned long *seed) asm("NuRandIntSeeded");
extern float jedib_offset asm("lbl_80409314");
extern float jedib_create_step asm("lbl_8040931C");
extern int jedib_seed asm("lbl_804092F0");

void JediBInit(void) {
    NUVEC offset;
    NUVEC at;
    AILOCATOR_s ground;
    JEDI_B_OBJ_s *object;
    JEDI_B_OBJ_s *other;
    float x;
    float z;
    float distance;
    float height;
    int angle;
    int count;
    int i;

    memset(&jedi_b, 0, sizeof(jedi_b));
    jedi_b.seed = jedib_seed;

    for (x = -jedib_outer_r; x <= jedib_outer_r; x += jedib_create_step) {
        for (z = -jedib_outer_r; z <= jedib_outer_r; z += jedib_create_step) {
            at.x = x + (jedib_offset - jedib_offset * 2.0f * NuRandFloatSeeded(&jedi_b.seed));
            at.y = 0.0f;
            at.z = z + (jedib_offset - jedib_offset * 2.0f * NuRandFloatSeeded(&jedi_b.seed));

            distance = at.x * at.x + at.z * at.z;
            if (distance < jedib_outer_r * jedib_outer_r && distance > jedib_inner * jedib_inner) {
                height = NewShadow(&at, 0.0f, 5.0f, 0);
                if (height != NO_GROUND) {
                    at.y = height;
                }
                angle = NuRandIntSeeded(&jedi_b.seed);
                if (JediBInitLocator_(&at, angle, &ground, jedib_outer_r) && jedi_b.object_count < 256) {
                    object = &jedi_b.objects[jedi_b.object_count++];
                    object->pos = at;
                    object->locator = ground;
                    object->follower = 0;
                    offset.x = 0.0f;
                    offset.y = 0.0f;
                    offset.z = jedib_proximity;
                    angle = NuRandIntSeeded(&jedi_b.seed);
                    NuVecRotateY_(&offset, &offset, NuRandIntSeeded(&jedi_b.seed));
                    count = jedib_min_baddies_per_goody + NuRandIntSeeded(&jedi_b.seed) % (unsigned
                    int)(jedib_max_baddies_per_goody
                        - jedib_min_baddies_per_goody);

                    for (i = 0; i < count && jedi_b.object_count < 256; i++) {
                        if (i) {
                            angle = NuAngAdd(angle, NU_TURN / count);
                        }
                        NuVecRotateY_(&at, &offset, angle);
                        NuVecAdd_(&at, &at, &object->pos);
                        if (JediBInitLocator_(&at, angle, &ground, jedib_outer_r)) {
                            other = &jedi_b.objects[jedi_b.object_count++];
                            other->follower = 1;
                            other->pos = at;
                            other->locator = ground;
                            other->yaw = angle;
                            other->partner = object;
                            object->partner = other;
                        }
                    }
                }
            }
        }
    }

    LevForce[0] = FindForceObject_(WORLD, "column_01", 0);
    LevForce[1] = FindForceObject_(WORLD, "column_02", 0);
    LevForce[2] = FindForceObject_(WORLD, "column_03", 0);
    LevForce[3] = FindForceObject_(WORLD, "column_04", 0);
}

void JediBReset(void)
{
#define st ((struct JediBResetState *)lbl_802DA798)
#define pil ((struct JediBPillars *)lbl_802E0AA8)
    char buf[0x20];
    s32 i;

    for (i = 0; i < st->count; i++) {
        struct JediBEnt *e = &st->ents[i];
        e->unk14 = 0;
        e->unk10 = -1;
        e->flags &= ~0x80000000;
        e->flags &= ~0x18000000;
    }
    for (i = 0; i < st->count2; i++) {
        struct JediBResetState *e = (struct JediBResetState *)((u8 *)st + i * sizeof(struct JediBEnt));
        e->ents2[0].unk14 = 0;
        e->ents2[0].flags &= ~0x80000000;
    }
    ClearAICreatures();
    {
        u8 **players = (u8 **)gPlayer1Pointer;
        for (i = 0; i < 3; i++) {
            sprintf(buf, "pillar%d_01a", i + 1);
            NuSpecialFind(lbl_80409410->unk1C0, (s32 *)&pil->p[i].s0, (s32 *)buf, 1);
            sprintf(buf, "pillar%d_01b", i + 1);
            NuSpecialFind(lbl_80409410->unk1C0, (s32 *)&pil->p[i].s1, (s32 *)buf, 1);
            sprintf(buf, "pillar%d_01c", i + 1);
            NuSpecialFind(lbl_80409410->unk1C0, (s32 *)&pil->p[i].s2, (s32 *)buf, 1);
            sprintf(buf, "pillar%d_01ba", i + 1);
            NuSpecialFind(lbl_80409410->unk1C0, (s32 *)&pil->p[i].s3, (s32 *)buf, 1);
            pil->chars[i] = NULL;
            if (lbl_804091F8 == 0) {
                JediBFindChar(i, players);
            }
        }
    }
    {
        s32 zero;
        st->msg0 = SetAIMessage(lbl_80408F58, "Phase", 0, 0.0f);
        zero = 0;
        st->msg1 = SetAIMessage(lbl_80408F58, "PhaseComplete", 0, 0.0f);
        st->msg2 = SetAIMessage(lbl_80408F58, "ObjectivesLeft", 0, 0.0f);
        st->msg3 = SetAIMessage(lbl_80408F58, "RestrainPadme", 0, 0.0f);
        st->msg4 = SetAIMessage(lbl_80408F58, "RestrainAnakin", 0, 0.0f);
        st->msg5 = SetAIMessage(lbl_80408F58, "RestrainObiWan", 0, 0.0f);
        st->unk63D8 = zero;
        st->flags &= ~0xC0000000;
    }
#undef st
#undef pil
}

void JediBKilledCallback(s32 arg0) {
#define p ((struct c267c_s *)lbl_802DA798)
    struct c267c_ent *e;
    s32 c;
    s32 i;
    s32 j;

    c = 0;
    if (arg0 == 0) {
        return;
    }
    for (i = 0; i < p->count2; i++) {
        if (p->ents2[i].unk14 == arg0) {
            p->ents2[i].unk14 = 0;
            for (i = 0; i < p->count2; i++) {
                if (p->ents2[i].unk14 != 0) {
                    c++;
                }
            }
            if (c == 0) {
                p->count2 = c;
            }
            return;
        }
    }
    for (i = 0; i < p->count; i++) {
        if (p->ents[i].unk14 == arg0) {
            for (j = 0; j < 6; j++) {
                if (p->ids[j] == p->ents[i].unk10 && p->done[j] == 0) {
                    p->done[j] = 1;
                    p->unk63DC = lbl_801A282C[0];
                    break;
                }
            }
            e = &p->ents[i];
            e->flags |= 0x80000000;
            p->ents[i].unk14 = 0;
            e->flags &= ~0x18000000;
            if (e == NULL) {
                return;
            }
            if ((e->flags >> 30) & 1) {
                if (lbl_804091F8 == 0) {
                    if ((s32) p->unk63E8 >= 0) {
                        e->unk10 = 0x6D;
                        p->unk63E8 |= 0x80000000;
                        goto done;
                    }
                    if (!(p->unk63E8 & 0x40000000)) {
                        e->unk10 = 0x6E;
                        p->unk63E8 |= 0x40000000;
                        goto done;
                    }
                }
                if (fn_8000C038() < lbl_801A2830[0]) {
                    e->unk10 = 0x41;
                } else {
                    e->unk10 = 0x43;
                }
            } else {
                e->unk10 = 0x75;
            }
done:
            e->unk58 = 0;
            e->flags &= ~0x38000000;
            return;
        }
    }
#undef p
}

/* Retail .rodata 0x801A282C..0x801A2840 (stripped/unmatched pool + pointer table at 0x801A2834). */
extern u8 lbl_801D6544[];
extern u8 lbl_801D6584[];
extern u8 lbl_801D65C4[];

static const struct {
    u32 head[2];
    const void *ptrs[3];
} unk_801A282C = {
    { 0, 0x3F000000 },
    { lbl_801D6544, lbl_801D6584, lbl_801D65C4 },
};

u8 *AddDynamicCreature(s32, void *, u32, char *, s32, s32, s32);

struct JediBPhaseEnt {
    s32 charId;
    char *aiName;
};

struct JediBPhaseTable {
    struct JediBPhaseEnt *p[3];
};
extern const struct JediBPhaseTable lbl_801A2834;

struct JediBLoc {
    u8 pad0[0x10];
    struct nuvec_s pos;
    s32 dir;
    u8 extra[0x1C];
};

struct JediBEntFull {
    u8 pad0[0x10];
    s32 unk10;
    u8 *unk14;
    u8 pad18[4];
    struct JediBLoc loc;
    s32 unk58;
    u32 b31 : 1;
    u32 b30 : 1;
    u32 b29 : 1;
    u32 b28 : 1;
    u32 b27 : 1;
    u32 rest : 27;
};

struct JediBMsg {
    u8 pad0[0x28];
    f32 val;
};

struct JediBStartState {
    struct JediBEntFull ents[0x100];
    struct JediBEntFull ents2[8];
    s16 count;
    s16 count2;
    s16 phase;
    s16 unk6306;
    f32 timer;
    u8 pad630C[0x63AC - 0x630C];
    struct JediBMsg *msg0;
    struct JediBMsg *msg1;
    struct JediBMsg *msg2;
    struct JediBMsg *msg3;
    struct JediBMsg *msg4;
    struct JediBMsg *msg5;
    s16 ids[6];
    u8 done[6];
    u8 pad63D6[2];
    s32 unk63D8;
    f32 unk63DC;
    u8 pad63E0[8];
    u32 flags;
};

void JediB_StartPhase(void)
{
#define st ((struct JediBStartState *)lbl_802DA798)
    struct JediBPhaseTable phases = lbl_801A2834;
    char buf[0x10];

    if (st->phase + 1 > 3 && st->timer < 3.0f) {
        st->timer += lbl_80408E9C;
        return;
    }

    st->phase++;
    if (st->phase == 6) {
        st->phase = 7;
    }

    switch (st->phase) {
    case 1:
    case 2:
    case 3:
    {
        struct JediBPhaseEnt *p = phases.p[st->phase - 1];
        while (p != NULL && p->charId != -1 && st->count2 <= 7) {
            struct JediBLoc *loc;
            sprintf(buf, "phase%d_%d", st->phase, st->count2 + 1);
            loc = (struct JediBLoc *)AIPathFindLocator(lbl_80409410->unk2E8, (s32 *)buf);
            if (loc != NULL) {
                st->ents2[st->count2].loc = *loc;
                st->ents2[st->count2].unk14 = AddDynamicCreature(p->charId, &loc->pos, (u32)loc->dir, p->aiName, (s32)loc->extra, 0, 1);
                if (st->ents2[st->count2].unk14 != NULL) {
                    st->ents2[st->count2].unk10 = p->charId;
                    *(struct JediBLoc **)(st->ents2[st->count2].unk14 + 0x39C) = loc;
                    *(u32 *)(st->ents2[st->count2].unk14 + 0xF24) |= 0x10;
                    *(void (**)(s32))(st->ents2[st->count2].unk14 + 0xEF4) = JediBKilledCallback;
                    st->count2++;
                }
            }
            p++;
        }
        break;
    }
    case 4:
    case 5:
    case 6:
    {
        s32 k;
        s32 i;
        memset(st->done, 0, 6);
        for (k = 0; k < st->count; k++) {
            st->ents[k].b28 = 0;
            st->ents[k].b27 = 0;
        }
        for (i = 0; i < 6; i++) {
            s32 type;
            k = NuRand(0) % st->count;
            switch (st->phase) {
            case 4:
                type = 0x40;
                break;
            case 5:
                if (i <= 2) {
                    type = 0x40;
                } else {
                    type = 0x3E;
                }
                break;
            case 6:
            default:
                if (i <= 2) {
                    type = 1;
                } else {
                    type = 0x3E;
                }
                break;
            }
            while (st->ents[k].b28 || !st->ents[k].b30 || st->ents[k].unk10 == type) {
                k++;
                if (k >= st->count) {
                    k = 0;
                }
            }
            if (st->ents[k].unk14 != NULL) {
                RemoveGameObject(st->ents[k].unk14);
                st->ents[k].unk14 = NULL;
                st->ents[k].b31 = 0;
            }
            st->ents[k].unk10 = type;
            st->ids[i] = (s16)st->ents[k].unk10;
            st->ents[k].b28 = 1;
        }
        st->unk63DC = 0.0f;
        break;
    }
    case 7:
        break;
    }

    st->msg0->val = (f32)st->phase;
    st->msg2->val = (f32)st->count2;
    st->msg1->val = 0.0f;
    st->timer = 0.0f;
    st->unk6306 = 1;
#undef st
}

void JediB_UpdatePhase(void) {
#define p ((struct c2d14_s *)lbl_802DA798)
    s32 ok;
    s32 i;
    s32 n;
    struct c2d14_ent *e;
    s32 *fl;
    s32 cnt;

    ok = 0;
    p->timer += lbl_80408E9C;
    switch (p->state) {
    case 1:
    case 2:
    case 3:
        p->unk63B4[10] = (f32) p->unk6302;
        if (p->unk63B0[10] == lbl_801A2868[0]) {
            ok = 1;
        }
        break;
    case 4:
    case 5:
    case 6:
        ok = 1;
        for (i = 0; i < 6; i++) {
            if (p->done[i] == 0) {
                ok = 0;
                break;
            }
        }
        p->unk63DC += lbl_80408E9C;
        if (p->unk63DC > lbl_801A286C[0]) {
            cnt = p->count;
            i = 0;
            n = -1;
            if (i < cnt && !(p->ents[0].flags & 0x08000000)) {
                fl = &p->ents[0].flags;
                do {
                    if (*fl & 0x10000000) {
                        n = i;
                    }
                    i++;
                    fl += 0x18;
                    if (i >= cnt) {
                        break;
                    }
                    if (*fl & 0x08000000) {
                        n = -1;
                        break;
                    }
                } while (1);
            }
            if (n != -1) {
                e = &p->ents[n];
                e->flags |= 0x08000000;
            }
            lbl_802E0B74[0] = lbl_801A2870[0];
        }
        break;
    case 7:
        if (p->unk63D8 == NULL && (p->unk63D8 = (s8 *) FindGameObject(7, 1, 1)) == NULL) {
            break;
        }
        if (p->unk63D8[0x28F] != 0 || p->unk63D8[0x1085] == 0) {
            ok = 1;
        }
        break;
    }
    if (ok) {
        p->timer = lbl_801A2870[0];
        p->unk6306 = 2;
    }
#undef p
}

/* Retail .rodata 0x801A2868..0x801A287C (stripped/unmatched pool). */
static const u32 unk_801A2868[5] = { 0x3F800000, 0x40A00000, 0, 0x3DCCCCCD, 0 };

void fn_800C2F20(void) {
#define t ((C2F20Tbl *)lbl_802DA798)
    struct episode_s *area;
    s32 i;
    s32 n;

    if (t->c < lbl_801A2874[0]) {
        t->c = (f32) (t->c + lbl_80408E9C);
        return;
    }
    if (t->a > 6) {
        if ((s32) lbl_804091F8 == 0) {
            lbl_804093B0 = 0x4A;
            lbl_80408F2C = 1;
            if ((s32) lbl_8040AF64 != -1) {
                lbl_8040AF94 = 1;
            }
        } else {
            lbl_80408F2C = 1;
            lbl_804093B0 = 0x7B;
            if (lbl_80408FE0 == 0 && (area = (struct episode_s *)lbl_80409410->unk1AC) != NULL) {
                i = 0;
                n = -1;
                if (i < area->count) {
                    do {
                        n = area->levels[i];
                        if (!(lbl_801D68E4[n * 0xA8 / 4] & 0x4000)) {
                            n = -1;
                            i++;
                        }
                    } while (i < area->count && n == -1);
                }
                if (n != -1) {
                    lbl_804093B0 = n;
                }
            } else {
                lbl_804093B0 = 0x7E;
            }
            if ((s32) lbl_8040AF64 != -1) {
                lbl_8040AF94 = 1;
            }
        }
    }
    t->c = lbl_801A2878[0];
    t->b = 0;
#undef t
}

extern void CheckStackOrder_(char flag) asm("CheckStackOrder");
extern int jedib_n_active asm("lbl_80409310");
extern void JediBKilledCallback_(GameObject_s *character) asm("JediBKilledCallback");
extern GameObject_s *AddDynamicCreature_(int id, NUVEC *pos, int yaw, char *script, AIPATHINFO_s *place,
    AIGROUP_s *formation, int in_air) asm("AddDynamicCreature");
extern PLAYPLANE PlayPlane[6] asm("lbl_803E82F8");
extern int OnOrInsidePlane_(NUVEC *position, NUVEC *point, NUVEC *normal, NUVEC *to, float radius,
    float *to_distance) asm("OnOrInsidePlane");
extern void RemoveGameObject_(GameObject_s *obj) asm("RemoveGameObject");
extern GameObject_s *player asm("lbl_80409004");
extern GameObject_s *player2 asm("lbl_80409008");
extern void JediB_EndPhase(void) asm("fn_800C2F20");
extern void JediB_UpdatePhase_(void) asm("JediB_UpdatePhase");
extern void JediB_StartPhase_(void) asm("JediB_StartPhase");
extern float jedib_safe_r asm("lbl_80409304");
extern int jedib_yrot[3] asm("lbl_801D6628");
extern NUVEC jedib_offsets[3] asm("lbl_801D6604");
extern NUVEC *NuSpecialGetDrawPos_(NUHSPECIAL *handle) asm("NuSpecialGetDrawPos");
extern int NuSpecialGetVisibility_(NUHSPECIAL *handle) asm("NuSpecialGetVisibility");
extern int JediB_playerids[3] asm("lbl_801D6634");
extern int FreePlay asm("lbl_804091F8");
extern float NuRandFloat(void) asm("fn_8000C038");

static inline void JediBSetCreatureType(JEDI_B_OBJ_s *object) {
    if (object) {
        if (object->follower) {
            if (!FreePlay && !jedi_b.luminara_came) {
                object->type = CHAR_LUMINARA;
                jedi_b.luminara_came = 1;
            } else if (!FreePlay && !jedi_b.shaakti_came) {
                object->type = CHAR_SHAAKTI;
                jedi_b.shaakti_came = 1;
            } else {
                if (NuRandFloat() < 0.5f) {
                    object->type = CHAR_BATTLE_DROID_GEONOSIAN;
                } else {
                    object->type = CHAR_GEONOSIAN;
                }
            }
        } else {
            object->type = CHAR_BOB;
        }
        object->layers = 0;
        object->variant = 0;
        object->wanted = 0;
        object->called = 0;
    }
}

void JediBUpdate(void) {
    NUVEC position;
    NUVEC *place;
    JEDI_B_OBJ_s *object;
    GameObject_s *other;
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        if (FreePlay && !jedi_b.jedi[i]) {
            for (j = 0; j < 4; j++) {
                if (NuSpecialGetVisibility_(&jedi_b.pillars[i][j])) {
                    place = NuSpecialGetDrawPos_(&jedi_b.pillars[i][j]);
                    jedi_b.jedi[i] = AddDynamicCreature_(JediB_playerids[i], place, 0, "FreePlay_Rescuee", 0, 0, 1);
                }
            }
        }
        if (jedi_b.jedi[i] && jedi_b.restrain_message[i]->value == 1.0f) {
            for (j = 0; j < 4; j++) {
                if (NuSpecialGetVisibility_(&jedi_b.pillars[i][j])) {
                    jedi_b.jedi[i]->api.position = *(NUVEC *)NuSpecialGetDrawPos_(&jedi_b.pillars[i][j]);
                    NuVecAdd_(&jedi_b.jedi[i]->api.position, &jedi_b.jedi[i]->api.position, &jedib_offsets[i]);
                    jedi_b.jedi[i]->api.yaw = jedib_yrot[i];
                }
            }
        }
    }

    jedi_b.player_mask = 0;
    if (jedi_b.phase_time < 4.0f) {
        if (player) {
            jedi_b.player_mask |= (uint64)1 << player->api.index;
        }
        if (player2) {
            jedi_b.player_mask |= (uint64)1 << player2->api.index;
        }
    } else if (jedi_b.phase == JEDIB_JANGO) {
        if (jedi_b.boss) {
            if (player2 && jedi_b.boss->ai.opponent == player2) {
                jedi_b.player_mask |= (uint64)1 << player2->api.index;
            } else {
                jedi_b.player_mask |= (uint64)1 << player->api.index;
            }
        }
    } else {
        if (player->api.middle.x * player->api.middle.x + player->api.middle.z * player->api.middle.z > jedib_safe_r * jedib_safe_r) {
            jedi_b.player_mask |= (uint64)1 << player->api.index;
        }
        if (player2) {
            float x = player2->api.middle.x;
            float z = player2->api.middle.z;

            if (x * x + z * z > jedib_safe_r * jedib_safe_r) {
                jedi_b.player_mask |= (uint64)1 << player2->api.index;
            }
        }
    }
    switch (jedi_b.phase_state) {
    case JEDIBPHASE_STARTS:
        JediB_StartPhase_();
        break;
    case JEDIBPHASE_RUNS:
        JediB_UpdatePhase_();
        break;
    case JEDIBPHASE_OVER:
        JediB_EndPhase();
        break;
    }

    jedib_n_active = 0;
    for (i = 0; i < jedi_b.object_count; i++) {
        object = &jedi_b.objects[i];
        if (object->creature) {
            if (object->called) {

                object->creature->ai.locator = 0;
                other = 0;

                if (player->api.character->flags & CDATA_UNTARGETABLE
                    || player->api.object->character_id == CHAR_JARJARBINKS && !player->api.is_player
                    || player->api.character->game->variant == VARIANT_BATTLE && object->creature->api.character->game->variant == VARIANT_BATTLE) {
                    if (object->creature->ai.opponent == player) {
                        object->creature->ai.opponent = 0;
                    }
                    if (player2) {

                        if (player2->api.character->flags & CDATA_UNTARGETABLE
                            || player->api.object->character_id == CHAR_JARJARBINKS && !player->api.is_player
                            || player->api.character->game->variant == VARIANT_BATTLE && object->creature->api.character->game->variant == VARIANT_BATTLE) {
                            if (object->creature->ai.opponent == player2) {
                                object->creature->ai.opponent = 0;
                            }
                        } else {
                            other = player2;
                        }
                    }
                } else {
                    other = player;
                }
                if (other) {
                    object->creature->ai.opponent = other;
                }
            } else {

                if ((OnOrInsidePlane_(&object->creature->api.position, &PlayPlane[1].point, &PlayPlane[1].normal, 0,
                    2.0f, 0)
                    || OnOrInsidePlane_(&object->creature->api.position, &PlayPlane[2].point, &PlayPlane[2].normal, 0,
                        2.0f, 0))
                    && (OnOrInsidePlane_(&object->locator.position, &PlayPlane[1].point, &PlayPlane[1].normal, 0, 2.0f,
                        0)
                            || OnOrInsidePlane_(&object->locator.position, &PlayPlane[2].point, &PlayPlane[2].normal, 0,
                                2.0f, 0))) {
                    object->pos = object->creature->api.position;
                    object->yaw = object->creature->api.yaw;
                    RemoveGameObject_(object->creature);
                    object->creature = 0;
                }
                if (object->creature && !object->creature->api.packet->opponent && object->partner
                    && object->partner->creature) {
                    object->creature->api.packet->opponent = &object->partner->creature->api;
                }
            }
        } else if (object->called || !OnOrInsidePlane_(&object->pos, &PlayPlane[1].point, &PlayPlane[1].normal, 0, 1.5f,
            0)
            && !OnOrInsidePlane_(&object->pos, &PlayPlane[2].point, &PlayPlane[2].normal, 0, 1.5f, 0)) {

            if (object->killed && !OnOrInsidePlane_(&object->pos, &PlayPlane[1].point, &PlayPlane[1].normal, 0, 0.5f, 0)
                && !OnOrInsidePlane_(&object->pos, &PlayPlane[2].point, &PlayPlane[2].normal, 0, 0.5f, 0)) {
                position = object->pos;
                NuVecRotateY_(&position, &position, NU_HALF_TURN);
            } else {
                position = object->pos;
            }
            if (object->type == -1) {
                JediBSetCreatureType(object);
            }
            object->creature = AddDynamicCreature_(object->type, &position, object->yaw, "gen_bdroids",
                &object->locator.place, 0, 1);
            if (object->creature) {
                object->creature->ai.locator = (char *)&object->locator;
                object->creature->killed_callback = JediBKilledCallback_;
                if (object->type == CHAR_BOB) {
                    if (!object->layers) {
                        object->layers = object->creature->layers;
                        if (object->creature->variant) {
                            object->variant = 1;
                        }
                    } else {
                        object->creature->layers = object->layers;
                        if (object->variant) {
                            object->creature->variant = 1;
                        }
                    }
                }
            }
        }
        if (object->creature) {
            jedib_n_active++;
            if (!object->called) {
                object->creature->spared |= jedi_b.player_mask;
            }
        }
    }
    CheckStackOrder_(9);
}

/* Retail .rodata 0x801A28B0..0x801A2980 (stripped/unmatched pool). */
static const u32 unk_801A28B0[52] = {
    0x6C617365, 0x72313500, 0x6C617365, 0x72313400, 0x6C617365, 0x72313300, 0x6C617365, 0x72313200,
    0x6C617365, 0x72313100, 0x6C617365, 0x72313000, 0x6C617365, 0x72390000, 0x6C617365, 0x72380000,
    0x6C617365, 0x72370000, 0x6C617365, 0x72350000, 0x6C617365, 0x72340000, 0x6C617365, 0x72330000,
    0x6C617365, 0x72320000, 0x6C617365, 0x72310000, 0x6C617365, 0x725F6432, 0, 0x6C617365,
    0x725F6431, 0, 0x6C617365, 0x725F6332, 0, 0x6C617365, 0x725F6331, 0,
    0x6C617365, 0x725F6232, 0, 0x6C617365, 0x725F6231, 0, 0x6C617365, 0x725F6132,
    0, 0x6C617365, 0x725F6131, 0,
};

void JediBPanel(void)
{
#define p ((struct c38e8_s *)lbl_802DA798)
    s16 ids[8];
    u8 flags[8] = {0};
    s32 n;
    s32 i;

    if (p->mode == 1) {
        switch (p->state) {
        case 1:
        case 2:
        case 3:
            n = p->count;
            if (n != 0) {
                if (n > 8) {
                    n = 8;
                }
                for (i = 0; i < n; i++) {
                    ids[i] = p->ents[i].id;
                    if (p->ents[i].obj == 0) {
                        flags[i] = 1;
                    }
                }
            } else {
                n = 1;
                if (p->state == 1) {
                    ids[0] = 0x16;
                } else if (p->state == 2) {
                    ids[0] = 0xD;
                } else if (p->state == 3) {
                    ids[0] = 5;
                }
            }
            DrawMeleeTargets(ids, flags, n);
            break;
        case 4:
        case 5:
        case 6:
            DrawMeleeTargets(p->ids, p->done, 6);
            break;
        case 7:
            if (p->unk63D8 != NULL) {
                DrawBossHitPoints(p->unk63D8);
            }
            break;
        }
    }
#undef p
}

void fn_800C3A24(s32 *table)
{
    s32 i = 0;

    if (*table != 0) {
        struct Fn800C3A24Entry *entry = (void *)table;
        s32 *special = lbl_803EAD24;

        do {
            if (NuSpecialExists(special) != 0) {
                NuSpecialSetVisibility(special, 0);
                entry->state12 = 0;
                entry->state10 = 0;
                if (lbl_80409410->unk198 == 0x4D) {
                    entry->phase = ((f32)((i / 2) & 1) * 0.1f + 2.5f) + (f32)(i & 1) * 0.1f;
                } else {
                    entry->phase = (f32)i * 0.1f;
                }
            }
            entry++;
            special += 3;
            i++;
        } while (entry->name != NULL);
    }
}

extern int AddGameDebris_(APIDEBRISSYS *all, int index, NUVEC *position) asm("AddGameDebris");
extern void NewRumble_(NUPAD *pad, float amount) asm("NewRumble");
extern void NewBuzz_(NUPAD *pad, float time) asm("NewBuzz");
extern void KillRumble_(GameObject_s *obj) asm("KillRumble");
extern int ObjHitObj(GameObject_s *by, GameObject_s *obj, int hurt);
extern float NuFabs(float x) asm("fn_8000ED40");
extern void NuVecSub_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecSub");
extern float NuVecNorm_(NUVEC *out, NUVEC *v) asm("NuVecNorm");
extern int Level asm("lbl_804093AC");
extern CHARACTERDATA GameCData[] asm("lbl_801D2DD0");
extern NUHSPECIAL LevHSpecial[24] asm("lbl_803EAD24");
extern void NuSpecialSetVisibility_(NUHSPECIAL *handle, int visible) asm("NuSpecialSetVisibility");

void UpdatePulses(PULSE_s *list) {
    NUVEC difference;
    NUVEC direction;
    NUVEC *position;
    GameObject_s *character;
    float reach;
    float distance;
    int i;
    int j;

    for (i = 0; list[i].name; i++) {
        if (NuSpecialExists_(&LevHSpecial[i])) {

            if (WORLD->level == LEVEL_GUNSHIP_B) {
                j = i + 20;
                if (LevForce[j] && LevForce[j]->flags & (FORCEOBJ_DONE | FORCEOBJ_FINISHED)) {
                    list[i].disabled = 1;
                    NuSpecialSetVisibility_(&LevHSpecial[i], 0);
                }
            }

            if (!list[i].disabled) {
                list[i].timer -= FRAMETIME;
                if (list[i].timer <= 0.0f) {
                    list[i].on = !list[i].on;
                    list[i].timer = list[i].on ? list[i].on_time : list[i].off_time;
                    NuSpecialSetVisibility_(&LevHSpecial[i], list[i].on);
                    if (list[i].on) {
                        PlaySfx("GC_LaserBeam", NuSpecialGetDrawPos_(&LevHSpecial[i]));
                    }
                }
                if (list[i].on) {
                    position = NuSpecialGetDrawPos_(&LevHSpecial[i]);
                    reach = GameCData[CHAR_REPUBLIC_GUNSHIP].radius;

                    if (Level == LEVEL_GUNSHIP_A) {
                        reach *= 0.75f;
                        direction.x = direction.y = 0.0f;
                        direction.z = -1.0f;
                    } else {
                        reach *= 1.25f;
                        direction.x = position->x;
                        direction.y = 0.0f;
                        direction.z = position->z;
                        NuVecNorm_(&direction, &direction);
                    }

                    for (j = 0; j < 2; j++) {
                        character = Player[j];
                        if (character && character->api.is_player && !character->api.dead
                            && !character->packet->kill_state && character->hit_time <= 0.0f &&
                            !(character->invulnerable_time > 0.0f)
                            && !character->invulnerable) {
                            NuVecSub_(&difference, &character->api.middle, position);
                            distance = difference.x * direction.x + difference.z * direction.z;
                            if (WORLD->level == LEVEL_GUNSHIP_B) {
                                if (distance < 0.0f) {
                                    continue;
                                }
                                NuVecRotateY_(&difference, &difference, NU_QUARTER_TURN);
                                distance = difference.x * direction.x + difference.z * direction.z;
                            }
                            if (NuFabs(distance) < reach) {
                                if (ObjHitObj(0, character, 1) == OBJHIT_KILLED) {
                                    KillRumble_(character);
                                } else {
                                    NewBuzz_(character->packet->controller->pad, 0.2f);
                                    NewRumble_(character->packet->controller->pad, 0.8f);
                                    character->packet->hit_side = distance < 0.0f ? HITSIDE_BEHIND : HITSIDE_BEFORE;
                                    character->api.velocity.x = 0.0f;
                                    character->api.velocity.z = 0.0f;
                                    AddGameDebris_(WORLD->debris, GAMEDEB_BEAMHIT, &character->api.middle);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/* Retail .rodata 0x801A29B8..0x801A2AB8 (stripped/unmatched pool). */
static const u32 unk_801A29B8[64] = {
    0x67756E73, 0x68697061, 0x5F6D6964, 0, 0x4141999A, 0, 0x3DCCCCCD, 0x706F6F70,
    0, 0x676C6F62, 0x65320000, 0x676C6F62, 0x65330000, 0x63756265, 0x5F613162, 0x6C6F7700,
    0x63756265, 0x5F613262, 0x6C6F7700, 0x63756265, 0x5F623362, 0x6C6F7700, 0x63756265, 0x5F623162,
    0x6C6F7700, 0x63756265, 0x5F623262, 0x6C6F7700, 0x63756265, 0x5F633162, 0x6C6F7700, 0x63756265,
    0x5F633262, 0x6C6F7700, 0x63756265, 0x5F633362, 0x6C6F7700, 0x63756265, 0x5F643162, 0x6C6F7700,
    0x63756265, 0x5F643262, 0x6C6F7700, 0x63756265, 0x5F643362, 0x6C6F7700, 0x67756E5F, 0x61310000,
    0x67756E5F, 0x61320000, 0x67756E5F, 0x62310000, 0x67756E5F, 0x62320000, 0x67756E5F, 0x63310000,
    0x67756E5F, 0x63320000, 0x67756E5F, 0x64310000, 0x67756E5F, 0x64320000, 0x41700000, 0,
};

void GunshipAUpdate(void) {
    UpdatePulses(lbl_801D6648);
    if (((s32) lbl_8040B060[0] == 0) && ((((void *) gPlayer1Pointer[0] != NULL) && ((s32) (*(u8 *)((s8 *)(gPlayer1Pointer[0]) + (0x601))) == 0) && ((*(f32 *)((s8 *)(gPlayer1Pointer[0]) + (0x62C))) > lbl_801A29C8[0])) || (((void *) gPlayerPointers[0] != NULL) && ((s32) (*(u8 *)((s8 *)(gPlayerPointers[0]) + (0x601))) == 0) && ((*(f32 *)((s8 *)(gPlayerPointers[0]) + (0x62C))) > lbl_801A29C8[0])))) {
        FindDoor(lbl_80409410, lbl_801A29B8);
        SetLastDoor();
        lbl_8040B060[0] = 1;
        NewRumbleAllPlayers(lbl_801A29CC[0], lbl_801A29D0[0]);
    }
}

void GunshipBInit(void) {
    s32 i;
    LevelSpecialEntry *tbl;

    lbl_803EAE44[0] = FindObstacle(lbl_80409410, lbl_801A29D4);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EAE14, lbl_801A29DC, 1);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EAE20, lbl_801A29E4, 1);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0))) = FindForceObject(lbl_80409410, lbl_801A29EC, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (4))) = FindForceObject(lbl_80409410, lbl_801A29F8, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (8))) = FindForceObject(lbl_80409410, lbl_801A2A04, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0xC))) = FindForceObject(lbl_80409410, lbl_801A2A10, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x10))) = FindForceObject(lbl_80409410, lbl_801A2A1C, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x14))) = FindForceObject(lbl_80409410, lbl_801A2A04, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x18))) = FindForceObject(lbl_80409410, lbl_801A2A28, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x1C))) = FindForceObject(lbl_80409410, lbl_801A2A34, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x20))) = FindForceObject(lbl_80409410, lbl_801A2A40, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x24))) = FindForceObject(lbl_80409410, lbl_801A2A4C, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x28))) = FindForceObject(lbl_80409410, lbl_801A2A58, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x2C))) = FindForceObject(lbl_80409410, lbl_801A2A64, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x50))) = FindForceObject(lbl_80409410, lbl_801A2A70, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x54))) = FindForceObject(lbl_80409410, lbl_801A2A78, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x58))) = FindForceObject(lbl_80409410, lbl_801A2A80, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x5C))) = FindForceObject(lbl_80409410, lbl_801A2A88, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x60))) = FindForceObject(lbl_80409410, lbl_801A2A90, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x64))) = FindForceObject(lbl_80409410, lbl_801A2A98, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x68))) = FindForceObject(lbl_80409410, lbl_801A2AA0, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x6C))) = FindForceObject(lbl_80409410, lbl_801A2AA8, 0);
    tbl = (LevelSpecialEntry *)lbl_801D6774;
    if (tbl[0].name != 0) {
        i = 0;
        do {
            NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), &lbl_803EAD24[i * 3], tbl[i].name, 1);
            if (NuSpecialExists(&lbl_803EAD24[i * 3]) != 0) {
                NuSpecialSetVisibility(&lbl_803EAD24[i * 3], 0);
                tbl[i].flag = 0;
            }
            i++;
        } while (tbl[i].name != 0);
    }
    SetObstacleVisibility(lbl_803EAE44[0], 0);
}

#define KillBossCompleteLevel ((s32(*)(s32, s32, f32))KillBossCompleteLevel)

#define FindGameObject ((void *(*)(s32, s32, s32))FindGameObject)

void DookuCUpdate(void) {
    f32 temp_f0;
    f32 temp_f31;
    s32 var_r0;
    void *var_r3;

    if ((s32) lbl_804091F8 != 0) {
        KillBossCompleteLevel(0xE, 0, lbl_801A2AFC[0]);
    } else {
        temp_f31 = lbl_801A2AFC[0];
        switch ((s32) lbl_8040B060[0]) {
        case 0:
            var_r3 = FindGameObject(0xE, 1, 1);
            if ((var_r3 == NULL) || !((*(s32 *)((s8 *)(var_r3) + (0xF24))) & 2) || (((s32) (*(u8 *)((s8 *)(var_r3) + (0x28F))) == 0) && ((s32) (*(u8 *)((s8 *)(var_r3) + (0x1085))) != 0))) {
                var_r3 = NULL;
            }
            if (var_r3 == NULL) {
                goto block_17;
            }
            if (!(temp_f31 <= lbl_801A2AFC[0])) {
                lbl_8040B060[0] = 1;
                goto block_17;
            }
            goto block_16;
        case 1:
            temp_f0 = lbl_8040B0C8 + lbl_80408E9C;
            lbl_8040B0C8 = temp_f0;
            if (temp_f0 >= temp_f31) {
block_16:
                lbl_8040B060[0] = 2;
                var_r0 = 1;
                break;
            }
        default:
block_17:
            var_r0 = 0;
            break;
        }
        if (var_r0 != 0) {
            lbl_80408F2C = 1;
            lbl_804093B0 = 0x52;
            if ((s32) lbl_8040AF64 != -1) {
                lbl_8040AF94 = 1;
            }
        }
    }
    { s32 *p = lbl_802E0B88; DrawForceBackEffect(p + 2); }
}

#undef KillBossCompleteLevel

#undef FindGameObject

void CruiserCUpdate(void)
{
    if (cruiser_c.freePalpatine == NULL) {
        cruiser_c.freePalpatine = (f32 *)CheckAIMessage(lbl_80408F58, lbl_801A2B20, 0);
    }
    if (cruiser_c.palpatine == NULL) {
        cruiser_c.palpatine = (s8 *)FindGameObject(0x64, 0, 1);
    }
    if (cruiser_c.palpatineLocator == NULL) {
        cruiser_c.palpatineLocator = AIPathFindLocator(*(s32 *)((s8 *)lbl_80409410 + 0x2E8), lbl_801A2B30);
    }
    if (cruiser_c.dookuFight == NULL) {
        cruiser_c.dookuFight = (f32 *)CheckAIMessage(lbl_80408F58, lbl_801A2AE4, 0);
    }
    if (cruiser_c.countDooku == 0) {
        cruiser_c.countDooku = FindGameObject(0xE, 1, 1);
    }
    if (lbl_804091F8 == 0 && cruiser_c.palpatine != NULL && cruiser_c.palpatineLocator != NULL &&
        cruiser_c.freePalpatine != NULL && cruiser_c.freePalpatine[10] < lbl_801A2B3C[0]) {
        *(struct nuvec_s *)(cruiser_c.palpatine + 0x6C) = cruiser_c.palpatineLocator->position;
        *(u16 *)(cruiser_c.palpatine + 0x27E) = cruiser_c.palpatineLocator->direction;
    }
}

void CruiserDInit(void) {
    s32 i;
    s32 id;

    for (i = 0; i < ((struct episode_s *)lbl_80409410->unk1AC)->count; i++) {
        id = ((struct episode_s *)lbl_80409410->unk1AC)->levels[i];
        if (id == 0x5B) {
            lbl_8040A698 = i;
        }
        if (id == 0x5C) {
            lbl_8040A69C = i;
        }
    }
    if (NuSpecialFind(lbl_80409410->unk1C0, (s32 *)&lbl_802E0BB0, lbl_801A2B40, 1) != 0) {
        lbl_8040A6A0 = NuSpecialGetInstAnim((s32)&lbl_802E0BB0);
        NuSpecialGetInstanceix(&lbl_802E0BB0);
        lbl_8040A694 = fn_8005A5F8();
    }
    lbl_803EAE44[0] = FindObstacle((s32)lbl_80409410, lbl_801A1EBC);
}

void CruiserDReset(void) {
    lbl_8040A690 = (struct aimessage_s *)CheckAIMessage(lbl_80408F58, lbl_801A2B48, 0);
    if (NuSpecialExists((s32 *)&lbl_802E0BB0) != 0 && lbl_8040A6A0 != NULL) {
        if (!lbl_803EB190[lbl_8040A69C].beenTo) {
            lbl_80409334 = lbl_8040A6A0->ltime = lbl_801A2B54[0];
            lbl_80409338 = 1;
            lbl_8040A6A0->tfactor = lbl_8040932C;
            lbl_8040A6A0->flags |= 0x80000000;
        } else if (lbl_80409338 >= 0) {
            lbl_8040A6A0->ltime = lbl_802E0BB0.scene->instanim_data[lbl_8040A6A0->anim_ix][0];
            lbl_8040A6A0->tfactor = lbl_8040932C;
            lbl_8040A6A0->flags &= 0x7FFFFFFF;
        } else {
            lbl_8040A6A0->tfactor = -lbl_8040932C;
            lbl_8040A6A0->ltime = lbl_80409334;
            lbl_8040A6A0->flags |= 0x80000000;
        }
    }
    lbl_80409330 = 0;
}

extern f32 lbl_801A2AB0[];
extern f32 lbl_801A2ACC[];
extern f32 lbl_801A2AD0[];
extern f32 lbl_801A2AD4[];
extern f32 lbl_801A2AD8[];
extern f32 lbl_801A2ADC[];
extern f32 lbl_801A2AE0[];
extern s32 lbl_804093D4;
extern u8 lbl_8040B063[];

void NewGameCameraShake(void *, f32, f32, f32);
static inline s32 LevelEntriesReady(s32 *entries, s32 count)
{
    do {
        s32 entry = *entries++;
        if (entry == 0 || (*(u16 *)((u8 *)entry + 0x20) & 0x101) == 0) return 0;
    } while (--count);
    return 1;
}

static inline s32 LevelAdvanceEntries(f32 duration)
{
    s32 *current;
    f32 elapsed;
    switch (lbl_8040B060[1]) {
    case 0:
        if (!LevelEntriesReady(lbl_803EAEC4, 12)) return 0;
        current = lbl_803EAEC4;
        do {
            CompleteForceObjects(*current++);
        } while ((s32)current < (s32)(lbl_803EAEC4 + 12));
        if (duration <= lbl_801A2ACC[0]) goto advance;
        lbl_8040B060[1] = 1;
        break;
    case 1:
        elapsed = lbl_8040B0C8 + lbl_80408E9C;
        lbl_8040B0C8 = elapsed;
        if (elapsed >= duration) {
        advance:
            lbl_8040B060[1] = 2;
            return 1;
        }
        break;
    }
    return 0;
}

void fn_800C42A0(void)
{
    f32 remaining;
    f32 previous;
    f32 threshold;
    s32 finished;

    UpdatePulses(lbl_801D6774);
    if (lbl_8040B063[0] != 0) {
        if (NuSpecialExists(lbl_803EAE14) != 0) {
            NuSpecialSetVisibility(lbl_803EAE14, 0);
        }
        SetObstacleVisibility(*lbl_803EAE44, 1);
    }
    if (lbl_8040B060[0] == 0) {
        threshold = lbl_801A2AB0[0];
        if ((s32)lbl_804093D4 > 2) {
            threshold = (f32)lbl_804093D4 + lbl_801A2AB0[0];
            if (threshold > 30.0f) {
                threshold = 30.0f;
            }
        }
        if (*lbl_803EAE44 != 0 && *NuRndrHackWaterLevel >= threshold) {
            lbl_8040B060[0] = 1;
            fn_80107A6C(*lbl_803EAE44, 0);
            lbl_8040B168 = 45.0f;
            lbl_80409558 = 1.0f;
            lbl_8040955C = lbl_801A2ACC[0];
            JudderGameCamera((AFFD8Obj *)MenuHeader, 0, 0, lbl_801A2AD0[0]);
            NewRumbleAllPlayers(lbl_801A2AD4[0], lbl_801A2AD8[0]);
            return;
        }
        return;
    } else if (lbl_8040B060[0] == 1) {
        NewGameCameraShake(MenuHeader, 1.0f, 1.0f, 1.0f);
        NuFmod(lbl_8040B168, lbl_801A2ADC[0]);
        if (LevelAdvanceEntries(1.0f)) {
            NewCutScene(0x3B);
            finished = 1;
        } else {
            finished = 0;
        }
        if (finished == 0) {
            previous = lbl_8040B168;
            remaining = previous - lbl_80408E9C;
            lbl_8040B168 = remaining;
            if (remaining <= lbl_801A2ACC[0]) {
                if (gPlayer1Pointer[0] != 0) {
                    KillGameObject(gPlayer1Pointer[0], 2);
                    if (*(s32 *)((u8 *)gPlayer1Pointer[0] + 0x20C) & 0x01000000) {
                        LoseCoins((void *)gPlayer1Pointer[0], 1);
                    }
                }
                if (gPlayer1Pointer[1] != 0) {
                    KillGameObject(gPlayer1Pointer[1], 2);
                    if (*(s32 *)((u8 *)gPlayer1Pointer[1] + 0x20C) & 0x01000000) {
                        LoseCoins((void *)gPlayer1Pointer[1], 1);
                    }
                }
            finish:
                lbl_8040B060[0] = 2;
                return;
            }
            if ((remaining > lbl_801A2ACC[0]) && ((s32)remaining != (s32)previous)) {
                lbl_80409558 = lbl_801A2AE0[0];
                TickTockSfx();
            }
        } else
            goto finish;
    }
}

/* Retail .rodata 0x801A2ACC..0x801A2B70 (stripped/unmatched pool). */
static const u32 unk_801A2ACC[41] = {
    0, 0xBE99999A, 0x3F4CCCCD, 0x3DCCCCCD, 0x40A00000, 0x3FA00000, 0x446F6F6B, 0x75466967,
    0x68740000, 0x646F6F6B, 0x755F666F, 0x72636500, 0, 0x73746172, 0x66696768, 0x74657231,
    0, 0x73746172, 0x66696768, 0x74657232, 0, 0x46726565, 0x50616C70, 0x6174696E,
    0x65000000, 0x50616C70, 0x6174696E, 0x65000000, 0x40000000, 0x6C696674, 0, 0x4C696674,
    0x43686173, 0x65000000, 0x3F800000, 0x4372755F, 0x48756765, 0x57616C6C, 0x4D6F7665, 0x4C700000,
    0,
};

void CruiserDUpdate(void) {
    s32 i;
    s32 p;
    f32 *sp;

    lbl_80409330 = 0;
    if (NuSpecialExists((s32 *)&lbl_802E0BB0) != 0 && lbl_8040A6A0 != NULL && lbl_8040A690 != NULL) {
        lbl_8040A690->value = lbl_801A2B6C[0];
        if (lbl_80409338 >= 0 && lbl_803EAE44[0] != 0 && (*(s32 *)(lbl_803EAE44[0] + 0x18) & 0x1000)) {
            lbl_80409338 = -1;
            lbl_8040A6A0->tfactor = -lbl_8040932C;
            lbl_8040A6A0->flags |= 0x80000000;
        }
        if (lbl_8040A6A0->flags < 0) {
            if (lbl_8040A694 != -1) {
                if ((f32)lbl_80409338 >= lbl_801A2B6C[0]) {
                    lbl_80409330 = 1;
                    lbl_8040A690->value = lbl_801A2B78[0];
                }
                sp = NuSpecialGetDrawPos(&lbl_802E0BB0);
                for (i = 0; i < 8; i++) {
                    p = gPlayer1Pointer[i];
                    if (p != 0 && *(u8 *)(p + 0x28F) == 0
                        && (*(s16 *)(p + 0x282) == lbl_8040A694 || *(f32 *)(p + 0x98) > sp[2])) {
                        KillGameObject(p, 2);
                    }
                }
            }
            if (lbl_8040A6A0->flags < 0) {
                sp = NuSpecialGetDrawPos(&lbl_802E0BB0);
                fn_8006DCD4(lbl_801A2B58, (s32)sp);
            }
        }
        lbl_80409334 = lbl_8040A6A0->ltime;
    }
}

/* Retail .rodata 0x801A2B78..0x801A2BDC (stripped/unmatched pool). */
static const u32 unk_801A2B78[25] = {
    0x3F800000, 0x68616E64, 0x6C653100, 0x68616E64, 0x6C653200, 0x40000000, 0, 0x3F800000,
    0x726F636B, 0x735F3032, 0, 0, 0x6D616368, 0x5F666F72, 0x6D5F6131, 0,
    0x546F7461, 0x6C576F6F, 0x6B696573, 0, 0x576F6F6B, 0x69657354, 0x6F526573, 0x63756500,
    0,
};

DEFINE_INTRO_UPDATE(IntroUpdate_800C4C4C, lbl_801A2B90)

void CruiserFUpdate(void)
{
    if (lbl_804091F8 != 0) {
        FinishForceCompleteLevel(0, 0, 2, lbl_801A2B8C[0]);
    } else if (IntroUpdate_800C4C4C(2, lbl_801A2B8C[0])) {
        lbl_80408F2C = 1;
        lbl_804093B0 = 0x5F;
        if (lbl_8040AF64 != -1) {
            lbl_8040AF94 = 1;
        }
    }
}

#define NuSpecialGetDrawMtx ((s32 (*)(s32))NuSpecialGetDrawMtx)

void CruiserGUpdate(void) {
    u8 var_r0;
    void *temp_r3;

    if ((s32) lbl_803EAEC4[0] != 0) {
        temp_r3 = NuSpecialGetInstAnim(lbl_803EAEC4[0] + 4);
        if ((s32) (*(s32 *)((s8 *)(temp_r3) + (0x50))) < 0) {
            if ((((*(f32 *)((s8 *)(temp_r3) + (0x4C))) >= lbl_8040933C)) && ((*(f32 *)((s8 *)(temp_r3) + (0x4C))) < (lbl_8040933C + lbl_801A2B94[0]))) {
                if ((s32) lbl_80409341 == 0) {
                    var_r0 = 1;
                    lbl_80409341 = 1;
                } else {
                    goto block_8;
                }
                goto block_9;
            }
            if ((*(f32 *)((s8 *)(temp_r3) + (0x4C))) < lbl_8040933C) {
                lbl_80409340 = lbl_80409341 = 0;
            } else {
block_8:
                var_r0 = 0;
block_9:
                lbl_80409340 = var_r0;
            }
            if ((s32) lbl_80409340 != 0) {
                lbl_8040B154 &= 0xFFFFFFFE;
            }
            if (!(lbl_8040B154 & 1)) {
                lbl_8040B154 |= 1;
                fn_8006DCD4(lbl_801A1BB4, NuSpecialGetDrawMtx(lbl_803EAEC4[0] + 4) + 0x30);
            }
        }
    }
}

#undef NuSpecialGetDrawMtx

void GrievousAUpdate(void) {
    f32 temp_f0;
    f32 temp_f31;
    s32 var_r0;
    void *var_r3;

    if ((void *) lbl_80409348 == NULL) {
        lbl_80409348 = FindGameObject(0x4A, 1, 1);
    }
    if ((s32) lbl_804091F8 != 0) {
        KillBossCompleteLevel(0x4A, 0, lbl_801A2BA4[0]);
        return;
    }
    temp_f31 = lbl_801A2BA4[0];
    switch ((s32) lbl_8040B060[0]) {
    case 0:
        var_r3 = FindGameObject(0x4A, 1, 1);
        if ((var_r3 == NULL) || !((*(s32 *)((s8 *)(var_r3) + (0xF24))) & 2) || (((s32) (*(u8 *)((s8 *)(var_r3) + (0x28F))) == 0) && ((s32) (*(u8 *)((s8 *)(var_r3) + (0x1085))) != 0))) {
            var_r3 = NULL;
        }
        if (var_r3 == NULL) {
            goto block_17;
        }
        if (!(temp_f31 <= lbl_801A2BA4[0])) {
            lbl_8040B060[0] = 1;
            goto block_17;
        }
        goto block_16;
    case 1:
        temp_f0 = lbl_8040B0C8 + lbl_80408E9C;
        lbl_8040B0C8 = temp_f0;
        if (temp_f0 >= temp_f31) {
block_16:
            lbl_8040B060[0] = 2;
            var_r0 = 1;
            break;
        }
    default:
block_17:
        var_r0 = 0;
        break;
    }
    if (var_r0 != 0) {
        NewCutScene(0x4D);
    }
}

DEFINE_INTRO_UPDATE(IntroUpdate_800C4FDC, lbl_801A2BD8)

void KashyyykAUpdate(void)
{
    s32 i;
    s32 p;

    if (lbl_803EAF84[0] == 0 && IntroUpdate_800C4FDC(1, lbl_801A2BD8[0])) {
        lbl_803EAF84[0] = 1;
        NewPickupDebris(0);
    }
    if (lbl_80409354 != 0 && (*(s32 *)(lbl_80409354 + 0x88) & 0x80000)) {
        for (i = 0; i < 8; i++) {
            p = gPlayer1Pointer[i];
            if (p != 0 && *(s16 *)(p + 0x1074) == 0xF) {
                *(u8 *)(*(s32 *)(p + 0xEEC) + 0x7CB) = 0;
            }
        }
        lbl_80409354 = 0;
    }
}

void KashyyykAPanel(void) {
    s16 ids[3] = {0x63, 0x63, 0x63};
    u8 flags[3] = {1, 1, 1};
    s32 n;
    s32 m;
    s32 i;

    if (lbl_8040934C != 0 && ((struct aimessage_s *)lbl_8040934C)->value > lbl_801A2BE8[0]) {
        n = ((struct aimessage_s *)lbl_8040934C)->value;
        if (n > 3) {
            n = 3;
        }
        if (lbl_80409350 != 0 && ((struct aimessage_s *)lbl_80409350)->value > lbl_801A2BE8[0]) {
            m = ((struct aimessage_s *)lbl_80409350)->value;
            if (m > 3) {
                m = 3;
            }
            for (i = 0; i < m; i++) {
                flags[i] = 0;
            }
            DrawMeleeTargets(ids, flags, n);
        }
    }
}

/* Retail .rodata 0x801A2BE8..0x801A2CB4 (stripped/unmatched pool). */
static const u32 unk_801A2BE8[51] = {
    0, 0x6D696E65, 0x5F302564, 0, 0x63617272, 0x6F745F70, 0x6F6F7000, 0x3F800000,
    0x72616674, 0x31000000, 0, 0x706F645F, 0x61310000, 0x62697431, 0, 0x62616C6C,
    0x25690000, 0x62616C6C, 0x5F73746F, 0x70000000, 0x706F645F, 0x63757431, 0, 0x706F645F,
    0x63757432, 0, 0x706F645F, 0x63757433, 0, 0x706F645F, 0x63757434, 0,
    0, 0x4B61735F, 0x426F756C, 0x6465724C, 0x6F6F7000, 0x3F800000, 0x4B61735F, 0x426F756C,
    0x64657245, 0x78706C6F, 0, 0x40000000, 0, 0xC0A00000, 0x3F333333, 0,
    0x40000000, 0, 0x41000000,
};

void KashyyykBUpdate(void)
{
    struct nuinstanim_s *ia;
    s32 i;

    if (lbl_803EAF84[0] == 0 && ((s32 (*)(struct nuhspecial_s *))NuSpecialExists)((struct nuhspecial_s *)lbl_803EAD24) != 0) {
        ia = ((struct nuinstanim_s *(*)(struct nuhspecial_s *))NuSpecialGetInstAnim)((struct nuhspecial_s *)lbl_803EAD24);
        if (ia != NULL && ia->flags >= 0 && ia->ltime > lbl_801A2C04[0]) {
            lbl_803EAF84[1] = 1;
            NewPickupDebris(0);
        }
    }
    for (i = 0; i < 6; i++) {
        if (((s32 (*)(struct nuhspecial_s *))NuSpecialGetVisibility)(&lbl_803ED2C0[i]) != 0) {
            if (lbl_803ED308[i] == NULL) {
                lbl_803ED308[i] = AIAntindodeCreate(NuSpecialGetDrawPos(&lbl_803ED2C0[i]), lbl_80409358);
            }
        } else if (lbl_803ED308[i] != NULL) {
            AIAntindodeDestroy(lbl_803ED308[i]);
            lbl_803ED308[i] = NULL;
        }
    }
}

DEFINE_INTRO_UPDATE(IntroUpdate_800C535C, lbl_801A2C10)

void KashyyykCUpdate(void)
{
    if (lbl_803EAF86[0] == 0 && IntroUpdate_800C535C(1, lbl_801A2C10[0])) {
        lbl_803EAF86[0] = 1;
        NewPickupDebris(2);
    }
}

void KashyyykDInit(void) {
    s32 *p;
    s32 i;

    lbl_803EAEC4[0] = FindForceObject(lbl_80409410, lbl_801A2C14, 0);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EAD9C, lbl_801A2C1C, 1);
    for (i = 0; i < 3; i++) {
        lbl_803ED320[i] = 0;
        sprintf(lbl_803E04F0, lbl_801A2C24, i + 1);
        p = &lbl_803EAD24[i * 3];
        NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), p, lbl_803E04F0, 1);
        if (NuSpecialExists(p) != 0) {
            NuSpecialSetVisibility(p, 1);
            lbl_802DA1E8[i] = NuSpecialGetInstAnim(p);
        }
    }
    lbl_8040A6A4 = lbl_801A2C68[0];
    lbl_8040935C = 0;
    lbl_803EAE44[0] = FindObstacle(lbl_80409410, lbl_801A2C2C);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EADD8, lbl_801A2C38, 1);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EADE4, lbl_801A2C44, 1);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EADF0, lbl_801A2C50, 1);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), lbl_803EADFC, lbl_801A2C5C, 1);
}

void Boulder_Move(void *arg0)
{
    struct forcepart_s *p = arg0;
    f32 k;
    struct nuinstanim_s *ia;
    s32 i;

    if (arg0 == (void *)lbl_803ED320[0]) {
        i = 0;
    } else if (arg0 == (void *)lbl_803ED320[1]) {
        i = 1;
    } else if (arg0 == (void *)lbl_803ED320[2]) {
        i = 2;
    } else {
        KillPart(arg0, 0);
        return;
    }
    lbl_803ED32C[i] = *(struct nuvec_s *)&p->mtx._30;
    p->mtx = *(struct numtx_s *)NuSpecialGetDrawMtx(&lbl_803EAD24[i * 3]);
    k = lbl_801A2C7C[0];
    if (p->unkFC < k) {
        p->vel = lbl_801D5964;
    } else {
        NuVecSub(&p->vel, (struct nuvec_s *)&p->mtx._30, &lbl_803ED32C[i]);
        NuVecScale(&p->vel, &p->vel, k / lbl_80408E9C);
    }
    ia = (struct nuinstanim_s *)lbl_802DA1E8[i];
    if (ia->ltime > lbl_801A2C7C[0] && ia->flags >= 0) {
        KillPart(arg0, 0);
    }
    if (p->unk128 < 0) {
        fn_8006DCD4(lbl_801A2C6C, (s32)&p->mtx._30);
    }
}

void Boulder_Kill(void *arg0)
{
    struct partemit_s s;
    struct partemit_s *ps = &s;
    struct partemit_entry_s *e;
    s32 idx;
    s32 i;
    s32 p;
    s32 c;

    if (arg0 == (void *)lbl_803ED320[0]) {
        idx = 0;
    } else if (arg0 == (void *)lbl_803ED320[1]) {
        idx = 1;
    } else if (arg0 == (void *)lbl_803ED320[2]) {
        idx = 2;
    } else {
        idx = -1;
    }
    if (idx != -1 && arg0 != NULL) {
        if (NuSpecialExists(lbl_803EAD9C) != 0) {
            ps->unk0 = 0;
            ps->unk4 = 0x38;
            ps->unk6 = -1;
            ps->unk8 = 0;
            ps->count = 0xF;
            ps->unkB = 0;
            ps->sfx = PauseMenu_HandleEntry1(lbl_801A2C80);
            ps->unk10 = lbl_801A2C94[0];
            ps->unk14 = lbl_801A2C98[0];
            ps->unk18 = lbl_801A2C9C[0];
            ps->unk1C = lbl_801A2CA0[0];
            ps->unk20 = lbl_801A2C98[0];
            for (i = 0; i < ps->count; i++) {
                e = &ps->e[i];
                *(s32 *)&e->sp.scene = lbl_803EAD24[30];
                *(s32 *)&e->sp.special = lbl_803EAD9C[1];
                *(s32 *)&e->sp.display = lbl_803EAD9C[2];
                e->flag = 0;
            }
            ProcessBlowUpObjects(ps, (struct nuvec_s *)((s8 *)arg0 + 0x30), &lbl_803EAD24[idx * 3]);
        }
        ResetHGobjAnim(&lbl_803EAD24[idx * 3]);
        for (i = 0; i < 8; i++) {
            p = gPlayer1Pointer[i];
            if (p != 0) {
                c = *(s32 *)(p + 0xEEC);
                if (*(s32 *)(c + 0x64C) == lbl_803ED320[idx]) {
                    *(s32 *)(c + 0x64C) = 0;
                }
            }
        }
        lbl_803ED320[idx] = 0;
    }
}

void StartBoulder(s32 i)
{
    struct levelpart_s part;
    s32 o;

    if (NuSpecialExists(&lbl_803EAD24[i * 3]) != 0 && lbl_802DA1E8[i] != 0) {
        ResetHGobjAnim(&lbl_803EAD24[i * 3]);
        StartHGobjAnim((s32)&lbl_803EAD24[i * 3]);
        part = lbl_801BB478;
        part.mtx = lbl_801B0F08;
        part.dir = &lbl_801D5964;
        part.unk18 = lbl_80409360;
        part.unk14 = lbl_80409360;
        part.unk1C = lbl_801A2CA4[0];
        part.special = &lbl_803EAD24[i * 3];
        part.unk30 = 0x80861A;
        part.unk28 = 0;
        part.unkC = 0;
        part.update = Boulder_Move;
        part.collide = PartCollide;
        part.kill = Boulder_Kill;
        part.unk8C = lbl_80408E9C;
        o = AddPart2(&part);
        if (o != 0) {
            lbl_803ED320[i] = o;
        }
    }
}

DEFINE_INTRO_UPDATE(IntroUpdate_800C5B9C, lbl_801A2CAC)
void KashyyykDUpdate(void)
{
    s32 o;
    s32 i;

    if (lbl_804091F8 != 0) {
        FinishForceCompleteLevel(0, 0, 1, lbl_801A2CA8[0]);
    } else if (IntroUpdate_800C5B9C(1, lbl_801A2CA8[0])) {
        NewCutScene(0x51);
    }
    if (lbl_8040A6A4 <= lbl_801A2CAC[0]) {
        if (lbl_803EAE44[0] == 0 || !(*(s32 *)(lbl_803EAE44[0] + 0x18) & 0x80)) {
            i = lbl_8040935C;
            o = lbl_803ED320[i];
            if (o == 0) {
                StartBoulder(i);
                lbl_8040935C++;
                if (lbl_8040935C == 3) {
                    lbl_8040935C = o;
                }
                lbl_8040A6A4 = lbl_801A2CB0[0];
            }
        }
    } else {
        lbl_8040A6A4 -= lbl_80408E9C;
    }
}

DEFINE_INTRO_UPDATE(IntroUpdate_800C6094, lbl_801A2D2C)

void TempleCUpdate(void)
{
    if (lbl_804091F8 != 0) {
        FinishForceCompleteLevel(0, 0, 1, lbl_801A2D2C[0]);
    } else if (IntroUpdate_800C6094(1, lbl_801A2D2C[0])) {
        NewCutScene(0x54);
    }
}

/* Temple_C exit: socks 10-13 (the far end) load Temple_Status (0x6E); elsewhere the side of
 * the spline picks Temple_B (0x6C) or Temple_Status. Chapter 6 has no outro level, so the
 * exit goes to the status level in story mode as well (Ellie: the story cutscene is played
 * at the end some other way). */
void TempleCAlwaysUpdate(void) {
    struct nuvec_s pos;
    struct sockposition_s sp;

    if ((AveragePlayerPos(&pos, &sp) != 0) && (sp.sock != -1)) {
        if ((sp.sock >= 10) && (sp.sock <= 13)) {
            lbl_804093B8 = 0x6E;
            return;
        }
        exit_by_spline(NULL, 0x6C, 0x6E);
    }
}

void VaderAStartCollapseStage(void)
{
    struct nuhspecial_s specials[100];
    s32 idx;
    void *loc;
    struct levelflags_s *p;
    s32 o;
    s32 n;
    s32 i;

    loc = (void *)lbl_80409410->unk2E8;
    p = AIPAthFindPathCnx(loc, *(s32 *)(*(s8 **)((s8 *)loc + 0xC) + 8), lbl_801A2D68, lbl_801A2D74, &idx);
    if (p != NULL) {
        u32 *f = p->flags;

        f[idx] |= 0x80000000;
    }
    o = FindObstacle((s32)lbl_80409410, (s32 *)lbl_801A2D80);
    if (o != 0) {
        SetObstacleChainPhase(lbl_80409410, *(s8 *)(o + 0x71), *(s8 *)(o + 0x72), 0);
        fn_80107A6C(o, 0);
    }
    lbl_802E0BBC[4] = FindForceObject(lbl_80409410, (s32 *)lbl_801A2D90, 0);
    lbl_802E0BBC[5] = FindForceObject(lbl_80409410, (s32 *)lbl_801A2D98, 0);
    lbl_802E0BBC[6] = FindForceObject(lbl_80409410, (s32 *)lbl_801A2DA0, 0);
    lbl_802E0BBC[7] = FindForceObject(lbl_80409410, (s32 *)lbl_801A2DA8, 0);
    *(s16 *)((s8 *)lbl_802E0BBC + 8) = 1;
    *(f32 *)((s8 *)lbl_802E0BBC + 4) = lbl_801D687C[0];
    SetAIMessage(lbl_80408F58, (s32 *)lbl_801A2D48, lbl_802E0BBC[0], lbl_801A2DB8[0]);
    n = NuSpecialFindMulti(lbl_80409410->unk1C0, specials, lbl_801A2DB0, 100, 0);
    for (i = 0; i < n; i++) {
        NuSpecialSetVisibility((s32 *)&specials[i], 0);
    }
}

void VaderAUpdate(void)
{
    s32 i;
    s32 o;
    f32 old;
    f32 wait;

    if (VA->surface != 0) {
        VA->surface = 0;
        for (i = 0; i < 8; i++) {
            if (gPlayer1Pointer[i] != 0 && *(s32 *)(gPlayer1Pointer[i] + 0x20C) < 0) {
                SetPlayerOnSurface((void *)gPlayer1Pointer[i], 1);
            }
        }
    }
    if (lbl_802E0BDC[0] != NULL && lbl_80409004 != NULL && *(s16 *)((s8 *)lbl_80409004 + 0x282) != -1) {
        *(struct nuvec_s *)((s8 *)lbl_802E0BDC[0] + 0x10) = *(struct nuvec_s *)((s8 *)lbl_80409004 + 0x1AC);
    }
    if (VA->stage != 0) {
        old = VA->timer;
        VA->timer = old - lbl_80408E9C;
        if (VA->stage <= 2) {
            for (i = 0; i < 4; i++) {
                if (VA->force[i] != 0 && (*(u16 *)(VA->force[i] + 0x20) & 1)) {
                    VA->hit = 1;
                    VA->timer += lbl_80409364;
                    VA->force[i] = 0;
                }
            }
            if (VA->timer < lbl_801D687C[VA->stage]) {
                o = 0;
                switch (VA->stage) {
                case 1:
                    o = FindObstacle((s32)lbl_80409410, (s32 *)lbl_801A2DBC);
                    break;
                do {
                case 2:
                    o = FindObstacle((s32)lbl_80409410, (s32 *)lbl_801A2DCC);
                    VA->timer = lbl_801A2DDC[0];
                    NuCameraGetViewMtx();
                    GameCameraMakeMiniCut2(lbl_801D6888, lbl_801D6894, lbl_801A2DE0[0], lbl_801A2DDC[0], lbl_801A2DE0[0], lbl_801A2DE4[0], 0, 1);
                    break;
                } while (0);
                }
                if (o != 0) {
                    SetObstacleChainPhase(lbl_80409410, *(s8 *)(o + 0x71), *(s8 *)(o + 0x72), 0);
                    fn_80107A6C(o, 0);
                }
                VA->stage++;
            }
            if (VA->hit != 0 || (VA->timer > lbl_801A2DE0[0] && (s32)old != (s32)VA->timer)) {
                TickTockSfx();
            }
        } else if (VA->timer <= lbl_801A2DE0[0]) {
            KillGameObject((s32)lbl_80409004, 2);
        }
    }
    wait = lbl_801A2DE0[0];
    switch (lbl_8040B060[0]) {
    case 0:
        if (levels_alldone(lbl_803EAEC4, 2)) {
            {
                s32 *pp = lbl_803EAEC4;

                do {
                    CompleteForceObjects(*pp);
                    pp++;
                } while ((s32)pp < (s32)&lbl_803EAEC4[2]);
            }
            if (wait <= lbl_801A2DE0[0]) {
                goto set2;
            }
            lbl_8040B060[0] = 1;
        }
        break;
    case 1:
        lbl_8040B0C8 += lbl_80408E9C;
        if (lbl_8040B0C8 >= wait) {
        set2:
            lbl_8040B060[0] = 2;
        }
        break;
    }
}

void VaderCInit(void)
{
    struct levelstate_c6900_s *ls;
    struct levelnames_c67b8_s names;
    s32 i;

    names = lbl_801A2E48;
    ls = &lbl_802E0BE4;
    memset((s32 *)ls, 0, sizeof(*ls));
    ls->unk0 = (void *)CheckAIMessage(lbl_80408F58, (s32 *)lbl_801A2E70, 0);
    ls->unk4 = (void *)AIPathFindLocator(lbl_80409410->unk2E8, lbl_801A2D3C);
    for (i = 0; i < 10; i++) {
        if (NuSpecialFind(lbl_80409410->unk1C0, (s32 *)&ls->unk8[i], (s32 *)names.name[i], 1) != 0) {
            NuSpecialGetInstanceix(&ls->unk8[i]);
            ls->unk80[i] = fn_8005A5F8();
        } else {
            ls->unk80[i] = -1;
        }
    }
    lbl_8040B16C = 0;
}

void VaderCUpdate(void)
{
    struct lbl_80409410_240_s *e;
    s32 i;
    s32 j;
    s16 id;
    void *p0;

    if (LS->unk0 != NULL && LS->unk0->unk28 == lbl_801A2E88[0] && LS->unk4 != NULL
        && lbl_80409004 != NULL && *(s16 *)((s8 *)lbl_80409004 + 0x282) != -1) {
        *(struct nuvec_s *)((s8 *)LS->unk4 + 0x10) = *(struct nuvec_s *)((s8 *)lbl_80409004 + 0x1AC);
        p0 = (void *)gPlayer1Pointer[0];
        for (i = 0; i < 10; i++) {
            void *p;
            if (p0 != NULL && LS->unk80[i] != -1 && *(u8 *)((s8 *)p0 + 0x285) != 0
                && *(s16 *)((s8 *)p0 + 0x282) == LS->unk80[i]
                && *(f32 *)((s8 *)p0 + 0x70) >= *(f32 *)((s8 *)*(void **)((s8 *)(*(s32 *)((s8 *)lbl_8040AE4C + 0x68) + *(s16 *)((s8 *)p0 + 0x282) * 0x6C) + 0x40) + 0x34)) {
                LS->unk94 |= 1;
            }
            p = (void *)gPlayer1Pointer[1];
            if (p != NULL && LS->unk80[i] != -1 && *(u8 *)((s8 *)p + 0x285) != 0
                && *(s16 *)((s8 *)p + 0x282) == LS->unk80[i]
                && *(f32 *)((s8 *)p + 0x70) >= *(f32 *)((s8 *)*(void **)((s8 *)(*(s32 *)((s8 *)lbl_8040AE4C + 0x68) + *(s16 *)((s8 *)p + 0x282) * 0x6C) + 0x40) + 0x34)) {
                LS->unk94 |= 2;
            }
        }
        if (lbl_802E0BE4.unk94 == 3) {
            LS->unk0->unk28 = lbl_801A2E8C[0];
            for (j = 0, e = lbl_80409410->unk240; j < lbl_80409410->unk244; j++, e++) {
                if (NuStrICmp((char *)e, lbl_801A2E7C) == 0) {
                    GoThroughDoor((s32)e, 1);
                    break;
                }
            }
        }
    }
}

void BonusBInit(void)
{
  s32 temp_r3;
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0)) = FindForceObject(lbl_80409410, lbl_801A2EA4, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 4)) = FindForceObject(lbl_80409410, lbl_801A2EA8, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 8)) = FindForceObject(lbl_80409410, lbl_801A2EAC, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0xC)) = FindForceObject(lbl_80409410, lbl_801A2EB0, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x10)) = FindForceObject(lbl_80409410, lbl_801A2EB4, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x14)) = FindForceObject(lbl_80409410, lbl_801A2EB8, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x18)) = FindForceObject(lbl_80409410, lbl_801A2EBC, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x1C)) = FindForceObject(lbl_80409410, lbl_801A2EC0, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x20)) = FindForceObject(lbl_80409410, lbl_801A2EC4, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x24)) = FindForceObject(lbl_80409410, lbl_801A2EC8, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x28)) = FindForceObject(lbl_80409410, lbl_801A2ECC, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x2C)) = FindForceObject(lbl_80409410, lbl_801A2ED0, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x30)) = FindForceObject(lbl_80409410, lbl_801A2ED4, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x34)) = FindForceObject(lbl_80409410, lbl_801A2ED8, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x38)) = FindForceObject(lbl_80409410, lbl_801A2EDC, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x3C)) = FindForceObject(lbl_80409410, lbl_801A2EE0, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x40)) = FindForceObject(lbl_80409410, lbl_801A2EE4, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x44)) = FindForceObject(lbl_80409410, lbl_801A2EE8, 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x48)) = FindForceObject(lbl_80409410, lbl_801A2EEC, 0);
  temp_r3 = FindForceObject(lbl_80409410, lbl_801A2EF0, 0);
  lbl_8040936C = (lbl_8040A6AC = 0);
  *((s32 *) (((s8 *) lbl_803EAEC4) + 0x4C)) = temp_r3;
  NuSpecialFind(*((s32 *) (((s8 *) lbl_80409410) + 0x1C0)), lbl_803ED350, lbl_801A2EF4, 1);
}

f32 AIParamToFloat(void *, char *);
void AIMoveInstruction(void *, void *, f32, void *, s32, f32);

static inline s32 boulder_has_cat(u8 *obj, u32 mask)
{
    u32 flags = *(u32 *)(*(u8 **)(obj + 0x64) + 4);
    u32 m = flags & mask;
    if (m == mask) {
        s16 id = *(s16 *)(obj + 0x1074);
        s32 skip;
        if (m == (u32)lbl_801D63A4[1] && id == 0x4A) {
            skip = 1;
        } else {
            u32 t = lbl_801D63A4[0];
            skip = 0;
            if (m == t) {
                skip = (id == 0x4A);
            }
        }
        if (skip == 0) {
            return 1;
        }
    }
    return 0;
}

s32 Action_BoulderSection(u8 *system, u8 *proc, u8 *packet, char **params, s32 paramCount, s32 firstTime)
{
    u8 *obj;
    u8 *nearest = NULL;
    s32 canAttack = 1;
    s32 i;
    f32 bestDistSq;
    struct nuvec_s diff;

    if (packet == NULL || *(u8 **)(packet + 0x50) == NULL || (obj = **(u8 ***)(packet + 0x50)) == NULL) {
        return 1;
    }
    if (firstTime != 0) {
        *(f32 *)(packet + 0xB8) = 1.0f;
        *(f32 *)(packet + 0xBC) = 1.0f;
        for (i = 0; i < paramCount; i++) {
            char *s = NuStrIStr(params[i], "boulder_range=");
            if (s != NULL) {
                *(f32 *)(packet + 0xB8) = AIParamToFloat(packet, s + 14);
            } else if ((s = NuStrIStr(params[i], "attack_time=")) != NULL) {
                *(f32 *)(packet + 0xBC) = AIParamToFloat(packet, s + 12);
            } else {
                *(f32 *)(packet + 0x134) = AIParamToFloat(proc, params[i]);
            }
        }
    }
    if (lbl_804091F8 != 0 &&
        !boulder_has_cat(obj, lbl_801D63A4[0]) &&
        !boulder_has_cat(obj, lbl_801D63A4[1]) &&
        !boulder_has_cat(obj, lbl_801D63A4[2])) {
        canAttack = 0;
        *(f32 *)(proc + 0x40) -= lbl_80408E9C;
        if (*(f32 *)(proc + 0x40) < 0.0f) {
            *(f32 *)(proc + 0x40) = 0.5f;
            *(u32 *)(*(u8 **)(*(u8 **)(obj + 0xEEC) + 0x61C) + 8) |= 0x100;
        }
    }
    *(u32 *)(obj + 0xF24) |= 0x10000000;
    bestDistSq = *(f32 *)(packet + 0xB8) * *(f32 *)(packet + 0xB8);
    for (i = 0; i < 3; i++) {
        if (lbl_803ED320[i] != 0) {
            f32 d = fn_8000CD08(obj + 0x90, lbl_803ED320[i] + 0x30, &diff);
            if (d < bestDistSq) {
                nearest = (u8 *)lbl_803ED320[i];
                bestDistSq = d;
            }
        }
    }
    if (nearest != NULL) {
        *(u8 **)(packet + 0x19C) = nearest + 0x30;
        if (canAttack != 0) {
            *(u32 *)(*(u8 **)(*(u8 **)(obj + 0xEEC) + 0x61C) + 8) |= 0x40;
        }
    } else {
        u8 *p = *(u8 **)(*(u8 **)(system + 0x1380) + 4);
        AIMoveInstruction(packet, p + 0x124, *(f32 *)(p + 0x9C), p + 0x10C, 1, *(f32 *)(packet + 0x134));
    }
    return 0;
}

/* Retail .rodata 0x801A2CE0..0x801A2DF8 (stripped/unmatched pool). */
static const u32 unk_801A2CE0[70] = {
    0x666F7263, 0x655F656E,
    0x64000000, 0x6461726B, 0x5F70756C, 0x6C6F7574, 0, 0x6461726B, 0x5F70756C, 0x6C6F7574,
    0x31000000, 0x6461726B, 0x5F70756C, 0x6C6F7574, 0x32000000, 0x6461726B, 0x5F70756C, 0x6C6F7574,
    0x33000000, 0, 0x6269675F, 0x62616C6C, 0x5F613400, 0x4269676A, 0x756D705F, 0x30000000,
    0x496E436F, 0x6E74726F, 0x6C526F6F, 0x6D000000, 0x626F6C74, 0x5F310000, 0x626F6C74, 0x5F320000,
    0x426C6F63, 0x6B315F61, 0, 0x426C6F63, 0x6B315F62, 0, 0x726F6F66, 0x5F636F6C,
    0x61707365, 0x31000000, 0x70726F70, 0x5F320000, 0x70726F70, 0x5F340000, 0x70726F70, 0x5F360000,
    0x70726F70, 0x5F380000, 0x776F6262, 0x6C650000, 0x3F800000, 0x726F6F66, 0x5F636F6C, 0x61707365,
    0x32000000, 0x726F6F66, 0x5F636F6C, 0x61707365, 0x33000000, 0x40000000, 0, 0x3F000000,
    0x56616465, 0x7242436F, 0x6D706C65, 0x74650000,
};

/* Retail .rodata 0x801A2DF8..0x801A2E70 (rock1..rock11 strings and pointer table). */
static const char unk_801A2DF8[8] __attribute__((section(".rodata"))) = "rock1";
static const char unk_801A2E00[8] __attribute__((section(".rodata"))) = "rock2";
static const char unk_801A2E08[8] __attribute__((section(".rodata"))) = "rock3";
static const char unk_801A2E10[8] __attribute__((section(".rodata"))) = "rock4";
static const char unk_801A2E18[8] __attribute__((section(".rodata"))) = "rock5";
static const char unk_801A2E20[8] __attribute__((section(".rodata"))) = "rock6";
static const char unk_801A2E28[8] __attribute__((section(".rodata"))) = "rock7";
static const char unk_801A2E30[8] __attribute__((section(".rodata"))) = "rock8";
static const char unk_801A2E38[8] __attribute__((section(".rodata"))) = "rock10";
static const char unk_801A2E40[8] __attribute__((section(".rodata"))) = "rock11";
static const char * const unk_801A2E48[10] = {
    unk_801A2DF8, unk_801A2E00, unk_801A2E08, unk_801A2E10, unk_801A2E18,
    unk_801A2E20, unk_801A2E28, unk_801A2E30, unk_801A2E38, unk_801A2E40,
};

/* Retail .rodata 0x801A2E70..0x801A2F3C (stripped/unmatched pool). */
static const u32 unk_801A2E70[51] = {
    0x46696E61, 0x6C466967, 0x68740000, 0x646F6F72, 0x5F666967, 0x68740000, 0, 0x3F800000,
    0x426F6E75, 0x734C6576, 0x656C436F, 0x6D706C65, 0x74650000, 0x4C5F3100, 0x4C5F3200, 0x4C5F3300,
    0x4C5F3400, 0x4C5F3500, 0x455F3100, 0x455F3200, 0x455F3300, 0x455F3400, 0x455F3500, 0x475F3100,
    0x475F3200, 0x475F3300, 0x475F3400, 0x475F3500, 0x4F5F3100, 0x4F5F3200, 0x4F5F3300, 0x4F5F3400,
    0x4F5F3500, 0x4C45474F, 0x5F706F70, 0, 0x3F800000, 0x4F555453, 0x49444500, 0x45504953,
    0x4F44455F, 0x33000000, 0x45504953, 0x4F44455F, 0x32000000, 0x45504953, 0x4F44455F, 0x31000000,
    0x4D41494E, 0x524F4F4D, 0,
};

struct MapEMsg {
    u8 pad0[0x28];
    f32 val;
};

struct MapEState {
    void *areas[5];
    void *paths[5];
    u8 pad28[0x28];
    s16 curRoom;
    s16 spawnCount;
    s16 tableCount;
    s16 pad56;
    f32 f58;
    void *partner;
    void *f60;
    void *caller;
    struct MapEMsg *roomMsg;
    s32 f6c;
    s32 ids[4];
    s32 vals[4];
    void *tables[8];
};

struct MapEPathNode {
    u8 pad0[4];
    struct nuvec_s pos;
    u8 pad10[0x48];
};

struct MapEPathEdge {
    u8 a;
    u8 b;
    u8 pad2[0x26];
};

struct MapEPath {
    u8 pad0[0x12];
    u16 edgeCount;
    u8 pad14[0x64];
    struct MapEPathNode *nodes;
    struct MapEPathEdge *edges;
};

struct MapEAISys {
    u8 pad0[0xC];
    struct {
        u8 pad0[8];
        struct MapEPath *path;
    } *curPath;
};

extern s32 lbl_801D68CC[];
extern char lbl_801A2FA8[];
s32 CheckPosAIArea(void *, s32, f32);
s32 AISysSetLevelPath(void *, void *);
void AISysCharacterSetPath(void *, void *);
u32 NuRandInt(void);
u8 *AddDynamicCreature(s32, void *, u32, char *, s32, s32, s32);

static inline void MapE_GetRandomPos(struct nuvec_s *out)
{
    struct MapEPath *path = ((struct MapEAISys *)lbl_80409410->unk2E8)->curPath->path;
    if (path->edgeCount != 0) {
        struct MapEPathEdge *edge = &path->edges[NuRandInt() % path->edgeCount];
        struct nuvec_s *pa = &path->nodes[edge->a].pos;
        struct nuvec_s *pb = &path->nodes[edge->b].pos;
        NuVecSub(out, pb, pa);
        NuVecScale(out, out, fn_8000C038());
        NuVecAdd(out, out, pa);
    }
}

extern MAP_AI map_ai asm("lbl_803ED35C");
extern AIMESSAGESYS_s *aimessagesys asm("lbl_80408F58");
extern AIMESSAGE_s *SetAIMessage_(AIMESSAGESYS_s *messages, char *name, float value,
    AIMESSAGE_s *message) asm("SetAIMessage");
extern char *map_areas[5] asm("lbl_801D68B8");
extern AIPATH_s *AISysFindPath(aisys_s *system, char *name);

void InitMapAI(void) {
    char name[32];
    int i;
    int j;

    memset(&map_ai, 0, sizeof(map_ai));
    for (i = 0; i < 5; i++) {
        map_ai.areas[i] = AISysFindArea_(WORLD->aisys, map_areas[i]);
        map_ai.paths[i] = AISysFindPath(WORLD->aisys, map_areas[i]);
        for (j = 0; j < 2; j++) {
            sprintf(name, "%s_%d", map_areas[i], j);
            map_ai.locators[i][j] = AIPathFindLocator_(WORLD->aisys, name);
        }
    }
    map_ai.area = -1;
    map_ai.area_message = SetAIMessage_(aimessagesys, "Area", 0.0f, 0);
    map_ai.serving_message = SetAIMessage_(aimessagesys, "ServingCustomer", 0.0f, 0);
    map_ai.counter_count = 0;
    for (i = 0; i < 4; i++) {
        sprintf(name, "CounterA_%d", i);
        map_ai.counters[0][i] = AIPathFindLocator_(WORLD->aisys, name);
        sprintf(name, "CounterB_%d", i);
        map_ai.counters[1][i] = AIPathFindLocator_(WORLD->aisys, name);
        if (!map_ai.counters[0][i] || !map_ai.counters[1][i]) {
            break;
        }
        map_ai.counter_count++;
    }
    map_ai.table_count = 0;
    for (i = 0; i < 8; i++) {
        map_ai.tables[i] = 0;
    }
}

/* Retail .rodata 0x801A2F78..0x801A2FA8 (stripped/unmatched pool). */
static const u32 unk_801A2F78[12] = {
    0x5461626C, 0x655F0000, 0x436F756E, 0x74657241, 0x5F000000, 0x4D61696E, 0x526F6F6D, 0x5F426569,
    0x6E675365, 0x72766564, 0, 0x3F800000,
};

extern APICHARACTERSYS *apicharsys asm("lbl_80408DF0");
extern void MapEKilledCallback_(void) asm("MapEKilledCallback");
extern unsigned int NuRandInt_(void) asm("NuRandInt");
extern int n_map_area_characters[5] asm("lbl_801D68CC");
extern float map_ai_create_time asm("lbl_8040937C");
extern void MapEGoneThroughDoor_(void) asm("MapEGoneThroughDoor");
extern int map_character_ready asm("lbl_80409080");
extern void SetLevelSfxBits(worldinfo_s *world);
extern int HIGHGAMEOBJECT asm("lbl_8040B058");
extern GameObject_s *Obj asm("lbl_80409430");

static inline int MapEGetRandomCharacter(short *table) {
    int list[CHARACTER_COUNT];
    int count = 0;
    int i;

    for (i = 0; i < CHARACTER_COUNT; i++) {
        if (table[i] != -1) {
            list[count++] = i;
        }
    }
    return count ? list[NuRandInt_() % count] : -1;
}

static inline void MapEMakeListCharactersAvailable(short *table) {
    GameObject_s *character;
    int i;

    for (i = 0; i < CHARACTER_COUNT; i++) {
        table[i] = apicharsys->indices[i];
    }
    character = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; i++, character++) {
        if (character->api.exists) {
            table[character->character_id] = -1;
        }
    }
    table[CHAR_DEXTER] = -1;
    table[CHAR_SAUCER] = -1;
    table[CHAR_TRAININGREMOTE] = -1;
    table[CHAR_DESTROYER] = -1;
    table[CHAR_WA7] = -1;
}

void UpdateMapAI(void) {
    short table[CHARACTER_COUNT];
    GameObject_s *character;
    AILOCATOR_s *place;
    int side;
    int i;
    int number;

    if (map_character_ready != -1) {
        SetLevelSfxBits(WORLD);
        map_character_ready = -1;
    }
    if (map_ai.area == -1) {
        MapEGoneThroughDoor_();
    }

    map_ai.create_time += FRAMETIME;
    if (map_ai.create_time > map_ai_create_time && n_map_area_characters[map_ai.area] > map_ai.character_count) {
        map_ai.create_time = 0.0f;
        MapEMakeListCharactersAvailable(table);
        number = MapEGetRandomCharacter(table);
        if (number != -1) {
            if (map_ai.area == MAPROOM_MAIN) {
                place = map_ai.locators[map_ai.area][0];
            } else {
                side = NuRandInt_() & 1;
                for (i = 0; i < 2; i++) {
                    place = map_ai.locators[map_ai.area][(i + side) % 2];
                    if (place) {
                        break;
                    }
                }
            }
            if (place) {
                character = AddDynamicCreature_(number, &place->position, place->yaw, "party", 0, 0, 0);
                if (character) {
                    character->killed_callback = MapEKilledCallback_;
                    map_ai.character_count++;
                }
            }
        }
    }

    if (map_ai.area == MAPROOM_MAIN) {
        if (!map_ai.dexter && apicharsys->indices[CHAR_DEXTER] != -1) {
            place = AIPathFindLocator_(WORLD->aisys, "Dexter_Origin");
            if (place) {
                map_ai.dexter = AddDynamicCreature_(CHAR_DEXTER, &place->position, place->yaw, "dexter", &place->place,
                    0, 0);
            }
        }
        if (!map_ai.waitress && apicharsys->indices[CHAR_WA7] != -1) {
            place = map_ai.locators[0][1];
            if (place) {
                map_ai.waitress = AddDynamicCreature_(CHAR_WA7, &place->position, place->yaw, "waitress", &place->place,
                    0, 0);
            }
        }
        if (!map_ai.serving_message || map_ai.serving_message->value == 0.0f) {
            map_ai.customer = 0;
        }
    }
}

void MapEGoneThroughDoor(void)
{
    struct nuvec_s pos;
    s16 avail[0x85];
    char buf[0x20];
    s32 room = -1;
    s32 i;
    s32 j;
    u8 *obj;

    for (i = 0; i < 5; i++) {
        if (CheckPosAIArea(((struct MapEState *)lbl_803ED35C)->areas[i], lbl_803E8284[*(s8 *)((u8 *)lbl_80409004 + 0x284)], 0.0f) != 0) {
            room = i;
            break;
        }
    }
    if (room == -1) {
        return;
    }
    if (room == ((struct MapEState *)lbl_803ED35C)->curRoom) {
        return;
    }
    ((struct MapEState *)lbl_803ED35C)->curRoom = room;

    {
        s16 *av = avail;
        if (((struct MapEState *)lbl_803ED35C)->paths[(s16)room] != NULL) {
            if (AISysSetLevelPath((void *)lbl_80409410->unk2E8, ((struct MapEState *)lbl_803ED35C)->paths[(s16)room]) != 0) {
                for (i = 0; i < 8; i++) {
                    obj = (u8 *)gPlayer1Pointer[i];
                    if (obj != NULL && *(s32 *)(obj + 0x20C) < 0) {
                        AISysCharacterSetPath(obj + 0x2A0, ((struct MapEAISys *)lbl_80409410->unk2E8)->curPath->path);
                        AISysGetCharacterPathPos((void *)lbl_80409410->unk2E8, obj, obj + 0x2A0, 0xFF, *(s8 *)(obj + 0x285));
                    }
                }
            }
        }

        for (i = 0; i < 0x85; i++) {
            av[i] = (*(s16 **)((u8 *)lbl_80408DF0 + 0x1C))[i];
        }
        {
            s32 k;
            u8 *c = (u8 *)lbl_80409430;
            for (k = 0; k < lbl_8040B058; k++, c += 0x1098) {
                if (*(s32 *)(c + 0x20C) < 0) {
                    av[*(s16 *)(c + 0x1074)] = -1;
                }
            }
        }
        av[0x6A] = -1;
        av[0x49] = -1;
        av[0x5E] = -1;
        av[1] = -1;
        av[0x7F] = -1;

        obj = (u8 *)lbl_80409430;
        for (i = 0; i < lbl_8040B058; i++, obj += 0x1098) {
            if (*(s32 *)(obj + 0x20C) < 0 && *(s8 *)(obj + 0x284) == -1 && *(u8 *)(obj + 0x346) == 0xFF) {
                *(s32 *)(obj + 0xEF4) = 0;
                RemoveGameObject(obj);
            }
        }

        ((struct MapEState *)lbl_803ED35C)->spawnCount = 0;
        ((struct MapEState *)lbl_803ED35C)->partner = NULL;
        ((struct MapEState *)lbl_803ED35C)->f60 = NULL;
        ((struct MapEState *)lbl_803ED35C)->caller = NULL;
        SetAIMessage(lbl_80408F58, (char *)lbl_801A2F4C, ((struct MapEState *)lbl_803ED35C)->f6c, 0.0f);

        for (i = 0; i < lbl_801D68CC[((struct MapEState *)lbl_803ED35C)->curRoom]; i++) {
            s32 pool[0x85];
            s32 *pp = pool;
            s32 n = 0;
            s32 chosen;
            for (j = 0; j < 0x85; j++) {
                if (av[j] != -1) {
                    pp[n++] = j;
                }
            }
            if (n != 0) {
                chosen = pool[NuRandInt() % (u32)n];
            } else {
                chosen = -1;
            }
            if (chosen == -1) {
                break;
            }
            MapE_GetRandomPos(&pos);
            obj = AddDynamicCreature(chosen, &pos, NuRandInt() & 0xFFFF, lbl_801A2FA8, 0, 0, 0);
            if (obj != NULL) {
                *(void (**)(void))(obj + 0xEF4) = MapEKilledCallback;
                *(u32 *)(obj + 0x105C) |= 1;
                {
                    s16 *ep = &av[chosen];
                    *ep = -1;
                }
                ((struct MapEState *)lbl_803ED35C)->spawnCount++;
            }
        }
    }

    if (((struct MapEState *)lbl_803ED35C)->roomMsg != NULL) {
        ((struct MapEState *)lbl_803ED35C)->roomMsg->val = (f32)((struct MapEState *)lbl_803ED35C)->curRoom;
    }
    ((struct MapEState *)lbl_803ED35C)->tableCount = 0;
    for (i = 0; i < 8; i++) {
        if (((struct MapEState *)lbl_803ED35C)->curRoom != 0) {
            sprintf(buf, "Table%d_%d", ((struct MapEState *)lbl_803ED35C)->curRoom, i);
        } else {
            sprintf(buf, "Table_%d", i);
        }
        ((struct MapEState *)lbl_803ED35C)->tables[i] = AIPathFindLocator(lbl_80409410->unk2E8, (s32 *)buf);
        if (((struct MapEState *)lbl_803ED35C)->tables[i] == NULL) {
            break;
        }
        ((struct MapEState *)lbl_803ED35C)->tableCount++;
    }
}

/* Retail .rodata 0x801A3000..0x801A455C (stripped/unmatched pool). */
static const u32 unk_801A3000[1363] = {
    0x5F6F6666, 0,
    0x5F6F6E00, 0x65703100, 0x65703200, 0x65703300, 0x6C6F636B, 0x5F325F6F, 0x66660000, 0x6C6F636B,
    0x5F325F6F, 0x6E000000, 0x6C6F636B, 0x5F335F6F, 0x66660000, 0x6C6F636B, 0x5F335F6F, 0x6E000000,
    0x66616465, 0x5F77696E, 0x646F7731, 0, 0x66616465, 0x5F77696E, 0x646F7732, 0,
    0x66616465, 0x5F77696E, 0x646F7733, 0, 0x40400000, 0x6A756B65, 0x626F7831, 0,
    0x3F800000, 0, 0xBDCCCCCD, 0x28257329, 0, 0x25692F25, 0x69000000, 0x40000000,
    0, 0x40200000, 0x40F00000, 0x3F800000, 0x41000000, 0x3F000000, 0x43000000, 0x3F4CCCCD,
    0x3FD9999A, 0x46800000, 0x73746174, 0x75730000, 0x63726564, 0x69747300, 0x7469746C, 0x65730000,
    0x4D61705F, 0x45000000, 0x4D61705C, 0x4D61705F, 0x45000000, 0x426F6E75, 0x735F5374, 0x61747573,
    0, 0x426F6E75, 0x735C426F, 0x6E75735F, 0x53746174, 0x75730000, 0x426F6E75, 0x735F4200,
    0x426F6E75, 0x735C426F, 0x6E75735F, 0x42000000, 0x426F6E75, 0x735F4100, 0x426F6E75, 0x735C426F,
    0x6E75735F, 0x41000000, 0x426F6E75, 0x735F496E, 0x74726F00, 0x426F6E75, 0x735C426F, 0x6E75735F,
    0x496E7472, 0x6F000000, 0x4570335F, 0x456E6469, 0x6E675F56, 0x61646572, 0, 0x4570335F,
    0x456E6469, 0x6E675F4D, 0x75737461, 0x66617200, 0x4570335F, 0x456E6469, 0x6E675F4D, 0x65646963,
    0x526F6F6D, 0, 0x65706973, 0x6F64655F, 0x6969695C, 0x456E6469, 0x6E670000, 0x56616465,
    0x725F5374, 0x61747573, 0, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F,
    0x30375C56, 0x61646572, 0x5F537461, 0x74757300, 0x56616465, 0x725F4300, 0x65706973, 0x6F64655F,
    0x6969695C, 0x63686170, 0x7465725F, 0x30375C56, 0x61646572, 0x5F430000, 0x56616465, 0x725F4200,
    0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30375C56, 0x61646572, 0x5F420000,
    0x56616465, 0x725F4100, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30375C56,
    0x61646572, 0x5F410000, 0x56616465, 0x725F496E, 0x74726F00, 0x65706973, 0x6F64655F, 0x6969695C,
    0x63686170, 0x7465725F, 0x30375C56, 0x61646572, 0x5F496E74, 0x726F0000, 0x54656D70, 0x6C655F53,
    0x74617475, 0x73000000, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30365C54,
    0x656D706C, 0x655F5374, 0x61747573, 0, 0x54656D70, 0x6C655F43, 0, 0x65706973,
    0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30365C54, 0x656D706C, 0x655F4300, 0x54656D70,
    0x6C655F42, 0, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30365C54,
    0x656D706C, 0x655F4200, 0x54656D70, 0x6C655F41, 0, 0x65706973, 0x6F64655F, 0x6969695C,
    0x63686170, 0x7465725F, 0x30365C54, 0x656D706C, 0x655F4100, 0x54656D70, 0x6C655F49, 0x6E74726F,
    0x32000000, 0x54656D70, 0x6C655F49, 0x6E74726F, 0, 0x65706973, 0x6F64655F, 0x6969695C,
    0x63686170, 0x7465725F, 0x30365C54, 0x656D706C, 0x655F496E, 0x74726F00, 0x4B617368, 0x7979796B,
    0x5F537461, 0x74757300, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30355C4B,
    0x61736879, 0x79796B5F, 0x53746174, 0x75730000, 0x4B617368, 0x7979796B, 0x5F440000, 0x65706973,
    0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30355C4B, 0x61736879, 0x79796B5F, 0x44000000,
    0x4B617368, 0x7979796B, 0x5F430000, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F,
    0x30355C4B, 0x61736879, 0x79796B5F, 0x43000000, 0x4B617368, 0x7979796B, 0x5F420000, 0x65706973,
    0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30355C4B, 0x61736879, 0x79796B5F, 0x42000000,
    0x4B617368, 0x7979796B, 0x5F410000, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F,
    0x30355C4B, 0x61736879, 0x79796B5F, 0x41000000, 0x47726965, 0x766F7573, 0x5F537461, 0x74757300,
    0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30345C47, 0x72696576, 0x6F75735F,
    0x53746174, 0x75730000, 0x47726965, 0x766F7573, 0x5F410000, 0x65706973, 0x6F64655F, 0x6969695C,
    0x63686170, 0x7465725F, 0x30345C47, 0x72696576, 0x6F75735F, 0x41000000, 0x43727569, 0x7365725F,
    0x53746174, 0x75730000, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30325C43,
    0x72756973, 0x65725F53, 0x74617475, 0x73000000, 0x43727569, 0x7365725F, 0x4F757472, 0x6F320000,
    0x43727569, 0x7365725F, 0x4F757472, 0x6F310000, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170,
    0x7465725F, 0x30325C43, 0x72756973, 0x65725F4F, 0x7574726F, 0, 0x43727569, 0x7365725F,
    0x47000000, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30325C43, 0x72756973,
    0x65725F47, 0, 0x43727569, 0x7365725F, 0x46000000, 0x65706973, 0x6F64655F, 0x6969695C,
    0x63686170, 0x7465725F, 0x30325C43, 0x72756973, 0x65725F46, 0, 0x43727569, 0x7365725F,
    0x45000000, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30325C43, 0x72756973,
    0x65725F45, 0, 0x43727569, 0x7365725F, 0x44000000, 0x65706973, 0x6F64655F, 0x6969695C,
    0x63686170, 0x7465725F, 0x30325C43, 0x72756973, 0x65725F44, 0, 0x43727569, 0x7365725F,
    0x43000000, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30325C43, 0x72756973,
    0x65725F43, 0, 0x43727569, 0x7365725F, 0x42000000, 0x65706973, 0x6F64655F, 0x6969695C,
    0x63686170, 0x7465725F, 0x30325C43, 0x72756973, 0x65725F42, 0, 0x43727569, 0x7365725F,
    0x41000000, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30325C43, 0x72756973,
    0x65725F41, 0, 0x446F6766, 0x69676874, 0x5F537461, 0x74757300, 0x65706973, 0x6F64655F,
    0x6969695C, 0x63686170, 0x7465725F, 0x30315C44, 0x6F676669, 0x6768745F, 0x53746174, 0x75730000,
    0x446F6766, 0x69676874, 0x5F410000, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F,
    0x30315C44, 0x6F676669, 0x6768745F, 0x41000000, 0x4570325F, 0x456E6469, 0x6E673200, 0x4570325F,
    0x456E6469, 0x6E673100, 0x65706973, 0x6F64655F, 0x69695C45, 0x6E64696E, 0x67000000, 0x446F6F6B,
    0x755F5374, 0x61747573, 0, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30,
    0x375C446F, 0x6F6B755F, 0x53746174, 0x75730000, 0x446F6F6B, 0x755F4F75, 0x74726F00, 0x65706973,
    0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x375C446F, 0x6F6B755F, 0x4F757472, 0x6F000000,
    0x446F6F6B, 0x755F4300, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x375C446F,
    0x6F6B755F, 0x43000000, 0x446F6F6B, 0x755F4200, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074,
    0x65725F30, 0x375C446F, 0x6F6B755F, 0x42000000, 0x446F6F6B, 0x755F496E, 0x74726F00, 0x65706973,
    0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x375C446F, 0x6F6B755F, 0x496E7472, 0x6F000000,
    0x47756E73, 0x6869705F, 0x53746174, 0x75730000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074,
    0x65725F30, 0x365C4775, 0x6E736869, 0x705F5374, 0x61747573, 0, 0x47756E73, 0x6869705F,
    0x42000000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x365C4775, 0x6E736869,
    0x705F4200, 0x47756E73, 0x6869705F, 0x41000000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074,
    0x65725F30, 0x365C4775, 0x6E736869, 0x705F4100, 0x4A656469, 0x5F537461, 0x74757300, 0x65706973,
    0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x355C4A65, 0x64695F53, 0x74617475, 0x73000000,
    0x4A656469, 0x5F4F7574, 0x726F0000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30,
    0x355C4A65, 0x64695F4F, 0x7574726F, 0, 0x4A656469, 0x5F420000, 0x65706973, 0x6F64655F,
    0x69695C63, 0x68617074, 0x65725F30, 0x355C4A65, 0x64695F42, 0, 0x4A656469, 0x5F496E74,
    0x726F0000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x355C4A65, 0x64695F49,
    0x6E74726F, 0, 0x46616374, 0x6F72795F, 0x53746174, 0x75730000, 0x65706973, 0x6F64655F,
    0x69695C63, 0x68617074, 0x65725F30, 0x345C4661, 0x63746F72, 0x795F5374, 0x61747573, 0,
    0x46616374, 0x6F72795F, 0x47000000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30,
    0x345C4661, 0x63746F72, 0x795F4700, 0x46616374, 0x6F72795F, 0x46000000, 0x65706973, 0x6F64655F,
    0x69695C63, 0x68617074, 0x65725F30, 0x345C4661, 0x63746F72, 0x795F4600, 0x46616374, 0x6F72795F,
    0x45000000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x345C4661, 0x63746F72,
    0x795F4500, 0x46616374, 0x6F72795F, 0x44000000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074,
    0x65725F30, 0x345C4661, 0x63746F72, 0x795F4400, 0x46616374, 0x6F72795F, 0x42000000, 0x65706973,
    0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x345C4661, 0x63746F72, 0x795F4200, 0x46616374,
    0x6F72795F, 0x41000000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x345C4661,
    0x63746F72, 0x795F4100, 0x46616374, 0x6F72795F, 0x496E7472, 0x6F330000, 0x46616374, 0x6F72795F,
    0x496E7472, 0x6F320000, 0x46616374, 0x6F72795F, 0x496E7472, 0x6F310000, 0x65706973, 0x6F64655F,
    0x69695C63, 0x68617074, 0x65725F30, 0x345C4661, 0x63746F72, 0x795F496E, 0x74726F00, 0x4B616D69,
    0x6E6F5F53, 0x74617475, 0x73000000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30,
    0x325C4B61, 0x6D696E6F, 0x5F537461, 0x74757300, 0x4B616D69, 0x6E6F5F4F, 0x7574726F, 0x32000000,
    0x4B616D69, 0x6E6F5F4F, 0x7574726F, 0x31000000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074,
    0x65725F30, 0x325C4B61, 0x6D696E6F, 0x5F4F7574, 0x726F0000, 0x4B616D69, 0x6E6F5F46, 0,
    0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x325C4B61, 0x6D696E6F, 0x5F460000,
    0x4B616D69, 0x6E6F5F45, 0, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30,
    0x325C4B61, 0x6D696E6F, 0x5F450000, 0x4B616D69, 0x6E6F5F44, 0, 0x65706973, 0x6F64655F,
    0x69695C63, 0x68617074, 0x65725F30, 0x325C4B61, 0x6D696E6F, 0x5F440000, 0x4B616D69, 0x6E6F5F43,
    0, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x325C4B61, 0x6D696E6F,
    0x5F430000, 0x4B616D69, 0x6E6F5F41, 0, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074,
    0x65725F30, 0x325C4B61, 0x6D696E6F, 0x5F410000, 0x4B616D69, 0x6E6F5F49, 0x6E74726F, 0x32000000,
    0x4B616D69, 0x6E6F5F49, 0x6E74726F, 0x31000000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074,
    0x65725F30, 0x325C4B61, 0x6D696E6F, 0x5F496E74, 0x726F0000, 0x45706973, 0x6F646531, 0x456E6469,
    0x6E675F41, 0, 0x65706973, 0x6F64655F, 0x695C456E, 0x64696E67, 0, 0x4D61756C,
    0x5F537461, 0x74757300, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3037, 0x5C4D6175,
    0x6C5F5374, 0x61747573, 0, 0x4D61756C, 0x5F460000, 0x65706973, 0x6F64655F, 0x695C6368,
    0x61707465, 0x725F3037, 0x5C4D6175, 0x6C5F4600, 0x4D61756C, 0x5F450000, 0x65706973, 0x6F64655F,
    0x695C6368, 0x61707465, 0x725F3037, 0x5C4D6175, 0x6C5F4500, 0x4D61756C, 0x5F440000, 0x65706973,
    0x6F64655F, 0x695C6368, 0x61707465, 0x725F3037, 0x5C4D6175, 0x6C5F4400, 0x4D61756C, 0x5F420000,
    0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3037, 0x5C4D6175, 0x6C5F4200, 0x4D61756C,
    0x5F410000, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3037, 0x5C4D6175, 0x6C5F4100,
    0x44617274, 0x684D6175, 0x6C5F496E, 0x74726F00, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465,
    0x725F3037, 0x5C4D6175, 0x6C5F496E, 0x74726F00, 0x52657461, 0x6B655F53, 0x74617475, 0x73000000,
    0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3035, 0x5C526574, 0x616B655F, 0x53746174,
    0x75730000, 0x52657461, 0x6B655F4F, 0x7574726F, 0, 0x65706973, 0x6F64655F, 0x695C6368,
    0x61707465, 0x725F3035, 0x5C526574, 0x616B655F, 0x4F757472, 0x6F000000, 0x52657461, 0x6B655F47,
    0, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3035, 0x5C526574, 0x616B655F,
    0x47000000, 0x52657461, 0x6B655F46, 0, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465,
    0x725F3035, 0x5C526574, 0x616B655F, 0x46000000, 0x52657461, 0x6B655F45, 0, 0x65706973,
    0x6F64655F, 0x695C6368, 0x61707465, 0x725F3035, 0x5C526574, 0x616B655F, 0x45000000, 0x52657461,
    0x6B655F44, 0, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3035, 0x5C526574,
    0x616B655F, 0x44000000, 0x52657461, 0x6B655F42, 0, 0x65706973, 0x6F64655F, 0x695C6368,
    0x61707465, 0x725F3035, 0x5C526574, 0x616B655F, 0x42000000, 0x52657461, 0x6B655F41, 0,
    0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3035, 0x5C526574, 0x616B655F, 0x41000000,
    0x52657461, 0x6B655F49, 0x6E74726F, 0x33000000, 0x52657461, 0x6B655F49, 0x6E74726F, 0x32000000,
    0x52657461, 0x6B655F49, 0x6E74726F, 0x31000000, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465,
    0x725F3035, 0x5C526574, 0x616B655F, 0x496E7472, 0x6F000000, 0x506F6452, 0x6163655F, 0x53746174,
    0x75730000, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3034, 0x5C506F64, 0x52616365,
    0x5F537461, 0x74757300, 0x506F6452, 0x6163655F, 0x4F757472, 0x6F320000, 0x506F6452, 0x6163655F,
    0x4F757472, 0x6F310000, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3034, 0x5C506F64,
    0x52616365, 0x5F4F7574, 0x726F0000, 0x506F6452, 0x6163655F, 0x41000000, 0x65706973, 0x6F64655F,
    0x695C6368, 0x61707465, 0x725F3034, 0x5C506F64, 0x52616365, 0x5F410000, 0x506F6452, 0x6163655F,
    0x43000000, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3034, 0x5C506F64, 0x52616365,
    0x5F430000, 0x506F6452, 0x6163655F, 0x42000000, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465,
    0x725F3034, 0x5C506F64, 0x52616365, 0x5F420000, 0x506F6452, 0x6163655F, 0x496E7472, 0x6F000000,
    0x506F6452, 0x6163655F, 0x41727269, 0x76616C34, 0, 0x506F6452, 0x6163655F, 0x41727269,
    0x76616C33, 0, 0x506F6452, 0x6163655F, 0x41727269, 0x76616C31, 0, 0x65706973,
    0x6F64655F, 0x695C6368, 0x61707465, 0x725F3034, 0x5C506F64, 0x52616365, 0x5F496E74, 0x726F0000,
    0x52657363, 0x75655F53, 0x74617475, 0x73000000, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465,
    0x725F3033, 0x5C526573, 0x6375655F, 0x53746174, 0x75730000, 0x52657363, 0x75655F4F, 0x7574726F,
    0, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3033, 0x5C526573, 0x6375655F,
    0x4F757472, 0x6F000000, 0x52657363, 0x75655F45, 0, 0x65706973, 0x6F64655F, 0x695C6368,
    0x61707465, 0x725F3033, 0x5C526573, 0x6375655F, 0x45000000, 0x52657363, 0x75655F43, 0,
    0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3033, 0x5C526573, 0x6375655F, 0x43000000,
    0x52657363, 0x75655F42, 0, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3033,
    0x5C526573, 0x6375655F, 0x42000000, 0x52657363, 0x75655F41, 0, 0x65706973, 0x6F64655F,
    0x695C6368, 0x61707465, 0x725F3033, 0x5C526573, 0x6375655F, 0x41000000, 0x52657363, 0x75655F49,
    0x6E74726F, 0x34000000, 0x52657363, 0x75655F49, 0x6E74726F, 0x32000000, 0x52657363, 0x75655F49,
    0x6E74726F, 0x31000000, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3033, 0x5C526573,
    0x6375655F, 0x496E7472, 0x6F000000, 0x47756E67, 0x616E5F53, 0x74617475, 0x73000000, 0x65706973,
    0x6F64655F, 0x695C6368, 0x61707465, 0x725F3032, 0x5C47756E, 0x67616E5F, 0x53746174, 0x75730000,
    0x47756E67, 0x616E5F4F, 0x7574726F, 0x32000000, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465,
    0x725F3032, 0x5C47756E, 0x67616E5F, 0x4F757472, 0x6F000000, 0x47756E67, 0x616E5F45, 0,
    0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3032, 0x5C47756E, 0x67616E5F, 0x45000000,
    0x47756E67, 0x616E5F43, 0, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3032,
    0x5C47756E, 0x67616E5F, 0x43000000, 0x47756E67, 0x616E5F42, 0, 0x65706973, 0x6F64655F,
    0x695C6368, 0x61707465, 0x725F3032, 0x5C47756E, 0x67616E5F, 0x42000000, 0x47756E67, 0x616E5F41,
    0, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3032, 0x5C47756E, 0x67616E5F,
    0x41000000, 0x47756E67, 0x616E5F49, 0x6E74726F, 0x32000000, 0x65706973, 0x6F64655F, 0x695C6368,
    0x61707465, 0x725F3032, 0x5C47756E, 0x67616E5F, 0x496E7472, 0x6F000000, 0x4E65676F, 0x74696174,
    0x696F6E73, 0x5F537461, 0x74757300, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3031,
    0x5C4E6567, 0x6F746961, 0x74696F6E, 0x735F5374, 0x61747573, 0, 0x4661696C, 0x65644E65,
    0x675F4F75, 0x74726F00, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3031, 0x5C4E6567,
    0x6F746961, 0x74696F6E, 0x735F4F75, 0x74726F00, 0x4E65676F, 0x74696174, 0x696F6E73, 0x5F430000,
    0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3031, 0x5C4E6567, 0x6F746961, 0x74696F6E,
    0x735F4300, 0x4E65676F, 0x74696174, 0x696F6E73, 0x5F420000, 0x65706973, 0x6F64655F, 0x695C6368,
    0x61707465, 0x725F3031, 0x5C4E6567, 0x6F746961, 0x74696F6E, 0x735F4200, 0x4E65676F, 0x74696174,
    0x696F6E73, 0x5F410000, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3031, 0x5C4E6567,
    0x6F746961, 0x74696F6E, 0x735F4100, 0x4570315F, 0x4661696C, 0x65644E65, 0x675F496E, 0x74726F32,
    0, 0x4570315F, 0x4661696C, 0x65644E65, 0x675F496E, 0x74726F31, 0, 0x65706973,
    0x6F64655F, 0x695C6368, 0x61707465, 0x725F3031, 0x5C4E6567, 0x6F746961, 0x74696F6E, 0x735F496E,
    0x74726F00,
};

extern s32 lbl_80409090;
extern s32 lbl_80409094;
extern u8 lbl_801DC9A4[];
extern struct nuvec_s lbl_803E83FC;
extern struct nuvec_s lbl_803E8408;
extern s32 lbl_803ED40C[];
extern u8 lbl_803E029B[];

void SetDoorCutCam(void *);
s32 ComplexSockPosition(s32, s32, s32, s32, struct sockposition_s *);

struct c8e38_spline_s {
    s16 len;
    s16 ptsize;
    u8 pad4[4];
    u8 *pts;
};

struct c8e38_pos_s {
    u8 pad0[0x68];
    struct nuvec_s pos;
};

struct c8e38_save_s {
    u8 pad0[3];
    u8 f3;
    u8 pad4[0x111 - 4];
    u8 f111;
};

struct c8e38_pair_s {
    s32 a;
    s32 b;
};

s32 InitPositions(s32 arg0) {
    struct sockposition_s sp8;
    struct nuvec_s sp40;
    s32 i;
    s32 j;
    void *door;
    struct c8e38_spline_s *spl;
    struct c8e38_pair_s *dst;

    for (i = 0; i < 8; i++) {
        lbl_803E8284[i] = (s32)&((struct c8e38_pos_s *)(*(void **)((s8 *)arg0 + 0x1A8)))->pos;
        lbl_803E82A4[i] = 0;
    }

    if (*(struct c8e38_spline_s **)((s8 *)arg0 + 0x195C) != NULL) {
        struct c8e38_pos_s *p = *(struct c8e38_pos_s **)((s8 *)arg0 + 0x1A8);
        if (p->pos.x == 0.0f && p->pos.y == 0.0f && p->pos.z == 0.0f) {
            j = 0;
            for (i = 0; i < 8; i++) {
                struct c8e38_spline_s *s = *(struct c8e38_spline_s **)((s8 *)arg0 + 0x195C);
                struct nuvec_s *pt0 = (struct nuvec_s *)(s->pts + j * (s->ptsize + s->ptsize));
                struct c8e38_spline_s *s2;
                lbl_803E8284[i] = (s32)pt0;
                s2 = *(struct c8e38_spline_s **)((s8 *)arg0 + 0x195C);
                NuVecSub(&sp40, (struct nuvec_s *)(s2->pts + (j * 2 + 1) * s2->ptsize), pt0);
                lbl_803E82A4[i] = fn_8000ABDC(sp40.x, sp40.z);
                j++;
                if (j * 2 + 2 > (*(struct c8e38_spline_s **)((s8 *)arg0 + 0x195C))->len) {
                    j = 0;
                }
            }
        }
    }

    if (*(s32 *)((s8 *)arg0 + 0x19C) == 0x15 && lbl_8040AF98 != 0x15) {
        struct c8e38_save_s *sv = (struct c8e38_save_s *)lbl_803E0298;
        if (sv->f3 == 0 && sv->f111 != 0) {
            door = FindDoor((struct lbl_80409410_s *)arg0, "door_open_e2_e3");
            if (door != NULL) {
                NuStrCpy((s32 *)lbl_801DC964, (s32)door);
                SetDoorCutCam(door);
                if (lbl_80409094 != 0) {
                    lbl_80409094 = 2;
                }
            }
            lbl_803E029B[0] = 1;
        } else if (lbl_8040AF98 != -1) {
            door = FindDoorToArea((struct lbl_80409410_s *)arg0, lbl_8040AF98);
            if (door != NULL) {
                NuStrCpy((s32 *)lbl_801DC964, (s32)door);
            }
        }
    }

    StartDoorPositions();
    lbl_80409090 = 0;
    if (lbl_801DC9A4[0] != 0) {
        spl = (struct c8e38_spline_s *)NuSplineFind(*(s32 *)((s8 *)arg0 + 0x1C0), (s32)lbl_801DC9A4);
        lbl_80409090 = (s32)spl;
        if (spl != NULL) {
            lbl_803E83FC = *(struct nuvec_s *)spl->pts;
            lbl_803E8408 = *(struct nuvec_s *)(spl->pts + spl->ptsize);
        } else {
            lbl_80409094 = 0;
        }
    }
    lbl_801DC9A4[0] = 0;

    dst = (struct c8e38_pair_s *)lbl_803ED40C;
    for (i = 0; i < 8; i++) {
        ComplexSockPosition(*(s32 *)((s8 *)arg0 + 0x2DC), lbl_803E8284[i], -1, -1, &sp8);
        dst[i] = *(struct c8e38_pair_s *)&sp8;
    }
}

static const u32 unk_801A4560[436] = {
    0x6D617000, 0x6C6F636B,
    0x5F340000, 0x6D696E69, 0x5F63616D, 0x5F345F31, 0, 0x636F6E74, 0x726F6C5F, 0x65345F30,
    0x31000000, 0x65345F30, 0x31000000, 0x626F6E75, 0x73000000, 0x65706973, 0x6F64655F, 0x6969695C,
    0x656E6469, 0x6E670000, 0x6C6F636B, 0x5F335F36, 0, 0x6D696E69, 0x5F63616D, 0x5F335F36,
    0, 0x636F6E74, 0x726F6C5F, 0x65335F30, 0x36000000, 0x65335F30, 0x36000000, 0x6D696E69,
    0x5F765F77, 0x696E6700, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30370000,
    0x6C6F636B, 0x5F335F35, 0, 0x6D696E69, 0x5F63616D, 0x5F335F35, 0, 0x636F6E74,
    0x726F6C5F, 0x65335F30, 0x35000000, 0x65335F30, 0x35000000, 0x6D696E69, 0x5F785F77, 0x696E6700,
    0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30360000, 0x6C6F636B, 0x5F335F34,
    0, 0x6D696E69, 0x5F63616D, 0x5F335F34, 0, 0x636F6E74, 0x726F6C5F, 0x65335F30,
    0x34000000, 0x65335F30, 0x34000000, 0x6D696E69, 0x5F776F6F, 0x6B69655F, 0x63617400, 0x65706973,
    0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30350000, 0x6C6F636B, 0x5F335F33, 0,
    0x6D696E69, 0x5F63616D, 0x5F335F33, 0, 0x636F6E74, 0x726F6C5F, 0x65335F30, 0x33000000,
    0x65335F30, 0x33000000, 0x6D696E69, 0x5F65335F, 0x6A656469, 0x5F737461, 0x72666967, 0x68746572,
    0, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30340000, 0x6C6F636B,
    0x5F335F32, 0, 0x6D696E69, 0x5F63616D, 0x5F335F32, 0, 0x636F6E74, 0x726F6C5F,
    0x65335F30, 0x32000000, 0x65335F30, 0x32000000, 0x6D696E69, 0x5F656D65, 0x7267656E, 0x63795F73,
    0x68697000, 0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30320000, 0x6C6F636B,
    0x5F335F31, 0, 0x6D696E69, 0x5F63616D, 0x5F335F31, 0, 0x636F6E74, 0x726F6C5F,
    0x65335F30, 0x31000000, 0x65335F30, 0x31000000, 0x6D696E69, 0x5F64726F, 0x70736869, 0x70000000,
    0x65706973, 0x6F64655F, 0x6969695C, 0x63686170, 0x7465725F, 0x30310000, 0x65706973, 0x6F64655F,
    0x69695C65, 0x6E64696E, 0x67000000, 0x6C6F636B, 0x5F325F35, 0, 0x6D696E69, 0x5F63616D,
    0x5F325F35, 0, 0x636F6E74, 0x726F6C5F, 0x65325F30, 0x35000000, 0x65325F30, 0x35000000,
    0x6D696E69, 0x5F736F6C, 0x61725F73, 0x61696C6F, 0x72000000, 0x65706973, 0x6F64655F, 0x69695C63,
    0x68617074, 0x65725F30, 0x37000000, 0x6C6F636B, 0x5F325F34, 0, 0x6D696E69, 0x5F63616D,
    0x5F325F34, 0, 0x636F6E74, 0x726F6C5F, 0x65325F30, 0x34000000, 0x65325F30, 0x34000000,
    0x6D696E69, 0x5F617474, 0x65000000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30,
    0x36000000, 0x6C6F636B, 0x5F325F33, 0, 0x6D696E69, 0x5F63616D, 0x5F325F33, 0,
    0x636F6E74, 0x726F6C5F, 0x65325F30, 0x33000000, 0x65325F30, 0x33000000, 0x6D696E69, 0x5F67756E,
    0x73686970, 0, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x35000000,
    0x6C6F636B, 0x5F325F32, 0, 0x6D696E69, 0x5F63616D, 0x5F325F32, 0, 0x636F6E74,
    0x726F6C5F, 0x65325F30, 0x32000000, 0x65325F30, 0x32000000, 0x6D696E69, 0x5F64726F, 0x69640000,
    0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x34000000, 0x6C6F636B, 0x5F325F31,
    0, 0x6D696E69, 0x5F63616D, 0x5F325F31, 0, 0x636F6E74, 0x726F6C5F, 0x65325F30,
    0x31000000, 0x65325F30, 0x31000000, 0x6D696E69, 0x5F6A6564, 0x695F7374, 0x61726669, 0x67687465,
    0x72000000, 0x65706973, 0x6F64655F, 0x69695C63, 0x68617074, 0x65725F30, 0x32000000, 0x65706973,
    0x6F64655F, 0x695C656E, 0x64696E67, 0, 0x6C6F636B, 0x5F315F36, 0, 0x6D696E69,
    0x5F63616D, 0x5F315F36, 0, 0x636F6E74, 0x726F6C5F, 0x65315F30, 0x36000000, 0x65315F30,
    0x36000000, 0x6D696E69, 0x5F736974, 0x685F696E, 0x66696C74, 0x7261746F, 0x72000000, 0x65706973,
    0x6F64655F, 0x695C6368, 0x61707465, 0x725F3037, 0, 0x6C6F636B, 0x5F315F35, 0,
    0x6D696E69, 0x5F63616D, 0x5F315F35, 0, 0x636F6E74, 0x726F6C5F, 0x65315F30, 0x35000000,
    0x65315F30, 0x35000000, 0x6D696E69, 0x5F6E6162, 0x6F6F5F73, 0x74617266, 0x69676874, 0x65720000,
    0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3035, 0, 0x6C6F636B, 0x5F315F34,
    0, 0x6D696E69, 0x5F63616D, 0x5F315F34, 0, 0x636F6E74, 0x726F6C5F, 0x65315F30,
    0x34000000, 0x65315F30, 0x34000000, 0x6D696E69, 0x5F736562, 0x756C6261, 0x5F706F64, 0,
    0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3034, 0, 0x6C6F636B, 0x5F315F33,
    0, 0x6D696E69, 0x5F63616D, 0x5F315F33, 0, 0x636F6E74, 0x726F6C5F, 0x65315F30,
    0x33000000, 0x65315F30, 0x33000000, 0x6D696E69, 0x5F726F79, 0x616C5F73, 0x74617273, 0x68697000,
    0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3033, 0, 0x6C6F636B, 0x5F315F32,
    0, 0x6D696E69, 0x5F63616D, 0x5F315F32, 0, 0x636F6E74, 0x726F6C5F, 0x65315F30,
    0x32000000, 0x65315F30, 0x32000000, 0x6D696E69, 0x5F67756E, 0x67616E5F, 0x626F6E67, 0x6F000000,
    0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3032, 0, 0x6C6F636B, 0x5F315F31,
    0, 0x6D696E69, 0x5F63616D, 0x5F315F31, 0, 0x636F6E74, 0x726F6C5F, 0x65315F30,
    0x31000000, 0x65315F30, 0x31000000, 0x6D696E69, 0x5F726570, 0x75626C69, 0x635F6372, 0x75697365,
    0x72000000, 0x65706973, 0x6F64655F, 0x695C6368, 0x61707465, 0x725F3031, 0, 0,
    0x3E800000, 0x3F8147AE,
};

#define qrand ((s32 (*)(void))qrand)

#undef qrand

#define UpdateRumble ((s32 (*)(s32 *))UpdateRumble)

#undef UpdateRumble

extern f32 lbl_801A2F00[];
void BonusBUpdate(void)
{
    struct haze_node_s *c1[5];
    struct haze_node_s *c2[5];
    struct haze_node_s *c3[5];
    struct haze_sys_s *sys;
    struct haze_slot_s *s0, *s1, *s2, *s3;
    s32 ok;

    ok = 0;
    sys = *(struct haze_sys_s **)((u8 *)lbl_80409410 + 0x594);
    s0 = &sys->slots[0];
    s1 = &sys->slots[1];
    s2 = &sys->slots[2];
    s3 = &sys->slots[3];

    if (lbl_8040A6AC <= 0xE) {
        if (s0->ready != 0 && s1->ready != 0 && s2->ready != 0 && s3->ready != 0) {
            ok = 1;
        }
        if (ok != 0) {
            struct haze_node_s *n = s0->head;
            while (n->next != NULL) {
                n = n->next;
            }
            if (n != NULL && n == (struct haze_node_s *)lbl_803EAEC4[0]) {
                lbl_8040A6AC |= 8;
            }

            c1[4] = s1->head;
            c1[3] = c1[4]->next;
            c1[2] = c1[3]->next;
            c1[1] = c1[2]->next;
            c1[0] = c1[1]->next;
            if (c1[2] == (struct haze_node_s *)lbl_803EAEC4[7] &&
                ((c1[0] == (struct haze_node_s *)lbl_803EAEC4[5] && c1[4] == (struct haze_node_s *)lbl_803EAEC4[9]) ||
                 (c1[4] == (struct haze_node_s *)lbl_803EAEC4[5] && c1[0] == (struct haze_node_s *)lbl_803EAEC4[9]))) {
                lbl_8040A6AC |= 4;
            }

            c2[4] = s2->head;
            c2[3] = c2[4]->next;
            c2[2] = c2[3]->next;
            c2[1] = c2[2]->next;
            c2[0] = c2[1]->next;
            if (c2[1] == (struct haze_node_s *)lbl_803EAEC4[11] &&
                ((c2[0] == (struct haze_node_s *)lbl_803EAEC4[10] && c2[4] == (struct haze_node_s *)lbl_803EAEC4[14]) ||
                 (c2[4] == (struct haze_node_s *)lbl_803EAEC4[10] && c2[0] == (struct haze_node_s *)lbl_803EAEC4[14]))) {
                lbl_8040A6AC |= 2;
            }

            c3[4] = s3->head;
            c3[3] = c3[4]->next;
            c3[2] = c3[3]->next;
            c3[1] = c3[2]->next;
            c3[0] = c3[1]->next;
            if ((c3[0] == (struct haze_node_s *)lbl_803EAEC4[15] && c3[4] == (struct haze_node_s *)lbl_803EAEC4[19]) ||
                (c3[4] == (struct haze_node_s *)lbl_803EAEC4[15] && c3[0] == (struct haze_node_s *)lbl_803EAEC4[19])) {
                lbl_8040A6AC |= 1;
            }
        }
    } else if (lbl_8040A6AC == 0xF && NuSpecialExists(lbl_803ED350) != 0 && lbl_8040936C == 0) {
        struct haze_anim_s *anim = (struct haze_anim_s *)NuSpecialGetInstAnim((s32)lbl_803ED350);
        if (anim != NULL) {
            if ((s32)anim->flags >= 0 && anim->time > lbl_801A2F00[0]) {
                lbl_8040936C = 1;
                return;
            }
            anim->flags |= 0x80000000;
            anim->cur = anim->start;
        }
    }
}

s32 GetTableLocator(void) {
    s32 mask;
    s32 i;
    s32 n;
    u8 *obj;
    char *s;
    s32 off;

    mask = 0;
    if (lbl_803ED35C[0].h54 != 0) {
        obj = (u8 *)lbl_80409430;
        for (i = 0; i < lbl_8040B058; i++, obj += 0x1098) {
            if (*(s32 *)(obj + 0x20C) < 0 && *(s32 *)(obj + 0x39C) != 0) {
                s = NuStrIStr(*(char **)(obj + 0x39C), (char *)lbl_801A2F78);
                if (s != NULL) {
                    n = NuAToI(s + 6);
                    if (n >= 0 && n < lbl_803ED35C[0].h54) {
                        mask |= 1 << n;
                    }
                }
            }
        }
        off = NuRand(0) % lbl_803ED35C[0].h54;
        for (i = 0; i < lbl_803ED35C[0].h54; i++) {
            n = (i + off) % lbl_803ED35C[0].h54;
            if (!((mask >> n) & 1)) {
                return lbl_803ED35C[0].table[n];
            }
        }
    }
    return 0;
}

s32 GetCounterLocator(s32 arg) {
    s32 mask;
    s32 i;
    s32 n;
    u8 *obj;
    char *s;
    s32 off;

    mask = 0;
    if (lbl_803ED35C[0].count != 0) {
        obj = (u8 *)lbl_80409430;
        for (i = 0; i < lbl_8040B058; i++, obj += 0x1098) {
            if (*(s32 *)(obj + 0x20C) < 0 && *(s32 *)(obj + 0x39C) != 0) {
                s = NuStrIStr(*(char **)(obj + 0x39C), (char *)lbl_801A2F80);
                if (s != NULL) {
                    n = NuAToI(s + 9);
                    if (n >= 0 && n < lbl_803ED35C[0].count) {
                        mask |= 1 << n;
                    }
                }
            }
        }
        if (arg != 0) {
            off = NuRand(0) % lbl_803ED35C[0].count;
            for (i = 0; i < lbl_803ED35C[0].count; i++) {
                n = (i + off) % lbl_803ED35C[0].count;
                if ((mask >> n) & 1) {
                    return lbl_803ED35C[0].vals[n];
                }
            }
            return lbl_803ED35C[0].vals[off];
        }
        off = NuRand(0) % lbl_803ED35C[0].count;
        for (i = 0; i < lbl_803ED35C[0].count; i++) {
            n = (i + off) % lbl_803ED35C[0].count;
            if (!((mask >> n) & 1)) {
                return lbl_803ED35C[0].ids[n];
            }
        }
    }
    return 0;
}

void CallDexter(void *arg0)
{
    s32 i;

    if (lbl_803ED35C->partner != NULL && lbl_803ED35C->caller == NULL && *(s32 *)((s8 *)arg0 + 0x39C) != 0) {
        for (i = 0; i < lbl_803ED35C->count; i++) {
            if (lbl_803ED35C->vals[i - 4] == *(s32 *)((s8 *)arg0 + 0x39C)) {
                SetAIMessage(lbl_80408F58, lbl_801A2F4C, lbl_803ED35C->f6c, lbl_801A2FA4[0]);
                AIScriptSetStateByName((u8 *)arg0 + 0x2A0, lbl_801A2F8C);
                AIScriptSetStateByName(lbl_803ED35C->partner + 0x2A0, lbl_801A2F4C);
                lbl_803ED35C->caller = arg0;
                *(s32 *)(lbl_803ED35C->partner + 0x39C) = lbl_803ED35C->vals[i];
                return;
            }
        }
    }
}

void MapEInit(void) {
    s32 buf[16];
    s32 i;
    s8 *o;

    o = (s8 *)lbl_801DC074;
    for (i = 0x16; i != 0; i--, o += 0x68) {
        if (*(s32 **)(o + 0x20) != NULL) {
            *(s32 *)(o + 0x44) = FindObstacle((s32) lbl_80409410, *(s32 **)(o + 0x20));
            *(s32 *)(o + 0x48) = FindObstacle((s32) lbl_80409410, *(s32 **)(o + 0x24));
        }
        if (*(s32 *)(o + 0x34) != 0) {
            memset((s32 *)(o + 0x4C), 0, 0xC);
            NuStrCpy(buf, *(s32 *)(o + 0x34));
            NuStrCat(buf, lbl_801A3000);
            NuSpecialFind(lbl_80409410->unk1C0, (s32 *)(o + 0x4C), buf, 1);
            memset((s32 *)(o + 0x58), 0, 0xC);
            NuStrCpy(buf, *(s32 *)(o + 0x34));
            NuStrCat(buf, lbl_801A3008);
            NuSpecialFind(lbl_80409410->unk1C0, (s32 *)(o + 0x58), buf, 1);
        }
        *(s32 *)(o + 0x64) = NuSplineFind(lbl_80409410->unk1C0, *(s32 *)(o + 0x28));
    }
    (*(s32 *)((s8 *)(lbl_803EAE44) + (0))) = FindObstacle((s32) lbl_80409410, lbl_801A300C);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (4))) = FindObstacle((s32) lbl_80409410, lbl_801A3010);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (8))) = FindObstacle((s32) lbl_80409410, lbl_801A3014);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EAD24, lbl_801A3018, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EAD30, lbl_801A3024, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EAD3C, lbl_801A3030, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EAD48, lbl_801A303C, 1);
    MapResetPanel();
    Shop_Init();
    Map_LockUnlockDoors();
    Map_InitMiniKits();
    lbl_8040B0C8 = lbl_801A3078[0];
    InitMapAI();
    NuSpecialFind(lbl_80409410->unk1C0, lbl_802DA1F8, lbl_801A3048, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_802DA204, lbl_801A3058, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_802DA210, lbl_801A3068, 1);
}

s32 StartDoorPositions(void) {
    struct lbl_80409410_240_s *e;
    struct nuvec_s sp8;
    s32 i;
    s32 *pa;
    s16 *pb;
    s32 a;
    s32 b;
    s32 n;

    lbl_804093D8 = 0;
    if (lbl_801DC964[0] != 0) {
        e = lbl_80409410->unk240;
        if (e != NULL) {
            for (i = 0; i < lbl_80409410->unk244; i++, e++) {
                if (e->spl != NULL && NuStrICmp((s8 *)e, (s8 *)lbl_801DC964) == 0) {
                    for (i = 0; i < 8; i++) {
                        s32 a2 = 2 * i + 4;
                        s32 a1 = a2 + 1;
                        if (*(s16 *)e->spl > a1) {
                            lbl_803E8284[i] = (s32)&e->spl->pts[a2 * e->spl->ptsize];
                            NuVecSub(&sp8, (struct nuvec_s *)&e->spl->pts[(a1) * e->spl->ptsize], (struct nuvec_s *)lbl_803E8284[i]);
                            lbl_803E82A4[i] = fn_8000ABDC(sp8.x, sp8.z);
                        } else {
                            lbl_803E8284[i] = lbl_803E8284[i - 1];
                            lbl_803E82A4[i] = lbl_803E82A4[i - 1];
                        }
                    }
                    n = 1;
                    lbl_804093D8 = n;
                    return n;
                }
            }
        }
        lbl_801DC964[0] = 0;
    }
    return 0;
}

extern GAMESAVE BackupGame asm("lbl_803EA890");
extern GAMESAVE Game asm("lbl_803E0298");
extern AREADATA AData[22] asm("lbl_801DC074");
extern int drawn_minipieces asm("lbl_8040B104");
extern LEVELPROGRESS LevelProgressData[MAX_AREA_LEVELS] asm("lbl_803EB190");

void ClearLevelProgress(int number, int again) {
    AREADATA *area;
    int i;
    int j;

    memset(LevelProgressData, 0, sizeof(LevelProgressData));
    for (i = 0; i < MAX_AREA_LEVELS; i++) {
        for (j = 0; j < 8; j++) {
            memset(&LevelProgressData[i].stacks[j], 255, 16);
        }
    }
    if (again && number != -1) {
        drawn_minipieces = 0;
        Game.areas[number] = BackupGame.areas[number];
        for (i = 0; i < AData[number].level_count; i++) {
            j = AData[number].levels[i];
            Game.level_mini_kits[j] = BackupGame.level_mini_kits[j];
        }
    }
}

void InitDoors(void) {
    struct lbl_80409410_240_s *a;
    s32 i;
    f32 d;
    char *pts;

    a = lbl_80409410->unk240;
    if (a != NULL) {
        for (i = 0; i < lbl_80409410->unk244; i++, a++) {
            pts = a->spl->pts;
            NuVecAdd(&a->centre, (struct nuvec_s *)pts, (struct nuvec_s *)(pts + a->spl->ptsize));
            NuVecAdd(&a->centre, &a->centre, (struct nuvec_s *)(a->spl->pts + a->spl->ptsize * 2));
            NuVecAdd(&a->centre, &a->centre, (struct nuvec_s *)(a->spl->pts + a->spl->ptsize * 3));
            NuVecScale(&a->centre, &a->centre, lbl_801A4C28[0]);
            a->radius = NuVecDist(&a->centre, a->spl->pts, 0);
            d = NuVecDist(&a->centre, a->spl->pts + a->spl->ptsize, 0);
            if (d > a->radius) {
                a->radius = d;
            }
            d = NuVecDist(&a->centre, a->spl->pts + a->spl->ptsize * 2, 0);
            if (d > a->radius) {
                a->radius = d;
            }
            d = NuVecDist(&a->centre, a->spl->pts + a->spl->ptsize * 3, 0);
            if (d > a->radius) {
                a->radius = d;
            }
            a->radius *= lbl_801A4C2C[0];
            fn_8000CBF4(a->unk74, a->spl->pts, a->spl->pts + a->spl->ptsize, a->spl->pts + a->spl->ptsize * 3);
        }
    }
}

struct Fn800C9648Door {
    char name[0x40];
    char splName[0x40];
    s16 level;
    s8 unk82;
    u8 flags;
    s8 unk84;
    u8 pad85[3];
    struct c8e38_spline_s *spl;
    f32 unk8C;
    f32 unk90;
};

struct Fn800C9648Lvl {
    u8 pad0[0x5EC];
    s8 unk5EC[0x100];
};

struct Fn800C9648Bytes {
    u8 b[0x100];
};

extern s32 lbl_8040B108;
extern s32 lbl_8040B1B0;
extern f32 lbl_8040B080;
extern f32 lbl_8040B084;
extern f32 lbl_8040B090;
extern s32 lbl_80409098;
void MakeMapPacket(void);

static inline void fn_800C9648_end_ep(void)
{
    struct episode_s *area;
    s32 i;
    s32 n;

    lbl_80408F2C = 1;
    lbl_804093B0 = 0x7B;
    if (lbl_80408FE0 == 0 && (area = (struct episode_s *)lbl_80409410->unk1AC) != NULL) {
        i = 0;
        n = -1;
        if (i < area->count) {
            do {
                n = area->levels[i];
                if (!(lbl_801D68E4[n * 0xA8 / 4] & 0x4000)) {
                    n = -1;
                    i++;
                }
            } while (i < area->count && n == -1);
        }
        if (n != -1) {
            lbl_804093B0 = n;
        }
    } else {
        lbl_804093B0 = 0x7E;
    }
    if (lbl_8040AF64 != -1) {
        lbl_8040AF94 = 1;
    }
}

inline void SetDoorCutCam(void *arg)
{
    struct Fn800C9648Door *door = arg;

    lbl_80409094 = 0;
    if (door->spl != NULL) {
        lbl_803E83FC = *(struct nuvec_s *)door->spl->pts;
        lbl_80409094 = 1;
        lbl_803E8408 = *(struct nuvec_s *)(door->spl->pts + door->spl->ptsize);
    } else if (door->splName[0] != 0) {
        lbl_80409094 = 1;
        NuStrCpy((s32 *)lbl_801DC9A4, (s32)door->splName);
    } else {
        return;
    }
    lbl_8040B090 = door->unk8C;
    lbl_8040B084 = door->unk90;
    lbl_8040B080 = door->unk8C;
    lbl_80409098 = door->flags & 4;
}

s32 GoThroughDoor(s32 arg0_i, s32 arg1)
{
    struct Fn800C9648Door *door = (struct Fn800C9648Door *)arg0_i;

    if (lbl_804093B0 != -1) {
        return;
    }
    if (arg1 != 0) {
        lbl_80408F2C = 1;
    }
    if (door->level != -1) {
        NuStrCpy((s32 *)lbl_801DC964, (s32)door);
        if (door->unk84 != -1 && ((struct Fn800C9648Bytes *)lbl_803EACC4)->b[door->unk84] == 0 &&
            ((struct Fn800C9648Lvl *)lbl_80409410)->unk5EC[door->unk84] != -1) {
            NewCutScene(door->unk84);
        } else {
            if (door->level != lbl_80409410->unk198) {
                if (door->level == 0x1B && lbl_80409410->unk198 == 0x1D && lbl_8040B108 == 3) {
                    if (lbl_804091F8 != 0) {
                        fn_800C9648_end_ep();
                    } else {
                        lbl_804093B0 = 0x1E;
                        lbl_80408F2C = 1;
                        if (lbl_8040AF64 != -1) {
                            lbl_8040AF94 = 1;
                        }
                    }
                } else if (door->level == 0x7B || (lbl_804091F8 != 0 && (lbl_801D68E0[door->level].flags & 0x1000))) {
                    fn_800C9648_end_ep();
                } else {
                    lbl_804093B0 = door->level;
                    if (lbl_80409410->unk19C == 0x15 && lbl_801D68E0[door->level].key != 0x15) {
                        lbl_804093B0 = lbl_801DC074[lbl_801D68E0[door->level].key].levels[0];
                    } else if (door->level == 0x1B && lbl_80409410->unk198 == 0x1D) {
                        lbl_8040B108++;
                    }
                }
            } else {
                StartDoorPositions();
                NewGameMode(lbl_8040AFF4);
            }
        }
        lbl_804093DC = door->unk82;
        if (lbl_80409410->unk198 == 0x70 && *(s16 *)lbl_802E0BC4 == 0) {
            VaderAStartCollapseStage();
        }
        SetDoorCutCam(door);
    }
    lbl_8040915C |= 8;
    if (lbl_804093B0 != -1 && lbl_804093B0 != lbl_80409410->unk198) {
        if (lbl_80409410->unk19C == 0x15) {
            if (lbl_801D68E0[lbl_804093B0].key != -1) {
                MakeMapPacket();
                lbl_8040B1B0 = lbl_804093B0;
                lbl_804093B0 = -1;
                Menu_Open(0x18, -1, -1);
                lbl_8040A6B4 = 0.0f;
                lbl_8040A6B8 = 0.0f;
                lbl_8040AF88 = 0.0f;
                ResetStarFieldColours();
                lbl_80408F2C = 1;
            }
        } else if (lbl_801D68E0[lbl_804093B0].key == lbl_80409410->unk19C) {
            lbl_8040AF90 = 1;
        }
    }
    lbl_8040B190 = (s32)door;
}

extern char lbl_801DC9F4[];
extern char lbl_801A4560[];
s32 NuStrLen(char *);

#define DOOR_PLACE position
#define DOOR_PLACE_BEFORE before

extern void GoThroughDoor_(DOOR_s *door, int grab) asm("GoThroughDoor");
extern float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta) asm("fn_8000CD08");
extern float NuVecDot_(NUVEC *a, NUVEC *b) asm("NuVecDot");
extern int NuStrICmp_(char *a, char *b) asm("NuStrICmp");
extern VADER_A vader_a asm("lbl_802E0BBC");
extern int CountOpenEpisodeAreas_(int episode) asm("CountOpenEpisodeAreas");
extern int new_level asm("lbl_804093B0");

static inline int crossed(DOOR_s *door, float before, float after) {
    if (before < 0.0f && after >= 0.0f) {
        return 1;
    }
    if (!(door->flags & DOORF_ONE_WAY) && before >= 0.0f && after < 0.0f) {
        return 2;
    }
    return 0;
}

void CheckDoors(GameObject_s *obj) {
    NUVEC at;
    NUVEC from;
    NUVEC before;
    NUVEC to;
    NUVEC after;
    DOOR_s *door;
    float height;
    float side_before;
    float side_after;
    float part;
    float radius;
    int i;

    if (!obj->api.is_player && !obj->api.dead) {
        return;
    }
    if (new_level != -1) {
        return;
    }
    door = WORLD->doors;
    if (!door) {
        return;
    }
    height = (obj->bottom + obj->top) * obj->api.scale * 0.5f;
    from.x = obj->api.DOOR_PLACE_BEFORE.x;
    from.y = obj->api.DOOR_PLACE_BEFORE.y + height;
    from.z = obj->api.DOOR_PLACE_BEFORE.z;
    to.x = obj->api.DOOR_PLACE.x;
    to.y = obj->api.DOOR_PLACE.y + height;
    to.z = obj->api.DOOR_PLACE.z;
    for (i = 0; i < WORLD->ndoors; i++, door++) {
        if (door->flags & DOORF_DO_NOT_USE) {
            continue;
        }

        if (WORLD->area == AREA_MAP) {
            if (door->episode == -1 && door->area != AREA_BONUS) {
                if (door->area != AREA_MAP) {
                    continue;
                }
                if (!NuStrICmp_(door->name, "door_to_e1") && !CountOpenEpisodeAreas_(0)) {
                    continue;
                }
                if (!NuStrICmp_(door->name, "door_to_e2") && !CountOpenEpisodeAreas_(1)) {
                    continue;
                }
                if (!NuStrICmp_(door->name, "door_to_e3") && !CountOpenEpisodeAreas_(2)) {
                    continue;
                }
            } else if (!Game.areas[door->area].open) {
                continue;
            }
        }
        if (Level == LEVEL_VADER_A && vader_a.control_room_message && vader_a.control_room_message->value == 1.0f &&
            !NuStrICmp_((char *)door->spline->name, "door_control")) {
            return;
        }
        NuVecSub_(&before, &from, &door->centre);
        NuVecSub_(&after, &to, &door->centre);

        side_before = NuVecDot_(&door->normal, &before);
        side_after = NuVecDot_(&door->normal, &after);
        if (crossed(door, side_before, side_after)) {
            side_before = NuFabs(side_before);
            side_after = NuFabs(side_after);

            part = side_before / (side_before + side_after);
            at.x = from.x + (to.x - from.x) * part;
            at.y = from.y + (to.y - from.y) * part;
            at.z = from.z + (to.z - from.z) * part;
            radius = door->radius;
            side_before = NuVecDistSqr(&at, &door->centre, 0);
            if (side_before < radius * radius) {
                GoThroughDoor_(door, 1);
                return;
            }
        }
    }
}

/* Retail .rodata 0x801A4C74..0x801A4D18 (stripped/unmatched pool). */
static const u32 unk_801A4C74[41] = {
    0x73747566, 0x665C7061, 0x72746963, 0x6C652E70, 0x6E740000, 0x73747566, 0x665C6765, 0x6E657261,
    0x6C2E7074, 0x6C000000, 0x73747566, 0x665C6368, 0x61722E70, 0x746C0000, 0x73747566, 0x665C7374,
    0x7265616B, 0x2E706E74, 0, 0x73747566, 0x665C6772, 0x61646965, 0x6E740000, 0x73747566,
    0x665C7468, 0x696E6773, 0x2E677363, 0, 0x73747566, 0x665C6765, 0x6E657261, 0x6C2E7061,
    0x72000000, 0x73637269, 0x70747300, 0, 0x3F010000, 0x3E800000, 0x3F100000, 0x3F800000,
    0x3F7FBE77,
};

s32 fn_800C9E44(void)
{
    char names[0x7F][0x40];
    s32 i;
    s32 j;
    s32 k;

    if (lbl_801DC9F4[0] == 0) {
        return -1;
    }
    if (NuStrICmp(lbl_801DC9F4, lbl_801A4560) == 0) {
        return 0x7B;
    }
    for (i = 0; i <= 0x7E; i++) {
        char *s;
        j = 0;
        k = 0;
        s = lbl_803DED88[lbl_801D68E0[i].id];
        if (s != NULL) {
            s32 len = NuStrLen(s);
            for (; j < len; j++) {
                char c = lbl_803DED88[lbl_801D68E0[i].id][j];
                if (c != ' ') {
                    names[i][k++] = c;
                }
            }
        }
        names[i][k] = 0;
    }
    for (i = 0; i <= 0x7E; i++) {
        if (NuStrICmp(names[i], lbl_801DC9F4) == 0) {
            return i;
        }
    }
    for (i = 0; i <= 0x7E; i++) {
        if (NuStrIStr(names[i], lbl_801DC9F4) != 0) {
            return i;
        }
    }
    for (i = 0; i <= 0x7E; i++) {
        if (NuStrICmp(lbl_801D68E0[i].unkC, lbl_801DC9F4) == 0) {
            return i;
        }
    }
    for (i = 0; i <= 0x7E; i++) {
        if (NuStrIStr(lbl_801D68E0[i].unkC, lbl_801DC9F4) != 0) {
            return i;
        }
    }
    return -1;
}

void NuMtlSetCurrentRenderPlane(s32);

void AIScriptLoadScriptTxt(s32 *, s32 *, s32 *, s32);
s32 NuFileExists(s32 *);
void NuTexAnimProgSysInit();
struct ca018_mtl_s {
    u8 pad0[0xB8];
    s8 unkB8;
    u8 padB9[4];
    s8 unkBD;
    s8 unkBE;
    u8 padBF[3];
    s8 unkC2;
    u8 padC3[2];
    s8 unkC5;
    u8 padC6[0xA];
    f32 unkD0;
    f32 unkD4;
    f32 unkD8;
    u8 padDC[0x14];
    f32 unkF0;
    s32 unkF4;
    s16 unkF8;
};
struct ca018_mtl_s *fn_80024C18(s32);
void fn_80024CD4(struct ca018_mtl_s *);
void fn_80024D0C(s32 *);
s32 fn_80024DC8(s32 *, s32 *, s32 *);
void fn_80027BF4(s32 *);
void fn_800282D8(s32, f32, f32, f32, f32);
void fn_8002CEF0();
void NuFadeObjInit();
void fn_80043F1C();
void DebrisSetup2(s32 *, s32 *, s32 *, s32 *, s32 *, s32, s32, s32);
void fn_80064A50(s32 *);
void fn_80066328();
void fn_8006647C(void *);
s32 fn_8006A6C8(s32 *, s32, s32);
void fn_8006B1E0();
void fn_80071E9C(s32, s32 *, s32 *);
s32 fn_80075760(s32 *, s32, void *);
void *InitGameDebris(s32 *, s32 *, s32, s32, s32 *, s32);
void CreateFadeMtl();
void CreateSolidMtl();
void InitTexAnimScripts();
void fn_800B4834();
void fn_8010B140(s32 *, s32 *, s32 *);
void InitRipples(s32 *, s32 *, s32 *, s32);
extern s32 fn_800A1F94[];
extern s32 lbl_801A4C74[];
extern s32 lbl_801A4C88[];
extern s32 lbl_801A4C9C[];
extern s32 lbl_801A4CAC[];
extern s32 lbl_801A4CC0[];
extern s32 lbl_801A4CD0[];
extern s32 lbl_801A4CE4[];
extern s32 lbl_801A4CF8[];
extern f32 lbl_801A4D00[];
extern f32 lbl_801A4D04[];
extern f32 lbl_801A4D08[];
extern f32 lbl_801A4D0C[];
extern const f32 lbl_801A4D10[];
extern const f32 lbl_801A4D14[];
extern s32 lbl_801DE70C[];
extern s32 lbl_80313298[];
extern s32 lbl_8038E704[];
extern s32 *lbl_80408E60;
extern s32 lbl_80408F5C;
struct ca018_scn1A0_s {
    u8 pad0[0x74];
    s32 unk74;
};
struct ca018_scn_s {
    u8 pad0[0x1A0];
    struct ca018_scn1A0_s *unk1A0;
};
extern struct ca018_scn_s *lbl_80408F60;
extern s32 lbl_804098E0;
extern s32 lbl_804098E4;
extern s32 lbl_804098E8;
extern struct ca018_mtl_s *lbl_8040AF7C;

typedef union { s32 i; void *p; } VP_CA018;

void fn_800CA018(void) {
    char sp8[0x800];
    char sp808[0x100];
    s32 sp908;
    s32 sp90C;
    s32 var_r30;

    sp908 = lbl_80408F70;
    ((VP_CA018 *)&lbl_80408F6C)->i = (((VP_CA018 *)&lbl_80408F6C)->i + 0x3F) & 0xFFFFFFC0;
    lbl_80408F5C = fn_8002A4B0((&((VP_CA018 *)&lbl_80408F6C)->i), &sp908, lbl_80408E60);
    ((VP_CA018 *)&lbl_80408F6C)->i = (((VP_CA018 *)&lbl_80408F6C)->i + 0x3F) & 0xFFFFFFC0;
    sp908 = lbl_80408F70;
    sp90C = lbl_80408F70;
    DebrisSetup2((&((VP_CA018 *)&lbl_80408F6C)->i), &sp908, (&((VP_CA018 *)&lbl_80408F6C)->i), &sp90C, lbl_801A4C74, 0x100, 0x200, 0x100);
    fn_80064A50(lbl_80313298);
    fn_800282D8(lbl_8038E704[0], lbl_801A4D00[0], lbl_801A4D04[0], lbl_801A4D08[0], lbl_801A4D0C[0]);
    fn_8002CEF0();
    fn_80071E9C(0x20, (&((VP_CA018 *)&lbl_80408F6C)->i), &lbl_80408F70);
    fn_8006B1E0();
    NuStrCpy((s32 *)sp808, (s32)lbl_801A4C88);
    if (NuFileExists((s32 *)sp808) != 0) {
        lbl_804098E0 = fn_8006A6C8((s32 *)sp808, 0, 0);
    }
    NuStrCpy((s32 *)sp808, (s32)lbl_801A4C9C);
    if (NuFileExists((s32 *)sp808) != 0) {
        lbl_804098E4 = fn_8006A6C8((s32 *)sp808, 5, 0);
    }
    lbl_80408F74 = InitGameDebris((&((VP_CA018 *)&lbl_80408F6C)->i), &lbl_80408F70, 0x100, 0x42, lbl_801DE70C, 0);
    sp90C = lbl_80408F70;
    ((VP_CA018 *)&lbl_80408F6C)->i = (((VP_CA018 *)&lbl_80408F6C)->i + 0x3F) & 0xFFFFFFC0;
    fn_8010B140((&((VP_CA018 *)&lbl_80408F6C)->i), &sp90C, lbl_801A4CAC);
    fn_800B4834();
    InitRipples(&lbl_804098D8, (&((VP_CA018 *)&lbl_80408F6C)->i), &lbl_80408F70, 0x40);
    ((VP_CA018 *)&lbl_80408F6C)->i = (((VP_CA018 *)&lbl_80408F6C)->i + 0xFF) & 0xFFFFFF00;
    {
        struct ca018_mtl_s *mtl = fn_80024C18(1);
        lbl_8040AF7C = mtl;
        mtl->unkBD = 2;
        mtl->unkD0 = lbl_801A4D10[0];
        mtl->unkD4 = lbl_801A4D10[0];
        mtl->unkD8 = lbl_801A4D10[0];
    }
    lbl_8040AF7C->unkBE = 1;
    lbl_8040AF7C->unkF0 = lbl_801A4D14[0];
    lbl_8040AF7C->unkB8 = 1;
    lbl_8040AF7C->unkC5 = 1;
    lbl_8040AF7C->unkC2 = 1;
    (*(s16 *)((s8 *)lbl_8040AF7C + 0xF8)) = 0xFF;
    sp90C = lbl_80408F70;
    lbl_8040AF7C->unkF4 = fn_80024DC8(lbl_801A4CC0, (&((VP_CA018 *)&lbl_80408F6C)->i), &sp90C);
    fn_80024CD4(lbl_8040AF7C);
    for (var_r30 = 0; var_r30 < 0x800; var_r30++) {
        sp8[var_r30] = (s8)(((s32 (*)(void))qrand)() >> 8);
    }
    fn_80027BF4((s32 *)sp8);
    fn_80043F1C();
    NuFadeObjInit();
    CreateFadeMtl();
    CreateSolidMtl();
    fn_80066328();
    NuTexAnimProgSysInit();
    fn_80024D0C(fn_800A1F94);
    InitTexAnimScripts();
    sp90C = lbl_80408F70;
    ((VP_CA018 *)&lbl_80408F6C)->i = (((VP_CA018 *)&lbl_80408F6C)->i + 0x3F) & 0xFFFFFFC0;
    {
        struct ca018_scn_s *scn = (struct ca018_scn_s *)fn_8002A4B0((&((VP_CA018 *)&lbl_80408F6C)->i), &sp90C, lbl_801A4CD0);
        lbl_80408F60 = scn;
        scn->unk1A0->unk74 |= 0x08000000;
    }
    fn_8006647C(lbl_80408F60);
    InitStarField();
    NuMtlSetCurrentRenderPlane(0xF);
    NuStrCpy((s32 *)sp808, (s32)lbl_801A4CE4);
    if (NuFileExists((s32 *)sp808) != 0) {
        lbl_804098E8 = fn_80075760((s32 *)sp808, 0, lbl_80408F60);
    }
    NuMtlSetCurrentRenderPlane(0);
    AIScriptLoadScriptTxt(lbl_801A4CF8, (&((VP_CA018 *)&lbl_80408F6C)->i), &lbl_80408F70, 0);
}

void GameLoadCharacterModels(void *, s32);
extern u8 lbl_803E82B4[];
extern void *lbl_804093E8;
extern void *lbl_804093EC;
extern s32 lbl_804093E4;

void LoadAreaData(void)
{
    void *p1;
    void *p2;
    s32 level = lbl_804093C8;
    s32 area = lbl_804093AC;

    if (level != -1) {
        if (level != lbl_8040AF98) {
            if (level == 0x15) {
                p1 = lbl_8040B048;
            } else if (lbl_804091F8 != 0) {
                p1 = lbl_803E82B4;
            } else {
                p1 = lbl_801DC074[level].x4;
            }
            if (level == 0x15) {
                p2 = lbl_8040B048;
            } else {
                p2 = lbl_801DC074[level].x4;
            }
        } else {
            p1 = NULL;
            p2 = NULL;
        }
    } else {
        p1 = p2 = lbl_801D68E0[area].unk10;
    }

    if (p1 != NULL) {
        lbl_804093E8 = p1;
        if (level == 3) {
            NuMtlSetCurrentRenderPlane(0xA);
        }
        GameLoadCharacterModels(p1, 0);
        if (level == 3) {
            NuMtlSetCurrentRenderPlane(0);
        }
    }
    if (p2 != NULL) {
        lbl_804093EC = p2;
    }
    lbl_804093E4 = 1;
}

extern f32 lbl_801A4EB0[];
extern f32 lbl_801A4EB4[];
extern f32 lbl_8040941C;
extern f32 lbl_80409420;
extern f32 lbl_80409424;
extern f32 lbl_80409428;

struct cbd6c_b044_s {
    void *u0;
    void **u4;
    void **u8;
};

#define RGB24(red, green, blue) (0x80000000 | ((blue) & 0xFF) << 16 | ((green) & 0xFF) << 8 | ((red) & 0xFF))

extern void SetMusicVolume_(float volume) asm("SetMusicVolume");
extern void SoundKillAll_(void) asm("SoundKillAll");
extern int no_crawl_episode_heading asm("lbl_8040B194");
extern int loadareacharacters_no_starfield_reset asm("lbl_804093FC");
extern float CutBorderScale asm("lbl_8040993C");
extern int NextFadeUp_Wipe asm("lbl_80408F14");
extern void FinishLoop_(int count) asm("FinishLoop");
extern int finishloop_pause asm("lbl_80408ED0");
extern float MainRenderTime asm("lbl_8040AF74");
extern void bgSuspendMain(int time) asm("fn_8009D238");
extern int NuRndrSwapScreen(int when) asm("NuRndrFootPrints");
extern void GrabPauseScreen(void) asm("fn_800A1CEC");
extern float LoadWait asm("lbl_8040A654");
extern int AreaDataLoaded asm("lbl_804093E4");
extern void NuRndrEndScene(void) asm("fn_80027564");
extern float CRAWLSKIPSIZE asm("lbl_80409408");
extern float CRAWLSKIPY asm("lbl_80409404");
extern char *TTab[TTAB_SIZE] asm("lbl_803DED88");
extern void Text3D_(unsigned char *text, float x, float y, float z, float scale_x, float scale_y, float scale_z,
    int align, unsigned char red, unsigned char green, unsigned char blue) asm("Text3D");
extern void SetQFont2D_(void) asm("SetQFont2D");
extern float NuFmod_(float x, float y) asm("NuFmod");
extern int Area asm("lbl_804093C8");
extern void DrawLoadText(int area, float step, int repeat, float opacity) asm("fn_800E2D08");
extern float LOADAREAFADETIME asm("lbl_804093F0");
extern void DrawStarField_(float opacity) asm("DrawStarField");
extern float LoadTime asm("lbl_8040A650");
extern void NuRndrGradClear(int flags, int top, int bottom, float depth) asm("fn_80027668");
extern float status_bot_b asm("lbl_8040918C");
extern float status_bot_g asm("lbl_80409188");
extern float status_bot_r asm("lbl_80409184");
extern float status_top_b asm("lbl_80409180");
extern float status_top_g asm("lbl_8040917C");
extern float status_top_r asm("lbl_80409178");
extern int NuRndrBeginScene(int target) asm("fn_800274BC");
extern void NuSoundUpdate(void) asm("fn_80044D4C");
extern int NOSOUND asm("lbl_804086E8");
extern void UpdateStarFieldColours(void) asm("fn_800B5948");
extern void UpdateStarField_(float time) asm("UpdateStarField");
extern float MINLOADTIME asm("lbl_804093F8");
extern GAMEPAD_s GamePad[MAX_GAMEPADS] asm("lbl_803D9A58");
extern float MINSFXLOADTIME asm("lbl_804093F4");
extern int NuSoundLoadingSfx(void) asm("fn_80044D84");
extern void ReadPads(void);
extern int readpads_always asm("lbl_80408FA0");
extern NUCAMERA *pNuCam asm("lbl_8040AF5C");
extern void NuCameraSet(NUCAMERA *camera) asm("NuCameraCalcFrustrumPlanes");
extern void LoadAreaData_(void *data) asm("LoadAreaData");
extern BGPROCINFO_s *bgPostRequest(void (*process)(BGPROCINFO_s *), void (*finish)(BGPROCINFO_s *), void *data,
    int size) asm("fn_8009D160");
extern short crawl_music[] asm("lbl_801DBA7C");
extern void PlayMusic(int track, int how) asm("fn_8006D1BC");
extern int NOMUSIC asm("lbl_804086EC");
extern int CRAWLMUSIC asm("lbl_80409400");
extern void ResetStarFieldColours_(void) asm("ResetStarFieldColours");
extern float GameSetMusicVolume_(OptionsState *options) asm("GameSetMusicVolume");
extern void InitLoadText(int restart) asm("fn_800E3278");
extern float DEFAULTFRAMETIME asm("lbl_80408E98");
extern NUMTX numtx_identity asm("lbl_801B0F08");
extern int FadeLoop_Icons asm("lbl_80408ED8");
extern void FadeLoop(char *text, int out, float speed) asm("fn_8009D5D0");
extern int new_level_from_menu asm("lbl_804090E0");
extern int last_level asm("lbl_804093B4");
extern LEVELDATA LData[LEVEL_COUNT] asm("lbl_801D68E0");
extern int GAMEDEMO asm("lbl_80408FE0");
extern int last_area asm("lbl_8040AF98");
extern int BGLOAD asm("gDebugLevelStreamingEnabled");
extern int LOADEROFF asm("lbl_80408FD4");
extern int VehicleArea asm("lbl_8040AFB8");

void LoadAreaCharacters(void) {
    int red[2];
    int green[2];
    int blue[2];
    int skip;
    int show;
    float volume;
    float shown;
    float stars;
    float alpha;
    float time;
    int direct = 0;

    VehicleArea = Area != -1 && AData[Area].flags & AREAFLAG_VEHICLES;
    AreaDataLoaded = 0;
    FadeLoop_Icons = 0;

    if ((direct || LOADEROFF || !BGLOAD || Area == -1 || Area == last_area
            || AData[Area].flags & AREAFLAG_ENDING || new_level_from_menu && (!GAMEDEMO || last_level != LEVEL_STATUS)
            || last_area != AREA_MAP && (!GAMEDEMO || last_level != LEVEL_TITLES && last_level != LEVEL_STATUS))
        && (AData[Area].flags & AREAFLAG_ENDING || last_level == -1 || !(LData[last_level].flags & LEVELFLAG_STATUS)
            || Area == -1 || Area == AREA_MAP)) {
        if (direct && Area != -1 && Area != AREA_MAP) {
            FadeLoop("crawl", 0, 0.3f);
        }
        bgPostRequest(LoadAreaData_, 0, 0, 0);
        while (!AreaDataLoaded) {
            NuRndrBeginScene(SCREEN_TARGET);
            NuRndrEndScene();
            NuRndrSwapScreen(SCREEN_TARGET);
        }
        MainRenderTime = 1.0f;
        if (Level == LEVEL_MAP
            && (LData[last_level].flags & LEVELFLAG_STATUS || last_level == LEVEL_CREDITS || last_level == LEVEL_TITLES
            || new_level_from_menu)) {
            pNuCam->mtx = numtx_identity;
            NuCameraSet(pNuCam);
            FadeLoop("icons", 0, 0.3f);
            FadeLoop_Icons = 1;
        }
    } else {

        pNuCam->mtx = numtx_identity;
        NuCameraSet(pNuCam);
        LoadTime = 0.0f;
        LoadWait = LOADAREAFADETIME;
        FRAMETIME = DEFAULTFRAMETIME;
        InitLoadText(1);
        CutBorderScale = alpha = 1.0f;
        time = 0.0f;
        skip = 0;
        volume = GameSetMusicVolume_(&Game.options);
        if (!loadareacharacters_no_starfield_reset) {
            ResetStarFieldColours_();
        }
        if (CRAWLMUSIC && Game.options.music
            && !NOSOUND && !NOMUSIC) {
            PlayMusic(crawl_music[0], 1);
            NuSoundUpdate();
        }
        bgPostRequest(LoadAreaData_, 0, 0, 0);
        while (!AreaDataLoaded || LoadWait > 0.0f) {
            NuCameraSet(pNuCam);
            readpads_always = 1;
            ReadPads();
            show = 0;

            if (AreaDataLoaded && LoadWait == LOADAREAFADETIME && LoadTime < MINLOADTIME && !skip
                && (!NuSoundLoadingSfx() || !(LoadTime < MINSFXLOADTIME))) {
                if (GamePad[0].pressed & PAD_START || GamePad[1].pressed & PAD_START) {
                    skip = 1;
                } else {
                    show = 1;
                }
                time += FRAMETIME;
            }
            LoadTime += FRAMETIME;

            if (AreaDataLoaded && LoadWait > 0.0f && (LoadTime >= MINLOADTIME || skip)) {
                LoadWait -= FRAMETIME;
                if (LoadWait < 0.0f) {
                    LoadWait = 0.0f;
                }
            }
            SetMusicVolume_(volume * (LoadWait / LOADAREAFADETIME));
            if (AreaDataLoaded) {
                shown = FRAMETIME * (LoadWait / LOADAREAFADETIME);
            } else {
                shown = FRAMETIME;
            }
            UpdateStarField_(shown);
            UpdateStarFieldColours();
            if (!NOSOUND) {
                NuSoundUpdate();
            }
            if (NuRndrBeginScene(SCREEN_TARGET)) {
                red[0] = status_top_r;
                green[0] = status_top_g;
                blue[0] = status_top_b;
                red[1] = status_bot_r;
                green[1] = status_bot_g;
                blue[1] = status_bot_b;
                NuRndrGradClear(CLEAR_ALL, RGB24(red[0], green[0], blue[0]),
                    RGB24(red[1], green[1], blue[1]), 1.0f);
                if (loadareacharacters_no_starfield_reset || LoadTime >= 0.5f) {
                    stars = STARS_FULL;
                } else {
                    stars = LoadTime / 0.5f;
                }
                DrawStarField_(stars);

                if (AreaDataLoaded) {
                    if (LoadWait < 0.1f) {
                        alpha = 0.0f;
                    } else {
                        alpha = (LoadWait - 0.1f) / (LOADAREAFADETIME - 0.1f);
                    }
                } else {
                    alpha = 1.0f;
                }
                if (alpha > 0.0f) {
                    DrawLoadText(Area, FRAMETIME, 0, alpha);
                }
                if (show && NuFmod_(time, 0.6f) < 0.4f) {
                    SetQFont2D_();
                    Text3D_(TTab[TXT_PRESS_START_BUTTON], 0.0f, CRAWLSKIPY, 1.0f, CRAWLSKIPSIZE, CRAWLSKIPSIZE,
                        CRAWLSKIPSIZE, 0, 255, 255, 255);
                }
                NuRndrEndScene();
            }
            if (AreaDataLoaded && LoadWait < 0.1f) {
                GrabPauseScreen();
            }
            NuRndrSwapScreen(SCREEN_TARGET);
            bgSuspendMain(120);
        }

        MainRenderTime = 1.0f;
        finishloop_pause = 1;
        FinishLoop_(2);
        NextFadeUp_Wipe = 1;
        CutBorderScale = 0.0f;
        loadareacharacters_no_starfield_reset = 0;
        no_crawl_episode_heading = 1;
        SoundKillAll_();
        SetMusicVolume_(volume);
    }
}

/* Retail .rodata 0x801A4D44..0x801A4EA8 (stripped/unmatched pool). */
static const u32 unk_801A4D44[89] = {
    0x6C657665, 0x6C735C00, 0x5C000000, 0x2E706164, 0, 0x6C657665, 0x6C735C74, 0x69746C65,
    0x735C0000, 0x7469746C, 0x65735F66, 0x72656E63, 0x68000000, 0x7469746C, 0x65735F67, 0x65726D61,
    0x6E000000, 0x7469746C, 0x65735F69, 0x74616C69, 0x616E0000, 0x7469746C, 0x65735F73, 0x70616E69,
    0x73680000, 0x7469746C, 0x65735F64, 0x75746368, 0, 0x6C657665, 0x6C735C73, 0x74617475,
    0x735C0000, 0x73746174, 0x75735F66, 0x72656E63, 0x68000000, 0x73746174, 0x75735F67, 0x65726D61,
    0x6E000000, 0x73746174, 0x75735F69, 0x74616C69, 0x616E0000, 0x73746174, 0x75735F73, 0x70616E69,
    0x73680000, 0x73746174, 0x75735F64, 0x75746368, 0, 0x73746174, 0x75735F64, 0x616E6973,
    0x68000000, 0x2E677363, 0, 0x6D747400, 0x61747400, 0x72657075, 0x626C6963, 0x67756E73,
    0x68697000, 0x67756E67, 0x616E626F, 0x6E676F00, 0x726F7961, 0x6C6E6162, 0x6F6F7374, 0x61727368,
    0x69700000, 0x73747566, 0x665C7665, 0x6869636C, 0x655F7468, 0x696E6773, 0x2E677363, 0,
    0x61690000, 0x6C657665, 0x6C735C25, 0x735C2573, 0, 0x61695F66, 0x72656570, 0x6C617900,
    0x3E99999A,
};

extern int LevLock asm("lbl_8040B0CC");
extern int LevDeaths asm("lbl_804093D4");
extern char *setlastdoor_last asm("lbl_8040B110");
extern void InitLevFadeHSpecials_(void) asm("InitLevFadeHSpecials");
extern void InitPlayerSabreLights(void);
extern int reset_restart asm("lbl_80409158");
extern void LoadObjectAnimFile();
extern float MiscTime asm("lbl_8040B168");
extern TIMER_s LevelTimer asm("lbl_803EAB60");
extern void ResetTimer_(TIMER_s *timer, float time) asm("ResetTimer");
extern void NewMenu(int id, int y, int x) asm("Menu_Open");
extern int GameMenuLevel asm("gMenuDepth");
extern MENU GameMenu[MENU_LEVELS] asm("gMenuStack");
extern int NextArea_FreePlay asm("lbl_804091FC");
extern void InitCredits(void);
extern void NewGame_(void) asm("NewGame");
extern float newgamealpha asm("lbl_8040B0BC");
extern int saveload_savepresent asm("lbl_80408230");
extern int newgamefade asm("lbl_8040B0C0");
extern unsigned char PlayerActive[] asm("lbl_8040B02C");
extern int DoorNextSock asm("lbl_804093DC");
extern int DoorStart asm("lbl_804093D8");
extern char DoorExitName[0x60] asm("lbl_801DC964");
extern OBSTACLE_s *InhibitGadget asm("lbl_8040B10C");
extern BLOWUP *LevBlowUp[16] asm("lbl_803EB044");
extern NUINSTANIM *LevInstAnim[12] asm("lbl_802DA1E8");
extern uint64 LevForceBlownUp[6] asm("lbl_803ED4B0");
extern AIANTINODE_s dynamic_antinodes[16] asm("lbl_801BC3F8");
extern unsigned char LevCutPlayed[0x60] asm("lbl_803ED44C");
extern void BurnoutInit(LEVELDATA *level);
extern void SetPartRTLSet(void *set) asm("fn_80074B80");
extern int rtlResetDynamic(void);
extern void InitDoors_(void) asm("InitDoors");
extern void InitPickups(worldinfo_s *world);
extern void InitPlayers(void);
extern void ClearGameObjects_(void) asm("ClearGameObjects");
extern void InitPositions_(worldinfo_s *world) asm("InitPositions");
extern void TerrainPlatformNewUpdate(void);
extern NUVEC plr_lastpos asm("lbl_803E04C4");
extern void NuFadeObjUpdate(NUVEC *place) asm("fn_80043484");
extern void NuWindUpdate(NUVEC *place) asm("fn_80043F58");
extern void edobjUpdateObjects(float step) asm("fn_80066524");
extern void NuGScnUpdate(NUGSCENE *scene, float time) asm("fn_80029050");
extern void TerrainPlatformOldUpdate(void) asm("fn_8004D4D0");
extern void NuRndrInitWorld(void) asm("fn_80027D00");
extern void edbitsRegisterBaseTerrain(void *terrain) asm("fn_80066484");
extern void edanimRegisterBaseScene(NUGSCENE *scene) asm("fn_80066290");
extern void edbitsRegisterBaseScene(NUGSCENE *scene) asm("fn_80066474");
extern void edobjRegisterBaseScene(NUGSCENE *scene) asm("fn_800698B0");
extern void FindTurretPlatIDs(TURRETSYS_s *sys);
extern void FindLevObjPlatIDs(worldinfo_s *world) asm("fn_800BA6AC");
extern void TerrainSetWallDeflectYScale(float scale) asm("fn_8005A8D4");
extern void TerrainSetCur(TERRSET *terrain) asm("fn_8005A42C");
extern void noterraininit(void) asm("fn_8005A560");
extern void edpartStartPage(signed char page) asm("fn_80075C78");
extern void edppStartPage(char page);
extern void ResetCharacterBuffer(int always) asm("fn_800A1EE8");
extern void DumpCharacterModels_(int all) asm("DumpCharacterModels");
extern int ResetBits asm("lbl_8040915C");
extern void ResetSounds(void) asm("fn_8006DBE8");

void InitWorldInfo(worldinfo_s *world) {
    int page = MENU_NONE;
    int place = -1;

    ResetSounds();
    SetLevelSfxBits(world);
    ResetBits |= RESETBIT_AI;
    if (world->level_data->flags & LEVELFLAG_STATUS) {
        DumpCharacterModels_(0);
        ResetCharacterBuffer(1);
    }
    if (!NOSOUND) {
        NuSoundUpdate();
    }
    if (world->debris_page != -1) {
        edppStartPage(world->debris_page);
    }
    if (world->part_page != -1) {
        edpartStartPage(world->part_page);
    }

    noterraininit();
    TerrainSetCur(world->terrain);
    TerrainPlatformOldUpdate();
    TerrainPlatformNewUpdate();
    TerrainSetWallDeflectYScale(1.0f);
    FindLevObjPlatIDs(world);
    FindTurretPlatIDs(world->turretsys);
    if (!NOSOUND) {
        NuSoundUpdate();
    }
    edobjRegisterBaseScene(world->scene);
    edbitsRegisterBaseScene(world->scene);
    edanimRegisterBaseScene(world->scene);
    edbitsRegisterBaseTerrain(world->terrain);
    NuRndrInitWorld();
    TerrainPlatformOldUpdate();
    if (world->scene) {
        NuGScnUpdate(world->scene, 0.0f);
    }
    edobjUpdateObjects(0.0f);
    NuWindUpdate(&plr_lastpos);
    NuFadeObjUpdate(&plr_lastpos);
    TerrainPlatformNewUpdate();
    if (!NOSOUND) {
        NuSoundUpdate();
    }

    InitPositions_(world);
    if (world->progress) {
        world->progress->been_there = 1;
    }
    Obj = world->objectsys->first;
    ClearGameObjects_();
    InitPlayers();
    if (!NOSOUND) {
        NuSoundUpdate();
    }
    InitPickups(world);
    InitDoors_();
    rtlResetDynamic();
    SetPartRTLSet(world->lights);
    BurnoutInit(world->level_data);
    if (!NOSOUND) {
        NuSoundUpdate();
    }

    memset(LevCutPlayed, 0, NCUTS);
    memset(LevFlag, 0, 8);
    memset(LevObst, 0, sizeof(LevObst));
    memset(LevForce, 0, sizeof(LevForce));
    memset(LevHSpecial, 0, sizeof(LevHSpecial));
    memset(LevPickupFlag, 0, sizeof(LevPickupFlag));
    memset(dynamic_antinodes, 0, 0x40);
    memset(LevFadeHSpecial, 0, sizeof(LevFadeHSpecial));
    memset(LevForceBlownUp, 0, sizeof(LevForceBlownUp));
    memset(LevInstAnim, 0, sizeof(LevInstAnim));
    memset(LevBlowUp, 0, sizeof(LevBlowUp));
    InhibitGadget = 0;
    if (world->level_data->init) {
        world->level_data->init();
    }
    if (!NOSOUND) {
        NuSoundUpdate();
    }

    if (world->level_data->flags & LEVELFLAG_STATUS) {
        page = MENU_STATUS_SCREEN;
    } else {
        switch (world->level) {
        case LEVEL_TITLES:
            DoorExitName[0] = 0;
            DoorStart = 0;
            DoorNextSock = -1;
            if (GAMEDEMO) {
                page = MENU_TITLES;
            } else {
                page = MENU_NEW_GAME;
                PlayerActive[1] = 0;
                PlayerActive[0] = 0;
                newgamefade = 0;
                if (saveload_savepresent) {
                    place = 1;
                }
            }
            newgamealpha = 1.0f;
            ResetStarFieldColours_();
            if (!GAMEDEMO) {
                NewGame_();
            }
            break;
        case LEVEL_STATUS:
            page = MENU_STATUS_SCREEN;
            break;
        case LEVEL_CREDITS:
            InitCredits();
            page = MENU_CREDITS;
            break;
        }
    }
    if (world->area == AREA_MAP) {
        FreePlay = NextArea_FreePlay = 0;
        no_crawl_episode_heading = 0;
    }
    GameMenu[GameMenuLevel].kind = MENU_NONE;
    NewMenu(page, place, -1);
    if (!NOSOUND) {
        NuSoundUpdate();
    }
    ResetTimer_(&LevelTimer, 0.0f);
    map_character_ready = -1;
    MiscTime = 0.0f;
    LoadObjectAnimFile(world);
    world->initialised = 1;
    reset_restart = 1;
    InitPlayerSabreLights();
    InitLevFadeHSpecials_();
    setlastdoor_last = 0;
    LevDeaths = 0;
    LevLock = 0;
    if (!NOSOUND) {
        NuSoundUpdate();
    }
}

/* Retail .rodata 0x801A4EB0..0x801A4F20 (stripped/unmatched pool). */
static const u32 unk_801A4EB0[28] = {
    0, 0x3F800000, 0, 0, 0, 0, 0, 0x3F800000,
    0x3F800000, 0x3F800000, 0, 0, 0, 0, 0, 0x3F800000,
    0x3F800000, 0x41020000, 0x40200000, 0x40A80000, 0x3F800000, 0, 0, 0x3F800000,
    0x3F800000, 0x3F800000, 0, 0,
};

void DrawLevFadeHSpecials(void) {
    struct numtx_s m;
    f32 nearDist;
    f32 farDist;
    s32 i;

    if (*(s32 *)((s8 *)lbl_80409410 + 0x198) == 0x28) {
        nearDist = lbl_80409424;
        farDist = lbl_80409428;
    } else {
        nearDist = lbl_8040941C;
        farDist = lbl_80409420;
    }
    for (i = 0; i < 8; i++) {
        if (NuSpecialExists((s32 *)((i * 0xC) + (s8 *)lbl_802DA1F8)) != 0) {
            if (*(s32 *)((s8 *)lbl_80409410 + 0x198) == 0x28) {
                if (fn_80013890((s32)((i * 0xC) + (s8 *)lbl_802DA1F8), (s32)lbl_803EAD24) != 0) {
                    NuSpecialSetVisibility((s32 *)((i * 0xC) + (s8 *)lbl_802DA1F8), 0);
                    if (((struct cbd6c_b044_s *)lbl_803EB044)->u4 != NULL && !(*(u16 *)((s8 *)(*((struct cbd6c_b044_s *)lbl_803EB044)->u4) + 0x20) & 0x101)) {
                        continue;
                    }
                } else if (fn_80013890((s32)((i * 0xC) + (s8 *)lbl_802DA1F8), (s32)lbl_803EAD30) != 0) {
                    NuSpecialSetVisibility((s32 *)((i * 0xC) + (s8 *)lbl_802DA1F8), 0);
                    if (((struct cbd6c_b044_s *)lbl_803EB044)->u8 != NULL && !(*(u16 *)((s8 *)(*((struct cbd6c_b044_s *)lbl_803EB044)->u8) + 0x20) & 0x101)) {
                        continue;
                    }
                }
            }
            {
                f32 dist;
                f32 alpha;
                m = *(struct numtx_s *)NuSpecialGetDrawMtx((s32 *)((i * 0xC) + (s8 *)lbl_802DA1F8));
                dist = NuVecDist((struct nuvec_s *)&m._30, gCameraState, NULL);
                if (dist < nearDist) {
                    alpha = lbl_801A4EB0[0];
                } else if (dist < farDist) {
                    alpha = (dist - nearDist) / (farDist - nearDist);
                } else {
                    alpha = lbl_801A4EB4[0];
                }
                if (alpha > lbl_801A4EB0[0]) {
                    fn_800272A0((s32 *)((i * 0xC) + (s8 *)lbl_802DA1F8), (s32)&m, alpha);
                }
            }
        }
    }
}

void DumpWorldInfo(struct levels_cbf60_s *arg0) {
    s32 i;

    DestroySuperKit();
    DestroyMiniKit(arg0);
    DestroyCharacterScenes((struct levels_ac698_s *)arg0);
    if (arg0->unk1C8 != NULL) {
        fn_8002A3A8(arg0->unk1C8);
    }
    arg0->unk1C8 = NULL;
    DestroyCutScenes(arg0);
    DestroyWorldScenes(arg0);
    if (arg0->unk5E0 != -1) {
        edppStopPage(arg0->unk5E0);
        fn_8006B03C(arg0->unk5E0);
    }
    if (arg0->unk5E4 != -1) {
        fn_80075CD8(arg0->unk5E4);
        fn_80075B44(arg0->unk5E4);
    }
    if (arg0->unk5E8 != -1) {
        fn_800663D8(arg0->unk5E8);
        fn_800663F0(arg0->unk5E8);
    }
    if (gDebugLevelStreamingEnabled == 0) {
        for (i = 2; i < 8; i++) {
            if (lbl_803B6DD8[i] != 0) {
                edppStopPage(i);
                fn_8006B03C(i);
            }
        }
        for (i = 1; i < 8; i++) {
            if (lbl_803D9020[i] != 0) {
                fn_80075CD8(i);
                fn_80075B44(i);
            }
        }
    }
    for (i = 0; i < arg0->unk75C; i++) {
        if (arg0->unk758[i].unk28 != NULL) {
            fn_80024C64(arg0->unk758[i].unk28);
        }
    }
    ChrisUnallocLevelStuff(arg0);
}

s32 IsCatagory(u8 *obj, s32 index)
{
    return boulder_has_cat(obj, lbl_801D63A4[index]);
}

void SceneSelect_HandleEntry(void)
{
    lbl_801DC964[0] = 0;
    lbl_804093D8 = 0;
    lbl_804093DC = -1;
}

void SetLastDoor(s32 arg0) {
    s32 t = arg0;
    if (t != 0 && t != lbl_8040B110) {
        NuStrCpy((s32 *)lbl_801DC964, t);
        StartDoorPositions();
        lbl_8040B110 = t;
        lbl_8040B190 = t;
    }
}

void CompleteLevel(void) {
    struct episode_s *area;
    s32 i;
    s32 n;

    lbl_80408F2C = 1;
    lbl_804093B0 = 0x7B;
    if (lbl_80408FE0 == 0 && (area = (struct episode_s *)lbl_80409410->unk1AC) != NULL) {
        i = 0;
        n = -1;
        if (i < area->count) {
            do {
                n = area->levels[i];
                if (!(lbl_801D68E4[n * 0xA8 / 4] & 0x4000)) {
                    n = -1;
                    i++;
                }
            } while (i < area->count && n == -1);
        }
        if (n != -1) {
            lbl_804093B0 = n;
        }
    } else {
        lbl_804093B0 = 0x7E;
    }
    if (lbl_8040AF64 != -1) {
        lbl_8040AF94 = 1;
    }
}

void InitLevFadeHSpecials(void) {
    s32 i;
    for (i = 0; i <= 7; i++) {
        if (NuSpecialExists(lbl_802DA1F8 + i * 3) != 0) {
            NuSpecialSetVisibility(lbl_802DA1F8 + i * 3, 0);
        }
    }
}

s32 KaminoInside(void) {
    s32 ret = 0;

    if (lbl_80409410->unk19C == 7) {
        switch (lbl_80409410->unk198) {
        case 0x36:
            if (lbl_8040AFAC != 0 || (s8)lbl_803E0199[0] == 5 || (s8)lbl_803E0199[0] == 6) {
                ret = 1;
            }
            break;
        case 0x39:
            if (lbl_8040AFAC == 0 && lbl_803E0199[0] != 0x1E) {
                ret = 1;
            }
            break;
        }
    }
    return ret;
}

s32 KaminoInDiscoRoom(void) {
    s32 r = 0;
    if (*(s32 *)((s8 *)lbl_80409410 + 0x19C) == 7 && *(s32 *)((s8 *)lbl_80409410 + 0x198) == 0x37) {
        r = (lbl_803E0199[0] ^ 0x15) == 0;
    }
    return r;
}

s32 KaminoDiscoOn(void) {
    return (lbl_802DA3A0.unk31D ^ 2) == 0;
}

extern f32 lbl_801A4EBC[];

void MaulAReset(void)
{
    register s32 value asm("r30");
    s32 msg = lbl_80409238;
    do {
        value = msg && (*(f32 *)(msg + 0x28) != lbl_801A4EBC[0]) ? 10 : 0;
    } while (0);
    SetObstacleChainPhase(lbl_80409410, 1, value, 1);
    SetObstacleChainPhase(lbl_80409410, 5, value, 1);
    SetObstacleChainPhase(lbl_80409410, 6, 10, 1);
    SetObstacleChainPhase(lbl_80409410, 7, 10, 1);
}

void MapResetPanel(void)
{
    f32 t0 = lbl_801A4EC0[0];
    lbl_8040A6B0 = -1;
    lbl_8040B170 = -1;
    lbl_8040A6B4 = t0;
    lbl_8040A6B8 = t0;
}

s32 OutsideDexters(void) {
    return (lbl_803ED3AC[0] ^ 4) == 0;
}

s32 CountOpenEpisodeAreas(s32 row)
{
    s32 n = 0;
    s32 i = 0;
    struct fn_800CC6FC_row *r = &lbl_801DC9C4[row];
    s32 cnt = r->count;
    s8 *p;

    if (n < cnt) {
        p = lbl_801DC9C4[row].ids;
        do {
            if (lbl_803E03A8[*p++].flag != 0) {
                n++;
            }
            i++;
        } while (i < cnt);
    }
    return n;
}

s32 EpisodeComplete(s32 row)
{
    s32 i = 0;
    struct fn_800CC6FC_row *r = &lbl_801DC9C4[row];
    s32 cnt = r->count - 1;
    s8 *p;

    if (i < cnt) {
        p = lbl_801DC9C4[row].ids;
        do {
            if (lbl_803E03A9[*p++].flag == 0) {
                return 0;
            }
            i++;
        } while (i < cnt);
    }
    return 1;
}

void OpenAllLevels(void) {
    s32 i;
    DMH1Tbl *t;
    t = (DMH1Tbl *)lbl_803E0298;
    for (i = 0; i < 0x16; i++) {
        t->e[i].a = 1;
        t->e[i].b = 1;
    }
    if (*(s32 *)((s8 *)lbl_80409410 + 0x198) == 0x7B) {
        Map_LockUnlockDoors();
    }
    lbl_804093E0 = 1;
}

s16 NextPlayLevel(s16 level)
{
    s32 ep = lbl_801D68E0[level].key;
    s32 i = lbl_801D68E0[level].chapter;
    s32 n;
    s16 *p;
    s16 l;
    s32 t;
    struct episode_s *e;

    if (ep != -1) {
        e = (struct episode_s *)((u8 *)lbl_801DC074 + ep * 0x68);
        n = e->count - 1;
        if (i < n) {
            p = (s16 *)(i * 2 + (s32)e->levels);
            do {
                t = *p++;
                ep = t;
                l = ep;
                if (!(lbl_801D68E0[l].flags & 0x1000)) {
                    return l;
                }
                i++;
            } while (i < n);
        }
    }
    return level;
}

extern int GameComplete asm("lbl_804093E0");
extern EPISODEDATA EData[3] asm("lbl_801DC9C4");

void UpdateGameComplete(void) {
    int i;
    int j;

    GameComplete = 1;
    for (i = 0; GameComplete && i < 3; i++) {
        for (j = 0; GameComplete && j < EData[i].area_count - 1; j++) {
            if (!Game.areas[EData[i].areas[j]].complete) {
                GameComplete = 0;
                return;
            }
        }
    }
}

void LoadPerm2(void) {
    ConfigureAllCharacters(1);
}

void UpdateLevel(void) {
    s32 (*temp_r0)();

    temp_r0 = (*(s32 (**)())((s8 *)((*(void **)((s8 *)(lbl_80409410) + (0x1A8)))) + (0x20)));
    if (temp_r0 != NULL) {
        temp_r0();
    }
}

void DrawLevel(void) {
    s32 (*temp_r0)();

    temp_r0 = (*(s32 (**)())((s8 *)((*(void **)((s8 *)(lbl_80409410) + (0x1A8)))) + (0x28)));
    if (temp_r0 != NULL) {
        temp_r0();
    }
}

void *FindDoor(struct lbl_80409410_s *obj, char *name)
{
    struct fn_800CCA04_ent *e = (struct fn_800CCA04_ent *)obj->unk240;
    s32 i;

    if (e != NULL) {
        for (i = 0; i < obj->unk244; i++, e++) {
            if (NuStrICmp(name, e->name) == 0) {
                return e;
            }
        }
    }
    return NULL;
}

void *FindDoorToArea(struct lbl_80409410_s *obj, s32 key)
{
    struct fn_800CCA04_ent *e = (struct fn_800CCA04_ent *)obj->unk240;
    struct fn_800CCA80_area *a;
    s32 n;
    s32 i;
    if (e == NULL) {
        return NULL;
    }
    for (i = 0; i < obj->unk244; i++, e++) {
        if ((e->flags & 8) || e->level == -1) continue;
        a = &lbl_801D68E0[e->level];
        if (a->key == key) {
            return e;
        }
    }
    return NULL;
}

void StoreLevelProgress(s32 arg0) {
    StoreProgressAICharacter();
    StoreProgressCoins(arg0);
    StoreProgressObstacles(arg0);
    StoreProgressForce(arg0);
    StoreProgressTurrets(arg0);
}

void NegotiationsBInit(void) {
    s32 var_r3;

    NuSpecialFind(lbl_80409410->unk1C0, lbl_802DA264, lbl_801A1BD0, 1);
    lbl_8040A658 = PauseMenu_HandleEntry1(lbl_801A1BE4);
    var_r3 = NuSpecialExists(lbl_802DA264);
    if (var_r3 != 0) {
        var_r3 = NuSpecialGetDrawMtx(lbl_802DA264) + 0x30;
    }
    lbl_8040A65C = var_r3;
}

void NegotiationsBAlwaysUpdate(void) {
    if ((NuSpecialExists(lbl_802DA264) != 0) && (NuSpecialGetVisibility(lbl_802DA264) == 1) && ((s32) lbl_8040A658 != -1) && ((s32) lbl_8040A65C != 0)) {
        fn_8006DE5C(lbl_8040A658, lbl_8040A65C);
    }
}

void NegotiationsCInit(void) {
    s32 var_r3;

    NuSpecialFind(lbl_80409410->unk1C0, lbl_802DA270, lbl_801A1BEC, 1);
    lbl_8040A660 = PauseMenu_HandleEntry1(lbl_801A1BE4);
    var_r3 = NuSpecialExists(lbl_802DA270);
    if (var_r3 != 0) {
        var_r3 = NuSpecialGetDrawMtx(lbl_802DA270) + 0x30;
    }
    lbl_8040A664 = var_r3;
}

void GunganBInit(void) {
    (*(s32 *)((s8 *)(lbl_803EAE44) + (0))) = FindObstacle(lbl_80409410, lbl_801A1C90);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (4))) = FindObstacle(lbl_80409410, lbl_801A1C98);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (8))) = FindObstacle(lbl_80409410, lbl_801A1CA0);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (0xC))) = FindObstacle(lbl_80409410, lbl_801A1CA8);
}

void GunganBReset(void) {
    lbl_803EB004[0] = AISysFindArea((*(s32 *)((s8 *)(lbl_80409410) + (0x2E8))), lbl_801A1CB0);
}

void GunganEInit(void) {
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0))) = FindForceObject(lbl_80409410, lbl_801A1CBC, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (4))) = FindForceObject(lbl_80409410, lbl_801A1CC8, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (8))) = FindForceObject(lbl_80409410, lbl_801A1CD4, 0);
}

void GunganEUpdate(void) {
    CheckStackOrder(0x1B);
}

void GunganBAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 8;
            } else {
                lbl_804093B8 = 0xA;
            }
        }
    }
}

void GunganCAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 9;
            } else {
                lbl_804093B8 = 0xB;
            }
        }
    }
}

void GunganEAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s32 var_r29;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r29 = 0xC;
    if ((s32) lbl_804091F8 != 0) {
        var_r29 = 0xD;
    }
    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0xA;
                return;
            }
            lbl_804093B8 = var_r29;
        }
    }
}

void RescueBAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x11;
            } else {
                lbl_804093B8 = 0x13;
            }
        }
    }
}

void RescueCInit(void) {
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB014, lbl_801A1CE0, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB020, lbl_801A1CEC, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB02C, lbl_801A1CF8, 1);
    lbl_80409214 = 0;
    lbl_80409218 = 0;
    lbl_8040921C = 0;
    lbl_80409220 = 0;
}

void RescueEInit(void) {
    (*(s32 *)((s8 *)(lbl_803EAE44) + (0))) = FindObstacle(lbl_80409410, lbl_801A1D64);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (4))) = FindObstacle(lbl_80409410, lbl_801A1D70);
    (*(s32 *)((s8 *)(lbl_803EAE44) + (8))) = FindObstacle(lbl_80409410, lbl_801A1D80);
}

void RescueEAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s32 var_r29;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r29 = 0x15;
    if ((s32) lbl_804091F8 != 0) {
        var_r29 = 0x16;
    }
    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x13;
                return;
            }
            lbl_804093B8 = var_r29;
        }
    }
}

void RetakeBReset(void) {
    s32 i;
    for (i = 0; i <= 14; i++) {
        fn_80127518(lbl_803EB044[i]);
    }
}

void RetakeGReset(void) {
    lbl_80409224 = CheckAIMessage(lbl_80408F58, lbl_801A1E5C, 0);
    lbl_80409228 = CheckAIMessage(lbl_80408F58, lbl_801A1E68, 0);
}

void RetakeGInit(void) {
    lbl_803EAE44[0] = FindObstacle(lbl_80409410, lbl_801A1E78);
}

void RetakeDInit(void)
{
  NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB084, lbl_801A1EA4, 1);
  NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB090, lbl_801A1EAC, 1);
  NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB09C, lbl_801A1EB4, 1);
  NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB0A8, lbl_801A1EBC, 1);
  lbl_8040B154 = 0;
  lbl_8040A668 = 0;
  lbl_8040A66C = 0;
 do { lbl_8040A670 = 0; } while (0);
}

void RetakeEInit(void)
{
  NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB0B4, lbl_801A1F00, 1);
  NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB0C0, lbl_801A1F10, 1);
  NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB0CC, lbl_801A1F20, 1);
  lbl_80409234 = 0;
 do { lbl_8040922C = 0; } while (0);
  lbl_80409230 = 0;
}

void RetakeEAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x26;
            } else {
                lbl_804093B8 = 0x28;
            }
        }
    }
}

void RetakeFReset(void) {
    fn_80127518((*(s32 *)((s8 *)(lbl_803EB044) + (0))));
    fn_80127518((*(s32 *)((s8 *)(lbl_803EB044) + (4))));
    fn_80127518((*(s32 *)((s8 *)(lbl_803EB044) + (8))));
}

void RetakeFAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x27;
            } else {
                lbl_804093B8 = 0x29;
            }
        }
    }
}

void RetakeGAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s32 var_r29;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r29 = 0x2A;
    if ((s32) lbl_804091F8 != 0) {
        var_r29 = 0x2B;
    }
    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x28;
                return;
            }
            lbl_804093B8 = var_r29;
        }
    }
}

void MaulAPanel(void)
{
    struct fn_800CD608_p_s *p;
    u8 a;
    s8 b;
    s32 other;

    p = (struct fn_800CD608_p_s *)FindGameObject(8, 1, 1);
    if (p != NULL && lbl_80409238 != 0 && *(f32 *)(lbl_80409238 + 0x28) == lbl_801A4EC8[0] && (other = lbl_8040923C) != 0) {
        f32 v = *(f32 *)(other + 0x28);
        a = p->b1084;
        b = p->b1085;
        p->b1084 = 3;
        p->b1085 = (u8)(s32)v;
        DrawBossHitPoints(p);
        p->b1085 = b;
        p->b1084 = a;
    }
}

s32 MaulFPanel(void) {
    s32 var_r3;

    var_r3 = FindGameObject(8, 1, 1);
    if ((var_r3 != 0) && ((void *) lbl_80409244 != NULL) && ((*(f32 *)((s8 *)(lbl_80409244) + (0x28))) == lbl_801A4ECC[0])) {
        var_r3 = ((s32 (*)(void))DrawBossHitPoints)();
    }
    return var_r3;
}

void MaulBAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x2D;
            } else {
                lbl_804093B8 = 0x2F;
            }
        }
    }
}

void MaulDInit(void) {
    struct nuvec_s sp8;

    NuSpecialFind(lbl_80409410->unk1C0, &sp8, lbl_801A2184, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EB120, lbl_801A218C, 1);
    lbl_8040B158 = NuSpecialGetDrawMtx(&sp8) + 0x30;
    lbl_8040A67E = 0;
}

void MaulEAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x2F;
            } else {
                lbl_804093B8 = 0x31;
            }
        }
    }
}

void KaminoAInit(void) {
    s32 temp_r3;

    temp_r3 = FindForceObject(lbl_80409410, lbl_801A2220, 0);
    lbl_803EAEC4[0] = temp_r3;
    if (temp_r3 != 0) {
        lbl_802DA1E8[0] = NuSpecialGetInstAnim(temp_r3 + 4);
    }
}

void KaminoAAlwaysUpdate(void) {
    s8 *p;
    s8 v;
    p = (s8 *)lbl_8038E7A0;
    v = 0;
    if (lbl_8040AFAC == 0 && (s8)lbl_803E0199[0] != 5 && (s8)lbl_803E0199[0] != 6) {
        v = 1;
    }
    p[1] = v;
}

void KaminoEInit(void) {
    lbl_803EAEC4[0] = FindForceObject(lbl_80409410, lbl_801A2470, 0);
}

void KaminoFUpdate(void) {
    AddRainDropRipples();
}

s32 KaminoEPanel(void) {
    s32 var_r3;

    var_r3 = FindGameObject(7, 1, 1);
    if ((var_r3 != 0) && (lbl_802DA6D8[3] != 0) && ((*(f32 *)((s8 *)lbl_802DA6D8[3] + 0x28)) == lbl_801A4ED0[0])) {
        var_r3 = ((s32 (*)(void))DrawBossHitPoints)();
    }
    return var_r3;
}

void KaminoDAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x36;
            } else {
                lbl_804093B8 = 0x37;
            }
        }
    }
}

void KaminoCAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x38;
            } else {
                lbl_804093B8 = 0x3A;
            }
        }
    }
}

void KaminoFAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x37;
            } else {
                lbl_804093B8 = 0x39;
            }
        }
    }
}

void FactoryBInit(void) {
    InitPaintPuzzle(lbl_80409410);
}

void FactoryBReset(void) {
    fn_8014CF8C(lbl_80409410);
    lbl_8040B19C = CheckAIMessage(lbl_80408F58, lbl_801A25B8, 0);
}

void FactoryBUpdate(void)
{
  s32 new_var;
  f32 var_f0;
  UpdatePaintPuzzle();
  if (((s32) lbl_8040B18C) != 2)
  {
    fn_8006DCD4(lbl_801A25C8, 0);
  }
  if (((void *) lbl_8040B19C) != ((void *) 0))
  {
    new_var = lbl_8040B19C;
    if (((s32) lbl_8040B18C) == 2)
    {
      var_f0 = lbl_801A4ED4[0];
    }
    else
    {
      var_f0 = lbl_801A4ED8[0];
    }
    *((f32 *) (((s8 *) new_var) + 0x28)) = var_f0;
  }
}

void fn_800CDC64(void) {
    DrawPaintPuzzle();
}

void FactoryGInit(void) {
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0))) = FindForceObject(lbl_80409410, lbl_801A2628, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (4))) = FindForceObject(lbl_80409410, lbl_801A2630, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (8))) = FindForceObject(lbl_80409410, lbl_801A2638, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0xC))) = FindForceObject(lbl_80409410, lbl_801A2640, 0);
    lbl_804092C4 = 0;
}

void FactoryGReset(void)
{
    lbl_8040B164 = 0;
    lbl_8040B0C8 = lbl_801A4EDC[0];
}

void FactoryBAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x41;
            } else {
                lbl_804093B8 = 0x43;
            }
        }
    }
}

void FactoryDInit(void) {
    NuSpecialFind(lbl_80409410->unk1C0, lbl_802DA750, lbl_801A269C, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_802DA75C, lbl_801A26A4, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_802DA768, lbl_801A26AC, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_802DA774, lbl_801A26B4, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_802DA780, lbl_801A26BC, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_802DA78C, lbl_801A26C4, 1);
    lbl_8040B154 = 0;
}

void FactoryDAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x42;
            } else {
                lbl_804093B8 = 0x44;
            }
        }
    }
}

void FactoryEAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x43;
            } else {
                lbl_804093B8 = 0x45;
            }
        }
    }
}

void FactoryGAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x45;
            } else {
                lbl_804093B8 = 0x47;
            }
        }
    }
}

void JediBAlwaysUpdate(void) {
    s32 var_r9;

    var_r9 = 0x4A;
    if ((s32) lbl_804091F8 != 0) {
        var_r9 = 0x4B;
    }
    lbl_804093B8 = var_r9;
}

void GunshipAInit(void)
{
    s16 *h;
    s32 *s;
    s32 off;
    s16 z;
    u8 *base = (u8 *)lbl_801D6648;

    if (*(s32 *)base != 0) {
        z = 0; s = lbl_803EAD24; h = (s16 *)base + 9; off = 0;
        do {
            NuSpecialFind(lbl_80409410->unk1C0, s, *(s32 **)((s32)off + (s32)base), 1);
            if (NuSpecialExists(s) != 0) {
                NuSpecialSetVisibility(s, 0);
                *h = z;
            }
            off += 0x14;
            h += 10;
            s += 3;
        } while (*(s32 *)((s32)off + (s32)base) != 0);
    }
}

void fn_800CE11C(void) {
    fn_800C3A24(lbl_801D6648);
}

void fn_800CE144(void) {
    u8 *p = (u8 *)lbl_8040B060;
    p[0] = 0;
    p[1] = 0;
    lbl_8040B168 = lbl_801A4EE0[0];
    fn_800C3A24(lbl_801D6774);
}

void GunshipBPanel(void) {
    if (((s32) lbl_8040B060[0] == 1) && (lbl_8040B168 > lbl_801A4EE4[0])) {
        DrawTimer((s32) lbl_8040B168 + 1, 0, 0);
    }
}

void DookuCReset(void) {
    s32 *p;

    p = (s32 *)lbl_802E0B88;
    memset(p, 0, 0x14);
    p[0] = SetAIMessage(lbl_80408F58, lbl_801A2AE4, 0, lbl_801A4EE8[0]);
    p[1] = CheckAIMessage(lbl_80408F58, lbl_801A20B4, 0);
    NuSpecialFind((*(s32 *)((s8 *)(lbl_80409410) + (0x1C0))), p + 2, lbl_801A2AF0, 1);
}

s32 DookuCPanel(void) {
    s32 var_r3;

    var_r3 = FindGameObject(0xE, 1, 1);
    if ((var_r3 != 0) && ((void *) lbl_802E0B8C[0] != NULL) && ((*(f32 *)((s8 *)(lbl_802E0B8C[0]) + (0x28))) == lbl_801A4EEC[0])) {
        var_r3 = ((s32 (*)(void))DrawBossHitPoints)();
    }
    return var_r3;
}

void DookuCAlwaysUpdate(void) {
    s32 var_r9;

    var_r9 = 0x52;
    if ((s32) lbl_804091F8 != 0) {
        var_r9 = 0x53;
    }
    lbl_804093B8 = var_r9;
}

void CruiserAInit(void) {
    *lbl_8040B060 = 0;
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EAD24, lbl_801A2B00, 1);
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EAD30, lbl_801A2B10, 1);
    if (((s32) lbl_804091F8 != 0) || ((s32) lbl_803EAD09[0] != 0)) {
        *lbl_8040B060 = 2;
    }
}

void CruiserAUpdate(void) {
    if ((s32) lbl_8040B060[0] == 1) {
        lbl_8040B060[0] = 2;
        if (NuSpecialExists(lbl_803EAD24) != 0) {
            NuSpecialSetVisibility(lbl_803EAD24, 1);
        }
        if (NuSpecialExists(lbl_803EAD30) != 0) {
            NuSpecialSetVisibility(lbl_803EAD30, 1);
        }
    }
}

void CruiserCReset(void) {
    memset(lbl_802E0B9C, 0, 0x14);
}

void CruiserCPanel(void) {
    s32 *p = lbl_802E0B9C;
    if (p[1] != 0 && (void *)p[0] != NULL && *(f32 *)((s8 *)p[0] + 0x28) == lbl_801A4EF0[0]) {
        DrawBossHitPoints((void *)p[1]);
    }
}

void CruiserFInit(void) {
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0))) = FindForceObject(lbl_80409410, lbl_801A2B7C, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (4))) = FindForceObject(lbl_80409410, lbl_801A2B84, 0);
}

/* Cruiser_B exit (level table +0x24): socks 5-8, or sock 2 short of 8.125, lead to
 * Cruiser_G (0x5E); everything else to Cruiser_C (0x5A). */
void CruiserBAlwaysUpdate(void) {
    struct nuvec_s pos;
    struct sockposition_s sp;
    s32 level;

    if (AveragePlayerPos(&pos, &sp) != 0) {
        if (((sp.sock >= 5) && (sp.sock <= 8)) || ((sp.sock == 2) && (sp.distance < lbl_801A4EF4[0]))) {
            level = 0x5E;
        } else {
            level = 0x5A;
        }
        lbl_804093B8 = level;
    }
}

/* Cruiser_C exit: sock 5, or sock 6 past 2.5, leads to Cruiser_B (0x59); else Cruiser_D. */
void CruiserCAlwaysUpdate(void) {
    struct nuvec_s pos;
    struct sockposition_s sp;
    s32 level;

    if (AveragePlayerPos(&pos, &sp) != 0) {
        if ((sp.sock == 5) || ((sp.sock == 6) && (sp.distance > lbl_801A4EF8[0]))) {
            level = 0x59;
        } else {
            level = 0x5B;
        }
        lbl_804093B8 = level;
    }
}

void CruiserDAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x5C;
            } else {
                lbl_804093B8 = 0x5A;
            }
        }
    }
}

/* Cruiser_E exit: sock 2 short of 5.25 (the Cruiser_D end) leads back to Cruiser_D (0x5B);
 * else Cruiser_F (0x5D). */
void CruiserEAlwaysUpdate(void) {
    struct nuvec_s pos;
    struct sockposition_s sp;

    if (AveragePlayerPos(&pos, &sp) != 0) {
        if ((sp.sock == 2) && (sp.distance < lbl_801A4EFC[0])) {
            lbl_804093B8 = 0x5B;
        } else {
            lbl_804093B8 = 0x5D;
        }
    }
}

void CruiserFAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s32 var_r29;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r29 = 0x5F;
    if ((s32) lbl_804091F8 != 0) {
        var_r29 = 0x61;
    }
    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x5C;
                return;
            }
            lbl_804093B8 = var_r29;
        }
    }
}

void CruiserGAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x58;
            } else {
                lbl_804093B8 = 0x59;
            }
        }
    }
}

void CruiserGInit(void) {
    lbl_803EAEC4[0] = FindForceObject(lbl_80409410, lbl_801A1BA8, 0);
    lbl_8040B154 = 1;
}

void GrievousAInit(void) {
    u8 *p;

    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EAD24, lbl_801A2B98, 1);
    if (NuSpecialExists(lbl_803EAD24) != 0) {
        if (lbl_804091F8 != 0 || (p = (u8 *)lbl_803EACC4, p[0x4B] != 0 && p[0x4C] != 0)) {
            NuSpecialSetVisibility(lbl_803EAD24, 0);
        }
    }
}

void GrievousAReset(void) {
    lbl_80409348 = 0;
    lbl_80409344 = CheckAIMessage(lbl_80408F58, lbl_801A20B4, 0);
}

void GrievousAPanel(void) {
    if (((s32) lbl_80409348 != 0) && ((void *) lbl_80409344 != NULL) && ((*(f32 *)((s8 *)(lbl_80409344) + (0x28))) == lbl_801A4F00[0])) {
        DrawBossHitPoints((void *) lbl_80409348);
    }
}

void KashyyykAInit(void) {
    lbl_803EAEC4[0] = FindForceObject(lbl_80409410, lbl_801A2BA8, 0);
}

void KashyyykAReset(void) {
    lbl_8040934C = CheckAIMessage(lbl_80408F58, lbl_801A2BB8, 0);
    lbl_80409350 = CheckAIMessage(lbl_80408F58, lbl_801A2BC8, 0);
    lbl_80409354 = FindCutSceneInst(lbl_80409410, 0x50);
}

extern char lbl_801A2BEC[];
extern s32 lbl_801A2BF8[];

void KashyyykBInit(void)
{
    char name[16];
    s32 i;

    for (i = 0; i < 6; i++) {
        sprintf(name, lbl_801A2BEC, i + 1);
        if (NuSpecialFind(lbl_80409410->unk1C0, (s32 *)&lbl_803ED2C0[i], (s32 *)name, 1))
            lbl_803ED308[i] = AIAntindodeCreate(NuSpecialGetDrawPos(&lbl_803ED2C0[i]), lbl_80409358);
        else
            lbl_803ED308[i] = NULL;
    }
    NuSpecialFind(lbl_80409410->unk1C0, lbl_803EAD24, lbl_801A2BF8, 1);
}

void KashyyykCInit(void) {
    lbl_803EAEC4[0] = FindForceObject(lbl_80409410, lbl_801A2C08, 0);
}

void KashyyykBAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x64;
            } else {
                lbl_804093B8 = 0x66;
            }
        }
    }
}

void KashyyykCAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x65;
            } else {
                lbl_804093B8 = 0x67;
            }
        }
    }
}

void KashyyykDAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x66;
            } else {
                lbl_804093B8 = 0x68;
            }
        }
    }
}

void TempleCInit(void) {
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0))) = FindForceObject(lbl_80409410, lbl_801A2CE0, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (4))) = FindForceObject(lbl_80409410, lbl_801A2CEC, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (8))) = FindForceObject(lbl_80409410, lbl_801A2CFC, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0xC))) = FindForceObject(lbl_80409410, lbl_801A2D0C, 0);
    (*(s32 *)((s8 *)(lbl_803EAEC4) + (0x10))) = FindForceObject(lbl_80409410, lbl_801A2D1C, 0);
}

void TempleBAlwaysUpdate(void) {
    struct nuvec_s sp8;
    s16 temp_r0;
    s8 *temp_r9;
    struct nugspline_s *temp_r31;
    struct nuvec_s *var_r30;

    var_r30 = NULL;
    temp_r31 = lbl_80409410->unk1974;
    if (temp_r31 != NULL) {
        if (AveragePlayerPos(&sp8, NULL) != 0) {
            var_r30 = &sp8;
        }
        if (var_r30 != NULL) {
            temp_r9 = temp_r31->pts;
            temp_r0 = temp_r31->ptsize;
            if (InsideLineXZ((*(f32 *)&(sp8)), sp8.z, (*(f32 *)((s8 *)(temp_r9) + (0))), (*(f32 *)((s8 *)(temp_r9) + (8))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (0))), (*(f32 *)((s8 *)(&temp_r9[temp_r0]) + (8)))) != 0) {
                lbl_804093B8 = 0x6D;
            } else {
                lbl_804093B8 = 0x6B;
            }
        }
    }
}

void TempleBInit(void) {
    lbl_803EAEC4[0] = FindForceObject(lbl_80409410, lbl_801A2D30, 0);
}

void TempleBReset(void) {
    void *p = (void *)lbl_803EAEC4[0];
    if (p != NULL && (*(u16 *)((s8 *)p + 0x20) & 0x101) == 0) {
        ResetForceObject(p);
    }
}

void VaderAInit(void)
{
    s32 *p = lbl_802E0BBC;

    memset(p, 0, 0x28);
    *(struct ailocator_s **)((s8 *)p + 0x20) = AIPathFindLocator(lbl_80409410->unk2E8, lbl_801A2D3C);
    lbl_802E0BBC[0] = SetAIMessage(lbl_80408F58, (s32 *)lbl_801A2D48, 0, lbl_801A4F04[0]);
    lbl_803EAEC4[0] = FindForceObject(lbl_80409410, lbl_801A2D58, 0);
    lbl_803EAEC4[1] = FindForceObject(lbl_80409410, lbl_801A2D60, 0);
}

void VaderAReset(void) {
    s32 *p;
    DrawTimer(0, 0, 1);
    p = lbl_802E0BBC;
    if (*(s16 *)((s8 *)p + 8) != 0) {
        VaderAStartCollapseStage();
    }
    p[9] = 1;
}

void VaderAPanel(void) {
    s8 *p = (s8 *)lbl_802E0BBC;
    if (*(s16 *)(p + 8) != 0 && *(s16 *)(p + 8) <= 2) {
        DrawTimer((s32)*(f32 *)(p + 4) + 1, *(s16 *)(p + 0xA), 0);
        *(s16 *)(p + 0xA) = 0;
    }
}

void VaderBReset(void) {
    lbl_80409368 = SetAIMessage(lbl_80408F58, lbl_801A2DE8, 0, lbl_801A4F08[0]);
}

void VaderBUpdate(void) {
    if (((void *) lbl_80409368 != NULL) && ((*(f32 *)((s8 *)(lbl_80409368) + (0x28))) == lbl_801A4F0C[0])) {
        lbl_80408F2C = 1;
        lbl_804093B0 = 0x72;
        if ((s32) lbl_8040AF64 != -1) {
            lbl_8040AF94 = 1;
        }
    }
}

void VaderCReset(void)
{
    lbl_802E0BE4.unk94 = 0;
}

void VaderCPanel(void) {
    s32 v;
    if (lbl_802E0BE4.unk0 != NULL && lbl_802E0BE4.unk0->unk28 == lbl_801A4F10[0] && lbl_80409008 == NULL) {
        if ((s32)lbl_80409004 == gPlayer1Pointer[0]) {
            v = gPlayer1Pointer[1];
        } else {
            v = gPlayer1Pointer[0];
        }
        if (v != 0) {
            DrawBossHitPoints(v);
        }
    }
}

void VaderCAlwaysUpdate(void)
{
    lbl_804093B8 = 115;
}

void BonusAReset(void) {
    lbl_8040A6A8 = CheckAIMessage(lbl_80408F58, lbl_801A2E90, 0);
}

void BonusAUpdate(void) {
    if (((void *) lbl_8040A6A8 != NULL) && ((*(f32 *)((s8 *)(lbl_8040A6A8) + (0x28))) == lbl_801A4F14[0])) {
        lbl_804093B0 = 0x7A;
        lbl_80408F2C = 1;
        if ((s32) lbl_8040AF64 != -1) {
            lbl_8040AF94 = 1;
        }
    }
}

/* Bonus_A exit: sock 3 with one candidate leads to Bonus_Status (0x7A); else Bonus_B. */
void BonusAAlwaysUpdate(void) {
    struct nuvec_s pos;
    struct sockposition_s sp;

    if ((AveragePlayerPos(&pos, &sp) != 0) && (sp.sock != -1)) {
        if ((sp.sock == 3) && (sp.candidate_count == 1)) {
            lbl_804093B8 = 0x7A;
        } else {
            lbl_804093B8 = 0x79;
        }
    }
}

void MapEKilledCallback(void)
{
    lbl_803ED35C[0].f58 = lbl_801A4F18[0];
    lbl_803ED35C[0].h52 = lbl_803ED35C[0].h52 - 1;
}

void MapEReset(void) {
    s32 temp_r3;

    lbl_803ED3AC[0] = -1;
    temp_r3 = FindObstacle((s32) lbl_80409410, lbl_801A307C);
    if (temp_r3 != 0) {
        SetObstacleChainPhase(lbl_80409410, (s8) (*(u8 *)((s8 *)(temp_r3) + (0x71))), 0, 0);
    }
}

void MapEDraw(void) {
    DrawShop3D();
    Map_DrawMiniKits();
}

extern s32 lbl_801A4D44[];
extern s32 lbl_801A4D4C[];
extern s32 lbl_801A4D50[];
extern struct levelblob_s lbl_803DB158;
void fn_800E64DC(void *);

struct levelblob_s {
    u8 pad0[0x180];
    void *p180;
    void *p184;
    void *p188;
    s32 f18C;
    s32 f190;
    u8 pad194[4];
    s32 f198;
    s32 f19C;
    s32 f1A0;
    s32 f1A4;
    struct fn_800CCA80_area *f1A8;
    u8 *f1AC;
    void *f1B0;
    struct gameaiscript_level_s *f1B4;
    u8 pad1B8[0x5E0 - 0x1B8];
    s32 f5E0;
    u8 pad5E4[4];
    s32 f5E8;
};

s32 ResetWorldInfo(struct levelblob_s *arg0, s32 arg1) {
    s32 active;
    struct levelblob_s *other;
    void *lo;
    void *hi;
    s32 span;
    struct fn_800CCA80_area *area;
    s32 key;
    s32 off;
    s32 chapter;
    u8 *ep;

    active = arg0->f190 != 0;
    if (active != 0) {
        if (arg0->f198 == arg1) {
            struct fn_800CCA80_area *row = &lbl_801D68E0[arg1];
            if ((row->key != -1) && (lbl_804090E0 == 0)) {
                return 0;
            }
        }
        if (active != 0) {
            DumpWorldInfo((struct levels_cbf60_s *)arg0);
        }
    }
    if (lbl_804090E0 != 0) {
        other = &lbl_803DB158;
        if (arg0 == other) {
            other = (struct levelblob_s *)((u8 *)arg0 + 0x1E18);
        }
        if ((other->f190 != 0) && (other->f198 == arg1)) {
            DumpWorldInfo((struct levels_cbf60_s *)other);
        }
    }
    lo = arg0->p180;
    hi = arg0->p188;
    memset(arg0, 0, 0x1E18);
    span = (s32)((u8 *)hi - (u8 *)lo);
    arg0->p180 = lo;
    arg0->p188 = hi;
    arg0->p184 = lo;
    if (span > 0) {
        __builtin_memset(lo, 0, span);
    }
    arg0->f198 = arg1;
    if (arg1 != -1) {
        area = &lbl_801D68E0[arg1];
        off = arg1 * 0xA8;
        arg0->f1A8 = area;
        key = area->key;
        arg0->f19C = key;
        if (key != -1) {
            ep = (u8 *)lbl_801DC074 + key * 0x68;
            arg0->f1AC = ep;
            arg0->f1A0 = (s8)ep[0x3B];
            arg0->f1A4 = (s8)ep[0x3C];
        } else {
            arg0->f1A4 = key;
            arg0->f1A0 = key;
        }
        if (arg0->f1A0 != -1) {
            arg0->f1B0 = &lbl_801DC9C4[arg0->f1A0];
        }
        arg0->f5E0 = -1;
        arg0->f5E8 = -1;
        chapter = ((struct fn_800CCA80_area *)((u8 *)lbl_801D68E0 + arg1 * 0xA8))->chapter;
        if ((chapter == -1) || (chapter > 0x11)) {
            arg0->f1B4 = NULL;
        } else {
            arg0->f1B4 = &lbl_803EB190[chapter];
        }
        NuStrCpy((s32 *)arg0, (s32)lbl_801A4D44);
        NuStrCat((s32 *)arg0, *(s32 **)((u8 *)arg0->f1A8 + 8));
        NuStrCpy((s32 *)((u8 *)arg0 + 0x80), (s32)arg0);
        NuStrCat((s32 *)((u8 *)arg0 + 0x80), lbl_801A4D4C);
        NuStrCat((s32 *)((u8 *)arg0 + 0x80), *(s32 **)((u8 *)arg0->f1A8 + 0xC));
        NuStrCpy((s32 *)((u8 *)arg0 + 0x100), (s32)((u8 *)arg0 + 0x80));
        NuStrCat((s32 *)((u8 *)arg0 + 0x100), lbl_801A4D50);
        fn_800E64DC(arg0);
    }
    return 1;
}

s32 ConfigureBlowUps(struct levels_cbf60_s *, s32 *);
s32 ConfigureDoorTriggers(struct levels_cbf60_s *, s32 *);
s32 ConfigureForceSfx(struct levels_cbf60_s *, s32 *);
s32 ConfigureLevelAfterLoad(struct levels_cbf60_s *);
s32 ConfigureLevelBeforeLoad(struct levels_cbf60_s *);
s32 ConfigureRippleEffects(struct levels_cbf60_s *, s32 *);
s32 ConfigureSfxRemove(struct levels_cbf60_s *, s32 *);
s32 ConfigureTubes(struct levels_cbf60_s *, s32 *);
s32 ConfigureZipUps(struct levels_cbf60_s *, s32 *);
s32 CreateTurretSys(s32 *, u8 *, s32);
s32 GameAIScriptAddLevelSfx(struct levels_cbf60_s *, s32 *);
s32 InitMiniKit(u8 *, s32 *, u8 *);
s32 InitObstacles(struct levels_cbf60_s *);
s32 LoadCharacterScene(s32 *, s32 *, u8 *, s32 *, s32);
void LoadForceFile(struct levels_cbf60_s *);
s32 LoadLevelConfigFile();
s32 LoadLights(struct levels_cbf60_s *);
void LoadMiniKit(u8 *, s32, s32 *, u8 *);
s32 LoadObjectFile(struct levels_cbf60_s *);
void LoadPARTFile(struct levels_cbf60_s *);
s32 LoadParticleFile(struct levels_cbf60_s *);
s32 Map_FixUpMiniKits(struct levels_cbf60_s *, s32 *, u8 *);
s32 fn_8000A40C(s32 *);
s32 fn_8000A500(s32);
s32 fn_8002171C(s32);
void fn_80021738(struct nuhspecial_s *, s32, s32);
s32 fn_80039CA8(u8 *, s32, s32, s32, s32);
s32 rtlFindByUserId(s32, s32);
s32 rtlGetDirection(s32, s32, void *);
s32 fn_80086A04(s32 *, u8 *, s32, s32, s32, s32, s32 *);
void *APIObjectSysInit(s32, s32 *, u8 *);
s32 fn_80095BA0(s32 *, s32 *, s32);
s32 SockSysGenerateData(s32, s32 *, s32 *);
s32 fn_80098D48(s32, s32 *, s32 *, s32 *, u8 *, s32);
s32 fn_8009D5D0(s32 *, s32, f32);
s32 FinishLoop(s32);
s32 LoadTerrainFile(struct levels_cbf60_s *);
s32 fn_800B4758(struct levels_cbf60_s *);
s32 InitObstaclesOnce(struct levels_cbf60_s *);
s32 ObjectControlSysCreate(s32 *, u8 *, s32, s32);
s32 LoadCutScenes(struct levels_cbf60_s *);
s32 InitForce(struct levels_cbf60_s *);
s32 fn_801271A0(struct levels_cbf60_s *);
s32 AIPathCnxControlSysCreate(s32 *, u8 *, s32);
s32 fn_8013EF38(struct levels_cbf60_s *);
s32 LoadSuperKit(u8 *, s32 *, u8 *);
s32 GrabMem(struct levels_cbf60_s *);
extern s32 lbl_801A30D0[];
extern s32 lbl_801A30E0[];
extern s32 lbl_801A4D20[];
extern s32 lbl_801A4D58[];
extern s32 lbl_801A4D68[];
extern s32 lbl_801A4D78[];
extern s32 lbl_801A4D88[];
extern s32 lbl_801A4D98[];
extern s32 lbl_801A4DA8[];
extern s32 lbl_801A4DB8[];
extern s32 lbl_801A4DC8[];
extern s32 lbl_801A4DD8[];
extern s32 lbl_801A4DE8[];
extern s32 lbl_801A4DF8[];
extern s32 lbl_801A4E08[];
extern s32 lbl_801A4E18[];
extern s32 lbl_801A4E28[];
extern s32 lbl_801A4E30[];
extern s32 lbl_801A4E34[];
extern s32 lbl_801A4E38[];
extern s32 lbl_801A4E48[];
extern s32 lbl_801A4E54[];
extern s32 lbl_801A4E68[];
extern s32 lbl_801A4E84[];
extern s32 lbl_801A4E88[];
extern s32 lbl_801A4E98[];
extern f32 lbl_801A4EA4[];
extern s32 lbl_801DEC3C[];
extern s32 lbl_803ED4E0[];
extern s32 lbl_80407D60;
extern s32 lbl_80408ED0;
extern s32 lbl_80408ED8;
extern s32 lbl_80408EEC;
extern s32 lbl_80408EF0;
extern s32 lbl_80408EF4;
extern s32 lbl_80408EF8;
extern s32 lbl_80409418;
extern s32 lbl_8040AF30;

struct lwi_info_s {
    u8 pad0[4];
    s32 flags;
    s32 unk8;
    s32 unkC;
    u8 pad10[0x31];
    u8 unk41;
};

struct lwi_extra_s {
    u8 pad0[0x32];
    u8 flags;
};

struct lwi_world_s {
    u8 pad0[0x80];
    char unk80[0x80];
    u8 unk100[0x84];
    s32 unk184;
    s32 unk188;
    s32 unk18C;
    s32 unk190;
    s32 unk194;
    s32 unk198;
    s32 unk19C;
    u8 pad1A0[8];
    struct lwi_info_s *unk1A8;
    struct lwi_extra_s *unk1AC;
    u8 pad1B0[0x10];
    s32 unk1C0;
    s32 unk1C4;
    void *unk1C8;
    u8 unk1CC[0x3C];
    u8 unk208[0xC];
    u8 unk214[0xC4];
    s32 unk2D8;
    s32 unk2DC;
    void *unk2E0;
    s32 unk2E4;
    s32 unk2E8;
    u8 pad2EC[0x284];
    s32 unk570;
    s32 unk574;
    s32 unk578;
    s32 unk57C;
    u8 pad580[0x190];
    s32 unk710;
    u8 pad714[0x4C];
    s32 unk760;
    s32 unk764;
    s32 unk768;
    u8 pad76C[0x16A8];
    s32 unk1E14;
};

static inline void *lwi_get_inst_anim(s32 scene, s32 i) {
    struct nuhspecial_s sp;
    fn_80021738(&sp, scene, i);
    return ((void *(*)(struct nuhspecial_s *))NuSpecialGetInstAnim)(&sp);
}
void LoadWorldInfo(struct levels_cbf60_s *arg0_in) {
    struct lwi_world_s *arg0 = (struct lwi_world_s *)arg0_in;
    struct {
        char sp8[0x100];
        char sp108[0x20];
        s32 sp128;
        s32 pad;
    } loc;
    s32 i;
    s32 temp_r0;
    s32 temp_r29;
    s32 temp_r3_2;
    s32 temp_r3_3;
    void *temp_r3;

    LoadLevelConfigFile();
    if (lbl_8040AFF0 == 0) {
        ConfigureLevelBeforeLoad((struct levels_cbf60_s *)arg0);
        if (lbl_8040AFF0 == 0) {
            if (arg0->unk1A8->flags & 4) {
                arg0->unk184 = (arg0->unk184 + 0x3F) & ~0x3F;
                if (arg0->unk198 == 0x7C) {
                    NuStrCpy(loc.sp8, (s32)lbl_801A4D58);
                    switch (lbl_8040B100) {
                    default:
                        NuStrCat(loc.sp8, lbl_801A30E0);
                        break;
                    case 1:
                        NuStrCat(loc.sp8, lbl_801A4D68);
                        break;
                    case 2:
                        NuStrCat(loc.sp8, lbl_801A4D78);
                        break;
                    case 3:
                        NuStrCat(loc.sp8, lbl_801A4D88);
                        break;
                    case 4:
                        NuStrCat(loc.sp8, lbl_801A4D98);
                        break;
                    case 6:
                        NuStrCat(loc.sp8, lbl_801A4DA8);
                        break;
                    }
                } else if (arg0->unk198 == 0x7E && lbl_80408FE0 != 0) {
                    NuStrCpy(loc.sp8, (s32)lbl_801A4DB8);
                    switch (lbl_8040B100) {
                    default:
                        NuStrCat(loc.sp8, lbl_801A30D0);
                        break;
                    case 1:
                        NuStrCat(loc.sp8, lbl_801A4DC8);
                        break;
                    case 2:
                        NuStrCat(loc.sp8, lbl_801A4DD8);
                        break;
                    case 3:
                        NuStrCat(loc.sp8, lbl_801A4DE8);
                        break;
                    case 4:
                        NuStrCat(loc.sp8, lbl_801A4DF8);
                        break;
                    case 6:
                        NuStrCat(loc.sp8, lbl_801A4E08);
                        break;
                    case 5:
                        NuStrCat(loc.sp8, lbl_801A4E18);
                        break;
                    }
                } else {
                    NuStrCpy(loc.sp8, (s32)arg0->unk80);
                }
                NuStrCat(loc.sp8, lbl_801A4E28);
                lbl_80407D60 = arg0->unk1A8->unk41 + 1;
                loc.sp128 = arg0->unk188;
                temp_r0 = fn_8002A4B0(&arg0->unk184, &loc.sp128, (s32 *)loc.sp8);
                arg0->unk1C0 = temp_r0;
                arg0->unk1E14 = fn_800BA740(temp_r0);
                lbl_80407D60 = 0;
                temp_r29 = arg0->unk1C0;
                if (temp_r29 != 0) {
                    for (i = 0; i < fn_8002171C(temp_r29); i++) {
                        temp_r3 = lwi_get_inst_anim(temp_r29, i);
                        if (temp_r3 != NULL) {
                            *(f32 *)((s8 *)temp_r3 + 0x54) = *(f32 *)((s8 *)temp_r3 + 0x40);
                        }
                    }
                }
            }
            if (lbl_8040AFF0 == 0) {
                if (lbl_80408ED8 != 0) {
                    fn_8009D5D0(lbl_801A4D20, 1, lbl_801A4EA4[0]);
                    lbl_80408ED0 = 0;
                    FinishLoop(2);
                }
                if (arg0->unk1A8->flags & 0x4000) {
                    if (arg0->unk19C != -1) {
                        LoadMiniKit(arg0->unk208, arg0->unk19C, &arg0->unk184, (u8 *)&arg0->unk188);
                        InitMiniKit(arg0->unk208, &arg0->unk184, (u8 *)&arg0->unk188);
                        if (lbl_8040AFF0 != 0) {
                            goto block_126;
                        }
                    }
                    LoadSuperKit(arg0->unk214, &arg0->unk184, (u8 *)&arg0->unk188);
                } else {
                    loc.sp128 = arg0->unk188;
                    LoadCharacterScene(&arg0->unk184, &loc.sp128, arg0->unk1CC, lbl_801A4E30, arg0->unk1A8->flags & 0x80);
                    if (lbl_8040AFF0 != 0) {
                        goto block_126;
                    }
                    loc.sp128 = arg0->unk188;
                    LoadCharacterScene(&arg0->unk184, &loc.sp128, &arg0->unk1CC[0xC], lbl_801A4E34, arg0->unk1A8->flags & 0x100);
                    if (lbl_8040AFF0 != 0) {
                        goto block_126;
                    }
                    loc.sp128 = arg0->unk188;
                    LoadCharacterScene(&arg0->unk184, &loc.sp128, &arg0->unk1CC[0x18], lbl_801A4E38, arg0->unk1A8->flags & 0x400);
                    if (lbl_8040AFF0 != 0) {
                        goto block_126;
                    }
                    loc.sp128 = arg0->unk188;
                    LoadCharacterScene(&arg0->unk184, &loc.sp128, &arg0->unk1CC[0x24], lbl_801A4E48, arg0->unk1A8->flags & 0x800);
                    if (lbl_8040AFF0 != 0) {
                        goto block_126;
                    }
                    loc.sp128 = arg0->unk188;
                    LoadCharacterScene(&arg0->unk184, &loc.sp128, &arg0->unk1CC[0x30], lbl_801A4E54, arg0->unk1A8->flags & 0x2000);
                }
                if (lbl_8040AFF0 == 0) {
                    if (lbl_8040AFB8 != 0 && !(arg0->unk1A8->flags & 0x1000)) {
                        loc.sp128 = arg0->unk188;
                        arg0->unk184 = (arg0->unk184 + 0x3F) & ~0x3F;
                        arg0->unk1C8 = (void *)fn_8002A4B0(&arg0->unk184, &loc.sp128, lbl_801A4E68);
                    }
                    LoadParticleFile((struct levels_cbf60_s *)arg0);
                    if (lbl_8040AFF0 == 0) {
                        ((s32 (*)())(LoadCutScenes))(arg0);
                        if (lbl_8040AFF0 == 0) {
                            arg0->unk2D8 = (arg0->unk1A8->flags & 0x5000) ? 1 : 0;
                            if (arg0->unk2D8 == 0) {
                                loc.sp128 = arg0->unk188;
                                arg0->unk2DC = fn_80095BA0(&arg0->unk184, &loc.sp128, arg0->unk1C0);
                            }
                            fn_800B4758((struct levels_cbf60_s *)arg0);
                            InitObjectTable((s32)arg0);
                            ConfigureLevelAfterLoad((struct levels_cbf60_s *)arg0);
                            if (arg0->unk2DC != 0) {
                                if (arg0->unk18C > 0) {
                                    fn_80098D48(arg0->unk2DC, lbl_803ED4E0, lbl_801DEC3C, &arg0->unk184, (u8 *)&arg0->unk188, arg0->unk1C0);
                                }
                                loc.sp128 = arg0->unk188;
                                SockSysGenerateData(arg0->unk2DC, &arg0->unk184, &loc.sp128);
                            }
                            InitObstaclesOnce((struct levels_cbf60_s *)arg0);
                            InitObstacles((struct levels_cbf60_s *)arg0);
                            if (arg0->unk19C == 0x15) {
                                Map_FixUpMiniKits((struct levels_cbf60_s *)arg0, &arg0->unk184, (u8 *)&arg0->unk188);
                            }
                            if (lbl_8040AFF0 == 0) {
                                ((s32 (*)())(LoadTerrainFile))(arg0);
                                if (lbl_8040AFF0 == 0) {
                                    ((s32 (*)())(LoadObjectFile))(arg0);
                                    if (lbl_8040AFF0 == 0) {
                                        LoadPARTFile((struct levels_cbf60_s *)arg0);
                                        if (lbl_8040AFF0 == 0) {
                                            arg0->unk57C = (arg0->unk1A8->flags & 0x5000) ? 1 : 0;
                                            if (arg0->unk57C == 0) {
                                                fn_801271A0((struct levels_cbf60_s *)arg0);
                                                LoadForceFile((struct levels_cbf60_s *)arg0);
                                                if (lbl_8040AFF0 != 0) {
                                                    goto block_126;
                                                }
                                            }
                                            arg0->unk2E4 = (arg0->unk1A8->flags & 0x5000) ? 1 : 0;
                                            if (arg0->unk2E4 == 0) {
                                                arg0->unk184 = (arg0->unk184 + 0x3F) & ~0x3F;
                                                sprintf(loc.sp108, lbl_801A4E84);
                                                if (lbl_804091F8 != 0) {
                                                    sprintf(loc.sp8, lbl_801A4E88, arg0->unk1A8->unk8, lbl_801A4E98);
                                                    temp_r3_2 = fn_8000A40C((s32 *)loc.sp8);
                                                    if (temp_r3_2 != 0) {
                                                        sprintf(loc.sp108, lbl_801A4E98);
                                                        fn_8000A500(temp_r3_2);
                                                    }
                                                }
                                                arg0->unk2E8 = fn_80086A04(&arg0->unk184, (u8 *)&arg0->unk188, 0x19000, arg0->unk1C0, arg0->unk1A8->unk8, arg0->unk1A8->unkC, (s32 *)loc.sp108);
                                                arg0->unk570 = AIPathCnxControlSysCreate(&arg0->unk184, (u8 *)&arg0->unk188, 0x20);
                                                GameAIScriptAddLevelSfx((struct levels_cbf60_s *)arg0, &lbl_8040AF30);
                                                GameAIScriptAddLevelSfx((struct levels_cbf60_s *)arg0, (s32 *)(arg0->unk2E8 + 0x18));
                                            }
                                            if (!(arg0->unk1A8->flags & 0x5000)) {
                                                arg0->unk574 = ObjectControlSysCreate(&arg0->unk184, (u8 *)&arg0->unk188, arg0->unk1C0, 0x10);
                                            }
                                            if (lbl_8040AFF0 == 0) {
                                                arg0->unk2E0 = APIObjectSysInit(0x1098, &arg0->unk184, (u8 *)&arg0->unk188);
                                                if (lbl_8040AFF0 == 0) {
                                                    if (arg0->unk578 == 0 && !(arg0->unk1A8->flags & 0x5000)) {
                                                        arg0->unk578 = CreateTurretSys(&arg0->unk184, (u8 *)&arg0->unk188, arg0->unk1C0);
                                                    }
                                                    if (lbl_8040AFF0 == 0) {
                                                        if (arg0->unk1A8->flags & 4) {
                                                            LoadLights((struct levels_cbf60_s *)arg0);
                                                            temp_r3_3 = rtlFindByUserId(arg0->unk760, lbl_80409418);
                                                            arg0->unk764 = temp_r3_3;
                                                            if (temp_r3_3 != -1) {
                                                                rtlGetDirection(arg0->unk760, temp_r3_3, &arg0->unk768);
                                                            } else {
                                                                arg0->unk768 = 0;
                                                            }
                                                        } else {
                                                            arg0->unk768 = 0;
                                                            arg0->unk764 = -1;
                                                        }
                                                        if (lbl_8040AFF0 == 0) {
                                                            if (arg0->unk57C == 0) {
                                                                InitForce((struct levels_cbf60_s *)arg0);
                                                                if (lbl_8040AFF0 != 0) {
                                                                    goto block_126;
                                                                }
                                                            }
                                                            if (arg0->unk18C > 0) {
                                                                ConfigureBlowUps((struct levels_cbf60_s *)arg0, lbl_803ED4E0);
                                                                ConfigureTubes((struct levels_cbf60_s *)arg0, lbl_803ED4E0);
                                                                ConfigureDoorTriggers((struct levels_cbf60_s *)arg0, lbl_803ED4E0);
                                                                ConfigureZipUps((struct levels_cbf60_s *)arg0, lbl_803ED4E0);
                                                            }
                                                            ConfigureRippleEffects((struct levels_cbf60_s *)arg0, lbl_803ED4E0);
                                                            ConfigureForceSfx((struct levels_cbf60_s *)arg0, lbl_803ED4E0);
                                                            ConfigureSfxRemove((struct levels_cbf60_s *)arg0, lbl_803ED4E0);
                                                            if (lbl_8040AFF0 == 0) {
                                                                if ((arg0->unk1AC != NULL && (arg0->unk1AC->flags & 1)) || (arg0->unk1A8->flags & 0x5000)) {
                                                                    arg0->unk710 = 1;
                                                                } else {
                                                                    arg0->unk710 = 0;
                                                                }
                                                                if (arg0->unk710 == 0) {
                                                                    ((s32 (*)())(fn_8013EF38))(arg0);
                                                                    if (lbl_8040AFF0 != 0) {
                                                                        goto block_126;
                                                                    }
                                                                }
                                                                if (lbl_80408EF8 != 0 && (arg0->unk1AC == NULL || !(arg0->unk1AC->flags & 8))) {
                                                                    if (lbl_80408EF4 == 0) {
                                                                        lbl_80408EF0 = 0;
                                                                    }
                                                                    if (lbl_80408EEC != 0) {
                                                                        fn_80039CA8(arg0->unk100, 1, 0xE10, lbl_80408EF8, 1);
                                                                    } else if (lbl_80408EF0 != 0) {
                                                                        fn_80039CA8(arg0->unk100, 2, 0xE10, lbl_80408EF8, 1);
                                                                    } else {
                                                                        fn_80039CA8(arg0->unk100, 0, 0xE10, lbl_80408EF8, 1);
                                                                    }
                                                                    if (lbl_8040AFF0 != 0) {
                                                                        goto block_126;
                                                                    }
                                                                } else {
                                                                    lbl_80408EF0 = 0;
                                                                    lbl_80408EEC = 0;
                                                                }
                                                                if (!(arg0->unk1A8->flags & 0x4000)) {
                                                                    GrabMem((struct levels_cbf60_s *)arg0);
                                                                    if (lbl_8040AFF0 != 0) {
                                                                        goto block_126;
                                                                    }
                                                                }
                                                                arg0->unk190 = 1;
                                                                return;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
block_126:
    DumpWorldInfo((struct levels_cbf60_s *)arg0);
    ResetWorldInfo((struct levelblob_s *)arg0, -1);
}
