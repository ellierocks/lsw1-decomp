#include "game/levels.h"

#include "numath/VuMath.h"

#include "lsw/aiscript.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/game_obj.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/gamemaths.h"
#include "lsw/main.h"
#include "lsw/nudlisttypes.h"
#include "lsw/panel.h"
#include "lsw/text.h"
#include "lsw/text3d.h"
#include "lsw/texts.h"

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

void DrawPlayerIcon(s32, f32, f32, f32, f32, s32, f32, f32, s32);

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

void DrawStats(int paused);

void CoinTotal_Draw(int total, float y, float size, int store, float opacity);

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

#define qrand ((s32 (*)(void))qrand)

#undef qrand

void fn_800D5580(void) {
    f32 x;
    f32 y;

    if (*(s32 *)((s8 *)lbl_80409410 + 0x784) != 0) {
        x = NuSinApprox((s32)((NuFmod(lbl_803E8650[0], 1.1f) / 1.1f) * 65536.0f)) * 0.01f;
        y = NuCosApprox((s32)((NuFmod(lbl_803E8650[0], 0.77f) / 0.77f) * 65536.0f)) * 0.01f - 0.05f;
        DrawPanel3DObject(x, y, 1.0f, lbl_8040947C, lbl_8040947C, lbl_8040947C, 0, 0, 0, (s8 *)lbl_80409410 + 0x77C, 0, 1.0f);
    }
}

extern float gamemsg_delay asm("lbl_8040B1D4");
extern int gamemsg_id asm("lbl_8040B1D0");
extern void (*gamemsg_End)(struct GAMEMESSAGE_s *message) asm("lbl_8040B1CC");
extern float gamemsg_panel_zadjust asm("lbl_8040949C");
extern float gamemsg_panel_xadjust asm("lbl_80409498");
extern int gamemsg_score asm("lbl_80409494");
extern int gamemsg_i_player asm("lbl_80409490");
extern int gamemsg_i_obj asm("lbl_8040948C");
extern int gamemsg_align asm("lbl_80409488");
extern int gamemsg_cut asm("lbl_80409484");
extern void (*gamemsg_Update)(struct GAMEMESSAGE_s *message) asm("lbl_8040B1C8");
extern int NuStrLen_(char *s) asm("NuStrLen");
extern worldinfo_s *WORLD asm("lbl_80409410");
extern int i_gamemsg asm("lbl_80409480");
extern GAMEMESSAGE_s GameMessage[MAX_GAMEMESSAGES] asm("lbl_803FD4E0");

GAMEMESSAGE_s *AddGameMessage(char *text, NUVEC *place, float size, NUVEC *goal, float goal_size, unsigned char red,
    unsigned char green,
    unsigned char blue, unsigned short flags, float time) {
    GAMEMESSAGE_s *message = 0;
    int i = i_gamemsg;
    int done = 0;
    int oldest = -1;
    float most = 1000000.0f;
    float part;
    int n;

    for (n = 0; n < MAX_GAMEMESSAGES; n++) {
        message = &GameMessage[i];
        if (!message->active) {
            i_gamemsg = i;
            goto found;
        }
        if (!(message->flags & GAMEMSG_KEEP)) {
            if (message->finished) {
                part = 1.0f;
            } else {

                part = message->time / message->duration;
            }
            if (oldest == -1 || part > most) {
                oldest = i;
                most = part;
            }
        }
        i++;
        if (i == MAX_GAMEMESSAGES) {
            i = 0;
        }
    }
    if (oldest != -1) {
        i_gamemsg = oldest;
    found:
        message = &GameMessage[i_gamemsg];
        message->text = 0;
        i = 0;

        if (gamemsg_i_obj != -1) {
            if (!WORLD->objects[gamemsg_i_obj].obj.display) {
                goto end;
            }
        } else {
            if (!text) {
                goto end;
            }
            n = NuStrLen_(text);
            if (flags & GAMEMSG_TEXT_STAYS) {
                if (n < 1) {
                    goto end;
                }
                message->text = text;
            } else {
                for (; i < 31 && i < n; i++) {
                    message->buffer[i] = text[i];
                }
                if (!i) {
                    goto end;
                }
            }
        }
        message->buffer[i] = 0;
        message->pos = *place;
        message->start = message->pos;
        message->size = size;
        message->start_size = size;
        message->time = 0.0f;
        message->duration = time;
        message->red = red;
        message->green = green;
        message->blue = blue;
        message->alpha = 128;
        message->flags = flags;

        if (goal) {
            message->goal = *goal;
        } else {
            message->goal = *place;
        }
        message->goal_size = goal_size;
        if (message->flags & GAMEMSG_IN_LEVEL) {
            message->on_panel = 0;
        } else {
            message->screen_pos = message->pos;
            message->screen_size = message->size;
            message->on_panel = 1;
        }
        message->finished = 0;
        message->active = 1;
        message->cut = gamemsg_cut;
        message->align = gamemsg_align;
        message->i_obj = gamemsg_i_obj;
        message->i_player = gamemsg_i_player;
        message->score = gamemsg_score;
        message->x_adjust = gamemsg_panel_xadjust;
        message->z_adjust = gamemsg_panel_zadjust;
        message->xrot = 0;
        message->yrot = 0;
        message->zrot = 0;
        message->update = gamemsg_Update;
        message->end = gamemsg_End;
        message->id = gamemsg_id;
        message->delay = gamemsg_delay;
        message->unused74 = 1.0f;
        done = 1;
    }
end:

    gamemsg_cut = -1;
    gamemsg_align = 0;
    gamemsg_i_obj = -1;
    gamemsg_i_player = -1;
    gamemsg_score = 0;
    gamemsg_panel_xadjust = 0;
    gamemsg_panel_zadjust = 0;
    gamemsg_End = 0;
    gamemsg_id = -1;
    gamemsg_delay = 0;
    return done ? message : 0;
}

/* Retail .rodata 0x801A52F0..0x801A5304 (stripped/unmatched pool). */
static const u32 unk_801A52F0[5] = { 0x436F756E, 0x74657200, 0x4D4B2D50, 0x616E656C, 0 };

