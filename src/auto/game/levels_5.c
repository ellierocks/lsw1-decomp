#include "game/levels.h"

#include "numath/VuMath.h"

#include "lsw/aiscript.h"
#include "lsw/contexts.h"
#include "lsw/gametypes.h"
#include "lsw/world.h"
#include "lsw/effects.h"
#include "lsw/game.h"
#include "lsw/game_obj.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/nudlisttypes.h"
#include "lsw/numath.h"
#include "lsw/nutexanm.h"
#include "lsw/panel.h"

void ViewCamSetActive(s32, s32);

s32 DebugMenu_ToggleOption2(void);

void AICreatureResumeScript(void *);

void UpdateRumble(void *);

s32 fn_800AC304(s32);

struct levels_ac698_s;

void DestroyCharacterScenes(struct levels_ac698_s *);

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

void RemoveGameObject(GameObject_s *obj);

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

extern worldinfo_s *WORLD asm("lbl_80409410");
extern APIOBJECT_s *APIObjectCreate(APIOBJECTSYS_s *all);
extern int HIGHGAMEOBJECT asm("lbl_8040B058");
extern GameObject_s *Obj asm("lbl_80409430");

static inline void CountGameObjects(void) {
    int i;

    HIGHGAMEOBJECT = 0;
    for (i = 0; i < MAX_GAMEOBJECTS; i++) {
        if (Obj[i].api.exists) {
            HIGHGAMEOBJECT = i + 1;
        }
    }
}

GameObject_s *AddGameObject(void) {
    GameObject_s *obj;

    obj = APIObjectCreate(WORLD->objectsys);
    if (obj) {
        obj->api.scale = 1.0f;
        obj->size = 1.0f;
        obj->sock.spot.rail = -1;
        obj->api.layer = -1;
        obj->api.roof_surface = -1;
        obj->reflect_height = NO_GROUND;
        obj->api.exists = 1;
        obj->rotation_mode = ROTATION_YZX;
        obj->api.active = 1;
        obj->unused105_e = 2;
        obj->collision_locator = -1;
        obj->api.self = (int64)1 << obj->api.index;
        obj->layers = 1;
        obj->api.surface = -1;
        obj->api.roof = NO_GROUND;
        obj->api.layer_height = NO_GROUND;
        obj->api.ground = NO_GROUND;
        obj->api.last_root_time = FLT_MAX;
        obj->api.last_root_to_time = FLT_MAX;
        obj->api.last_root_anim = 0;
        obj->api.last_root_to_anim = 0;
        CountGameObjects();
        obj->api.object = obj;
        obj->ai.object = obj;
        obj->api.packet = &obj->ai;
        return obj;
    }
    return 0;
}

/* Retail .rodata 0x801A5028..0x801A504C (stripped/unmatched pool). */
static const u32 unk_801A5028[9] = {
    0x43524154, 0x455F504F, 0x50000000, 0x43524154, 0x455F5041, 0x52540000, 0x4E656743, 0x5F437261,
    0x74650000,
};

extern void APIObjectDestroy(APIOBJECTSYS_s *all, APIOBJECT_s *object);
extern void CheckAIArea(AIAREA_s *area);

void RemoveGameObject(GameObject_s *obj) {
    GameObject_s *other;
    int i;

    if (obj) {

        if (obj->ai.now.connection) {
            ;
        }
        other = Obj;
        for (i = 0; i < HIGHGAMEOBJECT; i++, other++) {
            other->api.touching &= ~obj->api.self;
            other->ai.known &= ~((int64)1 << obj->api.index);
            other->spared &= ~((int64)1 << obj->api.index);
        }
        if (obj->packet && obj->packet->controller) {
            obj->packet->controller->used = 0;
        }

        if (WORLD->aisys) {
            for (i = 0; i < WORLD->aisys->area_count; i++) {
                if (WORLD->aisys->areas[i].inside & ((uint64)1 << obj->api.index)) {
                    CheckAIArea(&WORLD->aisys->areas[i]);
                }
            }
        }
        APIObjectDestroy(WORLD->objectsys, &obj->api);
        CountGameObjects();
    }
}

void SpawnCreatureFromCrate(struct levels_d07b0_arg_s *arg0, f32 farg0, f32 farg1) {
    struct levelpart_s part;
    struct numtx_s mtx;
    struct nuvec_s vec;
    struct levels_d07b0_part_s *o;

    memset(&vec, 0, sizeof(vec));
    if (NuSpecialExists((s32 *)&lbl_80409410->pad57C[0x11E0]) != 0) {
        fn_8000DC80(&mtx, &arg0->unk90);
        mtx._31 += farg0;
        part = lbl_801BB478;
        part.mtx = &mtx;
        part.dir = &vec;
        part.unk18 = part.unk14 = 0.1f;
        part.special = &lbl_80409410->pad57C[0x11E0];
        part.unk30 = 0x313;
        part.unk4C[3] = (u32)fn_800D5560;
        part.update = (void (*)(void *))fn_800D5530;
        part.unk4C[1] = (u32)CreatureCrate_Stop;
        part.unk8C = lbl_80408E9C;
        part.unk1C = -2.0f;
        part.unk28 = 0;
        part.unkC = (u32)arg0;
        o = (struct levels_d07b0_part_s *)AddPart2(&part);
        if (o != NULL) {
            if (farg1 > 0.0f) {
                o->unk1EC = farg1;
            } else {
                o->unk198 = 0;
                o->unk1EC = 0.0f;
                o->unk1B8 = 0;
            }
            arg0->unk40C = 3;
            arg0->unk20C &= ~0x80000;
        }
    }
}

/* Retail .rodata 0x801A5058..0x801A507C (stripped/unmatched pool). */
static const u32 unk_801A5058[9] = {
    0, 0, 0x43300000, 0, 0x40400000, 0xBDCCCCCD, 0x40000000, 0x3F800000,
    0x41100000,
};

void UpdateLastSafePosition(s8 *p) {
    struct fn_800D5420_mat_s *m;

    if (*(u8 *)(p + 0x28F) == 0 && *(u8 *)(*(s8 **)(p + 0xEEC) + 0x7D5) == 0 &&
        !(*(s32 *)(p + 0x20C) & 0x20000000)) {
        *(struct nuvec_s *)(p + 0x1D0) = *(struct nuvec_s *)(p + 0x6C);
        if ((*(u8 *)(p + 0x285) != 0 ||
             ((*(s32 *)(*(s8 **)(p + 0x64) + 4) & 0x10000) && *(u8 *)(*(s8 **)(p + 0xEEC) + 0x7CB) == 1)) &&
            *(f32 *)(p + 0x220) != 2000000.0f && *(s16 *)(p + 0x107A) == -1 && *(s16 *)(p + 0x282) == -1 &&
            *(f32 *)(p + 0x1B0) > *(f32 *)(p + 0x220) - 0.1f && *(s8 *)(p + 0x289) != -1 &&
            !((m = &lbl_801DCA34[*(s8 *)(p + 0x289)])->flags & 0x81) &&
            (*(s8 *)(p + 0x287) == -1 || !((m = &lbl_801DCB24[*(s8 *)(p + 0x287)])->flags & 1))) {
            *(struct nuvec_s *)(p + 0x1C4) = *(struct nuvec_s *)(p + 0x6C);
            *(f32 *)(*(s8 **)(p + 0xEEC) + 0x750) = 0.0f;
            if ((*(s32 *)(p + 0x3B8) & 0x8000) &&
                (*(s32 *)(*(s8 **)(p + 0x3B0) + 4) | *(s32 *)(*(s8 **)(p + 0x3B0) + 8)) == 0) {
                *(struct nuvec_s *)(p + 0x1DC) = *(struct nuvec_s *)(p + 0x6C);
                *(s32 *)(p + 0x20C) |= 0x40000;
                if (!(*(s32 *)(p + 0x20C) & 0x01000000)) {
                    lbl_80409434++;
                }
            }
            if (*(s8 *)(p + 0x284) <= 1 && *(f32 *)(*(s8 **)(p + 0xEEC) + 0x770) <= 0.0f &&
                ((struct fn_800D1174_cam_s *)MenuHeader)->f138 >= ((struct fn_800D1174_cam_s *)MenuHeader)->f13C &&
                *(s8 *)(p + 0x601) != -1) {
                *(struct nuvec_s *)(*(s8 **)(p + 0xEEC) + 0x610) = *(struct nuvec_s *)(p + 0x1C4);
            }
        } else {
            if ((*(s32 *)(p + 0x20C) & 0x01000000) && *(s8 *)(p + 0x287) != -1 &&
                ((m = &lbl_801DCB24[*(s8 *)(p + 0x287)])->flags & 1)) {
                if (*(f32 *)(*(s8 **)(p + 0xEEC) + 0x750) <= 0.0f) {
                    *(f32 *)(*(s8 **)(p + 0xEEC) + 0x780) = *(f32 *)(p + 0x70);
                }
                *(f32 *)(*(s8 **)(p + 0xEEC) + 0x750) += lbl_80408E9C;
            } else {
                *(f32 *)(*(s8 **)(p + 0xEEC) + 0x750) = 0.0f;
            }
            if ((*(s32 *)((s8 *)lbl_804093A8 + 4) & 0x20) ||
                ((lbl_804093C8 == 3 || lbl_804093AC == 0x4D) && *(f32 *)(p + 0x220) != 2000000.0f)) {
                *(struct nuvec_s *)(p + 0x1C4) = *(struct nuvec_s *)(p + 0x6C);
            }
        }
    }
    if ((*(s32 *)(p + 0x20C) & 0x01040000) == 0x40000) {
        *(struct nuvec_s *)(p + 0x1C4) = *(struct nuvec_s *)(p + 0x1DC);
    }
}

extern float NuVecNorm_(NUVEC *out, NUVEC *v) asm("NuVecNorm");
extern float SeekValF(float from, float goal, float speed);
extern float FRAMETIME asm("lbl_80408E9C");
extern TERSURFACE_s TerSurface[SURFACE_COUNT] asm("lbl_801DCA34");
extern void rtlApplySetScale(RTLSET *lights, RTLDATA *data, NUVEC *position, NUMTX *mtx, int group,
    float scale) asm("fn_80071720");

void LightGameObject(GameObject_s *obj) {
    float goal_shade;
    float goal_glare;
    int i;

    rtlApplySetScale(WORLD->lights, &obj->lights, &obj->api.middle, 0, -1, 1.0f);

    if (obj->api.ground != NO_GROUND) {
        goal_shade = (TerSurface + obj->api.surface)->flags & TERSURFF_SHADE ? 1.0f : 0.0f;
        goal_glare = (TerSurface + obj->api.surface)->flags & TERSURFF_GLARE ? 1.0f : 0.0f;
    } else {
        goal_shade = goal_glare = 0.0f;
    }
    if (obj->packet->shade > goal_shade) {
        obj->packet->shade -= FRAMETIME * 3.0f;
        if (obj->packet->shade < goal_shade) {
            obj->packet->shade = goal_shade;
        }
    } else if (obj->packet->shade < goal_shade) {
        obj->packet->shade += FRAMETIME * 3.0f;
        if (obj->packet->shade > goal_shade) {
            obj->packet->shade = goal_shade;
        }
    }
    if (obj->packet->glare > goal_glare) {
        obj->packet->glare -= FRAMETIME * 3.0f;
        if (obj->packet->glare < goal_glare) {
            obj->packet->glare = goal_glare;
        }
    } else if (obj->packet->glare < goal_glare) {
        obj->packet->glare += FRAMETIME * 3.0f;
        if (obj->packet->glare > goal_glare) {
            obj->packet->glare = goal_glare;
        }
    }

    if (obj->new_lights) {
        obj->ambient = obj->lights.data.ambient;
    } else {
        obj->ambient.x = SeekValF(obj->ambient.x, obj->lights.data.ambient.x, 5.0f);
        obj->ambient.y = SeekValF(obj->ambient.y, obj->lights.data.ambient.y, 5.0f);
        obj->ambient.z = SeekValF(obj->ambient.z, obj->lights.data.ambient.z, 5.0f);
    }
    for (i = 0; i < 3; i++) {
        if (obj->new_lights) {
            obj->light_colour[i] = obj->lights.data.colours[i];
            obj->light_dir[i] = obj->lights.data.dirs[i];
        } else {
            obj->light_colour[i].x = SeekValF(obj->light_colour[i].x, obj->lights.data.colours[i].x, 5.0f);
            obj->light_colour[i].y = SeekValF(obj->light_colour[i].y, obj->lights.data.colours[i].y, 5.0f);
            obj->light_colour[i].z = SeekValF(obj->light_colour[i].z, obj->lights.data.colours[i].z, 5.0f);
            obj->light_dir[i].x = SeekValF(obj->light_dir[i].x, obj->lights.data.dirs[i].x, 5.0f);
            obj->light_dir[i].y = SeekValF(obj->light_dir[i].y, obj->lights.data.dirs[i].y, 5.0f);
            obj->light_dir[i].z = SeekValF(obj->light_dir[i].z, obj->lights.data.dirs[i].z, 5.0f);
        }
        if (obj->light_dir[i].x == 0.0f && obj->light_dir[i].y == 0.0f && obj->light_dir[i].z == 0.0f) {
            obj->light_dir[i] = obj->lights.data.dirs[i];
        } else {
            NuVecNorm_(&obj->light_dir[i], &obj->light_dir[i]);
        }
    }
    obj->new_lights = 0;
}

