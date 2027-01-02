#include "types.h"

#include "lsw/aiscript.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/nudlisttypes.h"
#include "lsw/numath.h"
#include "lsw/pad_buttons.h"

extern void *NuSpecialGetDrawPos(void *);
extern f32 lbl_804099B0;
extern f32 lbl_804099E0;

struct gameaiscript_owner_s {
    u8 *object;
};

struct gameaiscript_packet_s {
    u8 opaque[0x50];
    struct gameaiscript_owner_s *owner;
};

extern s32 NuStrICmp(char *, char *);
extern char str_ScriptBehavior_Rotational[];
extern char str_Bool_FALSE[];

extern char str_Bool_False[];

extern void *lbl_80409410;
extern s32 fn_8012741C(void *, struct gameaiscript_owner_s *, s32, s32);

extern f32 AIParamToFloat(void *, char *);

extern u8 *lbl_80409004;
extern u8 *lbl_80409008;
extern s32 fn_8000ABDC(f32, f32);

s32 CancelHint();
extern s32 lbl_803E0278[];

s32 CurrentHintId();

s32 FindObstacle(s32);

s32 FindObstacle(s32);

s32 FindObstacle(s32);

extern s32 lbl_804091F8;

s32 FindObstacle(s32);

extern s32 lbl_8040AFA8;

s32 AIPathFindLocator();

extern char *NuStrIStr(char *, char *);
extern char str_Entity_InRange[];
extern char str_Entity_Throwable[];

s32 FindObstacle(s32);

s32 FindObstacle(s32);

extern s32 lbl_8040B108;

s32 FindTube(s32);

extern void *lbl_80408DF0;

u8 *FindDoorTrigger(u8 *scene, const char *name);

u32 NuAToI(char *);

s32 FindForceObject(void *, char *, s32);

s32 GetNamedGameObject(void *, char *, s32);

s32 FindCutScene(char *);

extern void ObjHitObj(void *, void *, s32);

extern char str_ScriptParam_Character[];
extern char lbl_801AD850[];
extern char lbl_801AD858[];

extern void fn_80103F64(void);
extern void SetForceBack(void *, f32);
extern char lbl_801AD9F4[];

extern void NewGameCameraShake(void *, f32, f32, f32);
extern u8 MenuHeader[];
extern char str_ScriptParam_Mul[];
extern char str_ScriptParam_SpeedEq[];
extern char str_ScriptParam_TimeEq[];

extern char str_ScriptFlag_DontSetMax[];
extern char str_ScriptScope_Default[];

extern char str_ScriptDir_In[];
extern char str_ScriptParam_Pivot[];
extern char str_ScriptScope_Global[];
extern char str_ScriptScope_Default[];

/* Character flag word at +0xF24, written by Action_Kill, Action_Respawnable,
 * Action_SetTaggable and Action_CannotDropIn. */
struct gameaiscript_f24_s {
    u32 unk0 : 3;
    u32 keepWeaponOut : 1; /* Action_KeepWeaponOut */
    u32 unk4 : 1;
    u32 buttonMash : 1; /* Action_AttackButtonMash */
    u32 unk6 : 2;
    u32 canAttack : 1; /* Action_CanAttack */
    u32 unk9 : 11;
    u32 predictive : 1;
    u32 unk15 : 2;
    u32 respawn : 1;
    u32 respawnAtOrigin : 1;
    u32 unk19 : 3;
    u32 notTaggable : 1;
    u32 cannotDropIn : 1;
    u32 unk1e : 2;
};

extern void KillGameObject(void *, s32);
extern char str_ScriptCategory_Character[];
extern char str_ScriptParam_Respawn[];
extern char str_ScriptParam_RespawnAtOrigin[];

extern char lbl_801AD848[];

extern void fn_8009CB88(s32, s32);
extern void fn_8009CBC4(s32, s32);
extern char str_ScriptParam_IX[];

extern s32 AISysSetLevelPath(void *, char *);
extern void AISysCharacterSetPath(void *, s32);
extern void AISysGetCharacterPathPos(s32, void *, void *, s32, s8);
extern u8 *gPlayer1Pointer[];
extern char str_ScriptParam_Name[];

extern void SetHint(s32, s32);
extern char str_ScriptParam_ID[];

extern void SetHintComplete(s32);

extern void NewCutScene(void);

extern char str_ScriptParam_Origin[];

extern void KillPart(void *, s32);
extern void PartKill_ForceThrow(void);
extern s32 lbl_80408888;
extern u8 *lbl_8040AEFC;

extern void fn_800ABCC8(void);
extern s32 TagCharacter(void *, void *);

extern char lbl_801AD9FC[];

extern char str_Entity_Baddie[];
extern char str_Entity_Baddy[];
extern char str_Entity_Goodie[];
extern char str_Entity_Goody[];

extern char *lbl_801D63C4[];

extern char lbl_801AD834[];

/* Character flag word at +0xF28, written by the SetDontMove family. */
struct gameaiscript_f28_s {
    u32 unk0 : 7;
    u32 dontMove : 1;
    u32 cantDie : 1;
    u32 dontSetStopped : 1;
    u32 unka : 22;
};

/* Character flag word at +0x20C; bit 0x4000 set by Action_SetIgnoreAntinodes_Level,
 * bit 0x800000 by Action_SetAIOverrideControl. */
struct gameaiscript_20c_s {
    u32 unk0 : 1;
    u32 dontPush : 1; /* Action_DontPush_Level */
    u32 unk2 : 6;
    u32 aiOverrideControl : 1;
    u32 unk9 : 8;
    u32 ignoreAntinodes : 1;
    u32 unk12 : 14;
};

s32 SetAnimTimeRandom(s32, void *);

s32 CloseDoorObstacle(s32, s32);

s32 AIScriptSetStateByName(s32, s32 *);
extern s32 str_ScriptState_InActive[];

s32 LockDoor(s32, s32);

s32 GetTableLocator();
extern s32 lbl_804093AC;

s32 UnLockDoor(s32, s32);
extern s32 lbl_80409940;
extern s32 lbl_8040B25C;
extern u8 lbl_80409998;

s32 NuCameraClipTestBoundingSphere(s32, s32 *, f32);
extern s32 lbl_801B0F08[];

extern f32 lbl_8040900C;

extern s32 ObstacleChainPhase(void *, s32);

extern s32 UsingForceFreeze(void *);

extern s32 CanFightLikeAJedi(struct gameaiscript_owner_s *);

extern s32 IsCatagory(struct gameaiscript_owner_s *, s32);

extern s32 FindAnimIX(s32, char *);
extern void ResetAnimPacket(void *, s32);

extern void CallDexter(void *);
extern s32 lbl_804093AC;

extern void OpenDoorObstacle(char *, s32, s32, s32, f32);
extern char lbl_801AD820[];

/* Script flag bytes in the level data at lbl_80409410+0x1B4, indexed by owner+0x291. */
struct gameaiscript_flags_s { u8 unk0[0x10]; u8 flags[1]; };

extern void AIMoveInstruction(void *, void *, f32, void *, s32, f32);
extern s32 (*lbl_80408D2C)(char *, void *);

extern s32 NuSpecialFind(void *, void *, char *, s32);
extern void NuSpecialGetInstanceix(void *);
extern s32 fn_8005A5F8(void);
extern s32 lbl_8040AE4C;

extern s32 NuSpecialExists(void *);
extern s32 NuSpecialGetInstAnim(void *);

extern u32 lbl_8040B188;

extern u8 lbl_803EACC4[];

extern s32 HintAvailable(void *);

extern s32 HintComplete(void *);

s32 ResetGameCamera(s32 *);

f32 MidDistanceFromSockStart(void *, void *);
extern void *lbl_80409410;

f32 MidDistanceFromSockStart(void *, void *);
extern void *lbl_80409410;

u64 __ashldi3(s32, s32, u32);
extern s8 str_Bool_ON[];

extern void *lbl_80409410;

extern char str_PlayerID_Player1[];
extern char str_Entity_Player[];
extern char str_PlayerID_Player2[];

/* Character flag word at +0x440, written by Action_SetZeroAcceleration. */
struct gameaiscript_440_s {
    u32 unk0 : 9;
    u32 clockwise : 1;
    u32 unk10 : 9;
    u32 zeroAcceleration : 1;
    u32 unk14 : 7;
    u32 rangeMode : 2; /* Action_SetMaxMovementRange */
    u32 unk1d : 3;
};

void ClearPlayerContext(u8 *);
void ResetPlayerContexts(void *);

extern char str_ScriptParam_State[];
extern void *fn_8008386C(char *, void *);
extern void AIScriptProcessorInit(void *, void *, void *, s32, s32, s32, s32, void *, void *);

extern void ResetDoorTrigger(void *, char *);
extern void *lbl_80409410;

extern s32 str_ScriptState_Base[];
void ResetAICreature(void *, void *);

extern u8 *FindTurret(void *, char *);

extern void NuSpecialSetVisibility(void *, s32);
extern void *memset();

extern f32 fn_8000C038(void);
extern char str_ScriptDir_AntiClockwise[];
extern char str_ScriptDir_Clockwise[];
extern char str_ScriptDir_Reverse[];
extern char str_ScriptTarget_Random2[];

extern void SetForceFreezeTarget(void *, s32);
extern s32 lbl_804099E4;

struct gameaiscript_vec_s {
    f32 x, y, z;
};

extern void NewPlayerCharacter(void *, s32, s32);

extern void *NuCameraGetViewMtx(void);
extern void SetHeadTarget(void *, s32, s32, f32, f32, f32);
extern char lbl_801ADA04[];

extern void *NuCameraGetViewMtx(void);
extern void SetHeadTarget(void *, s32, s32, f32, f32, f32);
extern char lbl_801ADA04[];

extern void *lbl_80408F58;
extern u8 *CheckAIMessage(void *, char *, s32);
extern char str_ScriptParam_Value[];
extern char str_ScriptParam_Increment[];
extern char str_ScriptParam_Decrement[];

extern char str_ScriptParam_Multiply[];
extern char str_ScriptParam_MaxDefault[];
extern char str_ScriptParam_Max[];

extern f32 fn_8000CDFC(void *, void *, void *);
extern void AISysCharacterSetPathCnx(void *, void *, void *, s32);

extern f32 fn_8000CDFC(void *, void *, void *);
extern void AISysCharacterSetPathCnx(void *, void *, void *, s32);

extern char lbl_801AD834[];
extern char lbl_801AD83C[];

extern char str_ScriptParam_Multiplier[];
extern char str_ScriptParam_SnapToSpeed[];
extern void ComplexSockPosition(s32, void *, s32, s32, void *);
extern void ComplexSockAngles(void *);
extern void CurrentStart(void *, s32, s32);

struct gameaiscript_sockpos_s {
    u8 unk0[8];
    struct gameaiscript_vec_s pos;
    u8 unk14[0x20];
};

extern f32 lbl_804099FC;
extern void MoveSockPosition(s32, void *, f32, struct gameaiscript_sockpos_s *);
extern void NuVecRotateX(struct gameaiscript_vec_s *, struct gameaiscript_vec_s *, s32);
extern void NuVecRotateY(struct gameaiscript_vec_s *, struct gameaiscript_vec_s *, s32);
extern void NuVecAdd(struct gameaiscript_vec_s *, struct gameaiscript_vec_s *, struct gameaiscript_vec_s *);
extern s32 NuAngAdd(s32, s32);

extern void *fn_800076C4(void *);
extern void *fn_800076CC(void *, void *);
extern void fn_800E3928(void *, s32, char *, s32);
extern char str_ScriptParam_NameEq[];
s32 Action_PlaySfx(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time);

extern s32 lbl_8040B058;
extern u8 *lbl_80409430;
extern char str_ScriptScope_Default2[];
extern char str_ScriptTarget_AllNonParty[];
extern char str_ScriptTarget_Locator[];

extern s32 sprintf(char *, const char *, ...);
extern void *NuSplineFind(void *, char *);
extern void InitSplinePosition(void *, void *, s32, f32);
extern char str_Format_StringTwoDigits[];
extern char str_ScriptFlag_Looping[];

extern char str_JumpType_JUMP[];
extern char str_JumpType_DBLJUMP[];
extern char str_JumpType_R2D2GLIDE[];
extern char str_JumpType_ZIPUP[];
extern char str_JumpType_USEHATCH[];
extern char str_JumpType_JARJARJUMP[];
extern char str_JumpType_HOVERTUBE[];
extern char str_JumpType_FORGOODIES[];
extern char str_JumpType_FORBADDIES[];
extern char str_JumpType_OBSTACLE[];
extern char str_JumpType_JUMP_NOW[];
extern char str_JumpType_DONT_JUMP_NOW[];
extern char str_JumpType_BLOCK[];
extern char str_JumpType_BIGJUMP[];

struct gameaiscript_18_s {
    s32 w[6];
};

extern void StartBigJump(void *, void *, s32, f32);
extern char str_ScriptParam_TgtCharacter[];
extern char str_ScriptAction_Slam[];
extern char str_ScriptParam_JumpFactor[];

struct gameaiscript_f28b_s {
    u32 unk0 : 15;
    u32 escapeTakeDamage : 1; /* Action_SetDoomedEscapeLocator */
    u32 stillDoTakeHitAnim : 1;
    u32 unk11 : 10;
    u32 invulnerable : 1;
    u32 unk1c : 4;
};

extern s32 (*lbl_80408D08)(char *);
extern s32 (*lbl_80408D10)(u8);
extern char str_ScriptParam_Type[];
extern char str_ScriptParam_Character[];
extern char str_Bool_FALSE[];
extern char str_ScriptFlag_StillDoTakeHitAnim[];

extern void PlayRepeatSfx(char *, f32, s32, f32, void *);
extern char str_ScriptParam_NameEq[];
extern char lbl_801AD878[];
extern char lbl_801AD884[];
extern char lbl_801AD890[];
extern char lbl_801AD89C[];
extern char str_ScriptParam_XEq[];
extern char str_ScriptParam_YEq[];
extern char str_ScriptParam_ZEq[];

struct gameaiscript_part_s {
    void *mtx;
    u32 unk4;
    void *dir;
    u32 unkc[2];
    f32 unk14;
    f32 unk18;
    f32 unk1c;
    u32 unk20;
    void *special;
    s32 unk28;
    u32 unk2c;
    s32 unk30;
    u32 unk34[4];
    void *collide;
    u32 unk48[17];
    f32 unk8c;
    u32 unk90[5];
};

extern struct gameaiscript_part_s lbl_801BB478;
extern f32 lbl_80409710;
extern f32 lbl_80409714;
extern f32 lbl_80408E9C;
extern void fn_80103A78(void *, void *, void *, f32, f32);
extern void fn_8000DC80(void *, void *);
extern void AddPart2(void *);
extern void NewRumble(void *, f32);
extern s32 PartCollide();
extern char str_ScriptParam_X[];
extern char str_ScriptParam_Y[];
extern char str_ScriptParam_Z[];

extern s32 PARTLookupType(char *);
extern void fn_80074D14(s32, void *, s32);
extern char str_ScriptParam_DXEq[];
extern char str_ScriptParam_DYEq[];
extern char str_ScriptParam_DZEq[];

extern void *AIPathFindNode(void *, void *, char *);

extern s32 FindCutSceneInst(void *, s32);

extern void fn_80107A6C(void *, s32);

extern void FreeObstacleChainAnims(void *, s32, s32);

struct gameaiscript_iama_s {
    u8 unk0[0xc];
    char *name;
    u8 unk10[0x38];
};
extern struct gameaiscript_iama_s lbl_801D2DD0[];

struct gameaiscript_level_s {
    u8 unk0[0x1d0];
    u32 beenTo : 1;
    u32 unk1d0 : 31;
    u8 unk1d4[4];
};
extern struct gameaiscript_level_s lbl_803EB190[];

extern s32 lbl_804093AC;
extern s32 GetCounterLocator(s32);
extern char str_CharacterName_Dexter[];

extern u8 lbl_801D68EC[];

struct gameaiscript_cam_s {
    u8 unk0[0xd0];
    struct gameaiscript_vec_s dir;
};
extern u8 gCameraState[];
extern void NuVecSub(void *, void *, void *);

struct gameaiscript_obs18_s {
    u32 unk0 : 23;
    u32 stayOpen : 1;
    u32 unk18 : 2;
    u32 unk1a : 1;
    u32 unk1b : 5;
};

extern char lbl_801AD82C[];
extern void SetObstacleChainPhase(void *, s32, s32, s32);

extern char lbl_801AD810[];

struct gameaiscript_vec3_s { f32 x, y, z; };
extern s32 NuAngSub(s32, s32);

extern void *lbl_80408F74;
extern s32 FindGameDebris(void *, char *);
extern void AddFiniteShotDebrisEffect(s32 *, void *, void *, s32);

extern char str_ScriptFlag_DontCheckTerrain[];
extern struct gameaiscript_vec_s lbl_803E04C4;
extern struct gameaiscript_vec_s lbl_801D5964;
extern void InitPlayerShadow(u8 *);
extern void SetPlayerOnSurface(u8 *, s32);

extern char lbl_801AD870[];
extern char lbl_801AD7E0[];
extern char lbl_801AD7A0[];
extern char str_Bool_FALSE[];
struct gameaiscript_cnx_s {
    s32 unk0;
    u32 flags[2];
};

extern struct gameaiscript_cnx_s *AIPAthFindPathCnx(void *, void *, char *, char *, s32 *);

struct gameaiscript_splinepos_s {
    u8 unk0[7];
    u8 finished;
    u32 unk8;
    u32 unkC;
    struct gameaiscript_vec_s pos;
};

extern char str_ScriptFlag_KillAtEnd[];
extern char str_ScriptFlag_ClearSpline[];
extern s32 lbl_804099F8;
extern f32 lbl_804099F4;
extern void MoveSplinePosition(struct gameaiscript_splinepos_s *, f32);

extern char str_ScriptParam_Distance[];
extern char str_ScriptParam_Tolerance[];

extern s32 NuRand(s32);
extern char str_ScriptScope_Personal[];
extern char str_ScriptScope_Indexed[];
extern char str_ScriptAction_TakeDamage[];
extern char str_ScriptTarget_Random[];
extern char str_Format_StringInt[];
extern char str_Format_StringString[];

struct gameaiscript_pathstate_s {
    s32 node;
    u8 *unk4;
    s32 unk8;
    u32 unkC;
    s32 unk10;
    s32 unk14;
};

extern void AISysGetPathPos(void *, u8 *, struct gameaiscript_pathstate_s *, s32, s32);
extern f32 fn_8000ED40(f32);

extern f32 lbl_801AEBDC[];
extern s32 str_ScriptParam_AxisX[];
extern s32 str_ScriptParam_AxisY[];
extern s32 str_ScriptParam_AxisZ[];
extern s32 str_ScriptParam_Time[];

extern char str_Entity_Player2[];
extern char str_Format_PlayerNum[];

struct gameaiscript_character_name_s {
    u8 pad_00[0xc];
    char *name;
};

struct gameaiscript_named_object_s {
    u8 pad_00[0x64];
    struct gameaiscript_character_name_s *character;
    u8 pad_68[0x1a0];
    u32 flags;
    s32 field_20c;
    u8 pad_210[0x136];
    u8 script_index;
    u8 pad_347[0xd51];
};

struct gameaiscript_script_name_s {
    char name[0xa8];
};

struct gameaiscript_group_s {
    u8 unk0[7];
    u8 count;
    u8 unk8[4];
    struct gameaiscript_owner_s *members[1];
};

struct gameaiscript_alive_obj_s {
    u8 unk0[0x20c];
    u32 flags20c;
    u8 unk210[0x7f];
    u8 dead;
    u8 unk290[0x100];
    struct gameaiscript_group_s *group;
};

extern void CreatureCrate_Stop(void);

struct gameaiscript_baddy_obj_s {
    u8 unk0[0x208];
    u32 flags208;
    u32 flags20c;
    u8 unk210[0xe88];
};

struct gameaiscript_crate_s {
    u8 unk0[0xd4];
    struct gameaiscript_baddy_obj_s *obj;
    u8 unkD8[0x50];
    s32 state;
    u8 unk12C[0x84];
    void *fn;
    u8 unk1B4[0x40];
};

extern char str_ScriptParam_Category[];
extern char str_ScriptParam_MinSpeed[];

extern f32 lbl_804099EC;
extern f32 lbl_80409A00;
extern f32 lbl_80409A04;
extern s32 abs(s32);

extern u32 NuRandInt(void);
extern void *fn_801272FC(void *, void *, s32, s32);
extern void *NuSpecialGetDrawMtx(void *);

extern void *ObjectControllerCreate(void *, char *);
extern void NuStrCpy(char *, char *);
extern void (*NuErrorProlog(char *, s32))();
extern void ObjectControllerSetOnRange(void *, s32, s32);
extern char lbl_801AD758[];
extern char lbl_801AD790[];
extern char lbl_801AD7F0[];
extern char lbl_801AD7FC[];
extern char lbl_801AD804[];
extern char str_Assert_ActionCnxController_LevelScriptOnly[];
extern char str_SourceFile_GameAIScript[];

struct gameaiscript_special_s {
    s32 a;
    s32 b;
    s32 c;
};

struct gameaiscript_objctrl_flags_s {
    u32 checkVisible : 1;
    u32 rest : 31;
};

extern void *AIPathCnxControllerCreate(void *, void *, void *, char *, char *, char *, char *);
extern void *AISysFindPath(void *, char *);
extern void fn_8012CBA8(void *, s32, s32);
extern char lbl_801AD764[];
extern char lbl_801AD76C[];
extern char lbl_801AD770[];
extern char lbl_801AD778[];
extern char lbl_801AD784[];
extern char lbl_801AD7AC[];
extern char lbl_801AD7B4[];
extern char lbl_801AD7C0[];
extern char lbl_801AD7D0[];
extern char lbl_801AD7E4[];

struct gameaiscript_cnxctrl_flags_s {
    u32 unk0 : 1;
    u32 bothWays : 1;
    u32 checkVisible : 1;
    u32 onOpen : 1;
    u32 offOpen : 1;
    u32 rest : 27;
};

extern const f32 lbl_801AD500[];
extern char str_ScriptParam_MinGroupSize[];
extern char str_ScriptParam_MaxGroupSize[];
extern char str_ScriptParam_GroupSize[];
extern char str_ScriptParam_Script[];
extern char str_ScriptParam_MinDX[];
extern char str_ScriptParam_MaxDX[];
extern char str_ScriptParam_MinDY[];
extern char str_ScriptParam_MaxDY[];
extern char str_ScriptParam_DX[];
extern char str_ScriptParam_DY[];
extern char str_ScriptParam_SplineName[];
extern char str_ScriptDir_Backwards[];
extern char str_ScriptParam_SpeedMultiplier[];

extern char lbl_801AD8B4[];
extern char lbl_801AD8BC[];
extern char lbl_801AD8D0[];
extern char lbl_801AD8DC[];
extern char lbl_801AD8F0[];
extern char lbl_801AD8FC[];
extern char lbl_801AD90C[];
extern char lbl_801AD91C[];
extern char lbl_801AD92C[];
extern char lbl_801AD938[];
extern char lbl_801AD948[];
extern char lbl_801AD950[];
extern char lbl_801AD958[];
extern char lbl_801AD960[];
extern char lbl_801AD96C[];
extern char lbl_801AD978[];
extern char lbl_801AD984[];
extern char lbl_801AD990[];
extern char lbl_801AD99C[];
extern char lbl_801AD9A8[];
extern char lbl_801AD9B4[];
extern char lbl_801AD9C0[];
extern char lbl_801AD9D4[];

struct gameaiscript_gtop_node_s {
    u8 pad0[4];
    struct gameaiscript_vec_s pos;
    u8 pad10[4];
    f32 radiusSq;
    u8 pad18[0x13];
    u8 flags;
    u16 cnxIdx;
    u8 pad2e[0x2a];
};

struct gameaiscript_gtop_cnx_s {
    u8 node0;
    u8 pad1[0x13];
    s16 rot;
    u8 pad16[6];
    f32 len;
    u8 pad20[8];
};

extern char str_ScriptParam_Locator[];

extern f32 fn_8000CD08(void *, void *, void *);

extern s32 NuSpecialFindMulti(void *, void *, char *, s32, s32);
extern f32 lbl_804099E8;
extern char str_ScriptParam_FireInterval[];
extern char str_ScriptTarget_Nearest[];
extern char str_ScriptBehavior_Predictive[];

extern char str_ScriptParam_RotY[];

extern char str_ScriptParam_Random[];

extern u8 lbl_803E0198[];

extern char str_ScriptParam_WaitTime[];

f32 GetCharacterGoalSpeed(u8 *a)
{
    u8 *b;

    if (a != 0 && (b = *(u8 **)(a + 4)) != 0) {
        switch (b[0xb0]) {
        case 0:
            return *(f32 *)(*(u8 **)(*(u8 **)(a + 0x64) + 0x20) + 0x18) * lbl_80408E9C;
        case 1:
            return *(f32 *)(*(u8 **)(*(u8 **)(a + 0x64) + 0x20) + 0x14) * lbl_80408E9C;
        case 2:
            return *(f32 *)(*(u8 **)(*(u8 **)(a + 0x64) + 0x20) + 0x10) * lbl_80408E9C;
        }
    }
    return 0.0f;
}

/* Retail .rodata 0x801ACFAC..0x801AD044 (stripped pools / extern-referenced strings). */
static const u32 unk_801ACFAC[38] = {
    0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F,
    0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C,
    0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x706C6179, 0x65720000, 0x706C6179, 0x65725F32,
    0, 0x506C6179, 0x65722564, 0, 0x62616464, 0x79000000, 0x62616464, 0x69650000,
    0x676F6F64, 0x79000000, 0x676F6F64, 0x69650000, 0x3F800000, 0,
};

f32 GetViewRange(s32 arg0) {
    return (*(f32 *)((s8 *)((*(void **)((s8 *)(((arg0 * 0x48) + (*(s32 *)((s8 *)(lbl_80408DF0) + (0x20))))) + (0x20)))) + (0x84)));
}

f32 GetHearDistance(s32 arg0) {
    return (*(f32 *)((s8 *)((*(void **)((s8 *)(((arg0 * 0x48) + (*(s32 *)((s8 *)(lbl_80408DF0) + (0x20))))) + (0x20)))) + (0x88)));
}

f32 GetMaxViewHeight(s32 arg0) {
    return (*(f32 *)((s8 *)((*(void **)((s8 *)(((arg0 * 0x48) + (*(s32 *)((s8 *)(lbl_80408DF0) + (0x20))))) + (0x20)))) + (0x8C)));
}

f32 GetMinViewHeight(s32 arg0) {
    return (*(f32 *)((s8 *)((*(void **)((s8 *)(((arg0 * 0x48) + (*(s32 *)((s8 *)(lbl_80408DF0) + (0x20))))) + (0x20)))) + (0x90)));
}

s32 GetNamedGameObject(void *sys, char *name, s32 scriptOnly)
{
    u8 *result = 0;
    s32 i;
    char playerName[64];

    for (i = 0; i < lbl_8040B058; i++) {
        struct gameaiscript_named_object_s *object = (struct gameaiscript_named_object_s *)(i * 0x1098 + (u32)lbl_80409430);
        if (object->field_20c < 0 && (!scriptOnly || (object->flags & 0x400))) {
            if ((object->flags & 0x400) && object->script_index != 0xff) {
                struct gameaiscript_script_name_s *scripts = *(struct gameaiscript_script_name_s **)((u8 *)sys + 0x14);
                struct gameaiscript_script_name_s *script = &scripts[object->script_index];
                if (script != 0 && NuStrICmp(script->name, name) == 0) {
                    result = (u8 *)&((struct gameaiscript_named_object_s *)lbl_80409430)[i];
                    break;
                }
            }
            if (NuStrICmp(((struct gameaiscript_named_object_s *)lbl_80409430)[i].character->name, name) == 0) {
                result = (u8 *)&((struct gameaiscript_named_object_s *)lbl_80409430)[i];
                break;
            }
        }
    }

    if (result == 0 && !scriptOnly) {
        if (NuStrICmp(name, str_Entity_Player) == 0) {
            result = lbl_80409004;
        } else if (NuStrICmp(name, str_Entity_Player2) == 0) {
            u8 *player1 = gPlayer1Pointer[0];
            if (lbl_80409004 == player1)
                result = gPlayer1Pointer[1];
            else
                result = player1;
        } else {
            for (i = 0; i < 8; i++) {
                if (gPlayer1Pointer[i] != 0) {
                    sprintf(playerName, str_Format_PlayerNum, i);
                    if (NuStrICmp(playerName, name) == 0) {
                        result = gPlayer1Pointer[i];
                        break;
                    }
                }
            }
        }
    }
    return (s32)result;
}

f32 Condition_LocatedCollectable(void *sys, void *process, struct gameaiscript_packet_s *packet, char *param)
{
    struct gameaiscript_vec_s d;
    f32 best = 3.4028235e38f;
    u8 *obj;
    u8 *c;
    u8 *col;
    f32 dist;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (obj = packet->owner->object) != 0) {
        if ((col = *(u8 **)(obj + 0x660)) != 0) {
            if (*(s32 *)(obj + 0x664) == 0) {
                c = col;
                if (!(c[0x3b] & 1)) {
                if (((struct gameaiscript_pathstate_s *)(obj + 0x66c))->unkC & 0x8000)
                    return 1.0f;
                AISysGetPathPos(sys, c, (struct gameaiscript_pathstate_s *)(obj + 0x66c), 0, 1);
                if (((struct gameaiscript_pathstate_s *)(obj + 0x66c))->unkC & 0x8000) {
                    c[0x3b] |= 2;
                    c[0x3d] = *((struct gameaiscript_pathstate_s *)(obj + 0x66c))->unk4;
                    return 1.0f;
                }
                if (obj[0x668] != *(u16 *)(obj + 0x678))
                    return 0.0f;
                c[0x3b] |= 1;
                *(u8 **)(obj + 0x660) = 0;
                }
            } else
                *(u8 **)(obj + 0x660) = 0;
        }
        c = *(u8 **)((u8 *)lbl_80409410 + 0x71c);
        for (i = *(s32 *)((u8 *)lbl_80409410 + 0x734) - 1; i >= 0; i--, c += 0x40) {
            if (c[0x39] == 0 || (c[0x3b] & 1))
                continue;
            d.x = *(f32 *)(obj + 0x90) - *(f32 *)(c + 0);
            if (!(fn_8000ED40(d.x) < best))
                continue;
            d.z = *(f32 *)(obj + 0x98) - *(f32 *)(c + 8);
            if (!(fn_8000ED40(d.z) < best))
                continue;
            d.y = *(f32 *)(obj + 0x94) - *(f32 *)(c + 4);
            if (!(fn_8000ED40(d.y) < best))
                continue;
            dist = d.x * d.x + d.y * d.y + d.z * d.z;
            if (!(dist < best))
                continue;
            *(u8 **)(obj + 0x660) = c;
            best = dist;
            *(s32 *)(obj + 0x664) = 0;
            if (c[0x3b] & 2) {
                ((struct gameaiscript_pathstate_s *)(obj + 0x66c))->unk4 = 0;
                *(u16 *)(obj + 0x678) = c[0x3d];
            } else if ((*(u32 *)((u8 *)packet + 0x118) & 0x8000)
                && *(s32 *)((u8 *)packet + 0x10c) == *(s32 *)(*(u8 **)((u8 *)sys + 0xc) + 8)) {
                *(struct gameaiscript_pathstate_s *)(obj + 0x66c) = *(struct gameaiscript_pathstate_s *)((u8 *)packet + 0x10c);
                ((struct gameaiscript_pathstate_s *)(obj + 0x66c))->unkC &= ~0x8000;
            } else
                memset(obj + 0x66c, 0, 0x18);
            obj[0x668] = obj[0x679];
        }
    }
    return 0.0f;
}

