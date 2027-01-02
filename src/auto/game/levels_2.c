#include "game/levels.h"

#include "numath/VuMath.h"

#include "lsw/aiscript.h"
#include "lsw/anims.h"
#include "lsw/apimenu.h"
#include "lsw/contexts.h"
#include "lsw/gametypes.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/effects.h"
#include "lsw/game.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/nucameratypes.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nutexanm.h"
#include "lsw/status.h"
#include "lsw/text.h"

void ViewCamSetActive(s32, s32);

s32 DebugMenu_ToggleOption2(void);

void AICreatureResumeScript(void *);

void UpdateRumble(void *);

s32 fn_800AC304(s32);

struct levels_ac698_s;

void DestroyCharacterScenes(struct levels_ac698_s *);

/* Retail .rodata 0x801A04A4..0x801A050C (stripped/unmatched pool). */
static const u32 unk_801A04A4[26] = {
    0x25693A25, 0x2E32693A, 0x252E3269, 0x2E252E32, 0x69000000, 0x25693A25, 0x2E32693A, 0x252E3269,
    0, 0x25693A25, 0x2E32692E, 0x252E3269, 0, 0x25693A25, 0x2E326900, 0x25692E25,
    0x2E326900, 0x25690000, 0, 0x45610000, 0x42700000, 0x3F800000, 0x42C80000, 0x3F800000,
    0x3E4CCCCD, 0x3DCCCCCD,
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

extern void *memset();

extern s32 lbl_803EAAA0[];

extern s32 lbl_804091E0;

extern void *memset();

extern s32 lbl_803E8690[];

extern s32 lbl_8040A64C;

extern void *memset();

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

void PartCollide(PART_s *object);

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

void MakeTime(s32 showHours, s32 showMinutes, s32 showFraction, char *buffer, f32 time)
{
    s32 hours;
    s32 minutes;
    s32 seconds;
    s32 fraction;

    if (time < lbl_801A04EC[0]) {
        time = lbl_801A04EC[0];
    }
    if (showHours != 0) {
        hours = (s32)(time / lbl_801A04F0[0]);
        minutes = (s32)NuFmod(time / lbl_801A04F4[0], lbl_801A04F4[0]);
    } else {
        hours = 0;
        minutes = (s32)(time / lbl_801A04F4[0]);
    }
    if (showHours == 0 && showMinutes == 0) {
        seconds = (s32)time;
    } else {
        seconds = (s32)NuFmod(time, lbl_801A04F4[0]);
    }
    fraction = (s32)(NuFmod(time, lbl_801A04F8[0]) * lbl_801A04FC[0]);
    if (buffer != NULL) {
        if (showHours != 0) {
            if (showFraction != 0) {
                sprintf(buffer, lbl_801A04A4, hours, minutes, seconds, fraction);
            } else {
                sprintf(buffer, lbl_801A04B8, hours, minutes, seconds);
            }
        } else if (showMinutes != 0) {
            if (showFraction != 0) {
                sprintf(buffer, lbl_801A04C8, minutes, seconds, fraction);
            } else {
                sprintf(buffer, lbl_801A04D8, minutes, seconds);
            }
        } else if (showFraction != 0) {
            sprintf(buffer, lbl_801A04E0, seconds, fraction);
        } else {
            sprintf(buffer, lbl_801A04E8, seconds);
        }
    }
}

void GameTiming(void)
{
    f32 target;
    f32 limit;
    f32 sample;
    f32 new_var;

    if (lbl_8040912C != 0) {
        LevelAdvanceClock(lbl_803E0108);
    } else {
        LevelAdvanceClock(NuRndrHackWaterLevel);
        LevelAdvanceClock(lbl_803EAB60);
        LevelAdvanceClock(lbl_803EAB70);
        lbl_8040AFA0 += lbl_80408E9C;
        ++lbl_80409138;
        if (lbl_8040AFAC == 0) {
            if (lbl_80408F20 == 0 && (gPlayer1Pointer[0] != 0 || gPlayer1Pointer[1] != 0)) {
                LevelAdvanceClock(lbl_803E8640);
            }
            LevelAdvanceClock(lbl_803E8420);
            UpdateGameMessages();
        }
    }
    LevelAdvanceClock(lbl_803E8394);
    LevelAdvanceClock(lbl_803E8650);
    sample = lbl_803E839C[0];
    limit = lbl_801A0504[0];
    lbl_8040AF10 = NuFmod(sample, limit) < lbl_801A0508[0];
    do {
        UpdateStats();
        new_var = lbl_8040AF74;
        target = lbl_8040AF88;
        if (new_var > target) {
            lbl_8040AF74 -= lbl_80408E9C;
            if (lbl_8040AF74 < target) {
                asm volatile("" : "+f"(target));
                goto clamp;
            }
            goto done;
        } else if (lbl_8040AF74 < target) {
            lbl_8040AF74 += lbl_80408E9C;
            if (lbl_8040AF74 > target) {
            clamp:
                lbl_8040AF74 = target;
            }
        }
    done:
        lbl_80409134 = ((lbl_80409134 * 0x24CD) - -1) & 0xFFFF;
    } while (0);
}

#define SAVE_SLOT_COUNT 3

extern RTLDATA ZeroRTL asm("lbl_803EAB80");
extern GameCamera GameCam asm("MenuHeader");
extern void InitTextStrings(void) asm("fn_800E333C");
extern worldinfo_s WorldInfo[2] asm("lbl_803DB158");
extern int ResetWorldInfo(worldinfo_s *world, int number);
extern void GameAISysInit(void);
extern void InitSurfaceInfo_(void) asm("InitSurfaceInfo");
extern int Language asm("lbl_8040B100");
extern void SetMusicVolume_(float volume) asm("SetMusicVolume");
extern void SetSoundVolume(float volume) asm("fn_8006DEB0");
extern int screen_y asm("lbl_8040AFD4");
extern GAMESAVE Game asm("lbl_803E0298");
extern int new_screen_y asm("lbl_8040AFCC");
extern int screen_x asm("lbl_8040AFD0");
extern int new_screen_x asm("lbl_8040AFC8");
extern void InitLanguageCount(void) asm("fn_8009CF2C");
extern AREADATA AData[22] asm("lbl_801DC074");
extern LEVELDATA LData[LEVEL_COUNT] asm("lbl_801D68E0");
extern EPISODEDATA EData[3] asm("lbl_801DC9C4");
extern int MaxAreaLevels asm("lbl_8040B0C4");
extern int SUPERKITPIECES asm("lbl_8040B0FC");
extern int PlaySfxById(int sfx, NUVEC *position) asm("fn_8006DE5C");
extern void SetAPIObjPlaySfxByIdFn(void (*fn)(int sound, NUVEC *place)) asm("fn_80095874");
extern void SetAnimBlendMode(int mode) asm("fn_80094F90");
extern int StoryCollectCount asm("lbl_8040B054");
extern COLLECTID_s CollectIDList[] asm("lbl_801D53C8");
extern int CollectCount asm("lbl_8040B044");
extern unsigned char CollectList[] asm("NuTimeBar_DefaultColours");
extern int CollectIDCount asm("lbl_8040B050");
extern void InitGameCData(void);
extern TIMER_s OverallGamePlayTimer asm("lbl_803E8640");
extern TIMER_s GlobalTimer asm("lbl_803E8394");
extern void MenuReset_(void) asm("MenuReset");
extern void DrawGameSlots_(MENU *menu, float y) asm("DrawGameSlots");
extern MENUFNINFO_s GameMenuInfo[28] asm("gMenuDefinitions");
extern void MenuInitialise(MENUFNINFO_s *kinds, int count, int languages, MENUSLOTSFN *slotsfn,
    int fade) asm("Menu_RegisterDescriptors");
extern void NuRandSetSeed_(int *state, int seed) asm("NuRandSetSeed");
extern void DebrisSetSeed(unsigned long seed) asm("fn_80064BEC");
extern void NuRandSeed_(unsigned long seed) asm("NuRandSeed");
extern int qseed asm("lbl_80409134");
extern void srand_(unsigned int seed) asm("srand");
extern void DrawAutoSaveIcon(void) asm("fn_800D5580");
extern int MakeSaveHash(void) asm("fn_800BA734");
extern void SaveSystemInitialise(int slots, int (*hashfn)(void), void *savedata, int size, int autosave,
    VoidFunction *iconfn) asm("fn_8007ABA0");
extern char unicodename[] asm("lbl_801BC8C4");
extern char *iconname asm("lbl_80408E90");
extern char *save_prodcode asm("lbl_80408E94");
extern void saveloadInit(char *prodcode, char *icon_name, void *title, unsigned short line_break) asm("fn_800411EC");
extern unsigned char DEFAULTVIBRATION asm("lbl_80409143");
extern float NuFmod_(float x, float y) asm("NuFmod");

static inline void DefaultOptions(OptionsState *options) {
    options->vibration = DEFAULTVIBRATION;
    options->surround = 0;
    options->music_volume = 10;
    options->sound_volume = DEFAULT_SOUND_VOLUME;
    options->screen_x = 0;
    options->screen_y = 0;
    options->volume = 10;
    options->music = 1;
}

static inline void ResetTimer_(TIMER_s *timer, float time) {
    timer->last_time = time;
    timer->time = time;
    timer->part = NuFmod_(time, 1.0f);
    timer->frame = 0;
}

void InitGame(void) {
    int i;
    int j;
    int k;
    EPISODEDATA *list;
    OptionsState *options;
    AREADATA *area;
    LEVELDATA *level;

    saveloadInit(save_prodcode, iconname, unicodename, 4);
    SaveSystemInitialise(SAVE_SLOT_COUNT, MakeSaveHash, &Game, sizeof(GAMESAVE), 1, DrawAutoSaveIcon);
    srand_(0);
    qseed = 12345;
    NuRandSeed_(0);
    DebrisSetSeed(0);
    NuRandSetSeed_(0, 0);
    MenuInitialise(GameMenuInfo, sizeof(GameMenuInfo) / sizeof(GameMenuInfo[0]), MENU_LANGUAGES, DrawGameSlots_, 1);
    MenuReset_();
    ResetTimer_(&GlobalTimer, 0.0f);
    ResetTimer_(&OverallGamePlayTimer, 0.0f);
    InitGameCData();

    CollectIDCount = 0;
    while (CollectIDCount < 63 && CollectIDList[CollectIDCount].id != NO_CHARACTER) {
        CollectIDCount++;
    }
    CollectCount = 0;
    while (CollectCount < 63 && CollectList[CollectCount] != NO_CHARACTER) {
        CollectCount++;
    }
    StoryCollectCount = 0;
    while (CollectIDList[StoryCollectCount].id != CHAR_STORMTROOPER) {
        StoryCollectCount++;
    }
    StoryCollectCount++;
    SetAnimBlendMode(2);
    SetAPIObjPlaySfxByIdFn(PlaySfxById);
    SUPERKITPIECES = 0;

    for (i = 0, list = EData; i < 3; i++, list++) {
        list->area_count = 0;
        while (list->area_count < 8 && list->areas[list->area_count] != -1) {
            if (!(AData[list->areas[list->area_count]].flags & AREAFLAG_ENDING)) {
                SUPERKITPIECES++;
            }
            list->area_count++;
        }
    }

    MaxAreaLevels = 0;
    for (i = 0, area = AData; i < AREA_COUNT; i++, area++) {
        area->save = &Game.areas[i];
        area->level_count = 0;
        if (area->levels) {
            while (area->levels[area->level_count] != -1) {
                area->level_count++;
            }
        }
        if (area->level_count > MaxAreaLevels) {
            MaxAreaLevels = area->level_count;
        }
        area->episode = -1;
        area->part = -1;
        for (j = 0; area->episode == -1 && j < 3; j++) {
            for (k = 0; area->episode == -1 && k < EData[j].area_count; k++) {
                if (EData[j].areas[k] == i) {
                    area->episode = j;
                    area->part = k;
                }
            }
        }
        if (area->name_id == -1) {
            area->name_id = 1;
        }
    }

    for (i = 0, level = LData; i < LEVEL_COUNT; i++, level++, area++) {
        if (level->name_id < 0 || level->name_id >= TTAB_SIZE) {
            level->name_id = 1;
        }
        level->area = -1;
        level->index_in_area = -1;
        for (j = 0; level->area == -1 && j < AREA_COUNT; j++) {
            for (k = 0; level->area == -1 && k < AData[j].level_count; k++) {
                if (AData[j].levels[k] == i) {
                    level->area = j;
                    level->index_in_area = k;
                }
            }
        }
        if (level->view.far_clip < 10.0f) {
            level->view.far_clip = 10.0f;
        } else if (level->view.far_clip > 20000.0f) {
            level->view.far_clip = 20000.0f;
        }
        if (level->view.near_clip < 0.001f) {
            level->view.near_clip = 0.001f;
        } else if (level->view.near_clip > 1.0f) {
            level->view.near_clip = 1.0f;
        }
        if (level->flags & LEVELFLAG_STATUS) {
            level->music = 12;
        }
    }
    InitLanguageCount();

    options = &Game.options;

    DefaultOptions(options);
    screen_x = new_screen_x = Game.options.screen_x;
    screen_y = new_screen_y = Game.options.screen_y;
    SetSoundVolume((unsigned int)options->sound_volume / 10.0f);
    SetMusicVolume_(((unsigned int)options->music_volume / 10.0f) * ((unsigned int)options->volume / 10.0f));
    Language = LANGUAGE_ENGLISH;
    InitSurfaceInfo_();
    GameAISysInit();
    ResetWorldInfo(&WorldInfo[0], -1);
    ResetWorldInfo(&WorldInfo[1], -1);
    InitTextStrings();
    memset(&GameCam, 0, sizeof(GameCam));
    memset(&ZeroRTL, 0, sizeof(ZeroRTL));
}

/* Retail .rodata 0x801A0528..0x801A1678 (stripped/unmatched pool). */
static const u32 unk_801A0528[1108] = {
    0x73686F70, 0x5F746F6F, 0x6C370000, 0x4E523337, 0x57310000, 0x73686F70, 0x5F746F6F, 0x6C330000,
    0x4C343439, 0x48440000, 0x73686F70, 0x5F746F6F, 0x6C350000, 0x49473732, 0x58340000, 0x73686F70,
    0x5F746F6F, 0x6C340000, 0x53485255, 0x42310000, 0x73686F70, 0x5F746F6F, 0x6C380000, 0x50554345,
    0x41540000, 0x73686F70, 0x5F746F6F, 0x6C320000, 0x4C443131, 0x36420000, 0x73686F70, 0x5F746F6F,
    0x6C360000, 0x52503932, 0x34570000, 0x73686F70, 0x5F746F6F, 0x6C390000, 0x59443737, 0x47430000,
    0x73686F70, 0x5F746F6F, 0x6C313000, 0x4D533939, 0x39510000, 0x73686F70, 0x5F746F6F, 0x6C310000,
    0x34505232, 0x38550000, 0, 0x3F800000, 0x6D61705F, 0x6C6F6F6B, 0, 0x6D61705F,
    0x63616D00, 0x73706C69, 0x74000000, 0x63616D5F, 0x73746172, 0x74000000, 0x66696E69, 0x73685F6C,
    0x696E6500, 0x706F696E, 0x745F6361, 0x6D310000, 0x706F696E, 0x745F6361, 0x6D000000, 0x73746172,
    0x745F6361, 0x6D000000, 0x73746172, 0x74000000, 0x6D697373, 0x696C6500, 0x626C6173, 0x74657267,
    0x6C6F775F, 0x626C7565, 0, 0x626C6173, 0x74657267, 0x6C6F775F, 0x72656400, 0x626C6173,
    0x74657267, 0x6C6F7700, 0x63610000, 0x64746600, 0x62766400, 0x76640000, 0x6D696E69, 0x5F72756E,
    0x6E65725F, 0x73686164, 0x6F770000, 0x6D696E69, 0x5F765F77, 0x696E675F, 0x73686164, 0x6F770000,
    0x6D696E69, 0x5F785F77, 0x696E675F, 0x73686164, 0x6F770000, 0x6D696E69, 0x5F776F6F, 0x6B69655F,
    0x6361745F, 0x73686164, 0x6F770000, 0x6D696E69, 0x5F65335F, 0x6A656469, 0x5F737461, 0x72666967,
    0x68746572, 0x5F736861, 0x646F7700, 0x6D696E69, 0x5F656D65, 0x7267656E, 0x63795F73, 0x6869705F,
    0x73686164, 0x6F770000, 0x6D696E69, 0x5F64726F, 0x70736869, 0x705F7368, 0x61646F77, 0,
    0x6D696E69, 0x5F736F6C, 0x61725F73, 0x61696C6F, 0x725F7368, 0x61646F77, 0, 0x6D696E69,
    0x5F617474, 0x655F7368, 0x61646F77, 0, 0x6D696E69, 0x5F67756E, 0x73686970, 0x5F736861,
    0x646F7700, 0x6D696E69, 0x5F64726F, 0x69645F73, 0x6861646F, 0x77000000, 0x6D696E69, 0x5F6A6564,
    0x695F7374, 0x61726669, 0x67687465, 0x725F7368, 0x61646F77, 0, 0x6D696E69, 0x5F736974,
    0x685F696E, 0x66696C74, 0x7261746F, 0x725F7368, 0x61646F77, 0, 0x6D696E69, 0x5F636F6E,
    0x74726F6C, 0x5F736869, 0x705F7368, 0x61646F77, 0, 0x6D696E69, 0x5F6E6162, 0x6F6F5F73,
    0x74617266, 0x69676874, 0x65725F73, 0x6861646F, 0x77000000, 0x6D696E69, 0x5F736562, 0x756C6261,
    0x5F706F64, 0x5F736861, 0x646F7700, 0x6D696E69, 0x5F726F79, 0x616C5F73, 0x74617273, 0x6869705F,
    0x73686164, 0x6F770000, 0x6D696E69, 0x5F67756E, 0x67616E5F, 0x626F6E67, 0x6F5F7368, 0x61646F77,
    0, 0x6D696E69, 0x5F726570, 0x75626C69, 0x635F6372, 0x75697365, 0x725F7368, 0x61646F77,
    0, 0x6D6F7573, 0x74616368, 0x65000000, 0x63726174, 0x65000000, 0x7A69705F, 0x72696E67,
    0, 0x636F696E, 0x5F736964, 0x65313000, 0x636F696E, 0x5F736964, 0x65390000, 0x636F696E,
    0x5F736964, 0x65380000, 0x636F696E, 0x5F736964, 0x65370000, 0x636F696E, 0x5F736964, 0x65360000,
    0x636F696E, 0x5F736964, 0x65350000, 0x636F696E, 0x5F736964, 0x65340000, 0x636F696E, 0x5F736964,
    0x65330000, 0x636F696E, 0x5F736964, 0x65320000, 0x636F696E, 0x5F736964, 0x65310000, 0x72697070,
    0x6C655F70, 0x7572706C, 0x65310000, 0x72697070, 0x6C655F70, 0x7572706C, 0x65000000, 0x72697070,
    0x6C655F62, 0x6C756531, 0, 0x72697070, 0x6C655F62, 0x6C756500, 0x72697070, 0x6C655F72,
    0x65643100, 0x72697070, 0x6C655F72, 0x65640000, 0x72697070, 0x6C655F67, 0x7265656E, 0x31000000,
    0x72697070, 0x6C655F67, 0x7265656E, 0, 0x696E666F, 0, 0x6D696E69, 0x5F6B6974,
    0x5F706963, 0x6B757000, 0x666C6174, 0x5F686561, 0x72740000, 0x68656172, 0x74000000, 0x626C7565,
    0x5F636F69, 0x6E340000, 0x626C7565, 0x5F636F69, 0x6E330000, 0x626C7565, 0x5F636F69, 0x6E320000,
    0x626C7565, 0x5F636F69, 0x6E310000, 0x676F6C64, 0x5F636F69, 0x6E340000, 0x676F6C64, 0x5F636F69,
    0x6E330000, 0x676F6C64, 0x5F636F69, 0x6E320000, 0x676F6C64, 0x5F636F69, 0x6E310000, 0x73696C76,
    0x65725F63, 0x6F696E34, 0, 0x73696C76, 0x65725F63, 0x6F696E33, 0, 0x73696C76,
    0x65725F63, 0x6F696E32, 0, 0x73696C76, 0x65725F63, 0x6F696E31, 0, 0x626C7565,
    0x5F70616E, 0x5F636F69, 0x6E000000, 0x676F6C64, 0x5F70616E, 0x5F636F69, 0x6E000000, 0x73696C76,
    0x65725F70, 0x616E5F63, 0x6F696E00, 0x626C7565, 0x5F706175, 0x73655F63, 0x6F696E00, 0x676F6C64,
    0x5F706175, 0x73655F63, 0x6F696E00, 0x73696C76, 0x65725F70, 0x61757365, 0x5F636F69, 0x6E000000,
    0x6A616E67, 0x6F5F726F, 0x636B6574, 0, 0x6C617033, 0, 0x6C617032, 0,
    0x6C617031, 0, 0x6172726F, 0x77000000, 0x67726565, 0x6E5F6775, 0x6E736869, 0x705F6963,
    0x6F6E0000, 0x7265645F, 0x67756E73, 0x6869705F, 0x69636F6E, 0, 0x79656C6C, 0x6F775F73,
    0x74617266, 0x69676874, 0x65725F69, 0x636F6E00, 0x7265645F, 0x73746172, 0x66696768, 0x7465725F,
    0x69636F6E, 0, 0x626C7565, 0x5F706F64, 0x5F69636F, 0x6E000000, 0x67726565, 0x6E5F706F,
    0x645F6963, 0x6F6E0000, 0x69636F6E, 0x5F626163, 0x6B5F6E65, 0x75747261, 0x6C000000, 0x69636F6E,
    0x5F626163, 0x6B5F626C, 0x75650000, 0x69636F6E, 0x5F626163, 0x6B5F6772, 0x65656E00, 0x7072696E,
    0x63657373, 0x5F6C6569, 0x615F6963, 0x6F6E0000, 0x71756573, 0x74696F6E, 0x5F69636F, 0x6E000000,
    0x626F6479, 0x5F677561, 0x72645F69, 0x636F6E00, 0x776F6F6B, 0x69655F69, 0x636F6E00, 0x72656265,
    0x6C5F7472, 0x6F6F7065, 0x725F6963, 0x6F6E0000, 0x726F7961, 0x6C5F6775, 0x6172645F, 0x69636F6E,
    0, 0x70616C70, 0x6174696E, 0x655F6963, 0x6F6E0000, 0x616D6964, 0x616C615F, 0x73656E61,
    0x746F725F, 0x69636F6E, 0, 0x7061646D, 0x655F6963, 0x6F6E0000, 0x6A616E67, 0x6F5F6665,
    0x74745F69, 0x636F6E00, 0x616D6964, 0x616C615F, 0x70696C6F, 0x745F6963, 0x6F6E0000, 0x6D616365,
    0x5F77696E, 0x64755F65, 0x335F6963, 0x6F6E0000, 0x67656F6E, 0x6F736961, 0x6E5F6963, 0x6F6E0000,
    0x64726F69, 0x64656B61, 0x5F69636F, 0x6E000000, 0x636F756E, 0x745F646F, 0x6F6B755F, 0x69636F6E,
    0, 0x6B69745F, 0x66697374, 0x6F5F6963, 0x6F6E0000, 0x6B695F61, 0x64696D75, 0x6E64695F,
    0x69636F6E, 0, 0x73686161, 0x6B5F7469, 0x5F69636F, 0x6E000000, 0x6C756D69, 0x6E617265,
    0x5F69636F, 0x6E000000, 0x64617274, 0x685F6D61, 0x756C5F69, 0x636F6E00, 0x64617274, 0x685F7369,
    0x64696F75, 0x735F6963, 0x6F6E0000, 0x636C6F6E, 0x655F696E, 0x74727564, 0x65725F69, 0x636F6E00,
    0x636C6F6E, 0x655F7761, 0x6C6B6572, 0x5F69636F, 0x6E000000, 0x636C6F6E, 0x655F7377, 0x616D705F,
    0x69636F6E, 0, 0x636C6F6E, 0x655F7361, 0x6E645F69, 0x636F6E00, 0x636C6F6E, 0x655F7069,
    0x6C6F745F, 0x69636F6E, 0, 0x636C6F6E, 0x655F7472, 0x6F6F7065, 0x725F6533, 0x5F69636F,
    0x6E000000, 0x67726965, 0x766F7573, 0x5F69636F, 0x6E000000, 0x706B5F64, 0x726F6964, 0x5F69636F,
    0x6E000000, 0x676F6E6B, 0x5F64726F, 0x69645F69, 0x636F6E00, 0x626F6261, 0x5F666574, 0x745F626F,
    0x795F6963, 0x6F6E0000, 0x62617474, 0x6C655F64, 0x726F6964, 0x5F737570, 0x65725F69, 0x636F6E00,
    0x62617474, 0x6C655F64, 0x726F6964, 0x5F736563, 0x5F69636F, 0x6E000000, 0x62617474, 0x6C655F64,
    0x726F6964, 0x5F67656F, 0x5F69636F, 0x6E000000, 0x62617474, 0x6C655F64, 0x726F6964, 0x5F636F6D,
    0x5F69636F, 0x6E000000, 0x62617474, 0x6C655F64, 0x726F6964, 0x5F69636F, 0x6E000000, 0x796F6461,
    0x5F69636F, 0x6E000000, 0x6D616365, 0x5F77696E, 0x64755F69, 0x636F6E00, 0x73746F72, 0x6D5F7472,
    0x6F6F7065, 0x725F6963, 0x6F6E0000, 0x636C6F6E, 0x655F7472, 0x6F6F7065, 0x725F6963, 0x6F6E0000,
    0x63686577, 0x62616363, 0x615F6963, 0x6F6E0000, 0x63337030, 0x5F69636F, 0x6E000000, 0x74633134,
    0x5F69636F, 0x6E000000, 0x616D6964, 0x616C615F, 0x69636F6E, 0, 0x6A61726A, 0x61725F69,
    0x636F6E00, 0x70616E61, 0x6B615F69, 0x636F6E00, 0x7061646D, 0x655F636C, 0x61776564, 0x5F69636F,
    0x6E000000, 0x7061646D, 0x655F6261, 0x74746C65, 0x5F69636F, 0x6E000000, 0x7061646D, 0x655F6765,
    0x6F5F6963, 0x6F6E0000, 0x71756967, 0x6F6E5F69, 0x636F6E00, 0x72347031, 0x375F6963, 0x6F6E0000,
    0x72326432, 0x5F69636F, 0x6E000000, 0x6F626977, 0x616E5F65, 0x335F6963, 0x6F6E0000, 0x6F626977,
    0x616E5F6A, 0x6564695F, 0x69636F6E, 0, 0x6F626977, 0x616E5F70, 0x61646177, 0x616E5F69,
    0x636F6E00, 0x616E616B, 0x696E5F76, 0x61646572, 0x5F69636F, 0x6E000000, 0x616E616B, 0x696E5F6A,
    0x6564695F, 0x69636F6E, 0, 0x616E616B, 0x696E5F70, 0x61646177, 0x616E5F69, 0x636F6E00,
    0x616E616B, 0x696E5F62, 0x6F795F69, 0x636F6E00, 0x626C6173, 0x7465725F, 0x73696C6C, 0x795F7265,
    0x66000000, 0x626C6173, 0x7465725F, 0x636C6173, 0x7369635F, 0x72656600, 0x626C6173, 0x7465725F,
    0x62696767, 0x65725F72, 0x65660000, 0x62727573, 0x685F7265, 0x66000000, 0x6375705F, 0x72656600,
    0x67726565, 0x6E5F626C, 0x6F625F67, 0x6C6F775F, 0x72656600, 0x67726565, 0x6E5F626C, 0x6F625F72,
    0x65660000, 0x626C6173, 0x7465725F, 0x626C7565, 0x5F726566, 0, 0x626F7763, 0x61737465,
    0x725F7265, 0x66000000, 0x62656E74, 0x6C696768, 0x74736162, 0x72655F72, 0x65660000, 0x646F7562,
    0x6C656C69, 0x67687473, 0x61627265, 0x676C6F77, 0x5F726566, 0, 0x646F7562, 0x6C656C69,
    0x67687473, 0x61627265, 0x7265645F, 0x72656600, 0x6C696768, 0x74736162, 0x7265676C, 0x6F777075,
    0x72706C65, 0x5F726566, 0, 0x6C696768, 0x74736162, 0x72657075, 0x72706C65, 0x5F726566,
    0, 0x6C696768, 0x74736162, 0x7265676C, 0x6F775F72, 0x65660000, 0x6C696768, 0x74736162,
    0x7265626C, 0x75655F72, 0x65660000, 0x6C696768, 0x74736162, 0x7265676C, 0x6F776772, 0x65656E5F,
    0x72656600, 0x6C696768, 0x74736162, 0x72656772, 0x65656E5F, 0x72656600, 0x6C696768, 0x74736162,
    0x7265676C, 0x6F777265, 0x645F7265, 0x66000000, 0x6C696768, 0x74736162, 0x72657265, 0x645F7265,
    0x66000000, 0x6A656469, 0x5F737461, 0x72666967, 0x68746572, 0x5F626C61, 0x73746572, 0x626F6C74,
    0x676C6F77, 0x5F726566, 0, 0x6A656469, 0x5F737461, 0x72666967, 0x68746572, 0x5F626C61,
    0x73746572, 0x626F6C74, 0x5F726566, 0, 0x646F7562, 0x6C655F62, 0x6C617374, 0x6572626F,
    0x6C74476C, 0x6F775F72, 0x65660000, 0x646F7562, 0x6C655F62, 0x6C617374, 0x6572626F, 0x6C745F72,
    0x65660000, 0x626C6173, 0x74657262, 0x6F6C7467, 0x6C6F775F, 0x626C7565, 0x5F726566, 0,
    0x626C6173, 0x74657262, 0x6F6C745F, 0x626C7565, 0x5F726566, 0, 0x626C6173, 0x74657262,
    0x6F6C7467, 0x6C6F775F, 0x67726565, 0x6E5F7265, 0x66000000, 0x626C6173, 0x74657262, 0x6F6C745F,
    0x67726565, 0x6E5F7265, 0x66000000, 0x626C6173, 0x74657262, 0x6F6C7467, 0x6C6F775F, 0x7265645F,
    0x72656600, 0x626C6173, 0x74657262, 0x6F6C745F, 0x7265645F, 0x72656600, 0x626C6173, 0x74657262,
    0x6F6C7467, 0x6C6F775F, 0x72656600, 0x626C6173, 0x74657262, 0x6F6C745F, 0x72656600, 0x646F7562,
    0x6C656C69, 0x67687473, 0x61627265, 0x68616E64, 0x6C655F72, 0x65660000, 0x6C696768, 0x74736162,
    0x72656861, 0x6E646C65, 0x5F726566, 0, 0x70697374, 0x6F6C6368, 0x726F6D65, 0x5F726566,
    0, 0x70697374, 0x6F6C6772, 0x65795F72, 0x65660000, 0x77616C6B, 0x69655F74, 0x616C6B69,
    0x655F7265, 0x66000000, 0x64657374, 0x726F7965, 0x72736869, 0x656C645F, 0x7265645F, 0x72656600,
    0x64657374, 0x726F7965, 0x72736869, 0x656C645F, 0x72656600, 0x626C6173, 0x7465725F, 0x72656600,
    0x626C6173, 0x7465725F, 0x73696C6C, 0x79000000, 0x626C6173, 0x7465725F, 0x636C6173, 0x73696300,
    0x626C6173, 0x7465725F, 0x62696767, 0x65720000, 0x62727573, 0x68000000, 0x6D756700, 0x67726565,
    0x6E5F626C, 0x6F625F67, 0x6C6F7700, 0x67726565, 0x6E5F626C, 0x6F620000, 0x626C6173, 0x7465725F,
    0x626C7565, 0, 0x626F7763, 0x61737465, 0x72000000, 0x62656E74, 0x6C696768, 0x74736162,
    0x72650000, 0x646F7562, 0x6C656C69, 0x67687473, 0x61627265, 0x676C6F77, 0, 0x646F7562,
    0x6C656C69, 0x67687473, 0x61627265, 0x72656400, 0x6C696768, 0x74736162, 0x7265676C, 0x6F777075,
    0x72706C65, 0, 0x6C696768, 0x74736162, 0x72657075, 0x72706C65, 0, 0x6C696768,
    0x74736162, 0x7265676C, 0x6F770000, 0x6C696768, 0x74736162, 0x7265626C, 0x75650000, 0x6C696768,
    0x74736162, 0x7265676C, 0x6F776772, 0x65656E00, 0x6C696768, 0x74736162, 0x72656772, 0x65656E00,
    0x6C696768, 0x74736162, 0x7265676C, 0x6F777265, 0x64000000, 0x6C696768, 0x74736162, 0x72657265,
    0x64000000, 0x6A656469, 0x5F737461, 0x72666967, 0x68746572, 0x5F626C61, 0x73746572, 0x426F6C74,
    0x676C6F77, 0, 0x6A656469, 0x5F737461, 0x72666967, 0x68746572, 0x5F626C61, 0x73746572,
    0x426F6C74, 0, 0x646F7562, 0x6C655F62, 0x6C617374, 0x6572426F, 0x6C74676C, 0x6F770000,
    0x646F7562, 0x6C655F62, 0x6C617374, 0x6572426F, 0x6C740000, 0x626C6173, 0x74657262, 0x6F6C7467,
    0x6C6F775F, 0x626C7565, 0, 0x626C6173, 0x74657262, 0x6F6C745F, 0x626C7565, 0,
    0x626C6173, 0x74657262, 0x6F6C7467, 0x6C6F775F, 0x67726565, 0x6E000000, 0x626C6173, 0x74657262,
    0x6F6C745F, 0x67726565, 0x6E000000, 0x626C6173, 0x74657262, 0x6F6C7467, 0x6C6F775F, 0x72656400,
    0x626C6173, 0x74657262, 0x6F6C745F, 0x72656400, 0x626C6173, 0x74657262, 0x6F6C7467, 0x6C6F7700,
    0x626C6173, 0x74657262, 0x6F6C7400, 0x646F7562, 0x6C656C69, 0x67687473, 0x61627265, 0x68616E64,
    0x6C650000, 0x6C696768, 0x74736162, 0x72656861, 0x6E646C65, 0, 0x70697374, 0x6F6C6368,
    0x726F6D65, 0, 0x70697374, 0x6F6C6772, 0x65790000, 0x77616C6B, 0x69655F74, 0x616C6B69,
    0x65000000, 0x64657374, 0x726F7965, 0x72736869, 0x656C645F, 0x72656400, 0x64657374, 0x726F7965,
    0x72736869, 0x656C6400, 0x626C6173, 0x74657200, 0x6D656D5F, 0x63617264, 0, 0x70617261,
    0x6C6C6178, 0, 0x3F800000, 0x3DCCCCCD, 0x3F000000, 0x73747566, 0x665C7374, 0x61726669,
    0x656C642E, 0x67736300, 0x62616C6C, 0x31000000, 0x62616C6C, 0x32000000, 0x62616C6C, 0x33000000,
    0x62616C6C, 0x34000000, 0x3F000000, 0x3F800000, 0, 0x41200000, 0x42480000, 0x42C80000,
    0x43160000, 0x437A0000, 0x40000000, 0x41700000,
};

void NewGame(void) {
    MenuResetPrefix *prefix = (MenuResetPrefix *)lbl_803E0298;
    MenuToggle *toggle;
    s32 i;

    *(MenuResetWords *)lbl_803E04B8 = prefix->saved;
    memset(lbl_803E0298, 0, 0x210);
    prefix->saved = *(MenuResetWords *)lbl_803E04B8;
    fn_800E32F8(lbl_8040B100);
    ((u8 *)prefix)[1] = 5;
    ((DMH1Tbl *)prefix)->e[(s8)lbl_801DC9C8[0]].a = 1;
    ((s32 *)prefix)[0x1D8 / sizeof(s32)] |= 0x18;
    fn_800AC384();
    lbl_80409074[0] = 3;
    lbl_80409074[1] = 4;
    i = 10;
    lbl_804093E0 = 0;
    toggle = (MenuToggle *)lbl_801D5994;
    do {
        toggle[i - 1].on = 0;
    } while (--i != 0);
}

void Menu_NavigateForward(void)
{
    f32 remainder;
    f32 waterLevel;
    s32 *players;
    s32 *seedPlayers;
    s32 seed;
    s32 index;
    u8 *menuTable;
    struct LevelsMenuSeedEntry *seedTable;
    u16 *entryValue;
    s32 player;
    s32 seedPlayer;
    s32 playerCount;
    s32 objectCount;
    u8 menuFlag;
    u8 *object;

    waterLevel = lbl_801A05F0[0];
    NuRndrHackWaterLevel[0] = waterLevel;
    NuRndrHackWaterLevel[1] = waterLevel;
    NuRndrHackWaterLevel[2] = NuFmod(waterLevel, lbl_801A05F4[0]);
    *(s32 *)&NuRndrHackWaterLevel[3] = 0;
    lbl_803E8420[0] = waterLevel;
    lbl_803E8420[1] = waterLevel;
    lbl_803E8420[2] = NuFmod(waterLevel, lbl_801A05F4[0]);
    *(s32 *)&lbl_803E8420[3] = 0;
    lbl_803E0108[0] = waterLevel;
    lbl_8040AFA0 = waterLevel;
    lbl_80409138 = 0;
    lbl_803E0108[1] = waterLevel;
    remainder = NuFmod(waterLevel, lbl_801A05F4[0]);
    *(volatile s32 *)&lbl_803E0108[3] = 0;
    *(volatile f32 *)&lbl_803E0108[2] = remainder;
    if (lbl_80409148 != -1) {
        Menu_Open(lbl_80409148, -1, -1);
        lbl_80409148 = -1;
    } else if (lbl_80409410->unk1A8->flags & 2) {
        Menu_Open(-1, -1, -1);
    }
    players = gPlayer1Pointer;
    do {
        player = *players++;
        if (player != 0) {
            ResetPlayer(player, 1, 0, 1);
        }
    } while ((s32)players < (s32)(gPlayer1Pointer + 8));

    fn_80103D18();
    fn_800ABCC8();
    ResetPanelPositions();
    if (lbl_80409410->unk1AC != NULL) {
        s32 offset = lbl_80409410->unk19C;

        /* Keep the table base relocation separate from the displacement. */
        __asm__ volatile("" : "+r"(offset) : : "memory");
        menuTable = (u8 *)lbl_803E0298;
        __asm__("" : "+r"(menuTable), "+r"(offset));
        menuTable += 0x114;
        menuFlag = menuTable[offset * 8];
    } else {
        menuFlag = 0;
    }
    lbl_804093B0 = -1;
    lbl_8040913C = -1;
    lbl_8040B104 = menuFlag;
    SetHint(-1, 0);

    fn_80103F64();
    ResetHints();
    ResetTransfers();
    lbl_803E8650[0] = lbl_801A05F0[0];
    lbl_803E8650[1] = lbl_801A05F0[0];
    lbl_803E8650[2] = NuFmod(lbl_801A05F0[0], lbl_801A05F4[0]);
    *(s32 *)&lbl_803E8650[3] = 0;
    ResetPodStuff();

    playerCount = 8;
    seedPlayers = gPlayer1Pointer;
    seedTable = lbl_801E15E8;
    do {
        seedPlayer = *seedPlayers++;
        if (seedPlayer != 0) {
            entryValue = (u16 *)(*(u8 **)(seedPlayer + 0xEEC) + 0x148);
            seed = (lbl_80409134 * 0x24CD + 1) & 0xFFFF;
            index = seed / 21846;
            lbl_80409134 = seed;
            *entryValue = ((struct LevelsMenuSeedEntry *)((u8 *)seedTable + index * 0x34))->value;
        }
    } while (--playerCount != 0);

    ResetRepeatSfx();
    object = lbl_80409430;
    if (lbl_8040B058 > 0) {
        objectCount = lbl_8040B058;
        do {
            if ((*(u32 *)(object + 0x20C) & 0x80080000) == 0x80080000) {
                *(s32 *)(object + 0xF28) |= 0x100000;
            }
            object += 0x1098;
        } while (--objectCount != 0);
    }
}

void DrawParallax(void) {
    struct numtx_s matrix;
    struct nuvec_s scale;
    struct numtx_s aligned;

    if (lbl_80409154 != 0) {
        struct numtx_s *result;
        f32 value = *(f32 *)(lbl_8040AF5C + 0x4C) * lbl_801A1614[0] * lbl_801A1618[0];
        scale.x = scale.y = scale.z = value;
        fn_8000DCE0(&matrix, &scale);
        result = &matrix;
        matrix._30 = *(f32 *)((u8 *)lbl_8040AFE4 + 0x70);
        matrix._31 = *(f32 *)((u8 *)lbl_8040AFE4 + 0x74);
        matrix._32 = *(f32 *)((u8 *)lbl_8040AFE4 + 0x78);
        if (*(s32 *)((u8 *)lbl_80409410 + 0x774) != 0) {
            if ((u32)result & 8) {
                aligned = matrix;
                result = &aligned;
            }
            NuSpecialDrawAt((struct nuhspecial_s *)((u8 *)lbl_80409410 + 0x76C), result);
        }
    }
}

void DrawStarField(f32 intensity) {
    struct numtx_s matrix;
    u8 *state;
    u8 *modes;
    u32 index;
    f32 elapsed;
    s32 level;
    s32 i;
    u8 *base;
    s32 *special;

    if (lbl_80408F64 != 0) {
        level = lbl_80409410->unk198;
        if (level == 0x7C) {
            intensity *= lbl_8040B0BC;
        } else if (level == 0x7D && lbl_8040B060[0] == 3) {
            intensity *= lbl_8040B0E4;
        } else if (GetMenuID() == 0x1B) {
            state = (u8 *)lbl_801DCF5C;
            index = state[0x4E];
            modes = state + 0x30;
            if (modes[index] == 0xD) {
                elapsed = *(f32 *)(state + 0x44);
                if (elapsed < lbl_801A1650[0]) {
                    intensity = lbl_801A1654[0] - 2.0f * elapsed;
                } else {
                    intensity = lbl_801A1658[0];
                }
            }
        }
        if (intensity > lbl_801A1658[0]) {
            base = (u8 *)lbl_803E8660;
            for (i = 0; i < 4; i++) {
                special = (s32 *)(i * 0xC + (u32)base);
                if (NuSpecialExists(special) != 0) {
                    matrix = *(struct numtx_s *)NuSpecialGetDrawMtx(special);
                    fn_800272A0((s32 *)(i * 0xC + (u32)base), (s32)&matrix, intensity);
                }
            }
        }
    }
}

void DaveSetSoundFadeDist(void) {
    u8 *options;
    u8 *volume;
    f32 divisor;

    if (lbl_80409410 != NULL) {
        options = (u8 *)lbl_803E0298;
        options[6] = 8;
        options[7] = 9;
        switch (lbl_80409410->unk19C) {
        case 3:
            options[6] = 8;
            options[7] = 5;
            lbl_80408284 = lbl_801A165C[0];
            lbl_80408288 = lbl_801A1660[0];
            break;
        case 9:
            options[7] = 9;
            options[6] = 7;
            break;
        case 10:
            lbl_80408284 = lbl_801A1664[0];
            lbl_80408288 = lbl_801A1668[0];
            break;
        case 13:
            options[6] = 8;
            options[7] = 10;
            lbl_80408284 = lbl_801A1664[0];
            lbl_80408288 = lbl_801A166C[0];
            break;
        default:
            lbl_80408284 = lbl_801A1670[0];
            lbl_80408288 = lbl_801A1674[0];
            break;
        }
        if (lbl_80409410->unk1A8->flags & 0x4000) {
            lbl_803E029F[0] = 4;
        }
        divisor = lbl_801A165C[0];
        volume = lbl_803E029C;
        fn_8006DEB0(((f32)(f64)volume[2] / divisor) * ((f32)(f64)volume[4] / divisor));
        SetMusicVolume(((f32)(f64)volume[3] / divisor) * ((f32)(f64)volume[4] / divisor));
    }
}

/* Retail .rodata 0x801A1680..0x801A1778 (stripped/unmatched pool). */
static const u32 unk_801A1680[62] = {
    0x46726565, 0x706C6179, 0, 0x44726F69, 0x64000000, 0x4A656469, 0, 0x4E6F6E4A,
    0x65646900, 0x70617274, 0x79000000, 0x496E4163, 0x74697665, 0, 0x636F6C6C, 0x61707369,
    0x6E675F6D, 0x75736800, 0x6176616C, 0x616E6368, 0x65000000, 0x6C696674, 0x5F757000, 0x706F7765,
    0x725F6131, 0, 0x706F7765, 0x725F6231, 0, 0x706C6174, 0x74657231, 0,
    0x706C6174, 0x74657232, 0, 0x706C6174, 0x74657233, 0, 0x706C6174, 0x74657234,
    0, 0x706C6174, 0x74657235, 0, 0x706C6174, 0x74657236, 0, 0x706C6174,
    0x74657237, 0, 0x706C6174, 0x74657238, 0, 0x676F626C, 0x65743800, 0x73687574,
    0x74657233, 0, 0, 0x40400000, 0x3F800000, 0x40000000,
};

void NewStatusBackColours(void)
{
    s32 random1;
    s32 random2;
    s32 random3;
    s32 random4;
    s32 random5;
    s32 random6;

    random1 = ((lbl_80409134 * 0x24CD) + 1) & 0xFFFF;
    random2 = ((random1 * 0x24CD) + 1) & 0xFFFF;
    random3 = ((random2 * 0x24CD) + 1) & 0xFFFF;
    lbl_80409160 = (f32)random1 * lbl_801A1780[0] * lbl_801A1784[0];
    random4 = ((random3 * 0x24CD) + 1) & 0xFFFF;
    lbl_80409164 = (f32)random2 * lbl_801A1780[0] * lbl_801A1784[0];
    random5 = ((random4 * 0x24CD) + 1) & 0xFFFF;
    lbl_80409168 = (f32)random3 * lbl_801A1780[0] * lbl_801A1784[0];
    random6 = ((random5 * 0x24CD) + 1) & 0xFFFF;
    lbl_8040916C = (f32)random4 * lbl_801A1780[0] * lbl_801A1784[0];
    lbl_80409134 = random6;
    lbl_80409170 = (f32)random5 * lbl_801A1780[0] * lbl_801A1784[0];
    lbl_80409174 = (f32)random6 * lbl_801A1780[0] * lbl_801A1784[0];
}

/* Retail .rodata 0x801A1780..0x801A1788 (stripped/unmatched pool). */
static const u32 unk_801A1780[2] __attribute__((section(".rodata"))) = { 0x37800080, 0x41800000 };

void fn_800B5948(void)
{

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

#define COLOR(red, green, blue) (0x80000000 | ((blue) & 0xFF) << 16 | ((green) & 0xFF) << 8 | ((red) & 0xFF))

extern STATUSPACKET_s StatusPacket asm("lbl_801DCF5C");
extern int GetMenuID_(void) asm("GetMenuID");
extern float CreditsAlpha asm("lbl_8040B0E4");
extern unsigned char LevFlag[] asm("lbl_8040B060");
extern worldinfo_s *WORLD asm("lbl_80409410");
extern float newgamealpha asm("lbl_8040B0BC");
extern float status_bot_b asm("lbl_8040918C");
extern float status_bot_g asm("lbl_80409188");
extern float status_bot_r asm("lbl_80409184");
extern float status_top_b asm("lbl_80409180");
extern float status_top_g asm("lbl_8040917C");
extern float status_top_r asm("lbl_80409178");
extern void UpdateStarFieldColours(void) asm("fn_800B5948");
extern float MainRenderTime asm("lbl_8040AF74");
extern NUCAMERA *pNuCam asm("lbl_8040AF5C");

void GameDisplaySettings(unsigned int *colors) {
    LEVELVIEW *view = &WORLD->level_data->view;

    if (view->far_clip < 10.0f) {
        pNuCam->farclip = 10.0f;
    } else if (view->far_clip > 20000.0f) {
        pNuCam->farclip = 20000.0f;
    } else {
        pNuCam->farclip = view->far_clip;
    }
    if (view->near_clip < 0.001f) {
        pNuCam->nearclip = 0.001f;
    } else if (view->near_clip > 1.0f) {
        pNuCam->nearclip = 1.0f;
    } else {
        pNuCam->nearclip = view->near_clip;
    }

    if (WORLD->level == LEVEL_TITLES || WORLD->level_data->flags & LEVELFLAG_STATUS || MainRenderTime < 1.0f
        || WORLD->level == LEVEL_CREDITS) {
        int red[2];
        int green[2];
        int blue[2];
        float bright;

        UpdateStarFieldColours();
        red[0] = status_top_r;
        green[0] = status_top_g;
        blue[0] = status_top_b;
        red[1] = status_bot_r;
        green[1] = status_bot_g;
        blue[1] = status_bot_b;
        if (WORLD->level == LEVEL_TITLES) {
            bright = newgamealpha;
        } else if (WORLD->level == LEVEL_CREDITS && LevFlag[0] == 3) {
            bright = CreditsAlpha;
        } else if (GetMenuID_() == MENU_STATUS_SCREEN && StatusPacket.steps[StatusPacket.step] == STATUSSTEP_LEAVE) {
            if (StatusPacket.time < 0.5f) {
                bright = 1.0f - StatusPacket.time * 2.0f;
            } else {
                bright = 0.0f;
            }
        } else {
            bright = 1.0f;
        }
        if (bright != 1.0f) {
            red[0] *= bright;
            green[0] *= bright;
            blue[0] *= bright;
            red[1] *= bright;
            green[1] *= bright;
            blue[1] *= bright;
        }
        colors[0] = COLOR(red[0], green[0], blue[0]);
        colors[1] = COLOR(red[1], green[1], blue[1]);
    } else {
        colors[0] = COLOR(view->back_r_top, view->back_g_top, view->back_b_top);
        colors[1] = COLOR(view->back_r_bottom, view->back_g_bottom, view->back_b_bottom);
    }
}

/* Retail .rodata 0x801A17A8..0x801A1914 (stripped/unmatched pool). */
static const u32 unk_801A17A8[91] = {
    0x41A00000, 0x426C6173, 0x74486974, 0, 0x3F333333, 0x53616244, 0x6566426C, 0x61730000,
    0x426C6173, 0x74526963, 0, 0x506F645F, 0x5475736B, 0x48697400, 0x3F000000, 0x3DCCCCCD,
    0x43300000, 0x80000000, 0x37800080, 0x46800000, 0xC5AAA800, 0, 0x3F800000, 0x45C71800,
    0xC4E38000, 0x41000000, 0x3F333333, 0x3E800000, 0x3F333333, 0x46696768, 0x7465724C, 0x61736572,
    0, 0x506F6458, 0x5F547573, 0x6B656E42, 0x6C617374, 0, 0x4244426C, 0x61737400,
    0x4444426C, 0x61737400, 0x416D6942, 0x6C617374, 0, 0x4753426C, 0x61737400, 0x426C6173,
    0x74657200, 0x53745472, 0x426C6173, 0x74000000, 0x53424442, 0x6C617374, 0, 0x43686577,
    0x79426F77, 0x63000000, 0x4A67426C, 0x61737400, 0x47435F47, 0x756E7368, 0x6970426C, 0x61737465,
    0x72466972, 0x65000000, 0x4B61735F, 0x57616C6B, 0x65725F46, 0x69726500, 0x54726169, 0x6E44726F,
    0x6964426C, 0x61737400, 0, 0x3F800000, 0x3EAAAAAB, 0x40000000, 0x3E800000, 0x3F000000,
    0x40400000, 0x3C23D70A, 0x3ECCCCCD, 0x3F333333, 0, 0x3E4CCCCD, 0x3ECCCCCD, 0x3F333333,
    0x42700000, 0x40400000, 0x40600000,
};

void SetBoltColour(u8 *object)
{
    /* The four cases join the pack tail with the bytes in fixed registers. */
    register u32 high __asm__("r0");
    register u32 next __asm__("r9");
    register u32 third __asm__("r11");
    register u32 low __asm__("r10");

    switch (object[0xE4]) {
    case 2:
    case 9:
        LOAD_BOLT_PACK_BYTES(lbl_804091CB, lbl_804091CA, lbl_804091C9, lbl_804091C8);
    pack:
        __asm__ volatile("" : "+r"(high), "+r"(next), "+r"(third), "+r"(low));
        high |= next;
        __asm__("" : "+r"(high), "+r"(third));
        third <<= 8;
        __asm__("" : "+r"(high), "+r"(third));
        high |= third;
        *(u32 *)(object + 0xDC) = high | low;
        return;
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
        LOAD_BOLT_PACK_BYTES(lbl_804091CF, lbl_804091CE, lbl_804091CD, lbl_804091CC);
        goto pack;
    case 4:
        LOAD_BOLT_PACK_BYTES(lbl_804091D3, lbl_804091D2, lbl_804091D1, lbl_804091D0);
        goto pack;
    default:
        LOAD_BOLT_PACK_BYTES(lbl_804091C7, lbl_804091C6, lbl_804091C5, lbl_804091C4);
        goto pack;
    }
}

#undef LOAD_BOLT_PACK_BYTES

void BoltDebris(u8 *bolt, struct nuvec_s *positions, s32 index, const struct nuvec_s *direction) {
    struct nuvec_s *position;
    struct nuvec_s *selected;
    u8 *object;
    s32 i;
    s32 effects;
    s32 particleEffects;
    s8 particle;
    s8 effect;

    effect = -1;
    if (bolt[0xE4] == 6) {
        effect = 0x3F;
    } else {
        object = *(u8 **)bolt;
        if (object != NULL) {
            switch (*(s16 *)(object + 0x1074)) {
            case 0x79:
            case 0x39:
                effect = 0x2A;
                break;
            case 0x5D:
                effect = 0x2C;
                break;
            }
        }
    }
    if (bolt[0xE6] == 0x34) {
        effect = 0x34;
    }
    if (effect != -1) {
        effects = lbl_80409410->unk1B8;
        if (index == -1) {
            selected = positions + 1;
        } else {
            selected = &positions[index];
        }
        AddGameDebris(effects, effect, (s32)selected);
        return;
    }

    position = positions;
    i = 0;
    do {
        if (bolt[0xE5] != 0 && index == -1 && i != 1) {
            goto next;
        }
        if (index != -1 && index != i) {
            goto next;
        }
        if (direction != NULL) {
            particleEffects = lbl_80409410->unk1B8;
            particle = (s8)bolt[0xE6];
            AddGameDebrisMom((struct socksys_fx_s *)particleEffects, particle, position,
                        ParticlesPerFrame(lbl_801A17A8[0], lbl_80408E9C), direction);
        } else {
            AddGameDebris(lbl_80409410->unk1B8, (s8)bolt[0xE6], (s32)&positions[i]);
        }
next:
        i++;
        position++;
    } while (i <= 2);
}

void BoltHitPlat(u8 *bolt) {
    void *position;
    u8 *object;
    u8 *owner;
    u8 *rumbleObject;
    char *entry;
    struct NUTURRET_s *turrets;
    s32 controller;
    s32 force;
    u8 *player;
    s32 platform;
    u8 *record;
    s32 count;

    position = bolt + 0x84;
    fn_8006DCD4(lbl_801A17AC, (s32)position);
    object = *(u8 **)bolt;
    if (object != NULL) {
        ((struct bolt_hit_flags_s *)(object + 0xF24))->mode = 2;
        (*(u8 **)bolt)[0x1081] = 0xFF;
    }
    entry = FindTurretPlatID(lbl_80409410->turrets, *(s16 *)(bolt + 0xE0));
    if (entry != NULL) {
        owner = *(u8 **)bolt;
        turrets = lbl_80409410->turrets;
        if (owner != NULL) {
            controller = (s8)owner[0x284];
        } else {
            controller = -1;
        }
        HitTurret(turrets, entry, position, controller);
        return;
    }

    force = FindForcePlatID(*(s16 *)(bolt + 0xE0));
    if (force != 0) {
        SmashForce(0, force, 1, bolt, -1);
        rumbleObject = *(u8 **)bolt;
        if (rumbleObject != NULL) {
            player = *(u8 **)(rumbleObject + 0xEEC);
            if (player != NULL) {
                NewRumble(**(s32 **)(player + 0x61C), lbl_801A17B8[0]);
            }
        }
    } else {
        count = 0x11F;
        record = &lbl_80409410->pad57C[0x1F0];
        platform = *(s16 *)(bolt + 0xE0);
        do {
            if (*(s32 *)(record + 0xC) == platform) {
                break;
            }
            record += 0x10;
            count--;
        } while (count != 0);
        if (lbl_804093AC == 0x39) {
            KaminoE_CheckPlatHit(bolt);
        }
    }
}

s32 BoltHitParts(u8 *arg0, struct nuvec_s *arg1, void *arg2, void *arg3, f32 farg0) {
    s8 *o;
    s32 i;
    s32 k;
    f32 *q;
    f32 r;
    u8 *owner;

    o = lbl_8040AEFC;
    for (i = 0; i < lbl_80408888; i++, o += 0x1F4) {
        if (*(s32 *)(o + 0x128) < 0 && (*(s32 *)(o + 0x198) == (s32)Boulder_Move || *(s32 *)(o + 0x1A8) == (s32)PartKill_ForceThrow)
            && !(*(f32 *)(o + 0x98) < *(f32 *)((s8 *)arg2 + 0))
            && !(*(f32 *)(o + 0x8C) > *(f32 *)((s8 *)arg3 + 0))
            && !(*(f32 *)(o + 0xA0) < *(f32 *)((s8 *)arg2 + 8))
            && !(*(f32 *)(o + 0x94) > *(f32 *)((s8 *)arg3 + 8))
            && !(*(f32 *)(o + 0x9C) < *(f32 *)((s8 *)arg2 + 4))
            && !(*(f32 *)(o + 0x90) > *(f32 *)((s8 *)arg3 + 4))) {
            for (k = 2; k >= 0; k--) {
                if (arg0[0xE5] == 0 || k == 1) {
                    r = *(f32 *)(o + 0xE4);
                    if (SphereSphereOverlapScaleY((f32 *)(o + 0x30), (f32 *)&arg1[k], r, r, farg0, farg0) != 0) {
                        BoltDebris(arg0, arg1, k, (struct nuvec_s *)(o + 0x80));
                        fn_8006DCD4(lbl_801A17AC, (s32)(arg0 + 0x84));
                        owner = *(u8 **)arg0;
                        if (owner != NULL && *(s32 *)(owner + 0x20C) < 0) {
                            NewRumble(**(s32 **)(*(u8 **)(owner + 0xEEC) + 0x61C), lbl_801A1818[0]);
                        }
                        arg0[0xE3] = 0;
                        if (*(s32 *)(o + 0x198) == (s32)Boulder_Move) {
                            ((void (*)(void *, s32))Boulder_Kill)(o, 0);
                        } else {
                            KillPart(o, 0);
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

void PartKill(void *arg0, s32 arg1) {
    s32 i;
    s8 *o;
    u8 f;
    s32 *pl;

    o = lbl_80409430;
    for (i = 0; i < lbl_8040B058; i++, o += 0x1098) {
        if (*(s32 *)(o + 0x20C) < 0 && *(void **)(*(s8 **)(o + 0xEEC) + 0x64C) == arg0) {
            ReleaseForce(o, 0);
        }
    }
    if (arg1 == 1) {
        f = *(u8 *)((s8 *)arg0 + 0x1EA);
        if ((s8)f != -1) {
            if ((f & 1) && (void *)gPlayer1Pointer[0] != NULL) {
                NewBuzz(**(s32 **)(*(s8 **)(gPlayer1Pointer[0] + 0xEEC) + 0x61C), lbl_801A19A0[0]);
                NewRumble(**(s32 **)(*(s8 **)(gPlayer1Pointer[0] + 0xEEC) + 0x61C), lbl_801A19A4[0]);
            }
            if ((*(u8 *)((s8 *)arg0 + 0x1EA) & 2) && (pl = gPlayer1Pointer, (void *)pl[1] != NULL)) {
                NewBuzz(**(s32 **)(*(s8 **)(pl[1] + 0xEEC) + 0x61C), lbl_801A19A0[0]);
                NewRumble(**(s32 **)(*(s8 **)(pl[1] + 0xEEC) + 0x61C), lbl_801A19A4[0]);
            }
        }
    }
}

void PartKill_ForceThrow(s32 arg0) {
    s32 p;
    s32 base;
    s32 a;
    s32 b;

    a = -1;
    b = -1;
    switch (lbl_80409410->unk198) {
    case 0x2D:
        a = 0x2E;
        b = 1;
        break;
    case 0x31:
        base = (s32)lbl_803EAD24;
        p = base;
        do {
            if (NuSpecialExists(p) != 0 && fn_80013890(arg0 + 0x12C, p) != 0) {
                if (p == base) {
                    b = 3;
                } else if (p == base + 0xC) {
                    b = 4;
                } else {
                    b = 5;
                }
            }
            p += 0xC;
            if (b == -1) {
                if (p > base + 0x18) {
                    b = 3;
                } else {
                    continue;
                }
            }
            break;
        } while (1);
        break;
    case 0x51:
        a = 0x35;
        b = 2;
        break;
    }
    if (a != -1) {
        AddGameDebris(lbl_80409410->unk1B8, a, arg0 + 0x30);
    }
    if (b != -1) {
        AddPartDebris(lbl_80409410->unk1BC, b, arg0 + 0x30);
    }
    NewRumbleAllPlayers(lbl_801A19A8[0], lbl_801A19AC[0]);
    JudderGameCamera((AFFD8Obj *)MenuHeader, 2, 0, lbl_801A19B0[0]);
}

struct addbolt_s {
    void *owner;          /* 0x00 */
    struct numtx_s mtx;   /* 0x04 */
    struct numtx_s mtx2;  /* 0x44 */
    struct nuvec_s pos;   /* 0x84 */
    struct nuvec_s prevPos; /* 0x90 */
    struct nuvec_s vel;   /* 0x9C */
    struct nuvec_s dir;   /* 0xA8 */
    f32 unkB4;            /* 0xB4 */
    f32 unkB8;            /* 0xB8 */
    f32 unkBC;            /* 0xBC */
    f32 unkC0;            /* 0xC0 */
    f32 speed;            /* 0xC4 */
    f32 life;             /* 0xC8 */
    f32 radius;           /* 0xCC */
    f32 unkD0;            /* 0xD0 */
    f32 unkD4;            /* 0xD4 */
    f32 unkD8;            /* 0xD8 */
    s32 unkDC;            /* 0xDC */
    s16 platId;           /* 0xE0 */
    s8 unkE2;             /* 0xE2 */
    u8 active;            /* 0xE3 */
    u8 type;              /* 0xE4 */
    u8 unkE5;             /* 0xE5 */
    u8 unkE6;             /* 0xE6 */
    u8 unkE7;             /* 0xE7 */
    u16 flags;            /* 0xE8 */
    s16 unkEA;            /* 0xEA */
    struct nuvec_s boxMin;/* 0xEC */
    struct nuvec_s boxMax;/* 0xF8 */
    struct nuvec_s hitNorm;/* 0x104 */
};

void NuMtxPreScale(struct numtx_s *, struct nuvec_s *);

static inline s32 DrawBoltSpecial(s32 arg0, struct numtx_s *arg1) {
    struct numtx_s aligned;

    if (arg0 == -1) {
        return 1;
    }
    if (((LevelSpecialTable *)lbl_80409410)->specials[arg0].active != 0) {
        if ((u32)arg1 & 0xF) {
            aligned = *arg1;
            arg1 = &aligned;
        }
        return NuSpecialDrawAt((struct nuhspecial_s *)&((LevelSpecialTable *)lbl_80409410)->specials[arg0], arg1);
    }
    return 0;
}

void fn_800B7F70(void) {
    s32 i;
    struct addbolt_s *bolt = (struct addbolt_s *)lbl_803E8690;

    for (i = 0; i < 32; bolt++, i++) {
        if (bolt->active != 0) {
            struct numtx_s mtx;
            struct nuvec_s scale;
            s32 spec[2];
            s32 drawn[2];

            mtx = bolt->mtx2;
            if (bolt->unkC0 < 0.1f && bolt->unkE5 == 0 && *(s32 *)((u8 *)lbl_80409410 + 0x19C) != 0xD) {
                scale.z = bolt->unkBC;
                scale.x = bolt->unkBC;
                scale.y = (bolt->unkC0 / 0.1f) * bolt->unkBC;
                NuMtxPreScale(&mtx, &scale);
            } else if (bolt->unkBC != 1.0f) {
                scale.x = scale.y = scale.z = bolt->unkBC;
                NuMtxPreScale(&mtx, &scale);
            }
            NuMtxTranslate(&mtx, &bolt->pos);

            if (bolt->unkEA == 0xC) {
                spec[0] = 0xC;
                spec[1] = 0xD;
            } else if (bolt->unkEA == 0x10) {
                spec[0] = 0x10;
                spec[1] = 0x11;
            } else {
                switch (bolt->type) {
                case 1:
                    if (*(s32 *)((u8 *)lbl_80409410 + 0x19C) == 0xD) {
                        spec[0] = 0x118;
                        spec[1] = 0x119;
                        break;
                    }
                case 6:
                case 7:
                    spec[0] = 0x14;
                    spec[1] = 0x15;
                    break;
                case 2:
                    spec[0] = 0xE;
                    spec[1] = 0xF;
                    break;
                case 4:
                    spec[0] = 0x12;
                    spec[1] = 0x13;
                    break;
                case 5:
                    spec[0] = 0xC;
                    spec[1] = 0xD;
                    break;
                case 9:
                    spec[0] = 0x23;
                    spec[1] = 0x24;
                    break;
                default:
                    spec[0] = 0xA;
                    spec[1] = 0xB;
                    break;
                }
            }

            drawn[0] = DrawBoltSpecial(spec[0], &mtx);
            drawn[1] = DrawBoltSpecial(spec[1], &mtx);
            if (drawn[0] != 0 || drawn[1] != 0) {
                bolt->unkE7 = 1;
            } else if (lbl_8040912C == 0 && bolt->unkE7 != 0 && !(bolt->flags & 0x10)) {
                bolt->active = 0;
            }
        }
    }
}

extern f32 lbl_804091E4;
extern s32 lbl_804091E8;
extern f32 lbl_804091EC;

s32 ObjHitObj(void *, void *, s32);
s32 ParticlesPerSecond(f32, f32);
s32 AddGameDebrisRot(s32, s8, struct nuvec_s *, s32, s32, s32);
s32 HitForce(void *, struct nuvec_s *, s32, struct nuvec_s *, struct nuvec_s *, s32, s32, s32, f32);

struct b836c_pulse_s {
    u64 hitMask;
    void *owner;
    u8 padC[4];
    struct nuvec_s pos;
    f32 radius;
    f32 time;
    f32 duration;
    u16 angle;
    s8 effectId;
};

struct b836c_bolt_s {
    void *owner;
    u8 pad4[0x84 - 4];
    struct nuvec_s pos;
    u8 pad90[0xE3 - 0x90];
    s8 unkE3;
    u8 padE4;
    s8 unkE5;
    u8 padE6[0x110 - 0xE6];
};

void UpdateExplosion_Slam(struct b836c_pulse_s *arg0) {
    struct nuvec_s v;
    struct nuvec_s boxMin;
    struct nuvec_s boxMax;
    struct nuvec_s pts[3];
    struct b836c_bolt_s bolt;
    f32 t;
    f32 rad;
    s32 step;
    u16 ang;
    s32 i;
    u8 *o;

    if (arg0->owner != NULL) {
        t = arg0->time / arg0->duration;
        rad = arg0->radius * t;
        step = 0x10000 / lbl_804091E8;
        ang = arg0->angle;
        for (i = 0; i < lbl_804091E8; i++) {
            v.x = NuSinApprox(ang) * rad + arg0->pos.x;
            v.y = lbl_804091EC * t + arg0->pos.y;
            v.z = NuCosApprox(ang) * rad + arg0->pos.z;
            AddGameDebrisRot(lbl_80409410->unk1B8, arg0->effectId, &v, ParticlesPerSecond(lbl_804091E4, lbl_80408E9C), 0, 0);
            ang += step;
        }

        boxMin.x = arg0->pos.x - rad;
        boxMin.y = arg0->pos.y - rad;
        boxMin.z = arg0->pos.z - rad;
        boxMax.x = arg0->pos.x + rad;
        boxMax.y = arg0->pos.y + rad;
        boxMax.z = arg0->pos.z + rad;

        o = lbl_80409430;
        for (i = 0; i < lbl_8040B058; i++, o += 0x1098) {
            u64 bit = 1ULL << i;
            if ((arg0->hitMask & bit) == 0 &&
                (*(u32 *)(o + 0x20C) & 0x80080000U) == 0x80080000U &&
                *(u8 *)(o + 0x28F) == 0 &&
                (lbl_804093AC == 0x72 ||
                 (*(s8 *)(o + 0x284) == -1
                      ? *(s8 *)((u8 *)arg0->owner + 0x284) != -1
                      : (*(s8 *)((u8 *)arg0->owner + 0x284) == -1 || *(f32 *)(*(u8 **)(o + 0xEEC) + 0x6AC) == 1.0f))) &&
                *(f32 *)(o + 0x1044) <= 0.0f &&
                !(*(f32 *)(o + 0x102C) > 0.0f) &&
                !(*(s32 *)(o + 0xF28) & 0x10) &&
                (!(*(s32 *)(o + 0x208) & 4) || *(s16 *)(o + 0x1074) == 0x2B) &&
                !(*(f32 *)(o + 0x188) > boxMax.x) &&
                !(*(f32 *)(o + 0x194) < boxMin.x) &&
                !(*(f32 *)(o + 0x18C) > boxMax.y) &&
                !(*(f32 *)(o + 0x198) < boxMin.y) &&
                !(*(f32 *)(o + 0x190) > boxMax.z) &&
                !(*(f32 *)(o + 0x19C) < boxMin.z) &&
                SphereSphereOverlapScaleY((f32 *)(o + 0x90), (f32 *)&arg0->pos, *(f32 *)(o + 0x1EC), *(f32 *)(o + 0x1F0), rad, rad) != 0) {
                arg0->hitMask |= bit;
                if (*(f32 *)(*(u8 **)(o + 0xEEC) + 0x6AC) == 1.0f) {
                    ObjHitShield(arg0->owner, o, *(u8 *)(*(u8 **)(o + 0xEEC) + 0x7D6));
                } else if (CannotKill(o) == 0 && ObjHitObj(arg0->owner, o, 1) == 2) {
                    if (arg0->owner != NULL) {
                        NewRumble(**(s32 **)(*(u8 **)((u8 *)arg0->owner + 0xEEC) + 0x61C), 0.5f);
                    } else {
                        return;
                    }
                }
                if (arg0->owner != NULL) {
                    NewBuzz(**(s32 **)(*(u8 **)((u8 *)arg0->owner + 0xEEC) + 0x61C), 0.1f);
                }
                return;
            }
        }

        if (HitForce(arg0->owner, &arg0->pos, 1, &boxMin, &boxMax, 0, 0, 2, rad) != 0) {
            if (arg0->owner != NULL) {
                NewBuzz(**(s32 **)(*(u8 **)((u8 *)arg0->owner + 0xEEC) + 0x61C), 0.1f);
            }
        }
        bolt.owner = arg0->owner;
        bolt.unkE3 = 0;
        bolt.unkE5 = 1;
        bolt.pos = pts[1] = arg0->pos;
        BoltHitParts((u8 *)&bolt, &arg0->pos, &boxMin, &boxMax, arg0->radius);
    }
}

#define random_fraction_() (((float)qrand_()) * (1.0f / 65535.0f))

extern void TakeHitRumble_(GameObject_s *obj, float rumble) asm("TakeHitRumble");
extern int ObjHitObj_(GameObject_s *by, GameObject_s *obj, int hurt) asm("ObjHitObj");
extern int AddGameDebris_(APIDEBRISSYS *all, int index, NUVEC *position) asm("AddGameDebris");
extern CHEAT_s Cheat[10] asm("lbl_801D5994");
extern int CannotKill_(GameObject_s *obj) asm("CannotKill");
extern float PUSHEXPLOSIONSPEED asm("lbl_804091F0");
extern float NuFsqrt_(float x) asm("NuFsqrt");
extern int SphereSphereOverlapScaleY_(NUVEC *a, float radius, float height, NUVEC *b, float other_radius,
    float other_height) asm("SphereSphereOverlapScaleY");
extern int HIGHGAMEOBJECT asm("lbl_8040B058");
extern GameObject_s *Obj asm("lbl_80409430");

static inline int qrand_(void) {
    qseed = (qseed * 0x24CD + 1) & 0xFFFF;
    return qseed;
}

void UpdateExplosion_Bang(EXPLOSION *blast) {
    GameObject_s *character = Obj;
    NUVEC low;
    NUVEC high;
    float part = blast->time / blast->duration;
    float radius = blast->radius * part;
    int i;

    low.x = blast->pos.x - radius;
    low.y = blast->pos.y - radius;
    low.z = blast->pos.z - radius;
    high.x = blast->pos.x + radius;
    high.y = blast->pos.y + radius;
    high.z = blast->pos.z + radius;
    for (i = 0; i < HIGHGAMEOBJECT; i++, character++) {
        uint64 bit = (uint64)1 << i;
        int hurt;
        int result;
        int done;

        if (!character->api.exists || !character->api.active || character->api.dead) {
            continue;
        }

        if (character->hit_time <= 0.0f && !(character->invulnerable_time > 0.0f) && !character->invulnerable
            && !(blast->hurt & bit)) {
            hurt = 1;
        } else if (blast->push) {
            hurt = 0;
        } else {
            continue;
        }
        if (character->api.box_min.x > high.x || character->api.box_max.x < low.x || character->api.box_min.y > high.y
            || character->api.box_max.y < low.y
            || character->api.box_min.z > high.z || character->api.box_max.z < low.z) {
            continue;
        }
        if (!SphereSphereOverlapScaleY_(&character->api.middle, character->api.width, character->api.height,
            &blast->pos, radius, radius)) {
            continue;
        }

        if (blast->push) {
            float x = character->api.middle.x - blast->pos.x;
            float z = character->api.middle.z - blast->pos.z;
            float scale;

            if (x == 0.0f && z == 0.0f) {
                x = random_fraction_() - 0.5f;
                z = random_fraction_() - 0.5f;
            }
            scale = 1.0f / NuFsqrt_(x * x + z * z);
            x *= scale;
            z *= scale;
            character->api.push.x = x * PUSHEXPLOSIONSPEED;
            character->api.push.z = z * PUSHEXPLOSIONSPEED;
        }
        result = 0;

        if (hurt) {
            blast->hurt |= bit;
            if (CannotKill_(character)) {
                done = 0;
            } else {
                if (!blast->push && character->hit_points > 0) {
                    if (character->api.is_player && Cheat[CHEAT_INVINCIBLE].on) {
                        done = 1;
                    } else if (WORLD->area == AREA_GUNSHIP_CAVALRY) {
                        character->api.velocity.x = 0.0f;
                        character->api.velocity.z = 0.0f;
                        AddGameDebris_(WORLD->debris, GAMEDEB_BEAMHIT, &character->api.middle);
                        done = 1;
                    } else {
                        done = -1;
                    }
                    result = ObjHitObj_(0, character, done);
                } else if (blast->push && character->hit_points > 0) {
                    done = 0;
                } else {
                    done = 1;
                }
            }
            if (!done) {
                result = ObjHitObj_(0, character, 1);
            }
        }
        if (result && result != OBJHIT_KILLED && character->api.is_player) {
            TakeHitRumble_(character, 0.5f);
        }
    }
}

#define RANDOM_BELOW_(count) (qrand_() / (0xFFFF / (count) + 1))

extern void NuVecScale_(NUVEC *out, NUVEC *v, float scale) asm("NuVecScale");
extern unsigned short temp_xrot asm("lbl_8040B05C");
extern void NuVecRotateX_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateX");
extern unsigned short temp_zrot asm("lbl_8040B05E");
extern void NuVecRotateZ_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateZ");
extern int degs asm("lbl_804091F4");
extern NUVEC v010 asm("lbl_801D597C");
extern void FindAnglesZX_(NUVEC *vector, unsigned short *xrot, unsigned short *zrot) asm("FindAnglesZX");

void MakePartVector(NUVEC *to, NUVEC *way, float size) {
    short first;
    short second;
    int range;

    if (way) {
        FindAnglesZX_(way, 0, 0);
        *to = v010;
        range = degs * 2 + 1;
        first = RANDOM_BELOW_(range * NU_TURN / 360) - degs * NU_TURN / 360;
        second = RANDOM_BELOW_(range * NU_TURN / 360) - degs * NU_TURN / 360;
        NuVecRotateZ_(to, to, (unsigned short)(temp_zrot + first));
        NuVecRotateX_(to, to, (unsigned short)(temp_xrot + second));
        NuVecScale_(to, to, size);
    } else {
        to->x = (float)(qrand_() * (1.0f / 65535.0f)) * 2.0f - 1.0f;
        to->y = (float)(qrand_() * (1.0f / 65535.0f)) + 1.0f;
        to->z = (float)(qrand_() * (1.0f / 65535.0f)) * 2.0f - 1.0f;
    }
}

extern void LightSabreDebris(GameObject_s *obj) asm("fn_800F1220");
extern void JudderGameCamera_(GameCamera *camera, float size, int kind, NUVEC *from) asm("JudderGameCamera");
extern void NewRumble_(NUPAD *pad, float amount) asm("NewRumble");
extern void NewBlockAction(GameObject_s *obj);
extern PART_s *AddPart2_(ADDPART_s *how) asm("AddPart2");
extern float FRAMETIME asm("lbl_80408E9C");
extern void PartCollide_(PART_s *object) asm("PartCollide");
extern ADDPART_s Default_ADDPART asm("lbl_801BB478");
extern void NuVecRotateY_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateY");
extern void MakeThrowVector(NUVEC *to, NUVEC *from, GameObject_s *target, float speed,
    float gravity) asm("fn_80103A78");
extern void KillPart_(PART_s *part, int reason) asm("KillPart");

void DeflectPart(PART_s *part, GameObject_s *character, float speed, float gravity, int throw, int blade) {
    NUMTX matrix = part->mtx;
    NUVEC way;
    ADDPART_s made;
    PART_s *thrown;
    int flags = part->flags;
    GameObject_s *target = part->owner;
    int i_obj = part->i_obj;
    float size = part->hit_radius;

    KillPart_(part, 0);
    if (throw && target) {

        if (character->api.is_player && target->api.player_number == -1) {
            MakeThrowVector(&way, (NUVEC *)matrix.m[3], target, speed, gravity);
        } else {
            way.x = way.y = 0.0f;
            way.z = 2.0f;
            NuVecRotateX_(&way, &way, (int)(random_fraction_() * -5461.0f));
            NuVecRotateY_(&way, &way,
                (int)(character->wanted_heading - 30 * NU_TURN / 360 + random_fraction_() * 10922.0f));
        }

        made = Default_ADDPART;
        made.mtx = &matrix;
        made.velocity = &way;
        made.radius = size;
        made.gravity = gravity;
        made.i_obj = i_obj;
        made.gobj = 0;
        made.special = &part->special;
        made.flags = flags;
        made.owner = character;
        made.collide_fn = (void (*)(void))PartCollide_;
        made.time = FRAMETIME;
        thrown = AddPart2_(&made);
        if (part->deflect_fn && thrown) {
            part->deflect_fn(thrown);
        }
    }

    if (character) {
        if (character->packet->context == CONTEXT_COMBOROTATE) {
            NewBlockAction(character);
        }
        NewRumble_(character->packet->controller->pad, 0.75f);
        JudderGameCamera_(&GameCam, -0.2f, 0, 0);
        if (blade != -1) {
            LightSabreDebris(character);
        }
    }
}

extern PICKUPTYPE pickuptable[] asm("lbl_801E15E8");
extern void AddCoinEffects(pickup_s *pickup, GameObject_s *obj, int value) asm("fn_8013DF98");
extern void PickupHitPoint(GameObject_s *obj, NUVEC *pos);
extern int VehicleArea asm("lbl_8040AFB8");
extern float NuVecNorm_(NUVEC *out, NUVEC *v) asm("NuVecNorm");
extern void KillRumble_(GameObject_s *obj) asm("KillRumble");
extern void ObjHitShield_(GameObject_s *hitter, GameObject_s *obj, int hits) asm("ObjHitShield");
extern void ReleaseForce_(GameObject_s *obj, int unused) asm("ReleaseForce");
extern float ForceThrowGravity asm("lbl_80409710");
extern float ForceThrowSpeed asm("lbl_80409714");
extern void DeflectPart(PART_s *part, GameObject_s *character, float speed, float gravity, int throw, int blade);
extern void GetJediDebris(int kind, int *colour, int *debris, int green);
extern PART_s *Part asm("lbl_8040AEFC");

static inline char pickup_index(int number) {
    if (number == OBJ_SILVER_COIN1) {
        return PICKUP_SILVER_COIN;
    }
    if (number == OBJ_GOLD_COIN1) {
        return PICKUP_GOLD_COIN;
    }
    return PICKUP_BLUE_COIN;
}

void PartCollide(PART_s *object) {
    NUVEC low;
    NUVEC high;
    NUVEC way;
    pickup_s pickup;
    int kind;
    int other;
    GameObject_s *character;
    int number = ((unsigned int)object - (unsigned int)Part) / sizeof(PART_s);
    float speed;
    int i;

    low.x = object->mtx.m[3][0] - object->hit_radius;
    high.x = object->mtx.m[3][0] + object->hit_radius;
    low.y = object->mtx.m[3][1] - object->hit_radius;
    high.y = object->mtx.m[3][1] + object->hit_radius;
    low.z = object->mtx.m[3][2] - object->hit_radius;
    high.z = object->mtx.m[3][2] + object->hit_radius;
    for (i = 0, character = Obj; i < HIGHGAMEOBJECT; i++, character++) {

        if (!character->api.exists || !character->api.active || character->api.dead) {
            continue;
        }
        if (object->flags & PART_IGNORE_CREATURE && object->character_id == character->character_id) {
            continue;
        }
        if (!(object->flags & PART_THROWN) && object->owner == character) {
            continue;
        }
        if (character->packet->flags & PACKETF_PASSIVE) {
            continue;
        }
        if (object->flags & PART_ACTIVE_CHARACTERS_ONLY && !character->api.is_player) {
            continue;
        }
        if (low.x > character->api.box_max.x || high.x < character->api.box_min.x || low.y > character->api.box_max.y
            || high.y < character->api.box_min.y || low.z > character->api.box_max.z || high.z < character->api.box_min.z) {
            continue;
        }

        if (!(object->flags & PART_COLLECTIBLE)) {
            if (SphereSphereOverlapScaleY_((NUVEC *)object->mtx.m[3], object->hit_radius, object->hit_radius,
                &character->api.middle,
                character->api.radius, character->api.height)) {
                KillPart_(object, 1);
                if (object->flags & PART_DAMAGE_CHARACTERS
                    && (character->api.is_player || !(object->flags & PART_NOT_BY_ENEMY))) {

                    if (character->packet->context == CONTEXT_BLOCK
                        || character->packet->context == CONTEXT_COMBOROTATE) {
                        if (character->character_id == CHAR_BOB) {
                            GetJediDebris(character->character_id, &kind, &other, character->variant);
                        } else if (character->character_id == CHAR_GRIEVOUS) {
                            if (character->packet->block_anim == ANIM_BLOCK1) {
                                kind = 1;
                            } else {
                                kind = 2;
                            }
                        } else {
                            kind = character->api.character->game->blade;
                        }
                        DeflectPart(object, character, ForceThrowSpeed, ForceThrowGravity, 0, kind);
                    } else {
                        JudderGameCamera_(&GameCam, 0.2f, 0, 0);
                        ReleaseForce_(character, 0);
                        if (character->packet->shield_size == 1.0f) {
                            ObjHitShield_(object->owner, character, character->packet->shield_hit_points);
                        } else if (CannotKill_(character)) {
                            NewRumble_(object->owner->packet->controller->pad, 0.5f);
                            NewRumble_(character->packet->controller->pad, 0.5f);
                        } else {

                            if (ObjHitObj_(object->flags & PART_CAN_DAMAGE_OWNER ? 0 : object->owner, character,
                                object->hits) == OBJHIT_KILLED) {
                                if (object->owner) {
                                    KillRumble_(object->owner);
                                }
                            } else if (object->owner) {
                                NewRumble_(object->owner->packet->controller->pad, 0.5f);
                            }
                        }
                    }
                }

                if (!character->api.dead && !character->api.dont_push) {
                    if (character->packet->move_kind == PLAYTYPE_PIVOT) {
                        speed = character->api.character->game->tiptoe_speed * 0.25f;
                    } else {
                        speed = character->api.character->game->run_speed;
                    }
                    NuVecNorm_(&way, &object->velocity);
                    character->api.velocity.x += way.x * speed;
                    character->api.velocity.z += way.z * speed;
                }
            }
        } else if (object->state.bits.stopped
            || (object->i_obj == OBJ_HEART && object->age >= 0.5f
                && (VehicleArea || (character->hit_points > 0 && character->hit_points < character->max_hit_points)))
            || (object->i_obj != OBJ_HEART && object->age >= number % 11 * 0.05f + 0.75f)) {

            if (object->i_obj == OBJ_HEART) {
                PickupHitPoint(character, (NUVEC *)object->mtx.m[3]);
                KillPart_(object, 2);
            } else {
                if (object->i_obj == OBJ_SILVER_COIN1) {
                    pickup.type = pickup_index(OBJ_SILVER_COIN1);
                } else if (object->i_obj == OBJ_GOLD_COIN1) {
                    pickup.type = pickup_index(OBJ_GOLD_COIN1);
                } else {
                    pickup.type = pickup_index(OBJ_BLUE_COIN1);
                }
                pickup.pos = *(NUVEC *)object->mtx.m[3];
                AddCoinEffects(&pickup, character, pickuptable[pickup.type].value);
                KillPart_(object, 2);
            }
        }
    }
}

/* Retail .rodata 0x801A19A0..0x801A19B4 (stripped/unmatched pool). */
static const u32 unk_801A19A0[5] = { 0x3E4CCCCD, 0x3F4CCCCD, 0x3F333333, 0, 0xBECCCCCD };

void ResetTimer(f32 *arg0, f32 farg0)
{
    arg0[1] = farg0;
    arg0[0] = farg0;
    arg0[2] = NuFmod(farg0, 1.0f);
    ((s32 *)arg0)[3] = 0;
}

void UpdateTimer(void *arg0) {
    f32 temp_f11;
    f32 var_f13;

    temp_f11 = (*(f32 *)((s8 *)(arg0) + (0)));
    var_f13 = (*(f32 *)((s8 *)(arg0) + (8))) + lbl_80408E9C;
    (*(f32 *)((s8 *)(arg0) + (0))) = (f32) (temp_f11 + lbl_80408E9C);
    (*(f32 *)((s8 *)(arg0) + (4))) = temp_f11;
    (*(f32 *)((s8 *)(arg0) + (8))) = var_f13;
    if ((var_f13 >= 1.0f)) {
        do {
            var_f13 -= 1.0f;
        } while ((var_f13 >= 1.0f));
        (*(f32 *)((s8 *)(arg0) + (8))) = var_f13;
    }
    (*(s32 *)((s8 *)(arg0) + (0xC))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0xC))) + 1);
}

void *FindIncomingPart(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1)
{
    struct nuvec_s dir;
    f32 radSq = farg0 * farg0;
    s8 *obj = (s8 *)lbl_8040AEFC;
    void *best = NULL;
    f32 bestDist = (farg1 > 0.0f) ? farg1 : 100.0f;
    s32 i;

    for (i = 0; i < lbl_80408888; i++, obj += 0x1F4) {
        if (*(s32 *)(obj + 0x128) < 0 &&
            *(s32 *)(obj + 0xD4) != arg0 &&
            (*(s32 *)(obj + 0x104) & arg2) == arg2) {
            f32 dist;
            if (farg1 > 0.0f) {
                dist = fn_8000CD08(obj + 0x30, arg1, NULL);
                if (dist < bestDist) {
                    bestDist = dist;
                    best = obj;
                }
            } else {
                f32 speed = fn_8000CB50((struct nuvec_s *)(obj + 0x80));
                f32 lim;
                NuVecScale(&dir, (struct nuvec_s *)(obj + 0x80), 1.0f / speed);
                lim = speed * 0.5f;
                lim *= lim;
                dist = fn_8000CD08(obj + 0x30, arg1, NULL);
                if (dist < lim &&
                    LineIntersectSphere((struct nuvec_s *)(obj + 0x30), &dir, (struct nuvec_s *)arg1, radSq) != 0) {
                    bestDist = dist;
                    best = obj;
                }
            }
        }
    }
    return best;
}

/* Retail .rodata 0x801A19CC..0x801A19E0 (stripped/unmatched pool). */
static const u32 unk_801A19CC[5] = {
    0, 0x38D1B717, 0x3E800000, 0x3F800000, 0,
};

void ResetStarFieldColours(void)
{
    lbl_80409178 = lbl_801A19CC[0];
    lbl_80409190 = lbl_801A19D0[0];
    lbl_8040917C = lbl_801A19CC[0];
    lbl_80409180 = lbl_801A19CC[0];
    lbl_80409184 = lbl_801A19CC[0];
    lbl_80409188 = lbl_801A19CC[0];
    lbl_8040918C = lbl_801A19CC[0];
    NewStatusBackColours();
}

void SetSpotLightMode(void) {
    fn_80028238(0x80808080);
}

void *TargetPart(s32 arg0, struct nuvec_s *arg1, f32 farg0) {
    struct nuvec_s sp8;
    s32 ang;
    f32 d;
    f32 dot;
    f32 best;
    s32 i;
    void *found;
    s8 *o;

    found = NULL;
    o = lbl_8040AEFC;
    best = farg0;
    for (i = 0; i < lbl_80408888; i++, o += 0x1F4) {
        if (*(s32 *)(o + 0x128) < 0 && (*(s32 *)(o + 0x198) == (s32)Boulder_Move || *(s32 *)(o + 0x1A8) == (s32)PartKill_ForceThrow)) {
            d = fn_8000CD08(o + 0x30, arg0, &sp8);
            if (d < farg0) {
                NuVecNorm(&sp8, &sp8);
                dot = NuVecDot(&sp8, arg1);
                if (d < lbl_801A19D4[0]) {
                    ang = 0x38E3;
                } else if (d < lbl_801A19D8[0]) {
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

s32 NewGameMode(s32 arg0) {
    lbl_8040913C = arg0;
    lbl_804093C0 = (-1 - arg0) == 0;
}

f32 GameSetMusicVolume(u8* settings)
{
    f32 volume = ((f32)settings[3] / 10.0f) * ((f32)settings[4] / 10.0f);
    SetMusicVolume(volume);
    return volume;
}

f32 GameSetSoundVolume(u8* settings)
{
    f32 volume = ((f32)settings[2] / 10.0f) * ((f32)settings[4] / 10.0f);
    fn_8006DEB0(volume);
    return volume;
}

void ResetThings(s32 arg0)
{
    if (lbl_80409158 != 0 || arg0 == 1) {
        lbl_8040B128 = 1;
        lbl_8040B0C8 = 0.0f;
        lbl_8040B12C = 0.0f;
        ResetCoins(lbl_80409410);
        ResetForce(lbl_80409410);
    }
    lbl_8040B138 = 0;
    lbl_8040B134 = 0.0f;
    lbl_8040B13C = 0;
    lbl_8040B140 = 0;
    lbl_8040B130 = 0;
    ResetStreaks();
    ResetBolts();
    ResetParts();
    ResetExplosions();
}

u16 qrand(void) {
    u16 temp_r9;

    temp_r9 = (lbl_80409134 * 0x24CD) + 1;
    lbl_80409134 = (s32) temp_r9;
    return temp_r9;
}

void ResetSeeds(void) {
    srand(0);
    lbl_80409134 = 0x3039;
    NuRandSeed(0);
    fn_80064BEC(0);
    NuRandSetSeed(0, 0);
}

s32 Draw3DObject(s32 arg0, struct nuvec_s *arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0, f32 farg1, f32 farg2, s32 arg5) {
    struct numtx_s sp8;
    struct nuvec_s sp48;

    if (arg0 == -1) {
        return 1;
    }
    if (((LevelSpecialTable *)lbl_80409410)->specials[arg0].active != 0) {
        if (farg0 != 0.0f || farg1 != 0.0f || farg2 != 0.0f) {
            sp48.x = farg0;
            sp48.y = farg1;
            sp48.z = farg2;
            fn_8000DCE0(&sp8, &sp48);
            fn_800D0374((s32)&sp8, arg5, arg2, arg3, arg4);
            NuMtxTranslate(&sp8, arg1);
            return NuSpecialDrawAt((struct nuhspecial_s *)&((LevelSpecialTable *)lbl_80409410)->specials[arg0], &sp8);
        }
    }
    return 0;
}

/* Retail .rodata 0x801A1A04..0x801A1A0C (stripped/unmatched pool). */
static const u32 unk_801A1A04[2] __attribute__((section(".rodata"))) = { 0x42700000, 0x3F800000 };

s32 Draw3DObjectMtx(s32 arg0, struct numtx_s *arg1)
{
    struct numtx_s aligned;

    if (arg0 == -1) {
        return 1;
    }
    if (((LevelSpecialTable *)lbl_80409410)->specials[arg0].active != 0) {
        if ((u32)arg1 & 0xF) {
            aligned = *arg1;
            arg1 = &aligned;
        }
        return NuSpecialDrawAt((struct nuhspecial_s *)&((LevelSpecialTable *)lbl_80409410)->specials[arg0], arg1);
    }
    return 0;
}

void InitStarField(void) {
    s32 sp8;
    s32 *p;

    sp8 = lbl_80408F70;
    lbl_80408F64 = fn_8002A4B0(&lbl_80408F6C, &sp8, lbl_801A161C);
    p = lbl_803E8660;
    memset(p, 0, 0x30);
    NuSpecialFind(lbl_80408F64, p, lbl_801A1630, 1);
    NuSpecialFind(lbl_80408F64, p + 3, lbl_801A1638, 1);
    NuSpecialFind(lbl_80408F64, p + 6, lbl_801A1640, 1);
    NuSpecialFind(lbl_80408F64, p + 9, lbl_801A1648, 1);
}

void UpdateStarField(f32 farg0)
{
    if (lbl_80408F64 != 0) {
        fn_80029050(lbl_80408F64, farg0 * lbl_801A1A04[0]);
    }
}

s32 StartHGobjAnim(s32 arg0) {
    void *temp_r3;

    if (((s32 (*)(void))NuSpecialExists)() != 0) {
        temp_r3 = NuSpecialGetInstAnim(arg0);
        if (temp_r3 != NULL) {
            (*(s32 *)((s8 *)(temp_r3) + (0x50))) = (s32) ((*(s32 *)((s8 *)(temp_r3) + (0x50))) | 0x80000000);
            return 1;
        }
    }
    return 0;
}

s32 ResetHGobjAnim(s32 *arg0)
{
  void *temp_r3;
  if (NuSpecialExists(arg0) != 0)
  {
    temp_r3 = NuSpecialGetInstAnim((s32) arg0);
    if (temp_r3 != ((void *) 0))
    {
      *((f32 *) (((s8 *) temp_r3) + 0x4C)) = (f32) lbl_801A1A08[0];
      temp_r3++;
      temp_r3--;
      *((s32 *) (((s8 *) temp_r3) + 0x50)) = (s32) ((*((s32 *) (((s8 *) temp_r3) + 0x50))) & 0x7FFFFFFF);
      return 1;
    }
  }
  return 0;
}

void ResetExplosions(void) {
    memset(lbl_803EAAA0, 0, 0xC0);
    lbl_804091E0 = 0;
}

extern int i_explosion asm("lbl_804091E0");
extern EXPLOSION Explosion[MAX_EXPLOSIONS] asm("lbl_803EAAA0");

void AddExplosion(NUVEC *position, float radius, float duration, GameObject_s *owner, int debris,
    void (*update)(EXPLOSION *), int push) {
    EXPLOSION *blast = &Explosion[i_explosion];

    blast->pos = *position;
    blast->radius = radius;
    blast->time = 0.0f;
    blast->duration = duration;
    blast->owner = owner;
    blast->hurt = 0;
    blast->angle = qrand_();
    blast->debris = debris;
    blast->update = update;
    blast->push = push;
    i_explosion++;
    if (i_explosion == MAX_EXPLOSIONS) {
        i_explosion = 0;
    }
}

/* Retail .rodata 0x801A1A10..0x801A1A18 (stripped/unmatched pool). */
static const u32 unk_801A1A10[2] __attribute__((section(".rodata"))) = { 0x4CBEBC20, 0x3F000000 };

void UpdateExplosions(void)
{
    s32 i;
    LevelTimedEffect *effect = (LevelTimedEffect *)lbl_803EAAA0;

    for (i = 0; i < 4; i++, effect++) {
        if (effect->time < effect->duration) {
            effect->time += lbl_80408E9C;
            if (effect->time >= effect->duration) {
                effect->time = effect->duration;
            } else {
                if (effect->owner != NULL && !((LevelEffectOwner *)effect->owner)->active) {
                    effect->owner = NULL;
                }
                if (effect->callback != NULL) {
                    effect->callback(effect);
                }
            }
        }
    }
}

void DrawExplosions(void) {
    s32 var_ctr;

    var_ctr = 4;
    do {
        var_ctr -= 1;
    } while (var_ctr != 0);
}

void ResetBolts(void) {
    memset(lbl_803E8690, 0, 0x2200);
    lbl_8040A64C = 0;
}

void *FindIncomingBolt(void *arg0) {
    f32 a;
    f32 b;
    f32 radius;
    f32 scale;
    f32 best;
    u8 *p;
    void *found;
    s32 i;

    a = *(f32 *)((u8 *)arg0 + 0x1EC);
    b = *(f32 *)((u8 *)arg0 + 0x1F0);
    radius = (b > a) ? b : a;
    best = lbl_801A1A10[0];
    scale = lbl_801A1A14[0];
    p = (u8 *)lbl_803E8690;
    radius = radius * radius;
    found = NULL;
    i = 0x20;
    do {
        if (*(u8 *)(p + 0xE3) != 0) {
            struct nuvec_s *pos = (struct nuvec_s *)(p + 0x84);
            struct nuvec_s *target = (struct nuvec_s *)((u8 *)arg0 + 0x90);
            f32 r = *(f32 *)(p + 0xC4) * scale;
            f32 d = fn_8000CD08(pos, (s32)target, (r *= r, NULL));
            if (d < r && LineIntersectSphere(pos, (struct nuvec_s *)(p + 0xA8), target, radius) != 0 && d < best) {
                best = d;
                found = p;
            }
        }
        p += 0x110;
    } while (--i != 0);
    return found;
}

void CalculateInterceptVector(struct nuvec_s *a, struct nuvec_s *b, struct nuvec_s *c, f32 scale, struct nuvec_s *out) {
    struct nuvec_s local;
    s32 i;

    local = *b;
    i = 3;
    do {
        NuVecSub(out, &local, a);
        NuVecScaleAccum(&local, b, c, fn_8000CB50(out) / scale);
    } while (--i != 0);
    NuVecSub(out, &local, a);
}

void InitObjectTable(s32 arg0) {
    s32 i_var_r31;
    void *var_r31;
    void *var_r30;
    s32 *var_r3;
    s32 temp_r3;

    i_var_r31 = 0;
    do {
        var_r31 = (void *) ((s8 *) (lbl_801D5AA0) + i_var_r31 * 8);
        var_r30 = (void *) ((s8 *) (arg0 + 0x76C) + i_var_r31 * 16);
        var_r3 = (*(s32 **)((s8 *)(var_r31) + (0)));
        if (var_r3 == NULL) {
            var_r3 = arg0 + 0x1C0;
        } else if (var_r3 == (s32 *)-1) {
            var_r3 = arg0 + 0x1C8;
        }
        temp_r3 = *var_r3;
        if (temp_r3 != 0) {
            NuSpecialFind(temp_r3, var_r30, (*(s32 **)((s8 *)(var_r31) + (4))), 1);
        }
        i_var_r31 += 1;
    } while (i_var_r31 <= 286);
}

void fn_800BA6AC(void *arg0)
{
    s32 i;
    LevelSpecialSlot *slots = (LevelSpecialSlot *)((s8 *)arg0 + 0x76C);

    for (i = 0; i < 287; i++) {
        slots[i].unkC = -1;
        if (*(s32 *)((s8 *)arg0 + 0x1C4) != 0 && NuSpecialExists((s32 *)&slots[i]) != 0 && ((s32 *)lbl_801D5AA0)[i * 2] == 0) {
            NuSpecialGetInstanceix(&slots[i]);
            slots[i].unkC = fn_8005A5F8();
        }
    }
}

s32 fn_800BA734(void)
{
    return gTotalStudsBalance[0];
}

void fn_800BA740(void) { volatile s32 pad[3]; }

s32 RandomIDFromFlags(s32 arg0) {
    s32 list[0x85];
    s32 *p = lbl_801D2DD0;
    s32 count = 0;
    s32 i = 0;
    s32 skip;

    do {
        if (p[8] != (s32)lbl_801D2CE4 && p[5] != (s32)Move_DEFAULT && (p[1] & arg0) == arg0 && fn_800AC304(i) != 0) {
            if (arg0 == lbl_801D63A4[1] && i == 0x4A) {
                skip = 1;
            } else {
                s32 t = lbl_801D63A4[0];
                skip = 0;
                if (arg0 == t) {
                    skip = (i ^ 0x4A) == 0;
                }
            }
            if (skip == 0) {
                list[count] = i;
                count++;
            }
        }
        i++;
        p += 0x12;
    } while (i <= 0x84);
    if (count > 0) {
        if (count > 1) {
            return list[qrand() / (0xFFFF / count + 1)];
        }
        return list[0];
    }
    return -1;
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

s32 BoltHitGameObjects(void *, struct nuvec_s *, struct nuvec_s *, struct nuvec_s *, s32, f32);
void fn_8000DD40(void *, s32);
void fn_8000EFE0(void *, void *, void *);
s16 fn_8005A82C(void);
extern s32 lbl_801A181C[];
extern s32 lbl_801A182C[];
extern s32 lbl_801A1840[];
extern s32 lbl_801A1848[];
extern s32 lbl_801A1850[];
extern s32 lbl_801A185C[];
extern s32 lbl_801A1864[];
extern s32 lbl_801A186C[];
extern s32 lbl_801A1878[];
extern s32 lbl_801A1884[];
extern s32 lbl_801A1890[];
extern s32 lbl_801A1898[];
extern s32 lbl_801A18B0[];
extern s32 lbl_801A18C0[];
extern const f32 lbl_801A18D0[];
extern const f32 lbl_801A18D4[];
extern const f32 lbl_801A18D8[];
extern const f32 lbl_801A18DC[];
extern const f32 lbl_801A18E0[];
extern const f32 lbl_801A18E4[];
extern const f32 lbl_801A18E8[];
extern const f32 lbl_801A18EC[];
extern const f32 lbl_801A18F0[];
extern const f32 lbl_801A18F4[];
extern f32 lbl_804091A0;
extern f32 lbl_804091AC;
extern f32 lbl_804091C0;
extern f32 lbl_804091D4;
extern s32 lbl_804091D8;
extern s32 lbl_804091DC;
extern s16 lbl_804091DE;
extern void *lbl_8040AE5C;

struct bolt_owner_flags_s {
    u32 pad0 : 10;
    u32 unk10 : 2;
    u32 pad12 : 20;
};

static inline s32 BoltTestTerrain(struct addbolt_s *bolt, struct nuvec_s *start, struct nuvec_s *delta) {
    s32 hitType = NewRayCast(start, delta, bolt->unkD8, NULL);
    if (hitType != 0) {
        bolt->platId = fn_8005A82C();
        bolt->unkE2 = (s8)(hitType - 1);
        bolt->hitNorm = *(struct nuvec_s *)&lbl_80348074;
        return 1;
    }
    bolt->unkE2 = bolt->platId = -1;
    return 0;
}

static inline s32 BoltHitForce(struct addbolt_s *bolt, struct nuvec_s *pts, struct nuvec_s *boxMin, struct nuvec_s *boxMax, f32 rad) {
    struct nuvec_s *p;
    s32 n;
    if (bolt->unkE5 != 0) {
        p = &pts[1];
        n = 1;
    } else {
        p = &pts[0];
        n = 3;
    }
    if (HitForce(bolt->owner, p, n, boxMin, boxMax, 1, (s32)bolt, 1, rad) != 0) {
        BoltDebris((u8 *)bolt, pts, -1, NULL);
        if (*(void **)((u8 *)bolt->owner + 0xEEC) != NULL) {
            NewRumble(**(s32 **)(*(u8 **)((u8 *)bolt->owner + 0xEEC) + 0x61C),
                      bolt->type == 1 ? lbl_801A18F0[0] : lbl_801A18F4[0]);
        }
        bolt->active = 0;
        ((struct bolt_owner_flags_s *)((u8 *)bolt->owner + 0xF24))->unk10 = 2;
        *((u8 *)bolt->owner + 0x1081) = 0xFF;
        fn_8006DCD4(lbl_801A17AC, (s32)&bolt->pos);
        return 1;
    }
    return 0;
}

s32 AddBolt(void *arg0, struct nuvec_s *arg1, struct numtx_s *arg2, f32 farg0, f32 farg1, s8 arg3, u16 arg4, f32 farg2, f32 farg3) {
    struct nuvec_s sp8;
    struct nuvec_s sp18;
    struct nuvec_s sp28;
    struct nuvec_s sp38;
    struct nuvec_s sp48[3];
    struct nuvec_s sp70;
    struct addbolt_s *bolt;
    s32 idx;
    s32 sfx;
    s32 count;
    s32 hit;
    f32 dist;
    f32 backDist;
    f32 tBack;

    idx = -1;
    sfx = -1;
    count = 0;
    while (((struct addbolt_s *)lbl_803E8690)[lbl_8040A64C].active != 0 && (((struct addbolt_s *)lbl_803E8690)[lbl_8040A64C].flags & 4) && count < 0x20) {
        lbl_8040A64C++;
        if (lbl_8040A64C == 0x20) {
            lbl_8040A64C = 0;
        }
        count++;
    }
    if (count != 0x20) {
        idx = lbl_8040A64C;
        bolt = &((struct addbolt_s *)lbl_803E8690)[idx];
        bolt->unkB4 = farg2;
        bolt->unkB8 = farg3;
        bolt->unkE5 = 0;
        bolt->unkEA = lbl_804091DE;
        if (lbl_804091DE == 0xC) {
            bolt->unkE6 = 0;
        } else if (lbl_804091DE == 0x10) {
            bolt->unkE6 = 2;
        } else {
            switch (arg3) {
            case 1:
                if (lbl_80409410->unk19C == 0xD) {
                    bolt->unkE6 = 0x2F;
                } else {
                    bolt->unkE6 = 0;
                }
                sfx = PauseMenu_HandleEntry1(lbl_801A181C);
                break;
            case 8:
                bolt->unkE6 = 0;
                break;
            case 6:
                sfx = PauseMenu_HandleEntry1(lbl_801A182C);
                break;
            case 7:
            case 3:
                bolt->unkE6 = 0;
                sfx = PauseMenu_HandleEntry1(lbl_801A1840);
                break;
            case 4:
                bolt->unkE6 = 0;
                sfx = PauseMenu_HandleEntry1(lbl_801A1848);
                break;
            case 5:
                bolt->unkE6 = 0;
                sfx = PauseMenu_HandleEntry1(lbl_801A1850);
                break;
            case 9:
                bolt->unkE5 = 1;
                bolt->unkE6 = 1;
                sfx = PauseMenu_HandleEntry1(lbl_801A185C);
                break;
            default:
                bolt->unkE6 = 1;
                sfx = PauseMenu_HandleEntry1(lbl_801A1864);
                break;
            }
            if (arg0 != NULL) {
                switch (*(s8 *)(*(u8 **)(*(u8 **)((u8 *)arg0 + 0x64) + 0x20) + 0xE5)) {
                case 1:
                    if (*(s16 *)((u8 *)arg0 + 0x1074) == 0x7C) {
                        sfx = PauseMenu_HandleEntry1(lbl_801A1864);
                    } else {
                        sfx = PauseMenu_HandleEntry1(lbl_801A1850);
                    }
                    break;
                case 4:
                    sfx = PauseMenu_HandleEntry1(lbl_801A186C);
                    if (*(s16 *)((u8 *)arg0 + 0x1074) == 0x5F) {
                        bolt->unkEA = 0xC;
                        bolt->unkE6 = 0;
                    } else {
                        bolt->unkEA = 0x10;
                        bolt->unkE6 = 2;
                    }
                    break;
                default:
                    switch (*(s16 *)((u8 *)arg0 + 0x1074)) {
                    case 0x3E:
                        sfx = PauseMenu_HandleEntry1(lbl_801A1878);
                        break;
                    case 0x48:
                    case 0x63:
                        sfx = PauseMenu_HandleEntry1(lbl_801A1884);
                        break;
                    case 0x7:
                        bolt->unkEA = 0xC;
                        sfx = PauseMenu_HandleEntry1(lbl_801A1890);
                        break;
                    case 0x7C:
                    case 0x21:
                        bolt->unkEA = 0xC;
                        break;
                    case 0x39:
                        sfx = PauseMenu_HandleEntry1(lbl_801A1898);
                        break;
                    case 0x5D:
                        sfx = PauseMenu_HandleEntry1(lbl_801A18B0);
                        break;
                    case 0x5E:
                        sfx = PauseMenu_HandleEntry1(lbl_801A18C0);
                        break;
                    }
                    break;
                }
            }
        }
        if (lbl_804091D8 == 0 && sfx != -1) {
            fn_8006DE5C(sfx, (s32)arg1);
        }
        bolt->owner = arg0;
        bolt->pos = *arg1;
        bolt->prevPos = bolt->pos;
        bolt->life = farg1;
        bolt->type = (u8)arg3;
        bolt->flags = arg4;
        bolt->unkC0 = lbl_801A18D0[0];
        bolt->unkBC = lbl_801A18D4[0];
        bolt->speed = farg0;
        SetBoltColour((u8 *)bolt);
        bolt->active = 1;
        bolt->unkE7 = 0;
        bolt->vel.y = lbl_801A18D0[0];
        bolt->vel.x = lbl_801A18D0[0];
        bolt->vel.z = farg0;
        switch (bolt->type) {
        case 1:
        case 6:
        case 7:
            bolt->radius = lbl_804091AC;
            break;
        case 9:
            bolt->radius = lbl_804091C0;
            break;
        default:
            bolt->radius = lbl_804091A0;
            break;
        }
        if (bolt->unkE5 != 0) {
            bolt->unkD0 = bolt->radius;
        } else {
            bolt->unkD0 = bolt->radius * lbl_801A18D8[0];
        }
        if (bolt->owner != NULL && *(s16 *)((u8 *)bolt->owner + 0x1074) == 0x5D) {
            bolt->unkBC = lbl_801A18DC[0];
        }
        bolt->radius *= bolt->unkBC;
        bolt->unkD0 *= bolt->unkBC;
        fn_8000DD40(&bolt->mtx2, 0x4000);
        bolt->mtx = *arg2;
        NuVecMtxRotate(&bolt->vel, &bolt->vel, &bolt->mtx);
        if (arg0 != NULL) {
            f32 scale = (lbl_80409410->unk198 == 0x4D) ? lbl_801A18E0[0] : lbl_801A18E4[0];
            NuVecScale(&sp70, (struct nuvec_s *)((u8 *)arg0 + 0xF3C), scale);
            NuVecAdd(&bolt->vel, &bolt->vel, &sp70);
            bolt->speed += fn_8000CB50(&sp70);
        }
        NuVecNorm(&bolt->dir, &bolt->vel);
        fn_8000EFE0(&bolt->mtx2, &bolt->mtx2, &bolt->mtx);
        bolt->platId = -1;
        sp48[1] = bolt->pos;
        if (bolt->unkE5 == 0) {
            sp38.y = lbl_801A18D0[0];
            sp38.x = lbl_801A18D0[0];
            sp38.z = 2.0f * bolt->unkD0;
            NuVecMtxRotate(&sp38, &sp38, &bolt->mtx);
            NuVecSub(&sp48[0], &bolt->pos, &sp38);
            NuVecAdd(&sp48[2], &bolt->pos, &sp38);
        }
        bolt->boxMin.x = bolt->pos.x - bolt->radius;
        bolt->boxMin.y = bolt->pos.y - bolt->radius;
        bolt->boxMin.z = bolt->pos.z - bolt->radius;
        bolt->boxMax.x = bolt->pos.x + bolt->radius;
        bolt->boxMax.y = bolt->pos.y + bolt->radius;
        bolt->boxMax.z = bolt->pos.z + bolt->radius;
        if (lbl_80409410->unk19C == 0xD && bolt->type == 1) {
            bolt->pos.x += 2.0f * arg2->_20;
            bolt->pos.y += 2.0f * arg2->_21;
            bolt->pos.z += 2.0f * arg2->_22;
        }
        if (bolt->type != 1 || !(*(s32 *)((u8 *)lbl_804093A8 + 4) & 0x20) || lbl_80409410->unk19C == 0xD) {
            dist = bolt->speed * bolt->life;
            NuVecScale(&sp8, &bolt->dir, bolt->speed * lbl_804091D4);
            bolt->unkD4 = lbl_804091D4;
            if (arg0 != NULL) {
                backDist = *(f32 *)((u8 *)arg0 + 0xBC) * lbl_801A18E8[0];
            } else {
                backDist = lbl_801A18EC[0];
            }
            NuVecScale(&sp18, &bolt->dir, backDist);
            NuVecSub(&sp28, &bolt->pos, &sp18);
            NuVecAdd(&sp8, &sp8, &sp18);
            if (bolt->type == 1 && !(*(s32 *)((u8 *)lbl_804093A8 + 4) & 0x20)) {
                bolt->unkD8 = lbl_801A18D0[0];
            } else {
                bolt->unkD8 = bolt->unkD0;
            }
            if (BoltTestTerrain(bolt, &sp28, &sp8) != 0) {
                tBack = bolt->life * (backDist / dist);
                bolt->life = bolt->unkD4 + tBack;
                bolt->life = (bolt->life * *(f32 *)((u8 *)lbl_8040AE5C + 0x98)) - tBack;
                if (bolt->life <= lbl_801A18D0[0]) {
                    NuVecAdd(&sp28, &sp28, &sp8);
                    AddGameDebris(lbl_80409410->unk1B8, (s8)bolt->unkE6, (s32)&sp28);
                    AddGameDebris(lbl_80409410->unk1B8, (s8)bolt->unkE6, (s32)&bolt->pos);
                    bolt->active = 0;
                    if (BoltHitGameObjects(bolt, sp48, &bolt->boxMin, &bolt->boxMax, 0, bolt->unkD0) == 0) {
                        s32 handled = 0;
                        if ((bolt->flags & 1) || (bolt->flags & 8) || (bolt->owner != NULL && (*(s32 *)((u8 *)bolt->owner + 0xF24) & 1))) {
                            if (bolt->platId != -1) {
                                BoltHitPlat((u8 *)bolt);
                                handled = 1;
                            } else {
                                handled = BoltHitForce(bolt, sp48, &bolt->boxMin, &bolt->boxMax, bolt->unkD0);
                                if (handled == 0) {
                                    handled = BoltHitParts((u8 *)bolt, sp48, &bolt->boxMin, &bolt->boxMax, bolt->unkD0);
                                }
                            }
                        }
                        if (handled == 0) {
                            fn_8006DCD4(lbl_801A17AC, (s32)&bolt->pos);
                        }
                        if (bolt->owner != NULL && (*(s32 *)((u8 *)bolt->owner + 0x20C) & 0x01000000)) {
                            AlertSurroundingCreatures(bolt->owner, &bolt->pos);
                        }
                    }
                    return -1;
                }
            }
        } else {
            bolt->flags |= 2;
        }
        lbl_8040A64C++;
        if (lbl_8040A64C == 0x20) {
            lbl_8040A64C = 0;
        }
    }
    lbl_804091D8 = 0;
    lbl_804091DC = -1;
    return idx;
}

void fn_80028234(struct nuvec_s *, s32, s32, s32, s32, f32);
void NewTerrHitInfo(s32 *);
void fn_80063E40(s32, struct nuvec_s *, s32, s32, s32);
extern const f32 lbl_801A18F8[];
extern const f32 lbl_801A18FC[];
extern const f32 lbl_801A1900[];
extern const f32 lbl_801A1904[];
extern const f32 lbl_801A1908[];
extern const f32 lbl_801A190C[];
extern const f32 lbl_801A1910[];

static inline s32 BoltHitForceUpd(struct addbolt_s *bolt, struct nuvec_s *pts, struct nuvec_s *boxMin, struct nuvec_s *boxMax, f32 rad) {
    struct nuvec_s *p;
    s32 n;
    if (bolt->unkE5 != 0) {
        p = &pts[1];
        n = 1;
    } else {
        p = &pts[0];
        n = 3;
    }
    if (HitForce(bolt->owner, p, n, boxMin, boxMax, 1, (s32)bolt, 1, rad) != 0) {
        BoltDebris((u8 *)bolt, pts, -1, NULL);
        if (*(void **)((u8 *)bolt->owner + 0xEEC) != NULL) {
            NewRumble(**(s32 **)(*(u8 **)((u8 *)bolt->owner + 0xEEC) + 0x61C),
                      bolt->type == 1 ? lbl_801A1900[0] : lbl_801A1904[0]);
        }
        bolt->active = 0;
        ((struct bolt_owner_flags_s *)((u8 *)bolt->owner + 0xF24))->unk10 = 2;
        *((u8 *)bolt->owner + 0x1081) = 0xFF;
        fn_8006DCD4(lbl_801A17AC, (s32)&bolt->pos);
        return 1;
    }
    return 0;
}

void UpdateBolts(void) {
    struct nuvec_s sp8;
    u8 sp18[0x20];
    struct nuvec_s sp38;
    struct nuvec_s sp48[3];
    struct nuvec_s sp70;
    struct nuvec_s sp80;
    s32 sp90;
    s32 i;
    struct addbolt_s *bolt;

    sp8 = *(struct nuvec_s *)&lbl_801D597C;
    ((void *(*)())memset)(sp18, 0, 0x20);
    bolt = (struct addbolt_s *)lbl_803E8690;
    for (i = 0; i < 0x20; i++, bolt++) {
        if (bolt->active != 0 && sp18[i] == 0) {
            if (!(bolt->flags & 2)) {
                bolt->unkD4 -= lbl_80408E9C;
                if (bolt->unkD4 <= lbl_801A18F8[0]) {
                    NuVecScale(&sp70, &bolt->dir, bolt->speed * lbl_804091D4);
                    bolt->unkD4 = lbl_804091D4;
                    if (BoltTestTerrain(bolt, &bolt->pos, &sp70) != 0) {
                        sp8 = *(struct nuvec_s *)((u8 *)lbl_8040AE5C + 0xA8);
                        NewTerrHitInfo(&sp90);
                        bolt->life = bolt->unkD4 * *(f32 *)((u8 *)lbl_8040AE5C + 0x98) + bolt->unkC0;
                    }
                }
            }
            bolt->unkC0 += lbl_80408E9C;
            bolt->pos.x += bolt->vel.x * lbl_80408E9C;
            bolt->pos.y += bolt->vel.y * lbl_80408E9C;
            bolt->pos.z += bolt->vel.z * lbl_80408E9C;
            sp48[1] = bolt->pos;
            if (bolt->unkE5 == 0) {
                sp38.y = lbl_801A18F8[0];
                sp38.z = 2.0f * bolt->unkD0;
                sp38.x = lbl_801A18F8[0];
                NuVecMtxRotate(&sp38, &sp38, &bolt->mtx);
                NuVecSub(&sp48[0], &bolt->pos, &sp38);
                NuVecAdd(&sp48[2], &bolt->pos, &sp38);
            }
            bolt->boxMin.x = bolt->pos.x - bolt->radius;
            bolt->boxMin.y = bolt->pos.y - bolt->radius;
            bolt->boxMin.z = bolt->pos.z - bolt->radius;
            bolt->boxMax.x = bolt->pos.x + bolt->radius;
            bolt->boxMax.y = bolt->pos.y + bolt->radius;
            bolt->boxMax.z = bolt->pos.z + bolt->radius;
            if (bolt->unkC0 >= bolt->life) {
                if (bolt->unkE2 != -1 && bolt->type != 1) {
                    f32 dot2 = 2.0f * (bolt->hitNorm.x * bolt->vel.x + bolt->hitNorm.y * bolt->vel.y + bolt->hitNorm.z * bolt->vel.z);
                    sp80.x = bolt->vel.x - dot2 * bolt->hitNorm.x;
                    sp80.y = bolt->vel.y - dot2 * bolt->hitNorm.y;
                    sp80.z = bolt->vel.z - dot2 * bolt->hitNorm.z;
                    NuVecScale(&sp80, &sp80, lbl_801A18FC[0]);
                    BoltDebris((u8 *)bolt, sp48, -1, &sp80);
                } else {
                    BoltDebris((u8 *)bolt, sp48, -1, NULL);
                }
                bolt->active = 0;
                if (BoltHitGameObjects(bolt, sp48, &bolt->boxMin, &bolt->boxMax, 0, bolt->unkD0) == 0) {
                    s32 handled = 0;
                    if ((bolt->flags & 1) || (bolt->flags & 8) || (bolt->owner != NULL && (*(s32 *)((u8 *)bolt->owner + 0xF24) & 1))) {
                        if (bolt->platId != -1) {
                            BoltHitPlat((u8 *)bolt);
                            handled = 1;
                        } else {
                            handled = BoltHitForceUpd(bolt, sp48, &bolt->boxMin, &bolt->boxMax, bolt->unkD0);
                            if (handled == 0) {
                                handled = BoltHitParts((u8 *)bolt, sp48, &bolt->boxMin, &bolt->boxMax, bolt->unkD0);
                            }
                        }
                    }
                    if (handled == 0) {
                        fn_8006DCD4(lbl_801A17AC, (s32)&bolt->pos);
                    }
                    if (bolt->owner != NULL && (*(s32 *)((u8 *)bolt->owner + 0x20C) & 0x01000000)) {
                        AlertSurroundingCreatures(bolt->owner, &bolt->pos);
                    }
                }
            } else {
                if (BoltHitGameObjects(bolt, sp48, &bolt->boxMin, &bolt->boxMax, (s32)sp18, bolt->unkD0) == 0) {
                    if (!((bolt->flags & 1) || (bolt->flags & 8) || (bolt->owner != NULL && (*(s32 *)((u8 *)bolt->owner + 0xF24) & 1))) ||
                        BoltHitForceUpd(bolt, sp48, &bolt->boxMin, &bolt->boxMax, bolt->unkD0) == 0) {
                        if (BoltHitParts((u8 *)bolt, sp48, &bolt->boxMin, &bolt->boxMax, bolt->unkD0) == 0) {
                            if (bolt->type == 9) {
                                s32 fx = *(s32 *)(*(u8 **)((u8 *)lbl_80409410->unk1B8 + 8) + 0x514);
                                if (fx != -1) {
                                    s32 cnt = ParticlesPerSecond(lbl_801A1908[0], lbl_80408E9C);
                                    if (cnt > 0) {
                                        fn_80063E40(fx, &bolt->pos, cnt, 0, 0);
                                    }
                                }
                            }
                            {
                                f32 f = (bolt->type == 1) ? lbl_801A190C[0] : lbl_801A1910[0];
                                fn_80028234(&bolt->pos, bolt->unkDC, 2, 0x4000, 0x4000, bolt->radius * f);
                            }
                        }
                    }
                }
            }
        }
    }
}

extern APICHARACTERMODELLIST FreePlayModelList[] asm("lbl_803E82B4");
extern int InModelList(APICHARACTERMODELLIST *list, int id, int *index);
extern int CategoryFlags[8] asm("lbl_801D63A4");
extern int RandomIDFromFlags_(int mask) asm("RandomIDFromFlags");
extern int GAMEDEMO asm("lbl_80408FE0");
extern int FreePlayResidentCount asm("lbl_8040B148");
extern char PlayerList[] asm("lbl_8040B024");
extern int FreePlayModelCount asm("lbl_80409200");
extern GameObject_s *Player[MAX_PLAYERS] asm("gPlayer1Pointer");
extern int FreePlayBonusCount asm("lbl_8040B144");
extern CHARACTERDATA GameCData[] asm("lbl_801D2DD0");
extern int Collected(int kind) asm("fn_800AC304");

static inline void AddFreePlayModel(int number) {
    int i;

    if (number != -1 && FreePlayModelCount < 32) {
        if (FreePlayModelCount < 2) {
            PlayerList[FreePlayModelCount] = number;
        }
        for (i = 0; i < FreePlayModelCount; i++) {
            if (FreePlayModelList[i].character_id == number) {
                return;
            }
        }
        FreePlayModelList[FreePlayModelCount].character_id = number;
        FreePlayModelList[FreePlayModelCount].animated = 1;
        FreePlayModelCount++;
        FreePlayModelList[FreePlayModelCount].character_id = NO_CHARACTER;
    }
}

static inline void add_kind(int kind) {
    if (kind != -1) {
        AddFreePlayModel(kind);
        FreePlayBonusCount++;
    }
}

static inline int CategoryException(int kind, int flags) {
    if (flags == CategoryFlags[CATAGORY_JEDIBADDIE] && kind == CHAR_GRIEVOUS) {
        return 1;
    }
    if (flags == CategoryFlags[CATAGORY_JEDI] && kind == CHAR_GRIEVOUS) {
        return 1;
    }
    return 0;
}

static inline int InModelListFlags(APICHARACTERMODELLIST *list, int mask) {
    if (list) {
        for (; list->character_id != NO_CHARACTER; list++) {
            if (Collected(list->character_id) && (GameCData[list->character_id].flags & mask) == mask
                && !CategoryException(list->character_id, mask)) {
                return 1;
            }
        }
    }
    return 0;
}

void MakeFreePlayModelList(int first, int second, int area, int number) {
    int kinds[2];
    unsigned char *list;
    int i;

    kinds[0] = first;
    kinds[1] = second;
    FreePlayModelCount = 0;
    FreePlayResidentCount = 0;
    FreePlayBonusCount = 0;
    for (i = 0; i < 2; i++) {
        if (kinds[i] != -1) {
            AddFreePlayModel(kinds[i]);
        } else if (Player[i]) {
            AddFreePlayModel(Player[i]->character_id);
        }
    }

    if (FreePlayModelCount < 2) {
        FreePlayModelCount = 0;
        if (number != -1 && LData[number].players[0] != -1 && LData[number].players[1] != -1
            && LData[number].players[0] != LData[number].players[1]) {
            AddFreePlayModel(LData[number].players[0]);
            AddFreePlayModel(LData[number].players[1]);
        } else {
            AddFreePlayModel(CHAR_QUIGONJINN);
            AddFreePlayModel(CHAR_OBIWANKENOBI);
        }
    }
    PlayerList[2] = -1;

    if (area != -1) {
        list = AData[area].free_play_characters;
        if (list) {
            while (*list != NO_CHARACTER) {
                AddFreePlayModel(*list);
                list += 2;
                FreePlayResidentCount++;
            }
        }
    }

    if (GAMEDEMO) {
        add_kind(CHAR_TC14);
        add_kind(CHAR_R2D2);
        add_kind(CHAR_ANAKIN_BOY);
        add_kind(CHAR_JARJARBINKS);
        add_kind(CHAR_ROYAL_GUARD);
    } else {

        for (i = 0; i < CATAGORY_COUNT; i++) {
            if (i != CATAGORY_BLASTER && !InModelListFlags(FreePlayModelList, CategoryFlags[i])) {
                add_kind(RandomIDFromFlags_(CategoryFlags[i]));
            }
        }
        if (InModelList(FreePlayModelList, CHAR_YODA, 0)) {
            AddFreePlayModel(CHAR_SAUCER);
        }
    }
}