void DropOut(s32 arg0, s32 arg1) {
    struct nuvec_s sp8;
    s8 *p;

    p = (s8 *)gPlayer1Pointer[arg0];
    *(s32 *)(p + 0x20C) &= ~0x01000000;
    AICreatureResumeScript(p);
    if (lbl_8040AFB8 != 0) {
        StartDropOut(p);
    }
    if (*(u8 *)(p + 0x28F) != 0) {
        lbl_8040AFBC[arg0] = *(u8 *)(p + 0x1084);
    } else {
        lbl_8040AFBC[arg0] = *(u8 *)(p + 0x1085);
    }
    if (lbl_8040AFB8 == 0) {
        BlendGameCamera((struct levels_fade_s *)MenuHeader, 1.0f, 0.0f);
    } else {
        BlendGameCamera((struct levels_fade_s *)MenuHeader, 0.5f, 0.0f);
    }
    if (arg1 != 0) {
        ResumeGame();
    }
    p = (s8 *)gPlayer1Pointer[arg0 == 0];
    if (p != NULL) {
        NuVecSub(&sp8, (struct nuvec_s *)(p + 0x90), gCameraState);
        if (NewRayCast(gCameraState, &sp8, 0.0f, NULL) != 0) {
            ResetGameCamera(MenuHeader);
        }
    }
}

s32 CheckDoors(void *);
s32 CheckObstacles(void *);
s32 MovePlayer(void *);
void LightGameObject(GameObject_s *obj);

#define NuCameraTransformClip ((s32(*)(void *, void *, s32, void *))NuCameraTransformClip)
#define DropOut ((s32(*)(s32, s32))DropOut)
#define fn_8006DCD4 ((s32(*)(void *, void *))fn_8006DCD4)
s32 fn_80078F68(void);
void ComplexSockPosition(void *, void *, s32, s32, void *);
void ComplexSockAngles(void *);
s32 TogglePlayerCharacter(void *, s32, s32);
s32 KeepOnScreen(void *);
s32 fn_800A76AC(void *);
void RememberPlayerIDs(s32, s32, s32);
void fn_800ABCC8(void);
void PlayerRumble(void *);
#define BlendGameCamera ((s32(*)(void *, f32, f32))BlendGameCamera)
#define UpdateLastSafePosition ((s32(*)(void *))UpdateLastSafePosition)
#define fn_800D2AF0 ((s32(*)(void))fn_800D2AF0)
#define GameObjectToCameraCode ((s32(*)(void *))GameObjectToCameraCode)
void NewTransfer(void *, void *);
s32 TagCode(void *, void *);
#define fn_80103D18 ((s32(*)(void))fn_80103D18)
s32 AddSurfaceRipples(void *);
s32 fn_8010A0D8(void *);
void InitForceOnScreenTab(void);
s32 fn_80128D58(void);
s32 fn_8013E34C(void *);
void UpdateCoinPanel(void *);

struct d197c_93a8_s {
    u8 pad0[0x43];
    u8 b43;
    u8 pad44[0x20];
    f32 f64;
};

struct d197c_surf_s {
    u8 b0;
    s8 b1;
    s16 s2;
    u8 rest[0x34];
};

struct d197c_pl_s {
    u8 pad0[0x144];
    f32 f144;
    u8 pad148[4];
    u8 unk14C[0x5E0 - 0x14C];
    f32 f5E0;
    f32 f5E4;
    u8 pad5E8[0x61C - 0x5E8];
    s32 *padPtr;
    u8 pad620[4];
    struct d197c_surf_s *surf624;
    u8 pad628[0x6AC - 0x628];
    f32 f6AC;
    f32 f6B0;
    u8 pad6B4[0x6F8 - 0x6B4];
    f32 f6F8;
    u8 pad6FC[0x730 - 0x6FC];
    f32 f730;
    u8 pad734[0x754 - 0x734];
    f32 f754;
    u8 pad758[0x770 - 0x758];
    f32 f770;
    u8 pad774[0x7B0 - 0x774];
    union {
        s32 w;
        struct {
            u32 b31_27 : 5;
            u8 b26 : 1;
            u32 b25_0 : 26;
        } bf;
    } f7B0;
    u8 pad7B4[0x7CA - 0x7B4];
    u8 b7CA;
    u8 pad7CB[0x7D5 - 0x7CB];
    u8 b7D5;
    u8 pad7D6[0x7DF - 0x7D6];
    u8 b7DF;
    u8 pad7E0[5];
    u8 b7E5;
    s8 b7E6;
    u8 pad7E7[0x824 - 0x7E7];
    f32 f824;
    f32 f828;
};

struct d197c_obj_s {
    u8 pad0[0x60];
    struct fn_800D3814_list_s *unk60;
    u8 *unk64;
    u8 pad68[4];
    struct nuvec_s v6C;
    struct nuvec_s v78;
    u8 pad84[0xC];
    struct nuvec_s v90;
    struct nuvec_s v9C;
    u8 padA8[0xB4 - 0xA8];
    f32 fB4;
    f32 fB8;
    f32 fBC;
    f32 fC0;
    f32 fC4;
    u8 padC8[0x1EC - 0xC8];
    f32 f1EC;
    f32 f1F0;
    u8 pad1F4[0x208 - 0x1F4];
    s32 flags208;
    union {
        s32 w;
        struct {
            u32 b31_25 : 7;
            u32 b24 : 1;
            u32 b23_18 : 6;
            u32 b17 : 1;
            u32 b16_0 : 17;
        } bf;
    } f20C;
    u8 pad210[0x284 - 0x210];
    s8 b284;
    u8 pad285[7];
    u8 b28C;
    u8 pad28D[2];
    u8 b28F;
    u8 b290;
    u8 pad291[0x600 - 0x291];
    struct d197c_surf_s surf600;
    u8 pad638[0xEEC - 0x638];
    struct d197c_pl_s *pl;
    u8 padEF0[0xF08 - 0xEF0];
    f32 fF08;
    u8 padF0C[0x18];
    s32 flagsF24;
    s32 flagsF28;
    u8 padF2C[0x1014 - 0xF2C];
    f32 f1014;
    f32 f1018;
    u8 pad101C[8];
    f32 f1024;
    f32 f1028;
    f32 f102C;
    f32 f1030;
    f32 f1034;
    f32 f1038;
    u8 pad103C[8];
    f32 f1044;
    u8 pad1048[0x1074 - 0x1048];
    s16 s1074;
    u8 pad1076[7];
    u8 b107D;
    u8 pad107E[0x1098 - 0x107E];
};

extern struct nuvec_s lbl_803E04C4;
extern struct d197c_obj_s *lbl_8040979C;
extern struct d197c_obj_s *lbl_804097A0;
extern f32 lbl_804097A4;
extern s32 lbl_804097A8;
extern f32 lbl_804099A8;
extern f32 lbl_804099B0;
extern f32 lbl_8040B000;
extern s32 lbl_8040B004;
extern u8 lbl_8040B007[1];
extern f32 lbl_8040B008;
extern f32 lbl_8040B00C;

static inline f32 d197c_vec_mag(struct nuvec_s *v) {
    return NuFsqrt(v->z * v->z + (v->x * v->x + v->y * v->y));
}