/* Retail .rodata 0x801AD050..0x801AD064 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD050[5] = {
    0x7468726F, 0x7761626C, 0x65000000, 0x696E7261, 0x6E676500,
};

f32 Condition_MaulShouldRunAway(void *sys, void *process, struct gameaiscript_packet_s *packet, char *param)
{
    struct gameaiscript_vec3_s pos = {5.5f, 0.0f, 3.65f};
    struct gameaiscript_vec3_s d;
    u8 *o;
    s32 i;
    u8 *pl;
    s32 ang;

    o = *(u8 **)((u8 *)packet + 0x50);
    if (o != 0) {
        d.x = *(f32 *)(o + 0x90) - pos.x;
        d.z = *(f32 *)(o + 0x98) - pos.z;
        ang = fn_8000ABDC(d.x, d.z);
        for (i = 0; i < 2; i++) {
            pl = gPlayer1Pointer[i];
            if (pl != 0 && *(s32 *)(pl + 0x20c) < 0) {
                d.x = *(f32 *)(pl + 0x90) - pos.x;
                d.z = *(f32 *)(pl + 0x98) - pos.z;
                if (d.x * d.x + d.z * d.z < 25.0f
                    && NuAngSub(fn_8000ABDC(d.x, d.z), ang) <= 0xe37)
                    return 1.0f;
            }
        }
    }
    return 0.0f;
}

/* Retail .rodata 0x801AD07C..0x801AD090 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD07C[5] = {
    0x6E616D65, 0, 0x77616974, 0x74696D65, 0,
};

s32 Action_GoToDoorTrigger(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    struct gameaiscript_vec_s delta;
    u8 *pk = (u8 *)packet;
    u8 *object;
    struct gameaiscript_owner_s *owner;
    u8 *door;
    u8 *state;
    u8 *trigger;
    u8 *target;
    u8 **targetAddress;
    u8 *candidate;
    u8 *reservedBy;
    u8 **triggers;
    char *value;
    s32 i;
    f32 best;
    f32 distance;

    if (packet != 0 && (owner = packet->owner) != 0) {
        object = owner->object;
        if (firstTime != 0) {
            *(u8 **)(object + 0x660) = 0;
            for (i = 0; i < count; i++) {
                if (NuStrIStr(params[i], str_ScriptParam_Name) != 0) {
                    i++;
                    if (i < count)
                        *(u8 **)(pk + 0xb4) = FindDoorTrigger((u8 *)lbl_80409410, params[i]);
                } else if ((value = NuStrIStr(params[i], str_ScriptParam_WaitTime)) != 0) {
                    *(f32 *)((u8 *)process + 0x40) = AIParamToFloat(packet, value + 9);
                }
            }
        }
        door = *(u8 **)(pk + 0xb4);
        if (door != 0) {
            state = *(u8 **)door;
            if (state != 0 && (*(u32 *)(state + 0x18) & 0x80)) {
                if (*(u8 **)(object + 0x660) != 0 && *(f32 *)((u8 *)process + 0x40) > 0.0f) {
                    f32 remaining = *(f32 *)((u8 *)process + 0x40) - time;
                    *(f32 *)((u8 *)process + 0x40) = remaining;
                    if (remaining < 0.0f) {
                        *(f32 *)((u8 *)process + 0x40) = 0.0f;
                        *(u8 **)(pk + 0xb4) = 0;
                        goto done;
                    }
                } else {
                    *(u8 **)(pk + 0xb4) = 0;
                    return 1;
                }
            }
            {
                /* Keep the null test separate from the saved target pointer. */
                register u8 *found asm("r0") = *(u8 **)(object + 0x660);
                register u8 *copied = found;
                asm("" : "+r" (copied) : "r" (found));
                target = copied;
                if (found != 0)
                    goto have_target;
                best = 3.4028235e38f;
                {
                    /* The retail entry test reuses r0 for the byte count. */
                    register s32 triggerCount asm("r0") = door[6];
                    i = 0;
                    /* Retail uses the null target copy as the initial zero. */
                    if ((s32)copied < triggerCount) {
                        do {
                            candidate = ((u8 **)(door + 0x14))[i];
                            reservedBy = *(u8 **)(candidate + 0xa0);
                            if ((reservedBy == 0 || reservedBy == object) && *(f32 *)(candidate + 0xa4) == 0.0f) {
                                distance = fn_8000CDFC((u8 *)packet->owner + 0x6c, candidate + 0x38, &delta);
                                if (distance < best) {
                                    *(u8 **)(object + 0x660) = candidate;
                                    best = distance;
                                }
                            }
                        } while (++i < door[6]);
                    }
                }
                if (*(u8 **)(object + 0x660) != 0) {
                    *(s32 *)(object + 0x664) = 1;
                    if ((*(u32 *)(pk + 0x118) & 0x8000) &&
                        *(s32 *)(pk + 0x10c) == *(s32 *)(*(u8 **)((u8 *)sys + 0xc) + 8)) {
                        struct gameaiscript_pathstate_s *current = (struct gameaiscript_pathstate_s *)(pk + 0x10c);
                        struct gameaiscript_pathstate_s *path = (struct gameaiscript_pathstate_s *)(object + 0x66c);
                        *path = *current;
                        *(u32 *)(object + 0x678) &= ~0x8000;
                    } else {
                        memset(object + 0x66c, 0, 0x18);
                    }
                    {
                        register u8 *found asm("r0") = *(u8 **)(object + 0x660);
                        u8 *copied = found;
                        asm("" : "+r" (copied) : "r" (found));
                        target = copied;
                        if (found == 0)
                            goto no_target;
                    }
                } else {
                    return 0;
                }
            }
            {
            have_target:
                if (*(s32 *)(object + 0x664) == 1 &&
                    ((reservedBy = *(u8 **)(target + 0xa0)) == 0 || reservedBy == object)) {
                    targetAddress = &target;
                    *(f32 *)(*targetAddress + 0xa4) = 0.25f;
                    if (*(u32 *)(object + 0x678) & 0x8000)
                        AIMoveInstruction(packet, target + 0x38, 0.0f, object + 0x66c, 1, 0.0f);
                    else
                        AISysGetPathPos(sys, *targetAddress + 0x38, (struct gameaiscript_pathstate_s *)(object + 0x66c), 0, 1);
                } else {
                    *(u8 **)(object + 0x660) = 0;
                }
            }
        }
    no_target:
        return 0;
    }
done:
    return 1;
}

/* Retail .rodata 0x801AD09C..0x801AD0C0 (stripped/unmatched pool). */
static const u32 unk_801AD09C[9] = {
    0x42617365, 0, 0x496E4163, 0x74697665, 0, 0x66616C73, 0x65000000, 0x6F726967,
    0x696E0000,
};

extern int HIGHGAMEOBJECT asm("lbl_8040B058");
extern GameObject_s *Obj asm("lbl_80409430");
extern GameObject_s *GetNamedGameObject_(aisys_s *system, char *name, int creatures_only) asm("GetNamedGameObject");
extern char *NuStrIStr_(char *text, char *pattern) asm("NuStrIStr");
extern unsigned char (*LevelCharacterGlobalIDFn)(unsigned char kind) asm("lbl_80408D10");
extern unsigned char (*LevelCharacterTypeIDFn)(char *name) asm("lbl_80408D08");
extern int NuStrICmp_(char *a, char *b) asm("NuStrICmp");

int Action_SetSide(aisys_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, int count,
    int first, float time) {
    int ids[10];
    char *text;
    int side = 0;
    int n = 0;
    GameObject_s *obj = 0;
    int type;
    int kind;
    int i;
    int j;

    if (first) {
        if (packet && packet->object && packet->object->object) {
            obj = packet->object->object;
        }
        for (i = 0; i < count; i++) {
            if (NuStrICmp_(params[i], "neutral") == 0) {
                side = 0;
            } else if (NuStrICmp_(params[i], str_Entity_Goodie) == 0 || NuStrICmp_(params[i], str_Entity_Goody) == 0) {
                side = -1;
            } else if (NuStrICmp_(params[i], str_Entity_Baddie) == 0 || NuStrICmp_(params[i], str_Entity_Baddy) == 0) {
                side = 1;
            } else if ((text = NuStrIStr_(params[i], "type"))) {
                text += 5;
                if (LevelCharacterTypeIDFn && LevelCharacterGlobalIDFn) {
                    type = LevelCharacterTypeIDFn(text);
                    if (type != NO_CHARACTER) {
                        kind = LevelCharacterGlobalIDFn(type);
                        if (kind != NO_CHARACTER && n < 10) {
                            ids[n++] = kind;
                        }
                    }
                }
            } else if ((text = NuStrIStr_(params[i], "character="))) {
                obj = GetNamedGameObject_(system, text + 10, 0);
            }
        }

        if (n) {
            obj = Obj;
            for (i = 0; i < HIGHGAMEOBJECT; i++, obj++) {
                if (obj->api.exists && obj->api.active && obj->api.is_creature) {
                    for (j = 0; j < n; j++) {
                        if (obj->character_id == ids[j]) {
                            obj->api.halves.low &= ~APIOBJF_NEUTRAL;
                            obj->api.halves.low &= ~APIOBJF_BADDIE;
                            switch (side) {
                            case -1:
                                break;
                            case 0:
                                obj->api.halves.low |= APIOBJF_NEUTRAL;
                                break;
                            case 1:
                                obj->api.halves.low |= APIOBJF_BADDIE;
                                break;
                            }
                            obj->ai.opponent = 0;
                            obj->ai.opponent_is_threat = 0;
                            obj->alerted_by = 0;
                            obj->alert_time = 0;
                            break;
                        }
                    }
                }
            }
        } else if (obj) {
            obj->api.halves.low &= ~APIOBJF_NEUTRAL;
            obj->api.halves.low &= ~APIOBJF_BADDIE;
            switch (side) {
            case -1:
                break;
            case 0:
                obj->api.halves.low |= APIOBJF_NEUTRAL;
                break;
            case 1:
                obj->api.halves.low |= APIOBJF_BADDIE;
                break;
            }
            obj->ai.opponent = 0;
            obj->ai.opponent_is_threat = 0;
        }
    }
    return 1;
}

/* Retail .rodata 0x801AD0E0..0x801AD140 (stripped/unmatched pool). */
static const u32 unk_801AD0E0[24] = {
    0x6C6F6361, 0x746F7200, 0x63686172, 0x61637465, 0x72000000, 0x72657370, 0x61776E00, 0x72657370,
    0x61776E5F, 0x61745F6F, 0x72696769, 0x6E000000, 0x73746174, 0x653D0000, 0x46414C53, 0x45000000,
    0x4F4E0000, 0x676C6F62, 0x616C0000, 0x64656661, 0x756C7400, 0x696E0000, 0x7069766F, 0x74000000,
};

extern void NuVecRotateYValZ(NUVEC *out, float length, int angle) asm("NuVecRotateAxis");
extern NUANG NuAngAdd_(NUANG a, NUANG b) asm("NuAngAdd");
extern void NuVecAdd_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecAdd");
extern void NuVecRotateY_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateY");
extern unsigned int NuRandInt_(void) asm("NuRandInt");
extern float AIParamToFloat_(AISCRIPTPROCESS_s *processor, char *text) asm("AIParamToFloat");
extern GameObject_s *player_ asm("lbl_80409004");

int Action_PlaceAheadOfPlayer(aisys_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params,
    int count, int first,
    float time) {
    float distance = 10.0f;
    float length;
    AIPATHCNX_s *connection = 0;
    int forwards = 0;
    GameObject_s *obj;
    AIPATHNODE_s *junction;
    char *text;
    int node;
    int random;
    int back;
    int i;

    if (player_ && packet && packet->object && (obj = packet->object->object)) {
        if (first) {
            distance = 0.0f;
            for (i = 0; i < count; i++) {
                if ((text = NuStrIStr_(params[i], "distance"))) {
                    distance = AIParamToFloat_(packet, text + 9);
                } else if (NuStrIStr_(params[i], "forwards")) {
                    forwards = 1;
                }
            }
        }
        packet->now = system->players[0]->packet->now;

        while (distance > 0.0f) {
            length = packet->now.end ? packet->now.along : 1.0f - packet->now.along;
            if (length > 1.0f) {
                length = 1.0f;
            } else if (length < 0.0f) {
                length = 0.0f;
            }
            length *= packet->now.connection->length;
            if (length >= distance) {
                distance /= packet->now.connection->length;
                if (packet->now.end) {
                    packet->now.along -= distance;
                } else {
                    packet->now.along += distance;
                }
                distance = 0.0f;
            } else {
                if (packet->now.end) {
                    packet->now.along = 0.0f;
                } else {
                    packet->now.along = 1.0f;
                }
                distance -= length;
                node = packet->now.connection->ends[!packet->now.end];
                junction = &packet->now.path->nodes[node];
                random = (unsigned int)NuRandInt_() % junction->connection_count;
                for (i = 0; i < junction->connection_count; i++) {
                    connection = junction->connections[(i + random) % junction->connection_count];
                    if (connection != packet->now.connection) {
                        back = connection->ends[0] != node;
                        if (!(connection->flags[packet->next_end] &
                              (CNXFLAG_BLOCK | CNXFLAG_NO_ENTRY | CNXFLAG_JARJARJUMP | CNXFLAG_USEHATCH | CNXFLAG_ZIPUP
                              |
                               CNXFLAG_R2D2GLIDE | CNXFLAG_DBLJUMP | CNXFLAG_JUMP))) {
                            packet->now.connection = connection;
                            packet->now.end = back;
                            break;
                        }
                    }
                    connection = 0;
                }
                if (connection) {
                    if (connection->ends[0] == node) {
                        packet->now.end = 0;
                        packet->now.along = 0.0f;
                    } else {
                        packet->now.end = 1;
                        packet->now.along = 1.0f;
                    }
                } else {
                    distance = 0.0f;
                }
            }
        }
        if (!forwards) {
            packet->now.end = !packet->now.end;
        }
        packet->now.on_path = 1;
        packet->now.across = 0.0f;
        packet->object->position.x = 0.0f;
        packet->object->position.z = packet->now.along * packet->now.connection->length;
        NuVecRotateY_(&packet->object->position, &packet->object->position, packet->now.connection->yaw);
        NuVecAdd_(&packet->object->position, &packet->object->position,
            &packet->now.path->nodes[packet->now.connection->ends[0]].position);
        obj->api.yaw = packet->now.connection->yaw;
        if (packet->now.end) {
            obj->api.yaw = NuAngAdd_(obj->api.yaw, NU_HALF_TURN);
        }
        obj->heading = obj->api.yaw;
        obj->wanted_heading = obj->api.yaw;
        NuVecRotateYValZ(&obj->facing, 1.0f, obj->api.yaw);
    }
    return 1;
}

/* Retail .rodata 0x801AD164..0x801AD1A0 (stripped/unmatched pool). */
static const u32 unk_801AD164[15] = {
    0x6E616D65, 0x3D000000, 0x70657273, 0x6F6E616C, 0, 0x696E6465, 0x78656400, 0x6E656172,
    0x65737400, 0x72616E64, 0x6F6D3D00, 0x25735F25, 0x64000000, 0x25735F25, 0x73000000,
};

s32 Action_SetLocator_Level(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    char name[64];
    struct gameaiscript_vec_s delta;
    f32 bestDistance = 3.4028235e38f;
    s32 personal = 0;
    s32 indexed = 0;
    s32 nearest = 0;
    s32 random = 0;
    char *base = 0;
    u8 *object = 0;
    u8 *locator = 0;
    u8 *bestLocator = 0;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            object = packet->owner->object;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], str_ScriptParam_NameEq)) != 0)
                    base = p + 5;
                else if (NuStrICmp(params[i], str_ScriptScope_Personal) == 0)
                    personal = 1;
                else if (NuStrICmp(params[i], str_ScriptScope_Indexed) == 0)
                    indexed = 1;
                else if (NuStrICmp(params[i], str_ScriptTarget_Nearest) == 0)
                    nearest = 1;
                else if ((p = NuStrIStr(params[i], str_ScriptParam_Random)) != 0)
                    random = AIParamToFloat(packet, p + 7);
                else if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                    object = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            }
            if (base != 0) {
                if (nearest != 0) {
                    i = 0;
                    do {
                        f32 distance;

                        sprintf(name, str_Format_StringInt, base, i);
                        i++;
                        locator = (u8 *)((s32 (*)(void *, char *))AIPathFindLocator)(sys, name);
                        if (locator != 0) {
                            distance = fn_8000CD08((u8 *)packet + 0x100, locator + 0x10, &delta);
                            if (distance < bestDistance) {
                                bestDistance = distance;
                                bestLocator = locator;
                            }
                        }
                    } while (locator != 0);
                    locator = bestLocator;
                } else {
                    s8 index;
                    u8 *personalData;
                    if (indexed != 0 && (index = (s8)((u8 *)packet->owner)[0x284]) != -1)
                        sprintf(name, str_Format_StringInt, base, index);
                    else if (personal != 0 && (personalData = *(u8 **)((u8 *)packet->owner + 0x64)) != 0)
                        sprintf(name, str_Format_StringString, base, *(char **)(personalData + 0xc));
                    else if (random != 0)
                        sprintf(name, str_Format_StringInt, base, NuRand(0) % random);
                    else
                        sprintf(name, base);
                    locator = (u8 *)((s32 (*)(void *, char *))AIPathFindLocator)(sys, name);
                }
            }
            if (object != 0)
                *(u8 **)(object + 0x39c) = locator;
        }
    }
    return 1;
}

/* Retail .rodata 0x801AD1A4..0x801AD1D8 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD1A4[13] = {
    0x44657874, 0x65720000, 0x72616E64, 0x6F6D0000, 0x646F6E74, 0x5F636865, 0x636B5F74, 0x65727261,
    0x696E0000, 0x6A756D70, 0x5F666163, 0x746F723D, 0,
};

s32 Action_SnapToLocator(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    char locatorName[64];
    s32 personal = 0;
    s32 indexed = 0;
    s32 random = 0;
    s32 checkTerrain = 1;
    char *name = 0;
    u8 *object = 0;
    u8 *locator;
    char *value;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            object = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((value = NuStrIStr(params[i], str_ScriptParam_Name)) != 0)
                name = value + 5;
            else if (NuStrIStr(params[i], str_ScriptScope_Personal) != 0)
                personal = 1;
            else if (NuStrIStr(params[i], str_ScriptScope_Indexed) != 0)
                indexed = 1;
            else if ((value = NuStrIStr(params[i], str_ScriptTarget_Random)) != 0)
                random = AIParamToFloat(packet, value + 9);
            else if ((value = NuStrIStr(params[i], str_ScriptCategory_Character)) != 0)
                object = (u8 *)GetNamedGameObject(sys, value + 10, 0);
            else if (NuStrIStr(params[i], str_ScriptFlag_DontCheckTerrain) != 0)
                checkTerrain = 0;
        }
        if (object == 0) {
            if (packet == 0 || packet->owner == 0 || packet->owner->object == 0)
                return 1;
            object = packet->owner->object;
        }
        locator = *(u8 **)(object + 0x39c);
        if (name != 0) {
            s8 index;
            u8 *personalData;
            if (indexed != 0 && object != 0 && (index = (s8)object[0x284]) != -1)
                sprintf(locatorName, str_Format_StringInt, name, index);
            else if (personal != 0 && object != 0 && (personalData = *(u8 **)(object + 0x64)) != 0)
                sprintf(locatorName, str_Format_StringString, name, *(char **)(personalData + 0xc));
            else if (random != 0)
                sprintf(locatorName, str_Format_StringInt, name, NuRand(0) % random);
            else
                sprintf(locatorName, name);
            locator = (u8 *)((s32 (*)(void *, char *))AIPathFindLocator)(sys, locatorName);
        }
        if (locator != 0) {
            *(struct gameaiscript_vec_s *)(*(u8 **)(object + 0x2f0) + 0x6c) =
                *(struct gameaiscript_vec_s *)(locator + 0x10);
            *(u16 *)(object + 0x27e) = *(u16 *)(locator + 0x1e);
            *(u16 *)(object + 0x1066) = *(u16 *)(locator + 0x1e);
            *(u16 *)(object + 0x1068) = *(u16 *)(locator + 0x1e);
            *(struct gameaiscript_pathstate_s *)(object + 0x3ac) =
                *(struct gameaiscript_pathstate_s *)(locator + 0x20);
            *(struct gameaiscript_vec_s *)(object + 0x9c) = lbl_803E04C4
                = *(struct gameaiscript_vec_s *)(object + 0x90) = *(struct gameaiscript_vec_s *)(object + 0xa8)
                = *(struct gameaiscript_vec_s *)(*(u8 **)(object + 0x2f0) + 0x6c);
            *(struct gameaiscript_vec_s *)(object + 0x1c4) = *(struct gameaiscript_vec_s *)(object + 0x1dc)
                = *(struct gameaiscript_vec_s *)(object + 0x6c);
            *(struct gameaiscript_vec_s *)(object + 0x78) = lbl_801D5964;
            InitPlayerShadow(object);
            if (checkTerrain != 0)
                SetPlayerOnSurface(object, 0);
        }
    }
    return 1;
}

s32 Action_BigJumpToLocator(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    char locatorName[64];
    f32 factor = 1.0f;
    s32 personal = 0;
    s32 indexed = 0;
    s32 random = 0;
    char *name = 0;
    s32 i = 0;
    u8 *object;
    u8 *locator = 0;
    char *value;

    if (packet == 0 || packet->owner == 0 || (object = packet->owner->object) == 0)
        return 1;
    if (firstTime != 0) {
        *(u8 **)((u8 *)packet + 0xb4) = *(u8 **)((u8 *)packet + 0xfc);
        for (; i < count; i++) {
            if ((value = NuStrIStr(params[i], str_ScriptParam_Name)) != 0)
                name = value + 5;
            else if (NuStrIStr(params[i], str_ScriptScope_Personal) != 0)
                personal = 1;
            else if (NuStrIStr(params[i], str_ScriptScope_Indexed) != 0)
                indexed = 1;
            else if ((value = NuStrIStr(params[i], str_ScriptTarget_Random)) != 0)
                random = AIParamToFloat(packet, value + 9);
            else if ((value = NuStrIStr(params[i], str_ScriptParam_JumpFactor)) != 0) {
                factor = AIParamToFloat(packet, value + 12);
                if (factor < 0.0f)
                    factor = 0.0f;
            }
        }
        if (name != 0) {
            s8 index;
            u8 *personalData;
            if (indexed != 0 && object != 0 && (index = (s8)object[0x284]) != -1)
                sprintf(locatorName, str_Format_StringInt, name, index);
            else if (personal != 0 && object != 0 && (personalData = *(u8 **)(object + 0x64)) != 0)
                sprintf(locatorName, str_Format_StringString, name, *(char **)(personalData + 0xc));
            else if (random != 0)
                sprintf(locatorName, str_Format_StringInt, name, NuRand(0) % random);
            else
                sprintf(locatorName, name);
            *(u8 **)((u8 *)packet + 0xb4) = (u8 *)((s32 (*)(void *, char *))AIPathFindLocator)(sys, locatorName);
        }
        locator = *(u8 **)((u8 *)packet + 0xb4);
        if (locator != 0) {
            struct gameaiscript_vec_s *position = (struct gameaiscript_vec_s *)(locator + 0x10);
            StartBigJump(object, position, 0, factor);
            *(struct gameaiscript_pathstate_s *)(object + 0x3ac) =
                *(struct gameaiscript_pathstate_s *)(locator + 0x20);
            *(struct gameaiscript_vec_s *)(object + 0x3c4) = *position;
        }
    }
    {
        s32 result = 1;
        if ((*(u8 **)(object + 0xeec))[0x7df] == 0x24)
            result = 0;
        return result;
    }
}

/* Retail .rodata 0x801AD1E0..0x801AD1F8 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD1E0[6] = {
    0x7467745F, 0x63686172, 0x61637465, 0x723D0000, 0x736C616D, 0,
};

s32 Action_BigJump(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    f32 factor = 1.0f;
    s32 slam = 0;
    u8 *target = 0;
    u8 *object;
    char *p;
    s32 i;

    if (packet == 0 || packet->owner == 0 || (object = (u8 *)packet->owner->object) == 0)
        return 1;
    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_TgtCharacter)) != 0)
                target = (u8 *)GetNamedGameObject(sys, p + 14, 0);
            else if (NuStrICmp(params[i], str_ScriptAction_Slam) == 0)
                slam = 1;
            else if ((p = NuStrIStr(params[i], str_ScriptParam_JumpFactor)) != 0) {
                factor = AIParamToFloat(packet, p + 12);
                if (factor < 0.0f)
                    factor = 0.0f;
            }
        }
        if (target != 0) {
            StartBigJump(object, target + 0x1c4, slam, factor);
            *(struct gameaiscript_18_s *)(object + 0x3ac) = *(struct gameaiscript_18_s *)(target + 0x3ac);
            *(struct gameaiscript_vec_s *)(object + 0x3c4) = *(struct gameaiscript_vec_s *)(target + 0x3c4);
        }
    }
    {
        s32 r = 1;
        if ((*(u8 **)(object + 0xeec))[0x7df] == 0x24)
            r = 0;
        return r;
    }
}

/* Retail .rodata 0x801AD200..0x801AD230 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD200[12] = {
    0x74616B65, 0x5F64616D, 0x61676500, 0x706C6179, 0x65723100, 0x706C6179, 0x65723200, 0x726F7479,
    0, 0x78000000, 0x79000000, 0x7A000000,
};

s32 Action_SetDoomedEscapeLocator(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    char name[64];
    s32 personal = 0;
    s32 indexed = 0;
    s32 random = 0;
    s32 takeDamage = 0;
    char *base = 0;
    u8 *obj = 0;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            obj = packet->owner->object;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                    obj = (u8 *)GetNamedGameObject(sys, p + 10, 0);
                else if ((p = NuStrIStr(params[i], str_ScriptParam_Name)) != 0)
                    base = p + 5;
                else if (NuStrIStr(params[i], str_ScriptScope_Personal) != 0)
                    personal = 1;
                else if (NuStrIStr(params[i], str_ScriptScope_Indexed) != 0)
                    indexed = 1;
                else if (NuStrIStr(params[i], str_ScriptAction_TakeDamage) != 0)
                    takeDamage = 1;
                else if ((p = NuStrIStr(params[i], str_ScriptTarget_Random)) != 0)
                    random = AIParamToFloat(packet, p + 9);
            }
            if (obj != 0) {
                *(s32 *)(obj + 0xf38) = 0;
                ((struct gameaiscript_f28b_s *)(obj + 0xf28))->escapeTakeDamage = 0;
                if (base != 0) {
                    if (indexed != 0 && (s8)obj[0x284] != -1)
                        sprintf(name, str_Format_StringInt, base, (s8)obj[0x284]);
                    else if (personal != 0 && *(u8 **)(obj + 0x64) != 0)
                        sprintf(name, str_Format_StringString, base, *(char **)(*(u8 **)(obj + 0x64) + 0xc));
                    else if (random != 0)
                        sprintf(name, str_Format_StringInt, base, NuRand(0) % random);
                    else
                        sprintf(name, base);
                    if ((*(s32 *)(obj + 0xf38) = ((s32 (*)(void *, char *))AIPathFindLocator)(sys, name)) != 0)
                        ((struct gameaiscript_f28b_s *)(obj + 0xf28))->escapeTakeDamage = takeDamage;
                }
            }
        }
    }
    return 1;
}

s32 Action_SnapToPosition(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    struct gameaiscript_vec_s position = {0};
    s32 checkTerrain = 1;
    s32 rotation = 0;
    u8 *object = 0;
    s32 i;
    char *value;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            object = packet->owner->object;
        for (i = 0; i < count; i++) {
            if (NuStrIStr(params[i], str_PlayerID_Player1) != 0 ||
                NuStrIStr(params[i], str_Entity_Player) != 0)
                object = lbl_80409004;
            else if (NuStrIStr(params[i], str_PlayerID_Player2) != 0)
                object = lbl_80409008;
            else if ((value = NuStrIStr(params[i], str_ScriptParam_RotY)) != 0) {
                rotation = (s32)AIParamToFloat(packet, value + 5);
                rotation = (s32)((f32)rotation * 182.04444885253906f);
            } else if ((value = NuStrIStr(params[i], str_ScriptParam_X)) != 0)
                position.x = AIParamToFloat(packet, value + 2);
            else if ((value = NuStrIStr(params[i], str_ScriptParam_Y)) != 0)
                position.y = AIParamToFloat(packet, value + 2);
            else if ((value = NuStrIStr(params[i], str_ScriptParam_Z)) != 0)
                position.z = AIParamToFloat(packet, value + 2);
            else if (NuStrIStr(params[i], str_ScriptFlag_DontCheckTerrain) != 0)
                checkTerrain = 0;
        }
        if (object != 0) {
            *(struct gameaiscript_vec_s *)(object + 0x6c) = position;
            *(u16 *)(object + 0x1068) = *(u16 *)(object + 0x1066) = *(u16 *)(object + 0x27e) = rotation;
            *(struct gameaiscript_vec_s *)(object + 0x9c) = lbl_803E04C4
                = *(struct gameaiscript_vec_s *)(object + 0x90) = *(struct gameaiscript_vec_s *)(object + 0xa8)
                = *(struct gameaiscript_vec_s *)(object + 0x6c);
            *(struct gameaiscript_vec_s *)(object + 0x1c4) = *(struct gameaiscript_vec_s *)(object + 0x1dc)
                = *(struct gameaiscript_vec_s *)(object + 0x6c);
            *(struct gameaiscript_vec_s *)(object + 0x78) = lbl_801D5964;
            InitPlayerShadow(object);
            if (checkTerrain != 0)
                SetPlayerOnSurface(object, 0);
        }
    }
    return 1;
}

s32 Action_SnapToOrigin(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 checkTerrain = 1;
    u8 *obj = 0;
    u8 *start;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            obj = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptCategory_Character)) != 0)
                obj = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            else if (NuStrIStr(params[i], str_ScriptFlag_DontCheckTerrain) != 0)
                checkTerrain = 0;
        }
        if (obj != 0 && (*(u32 *)(obj + 0x208) & 0x400)) {
            start = *(u8 **)((u8 *)sys + 0x14) + obj[0x346] * 0xa8;
            *(struct gameaiscript_vec_s *)(*(u8 **)(obj + 0x2f0) + 0x6c) = *(struct gameaiscript_vec_s *)(start + 0x30);
            *(u16 *)(obj + 0x27e) = *(u16 *)(start + 0x3e);
            *(u16 *)(obj + 0x1066) = *(u16 *)(start + 0x3e);
            *(u16 *)(obj + 0x1068) = *(u16 *)(start + 0x3e);
            *(u32 *)(obj + 0x3b8) &= ~0x8000;
            *(struct gameaiscript_vec_s *)(obj + 0x9c) = lbl_803E04C4 = *(struct gameaiscript_vec_s *)(obj + 0x90)
                = *(struct gameaiscript_vec_s *)(obj + 0xa8) = *(struct gameaiscript_vec_s *)(*(u8 **)(obj + 0x2f0) + 0x6c);
            *(struct gameaiscript_vec_s *)(obj + 0x1c4) = *(struct gameaiscript_vec_s *)(obj + 0x1dc)
                = *(struct gameaiscript_vec_s *)(obj + 0x6c);
            *(struct gameaiscript_vec_s *)(obj + 0x78) = lbl_801D5964;
            InitPlayerShadow(obj);
            if (checkTerrain != 0)
                SetPlayerOnSurface(obj, 0);
        }
    }
    return 1;
}

#define RANDOM_MIX(a, b) (((a) * (NuRandFloat())) + ((b) * (1.0f - NuRandFloat())))

extern int SetPlayerOnSurface_(GameObject_s *obj, int how) asm("SetPlayerOnSurface");
extern void InitPlayerShadow_(GameObject_s *obj) asm("InitPlayerShadow");
extern NUVEC v000 asm("lbl_801D5964");
extern NUVEC plr_lastpos asm("lbl_803E04C4");
extern void NuVecRotateX_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateX");
extern void NuVecRotateZ(NUVEC *out, NUVEC *v, NUANG angle);
extern GameObject_s *Player[MAX_PLAYERS] asm("gPlayer1Pointer");
extern int NuRand_(int *state) asm("NuRand");
extern float NuRandFloat(void) asm("fn_8000C038");
extern worldinfo_s *WORLD asm("lbl_80409410");
extern void MoveSockPosition_(SOCKSYS *all, SOCKPOSITION *from, float distance,
    SOCKPOSITION *place) asm("MoveSockPosition");
extern void SetSockPostion(SOCKSYS *all, SOCKPOSITION *place, int index, int frame, float part);
extern GameObject_s *player2 asm("lbl_80409008");

int Action_SnapToSockPosition(aisys_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params,
    int count, int first,
    float time) {
    NUVEC pos = {0.0f, 0.0f, 0.0f};
    GameObject_s *obj = 0;
    float most = 0.0f;
    float least = 0.0f;
    int party = 0;
    int from_end = 0;
    float distance = 0.0f;
    int sock = 0;
    float dx = 0.0f;
    float dy = 0.0f;
    NUVEC spread;
    SOCKPOSITION place;
    SOCK *rail;
    char *text;
    float x;
    float y;
    int angle;
    int turn;
    int i;

    if (first) {
        if (packet && packet->object && packet->object->object) {
            obj = packet->object->object;
        }
        for (i = 0; i < count; i++) {
            if (NuStrIStr_(params[i], str_PlayerID_Player1) || NuStrIStr_(params[i], str_Entity_Player)) {
                obj = player_;
            } else if (NuStrIStr_(params[i], str_PlayerID_Player2)) {
                obj = player2;
            } else if (NuStrIStr_(params[i], "party")) {
                party = 1;
            } else if ((text = NuStrIStr_(params[i], str_ScriptParam_RotY))) {
                AIParamToFloat_(packet, text + 5);
            } else if ((text = NuStrIStr_(params[i], "distance_from_end"))) {
                distance = AIParamToFloat_(packet, text + 18);
                from_end = 1;
            } else if ((text = NuStrIStr_(params[i], "distance"))) {
                distance = AIParamToFloat_(packet, text + 9);
            } else if ((text = NuStrIStr_(params[i], "sock"))) {
                sock = AIParamToFloat_(packet, text + 5);
            } else if ((text = NuStrIStr_(params[i], "dx"))) {
                dx = AIParamToFloat_(packet, text + 3);
            } else if ((text = NuStrIStr_(params[i], "dy"))) {
                dy = AIParamToFloat_(packet, text + 3);
            }
        }

        if (from_end) {
            place.spot.rail = -1;
            if (WORLD->socks && sock >= 0 && sock < SOCK_COUNT) {
                rail = &WORLD->socks->rails[sock];
                SetSockPostion(WORLD->socks, &place, sock, rail->count - 1, 1.0f);
            }
            if (place.spot.rail == -1) {
                return 1;
            }
        } else {
            SetSockPostion(WORLD->socks, &place, sock, 0, 0.0f);
            if (place.spot.rail == -1) {
                return 1;
            }
        }
        MoveSockPosition_(WORLD->socks, &place, distance, &place);

        if (least != FLT_MAX && most != FLT_MAX) {
            dx = RANDOM_MIX(least, most);
        }
        if (least != FLT_MAX && most != FLT_MAX) {
            dy = RANDOM_MIX(least, most);
        }
        angle = place.mid_angles.y;

        turn = NuRand_(0) % NU_TURN;
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (party) {
                obj = Player[i];
            }
            if (obj && obj->api.exists) {
                x = dx;
                y = dy;
                if (i > 1) {
                    spread.x = 1.0f;
                    spread.y = 0.0f;
                    spread.z = 0.0f;
                    NuVecRotateZ(&spread, &spread, NuAngAdd_(turn, i * NU_TURN / 3));
                    x += spread.x;
                    y += spread.y;
                }
                if (x != 0.0f || y != 0.0f) {
                    pos.x = x;
                    pos.y = y;
                    pos.z = 0.0f;
                    NuVecRotateX_(&pos, &pos, place.mid_angles.x);
                    NuVecRotateY_(&pos, &pos, NuAngAdd_(angle, NU_HALF_TURN));
                } else {
                    pos.z = 0.0f;
                    pos.y = 0.0f;
                    pos.x = 0.0f;
                }
                NuVecAdd_(&pos, &pos, &place.position);
                obj->api.position = pos;
                obj->api.yaw = angle;
                obj->heading = angle;
                obj->wanted_heading = angle;
                obj->api.before = plr_lastpos = obj->api.middle = obj->api.middle_before = obj->api.position;
                obj->api.safe_position = obj->api.safe_path_position = obj->api.position;
                obj->api.velocity = v000;
                InitPlayerShadow_(obj);
                SetPlayerOnSurface_(obj, 0);
            }
            if (!party) {
                break;
            }
        }
    }
    return 1;
}

s32 Action_AttackOpponent(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    struct gameaiscript_vec_s delta;
    u8 *object;
    u8 *pk = (u8 *)packet;
    u8 *opponent;
    u8 *opponentObject;
    f32 distanceSquared;
    f32 range;
    s32 enabled;

    if (packet == 0 || packet->owner == 0 || (object = packet->owner->object) == 0)
        return 1;
    if (firstTime != 0)
        *(f32 *)(pk + 0xb8) = 0.2f;
    opponent = *(u8 **)(pk + 0x64);
    if (opponent != 0 && (opponentObject = *(u8 **)(opponent + 4)) != 0) {
        AIMoveInstruction(
            packet, opponentObject + 0x124, *(f32 *)(opponentObject + 0x9c),
            opponentObject + 0x10c, 1, *(f32 *)(pk + 0x134));
        enabled = lbl_804091F8;
        *(u32 *)(object + 0xf24) |= 0x08000000;
        if (enabled != 0 && IsCatagory((struct gameaiscript_owner_s *)object, 0) == 0 &&
            IsCatagory((struct gameaiscript_owner_s *)object, 1) == 0 && (s8)object[0x284] != -1) {
            *(f32 *)((u8 *)process + 0x40) -= lbl_80408E9C;
            if (*(f32 *)((u8 *)process + 0x40) < 0.0f) {
                *(f32 *)((u8 *)process + 0x40) = 0.5f;
                *(u32 *)(*(u8 **)(*(u8 **)(object + 0xeec) + 0x61c) + 8) |= 0x100;
            }
        } else {
            if (*(f32 *)(pk + 0xb8) > 0.0f) {
                distanceSquared = fn_8000CD08(*(u8 **)(pk + 0x64) + 0x6c, (u8 *)packet->owner + 0x6c, &delta);
                range = *(f32 *)(pk + 0xb8) + *(f32 *)(*(u8 **)(*(u8 **)(pk + 0x64) + 4) + 0x9c) +
                    *(f32 *)(object + 0x33c);
                if (!(distanceSquared < range * range))
                    goto done;
            } else {
                *(u32 *)(*(u8 **)(*(u8 **)(object + 0xeec) + 0x61c) + 0x58) |= 0x4000;
            }
            *(u32 *)(*(u8 **)(*(u8 **)(object + 0xeec) + 0x61c) + 8) |= 0x40;
        }
    }
done:
    return 0;
}

extern int MiniCutCam asm("lbl_8040AFA8");
extern void AIMoveInstruction_(AIPACKET_s *packet, NUVEC *target, float radius, AIPATHINFO_s *place, int move,
    float distance) asm("AIMoveInstruction");
extern float aitol asm("lbl_804099F0");
extern float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta) asm("fn_8000CD08");
extern float idealgoalrange asm("lbl_804099E8");
extern float engagefiretime asm("lbl_804099EC");

static inline FORCE_INLINE void shoot(GameObject_s *self, AISCRIPTPROCESS_s *process, AIPACKET_s *owner) {
    if (process->action_timer <= 0.0f) {
        process->action_timer = (owner->fire_interval * 0.5f) + (owner->fire_interval * NuRandFloat());
        self->packet->controller->pressed |= PAD_SQUARE;
        self->shoot_target = owner->opponent->object;
    }
}

static inline FORCE_INLINE int sees(worldinfo_s *world, GameObject_s *watcher, GameObject_s *target) {
    return (world->objectsys->seen.of[watcher->api.index] & (uint64)1 << target->api.index) != 0;
}

static inline FORCE_INLINE float wanted(AIPACKET_s *owner) {
    if (owner->goal_range != 0.0f) {
        if (sees(WORLD, owner->object, owner->opponent)) {
            return owner->goal_range;
        }
        return 0.1f;
    }
    return owner->goal_range;
}

int Action_EngageOpponent(aisys_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, int count,
    int first, float dt) {
    GameObject_s *self;
    NUVEC delta;
    int given = 0;
    float delay;
    float distance;
    float range;
    float reach;
    char *text;
    APIOBJECT_s *opponent;
    int near;
    int i;

    if (!packet || !packet->object || !(self = packet->object->object)) {
        return 1;
    }
    if (first) {
        packet->fire_interval = engagefiretime;
        packet->goal_range = idealgoalrange;
        delay = NuRandFloat();
        for (i = 0; i < count; i++) {
            if ((text = NuStrIStr_(params[i], "firerange"))) {
                packet->fire_range = AIParamToFloat_(packet, text + 10);
                given = 1;
            } else if ((text = NuStrIStr_(params[i], "goalrange"))) {
                packet->goal_range = AIParamToFloat_(packet, text + 10);
            } else if ((text = NuStrIStr_(params[i], "minrange="))) {
                packet->goal_range = AIParamToFloat_(packet, text + 9);
                packet->options.option1 |= ENGAGEF_MIN_RANGE;
            } else if (NuStrIStr_(params[i], "static")) {
                packet->goal_range = 0.0f;
            } else if (NuStrIStr_(params[i], "offscreen")) {
                packet->options.option1 |= ENGAGEF_OFFSCREEN;
            } else if (NuStrIStr_(params[i], "no_fire_in_minicut")) {
                packet->options.option1 |= ENGAGEF_NO_FIRE_IN_MINICUT;
            } else if (NuStrIStr_(params[i], "circle")) {
                packet->clockwise = !packet->clockwise;
                packet->options.option2 = 1;
            } else if ((text = NuStrIStr_(params[i], "fireinterval"))) {
                packet->fire_interval = AIParamToFloat_(packet, text + 13);
            } else if (NuStrIStr_(params[i], "instant")) {
                delay = 0.0f;
            }
        }
        processor->action_timer = packet->fire_interval * delay;

        if (!given) {
            if (packet->goal_range == 0.0f) {
                packet->fire_range = 9999.9f;
            } else {
                packet->fire_range = packet->goal_range + aitol;
            }
        }
    }
    if (packet->opponent && packet->opponent->packet) {
        distance = NuVecDistSqr(&packet->object->position, &packet->opponent->position, &delta);
        range = wanted(packet);
        if (range == 0.0f) {
            if (self->character_id == CHAR_CLONEWALKER) {
                if (self->head_limited) {
                    packet->look_at = &packet->opponent->position;
                }
            } else {
                packet->look_at = &packet->opponent->position;
            }
        } else {

            if (range < packet->opponent->packet->move_radius) {
                reach = range;
            } else {
                reach = packet->opponent->packet->move_radius;
            }
            if (distance < (range - aitol) * (range - aitol)) {
                AIMoveInstruction_(packet, &packet->opponent->packet->path_position, reach,
                    &packet->opponent->packet->now, AIMOVE_AWAY, range);
                packet->options.speed = AISPEED_WALK;
            } else if (distance > (range + aitol) * (range + aitol) && !(packet->options.option1 & ENGAGEF_MIN_RANGE)) {
                AIMoveInstruction_(packet, &packet->opponent->packet->path_position, reach,
                    &packet->opponent->packet->now, AIMOVE_TO_TARGET, range);
                packet->options.speed = AISPEED_RUN;
            } else if (packet->options.option2) {
                AIMoveInstruction_(packet, &packet->opponent->packet->path_position, reach,
                    &packet->opponent->packet->now, AIMOVE_CIRCLE, range);
                packet->options.speed = AISPEED_RUN;
            }
        }
        self->wants_weapon = 1;

        opponent = packet->opponent;
        if (sees(WORLD, self, opponent) && (self->api.on_screen || (packet->options.option1 & ENGAGEF_OFFSCREEN)) &&
            distance < packet->fire_range * packet->fire_range && (!opponent->dead
                || opponent->object->respawn_time > 0.0f)) {
            if (self->character_id == CHAR_CLONEWALKER) {
                if (MiniCutCam && (packet->options.option1 & ENGAGEF_NO_FIRE_IN_MINICUT)) {
                    processor->action_timer = packet->fire_interval * NuRandFloat() + 2.0f;
                } else {
                    processor->action_timer -= dt;
                }
                near = 0;
                if (self->head_limited) {
                    packet->look_at = &packet->opponent->position;
                    if (distance < 2.0f) {
                        near = 1;
                    }
                }
                if (!packet->opponent->dead && (!(self->head_limited) || near)) {
                    shoot(self, processor, packet);
                }
            } else {
                packet->look_at = &opponent->position;
                if (MiniCutCam && (packet->options.option1 & ENGAGEF_NO_FIRE_IN_MINICUT)) {
                    processor->action_timer = packet->fire_interval * NuRandFloat() + 2.0f;
                } else {
                    processor->action_timer -= dt;
                }
                if (!packet->opponent->dead) {
                    shoot(self, processor, packet);
                }
            }
        }
    }
    return 0;
}

/* Retail .rodata 0x801AD300..0x801AD338 (stripped/unmatched pool). */
static const u32 unk_801AD300[14] = {
    0x436C6F63, 0x6B776973, 0x65000000, 0x416E7469, 0x436C6F63, 0x6B776973, 0x65000000, 0x52657665,
    0x72736500, 0x52616E64, 0x6F6D0000, 0x70726564, 0x69637469, 0x76650000,
};

