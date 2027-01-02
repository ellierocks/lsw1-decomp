#include "game/levels.h"

#include "numath/VuMath.h"

#include "lsw/aiscript.h"
#include "lsw/gametypes.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/gameids.h"
#include "lsw/menutypes.h"
#include "lsw/menu.h"
#include "lsw/text.h"
#include "lsw/texts.h"

void ViewCamSetActive(s32, s32);

s32 DebugMenu_ToggleOption2(void);

void AICreatureResumeScript(void *);

void UpdateRumble(void *);

s32 fn_800AC304(s32);

struct levels_ac698_s;

void DestroyCharacterScenes(struct levels_ac698_s *);

/* Retail .rodata 0x801A00BC..0x801A0134 (stripped/unmatched pool). */
static const u32 unk_801A00BC[30] = {
    0x25732025, 0x69000000, 0x25640000, 0x3F400000, 0x3F000000, 0x3FC00000, 0x3F800000, 0x3DCCCCCD,
    0x3F8CCCCD, 0x5069636B, 0x7570436F, 0x696E4200, 0x4D656E75, 0x53656C65, 0x63740000, 0x4D656E75,
    0x4261636B, 0, 0, 0x3FC00000, 0x3F800000, 0x3A200000, 0x25733A20, 0x25692F25,
    0x69000000, 0x3F666666, 0x3F800000, 0x4D656E75, 0x4E6F456E, 0x74727900,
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

extern u8 lbl_802E0C78[];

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

extern s32 lbl_802DA1F8[];

extern s32 lbl_802DA204[];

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

extern void *lbl_802E0B8C[];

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

s32 UpdatePulses(s32 *);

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

extern s32 lbl_802DA1E8[];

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

extern s32 lbl_802DA264[];

extern s32 lbl_8040A658;

extern s32 lbl_8040A65C;

s32 PauseMenu_HandleEntry1(s32 *);

s32 NuSpecialGetDrawMtx(s32 *);

extern s32 lbl_801A1BE4[];

extern s32 lbl_801A1BEC[];

extern s32 lbl_802DA270[];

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

extern s32 lbl_802DA750[];

extern s32 lbl_802DA75C[];

extern s32 lbl_802DA768[];

extern s32 lbl_802DA774[];

extern s32 lbl_802DA780[];

extern s32 lbl_802DA78C[];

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

s32 memset(s32 *, ...);

extern s32 lbl_803EAAA0[];

extern s32 lbl_804091E0;

s32 memset(s32 *, ...);

extern s32 lbl_803E8690[];

extern s32 lbl_8040A64C;

s32 memset(s32 *, ...);

extern s32 lbl_802E0B9C[];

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

extern s32 lbl_803DED88[];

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

s32 InitMapAI();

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

extern s32 lbl_801DC074[];

extern s32 lbl_802DA210[];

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

extern s32 lbl_802E0B88[];

extern s32 lbl_80408F58;

s32 CloseDoorObstacle(s32, void *);

extern s32 lbl_802DA6D8[];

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

extern s32 lbl_802E0BBC[];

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

extern s32 lbl_802DA1F8[];

extern s32 lbl_802E0BBC[];

extern f32 lbl_801A4EE0[];

extern s32 lbl_801D6774[];

extern f32 lbl_801A4F10[];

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

extern struct levelstate_c6900_s lbl_802E0BE4;

extern f32 lbl_801A4EF0[];

extern s32 lbl_802E0B9C[];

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

extern u8 lbl_802DA6BD[];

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
    u8 pad0[4];
    u32 flags;
    u8 pad8[4];
    char *unkC;
    u8 pad10[0x34];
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

extern f32 lbl_802DA258[];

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

extern s32 lbl_802DA798[];

typedef struct { char pad[0x6304]; s16 a; s16 b; f32 c; } C2F20Tbl;

extern s32 lbl_801A2318[];

extern s32 lbl_801A2328[];

extern s32 lbl_801A2338[];

extern s32 lbl_801A2344[];

extern f32 lbl_801A2350[];

s32 SetAIMessage(s32, s32 *, s32, f32);

s32 fn_80107A6C(s32, s32);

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

extern struct kaminoc_s lbl_802DA3A0;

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

s32 Slave1Update();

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

extern f32 lbl_802E0B74[];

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

extern struct nuhspecial_s lbl_802E0BB0;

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

extern void *lbl_802E0BDC[];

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

void UpdateGameComplete(void);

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

void fn_800BA740(void);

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
void MenuDrawOptions(struct levels_menu4_s *arg0) {
    s32 dirty;
    u8 *flags;

    if (*(s32 *)((s8 *)lbl_80409410 + 0x198) == 0x7C) {
        arg0->f94 = lbl_801A0120[0];
        arg0->f9C = lbl_804090E8 - (arg0->fA8 * lbl_801A0120[0]);
    } else {
        arg0->f94 = lbl_801A0124[0];
    }
    NuStrCpy(lbl_803E04F0, (void *)lbl_803DED88[0xB64 / 4]);
    NuStrCat(lbl_803E04F0, str_On);
    NuStrCat(lbl_803E04F0, lbl_803E04B8[0] != 0 ? (s32 *)lbl_803DED88[0xB48 / 4] : (s32 *)lbl_803DED88[0xB4C / 4]);
    flags = &lbl_80408A57;
    lbl_80408A98 = arg0->f94;
    DrawMenuEntryEx(arg0, (s32)lbl_803E04F0, *flags);

    sprintf(lbl_803E04F0, str_Off, (void *)lbl_803DED88[0xD40 / 4], lbl_803E04B8[4], 10);
    lbl_80408A98 = arg0->f94;
    DrawMenuEntryEx(arg0, (s32)lbl_803E04F0, *flags);

    NuStrCpy(lbl_803E04F0, (void *)lbl_803DED88[0xB78 / 4]);
    NuStrCat(lbl_803E04F0, str_On);
    NuStrCat(lbl_803E04F0, lbl_803E04B8[5] != 0 ? (s32 *)lbl_803DED88[0xB48 / 4] : (s32 *)lbl_803DED88[0xB4C / 4]);
    lbl_80408A98 = arg0->f94;
    DrawMenuEntryEx(arg0, (s32)lbl_803E04F0, lbl_80408A57);

    if (*(s32 *)((s8 *)lbl_80409410 + 0x19C) == 0xD) {
        NuStrCpy(lbl_803E04F0, (void *)lbl_803DED88[0xD8 / 4]);
        NuStrCat(lbl_803E04F0, str_On);
        NuStrCat(lbl_803E04F0, lbl_803E04C0[0] != 0 ? (s32 *)lbl_803DED88[0xB34 / 4] : (s32 *)lbl_803DED88[0xB44 / 4]);
        lbl_80408A98 = arg0->f94;
        DrawMenuEntryEx(arg0, (s32)lbl_803E04F0, lbl_80408A57);
    }
    dirty = memcmp(lbl_803E04B8, lbl_803E029C, 0xC) != 0;
    if (arg0->hA == arg0->f90 || !dirty || lbl_8040AF10 == 0) {
        if (dirty) {
            NuStrCpy(lbl_803E04F0, (void *)lbl_803DF8DC[0]);
        } else {
            NuStrCpy(lbl_803E04F0, (void *)lbl_803DF8E4[0]);
        }
    } else {
        *(s8 *)lbl_803E04F0 = 0;
    }
    lbl_80408A98 = arg0->f94;
    DrawMenuEntryEx(arg0, (s32)lbl_803E04F0, lbl_80408A57);
}

#define Menu_CloseCurrent ((void (*)(void))Menu_CloseCurrent)

#define fn_8006DCD4 ((s32(*)(void *, s32))fn_8006DCD4)

void MenuUpdateExtras(void *arg0)
{
    MenuToggle *e;
    s32 sel;
    s32 cur;
    s32 i;

    if (*(s32 *)((s8 *)arg0 + 0x68) != 0) {
        sel = *(s32 *)((s8 *)arg0 + 0x34);
        if ((lbl_803E0498[0] >> sel) & 1) {
            e = (MenuToggle *)lbl_801D5994;
            e[sel].on = e[sel].on == 0;
            fn_8006DCD4(str_Confirm, 0);
            cur = *(s32 *)((s8 *)arg0 + 0x34);
            if (e[cur].on != 0 && cur > 6 && cur <= 9) {
                for (i = 7; i < 10; i++) {
                    if (i != *(s32 *)((s8 *)arg0 + 0x34)) {
                        e[i].on = 0;
                    }
                }
            }
        } else {
            fn_8006DCD4(str_Enabled, 0);
        }
    } else if (*(s32 *)((s8 *)arg0 + 0x6C) != 0) {
        Menu_CloseCurrent();
        *(s32 *)((s8 *)arg0 + 0x50) = PauseMenu_HandleEntry1(str_Cancel);
    }
}

#undef Menu_CloseCurrent

#undef fn_8006DCD4

extern int MenuA asm("lbl_80408A54");
extern char *TTab[TTAB_SIZE] asm("lbl_803DED88");
extern void DrawMenuEntryEx_(MENU *menu, char *text, unsigned char alpha) asm("DrawMenuEntryEx");
extern char tbuf[] asm("lbl_803E04F0");
extern float dme_sy asm("lbl_80408A98");
extern CHEAT_s Cheat[10] asm("lbl_801D5994");
extern int NuStrCpy_(char *out, char *in) asm("NuStrCpy");
extern GAMESAVE Game asm("lbl_803E0298");
extern float DEBUGMENUSCALE asm("lbl_804090E4");

void MenuDrawExtras(MENU *menu) {
    char text[64];
    float scale;
    int i;

    menu->entry_scale = DEBUGMENUSCALE;
    menu->draw_y = -(menu->top * DEBUGMENUSCALE);
    for (i = 0; i < 10; i++) {
        if (HAS_EXTRA(i)) {
            scale = 1.0f;
            NuStrCpy_(text, Cheat[i].on ? TTab[TXT_ON] : TTab[TXT_OFF]);
        } else {
            scale = 0.5f;
            NuStrCpy_(text, TTab[TXT_LOCKED]);
        }
        sprintf(tbuf, "%s: %s", TTab[Cheat[i].name_id], text);
        dme_sy = menu->entry_scale;
        DrawMenuEntryEx_(menu, tbuf, (int)(MenuA * scale));
    }
#ifdef EXTRAS_LEAD_BACK
    DrawMenuEntryEx_(menu, TTab[TXT_BACK], MenuA);
#endif
}

/* Retail .rodata 0x801A0150..0x801A015C (stripped/unmatched pool). */
static const u32 unk_801A0150[3] = { 0x53746174, 0x75734177, 0x61726400 };

void Menu_Unknown1_HandleSelection(struct levels_menu1_state *menu)
{
    struct levels_menu1_input *input;
    f32 next_timer;
    f32 fade_in;
    f32 fade_out;
    f32 progress;
    f32 zero;
    f32 volume;
    s32 selection;
    s32 index;

    if (lbl_80408A30 != 0) {
        lbl_80408A30 = 0;
        lbl_804093B0 = 0x7B;
        lbl_80409014 = 2;
        fn_800AC384();
        {
            s8 *settings = (s8 *)lbl_803E0298;
            lbl_8040AFC8 = settings[0xA];
            lbl_8040AFCC = settings[0xB];
        }
        GameSetSoundVolume((u8 *)lbl_803E0298 + 4);
        if (lbl_80409410->unk198 == 0x7C && ((u8 *)lbl_803E0298)[9] == 0) {
            SetMusicVolume(0.0f);
        } else {
            GameSetMusicVolume(lbl_803E029C);
        }
        UpdateGameComplete();
        lbl_8040B0BC = 0.0f;
        return;
    }
    if (lbl_80409410->unk198 == 0x7C && lbl_803E02A1[0] == 0) {
        SetMusicVolume(0.0f);
        volume = 0.0f;
    } else {
        volume = GameSetMusicVolume(lbl_803E029C);
    }
    if (lbl_8040B0C0 != 0) {
        if (lbl_8040B0C0 == 1) {
            if (lbl_8040A648 > 0.0f) {
                lbl_8040A648 -= lbl_80408E9C;
                return;
            }
            fade_in = lbl_8040B0BC + (2.0f * lbl_80408E9C);
            lbl_8040B0BC = fade_in;
            if (fade_in > 1.0f) {
                lbl_8040B0BC = 1.0f;
                lbl_8040B0C0 = 0;
            }
        } else {
            zero = 0.0f;
            if (lbl_8040A648 > zero) {
                SetMusicVolume(zero);
                next_timer = lbl_8040A648 - lbl_80408E9C;
                lbl_8040A648 = next_timer;
                if (next_timer <= zero) {
                    s32 mode;
                    if (lbl_804086E8 == 0) {
                        SoundKillAll();
                    }
                    ((void (*)(s32, void **, void **))fn_8010CA18)(0, (void **)&lbl_80408F7C, (void **)&lbl_80408F80);
                    ResetTimer(NuRndrHackWaterLevel, zero);
                    mode = lbl_804086E8;
                    menu->transition = zero;
                    lbl_8040B0BC = zero;
                    lbl_8040B0C0 = 1;
                    lbl_8040A648 = 0.5f;
                    if (mode == 0 && lbl_804086EC == 0) {
                        fn_8006D1BC(*(s16 *)((s8 *)lbl_80409410->unk1A8 + 0x3C), 1);
                    }
                }
            } else if (lbl_8040B0C0 == 2) {
                fade_out = lbl_8040B0BC - (2.0f * lbl_80408E9C);
                lbl_8040B0BC = fade_out;
                if (fade_out <= zero) {
                    lbl_8040B0BC = zero;
                    lbl_8040A648 = 0.1f;
                }
                SetMusicVolume(volume * lbl_8040B0BC);
            }
        }
    } else {
        progress = menu->transition;
        if (progress >= lbl_804090EC) {
            lbl_8040B0C0 = 2;
            return;
        }
        if (!(NuRndrHackWaterLevel[0] < 3.0f)) {
            input = (struct levels_menu1_input *)lbl_803D9A58;
            index = 0;
            do {
                if (input->enabled == 0 || !(input->state[0x6C / sizeof(u32)] & 0x20000000)) {
                    lbl_8040B02C[index] = 0;
                } else if ((input->bits4 & 0x45FF) || (input->bitsC & 0xF)) {
                    lbl_8040B02C[index] = 1;
                }
                index += 1;
                input++;
            } while (index <= 1);
            if (menu->active != 0) {
                s32 status = PauseMenu_HandleEntry1(str_Confirm);
                selection = menu->selection;
                menu->status = status;
                switch (selection) {
                case 0:
                    NewGame();
                    lbl_804093B0 = 0x7B;
                    lbl_80409014 = 2;
                    lbl_80408C48 = selection;
                    lbl_80408234 = -1;
                    ((void (*)(const char *, void *))fn_8006DCD4)((const char *)str_Select, NULL);
                    lbl_80409118 = 1;
                    lbl_8040911C = 0.0f;
                    fn_80044D20();
                    fn_80044D20();
                    fn_80044D20();
                    fn_80044D20();
                    fn_80044D20();
                    fn_80044D20();
                    fn_80044D20();
                    fn_80044D20();
                    fn_80044D20();
                    fn_80044D20();
                    fn_80044D20();
                    fn_80044D20();
                    return;
                case 1:
                    Menu_Open(0x3F4, -1, -1);
                    return;
                case 2:
                    Menu_Open(4, -1, -1);
                    break;
                }
            }
        }
    }
}

void MenuDrawNewGame(void *arg0)
{
  f32 var_f1;
  s32 temp_r30;
  s8 *tbl;
  temp_r30 = (s32) (((f32) ((f64) lbl_80408A54)) * lbl_8040B0BC);
  if (((s32) lbl_80408A30) == 0)
  {
    if (NuRndrHackWaterLevel[0] < lbl_801A0178[0])
    {
      var_f1 = lbl_801A017C[0];
    }
    else
      if (NuRndrHackWaterLevel[0] < lbl_801A0180[0])
    {
      var_f1 = NuSinApprox((s32) (2.0f * ((NuRndrHackWaterLevel[0] - lbl_801A0178[0]) * lbl_801A0184[0])));
    }
    else
    {
      var_f1 = str_MenuSelect[0];
    }
    tbl = (s8 *) lbl_803DED88;
    *((f32 *) (((s8 *) arg0) + 0x9C)) = (f32) (lbl_804090E8 - (*((f32 *) (((s8 *) arg0) + 0xA8))));
    temp_r30 = (s32) (((f32) ((f64) temp_r30)) * var_f1);
    DrawMenuEntryEx(arg0, *((s32 *) (tbl + 0xAF4)), (u8) temp_r30);
    DrawMenuEntryEx(arg0, *((s32 *) (tbl + 0xBD4)), (u8) temp_r30);
    DrawMenuEntryEx(arg0, *((s32 *) (tbl + 0xB20)), (u8) temp_r30);
  }
}

/* Retail .rodata 0x801A0178..0x801A0308 (stripped/unmatched pool). */
static const u32 unk_801A0178[100] = {
    0x40200000, 0, 0x40400000, 0x46800000, 0x3F800000, 0x3F800000, 0, 0x476F2054,
    0x6F205363, 0x656E6500, 0x476F2054, 0x6F204C65, 0x76656C00, 0x476F2054, 0x6F20446F, 0x6F720000,
    0x52657374, 0x61727400, 0x4F70656E, 0x20416C6C, 0x20446F6F, 0x72730000, 0x25732573, 0,
    0x47616D65, 0x204D6F64, 0x653A2000, 0x46726565, 0x506C6179, 0, 0x53746F72, 0x79000000,
    0x50616E65, 0x6C3A2000, 0x4F464600, 0x4F4E0000, 0x4C696674, 0x20506C61, 0x7965723A, 0x20000000,
    0x46505320, 0x44697370, 0x6C61793A, 0x20000000, 0x44696666, 0x6963756C, 0x74790000, 0x4C657665,
    0x6C205374, 0x7265616D, 0x696E673A, 0x20000000, 0x53747265, 0x616D696E, 0x67206469, 0x73706C61,
    0x793A2000, 0x4F70656E, 0x20416C6C, 0x204C6576, 0x656C7300, 0x436F6C6C, 0x65637420, 0x416C6C20,
    0x4D696E69, 0x2D4B6974, 0x73000000, 0x436F6C6C, 0x65637420, 0x416C6C20, 0x53757065, 0x722D4B69,
    0x74205069, 0x65636573, 0, 0x436F6C6C, 0x65637420, 0x53746F72, 0x79204368, 0x61726163,
    0x74657273, 0, 0x436F6C6C, 0x65637420, 0x416C6C20, 0x43686172, 0x61637465, 0x72730000,
    0x556E6C6F, 0x636B2041, 0x6C6C2043, 0x68656174, 0x73000000, 0x42757920, 0x416C6C20, 0x53686F70,
    0x20436861, 0x72616374, 0x65727300, 0,
};

void MenuUpdatePauseExit(void *menu)
{
    s32 index;
    s32 scene;
    s32 pending;
    s32 players;
    s32 bothPlayers;
    s32 player;

    if (*(s32 *)((u8 *) menu + 0x68) != 0) {
        if (*(s32 *)((u8 *) menu + 0x34) == 0) {
            bothPlayers = 0;
            if (gPlayer1Pointer[0] != 0 &&
                (*(u32 *)(gPlayer1Pointer[0] + 0x20C) & 0x01000000) &&
                gPlayer1Pointer[1] != 0 &&
                (*(u32 *)(gPlayer1Pointer[1] + 0x20C) & 0x01000000)) {
                bothPlayers = 1;
            }
            if (bothPlayers != 0) {
                index = lbl_80408F98 * sizeof(s32);
                players = (s32) gPlayer1Pointer;
                player = *(s32 *)(players + index);
                *(u32 *)(player + 0x20C) &= ~0x01000000u;
                AICreatureResumeScript((void *) *(s32 *)(players + index));
                if (lbl_8040AFA8 != 2) {
                    BlendGameCamera((struct levels_fade_s *) MenuHeader, lbl_801A018C[0], lbl_801A0190[0]);
                }
                ResumeGame();
            } else {
                if (lbl_80408FE0 != 0) {
                    if (lbl_8040AFF8 == 0) {
                        lbl_8040AFF0 = 1;
                        lbl_8040AFF8 = 1;
                    }
                    SceneSelect_HandleEntry();
                    pending = 1;
                    scene = 0x7C;
                    lbl_804093B0 = scene;
                    lbl_804090E0 = pending;
                } else if (lbl_804093C8 == 0x15) {
                    if (lbl_8040AFF8 == 0) {
                        lbl_8040AFF0 = 1;
                        lbl_8040AFF8 = 1;
                    }
                    SceneSelect_HandleEntry();
                    pending = 1;
                    scene = 0x7C;
                    lbl_804093B0 = scene;
                    lbl_804090E0 = pending;
                } else {
                    if (lbl_8040AFF8 == 0) {
                        lbl_8040AFF0 = 1;
                        lbl_8040AFF8 = 1;
                    }
                    SceneSelect_HandleEntry();
                    pending = 1;
                    scene = 0x7B;
                    lbl_804093B0 = scene;
                    lbl_804090E0 = pending;
                }
            }
            *(s32 *)((u8 *) menu + 0x50) = PauseMenu_HandleEntry1(str_Confirm);
        } else {
            goto cancel;
        }
        return;
    }
    if (*(s32 *)((u8 *) menu + 0x6C) != 0) {
cancel:
        Menu_CloseCurrent();
        *(s32 *)((u8 *) menu + 0x50) = PauseMenu_HandleEntry1(str_Cancel);
    }
}

void MenuUpdateLEGOOptions(struct DebugMenuSelection *menu)
{
    register s32 selection __asm__("r9");
    s32 target;
    s32 option;

    if (menu->activate != 0) {
        s32 first = menu->entry;
        selection = first;
        __asm__("" : "+r"(selection));
        if (first == 0) {
            target = 9;
            option = -1;
            goto openMenu;
        } else if (selection == 1) {
            s32 current = lbl_804093AC;
            s32 *entry;
            option = 0;
            entry = &lbl_804090F4;
            while (*entry++ != current) {
                if (++option > 1) {
                    option = -1;
                    break;
                }
            }
            target = 8;
            goto openMenu;
        } else if (selection == 2) {
            if (lbl_80409410->unk244 > 0) {
                target = 10;
                option = -1;
                goto openMenu;
            }
        } else if (selection == 3) {
            __asm__("" : "+r"(selection));
            target = 3;
            option = 1;
        openMenu:
            Menu_Open(target, option, -1);
        } else if (selection == 4) {
            register struct lbl_80409410_s *level __asm__("r3") = lbl_80409410;
            __asm__("" : "+r"(level));
            if (level->unk198 == 0x7B) {
                OpenAllLevels();
                /* Keep this call site separate from entry 12. */
                __asm__ volatile("" : : : "memory");
            } else {
                OpenAllDoors();
                DebugMenu_HandleEntry3(lbl_80409410);
            }
            goto resetMenu;
        } else if (selection == 5) {
            s32 enabled = lbl_804091FC == 0;
            lbl_8040AFF8 = 1;
            lbl_804091FC = enabled;
            lbl_804091F8 = enabled;
        } else if (selection == 6) {
            gDebugPanelEnabled = 1 - gDebugPanelEnabled;
        } else if (selection == 7) {
            gDebugLiftPlayerEnabled = 1 - gDebugLiftPlayerEnabled;
        } else if (selection == 8) {
            gDebugFpsDisplayEnabled = 1 - gDebugFpsDisplayEnabled;
        } else if (selection == 9) {
            Menu_Open(11, (u8)*gDifficulty - 1, -1);
        } else if (selection == 10) {
            gDebugLevelStreamingEnabled = !gDebugLevelStreamingEnabled;
        } else if (selection == 11) {
            gDebugStreamingDisplayEnabled = !gDebugStreamingDisplayEnabled;
        } else if (selection == 12) {
            OpenAllLevels();
            goto resetMenu;
        } else if (selection == 13) {
            CollectAllMiniKits();
            goto resetMenu;
        } else if (selection == 14) {
            CollectAllSuperKitPieces();
            goto resetMenu;
        } else if (selection == 15) {
            option = lbl_8040B054;
            target = 0;
            goto pauseEntry;
        } else if (selection == 16) {
            option = lbl_8040B050;
            target = 0;
            goto pauseEntry;
        } else if (selection == 17) {
            *lbl_803E0498 = -1U;
            goto resetMenu;
        } else if (selection == 18) {
            switch (DebugMenu_ToggleOption2()) {
            case 0:
                ViewCamSetActive(1, (s32)lbl_803D9A58);
                break;
            case 1:
                ViewCamSetActive(2, (s32)lbl_803D9AB4);
                break;
            case 2:
                ViewCamSetActive(0, 0);
                break;
            }
        } else if (selection == 19) {
            target = lbl_8040B054;
            option = lbl_8040B050;
            option -= target;
        pauseEntry:
            PauseMenu_HandleEntry2(target, option);
        resetMenu:
            Menu_Open(-1, -1, -1);
            ResumeGame();
        }
    } else if (menu->close != 0) {
        Menu_CloseCurrent();
    }
}

void MenuDrawLEGOOptions(void *menu)
{
    s32 *modeLabel;
    s32 *panelLabel;
    s32 *liftLabel;
    s32 *fpsLabel;
    s32 *levelStreamingLabel;
    s32 *streamingLabel;
    s32 *optionLabel;
    s32 option;
    f32 menuScale;
    s32 finalFlags;
    s32 finalText;
    u8 *flagsFps;
    u8 *flagsStreaming;
    u8 *itemFlags = &lbl_80408A57;

    *(f32 *)((u8 *)menu + 0x9C) =
        (f32)-(s32)*(s16 *)((u8 *)menu + 0xA) * lbl_80408A84 * *(f32 *)((u8 *)menu + 0x94);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_GoToScene, *itemFlags);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_GoToLevel, *itemFlags);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_GoToDoor, *itemFlags);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_Restart, *itemFlags);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_OpenAllDoors, *itemFlags);

    if (lbl_804091FC != 0) {
        modeLabel = str_DebugMenu_FreePlay;
    } else {
        modeLabel = str_DebugMenu_Story;
    }
    sprintf(lbl_803E04F0, str_Mode, str_DebugMenu_GameMode, modeLabel);
    DrawMenuEntryEx(menu, (s32) lbl_803E04F0, lbl_80408A57);

    if (gDebugPanelEnabled != 0) {
        panelLabel = str_Player;
    } else {
        panelLabel = str_FPS;
    }
    sprintf(lbl_803E04F0, str_Mode, str_DebugMenu_Panel, panelLabel);
    DrawMenuEntryEx(menu, (s32) lbl_803E04F0, lbl_80408A57);

    /* The single-iteration blocks reproduce ProDG's address and branch placement. */
    do {
        if (gDebugLiftPlayerEnabled != 0) {
            liftLabel = str_FPS;
        } else {
            liftLabel = str_Player;
        }
        sprintf(lbl_803E04F0, str_Mode, str_DebugMenu_LiftPlayer, liftLabel);
        DrawMenuEntryEx(menu, (s32) lbl_803E04F0, lbl_80408A57);
    } while (0);

    if (gDebugFpsDisplayEnabled != 0) {
        fpsLabel = str_FPS;
    } else {
        fpsLabel = str_Player;
    }
    sprintf(lbl_803E04F0, str_Mode, str_DebugMenu_FpsDisplay, fpsLabel);
    flagsFps = &lbl_80408A57;
    DrawMenuEntryEx(menu, (s32) lbl_803E04F0, *flagsFps);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_Difficulty, *flagsFps);

    do {
        if (gDebugLevelStreamingEnabled != 0) {
            levelStreamingLabel = str_FPS;
        } else {
            levelStreamingLabel = str_Player;
        }
        sprintf(lbl_803E04F0, str_Mode, str_DebugMenu_LevelStreaming, levelStreamingLabel);
        DrawMenuEntryEx(menu, (s32) lbl_803E04F0, lbl_80408A57);
    } while (0);

    if (gDebugStreamingDisplayEnabled != 0) {
        streamingLabel = str_FPS;
    } else {
        streamingLabel = str_Player;
    }
    sprintf(lbl_803E04F0, str_Mode, str_DebugMenu_StreamingDisplay, streamingLabel);
    flagsStreaming = &lbl_80408A57;
    DrawMenuEntryEx(menu, (s32) lbl_803E04F0, *flagsStreaming);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_OpenAllLevels, *flagsStreaming);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_CollectAllMinikits, *flagsStreaming);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_CollectAllSuperkitPieces, *flagsStreaming);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_CollectStoryCharacters, *flagsStreaming);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_CollectAllCharacters, *flagsStreaming);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_UnlockAllCheats, *flagsStreaming);

    itemFlags = (u8 *)lbl_803DED88;
    NuStrCpy(lbl_803E04F0, *(s32 *)(itemFlags + 0xCE4));
    NuStrCat(lbl_803E04F0, str_On);
    option = DebugMenu_ToggleOption2();
    do {
        switch (option) {
        case 0:
            optionLabel = *(s32 **)(itemFlags + 0xB4C);
            NuStrCat(lbl_803E04F0, optionLabel);
            break;
        case 1:
            optionLabel = *(s32 **)(itemFlags + 0xCE8);
            NuStrCat(lbl_803E04F0, optionLabel);
            break;
        case 2:
            do {
                NuStrCat(lbl_803E04F0, *(s32 **)(itemFlags + 0xCEC));
            } while (0);
            break;
        }
    } while (0);

    itemFlags = &lbl_80408A57;
    finalText = (s32)lbl_803E04F0;
    menuScale = *(const volatile f32 *)((u8 *)menu + 0x94);
    finalFlags = *(const volatile u8 *)itemFlags;
    lbl_80408A94 = menuScale;
    DrawMenuEntryEx(menu, finalText, finalFlags);
    DrawMenuEntryEx(menu, (s32) str_DebugMenu_BuyAllShopCharacters, *itemFlags);
}