void UpdateGameMessages(void) {
    s32 i;
    s8 *e;
    s8 idx;
    s16 id;
    u16 uid;
    f32 t;
    f32 v;
    s32 p;
    void (*cb)(void *);

    e = (s8 *)lbl_803FD4E0;
    for (i = 0x40; i != 0; i--, e += 0x9C) {
        if (*(u8 *)(e + 0x8B) == 0) {
            continue;
        }
        if (*(u8 *)(e + 0x8D) != 0) {
            idx = *(s8 *)(e + 0x91);
            if (idx == -2) {
                CompleteLevel();
            } else if (idx != -1) {
                NewCutScene(idx);
            }
            cb = *(void (**)(void *))(e + 0x98);
            *(u8 *)(e + 0x8B) = 0;
            if (cb != NULL) {
                cb(e);
            }
            continue;
        }
        if (*(u16 *)(e + 0x7C) & 0x80) {
            *(f32 *)(e + 0x68) = 1.0f;
            *(u8 *)(e + 0x8D) = 1;
            *(f32 *)(e + 0x64) = 1.0f;
        }
        if (*(f32 *)(e + 0x78) > 0.0f) {
            *(f32 *)(e + 0x78) -= lbl_80408E9C;
            if (*(f32 *)(e + 0x78) <= 0.0f) {
                if (lbl_8040AFB8 != 0) {
                    lbl_8040B1C4 = lbl_80409A0C + 1.0f;
                } else if ((lbl_80409410->unk1A8->flags & 0x4000) && *(s16 *)(e + 0x86) == 0xE4) {
                    AddGameDebris(lbl_80409410->unk1B8, 0x39, (s32)(e + 0x24));
                }
            }
            continue;
        }
        if (!(*(f32 *)(e + 0x64) < *(f32 *)(e + 0x68))) {
            continue;
        }
        *(f32 *)(e + 0x64) += lbl_80408E9C;
        if (*(f32 *)(e + 0x64) >= *(f32 *)(e + 0x68)) {
            *(f32 *)(e + 0x64) = *(f32 *)(e + 0x68);
            *(u8 *)(e + 0x8D) = 1;
            if (*(u16 *)(e + 0x84) != 0 && *(s8 *)(e + 0x92) != -1) {
                if (lbl_80409410->unk19C == 0x15 || (lbl_80409410->unk1A8->flags & 0x4000)) {
                    if (*(s16 *)(e + 0x86) != -1 && *(s8 *)(e + 0x92) <= 1) {
                        id = *(s16 *)(e + 0x86);
                        if (id == 0xDC) {
                            id = 0xD9;
                        } else if (id == 0xE0) {
                            id = 0xDA;
                        } else if (id == 0xE4) {
                            id = 0xDB;
                        }
                        lbl_80409510[*(s8 *)(e + 0x92)] = id;
                    }
                    ((struct fn_800D59F0_tbl_s *)lbl_803E0298)->total += *(u16 *)(e + 0x84);
                    lbl_8040B1D8 = 1.5f;
                    if (lbl_80409410->unk1A8->flags & 0x4000) {
                        NewStatusRumbleBuzz(-1, 1, 0.0f, 0.0f);
                    }
                } else {
                    uid = *(u16 *)(e + 0x86);
                    p = gPlayer1Pointer[*(s8 *)(e + 0x92)];
                    if ((s16)uid != -1) {
                        *(u16 *)(*(s8 **)(p + 0xEEC) + 0x148) = uid;
                    }
                    *(s32 *)(*(s8 **)(p + 0xEEC) + 0x140) += *(u16 *)(e + 0x84);
                    *(f32 *)(*(s8 **)(p + 0xEEC) + 0x144) = 1.5f;
                    lbl_8040B1C0 = 1.5f;
                }
                fn_8006DCD4(lbl_801A52F0, 0);
            } else if (*(s16 *)(e + 0x86) == 0xEA) {
                lbl_8040B1DC = 2.0f;
                if (lbl_80409410->unk1AC != NULL) {
                    lbl_8040B104++;
                    if (lbl_8040B104 > ((struct fn_800D59F0_tbl_s *)lbl_803E0298)->ent[lbl_80409410->unk19C].max) {
                        lbl_8040B104 = ((struct fn_800D59F0_tbl_s *)lbl_803E0298)->ent[lbl_80409410->unk19C].max;
                    }
                }
                fn_8006DCD4(lbl_801A52F8, 0);
                NewRumbleAllPlayers(0.6f, 0.0f);
                JudderGameCamera((AFFD8Obj *)MenuHeader, 0, 0, -0.2f);
            }
        }
        if ((s32)(*(u16 *)(e + 0x7C) & 0x50) != 0) {
            t = *(f32 *)(e + 0x64) / *(f32 *)(e + 0x68);
            if (*(u16 *)(e + 0x7C) & 0x100) {
                t = 1.0f - NuCosApprox((s32)(t * 16384.0f));
            } else if (*(u16 *)(e + 0x7C) & 0x200) {
                t = NuSinApprox((s32)(t * 16384.0f));
            } else if (*(u16 *)(e + 0x7C) & 0x400) {
                t = NuSinApprox((s32)(t * 32768.0f));
            } else if (*(u16 *)(e + 0x7C) & 0x800) {
                t = 1.0f - NuSinApprox((s32)(t * 32768.0f));
            }
            if (*(u16 *)(e + 0x7C) & 0x10) {
                *(f32 *)(e + 0x3C) = (*(f32 *)(e + 0x30) - *(f32 *)(e + 0x24)) * t + *(f32 *)(e + 0x24);
                *(f32 *)(e + 0x40) = (*(f32 *)(e + 0x34) - *(f32 *)(e + 0x28)) * t + *(f32 *)(e + 0x28);
                *(f32 *)(e + 0x44) = (*(f32 *)(e + 0x38) - *(f32 *)(e + 0x2C)) * t + *(f32 *)(e + 0x2C);
            }
            if (*(u16 *)(e + 0x7C) & 0x40) {
                *(f32 *)(e + 0x5C) = (*(f32 *)(e + 0x58) - *(f32 *)(e + 0x54)) * t + *(f32 *)(e + 0x54);
            }
        }
        if (*(u16 *)(e + 0x7C) & 0x4000) {
            t = *(f32 *)(e + 0x64) / *(f32 *)(e + 0x68);
            if (t < 0.5f) {
                v = 0.0f;
            } else {
                v = t - 0.5f;
            }
            *(s8 *)(e + 0x90) = (1.0f - 2.0f * v) * 128.0f;
        }
        if (*(void (**)(void *))(e + 0x94) != NULL) {
            (*(void (**)(void *))(e + 0x94))(e);
        }
    }
}

void TransformGameMessages(void) {
    struct nuvec_s pt[2];
    s32 i;
    s8 *e;
    s8 *cam;
    u8 st;

    e = (s8 *)lbl_803FD4E0;
    for (i = 0; i < 0x40; i++, e += 0x9C) {
        if (*(u8 *)(e + 0x8B) != 0 && (st = *(u8 *)(e + 0x8C)) == 0) {
            NuCameraTransformClip((struct nuvec_s *)(e + 0x48), (struct nuvec_s *)(e + 0x3C), 1, NULL);
            cam = (s8 *)MenuHeader;
            if ((*(f32 *)(e + 0x3C) - *(f32 *)(cam + 0xDC)) * *(f32 *)(cam + 0xD0) +
                    (*(f32 *)(e + 0x40) - *(f32 *)(cam + 0xE0)) * *(f32 *)(cam + 0xD4) +
                    (*(f32 *)(e + 0x44) - *(f32 *)(cam + 0xE4)) * *(f32 *)(cam + 0xD8) <= 0.0f) {
                *(u8 *)(e + 0x8E) = 1;
            } else {
                *(u8 *)(e + 0x8E) = st;
                if (*(u16 *)(e + 0x7C) & 4) {
                    pt[0].x = *(f32 *)(cam + 0xB8) * *(f32 *)(e + 0x5C) + *(f32 *)(e + 0x3C);
                    pt[0].y = *(f32 *)(cam + 0xBC) * *(f32 *)(e + 0x5C) + *(f32 *)(e + 0x40);
                    pt[0].z = *(f32 *)(cam + 0xC0) * *(f32 *)(e + 0x5C) + *(f32 *)(e + 0x44);
                    NuCameraTransformClip(&pt[1], &pt[0], 1, NULL);
                    *(f32 *)(e + 0x60) = fn_8000ED40(*(f32 *)(e + 0x48) - pt[1].x) * lbl_804094A0;
                }
            }
            if (!(*(u16 *)(e + 0x7C) & 2)) {
                *(u8 *)(e + 0x8C) = 1;
            }
            *(f32 *)(e + 0x50) = 1.0f;
        }
    }
}

extern void Text3DEx_(unsigned char *text, float x, float y, float z, float scale_x, float scale_y, float scale_z,
    int align, unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) asm("Text3DEx");
extern float cointotal_x[] asm("lbl_80409518");
extern float NuSinApprox_(int angle) asm("NuSinApprox");
extern float NuCosApprox_(int angle) asm("NuCosApprox");
extern int NuSpecialDrawAtAlpha(NUHSPECIAL *special, NUMTX *mtx, float opacity) asm("fn_800272A0");
extern NUMTX *NuCameraGetMtx(void) asm("NuCameraGetViewMtx");
extern void NuMtxMulC(NUMTX *out, NUMTX *a, NUMTX *b) asm("fn_8000D134");
extern float PANEL3DMULY asm("lbl_8040B094");
extern float PANEL3DMULX asm("lbl_8040B098");
extern void RotateGameMatrix(NUMTX *mtx, int order, unsigned short x, unsigned short y,
    unsigned short z) asm("fn_800D0374");
extern void NuMtxSetScale_(NUMTX *m, NUVEC *scale) asm("fn_8000DCE0");
extern int NuSpecialExists_(NUHSPECIAL *handle) asm("NuSpecialExists");
extern int NuSpecialDrawAt_(NUHSPECIAL *handle, NUMTX *m) asm("NuSpecialDrawAt");

static inline int DrawPanel3DObject_(float x, float y, float z, float scale_x, float scale_y, float scale_z,
    unsigned short rot_x, unsigned short rot_y,
    unsigned short rot_z, NUHSPECIAL *special, int order, float opacity) {
    NUMTX16 matrix;
    NUVEC scale;

    if (opacity > 0.0f && special && NuSpecialExists_(special)
        && (scale_x != 0.0f || scale_y != 0.0f || scale_z != 0.0f)) {
        scale.x = scale_x;
        scale.y = scale_y;
        scale.z = scale_z;
        NuMtxSetScale_(&matrix, &scale);
        RotateGameMatrix(&matrix, order, rot_x, rot_y, rot_z);
        matrix._30 = x * PANEL3DMULX;
        matrix._31 = y * PANEL3DMULY;
        matrix._32 = z;
        NuMtxMulC(&matrix, &matrix, NuCameraGetMtx());
        NuSpecialDrawAtAlpha(special, &matrix, opacity);
    }
    return 0;
}