void UpdateGameObjects(void) {
    s32 i;
    struct d197c_obj_s *obj;
    s32 isSpecial;

    InitForceOnScreenTab();
    fn_800ABCC8();
    fn_80128D58();
    obj = (struct d197c_obj_s *)lbl_80409430;
    for (i = 0; i < lbl_8040B058; i++, obj++) {
        if ((obj->f20C.w & 0x80080000) == 0x80080000 && ((obj->flags208 & 0x400) || obj->pl == NULL)) {
            obj->pl->f7B0.w &= ~0x04000000;
            if (obj->f102C > 0.0f) {
                obj->f102C -= lbl_80408E9C;
            }
            obj->f20C.bf.b17 = (obj->pl->b7DF == 0);
            if (obj->pl != NULL) {
                if (obj->pl->b7E6 == -1) {
                    obj->pl->b7E5 = lbl_8040B007[0];
                } else {
                    obj->pl->b7E5 = obj->pl->b7E6;
                }
            }
            if (obj->f1044 > 0.0f) {
                obj->f1044 -= lbl_80408E9C;
            }
            if (obj->pl->f6B0 > 0.0f) {
                obj->pl->f6B0 -= lbl_80408E9C;
            }
            MovePlayer(obj);
        }
    }
    isSpecial = (lbl_8040AFB8 != 0) ? 1 : 0;
    for (i = 0; i < 8; i++) {
        obj = (struct d197c_obj_s *)gPlayer1Pointer[i];
        if (obj != NULL && (obj->f20C.w & 0x80080000) == 0x80080000) {
            obj->pl->f7B0.bf.b26 = (isSpecial != 0 && obj->b284 <= 1 && !obj->f20C.bf.b24);
            if (obj->pl->f6F8 > 0.0f) {
                obj->pl->f6F8 -= lbl_80408E9C;
            }
            if (obj->pl->f754 > 0.0f) {
                obj->pl->f754 -= lbl_80408E9C;
            }
            if (obj->f102C > 0.0f) {
                obj->f102C -= lbl_80408E9C;
            }
            if (obj->f1044 > 0.0f) {
                obj->f1044 -= lbl_80408E9C;
            }
            if (obj->pl->f6B0 > 0.0f) {
                obj->pl->f6B0 -= lbl_80408E9C;
            }
            obj->f20C.bf.b17 = (obj->pl->b7DF == 0);
            if (obj->f20C.w & 0x01000000) {
                if (*obj->pl->padPtr != 0) {
                    PlayerRumble(obj);
                    TogglePlayerCharacter(obj, 0, 1);
                }
            } else if (*obj->pl->padPtr != 0) {
                TogglePlayerCharacter(obj, 0, 0);
            }
            MovePlayer(obj);
        }
    }
    lbl_8040B008 = -1000.0f;
    fn_80103D18();
    obj = (struct d197c_obj_s *)lbl_80409430;
    for (i = 0; i < lbl_8040B058; i++, obj++) {
        if ((obj->f20C.w & 0x80080000) == 0x80080000 && ((obj->flags208 & 0x400) || obj->pl == NULL)) {
            fn_800A76AC(obj);
            if (*(void **)((s8 *)lbl_80409410 + 0x2DC) != NULL && (obj->flagsF24 & 0x4000)) {
                ComplexSockPosition(*(void **)((s8 *)lbl_80409410 + 0x2DC), &obj->v6C, obj->surf600.b1, obj->surf600.s2, &obj->surf600);
                ComplexSockAngles(obj->pl->unk14C);
            } else {
                obj->surf600.b1 = obj->surf600.s2 = -1;
            }
            if (obj->surf600.b1 != -1) {
                obj->pl->f730 = *(f32 *)(*(u8 **)(*(void **)((s8 *)lbl_80409410 + 0x2DC)) + obj->surf600.b1 * 0x104 + 0x6C);
            }
            if (obj->pl != NULL) {
                UpdateLastSafePosition(obj);
            }
            if (obj->b28C != 0) {
                LightGameObject(obj);
            }
            if (obj->b28F == 1) {
                obj->f1024 = 1.0f - (obj->f1034 / obj->f1038);
            } else {
                obj->f1024 = 1.0f;
            }
            {
                u8 *d64 = obj->unk64;
                f32 s = obj->f1024;
                f32 b8 = s * *(f32 *)(d64 + 0x38);
                f32 bc;
                obj->fB8 = b8;
                bc = obj->f1028 * b8;
                obj->fB4 = *(f32 *)(d64 + 0x28) * b8;
                obj->fC0 = bc * obj->f1030;
                obj->fC4 = (obj->f1018 - obj->f1014) * s;
                obj->fBC = bc;
                if (obj->b107D != 0 && obj->pl != NULL && obj->pl->f6AC == 1.0f) {
                    u8 *cfg = *(u8 **)(d64 + 0x20);
                    s8 idx = *(s8 *)(cfg + 0xDC);
                    if (idx != -1 && obj->unk60->ptr[idx] != 0 && obj->b290 != 0) {
                        f32 r = s * *(f32 *)(cfg + 0x6C);
                        obj->f1F0 = r;
                        obj->f1EC = r;
                        goto done_rad1;
                    }
                }
                obj->f1EC = obj->fBC;
                obj->f1F0 = obj->fC0;
done_rad1:;
            }
            AddSurfaceRipples(obj);
            if (*(s32 *)((s8 *)lbl_80409410 + 0x19C) == 3 && obj->b28F == 0) {
                fn_8010A0D8(obj);
            }
            if (obj->b107D <= 0xFE) {
                obj->b107D++;
            }
            NuCameraTransformClip(&obj->pl->f5E0, &obj->v90, 1, NULL);
            GameObjectToCameraCode(obj);
        }
        obj->flagsF24 &= 0x7FFFFFFF;
        if (obj->fF08 > 0.0f) {
            obj->fF08 -= lbl_80408E9C;
        }
    }
    for (i = 0; i < 8; i++) {
        obj = (struct d197c_obj_s *)gPlayer1Pointer[i];
        if (obj != NULL && (obj->f20C.w & 0x80080000) == 0x80080000) {
            if (lbl_8040AFB8 != 0) {
                obj->pl->f824 = d197c_vec_mag(&obj->v78);
            }
            fn_800A76AC(obj);
            if (lbl_8040AFB8 != 0) {
                obj->pl->f828 = d197c_vec_mag(&obj->v78);
            }
            obj->pl->f730 = 0.0f;
            if (obj->pl->surf624 != NULL) {
                *obj->pl->surf624 = obj->surf600;
            }
            if (*(void **)((s8 *)lbl_80409410 + 0x2DC) != NULL && ((obj->f20C.w & 0x01000000) || lbl_8040AFB8 != 0)) {
                ComplexSockPosition(*(void **)((s8 *)lbl_80409410 + 0x2DC), &obj->v6C, obj->surf600.b1, obj->surf600.s2, &obj->surf600);
                ComplexSockAngles(obj->pl->unk14C);
                if (obj->surf600.b1 != -1) {
                    obj->pl->f730 = *(f32 *)(*(u8 **)(*(void **)((s8 *)lbl_80409410 + 0x2DC)) + obj->surf600.b1 * 0x104 + 0x6C);
                }
            } else {
                obj->surf600.s2 = -1;
                obj->surf600.b1 = -1;
                {
                    struct d197c_surf_s *sf = obj->pl->surf624;
                    if (sf != NULL) {
                        sf->s2 = -1;
                        sf->b1 = -1;
                    }
                }
            }
            if (obj == (struct d197c_obj_s *)gPlayer1Pointer[0]) {
                if (obj->surf600.b1 != -1) {
                    u8 *tbl = *(u8 **)(*(void **)((s8 *)lbl_80409410 + 0x2DC));
                    lbl_8040B004 = *(u8 *)(tbl + obj->surf600.b1 * 0x104 + 0x68);
                    lbl_8040B000 = *(f32 *)(tbl + obj->surf600.b1 * 0x104 + 0x6C);
                } else {
                    {
                        struct d197c_93a8_s *p93 = (struct d197c_93a8_s *)lbl_804093A8;
                        lbl_8040B004 = p93->b43;
                        lbl_8040B000 = p93->f64;
                    }
                }
                lbl_8040B00C = lbl_8040B000;
                if (lbl_8040B008 != -1000.0f) {
                    lbl_8040B000 = lbl_8040B008;
                }
            }
            obj->pl->b7E5 = lbl_8040B007[0];
            UpdateLastSafePosition(obj);
            if (obj->surf600.b1 != -1) {
                lbl_803E04C4 = obj->v9C;
                if (obj->pl->surf624 != NULL && obj->pl->surf624->b1 == -1) {
                    *obj->pl->surf624 = obj->surf600;
                }
            } else {
                lbl_803E04C4 = obj->v6C;
            }
            KeepOnScreen(obj);
            CheckObstacles(obj);
            CheckDoors(obj);
            UpdateCoinPanel(obj);
            if ((obj->f20C.w & 0x01000000) && obj->b28F == 0 && obj->pl->b7D5 == 0 && (obj->pl->b7DF != 0x12 || obj->pl->b7CA != 2)) {
                fn_8013E34C(obj);
            } else {
                obj->pl->f144 = 1.0f;
            }
            if (obj->b28C != 0) {
                LightGameObject(obj);
            }
            if (obj->b28F == 1) {
                obj->f1024 = 1.0f - (obj->f1034 / obj->f1038);
            } else {
                obj->f1024 = 1.0f;
            }
            {
                u8 *d64 = obj->unk64;
                f32 s = obj->f1024;
                f32 b8 = s * *(f32 *)(d64 + 0x38);
                f32 bc;
                obj->fB8 = b8;
                bc = obj->f1028 * b8;
                obj->fB4 = *(f32 *)(d64 + 0x28) * b8;
                obj->fC0 = bc * obj->f1030;
                obj->fC4 = (obj->f1018 - obj->f1014) * s;
                obj->fBC = bc;
                if (obj->b107D != 0 && obj->pl != NULL && obj->pl->f6AC == 1.0f) {
                    u8 *cfg = *(u8 **)(d64 + 0x20);
                    s8 idx = *(s8 *)(cfg + 0xDC);
                    if (idx != -1 && obj->unk60->ptr[idx] != 0 && obj->b290 != 0) {
                        f32 r = s * *(f32 *)(cfg + 0x6C);
                        obj->f1F0 = r;
                        obj->f1EC = r;
                        goto done_rad2;
                    }
                }
                obj->f1EC = obj->fBC;
                obj->f1F0 = obj->fC0;
done_rad2:;
            }
            AddSurfaceRipples(obj);
            if (lbl_8040AFB8 != 0 && obj->b28F == 0 && obj->b28C != 0 && !(obj->pl->f7B0.w & 0x04000000)) {
                fn_8010A0D8(obj);
            }
            if (obj->b107D <= 0xFE) {
                obj->b107D++;
            }
            NuCameraTransformClip(&obj->pl->f5E0, &obj->v90, 1, NULL);
            GameObjectToCameraCode(obj);
        }
    }
    fn_800D2AF0();
    i = GetMenuID();
    if (lbl_8040AFB8 == 0 && lbl_8040AFAC == 0 && lbl_8040AFA8 == 0 && lbl_80409118 == 0 && i != 0x16 && i != 0x17
        && (*(s32 *)((s8 *)lbl_80409410 + 0x198) != 0x7B || fn_80078F68() == 0)) {
        s32 lost = -1;
        for (i = 0; i < 2; i++) {
            struct d197c_obj_s *p = (struct d197c_obj_s *)gPlayer1Pointer[i];
            if (p != NULL && p->b28F == 0 && p->pl->b7D5 == 0 && p->pl->b7DF != 0x24) {
                if (p->flagsF28 & 0x20) {
                    if (p->pl->f5E0 > -0.85f && p->pl->f5E0 < 0.85f && p->pl->f5E4 > -0.85f && p->pl->f5E4 < 0.85f) {
                        s32 j;
                        for (j = 0; j < 8; j++) {
                            struct d197c_obj_s *q = (struct d197c_obj_s *)gPlayer1Pointer[j];
                            if (q != NULL) {
                                q->flagsF28 &= ~0x20;
                            }
                        }
                    } else {
                        struct d197c_obj_s *p2 = (struct d197c_obj_s *)gPlayer1Pointer[i];
                        if (!(p2->pl->f770 >= 2.0f) && (p2->b28C != 0 || (!(p2->pl->f5E0 < -1.0f) && !(p2->pl->f5E0 > 1.0f) && !(p2->pl->f5E4 < -1.0f) && !(p2->pl->f5E4 > 1.0f)))) {
                            if ((p2->flagsF24 & 0xC) == 0) {
                                lbl_804099B0 = 0.01f;
                            }
                        }
                    }
                } else {
                    struct d197c_obj_s *p0 = (struct d197c_obj_s *)gPlayer1Pointer[0];
                    if (p0 != NULL && (p0->f20C.w & 0x01000000)) {
                        struct d197c_obj_s *p1 = (struct d197c_obj_s *)gPlayer1Pointer[1];
                        if (p1 != NULL && (p1->f20C.w & 0x01000000)) {
                            if (p->pl->f770 >= 2.0f || (p->b28C == 0 && (p->pl->f5E0 < -1.0f || p->pl->f5E0 > 1.0f || p->pl->f5E4 < -1.0f || p->pl->f5E4 > 1.0f))) {
                                lost = i;
                            }
                        }
                    }
                }
            }
        }
        if (lost != -1) {
            lbl_804099B0 = lbl_804099A8;
            DropOut(lost, 0);
            ((struct d197c_obj_s *)gPlayer1Pointer[lost])->flagsF28 |= 0x20;
        }
    }
    if (lbl_804097A8 != 0) {
        if (lbl_8040979C != NULL && lbl_804097A0 != NULL && lbl_8040979C != lbl_804097A0) {
            if ((lbl_8040979C->f20C.w & 0x80080000) == 0x80080000 && lbl_8040979C->b28F == 0 && !(lbl_8040979C->flagsF24 & 8)
                && (lbl_804097A0->f20C.w & 0x80080000) == 0x80080000 && lbl_804097A0->b28F == 0 && !(lbl_804097A0->flagsF24 & 8)
                && TagCode(lbl_8040979C, lbl_804097A0) != 0) {
                s16 id1;
                s16 id2;
                fn_8006DCD4("SwChar", &lbl_8040979C->v90);
                BlendGameCamera(MenuHeader, 0.5f, 0.0f);
                id1 = (gPlayer1Pointer[0] != NULL) ? ((struct d197c_obj_s *)gPlayer1Pointer[0])->s1074 : -1;
                id2 = (gPlayerPointers[0] != NULL) ? ((struct d197c_obj_s *)gPlayerPointers[0])->s1074 : -1;
                RememberPlayerIDs(0, id1, id2);
                NewTransfer(lbl_8040979C, lbl_804097A0);
                NewTransfer(lbl_804097A0, lbl_8040979C);
                lbl_8040979C->pl->f6F8 = 2.0f;
                lbl_804097A0->pl->f6F8 = 2.0f;
            }
        }
        lbl_8040979C = NULL;
        lbl_804097A0 = NULL;
        lbl_804097A4 = 0.0f;
        lbl_804097A8 = 0;
    } else if (lbl_804097A4 > 0.0f) {
        lbl_804097A4 -= lbl_80408E9C;
        if (lbl_804097A4 < 0.0f || lbl_8040979C == NULL || lbl_804097A0 == NULL
            || (lbl_8040979C->f20C.w & 0x80080000) != 0x80080000 || lbl_8040979C->b28F != 0 || (lbl_8040979C->flagsF24 & 8)
            || (lbl_804097A0->f20C.w & 0x80080000) != 0x80080000 || lbl_804097A0->b28F != 0 || (lbl_804097A0->flagsF24 & 8)) {
            lbl_8040979C = NULL;
            lbl_804097A0 = NULL;
            lbl_804097A4 = 0.0f;
            lbl_804097A8 = 0;
        }
    }
}

/* Retail .rodata 0x801A50D4..0x801A50D8 (stripped/unmatched pool). */
static const u32 unk_801A50D4[1] __attribute__((section(".rodata"))) = {
    0x3DCCCCCD,
};

#undef NuCameraTransformClip
#undef DropOut
#undef fn_8006DCD4
#undef BlendGameCamera
#undef UpdateLastSafePosition
#undef fn_800D2AF0
#undef GameObjectToCameraCode
#undef fn_80103D18

#define qrand ((s32 (*)(void))qrand)