void MenuUpdateGotoArea(void *menu)
{
    u8 *state = (u8 *) menu;
    u8 *table = (u8 *) lbl_801DC074;
    u8 *entry;
    u8 *selectedEntry;
    u8 count;
    u16 origin;
    u32 adjusted;
    u32 base;
    s32 row;
    s32 column;
    s32 offset;
    s32 selectedOffset;
    s32 selectedRow;
    s32 selectedColumn;
    s16 value;

    row = *(s16 *)(state + 8) - *(s16 *)(state + 0xC);
    offset = row * 0x68;
    if (*(s32 *)(table + offset) != 0) {
        origin = *(u16 *)(state + 0xE);
        entry = offset + (u8 *) lbl_801DC074;
        count = entry[0x3A];
        column = *(s16 *)(state + 0xA) - (s16) origin;
        if (column >= count) {
            /* Preserve the wide adjustment before the halfword store. */
            adjusted = ((u32) count & 0xFFFFu) | 0x10000u;
            adjusted--;
            *(s16 *)(state + 0xA) = (s16) (origin + adjusted);
        }
    } else {
        column = 0;
    }
    *(s32 *)(state + 0x34) = row;
    *(s32 *)(state + 0x38) = column;

    if (*(s32 *)(state + 0x68) != 0) {
        selectedRow = *(s16 *)(state + 8) - *(s16 *)(state + 0xC);
        base = (u32) lbl_801DC074;
        selectedOffset = selectedRow * 0x68;
        *(s32 *)(state + 0x34) = selectedRow;
        if (*(s32 *)(base + selectedOffset) != 0) {
            selectedEntry = (u8 *)(selectedOffset + base);
            if (selectedEntry[0x3A] != 0) {
                selectedColumn = *(s16 *)(state + 0xA) - (s16) *(u16 *)(state + 0xE);
                *(s32 *)(state + 0x38) = selectedColumn;
                if (selectedColumn < selectedEntry[0x3A]) {
                    value = *(s16 *)(selectedColumn * 2 + *(s32 *)(base + selectedOffset));
                    if (lbl_8040AFF8 == 0) {
                        lbl_8040AFF0 = 1;
                        lbl_8040AFF8 = 1;
                    }
                    SceneSelect_HandleEntry();
                    lbl_804093B0 = value;
                    lbl_804090E0 = 1;
                }
            }
        }
    } else if (*(s32 *)(state + 0x6C) != 0) {
        Menu_CloseCurrent();
    }
}