static inline int DrawPanel3DObjectNoAlpha_(float x, float y, float z, float scale_x, float scale_y, float scale_z,
    unsigned short rot_x, unsigned short rot_y,
    unsigned short rot_z, NUHSPECIAL *special, int order) {
    NUMTX16 matrix;
    NUVEC scale;

    if (special && NuSpecialExists_(special) && (scale_x != 0.0f || scale_y != 0.0f || scale_z != 0.0f)) {
        scale.x = scale_x;
        scale.y = scale_y;
        scale.z = scale_z;
        NuMtxSetScale_(&matrix, &scale);
        RotateGameMatrix(&matrix, order, rot_x, rot_y, rot_z);
        matrix._30 = x * PANEL3DMULX;
        matrix._31 = y * PANEL3DMULY;
        matrix._32 = z;
        NuMtxMulC(&matrix, &matrix, NuCameraGetMtx());
        NuSpecialDrawAt_(special, &matrix);
    }
    return 0;
}

void DrawGameMessages(void) {
    GAMEMESSAGE_s *message;
    NUVEC position;
    float time;
    float part;
    float size;
    int i;

    for (i = 0, message = GameMessage; i < MAX_GAMEMESSAGES; i++, message++) {
        if (!message->active || message->offscreen || message->delay > 0.0f) {
            continue;
        }
        if (message->time < message->duration || message->finished) {

            time = message->time / message->duration;
            if (message->flags & GAMEMSG_EASE_IN) {
                part = 1.0f - NuCosApprox_(time * NU_QUARTER_TURN);
            } else if (message->flags & GAMEMSG_EASE_OUT) {
                part = NuSinApprox_(time * NU_QUARTER_TURN);
            } else if (message->flags & GAMEMSG_THERE_AND_BACK) {
                part = NuSinApprox_(time * NU_HALF_TURN);
            } else if (message->flags & GAMEMSG_BACK_AND_THERE) {
                part = 1.0f - NuSinApprox_(time * NU_HALF_TURN);
            } else {
                part = time;
            }
            if ((message->flags & (GAMEMSG_IN_LEVEL | GAMEMSG_LEVEL_SIZE)) == (GAMEMSG_IN_LEVEL | GAMEMSG_LEVEL_SIZE)) {
                size = message->screen_size;
            } else {
                size = message->size;
            }
            position = message->screen_pos;

            if (message->flags & GAMEMSG_TO_GOAL) {
                if (message->id == GAMEMSGID_COINS) {
                    message->goal.x = cointotal_x[message->i_player];
                }
                position.x += (message->goal.x - position.x) * part;
                position.y += (message->goal.y - position.y) * part;
                position.z += (message->goal.z - position.z) * part;
            }
            if (message->flags & GAMEMSG_TO_GOAL_SIZE) {
                size += (message->goal_size - size) * part;
            }
            position.x += message->x_adjust;
            position.z += message->z_adjust;

            if (message->i_obj != -1) {
                switch (message->i_obj) {
                case OBJ_SILVER_COIN1:
                case OBJ_GOLD_COIN1:
                case OBJ_BLUE_COIN1:
                case OBJ_MINI_KIT_PICKUP:
                case OBJ_INFO:
                    DrawPanel3DObjectNoAlpha_(position.x, position.y, position.z, size, size, size, message->xrot,
                        message->yrot, message->zrot,
                        &WORLD->objects[message->i_obj].obj, 2);
                    break;
                default:
                    DrawPanel3DObject_(position.x, position.y, position.z, size, size, size, message->xrot,
                        message->yrot, message->zrot,
                        &WORLD->objects[message->i_obj].obj, 2, message->flags & GAMEMSG_USE_ALPHA ? (unsigned int)message->alpha / 128.0f : 1.0f);
                    break;
                }
            } else {
                Text3DEx_(message->text ? message->text : message->buffer, position.x, position.y, position.z, size,
                    size, size, message->align,
                    message->red, message->green, message->blue, message->alpha);
            }
        }
    }
}

/* Retail .rodata 0x801A5354..0x801A5368 (stripped/unmatched pool). */
static const u32 unk_801A5354[5] = { 0xBDCCCCCD, 0x3F800000, 0, 0x40A00000, 0x40400000 };

void UpdateStats(void) {
    f32 t0;
    f32 t1;
    f32 t2;
    f32 t3;
    s32 n;
    void *p;

    if ((*(s32 *)((s8 *)((*(void **)((s8 *)(lbl_80409410) + (0x1A8)))) + (4))) & 0x4002) {
        if ((lbl_80408F00 == lbl_801A5354[0]) && (lbl_8040AFAC == 0) && (lbl_80409118 == 0) && (((*(s32 *)((s8 *)(lbl_80409410) + (0x19C))) != 0x15) || (lbl_803E028C[0] != 5))) {
            t0 = lbl_801A5358[0];
        } else {
            t0 = lbl_801A535C[0];
        }
        fn_800D64B0_approach(&lbl_8040A6BC, t0);
        if (lbl_8040B1E0 > lbl_801A535C[0]) {
            lbl_8040B1E0 -= lbl_80408E9C;
        }
        if ((lbl_80408F00 == lbl_801A5354[0]) && (lbl_8040AFAC == 0) && ((lbl_8040912C != 0) || (lbl_8040B1E0 > lbl_801A535C[0]))) {
            t1 = lbl_801A5358[0];
        } else {
            t1 = lbl_801A535C[0];
        }
        fn_800D64B0_approach(&lbl_8040A6C0, t1);
        FN_800D64B0_APPROACHK(lbl_8040B1DC, lbl_801A5360[0])
        if (lbl_8040B1C4 > lbl_801A535C[0]) {
            lbl_8040B1C4 -= lbl_80408E9C;
        }
        if ((lbl_80408F00 == lbl_801A5354[0]) && (lbl_8040AFAC == 0) && ((lbl_8040912C != 0) || (lbl_8040B1C4 > lbl_801A535C[0]) || (gTrueJediTotal != 0))) {
            t2 = lbl_801A5358[0];
        } else {
            t2 = lbl_801A535C[0];
        }
        fn_800D64B0_approach(&lbl_8040B1BC, t2);
        p = (*(void **)((s8 *)(lbl_80409410) + (0x1AC)));
        if ((p != NULL) && ((*(u8 *)((s8 *)((*(void **)((s8 *)(p) + (0x40)))) + (2))) == 0)) {
            if (lbl_804091F8 != 0) {
                n = (*(s32 *)((s8 *)(p) + (0x1C)));
            } else {
                n = (*(s32 *)((s8 *)(p) + (0x18)));
            }
            if (n > 0) {
                if (gTrueJediTotal == 0) {
                    gPlayerTotalStuds = 0;
                    if ((*(void **)((s8 *)(gPlayer1Pointer) + (0))) != NULL) {
                        gPlayerTotalStuds = (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(gPlayer1Pointer) + (0)))) + (0xEEC)))) + (0x140)));
                    }
                    if ((*(void **)((s8 *)(gPlayer1Pointer) + (4))) != NULL) {
                        gPlayerTotalStuds += (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(gPlayer1Pointer) + (4)))) + (0xEEC)))) + (0x140)));
                    }
                    if (gPlayerTotalStuds >= n) {
                        gTrueJediTotal = 1;
                    }
                }
                FN_800D64B0_APPROACHK(lbl_8040B1C0, lbl_801A5364[0])
            }
        }
        if (lbl_8040B0D0 > lbl_801A535C[0]) {
            lbl_8040B0D0 -= lbl_80408E9C;
        }
        if ((lbl_80408F00 == lbl_801A5354[0]) && (lbl_8040AFAC == 0) && ((lbl_8040912C != 0) || (lbl_8040B0D0 > lbl_801A535C[0]))) {
            t3 = lbl_801A5358[0];
        } else {
            t3 = lbl_801A535C[0];
        }
        fn_800D64B0_approach(&lbl_8040A6C4, t3);
        FN_800D64B0_APPROACHK(lbl_8040B1D8, lbl_801A5364[0])
        if ((*(s32 *)((s8 *)(lbl_80409410) + (0x19C))) == 3) {
            if (((*(s32 *)((s8 *)((*(void **)((s8 *)(lbl_80409410) + (0x1A8)))) + (4))) & 0x5000) == 0) {
                UpdatePodRaceLapDisplay();
            }
        }
    }
}