s32 PodCollision(void *arg0, void *arg1) {
    s8 *a;
    s8 *b;
    s32 hit;

    hit = 0;
    a = *(s8 **)arg0;
    b = *(s8 **)arg1;
    if ((*(u64 *)((s8 *)arg0 + 0x200) & *(u64 *)((s8 *)arg1 + 0x1F8)) ||
        (*(u64 *)((s8 *)arg1 + 0x200) & *(u64 *)((s8 *)arg0 + 0x1F8))) {
        hit = 1;
    }
    *(u64 *)((s8 *)arg0 + 0x200) |= *(u64 *)((s8 *)arg1 + 0x1F8);
    *(u64 *)((s8 *)arg1 + 0x200) |= *(u64 *)((s8 *)arg0 + 0x1F8);
    if (hit == 0) {
        if (*(s32 *)(a + 0x20C) & 0x01000000) {
            NewBuzz(**(s32 **)(*(s8 **)(a + 0xEEC) + 0x61C), lbl_801A50D4[0]);
            if (*(s32 *)(b + 0xF28) & 0x400) {
                PodLoseSpeed(a, 1, 1);
                KillGameObject((s32)b, 2);
            } else {
                PodLoseSpeed(a, 0, 1);
            }
        }
        if (*(s32 *)(b + 0x20C) & 0x01000000) {
            NewBuzz(**(s32 **)(*(s8 **)(b + 0xEEC) + 0x61C), lbl_801A50D4[0]);
            if (*(s32 *)(a + 0xF28) & 0x400) {
                PodLoseSpeed(b, 1, 1);
                KillGameObject((s32)a, 2);
            } else {
                PodLoseSpeed(b, 0, 1);
            }
        }
        return 2;
    }
    if (*(s32 *)(a + 0x20C) & 0x01000000) {
        NewRumble(**(s32 **)(*(s8 **)(a + 0xEEC) + 0x61C), (f32)qrand() * lbl_801A50E0[0] * lbl_801A50E4[0]);
    }
    if (*(s32 *)(b + 0x20C) & 0x01000000) {
        NewRumble(**(s32 **)(*(s8 **)(b + 0xEEC) + 0x61C), (f32)qrand() * lbl_801A50E0[0] * lbl_801A50E4[0]);
    }
    return 1;
}

/* Retail .rodata 0x801A50E0..0x801A50E8 (pool of an assembly function). */
static const u32 unk_801A50E0[2] __attribute__((section(".rodata"))) = { 0x37800080, 0x3F333333 };

#undef qrand

void fn_800D2AF0(void) {
    void *objs[64];
    struct nuvec_s a[64];
    struct nuvec_s b[64];
    s32 n;
    s32 i;
    s8 *p;
    s8 *q;
    struct nuvec_s *pa;
    struct nuvec_s *pb;
    void **po;

    n = 0;
    if (lbl_80409410->unk19C == 10) {
        return;
    }
    pa = a;
    pb = b;
    po = objs;
    p = lbl_80409430;
    for (i = 0; i < lbl_8040B058; i++, p += 0x1098) {
        if ((*(u32 *)(p + 0x20C) & 0x80080000) == 0x80080000 && *(u8 *)(p + 0x28C) != 0 && *(u8 *)(p + 0x28F) == 0 &&
            *(u8 *)(p + 0x107D) > 1) {
            q = *(s8 **)(p + 0xEEC);
            if ((*(u8 *)(q + 0x7DF) != 0x24 || *(u8 *)(q + 0x7DB) != 1) && !(*(s32 *)(q + 0x7B0) & 0x04000000)) {
                n++;
                *pa++ = *(struct nuvec_s *)(p + 0x188);
                *pb++ = *(struct nuvec_s *)(p + 0x194);
                *po++ = p;
            }
        }
    }
    if (lbl_80409410->unk19C == 3) {
        APIObjectCollisions(n, objs, a, b, PodCollision);
    } else if (*(s32 *)((s8 *)lbl_80409410->unk1A8 + 4) & 0x20) {
        APIObjectCollisions(n, objs, a, b, APIObjectCollision);
    } else {
        APIObjectCollisions(n, objs, a, b, APIObjectCollision2D);
    }
}

void GetSurfaceInfo(void *arg0, s32 arg1, f32 farg0) {
    u32 idx;
    u32 raw;
    u8 v;
    struct fn_800D5420_mat_s *m;
    s8 *p = arg0;

    if (farg0 != 2000000.0f) {
        idx = fn_8005A5B0();
        raw = idx;
        if (idx > 0x1D) {
            idx = 0;
        }
        *(u8 *)(p + 0x107F) = 2;
        m = &lbl_801DCA34[idx];
        if (m->flags & 2) {
            *(f32 *)(p + 0x1040) = farg0;
        } else {
            *(f32 *)(p + 0x1040) = 2000000.0f;
        }
        *(s16 *)(p + 0x107A) = NewShadowOnPlatform();
    } else {
        idx = 0;
        *(f32 *)(p + 0x1040) = 2000000.0f;
        raw = 0;
        *(s16 *)(p + 0x107A) = -1;
        *(u8 *)(p + 0x107F) = 0;
    }
    if (arg1 != 0) {
        *(u8 *)(*(s8 **)(p + 0xEEC) + 0x7E7) = raw;
        *(u8 *)(p + 0x289) = idx;
        *(struct fn_800D2C5C_w3_s *)(p + 0xF48) = (*(f32 *)(p + 0x220) == 2000000.0f) ? lbl_801D597C : lbl_80348074;
    }
    if ((*(f32 *)(p + 0x224) = lbl_8040AE64) != 2000000.0f) {
        *(s8 *)(p + 0x287) = v = fn_8005A5E0();
        if (v > 6) {
            *(s8 *)(p + 0x287) = 0;
        }
        *(s8 *)(p + 0x287) &= ~0x20;
    } else {
        *(s8 *)(p + 0x287) = -1;
    }
    if ((*(f32 *)(p + 0x228) = lbl_8040AE68) != 2000000.0f) {
        *(s8 *)(p + 0x288) = v = fn_8005A5C8();
        if (v > 0x1D) {
            *(s8 *)(p + 0x288) = 0;
        }
    } else {
        *(s8 *)(p + 0x288) = -1;
    }
    if (lbl_80409410->unk198 == 0x5C && *(f32 *)(p + 0x1040) == 2000000.0f && *(f32 *)(p + 0x6C) < 11.0f) {
        *(f32 *)(p + 0x1040) = lbl_8040943C;
        *(u8 *)(p + 0x107F) = 3;
    }
}

/* Retail .rodata 0x801A50F0..0x801A50FC (stripped/unmatched pool). */
static const u32 unk_801A50F0[3] = {
    0, 0x3F800000, 0x41000000,
};

void GameObjectRotation(void *arg0, s32 arg1) {
    s16 temp_r0;
    s32 var_r30;
    u16 temp_r3;
    u16 temp_r3_2;
    u16 temp_r3_3;
    u16 temp_r3_4;
    u16 temp_r4;
    u16 temp_r4_2;
    u16 var_r30_2;
    u16 var_r4;
    void *temp_r9;

    temp_r0 = ((u32) (*(u32 *)((s8 *)(arg0) + (0x20C))) >> 0x1DU) & 1;
    if (temp_r0 == 0) {
        if (((*(f32 *)((s8 *)(arg0) + (0xF48))) == lbl_801A50F0[0]) && ((*(f32 *)((s8 *)(arg0) + (0xF4C))) == lbl_801A50F4[0]) && ((*(f32 *)((s8 *)(arg0) + (0xF50))) == lbl_801A50F0[0])) {
            (*(s16 *)((s8 *)(arg0) + (0x106E))) = temp_r0;
            (*(s16 *)((s8 *)(arg0) + (0x1070))) = temp_r0;
        } else {
            FindAnglesZX(arg0 + 0xF48, 0, 0);
            { u16 a = lbl_8040B05C; u16 b = lbl_8040B05E;
            (*(s16 *)((s8 *)(arg0) + (0x106E))) = a;
            (*(s16 *)((s8 *)(arg0) + (0x1070))) = b; }
        }
    }
    if (((s32) (*(u8 *)((s8 *)(arg0) + (0x285))) != 0) && (((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x64)))) + (4))) & 0x100) || ((temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC))), ((temp_r9 == NULL) == 0)) && ((s32) (*(u8 *)((s8 *)(temp_r9) + (0x7DF))) == 0x12)))) {
        var_r30 = 1;
    } else {
        var_r30 = 0;
    }
    if (arg1 == 1) {
        (*(u16 *)((s8 *)(arg0) + (0x106A))) = (u16) (*(s16 *)((s8 *)(arg0) + (0x106E)));
        (*(u16 *)((s8 *)(arg0) + (0x106C))) = (u16) (*(s16 *)((s8 *)(arg0) + (0x1070)));
        if (var_r30 != 0) {
            if ((*(f32 *)((s8 *)(arg0) + (0xF4C))) > NuCosApprox(0x2000)) {
                (*(u16 *)((s8 *)(arg0) + (0x27C))) = (u16) (*(s16 *)((s8 *)(arg0) + (0x106E)));
                (*(u16 *)((s8 *)(arg0) + (0x280))) = (u16) (*(s16 *)((s8 *)(arg0) + (0x1070)));
                return;
            }
            (*(u16 *)((s8 *)(arg0) + (0x280))) = 0U;
            (*(u16 *)((s8 *)(arg0) + (0x27C))) = 0U;
            return;
        }
        (*(u16 *)((s8 *)(arg0) + (0x280))) = (u16) var_r30;
        (*(u16 *)((s8 *)(arg0) + (0x27C))) = (u16) var_r30;
        return;
    } else if (arg1 == 2) {
        temp_r3 = (*(u16 *)((s8 *)(arg0) + (0x106A)));
        temp_r4 = (u16) (*(s16 *)((s8 *)(arg0) + (0x106E)));
        if ((s32) temp_r3 != (s32) temp_r4) {
            (*(u16 *)((s8 *)(arg0) + (0x106A))) = SeekRot((s32) temp_r3, (s32) temp_r4, lbl_801A50F8[0]);
        }
        temp_r3_2 = (*(u16 *)((s8 *)(arg0) + (0x106C)));
        temp_r4_2 = (u16) (*(s16 *)((s8 *)(arg0) + (0x1070)));
        if ((s32) temp_r3_2 != (s32) temp_r4_2) {
            (*(u16 *)((s8 *)(arg0) + (0x106C))) = SeekRot((s32) temp_r3_2, (s32) temp_r4_2, lbl_801A50F8[0]);
        }
        if (((s32) (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7E5))) != 1) && ((s32) (*(u8 *)((s8 *)(arg0) + (0x107E))) == 2)) {
            if ((var_r30 != 0) && ((*(f32 *)((s8 *)(arg0) + (0xF4C))) > NuCosApprox(0x2000))) {
                var_r4 = (u16) (*(s16 *)((s8 *)(arg0) + (0x106E)));
                var_r30_2 = (u16) (*(s16 *)((s8 *)(arg0) + (0x1070)));
            } else {
                var_r30_2 = 0;
                var_r4 = 0;
            }
            temp_r3_3 = (*(u16 *)((s8 *)(arg0) + (0x27C)));
            if ((s32) temp_r3_3 != (s32) var_r4) {
                (*(u16 *)((s8 *)(arg0) + (0x27C))) = SeekRot((s32) temp_r3_3, (s32) var_r4, lbl_801A50F8[0]);
            }
            temp_r3_4 = (*(u16 *)((s8 *)(arg0) + (0x280)));
            if ((s32) temp_r3_4 != (s32) var_r30_2) {
                (*(u16 *)((s8 *)(arg0) + (0x280))) = SeekRot((s32) temp_r3_4, (s32) var_r30_2, lbl_801A50F8[0]);
            }
        }
    }
}

void PlayDieSfx(void *);
extern s32 lbl_80409C98;
struct d3054_obj_s;
extern struct d3054_obj_s *lbl_8040B1B8;

struct d3054_f440_s {
    u32 pad0 : 12;
    u32 b19 : 1;
    u32 pad13 : 1;
    u32 b16_17 : 2;
    u32 pad16 : 16;
};

struct d3054_f24_s {
    u32 pad0 : 10;
    u32 b20_21 : 2;
    u32 pad12 : 20;
};

struct d3054_grp_sub_s {
    u8 pad0[0x2D];
    u8 mask;
    u8 pad2E[6];
};