extern void Text3D_(unsigned char *text, float x, float y, float z, float scale_x, float scale_y, float scale_z,
    int align, unsigned char red, unsigned char green, unsigned char blue) asm("Text3D");
extern LEVELDATA LData[LEVEL_COUNT] asm("lbl_801D68E0");
extern unsigned char MENUNORMALB asm("lbl_80408A8A");
extern unsigned char MENUNORMALG asm("lbl_80408A89");
extern unsigned char MENUNORMALR asm("lbl_80408A88");
extern unsigned char MENUFLASH1B asm("lbl_80408A90");
extern unsigned char MENUFLASH1G asm("lbl_80408A8F");
extern unsigned char MENUFLASH1R asm("lbl_80408A8E");
extern unsigned char MENUFLASH0B asm("lbl_80408A8D");
extern unsigned char MENUFLASH0G asm("lbl_80408A8C");
extern unsigned char MENUFLASH0R asm("lbl_80408A8B");
extern int menu_flash asm("lbl_8040AF10");
extern AREADATA AData[22] asm("lbl_801DC074");
extern int MaxAreaLevels asm("lbl_8040B0C4");
extern float MENUDY asm("lbl_80408A84");

void MenuDrawGotoArea(MENU *menu) {
    char text[64];
    char part[4];
    AREADATA *area;
    int index;
    int row;
    int number;
    int episode;
    int i;
    int red;
    int green;
    int blue;
    float size;
    int id;
    char *name;

    menu->entry_scale = DEBUGMENUSCALE;
    size = menu->entry_scale * 0.5f;
    menu->indent = 0.85f;
    menu->draw_x = -menu->x * menu->indent;
    menu->top = MENUDY * DEBUGMENUSCALE;
    for (row = menu->min_x; row <= menu->max_x; row++) {
        index = row - menu->min_x;
        area = &AData[index];
        menu->draw_y = -((MaxAreaLevels + 1) * menu->top) * 0.5f;
        episode = AData[index].episode;
        number = area->part;
        if (!episode) {
            NuStrCpy_(part, "I");
        } else if (episode == 1) {
            NuStrCpy_(part, "II");
        } else if (episode == 2) {
            NuStrCpy_(part, "III");
        } else {
            NuStrCpy_(part, "?");
        }
        if (number >= 0) {
            number++;
        }
        id = area->name_id;
        if (id != -1 && TTab[id]) {
            NuStrCpy_(text, TTab[id]);
        } else {
            NuStrCpy_(text, "?");
        }
        sprintf(tbuf, "%s: %i: %s", part, number, text);
        Text3D_(tbuf, menu->draw_x, menu->draw_y, 1.0f, size, size, size, 0, 255, 255, 0);
        menu->draw_y += menu->top;
        menu->draw_y += menu->top;
        if (area->levels) {
            for (i = 0; area->levels[i] != -1; i++) {
                if (menu->x - menu->min_x == row && menu->y - menu->min_y == i) {
                    if (menu_flash) {
                        red = MENUFLASH0R;
                        green = MENUFLASH0G;
                        blue = MENUFLASH0B;
                    } else {
                        red = MENUFLASH1R;
                        green = MENUFLASH1G;
                        blue = MENUFLASH1B;
                    }
                } else {
                    red = MENUNORMALR;
                    green = MENUNORMALG;
                    blue = MENUNORMALB;
                }
                id = LData[area->levels[i]].name_id;
                if (id != -1 && TTab[id] && id != TXT_UNKNOWN) {
                    name = TTab[id];
                    NuStrCpy_(tbuf, name);
                } else {
                    name = LData[area->levels[i]].file;
                    NuStrCpy_(tbuf, name);
                }
                Text3D_(tbuf, menu->draw_x, menu->draw_y, 1.0f, size, size, size, 0, red, green, blue);
                menu->draw_y += menu->top;
            }
        }
        menu->draw_x += menu->indent;
    }
}