s32 Action_EngageObject(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    struct gameaiscript_vec_s delta;
    struct gameaiscript_special_s specials[50];
    struct gameaiscript_special_s special;
    u8 *pk = (u8 *)packet;
    u8 *object;
    s32 nearest = 0;
    char *name = 0;
    s32 i;
    s32 index;
    char *value;
    f32 bestDistance;
    f32 distance;
    s32 found;
    struct gameaiscript_vec_s *position;
    f32 interval;
    f32 random;
    struct gameaiscript_vec_s *target;

    if (packet == 0 || packet->owner == 0 || (object = packet->owner->object) == 0)
        return 1;
    if (firstTime != 0) {
        f32 range = lbl_804099E8;
        f32 initialInterval = lbl_804099EC;
        *(f32 *)(pk + 0x134) = range;
        *(f32 *)(pk + 0xbc) = initialInterval;
        for (i = 0; i < count; i++) {
            if ((value = NuStrIStr(params[i], str_ScriptParam_Name)) != 0)
                name = value + 5;
            else if ((value = NuStrIStr(params[i], str_ScriptParam_FireInterval)) != 0)
                *(f32 *)(pk + 0xbc) = AIParamToFloat(packet, value + 13);
            else if (NuStrIStr(params[i], str_ScriptTarget_Nearest) != 0)
                nearest = 1;
            else if (NuStrIStr(params[i], str_ScriptBehavior_Predictive) != 0)
                pk[0xb2] = 1;
        }
        *(f32 *)((u8 *)process + 0x40) = *(f32 *)(pk + 0xbc) * fn_8000C038();
        if (name != 0) {
            if (nearest != 0) {
                found = NuSpecialFindMulti(*(void **)((u8 *)lbl_80409410 + 0x1c0), specials, name, 50, 0);
                if (found != 0) {
                    bestDistance = 3.4028235e38f;
                    for (index = 0; index < found; index++) {
                        position = NuSpecialGetDrawPos(&specials[index]);
                        distance = fn_8000CD08((u8 *)packet->owner + 0x6c, position, &delta);
                        if (distance < bestDistance) {
                            *(struct gameaiscript_vec_s **)(pk + 0xb4) = position;
                            bestDistance = distance;
                        }
                    }
                }
            } else if (NuSpecialFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), &special, name, 1) != 0) {
                *(void **)(pk + 0xb4) = NuSpecialGetDrawPos(&special);
            }
        }
        if (*(void **)(pk + 0xb4) == 0)
            return 0;
        *(u32 *)(object + 0xf24) |= 0x1000;
        *(f32 *)(*(u8 **)(object + 0xeec) + 0x6e0) = fn_8000C038() * *(f32 *)(pk + 0xbc);
    }
    target = *(struct gameaiscript_vec_s **)(pk + 0xb4);
    if (target != 0) {
        *(struct gameaiscript_vec_s **)(pk + 0x19c) = target;
        *(f32 *)((u8 *)process + 0x40) -= time;
        *(struct gameaiscript_vec_s *)(object + 0x684) = **(struct gameaiscript_vec_s **)(pk + 0xb4);
        *(u32 *)(object + 0xf24) |= 0x2000;
        *(u32 *)(object + 0xf24) |= 0x08000000;
        if (*(f32 *)((u8 *)process + 0x40) <= 0.0f) {
            ((struct gameaiscript_f24_s *)(object + 0xf24))->predictive = pk[0xb2];
            random = fn_8000C038();
            interval = *(f32 *)(pk + 0xbc);
            *(f32 *)((u8 *)process + 0x40) = interval * 0.5f + interval * random;
            *(u32 *)(*(u8 **)(*(u8 **)(object + 0xeec) + 0x61c) + 8) |= 0x40;
        }
    }
    return 0;
}

/* Retail .rodata 0x801AD344..0x801AD394 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD344[20] = {
    0x7374696C, 0x6C5F646F, 0x5F74616B, 0x655F6869, 0x745F616E, 0x696D0000, 0x726F7461, 0x74696F6E,
    0x616C0000, 0x6C6F6F70, 0x696E6700, 0x2573252E, 0x32690000, 0x6B696C6C, 0x5F61745F, 0x656E6400,
    0x636C6561, 0x725F7370, 0x6C696E65, 0,
};

s32 Action_SetInvulnerable(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 types[10];
    s32 on = 1;
    s32 ntypes = 0;
    s32 takeHit = 0;
    u8 *target = 0;
    char *p;
    s32 t;
    s32 i;
    s32 j;
    s32 n;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Type)) != 0) {
                p += 5;
                if (lbl_80408D08 != 0 && lbl_80408D10 != 0) {
                    t = lbl_80408D08(p);
                    if (t != 0xff) {
                        t = lbl_80408D10(t);
                        if (t != 0xff && ntypes < 10)
                            types[ntypes++] = t;
                    }
                }
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0) {
                target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            } else if (NuStrICmp(params[i], str_Bool_FALSE) == 0) {
                on = 0;
            } else if (NuStrICmp(params[i], str_ScriptFlag_StillDoTakeHitAnim) == 0) {
                takeHit = 1;
            }
        }
        if (ntypes != 0) {
            target = lbl_80409430;
            for (i = 0; i < lbl_8040B058; i++, target += 0x1098) {
                if ((*(u32 *)(target + 0x20c) & 0x80080000) == 0x80080000
                    && (*(u32 *)(target + 0x208) & 0x400)) {
                    for (j = 0; j < ntypes; j++) {
                        if (*(s16 *)(target + 0x1074) == types[j]) {
                            if (on != 0) {
                                ((struct gameaiscript_f28b_s *)(target + 0xf28))->invulnerable = 1;
                                ((struct gameaiscript_f28b_s *)(target + 0xf28))->stillDoTakeHitAnim = takeHit;
                            } else {
                                ((struct gameaiscript_f28b_s *)(target + 0xf28))->invulnerable = 0;
                            }
                        }
                    }
                }
            }
        } else if (target != 0 && (*(u32 *)(target + 0x208) & 0x400)) {
            if (on != 0) {
                ((struct gameaiscript_f28b_s *)(target + 0xf28))->invulnerable = 1;
                ((struct gameaiscript_f28b_s *)(target + 0xf28))->stillDoTakeHitAnim = takeHit;
            } else {
                ((struct gameaiscript_f28b_s *)(target + 0xf28))->invulnerable = 0;
            }
        }
    }
    return 1;
}

s32 Action_DontPush_Level(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 types[10];
    s32 on = 1;
    s32 ntypes = 0;
    u8 *target = 0;
    char *p;
    s32 t;
    s32 i;
    s32 j;
    s32 n;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Type)) != 0) {
                p += 5;
                if (lbl_80408D08 != 0 && lbl_80408D10 != 0) {
                    t = lbl_80408D08(p);
                    if (t != 0xff) {
                        t = lbl_80408D10(t);
                        if (t != 0xff && ntypes < 10)
                            types[ntypes++] = t;
                    }
                }
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0) {
                target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            } else if (NuStrICmp(params[i], str_Bool_FALSE) == 0) {
                on = 0;
            }
        }
        if (ntypes != 0) {
            target = lbl_80409430;
            for (i = 0; i < lbl_8040B058; i++, target += 0x1098) {
                if ((*(u32 *)(target + 0x20c) & 0x80080000) == 0x80080000
                    && (*(u32 *)(target + 0x208) & 0x400)) {
                    for (j = 0; j < ntypes; j++) {
                        if (*(s16 *)(target + 0x1074) == types[j]) {
                            ((struct gameaiscript_20c_s *)(target + 0x20c))->dontPush = on;
                        }
                    }
                }
            }
        } else {
            ((struct gameaiscript_20c_s *)(target + 0x20c))->dontPush = on;
        }
    }
    return 1;
}

s32 Action_FollowSpline(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    struct gameaiscript_vec_s v;
    struct gameaiscript_splinepos_s tmp;
    f32 z = 0.0f;
    f32 speed;
    u8 *obj;
    u8 *pk;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (obj = packet->owner->object) != 0) {
        pk = (u8 *)packet;
        if (firstTime != 0) {
            for (i = 0; i < count; i++) {
                if (NuStrIStr(params[i], str_ScriptFlag_KillAtEnd) != 0)
                    pk[0xb2] = 1;
                if (NuStrIStr(params[i], str_ScriptFlag_ClearSpline) != 0)
                    pk[0xb3] = 1;
            }
        }
        if (lbl_804099F8 != 0 && *(s32 *)(obj + 0x69c) != 0) {
            if (*(u32 *)(obj + 0xf24) & 0x400)
                speed = *(f32 *)(*(u8 **)(obj + 0xeec) + 0x730) * *(f32 *)(obj + 0xf04);
            else if (*(f32 *)(obj + 0x45c) > 0.0f)
                speed = *(f32 *)(obj + 0x45c);
            else
                speed = *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x64) + 0x20) + 0xc);
            MoveSplinePosition((struct gameaiscript_splinepos_s *)(obj + 0x69c), speed * lbl_80408E9C);
            if (((struct gameaiscript_splinepos_s *)(obj + 0x69c))->finished != 0) {
                if (pk[0xb2] != 0)
                    KillGameObject(obj, 5);
                else {
                    v.z = z;
                    v.x = 0.0f;
                    v.y = 0.0f;
                    NuVecRotateY(&v, &v, -*(u16 *)(obj + 0x27e));
                    NuVecAdd(&v, (struct gameaiscript_vec_s *)(obj + 0x6c), &v);
                    AIMoveInstruction(packet, &v, 0.0f, 0, 1, 0.0f);
                }
                if (pk[0xb3] != 0)
                    memset(obj + 0x69c, 0, 0x1c);
            } else {
                tmp = *(struct gameaiscript_splinepos_s *)(obj + 0x69c);
                MoveSplinePosition(&tmp, lbl_804099F4 * speed);
                AIMoveInstruction(packet, &tmp.pos, 0.0f, 0, 1, 0.0f);
            }
            goto moved;
        }
    }
    return 1;
moved:
    return 0;
}

/* Retail .rodata 0x801AD398..0x801AD3C4 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD398[11] = {
    0x6D696E64, 0x78000000, 0x6D617864, 0x78000000, 0x6D696E64, 0x79000000, 0x6D617864, 0x79000000,
    0x6261636B, 0x77617264, 0x73000000,
};

s32 Action_PlaceOnSock(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    f32 distance = 0.0f;
    f32 minDX = 3.4028235e38f;
    f32 maxDX = minDX;
    f32 minDY = minDX;
    f32 maxDY = minDY;
    u8 *object;
    struct gameaiscript_sockpos_s *sock;
    struct gameaiscript_vec_s *position;
    char *value;
    s32 i;
    f32 random;
    s32 angle;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(f32 *)(object + 0xf18) = distance;
        *(f32 *)(object + 0xf1c) = distance;
        *(u32 *)(object + 0xf24) &= ~0x10000;
        for (i = 0; i < count; i++) {
            if ((value = NuStrIStr(params[i], str_ScriptParam_Distance)) != 0)
                distance = AIParamToFloat(packet, value + 9);
            else if ((value = NuStrIStr(params[i], str_ScriptParam_MinDX)) != 0)
                minDX = AIParamToFloat(packet, value + 6);
            else if ((value = NuStrIStr(params[i], str_ScriptParam_MaxDX)) != 0)
                maxDX = AIParamToFloat(packet, value + 6);
            else if ((value = NuStrIStr(params[i], str_ScriptParam_MinDY)) != 0)
                minDY = AIParamToFloat(packet, value + 6);
            else if ((value = NuStrIStr(params[i], str_ScriptParam_MaxDY)) != 0)
                maxDY = AIParamToFloat(packet, value + 6);
            else if ((value = NuStrIStr(params[i], str_ScriptParam_DX)) != 0)
                *(f32 *)(object + 0xf18) = AIParamToFloat(packet, value + 3);
            else if ((value = NuStrIStr(params[i], str_ScriptParam_DY)) != 0)
                *(f32 *)(object + 0xf1c) = AIParamToFloat(packet, value + 3);
            else if (NuStrIStr(params[i], str_ScriptDir_Backwards) != 0)
                *(u32 *)(object + 0xf24) |= 0x10000;
        }
        sock = (struct gameaiscript_sockpos_s *)(object + 0x600);
        position = (struct gameaiscript_vec_s *)(object + 0x6c);
        if (minDX != 3.4028235e38f && maxDX != 3.4028235e38f) {
            /* The two terms use separate random samples. */
            random = fn_8000C038();
            random = maxDX * random + minDX * (1.0f - fn_8000C038());
            *(f32 *)(object + 0xf18) = random;
        }
        if (minDY != 3.4028235e38f && maxDY != 3.4028235e38f) {
            random = fn_8000C038();
            random = maxDY * random + minDY * (1.0f - fn_8000C038());
            *(f32 *)(object + 0xf1c) = random;
        }
        MoveSockPosition(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), lbl_803E0198, distance, sock);
        if (*(f32 *)(object + 0xf18) != 0.0f || *(f32 *)(object + 0xf1c) != 0.0f) {
            *(f32 *)(object + 0x6c) = *(f32 *)(object + 0xf18);
            *(f32 *)(object + 0x70) = *(f32 *)(object + 0xf1c);
            *(f32 *)(object + 0x74) = 0.0f;
            NuVecRotateX(position, position, *(u16 *)(object + 0x624));
            if (*(u32 *)(object + 0xf24) & 0x10000)
                NuVecRotateY(position, position, *(u16 *)(object + 0x626));
            else
                NuVecRotateY(position, position, NuAngAdd(*(u16 *)(object + 0x626), 0x8000));
        } else {
            *(f32 *)(object + 0x6c) = *(f32 *)(object + 0x70) = *(f32 *)(object + 0x74) = 0.0f;
        }
        NuVecAdd(position, position, (struct gameaiscript_vec_s *)(object + 0x608));
        angle = *(u16 *)(object + 0x626);
        *(u16 *)(object + 0x27e) = angle;
        if (*(u32 *)(object + 0xf24) & 0x10000)
            *(u16 *)(object + 0x27e) = NuAngAdd(angle & 0xffff, 0x8000);
        *(u16 *)(object + 0x1068) = *(u16 *)(object + 0x1066) = *(u16 *)(object + 0x27e);
        *(struct gameaiscript_vec_s *)(object + 0x9c) = lbl_803E04C4
            = *(struct gameaiscript_vec_s *)(object + 0x90) = *(struct gameaiscript_vec_s *)(object + 0xa8)
            = *(struct gameaiscript_vec_s *)(object + 0x6c);
        *(struct gameaiscript_vec_s *)(object + 0x78) = lbl_801D5964;
    }
    return 1;
}

s32 Action_FollowSock(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    u8 *sock;
    struct gameaiscript_vec_s v;
    struct gameaiscript_sockpos_s info;

    if (packet == 0 || packet->owner == 0 || (object = (u8 *)packet->owner->object) == 0)
        return 1;
    sock = object + 0x600;
    if (!(*(u32 *)(object + 0xf24) & 0x4000))
        ComplexSockPosition(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), object + 0x6c, (s8)object[0x601],
            *(s16 *)(object + 0x602), sock);
    if (*(u32 *)(object + 0xf24) & 0x10000)
        MoveSockPosition(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), sock, -lbl_804099FC, &info);
    else
        MoveSockPosition(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), sock, lbl_804099FC, &info);
    if (*(f32 *)(object + 0xf18) != 0.0f || *(f32 *)(object + 0xf1c) != 0.0f) {
        v.x = *(f32 *)(object + 0xf18);
        v.y = *(f32 *)(object + 0xf1c);
        v.z = 0.0f;
        NuVecRotateX(&v, &v, *(u16 *)(object + 0x624));
        if (*(u32 *)(object + 0xf24) & 0x10000)
            NuVecRotateY(&v, &v, *(u16 *)(object + 0x626));
        else
            NuVecRotateY(&v, &v, NuAngAdd(*(u16 *)(object + 0x626), 0x8000));
    } else
        v.x = v.y = v.z = 0.0f;
    NuVecAdd(&v, &v, &info.pos);
    AIMoveInstruction(packet, &v, 0.0f, 0, 1, 0.0f);
    return 0;
}

#define InitSplinePosition ((void (*)(void *, void *, f32, s32))InitSplinePosition)
extern f32 SplineLength(void *, s32);
extern void PointAlongSpline(void *, f32, void *, u16 *, s32, s32);
extern void *AddDynamicCreature(s32, void *, u16, char *, s32, s32, s32);

struct gameaiscript_spline_f24_s {
    u32 unk0 : 17;
    u32 unk11 : 4;
    u32 hasSpeed : 1;
    u32 unk16 : 10;
};

/* Stand-in for Action_CreateCreatures, which emits the shared "default" initializer at
 * 0x801AD3D4 before its own strings; the SN linker strips the deferred body. */
inline void gameaiscript_stripped_default(char *name)
{
    char buf[64] = "default";
    NuStrCpy(name, buf);
}

extern void SpawnCreatureFromCrate(GameObject_s *obj, float height, float time);
extern GameObject_s *AddDynamicCreature_(int id, NUVEC *pos, int yaw, char *script, AIPATHINFO_s *place,
    AIGROUP_s *formation, int in_air) asm("AddDynamicCreature");
extern APICHARACTERSYS *apicharsys asm("lbl_80408DF0");
extern AIGROUP_s *CreateAIGroup(aisys_s *all, int columns, float column_gap, float row_gap, float speed);
extern int NuStrCpy_(char *out, char *in) asm("NuStrCpy");
extern AILOCATOR_s *AIPathFindLocator_(aisys_s *system, char *name) asm("AIPathFindLocator");

static inline AILOCATOR_s *LocalGetRandomLocator(AILOCATOR_s **places, int n) {
    int left[32];
    int free = 0;
    AILOCATOR_s *place = 0;
    int i;

    if (n > 32) {
        n = 32;
    }
    for (i = 0; i < n; i++) {
        if (places[i]) {
            left[free++] = i;
        }
    }
    if (free) {
        int pick = NuRandInt_() % (unsigned int)free;

        place = places[pick];
        places[pick] = 0;
    }
    return place;
}

int Action_CreateCreatures(aisys_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params,
    int num_params, int first,
    float time) {
    unsigned char kinds[10];
    int least = -1;
    int most = -1;
    int count = 0;
    int grouped = 1;
    int size = 1;
    int moved = 0;
    AILOCATOR_s *place = 0;
    int n = 0;
    int across = 2;
    AILOCATOR_s *places[32] = {0};
    char script[64] = "default";
    NUVEC at;
    float dx = 0.8f;
    float dz = 0.8f;
    NUVEC offset = {0.0f, 0.0f, 0.0f};
    AIPATHINFO_s *link = 0;
    int angle = 0;
    float height = 0.0f;
    float delay = 0.0f;
    float wait = 0.0f;
    char *text;
    unsigned char kind;
    int i;
    int batch;
    AIGROUP_s *formation;
    GameObject_s *creature;

    if (first) {
        if (packet && packet->object) {
            link = &packet->now;
            at = packet->object->position;
            angle = ((GameObject_s *)packet->object)->api.yaw;
        }
        for (i = 0; i < num_params; i++) {
            if ((text = NuStrIStr_(params[i], "mingroupsize"))) {
                least = AIParamToFloat_(packet, text + 13);
            } else if ((text = NuStrIStr_(params[i], "maxgroupsize"))) {
                most = AIParamToFloat_(packet, text + 13);
            } else if ((text = NuStrIStr_(params[i], "groupsize"))) {
                size = AIParamToFloat_(packet, text + 10);
            } else if ((text = NuStrIStr_(params[i], str_ScriptParam_Locator))) {
                if (n < 32) {
                    AILOCATOR_s *found = AIPathFindLocator_(system, text + 8);
                    if (found) {
                        places[n++] = found;
                    }
                }
            } else if ((text = NuStrIStr_(params[i], "type"))) {
                text += 5;
                if (LevelCharacterTypeIDFn && LevelCharacterGlobalIDFn) {
                    kind = LevelCharacterTypeIDFn(text);
                    if (kind != NO_CHARACTER) {
                        kind = LevelCharacterGlobalIDFn(kind);
                        if (kind != NO_CHARACTER && count < 10) {
                            kinds[count++] = kind;
                        }
                    }
                }
            } else if ((text = NuStrIStr_(params[i], "script"))) {
                NuStrCpy_(script, text + 7);
            } else if ((text = NuStrIStr_(params[i], "xspacing"))) {
                dx = AIParamToFloat_(packet, text + 9);
            } else if ((text = NuStrIStr_(params[i], "zspacing"))) {
                dz = AIParamToFloat_(packet, text + 9);
            } else if ((text = NuStrIStr_(params[i], "xoffset"))) {
                offset.x = AIParamToFloat_(packet, text + 8);
            } else if ((text = NuStrIStr_(params[i], "yoffset"))) {
                offset.y = AIParamToFloat_(packet, text + 8);
            } else if ((text = NuStrIStr_(params[i], "zoffset"))) {
                offset.z = AIParamToFloat_(packet, text + 8);
            } else if ((text = NuStrIStr_(params[i], "nacross"))) {
                across = AIParamToFloat_(packet, text + 8);
            } else if ((text = NuStrIStr_(params[i], "crate_height="))) {
                height = AIParamToFloat_(packet, text + 13);
            } else if ((text = NuStrIStr_(params[i], "crate_delay="))) {
                delay = AIParamToFloat_(packet, text + 12);
            } else if (NuStrICmp_("not_grouped", params[i]) == 0) {
                grouped = 0;
            }
        }

        if (least >= 0) {
            if (most > least) {
                size = least + NuRand_(0) % (most - least);
            } else if (most == least) {
                size = least;
            }
        }

        while (size) {
            if (n) {
                place = LocalGetRandomLocator(places, n);
                if (!place) {
                    break;
                }
                link = &place->place;
                at = place->position;
                angle = place->yaw;
                moved = 0;
            }

            if (!moved && (offset.x != 0.0f || offset.y != 0.0f || offset.z != 0.0f)) {
                NuVecRotateY_(&offset, &offset, angle);
                NuVecAdd_(&at, &at, &offset);
                moved = 1;
            }
            if (count && size > 0 && link) {
                kind = kinds[NuRand_(0) % count];
                formation = 0;
                batch = grouped ? size : 1;
                size -= batch;
                for (i = 0; i < batch; i++) {

                    if (i == 0 && batch > 1) {
                        formation = CreateAIGroup(system, across, dx, dz,
                            apicharsys->data[kind].game->run_speed);
                    }
                    creature = AddDynamicCreature_(kind, &at, angle, script, link, formation, 0);
                    if (creature) {
                        creature->ai.locator = (void *)place;
                        if (height != 0.0f) {
                            SpawnCreatureFromCrate(creature, height, wait);
                        }
                        wait += delay;
                    }
                }
            }
        }
    }
    return 1;
}

static const float unset = FLT_MAX;

extern GameCamera GameCam asm("MenuHeader");

static inline SOCK *area_(SOCK **areas, int i) {
    return &(*areas)[i];
}

int Action_CreateSockCreatures(aisys_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params,
    int num_params,
    int first, float time) {
    unsigned char kinds[10];
    int size = 1;
    int least = -1;
    int most = -1;
    int count = 0;
    char script[64] = "default";
    NUVEC at = {0.0f, 0.0f, 0.0f};
    float distance = 0.0f;
    float mindx = unset;
    float maxdx = unset;
    float mindy = unset;
    float maxdy = unset;
    float dx = 0.0f;
    float dy = 0.0f;
    int backwards = 0;
    int start = 0;
    int sock = 0;
    int from_camera = 0;
    int from_player = 0;
    int from_end = 0;
    NUVEC offset;
    SOCKPOSITION place;
    int angle;
    float x;
    float y;
    char *text;
    unsigned char kind;
    int turn;
    int i;
    GameObject_s *creature;

    if (first) {
        for (i = 0; i < num_params; i++) {
            if ((text = NuStrIStr_(params[i], "mingroupsize"))) {
                least = AIParamToFloat_(packet, text + 13);
            } else if ((text = NuStrIStr_(params[i], "maxgroupsize"))) {
                most = AIParamToFloat_(packet, text + 13);
            } else if ((text = NuStrIStr_(params[i], "groupsize"))) {
                size = AIParamToFloat_(packet, text + 10);
            } else if ((text = NuStrIStr_(params[i], "type"))) {
                text += 5;
                if (LevelCharacterTypeIDFn && LevelCharacterGlobalIDFn) {
                    kind = LevelCharacterTypeIDFn(text);
                    if (kind != NO_CHARACTER) {
                        kind = LevelCharacterGlobalIDFn(kind);
                        if (kind != NO_CHARACTER && count < 10) {
                            kinds[count++] = kind;
                        }
                    }
                }
            } else if ((text = NuStrIStr_(params[i], "script"))) {
                NuStrCpy_(script, text + 7);
            } else if ((text = NuStrIStr_(params[i], "distance_from_player"))) {
                distance = AIParamToFloat_(packet, text + 21);
                from_player = 1;
            } else if ((text = NuStrIStr_(params[i], "distance_from_camera"))) {
                distance = AIParamToFloat_(packet, text + 21);
                from_camera = 1;
            } else if ((text = NuStrIStr_(params[i], "distance_from_end"))) {
                distance = AIParamToFloat_(packet, text + 18);
                from_end = 1;
            } else if ((text = NuStrIStr_(params[i], "distance"))) {
                distance = AIParamToFloat_(packet, text + 9);
            } else if ((text = NuStrIStr_(params[i], str_ScriptParam_MinDX))) {
                mindx = AIParamToFloat_(packet, text + 6);
            } else if ((text = NuStrIStr_(params[i], str_ScriptParam_MaxDX))) {
                maxdx = AIParamToFloat_(packet, text + 6);
            } else if ((text = NuStrIStr_(params[i], str_ScriptParam_MinDY))) {
                mindy = AIParamToFloat_(packet, text + 6);
            } else if ((text = NuStrIStr_(params[i], str_ScriptParam_MaxDY))) {
                maxdy = AIParamToFloat_(packet, text + 6);
            } else if ((text = NuStrIStr_(params[i], "dx"))) {
                dx = AIParamToFloat_(packet, text + 3);
            } else if ((text = NuStrIStr_(params[i], "dy"))) {
                dy = AIParamToFloat_(packet, text + 3);
            } else if (NuStrIStr_(params[i], str_ScriptDir_Backwards)) {
                backwards = 1;
            } else if ((text = NuStrIStr_(params[i], "sock"))) {
                sock = AIParamToFloat_(packet, text + 5);
            } else if (NuStrIStr_(params[i], "start_from_player")) {
                from_player = 1;
            } else if (NuStrIStr_(params[i], "start_from_camera")) {
                from_camera = 1;
            }
        }

        if (least >= 0 && most > least) {
            size = least + NuRand_(0) % (most - least);
        }

        if (from_end) {
            place.spot.rail = -1;
            if (WORLD->socks && sock >= 0 && sock < SOCK_COUNT) {
                SetSockPostion(WORLD->socks, &place, sock,
                    area_(&WORLD->socks->rails, sock)->count - 1, 1.0f);
            }
            if (place.spot.rail == -1) {
                return 1;
            }
        } else if (from_camera) {
            if (GameCam.sock.spot.frame == -1) {
                return 1;
            }
            place = GameCam.sock;
        } else if (from_player) {
            if (player_ && player_->sock.spot.frame == -1) {
                return 1;
            }
            place = player_->sock;
        } else {
            SetSockPostion(WORLD->socks, &place, sock, 0, 0.0f);
            if (place.spot.rail == -1) {
                return 1;
            }
        }
        MoveSockPosition_(WORLD->socks, &place, distance, &place);
        if (mindx != unset && maxdx != unset) {
            dx = RANDOM_MIX(maxdx, mindx);
        }
        if (mindy != unset && maxdy != unset) {
            dy = RANDOM_MIX(maxdy, mindy);
        }
        angle = place.mid_angles.y;
        if (backwards) {
            angle = NuAngAdd_(angle, NU_HALF_TURN);
        }
        if (count && size > 0) {
            kind = kinds[NuRand_(0) % count];
            if (size > 1) {
                start = NuRand_(0) % NU_TURN;
            }

            for (i = 0; i < size; i++) {
                x = dx;
                y = dy;
                if (size > 1) {
                    offset.x = apicharsys->data[kind].radius * 4.0f;
                    offset.y = 0.0f;
                    offset.z = 0.0f;
                    NuVecRotateZ(&offset, &offset, NuAngAdd_(start, i * NU_TURN / size));
                    x += offset.x;
                    y += offset.y;
                }
                if (x != 0.0f || y != 0.0f) {
                    at.x = x;
                    at.y = y;
                    at.z = 0.0f;
                    NuVecRotateX_(&at, &at, place.mid_angles.x);
                    if (backwards) {
                        NuVecRotateY_(&at, &at, place.mid_angles.y);
                    } else {
                        NuVecRotateY_(&at, &at, NuAngAdd_(place.mid_angles.y, NU_HALF_TURN));
                    }
                } else {
                    at.x = at.y = at.z = 0.0f;
                }
                NuVecAdd_(&at, &at, &place.position);
                creature = AddDynamicCreature_(kind, &at, angle, script, 0, 0, 0);
                if (creature) {
                    creature->sock_x = x;
                    creature->sock_y = y;
                    creature->backwards = backwards;
                }
            }
        }
    }
    return 1;
}