struct d3054_grp_s {
    struct d3054_obj_s *leader;
    u8 pad4[3];
    u8 count;
    u8 stride;
    u8 pad9[3];
    struct d3054_obj_s **slots[16];
    u32 mask4C;
    u32 flags50;
    struct d3054_grp_sub_s subs[1];
};

struct d3054_obj_s {
    u8 pad0[0x6C];
    struct nuvec_s v6C;
    f32 f78;
    u8 pad7C[4];
    f32 f80;
    u8 pad84[0xC];
    struct nuvec_s v90;
    struct nuvec_s v9C;
    u8 padA8[0x1C4 - 0xA8];
    struct nuvec_s v1C4;
    u8 pad1D0[0x20C - 0x1D0];
    s32 flags20C;
    u8 pad210[0x284 - 0x210];
    s8 b284;
    u8 pad285[0x28F - 0x285];
    u8 b28F;
    u8 pad290[0x2A0 - 0x290];
    u8 unk2A0[0x2F4 - 0x2A0];
    s32 unk2F4;
    u8 pad2F8[4];
    s32 unk2FC;
    f32 f300;
    s32 unk304;
    u8 pad308[4];
    s32 unk30C;
    f32 f310;
    u8 pad314[4];
    u64 unk318;
    u8 pad320[0x390 - 0x320];
    struct d3054_grp_s *grp;
    u8 b394;
    u8 pad395;
    u8 b396;
    u8 pad397[0x440 - 0x397];
    struct d3054_f440_s f440;
    u8 pad444[0xEEC - 0x444];
    void *pl;
    u8 padEF0[0xC];
    s32 unkEFC;
    f32 fF00;
    u8 padF04[0x20];
    struct d3054_f24_s f24;
    u8 padF28[0x1034 - 0xF28];
    f32 f1034;
    f32 f1038;
    u8 pad103C[0x1074 - 0x103C];
    s16 s1074;
    u8 pad1076[0x1081 - 0x1076];
    u8 b1081;
    u8 pad1082[3];
    s8 b1085;
};

s32 KillGameObject(s32 arg0_i, s32 arg1) {
    struct d3054_obj_s *arg0 = (struct d3054_obj_s *)arg0_i;
    s32 sfx1;
    s32 sfx2;
    struct d3054_obj_s *other;

    if (*(s32 *)((s8 *)lbl_80409410 + 0x198) == 0x5A && lbl_804091F8 != 0 && arg0->s1074 == 0xE && arg0->b284 == -1) {
        if (*(s32 *)&arg0->f24 & 2) {
            KillParts(arg0, -1, -1, 1);
        }
    }
    sfx1 = -1;
    sfx2 = -1;
    if (arg1 != 5) {
        switch (arg0->s1074) {
        case 0x77:
        case 0x59:
        case 0x26:
            sfx1 = 0x1B;
            break;
        case 0x5E:
            sfx1 = 0x24;
            sfx2 = 0;
            break;
        case 0x78:
        case 0x22:
            sfx1 = 0x20;
            break;
        case 0x1F:
            sfx1 = 0xF;
            break;
        case 0x36:
            sfx1 = 0x1A;
            break;
        case 0x50:
            sfx1 = 0x21;
            break;
        case 0x52:
            sfx1 = 0x1F;
            break;
        case 0x4F:
            sfx1 = 0x22;
            break;
        case 0x5D:
            sfx1 = 0x2D;
            break;
        }
        if (*(u8 *)((s8 *)arg0->pl + 0x7D5) == 0) {
            PlayDieSfx(arg0);
        }
        if (arg0->flags20C & 0x01000000) {
            fn_800D4E70(arg0);
            if (*(s32 *)((s8 *)lbl_80409410 + 0x19C) == 3) {
                *(f32 *)((s8 *)arg0->pl + 0x708) = 0.0f;
            }
        }
        if (sfx1 != -1) {
            AddGameDebris(*(s32 *)((s8 *)lbl_80409410 + 0x1B8), sfx1, (s32)&arg0->v90);
        }
        if (sfx2 != -1) {
            AddPartDebris(*(s32 *)((s8 *)lbl_80409410 + 0x1BC), sfx2, (s32)&arg0->v90);
        }
    }
    *(u8 *)((s8 *)arg0->pl + 0x7D5) = 0;
    if (arg1 == 5) {
        arg1 = 3;
    }
    arg0->f78 = 0.0f;
    arg0->f80 = 0.0f;
    if (arg1 == 4) {
        arg1 = 3;
    }
    arg0->b28F = arg1;
    arg0->b1085 = 0;
    {
        void *pl = arg0->pl;
        s8 st = *(s8 *)((s8 *)pl + 0x7DF);
        if (st == 8 || *(u8 *)((s8 *)pl + 0x7CC) == 1) {
            *(s8 *)((s8 *)pl + 0x7B4) = 1;
        } else if (st == 7 || *(u8 *)((s8 *)pl + 0x7CC) == 2) {
            *(s8 *)((s8 *)pl + 0x7B4) = 0;
        }
    }
    ClearPlayerContext((s32)arg0);
    ResetPlayerContexts(arg0->pl);
    if (arg0->flags20C & 0x01000000) {
        BlendGameCamera((struct levels_fade_s *)MenuHeader, 1.0f, 0.0f);
        arg0->v9C = arg0->v1C4;
        arg0->v6C = arg0->v9C;
        GameObjectOrigin(arg0);
        AISysGetCharacterPathPos(*(void **)((s8 *)lbl_80409410 + 0x2E8), arg0, arg0->unk2A0, 0xFF, 1);
    }
    arg0->f1034 = 0.0f;
    if (arg0->b28F != 3) {
        arg0->b28F = 1;
    }
    if (arg0->b28F == 1) {
        arg0->v9C = arg0->v6C;
    }
    if (arg0->b28F == 3) {
        arg0->f1038 = 0.0f;
    } else {
        arg0->f1038 = 0.5f;
    }
    if (arg0->grp != NULL) {
        struct d3054_grp_s *grp = arg0->grp;
        u8 idx;
        grp->mask4C &= ~(u32)(1ULL << arg0->b394);
        grp = arg0->grp;
        idx = arg0->b396;
        { struct d3054_grp_sub_s *sub = &grp->subs[idx]; sub->mask &= ~(u32)(1ULL << (arg0->b394 - idx * grp->stride)); }
        if (arg0->grp->leader == arg0) {
            s32 i;
            arg0->grp->leader = NULL;
            if (arg0->grp->flags50 & 0x20000000) {
                for (i = arg0->grp->count - 1; i >= 0; i--) {
                    struct d3054_obj_s **slot = arg0->grp->slots[i];
                    if (slot != NULL) {
                        other = *slot;
                        if (arg0 != other && (other->flags20C & 0x80080000) == 0x80080000 && other->b28F == 0) {
                            arg0->grp->leader = other;
                            break;
                        }
                    }
                }
            } else {
                for (i = 0; i < arg0->grp->count; i++) {
                    struct d3054_obj_s **slot = arg0->grp->slots[i];
                    if (slot != NULL) {
                        other = *slot;
                        if (arg0 != other && (other->flags20C & 0x80080000) == 0x80080000 && other->b28F == 0) {
                            arg0->grp->leader = other;
                            goto done_leader;
                        }
                    }
                }
            }
            done_leader:;
        }
    }
    arg0->unk2F4 = 0;
    arg0->unk2FC = 0;
    arg0->f300 = 3.4028234e+38f;
    arg0->unk30C = 0;
    arg0->unk304 = 0;
    arg0->unkEFC = 0;
    arg0->f310 = 3.4028234e+38f;
    arg0->unk318 = 0;
    arg0->f440.b19 = 0;
    arg0->f440.b16_17 = 0;
    arg0->fF00 = 0.0f;
    arg0->f24.b20_21 = 0;
    arg0->b1081 = 0xFF;
    if ((arg0->flags20C & 0x01000000) && lbl_8040AFB8 != 0) {
        s32 cut;
        void *g = lbl_80409410;
        lbl_8040B1B8 = arg0;
        if (*(s32 *)((s8 *)g + 0x19C) == 3) {
            cut = (lbl_80409C98 != 0) ? 0x1F : 0x1E;
        } else if (*(s32 *)((s8 *)lbl_80409410 + 0x19C) == 0xA) {
            cut = 0x3A;
        } else if (*(s32 *)((s8 *)lbl_80409410 + 0x19C) == 0xD) {
            cut = 0x43;
        } else {
            cut = -1;
        }
        if (cut == -1 || NewCutScene(cut) == 0) {
            NewGameMode(lbl_8040AFF4);
            lbl_80408F2C = 1;
        }
        lbl_8040915C |= 0x67;
    } else if (arg0->b284 != -1 && (*(s32 *)((s8 *)lbl_80409410 + 0x19C) == 0x12 || (*(s32 *)((s8 *)lbl_80409410 + 0x198) == 0x5B && lbl_80409330 != 0))) {
        NewGameMode(lbl_8040AFF4);
        lbl_80409158 = 1;
        lbl_8040915C |= 0x77;
        lbl_80408F2C = 1;
        StoreProgressCoins((s32)lbl_80409410);
    }
    {
        s32 i;
        other = (struct d3054_obj_s *)lbl_80409430;
        for (i = 0; i < lbl_8040B058; i++, other = (struct d3054_obj_s *)((u8 *)other + 0x1098)) {
            if ((other->flags20C & 0x80080000) == 0x80080000 && other != arg0) {
                void *pl = other->pl;
                if (*(u8 *)((s8 *)pl + 0x7DF) == 0x1F) {
                    if (*(void **)((s8 *)pl + 0x678) == arg0) {
                        ReleaseForce(other, 0);
                    } else {
                        continue;
                    }
                }
                if (*(void **)((s8 *)other->pl + 0x678) == arg0) {
                    *(void **)((s8 *)other->pl + 0x678) = NULL;
                }
            }
        }
    }
    return 1;
}

void PlayerTakeHit(void *arg0) {
    u8 saved;
    void *p;

    if ((s8) (*(u8 *)((s8 *)(arg0) + (0x284))) == -1) {
        if ((*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0x60)))) + (0xC)))) + (0x10C))) != 0) {
            saved = (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7CB)));
            (*(s16 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7A6))) = (saved == 1) ? 0x44 : 0x43;
            ResetAnimPacket((s8 *)arg0 + 8, -1);
            ClearPlayerContext(arg0);
            ResetPlayerContexts((*(void **)((s8 *)(arg0) + (0xEEC))));
            (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF))) = 0x19;
            (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x714))) = AnimDuration((*(s16 *)((s8 *)(arg0) + (0x1074))), (*(s16 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7A6))), 0.0f, 0.0f, 1);
            p = (*(void **)((s8 *)(arg0) + (0xEEC)));
            if ((*(f32 *)((s8 *)(p) + (0x714))) <= 0.0f) {
                (*(f32 *)((s8 *)(p) + (0x714))) = 1.0f;
            }
            (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7CB))) = saved;
        } else if ((*(s32 *)((s8 *)(arg0) + (0xF24))) & 2) {
            /* do-while(0) (a macro in the original?) fixes the li r4/addi r3 order. */
            do { ResetAnimPacket((s8 *)arg0 + 8, -1); } while (0);
            ClearPlayerContext(arg0);
            ResetPlayerContexts((*(void **)((s8 *)(arg0) + (0xEEC))));
        }
    }
}