/* Retail .rodata 0x801A0344..0x801A036C (stripped/unmatched pool). */
static const u32 unk_801A0344[10] = {
    0x4D656E75, 0x4D6F7665, 0, 0xBDCCCCCD, 0x4C45474F, 0x204F7074, 0x696F6E73, 0,
    0x3F000000, 0x3FC00000,
};

void fn_800B203C(s32 *input)
{
    s32 *pad;
    s16 frameId;
    s32 newSelection38;
    s32 menuId;
    s32 opened;
    s32 newSelection34;
    s32 input04;
    s32 input08;
    s32 input0C;
    s32 input10;
    s32 combine;
    s32 second;
    s32 first;
    MenuFrame *frame;

    pad = input;
    menuId = GetMenuID();
    if (lbl_80408EA8 == 0) {
        fn_8007AC0C();
    }

    frame = &((MenuFrame *)gMenuStack)[gMenuDepth];
    frameId = frame->id;
    if ((gPlayer1Pointer[0] == 0 ||
         !(*(u32 *)(gPlayer1Pointer[0] + 0x20C) & 0x01000000) ||
         NoPad(0, 1) == 0 || fn_80078FA4() != 0) &&
        (gPlayerPointers[0] == NULL ||
         !(*(u32 *)((u8 *)gPlayerPointers[0] + 0x20C) & 0x01000000) ||
         NoPad(1, 1) == 0 || fn_80078FA4() != 0)) {
        combine = 0;
        if (lbl_8040912C != 0 && lbl_80408F98 != -1) {
            pad = (s32 *)((u8 *)lbl_803D9A58 + lbl_80408F98 * 0x5C);
        } else if (lbl_80409410 == NULL ||
                   (menuId != -1 &&
                    (lbl_80409410->unk198 == 0x7C ||
                     (menuId != 0x1B && (lbl_80409410->unk1A8->flags & 0x4000) &&
                      lbl_801DCF5C[0].flags[0] != 0 && lbl_801DCF5C[0].flags[1] != 0))) ||
                   (menuId == 0x1A && lbl_8040B02C[0] != 0 && lbl_8040B02C[1] != 0) ||
                   (lbl_80408FE0 != 0 && lbl_80409410->unk198 == 0x7E) ||
                   (gPlayer1Pointer[0] != 0 &&
                    (*(u32 *)(gPlayer1Pointer[0] + 0x20C) & 0x01000000) &&
                    gPlayer1Pointer[1] != 0 &&
                    (*(u32 *)(gPlayer1Pointer[1] + 0x20C) & 0x01000000))) {
            combine = 1;
        } else if (pad == lbl_803D9A58) {
            if (lbl_80409410->unk1A8->flags & 0x4000) {
                const volatile struct MenuPlayerFlags *flags = lbl_801DCF5C;
                first = flags->flags[0];
                second = flags->flags[1];
            } else if (lbl_80409410->unk198 == 0x7D) {
                const volatile u8 *flags = lbl_8040B02C;
                first = flags[0];
                second = flags[1];
            } else if (gPlayer1Pointer[0] != 0 && gPlayer1Pointer[1] != 0) {
                first = (*(const volatile u32 *)(gPlayer1Pointer[0] + 0x20C) >> 24) & 1;
                second = (*(const volatile u32 *)(gPlayer1Pointer[1] + 0x20C) >> 24) & 1;
            } else {
                second = 0;
                first = 0;
            }

            if (first == 0 && second != 0) {
                pad = lbl_803D9AB4;
            }
        }

        if (lbl_80409410 == NULL ||
            (!(lbl_80408F00 > str_ExitDemo[0]) && lbl_80408EA8 == 0 &&
             lbl_8040913C == -1 && lbl_804093B0 == -1)) {
            if (combine != 0) {
                input04 = lbl_803D9A58[1] | lbl_803D9A58[24];
                input08 = lbl_803D9A58[2] | lbl_803D9A58[25];
                input0C = lbl_803D9A58[3] | lbl_803D9A58[26];
                input10 = lbl_803D9A58[4] | lbl_803D9A58[27];
            } else {
                input04 = pad[1];
                input08 = pad[2];
                input0C = pad[3];
                input10 = pad[4];
            }

            second = *(s32 *)((u8 *)frame + 0x34);
            first = *(s32 *)((u8 *)frame + 0x38);
            opened = Menu_OpenFromRegistry(lbl_80408E9C, input04, input08, input0C, input10,
                                           0x20, 0x10, 0x4000, 0x8000);
            if (*(s32 *)((u8 *)frame + 0x50) == -1) {
                newSelection34 = *(s32 *)((u8 *)frame + 0x34);
                if (newSelection34 != -1) {
                    newSelection38 = *(s32 *)((u8 *)frame + 0x38);
                    if (newSelection38 != -1 && second != -1 && first != -1 &&
                        (newSelection34 != second || newSelection38 != first) &&
                        GetMenuID() == menuId) {
                        fn_8006DCD4(str_menuBack, 0);
                    }
                }
            }
            if (opened == 1 && lbl_8040912C != 0) {
                ResumeGame();
            }
        }

        if (frameId != -1 && lbl_804093B0 != -1) {
            lbl_804093CC = 1;
        }
    }
}