/* Retail .rodata 0x801AD4E4..0x801AD500 (stripped/unmatched pool). */
static const u32 unk_801AD4E4[7] = { 0x73706C69, 0x6E656E61, 0x6D650000, 0x73706565, 0x646D756C, 0x7469706C,
    0x69657200 };

s32 Action_CreateSplineCreatures(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 types[10];
    char scriptName[64] = "default";
    struct gameaiscript_vec_s pos = {0.0f, 0.0f, 0.0f};
    s32 hasSpeed = 0;
    s32 groupSize = 1;
    f32 dist = 0.0f;
    f32 speedMul = 1.0f;
    s32 minGroup = -1;
    s32 maxGroup = -1;
    s32 nTypes = 0;
    s32 looping = 0;
    u16 angle = 0;
    void *spline = 0;
    char *p;
    s32 model;
    s32 i;

    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_MinGroupSize)) != 0) {
                minGroup = (s32)AIParamToFloat(packet, p + 13);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_MaxGroupSize)) != 0) {
                maxGroup = (s32)AIParamToFloat(packet, p + 13);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_GroupSize)) != 0) {
                groupSize = (s32)AIParamToFloat(packet, p + 10);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_Type)) != 0) {
                p += 5;
                if (lbl_80408D08 != 0 && lbl_80408D10 != 0) {
                    model = lbl_80408D08(p);
                    if (model != 0xff) {
                        model = ((s32 (*)(s32))lbl_80408D10)(model);
                        if (model != 0xff && nTypes < 10) {
                            types[nTypes++] = model;
                        }
                    }
                }
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_Script)) != 0) {
                NuStrCpy(scriptName, p + 7);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_Distance)) != 0) {
                dist = AIParamToFloat(packet, p + 9);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_MinDX)) != 0) {
                AIParamToFloat(packet, p + 6);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_MaxDX)) != 0) {
                AIParamToFloat(packet, p + 6);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_MinDY)) != 0) {
                AIParamToFloat(packet, p + 6);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_MaxDY)) != 0) {
                AIParamToFloat(packet, p + 6);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_DX)) != 0) {
                AIParamToFloat(packet, p + 3);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_DY)) != 0) {
                AIParamToFloat(packet, p + 3);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_SplineName)) != 0) {
                spline = (void *)NuSplineFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), p + 11);
            } else if (NuStrIStr(params[i], str_ScriptDir_Backwards) != 0) {
            } else if (NuStrIStr(params[i], str_ScriptFlag_Looping) != 0) {
                looping = 1;
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_SpeedMultiplier)) != 0) {
                hasSpeed = 1;
                speedMul = AIParamToFloat(packet, p + 16);
            }
        }
        if (minGroup >= 0 && maxGroup > minGroup) {
            groupSize = minGroup + NuRand(0) % (maxGroup - minGroup);
        }
        if (spline != 0 && nTypes != 0 && groupSize > 0) {
            f32 len;
            model = types[NuRand(0) % nTypes];
            if (groupSize > 1) {
                NuRand(0);
            }
            len = SplineLength(spline, looping);
            for (i = 0; i < groupSize; i++) {
                u8 *obj;
                PointAlongSpline(spline, dist, &pos, &angle, 0, 0);
                if (hasSpeed != 0 && speedMul < lbl_801AD500[0]) {
                    angle = NuAngAdd(angle, 0x8000);
                }
                obj = (u8 *)AddDynamicCreature(model, &pos, angle, scriptName, 0, 0, 0);
                if (obj != 0) {
                    InitSplinePosition(obj + 0x69c, spline, len * dist, 0);
                    *(struct gameaiscript_vec_s *)(obj + 0x9c) = lbl_803E04C4 =
                        *(struct gameaiscript_vec_s *)(obj + 0x90) = *(struct gameaiscript_vec_s *)(obj + 0xa8) =
                        *(struct gameaiscript_vec_s *)(obj + 0x6c) = *(struct gameaiscript_vec_s *)(obj + 0x6ac);
                    ((struct gameaiscript_spline_f24_s *)(obj + 0xf24))->hasSpeed = hasSpeed;
                    if (((struct gameaiscript_spline_f24_s *)(obj + 0xf24))->hasSpeed != 0) {
                        *(f32 *)(obj + 0xf04) = speedMul;
                        *(u32 *)(obj + 0xf24) |= 0x4000;
                    }
                }
            }
        }
    }
    return 1;
}

/* Retail .rodata 0x801AD508..0x801AD528 (Action_SetRunSpeed strings). */
static const u32 unk_801AD508[8] = {
    0x6D756C74, 0x69706C79, 0x3D000000, 0x6D61783D, 0x64656661, 0x756C7400, 0x6D61783D, 0,
};

#undef InitSplinePosition

s32 Action_SetRunSpeed(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    f32 mul = 1.0f;
    f32 max = 3.4028235e38f;
    f32 speed = 0.0f;
    s32 multiply = 0;
    u8 *object;
    char *p;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = (u8 *)packet->owner->object) != 0 && firstTime != 0) {
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], str_ScriptParam_Multiply)) != 0) {
                    multiply = 1;
                    mul = AIParamToFloat(packet, p + 9);
                } else if (NuStrICmp(params[i], str_ScriptParam_MaxDefault) == 0)
                    max = *(f32 *)(*(u8 **)(*(u8 **)(object + 0x64) + 0x20) + 0x18);
                else if ((p = NuStrIStr(params[i], str_ScriptParam_Max)) != 0)
                    max = AIParamToFloat(packet, p + 4);
                else
                    speed = AIParamToFloat(packet, params[i]);
            }
        }
        if (multiply != 0) {
            if (*(f32 *)(object + 0xf10) == 0.0f)
                *(f32 *)(object + 0xf10) = *(f32 *)(*(u8 **)(*(u8 **)(object + 0x64) + 0x20) + 0x18);
            *(f32 *)(object + 0xf10) *= mul;
            if (*(f32 *)(object + 0xf10) > max)
                *(f32 *)(object + 0xf10) = max;
        } else
            *(f32 *)(object + 0xf10) = speed;
    }
    return 1;
}

/* Retail .rodata 0x801AD534..0x801AD564 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD534[12] = {
    0x646F6E74, 0x5F736574, 0x5F6D6178, 0, 0x76616C75, 0x65000000, 0x696E6372, 0x656D656E,
    0x74000000, 0x64656372, 0x656D656E, 0x74000000,
};

s32 Action_SetMessage(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    f32 v = 0.0f;
    s32 mode = 0;
    char *name = 0;
    char *p;
    u8 *m;
    s32 i;

    if (firstTime != 0 && lbl_80408F58 != 0 && count != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Name)) != 0) {
                name = p + 5;
                AIParamToFloat(packet, p);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_Value)) != 0)
                v = AIParamToFloat(packet, p + 6);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_Increment)) != 0) {
                mode = 1;
                v = AIParamToFloat(packet, p + 10);
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_Decrement)) != 0) {
                mode = -1;
                v = AIParamToFloat(packet, p + 10);
            }
        }
        if (name != 0 && (m = CheckAIMessage(lbl_80408F58, name, 0)) != 0) {
            switch (mode) {
            case -1:
                *(f32 *)(m + 0x28) -= v;
                break;
            case 0:
                *(f32 *)(m + 0x28) = v;
                break;
            case 1:
                *(f32 *)(m + 0x28) += v;
                break;
            }
        }
    }
    return 1;
}

s32 Action_AddPart(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 special[0xc];
    struct gameaiscript_vec_s pos;
    u8 dir[0x10];
    u8 mtx[0x40];
    struct gameaiscript_part_s part;
    char *p;
    s32 i;

    if (firstTime != 0) {
        memset(special, 0, sizeof(special));
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Name)) != 0)
                NuSpecialFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), special, p + 5, 1);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_X)) != 0)
                pos.x = AIParamToFloat(packet, p + 2);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_Y)) != 0)
                pos.y = AIParamToFloat(packet, p + 2);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_Z)) != 0)
                pos.z = AIParamToFloat(packet, p + 2);
        }
        if (NuSpecialExists(special) != 0) {
            fn_80103A78(dir, &pos, lbl_80409004, lbl_80409714, lbl_80409710);
            fn_8000DC80(mtx, &pos);
            part = lbl_801BB478;
            part.mtx = mtx;
            part.dir = dir;
            part.unk14 = 0.1f;
            part.unk18 = 0.1f;
            part.unk1c = lbl_80409710;
            part.unk28 = 0;
            part.special = special;
            part.unk30 = 0x29b;
            part.collide = PartCollide;
            part.unk8c = lbl_80408E9C;
            AddPart2(&part);
            NewRumble(**(void ***)(*(u8 **)(lbl_80409004 + 0xeec) + 0x61c), 0.5f);
        }
    }
    return 1;
}

/* Retail .rodata 0x801AD570..0x801AD5C0 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD570[20] = {
    0x64783D00, 0x64793D00, 0x647A3D00, 0x783D0000, 0x793D0000, 0x7A3D0000, 0x6D756C74, 0x69706C69,
    0x65720000, 0x736E6170, 0x746F7370, 0x65656400, 0x44656661, 0x756C7400, 0x416C6C5F, 0x4E6F6E5F,
    0x50617274, 0x79000000, 0x4C6F6361, 0x746F7200,
};

s32 Action_AddPartDebris(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 special[0xc];
    struct gameaiscript_vec_s pos;
    struct gameaiscript_vec_s delta;
    s32 type = -1;
    char *p;
    u8 *obj;
    s32 i;

    memset(&delta, 0, sizeof(delta));
    if (firstTime != 0) {
        memset(special, 0, sizeof(special));
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Name)) != 0)
                type = PARTLookupType(p + 5);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_DXEq)) != 0)
                delta.x = AIParamToFloat(packet, p + 3);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_DYEq)) != 0)
                delta.y = AIParamToFloat(packet, p + 3);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_DZEq)) != 0)
                delta.z = AIParamToFloat(packet, p + 3);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_XEq)) != 0)
                pos.x = AIParamToFloat(packet, p + 2);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_YEq)) != 0)
                pos.y = AIParamToFloat(packet, p + 2);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_ZEq)) != 0)
                pos.z = AIParamToFloat(packet, p + 2);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0) {
                if ((obj = (u8 *)GetNamedGameObject(sys, p + 10, 0)) != 0)
                    pos = *(struct gameaiscript_vec_s *)(obj + 0x90);
            }
        }
        if (type != -1) {
            NuVecAdd(&pos, &pos, &delta);
            fn_80074D14(type, &pos, 1);
        }
    }
    return 1;
}

s32 Action_SetMaxMovementRange(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    f32 range = 0.0f;
    s32 all = 0;
    s32 mode = 1;
    u8 *c;
    u8 *object;
    s32 i;
    s32 n;

    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if (NuStrICmp(str_ScriptScope_Default2, params[i]) == 0)
                range = lbl_8040900C;
            else if (NuStrICmp(str_ScriptTarget_AllNonParty, params[i]) == 0)
                all = 1;
            else if (NuStrICmp(str_ScriptTarget_Locator, params[i]) == 0)
                mode = 2;
            else
                range = AIParamToFloat(process, params[i]);
        }
        if (all != 0) {
            n = lbl_8040B058;
            c = lbl_80409430;
            for (i = 0; i < n; i++, c += 0x1098) {
                if (*(s32 *)(c + 0x20c) < 0 && (*(u32 *)(c + 0x208) & 0x400)) {
                    *(f32 *)(c + 0x448) = range;
                    if (range > 0.0f)
                        ((struct gameaiscript_440_s *)(c + 0x440))->rangeMode = 1;
                    else
                        ((struct gameaiscript_440_s *)(c + 0x440))->rangeMode = 0;
                }
            }
        } else if (packet != 0 && packet->owner != 0 && (object = (u8 *)packet->owner->object) != 0) {
            *(f32 *)(object + 0x448) = range;
            if (range > 0.0f)
                ((struct gameaiscript_440_s *)(object + 0x440))->rangeMode = mode;
            else
                ((struct gameaiscript_440_s *)(object + 0x440))->rangeMode = 0;
        }
    }
    return 1;
}

s32 Action_RaceOpponent(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    struct gameaiscript_sockpos_s info;
    struct gameaiscript_vec_s out;
    struct gameaiscript_vec_s a;
    struct gameaiscript_vec_s b;
    u8 *obj;
    u8 *pk;
    u8 *opp;
    char *p;
    f32 d;
    s32 i;

    if (packet == 0 || packet->owner == 0 || (obj = packet->owner->object) == 0)
        return 1;
    pk = (u8 *)packet;
    if (firstTime != 0) {
        (*(u8 **)(obj + 0xeec))[0x7e6] = 1;
        obj[0x351] = 1;
        *(u32 *)(obj + 0xf24) |= 0x4400;
        *(f32 *)(obj + 0xf04) = 1.0f;
        *(f32 *)(pk + 0xb8) = 10.0f;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Distance)) != 0)
                *(f32 *)(pk + 0xb8) = AIParamToFloat(packet, p + 9);
        }
    }
    MoveSockPosition(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), obj + 0x600, lbl_804099FC, &info);
    if ((opp = *(u8 **)(pk + 0x64)) != 0 && *(u8 **)(opp + 4) != 0) {
        d = MidDistanceFromSockStart(*(void **)((u8 *)lbl_80409410 + 0x2dc), obj + 0x600)
            - MidDistanceFromSockStart(*(void **)((u8 *)lbl_80409410 + 0x2dc), opp + 0x600) - *(f32 *)(pk + 0xb8);
        if (d > *(f32 *)(pk + 0xb8) * 0.5f)
            *(f32 *)(obj + 0xf04) = 0.9f;
        else if (d < -(*(f32 *)(pk + 0xb8) * 0.5f))
            *(f32 *)(obj + 0xf04) = 1.1f;
        else
            *(f32 *)(obj + 0xf04) = 1.0f;
        NuVecSub(&a, opp + 0x6c, opp + 0x608);
        NuVecRotateY(&a, &a, -*(u16 *)(opp + 0x626));
        NuVecSub(&b, obj + 0x6c, obj + 0x608);
        NuVecRotateY(&b, &b, -*(u16 *)(obj + 0x626));
        out.z = 0.0f;
        out.y = 0.0f;
        out.x = b.x * 0.5f + a.x * 0.5f;
        NuVecAdd(&out, &out, &info.pos);
    } else {
        *(f32 *)(obj + 0xf04) = 1.0f;
        out = info.pos;
    }
    AIMoveInstruction(packet, &out, 0.0f, 0, 1, 0.0f);
    return 0;
}

/* Retail .rodata 0x801AD5DC..0x801AD5E8 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD5DC[3] = {
    0x746F6C65, 0x72616E63, 0x65000000,
};

s32 Action_ZamMovement(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    struct gameaiscript_sockpos_s info;
    u8 *obj;
    u8 *pk;
    char *p;
    f32 avg;
    f32 d;
    s32 i;

    if (packet == 0 || packet->owner == 0 || (obj = packet->owner->object) == 0)
        return 1;
    pk = (u8 *)packet;
    if (firstTime != 0) {
        (*(u8 **)(obj + 0xeec))[0x7e6] = 1;
        obj[0x351] = 1;
        *(f32 *)(obj + 0xf04) = 1.0f;
        *(u32 *)(obj + 0xf24) |= 0x4400;
        *(f32 *)(pk + 0xb8) = 10.0f;
        *(f32 *)(pk + 0xbc) = 1.0f;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Distance)) != 0)
                *(f32 *)(pk + 0xb8) = AIParamToFloat(packet, p + 9);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_Tolerance)) != 0)
                *(f32 *)(pk + 0xbc) = AIParamToFloat(packet, p + 10);
        }
    }
    MoveSockPosition(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), obj + 0x600, lbl_804099FC, &info);
    if (lbl_80409004 != 0) {
        if (lbl_80409008 != 0)
            avg = (MidDistanceFromSockStart(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), lbl_80409004 + 0x600)
                   + MidDistanceFromSockStart(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), lbl_80409008 + 0x600)) * 0.5f;
        else
            avg = MidDistanceFromSockStart(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), lbl_80409004 + 0x600);
        d = avg + *(f32 *)(pk + 0xb8) - MidDistanceFromSockStart(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), obj + 0x600);
        if (*(f32 *)(obj + 0xf04) < 1.0f) {
            if (d > 0.0f)
                *(f32 *)(obj + 0xf04) = 1.0f;
        } else if (*(f32 *)(obj + 0xf04) > 1.0f) {
            if (d < 0.0f)
                *(f32 *)(obj + 0xf04) = 1.0f;
        } else if (d > *(f32 *)(pk + 0xbc))
            *(f32 *)(obj + 0xf04) = 1.2f;
        else if (d < -*(f32 *)(pk + 0xbc))
            *(f32 *)(obj + 0xf04) = 0.8f;
    } else
        *(f32 *)(obj + 0xf04) = 1.0f;
    AIMoveInstruction(packet, &info.pos, 0.0f, 0, 1, 0.0f);
    return 0;
}

/* Retail .rodata 0x801AD600: "ix" emitted by a dead-stripped function (shared by Action_EnableSock). */
static inline const char *unk_801AD600_stub(void) { return "ix"; }

s32 Action_MakeExplosion(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 handle = -1;
    struct gameaiscript_vec_s v = { 3.4028235e38f, 3.4028235e38f, 3.4028235e38f };
    s32 type = 0x1f;
    u8 *obj = 0;
    char *p;
    s32 i;

    if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
        obj = packet->owner->object;
    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_XEq)) != 0)
                v.x = AIParamToFloat(packet, p + 2);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_YEq)) != 0)
                v.y = AIParamToFloat(packet, p + 2);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_ZEq)) != 0)
                v.z = AIParamToFloat(packet, p + 2);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_Type)) != 0)
                type = FindGameDebris(lbl_80408F74, p + 5);
        }
        if (v.x != 3.4028235e38f && v.y != 3.4028235e38f && v.z != 3.4028235e38f)
            AddFiniteShotDebrisEffect(&handle, *(void **)(*(u8 **)(*(u8 **)((u8 *)lbl_80409410 + 0x1b8) + 8) + type * 0x14), &v, 1);
        else if (obj != 0)
            AddFiniteShotDebrisEffect(&handle, *(void **)(*(u8 **)(*(u8 **)((u8 *)lbl_80409410 + 0x1b8) + 8) + type * 0x14), obj + 0x90, 1);
    }
    return 1;
}

/* Retail .rodata 0x801AD614..0x801AD668 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD614[21] = {
    0x61786973, 0x3D780000, 0x61786973, 0x3D790000, 0x61786973, 0x3D7A0000, 0x74696D65, 0,
    0x6D756C3D, 0, 0x74696D65, 0x3D000000, 0x73706565, 0x643D0000, 0x69640000, 0x43617461,
    0x676F7279, 0, 0x6D696E5F, 0x73706565, 0x643D0000,
};

s32 Action_CycleCharacter(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    u8 *pk = (u8 *)packet;
    char *p;
    s32 i;
    s32 j;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0
        && lbl_804091F8 != 0 && (s8)object[0x284] != -1) {
        if (firstTime != 0) {
            pk[0xb2] = 8;
            pk[0xb3] = 8;
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], str_ScriptParam_Time)) != 0) {
                    *(f32 *)(pk + 0xb8) = AIParamToFloat(packet, p + 5);
                } else if ((p = NuStrIStr(params[i], str_ScriptParam_Category)) != 0) {
                    p += 9;
                    for (j = 0; j < 8; j++) {
                        if (NuStrICmp(((char **)lbl_801D63C4)[j], p) == 0) {
                            if (pk[0xb2] < 8) {
                                pk[0xb3] = j;
                            } else {
                                pk[0xb2] = j;
                            }
                            break;
                        }
                    }
                } else if ((p = NuStrIStr(params[i], str_ScriptParam_MinSpeed)) != 0) {
                    *(f32 *)(pk + 0xbc) = AIParamToFloat(packet, p + 10);
                }
            }
        }
        if (((u8 *)*(void **)(object + 0xeec))[0x7df] == 0xc)
            return 0;
        if (pk[0xb2] <= 7) {
            if (*(f32 *)(pk + 0xbc) == 0.0f
                || *(f32 *)(*(u8 **)(*(u8 **)((u8 *)packet->owner + 0x64) + 0x20) + 0x18) >= *(f32 *)(pk + 0xbc)) {
                if (IsCatagory(object, pk[0xb2]) != 0)
                    return 1;
                if (pk[0xb3] <= 7 && IsCatagory(object, pk[0xb3]) != 0)
                    return 1;
            }
            *(f32 *)((u8 *)process + 0x40) += lbl_80408E9C;
            if (*(f32 *)((u8 *)process + 0x40) > *(f32 *)(pk + 0xb8)) {
                *(f32 *)((u8 *)process + 0x40) = 0.0f;
                *(u32 *)(*(u8 **)(*(u8 **)(object + 0xeec) + 0x61c) + 8) |= 0x100;
            }
            return 0;
        }
        if (*(f32 *)(pk + 0xbc) != 0.0f) {
            if (*(f32 *)(*(u8 **)(*(u8 **)((u8 *)packet->owner + 0x64) + 0x20) + 0x18) >= *(f32 *)(pk + 0xbc))
                return 1;
            *(f32 *)((u8 *)process + 0x40) += lbl_80408E9C;
            if (*(f32 *)((u8 *)process + 0x40) > *(f32 *)(pk + 0xb8)) {
                *(f32 *)((u8 *)process + 0x40) = 0.0f;
                *(u32 *)(*(u8 **)(*(u8 **)(object + 0xeec) + 0x61c) + 8) |= 0x100;
            }
        }
    }
    return 1;
}

/* Retail .rodata 0x801AD66C..0x801AD818 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD66C[107] = {
    0x4A554D50, 0, 0x44424C4A, 0x554D5000, 0x52324432, 0x474C4944, 0x45000000, 0x5A495055,
    0x50000000, 0x55534548, 0x41544348, 0, 0x4A41524A, 0x41524A55, 0x4D500000, 0x484F5645,
    0x52545542, 0x45000000, 0x464F5247, 0x4F4F4449, 0x45530000, 0x464F5242, 0x41444449, 0x45530000,
    0x4F425354, 0x41434C45, 0, 0x4A554D50, 0x5F4E4F57, 0, 0x444F4E54, 0x5F4A554D,
    0x505F4E4F, 0x57000000, 0x424C4F43, 0x4B000000, 0x4249474A, 0x554D5000, 0x6E67635F, 0x6F626A2F,
    0x2E2E2F67, 0x616D6561, 0x69736372, 0x6970742E, 0x63000000, 0x41637469, 0x6F6E5F43, 0x6E78436F,
    0x6E74726F, 0x6C6C6572, 0x3A206F6E, 0x6C79206C, 0x6576656C, 0x20736372, 0x69707420, 0x63616E20,
    0x63616C6C, 0x20746869, 0x73000000, 0x6F6E5F66, 0x72616D65, 0x73000000, 0x66726F6D, 0x3D000000,
    0x746F3D00, 0x6F626A3D, 0, 0x63757473, 0x63656E65, 0x3D000000, 0x70617468, 0x6E616D65,
    0x3D000000, 0x43686563, 0x6B566973, 0x69626C65, 0, 0x626F7468, 0x77617973, 0,
    0x6F6E5F66, 0x6C616700, 0x6F66665F, 0x666C6167, 0, 0x4F425354, 0x41434C45, 0x5F4F5045,
    0x4E000000, 0x4F425354, 0x41434C45, 0x5F434C4F, 0x53454400, 0x746F0000, 0x6C617374, 0x6672616D,
    0x65000000, 0x636F6E74, 0x726F6C6C, 0x65723D00, 0x6F626A5F, 0x6F6E3D00, 0x6F626A5F, 0x6F66663D,
    0, 0x70617468, 0,
};

s32 ParseAIPathCnxFlag(char *name)
{
    if (NuStrICmp(name, str_JumpType_JUMP) == 0)
        return 1;
    if (NuStrICmp(name, str_JumpType_DBLJUMP) == 0)
        return 2;
    if (NuStrICmp(name, str_JumpType_R2D2GLIDE) == 0)
        return 4;
    if (NuStrICmp(name, str_JumpType_ZIPUP) == 0)
        return 8;
    if (NuStrICmp(name, str_JumpType_USEHATCH) == 0)
        return 0x10;
    if (NuStrICmp(name, str_JumpType_JARJARJUMP) == 0)
        return 0x20;
    if (NuStrICmp(name, str_JumpType_HOVERTUBE) == 0)
        return 0x40;
    if (NuStrICmp(name, str_JumpType_FORGOODIES) == 0)
        return 0x80;
    if (NuStrICmp(name, str_JumpType_FORBADDIES) == 0)
        return 0x100;
    if (NuStrICmp(name, str_JumpType_OBSTACLE) == 0)
        return 0x20000000;
    if (NuStrICmp(name, str_JumpType_JUMP_NOW) == 0)
        return 0x400;
    if (NuStrICmp(name, str_JumpType_DONT_JUMP_NOW) == 0)
        return 0x800;
    if (NuStrICmp(name, str_JumpType_BLOCK) == 0)
        return 0x80000000;
    if (NuStrICmp(name, str_JumpType_BIGJUMP) == 0)
        return 0x1000;
    return 0;
}

s32 Action_CnxController(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    char buf[64];
    s32 checkVisible = 0;
    char *from = 0;
    char *to = 0;
    char *obj = 0;
    char *cutscene = 0;
    u32 onFlags = 0;
    u32 offFlags = 0;
    s32 bothWays = 0;
    s32 onOpen = 0;
    s32 offOpen = 0;
    void *path = 0;
    char *p;
    u8 *ctrl;
    s32 i;

    if (packet != 0) {
        NuErrorProlog(str_SourceFile_GameAIScript, 0x1D21)(str_Assert_ActionCnxController_LevelScriptOnly);
    }
    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if (NuStrIStr(params[i], lbl_801AD758) != 0)
                continue;
            if ((p = NuStrIStr(params[i], lbl_801AD764)) != 0) {
                from = p + 5;
            } else if ((p = NuStrIStr(params[i], lbl_801AD76C)) != 0) {
                to = p + 3;
            } else if ((p = NuStrIStr(params[i], lbl_801AD770)) != 0) {
                obj = p + 4;
            } else if ((p = NuStrIStr(params[i], lbl_801AD778)) != 0) {
                cutscene = p + 9;
            } else if ((p = NuStrIStr(params[i], lbl_801AD784)) != 0) {
                path = AISysFindPath(sys, p + 9);
            } else if (NuStrIStr(params[i], lbl_801AD790) != 0) {
                checkVisible = 1;
            } else if (NuStrIStr(params[i], lbl_801AD7A0) != 0) {
                bothWays = 1;
            } else if ((p = NuStrIStr(params[i], lbl_801AD7AC)) != 0 || (p = NuStrIStr(params[i], lbl_801AD7B4)) != 0) {
                s32 isOn;
                u32 *flagsPtr;
                if (NuStrIStr(params[i], lbl_801AD7AC) != 0) {
                    isOn = 1;
                    flagsPtr = &onFlags;
                    p += 8;
                } else {
                    isOn = 0;
                    flagsPtr = &offFlags;
                    p += 9;
                }
                if (NuStrIStr(params[i], lbl_801AD7C0) != 0) {
                    if (isOn != 0)
                        onOpen = 1;
                    else
                        offOpen = 1;
                } else if (NuStrIStr(params[i], lbl_801AD7D0) != 0) {
                    if (isOn != 0)
                        onOpen = 0;
                    else
                        offOpen = 0;
                } else {
                    *flagsPtr |= ParseAIPathCnxFlag(p);
                }
            }
        }
        ctrl = (u8 *)AIPathCnxControllerCreate(*(void **)((u8 *)lbl_80409410 + 0x570),
            *(void **)((u8 *)lbl_80409410 + 0x2e8), path, from, to, obj, cutscene);
        if (ctrl != 0) {
            ((struct gameaiscript_cnxctrl_flags_s *)(ctrl + 0xa4))->bothWays = bothWays;
            *(u32 *)(ctrl + 0x1c) = onFlags;
            *(u32 *)(ctrl + 0x20) = offFlags;
            ((struct gameaiscript_cnxctrl_flags_s *)(ctrl + 0xa4))->checkVisible = checkVisible;
            ((struct gameaiscript_cnxctrl_flags_s *)(ctrl + 0xa4))->onOpen = onOpen;
            ((struct gameaiscript_cnxctrl_flags_s *)(ctrl + 0xa4))->offOpen = offOpen;
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], lbl_801AD758)) != 0) {
                    NuStrCpy(buf, p + 10);
                    if ((p = NuStrIStr(buf, lbl_801AD7E0)) != 0) {
                        s32 startFrame;
                        s32 endFrame;
                        *p = 0;
                        p += 2;
                        if (NuStrICmp(buf, lbl_801AD7E4) == 0)
                            startFrame = -1;
                        else
                            startFrame = (s32)AIParamToFloat(packet, buf);
                        if (NuStrICmp(p, lbl_801AD7E4) == 0)
                            endFrame = -1;
                        else
                            endFrame = (s32)AIParamToFloat(packet, p);
                        if (endFrame >= startFrame || endFrame == -1)
                            fn_8012CBA8(ctrl, startFrame, endFrame);
                    }
                }
            }
        }
    }
    return 1;
}

s32 Action_ObjectController(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    struct gameaiscript_special_s specials[16];
    char buf[64];
    char *name = 0;
    s32 checkVisible = 0;
    s32 nSpecials = 0;
    u16 onMask = 0;
    u16 offMask = 0;
    char *p;
    u8 *ctrl;
    s32 i;

    if (packet != 0) {
        NuErrorProlog(str_SourceFile_GameAIScript, 0x1D8A)(str_Assert_ActionCnxController_LevelScriptOnly);
    }
    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if (NuStrIStr(params[i], lbl_801AD758) != 0)
                continue;
            if ((p = NuStrIStr(params[i], lbl_801AD7F0)) != 0) {
                name = p + 11;
            } else if (NuStrIStr(params[i], lbl_801AD790) != 0) {
                checkVisible = 1;
            } else if ((p = NuStrIStr(params[i], lbl_801AD7FC)) != 0) {
                if (nSpecials < 16 && NuSpecialFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), &specials[nSpecials], p + 7, 1) != 0) {
                    onMask |= (1 << nSpecials);
                    offMask &= ~(1 << nSpecials);
                    nSpecials++;
                }
            } else if ((p = NuStrIStr(params[i], lbl_801AD804)) != 0) {
                if (nSpecials < 16 && NuSpecialFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), &specials[nSpecials], p + 8, 1) != 0) {
                    offMask |= (1 << nSpecials);
                    onMask &= ~(1 << nSpecials);
                    nSpecials++;
                }
            }
        }
        ctrl = (u8 *)ObjectControllerCreate(*(void **)((u8 *)lbl_80409410 + 0x574), name);
        if (ctrl != 0) {
            for (i = 0; i < nSpecials; i++) {
                ((struct gameaiscript_special_s *)(ctrl + 0x18))[i] = specials[i];
            }
            *(s32 *)(ctrl + 0x14) = nSpecials;
            *(u16 *)(ctrl + 0xd8) = onMask;
            *(u16 *)(ctrl + 0xda) = offMask;
            ((struct gameaiscript_objctrl_flags_s *)(ctrl + 0x15c))->checkVisible = checkVisible;
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], lbl_801AD758)) != 0) {
                    NuStrCpy(buf, p + 10);
                    if ((p = NuStrIStr(buf, lbl_801AD7E0)) != 0) {
                        s32 startFrame;
                        s32 endFrame;
                        *p = 0;
                        p += 2;
                        startFrame = (s32)AIParamToFloat(packet, buf);
                        endFrame = (s32)AIParamToFloat(packet, p);
                        if (endFrame >= startFrame)
                            ObjectControllerSetOnRange(ctrl, startFrame, endFrame);
                    }
                }
            }
        }
    }
    return 1;
}

s32 Action_GoToLevelPath(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *pk = (u8 *)packet;
    u8 *node;
    s32 path;
    struct { f32 x, y, z, w, u, v; } tmp;

    if (packet == 0 || packet->owner == 0)
        return 1;
    if (firstTime != 0) {
        if (sys != 0 && (path = *(s32 *)(pk + 0x10c)) != 0 && *(s32 *)(pk + 0x110) != 0) {
            if (path == *(s32 *)(*(u8 **)((u8 *)sys + 0xc) + 8))
                return 1;
            AISysCharacterSetPath(pk, *(s32 *)(*(u8 **)((u8 *)sys + 0xc) + 8));
            AISysGetCharacterPathPos(*(s32 *)((u8 *)lbl_80409410 + 0x2e8), packet->owner, pk, 0xff, 1);
            return 1;
        }
    } else if ((node = *(u8 **)(pk + 0xb4)) != 0) {
        if (fn_8000CDFC((u8 *)packet->owner + 0x6c, node + 4, &tmp) < *(f32 *)(node + 0x14)) {
            memset(pk + 0x10c, 0, 0x18);
            AISysCharacterSetPath(pk, *(s32 *)(*(u8 **)((u8 *)sys + 0xc) + 8));
            if (node[0x2b] & 1)
                AISysCharacterSetPathCnx(pk, (u8 *)packet->owner + 0x6c,
                    (void *)(*(s32 *)(*(u8 **)(pk + 0x10c) + 0x7c) + *(u16 *)(node + 0x2c) * 0x28), 0);
            return 1;
        }
        AIMoveInstruction(pk, node + 4, 0.0f, pk + 0xcc, 1, *(f32 *)(pk + 0x134));
    }
    return 0;
}

s32 Action_GoToOriginalPath(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    struct gameaiscript_vec_s diff;
    u8 *pk = (u8 *)packet;
    u8 *object = 0;
    u8 *origPath;
    struct gameaiscript_gtop_node_s *node;
    struct gameaiscript_gtop_node_s *startNode = 0;
    s32 i;

    if (packet == 0 || packet->owner == 0 || (object = packet->owner->object) == 0)
        return 1;
    if (sys != 0 && *(void **)((u8 *)sys + 0xc) != 0 && (*(u32 *)(object + 0x208) & 0x400) != 0) {
        origPath = *(u8 **)(*(u8 **)((u8 *)sys + 0x14) + pk[0xa6] * 0xa8 + 0x40);
        if (firstTime != 0) {
            if (*(u8 **)(pk + 0x10c) == origPath)
                return 1;
            for (i = 0; i < count; i++) {
                if (lbl_80408D2C != 0)
                    lbl_80408D2C(params[i], pk + 0xb0);
            }
            *(void **)(pk + 0x130) = 0;
            if (*(void **)(pk + 0x10c) != 0
                && *(void **)(pk + 0x10c) == *(void **)(*(u8 **)((u8 *)sys + 0xc) + 8)
                && *(void **)(pk + 0x110) != 0
                && (origPath[0x11] & 2) != 0) {
                for (i = 0; i < origPath[0x10]; i++) {
                    node = &((struct gameaiscript_gtop_node_s *)(*(void **)(origPath + 0x78)))[i];
                    if (node->flags & 1) {
                        struct gameaiscript_gtop_cnx_s *cnxs;
                        struct gameaiscript_gtop_cnx_s *cnx;
                        *(void **)(pk + 0xb4) = node;
                        AISysCharacterSetPath(pk, *(s32 *)(pk + 0x10c));
                        cnx = &((struct gameaiscript_gtop_cnx_s *)(*(void **)(*(u8 **)(*(u8 **)((u8 *)sys + 0xc) + 8) + 0x7c)))[node->cnxIdx];
                        pk[0xd4] = 0;
                        *(u32 *)(pk + 0xd8) |= 0x8000;
                        *(void **)(pk + 0xd0) = cnx;
                        startNode = &((struct gameaiscript_gtop_node_s *)(*(void **)(*(u8 **)(pk + 0xcc) + 0x78)))[cnx->node0];
                        diff.x = node->pos.x - startNode->pos.x;
                        diff.z = node->pos.z - startNode->pos.z;
                        NuVecRotateY(&diff, &diff, -cnx->rot);
                        *(f32 *)(pk + 0xdc) = diff.z / (*(struct gameaiscript_gtop_cnx_s **)(pk + 0xd0))->len;
                        *(f32 *)(pk + 0xe0) = diff.x;
                        AIMoveInstruction(pk, &node->pos, 0.0f, pk + 0xcc, 1, *(f32 *)(pk + 0x134));
                        return 0;
                    }
                }
                return 1;
            }
        } else {
            node = *(struct gameaiscript_gtop_node_s **)(pk + 0xb4);
            if (node != 0) {
                if (fn_8000CDFC((u8 *)packet->owner + 0x6c, &node->pos, &diff) < node->radiusSq) {
                    memset(pk + 0x10c, 0, 0x18);
                    AISysCharacterSetPath(pk, (s32)origPath);
                    AISysCharacterSetPathCnx(pk, (u8 *)packet->owner + 0x6c, *(void **)(pk + 0x188), 0);
                    return 1;
                }
                AIMoveInstruction(pk, &node->pos, 0.0f, pk + 0xcc, 1, *(f32 *)(pk + 0x134));
            }
        }
    }
    return 0;
}

/* Retail .rodata 0x801AD820..0x801AD860 (stripped pools / extern-referenced strings). */
static const u32 unk_801AD820[16] = {
    0x73746179, 0x6F70656E, 0, 0x70686173, 0x65000000, 0x54525545, 0, 0x6B656570,
    0x5F6F7574, 0x3D000000, 0x7461675F, 0x746F3D00, 0x68697474, 0x65723D00, 0x64616D61, 0x67653D00,
};