void GameObjectOrigin(void *arg0) {
    s8 *p = (s8 *)arg0;
    s8 *ctx;
    struct fn_800D3814_ctx_s *c;
    s8 i;
    f32 d1;
    f32 d2;
    f32 d3;
    f32 x;
    f32 y;
    f32 z;
    f32 pz;
    f32 ex;
    f32 px;
    f32 py;
    f32 ey;

    *(s32 *)(p + 0x208) |= 0x100;
    if (*(u8 *)(p + 0x107D) != 0) {
        i = *(s8 *)(p + 0x1087);
        if (i != -1 && *(s8 **)(p + 0x60) != NULL && (*(struct fn_800D3814_list_s **)(p + 0x60))->ptr[i] != 0
            && *(u8 *)(p + 0x290) != 0 && *(u8 *)(p + 0x28C) != 0) {
            c = *(struct fn_800D3814_ctx_s **)(p + 0xEEC);
            d1 = lbl_80408E9C;
            *(f32 *)(p + 0x90) = *(f32 *)(p + 0x84) * d1 + c->ent[i].pos.x;
            *(f32 *)(p + 0x94) = *(f32 *)(p + 0x88) * d1 + c->ent[i].pos.y
                + (*(f32 *)(p + 0x101C) + *(f32 *)(p + 0x1020)) * *(f32 *)(p + 0xB8) * 0.5f;
            *(f32 *)(p + 0x98) = *(f32 *)(p + 0x8C) * d1 + c->ent[i].pos.z;
            goto bounds;
        }
        if (*(u8 *)(p + 0x107D) != 0 && (ctx = *(s8 **)(p + 0xEEC)) != NULL && *(f32 *)(ctx + 0x6AC) == 1.0f
            && (i = *(s8 *)(*(s8 **)(*(s8 **)(p + 0x64) + 0x20) + 0xDC)) != -1
            && (*(struct fn_800D3814_list_s **)(p + 0x60))->ptr[i] != 0 && *(u8 *)(p + 0x290) != 0) {
            *(struct nuvec_s *)(p + 0x90) = ((struct fn_800D3814_ent_s *)(ctx + 0x1C4))[i].pos;
            goto bounds;
        }
    }
    d2 = lbl_80408E9C;
    *(s32 *)(p + 0x208) ^= 0x100;
    *(f32 *)(p + 0x90) = *(f32 *)(p + 0x84) * d2 + *(f32 *)(p + 0x6C);
    *(f32 *)(p + 0x94) = *(f32 *)(p + 0x88) * d2 + *(f32 *)(p + 0x70)
        + (*(f32 *)(p + 0x101C) + *(f32 *)(p + 0x1020)) * *(f32 *)(p + 0xB8) * 0.5f;
    *(f32 *)(p + 0x98) = *(f32 *)(p + 0x8C) * d2 + *(f32 *)(p + 0x74);
bounds:
    d3 = lbl_80408E9C;
    x = *(f32 *)(p + 0x84) * d3 + *(f32 *)(p + 0x6C);
    z = *(f32 *)(p + 0x8C) * d3 + *(f32 *)(p + 0x74);
    y = *(f32 *)(p + 0x88) * d3 + (*(f32 *)(p + 0x101C) * *(f32 *)(p + 0xB8) + *(f32 *)(p + 0x70));
    ex = *(f32 *)(p + 0x1EC);
    px = *(f32 *)(p + 0x90);
    pz = *(f32 *)(p + 0x98);
    py = *(f32 *)(p + 0x94);
    ey = *(f32 *)(p + 0x1F0);
    *(f32 *)(p + 0x188) = px - ex;
    *(f32 *)(p + 0x18C) = py - ey;
    *(f32 *)(p + 0x190) = pz - ex;
    *(f32 *)(p + 0x194) = px + ex;
    *(f32 *)(p + 0x198) = py + ey;
    *(f32 *)(p + 0x19C) = pz + ex;
    *(f32 *)(p + 0x1A0) = x;
    *(f32 *)(p + 0x1A4) = py + ey;
    *(f32 *)(p + 0x1A8) = z;
    *(f32 *)(p + 0x1AC) = x;
    *(f32 *)(p + 0x1B0) = py - ey;
    *(f32 *)(p + 0x1B4) = z;
    *(f32 *)(p + 0x1B8) = x;
    *(f32 *)(p + 0x1BC) = y;
    *(f32 *)(p + 0x1C0) = z;
    *(struct nuvec_s *)(p + 0x3A0) = *(struct nuvec_s *)(p + 0x1B8);
    *(f32 *)(p + 0x3A4) -= *(f32 *)(*(s8 **)(p + 0xEEC) + 0x738);
    if (*(f32 *)(p + 0x3A4) < *(f32 *)(p + 0x220) && *(f32 *)(p + 0x220) < *(f32 *)(p + 0x1BC) + *(f32 *)(p + 0xC4)) {
        *(f32 *)(p + 0x3A4) = *(f32 *)(p + 0x220);
    }
}

/* Retail .rodata 0x801A511C..0x801A5154 (stripped/unmatched pool). */
static const u32 unk_801A511C[14] = {
    0, 0x3F800000, 0, 0xC0A00000, 0, 0x43300000, 0x80000000, 0x37800080,
    0x40800000, 0x46800000, 0x46000000, 0x40A00000, 0x3F800000, 0x3DCCCCCD,
};

void GameObjectToCameraCode(void *arg0) {
    s8 *a = arg0;
    f32 x, hi, lo;
    s32 v;
    s8 *t;
    if (lbl_8040AFC4 != 0 && (x = *(f32 *)(a + 0x1048)) < (hi = *(f32 *)((s8 *)lbl_804093A8 + 0x84))) {
        lo = *(f32 *)((s8 *)lbl_804093A8 + 0x80);
        if (x > lo) {
            *(f32 *)(a + 0x1050) = lbl_801A5120[0] - (x - lo) / (hi - lo);
        } else {
            *(f32 *)(a + 0x1050) = lbl_801A5120[0];
        }
    } else {
        *(f32 *)(a + 0x1050) = lbl_801A511C[0];
    }
    if (lbl_8040AFC4 > 0 && *(s16 *)(a + 0x1074) != 0x75) {
        if (*(u8 *)(a + 0x28F) != 0
            && (v = *(s32 *)(*(s8 **)(*(s32 *)((s8 *)lbl_80408DF0 + 0x20) + **(s16 **)(a + 0x60) * 0x48 + 0x20) + 0xAC)) != 0) {
            *(s32 *)(a + 0x1060) = v;
        } else {
            x = *(f32 *)(a + 0x1048);
            t = *(s8 **)(*(s8 **)(a + 0x64) + 0x20);
            if (x > *(f32 *)(t + 0xB4)) {
                *(s32 *)(a + 0x1060) = *(s32 *)(t + 0xA8);
            } else if (x > *(f32 *)(t + 0xB0)) {
                *(s32 *)(a + 0x1060) = *(s32 *)(t + 0xA4);
            } else {
                *(s32 *)(a + 0x1060) = *(s32 *)(t + 0xA0);
            }
        }
        switch (*(s16 *)(a + 0x1074)) {
        case 0x71:
            if (*(s8 *)(a + 0x1085) <= 1) {
                *(s32 *)(a + 0x1060) &= ~0x10;
            }
            break;
        case 0x43:
            if (*(s32 *)(a + 0xF28) & 0x40000) {
                *(s32 *)(a + 0x1060) |= 0x20;
            } else {
                *(s32 *)(a + 0x1060) |= 0x40;
            }
            break;
        }
    }
}

extern int PlaySfx(char *name, NUVEC *position) asm("fn_8006DCD4");
extern int PlaySfxById(int sfx, NUVEC *position) asm("fn_8006DE5C");
extern int BODYGUARDHEADINDEX asm("lbl_80409444");
extern void KillParts_(GameObject_s *obj, int only, int without, int bounce) asm("KillParts");
extern void PlayerTakeHit_(GameObject_s *obj) asm("PlayerTakeHit");
extern GameCamera GameCam asm("MenuHeader");
extern void JudderGameCamera_(GameCamera *camera, float size, int kind, NUVEC *from) asm("JudderGameCamera");
extern int KillGameObject_(GameObject_s *obj, int how) asm("KillGameObject");
extern int NewCutScene_(int cut) asm("NewCutScene");
extern void NuSpecialSetVisibility_(NUHSPECIAL *handle, int visible) asm("NuSpecialSetVisibility");
extern int NuSpecialFind_(NUGSCENE *scene, NUHSPECIAL *handle, char *name, int warn) asm("NuSpecialFind");
extern int new_level asm("lbl_804093B0");
extern int FreePlay asm("lbl_804091F8");
extern int grab_screen_image asm("lbl_80408F2C");
extern AIMESSAGESYS_s *aimessagesys asm("lbl_80408F58");
extern AIMESSAGE_s *CheckAIMessage_(AIMESSAGESYS_s *messages, char *name, AIMESSAGE_s *message) asm("CheckAIMessage");
extern int Level asm("lbl_804093AC");
extern void AddCoins(int count, int hearts, NUVEC *position, NUVEC *direction, float unused, int player, float speed,
    float floor, GameObject_s *target, int random) asm("fn_8013CBAC");
extern int VehicleArea asm("lbl_8040AFB8");
extern int ReleaseHearts_(void) asm("ReleaseHearts");
extern float builduptime asm("lbl_8040B1BC");
extern float DrawBuildUpTime asm("lbl_8040B1C4");
extern float BuildUpScale asm("lbl_8040B1C0");
extern CHEAT_s Cheat[10] asm("lbl_801D5994");
extern void ReleaseForce_(GameObject_s *obj, int unused) asm("ReleaseForce");
extern void CancelHint_(void) asm("CancelHint");
extern int CurrentHintId_(void) asm("CurrentHintId");
extern HINT_s *FindHint_(int hint) asm("FindHint");
extern GameObject_s *player2 asm("lbl_80409008");
extern void AIScriptProcess(aisys_s *system, struct APIOBJECT_s *object, AIPACKET_s *packet,
    AISCRIPTPROCESS_s *processor, float time);
extern int AIScriptSetStateByName_(AISCRIPTPROCESS_s *processor, char *name) asm("AIScriptSetStateByName");
extern struct GAMEPAD_s *ViewCamGetGamePad(void) asm("fn_800AFF48");
extern int MiniCutCam asm("lbl_8040AFA8");
extern void AlertSurroundingCreatures_(GameObject_s *obj, NUVEC *pos) asm("AlertSurroundingCreatures");
extern int objhitobj_nohurtsfx asm("lbl_80409448");
extern void NewBuzz_(NUPAD *pad, float time) asm("NewBuzz");
extern void NewRumble_(NUPAD *pad, float amount) asm("NewRumble");
extern HINT_s HintData[] asm("lbl_801DCB5C");
extern GAMESAVE Game asm("lbl_803E0298");

static inline void TakeHitRumble_(GameObject_s *obj, float rumble) {
    NewRumble_(obj->packet->controller->pad, rumble);
    NewBuzz_(obj->packet->controller->pad, 0.1f);
}

static inline int LoseCoins_(GameObject_s *obj, int how) {
    int coins;

    if (Cheat[CHEAT_INVINCIBLE].on) {
        return 0;
    }
    switch (how) {
    case LOSS_KILLED:
        coins = 2000;
        break;
    case LOSS_FELL:
        coins = 1000;
        break;
    default:
        coins = 0;
        break;
    }
    if (coins > obj->packet->coins.total) {
        coins = obj->packet->coins.total;
        obj->packet->coins.total = 0;
    } else {
        obj->packet->coins.total -= coins;
    }
    if (coins > 0) {
        coins -= coins % 10;
    }
    return coins;
}

static inline void set_hint_done(HINT_s *hint) {
    Game.hints[(hint - HintData) / 32] |= 1 << ((hint - HintData) & 31);
}