void MenuUpdatePauseMain(void *menu)
{
    s32 destination;
    s32 option;
    s32 selection;
    s32 idx;
    s32 remaining;
    s32 bothPlayers;
    s32 nextIndex;
    s32 *players;
    s32 mode;
    s32 confirm;
    s32 player;

    if (*(s32 *)((u8 *) menu + 0x68) != 0) {
        confirm = PauseMenu_HandleEntry1(str_Confirm);
        selection = *(s32 *)((u8 *) menu + 0x34);
        *(s32 *)((u8 *) menu + 0x50) = confirm;
        if (selection == 0) {
            ResumeGame();
            return;
        }
        nextIndex = 2;
        if (selection == 1) {
            destination = 4;
            option = -1;
            goto openMenu;
        }
        if ((mode = lbl_80408FE0) == 0) {
            nextIndex = 3;
            if (selection == 2) {
                destination = 5;
                option = -1;
                goto openMenu;
            }
        }
        idx = *(s32 *)((u8 *) menu + 0x34);
        if (idx == nextIndex++) {
            bothPlayers = 0;
            if (gPlayer1Pointer[0] != 0 &&
                (*(u32 *)(gPlayer1Pointer[0] + 0x20C) & 0x01000000) &&
                gPlayer1Pointer[1] != 0 &&
                (*(u32 *)(gPlayer1Pointer[1] + 0x20C) & 0x01000000)) {
                bothPlayers = 1;
            }
            if (bothPlayers != 0) {
                DropOut(lbl_80408F98, 1);
                remaining = 8;
                players = gPlayer1Pointer;
                do {
                    player = *players;
                    players += 1;
                    if (player != 0) {
                        *(u32 *)(player + 0xF28) &= ~0x20u;
                    }
                    remaining -= 1;
                } while (remaining != 0);
                return;
            }
            destination = 6;
            option = 1;
openMenu:
            Menu_Open(destination, option, -1);
            return;
        }
        if (gLegoOptionsMenuEnabled != 0 && lbl_80408FE0 == 0 && idx == nextIndex) {
            Menu_Open(7, -1, -1);
        }
    }
}