s32 Action_UseForce(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    void *candidates[16];
    s32 n = 0;
    u8 *object;
    u8 *pk = (u8 *)packet;
    u8 *force;
    char *name;
    char *p;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0) {
        if (firstTime != 0) {
            *(void **)(pk + 0xb4) = 0;
            for (i = 0; i < count; i++) {
                name = 0;
                if (NuStrICmp(params[i], str_Entity_Throwable) == 0) {
                    pk[0xb2] = 1;
                } else if (NuStrICmp(params[i], str_Entity_InRange) == 0) {
                    pk[0xb3] = 1;
                } else {
                    p = NuStrIStr(params[i], str_ScriptParam_Name);
                    if (p != 0) {
                        name = p;
                        name += 5;
                    } else {
                        name = params[i];
                    }
                }
                if (name != 0 && n < 16) {
                    candidates[n] = (void *)FindForceObject(lbl_80409410, name, 0);
                    if (candidates[n] != 0)
                        n++;
                }
            }
            if (n != 0) {
                i = NuRandInt() % (u32)n;
                *(void **)(pk + 0xb4) = candidates[i];
            } else {
                *(void **)(pk + 0xb4) = fn_801272FC(lbl_80409410, packet->owner, pk[0xb2], pk[0xb3] == 0);
            }
        }
        force = *(u8 **)(pk + 0xb4);
        if (force != 0 && NuSpecialExists(force + 4) != 0) {
            if (IsCatagory(object, 0) == 0 && IsCatagory(object, 1) == 0) {
                if (lbl_804091F8 != 0) {
                    *(f32 *)((u8 *)process + 0x40) -= lbl_80408E9C;
                    if (*(f32 *)((u8 *)process + 0x40) < 0.0f) {
                        *(f32 *)((u8 *)process + 0x40) = 0.5f;
                        *(u32 *)(*(u8 **)(*(u8 **)(object + 0xeec) + 0x61c) + 8) |= 0x100;
                    }
                }
                return 0;
            }
            if (NuSpecialExists(force + 4) != 0) {
                *(void **)(pk + 0x19c) = (u8 *)NuSpecialGetDrawMtx(force + 4) + 0x30;
                *(u32 *)(*(u8 **)(*(u8 **)(object + 0xeec) + 0x61c) + 0x58) |= 0x2000;
                *(void **)(*(u8 **)(object + 0xeec) + 0x620) = force;
                if (pk[0xb2] != 0) {
                    if (*(void **)(pk + 0x54) == 0) {
                        *(u32 *)(*(u8 **)(*(u8 **)(object + 0xeec) + 0x61c) + 0x58) &= ~0x2000;
                        *(void **)(*(u8 **)(object + 0xeec) + 0x620) = 0;
                    }
                    return 1;
                }
            }
            return 0;
        }
    }
    return 1;
}

s32 Action_Snipe(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    u8 *pk = (u8 *)packet;
    u8 *creature;
    s32 i;

    if (packet == 0 || packet->owner == 0 || (object = packet->owner->object) == 0
        || (*(u32 *)(object + 0x208) & 0x400) == 0) {
        return 1;
    }

    creature = *(u8 **)((u8 *)sys + 0x14) + object[0x346] * 0xa8;
    if (firstTime != 0) {
        *(f32 *)((u8 *)process + 0x40) = lbl_804099EC * fn_8000C038();
        *(f32 *)(pk + 0xc0) = 0.0f;
        *(f32 *)(pk + 0xc4) = 0.0f;
        *(f32 *)(pk + 0xc8) = 1.0f;
        NuVecRotateY(pk + 0xc0, pk + 0xc0, *(s32 *)(creature + 0x3c));
        NuVecAdd(pk + 0xc0, pk + 0xc0, creature + 0x30);
    }

    *(u32 *)(object + 0xf24) |= 0x8000000;
    *(f32 *)((u8 *)process + 0x40) -= time;
    if (*(f32 *)((u8 *)process + 0x40) <= 0.0f) {
        f32 t = lbl_804099EC;
        *(void **)(pk + 0xb4) = 0;
        *(f32 *)((u8 *)process + 0x40) = t;
        for (i = 0; i < 8; i++) {
            u8 *player = (u8 *)gPlayer1Pointer[i];
            if (player != 0) {
                u8 *area = *(u8 **)(pk + 0xf8);
                if (area == 0 || (*(u64 *)(area + 0x30) & ((u64 (*)())__ashldi3)(0, 1, player[0x291])) != 0) {
                    struct gameaiscript_vec_s diff;
                    f32 d = fn_8000CDFC(player + 0x6c, (u8 *)packet->owner + 0x6c, &diff);
                    if (d > lbl_80409A00 * lbl_80409A00 && d < lbl_80409A04 * lbl_80409A04) {
                        if (abs(NuAngSub(fn_8000ABDC(diff.x, diff.z), *(s32 *)(creature + 0x3c))) <= 0x2aa9) {
                            *(void **)(pk + 0xb4) = gPlayer1Pointer[i];
                            break;
                        }
                    }
                }
            }
        }
        if (*(void **)(pk + 0xb4) != 0) {
            *(void **)(object + 0xef0) = *(void **)(pk + 0xb4);
            *(u32 *)(*(u8 **)(*(u8 **)(object + 0xeec) + 0x61c) + 8) |= 0x40;
        }
    }
    if (*(u8 **)(pk + 0xb4) != 0) {
        *(void **)(pk + 0x19c) = *(u8 **)(pk + 0xb4) + 0x6c;
    } else {
        *(void **)(pk + 0x19c) = pk + 0xc0;
    }
    return 0;
}

/* Retail .rodata 0x801AD870..0x801AD8AC (stripped pools / extern-referenced strings). */
static const u32 unk_801AD870[15] = {
    0x66726F6D, 0, 0x706C6179, 0x636F756E, 0x743D0000, 0x72657064, 0x656C6179, 0x3D000000,
    0x73746172, 0x7464656C, 0x61793D00, 0x63686172, 0x61637465, 0x725F706F, 0x733D0000,
};

s32 Action_SetPathCnxFlag(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 idx;
    s32 both = 0;
    u32 flags = 0;
    s32 on = 1;
    u32 clear = 0;
    char *from = 0;
    char *to = 0;
    struct gameaiscript_cnx_s *cnx;
    char *p;
    s32 type;
    s32 i;

    if (sys != 0 && *(u8 **)((u8 *)sys + 0xc) != 0 && **(u8 **)((u8 *)sys + 0xc) != 0 && firstTime != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], lbl_801AD870)) != 0)
                from = p + 5;
            else if ((p = NuStrIStr(params[i], lbl_801AD7E0)) != 0)
                to = p + 3;
            else if ((type = ParseAIPathCnxFlag(params[i])) != 0) {
                flags |= type;
                if (type == 0x400)
                    clear |= 0x800;
                else if (type == 0x800)
                    clear |= 0x400;
                else if (type == 0x20000000)
                    both = 1;
            } else if (NuStrICmp(params[i], lbl_801AD7A0) == 0)
                both = 1;
            else if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                on = 0;
        }
        if (from != 0 && to != 0
            && (cnx = AIPAthFindPathCnx(sys, *(void **)(*(u8 **)((u8 *)sys + 0xc) + 8), from, to, &idx)) != 0) {
            if (on != 0) {
                cnx->flags[idx] |= flags;
                cnx->flags[idx] &= ~clear;
            } else
                cnx->flags[idx] &= ~flags;
            if (both != 0) {
                if (on != 0) {
                    cnx->flags[idx == 0] |= flags;
                    cnx->flags[idx == 0] &= ~clear;
                } else
                    cnx->flags[idx == 0] &= ~flags;
            }
        }
    }
    return 1;
}

s32 Action_PlaySfx(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    f32 repDelay = 0.0f;
    struct gameaiscript_vec_s v = { 3.4028235e38f, 3.4028235e38f, 3.4028235e38f };
    s8 playCount = 1;
    f32 startDelay = repDelay;
    char *name = 0;
    void *pos = 0;
    char *p;
    s32 i;

    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_NameEq)) != 0)
                name = p + 5;
            else if ((p = NuStrIStr(params[i], lbl_801AD878)) != 0)
                playCount = AIParamToFloat(packet, p + 10);
            else if ((p = NuStrIStr(params[i], lbl_801AD884)) != 0)
                repDelay = AIParamToFloat(packet, p + 9);
            else if ((p = NuStrIStr(params[i], lbl_801AD890)) != 0)
                startDelay = AIParamToFloat(packet, p + 11);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_XEq)) != 0)
                v.x = AIParamToFloat(packet, p + 2);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_YEq)) != 0)
                v.y = AIParamToFloat(packet, p + 2);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_ZEq)) != 0)
                v.z = AIParamToFloat(packet, p + 2);
            else if ((p = NuStrIStr(params[i], lbl_801AD89C)) != 0)
                pos = (u8 *)GetNamedGameObject(sys, p + 14, 0) + 0x90;
        }
        if (pos == 0 && v.x != 3.4028235e38f && v.y != 3.4028235e38f && v.z != 3.4028235e38f)
            pos = &v;
        if (name != 0)
            PlayRepeatSfx(name, startDelay, playCount, repDelay, pos);
    }
    return 1;
}

/* Retail .rodata 0x801AD8B4..0x801AD9DC (stripped pools / extern-referenced strings). */
static const u32 unk_801AD8B4[74] = {
    0x52657365, 0x74000000, 0x7573655F, 0x63757272, 0x656E745F, 0x63616D70, 0x6F730000, 0x73746172,
    0x745F7469, 0x6D653D00, 0x656E645F, 0x74696D65, 0x3D696E66, 0x696E6974, 0x65000000, 0x656E645F,
    0x74696D65, 0x3D000000, 0x626C656E, 0x645F696E, 0x5F74696D, 0x653D0000, 0x626C656E, 0x645F6F75,
    0x745F7469, 0x6D653D00, 0x7467745F, 0x6C6F6361, 0x746F723D, 0, 0x7467745F, 0x6F626A3D,
    0, 0x63616D5F, 0x6C6F6361, 0x746F723D, 0, 0x72616E67, 0x653D0000, 0x726F7479,
    0x3D000000, 0x726F7478, 0x3D000000, 0x466F6C6C, 0x6F775467, 0x74000000, 0x63616D70, 0x6F735F78,
    0x3D000000, 0x63616D70, 0x6F735F79, 0x3D000000, 0x63616D70, 0x6F735F7A, 0x3D000000, 0x74677470,
    0x6F735F78, 0x3D000000, 0x74677470, 0x6F735F79, 0x3D000000, 0x74677470, 0x6F735F7A, 0x3D000000,
    0x6E6F5F62, 0x6F726465, 0x72730000, 0x66726565, 0x706C6179, 0x5F6E6F74, 0x5F706172, 0x74790000,
    0x6D797365, 0x6C660000,
};

#define AIPathFindLocator ((void *(*)(void *, char *))AIPathFindLocator)
extern void *NuSpecialGetDrawPos(void *);
extern void GameCameraMakeMiniCut2(void *, void *, f32, f32, f32, f32, s32, s32);

s32 Action_CameraCut(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    f32 start = 0.0f;
    f32 end = 3.4028234663852886e+38f;
    struct gameaiscript_vec_s camPos = {3.4028234663852886e+38f, 3.4028234663852886e+38f, 3.4028234663852886e+38f};
    struct gameaiscript_vec_s tgtPos = {3.4028234663852886e+38f, 3.4028234663852886e+38f, 3.4028234663852886e+38f};
    struct gameaiscript_special_s special;
    f32 blendOut = 0.0f;
    f32 range = 1.0f;
    s32 gotCam = 0;
    s32 followTarget = 0;
    s32 useCurCam = 0;
    s32 freeplayFlag = 0;
    f32 blendIn = 0.0f;
    s32 borders = 1;
    struct gameaiscript_vec_s *tgt = 0;
    char *tgtLocator = 0;
    char *tgtChar = 0;
    char *tgtObj = 0;
    char *camLocator = 0;
    s32 rotY = 0;
    s32 rotX = 0;
    char *p;
    s32 i;

    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if (NuStrICmp(lbl_801AD8B4, params[i]) == 0) {
                GameCameraMakeMiniCut2(0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0);
                return 1;
            } else if (NuStrICmp(lbl_801AD8BC, params[i]) == 0) {
                useCurCam = 1;
            } else if ((p = NuStrIStr(params[i], lbl_801AD8D0)) != 0) {
                start = AIParamToFloat(packet, p + 11);
            } else if (NuStrICmp(lbl_801AD8DC, params[i]) == 0) {
                end = 3.4028234663852886e+38f;
            } else if ((p = NuStrIStr(params[i], lbl_801AD8F0)) != 0) {
                end = AIParamToFloat(packet, p + 9);
            } else if ((p = NuStrIStr(params[i], lbl_801AD8FC)) != 0) {
                blendIn = AIParamToFloat(packet, p + 14);
            } else if ((p = NuStrIStr(params[i], lbl_801AD90C)) != 0) {
                blendOut = AIParamToFloat(packet, p + 15);
            } else if ((p = NuStrIStr(params[i], lbl_801AD91C)) != 0) {
                tgtLocator = p + 12;
            } else if ((p = NuStrIStr(params[i], str_ScriptParam_TgtCharacter)) != 0) {
                tgtChar = p + 14;
            } else if ((p = NuStrIStr(params[i], lbl_801AD92C)) != 0) {
                tgtObj = p + 8;
            } else if ((p = NuStrIStr(params[i], lbl_801AD938)) != 0) {
                camLocator = p + 12;
            } else if ((p = NuStrIStr(params[i], lbl_801AD948)) != 0) {
                range = AIParamToFloat(packet, p + 6);
            } else if ((p = NuStrIStr(params[i], lbl_801AD950)) != 0) {
                rotY = (s32)AIParamToFloat(packet, p + 5);
                rotY = (s32)((f32)rotY * (65536.0f / 360.0f));
            } else if ((p = NuStrIStr(params[i], lbl_801AD958)) != 0) {
                rotX = -(s32)AIParamToFloat(packet, p + 5);
                rotX = (s32)((f32)rotX * (65536.0f / 360.0f));
            } else if (NuStrICmp(params[i], lbl_801AD960) == 0) {
                followTarget = 1;
            } else if ((p = NuStrIStr(params[i], lbl_801AD96C)) != 0) {
                camPos.x = AIParamToFloat(packet, p + 9);
            } else if ((p = NuStrIStr(params[i], lbl_801AD978)) != 0) {
                camPos.y = AIParamToFloat(packet, p + 9);
            } else if ((p = NuStrIStr(params[i], lbl_801AD984)) != 0) {
                camPos.z = AIParamToFloat(packet, p + 9);
            } else if ((p = NuStrIStr(params[i], lbl_801AD990)) != 0) {
                tgtPos.x = AIParamToFloat(packet, p + 9);
            } else if ((p = NuStrIStr(params[i], lbl_801AD99C)) != 0) {
                tgtPos.y = AIParamToFloat(packet, p + 9);
            } else if ((p = NuStrIStr(params[i], lbl_801AD9A8)) != 0) {
                tgtPos.z = AIParamToFloat(packet, p + 9);
            } else if (NuStrICmp(lbl_801AD9B4, params[i]) == 0) {
                borders = 0;
            } else if (NuStrICmp(lbl_801AD9C0, params[i]) == 0) {
                if (lbl_804091F8 != 0) {
                    freeplayFlag = 1;
                }
            }
        }
        if (tgtLocator != 0) {
            u8 *loc = (u8 *)AIPathFindLocator(sys, tgtLocator);
            if (loc != 0) {
                tgt = (struct gameaiscript_vec_s *)(loc + 0x10);
            }
        } else if (tgtChar != 0) {
            u8 *obj;
            if (packet != 0 && packet->owner != 0 && NuStrICmp(tgtChar, lbl_801AD9D4) == 0) {
                obj = packet->owner->object;
            } else {
                obj = (u8 *)GetNamedGameObject(sys, tgtChar, freeplayFlag);
            }
            if (obj != 0) {
                tgt = (struct gameaiscript_vec_s *)(obj + 0x90);
            }
        } else if (tgtObj != 0) {
            if (NuSpecialFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), &special, tgtObj, 1) != 0) {
                tgt = (struct gameaiscript_vec_s *)NuSpecialGetDrawPos(&special);
            }
        } else if (tgtPos.x != 3.4028234663852886e+38f && tgtPos.y != 3.4028234663852886e+38f && tgtPos.z != 3.4028234663852886e+38f) {
            tgt = &tgtPos;
        }
        if (tgt != 0) {
            if (camPos.x != 3.4028234663852886e+38f && camPos.y != 3.4028234663852886e+38f && camPos.z != 3.4028234663852886e+38f) {
                gotCam = 1;
            } else if (camLocator != 0) {
                u8 *loc = (u8 *)AIPathFindLocator(sys, camLocator);
                if (loc != 0) {
                    camPos = *(struct gameaiscript_vec_s *)(loc + 0x10);
                    gotCam = 1;
                }
            } else if (useCurCam != 0) {
                u8 *mtx = (u8 *)NuCameraGetViewMtx();
                if (mtx != 0) {
                    camPos = *(struct gameaiscript_vec_s *)(mtx + 0x30);
                    gotCam = 1;
                }
            }
            if (gotCam == 0) {
                camPos.x = 0.0f;
                camPos.y = 0.0f;
                camPos.z = range;
                NuVecRotateX(&camPos, &camPos, rotX);
                NuVecRotateY(&camPos, &camPos, rotY);
                NuVecAdd(&camPos, &camPos, tgt);
            }
            GameCameraMakeMiniCut2(&camPos, tgt, start, end, blendIn, blendOut, followTarget, borders);
        }
    }
    return 1;
}

/* Retail .rodata 0x801AD9F4..0x801AE8BC (stripped pools / extern-referenced strings). */
static const u32 unk_801AD9F4[946] = {
    0x72616469, 0x75733D00, 0x74617267, 0x65743D00, 0x6C6F6F6B, 0x5F61745F, 0x63616D65, 0x72610000,
    0x44726F70, 0x4261636B, 0x496E5469, 0x6D657200, 0x4D61756C, 0x53686F75, 0x6C645275, 0x6E417761,
    0x79000000, 0x496E4D69, 0x6E694375, 0x74000000, 0x52657370, 0x61776E4C, 0x6F636174, 0x6F724973,
    0, 0x4269674A, 0x756D7043, 0x6F6D706C, 0x65746500, 0x43686561, 0x7450726F, 0x67726573,
    0x73000000, 0x426F6C74, 0x73446F6E, 0x74476574, 0x4465666C, 0x65637465, 0x64426163, 0x6B000000,
    0x53747563, 0x6B446F6E, 0x744A756D, 0x704E6F77, 0, 0x41494F76, 0x65727269, 0x6465436F,
    0x6E74726F, 0x6C000000, 0x546F4E6F, 0x64650000, 0x46726F6D, 0x4E6F6465, 0, 0x5573696E,
    0x67466F72, 0x63654672, 0x65657A65, 0, 0x43616D65, 0x72615952, 0x6F740000, 0x46726565,
    0x706C6179, 0, 0x48696E74, 0x436F6D70, 0x6C657465, 0, 0x48696E74, 0x41766169,
    0x6C61626C, 0x65000000, 0x43757272, 0x656E7448, 0x696E7449, 0x64000000, 0x49735370, 0x6C696E65,
    0x53657400, 0x46696E69, 0x73686564, 0x53706C69, 0x6E650000, 0x46757274, 0x68657374, 0x506C6179,
    0x65724469, 0x7374616E, 0x6365416C, 0x6F6E6753, 0x6F636B00, 0x506C6179, 0x65724469, 0x7374616E,
    0x6365416C, 0x6F6E6753, 0x6F636B00, 0x536F636B, 0x58446973, 0x74616E63, 0x65546F50, 0x6C617965,
    0x72000000, 0x536F636B, 0x44697374, 0x616E6365, 0x546F4F70, 0x706F6E65, 0x6E740000, 0x536F636B,
    0x44697374, 0x616E6365, 0x546F506C, 0x61796572, 0, 0x52616365, 0x4C617000, 0x52696769,
    0x64416E69, 0x6D467261, 0x6D650000, 0x43757453, 0x63656E65, 0x506C6179, 0x696E6700, 0x43757453,
    0x63656E65, 0x46696E69, 0x73686564, 0, 0x43757453, 0x63656E65, 0x53746172, 0x74656400,
    0x4D657373, 0x61676500, 0x4265656E, 0x546F4C65, 0x76656C00, 0x4E756D46, 0x6F726365, 0x4F626A65,
    0x63747300, 0x4E756D42, 0x61646469, 0x65730000, 0x416E676C, 0x6546726F, 0x6D506C61, 0x79657232,
    0x546F4D65, 0, 0x416E676C, 0x6546726F, 0x6D506C61, 0x79657254, 0x6F4D6500, 0x506C6179,
    0x65723241, 0x63746976, 0x65000000, 0x436F6E74, 0x65787400, 0x49735365, 0x74416C69, 0x76650000,
    0x45697468, 0x6572506C, 0x61796572, 0x4F6E446F, 0x6F725472, 0x69676765, 0x72000000, 0x506C6179,
    0x65724F6E, 0x446F6F72, 0x54726967, 0x67657200, 0x43686563, 0x6B417265, 0x61466C61, 0x67000000,
    0x43686563, 0x6B4C6576, 0x656C466C, 0x61670000, 0x43686563, 0x6B466C61, 0x67000000, 0x45697468,
    0x6572506C, 0x61796572, 0x49730000, 0x506C6179, 0x65724361, 0x7465676F, 0x72794973, 0,
    0x43617465, 0x676F7279, 0x49730000, 0x49416D41, 0x50617274, 0x79436861, 0x72616374, 0x65720000,
    0x53696465, 0, 0x43616E46, 0x69676874, 0x4C696B65, 0x414A6564, 0x69000000, 0x49416D41,
    0, 0x49416D00, 0x466F7263, 0x65436F6D, 0x706C6574, 0x65000000, 0x54757272, 0x6574416C,
    0x69766500, 0x5573696E, 0x67466F72, 0x63654C69, 0x6768746E, 0x696E6700, 0x5573696E, 0x67466F72,
    0x63650000, 0x466F7263, 0x65426569, 0x6E675573, 0x65640000, 0x45697468, 0x6572506C, 0x61796572,
    0x5573696E, 0x67466F72, 0x63650000, 0x506C6179, 0x65724465, 0x666C6563, 0x74696E67, 0x50617274,
    0, 0x506C6179, 0x65725573, 0x696E6746, 0x6F726365, 0, 0x54756265, 0x41637469,
    0x76650000, 0x47616467, 0x65744163, 0x74697665, 0, 0x416E696D, 0x6174696F, 0x6E46696E,
    0x69736865, 0x64000000, 0x4F627374, 0x61636C65, 0x43686169, 0x6E506861, 0x73650000, 0x4F627374,
    0x61636C65, 0x46696E69, 0x73686564, 0, 0x446F6F72, 0x4F70656E, 0, 0x446F6F72,
    0x4F70656E, 0x65644279, 0x506C6179, 0x65720000, 0x446F6F72, 0x4F70656E, 0x65640000, 0x446F6F72,
    0x4C6F636B, 0x65640000, 0x53747563, 0x6B54696D, 0x65000000, 0x48697450, 0x6F696E74, 0x73000000,
    0x486F7665, 0x72506861, 0x73650000, 0x4265656E, 0x48697400, 0x426C6F63, 0x6B696E67, 0,
    0x4C6F6361, 0x746F724F, 0x6E536372, 0x65656E00, 0x42656869, 0x6E644361, 0x6D657261, 0,
    0x53706177, 0x6E436F75, 0x6E740000, 0x436F6C6C, 0x65637465, 0x64436F75, 0x6E740000, 0x4C6F6361,
    0x74656443, 0x6F6C6C65, 0x63746162, 0x6C650000, 0x506C6179, 0x65724F6E, 0x47726F75, 0x6E640000,
    0x4265656E, 0x416C6572, 0x74656400, 0x4F6E4772, 0x6F756E64, 0, 0x45697468, 0x6572506C,
    0x61796572, 0x4F6E4F62, 0x6A656374, 0, 0x506C6179, 0x65724F6E, 0x4F626A65, 0x63740000,
    0x4F6E5361, 0x6D654F62, 0x6A656374, 0x4173506C, 0x61796572, 0, 0x4F6E4F62, 0x6A656374,
    0, 0x49734F6E, 0x53637265, 0x656E0000, 0x4973416C, 0x69766500, 0x476C796E, 0x54657374,
    0, 0x476F7442, 0x6C617374, 0x65720000, 0x41637469, 0x76650000, 0x50726576, 0x696F7573,
    0x52657375, 0x6C740000, 0x426F756C, 0x64657253, 0x65637469, 0x6F6E0000, 0x4D757368, 0x726F6F6D,
    0x436F6C6C, 0x61707365, 0, 0x43726561, 0x7465506F, 0x64000000, 0x5365744C, 0x61705469,
    0x6D650000, 0x52656D6F, 0x76655468, 0x726F776E, 0x466F7263, 0x654F626A, 0x65637473, 0,
    0x53657446, 0x6F726D61, 0x74696F6E, 0x436F6D6D, 0x616E6465, 0x72000000, 0x466F6C6C, 0x6F77506C,
    0x61796572, 0, 0x46616365, 0x43686172, 0x61637465, 0x72000000, 0x46616365, 0x43616D65,
    0x72610000, 0x53657446, 0x6F726365, 0x4C696768, 0x746E696E, 0x67546172, 0x67657400, 0x53657446,
    0x6F726365, 0x4261636B, 0, 0x446F6E74, 0x52617963, 0x6173744C, 0x4F530000, 0x53657443,
    0x6972636C, 0x65446972, 0x65637469, 0x6F6E0000, 0x43616D65, 0x72614375, 0x74000000, 0x506C6179,
    0x53667800, 0x4F626A65, 0x6374436F, 0x6E74726F, 0x6C6C6572, 0, 0x436E7843, 0x6F6E7472,
    0x6F6C6C65, 0x72000000, 0x4379636C, 0x65436861, 0x72616374, 0x65720000, 0x43616E63, 0x656C4869,
    0x6E740000, 0x53657448, 0x696E7443, 0x6F6D706C, 0x65746500, 0x53657448, 0x696E7400, 0x53657450,
    0x61746843, 0x6E78466C, 0x61670000, 0x52657370, 0x61776E61, 0x626C6500, 0x496D6D75, 0x6E65546F,
    0x4B696C6C, 0x54657272, 0x61696E00, 0x5365744C, 0x6576656C, 0x50617468, 0, 0x506C6179,
    0x43757453, 0x63656E65, 0, 0x52657365, 0x7447616D, 0x6543616D, 0x65726100, 0x43616D65,
    0x72615368, 0x616B6500, 0x4A756464, 0x65724761, 0x6D654361, 0x6D657261, 0, 0x4D616B65,
    0x4578706C, 0x6F73696F, 0x6E000000, 0x456E6162, 0x6C65536F, 0x636B0000, 0x53657456, 0x69736962,
    0x696C6974, 0x79000000, 0x5A616D4D, 0x6F76656D, 0x656E7400, 0x52616365, 0x4F70706F, 0x6E656E74,
    0, 0x53656275, 0x6C626100, 0x43616E6E, 0x6F744265, 0x5365656E, 0, 0x49676E6F,
    0x72655368, 0x6F766553, 0x79737465, 0x6D000000, 0x4170706C, 0x79477261, 0x76697479, 0,
    0x53657447, 0x72617669, 0x74794865, 0x69676874, 0, 0x53657444, 0x65666175, 0x6C744D6F,
    0x76656D65, 0x6E745261, 0x6E676500, 0x5365744D, 0x61784D6F, 0x76656D65, 0x6E745261, 0x6E676500,
    0x55736543, 0x75727265, 0x6E745370, 0x65656400, 0x53657448, 0x6F766572, 0x50686173, 0x65000000,
    0x41637469, 0x76617465, 0x54757272, 0x65740000, 0x41646450, 0x61727444, 0x65627269, 0x73000000,
    0x41646450, 0x61727400, 0x5365744D, 0x65737361, 0x67650000, 0x53657448, 0x6974506F, 0x696E7473,
    0, 0x53657457, 0x616C6B53, 0x70656564, 0, 0x53657452, 0x756E5370, 0x65656400,
    0x53657453, 0x70656564, 0, 0x43726561, 0x74655370, 0x6C696E65, 0x43726561, 0x74757265,
    0x73000000, 0x43726561, 0x7465536F, 0x636B4372, 0x65617475, 0x72657300, 0x43726561, 0x74654372,
    0x65617475, 0x72657300, 0x466F726D, 0x6174696F, 0x6E4D6F76, 0x65000000, 0x42726561, 0x6B466F72,
    0x6D617469, 0x6F6E0000, 0x5365745A, 0x65726F41, 0x6363656C, 0x65726174, 0x696F6E00, 0x466F6C6C,
    0x6F77536F, 0x636B0000, 0x506C6163, 0x654F6E53, 0x6F636B00, 0x53657443, 0x6F6E7472, 0x6F6C5379,
    0x7374656D, 0, 0x466F6C6C, 0x6F775370, 0x6C696E65, 0, 0x53657452, 0x616E646F,
    0x6D53706C, 0x696E6500, 0x5365744E, 0x65617265, 0x73745370, 0x6C696E65, 0, 0x52657365,
    0x74446F6F, 0x72547269, 0x67676572, 0, 0x476F546F, 0x446F6F72, 0x54726967, 0x67657200,
    0x41646454, 0x6F536574, 0, 0x50726573, 0x734A756D, 0x70427574, 0x746F6E00, 0x446F6E74,
    0x50757368, 0, 0x53657449, 0x6E76756C, 0x6E657261, 0x626C6500, 0x55736557, 0x6561706F,
    0x6E000000, 0x50726573, 0x73416374, 0x696F6E42, 0x7574746F, 0x6E000000, 0x50726573, 0x73546167,
    0x42757474, 0x6F6E0000, 0x50726573, 0x73537065, 0x6369616C, 0x42757474, 0x6F6E0000, 0x506C6163,
    0x65416865, 0x61644F66, 0x506C6179, 0x65720000, 0x53657450, 0x6C617954, 0x79706500, 0x53657441,
    0x72656146, 0x6C616700, 0x5365744C, 0x6576656C, 0x466C6167, 0, 0x53657446, 0x6C616700,
    0x53657452, 0x65737061, 0x776E4C6F, 0x6361746F, 0x72000000, 0x466F7263, 0x65467265, 0x657A6500,
    0x446F6E74, 0x53657453, 0x746F7070, 0x6564466C, 0x61670000, 0x43616E74, 0x44696500, 0x53657444,
    0x6F6E744D, 0x6F766500, 0x53657449, 0x676E6F72, 0x65416E74, 0x696E6F64, 0x65730000, 0x5365744C,
    0x61737453, 0x61666550, 0x61746850, 0x6F730000, 0x53657441, 0x494F7665, 0x72726964, 0x65436F6E,
    0x74726F6C, 0, 0x53657453, 0x63726970, 0x74537461, 0x74650000, 0x4B696C6C, 0,
    0x456E6761, 0x67654F62, 0x6A656374, 0, 0x456E6761, 0x67654F70, 0x706F6E65, 0x6E740000,
    0x536E6970, 0x65000000, 0x4465666C, 0x65637450, 0x6C617965, 0x72735061, 0x72740000, 0x55736546,
    0x6F726365, 0, 0x55706461, 0x7465536F, 0x636B506F, 0x73000000, 0x5365744A, 0x756D7069,
    0x6E670000, 0x53657442, 0x6F737300, 0x53657453, 0x686F6F74, 0x4F70706F, 0x6E656E74, 0x73000000,
    0x53657444, 0x6566656E, 0x73697665, 0, 0x41747461, 0x636B4F70, 0x706F6E65, 0x6E740000,
    0x53657453, 0x69646500, 0x43616E48, 0x6974466F, 0x7263654F, 0x626A6563, 0x74730000, 0x54616743,
    0x68617261, 0x63746572, 0, 0x54616B65, 0x44616D61, 0x67650000, 0x43616E41, 0x74746163,
    0x6B000000, 0x43616E6E, 0x6F744472, 0x6F70496E, 0, 0x53657454, 0x61676761, 0x626C6500,
    0x43616E53, 0x686F6F74, 0x4F627374, 0x72756374, 0x696F6E73, 0, 0x41747461, 0x636B4275,
    0x74746F6E, 0x4D617368, 0, 0x53657442, 0x6F6C7473, 0x446F6E74, 0x47657444, 0x65666C65,
    0x63746564, 0x4261636B, 0, 0x50726566, 0x65727350, 0x6C617965, 0x72730000, 0x52657365,
    0x74436F6E, 0x74657874, 0, 0x536E6170, 0x57656170, 0x6F6E4F75, 0x74000000, 0x4B656570,
    0x57656170, 0x6F6E4F75, 0x74000000, 0x43616E43, 0x6F6C6C65, 0x6374436F, 0x696E7300, 0x43616E53,
    0x686F6F74, 0x4F666653, 0x63726565, 0x6E000000, 0x43616E4F, 0x70656E44, 0x6F6F7273, 0,
    0x456E644C, 0x6F6F7069, 0x6E67416E, 0x696D6174, 0x696F6E00, 0x5365744F, 0x62737461, 0x636C6543,
    0x6861696E, 0x50686173, 0x65000000, 0x41637469, 0x76617465, 0x47616467, 0x65740000, 0x53657444,
    0x6F6F7246, 0x696E6973, 0x68656400, 0x446F6F72, 0x53657453, 0x7461794F, 0x70656E00, 0x4F70656E,
    0x446F6F72, 0, 0x436C6F73, 0x65446F6F, 0x72000000, 0x556E4C6F, 0x636B446F, 0x6F720000,
    0x4C6F636B, 0x446F6F72, 0, 0x416E696D, 0x54696D65, 0x52616E64, 0x6F6D0000, 0x53657441,
    0x6E696D61, 0x74696F6E, 0, 0x536E6170, 0x546F536F, 0x636B506F, 0x73697469, 0x6F6E0000,
    0x536E6170, 0x546F506F, 0x73697469, 0x6F6E0000, 0x53657444, 0x6F6F6D65, 0x64457363, 0x6170654C,
    0x6F636174, 0x6F720000, 0x4269674A, 0x756D7000, 0x4269674A, 0x756D7054, 0x6F4C6F63, 0x61746F72,
    0, 0x536E6170, 0x546F4F72, 0x6967696E, 0, 0x43616C6C, 0x44657874, 0x65720000,
    0x53657454, 0x61626C65, 0x4C6F6361, 0x746F7200, 0x53657443, 0x6F756E74, 0x65724C6F, 0x6361746F,
    0x72000000, 0x5365744C, 0x6F636174, 0x6F720000, 0x536E6170, 0x546F4C6F, 0x6361746F, 0x72000000,
    0x44756D70, 0x436F6C6C, 0x65637461, 0x626C6573, 0, 0x476F546F, 0x436F6C6C, 0x65637461,
    0x626C6500, 0x476F546F, 0x4F726967, 0x696E616C, 0x50617468, 0, 0x53657450, 0x61746800,
    0x476F546F, 0x4C657665, 0x6C506174, 0x68000000, 0x44654163, 0x74697661, 0x74650000, 0x41637469,
    0x76617465, 0,
};