int ObjHitObj(GameObject_s *by, GameObject_s *obj, int hurt) {
    NUHSPECIAL special;
    char name[0x10];
    HINT_s *hint;
    AIMESSAGE_s *message;
    NUVEC *place;
    int result = OBJHIT_NONE;
    int silent = objhitobj_nohurtsfx;
    int left;
    int coins;
    int extra;
    int i;

    objhitobj_nohurtsfx = 0;
    if (by) {
        if (!by->api.exists) {
            by = 0;
        }
        if (by && IS_PLAYER(by)) {
            AlertSurroundingCreatures_(by, &by->api.middle);
        }
    }
    if (hurt > 0 || hurt == -1) {
        obj->was_hit = 1;
    }

    if (by && !IS_PLAYER(by) && !IS_PLAYER(obj) && Level != LEVEL_MAP) {
        hurt = 0;
    } else if (MiniCutCam && IS_PLAYER(obj)) {
        hurt = 0;
    } else if (obj->packet->controller == ViewCamGetGamePad()) {
        hurt = 0;
    }
    if (AIScriptSetStateByName_(&obj->ai, "TakenHit")) {
        AIScriptProcess(WORLD->aisys, &obj->api, &obj->ai, &obj->ai, FRAMETIME);
    }
    if (by && by->character_id == CHAR_BODYGUARD) {
        PlaySfx("Grv_GuardImpact", &obj->api.middle);
    } else {
        PlaySfx("SaberSmack01", &obj->api.middle);
    }
    place = &obj->api.middle;

    if (obj->invulnerable_time > 0.0f || obj->invulnerable) {
        if (obj->take_hit_anim) {
            PlayerTakeHit_(obj);
        }
    } else if (obj->packet->context == CONTEXT_TAKEHIT) {
        obj->invulnerable_time = 2.0f;
    } else if (hurt == -1 || obj->hit_time <= 0.0f || (by && IS_PLAYER(by))) {
        if (!player2 && obj->packet->context == CONTEXT_FORCEFREEZE) {
            hint = FindHint_(HINT_FORCEFREEZE);
            if (hint) {
                set_hint_done(hint);
            }
            if (CurrentHintId_() == HINT_FORCEFREEZE) {
                CancelHint_();
            }
        }
        ReleaseForce_(obj, 1);

        if (hurt != -1 && (!obj->hit_points || (IS_PLAYER(obj) && Cheat[CHEAT_INVINCIBLE].on))) {
            obj->hit_time = 0.4f;
            obj->packet->hit_side = 0;
            PlayerTakeHit_(obj);
            if (IS_PLAYER(obj)) {
                TakeHitRumble_(obj, 0.666f);
            }
        } else {
            if (hurt == -1) {
                left = 0;
            } else {
                left = obj->hit_points - hurt;
            }

            if (left <= 0 && !obj->boss) {
                obj->hit_points = 0;
                extra = 0;
                if (obj->api.player_number != -1) {
                    if (IS_PLAYER(obj) && obj->packet->coins.total > 0) {
                        coins = LoseCoins_(obj, LOSS_KILLED);
                    } else {
                        coins = 0;
                    }
                    if (IS_PLAYER(obj)) {
                        BuildUpScale = 1.5f;
                        DrawBuildUpTime = 1.0f;
                        builduptime = 1.0f;
                    }
                } else {
                    coins = obj->api.character->game->coin_value;
                    extra = ReleaseHearts_();
                }
                if ((coins > 0 || extra) && (!VehicleArea || obj->api.player_number == -1)) {
                    AddCoins(coins, extra, place, 0, 2.0f, by ? by->api.player_number : -1, 1.0f, NO_GROUND, by, 1);
                }
                if (!obj->cant_die) {

                    if (Level == LEVEL_VADER_C && (message = CheckAIMessage_(aimessagesys, "FinalFight", 0)) != 0
                        && message->value == 1.0f
                        && (!by || IS_PLAYER(by))) {
                        grab_screen_image = 1;
                        if (FreePlay) {
                            new_level = LEVEL_VADER_STATUS;
                        } else {
                            for (i = 1; i < 12; i++) {
                                sprintf(name, "rock%d", i);
                                if (NuSpecialFind_(WORLD->scene, &special, name, 1)) {
                                    NuSpecialSetVisibility_(&special, 0);
                                }
                            }
                            if (by && by->character_id == CHAR_OBIWANKENOBI_EP3
                                && obj->character_id == CHAR_ANAKIN_JEDI) {
                                NewCutScene_(CUT_EP3_DARTHVADER_OUTRO2);
                            } else {
                                NewCutScene_(CUT_EP3_DARTHVADER_OUTRO1);
                            }
                        }
                        return 0;
                    }
                    KillParts_(obj, -1, obj->character_id == CHAR_BODYGUARD ? BODYGUARDHEADINDEX : -1, 1);
                    KillGameObject_(obj, DEATH_AT_ONCE);
                }
                if (IS_PLAYER(obj)) {
                    JudderGameCamera_(&GameCam, 0.2f, 0, 0);
                }
                result = OBJHIT_KILLED;
            } else {

                if (IS_PLAYER(obj)) {
                    TakeHitRumble_(obj, 0.666f);
                }
                obj->hit_points = left;
                obj->hit_time = 0.4f;
                obj->packet->hit_side = 0;
                result = OBJHIT_HURT;
                PlayerTakeHit_(obj);
                if (obj->api.player_number != -1 && hurt > 0) {
                    obj->packet->hearts -= hurt;
                    if (obj->packet->hearts < 1) {
                        obj->packet->hearts = 1;
                    }
                }

                if (obj->character_id == CHAR_BODYGUARD && obj->hit_points == 1) {
                    KillParts_(obj, BODYGUARDHEADINDEX, -1, 1);
                } else if (obj->character_id == CHAR_BATTLE_DROID_COMMANDER && obj->hit_points == 1) {
                    PlaySfx("Drd_UhOh", place);
                }
            }
        }

        if (!silent && result != OBJHIT_KILLED) {
            if (obj->api.character->game->sfx_hurt != -1) {
                PlaySfxById(obj->api.character->game->sfx_hurt, place);
            } else if (obj->api.character->flags & CDATA_POD) {
                PlaySfx("PodX_Collide", place);
            } else if (obj->api.character->game->variant == VARIANT_PADME) {
                PlaySfx("Ami_Hurt", place);
            } else if (obj->api.character->game->variant == VARIANT_OBIWANKENOBI) {
                PlaySfx("Obi_Hurt", place);
            } else if (obj->api.character->flags & CDATA_ASTROMECH) {
                PlaySfx("R2Panic", place);
            }
        }
    }
    return result;
}

/* Retail .rodata 0x801A51F4..0x801A5210 (stripped/unmatched pool). */
static const u32 unk_801A51F4[7] = { 0x4444656B, 0x61466C69, 0x636B6572, 0, 0x4444656B, 0x61486974, 0 };

void ObjHitShield(void *obj, void *pl, s32 dmg) {
    s8 *p;
    f32 k;
    s32 hp;
    f32 a;
    f32 b;

    if (obj != NULL && *(s32 *)((s8 *)obj + 0x20C) >= 0) {
        obj = NULL;
    }
    p = *(s8 **)((s8 *)pl + 0xEEC);
    if (*(f32 *)(p + 0x6AC) == 1.0f && *(f32 *)(p + 0x6B0) > 0.0f && obj != NULL &&
        !(*(s32 *)((s8 *)obj + 0x20C) & 0x01000000)) {
        dmg = 0;
    }
    if (obj != NULL) {
        if (*(s32 *)((s8 *)obj + 0x20C) & 0x01000000) {
            AlertSurroundingCreatures(obj, (s8 *)obj + 0x90);
        }
    }
    if (obj != NULL && *(s16 *)((s8 *)obj + 0x1074) == 0x71) {
        fn_8006DCD4(lbl_801A5160, (s32)((s8 *)pl + 0x90));
    } else {
        fn_8006DCD4(lbl_801A5170, (s32)((s8 *)pl + 0x90));
    }
    if (lbl_8040AFA8 != 0 && (*(s32 *)((s8 *)pl + 0x20C) & 0x01000000)) {
        dmg = 0;
    }
    if (*(u8 *)(*(s8 **)((s8 *)pl + 0xEEC) + 0x7D6) != 0 && dmg > 0) {
        if ((*(s32 *)((s8 *)pl + 0x20C) & 0x01000000) && gExtrasFlags[0] != 0) {
            dmg = 0;
        }
        hp = *(u8 *)(*(s8 **)((s8 *)pl + 0xEEC) + 0x7D6) - dmg;
        if (hp <= 0) {
            fn_8006DCD4(lbl_801A51F4, (s32)((s8 *)pl + 0x90));
            *(f32 *)(*(s8 **)((s8 *)pl + 0xEEC) + 0x6B0) = 0.5f;
            *(u8 *)(*(s8 **)((s8 *)pl + 0xEEC) + 0x7D6) = 0;
            a = 0.8f;
            *(f32 *)(*(s8 **)((s8 *)pl + 0xEEC) + 0x6AC) = 0.0f;
            b = 0.3f;
        } else {
            fn_8006DCD4(lbl_801A5204, (s32)((s8 *)pl + 0x90));
            a = 0.5f;
            b = 0.0f;
            *(u8 *)(*(s8 **)((s8 *)pl + 0xEEC) + 0x7D6) = hp;
            *(f32 *)(*(s8 **)((s8 *)pl + 0xEEC) + 0x6B0) = lbl_8040972C;
        }
        if (obj != NULL) {
            k = 0.0f;
            if (a > k) {
                NewRumble(**(s32 **)(*(s8 **)((s8 *)obj + 0xEEC) + 0x61C), a);
            }
            if (b > k) {
                NewRumble(**(s32 **)(*(s8 **)((s8 *)obj + 0xEEC) + 0x61C), b);
            }
        }
    } else if (obj != NULL) {
        NewBuzz(**(s32 **)(*(s8 **)((s8 *)obj + 0xEEC) + 0x61C), 0.1f);
    }
}

void *TargetGameObject(void *arg0, s32 arg1, struct nuvec_s *arg2, f32 farg0) {
    struct nuvec_s sp8;
    s32 ang;
    f32 d;
    f32 dot;
    f32 best;
    s32 i;
    void *found;
    s8 *o;

    found = NULL;
    best = 100000000.0f;
    o = lbl_80409430;
    for (i = 0; i < lbl_8040B058; i++, o += 0x1098) {
        if (o != arg0 && (*(s32 *)(o + 0x20C) & 0x80000) && *(u8 *)(o + 0x28F) == 0 && *(u8 *)(o + 0x28C) != 0 &&
            (*(s32 *)((s8 *)arg0 + 0x208) & 1) != (*(s32 *)(o + 0x208) & 1) &&
            ((u32)((*(struct fn_800D4A50_mask_s **)((s8 *)lbl_80409410 + 0x2E0))->mask[*(u8 *)((s8 *)arg0 + 0x291)] >> *(u8 *)(o + 0x291)) & 1)) {
            d = fn_8000CD08(o + 0x90, arg1, &sp8);
            if (d < farg0) {
                NuVecNorm(&sp8, &sp8);
                dot = NuVecDot(&sp8, arg2);
                if (*(u8 *)(*(s8 **)(*(s8 **)((s8 *)arg0 + 0x64) + 0x20) + 0xE5) == 8) {
                    ang = 0x4000;
                } else if (d < 0.25f) {
                    ang = 0x38E3;
                } else if (d < 1.0f) {
                    ang = 0x238E;
                } else {
                    ang = 0xE38;
                }
                if (dot > NuCosApprox(ang) && d < best) {
                    best = d;
                    found = o;
                }
            }
        }
    }
    return found;
}

/* Retail .rodata 0x801A5234..0x801A5254 (stripped/unmatched pool). */
static const u32 unk_801A5234[8] = {
    0x3F800000, 0x49F42400, 0x3F800000, 0x3F800000, 0x3F000000, 0x3DCCCCCD, 0x3F333333, 0x3DCCCCCD,
};

void DumpCharacterModels(s32 arg0) {
    s32 var_r30;
    s32 var_r31;
    void *var_r9;

    if (arg0 == 0) {
        var_r31 = (*(s32 *)((s8 *)(lbl_80408DF0) + (0xC)));
    } else {
        var_r31 = 0;
    }
    var_r9 = lbl_80408DF0;
    if (var_r31 < (s32) (*(s32 *)((s8 *)(var_r9) + (0x10)))) {
        var_r30 = var_r31 * 0x54;
        do {
            if ((s32) (*(s32 *)((s8 *)((var_r30 + (*(s32 *)((s8 *)(var_r9) + (0x18))))) + (4))) != 0) {
                fn_8002B3A0((*(s32 *)((s8 *)((var_r30 + (*(s32 *)((s8 *)(var_r9) + (0x18))))) + (4))));
            }
            var_r9 = lbl_80408DF0;
            var_r31 += 1;
            var_r30 += 0x54;
        } while (var_r31 < (s32) (*(s32 *)((s8 *)(var_r9) + (0x10))));
    }
}

void ClearGameObjects(void) {
    memset(lbl_80409430, 0, 0x42600);
    APIObjectDestroyAll((*(s32 *)((s8 *)(lbl_80409410) + (0x2E0))));
    lbl_8040B058 = 0;
}

void GameObjectDimensions(void *arg0) {
    f32 f;
    s8 idx;
    void *t;
    void *q;
    if (*(u8 *)((s8 *)arg0 + 0x107D) != 0) {
        t = *(void **)((s8 *)arg0 + 0xEEC);
        if (t != NULL && *(f32 *)((s8 *)t + 0x6AC) == lbl_801A523C[0]) {
            q = *(void **)((s8 *)*(void **)((s8 *)arg0 + 0x64) + 0x20);
            idx = *(s8 *)((s8 *)q + 0xDC);
            if (idx != -1 && (*(D4Tbl **)((s8 *)arg0 + 0x60))->a[idx] != 0
                && *(u8 *)((s8 *)arg0 + 0x290) != 0) {
                f = *(f32 *)((s8 *)arg0 + 0x1024) * *(f32 *)((s8 *)q + 0x6C);
                *(f32 *)((s8 *)arg0 + 0x1F0) = f;
                *(f32 *)((s8 *)arg0 + 0x1EC) = f;
                return;
            }
        }
    }
    *(f32 *)((s8 *)arg0 + 0x1EC) = *(f32 *)((s8 *)arg0 + 0xBC);
    *(f32 *)((s8 *)arg0 + 0x1F0) = *(f32 *)((s8 *)arg0 + 0xC0);
}