void MenuDrawPauseMain(void *menu)
{
    s32 bothPlayers;
    s32 label;
    s8 *labels = (s8 *) lbl_803DED88;
    u8 *firstFlags = &lbl_80408A57;
    u8 *flags;

    DrawMenuEntryEx(menu, *(s32 *)(labels + 0xB08), *firstFlags);
    DrawMenuEntryEx(menu, *(s32 *)(labels + 0xB20), *firstFlags);
    flags = firstFlags;
    if (lbl_80408FE0 == 0) {
        DrawMenuEntryEx(menu, *(s32 *)(labels + 0xA5C), *flags);
    }
    bothPlayers = 0;
    if (gPlayer1Pointer[0] != 0 &&
        (*(u32 *)(gPlayer1Pointer[0] + 0x20C) & 0x01000000) &&
        gPlayer1Pointer[1] != 0 &&
        (*(u32 *)(gPlayer1Pointer[1] + 0x20C) & 0x01000000)) {
        bothPlayers = 1;
    }
    if (bothPlayers != 0) {
        label = lbl_803DFA54[0];
    } else if (lbl_804093C8 == 0x15) {
        label = lbl_803DF8B8[0];
    } else if (lbl_80408FE0 != 0) {
        label = lbl_803DF89C[0];
    } else {
        label = lbl_803DEE64[0];
    }
    DrawMenuEntryEx(menu, label, lbl_80408A57);
    if (gLegoOptionsMenuEnabled != 0 && lbl_80408FE0 == 0) {
        DrawMenuEntryEx(menu, (s32) str_PauseMenu_LegoOptions, *flags);
    }
}

void MenuDrawPauseRestart(void *menu) {
    s32 id;
    f32 y;
    f32 scale;
    u8 *flags;
    u8 *text;
    f32 lineHeight;
    f32 yOffset;

    if (lbl_80408FE0 != 0) {
        NuStrCpy(lbl_803E04F0, lbl_803DF8A0[0]);
    } else {
        NuStrCpy(lbl_803E04F0, lbl_803DEE68[0]);
    }
    id = *(s16 *)((u8 *)menu + 0x14);
    if (id != -1) {
        s32 type = *(s32 *)((u8 *)gRegisteredMenuDefinitions + id * 0x1C);
        if (type != 1) {
            if (type == 3) {
                NuStrCpy(lbl_803E04F0, lbl_803DF898[0]);
            } else if (lbl_804093C8 == 0x15) {
                NuStrCpy(lbl_803E04F0, lbl_803DF8A4[0]);
            }
        }
    }
    scale = lbl_801A0364[0];
    lineHeight = lbl_80408A84;
    yOffset = lbl_801A0368[0];
    y = lineHeight * scale + *(f32 *)((u8 *)menu + 0x9C);
    *(f32 *)((u8 *)menu + 0x9C) = y;
    flags = &lbl_80408A57;
    Text3DEx((char *)lbl_803E04F0, *(f32 *)((u8 *)menu + 0x98),
        y - lineHeight * yOffset, 1.0f, scale, scale, scale,
        0, 0xFF, 0xBF, 0, *flags);
    text = (u8 *)lbl_803DED88;
    DrawMenuEntryEx(menu, *(s32 *)(text + 0xB34), *flags);
    DrawMenuEntryEx(menu, *(s32 *)(text + 0xB44), *flags);
}

/* Retail .rodata 0x801A0370..0x801A0398 (stripped/unmatched pool). */
static const u32 unk_801A0370[10] = {
    0x45786974, 0x2064656D, 0x6F3F0000, 0x25732564, 0, 0x44696666, 0x6963756C, 0x74793A20,
    0, 0,
};

#define Menu_Open ((s32 (*)(s32, s32, s32))Menu_Open)

extern unsigned char dme_b asm("lbl_8040AF16");
extern unsigned char dme_g asm("lbl_8040AF15");
extern unsigned char dme_r asm("lbl_8040AF14");
extern int dme_rgb asm("lbl_80408A9C");
extern int gotolevel_list[2] asm("lbl_804090F4");

void MenuDrawGotoLevel(MENU *menu) {
    int number;
    int i;

    menu->entry_scale = DEBUGMENUSCALE;
    menu->top = (menu->max_y - menu->min_y) * MENUDY * DEBUGMENUSCALE * 0.5f;
    menu->draw_y = -menu->y * MENUDY * DEBUGMENUSCALE;
    for (i = 0; i < 2; i++) {
        number = gotolevel_list[i];
        dme_sy = menu->entry_scale;
        if (LData[number].name_id != -1 && LData[number].name_id != TXT_UNKNOWN && TTab[LData[number].name_id]) {
            NuStrCpy_(tbuf, TTab[LData[number].name_id]);
        } else {
            NuStrCpy_(tbuf, LData[number].file);
        }
        number = LData[number].area;
        if (number != -1) {
            if (number & 1) {
                dme_rgb = 1;
                dme_r = 255;
                dme_g = 191;
                dme_b = 0;
            }
        } else {
            dme_rgb = 1;
            dme_r = 0;
            dme_g = 255;
            dme_b = 127;
        }
        DrawMenuEntryEx_(menu, tbuf, MenuA);
    }
}

/* Retail .rodata 0x801A03A4..0x801A03C4 (stripped/unmatched pool). */
static const u32 unk_801A03A4[8] = {
    0x6D656E75, 0x4261636B, 0, 0x3F19999A, 0x40000000, 0, 0x3F800000, 0,
};