#undef AIPathFindLocator

void GameAIScriptAddLevelSfx(void *level, void *scripts)
{
    u8 *script;
    u8 *state;
    u8 *action;
    char *p;
    s32 i;

    if (scripts == 0)
        return;
    for (script = fn_800076C4(scripts); script != 0; script = fn_800076CC(scripts, script)) {
        for (state = fn_800076C4(script + 0x10); state != 0; state = fn_800076CC(script + 0x10, state)) {
            for (action = fn_800076C4(state + 0x10); action != 0; action = fn_800076CC(state + 0x10, action)) {
                if (*(u8 **)(action + 0x10) != 0 && *(void **)(*(u8 **)(action + 0x10) + 4) == (void *)Action_PlaySfx) {
                    for (i = 0; i < *(s32 *)(action + 0xc); i++) {
                        if ((p = NuStrIStr((*(char ***)(action + 8))[i], str_ScriptParam_NameEq)) != 0)
                            fn_800E3928(level, 0, p + 5, -1);
                    }
                }
            }
        }
    }
}

f32 Condition_Active(void *sys, void *process, void *arg2) {
    if ((arg2 != NULL) && ((s32) (*(u8 *)((s8 *)(arg2) + (0x16C))) == 2)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_GotBlaster(void *sys, void *process, void *arg2) {
    void *temp_r5;
    void *temp_r5_2;

    if (arg2 != NULL) {
        temp_r5 = (*(void **)((s8 *)(arg2) + (0x50)));
        if (temp_r5 != NULL) {
            temp_r5_2 = (*(void **)((s8 *)(temp_r5) + (0x64)));
            if ((temp_r5_2 != NULL) && ((*(s32 *)((s8 *)(temp_r5_2) + (4))) & 0x80)) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

f32 Condition_GlynTest(void)
{
    return lbl_804099E0;
}

s32 Condition_GlynTestInit(void)
{
    return 0;
}

void Condition_DoorLockedInit(void) {
    FindObstacle(lbl_80409410);
}

f32 Condition_DoorLocked(void *sys, void *process, void *packet, char *param, void *arg4) {
    if ((arg4 != NULL) && ((*(s32 *)((s8 *)(arg4) + (0x18))) & 8)) {
        return 1.0f;
    }
    return 0.0f;
}

void Condition_DoorOpenedInit(void) {
    FindObstacle(lbl_80409410);
}

f32 Condition_DoorOpened(void *sys, void *process, void *packet, char *param, void *arg4) {
    if ((arg4 != NULL) && ((*(s32 *)((s8 *)(arg4) + (0x18))) & 0x1000)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_DoorOpenedByPlayer(void *sys, void *process, void *packet, char *param, void *arg4) {
    if ((arg4 != NULL) && ((*(s32 *)((s8 *)(arg4) + (0x18))) & 0x1000) && ((s32) (*(s32 *)((s8 *)(arg4) + (0xA0))) == (s32) lbl_80409004)) {
        return 1.0f;
    }
    return 0.0f;
}

void Condition_DoorOpenInit(void) {
    FindObstacle(lbl_80409410);
}

f32 Condition_DoorOpen(void *sys, void *process, void *packet, char *param, void *arg4) {
    if ((arg4 != NULL) && ((*(s32 *)((s8 *)(arg4) + (0x18))) & 0x80)) {
        return 1.0f;
    }
    return 0.0f;
}

void Condition_ObstacleFinishedInit(void) {
    FindObstacle(lbl_80409410);
}

f32 Condition_ObstacleFinished(void *sys, void *process, void *packet, char *param, u8 *obstacle)
{
    if (obstacle != 0) {
        if (obstacle[0x22] == 2) {
            if (obstacle[0x23] != 0)
                return 1.0f;
        } else if (obstacle[0x1f] != 0 || (*(u32 *)(obstacle + 0x18) & 0x1000)) {
            return 1.0f;
        }
    }
    return 0.0f;
}

void Condition_ObstacleChainPhaseInit(void) {
    FindObstacle(lbl_80409410);
}

f32 Condition_ObstacleChainPhase(void *sys, void *process, void *packet, char *name, void *obstacle)
{
    s32 chain;

    if (obstacle != 0 && (chain = *(s8 *)((u8 *)obstacle + 0x71)) != -1)
        return (f32)ObstacleChainPhase(lbl_80409410, chain) + 1.0f;
    return -1.0f;
}

void Condition_GadgetActiveInit(void) {
    FindObstacle(lbl_80409410);
}

f32 Condition_GadgetActive(void *sys, void *process, void *packet, char *param, void *arg4) {
    if ((arg4 != NULL) && ((s32) (*(u8 *)((s8 *)(arg4) + (0x22))) == 2) && ((s32) (*(u8 *)((s8 *)(arg4) + (0x23))) != 0)) {
        return 1.0f;
    }
    return 0.0f;
}

void Condition_TubeActiveInit(void) {
    FindTube(lbl_80409410);
}

f32 Condition_TubeActive(void *sys, void *process, void *packet, char *param, void *arg4) {
    if ((arg4 != NULL) && ((s32) (*(u8 *)((s8 *)(arg4) + (0x2C))) != 0)) {
        return 1.0f;
    }
    return 0.0f;
}

s32 Condition_UsingForceInit(void *process, char *param)
{
    return FindForceObject(lbl_80409410, param, 0);
}

f32 Condition_UsingForce(void *sys, void *process, struct gameaiscript_packet_s *packet, char *param, u8 *target)
{
    u8 *object;
    u8 *f;
    u8 **list;
    s32 using;
    s32 i;
    s32 *n;

    if (packet != 0 && packet->owner != 0) {
        object = (u8 *)packet->owner->object;
        if (object == 0)
            goto no;
        f = *(u8 **)(*(u8 **)(object + 0xeec) + 0x620);
        if (f == 0 || !(*(u16 *)(f + 0x20) & 0x1000))
            goto no;
        if (target == 0)
            goto yes;
        if ((list = *(u8 ***)(target + 0x6c)) != 0) {
            n = (s32 *)((u8 *)list + 0x200);
            for (i = 0; i < *n; i++) {
                if (f == *list++)
                    goto yes;
            }
            goto no;
        }
        if (f != target)
            goto no;
    yes:
        using = 1;
        goto done;
    no:
        using = 0;
    done:
        if (using != 0)
            return 1.0f;
    }
    return 0.0f;
}

f32 Condition_UsingForceLightning(void *sys, void *process, void *arg2) {
    void **temp_r5;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if ((temp_r5 != NULL) && ((s32) (*(u8 *)((s8 *)((*(void **)((s8 *)(*temp_r5) + (0xEEC)))) + (0x7DF))) == 0x27)) {
            return 1.0f;
        }
    }
    return 0.0f;
}

u8 *Condition_TurretAliveInit(void *process, char *param)
{
    return FindTurret(*(void **)((u8 *)lbl_80409410 + 0x578), param);
}

f32 Condition_TurretAlive(void *sys, void *process, void *packet, char *param, void *arg4) {
    if ((arg4 != NULL) && !((*(u16 *)((s8 *)(arg4) + (0x6E))) & 0x80)) {
        return 1.0f;
    }
    return 0.0f;
}

s32 fn_80135C04(void *process, char *param)
{
    s32 result = 0;
    if (param != 0 && process != 0) {
        result = GetNamedGameObject(process, param, 0);
    }
    return result;
}

f32 Condition_IAm_Level(void *sys, void *process, void *arg2, s8 *arg3, s32 arg4) {
    s8 *temp_r3_2;
    void **temp_r5;
    void *temp_r3;
    void *temp_r5_2;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if ((temp_r5 != NULL) && ((temp_r5_2 = *temp_r5, ((temp_r5_2 == arg4) != 0)) || ((temp_r3 = (*(void **)((s8 *)(temp_r5_2) + (0x64))), ((temp_r3 == NULL) == 0)) && (temp_r3_2 = (*(s8 **)((s8 *)(temp_r3) + (0xC))), ((temp_r3_2 == NULL) == 0)) && (NuStrICmp(temp_r3_2, arg3) == 0)))) {
            return 1.0f;
        }
    }
    return 0.0f;
}

s32 Condition_CategoryIsInit(void *process, char *param)
{
    s32 i;

    if (param != 0 && process != 0) {
        for (i = 0; i < 8; i++) {
            if (NuStrICmp(lbl_801D63C4[i], param) == 0)
                return i;
        }
    }
    return -1;
}

f32 Condition_CategoryIs(void *sys, void *process, struct gameaiscript_packet_s *packet, char *name, s32 category)
{
    if (category != -1 && packet != 0 && packet->owner != 0 && IsCatagory(packet->owner, category) != 0)
        return 1.0f;
    return 0.0f;
}

f32 Condition_PlayerCategoryIs(void *sys, void *process, void *packet, char *name, s32 category)
{
    if (category != -1 && lbl_80409004 != 0 && IsCatagory((struct gameaiscript_owner_s *)lbl_80409004, category) != 0)
        return 1.0f;
    return 0.0f;
}

f32 Condition_IAmAPartyCharacter(void *sys, void *process, void *arg2) {
    void *temp_r5;

    if (arg2 != NULL) {
        temp_r5 = (*(void **)((s8 *)(arg2) + (0x50)));
        if ((temp_r5 != NULL) && ((s8) (*(u8 *)((s8 *)(temp_r5) + (0x284))) != -1)) {
            return 1.0f;
        }
    }
    return 0.0f;
}

s32 Condition_IAmAInit(void *process, char *param)
{
    s32 i;

    if (param != 0 && process != 0) {
        for (i = 0; i <= 0x84; i++) {
            if (NuStrICmp(lbl_801D2DD0[i].name, param) == 0)
                return i;
        }
    }
    return -1;
}

f32 Condition_IAmA(void *sys, void *process, void *arg2, char *param, s32 arg4) {
    void **temp_r5;
    void *temp_r5_2;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r5 != NULL) {
            temp_r5_2 = *temp_r5;
            if ((temp_r5_2 != NULL) && ((s16) (*(s16 *)((s8 *)(temp_r5_2) + (0x1074))) == arg4)) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

f32 Condition_CanFightLikeAJedi(void *sys, void *process, struct gameaiscript_packet_s *packet)
{
    if (packet != 0 && packet->owner != 0 && packet->owner->object != 0 && CanFightLikeAJedi(packet->owner) != 0)
        return 1.0f;
    return 0.0f;
}

s32 Condition_SideInit(void *process, char *param)
{
    if (param != 0) {
        if (NuStrICmp(param, str_Entity_Baddy) == 0 || NuStrICmp(param, str_Entity_Baddie) == 0)
            return -1;
        if (NuStrICmp(param, str_Entity_Goody) == 0 || NuStrICmp(param, str_Entity_Goodie) == 0)
            return 1;
    }
    return 0;
}

f32 Condition_Side(void *sys, void *process, struct gameaiscript_packet_s *packet, char *param, s32 side)
{
    u8 *c;

    if (packet != 0 && (c = (u8 *)packet->owner) != 0) {
        if (side == 1) {
            if (*(u32 *)(c + 0x208) & 5)
                return 0.0f;
            return 1.0f;
        }
        if (side == -1) {
            if (*(u32 *)(c + 0x208) & 1)
                return 1.0f;
        } else if (side == 0) {
            if (*(u32 *)(c + 0x208) & 4)
                return 1.0f;
        }
    }
    return 0.0f;
}

s32 Condition_EitherPlayerIsInit(void *process, char *param)
{
    s32 result = 0;
    if (param != 0 && process != 0) {
        result = GetNamedGameObject(process, param, 0);
    }
    return result;
}

f32 Condition_EitherPlayerIs(void *sys, void *process, void *packet, char *param, s32 arg4) {
    if (((s32) lbl_80409004 == arg4) || ((s32) lbl_80409008 == arg4)) {
        return 1.0f;
    }
    return 0.0f;
}

s32 Condition_CheckFlagInit(void *process, char *param)
{
    u32 bit;

    if (param != 0) {
        bit = NuAToI(param);
        if (bit <= 0x1FU) {
            return 1 << bit;
        }
    }
    return 0;
}

f32 Condition_CheckFlag(void *sys, void *process, struct gameaiscript_packet_s *packet, char *name, s32 flag)
{
    if (packet != 0 && packet->owner != 0
        && (*(struct gameaiscript_flags_s **)((u8 *)lbl_80409410 + 0x1b4))->flags[((u8 *)packet->owner)[0x291]] & flag)
        return 1.0f;
    return 0.0f;
}

s32 Condition_CheckLevelFlagInit(void *process, char *param)
{
    u32 bit;

    if (param != 0) {
        bit = NuAToI(param);
        if (bit <= 0x1FU) {
            return 1 << bit;
        }
    }
    return 0;
}

f32 Condition_CheckLevelFlag(void *sys, void *process, void *packet, char *name, u32 flag)
{
    if (**(u32 **)((u8 *)lbl_80409410 + 0x1b4) & flag)
        return 1.0f;
    return 0.0f;
}

s32 Condition_CheckAreaFlagInit(void *process, char *param)
{
    u32 bit;

    if (param != 0) {
        bit = NuAToI(param);
        if (bit <= 0x1FU) {
            return 1 << bit;
        }
    }
    return 0;
}

f32 Condition_CheckAreaFlag(void *sys, void *process, void *packet, char *name, u32 flag)
{
    if (lbl_8040B188 & flag)
        return 1.0f;
    return 0.0f;
}

s32 Condition_PlayerUsingForceInit(void *process, char *param)
{
    return FindForceObject(lbl_80409410, param, 0);
}

f32 Condition_PlayerUsingForce(void *sys, void *process, void *packet, char *param, u8 *target)
{
    u8 *f;
    u8 **list;
    s32 using;
    s32 i;
    s32 *n;

    /* The force object is re-read through the player each time it is used. */
    if (lbl_80409004 == 0)
        goto no;
    f = *(u8 **)(*(u8 **)(lbl_80409004 + 0xeec) + 0x620);
    if (*(u8 **)(*(u8 **)(lbl_80409004 + 0xeec) + 0x620) == 0 || !(*(u16 *)(f + 0x20) & 0x1000))
        goto no;
    if (target == 0)
        goto yes;
    if ((list = *(u8 ***)(target + 0x6c)) != 0) {
        n = (s32 *)((u8 *)list + 0x200);
        for (i = 0; i < *n; i++) {
            if (*(u8 **)(*(u8 **)(lbl_80409004 + 0xeec) + 0x620) == *list++)
                goto yes;
        }
        goto no;
    }
    if (*(u8 **)(*(u8 **)(lbl_80409004 + 0xeec) + 0x620) != target)
        goto no;
yes:
    using = 1;
    goto done;
no:
    using = 0;
done:
    if (using != 0)
        return 1.0f;
    return 0.0f;
}

f32 Condition_PlayerDeflectingPart(void) {
    if (((void *) lbl_80409004 != NULL) && ((s32) (*(s32 *)((s8 *)((*(void **)((s8 *)(lbl_80409004) + (0xEEC)))) + (0x64C))) != 0)) {
        return 1.0f;
    }
    return 0.0f;
}

s32 Condition_EitherPlayerUsingForceInit(void *process, char *param)
{
    return FindForceObject(lbl_80409410, param, 0);
}

s32 Condition_ForceBeingUsedInit(void *process, char *param)
{
    return FindForceObject(lbl_80409410, param, 0);
}

f32 Condition_ForceBeingUsed(void *sys, void *process, void *packet, char *param, void *arg4) {
    if ((arg4 != NULL) && ((*(u16 *)((s8 *)(arg4) + (0x20))) & 0x1000)) {
        return 1.0f;
    }
    return 0.0f;
}

s32 Condition_ForceCompleteInit(void *process, char *param)
{
    return FindForceObject(lbl_80409410, param, 0);
}

f32 Condition_ForceComplete(void *sys, void *process, void *packet, char *param, void *arg4) {
    if ((arg4 != NULL) && ((*(u16 *)((s8 *)(arg4) + (0x20))) & 1)) {
        return 1.0f;
    }
    return 0.0f;
}

s32 Condition_IsAliveInit(void *process, char *param)
{
    s32 result = 0;
    if (param != 0 && process != 0) {
        result = GetNamedGameObject(process, param, 0);
    }
    return result;
}

f32 Condition_IsAlive(void *sys, void *process, void *packet, char *name, void *argument)
{
    if (argument != 0) {
        struct gameaiscript_alive_obj_s *obj = (struct gameaiscript_alive_obj_s *)argument;
        if (obj->group != 0) {
            s32 i;
            for (i = 0; i < obj->group->count; i++) {
                if (obj->group->members[i] != 0) {
                    struct gameaiscript_alive_obj_s *m = (struct gameaiscript_alive_obj_s *)obj->group->members[i]->object;
                    if ((m->flags20c & 0x80080000) == 0x80080000 && m->dead == 0) {
                        return 1.0f;
                    }
                }
            }
        } else if ((obj->flags20c & 0x80000) != 0 && obj->dead == 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

s32 Condition_AIOverrideControlInit(void *process, char *param)
{
    s32 result = 0;
    if (param != 0 && process != 0) {
        result = GetNamedGameObject(process, param, 0);
    }
    return result;
}

f32 Condition_AIOverrideControl(void *sys, void *process, void *arg2, char *param, void *arg4) {
    void **temp_r5;
    void *var_r9;

    var_r9 = NULL;
    if (arg4 != NULL) {
        var_r9 = arg4;
    } else if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r5 != NULL) {
            var_r9 = *temp_r5;
        }
    }
    if ((var_r9 != NULL) && ((*(s32 *)((s8 *)(var_r9) + (0x20C))) & 0x800000)) {
        return 1.0f;
    }
    return 0.0f;
}

s32 Condition_IsOnScreenInit(void *process, char *param)
{
    s32 result = 0;
    if (param != 0 && process != 0) {
        result = GetNamedGameObject(process, param, 0);
    }
    return result;
}

f32 Condition_IsOnScreen(void *sys, void *process, void *arg2, char *param, void *arg4) {
    void **temp_r5;
    void *var_r9;

    var_r9 = NULL;
    if (arg4 != NULL) {
        var_r9 = arg4;
    } else if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r5 != NULL) {
            var_r9 = *temp_r5;
        }
    }
    if ((var_r9 != NULL) && ((s32) (*(u8 *)((s8 *)(var_r9) + (0x28C))) != 0)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_PlayerOnGround(void) {
    if (((void *) lbl_80409004 != NULL) && ((*(s32 *)((s8 *)(lbl_80409004) + (0x284))) & 0xFFFF00)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_OnGround(void *sys, void *process, void *arg2) {
    void **temp_r5;
    void *temp_r5_2;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r5 != NULL) {
            temp_r5_2 = *temp_r5;
            if ((temp_r5_2 != NULL) && ((*(s32 *)((s8 *)(temp_r5_2) + (0x284))) & 0xFFFF00)) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

f32 Condition_BeenAlerted(void *sys, void *process, void *arg2) {
    void **temp_r5;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if ((temp_r5 != NULL) && ((s32) (*(s32 *)((s8 *)(*temp_r5) + (0xEFC))) != 0)) {
            return 1.0f;
        }
    }
    return 0.0f;
}

s32 Condition_PlayerOnObjectInit(void *process, char *param)
{
    struct { s32 a, b, c; } special;

    if (lbl_8040AE4C != 0 && NuSpecialFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), &special, param, 1) != 0) {
        NuSpecialGetInstanceix(&special);
        return fn_8005A5F8();
    }
    return -1;
}

#define lbl_80409004 (*(void *(*))&lbl_80409004)
#define lbl_8040AE4C (*(void *(*))&lbl_8040AE4C)

f32 Condition_PlayerOnObject(s32 pad0, s32 pad1, s32 pad2, s32 pad3, s32 arg4) {
    f32 temp_f0;
    f32 temp_f13;
    s16 temp_r11;

    if (((void *) lbl_80409004 != NULL) && (arg4 != -1) && ((*(s32 *)((s8 *)(lbl_80409004) + (0x284))) & 0xFFFF00)) {
        temp_r11 = (*(s16 *)((s8 *)(lbl_80409004) + (0x282)));
        if (temp_r11 == arg4) {
            temp_f13 = (*(f32 *)((s8 *)(lbl_80409004) + (0x70)));
            temp_f0 = (*(f32 *)((s8 *)((*(void **)((s8 *)(((temp_r11 * 0x6C) + (*(s32 *)((s8 *)(lbl_8040AE4C) + (0x68))))) + (0x40)))) + (0x34)));
            if ((temp_f13 >= temp_f0)) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}
#undef lbl_80409004
#undef lbl_8040AE4C

s32 Condition_EitherPlayerOnObjectInit(void *process, char *param)
{
    struct { s32 a, b, c; } special;

    if (lbl_8040AE4C != 0 && NuSpecialFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), &special, param, 1) != 0) {
        NuSpecialGetInstanceix(&special);
        return fn_8005A5F8();
    }
    return -1;
}

f32 Condition_EitherPlayerOnObject(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 obj)
{
    u8 *p;
    s32 o;

    if ((p = lbl_80409004) != 0 && obj != -1 && (*(s32 *)(p + 0x284) & 0xFFFF00) &&
        *(s16 *)(p + 0x282) == obj &&
        *(f32 *)(p + 0x70) >= *(f32 *)(*(u8 **)(obj * 0x6c + *(s32 *)((u8 *)lbl_8040AE4C + 0x68) + 0x40) + 0x34))
        return 1.0f;
    if ((p = lbl_80409008) != 0 && obj != -1 && (*(s32 *)(p + 0x284) & 0xFFFF00)) {
        o = *(s16 *)(p + 0x282);
        if (o == obj &&
            *(f32 *)(p + 0x70) >= *(f32 *)(*(u8 **)(o * 0x6c + *(s32 *)((u8 *)lbl_8040AE4C + 0x68) + 0x40) + 0x34))
            return 1.0f;
    }
    return 0.0f;
}

s32 Condition_OnObjectInit(void *process, char *param)
{
    struct { s32 a, b, c; } special;

    if (lbl_8040AE4C != 0 && NuSpecialFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), &special, param, 1) != 0) {
        NuSpecialGetInstanceix(&special);
        return fn_8005A5F8();
    }
    return -1;
}

f32 Condition_OnObject(s32 pad0, s32 pad1, void *arg2, s32 pad3, s32 arg4) {
    f32 temp_f0;
    f32 temp_f13;
    s16 temp_r11;
    void **temp_r5;
    void *temp_r5_2;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r5 != NULL) {
            temp_r5_2 = *temp_r5;
            if ((temp_r5_2 != NULL) && (arg4 != -1) && ((*(s32 *)((s8 *)(temp_r5_2) + (0x284))) & 0xFFFF00)) {
                temp_r11 = (*(s16 *)((s8 *)(temp_r5_2) + (0x282)));
                if (temp_r11 == arg4) {
                    temp_f13 = (*(f32 *)((s8 *)(temp_r5_2) + (0x70)));
                    temp_f0 = (*(f32 *)((s8 *)((*(void **)((s8 *)(((temp_r11 * 0x6C) + (*(s32 *)((s8 *)(lbl_8040AE4C) + (0x68))))) + (0x40)))) + (0x34)));
                    if (temp_f13 >= temp_f0) {
                        return 1.0f;
                    }
                }
            }
        }
    }
    return 0.0f;
}

f32 Condition_OnSameObjectAsPlayer(void *sys, void *process, void *arg2) {
    s16 temp_r5_3;
    void **temp_r5;
    void *temp_r5_2;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if ((temp_r5 != NULL) && ((void *) lbl_80409004 != NULL)) {
            temp_r5_2 = *temp_r5;
            if (((*(s32 *)((s8 *)(temp_r5_2) + (0x284))) & 0xFFFF00) && ((*(s32 *)((s8 *)(lbl_80409004) + (0x284))) & 0xFFFF00)) {
                temp_r5_3 = (*(s16 *)((s8 *)(temp_r5_2) + (0x282)));
                if ((temp_r5_3 != -1) && (temp_r5_3 == (s16) (*(s16 *)((s8 *)(lbl_80409004) + (0x282))))) {
                    return 1.0f;
                }
            }
        }
    }
    return 0.0f;
}

f32 Condition_CollectedCount(void *sys, void *process, void *arg2) {
    void **temp_r5_2;
    void *temp_r5;

    if (arg2 != NULL) {
        temp_r5_2 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r5_2 != NULL) {
            temp_r5 = *temp_r5_2;
            if (temp_r5 != NULL) {
                return (f32) (f64) (*(u32 *)((s8 *)((*(void **)((s8 *)(temp_r5) + (0xEEC)))) + (0x140)));
            }
        }
    }
    return 0.0f;
}

f32 Condition_SpawnCount(void *sys, void *process, void *packet)
{
    if (packet != 0)
        return *(u32 *)((u8 *)packet + 0x1b4);
    return 0.0f;
}

f32 Condition_BehindCamera(void *sys, void *process, struct gameaiscript_packet_s *packet)
{
    struct gameaiscript_vec_s d;
    u8 *object;

    if (packet != 0 && packet->owner != 0 && (object = (u8 *)packet->owner->object) != 0) {
        NuVecSub(&d, object + 0x90, gCameraState);
        if (d.x * ((struct gameaiscript_cam_s *)MenuHeader)->dir.x
                + d.y * ((struct gameaiscript_cam_s *)MenuHeader)->dir.y
                + d.z * ((struct gameaiscript_cam_s *)MenuHeader)->dir.z < 0.0f)
            return 1.0f;
    }
    return 0.0f;
}

void Condition_LocatorOnScreenInit(void) {
    AIPathFindLocator();
}

f32 Condition_LocatorOnScreen(void *sys, void *process, void *packet, char *param, s32 arg4) {
    if ((arg4 != 0) && (NuCameraClipTestBoundingSphere(arg4 + 0x10, lbl_801B0F08, 1.0f) != 0)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_Blocking(void *sys, void *process, void *arg2) {
    u8 temp_r0;
    void **temp_r5;
    void *temp_r5_2;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r5 != NULL) {
            temp_r5_2 = *temp_r5;
            if ((temp_r5_2 != NULL) && ((temp_r0 = (*(u8 *)((s8 *)((*(void **)((s8 *)(temp_r5_2) + (0xEEC)))) + (0x7DF))), (((s8) temp_r0 == 0xD) != 0)) || ((s8) temp_r0 == 0x1C))) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

f32 Condition_BeenHit(void *sys, void *process, void *arg2) {
    void **temp_r5;
    void *temp_r5_2;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r5 != NULL) {
            temp_r5_2 = *temp_r5;
            if ((temp_r5_2 != NULL) && (((*(f32 *)((s8 *)(temp_r5_2) + (0x1044))) > 0.0f) || ((s32) (*(s32 *)((s8 *)(temp_r5_2) + (0xF24))) < 0))) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

f32 Condition_HoverPhase(void *sys, void *process, void *arg2) {
    void **temp_r5;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r5 != NULL) {
            return (f32) (f64) (*(u8 *)((s8 *)((*(void **)((s8 *)(*temp_r5) + (0xEEC)))) + (0x7CB)));
        }
    }
    return 0.0f;
}

s32 Condition_HitPointsInit(void *process, char *param)
{
    s32 result = 0;
    if (param != 0 && process != 0) {
        result = GetNamedGameObject(process, param, 0);
    }
    return result;
}

f32 Condition_HitPoints(void *sys, void *process, void *arg2, char *param, void *arg4) {
    void **temp_r5;
    void *var_r7;

    var_r7 = arg4;
    if (var_r7 == NULL && arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r5 != NULL) {
            var_r7 = *temp_r5;
        }
    }
    if (var_r7 != NULL) {
        return (f32) (f64) (s8) (*(u8 *)((s8 *)(var_r7) + (0x1085)));
    }
    return 0.0f;
}

f32 Condition_StuckTime_Level(void *sys, void *process, void *arg2) {
    void **temp_r5;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r5 != NULL) {
            return (*(f32 *)((s8 *)(*temp_r5) + (0x1E8)));
        }
    }
    return 0.0f;
}

void Condition_PlayerOnDoorTriggerInit(void *unused, const char *name) {
    FindDoorTrigger((u8 *)lbl_80409410, name);
}