struct d6968_char_s {
    u8 pad[0x3E];
    s16 iconIdx;
    u8 pad2[8];
};

struct d6968_world_s {
    u8 pad[0x20];
    struct d6968_char_s *chars;
};

struct d6968_spec_item_s {
    struct nuhspecial_s spec;
    s32 unkC;
};

struct d6968_spec_table_s {
    u8 pad[0x76C];
    struct d6968_spec_item_s items[287];
};

extern s32 lbl_804094EC;
extern s32 lbl_80408F60;
extern f32 lbl_804094E8;
extern f32 lbl_804094E4;

void DrawPlayerIcon(s32 arg0, f32 x, f32 y, f32 z, f32 scale, s32 idx, f32 alpha1, f32 alpha2, s32 draw_char) {
    struct nuhspecial_s special;

    if (lbl_804094EC != 0) {
        s8 *t = (s8 *)lbl_801D5AA0;
        t += 4;
        NuSpecialFind(lbl_80408F60, (s32 *)&special, *(s32 **)(t + idx * 8), 1);
    } else {
        special = ((struct d6968_spec_table_s *)lbl_80409410)->items[idx].spec;
    }
    if (NuSpecialExists((s32 *)&special) != 0) {
        LevelsDrawSpecial(x, y, lbl_804094E8 + z, scale, scale, scale, 0, 0, 0, &special, 0, alpha2);
    }
    if (draw_char != 0) {
        s32 char_idx;
        if (arg0 == -1) {
            char_idx = 0x8B;
        } else {
            char_idx = ((struct d6968_world_s *)lbl_80408DF0)->chars[arg0].iconIdx;
        }
        if (char_idx != -1) {
            if (lbl_804094EC != 0) {
                s8 *t = (s8 *)lbl_801D5AA0;
                t += 4;
                NuSpecialFind(lbl_80408F60, (s32 *)&special, *(s32 **)(t + char_idx * 8), 1);
            } else {
                special = ((struct d6968_spec_table_s *)lbl_80409410)->items[char_idx].spec;
            }
            if (NuSpecialExists((s32 *)&special) != 0) {
                LevelsDrawSpecial(x, y, lbl_804094E4 + z, scale, scale, scale, 0, 0, 0, &special, 0, alpha1);
            }
        }
    }
    lbl_804094EC = 0;
}

void DrawPlayerIconPrompts(u8 show0, s32 top0, f32 alpha0, s32 mid0, s32 bot0, u8 show1, s32 top1, f32 alpha1, s32 mid1,
                 s32 bot1) {
    char buf[256];
    s32 show[2];
    s32 top[2];
    s32 mid[2];
    s32 bot[2];
    f32 alpha[2];
    s32 i;
    s32 n;
    s32 align;
    f32 y;
    f32 y2;
    f32 iconX;
    f32 textX;

    if (lbl_80408F00 == -0.1f) {
        show[0] = show0;
        show[1] = show1;
        top[0] = top0;
        top[1] = top1;
        mid[0] = mid0;
        mid[1] = mid1;
        bot[0] = bot0;
        bot[1] = bot1;
        alpha[0] = alpha0;
        alpha[1] = alpha1;
        for (i = 0; i < 2; i++) {
            n = 0;
            y = lbl_804094D0;
            if (top[i] != -1) {
                n = 1;
            }
            if (mid[i] != -1) {
                n++;
            }
            if (bot[i] != -1) {
                n++;
            }
            if (n == 3) {
                y += lbl_804094F4 * 1.5f;
            } else if (n == 2) {
                y += lbl_804094F4 * 0.5f;
            }
            if (i == 0) {
                align = 2;
                iconX = -lbl_804094F0;
                textX = -lbl_804094F8;
            } else {
                iconX = lbl_804094F0;
                align = 8;
                textX = lbl_804094F8;
            }
            if (show[i] != 0) {
                y2 = y + lbl_804094F4;
                if (top[i] != -1) {
                    y2 -= lbl_804094F4;
                    fn_8009CD4C("[X]", buf);
                    Text3DEx(buf, iconX, y2, 1.0f, 0.425f, 0.425f, 0.425f, 0, 0, 0, 0,
                                (s32)(alpha[i] * 128.0f));
                    SmartTextEx((char *)lbl_803DED88[top[i]], textX, y2, 1.0f, 0.4f, 0.4f, 0.4f, align, 0, 0xFF, 0,
                                lbl_804094FC, 1, 0, 0, (s32)(alpha[i] * 128.0f));
                }
                if (bot[i] != -1) {
                    y2 -= lbl_804094F4;
                    fn_8009CD4C("[T]", buf);
                    Text3D(buf, iconX, y2, 1.0f, 0.425f, 0.425f, 0.425f, 0, 0, 0, 0);
                    SmartTextEx((char *)lbl_803DED88[bot[i]], textX, y2, 1.0f, 0.4f, 0.4f, 0.4f, align, 0xFF, 0, 0,
                                lbl_804094FC, 1, 0, 0, 0x80);
                }
            }
        }
    }
}

#define SINE_OF_(part) NuSinApprox_((part) * 16384.0f)

extern int cointotal_i_obj[] asm("lbl_80409510");
extern float COINTOTAL_COINDX asm("lbl_80409508");
extern float text3d_width asm("lbl_8040AF24");
extern float COINTOTAL_COINSIZE asm("lbl_80409504");
extern float COINTOTAL_SCORESIZE asm("lbl_80409500");
extern void InsertCommasIntoNumber(char *from, char *to) asm("fn_800E33CC");

void CoinTotal_Draw(int total, float y, float size, int store, float opacity) {
    char number[0x20];
    char text[0x20];
    float x;
    int icon;
    float width;

    sprintf(number, "%i", total);
    InsertCommasIntoNumber(number, text);
    width = COINTOTAL_SCORESIZE * size;
    Text3DEx_(text, 0.0f, y, 1.0f, width, width, width, 0, 255, 191, 0, opacity * 128.0f);
    width = COINTOTAL_COINSIZE * size * SINE_OF_(opacity);
    if (WORLD->objects[cointotal_i_obj[0]].obj.display) {
        x = -(text3d_width * 0.5f) - COINTOTAL_COINDX * size;
        if (store) {
            cointotal_x[0] = x;
        } else {
            icon = cointotal_i_obj[0];
        }
        DrawPanel3DObject_(x, y, 1.0f, width, width, width, 0, 0, 0, &WORLD->objects[cointotal_i_obj[0]].obj, 0, 1.0f);
    }
    if (WORLD->objects[cointotal_i_obj[1]].obj.display) {
        x = text3d_width * 0.5f + COINTOTAL_COINDX * size;
        if (store) {
            cointotal_x[1] = x;
            icon = cointotal_i_obj[1];
        } else {
            icon = OBJ_GOLD_PAN_COIN;
        }
        DrawPanel3DObject_(x, y, 1.0f, width, width, width, 0, 0, 0, &WORLD->objects[icon].obj, 0, 1.0f);
    }
}

void DrawBuildUpBar(s32 cur, s32 max, f32 x, f32 y, f32 size, f32 scale) {
    f32 ratio;
    f32 step;
    s32 full;
    s32 idx;
    s32 i;
    s32 next;
    f32 px;
    f32 s;

    ratio = (f32)(cur * lbl_80409520) / (f32)max;
    full = (s32)ratio;
    ratio = NuFmod(ratio, 1.0f);
    step = lbl_80409524 * lbl_8040952C * scale;
    idx = 0xFD - (s32)(lbl_803E839C[0] * 10.0f);
    px = x - step * (f32)(lbl_80409520 - 1) * 0.5f;
    for (i = 0; i < lbl_80409520; i++) {
        if (cur == max) {
            idx++;
            if (idx > 0xFD) {
                idx = 0xF4;
            }
        } else if (i < full) {
            idx = 0xFD;
        } else if (i == full) {
            idx = (s32)(ratio * 9.0f + 244.0f);
        } else {
            idx = 0xF4;
        }
        s = lbl_80409528 * lbl_8040952C * size * scale;
        LevelsDrawSpecial(px, y, (f32)(-(i + 1) + lbl_80409520) * 0.001f + 1.0f,
                          s, s, s, 0, 0, 0,
                          (s8 *)lbl_80409410 + idx * 16 + 0x76C, 0, 1.0f);
        px += step;
    }
}