void ScaleGameObject(void *arg0) {
    f32 scale;
    f32 w;

    scale = *(f32 *)((s8 *)arg0 + 0xB8);
    w = *(f32 *)((s8 *)arg0 + 0x1028) * scale;
    *(f32 *)((s8 *)arg0 + 0xB4) = *(f32 *)((s8 *)(*(void **)((s8 *)arg0 + 0x64)) + 0x28) * scale;
    *(f32 *)((s8 *)arg0 + 0xBC) = w;
    *(f32 *)((s8 *)arg0 + 0xC0) = w * *(f32 *)((s8 *)arg0 + 0x1030);
    *(f32 *)((s8 *)arg0 + 0xC4) = (*(f32 *)((s8 *)arg0 + 0x1018) - *(f32 *)((s8 *)arg0 + 0x1014)) * *(f32 *)((s8 *)arg0 + 0x1024);
}

void CloseGameObjects(void) {
    s32 i;
    void *p;

    for (i = 0; i < lbl_8040B058; i++) {
        p = (void *)(i * 0x1098 + (s32)lbl_80409430);
        if (*(s32 *)((s8 *)p + 0x20C) < 0) {
            RemoveGameObject(p);
        }
    }
    if (lbl_804093C8 == -1 || lbl_804093C8 != lbl_8040AF98) {
        for (i = *(s32 *)((s8 *)lbl_80408DF0 + 0xC); i < *(s32 *)((s8 *)lbl_80408DF0 + 0x10); i++) {
            s32 h = *(s32 *)(*(s8 **)((s8 *)lbl_80408DF0 + 0x18) + i * 0x54 + 4);
            if (h != 0) {
                fn_8002B3A0(h);
            }
        }
    }
}

void fn_800D4E70(void *arg0) {
    NewRumble(**(s32 **)(*(s8 **)((s8 *)arg0 + 0xEEC) + 0x61C), lbl_801A5240[0]);
    NewBuzz(**(s32 **)(*(s8 **)((s8 *)arg0 + 0xEEC) + 0x61C), lbl_801A5244[0]);
}

void TakeHitRumble(void *arg0, f32 arg1) {
    NewRumble(**(s32 **)(*(s8 **)((s8 *)arg0 + 0xEEC) + 0x61C), arg1);
    NewBuzz(**(s32 **)(*(s8 **)((s8 *)arg0 + 0xEEC) + 0x61C), lbl_801A5248[0]);
}

void KillRumble(void *arg0) {
    NewRumble(**(s32 **)(*(s8 **)((s8 *)arg0 + 0xEEC) + 0x61C), lbl_801A524C[0]);
    NewBuzz(**(s32 **)(*(s8 **)((s8 *)arg0 + 0xEEC) + 0x61C), lbl_801A5250[0]);
}

s32 KillPlayer(void *arg0, s32 arg1, s32 arg2) {
    if (*(u8 *)((s8 *)arg0 + 0x28F) != 0) {
        return 0;
    }
    if (arg2 != 0) {
        *(f32 *)((s8 *)arg0 + 0x102C) = 0.0f;
    } else if (*(f32 *)((s8 *)arg0 + 0x102C) > 0.0f) {
        return 0;
    }
    return KillGameObject((s32)arg0, arg1);
}

/* Retail .rodata 0x801A5258..0x801A525C (pool of an assembly function). */
static const u32 unk_801A5258[1] __attribute__((section(".rodata"))) = { 0x3DCCCCCD };

void DeactivatePlayer(void *arg0, f32 farg0) {
    f32 temp_f31;
    void *temp_r9;

    temp_r9 = (*(void **)((s8 *)(arg0) + (0xEEC)));
    if ((s32) (*(u8 *)((s8 *)(temp_r9) + (0x7DF))) != 0x1B) {
        temp_f31 = (*(f32 *)((s8 *)(temp_r9) + (0x6AC)));
        ClearPlayerContext(arg0);
        ResetPlayerContexts((*(void **)((s8 *)(arg0) + (0xEEC))));
        (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x6AC))) = temp_f31;
        (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF))) = 0x1BU;
        (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x714))) = farg0;
        (*(s16 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7A6))) = 0x47;
        if ((u32) ((*(u16 *)((s8 *)(arg0) + (0x1074))) - 0x1D) <= 1U) {
            SetProtocolDroidDeactivatedAction(arg0);
        }
        NewBuzz(*(*(s32 **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C))), lbl_801A5258[0]);
    }
}

void GetTopBot(void *arg0) {
    f32 temp_f11;
    f32 temp_f12;

    temp_f12 = (*(f32 *)((s8 *)(arg0) + (0x1014)));
    temp_f11 = (*(f32 *)((s8 *)(arg0) + (0x1018)));
    (*(f32 *)((s8 *)(arg0) + (0x101C))) = temp_f12;
    (*(f32 *)((s8 *)(arg0) + (0x1020))) = temp_f11;
    (*(f32 *)((s8 *)(arg0) + (0x1030))) = (f32) ((temp_f11 - temp_f12) / (2.0f * (*(f32 *)((s8 *)(arg0) + (0x1028)))));
}

void FindPlayerAndSetWeapon(s32 arg0, s8 arg1) {
    s8 *found;

    found = fn_800D50B8_find(arg0);
    if (found != NULL) {
        *(s8 *)(*(s8 **)(found + 0xEEC) + 0x7B4) = arg1;
        if (arg1 != 0) {
            *(f32 *)(*(s8 **)(found + 0xEEC) + 0x6BC) = 1.0f;
            if (!(*(s32 *)(found + 0x20C) & 0x01000000)) {
                *(f32 *)(found + 0xF08) = lbl_804099A4;
            }
        } else {
            *(f32 *)(*(s8 **)(found + 0xEEC) + 0x6BC) = 0.0f;
        }
    }
}

static const u32 unk_801A5264[1] __attribute__((section(".rodata"))) = { 0x4CBEBC20 };

/* Retail .rodata 0x801A5268..0x801A52CC (stripped/unmatched pool). */
static const u32 unk_801A5268[6] = {
    0x49F42400, 0x3E666666, 0x3CCCCCCD, 0, 0, 0,
};

s32 FindGameObject(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s8 *p;

    p = lbl_80409430;
    for (i = 0; i < lbl_8040B058; i++, p += 0x1098) {
        if ((*(s32 *)(p + 0x20C) & 0x80080000) == 0x80080000
            && (arg1 == 0 || (*(s32 *)(p + 0x208) & arg1) == arg1)
            && (arg0 == -1 || *(s16 *)(p + 0x1074) == arg0)
            && (arg2 != 0 || *(u8 *)(p + 0x28F) == 0)) {
            return (s32)p;
        }
    }
    return 0;
}

s32 GameObjectNearFloor(void *arg0, f32 *arg1) {
    f32 temp_f10;
    f32 temp_f13;
    f32 var_f11;

    temp_f10 = (*(f32 *)((s8 *)(arg0) + (0x220)));
    if (temp_f10 != lbl_801A5268[0]) {
        var_f11 = ((*(f32 *)((s8 *)(arg0) + (0xBC))) / lbl_801A526C[0]) * lbl_801A5270[0];
        if (var_f11 < lbl_801A5270[0]) {
            var_f11 = lbl_801A5270[0];
        }
        temp_f13 = (((*(f32 *)((s8 *)(arg0) + (0x101C))) * (*(f32 *)((s8 *)(arg0) + (0xB8)))) + (*(f32 *)((s8 *)(arg0) + (0x70)))) - temp_f10;
        if (arg1 != NULL) {
            *arg1 = temp_f13;
        }
        if (temp_f13 < var_f11) {
            return 1;
        }
        /* Duplicate return node #9. Try simplifying control flow for better match */
        goto done;
    }
    if (arg1 != NULL) {
        *arg1 = lbl_801A5268[0];
    }
done:
    return 0;
}

void GameObjectToCameraDistances(void) {
    struct fn_800D5264_vec_s pos;
    s32 i;
    s8 *p;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 d2;

    pos = ((struct fn_800D5264_cam_s *)MenuHeader)->pos;
    p = lbl_80409430;
    for (i = 0; i < lbl_8040B058; i++, p += 0x1098) {
        if ((*(s32 *)(p + 0x20C) & 0x80080000) == 0x80080000) {
            dx = pos.x - *(f32 *)(p + 0x6C);
            dy = pos.y - *(f32 *)(p + 0x70);
            dz = pos.z - *(f32 *)(p + 0x74);
            d2 = dx * dx + dy * dy + dz * dz;
            *(f32 *)(p + 0x104C) = d2;
            *(f32 *)(p + 0x1048) = NuFsqrt(d2);
        }
    }
}

void InstantKillParts(void *arg0, s32 arg1) {
    s32 v;
    v = -1;
    if (*(s16 *)((s8 *)arg0 + 0x1074) == 0x71 && *(s8 *)((s8 *)arg0 + 0x1085) <= 1) {
        v = lbl_80409444;
    }
    KillParts(arg0, -1, v, arg1);
}

s32 LoseCoins(void *arg0, s32 arg1) {
    s32 amount;
    u32 have;
    void *p;

    if (gExtrasFlags[0] != 0) {
        return 0;
    }
    switch (arg1) {
    case 1:
        amount = 2000;
        break;
    case 2:
        amount = 1000;
        break;
    default:
        amount = 0;
        break;
    }
    p = *(void **)((s8 *)arg0 + 0xEEC);
    have = *(u32 *)((s8 *)p + 0x140);
    if ((u32)amount > have) {
        *(u32 *)((s8 *)p + 0x140) = 0;
        amount = have;
    } else {
        *(u32 *)((s8 *)p + 0x140) = have - amount;
    }
    if (amount > 0) {
        amount = (amount / 10) * 10;
    }
    return amount;
}

s32 CannotKill(void *arg0) {
    return ((*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x7DF))) ^ 0x24) == 0;
}

void InitSurfaceInfo(void) {
    s32 i;

    lbl_8040B1B4 = 0;
    lbl_8040B1B6 = 0;
    for (i = 0; i < 30; i++) {
        struct fn_800D5420_mat_s *m = &lbl_801DCA34[i];
        u16 flags = m->flags;
        u16 bit = 1 << i;
        if (flags & 4) {
            lbl_8040B1B4 |= bit;
        } else {
            lbl_8040B1B6 |= bit;
        }
    }
}

void CreatureCrate_Stop(void *arg0) {
    s8 *crate;
    s16 debris;
    s32 type;

    crate = *(s8 **)((s8 *)arg0 + 0xD4);
    if (crate != NULL) {
        debris = FindGameDebris(lbl_80408F74, lbl_801A5028);
        if (debris != -1) {
            AddGameDebris(lbl_80409410->unk1B8, debris, (s32)((s8 *)arg0 + 0x30));
        }
        type = PARTLookupType(lbl_801A5034);
        if (type != -1) {
            fn_80074D14(type, (s8 *)arg0 + 0x30, 1);
        }
        *(u8 *)(crate + 0x40C) = 2;
        *(s32 *)(crate + 0x20C) |= 0x80000;
        fn_8006DCD4(lbl_801A5040, (s32)((s8 *)arg0 + 0x30));
    }
}

void fn_800D5530(void *arg0, f32 farg0) {
    f32 lim = lbl_801A5274[0];
    f32 v = *(f32 *)((s8 *)arg0 + 0x1EC) - farg0;
    *(f32 *)((s8 *)arg0 + 0x1EC) = v;
    if (v <= lim) {
        *(s32 *)((s8 *)arg0 + 0x198) = 0;
        *(s32 *)((s8 *)arg0 + 0x1B8) = 0;
    }
}

s32 fn_800D5560(void *arg0) { f32 c = lbl_801A5278[0]; s32 r = 0; if (!(*(f32 *)((s8 *)arg0 + 0x1EC) > c)) r = 1; return r; }

#define UpdateRumble ((s32 (*)(s32 *))UpdateRumble)

#undef UpdateRumble