f32 Condition_PlayerOnDoorTrigger(void *sys, void *process, void *packet, char *param, u8 *door)
{
    s32 i;

    if (door != 0) {
        for (i = 0; i < door[6]; i++) {
            if (*(u8 **)(((u8 **)(door + 0x14))[i] + 0xa0) == lbl_80409004)
                return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_EitherPlayerOnDoorTrigger(void *sys, void *process, void *packet, char *param, u8 *door)
{
    u8 *who;
    s32 i;

    if (door != 0) {
        for (i = 0; i < door[6]; i++) {
            who = *(u8 **)(((u8 **)(door + 0x14))[i] + 0xa0);
            if (who == lbl_80409004)
                return 1.0f;
            if (lbl_80409008 != 0 && who == lbl_80409008)
                return 1.0f;
        }
    }
    return 0.0f;
}

s32 Condition_IsSetAliveInit(void *process, char *param)
{
    u32 bit;

    if (param != 0) {
        bit = NuAToI(param);
        if (bit <= 7U) {
            return 1 << bit;
        }
    }
    return 0;
}

f32 Condition_IsSetAlive(void *sys, void *process, void *arg2, char *param, s32 arg4) {
    if ((arg2 != NULL) && ((s32) (*(s32 *)((s8 *)(arg2) + (0x50))) != 0) && (lbl_80409998 & arg4)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_Context(void *sys, void *process, void *arg2) {
    void **temp_r5_2;
    void *temp_r5;

    if ((arg2 == NULL) || (temp_r5_2 = (*(void ***)((s8 *)(arg2) + (0x50))), ((temp_r5_2 == NULL) != 0)) || (temp_r5 = *temp_r5_2, ((temp_r5 == NULL) != 0))) {
        return -1.0f;
    }
    return (f32) (f64) (s8) (*(u8 *)((s8 *)((*(void **)((s8 *)(temp_r5) + (0xEEC)))) + (0x7DF)));
}

f32 Condition_Player2Active(void)
{
    if (lbl_80409008 != 0)
        return 1.0f;
    return 0.0f;
}

f32 Condition_AngleFromPlayerToMe(void *sys, void *process,
    struct gameaiscript_packet_s *packet, char *name, void *argument)
{
    u8 *owner;
    u8 *player;
    if (packet == 0 || (owner = (u8 *)packet->owner) == 0 || (player = lbl_80409004) == 0)
        return 0.0f;
    return (f32)fn_8000ABDC(*(f32 *)(owner + 0x6c) - *(f32 *)(player + 0x6c),
        *(f32 *)(owner + 0x74) - *(f32 *)(player + 0x74)) * 0.0054931640625f;
}

f32 Condition_AngleFromPlayer2ToMe(void *sys, void *process,
    struct gameaiscript_packet_s *packet, char *name, void *argument)
{
    u8 *owner;
    u8 *player;
    if (packet == 0 || (owner = (u8 *)packet->owner) == 0 || (player = lbl_80409008) == 0)
        return 0.0f;
    return (f32)fn_8000ABDC(*(f32 *)(owner + 0x6c) - *(f32 *)(player + 0x6c),
        *(f32 *)(owner + 0x74) - *(f32 *)(player + 0x74)) * 0.0054931640625f;
}

s32 Condition_NumBaddiesInit(void)
{
    return 0;
}

f32 Condition_NumBaddies(void *sys, void *process, void *packet, char *name, void *argument)
{
    s32 count = 0;
    s32 i;
    struct gameaiscript_baddy_obj_s *o = (struct gameaiscript_baddy_obj_s *)lbl_80409430;
    struct gameaiscript_crate_s *c;

    for (i = 0; i < lbl_8040B058; i++, o++) {
        if ((o->flags20c & 0x80080000) == 0x80080000 && (o->flags208 & 1) != 0) {
            count++;
        }
    }
    c = (struct gameaiscript_crate_s *)lbl_8040AEFC;
    for (i = 0; i < lbl_80408888; i++, c++) {
        if (c->state < 0 && c->fn == (void *)CreatureCrate_Stop) {
            o = c->obj;
            if (o != 0 && (o->flags208 & 1) != 0) {
                count++;
            }
        }
    }
    return (f32)count;
}

s32 Condition_NumForceObjectsInit(void *process, char *param)
{
    s32 flags = 0;

    if (param != 0 && process != 0) {
        if (NuStrIStr(param, str_Entity_Throwable) != 0)
            flags = 1;
        if (NuStrIStr(param, str_Entity_InRange) != 0)
            flags |= 2;
    }
    return flags;
}

f32 Condition_NumForceObjects(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char *name, u32 flags)
{
    s32 include = flags & 1;
    if (packet != 0 && packet->owner != 0 && (flags & 2) != 0)
        return fn_8012741C(lbl_80409410, packet->owner, include, 0);
    else
        return fn_8012741C(lbl_80409410, packet->owner, include, 1);
}

s32 Condition_BeenToLevelInit(void *process, char *param)
{
    s32 i;

    if (param != 0 && process != 0 && *(u8 **)((u8 *)lbl_80409410 + 0x1ac) != 0) {
        for (i = 0; i < (*(u8 **)((u8 *)lbl_80409410 + 0x1ac))[0x3a]; i++) {
            if (NuStrICmp(param, *(char **)(lbl_801D68EC
                    + (*(s16 **)*(u8 **)((u8 *)lbl_80409410 + 0x1ac))[i] * 0xa8)) == 0)
                return i;
        }
    }
    return -1;
}

f32 Condition_BeenToLevel(void *sys, void *process, void *packet, char *param, s32 level)
{
    if (level != -1)
        return lbl_803EB190[level].beenTo;
    return 0.0f;
}

u8 *Condition_MessageInit(void *process, char *param)
{
    u8 *r = 0;

    if (param != 0 && process != 0 && lbl_80408F58 != 0)
        r = CheckAIMessage(lbl_80408F58, param, 0);
    return r;
}

f32 Condition_Message(void *sys, void *process, void *packet, char *name, void *message)
{
    if (message != 0)
        return *(f32 *)((u8 *)message + 0x28);
    return 0.0f;
}

s32 Condition_AnimationFinishedInit(void *process, char *param)
{
    s32 special[3];

    NuSpecialFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), special, param, 1);
    if (NuSpecialExists(special) != 0)
        return NuSpecialGetInstAnim(special);
    return 0;
}

f32 Condition_AnimationFinished(s32 pad0, s32 pad1, s32 pad2, s32 pad3, void *arg4) {
    f32 *temp_r9;
    f32 temp_f0;
    f32 temp_f13;

    if ((arg4 != NULL) && ((s32) (*(s32 *)((s8 *)(arg4) + (0x50))) >= 0)) {
        temp_r9 = *(s32 *)(((*(u8 *)((s8 *)(arg4) + (0x5C))) * 4) + (*(s32 *)((s8 *)((*(void **)((s8 *)(lbl_80409410) + (0x1C0)))) + (0x50))));
        if (temp_r9 != NULL) {
            temp_f13 = (*(f32 *)((s8 *)(arg4) + (0x4C)));
            temp_f0 = *temp_r9;
            if ((temp_f13 >= temp_f0)) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

s32 Condition_RigidAnimFrameInit(void *process, char *param)
{
    s32 special[3];

    NuSpecialFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), special, param, 1);
    if (NuSpecialExists(special) != 0)
        return NuSpecialGetInstAnim(special);
    return 0;
}

f32 Condition_RigidAnimFrame(void *sys, void *process, void *packet, char *name, void *rigid)
{
    if (rigid != 0)
        return *(f32 *)((u8 *)rigid + 0x4c);
    return 1.0f;
}

s32 Condition_CutSceneStartedInit(void *process, char *param)
{
    return FindCutScene(param);
}

f32 Condition_CutSceneStarted(void *sys, void *process, void *packet, char *name, s32 index)
{
    if (lbl_803EACC4[index] != 0)
        return 1.0f;
    return 0.0f;
}

s32 Condition_CutSceneFinishedInit(void *process, char *param)
{
    s32 idx = FindCutScene(param);

    return idx != -1 ? FindCutSceneInst(lbl_80409410, idx) : 0;
}

f32 Condition_CutSceneFinished(void *sys, void *process, void *packet, char *param, void *arg4) {
    if ((arg4 != NULL) && ((*(s32 *)((s8 *)(arg4) + (0x88))) & 0x80000)) {
        return 1.0f;
    }
    return 0.0f;
}

s32 Condition_CutScenePlayingInit(void *process, char *param)
{
    return FindCutScene(param);
}

f32 Condition_CutScenePlaying(void *sys, void *process, void *packet, char *param, s32 arg4) {
    if ((((s32) lbl_8040B25C != -1) || ((s32) lbl_80409940 != -1)) && ((arg4 == -1) || (arg4 == (s32) lbl_8040B25C) || (arg4 == (s32) lbl_80409940))) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_RaceLap(void) {
    return (f32) (f64) lbl_8040B108;
}

f32 Condition_SockDistanceToPlayer(s32 pad0, s32 pad1, void *arg2) {
    f32 temp_f31;
    u8 temp_r0;
    void **temp_r5;
    void *temp_r31;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if ((temp_r5 != NULL) && ((void *) lbl_80409004 != NULL)) {
            temp_r0 = (*(u8 *)((s8 *)(lbl_80409004) + (0x601)));
            temp_r31 = *temp_r5;
            if (((s8) temp_r0 != -1) && ((s8) temp_r0 == (s8) (*(u8 *)((s8 *)(temp_r31) + (0x601))))) {
                temp_f31 = MidDistanceFromSockStart((*(s32 *)((s8 *)(lbl_80409410) + (0x2DC))), lbl_80409004 + 0x600);
                return temp_f31 - MidDistanceFromSockStart((*(s32 *)((s8 *)(lbl_80409410) + (0x2DC))), temp_r31 + 0x600);
            }
        }
    }
    return 0.0f;
}

f32 Condition_SockDistanceToOpponent(s32 pad0, s32 pad1, void *arg2) {
    f32 temp_f31;
    u8 temp_r0;
    void **temp_r4;
    void **temp_r9;
    void *temp_r31;
    void *temp_r4_2;

    if (arg2 != NULL) {
        temp_r9 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r9 != NULL) {
            temp_r4 = (*(void ***)((s8 *)(arg2) + (0x64)));
            if (temp_r4 != NULL) {
                temp_r4_2 = *temp_r4;
                temp_r31 = *temp_r9;
                temp_r0 = (*(u8 *)((s8 *)(temp_r4_2) + (0x601)));
                if (((s8) temp_r0 != -1) && ((s8) temp_r0 == (s8) (*(u8 *)((s8 *)(temp_r31) + (0x601))))) {
                    temp_f31 = MidDistanceFromSockStart((*(s32 *)((s8 *)(lbl_80409410) + (0x2DC))), temp_r4_2 + 0x600);
                    return temp_f31 - MidDistanceFromSockStart((*(s32 *)((s8 *)(lbl_80409410) + (0x2DC))), temp_r31 + 0x600);
                }
            }
        }
    }
    return 0.0f;
}

f32 Condition_SockXDistanceToPlayer(void *sys, void *process, struct gameaiscript_packet_s *packet)
{
    struct gameaiscript_vec_s a;
    struct gameaiscript_vec_s b;
    u8 *object;
    s32 sock;

    if (packet != 0 && packet->owner != 0 && lbl_80409004 != 0) {
        object = (u8 *)packet->owner->object;
        if ((sock = (s8)lbl_80409004[0x601]) != -1 && sock == (s8)object[0x601]) {
            NuVecSub(&a, lbl_80409004 + 0x6c, lbl_80409004 + 0x608);
            NuVecRotateY(&a, &a, -*(u16 *)(lbl_80409004 + 0x626));
            NuVecSub(&b, object + 0x6c, object + 0x608);
            NuVecRotateY(&b, &b, -*(u16 *)(object + 0x626));
            return a.x - b.x;
        }
    }
    return 0.0f;
}

f32 Condition_PlayerDistanceAlongSock(void)
{
    if (lbl_80409004 != 0)
        return *(f32 *)(lbl_80409004 + 0x62c);
    return 0.0f;
}

f32 Condition_FurthestPlayerDistanceAlongSock(void)
{
    u8 *p2;

    if (lbl_80409004 != 0) {
        p2 = lbl_80409008;
        if (p2 != 0 && *(f32 *)(p2 + 0x62c) > *(f32 *)(lbl_80409004 + 0x62c))
            return *(f32 *)(p2 + 0x62c);
        return *(f32 *)(lbl_80409004 + 0x62c);
    }
    return 0.0f;
}

f32 Condition_IsSplineSet(void *sys, void *process, struct gameaiscript_packet_s *packet)
{
    u8 *object;

    if (packet == 0 || packet->owner == 0 || (object = packet->owner->object) == 0)
        return -1.0f;
    if (*(s32 *)(object + 0x69c) != 0)
        return 1.0f;
    return 0.0f;
}

f32 Condition_FinishedSpline(void *sys, void *process, void *arg2) {
    void **temp_r5;
    void *temp_r5_2;

    if ((arg2 == NULL) || (temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50))), ((temp_r5 == NULL) != 0)) || (temp_r5_2 = *temp_r5, ((temp_r5_2 == NULL) != 0))) {
        return -1.0f;
    }
    if ((s32) (*(s32 *)((s8 *)(temp_r5_2) + (0x69C))) != 0) {
        if ((s32) (*(u8 *)((s8 *)(temp_r5_2) + (0x6A3))) != 0) {
            return 1.0f;
        }
        return 0.0f;
    }
    return 1.0f;
}

f32 Condition_CurrentHintId(void) {
    return (f32) (f64) CurrentHintId();
}

s32 Condition_HintAvailableInit(void *process, char *param)
{
    if (param == 0)
        return 0;
    return NuAToI(param);
}

f32 Condition_HintAvailable(void *sys, void *process, void *packet, char *name, void *hint)
{
    if (hint != 0 && HintAvailable(hint) != 0)
        return 1.0f;
    return 0.0f;
}

f32 Condition_HintComplete(void *sys, void *process, void *packet, char *name, void *hint)
{
    if (hint != 0 && HintComplete(hint) != 0)
        return 1.0f;
    return 0.0f;
}

f32 Condition_Freeplay(void) {
    return (f32) (f64) lbl_804091F8;
}

f32 Condition_CameraYRot(void) {
    return (f32) (f64) lbl_803E0278[0] * 0.0054931640625f;
}

f32 Condition_UsingForceFreeze(void *sys, void *process, struct gameaiscript_packet_s *packet)
{
    if (packet == 0 || packet->owner == 0 || packet->owner->object == 0)
        return 0.0f;
    return UsingForceFreeze(packet->owner->object);
}

void *Condition_FromNodeInit(void *sys, char *param)
{
    u8 *level;

    if (sys != 0 && (level = *(u8 **)((u8 *)sys + 0xc)) != 0 && level[0] != 0)
        return AIPathFindNode(sys, *(void **)(level + 8), param);
    return 0;
}

f32 Condition_FromNode(void *sys, void *process, void *packet, char *name, s32 node)
{
    if (packet != 0 && node != 0 && sys != 0
        && *(s32 *)(*(u8 **)((u8 *)packet + 0x10c) + 0x78)
               + (*(u8 **)((u8 *)packet + 0x110))[*(u8 *)((u8 *)packet + 0x114)] * 0x58 == node)
        return 1.0f;
    return 0.0f;
}

void *Condition_ToNodeInit(void *sys, char *param)
{
    u8 *level;

    if (sys != 0 && (level = *(u8 **)((u8 *)sys + 0xc)) != 0 && level[0] != 0)
        return AIPathFindNode(sys, *(void **)(level + 8), param);
    return 0;
}

f32 Condition_ToNode(s32 arg0, s32 pad1, void *arg2, s32 pad3, s32 arg4) {
    if ((arg2 != NULL) && (arg4 != 0) && (arg0 != 0) && ((s32) ((*(s32 *)((s8 *)((*(void **)((s8 *)(arg2) + (0x10C)))) + (0x78))) + (*(u8 *)((*(s32 *)((s8 *)(arg2) + (0x110))) + ((*(u8 *)((s8 *)(arg2) + (0x114))) == 0)) * 0x58)) == arg4)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_StuckDontJumpNow(void *sys, void *process, void *arg2) {
    if ((arg2 != NULL) && ((*(s32 *)((s8 *)(arg2) + (0x1A0))) & 0x80)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_BoltsDontGetDeflectedBack(void *sys, void *process, void *arg2) {
    void **temp_r5;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if ((temp_r5 != NULL) && ((*(s32 *)((s8 *)(*temp_r5) + (0xF28))) & 0x02000000)) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_CheatProgress(void)
{
    return 0.0f;
}

f32 Condition_BigJumpComplete(void *sys, void *process, void *arg2) {
    void **temp_r5;

    if (arg2 != NULL) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if ((temp_r5 != NULL) && ((s32) (*(u8 *)((s8 *)((*(void **)((s8 *)(*temp_r5) + (0xEEC)))) + (0x7DF))) == 0x24)) {
            return 0.0f;
        }
    }
    return 1.0f;
}

s32 Condition_RespawnLocatorIsInit(void *process, char *param)
{
    if (param == 0)
        return 0;
    return ((s32 (*)(void *, char *))AIPathFindLocator)(process, param);
}

f32 Condition_RespawnLocatorIs(void *sys, void *process, void *arg2, char *param, s32 arg4) {
    if ((arg4 != 0) && (arg2 != NULL) && ((s32) (*(s32 *)((s8 *)(arg2) + (0x164))) == arg4)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_InMiniCut(void) {
    return (f32) (f64) lbl_8040AFA8;
}

f32 Condition_DropBackInTimer(void)
{
    return lbl_804099B0;
}

s32 Action_ResetDoorTrigger(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 i;

    if (packet != 0 && packet->owner != 0 && firstTime != 0) {
        for (i = 0; i < count; i++) {
            if (NuStrIStr(params[i], str_ScriptParam_Name) != 0) {
                i++;
                if (i < count)
                    ResetDoorTrigger(lbl_80409410, params[i]);
            }
        }
    }
    return 1;
}

s32 Action_Activate(void *sys, s32 arg1, void *arg2) {
    u8 *owner;
    u8 *object;

    if (arg2 != NULL && (owner = *(u8 **)((u8 *)arg2 + 0x50)) != NULL && (object = *(u8 **)owner) != NULL) {
        if (object[0x346] == 0xff) {
            *(u32 *)(owner + 0x20c) |= 0x80000;
            AIScriptSetStateByName(arg1, str_ScriptState_Base);
        } else {
            ResetAICreature(object, sys);
        }
    }
    return 1;
}

s32 Action_DeActivate(void *sys, s32 arg1, void *arg2) {
    void *temp_r5;

    if (arg2 != NULL) {
        temp_r5 = (*(void **)((s8 *)(arg2) + (0x50)));
        if ((temp_r5 != NULL) && ((s32) (*(s32 *)((s8 *)(temp_r5) + (0))) != 0)) {
            (*(s32 *)((s8 *)(temp_r5) + (0x20C))) = (s32) ((*(s32 *)((s8 *)(temp_r5) + (0x20C))) & 0xFFF7FFFF);
            AIScriptSetStateByName(arg1, str_ScriptState_InActive);
        }
    }
    return 1;
}

s32 Action_SetDefensive(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0xf24) |= 0x20000000;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_False) == 0)
                *(u32 *)(object + 0xf24) &= ~0x20000000;
        }
    }
    return 1;
}

s32 Action_ImmuneToKillTerrain(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;
    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0xf24) |= 0x200;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_False) == 0)
                *(u32 *)(object + 0xf24) &= ~0x200;
        }
    }
    return 1;
}

s32 Action_Respawnable(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        ((struct gameaiscript_f24_s *)(object + 0xf24))->respawn = 1;
        ((struct gameaiscript_f24_s *)(object + 0xf24))->respawnAtOrigin = 0;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_ScriptParam_Origin) == 0)
                ((struct gameaiscript_f24_s *)(object + 0xf24))->respawnAtOrigin = 1;
            else if (NuStrICmp(params[i], str_Bool_False) == 0)
                ((struct gameaiscript_f24_s *)(object + 0xf24))->respawn = 0;
        }
    }
    return 1;
}

s32 Action_SetShootOpponents(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;
    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0xf24) |= 0x1000000;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_False) == 0)
                *(u32 *)(object + 0xf24) &= ~0x1000000;
        }
    }
    return 1;
}

s32 Action_SetBoss(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;
    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0xf24) |= 0x2;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_False) == 0)
                *(u32 *)(object + 0xf24) &= ~0x2;
        }
    }
    return 1;
}

#define AIPathFindLocator ((void *(*)(void *, char *))AIPathFindLocator)

s32 Action_SetRespawnLocator(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    void *locators[32] = {0};
    s32 num = 0;
    s32 i;

    if (packet == 0 || packet->owner == 0 || packet->owner->object == 0 || firstTime == 0)
        return 1;
    *(void **)((u8 *)packet + 0x164) = *(void **)((u8 *)packet + 0xfc);
    for (i = 0; i < count; i++) {
        char *p = NuStrIStr(params[i], str_ScriptParam_Locator);
        if (p != 0 && num < 32) {
            if ((locators[num] = AIPathFindLocator(sys, p + 8)) != 0)
                num++;
        }
    }
    if (num != 0) {
        i = NuRand(0) % num;
        *(void **)((u8 *)packet + 0x164) = locators[i];
    }
    return 1;
}
#undef AIPathFindLocator

s32 Action_SetJumping(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0xf24) |= 0x20000;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_False) == 0)
                *(u32 *)(object + 0xf24) &= ~0x20000;
        }
    }
    return 1;
}

s32 Action_UpdateSockPos(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;
    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0xf24) |= 0x4000;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_False) == 0)
                *(u32 *)(object + 0xf24) &= ~0x4000;
        }
    }
    return 1;
}

s32 Action_Kill(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    s32 respawn = 0;
    s32 atOrigin = 0;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptCategory_Character)) != 0)
                target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            else if (NuStrICmp(params[i], str_ScriptParam_Respawn) == 0)
                respawn = 1;
            else if (NuStrICmp(params[i], str_ScriptParam_RespawnAtOrigin) == 0) {
                respawn = 1;
                atOrigin = 1;
            }
        }
        if (target != 0) {
            ((struct gameaiscript_f24_s *)(target + 0xf24))->respawn = respawn;
            ((struct gameaiscript_f24_s *)(target + 0xf24))->respawnAtOrigin = atOrigin;
            KillGameObject(target, 5);
        }
    }
    return 1;
}

s32 Action_SetScriptState(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    char *state = 0;
    char *p;
    void *found;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_State)) != 0)
                state = p + 6;
        }
        if (target != 0 && state != 0) {
            found = fn_8008386C(state, *(void **)(target + 0x2a0));
            if (found != 0) {
                *(s32 *)(target + 0x2d8) = 0;
                AIScriptProcessorInit(sys, target + 0x2a0, target + 0x2a0, 0, 0, 0, 0,
                    *(void **)(target + 0x2a0), found);
            }
        }
    }
    return 1;
}

s32 Action_SetAIOverrideControl(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    s32 on = 1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptCategory_Character)) != 0)
                target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            else if (NuStrICmp(str_Bool_FALSE, params[i]) == 0)
                on = 0;
        }
        if (target != 0)
            ((struct gameaiscript_20c_s *)(target + 0x20c))->aiOverrideControl = on;
    }
    return 1;
}

s32 Action_SetLastSafePathPos(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = (u8 *)packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptCategory_Character)) != 0)
                target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            else
                NuStrICmp(str_Bool_FALSE, params[i]);
        }
        if (target != 0) {
            *(struct gameaiscript_vec_s *)(target + 0x1dc) = *(struct gameaiscript_vec_s *)(target + 0x6c);
            *(struct gameaiscript_vec_s *)(target + 0x1c4) = *(struct gameaiscript_vec_s *)(target + 0x1dc);
        }
    }
    return 1;
}

s32 Action_SetIgnoreAntinodes_Level(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    s32 on = 1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptCategory_Character)) != 0)
                target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            else if (NuStrICmp(str_Bool_FALSE, params[0]) == 0)
                on = 0;
        }
        if (target != 0)
            ((struct gameaiscript_20c_s *)(target + 0x20c))->ignoreAntinodes = on;
    }
    return 1;
}

s32 Action_SetDontMove(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    s32 on = 1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptCategory_Character)) != 0)
                target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            else if (NuStrICmp(str_Bool_FALSE, params[0]) == 0)
                on = 0;
        }
        if (target != 0)
            ((struct gameaiscript_f28_s *)(target + 0xf28))->dontMove = on;
    }
    return 1;
}

s32 Action_CantDie(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    s32 on = 1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptCategory_Character)) != 0)
                target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            else if (NuStrICmp(str_Bool_FALSE, params[0]) == 0)
                on = 0;
        }
        if (target != 0)
            ((struct gameaiscript_f28_s *)(target + 0xf28))->cantDie = on;
    }
    return 1;
}

s32 Action_DontSetStoppedFlag(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    s32 on = 1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptCategory_Character)) != 0)
                target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            else if (NuStrICmp(str_Bool_FALSE, params[0]) == 0)
                on = 0;
        }
        if (target != 0)
            ((struct gameaiscript_f28_s *)(target + 0xf28))->dontSetStopped = on;
    }
    return 1;
}

s32 Action_ForceFreeze(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    u8 *target;
    char *p;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0) {
        if (firstTime != 0) {
            lbl_804099E4 = lbl_804099E4 == 0;
            if (lbl_80409008 != 0 && lbl_804099E4 != 0)
                target = lbl_80409008;
            else
                target = lbl_80409004;
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], str_ScriptCategory_Character)) != 0)
                    target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            }
            SetForceFreezeTarget(object, (s32)target);
        }
        if (*(u8 **)(*(u8 **)(object + 0xeec) + 0x650) != 0) {
            target = *(u8 **)(*(u8 **)(object + 0xeec) + 0x650);
            AIMoveInstruction(packet, target + 0x3c4, *(f32 *)(target + 0x33c), target + 0x3ac, 2, 0.75f);
            *(u8 **)((u8 *)packet + 0x19c) = target + 0x6c;
        }
        return 0;
    }
    return 1;
}

s32 Action_SetFlag(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 i;
    u32 bit;

    if (packet != 0 && packet->owner != 0 && firstTime != 0) {
        for (i = 0; i + 1 < count; i += 2) {
            bit = NuAToI(params[i]);
            if (bit < 32) {
                if (NuStrICmp(params[i + 1], (char *)str_Bool_ON) == 0)
                    (*(struct gameaiscript_flags_s **)((u8 *)lbl_80409410 + 0x1b4))->flags[((u8 *)packet->owner)[0x291]] |= 1LL << bit;
                else
                    (*(struct gameaiscript_flags_s **)((u8 *)lbl_80409410 + 0x1b4))->flags[((u8 *)packet->owner)[0x291]] &= ~(1LL << bit);
            }
        }
    }
    return 1;
}

#define NuAToI ((u32 (*)(s32))NuAToI)
#define NuStrICmp ((s32 (*)(s32, s32 *))NuStrICmp)
u64 __ashldi3(s32, s32, u32);
#define str_Bool_ON (*(s32 (*)[])&str_Bool_ON)

s32 Action_SetLevelFlag(s32 pad0, s32 pad1, s32 pad2, void *arg3, s32 arg4, s32 arg5) {
    s32 *temp_r30;
    s32 *temp_r30_2;
    s32 var_r28;
    u32 temp_r3;
    void *var_r31;

    if (arg5 != 0) {
        var_r28 = 0;
        if (arg4 > 1) {
            var_r31 = arg3;
            do {
                temp_r3 = NuAToI((*(s32 *)((s8 *)(var_r31) + (0))));
                if (temp_r3 <= 0x1FU) {
                    if (NuStrICmp((*(s32 *)((s8 *)(var_r31) + (4))), str_Bool_ON) == 0) {
                        temp_r30 = (*(s32 **)((s8 *)(lbl_80409410) + (0x1B4)));
                        *temp_r30 |= (u32) (1LL << temp_r3);
                    } else {
                        temp_r30_2 = (*(s32 **)((s8 *)(lbl_80409410) + (0x1B4)));
                        *temp_r30_2 &= ~(u32) (1LL << temp_r3);
                    }
                }
                var_r28 += 2;
                var_r31 += 8;
            } while ((s32) (var_r28 + 1) < arg4);
        }
    }
    return 1;
}
#undef NuAToI
#undef NuStrICmp
#undef str_Bool_ON

s32 Action_SetAreaFlag(s32 pad0, s32 pad1, s32 pad2, void *arg3, s32 arg4, s32 arg5) {
    s32 var_r28;
    u32 temp_r3;
    void *var_r30;

    if (arg5 != 0) {
        var_r28 = 0;
        if (arg4 > 1) {
            var_r30 = arg3;
            do {
                temp_r3 = NuAToI((*(s8 **)((s8 *)(var_r30) + (0))));
                if (temp_r3 <= 0x1FU) {
                    if (NuStrICmp((*(s8 **)((s8 *)(var_r30) + (4))), str_Bool_ON) == 0) {
                        lbl_8040B188 |= (u32) (1LL << temp_r3);
                    } else {
                        lbl_8040B188 &= ~(u32) (1LL << temp_r3);
                    }
                }
                var_r28 += 2;
                var_r30 += 8;
            } while ((s32) (var_r28 + 1) < arg4);
        }
    }
    return 1;
}

s32 Action_SetPlayType(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_ScriptScope_Global) == 0)
                *(s8 *)(*(u8 **)(object + 0xeec) + 0x7e6) = -1;
            else if (NuStrICmp(params[i], str_ScriptScope_Default) == 0)
                *(s8 *)(*(u8 **)(object + 0xeec) + 0x7e6) = 0;
            else if (NuStrICmp(params[i], str_ScriptDir_In) == 0)
                *(s8 *)(*(u8 **)(object + 0xeec) + 0x7e6) = 1;
            else if (NuStrICmp(params[i], str_ScriptParam_Pivot) == 0)
                *(s8 *)(*(u8 **)(object + 0xeec) + 0x7e6) = 2;
        }
    }
    return 1;
}

s32 Action_GoToCollectable(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 i;
    u8 *object;
    s32 target;

    if (packet == 0 || packet->owner == 0 || (object = packet->owner->object) == 0)
        return 1;
    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if (lbl_80408D2C == 0 || lbl_80408D2C(params[i], (u8 *)packet + 0xb0) == 0)
                *(f32 *)((u8 *)packet + 0x134) = AIParamToFloat(packet, params[i]);
        }
    }
    if ((target = *(s32 *)(object + 0x660)) != 0) {
        if (*(s32 *)(object + 0x664) == 0)
            AIMoveInstruction(packet, (void *)target, 0.0f, object + 0x66c, 1, 0.0f);
        else
            *(s32 *)(object + 0x660) = 0;
    }
    return 0;
}

s32 Action_DumpCollectables(void *sys, void *process, void *arg2) {
    void **temp_r5;
    void *temp_r5_2;

    if ((arg2 == NULL) || (temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50))), ((temp_r5 == NULL) != 0)) || (temp_r5_2 = *temp_r5, ((temp_r5_2 == NULL) != 0))) {
        return 1;
    }
    (*(s32 *)((s8 *)((*(void **)((s8 *)(temp_r5_2) + (0xEEC)))) + (0x140))) = 0;
    return 1;
}

s32 Action_SetCounterLocator(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 dexter = 0;
    u8 *object;
    s32 i;

    if (lbl_804093AC == 0x7b && firstTime != 0 && packet != 0 && packet->owner != 0
        && (object = (u8 *)packet->owner->object) != 0) {
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (NuStrICmp(params[i], str_CharacterName_Dexter) == 0)
                    dexter = 1;
            }
        }
        *(s32 *)(object + 0x39c) = GetCounterLocator(dexter);
    }
    return 1;
}

s32 Action_SetTableLocator(void *sys, void *process, void *arg2, char *param, s32 arg4, s32 arg5) {
    void **temp_r5;
    void *temp_r31;

    if (((s32) lbl_804093AC == 0x7B) && (arg5 != 0) && (arg2 != NULL)) {
        temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r5 != NULL) {
            temp_r31 = *temp_r5;
            if (temp_r31 != NULL) {
                (*(s32 *)((s8 *)(temp_r31) + (0x39C))) = GetTableLocator();
            }
        }
    }
    return 1;
}

s32 Action_CallDexter(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    if (lbl_804093AC == 0x7b && firstTime != 0 && packet != 0 && packet->owner != 0 && packet->owner->object != 0)
        CallDexter(packet->owner->object);
    return 1;
}

s32 Action_SetCircleDirection(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target;
    struct gameaiscript_440_s *f;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (target = (u8 *)packet->owner->object) != 0 &&
        firstTime != 0 && count != 0) {

        for (i = 0; i < count; i++) {
            f = (struct gameaiscript_440_s *)(target + 0x440);
            if (NuStrICmp(params[i], str_ScriptDir_Clockwise) == 0)
                f->clockwise = 1;
            else if (NuStrICmp(params[i], str_ScriptDir_AntiClockwise) == 0)
                f->clockwise = 0;
            else if (NuStrICmp(params[i], str_ScriptDir_Reverse) == 0)
                f->clockwise = !f->clockwise;
            else if (NuStrICmp(params[i], str_ScriptTarget_Random2) == 0) {
                if (fn_8000C038() > 0.5f)
                    f->clockwise = 1;
                else
                    f->clockwise = 0;
            }
        }
    }
    return 1;
}

s32 Action_PressSpecialButton(void *sys, void *process, void *arg2) {
    void **temp_r5;
    void *temp_r11;
    void *temp_r5_2;

    if ((arg2 == NULL) || (temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50))), ((temp_r5 == NULL) != 0)) || (temp_r5_2 = *temp_r5, ((temp_r5_2 == NULL) != 0))) {
        return 1;
    }
    temp_r11 = (*(void **)((s8 *)((*(void **)((s8 *)(temp_r5_2) + (0xEEC)))) + (0x61C)));
    (*(s32 *)((s8 *)(temp_r11) + (8))) = (s32) ((*(s32 *)((s8 *)(temp_r11) + (8))) | 0x80);
    return 1;
}

s32 Action_PressTagButton(void *sys, void *process, void *arg2) {
    void **temp_r5;
    void *temp_r11;
    void *temp_r5_2;

    if ((arg2 == NULL) || (temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50))), ((temp_r5 == NULL) != 0)) || (temp_r5_2 = *temp_r5, ((temp_r5_2 == NULL) != 0))) {
        return 1;
    }
    temp_r11 = (*(void **)((s8 *)((*(void **)((s8 *)(temp_r5_2) + (0xEEC)))) + (0x61C)));
    (*(s32 *)((s8 *)(temp_r11) + (8))) = (s32) ((*(s32 *)((s8 *)(temp_r11) + (8))) | 0x10);
    return 1;
}