#define PANEL_Y_(part) (STATSPOS2Y + (STATSPOSY - STATSPOS2Y) * SINE_OF_(part))
#define JOIN_TEXT_(player) (NoPad_(player, 0) ? TTab[TXT_INSERT_PAD] : TTab[TXT_PRESS_START])

extern int drawn_minipieces asm("lbl_8040B104");
extern float MiniKitScale asm("lbl_8040B1DC");
extern float minikittime asm("lbl_8040A6C0");
extern void DrawMiniKitCount(float slide, float scale, int number, int total);
extern int MenuInMemoryCard(void) asm("fn_80078F68");
extern int BuildUpTotal asm("gPlayerTotalStuds");
extern int BuildUpDone asm("gTrueJediTotal");
extern void DrawBuildUpBar_(float centre, float y, int total, int goal, float coin_scale,
    float scale) asm("DrawBuildUpBar");
extern float PANEL_COINY asm("lbl_804094B0");
extern float builduptime asm("lbl_8040B1BC");
extern float STATSPOS2Y asm("lbl_804094D4");
extern float STATSPOSY asm("lbl_804094D0");
extern int FreePlay asm("lbl_804091F8");
extern int GAMEDEMO asm("lbl_80408FE0");
extern float PANEL_COINSCALE asm("lbl_804094B8");
extern float PANEL_SCORESCALE asm("lbl_804094BC");
extern float PANEL_COINX asm("lbl_804094AC");
extern float PANEL_SCOREX asm("lbl_804094B4");
extern float DROPINTEXTWIDTH asm("lbl_80409530");
extern void SmartTextEx_(unsigned char *text, float x, float y, float z, float scale_x, float scale_y, float scale_z,
    int align, unsigned char red, unsigned char green, unsigned char blue, float width, int limit, MESSAGEBOX *box,
    int measure, int alpha) asm("SmartTextEx");
extern char *TTab[TTAB_SIZE] asm("lbl_803DED88");
extern int NoPad_(int number, int used) asm("NoPad");
extern float DROPINX asm("lbl_804094A4");
extern float DROPINALPHA asm("lbl_804094A8");
extern float JoinInTime asm("lbl_8040AFA0");
extern float NuFmod_(float x, float y) asm("NuFmod");
extern int CUTSTOPGAME asm("lbl_8040AFAC");
extern float HEARTSIZE asm("lbl_804094C8");
extern void DrawHitPoints_(GameObject_s *obj, float x, float y, float size, int align) asm("DrawHitPoints");
extern float PANEL_HITPOINTSX asm("lbl_804094C0");
extern float ICONSIZE asm("lbl_804094D8");
extern void DrawPlayerIcon_(int kind, float x, float y, float z, float size, int frame, float opacity,
    float frame_opacity, int show) asm("DrawPlayerIcon");
extern float statstime asm("lbl_8040A6BC");
extern float ICONX asm("lbl_804094DC");
extern GameObject_s *Player[MAX_PLAYERS] asm("gPlayer1Pointer");
extern float Fade asm("lbl_80408F00");
extern float PANEL_HEARTY asm("lbl_804094C4");
extern GameObject_s *player asm("lbl_80409004");

static inline FORCE_INLINE float hearts_y(float height) {
    if (WORLD->area == AREA_MAP) {
        return height;
    }
    return height + PANEL_HEARTY;
}

void DrawStats(int paused) {
    char from[0x100];
    char text[0x100];
    GameObject_s *obj;
    float height;
    float bright;
    float x;
    float top;
    float y;
    char *words;
    float size;
    float time;
    float shine;
    int opacity;
    int glow;
    int align;
    int count;
    int number;
    int i;

    if (Fade == FADE_NONE && WORLD->level_data->flags & LEVELFLAG_HAS_PLAYERS) {
        if (WORLD->level_data->flags & LEVELFLAG_STATUS) {
            return;
        }
        height = PANEL_Y_(statstime);
        for (i = 0; i < 2; i++) {
            obj = Player[i];
            if (obj) {
                align = i == 0 ? TEXT_LEFT : TEXT_RIGHT;
                if (IS_PLAYER(obj)) {
                    bright = 1.0f;
                } else {
                    bright = DROPINALPHA;
                }
                opacity = bright * 128.0f;
                if (i == 0) {
                    number = OBJ_ICON_BACK_BLUE;
                    x = -ICONX;
                } else {
                    number = OBJ_ICON_BACK_GREEN;
                    x = ICONX;
                }

                top = PANEL_Y_(statstime);
                DrawPlayerIcon_(obj->character_id, x, top, 0.0f, ICONSIZE, number, bright, bright,
                    obj->packet->flash_time <= 0.0f || (obj->packet->flash_time < 2.0f
                        && NuFmod_(obj->packet->flash_time, 0.4f) < 0.2f));

                if (IS_PLAYER(obj)) {
                    if (i == 0) {
                        x = -PANEL_HITPOINTSX;
                    } else {
                        x = PANEL_HITPOINTSX;
                    }
                    y = hearts_y(height);
                    DrawHitPoints_(obj, x, y, HEARTSIZE, align);
                } else if (!paused && !CUTSTOPGAME) {
                    time = NuFmod_(JoinInTime, 1.0f);
                    if (time > 0.333f) {
                        shine = DROPINALPHA;
                    } else {
                        shine = 0.0f;
                    }
                    glow = shine * 128.0f;
                    if (i == 0) {
                        x = -DROPINX;
                    } else {
                        x = DROPINX;
                    }
                    words = JOIN_TEXT_(i);
                    y = hearts_y(height);
                    SmartTextEx_(words, x, y, 1.0f,
                        0.3125f, 0.3125f, 0.3125f, align, 255, 255, 255, DROPINTEXTWIDTH, 1, 0, 0, glow);
                }

                if (WORLD->area != AREA_MAP) {
                    sprintf(from, "%i", obj->packet->coins.total);
                    InsertCommasIntoNumber(from, text);
                    if (i == 0) {
                        time = -PANEL_SCOREX;
                        x = -PANEL_COINX;
                    } else {
                        time = PANEL_SCOREX;
                        x = PANEL_COINX;
                    }
                    size = PANEL_SCORESCALE * obj->packet->coins.scale;
                    top = height + PANEL_COINY;
                    Text3DEx_(text, time, top, 1.0f, size, size, size, align, 255, 191, 0, opacity);
                    number = (short)obj->packet->coins.i_obj;
                    if (number == OBJ_SILVER_COIN1) {
                        number = OBJ_SILVER_PAN_COIN;
                    } else if (number == OBJ_GOLD_COIN1) {
                        number = OBJ_GOLD_PAN_COIN;
                    } else if (number == OBJ_BLUE_COIN1) {
                        number = OBJ_BLUE_PAN_COIN;
                    }
                    if (WORLD->objects[number].obj.display) {
                        size = PANEL_COINSCALE * obj->packet->coins.scale;
                        DrawPanel3DObject_(x, top, 1.0f, size, size, size, 0, 0, 0, &WORLD->objects[number].obj, 0,
                            bright);
                    }
                }
            }
        }

        if (!GAMEDEMO && WORLD->area_data && !WORLD->area_data->save->super_kit) {
            count = FreePlay ? WORLD->area_data->free_play_coins : WORLD->area_data->story_coins;
            if (count > 0) {
                height = PANEL_Y_(builduptime);
                top = height + PANEL_COINY;
                DrawBuildUpBar_(0.0f, top, BuildUpDone ? count : BuildUpTotal, count, 1.0f, 1.0f);
            }
        }
        if (WORLD->area_data && WORLD->area_data->mini_kit_pieces > 0 && !MenuInMemoryCard()) {
            DrawMiniKitCount(minikittime, MiniKitScale, drawn_minipieces, WORLD->area_data->mini_kit_pieces);
        }
    }
}