void Menu_Unknown12_HandleSelection(void) {
    f32 temp_f31;
    s32 temp_r31;

    temp_r31 = lbl_80409124;
    if (temp_r31 != 0) {
        lbl_8040B0C8 = lbl_801A03B0[0];
        lbl_8040B0CC = 1;
        lbl_8040B0D0 = lbl_801A03B4[0];
        MenuRememberCursor((gMenuDepth * 0xE0) + ((s8 *)gMenuStack));
        MenuReset();
        lbl_80409124 = 0;
        lbl_8040AFA0 = lbl_801A03B8[0];
        return;
    }
    if (UpdateShop() != 0) {
        fn_8006DCD4(str_menuBack2, 0);
        temp_f31 = lbl_801A03B8[0];
        lbl_80409B98 = temp_r31;
        lbl_8040B0D4 = temp_f31;
        if ((memcmp(lbl_803E8430, lbl_803E0298, 0x210) != 0) && (fn_8007AC44() == 0)) {
            lbl_80409124 = 1;
            Menu_Open(0x3E8, -1, -1);
            return;
        }
        lbl_8040B0C8 = lbl_801A03B0[0];
        lbl_8040B0CC = 1;
        lbl_8040B0D0 = lbl_801A03B4[0];
        MenuRememberCursor((gMenuDepth * 0xE0) + ((s8 *)gMenuStack));
        MenuReset();
        lbl_8040AFA0 = temp_f31;
    }
}

#undef Menu_Open

void MenuDrawKit(void) {
    f32 opacity;

    if (lbl_8040B0DC == 0) {
        opacity = lbl_804094A8;
    } else {
        opacity = lbl_801A03BC[0];
    }
    DrawPlayerIcon(lbl_8040B0D8, -lbl_804094DC, lbl_804094D0, lbl_801A03C0[0], 0xC9, lbl_804094D8, opacity, opacity, 1);
    if (lbl_8040B0DD == 0) {
        opacity = lbl_804094A8;
    } else {
        opacity = lbl_801A03BC[0];
    }
    DrawPlayerIcon(lbl_8040B0DA, lbl_804094DC, lbl_804094D0, lbl_801A03C0[0], 0xC8, lbl_804094D8, opacity, opacity, 1);
    DrawPlayerIconPrompts(lbl_8040B0DC, -1, lbl_801A03BC[0], -1, 0x2C5, lbl_8040B0DD, -1, lbl_801A03BC[0], -1, 0x2C5);
}

void MenuUpdateCredits(void *menu) {
    f32 triggerTimer;
    f32 fade;
    f32 timer;
    f32 volume;
    f32 previousTimer;
    f32 progress;

    volume = GameSetMusicVolume(lbl_803E029C);
    previousTimer = lbl_8040B0E0;
    if (lbl_8040B060[0] != 0) {
        SetMusicVolume(0.0f);
        timer = lbl_8040B0E0 + lbl_80408E9C;
        lbl_8040B0E0 = timer;
        switch (lbl_8040B060[0]) {
        case 1:
            if (previousTimer < 0.1f && timer >= 0.1f) {
                SoundKillAll();
            }
            if (lbl_8040B0E0 >= 0.5f) {
                lbl_8040B060[0] = 2;
                fn_8006DCD4(str_Select, 0);
                progress = 1.0f;
            } else {
                progress = 2.0f * lbl_8040B0E0;
            }
            break;
        case 2:
            if (timer >= 4.0f) {
                lbl_8040B060[0] = 3;
                lbl_8040B0E0 = 0.0f;
            }
            progress = 1.0f;
            break;
        default:
            if (lbl_8040B0E0 >= 0.6f) {
                lbl_804093B0 = 0x7B;
                SetMusicVolume(volume);
            }
            progress = 1.0f - 2.0f * lbl_8040B0E0;
            if (progress < 0.0f) {
                progress = 0.0f;
            }
            break;
        }
        lbl_8040B0E4 = NuSinApprox((s32) (progress * 16384.0f));
        return;
    }
    if (lbl_80408F00 == -0.1f) {
        lbl_8040B0E0 = previousTimer + lbl_80408E9C;
    }
    if (lbl_8040B0E8 > 0.0f) {
        triggerTimer = lbl_8040B0E8 + lbl_80408E9C;
        lbl_8040B0E8 = triggerTimer;
        if (triggerTimer >= 1.1f) {
            lbl_8040B0E4 = 0.0f;
            lbl_8040B060[0] = 1;
            lbl_8040B0E0 = 0.0f;
        }
        if (lbl_8040B0E4 > 0.0f) {
            fade = lbl_8040B0E4 - lbl_80408E9C;
            lbl_8040B0E4 = fade;
            if (fade < 0.0f) {
                lbl_8040B0E4 = 0.0f;
            }
        }
    } else if ((*(s32 *)((u8 *)menu + 0x44) & 0x10) || lbl_8040B0E0 >= lbl_80409920) {
        lbl_8040B0E8 = 0.001f;
    }
    SetMusicVolume(volume * lbl_8040B0E4);
}

/* Retail .rodata 0x801A03EC..0x801A042C (stripped/unmatched pool). */
static const u32 unk_801A03EC[16] = {
    0x3F000000, 0, 0, 0x3F000000, 0x3E99999A, 0x3EB33333, 0x3F800000, 0x3F2A7EFA,
    0, 0x3F000000, 0, 0x40400000, 0x40400000, 0x3F800000, 0x3F2A7EFA, 0,
};

void DrawGameSlots(void *arg0, f32 farg0)
{
    f32 dx;
    f32 dy;
    f32 x;
    f32 y;
    s32 i;

    dx = lbl_80409104;
    dy = lbl_80409108;
    x = lbl_801A03F0[0] - (2.0f * dx * lbl_801A03EC[0]);
    y = farg0 - (2.0f * dy * lbl_801A03EC[0]);
    for (i = 0; i < 3; i++) {
        NuHGobjRndrMtxDwa(*(s16 *)((s8 *)arg0 + 0xA) == *(s16 *)((s8 *)arg0 + 0xE) && *(s16 *)((s8 *)arg0 + 8) == i, i, x, y);
        x += dx;
        y += dy;
    }
}

s32 GetMenuID(void) {
    s16 id = ((MenuFrame *)gMenuStack)[gMenuDepth].id;
    if (id == -1) {
        return -1;
    }
    return *(s32 *)((s8 *)gRegisteredMenuDefinitions + id * 0x1C);
}

s32 GetParentMenuID(void) {
    s32 depth = gMenuDepth;
    s16 id;

    if (depth <= 1) {
        return -1;
    }

    depth--;
    id = ((MenuFrame *)gMenuStack)[depth].id;
    if (id == -1) {
        return -1;
    }
    return *(s32 *)((s8 *)gRegisteredMenuDefinitions + id * 0x1C);
}

void MenuEnterOptions(void) {
    if ((u32)GetParentMenuID() - 1U <= 1U) {
        MenuResetPrefix *prefix = (MenuResetPrefix *)lbl_803E0298;

        *(MenuResetWords *)lbl_803E04B8 = prefix->saved;
    }
}

void Menu_Unknown4_Close(void) {
    RestoreOptions();
}

extern int Level asm("lbl_804093AC");

void MenuEnterGotoArea(MENU *menu) {
    int number;
    int i;

    menu->max_x = AREA_COUNT - 1;
    menu->max_y = MaxAreaLevels - 1;
    number = LData[Level].area;
    if (number != -1) {
        menu->x = menu->min_x + number;
        if (AData[number].levels) {
            for (i = 0; i < AData[number].level_count; i++) {
                if (AData[number].levels[i] == Level) {
                    menu->y = menu->min_y + i;
                    break;
                }
            }
        }
    }
}

void MenuUpdatePauseRestart(void *arg0) {
    if (*(s32 *)((s8 *)arg0 + 0x68) != 0) {
        if (*(s32 *)((s8 *)arg0 + 0x34) == 0) {
            SceneSelect_HandleEntry();
            InitPositions(lbl_80409410);
            NewGameMode(lbl_8040AFF4);
            lbl_80409158 = 1;
            lbl_8040915C |= 1;
            *(s32 *)((s8 *)arg0 + 0x50) = PauseMenu_HandleEntry1((s32 *)str_Confirm);
            return;
        }
    } else if (*(s32 *)((s8 *)arg0 + 0x6C) == 0) {
        return;
    }
    Menu_CloseCurrent();
    *(s32 *)((s8 *)arg0 + 0x50) = PauseMenu_HandleEntry1((s32 *)str_Cancel);
}

void MenuUpdateDifficulty(void *arg0) {
    s8 temp_r9;

    if ((s32) (*(s32 *)((s8 *)(arg0) + (0x68))) != 0) {
        temp_r9 = (*(u8 *)((s8 *)(arg0) + (0x37))) + 1;
        gDifficulty[0] = temp_r9;
        Menu_Open(7, -1, -1);
        return;
    }
    if ((s32) (*(s32 *)((s8 *)(arg0) + (0x6C))) != 0) {
        Menu_CloseCurrent();
    }
}