s32 Action_PressActionButton(void *sys, void *process, void *arg2) {
    void **temp_r5;
    void *temp_r11;
    void *temp_r5_2;

    if ((arg2 == NULL) || (temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50))), ((temp_r5 == NULL) != 0)) || (temp_r5_2 = *temp_r5, ((temp_r5_2 == NULL) != 0))) {
        return 1;
    }
    temp_r11 = (*(void **)((s8 *)((*(void **)((s8 *)(temp_r5_2) + (0xEEC)))) + (0x61C)));
    (*(s32 *)((s8 *)(temp_r11) + (8))) = (s32) ((*(s32 *)((s8 *)(temp_r11) + (8))) | 0x40);
    (*(s32 *)((s8 *)(temp_r5_2) + (0xF24))) = (s32) ((*(s32 *)((s8 *)(temp_r5_2) + (0xF24))) | 0x08400000);
    return 1;
}

s32 Action_UseWeapon(void *sys, void *process, void *arg2) {
    void **temp_r5;
    void *temp_r5_2;

    if ((arg2 == NULL) || (temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50))), ((temp_r5 == NULL) != 0)) || (temp_r5_2 = *temp_r5, ((temp_r5_2 == NULL) != 0))) {
        return 1;
    }
    (*(s32 *)((s8 *)(temp_r5_2) + (0xF28))) = (s32) ((*(s32 *)((s8 *)(temp_r5_2) + (0xF28))) | 0x80000000);
    return 1;
}

s32 Action_PressJumpButton(void *sys, void *process, void *arg2) {
    void **temp_r5;
    void *temp_r11;
    void *temp_r5_2;

    if ((arg2 == NULL) || (temp_r5 = (*(void ***)((s8 *)(arg2) + (0x50))), ((temp_r5 == NULL) != 0)) || (temp_r5_2 = *temp_r5, ((temp_r5_2 == NULL) != 0))) {
        return 1;
    }
    temp_r11 = (*(void **)((s8 *)((*(void **)((s8 *)(temp_r5_2) + (0xEEC)))) + (0x61C)));
    (*(s32 *)((s8 *)(temp_r11) + (8))) = (s32) ((*(s32 *)((s8 *)(temp_r11) + (8))) | 0x20);
    return 1;
}

s32 Action_AddToSet(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;
    s32 set;

    if (firstTime != 0 && packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0) {
        for (i = 0; i < count; i++) {
            set = (s32)AIParamToFloat(packet, params[i]);
            if ((u32)set < 8)
                object[0x1082] |= 1LL << set;
        }
    }
    return 1;
}

s32 Action_SetControlSystem(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;
    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        object[0x351] = 0;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_ScriptBehavior_Rotational) == 0)
                object[0x351] = 1;
        }
    }
    return 1;
}

s32 Action_SetNearestSpline(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    char name[64];
    f32 best = 900.0f;
    u8 *bestSpline = 0;
    s32 looping = 0;
    u8 *o;
    u8 *sp;
    f32 *pt;
    f32 dx, dz, d;
    s32 i;

    if (packet == 0 || packet->owner == 0 || (o = packet->owner->object) == 0)
        return 1;
    for (i = 1; i < count; i++) {
        if (NuStrIStr(params[i], str_ScriptFlag_Looping) != 0)
            looping = 1;
    }
    for (i = 0; i <= 9; i++) {
        sprintf(name, str_Format_StringTwoDigits, params[0], i);
        sp = NuSplineFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), name);
        if (sp != 0) {
            pt = *(f32 **)(sp + 8);
            dx = *(f32 *)(o + 0x6c) - pt[0];
            dz = *(f32 *)(o + 0x74) - pt[2];
            d = dx * dx + dz * dz;
            if (d < best) {
                bestSpline = sp;
                best = d;
            }
        }
    }
    if (bestSpline != 0) {
        InitSplinePosition(o + 0x69c, bestSpline, looping, 0.0f);
        return 0;
    }
    return 1;
}

s32 Action_SetRandomSpline(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 looping = 0;
    u8 *object;
    void *spline;
    s32 n;
    s32 i;
    char name[64];

    if (packet != 0 && packet->owner != 0 && (object = (u8 *)packet->owner->object) != 0) {
        n = 0;
        for (i = 1; i < count; i++) {
            if (NuStrIStr(params[i], str_ScriptFlag_Looping) != 0)
                looping = 1;
        }
        for (i = 0; i <= 9; i++) {
            sprintf(name, str_Format_StringTwoDigits, params[0], i);
            if (NuSplineFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), name) != 0)
                n++;
        }
        n = n * fn_8000C038();
        sprintf(name, str_Format_StringTwoDigits, params[0], n);
        if ((spline = NuSplineFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), name)) != 0)
            goto found;
    }
    return 1;
found:
    InitSplinePosition(object + 0x69c, spline, looping, 0.0f);
    return 0;
}

s32 Action_SetZeroAcceleration(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 on = 1;
    u8 *target = 0;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        for (i = 0; i < count; i++) {
            if (NuStrIStr(params[i], str_PlayerID_Player1) != 0 || NuStrIStr(params[i], str_Entity_Player) != 0)
                target = lbl_80409004;
            else if (NuStrIStr(params[i], str_PlayerID_Player2) != 0)
                target = lbl_80409008;
            else if (NuStrIStr(params[i], str_Bool_FALSE) != 0)
                on = 0;
        }
        if (target != 0)
            ((struct gameaiscript_440_s *)(target + 0x440))->zeroAcceleration = on;
    }
    return 1;
}

s32 Action_BreakFormation(void *sys, void *process, void *arg2) {
    void *temp_r5;

    if (arg2 != NULL) {
        temp_r5 = (*(void **)((s8 *)(arg2) + (0xF0)));
        if (temp_r5 != NULL) {
            (*(s32 *)((s8 *)(temp_r5) + (0x50))) = (s32) ((*(s32 *)((s8 *)(temp_r5) + (0x50))) & 0xEFFFFFFF);
        }
    }
    return 1;
}

s32 Action_FormationMove(void *sys, void *process, void *arg2) {
    void *temp_r5;

    if (arg2 != NULL) {
        temp_r5 = (*(void **)((s8 *)(arg2) + (0xF0)));
        if (temp_r5 != NULL) {
            (*(s32 *)((s8 *)(temp_r5) + (0x50))) = (s32) ((*(s32 *)((s8 *)(temp_r5) + (0x50))) | 0x10000000);
        }
    }
    return 1;
}

s32 Action_SetFormationCommander(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    u8 *f;
    u8 *m;
    s16 s;
    s32 a;
    s32 b;

    if (packet != 0 && packet->owner != 0 && (object = (u8 *)packet->owner->object) != 0 &&
        (f = *(u8 **)((u8 *)packet + 0xf0)) != 0 && *((u8 *)packet + 0xf4) == f[7] - 1 &&
        (f[8] == 1 || (u8)(f[7] % f[8]) == 1)) {
        *(u32 *)((u8 *)packet + 0x1a0) |= 0x40;
        s = *(s16 *)(object + 0x1074);
        if (s == 2 || s == 0x40 || s == 0x41) {
            NewPlayerCharacter(object, 0x3f, *(s16 *)(object + 0x1074));
            m = *(u8 **)(object + 0x64);
            object[0x1085] = (*(u8 **)(m + 0x20))[0xc2];
            object[0x1084] = (*(u8 **)(m + 0x20))[0xc2];
        } else if (s == 0x65) {
            NewPlayerCharacter(object, 0x67, 0x65);
            m = *(u8 **)(object + 0x64);
            object[0x1085] = (*(u8 **)(m + 0x20))[0xc2];
            object[0x1084] = (*(u8 **)(m + 0x20))[0xc2];
        }
    }
    return 1;
}

s32 Action_RemoveThrownForceObjects(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 i;
    u8 *obj = lbl_8040AEFC;

    for (i = 0; i < lbl_80408888; i++, obj += 0x1f4) {
        if (*(s32 *)(obj + 0x128) < 0 && *(void **)(obj + 0x1a8) == (void *)PartKill_ForceThrow)
            KillPart(obj, 0);
    }
    return 1;
}

s32 Action_SetSpeed(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    if (packet != 0 && firstTime != 0) {
        *(f32 *)((u8 *)packet + 0x1bc) = 0.0f;
        if (count != 0 && NuStrICmp(params[0], str_ScriptScope_Default) != 0)
            *(f32 *)((u8 *)packet + 0x1bc) = AIParamToFloat(packet, params[0]);
    }
    return 1;
}

s32 Action_SetWalkSpeed(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(f32 *)(object + 0xf14) = 0.0f;
        if (count != 0 && NuStrICmp(params[0], str_ScriptScope_Default) != 0)
            *(f32 *)(object + 0xf14) = AIParamToFloat(packet, params[0]);
    }
    return 1;
}

s32 Action_SetHitPoints(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    s32 setMax = 1;
    s32 hp;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0)
            target = packet->owner->object;
        hp = *(u8 *)(*(u8 **)(*(u8 **)(target + 0x64) + 0x20) + 0xc2);
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            else if (NuStrICmp(params[i], str_ScriptFlag_DontSetMax) == 0)
                setMax = 0;
            else if (NuStrICmp(params[i], str_ScriptScope_Default) != 0)
                hp = AIParamToFloat(packet, params[i]);
        }
        if (target != 0) {
            if (setMax != 0)
                target[0x1084] = hp;
            target[0x1085] = hp;
        }
    }
    return 1;
}

s32 Action_ActivateTurret(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 on = 1;
    u8 *turret = 0;
    s32 i;

    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if (NuStrIStr(params[i], str_ScriptParam_Name) != 0) {
                i++;
                if (i < count)
                    turret = FindTurret(*(void **)((u8 *)lbl_80409410 + 0x578), params[i]);
            } else if (NuStrIStr(params[i], str_Bool_FALSE) != 0)
                on = 0;
        }
        if (turret != 0) {
            if (on != 0)
                *(u16 *)(turret + 0x6e) &= ~1;
            else
                *(u16 *)(turret + 0x6e) |= 1;
        }
    }
    return 1;
}

s32 Action_SetHoverPhase(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    u8 *ai;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = (u8 *)packet->owner->object) != 0 &&
        *(s16 *)(object + 0x1074) == 7) {
        if (firstTime != 0) {
            *((u8 *)packet + 0xb2) = 1;
            for (i = 0; i < count; i++) {
                if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                    *((u8 *)packet + 0xb2) = 0;
            }
        }
        if (*((u8 *)packet + 0xb2) != 0) {
            if ((ai = *(u8 **)(object + 0xeec))[0x7cb] == 1)
                goto done;
        } else if ((ai = *(u8 **)(object + 0xeec))[0x7cb] != 1)
            goto done;
        goto set;
    }
done:
    return 1;
    do {
set:
        *(u32 *)(*(u8 **)(ai + 0x61c) + 8) |= 0x20;
    } while (0);
    return 0;
}

s32 Action_UseCurrentSpeed(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 snap = 0;
    u8 *object;
    char *p;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = (u8 *)packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0xf24) |= 0x400;
        *(f32 *)(object + 0xf04) = 1.0f;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                *(u32 *)(object + 0xf24) &= ~0x400;
            else if ((p = NuStrIStr(params[i], str_ScriptParam_Multiplier)) != 0)
                *(f32 *)(object + 0xf04) = AIParamToFloat(packet, p + 11);
            else if (NuStrICmp(params[i], str_ScriptParam_SnapToSpeed) == 0)
                snap = 1;
        }
        if ((*(u32 *)(object + 0xf24) & 0x4400) == 0x400) {
            *(u32 *)(object + 0xf24) |= 0x4000;
            if (snap == 0)
                return 1;
            ComplexSockPosition(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), object + 0x6c, (s8)object[0x601],
                *(s16 *)(object + 0x602), object + 0x600);
            ComplexSockAngles(*(u8 **)(object + 0xeec) + 0x14c);
        }
        if (snap != 0)
            CurrentStart(object, 1, 1);
    }
    return 1;
}

s32 Action_SetDefaultMovementRange(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 i;

    if (firstTime != 0) {
        for (i = 0; i < count; i++)
            lbl_8040900C = AIParamToFloat(process, params[i]);
    }
    return 1;
}

s32 Action_SetGravityHeight(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;
    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        f32 height = 3.4028234663852886e+38f;
        *(u32 *)(object + 0xf28) &= ~0x20000000;
        *(f32 *)(object + 0x1058) = height;
        for (i = 0; i < count; i++)
            *(f32 *)(object + 0x1058) = AIParamToFloat(process, params[i]);
    }
    return 1;
}

s32 Action_ApplyGravity(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;
    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0xf28) &= ~0x20000000;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                *(u32 *)(object + 0xf28) |= 0x20000000;
        }
    }
    return 1;
}

s32 Action_IgnoreShoveSystem(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0xf28) |= 0x10000000;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                *(u32 *)(object + 0xf28) &= ~0x10000000;
        }
    }
    return 1;
}

s32 Action_CannotBeSeen(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0xf28) |= 0x08000000;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                *(u32 *)(object + 0xf28) &= ~0x08000000;
        }
    }
    return 1;
}

s32 Action_SetVisibility(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 on = 1;
    u8 special[0xc];
    char *p;
    s32 i;

    if (firstTime != 0) {
        memset(special, 0, sizeof(special));
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Name)) != 0)
                NuSpecialFind(*(void **)((u8 *)lbl_80409410 + 0x1c0), special, p + 5, 1);
            else if (NuStrIStr(params[i], str_Bool_FALSE) != 0)
                on = 0;
        }
        if (NuSpecialExists(special) != 0)
            NuSpecialSetVisibility(special, on);
    }
    return 1;
}

s32 Action_EnableSock(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 enable = 1;
    s32 ix = -1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_IX)) != 0)
                ix = AIParamToFloat(packet, p + 3);
            else if (NuStrIStr(params[i], str_Bool_FALSE) != 0)
                enable = 0;
        }
        if (enable != 0)
            fn_8009CB88(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), ix);
        else
            fn_8009CBC4(*(s32 *)((u8 *)lbl_80409410 + 0x2dc), ix);
    }
    return 1;
}

#define AIParamToFloat ((f32 (*)(s32, s32))AIParamToFloat)
s32 JudderGameCamera(f32, s32 *, s32, s32);
#define NuStrIStr ((s32 (*)(s32, s32 *))NuStrIStr)

s32 Action_JudderGameCamera(s32 pad0, s32 pad1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 var_r28;
    f32 var_f31;
    s32 temp_r3;
    s32 var_r29;
    s32 var_r31;

    var_f31 = 0.10000000149011612f;
    var_r28 = 0;
    if (arg5 != 0) {
        for (var_r29 = 0; var_r29 < arg4; var_r29++) {
            var_r31 = var_r29 * 4;
            if (NuStrIStr(*(s32 *)(var_r31 + arg3), str_ScriptParam_AxisX) != 0) {
                var_r28 = 0;
            } else if (NuStrIStr(*(s32 *)(var_r31 + arg3), str_ScriptParam_AxisY) != 0) {
                var_r28 = 1;
            } else if (NuStrIStr(*(s32 *)(var_r31 + arg3), str_ScriptParam_AxisZ) != 0) {
                var_r28 = 2;
            } else {
                temp_r3 = NuStrIStr(*(s32 *)(var_r31 + arg3), str_ScriptParam_Time);
                if (temp_r3 != 0) {
                    var_f31 = AIParamToFloat(arg2, temp_r3 + 5);
                }
            }
        }
        JudderGameCamera(var_f31, MenuHeader, var_r28, 0);
    }
    return 1;
}
#undef AIParamToFloat
#undef NuStrIStr

s32 Action_CameraShake(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    f32 mul = 1.0f;
    f32 duration = 0.0f;
    f32 speed = mul;
    char *p;
    s32 i;

    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Mul)) != 0)
                mul = AIParamToFloat(packet, p + 4);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_TimeEq)) != 0)
                duration = AIParamToFloat(packet, p + 5);
            else if ((p = NuStrIStr(params[i], str_ScriptParam_SpeedEq)) != 0)
                speed = AIParamToFloat(packet, p + 6);
        }
        NewGameCameraShake(MenuHeader, mul, duration, speed);
    }
    return 1;
}

s32 Action_ResetGameCamera(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime)
{
    if (firstTime != 0) {
        ResetGameCamera(MenuHeader);
    }
    return 1;
}

s32 Action_PlayCutScene(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    char *name = 0;
    char *p;
    s32 i;

    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Name)) != 0)
                name = p + 5;
        }
        if (name != 0 && FindCutScene(name) != -1)
            NewCutScene();
    }
    return 1;
}

s32 Action_SetLevelPath(u8 *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    char *name = 0;
    char *p;
    s32 i;
    u8 *player;

    if (firstTime != 0 && *(u8 **)(sys + 0xc) != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Name)) != 0)
                name = p + 5;
        }
        if (AISysSetLevelPath(sys, name) != 0) {
            for (i = 0; i < 8; i++) {
                player = gPlayer1Pointer[i];
                if (player != 0 && *(s32 *)(player + 0x20c) < 0) {
                    AISysCharacterSetPath(player + 0x2a0, *(s32 *)(*(u8 **)(sys + 0xc) + 8));
                    AISysGetCharacterPathPos(*(s32 *)((u8 *)lbl_80409410 + 0x2e8), player, player + 0x2a0, 0xff, player[0x285]);
                }
            }
        }
    }
    return 1;
}

s32 Action_SetHint(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 id = -1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_ID)) != 0)
                id = AIParamToFloat(packet, p + 3);
        }
        SetHint(id, 0);
    }
    return 1;
}

s32 Action_SetHintComplete(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 id = -1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_ID)) != 0)
                id = AIParamToFloat(packet, p + 3);
        }
        SetHintComplete(id);
    }
    return 1;
}

s32 Action_CancelHint(void) {
    CancelHint();
    return 1;
}

s32 Action_SetPath(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *path = *(u8 **)((u8 *)sys + 0xc);
    char *p;
    s32 i;
    s32 j;

    if (firstTime != 0 && path != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], lbl_801AD810)) != 0) {
                p += 5;
                for (j = 0; j < path[0]; j++) {
                    if (NuStrICmp((*(char ***)(path + 4))[j], p) == 0)
                        break;
                }
            }
        }
    }
    return 1;
}

s32 Action_SetAnimation(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 anim = -1;
    u8 *object;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        if (count == 1)
            anim = FindAnimIX(*(s32 *)(object + 0x64), params[0]);
        if (anim != -1)
            ResetAnimPacket(object + 8, anim);
    }
    return 1;
}

s32 Action_AnimTimeRandom(void *sys, void *process, void *arg2) {
    void **temp_r4;
    void *temp_r4_2;

    if (arg2 != NULL) {
        temp_r4 = (*(void ***)((s8 *)(arg2) + (0x50)));
        if (temp_r4 != NULL) {
            temp_r4_2 = *temp_r4;
            if (temp_r4_2 != NULL) {
                SetAnimTimeRandom((*(s32 *)((s8 *)(temp_r4_2) + (0x60))), temp_r4_2 + 8);
            }
        }
    }
    return 1;
}

s32 Action_LockDoor(void *sys, void *process, void *packet, s32 *arg3, s32 arg4, s32 arg5) {
    if ((arg5 != 0) && (arg4 != 0)) {
        LockDoor(*arg3, 0);
    }
    return 1;
}

s32 Action_UnLockDoor(void *sys, void *process, void *packet, s32 *arg3, s32 arg4, s32 arg5) {
    if ((arg5 != 0) && (arg4 != 0)) {
        UnLockDoor(*arg3, 0);
    }
    return 1;
}

s32 Action_CloseDoor(void *sys, void *process, void *packet, s32 *arg3, s32 arg4, s32 arg5) {
    if ((arg5 != 0) && (arg4 != 0)) {
        CloseDoorObstacle(*arg3, 0);
    }
    return 1;
}

s32 Action_OpenDoor(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 i;
    char *door = 0;
    s32 instant = 0;

    if (firstTime != 0 && count != 0) {
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], lbl_801AD820) == 0)
                instant = 1;
            else
                door = params[i];
        }
        if (door != 0)
            OpenDoorObstacle(door, 0, 1, instant, 0.0f);
    }
    return 1;
}

s32 Action_DoorSetStayOpen(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    char *name = 0;
    s32 on = 1;
    u8 *obstacle;
    s32 i;

    if (firstTime != 0 && count != 0) {
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                on = 0;
            else
                name = params[i];
        }
        if ((obstacle = ((u8 *(*)(void *, char *))FindObstacle)(lbl_80409410, name)) != 0) {
            if (on != 0) {
                ((struct gameaiscript_obs18_s *)(obstacle + 0x18))->stayOpen = 1;
            } else {
                ((struct gameaiscript_obs18_s *)(obstacle + 0x18))->stayOpen = 0;
                ((struct gameaiscript_obs18_s *)(obstacle + 0x18))->unk1a = 0;
            }
        }
    }
    return 1;
}

#define FindObstacle ((void *(*)(void *, char *))FindObstacle)

s32 Action_SetDoorFinished(void *sys, void *process, void *packet, char **params, s32 count, s32 firstTime, f32 time)
{
    s32 set = 1;
    char *name = 0;
    u8 *obs = 0;
    s32 i;

    if (firstTime != 0 && count != 0) {
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_FALSE) == 0) {
                set = 0;
            } else {
                name = params[i];
            }
        }
        if (name != 0) {
            obs = (u8 *)FindObstacle(lbl_80409410, name);
            if (obs != 0) {
                if (set != 0) {
                    *(u32 *)(obs + 0x18) |= 0x20;
                } else {
                    *(u32 *)(obs + 0x18) &= ~0x20;
                }
            }
        }
    }
    return 1;
}
#undef FindObstacle

s32 Action_ActivateGadget(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    void *obstacle = 0;
    s32 i;

    if (firstTime != 0 && count != 0) {
        for (i = 0; i < count; i++)
            obstacle = ((void *(*)(void *, char *))FindObstacle)(lbl_80409410, params[i]);
        if (obstacle != 0)
            fn_80107A6C(obstacle, 0);
    }
    return 1;
}

s32 Action_SetObstacleChainPhase(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 phase = -1;
    u8 *obstacle = 0;
    char *p;
    s32 chain;
    s32 i;

    if (firstTime != 0 && count != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], lbl_801AD82C)) != 0)
                phase = AIParamToFloat(packet, p + 6);
            else
                obstacle = ((u8 *(*)(void *, char *))FindObstacle)(lbl_80409410, params[i]);
        }
        if (obstacle != 0 && (chain = (s8)obstacle[0x71]) != -1)
            SetObstacleChainPhase(lbl_80409410, chain, phase - 1, 0);
    }
    return 1;
}

s32 Action_EndLoopingAnimation(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    char *name = 0;
    void *obstacle;
    s32 i;

    if (firstTime != 0 && count != 0) {
        for (i = 0; i < count; i++)
            name = params[i];
        if (name != 0 && (obstacle = ((void *(*)(void *, char *))FindObstacle)(lbl_80409410, name)) != 0)
            FreeObstacleChainAnims(obstacle, 0, 0);
    }
    return 1;
}

s32 Action_CanOpenDoors(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0x105c) |= 1;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], lbl_801AD834) == 0)
                *(u32 *)(object + 0x105c) |= 1;
            else if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                *(u32 *)(object + 0x105c) &= ~1;
        }
    }
    return 1;
}

s32 Action_CanShootOffScreen(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0x105c) |= 4;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], lbl_801AD834) == 0)
                *(u32 *)(object + 0x105c) |= 4;
            else if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                *(u32 *)(object + 0x105c) &= ~4;
        }
    }
    return 1;
}

s32 Action_CanCollectCoins(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0x105c) |= 2;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], lbl_801AD834) == 0)
                *(u32 *)(object + 0x105c) |= 2;
            else if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                *(u32 *)(object + 0x105c) &= ~2;
        }
    }
    return 1;
}

s32 Action_KeepWeaponOut(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    s32 on = 1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0)
            target = packet->owner->object;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                    on = 0;
                else if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                    target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            }
        }
        if (target != 0)
            ((struct gameaiscript_f24_s *)(target + 0xf24))->keepWeaponOut = on;
    }
    return 1;
}

s32 Action_SnapWeaponOut(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    s32 side = -1;
    s32 on = 1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0)
            target = (u8 *)packet->owner->object;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                    target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
                else if ((p = NuStrIStr(params[i], lbl_801AD83C)) != 0)
                    side = NuStrICmp(p + 9, lbl_801AD834) == 0;
                else if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                    on = 0;
            }
        }
        if (target != 0) {
            if (on != 0) {
                (*(u8 **)(target + 0xeec))[0x7b4] = 1;
                *(f32 *)(*(u8 **)(target + 0xeec) + 0x6bc) = 1.0f;
                if (side != -1)
                    ((struct gameaiscript_f24_s *)(target + 0xf24))->keepWeaponOut = side;
            } else {
                (*(u8 **)(target + 0xeec))[0x7b4] = on;
                *(f32 *)(*(u8 **)(target + 0xeec) + 0x6bc) = 0.0f;
                ((struct gameaiscript_f24_s *)(target + 0xf24))->keepWeaponOut = 0;
            }
        }
    }
    return 1;
}

s32 Action_ResetContext(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0)
            target = packet->owner->object;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                    target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            }
        }
        if (target != 0) {
            ClearPlayerContext(target);
            ResetPlayerContexts(*(void **)(target + 0xeec));
        }
    }
    return 1;
}

s32 Action_PrefersPlayers(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;
    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0) {
        *(u32 *)(object + 0xf28) |= 0x40000000;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                    *(u32 *)(object + 0xf28) &= ~0x40000000;
            }
        }
    }
    return 1;
}

s32 Action_SetBoltsDontGetDeflectedBack(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;
    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0) {
        *(u32 *)(object + 0xf28) |= 0x2000000;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                    *(u32 *)(object + 0xf28) &= ~0x2000000;
            }
        }
    }
    return 1;
}

s32 Action_AttackButtonMash(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;

    if (packet != 0 && packet->owner != 0 && (object = (u8 *)packet->owner->object) != 0) {
        ((struct gameaiscript_f24_s *)(object + 0xf24))->buttonMash = 1;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                    ((struct gameaiscript_f24_s *)(object + 0xf24))->buttonMash = 0;
            }
        }
    }
    return 1;
}

s32 Action_CanShootObstructions(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;
    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0) {
        *(u32 *)(object + 0xf24) |= 0x1;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                    *(u32 *)(object + 0xf24) &= ~0x1;
            }
        }
    }
    return 1;
}

s32 Action_CanHitForceObjects(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    s32 i;
    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0) {
        *(u32 *)(object + 0xf24) |= 0x2000000;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                    *(u32 *)(object + 0xf24) &= ~0x2000000;
            }
        }
    }
    return 1;
}

s32 Action_SetTaggable(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    void *tagger = 0;
    s32 off = 0;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                    target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
                else if ((p = NuStrIStr(params[i], lbl_801AD848)) != 0)
                    tagger = (void *)GetNamedGameObject(sys, p + 7, 0);
                else if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                    off = 1;
            }
            if (target != 0) {
                if (off != 0 && (*(u32 *)(target + 0x20c) & 0x01000000)) {
                    if (TagCharacter(target, tagger) == 0)
                        off = 0;
                    fn_800ABCC8();
                }
                ((struct gameaiscript_f24_s *)(target + 0xf24))->notTaggable = off;
            }
        }
    }
    return 1;
}

s32 Action_CannotDropIn(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    s32 cannot = 0;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                    target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
                else if ((p = NuStrIStr(params[i], lbl_801AD848)) != 0)
                    GetNamedGameObject(sys, p + 7, 0);
                else if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                    cannot = 1;
            }
            if (target != 0)
                ((struct gameaiscript_f24_s *)(target + 0xf24))->cannotDropIn = cannot;
        }
    }
    return 1;
}

s32 Action_CanAttack(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *target = 0;
    s32 on = 1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                target = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            else if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                on = 1;
        }
        if (target != 0)
            ((struct gameaiscript_f24_s *)(target + 0xf24))->canAttack = on;
    }
    return 1;
}

s32 Action_TakeDamage(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    void *target = 0;
    void *source = 0;
    s32 amount = 1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                    target = (void *)GetNamedGameObject(sys, p + 10, 0);
                else if ((p = NuStrIStr(params[i], lbl_801AD850)) != 0)
                    source = (void *)GetNamedGameObject(sys, p + 7, 0);
                else if ((p = NuStrIStr(params[i], lbl_801AD858)) != 0)
                    amount = AIParamToFloat(packet, p + 7);
            }
            if (target != 0)
                ObjHitObj(source, target, amount);
        }
    }
    return 1;
}

s32 Action_TagCharacter(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    void *target = 0;
    void *tagger = 0;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                    target = (void *)GetNamedGameObject(sys, p + 10, 0);
                else if ((p = NuStrIStr(params[i], lbl_801AD848)) != 0)
                    tagger = (void *)GetNamedGameObject(sys, p + 7, 0);
            }
            if (target != 0) {
                TagCharacter(target, tagger);
                fn_800ABCC8();
            }
        }
    }
    return 1;
}

s32 Action_DeflectPlayersPart(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    s32 i;
    u8 *object;

    if (packet != 0 && packet->owner != 0 && (object = packet->owner->object) != 0 && firstTime != 0) {
        *(u32 *)(object + 0xf28) |= 0x80000;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                    *(u32 *)(object + 0xf28) &= ~0x80000;
            }
        }
    }
    return 1;
}

s32 Action_DontRaycastLOS(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *obj;
    s32 i;

    if (firstTime != 0 && (obj = *(u8 **)((u8 *)lbl_80409410 + 0x2e0)) != 0) {
        *(u32 *)(obj + 0x210) |= 0x80000000;
        for (i = 0; i < count; i++) {
            if (NuStrICmp(params[i], str_Bool_False) == 0)
                *(u32 *)(*(u8 **)((u8 *)lbl_80409410 + 0x2e0) + 0x210) &= 0x7fffffff;
        }
    }
    return 1;
}

s32 Action_SetForceBack(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    f32 force = 1.5f;
    void *target = 0;
    s32 enable = 1;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            target = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                target = (void *)GetNamedGameObject(sys, p + 10, 0);
            else if ((p = NuStrIStr(params[i], lbl_801AD9F4)) != 0)
                force = AIParamToFloat(packet, p + 7);
            else if (NuStrICmp(params[i], str_Bool_FALSE) == 0)
                enable = 0;
        }
        if (enable != 0) {
            if (target != 0)
                SetForceBack(target, force);
        } else {
            fn_80103F64();
        }
    }
    return 1;
}

s32 Action_SetForceLightningTarget(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *source = 0;
    void *target = 0;
    char *p;
    s32 i;

    if (firstTime != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->object != 0)
            source = packet->owner->object;
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                source = (u8 *)GetNamedGameObject(sys, p + 10, 0);
            else if ((p = NuStrIStr(params[i], lbl_801AD9FC)) != 0)
                target = (void *)GetNamedGameObject(sys, p + 7, 0);
        }
        if (source != 0 && target != 0)
            *(void **)(*(u8 **)(source + 0xeec) + 0x654) = target;
    }
    return 1;
}

s32 Action_FaceCamera(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    u8 *object;
    u8 *m;
    s32 i;
    f32 t;
    f32 z;

    if (packet != 0 && packet->owner != 0 && (object = (u8 *)packet->owner->object) != 0) {
        if (firstTime != 0) {
            for (i = 0; i < count; i++) {
                if (NuStrICmp(lbl_801ADA04, params[i]) == 0)
                    *((u8 *)packet + 0xb2) = 1;
                else
                    *(f32 *)((u8 *)process + 0x40) = AIParamToFloat(process, params[i]);
            }
        }
        if ((m = NuCameraGetViewMtx()) != 0) {
            *(u8 **)((u8 *)packet + 0x19c) = m + 0x30;
            if (*((u8 *)packet + 0xb2) != 0)
                SetHeadTarget(object, *(s32 *)(object + 0x43c), 4, 1.0f, 0.0f, 0.0f);
        }
        t = *(f32 *)((u8 *)process + 0x40);
        z = 0.0f;
        if (t > z) {
            t -= time;
            *(f32 *)((u8 *)process + 0x40) = t;
            if (t <= z)
                *(f32 *)((u8 *)process + 0x40) = z;
            else
                goto fail;
        } else
            goto fail;
    }
done:
    return 1;
fail:
    return 0;
}

s32 Action_FaceCharacter(void *sys, void *process, struct gameaiscript_packet_s *packet,
    char **params, s32 count, s32 firstTime, f32 time)
{
    char *p;
    s32 i;
    f32 t;
    f32 z;

    if (firstTime != 0) {
        for (i = 0; i < count; i++) {
            if ((p = NuStrIStr(params[i], str_ScriptParam_Character)) != 0)
                *(s32 *)((u8 *)packet + 0xb4) = GetNamedGameObject(sys, p + 10, 0);
        }
    }
    if (packet != 0 && *(s32 *)((u8 *)packet + 0xb4) != 0)
        *(s32 *)((u8 *)packet + 0x19c) = *(s32 *)((u8 *)packet + 0xb4) + 0x6c;
    t = *(f32 *)((u8 *)process + 0x40);
    z = 0.0f;
    if (t > z) {
        t -= time;
        *(f32 *)((u8 *)process + 0x40) = t;
        if (t <= z) {
            *(f32 *)((u8 *)process + 0x40) = z;
            return 1;
        }
    }
    return 0;
}

/* Retail's last gameaiscript function: its pool sits right before pickups' VuMath.h copy. */
struct FpMoveView {
    u8 pad0[0x9c];
    f32 field9c;
    u8 padA0[0x6c];
    f32 field10c[3];
    u8 pad118[0xc];
    f32 field124[3];
};

#define AI (*(struct FpMoveView **)(*(u8 **)(sys + 0x1380) + 4))
s32 Action_GameFollowPlayer(u8 *sys, void *processor, u8 *packet, s32 *params, s32 count, s32 firstTime)
{
    s32 i;
    u8 *target;
    if (!packet || !sys || !*(void **)(sys + 0x1380))
        return 1;
    if (firstTime) {
        for (i = 0; i < count; i++) {
            if (lbl_80408D2C && lbl_80408D2C((char *)params[i], packet + 0xb0))
                continue;
            *(f32 *)(packet + 0x134) = AIParamToFloat(processor, (char *)params[i]);
        }
    }
    if (*(u8 **)(sys + 0x1380)) {
        if (*(s8 *)(*(u8 **)(packet + 0x50) + 0x284) != -1 && lbl_804099B0 > 0.0f) {
            AIMoveInstruction(packet, &AI->field124, AI->field9c, &AI->field10c, 1, 0.01f);
        } else {
            AIMoveInstruction(packet, &AI->field124, AI->field9c, &AI->field10c, 1, *(f32 *)(packet + 0x134));
        }
    }
    return 0;
}

/* Retail .rodata 0x801AEC0C (trailing zero word). */
static const u32 unk_801AEC0C[1] __attribute__((section(".rodata"))) = {0};

#undef AI