void DrawHitPoints(u8 *obj, s32 mode, f32 x, f32 y, f32 size) {
    struct numtx_s mtx;
    struct nuvec_s pos;
    struct nuvec_s scale;
    struct numtx_s aligned;
    struct numtx_s *mp;
    s32 *special;
    s32 count;
    s32 lit;
    s32 partial;
    s32 i;
    f32 t;
    f32 step;
    f32 alpha;
    f32 fade;

    if (*(s32 *)((u8 *)lbl_80409410 + 0x1604) == 0) {
        return;
    }
    lit = (s8)obj[0x1085];
    count = obj[0x1084];
    if (obj[0x284] <= 1 && count > 1 && obj[0x28F] != 0 && (t = *(f32 *)(obj + 0x103C)) > 0.0f && t < 1.0f) {
        partial = 1;
        lit = (s32)(count * (1.0f - t));
    } else {
        partial = 0;
    }
    step = lbl_804094CC * size;
    if (mode == 0) {
        x -= step * (count - 1) * 0.5f;
    } else if (mode == 8) {
        step = -step;
    }
    scale.z = size;
    pos.y = y * lbl_8040B094;
    for (i = 0; i < count; i++) {
        pos.z = 1.001f;
        scale.y = size;
        scale.x = size;
        if (i < lit) {
            alpha = 1.0f;
            if (!partial && lit > 0 && i == lit - 1) {
                if (i == 0 && lit == 1) {
                    fade = 0.5f;
                } else {
                    fade = 0.2f;
                }
                fade = fade - fade * (2.0f * NuFmod(lbl_803E8394[0], 0.5f)) + 1.0f;
                pos.z = 0.999f;
                scale.x *= fade;
                scale.y *= fade;
            }
        } else {
            alpha = 0.5f;
        }
        fn_8000DCE0(&mtx, &scale);
        pos.x = x * lbl_8040B098;
        NuMtxTranslate(&mtx, &pos);
        mp = &mtx;
        special = (s32 *)((u8 *)lbl_80409410 + 0x15FC);
        if (!(alpha <= 0.0f)) {
            if ((u32)mp & 8) {
                aligned = mtx;
                mp = &aligned;
            }
            if (special != NULL && NuSpecialExists(special) != 0) {
                fn_8000D134(mp, mp, NuCameraGetViewMtx());
                fn_800272A0(special, (s32)mp, alpha);
            }
        }
        x += step;
    }
}

/* Retail .rodata 0x801A5418..0x801A5458 (stripped/unmatched pool). */
static const u32 unk_801A5418[16] = {
    0x25640000, 0x3F800000, 0, 0x40000000, 0xBDCCCCCD, 0x43000000, 0x41626F72, 0x74696E67, 0x20272725, 0x73272700, 0x4C6F6164, 0x696E6720, 0x27272573, 0x27270000, 0x6670733A, 0x20256400,
};

void DrawTimer(s32 arg0, s32 arg1, s32 arg2) {
    char buf[16];
    f32 s;

    if (arg2 != 0) {
        lbl_80409558 = lbl_801A541C[0];
        lbl_8040955C = lbl_801A5420[0];
        return;
    }
    if (arg1 != 0) {
        lbl_80409558 = lbl_801A5424[0];
    }
    fn_800BB6D8_approach(&lbl_80409558, lbl_801A541C[0]);
    do {
        if (lbl_80408F00 == lbl_801A5428[0]) {
            do {
                if (lbl_8040955C < lbl_801A541C[0]) {
                    lbl_8040955C += 2.0f * lbl_80408E9C;
                    if (lbl_8040955C > lbl_801A541C[0]) {
                        lbl_8040955C = lbl_801A541C[0];
                    }
                }
            } while (0);
            sprintf(buf, lbl_801A5418, arg0);
            s = lbl_80409554 * lbl_80409558;
            Text3DEx(buf, lbl_801A5420[0], lbl_8040953C, lbl_801A541C[0], s, s, s, 0, 0xFF, 0, 0xFF,
                        lbl_8040955C * lbl_801A542C[0]);
        }
    } while (0);
}

void DrawPanel(void) {
    char buf[0x80];
    s32 mode;
    s32 pad;
    s32 who;
    u8 r;
    u8 g;
    f32 x;
    f32 wave;
    void (*fn)(void);

    mode = GetMenuID();
    SetQFont2D();
    if (lbl_8040AFAC == 0) {
        TransformGameMessages();
    }
    if (lbl_80408EB4 != 0) {
        pad = lbl_8040AF78;
    } else {
        pad = lbl_8040912C;
    }
    if (gDebugPanelEnabled != 0 && pad == 0 && (lbl_80409410->unk1A8->flags & 2)) {
        return;
    }
    if (lbl_8040AF64 != -1) {
        if (gDebugStreamingDisplayEnabled != 0 && fn_8009D158() != 0) {
            if (lbl_8040AFF0 != 0) {
                sprintf(buf, lbl_801A5430, lbl_801D68E0[lbl_8040AF64].unkC);
                r = 0xFF;
                g = 0;
            } else {
                sprintf(buf, str_LoadingFormat, lbl_801D68E0[lbl_8040AF64].unkC);
                r = 0;
                g = 0xFF;
            }
            x = NuSinApprox((s32)(NuFmod(lbl_8040B01C, 0.479f) / 0.479f * 65536.0f)) * 0.035f;
            Text3D(buf, x,
                        -(lbl_804094D0 + lbl_804094E0) +
                            NuSinApprox((s32)(NuFmod(lbl_8040B01C, 0.43f) / 0.43f * 65536.0f)) * 0.035f,
                        1.0f, 0.3f, 0.3f, 0.3f, 0, r, g, 0);
        }
        if (lbl_8040AF90 != 0) {
            goto copy;
        }
    }
    who = -1;
    wave = NuSinApprox((s32)(lbl_803E839C[0] * 65536.0f)) * 0.25f;
    if (gPlayer1Pointer[0] != 0 && (*(s32 *)(gPlayer1Pointer[0] + 0x20C) & 0x01000000) && NoPad(0, 1) != 0 &&
        (lbl_80409410->unk1A8 == NULL || !(lbl_80409410->unk1A8->flags & 0x1000)) && fn_80078FA4() == 0) {
        who = 0;
        SmartTextEx(lbl_803DF940[0], 0.0f, 0.5f, 1.0f, 0.4f,
                    0.4f, 0.4f, 0, 0x3F, 0x7F, 0xFF, 1.5f, 4, NULL, 0,
                    (s32)((wave + 0.75f) * 128.0f));
    }
    if (gPlayerPointers[0] != NULL && (*(s32 *)((u8 *)gPlayerPointers[0] + 0x20C) & 0x01000000) &&
        NoPad(1, 1) != 0 &&
        (lbl_80409410->unk1A8 == NULL || !(lbl_80409410->unk1A8->flags & 0x1000)) && fn_80078FA4() == 0) {
        who = 1;
        SmartTextEx(lbl_803DFA50[0], 0.0f, -0.5f, 1.0f, 0.4f,
                    0.4f, 0.4f, 0, 0, 0xFF, 0, 1.5f, 4, NULL, 0,
                    (s32)((0.75f - wave) * 128.0f));
    }
    if (who == -1) {
        if (lbl_80408EA8 == 0) {
            fn_80076B94(pad);
        }
        if (lbl_80409410->unk198 == 0x7E || (lbl_80409410->unk1A8->flags & 0x4000)) {
            DrawGameMessages();
            DebrisDraw(pad, 4);
            goto copy;
        }
        if (mode != 0x18 && mode != 0x19) {
            if (mode != 0x16 && mode != 0x17) {
                DrawStats(pad);
            }
            if (lbl_80409410->unk19C == 0x15 && lbl_80408F00 == -0.1f &&
                (lbl_80409410->unk1A8->flags & 0x4002)) {
                x = (lbl_804094D0 - lbl_804094D4) * NuSinApprox((s32)(lbl_8040A6C4 * 16384.0f)) + lbl_804094D4 +
                    lbl_8040950C;
                CoinTotal_Draw(gTotalStudsBalance[0], x, lbl_8040B1D8, 1, 1.0f);
            }
        }
    }
    if (mode != 0x18 && lbl_8040AFE0 == 0 && (lbl_80409410->unk1A8->flags & 2)) {
        if (gDebugFpsDisplayEnabled != 0) {
            sprintf((char *)lbl_803E04F0, str_DebugMenu_FpsFormat, (s32)(1.0f / lbl_80408E9C));
            Text3D((char *)lbl_803E04F0, 0.85f, -0.85f, 1.0f, 0.4f,
                        0.4f, 0.4f, 0xC, 0xFF, 0xFF, 0xFF);
        }
        DebrisDraw(pad, 4);
        fn = *(void (**)(void))((u8 *)lbl_80409410->unk1A8 + 0x2C);
        if (fn != NULL) {
            fn();
        }
        if (pad == 0) {
            DrawHint();
            DrawGameMessages();
        }
    }
copy:
    *(struct numtx_s *)lbl_8040AF5C = *(struct numtx_s *)((u8 *)lbl_8040AFE4 + 0x40);
    NuCameraCalcFrustrumPlanes((void *)lbl_8040AF5C);
}