void MenuUpdateGotoLevel(void *arg0) {
    s32 temp_r31;

    if ((s32) (*(s32 *)((s8 *)(arg0) + (0x68))) != 0) {
        temp_r31 = *(s32 *)(&lbl_804090F4 + ((*(s32 *)((s8 *)(arg0) + (0x34)))));
        if ((s32) lbl_8040AFF8 == 0) {
            lbl_8040AFF0 = 1;
            lbl_8040AFF8 = 1;
        }
        SceneSelect_HandleEntry();
        lbl_804093B0 = temp_r31;
        lbl_804090E0 = 1;
        return;
    }
    if ((s32) (*(s32 *)((s8 *)(arg0) + (0x6C))) != 0) {
        Menu_CloseCurrent();
    }
}

void MenuUpdateGotoDoor(void *arg0) {
    if ((s32) (*(s32 *)((s8 *)(arg0) + (0x68))) != 0) {
        GoThroughDoor((*(s32 *)((s8 *)(lbl_80409410) + (0x240))) + (((*(s16 *)((s8 *)(arg0) + (0xA))) - (*(s16 *)((s8 *)(arg0) + (0xE)))) * 0x94), 0);
        return;
    }
    if ((s32) (*(s32 *)((s8 *)(arg0) + (0x6C))) != 0) {
        Menu_CloseCurrent();
    }
}

void MenuUpdateTitles(void *arg0) {
    if ((*(f32 *)((s8 *)(arg0) + (0))) >= lbl_804090EC) {
        fn_8010CA18(0, &lbl_80408F7C, &lbl_80408F80);
        if (((s32) lbl_804086E8 == 0) && ((s32) lbl_804086EC == 0)) {
            fn_8006D1BC((*(s16 *)((s8 *)((*(void **)((s8 *)(lbl_80409410) + (0x1A8)))) + (0x3C))), 1);
        }
        (*(f32 *)((s8 *)(arg0) + (0))) = (f32) lbl_801A0414[0];
        ResetTimer(NuRndrHackWaterLevel, lbl_801A0414[0]);
    }
    if (!(NuRndrHackWaterLevel[0] < lbl_801A0418[0])) {
        if ((s32) lbl_80408FE0 != 0) {
            if ((s32) (*(s32 *)((s8 *)(arg0) + (0x80))) != 0) {
                lbl_804091F8 = lbl_804091FC = lbl_804093B0 = 0;
                fn_8006DCD4(str_Confirm, 0);
            }
        } else if ((s32) (*(s32 *)((s8 *)(arg0) + (0x80))) != 0) {
            lbl_804093B0 = 0x7B;
            fn_8006DCD4(str_Confirm, 0);
        }
    }
}

void MenuDrawTitles(void) {
    if (NuRndrHackWaterLevel[0] >= lbl_801A041C[0]) {
        f32 scale = lbl_801A0420[0];

        if (NuRndrHackWaterLevel[0] >= scale && NuRndrHackWaterLevel[2] < lbl_801A0424[0]) {
            Text3D(lbl_803DF930[0], lbl_801A0428[0], lbl_80409120, scale,
                         0.5f, 0.5f, 0.5f, 0, 0xFF, 0xFF, 0xFF);
        }
    }
}

/* Retail .rodata 0x801A0430..0x801A0440 (stripped/unmatched pool). */
static const u32 unk_801A0430[4] = {
    0xBF000000, 0x3F000000, 0x3FC00000, 0x3F800000,
};

void MenuDrawPauseExit(void *menu) {
    MenuDrawPauseRestart(menu);
}

void MenuDrawDifficulty(void *menu)
{
    s32 difficulty = 1;
    u8 *flags;

    do {
        sprintf(lbl_803E04F0, str_menuMove, str_DebugMenu_DifficultyValue, difficulty);
        difficulty++;
        flags = &lbl_80408A57;
        DrawMenuEntryEx(menu, (s32) lbl_803E04F0, *flags);
    } while (difficulty <= 10);
}

void MenuDrawGotoDoor(MenuFrame *menu) {
    f32 height = (f32)(menu->max12 - menu->minE);
    f32 selected = (f32)-menu->selA;
    f32 step = lbl_80408A84;
    f32 scale = lbl_804090E4;
    f32 factor = lbl_801A0448[0];
    s32 i = 0;
    s32 offset;
    struct lbl_80409410_s *level;

    menu->unk94 = scale;
    menu->unkA8 = height * step * scale * factor;
    menu->unk9C = selected * step * scale;
    level = lbl_80409410;
    if (i < level->unk244) {
        offset = 0;
        do {
            s32 text = (s32)((u8 *)level->unk240 + offset);

            lbl_80408A98 = menu->unk94;
            i++;
            offset += sizeof(*level->unk240);
            DrawMenuEntryEx(menu, text, lbl_80408A57);
            level = lbl_80409410;
        } while (i < level->unk244);
    }
}

/* Retail .rodata 0x801A0448..0x801A1678 (stripped/unmatched pool). */
static const u32 unk_801A0448[4] = {
    0x3F000000, 0x3F800000, 0, 0,
};

void MenuDrawShop(void) {
    f32 opacity;

    if (lbl_8040B0DC == 0) {
        opacity = lbl_804094A8;
    } else {
        opacity = lbl_801A044C[0];
    }
    DrawPlayerIcon(lbl_8040B0D8, -lbl_804094DC, lbl_804094D0, lbl_801A0450[0], 0xC9, lbl_804094D8, opacity, opacity, 1);
    if (lbl_8040B0DD == 0) {
        opacity = lbl_804094A8;
    } else {
        opacity = lbl_801A044C[0];
    }
    DrawPlayerIcon(lbl_8040B0DA, lbl_804094DC, lbl_804094D0, lbl_801A0450[0], 0xC8, lbl_804094D8, opacity, opacity, 1);
    DrawShopPrompts();
}

void MenuUpdateKit(void) {
    Map_UpdateKit();
}

void MenuInitSelectMode(void) {
    Map_InitSelectMode();
}

void MenuUpdateSelectMode(void) {
    Map_UpdateSelectMode();
}

void MenuDrawSelectMode(void) {
    Map_DrawSelectMode();
}

void Menu_Unknown15_Enter(void)
{

}

void MenuUpdateFreePlay(void) {
    fn_800DFC04();
}

void MenuDrawFreePlay(void) {
    fn_800E0790();
}

void MenuDrawCredits(void) {
    DrawCredits(lbl_8040B0EC, lbl_8040B0E0);
}

void MenuUpdateStatusScreen(void) {
    fn_800DA478();
}

void MenuDrawStatusScreen(void) {
    fn_800DD1C8();
}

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

#undef NuSpecialGetName

#undef fn_800133FC_

#undef SPECIAL

#undef RETAKE_LIFT_FLAG

#undef fn_800131B8_

#define NuSpecialExistsFn ((s32 (*)(struct nuhspecial_s *))NuSpecialExists)

#define NuSpecialGetName ((struct nuinstanim_s *(*)(struct nuhspecial_s *))NuSpecialGetInstAnim)

#define NuSpecialGetMtx ((s8 *(*)(struct nuhspecial_s *))NuSpecialGetDrawMtx)

#define PlaySfxAt ((s32 (*)(s32 *, void *))fn_8006DCD4)

#define SPECIAL(x) ((struct nuhspecial_s *)(x))

#undef NuSpecialExistsFn

#undef NuSpecialGetName

#undef NuSpecialGetMtx

#undef PlaySfxAt

#undef SPECIAL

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

#undef NuSpecialExistsFn

#undef NuSpecialGetName

#undef PlaySfxAt

#undef FindPlayer

#undef MAULF_FORCE

#undef MAULF_SPECIAL

#define KillBossCompleteLevel ((s32(*)(s32, s32, f32))KillBossCompleteLevel)

#define FindGameObject ((void *(*)(s32, s32, s32))FindGameObject)

#undef KillBossCompleteLevel

#undef FindGameObject

#define NuSpecialGetDrawMtx ((s32 (*)(s32))NuSpecialGetDrawMtx)

#undef NuSpecialGetDrawMtx

#define qrand ((s32 (*)(void))qrand)

#undef qrand

#define UpdateRumble ((s32 (*)(s32 *))UpdateRumble)

#undef UpdateRumble