/* Retail .rodata 0x801A54A0..0x801A54A8 (stripped/unmatched pool). */
static const u32 unk_801A54A0[2] __attribute__((section(".rodata"))) = {
    0, 0,
};

s32 HintAvailable(s32 arg0) {
    s16 *p;
    if (lbl_80409570 != NULL && *(s16 *)lbl_80409570 == arg0) {
        return 0;
    }
    if ((u32)arg0 < 0x4E0 && lbl_803DED88[arg0] != 0) {
        p = LevelsFindEntry(arg0);
        if (p != NULL) {
            if (LevelsGetBit(((s32)p - (s32)lbl_801DCB5C) >> 4)) {
                return 0;
            }
            if (*(f32 *)(p + 6) > lbl_801A54A0[0]) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}

void SetHint(s32 arg0, s32 arg1) {
    s16 *p;
    s32 n;
    if (lbl_80409570 != NULL && *(s16 *)lbl_80409570 == arg0) {
        return;
    }
    if ((u32)arg0 < 0x4E0 && lbl_803DED88[arg0] != 0) {
        p = LevelsFindEntry(arg0);
        if (p == NULL) {
            return;
        }
        n = ((s32)p - (s32)lbl_801DCB5C) >> 4;
        if (arg1 == 0) {
            if (LevelsGetBit(n)) {
                return;
            }
            if (*(f32 *)(p + 6) > lbl_801A54A4[0]) {
                return;
            }
        }
        lbl_80409570 = p;
        lbl_8040B1E4 = lbl_801A54A4[0];
        lbl_80409578 = lbl_801A54A4[0];
        if (arg1 == 0 && (*(u16 *)(p + 1) & 1)) {
            LevelsSetBit(n);
        }
        *(f32 *)((s8 *)lbl_80409570 + 0xC) = *(f32 *)((s8 *)lbl_80409570 + 8);
    } else {
        lbl_80409570 = NULL;
    }
}

void UpdateHints(void) {
    s16 *p;
    s16 *e;
    s16 *cur;
    f32 dt;
    f32 target;
    f32 dur;
    s32 n;

    if (lbl_80409570 == NULL && lbl_804091F8 != 0 && lbl_8040AFAC == 0 && lbl_8040AFA8 != 2 &&
        lbl_80409410 != NULL && lbl_80409410->unk19C != -1) {
        if (lbl_80409574 == NULL) {
            lbl_80409574 = LevelsFindEntry(0x258);
            if (lbl_80409574 == NULL) {
                goto end;
            }
        }
        n = ((s32)lbl_80409574 - (s32)lbl_801DCB5C) >> 4;
        if (!LevelsGetBit(n)) {
            SetHint(0x258, 0);
            e = LevelsFindEntry(0x258);
            if (e != NULL) {
                LevelsSetBit(((s32)e - (s32)lbl_801DCB5C) >> 4);
            }
        }
    }
end:
    UpdateMiniHint();
    p = lbl_801DCB5C;
    if (*p != -1) {
        cur = lbl_80409570;
        dt = lbl_80408E9C;
        do {
            if (cur != p && *(f32 *)(p + 6) > 0.0f) {
                *(f32 *)(p + 6) -= dt;
            }
            p += 8;
        } while (*p != -1);
    }
    if (lbl_8040A6C0 > 0.0f) {
        target = 0.0f;
    } else {
        target = 1.0f;
    }
    if (lbl_80409578 > target) {
        lbl_80409578 -= lbl_80408E9C * 3.0f;
        if (lbl_80409578 < target) {
            lbl_80409578 = target;
        }
    } else if (lbl_80409578 < target) {
        lbl_80409578 += lbl_80408E9C * 3.0f;
        if (lbl_80409578 > target) {
            lbl_80409578 = target;
        }
    }
    p = lbl_80409570;
    if (p != NULL) {
        dur = *(f32 *)(p + 2);
        lbl_8040B1E4 += lbl_80408E9C;
        if (dur > 0.0f && lbl_8040B1E4 >= dur) {
            lbl_80409570 = NULL;
        }
    }
}

void DrawHint(void) {
    char buf[0x400];
    struct nuvec_s pos;
    s32 mode;
    s32 r;
    s32 g;
    s32 b;
    f32 fade;
    f32 dur;
    f32 start;
    f32 alpha;
    f32 wx;
    f32 t;
    f32 x;

    if (lbl_80409570 == NULL || lbl_80408F00 != -0.1f) {
        return;
    }
    fade = 1.0f;
    dur = *(f32 *)((u8 *)lbl_80409570 + 4);
    if (dur > 0.0f) {
        start = dur - 0.5f;
        if (lbl_8040B1E4 >= start) {
            fade = 1.0f - (lbl_8040B1E4 - start) / (dur - start);
        }
    }
    alpha = fade * lbl_80409578;
    if (!(alpha > 0.0f)) {
        return;
    }
    if (lbl_80409410->unk1A8->flags & 0x4000) {
        mode = 0;
        pos.x = 0.0f;
        pos.y = lbl_80409594;
    } else {
        mode = 2;
        pos.x = -lbl_804094DC + lbl_80409564;
        pos.y = lbl_80409560;
    }
    pos.z = 1.0f;
    wx = -lbl_804094DC;
    if (lbl_803DED88[*(s16 *)lbl_80409570] != 0) {
        ExpandHintMessage((char *)lbl_803DED88[*(s16 *)lbl_80409570], buf);
        t = NuSinApprox((s32)(NuFmod(lbl_803E839C[0], 0.5f) / 0.5f * 65536.0f)) * 0.5f + 0.5f;
        r = (s32)(lbl_8040957C + (lbl_80409588 - lbl_8040957C) * t);
        g = (s32)(lbl_80409580 + (lbl_8040958C - lbl_80409580) * t);
        b = (s32)(lbl_80409584 + (lbl_80409590 - lbl_80409584) * t);
        if (mode == 0) {
            SmartTextEx(buf, pos.x, pos.y, pos.z, lbl_80409568, lbl_80409568, lbl_80409568, 0, r, g, b, 1.4f, 3,
                        NULL, 0, (s32)(alpha * 128.0f));
            wx = -(lbl_8040AF2C * 0.5f) - 0.075f;
        } else {
            SmartTextEx(buf, pos.x, pos.y, pos.z, lbl_80409568, lbl_80409568, lbl_80409568, mode, r, g, b,
                        2.0f - (pos.x + 1.0f) - 0.15f, 3, NULL, 0, (s32)(alpha * 128.0f));
        }
    }
    if (*(s32 *)((u8 *)lbl_80409410 + 0x1624) != 0) {
        x = -1.1f + (wx - -1.1f) * NuSinApprox((s32)(alpha * 16384.0f));
        LevelsDrawWaterSpecial(x, &pos);
        if (mode == 0) {
            LevelsDrawWaterSpecial(-x, &pos);
        }
    }
}

/* Retail .rodata 0x801A54F0..0x801A5508 (stripped/unmatched pool). */
static const u32 unk_801A54F0[6] = {
    0, 0, 0, 0xBDCCCCCD, 0, 0x3F800000,
};

void ExpandHintMessage(char *src, char *dst) {
    char tok[256];
    char val[64];
    s32 len;
    s32 i;
    char *p;

    *dst = 0;
    while (*src != 0) {
        if (*src == '[') {
            i = 0;
            tok[i] = src[i];
            i++;
            while ((s8)src[i] != 0 && (s8)src[i] != ']') {
                tok[i] = src[i];
                i++;
            }
            if (src[i] != 0) {
                tok[i++] = ']';
                tok[i] = 0;
                len = NuStrLen(tok);
            } else {
                len = 0;
            }
            if (len > 0 && fn_8009CD4C(tok, val) != 0) {
                p = val;
                while (*p != 0) {
                    *dst = *p++;
                    *++dst = 0;
                }
                NuStrCat((s32 *)dst, (s32 *)val);
                src += len;
            } else {
                *dst = *src++;
                *++dst = 0;
            }
        } else {
            *dst = *src++;
            *++dst = 0;
        }
    }
    *dst = 0;
}

s32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, s32 arg0, s32 arg1,
                 s32 arg2, void *special, s32 arg4, f32 alpha) {
    struct numtx_s mtx;
    struct nuvec_s scale;
    f32 zero = lbl_801A54F0[0];

    if (alpha > zero && special != NULL && NuSpecialExists((s32 *)special) != 0
        && (sx != zero || sy != zero || sz != zero)) {
        scale.x = sx;
        scale.y = sy;
        scale.z = sz;
        fn_8000DCE0(&mtx, &scale);
        fn_800D0374((s32)&mtx, arg4, arg0, arg1, arg2);
        mtx._32 = z;
        mtx._30 = x * lbl_8040B098;
        mtx._31 = y * lbl_8040B094;
        fn_8000D134(&mtx, &mtx, NuCameraGetViewMtx());
        fn_800272A0((s32 *)special, (s32)&mtx, alpha);
    }
    return 0;
}

s32 DrawPanel3DObjectNoAlpha(f32 x, s32 arg0, f32 y, s32 arg1, f32 z, s32 arg2, f32 sx,
                 struct nuhspecial_s *special, f32 sy, s32 arg4, f32 sz) {
    struct numtx_s mtx;
    struct nuvec_s scale;

    if (special != NULL && NuSpecialExists((s32 *)special) != 0
        && (sx != lbl_801A54F4[0] || sy != lbl_801A54F4[0] || sz != lbl_801A54F4[0])) {
        scale.x = sx;
        scale.y = sy;
        scale.z = sz;
        fn_8000DCE0(&mtx, &scale);
        fn_800D0374((s32)&mtx, arg4, arg0, arg1, arg2);
        mtx._32 = z;
        mtx._30 = x * lbl_8040B098;
        mtx._31 = y * lbl_8040B094;
        fn_8000D134(&mtx, &mtx, NuCameraGetViewMtx());
        NuSpecialDrawAt(special, &mtx);
    }
    return 0;
}

s32 DrawPanel3DObjectMtxNoAlpha(struct nuhspecial_s *special, struct numtx_s *mtx) {
    struct numtx_s tmp;
    if ((u32)mtx & 0xF) {
        tmp = *mtx;
        mtx = &tmp;
    }
    if (special != NULL && NuSpecialExists((s32 *)special) != 0) {
        fn_8000D134(mtx, mtx, NuCameraGetViewMtx());
        return NuSpecialDrawAt(special, mtx);
    }
    return 0;
}

s32 DrawBossHitPoints(void *arg0) {
    if (lbl_80408F00 == lbl_801A54FC[0]) {
        DrawPlayerIcon(*(s16 *)((s8 *)arg0 + 0x1074), lbl_801A5500[0], lbl_8040953C, lbl_801A5500[0],
                    lbl_80409540, 0xCA, lbl_801A5504[0], lbl_801A5504[0], 1);
        DrawHitPoints(arg0, 0, lbl_801A5500[0], lbl_80409534, lbl_80409538);
    }
}

extern f32 lbl_80409544, lbl_80409548, lbl_8040954C, lbl_80409550;

void DrawMeleeTargets(s16 *ids, u8 *flags, s32 count)
{
    s32 i;
    f32 x, y, dx, dy, scale, intensity;

    if (lbl_80408F00 == -0.1f && count > 0) {
        dx = lbl_8040954C * 0.5f * lbl_80409544;
        scale = lbl_80409540 * lbl_80409544;
        dy = lbl_80409550 * 0.5f * lbl_80409544;
        x = (1 - count) * dx * 0.5f;
        for (i = 0; i < count; i++) {
            if (i & 1) {
                y = lbl_80409548 + dy;
            } else {
                y = lbl_80409548 - dy;
            }
            intensity = flags[i] ? 0.25f : 1.0f;
            DrawPlayerIcon(ids[i], x, y, 0.0f, scale, 0xCA, intensity, intensity, 1);
            x += dx;
        }
    }
}

/* Retail .rodata 0x801A5524..0x801A5558 (stripped/unmatched pool). */
static const u32 unk_801A5524[13] = {
    0x44200000, 0x3F000000, 0x43600000, 0, 0x3F800000, 0, 0, 0x3F000000,
    0x46200000, 0x3F000000, 0x45600000, 0x3F800000, 0x40000000,
};

void InitPanel(void) {
    f32 a = lbl_801A5524[0];
    f32 b = lbl_801A552C[0];
    lbl_8040B094 = b / (lbl_80409454 * lbl_801A5528[0]);
    lbl_8040B098 = a / lbl_80409450;
}

void ResetPanelPositions(void) {
    lbl_8040A6BC = lbl_801A5530[0];
    lbl_80409A70 = lbl_801A5530[0];
    lbl_8040B1E0 = lbl_801A5530[0];
    lbl_8040B1DC = lbl_801A5534[0];
    lbl_8040B1C4 = lbl_801A5530[0];
    lbl_8040B1BC = lbl_801A5530[0];
    lbl_8040B1C0 = lbl_801A5534[0];
    lbl_8040B0D0 = lbl_801A5530[0];
    lbl_8040A6C4 = lbl_801A5530[0];
    lbl_8040B1D8 = lbl_801A5534[0];
}

void ResetGameMessages(void)
{
  s8 *new_var;
  s32 new_var2;
  s32 var_ctr;
  var_ctr = 0x40;
  new_var = lbl_803FD4E0;
  do
  {
    new_var = (s8 *) new_var;
    *((s8 *) (((s8 *) new_var) + 0x8B)) = 0;
    new_var += 0x9C;
    var_ctr -= 1;
  }
  while (var_ctr != 0);
  var_ctr = 1;
  new_var2 = var_ctr;
  lbl_80409484 = -new_var2;
}

s32 FindGameMsgsWithID(s32 arg0, s32 arg1) {
    u8 *var_r9;
    s32 var_ctr;
    s32 var_r3;

    var_ctr = 0x40;
    var_r9 = (u8 *)lbl_803FD4E0;
    var_r3 = 0;
    do {
        if (((s32) (*(u8 *)((s8 *)(var_r9) + (0x8B))) != 0) && ((s8) (*(u8 *)((s8 *)(var_r9) + (0x93))) == arg0)) {
            var_r3 = 1;
            if (arg1 != 0) {
                (*(u8 *)((s8 *)(var_r9) + (0x8B))) = 0U;
            }
        }
        var_r9 += 0x9C;
        var_ctr -= 1;
    } while (var_ctr != 0);
    return var_r3;
}

s16 *FindHint(s32 arg0) {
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

void ResetHints(void) {
    s16 *p;
    p = lbl_801DCB5C;
    while (*p != -1) {
        *(f32 *)(p + 6) = lbl_801A5538[0];
        p += 8;
    }
    lbl_80409570 = 0;
}

s32 HintComplete(u32 arg0) {
    s16 *p;
    if (arg0 < 0x4E0 && lbl_803DED88[arg0] != 0) {
        p = LevelsFindEntry(arg0);
        if (p != NULL) {
            if (LevelsGetBit(((s32)p - (s32)lbl_801DCB5C) >> 4)) {
                return 1;
            }
        }
    }
    return 0;
}

s16 CurrentHintId(void) { return lbl_80409570 ? *(s16 *)lbl_80409570 : -1; }

void SetHintComplete(s32 arg0) {
    s16 *p;
    p = LevelsFindEntry(arg0);
    if (p != NULL) {
        LevelsSetBit(((s32)p - (s32)lbl_801DCB5C) >> 4);
    }
}

void CancelHint(void) {
    f32 temp_f0;
    f32 temp_f12;

    if ((void *) lbl_80409570 != NULL) {
        temp_f12 = (*(f32 *)((s8 *)(lbl_80409570) + (4)));
        if (temp_f12 != lbl_801A553C[0]) {
            temp_f0 = temp_f12 - lbl_801A5540[0];
            if (lbl_8040B1E4 < temp_f0) {
                lbl_8040B1E4 = temp_f0;
            }
        }
        (*(f32 *)((s8 *)(lbl_80409570) + (0xC))) = (f32) lbl_801A553C[0];
    }
}

#define UpdateRumble ((s32 (*)(s32 *))UpdateRumble)

#undef UpdateRumble
