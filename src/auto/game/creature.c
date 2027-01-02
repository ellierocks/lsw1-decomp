#include "game/creature.h"

#include "game/levels.h"

#include "lsw/aiscript.h"
#include "lsw/anims.h"
#include "lsw/contexts.h"
#include "lsw/gametypes.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/creature.h"
#include "lsw/effects.h"
#include "lsw/game.h"
#include "lsw/game_obj.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/nudlisttypes.h"
#include "lsw/numath.h"
#include "lsw/nutexanm.h"
#include "lsw/pad_buttons.h"

extern s32 lbl_8040B058;

extern struct NUGAMEOBJECT_s* lbl_80409430;

extern s32 lbl_8040912C;

int GameDrawCharacterModel(CHARACTERMODEL_s *model, ANIMPACKET_s *packet, NUMTX *mtx, NUMTX *shadow, NUMTX *mirror,
    NUMTX *locators, GameObject_s *creature, int mask);

extern void DrawParaphernalia(struct NUGAMEOBJECT_s*);

void GameSetMusicVolume(void *);

void GameSetSoundVolume(void *);

extern char lbl_803E0298[];

extern s32 lbl_8040AFC8;

extern s32 lbl_8040AFCC;

struct CRLEVEL_s {
    char pad0[8];
    s32 count;
    char padC[0xC];
    void *sets;
    s16 *unk1C;
    char *defs;
};

extern struct CRLEVEL_s *lbl_80408DF0;

struct CRANIMSET_s {
    char pad0[4];
    void *hgobj;
    void **mtx;
    void **anims;
    char pad10[0x44];
};

struct CRROOTDATA_s {
    char pad0[0x270];
    f32 pos[3];
    char pad27C[0x20];
};

void StoreInitialOffsetRootFn();

void NuHGobjEvalAnim2Root(void *hgobj, void *anim, f32 time, s32 njanims, void *janim, void *mtx_array, void *rootfn, void *rootdata);

extern u8 NuTimeBar_DefaultColours[];

extern u8 lbl_801D53C8[];

extern s32 lbl_8040B044;

static inline s32 creatureHasCharacter(s32 id)
{
    u8 *p = NuTimeBar_DefaultColours;
    while (*p != 255) {
        if (*p == id) {
            return 1;
        }
        p++;
    }
    return 0;
}

extern s32 lbl_80409074[];

extern s32 lbl_8040AFB8;

/* Local views preserve base-plus-member addressing; array extents are unknown. */
struct NUCHARACTERBITS_s {
    char pad0[0x1D8];
    u32 bits[0];
};

static inline s32 creatureCharacterIndex(s32 id)
{
    u8 *p = lbl_801D53C8;
    s32 i = 0;
    while (*p != 255) {
        if (*p == id) {
            return i;
        }
        p += 12;
        i++;
    }
    return -1;
}

struct NULEVELAVAILABILITY_s {
    char pad0[0x111];
    struct {
        u8 available;
        char pad1[7];
    } levels[0];
};

s32 CollectIndex(s32);

s32 EpisodeComplete(s32);

struct NUCHARACTERAVAILABILITY_s {
    char pad0[0x1EC];
    u32 bits[0];
};

s32 APILoadCharacterModels(s32, s32, s32 *, s32 *, s32);

s32 (*NuDebugMsgProlog(const char *, s32))();

extern s32 lbl_80408F6C;

extern s32 lbl_80408F70;

extern s32 lbl_80408F7C;

extern s32 lbl_80408F80;

s32 rtlDynamicAlloc();

void rtlDynamicSetType(s32, s32);

void rtlDynamicSetRadii(s32, f32, f32);

void rtlDynamicSetColours(s32, f32 *, s32);

extern struct NUGAMEOBJECT_s *gPlayer1Pointer[];

extern f32 lbl_802DA01C[];

u64 __lshrdi3();

void AddToAIGroup(void *, void *);

s32 CreateAIGroup(void *, u8, f32, f32, f32);

GameObject_s *AddCreature(int kind, int is_player);

extern f32 lbl_8019FB9C[];

extern s32 lbl_80408FB4;

s32 qrand(void);

extern f32 lbl_80408E9C;

void fn_800A5A3C(char *obj);

static inline void creatureResetTimer(char *obj)
{
    *(s16 *)(obj + 0x50) = 1;
    *(f32 *)(obj + 0x24) = 0.0f;
    *(f32 *)(obj + 0x28) = (f32)qrand() * 1.5259022e-05f * 7.0f + 8.0f;
    *(f32 *)(obj + 0x20) = 0.0f;
}

void ResetPlayerContexts(void *);

void ResetForceGlow(void *);

struct CRVEC_s { f32 x, y, z; };

extern struct CRVEC_s lbl_801D5964;

extern f32 lbl_8040902C;

void ResetAnimPacket(void *, s32);

void SetAnimTimeRandom(void *, void *);

void SetGameObjectCharacterData(void *);

void ResetCharacterIdle(void *, s32);

struct CRPKT_s {
    char pad0[0x144];
    f32 f144;
    char pad148[0x6F8 - 0x148];
    f32 f6F8;
    char pad6FC[0x764 - 0x6FC];
    f32 f764;
    char pad768[0x7DD - 0x768];
    u8 b7DD;
    char pad7DE[0x7E6 - 0x7DE];
    u8 b7E6;
};

void ComplexSockPosition(void *, void *, s32, s32, void *);

extern void *memset();

extern struct NUGAMEOBJECT_s *gPlayer1Pointer[];

void fn_8000DCE0(void *, void *);

void fn_8001AF60(s32);

void fn_8001AF70(void);

s32 Draw3DObjectMtx(s32, void *);

s32 fn_800CF9D8(void *, s32, void *, f32);

extern s32 lbl_803E04B4[];

struct CRCHARMODEL_s {
    char pad0[0x14];
    void *parts[1];
};

struct CRMTX_s {
    f32 m[4][4];
};

struct CRPKT_AA178_s {
    char pad0[0x194];
    struct {
        f32 r[3][4];
        struct CRVEC_s pos;
        f32 w;
    } mats[1];
};

s32 APICharacterLoaded(s32);

s32 fn_8009D158(void);

void fn_8009D160(void *, s32, s32, s32);

s32 GetMenuID(void);

void LoadSingleCharacter(void);

extern s32 gDebugLevelStreamingEnabled;

extern s32 lbl_80408DF4;

extern s32 lbl_80408FD4;

extern s32 lbl_8040907C;

extern s32 lbl_80409080;

extern f32 lbl_8040B020;

void fn_8000D134(void *, void *, void *);

void NuSpecialDrawAt(void *, void *);

s32 NuSpecialExists(void *);

s32 AnimPlaying(void *, s32, s32, s32);

void DrawWeapons(GameObject_s *creature, int mirrored);

void DrawForceGlowSprite(void *, s32, f32, f32);

extern u8 lbl_801D59C6[];

extern f32 lbl_80409808;

struct CRGAME774_s {
    char pad0[0x774];
    struct {
        void *p;
        char pad4[0xC];
    } entries[1];
};

#define IS_CAPE_ANIM(a) ((s16)(a) == 0x11 || (s16)(a) == 0x4E || (s16)(a) == 0x5D || (s16)(a) == 0x4F || (s16)(a) == 0x29)

static inline void drawExtra100(struct NUGAMEOBJECT_s *arg0, s32 arg1)
{
    if (*(s16 *)((char *)arg0 + 0x1074) != 0x71 || (s8)arg0->unk1081[4] > 1) {
        struct CRMTX_s mtx;
        struct CRMTX_s mtx2;
        s8 idx = *(s8 *)((char *)arg0->characterData->config + 0xDE);
        if (idx != -1 && ((struct CRCHARMODEL_s *)arg0->characterModel)->parts[idx] != NULL) {
            mtx = *(struct CRMTX_s *)((char *)arg0->playerPacket + (idx << 6) + 0x194);
            Draw3DObjectMtx(0x100, &mtx);
            if (arg1 != 0) {
                fn_800CF9D8(&mtx, (u8)arg0->unk1064[0x1B], &mtx2, *(f32 *)((char *)arg0 + 0x1040));
                fn_8001AF60(0);
                Draw3DObjectMtx(0x100, &mtx2);
                fn_8001AF70();
            }
        }
    }
}

f32 NuSinApprox(s32);

s32 InModelList(s32, s32, s32 *);

void DrawPlayerIcon(s32, f32, s32, f32, s32, f32, f32, f32, f32);

struct CRPOS2_s {
    f32 x;
    f32 y;
};

extern struct CRPOS2_s lbl_803E808C[];

extern f32 lbl_803E8394[];

extern f32 lbl_80408F00;

extern f32 lbl_80409064;

extern f32 lbl_80409068;

extern s32 lbl_80409070;

extern f32 lbl_804094D8;

u8 NuPortalClipTest(void *, void *, f32, s16);

s16 NuPortalWhichRoom(void *, void *);

void fn_8000E250(void *, s32);

void fn_8000E318(void *, s32);

void fn_8000E3C0(void *, s32);

void fn_8000E498(void *, s32);

void fn_8000E540(void *, s32);

void fn_8000E608(void *, s32);

extern f32 lbl_8040904C;

struct creature_vec_s {
    f32 x, y, z;
};

struct CreatureF28Bits {
    u32 pad0 : 13;
    u32 bit18 : 1;
    u32 pad1 : 18;
};

typedef struct { s32 v[6]; } CreatureTbl6;

typedef struct { s32 v[8]; } CreatureTbl8;

typedef struct { s32 v[3]; } CreatureTbl3;

typedef struct { s32 v[2]; } CreatureTbl2;

struct cr_char_data_s {
    u8 pad0[0xC0];
    u16 unkC0;
    u8 padC2[0x22];
    u8 unkE4;
    u8 padE5[7];
};

struct cr_char_entry_s {
    s32 unk0;
    u8 pad4[0x10];
    void *unk14;
    void *unk18;
    u8 pad1C[4];
    struct cr_char_data_s *unk20;
    u8 pad24[0x24];
};

extern void Move_DEFAULT(void);

extern void Animate_DEFAULT(void);

extern struct cr_char_data_s lbl_801D2CE4;

extern struct cr_char_entry_s lbl_801D2DD0[];

extern struct cr_char_data_s lbl_803E05F0[];

static inline void fn_800A2100_get_saber_info(s32 idx, s32 *a, s32 *b)
{
    switch (idx) {
    case 0x03:
    case 0x0F:
    case 0x6D:
    case 0x70:
        *a = 1;
        *b = 0xEC;
        break;
    case 0x04:
    case 0x05:
    case 0x0D:
    case 0x5B:
    case 0x5C:
    case 0x61:
    case 0x6E:
    case 0x6F:
        *a = 2;
        *b = 0xF0;
        break;
    case 0x75:
        *a = 2;
        *b = 0xF0;
        break;
    case 0x06:
    case 0x08:
    case 0x0E:
    case 0x4A:
    case 0x4E:
        *a = 0;
        *b = 0xEE;
        break;
    case 0x23:
    case 0x53:
    case 0x71:
        *a = 3;
        *b = 0xF2;
        break;
    default:
        *a = -1;
        *b = -1;
        break;
    }
}

struct cr_vec3_s {
    f32 x;
    f32 y;
    f32 z;
};

struct cr_shadow_slot_s {
    struct cr_vec3_s pos;
    u16 unkC;
    u16 unkE;
    f32 unk10;
};

struct cr_shadow_mtx_s {
    u8 pad0[0x34];
    f32 y;
    u8 pad38[8];
};

struct cr_player_packet_shadow_s {
    struct cr_shadow_slot_s slots[16];
    u8 pad140[0x54];
    struct cr_shadow_mtx_s mtx[16];
    u8 pad594[0x243];
    u8 unk7D7;
};

extern void fn_80027C58(struct cr_vec3_s *, s32, f32, u16, s32, u16);

static inline s32 fn_800A2A9C_should_skip(struct NUGAMEOBJECT_s *obj, s32 j)
{
    switch (*(s16 *)((char *)obj + 0x1074)) {
    case 0xF:
        if (j == 6
            && AnimPlaying((char *)obj + 8, 1, 1, 0) == 0
            && AnimPlaying((char *)obj + 8, 5, 1, 0) == 0
            && AnimPlaying((char *)obj + 8, 0xD, 1, 0) == 0) {
            return 1;
        }
        break;
    case 0x1D:
    case 0x1E:
        if (j == 5 && ((struct cr_player_packet_shadow_s *)obj->playerPacket)->unk7D7 <= 2) {
            return 1;
        }
        break;
    }
    return 0;
}

struct cr_plane_s {
    struct creature_vec_s pos;
    struct creature_vec_s dir;
};

extern s32 OnOrInsidePlane(struct creature_vec_s *, struct creature_vec_s *, struct creature_vec_s *, struct creature_vec_s *, f32 *, f32);

extern struct cr_plane_s lbl_803E8310;

extern struct cr_plane_s lbl_803E8328;

extern struct cr_plane_s lbl_803E8340;

extern struct cr_plane_s lbl_803E8358;

extern struct creature_vec_s lbl_803E8388;

static inline void fn_800A616C_project_vel(struct creature_vec_s *out, struct creature_vec_s *vel, struct creature_vec_s *rot, f32 speed)
{
    f32 d = (rot->x * -vel->x + rot->y * -vel->y) + rot->z * -vel->z;
    out->x = vel->x + rot->x * d;
    out->y = vel->y + rot->y * d;
    out->z = vel->z + rot->z * d;
    out->x += rot->x * speed;
    out->z += rot->z * speed;
}

struct cr_save6_s {
    u32 w[6];
};

struct cr_bits_20c_s {
    u32 pad0 : 13;
    u32 bit18 : 1;
    u32 pad14 : 18;
};

struct cr_bits_f28_s {
    u32 pad0 : 11;
    u32 bit20 : 1;
    u32 pad12 : 1;
    u32 bit18 : 1;
    u32 pad14 : 10;
    u32 bit7 : 1;
    u32 pad25 : 1;
    u32 bit5 : 1;
    u32 pad27 : 5;
};

struct cr_chardata_41d8_s {
    u8 pad0[0x20];
    u8 *config;
    u8 pad24[8];
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
};

struct cr_pkt_41d8_s {
    u8 pad0[0x6BC];
    f32 unk6BC;
    u8 pad6C0[0x28];
    f32 unk6E8;
    u8 pad6EC[0xC];
    f32 unk6F8;
    u8 pad6FC[0x68];
    f32 unk764;
    u8 pad768[0x4C];
    u8 unk7B4;
    u8 pad7B5[0x17];
    u8 unk7CC;
    u8 pad7CD[9];
    u8 unk7D6;
    u8 unk7D7;
};

struct cr_obj_41d8_s {
    u8 pad0[8];
    u8 unk8[0x58];
    void *characterModel;
    struct cr_chardata_41d8_s *characterData;
    u8 pad68[8];
    f32 unk70;
    u8 pad74[8];
    f32 unk7C;
    u8 pad80[0x14];
    f32 unk94;
    u8 pad98[0x14];
    f32 unkAC;
    u8 padB0[8];
    f32 unkB8;
    u8 padBC[0xD0];
    f32 unk18C;
    u8 pad190[0x7C];
    struct cr_bits_20c_s b20C;
    u8 pad210[0x10];
    f32 unk220;
    u8 pad224[0x188];
    struct cr_save6_s unk3AC;
    u8 pad3C4[0x46];
    u8 unk40A;
    u8 unk40B;
    u8 pad40C[0x44];
    s32 unk450;
    u8 pad454[0xA98];
    struct cr_pkt_41d8_s *playerPacket;
    u8 padEF0[0x30];
    f32 unkF20;
    u8 padF24[4];
    struct cr_bits_f28_s bF28;
    s32 unkF2C;
    u8 padF30[8];
    s32 unkF38;
    u8 padF3C[0xD8];
    f32 unk1014;
    f32 unk1018;
    f32 unk101C;
    f32 unk1020;
    f32 unk1024;
    f32 unk1028;
    u8 pad102C[0x34];
    u32 drawFlags;
    u8 pad1064[0x10];
    s16 unk1074;
    u8 pad1076[0xE];
    u8 unk1084;
    s8 unk1085;
    u8 pad1086;
    u8 unk1087;
};

extern f32 lbl_804097B0;

void InitPlayerAI(GameObject_s *obj);

extern s32 ReleaseForce(void *, s32);

extern void ScaleGameObject(void *);

extern void GetTopBot(void *);

extern void GameObjectDimensions(void *);

extern void InitPlayerShadow(void *);

extern void ResetForceLineOfSight(void *);

extern f32 lbl_8019FEDC[];

extern void *gPlayerPointers[];

extern void *lbl_80409004;

extern void *lbl_80409008;

extern s32 lbl_804091F8;

s32 NuSpecialFind(s32, s32 *, s32 *, s32);

s32 NewBuzz(s32, f32);

extern const f32 lbl_8019FEE0[];

void StoreProgressAICharacter(void);

extern s32 lbl_803E8284[];

extern f32 lbl_8019FF08[];

extern f32 lbl_8019FF0C[];

extern s32 lbl_8040AF5C;

s32 RemoveGameObject(void *);

extern f32 lbl_8019FE90[];

extern f32 lbl_8019FE94[];

extern f32 lbl_8019FE98[];

f32 NuFsqrt(f32);

f32 fn_8000ED40(f32);

s32 fn_8002A4B0(s32 *, s32 *, s32 *);

int sprintf(void *, void *, ...);

s32 fn_80044F28(s32, s32, f32, f32, f32);

extern f32 lbl_8019FEEC[];

typedef struct AC728Flags { u32 pad : 25; u32 b40 : 1; u32 b20 : 1; u32 lo : 5; } AC728Flags;

extern f32 lbl_8019FEF8[];

extern f32 lbl_8019FEFC[];

extern const f32 lbl_8019FEC0[];

extern const f32 lbl_8019FED0[];

extern const f32 lbl_8019FED4[];

extern const f32 lbl_8019FED8[];

void ScaleGameObject(void *);

s32 NuCameraCalcFrustrumPlanes(void *);

extern f32 lbl_8019FEA8[];

void AIScriptProcessorInit(void *, void *, void *, s32, s32, s32, s32, void *, void *);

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

extern u8 lbl_8040907F;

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

extern f32 lbl_80313268[];

extern f32 lbl_80408FF8;

extern f32 lbl_80408FFC;

void PauseMenu_HandleEntry2(s32, s32);

void fn_800AC384(void);

s32 SetPlayerOnSurface(void *, s32);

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

/* Forward declarations for retail .text order */
void RestoreOptions(void);

void InitGameCData(void);

void CalculateInitialRootPos(void);

void DrawLocatorShadows(void);

void SetBOB(char *obj);

void fn_800A30A8(char *obj, s32 unused);

void fn_800A3224(char *obj);

void CurrentStart(char *obj, s32 force, s32 tilt);

void NewPlayerCharacter(struct cr_obj_41d8_s *obj, s32 charId, s32 mode);

void InitPlayerSabreLights(void);

void InitAICreatures(char *arg0);

void fn_800A5C64(char *obj);

void KeepGunshipOnScreen(struct NUGAMEOBJECT_s *obj);

s32 fn_800A8FF4(void);

void DrawShield(char *arg0, s32 arg1);

void DrawThingy(char *arg0, s32 arg1);

void fn_800AA92C(void);

void fn_800AAA2C(char *arg0, s32 arg1, struct CRMTX_s *arg2, struct CRMTX_s *arg3);

s32 AveragePlayerPos(struct nuvec_s *outPos, struct sockposition_s *outInfo);

void *CollectIDUnlocked(s32 id);

void DrawCollection(s32 arg0, s32 arg1, s32 arg4, f32 farg0, f32 farg1, f32 farg2);

void RememberPlayerIDs(s32 force, s32 a, s32 b);

void fn_800AB534(void);

void GameLoadCharacterModels(s32 arg0, s32 arg1);

void ClearAICreatures(void);

void AICreatureResumeScript(void *arg0);

void MakeMapModelList(void);

s32 PlayerStartPos(void *arg0);

s32 ClearPlayerContext(void *arg0);

void fn_800ABB94(struct levels_abb94_s *arg0);

void fn_800ABCAC(void *arg0, s32 arg1);

void fn_800ABCC8(void);

void PlayerRumble(void *arg0);

void DrawGameObjects(void);

void ResetRumble(u8* a);

void UpdateRumble(void *arg0);

void NewBuzzFrames(s32 arg0, s32 arg1);

f32 fn_800AC178(struct nuvec_s *arg0, f32 farg0, f32 farg1, f32 farg2);

void LoadCharacterScene(s32 *cursor, s32 *limit, struct nuhspecial_s *handle, char *name, s32 enabled);

s32 fn_800AC304(s32 arg0);

void GetJediDebris(s32 arg0, s32 *arg1, s32 *arg2, s32 arg3);

s32 AnakinGreenSabre(void *arg0);

void DestroyCharacterScenes(struct levels_ac698_s *arg0);

void PortalCreature(void *arg0, s32 arg1, s32 arg2, s16 arg3);

static const char creatureSourceFile[] = "ngc_obj/../creature.c";

static const char loadCharacterModelsMessage[] = "GameLoadCharacterModels(%s)";

static const char permanentModels[] = "PERMANENT";

static const char temporaryModels[] = "TEMPORARY";

void RestoreOptions(void)
{
    lbl_8040AFC8 = (s32) (s8) lbl_803E0298[0xA];
    lbl_8040AFCC = (s32) (s8) lbl_803E0298[0xB];
    GameSetSoundVolume(lbl_803E0298 + 4);
    GameSetMusicVolume(lbl_803E0298 + 4);
}

void InitGameCData(void)
{
    s32 i;
    s32 a;
    s32 b;

    for (i = 0; i < 0x85; i++) {
        lbl_803E05F0[i] = lbl_801D2CE4;
        lbl_801D2DD0[i].unk20 = &lbl_803E05F0[i];
        if (lbl_801D2DD0[i].unk0 == -1) {
            lbl_801D2DD0[i].unk0 = 1;
        }
        if (lbl_801D2DD0[i].unk20 == NULL) {
            lbl_801D2DD0[i].unk20 = &lbl_801D2CE4;
        }
        if (lbl_801D2DD0[i].unk14 == NULL) {
            lbl_801D2DD0[i].unk14 = Move_DEFAULT;
        }
        if (lbl_801D2DD0[i].unk18 == NULL) {
            lbl_801D2DD0[i].unk18 = Animate_DEFAULT;
        }
        fn_800A2100_get_saber_info(i, &a, &b);
        {
            struct cr_char_data_s *d = &lbl_803E05F0[i];
            d->unkE4 = a;
            d->unkC0 = b;
        }
    }
}

void CalculateInitialRootPos(void)
{
    char mtx[0x4000];
    struct CRROOTDATA_s root;
    s32 i;
    s32 j;
    struct CRANIMSET_s *set = lbl_80408DF0->sets;
    f32 zero;

    for (i = 0; i <= 30; i++, set++) {
        j = 0;
        if (j < lbl_80408DF0->count) {
            zero = 0.0f;
            do {
                if (set != NULL && set->anims[j] != NULL && set->hgobj != NULL) {
                    root.pos[0] = zero;
                    root.pos[1] = zero;
                    root.pos[2] = zero;
                    NuHGobjEvalAnim2Root(set->hgobj, set->anims[j], zero, 0, 0, mtx, StoreInitialOffsetRootFn, &root);
                    *(f32 *)((char *)set->mtx[j] + 0x34) = root.pos[0];
                    *(f32 *)((char *)set->mtx[j] + 0x38) = root.pos[1];
                    *(f32 *)((char *)set->mtx[j] + 0x3C) = root.pos[2];
                }
                j++;
            } while (j < lbl_80408DF0->count);
        }
    }
}

extern float NuFabs(float x) asm("fn_8000ED40");
extern unsigned short temp_zrot asm("lbl_8040B05E");
extern unsigned short temp_xrot asm("lbl_8040B05C");
extern NUVEC ShadNorm asm("lbl_80348074");
extern void FindAnglesZX_(NUVEC *vector, unsigned short *xrot, unsigned short *zrot) asm("FindAnglesZX");
extern TERSURFACE_s TerLayer[] asm("lbl_801DCB24");
extern float EShadY asm("lbl_8040AE64");
extern int EShadowInfo(void) asm("fn_8005A5E0");
extern float NewShadow(NUVEC *pos, float unused, float max_height, int mask) asm("fn_8005A470");
extern int CurrentAnim(ANIMPACKET_s *packet);
extern int HIGHGAMEOBJECT asm("lbl_8040B058");
extern GameObject_s *Obj asm("lbl_80409430");
extern float *AnimPlaying_(ANIMPACKET_s *packet, int animation, int to, int from) asm("AnimPlaying");

static inline int LocatorSkip(GameObject_s *creature, int number) {
    switch (creature->character_id) {
    case CHAR_YODA:
        if (number == 6 && !AnimPlaying_(&creature->api.anim, ANIM_IDLE, 1, 0) && !AnimPlaying_(&creature->api.anim,
            ANIM_TIPTOE, 1, 0)
            && !AnimPlaying_(&creature->api.anim, ANIM_USETHEFORCE, 1, 0)) {
            return 1;
        }
        break;
    case CHAR_C3PO:
    case CHAR_TC14:
        if (number == 5 && creature->packet->hearts < 3) {
            return 1;
        }
        break;
    }
    return 0;
}

void UpdateLocatorShadows(void) {
    NUVEC place;
    int in_use[SHADOW_POINTS];
    GameObject_s *creature = Obj;
    int i;
    int j;

    for (i = 0; i < HIGHGAMEOBJECT; i++, creature++) {
        int animation;
        int tries;
        unsigned short bit;

        if (!creature->api.exists || !creature->api.active || creature->api.dead || !creature->packet
            || creature->api.character->flags & CDATA_COMPLEX_SHADOW || !creature->frames ||
            !creature->api.character->game->shadow_locators
            || !creature->api.on_screen || creature->shadow_strength <= 0.0f) {
            continue;
        }
        creature->shadow_locators = creature->api.character->game->shadow_locators;
        if (creature->api.character->game->blob_shadow_size < 99.0f) {
            creature->shadow_size = creature->api.character->game->blob_shadow_size;
        } else {
            creature->shadow_size = creature->api.character->radius;
        }
        switch (creature->character_id) {
        case CHAR_YODA:
            animation = CurrentAnim(&creature->api.anim);
            if (animation == ANIM_IDLE2 || animation == ANIM_HOVERUSEFORCE || animation == ANIM_HOVERMOVE
                || animation == ANIM_HOVERIN) {
                creature->shadow_locators = 0x80;
                creature->shadow_size = creature->api.character->radius * 1.5f;
            }
            break;
        case CHAR_DESTROYER:
            animation = CurrentAnim(&creature->api.anim);
            if (animation == ANIM_RUN || animation == ANIM_FALL) {
                creature->shadow_locators = 0x20;
                creature->shadow_size = creature->api.character->radius;
            }
            break;
        }

        for (j = 0; j < SHADOW_POINTS; j++) {
            if (creature->shadow_locators & (1 << j) && creature->api.model->points[j]) {
                creature->packet->shadow_points[j].x = creature->packet->locators[j]._30;
                creature->packet->shadow_points[j].z = creature->packet->locators[j]._32;
                in_use[j] = 1;
            } else {
                creature->packet->shadow_points[j].y = NO_GROUND;
                in_use[j] = 0;
            }
        }
        if (creature->api.stopped) {
            continue;
        }

        tries = 0;
        do {
            creature->packet->shadow_point++;
            if (creature->packet->shadow_point == SHADOW_POINTS) {
                creature->packet->shadow_point = 0;
            }
            tries++;
            bit = 1 << creature->packet->shadow_point;
        } while (tries <= SHADOW_POINTS && !(creature->shadow_locators & bit
            && creature->api.model->points[creature->packet->shadow_point]));
        if (tries <= SHADOW_POINTS && !LocatorSkip(creature, creature->packet->shadow_point)) {
            if (creature->api.flat_terrain) {
                creature->packet->shadow_points[creature->packet->shadow_point].y = creature->api.ground;
                creature->packet->shadow_points[creature->packet->shadow_point].strength = 1.0f;
                creature->packet->shadow_points[creature->packet->shadow_point].xrot = 0;
                creature->packet->shadow_points[creature->packet->shadow_point].zrot = 0;
            } else {
                float y;

                place = *(NUVEC *)creature->packet->locators[creature->packet->shadow_point].m[3];
                y = NewShadow(&place, 0.0f, 5.0f, -1);
                creature->packet->shadow_points[creature->packet->shadow_point].y = y;
                if (y != NO_GROUND) {
                    int ground = EShadowInfo();
                    float liquid = EShadY;

                    if (liquid != NO_GROUND && ground >= 0 && ground < LAYER_COUNT
                        && TerLayer[ground].flags & TERSURFF_KILLS
                        && (y < liquid
                            || creature->packet->locators[creature->packet->shadow_point]._31 + 0.075f < y)) {
                        creature->packet->shadow_points[creature->packet->shadow_point].y = NO_GROUND;
                            y = NO_GROUND;
                    }
                    if (y != NO_GROUND) {
                        creature->packet->shadow_points[creature->packet->shadow_point].strength = ShadNorm.y;
                        FindAnglesZX_(&ShadNorm, 0, 0);
                        creature->packet->shadow_points[creature->packet->shadow_point].xrot = temp_xrot;
                        creature->packet->shadow_points[creature->packet->shadow_point].zrot = temp_zrot;
                    }
                }
            }

            if (creature->api.ground != NO_GROUND && creature->api.ground_before != NO_GROUND
                && ((creature->api.on_ground && creature->api.on_ground_before)
                    || NuFabs(creature->api.ground - creature->api.ground_before) < 0.1f)) {
                float up = (creature->api.ground - creature->api.ground_before);

                if (up != 0.0f) {
                    for (j = 0; j < SHADOW_POINTS; j++) {
                        if (in_use[j] && j != creature->packet->shadow_point) {
                            creature->packet->shadow_points[j].y += up;
                        }
                    }
                }
            }
        }
    }
}

void DrawLocatorShadows(void)
{
    s32 i;
    struct NUGAMEOBJECT_s *obj = lbl_80409430;

    for (i = 0; i < lbl_8040B058; i++, obj++) {
        if ((obj->flags20C & 0x80080000) == 0x80080000 && obj->unk28F == 0) {
            if (!(obj->characterData->flags04 & 0x40000)) {
                if (*(f32 *)((char *)obj + 0x1050) > 0.0f && obj->drawResult != 0 && *(u16 *)((char *)obj + 0x1072) != 0) {
                    s32 shadow = (*(u8 *)((char *)obj->characterData->config + 0xC4) > 0xFE)
                        ? *(u8 *)(*(char **)((char *)lbl_80409410 + 0x1A8) + 0x42)
                        : *(u8 *)((char *)obj->characterData->config + 0xC4);
                    if (shadow > 0) {
                        f32 scale = *(f32 *)((char *)obj + 0x1054);
                        if (scale > 0.0f) {
                            f32 baseAlpha;
                            scale *= *(f32 *)((char *)obj + 0xB8);
                            baseAlpha = (f32)shadow * *(f32 *)((char *)obj + 0x1050);
                            {
                                s32 j;
                                struct cr_shadow_slot_s *slot = (struct cr_shadow_slot_s *)obj->playerPacket;

                                for (j = 0; j < 16; j++, slot++) {
                                    if (!fn_800A2A9C_should_skip(obj, j)) {
                                        if (slot->pos.y != 2000000.0f && slot->unk10 > 0.0f) {
                                            if (slot->pos.y <= ((struct cr_player_packet_shadow_s *)obj->playerPacket)->mtx[j].y + 0.025f) {
                                                struct cr_vec3_s pos;
                                                pos.x = slot->pos.x;
                                                pos.y = slot->pos.y + lbl_8040904C;
                                                pos.z = slot->pos.z;
                                                fn_80027C58(&pos, (s32)(baseAlpha * slot->unk10), scale, slot->unkC, 0, slot->unkE);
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

static const CreatureTbl6 lbl_8019FAB8 = { { 1, 2, 3, 0x15, 0x16, 0x17 } };

static const CreatureTbl8 lbl_8019FAD0 = { { 5, 6, 7, 8, 9, 10, 0x10, 0x11 } };

static const CreatureTbl3 lbl_8019FAF0 = { { 0xB, 0xC, 0xF } };

static const CreatureTbl2 lbl_8019FAFC __attribute__((section(".rodata"))) = { { 0xD, 0xE } };

static const CreatureTbl2 lbl_8019FB04 __attribute__((section(".rodata"))) = { { 0x13, 0x14 } };

void SetBOB(char *obj)
{
    CreatureTbl6 a = lbl_8019FAB8;
    CreatureTbl8 b = lbl_8019FAD0;
    CreatureTbl3 c = lbl_8019FAF0;
    CreatureTbl2 d = lbl_8019FAFC;
    CreatureTbl2 e = lbl_8019FB04;

    ((struct CreatureF28Bits *)(obj + 0xF28))->bit18 = qrand() <= 0x7FFF;
    if (qrand() <= 0x7FFF) {
        *(u32 *)(obj + 0x1060) |= 0x10;
    }
    *(u32 *)(obj + 0x1060) = 1;
    *(u32 *)(obj + 0x1060) |= 1 << a.v[qrand() / 10923];
    *(u32 *)(obj + 0x1060) |= 1 << b.v[qrand() / 8192];
    *(u32 *)(obj + 0x1060) |= 1 << c.v[qrand() / 21846];
    *(u32 *)(obj + 0x1060) |= 1 << d.v[qrand() / 32768];
    *(u32 *)(obj + 0x1060) |= 1 << e.v[qrand() / 32768];
}

void ResetPlayerContexts(void *arg) {
    char *obj = arg;

    *(s8 *)(obj + 0x7E4) = -1;
    *(f32 *)(obj + 0x704) = 0.0f;
    *(f32 *)(obj + 0x754) = 0.0f;
    if (*(u8 *)(obj + 0x7B4)) {
        *(f32 *)(obj + 0x6BC) = 1.0f;
    } else {
        *(f32 *)(obj + 0x6BC) = 0.0f;
    }
    *(s8 *)(obj + 0x7DF) = -1;
    *(s8 *)(obj + 0x7CC) = 0;
    *(f32 *)(obj + 0x6AC) = 0.0f;
    *(f32 *)(obj + 0x6B4) = 0.0f;
    *(s8 *)(obj + 0x7BD) = 0;
    *(s8 *)(obj + 0x7BE) = 0;
    *(f32 *)(obj + 0x6EC) = 0.0f;
    *(f32 *)(obj + 0x768) = 0.0f;
    *(s32 *)(obj + 0x620) = 0;
    *(u32 *)(*(char **)(obj + 0x61C) + 0x58) &= ~0x2000;
    *(s32 *)(obj + 0x690) = 0;
    *(s8 *)(obj + 0x7E3) = qrand() / 32768;
    *(s16 *)(obj + 0x79A) = 0;
    *(s8 *)(obj + 0x7CB) = 0;
    *(f32 *)(obj + 0x594) = 1000.0f;
    *(f32 *)(obj + 0x6E0) = 0.0f;
    *(s16 *)(obj + 0x796) = -1;
    *(s8 *)(obj + 0x7E2) = -1;
    *(s16 *)(obj + 0x798) = -1;
    *(f32 *)(obj + 0x71C) = 0.0f;
    *(s16 *)(obj + 0x79E) = -1;
    *(f32 *)(obj + 0x6B0) = 0.0f;
    *(s16 *)(obj + 0x7A0) = -1;
    *(s16 *)(obj + 0x7A2) = -1;
    *(f32 *)(obj + 0x758) = 0.0f;
    *(f32 *)(obj + 0x75C) = 0.0f;
    *(f32 *)(obj + 0x774) = 0.0f;
    *(f32 *)(obj + 0x778) = 0.0f;
}

void fn_800A30A8(char *obj, s32 unused) {
    s32 i;
    f32 *p;

    *(f32 *)(obj + 0x6C4) = 0.0f;
    *(f32 *)(obj + 0x6E8) = 0.0f;
    *(f32 *)(obj + 0x6C8) = 0.0f;
    *(s16 *)(obj + 0x7AA) = 0;
    *(s16 *)(obj + 0x7AC) = 0;
    *(s16 *)(obj + 0x7AE) = 0;
    ResetPlayerContexts(obj);
    *(s32 *)(*(char **)(obj + 0x61C) + 0x4) = 0;
    *(s32 *)(*(char **)(obj + 0x61C) + 0x8) = 0;
    *(s32 *)(*(char **)(obj + 0x61C) + 0xC) = 0;
    *(s32 *)(*(char **)(obj + 0x61C) + 0x10) = 0;
    *(s32 *)(*(char **)(obj + 0x61C) + 0x14) = 0;
    *(s32 *)(*(char **)(obj + 0x61C) + 0x18) = 0;
    *(s32 *)(*(char **)(obj + 0x61C) + 0x1C) = 0;
    *(s32 *)(*(char **)(obj + 0x61C) + 0x20) = 0;
    *(f32 *)(*(char **)(obj + 0x61C) + 0x40) = 0.0f;
    *(f32 *)(*(char **)(obj + 0x61C) + 0x44) = 0.0f;
    *(f32 *)(*(char **)(obj + 0x61C) + 0x48) = 0.0f;
    *(f32 *)(*(char **)(obj + 0x61C) + 0x4C) = 0.0f;
    *(u32 *)(*(char **)(obj + 0x61C) + 0x58) &= ~0x4000;
    *(u32 *)(*(char **)(obj + 0x61C) + 0x58) &= ~0x2000;
    *(s32 *)(*(char **)(obj + 0x61C) + 0x54) = 0;
    p = (f32 *)(obj + 0x130);
    for (i = 0; i < 16; i++) {
        *p = 2000000.0f;
        p -= 5;
    }
    *(u8 *)(obj + 0x7C0) = 0;
    *(f32 *)(obj + 0x720) = 0.0f;
    *(f32 *)(obj + 0x738) = 0.0f;
    *(f32 *)(obj + 0x750) = 0.0f;
    *(f32 *)(obj + 0x730) = 0.0f;
    *(f32 *)(obj + 0x73C) = 0.0f;
    *(u8 *)(obj + 0x7CF) = 0xFF;
    *(s32 *)(obj + 0x658) = 0;
    *(s32 *)(obj + 0x65C) = 0;
    *(s32 *)(obj + 0x660) = 0;
    *(s32 *)(obj + 0x664) = 0;
    *(s32 *)(obj + 0x694) = 0;
    *(s32 *)(obj + 0x698) = 0;
    *(s8 *)(obj + 0x7E6) = -1;
    ResetForceGlow(obj);
    *(f32 *)(obj + 0x824) = 0.0f;
    *(u32 *)(obj + 0x7B0) &= ~0x80000000;
    *(f32 *)(obj + 0x760) = 2000000.0f;
    *(f32 *)(obj + 0x77C) = 0.0f;
}

void fn_800A3224(char *obj) {
    fn_800A30A8(*(char **)(obj + 0xEEC), *(s32 *)(obj + 0x64));
    *(struct CRVEC_s *)(obj + 0x210) = lbl_801D5964;
    (*(struct CRPKT_s **)(obj + 0xEEC))->f6F8 = 0.0f;
    *(f32 *)(*(char **)(obj + 0xEEC) + 0x764) = lbl_8040902C;
    *(u32 *)(obj + 0xF28) |= 0x100000;
    if (*(u32 *)(obj + 0x208) & 0x400) {
        *(u8 *)(*(char **)(obj + 0xEEC) + 0x7E6) = 0;
    }
    ResetCharacterIdle(obj, 2);
    ResetAnimPacket(obj + 8, 1);
    SetAnimTimeRandom(*(void **)(obj + 0x60), obj + 8);
    *(u8 *)(obj + 0x286) = 0;
    *(u8 *)(obj + 0x285) = 0;
    SetGameObjectCharacterData(obj);
    *(f32 *)(obj + 0x102C) = 0.0f;
    *(u32 *)(obj + 0xF28) &= ~0x10;
    *(f32 *)(obj + 0x1044) = 0.0f;
    *(u8 *)(*(char **)(obj + 0xEEC) + 0x7DD) = 0;
    *(f32 *)(*(char **)(obj + 0xEEC) + 0x144) = 1.0f;
    *(f32 *)(obj + 0x1E8) = 0.0f;
    *(u32 *)(obj + 0x20C) &= ~0x40000;
}

void CurrentStart(char *obj, s32 force, s32 tilt)
{
    struct creature_vec_s v;
    s32 *tbl;
    s8 idx;

    *(f32 *)(*(char **)(obj + 0xEEC) + 0x730) = 0.0f;
    idx = *(s8 *)(obj + 0x601);
    if (idx != -1) {
        tbl = *(s32 **)((char *)lbl_80409410 + 0x2DC);
        if (tbl != NULL && *(f32 *)(*tbl + idx * 0x104 + 0x6C) != 0.0f
            && (force != 0 || *(s8 *)(*(char **)(obj + 0xEEC) + 0x7E5) == 1
                || *(s8 *)(*(char **)(obj + 0xEEC) + 0x7E5) == 4)) {
            *(f32 *)(*(char **)(obj + 0xEEC) + 0x730) =
                *(f32 *)(**(s32 **)((char *)lbl_80409410 + 0x2DC) + *(s8 *)(obj + 0x601) * 0x104 + 0x6C);
            v.x = v.y = 0.0f;
            if (*(u32 *)(obj + 0xF24) & 0x400) {
                v.z = *(f32 *)(*(char **)(obj + 0xEEC) + 0x730) * *(f32 *)(obj + 0xF04);
            } else {
                v.z = *(f32 *)(*(char **)(obj + 0xEEC) + 0x730) * *(f32 *)(*(char **)(obj + 0xEEC) + 0x708);
            }
            if (tilt != 0) {
                NuVecRotateX((struct creature_vec_s *)(obj + 0x78), &v, *(u16 *)(obj + 0x624));
                NuVecRotateY((struct creature_vec_s *)(obj + 0x78), (struct creature_vec_s *)(obj + 0x78), *(u16 *)(obj + 0x626));
            } else {
                NuVecRotateY((struct creature_vec_s *)(obj + 0x78), (struct creature_vec_s *)(obj + 0x78), *(u16 *)(obj + 0x27E));
            }
            *(struct creature_vec_s *)(obj + 0xF3C) = *(struct creature_vec_s *)(obj + 0x78);
            *(u32 *)(obj + 0x440) &= ~0x1000;
        }
    }
}

struct Fn801DCA34Ent {
    u8 pad0[6];
    u16 padBits : 11;
    u16 f10 : 1;
    u16 f8 : 1;
    u16 restBits : 3;
};

f32 fn_8005A470(void *, s32, f32, f32);
s32 FindAnglesZX(void *, void *, void *);
void GetSurfaceInfo(void *, s32);
s32 UnderWater(void *);
s32 IntersectWater(void *);
extern struct nuvec_s lbl_801D597C;
extern struct Fn801DCA34Ent lbl_801DCA34[];
extern u16 lbl_8040B05C;
extern u16 lbl_8040B05E;

void InitPlayerShadow(void *arg0)
{
    u8 *p = (u8 *)arg0;
    f32 y = fn_8005A470(p + 0x6C, -1, 0.0f, 5.0f);
    *(f32 *)(p + 0x220) = y;
    if (y != 2e6f) {
        GetSurfaceInfo(p, 1);
        if (lbl_801DCA34[*(s8 *)(p + 0x289)].f8) {
            *(f32 *)(*(u8 **)(p + 0xEEC) + 0x70C) = 1.0f;
        } else {
            *(f32 *)(*(u8 **)(p + 0xEEC) + 0x70C) = 0.0f;
        }
        if (lbl_801DCA34[*(s8 *)(p + 0x289)].f10) {
            *(f32 *)(*(u8 **)(p + 0xEEC) + 0x710) = 1.0f;
        } else {
            *(f32 *)(*(u8 **)(p + 0xEEC) + 0x710) = 0.0f;
        }
        FindAnglesZX(p + 0xF48, 0, 0);
        {
            u16 a = lbl_8040B05C;
            u16 b = lbl_8040B05E;
            *(u16 *)(p + 0x106E) = a;
            *(u16 *)(p + 0x1070) = b;
            *(u16 *)(p + 0x106A) = a;
            *(u16 *)(p + 0x106C) = b;
        }
    } else {
        GetSurfaceInfo(p, 0);
        *(f32 *)(*(u8 **)(p + 0xEEC) + 0x70C) = 0.0f;
        *(f32 *)(*(u8 **)(p + 0xEEC) + 0x710) = 0.0f;
        *(u8 *)(p + 0x289) = 0;
        *(u8 *)(*(u8 **)(p + 0xEEC) + 0x7E7) = 0;
        *(struct nuvec_s *)(p + 0xF48) = lbl_801D597C;
    }
    *(s8 *)(p + 0x28A) = UnderWater(p);
    *(s8 *)(p + 0x28B) = IntersectWater(p);
    *(f32 *)(p + 0x224) = 2e6f;
    *(f32 *)(p + 0x228) = 2e6f;
    *(s8 *)(p + 0x287) = -1;
    *(s8 *)(p + 0x288) = -1;
}

extern void ResetPlayerAI(GameObject_s *creature) asm("fn_800ABB94");
extern float DEFAULT_MOVE_RANGE asm("lbl_8040900C");
extern unsigned char (*LevelCharacterTypeIDFn)(char *name) asm("lbl_80408D08");
extern int FreePlay asm("lbl_804091F8");

void InitPlayerAI(GameObject_s *obj) {

    obj->ai.cnx_flags = obj->api.character->cnx_flags | CNXFLAG_OBSTACLE | CNXFLAG_HOVERTUBE;
    if (obj->api.is_baddie) {
        obj->ai.cnx_flags |= CNXFLAG_FORBADDIES;
    } else {
        obj->ai.cnx_flags |= CNXFLAG_FORGOODIES;
    }
    if (!(obj->api.character->flags & CDATA_CANNOTBIGJUMP) && obj->api.character->flags & CDATA_JEDI) {
        obj->ai.cnx_flags |= CNXFLAG_BIGJUMP;
    }
    if (obj->api.character->flags & CDATA_HIGH_JUMP) {
        obj->ai.cnx_flags |= CNXFLAG_JARJARJUMP;
    }
    if (obj->api.character->flags & CDATA_TELEPORT) {
        obj->ai.cnx_flags |= CNXFLAG_USEHATCH;
    }
    if (obj->api.character->flags & CDATA_ASTROMECH) {
        obj->ai.cnx_flags |= CNXFLAG_R2D2GLIDE;
    }
    if (obj->api.character->flags & CDATA_ZIPUP) {
        obj->ai.cnx_flags |= CNXFLAG_ZIPUP;
    }

    obj->ai.path_mask = 0;
    obj->ai.initialised = 0;
    if (!FreePlay || obj->api.halves.low & APIOBJF_CREATURE) {
        if (LevelCharacterTypeIDFn) {
            unsigned char bit = LevelCharacterTypeIDFn(obj->api.character->file);

            if (bit != NO_CHARACTER) {
                if (bit < TYPE_EVERYONE) {
                    obj->ai.path_mask = (uint64)1 << bit;
                } else {
                    obj->ai.path_mask = -1;
                }
            }
        }
    } else {
        obj->ai.path_mask = -1;
    }

    obj->run_speed = 0.0f;
    obj->use_weapon = 0;
    obj->prefers_players = 0;
    obj->no_gravity = 0;
    obj->ignore_shove = 0;
    obj->cannot_be_seen = 0;
    obj->defensive = 1;
    obj->keep_weapon_out = 0;
    obj->keep_shooting = 0;
    obj->bolts_dont_get_deflected_back = 0;
    obj->dont_move = 0;
    obj->button_mash = 0;
    obj->can_hit_force_objects = 0;
    obj->cant_die = 0;
    obj->dont_set_stopped = 0;
    obj->shoot_opponents = 0;
    obj->deflect_players_part = 0;
    obj->unusedEF8_33 = 1;
    obj->take_damage = 0;
    obj->sets = 0;
    obj->boss = 0;
    obj->can_shoot_obstructions = 0;
    obj->take_hit_anim = 0;
    obj->pod = 0;
    obj->walk_speed = 0.0f;
    obj->escape_locator = 0;
    obj->can_attack = 0;
    obj->pod_damaged = 0;
    obj->gravity_height = FLT_MAX;

    obj->ai.max_movement_range = DEFAULT_MOVE_RANGE;
    obj->ai.out_of_range = 0;
    if (obj->ai.max_movement_range > 0.0f) {
        obj->ai.range_centre = RANGECENTRE_ORIGIN;
    } else {
        obj->ai.range_centre = RANGECENTRE_NONE;
    }
    obj->use_current_speed = 0;
    obj->immune_to_terrain = 0;
    obj->speed_factor = 1.0f;
    if (obj->character_id != CHAR_PKDROID && obj->api.halves.low & APIOBJF_NEUTRAL) {
        obj->respawnable = 1;
    } else {
        obj->respawnable = 0;
    }
    obj->respawn_at_origin = 0;
    obj->fights_players_only = 0;
    obj->not_taggable = 0;
    obj->cannot_drop_in = 0;

    obj->alerted_by = 0;
    obj->alert_time = 0;
    obj->ai.next_nearest_opponent_range = FLT_MAX;
    obj->ai.next_opponent_range = FLT_MAX;
    obj->ai.next_opponent_is_threat = 0;
    obj->noticed = 0;
    obj->last_hit_count = 0;
    obj->ai.nearest_opponent = 0;
    obj->ai.next_nearest_opponent = 0;
    obj->ai.opponent = 0;
    obj->ai.next_opponent = 0;
    obj->ai.known = 0;
    obj->ai.draws_attention = 0;
    obj->ai.antinode_time = 0;
    obj->spared = 0;
    obj->last_hit = NO_LAST_HIT;
    obj->defend_time = 0;
    obj->was_hit = 0;
    memset(obj->joints, 0, 2 * sizeof(NUJOINTANIM));
    obj->joint_count = 0;

    obj->head_target = 0;
    obj->ai.not_pushed_by = 0;
    obj->api.ignored = 0;
    if (obj->api.character->flags & CDATA_DONTPUSH && obj->api.player_number == -1) {
        obj->api.dont_push = 1;
    } else {
        obj->api.dont_push = 0;
    }
    obj->api.can_see_behind = 0;
    ResetPlayerAI(obj);
}

extern unsigned char PlayerHover[] asm("lbl_8040B03C");
extern int ResetBits asm("lbl_8040915C");
extern void SetHitPoints(GameObject_s *creature, int points) asm("fn_800ABCAC");
extern void PortalCreature_(GameObject_s *creature, int on, int follow, short room) asm("PortalCreature");
extern void ResetForceLineOfSight_(GameObject_s *obj) asm("ResetForceLineOfSight");
extern void InitPlayerShadow_(GameObject_s *obj) asm("InitPlayerShadow");
extern void CurrentStart_(GameObject_s *obj, int always, int along_sock) asm("CurrentStart");
extern int podrace_section asm("lbl_8040B068");
extern worldinfo_s *WORLD asm("lbl_80409410");
extern void NuVecRotateYValZ(NUVEC *out, float length, int angle) asm("NuVecRotateAxis");
extern GameObject_s *Player[MAX_PLAYERS] asm("gPlayer1Pointer");
extern void NuVecAdd_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecAdd");
extern void NuVecScale_(NUVEC *out, NUVEC *v, float scale) asm("NuVecScale");
extern float NuVecNorm_(NUVEC *out, NUVEC *v) asm("NuVecNorm");
extern unsigned char LevFlag[] asm("lbl_8040B060");
extern float FindGunshipHoverHeight(GameObject_s *obj);
extern void ComplexSockAngles(SOCKANGLES *angles);
extern void ComplexSockPosition_(SOCKSYS *all, NUVEC *position, int index, int frame,
    SOCKPOSITION *place) asm("ComplexSockPosition");
extern int DoorNextSock asm("lbl_804093DC");
extern int complexsockposition_forcesock asm("lbl_80408E3C");
extern void ResetLights(NUVEC *pos, RTLDATA *lights);
extern void ResetRumble_(PADSHAKE *rumble) asm("ResetRumble");
extern void GameObjectOrigin_(GameObject_s *obj) asm("GameObjectOrigin");
extern void GameObjectDimensions_(GameObject_s *obj) asm("GameObjectDimensions");
extern void GetTopBot_(GameObject_s *obj) asm("GetTopBot");
extern NUVEC v000 asm("lbl_801D5964");
extern void ResetPlayerMoves(GameObject_s *obj) asm("fn_800A3224");
extern void edobjResetAnimsToZero(void) asm("fn_80069810");
extern void AISysGetCharacterPathPos_(aisys_s *system, APIOBJECT_s *object, AIPACKET_s *packet, int most,
    int on_ground) asm("AISysGetCharacterPathPos");
extern NUVEC plr_lastpos asm("lbl_803E04C4");
extern unsigned short StartYRot[8] asm("lbl_803E82A4");
extern NUVEC *StartPos[8] asm("lbl_803E8284");

static inline void ResetPlayerAI_inline(GameObject_s *creature) {
    creature->ai.has_right_intersection = 0;
    creature->ai.has_left_intersection = 0;
    creature->ai.intersection_from = 0;
    creature->ai.intersection_to = 0;
    creature->ai.animation = -1;
    creature->ai.to_animation = -1;
    creature->ai.special_move_node = 0;
    creature->link_move = 0;
    creature->link_phase = 0;
    creature->link_wait = 0;
    creature->dropped_in = 0;
    creature->ai.clockwise = 0;
    creature->ai.blocked_flags = 0;
    creature->toggle_blocked_flags = 0;
    if (creature->ai.now.connection) {
        ;
    }
    memset(&creature->ai.now.path, 0, 24);
    creature->ai.node = -1;
    creature->ai.way = NO_WAY;
    creature->ai.next_way = 0;
    AISysGetCharacterPathPos_(WORLD->aisys, &creature->api, &creature->ai, 255, 1);
}

static inline FORCE_INLINE void put_at(GameObject_s *creature) {
    creature->api.middle = creature->api.middle_before = creature->api.position;
    creature->api.before = plr_lastpos = creature->api.middle;
}

static inline int SetPlayerOnSurface_(GameObject_s *obj, int how) {
    int on = 0;

    if (!(WORLD->level_data->flags & LEVELFLAG_SPACE_BASED) && obj->api.ground != NO_GROUND) {
        if (obj->character_id == CHAR_YODA) {
            obj->api.position.y -= obj->bottom * obj->api.scale;
            obj->api.middle.y -= obj->bottom * obj->api.scale;
        }
        if (how == 2) {
            obj->api.middle.y = obj->api.middle_before.y = obj->api.position.y =
                obj->api.box_min.y - obj->bottom * obj->api.scale + 0.1f;
        }
        if (how == 0 || !(obj->api.position.y + obj->bottom * obj->api.scale > obj->api.ground + 0.1f)) {
            obj->api.middle.y = obj->api.middle_before.y = obj->api.position.y =
                obj->api.ground - obj->bottom * obj->api.scale + 0.1f;
            on = 1;
        }
        obj->api.velocity.y = -1.0f;
    }
    return on;
}

static inline int PlayerStartYRot(GameObject_s *creature) {
    if (WORLD->splines[SPLINE_START]) {
        creature->api.pitch = 0;
        creature->api.yaw = creature->heading = creature->wanted_heading = StartYRot[creature->packet->start_pos];
        creature->api.roll = 0;
        return 1;
    }
    return 0;
}

static inline NUVEC *PlayerStartPos_(GameObject_s *obj) {
    if (StartPos[obj->packet->start_pos % MAX_PLAYERS]) {
        return StartPos[obj->packet->start_pos % MAX_PLAYERS];
    }
    return StartPos[0];
}

void ResetPlayer(GameObject_s *player, int whole, NUVEC *position, int on_ground) {
    NUVEC side;
    float lane;
    float height;
    int number;

    if (!player) {
        return;
    }

    if (whole) {
        edobjResetAnimsToZero();
        if (position) {
            player->api.position = *position;
        } else {
            player->api.position = *PlayerStartPos_(player);
        }
        ResetPlayerMoves(player);
        put_at(player);
        player->api.velocity = v000;
        GetTopBot_(player);
        GameObjectDimensions_(player);
        player->frames = 0;
        player->packet->was_drawn = 0;
        player->api.drawn = 0;
        GameObjectOrigin_(player);
        ResetRumble_(&player->packet->controller->shake);
        ResetLights(&player->api.position, &player->lights);
        height = NO_GROUND;
        player->sock.spot.rail = -1;
        player->sock.spot.frame = -1;

        if (WORLD->socks) {
            if (DoorNextSock != -1 && WORLD->socks->rails[DoorNextSock].exists) {
                complexsockposition_forcesock = DoorNextSock;
            }
            ComplexSockPosition_(WORLD->socks, &player->api.position, player->sock.spot.rail, player->sock.spot.frame,
                &player->sock);
            ComplexSockAngles(&player->packet->sock_angles);
            number = player->sock.spot.rail;
            if (player->api.player_number < 2 && number != -1) {
                switch (WORLD->area) {
                case AREA_GUNSHIP_CAVALRY:
                    player->api.position = player->sock.position;
                    height = FindGunshipHoverHeight(player);
                    on_ground = 0;
                    if (WORLD->level == LEVEL_GUNSHIP_A && LevFlag[0]) {
                        player->api.position.x += 12.0f;
                    }
                    break;
                case AREA_BATTLE_OVER_CORUSCANT:
                    if (!(WORLD->socks->rails[number].flags & SOCK_FLAT)) {
                        player->api.position = player->sock.position;
                        if (Player[0] && Player[0]->api.is_player && Player[1] && Player[1]->api.is_player) {
                            if (player == Player[0]) {
                                lane = -1.0f;
                            } else {
                                lane = 1.0f;
                            }
                        } else {
                            lane = 0.0f;
                        }
                        if (lane != 0.0f) {
                            NuVecNorm_(&side, &WORLD->socks->rails[number].frames[player->sock.spot.frame].normals[4]);
                            NuVecScale_(&side, &side, lane);
                            NuVecAdd_(&player->api.position, &player->api.position, &side);
                        }
                        put_at(player);
                    }
                    on_ground = 0;
                    break;
                }
            }
        }
        if (player == Player[0] && player->sock.spot.rail != -1) {
            player->packet->move_kind = WORLD->socks->rails[player->sock.spot.rail].type;
        }
        PlayerStartYRot(player);
        NuVecRotateYValZ(&player->facing, 1.0f, player->api.yaw);
        if (player->api.player_number != -1 && WORLD->area == AREA_MOS_ESPA_POD_RACE && podrace_section == 1) {
            player->packet->speed_scale = 0.0f;
        } else {
            player->packet->speed_scale = 1.0f;
        }

        player->packet->catch_up = 0;
        CurrentStart_(player, 0, 1);
        player->api.on_screen = 1;
        player->frames = 0;
        player->packet->was_drawn = 0;
        player->api.drawn = 0;
        player->seen_on_screen = 0;
        player->in_contact = 0;
        InitPlayerShadow_(player);

        if (on_ground) {
            SetPlayerOnSurface_(player, 0);
        } else if (height != NO_GROUND && player->api.ground != NO_GROUND) {
            player->api.position.y = player->api.ground - player->bottom * player->api.character->scale + height;
            put_at(player);
        }
        ResetForceLineOfSight_(player);
        PortalCreature_(player, 1, 1, -1);
        if ((ResetBits & RESETBIT_HEARTS) || player->api.dead) {
            SetHitPoints(player, PLAYER_HIT_POINTS);
        }
        if ((ResetBits & RESETBIT_THROUGH_DOOR) && PlayerHover[player->api.player_number]) {
            player->packet->hover_phase = HOVERPHASE_HOVER;
        }
        ResetPlayerAI_inline(player);
        player->api.safe_position = player->api.position;
    }

    player->size = 1.0f;
    player->api.dead = 0;
    player->respawn_time = 0.0f;
    player->packet->kill_state = 0;
    player->packet->offscreen_time = 0.0f;
    player->api.effect_flags = 0;
    player->api.stopped = 0;
    player->api.shadow_terrain = 0;
    player->api.flat_terrain = 0;
    player->api.no_terrain = 0;
    player->api.no_shadow_terrain = 0;
    player->api.no_los_check = 0;
    player->api.ai_override = 0;
    player->api.ignore_antinodes = 0;
    player->api.halves.low |= APIOBJF_ORIGIN_BY_LOCATOR;
    player->api.halves.low ^= APIOBJF_ORIGIN_BY_LOCATOR;
    player->api.last_root_time = FLT_MAX;
    player->api.last_root_to_time = FLT_MAX;
    player->api.last_root_anim = 0;
    player->api.last_root_to_anim = 0;
    player->packet->boost = 1.0f;
    player->new_lights = 1;
    player->api.ground_before = NO_GROUND;
    player->packet->rattle_time = 0;
    player->offscreen_time = 0;
}

void NewPlayerCharacter(struct cr_obj_41d8_s *obj, s32 charId, s32 mode)
{
    if (charId != obj->unk1074 && (u32)charId <= 0x84U && lbl_80408DF0->unk1C[charId] != -1) {
        s8 saved1085;
        u8 saved1084;
        s32 savedF38;
        u32 saved20C_18;
        u8 saved40A;
        u32 savedF28_5;
        u8 saved40B;
        s32 savedF2C;
        s32 saved450;
        f32 saved7C;
        struct cr_save6_s saved3AC;
        s32 snapMode;
        s32 snapped;

        obj->unk1074 = charId;
        obj->characterModel = (char *)lbl_80408DF0->sets + lbl_80408DF0->unk1C[charId] * 0x54;
        obj->characterData = (struct cr_chardata_41d8_s *)(lbl_80408DF0->defs + charId * 0x48);
        saved1085 = obj->unk1085;
        savedF38 = obj->unkF38;
        saved20C_18 = obj->b20C.bit18;
        saved40A = obj->unk40A;
        savedF28_5 = obj->bF28.bit5;
        saved40B = obj->unk40B;
        savedF2C = obj->unkF2C;
        saved450 = obj->unk450;
        saved3AC = obj->unk3AC;
        saved7C = obj->unk7C;
        saved1084 = obj->unk1084;

        InitPlayerAI(obj);

        obj->bF28.bit5 = savedF28_5;
        obj->unkF38 = savedF38;
        obj->unk40A = saved40A;
        obj->unk40B = saved40B;
        obj->unk3AC = saved3AC;
        obj->unkF2C = savedF2C;
        obj->unk1024 = 1.0f;
        obj->unk450 = saved450;
        obj->drawFlags = *(u32 *)(obj->characterData->config + 0xA0);
        obj->playerPacket->unk7D6 = obj->characterData->config[0xC3];
        obj->playerPacket->unk7D7 = 4;

        ReleaseForce(obj, 0);
        fn_800A3224((char *)obj);

        obj->unk1087 = obj->characterData->config[0xE0];
        obj->unkB8 = obj->characterData->unk38;
        obj->unk1028 = obj->characterData->unk2C;
        obj->unk1014 = obj->characterData->unk30;
        obj->unk1018 = obj->characterData->unk34;
        obj->unk101C = obj->unk1014;
        obj->unk1020 = obj->unk1018;

        ScaleGameObject(obj);
        ResetAnimPacket(obj->unk8, -1);
        ResetPlayerContexts(obj->playerPacket);
        GetTopBot(obj);
        GameObjectDimensions(obj);

        obj->playerPacket->unk6F8 = 2.0f;
        obj->playerPacket->unk764 = lbl_8040902C;
        obj->bF28.bit20 = 1;
        InitPlayerShadow(obj);

        snapMode = (mode == 0xF) ? 2 : 1;
        snapped = 0;
        if (!(*(u32 *)(*(char **)((char *)lbl_80409410 + 0x1A8) + 4) & 0x20) && obj->unk220 != 2000000.0f) {
            if (obj->unk1074 == 0xF) {
                f32 h = obj->unk101C * obj->unkB8;
                obj->unk70 -= h;
                obj->unk94 -= h;
            }
            if (snapMode == 2) {
                obj->unk70 = (obj->unk18C - obj->unk101C * obj->unkB8) + 0.1f;
                obj->unkAC = obj->unk70;
                obj->unk94 = obj->unk70;
            }
            if (snapMode == 0 || !(obj->unk101C * obj->unkB8 + obj->unk70 > obj->unk220 + 0.1f)) {
                obj->unk70 = (obj->unk220 - obj->unk101C * obj->unkB8) + 0.1f;
                obj->unkAC = obj->unk70;
                obj->unk94 = obj->unk70;
                snapped = 1;
            }
            obj->unk7C = -1.0f;
        }

        ResetForceLineOfSight(obj);

        obj->unk1085 = saved1085;
        obj->bF28.bit7 = 0;
        obj->unk1084 = saved1084;
        obj->b20C.bit18 = saved20C_18;
        obj->unkF20 = 0.0f;
        if (obj->playerPacket->unk7B4 != 0) {
            obj->playerPacket->unk6BC = 1.0f;
        } else {
            obj->playerPacket->unk6BC = 0.0f;
        }
        obj->playerPacket->unk7CC = 0;
        if (!snapped) {
            obj->unk7C = saved7C;
        } else {
            obj->playerPacket->unk6E8 = lbl_804097B0;
        }
        if (obj->unk1074 == 0x75) {
            SetBOB((char *)obj);
        } else if (obj->unk1074 == 0x43) {
            obj->bF28.bit18 = qrand() <= 0x7FFF;
        }
    }
}

extern int makeplayerlist_freeplay asm("lbl_80409018");
extern char PlayerList[] asm("lbl_8040B024");
extern unsigned char PlayerHitPoints[] asm("lbl_8040AFBC");
extern unsigned char PlayerWeaponOn[] asm("lbl_8040B034");
extern int PlayerCoinTotal[] asm("lbl_803E04D0");
extern unsigned char PlayerActive[] asm("lbl_8040B02C");
extern APICHARACTERMODELLIST FreePlayModelList[] asm("lbl_803E82B4");
extern char PlayerList[8];
extern unsigned char PlayerHitPoints[8];
extern unsigned char PlayerWeaponOn[8];
extern unsigned char PlayerHover[8];
extern unsigned char PlayerActive[8];

int MakePlayerList(int count) {
    GameObject_s *creature;
    int number;
    int total;
    int i;

    number = 0;
    for (i = 0; i < count; i++) {
        creature = Player[i];
        if (creature) {
            if (makeplayerlist_freeplay) {
                PlayerList[number] = FreePlayModelList[i].character_id;
            } else {
                PlayerList[number] = creature->character_id;
            }
            PlayerActive[number] = creature->api.is_player;
            if (creature->packet->context == CONTEXT_WEAPONIN || creature->packet->weapon_moving == WEAPONMOVE_IN
                || (!creature->packet->weapon_out && !creature->packet->weapon_moving)) {
                PlayerWeaponOn[number] = 0;
            } else {
                PlayerWeaponOn[number] = 1;
            }
            PlayerCoinTotal[number] = creature->packet->coins.total;
            PlayerHover[number] = creature->packet->hover_phase == HOVERPHASE_HOVER && (creature->character_id != CHAR_YODA || !PlayerWeaponOn[number]);
            if (creature->api.dead) {
                PlayerHitPoints[number] = creature->max_hit_points;
            } else {
                PlayerHitPoints[number] = creature->hit_points;
            }
            number++;
        }
    }
    total = number;
    for (; number < MAX_PLAYERS; number++) {
        PlayerList[number] = -1;
    }
    makeplayerlist_freeplay = 0;
    return total;
}

void InitPlayerSabreLights(void)
{
    s32 i;
    s32 id;

    for (i = 0; i < 2; i++) {
        if (gPlayer1Pointer[i] != NULL) {
            *(s32 *)((char *)gPlayer1Pointer[i]->playerPacket + 0x820) = rtlDynamicAlloc();
            id = *(s32 *)((char *)gPlayer1Pointer[i]->playerPacket + 0x820);
            if (id != -1) {
                lbl_802DA01C[0] = (u32)((u8 *)gPlayer1Pointer[i]->characterData->config)[0xC5] / 255.0f;
                lbl_802DA01C[1] = (u32)((u8 *)gPlayer1Pointer[i]->characterData->config)[0xC6] / 255.0f;
                lbl_802DA01C[2] = (u32)((u8 *)gPlayer1Pointer[i]->characterData->config)[0xC7] / 255.0f;
                rtlDynamicSetType(id, 2);
                rtlDynamicSetColours(id, lbl_802DA01C, 0);
                rtlDynamicSetRadii(id, 0.0f, 1.25f);
            }
        }
    }
}

extern void RememberPlayerIDs_(int always, int first, int second) asm("RememberPlayerIDs");
extern int UsePlayerList asm("lbl_80409014");
extern APICHARACTERSYS *apicharsys asm("lbl_80408DF0");
extern int last_area asm("lbl_8040AF98");
extern int Area asm("lbl_804093C8");
extern int PLAYERCOUNT asm("lbl_80409128");
extern SOCKPOSITION OldPlrSPos[8] asm("lbl_802DA028");
extern GameObject_s *AddCreature_(int kind, int is_player) asm("AddCreature");
extern unsigned char PlayerHitPoints[8];
extern unsigned char PlayerWeaponOn[8];
extern unsigned char PlayerActive[8];
extern char PlayerList[8];

void InitPlayers(void) {
    char *kinds;
    int i;
    GameObject_s *creature;

    memset(Player, 0, sizeof(Player));
    PLAYERCOUNT = 0;
    if (WORLD->level_data->flags & LEVELFLAG_HAS_PLAYERS) {

        if (WORLD->area == AREA_MAP || FreePlay) {
            kinds = PlayerList;
        } else {
            if (UsePlayerList == USEPLAYERLIST_ALL) {
                kinds = PlayerList;
                if (kinds[0] != -1) {
                    if (apicharsys->indices[kinds[0]] == -1) {
                        kinds = WORLD->level_data->players;
                    } else if (kinds[1] != -1 && apicharsys->indices[kinds[1]] == -1) {
                        kinds = WORLD->level_data->players;
                    }
                }
            } else {
                kinds = WORLD->level_data->players;
            }
        }
        for (i = 0; kinds[i] != -1 && i < MAX_PLAYERS; i++) {
            creature = AddCreature_(kinds[i], 1);
            if (creature) {
                Player[PLAYERCOUNT] = creature;
                creature->packet->saved_sock = &OldPlrSPos[PLAYERCOUNT];
                Player[PLAYERCOUNT]->api.player_number = PLAYERCOUNT;
                PLAYERCOUNT++;
                creature->script_flags |= SCRIPTF_CAN_OPEN_DOORS;
                creature->max_hit_points = PLAYER_HIT_POINTS;

                if (UsePlayerList) {
                    creature->api.is_player = PlayerActive[creature->api.player_number];
                    if (Area != last_area) {
                        creature->packet->weapon_out = 0;
                        creature->packet->coins.total = 0;
                    } else if (UsePlayerList == USEPLAYERLIST_ALL) {
                        creature->packet->weapon_out = PlayerWeaponOn[creature->api.player_number];
                        creature->packet->coins.total = PlayerCoinTotal[creature->api.player_number];
                        creature->hit_points = PlayerHitPoints[creature->api.player_number];
                        if (creature->hit_points > creature->max_hit_points) {
                            creature->hit_points = creature->max_hit_points;
                        }
                    }
                } else {

                    if (!creature->api.index) {
                        creature->api.is_player = 1;
                    } else {
                        creature->api.is_player = 0;
                    }
                    PlayerHitPoints[creature->api.index] = creature->hit_points;
                }
                creature->api.sight = apicharsys->data[creature->character_id].game->view_range;
                creature->api.hear_distance = apicharsys->data[creature->character_id].game->hear_distance;
                creature->api.highest = apicharsys->data[creature->character_id].game->max_view_height;
                creature->api.lowest = apicharsys->data[creature->character_id].game->min_view_height;
                creature->ai.next_opponent_is_threat = 0;
                creature->noticed = 0;
                creature->last_hit_count = 0;
                creature->ai.nearest_opponent = 0;
                creature->ai.next_nearest_opponent = 0;
                creature->ai.next_nearest_opponent_range = FLT_MAX;
                creature->ai.opponent = 0;
                creature->ai.next_opponent = 0;
                creature->ai.next_opponent_range = FLT_MAX;
                creature->ai.known = 0;
                creature->alerted_by = 0;
                creature->alert_time = 0;
                creature->ai.antinode_time = 0;
                creature->ai.draws_attention = 0;
                creature->last_hit = NO_LAST_HIT;
                creature->spared = 0;
                creature->defend_time = 0;
                creature->was_hit = 0;
            }
        }
    }
    UsePlayerList = USEPLAYERLIST_NONE;
    if (Player[0]) {
        Player[0]->packet->force_seen_time = WORLD->player_memory[0];
    }
    if (Player[1]) {
        Player[1]->packet->force_seen_time = WORLD->player_memory[1];
    }
    RememberPlayerIDs_(0, Player[0] ? Player[0]->character_id : -1, Player[1] ? Player[1]->character_id : -1);
}

void InitAICreatures(char *arg0) {
    s32 i;
    s32 j;
    s32 r27;
    char *e;
    char *obj;
    u32 flags;
    f32 zero;
    struct CRLEVEL_s *lvl;

    if (lbl_80408FB4 == 0 && arg0 != NULL) {
        for (i = 0; i < *(s32 *)(arg0 + 0x10); i++) {
            e = *(char **)(arg0 + 0x14) + i * 0xA8;
            r27 = 0;
            j = 0;
            if (j < *(u8 *)(e + 0x5E)) {
            zero = lbl_8019FB9C[0];
            do {
                if ((u32)((u64)*(u32 *)(e + 0x60) >> j) & 1) {
                    obj = AddCreature(*(u8 *)(e + 0x5D), 1);
                    if (obj != NULL) {
                        lvl = lbl_80408DF0;
                        *(u32 *)(obj + 0x20C) &= ~0x80000;
                        *(u32 *)(obj + 0x208) |= 0x400;
                        if (*(u32 *)(lvl->defs + *(u8 *)(e + 0x5D) * 0x48 + 4) & 0x200) {
                            *(u32 *)(obj + 0x208) |= 4;
                        } else if (*(u32 *)(lvl->defs + *(u8 *)(e + 0x5D) * 0x48 + 4) & 4) {
                            *(u32 *)(obj + 0x208) |= 1;
                        }
                        if (*(u32 *)(lbl_80408DF0->defs + *(u8 *)(e + 0x5D) * 0x48 + 4) & 0x400) {
                            *(u32 *)(obj + 0x105C) |= 1;
                        }
                        if (*(u32 *)(lbl_80408DF0->defs + *(u8 *)(e + 0x5D) * 0x48 + 4) & 0x2000) {
                            *(u32 *)(obj + 0x105C) |= 4;
                        }
                        *(s8 *)(obj + 0x346) = i;
                        if (j == 0 && *(u8 *)(e + 0x5E) > 1 && *(f32 *)(e + 0x94) == zero) {
                            r27 = CreateAIGroup(arg0, *(u8 *)(e + 0x5F), *(f32 *)(e + 0x64), *(f32 *)(e + 0x68),
                                *(f32 *)(*(char **)(*(char **)(obj + 0x64) + 0x20) + 0x18));
                        }
                        if (r27 != 0) {
                            AddToAIGroup((void *)r27, obj);
                        }
                        *(s32 *)(obj + 0x398) = *(s32 *)(e + 0x80);
                        *(s32 *)(obj + 0x39C) = *(s32 *)(e + 0x84);
                    }
                }
                j++;
            } while (j < *(u8 *)(e + 0x5E));
            }
        }
        *(u32 *)(arg0 + 0x1378) &= ~0x8000;
    }
}
extern void AISysCharacterSetPath(void *, void *);
extern void AISysCharacterSetPathCnx(void *, void *, void *, u8);

extern struct CRVEC_s lbl_803E04C4;

struct cr_ai_char_sub_s {
    u8 pad0[0xC2];
    u8 hp;
    u8 fC3;
};

struct cr_ai_chardef_s {
    u8 pad0[0x20];
    struct cr_ai_char_sub_s *sub;
};

struct cr_ai_path6_s {
    u32 w[6];
}; /* 0x18 */

struct cr_ai_pathinfo_s {
    void *path;
    void *cnx;
    u8 dir;
};

struct cr_ai_respawn_s {
    u8 pad0[0x10];
    struct CRVEC_s pos;          /* 0x10 */
    s32 angle;                   /* 0x1C */
    struct cr_ai_pathinfo_s pathInfo; /* 0x20 */
};

struct cr_ai_entry_s {
    u8 pad0[0x20];
    char scriptName[0x10];       /* 0x20 */
    struct CRVEC_s pos;          /* 0x30 */
    s32 angle;                   /* 0x3C */
    struct cr_ai_pathinfo_s pathInfo; /* 0x40 */
    u8 pad4C[0xC];
    u32 flags58;                 /* 0x58 */
    u8 pad5C[3];
    u8 perRow;                   /* 0x5F */
    u8 pad60[4];
    f32 xSpacing;                /* 0x64 */
    f32 zSpacing;                /* 0x68 */
    u8 pad6C[0x2C];
    f32 viewDist;                /* 0x98 */
    f32 hearDist;                /* 0x9C */
    f32 maxViewH;                /* 0xA0 */
    f32 minViewH;                /* 0xA4 */
}; /* 0xA8 */

struct cr_aisys_s {
    u8 pad0[0x14];
    struct cr_ai_entry_s *entries;
};

struct cr_ai_group_row_s {
    struct cr_ai_path6_s pathInfo; /* 0x00 */
    struct CRVEC_s pos;            /* 0x18 */
    s32 angle;                     /* 0x24 */
    s32 f28;                       /* 0x28 */
    u8 pad2C;
    u8 f2D;                        /* 0x2D */
    u8 pad2E[2];
    u32 f30;                       /* 0x30 */
}; /* 0x34 */

struct cr_ai_group_s {
    u8 pad0[0x4C];
    u32 mask4C;                    /* 0x4C */
    u32 pad50;
    struct cr_ai_group_row_s rows[4]; /* 0x54 */
};

struct cr_ai_pkt_s {
    u8 pad0[0x7D6];
    u8 f7D6;
    u8 f7D7;
};

struct cr_ai_obj_s {
    u8 pad0[8];
    u8 f08[0x58];                  /* 0x08 */
    void *f60;                     /* 0x60 */
    struct cr_ai_chardef_s *charData; /* 0x64 */
    u8 pad68[4];
    struct CRVEC_s pos;            /* 0x6C */
    struct CRVEC_s vel;            /* 0x78 */
    u8 pad84[0xC];
    struct CRVEC_s pos90;          /* 0x90 */
    struct CRVEC_s pos9C;          /* 0x9C */
    struct CRVEC_s posA8;          /* 0xA8 */
    u8 padB4[4];
    f32 fB8;                       /* 0xB8 */
    u8 padBC[0x108];
    struct CRVEC_s pos1C4;         /* 0x1C4 */
    u8 pad1D0[0x3C];
    u32 f20C;                      /* 0x20C */
    u8 pad210[0x10];
    f32 f220;                      /* 0x220 */
    u8 pad224[0x10];
    f32 f234;                      /* 0x234 */
    f32 f238;                      /* 0x238 */
    f32 f23C;                      /* 0x23C */
    f32 f240;                      /* 0x240 */
    u8 pad244[0x3A];
    u16 f27E;                      /* 0x27E */
    u8 pad280[5];
    s8 f285;                       /* 0x285 */
    u8 pad286[9];
    u8 f28F;                       /* 0x28F */
    u8 pad290[0x10];
    u8 f2A0[0x80];                 /* 0x2A0 */
    struct CRVEC_s pos320;         /* 0x320 */
    f32 f32C;                      /* 0x32C */
    u8 pad330[0x10];
    s16 f340;                      /* 0x340 */
    u8 pad342[4];
    u8 entryIdx;                   /* 0x346 */
    u8 pad347[0x49];
    struct cr_ai_group_s *group;   /* 0x390 */
    u8 groupIdx;                   /* 0x394 */
    u8 groupCol;                   /* 0x395 */
    u8 groupRow;                   /* 0x396 */
    u8 pad397[0x15];
    struct cr_ai_path6_s pathInfo; /* 0x3AC */
    u8 pad3C4[0x14];
    s32 f3D8;                      /* 0x3D8 */
    u8 pad3DC[0x28];
    struct cr_ai_respawn_s *respawn; /* 0x404 */
    u8 pad408[2];
    u8 f40A;                       /* 0x40A */
    u8 f40B;                       /* 0x40B */
    u8 f40C;                       /* 0x40C */
    u8 pad40D[0x33];
    u32 f440;                      /* 0x440 */
    u8 pad444[0x10];
    s32 f454;                      /* 0x454 */
    u8 pad458[0xA94];
    struct cr_ai_pkt_s *pkt;       /* 0xEEC */
    u8 padEF0[0x34];
    u32 fF24;                      /* 0xF24 */
    u8 padF28[0x2C];
    struct nuvec_s fF54;           /* 0xF54 */
    u8 padF60[0xBC];
    f32 f101C;                     /* 0x101C */
    u8 pad1020[0x46];
    u16 f1066;                     /* 0x1066 */
    u16 f1068;                     /* 0x1068 */
    u8 pad106A[0xA];
    s16 f1074;                     /* 0x1074 */
    u8 pad1076[2];
    s16 f1078;                     /* 0x1078 */
    u8 pad107A[0xA];
    u8 f1084;                      /* 0x1084 */
    u8 f1085;                      /* 0x1085 */
    u8 pad1086[4];
    u8 f108A;                      /* 0x108A */
    u8 f108B;                      /* 0x108B */
    f32 f108C;                     /* 0x108C */
};

static inline s32 cr_set_on_surface(struct cr_ai_obj_s *arg0, s32 arg1) {
    s32 res = 0;
    if (!((*(u32 *)(*(u8 **)((u8 *)lbl_80409410 + 0x1A8) + 4)) & 0x20) && arg0->f220 != 2000000.0f) {
        if (arg0->f1074 == 0xF) {
            f32 dy = arg0->f101C * arg0->fB8;
            arg0->pos.y -= dy;
            arg0->pos90.y -= dy;
        }
        if (arg1 == 2) {
            f32 y2 = (*(f32 *)((u8 *)arg0 + 0x18C) - arg0->f101C * arg0->fB8) + 0.1f;
            arg0->pos90.y = y2;
            arg0->pos.y = y2;
            arg0->posA8.y = y2;
        }
        if (arg1 == 0 || !(arg0->f101C * arg0->fB8 + arg0->pos.y > arg0->f220 + 0.1f)) {
            f32 y = (arg0->f220 - arg0->f101C * arg0->fB8) + 0.1f;
            res = 1;
            arg0->pos.y = y;
            arg0->posA8.y = y;
            arg0->pos90.y = y;
        }
        arg0->vel.y = -1.0f;
    }
    return res;
}

void ResetAICreature(struct cr_ai_obj_s *obj, struct cr_aisys_s *aisys)
{
    if (obj != NULL && aisys != NULL) {
        struct cr_ai_chardef_s *cd;
        struct cr_ai_entry_s *entry;
        struct nuvec_s off;
        s32 angle;
        struct cr_ai_pathinfo_s *pinfo;
        void *portal;
        s16 room;

        InitPlayerAI(obj);
        fn_800A3224((char *)obj);
        ((void (*)(void *, s32))ReleaseForce)(obj, 0);
        ResetPlayerContexts(obj->pkt);

        cd = obj->charData;
        obj->f1084 = cd->sub->hp;
        obj->f1085 = obj->f1084;
        obj->pkt->f7D6 = cd->sub->fC3;
        obj->pkt->f7D7 = 4;

        entry = &aisys->entries[obj->entryIdx];
        if (entry->flags58 & 1) {
            obj->f440 |= 0x01000000;
        } else {
            obj->f440 &= ~0x01000000;
        }
        obj->f440 &= ~0x00001000;

        obj->f234 = entry->viewDist;
        obj->f238 = entry->hearDist;
        obj->f23C = entry->maxViewH;
        obj->f240 = entry->minViewH;

        off.x = entry->xSpacing * (f32)((s32)(obj->groupCol + 1) >> 1);
        if (obj->groupCol & 1) {
            off.x = -off.x;
        }
        off.y = 0.0f;
        off.z = -entry->zSpacing * (f32)(u32)obj->groupRow;

        if (obj->f454 != 0 && obj->respawn != NULL) {
            struct cr_ai_respawn_s *r;
            angle = obj->respawn->angle;
            NuVecRotateY(&off, &off, angle);
            NuVecAdd((struct nuvec_s *)&obj->pos, &off, (struct nuvec_s *)&obj->respawn->pos);
            r = obj->respawn;
            obj->respawn = NULL;
            pinfo = &r->pathInfo;
        } else {
            angle = entry->angle;
            NuVecRotateY(&off, &off, angle);
            NuVecAdd((struct nuvec_s *)&obj->pos, &off, (struct nuvec_s *)&entry->pos);
            pinfo = &entry->pathInfo;
        }

        obj->pos9C = lbl_803E04C4 = obj->pos90 = obj->posA8 = obj->pos;
        obj->vel = lbl_801D5964;
        InitPlayerShadow(obj);

        cr_set_on_surface(obj, 0);

        obj->f27E = (u16)angle;
        obj->f1066 = (u16)angle;
        obj->f1068 = (u16)angle;
        NuVecRotateAxis(&obj->fF54, (u16)angle, 1.0f);
        AISysCharacterSetPath(obj->f2A0, pinfo->path);
        AISysCharacterSetPathCnx(obj->f2A0, &obj->pos, pinfo->cnx, pinfo->dir);
        obj->f28F = 0;
        AIScriptProcessorInit(*(void **)((u8 *)lbl_80409410 + 0x2E8), obj->f2A0, obj->f2A0, entry, entry->scriptName, 0, 1, 0, 0);
        obj->f40B = 0;
        obj->f40A = 0xFF;
        obj->f340 = -1;
        AISysGetCharacterPathPos(*(void **)((u8 *)lbl_80409410 + 0x2E8), obj, obj->f2A0, 0xFF, obj->f285);
        ResetAnimPacket(obj->f08, 1);
        SetAnimTimeRandom(obj->f60, obj->f08);

        obj->pos320 = obj->pos;
        obj->f32C = 0.0f;
        obj->f3D8 = 0;
        obj->f108C = 0.0f;
        obj->f440 &= ~0x40;
        obj->fF24 |= 0x60;
        obj->f108A = 0;
        obj->f108B = 0;

        portal = *(void **)((u8 *)lbl_80409410 + 0x1C0);
        if (portal != NULL) {
            room = NuPortalWhichRoom(portal, &obj->pos90);
        } else {
            room = -1;
        }
        obj->f1078 = room;
        obj->f20C |= 0x80000;
        obj->f454++;
        obj->f40C = 2;

        if (obj->group != NULL) {
            struct cr_ai_group_row_s *row;
            obj->group->mask4C |= (u32)(1ULL << obj->groupIdx);
            row = &obj->group->rows[obj->groupRow];
            row->f2D |= (u32)(1ULL << (obj->groupIdx - obj->groupRow * entry->perRow));
            if (obj->groupCol == 0) {
                row->pos = obj->pos;
                row->pathInfo = obj->pathInfo;
                row->angle = obj->f27E;
                row->f30 &= ~0x40000000;
                row->f28 = 0;
            }
        }

        obj->pos1C4 = obj->pos;
    }
}

extern f32 AnimDuration(s32, s32, s32, f32, f32);
extern f32 lbl_8040AF3C;

typedef struct {
    u8 pad00[8];
    u16 flags;
    u8 min;
    u8 max;
} CreatureAnimEntry;

typedef struct {
    u8 pad00[8];
    CreatureAnimEntry **entries;
    s32 *present;
} CreatureAnimSet;

static inline void resetIdleHelper(char *obj, s32 mode) {
    *(s16 *)(obj + 0x50) = 1;
    *(f32 *)(obj + 0x24) = 0.0f;
    *(f32 *)(obj + 0x28) = (f32)qrand() * 1.5259022e-05f * 7.0f + 8.0f;
    if (mode > 0) {
        *(f32 *)(obj + 0x20) = 0.0f;
        if (mode > 1) {
            *(s16 *)(obj + 0x52) = -1;
        }
    }
}

extern void ResetAICreature_(GameObject_s *obj, aisys_s *all) asm("ResetAICreature");
extern GAMESAVE Game asm("lbl_803E0298");
extern int NuStrICmp(char *a, char *b);
extern void AIScriptProcessorInit_(aisys_s *system, void *unused, AISCRIPTPROCESS_s *processor, AICREATURE_s *from,
    char *name, char *state_name, int or_default, aiscript_s *script, aistate_s *state) asm("AIScriptProcessorInit");

void ResetAICreatures(aisys_s *all) {
    GameObject_s *creature;
    int i;

    if (!all || all->placed) {
        return;
    }
    all->placed = 1;
    creature = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; i++, creature++) {
        if (creature->api.exists && creature->api.is_creature) {
            creature->api.active = 0;
            if (WORLD->progress && WORLD->progress->creatures & (uint64)1 << i) {
                creature->ai.spawn_state = AISPAWN_NO_MORE;
                creature->api.dead = DEATH_SHRINK;
            } else {
                AICREATURE_s *spawn = &all->creatures[creature->ai.creature];

                creature->ai.spawn_count = 0;
                creature->ai.spawn_state = AISPAWN_NOT_YET;
                AIScriptProcessorInit_(WORLD->aisys, &creature->ai.process.first, &creature->ai.process, spawn,
                    spawn->script, "InActive", 1, 0, 0);
                if (creature->ai.process.state && creature->ai.process.state->name
                    && !NuStrICmp(creature->ai.process.state->name, "InActive")) {
                    spawn->activation = AIACTIVATE_BY_SCRIPT;
                }
                if (spawn->activation == AIACTIVATE_AT_ONCE) {
                    if (Game.difficulty >= spawn->activate_difficulty) {
                        if (spawn->count > 1 && spawn->member_interval > 0.0f && creature->ai.member) {
                            creature->ai.spawn_wait = spawn->member_interval * (float)creature->ai.member;
                            creature->ai.spawn_state = AISPAWN_WAITS;
                        } else {
                            ResetAICreature_(creature, all);
                        }
                    } else {
                        creature->ai.spawn_state = AISPAWN_NO_MORE;
                    }
                }
            }
        }
    }
}

#define FILE_NAME creatureSourceFile

extern void SetBOB_(GameObject_s *creature) asm("SetBOB");
extern float default_mover_extra asm("lbl_80409028");
extern void ResetCharacterIdle_(GameObject_s *creature, int depth) asm("ResetCharacterIdle");
extern void ResetAnimPacket_(ANIMPACKET_s *packet, int animation) asm("ResetAnimPacket");
extern void ResetPlayerPacket(PLAYERPACKET_s *data, CHARACTERDATA *character) asm("fn_800A30A8");
extern ErrorFunction *NuErrorProlog(char *file, int line);
extern GAMEPAD_s GamePad[MAX_GAMEPADS] asm("lbl_803D9A58");
extern GameObject_s *AddGameObject(void);
extern int addcreature_override_id_check asm("lbl_80409024");
extern int qrand_(void) asm("qrand");
extern void ScaleGameObject_(GameObject_s *obj) asm("ScaleGameObject");

static inline int coin(void) {
    return qrand_() < 0x8000;
}

static inline void SetGameObjectCharacterData_(GameObject_s *creature) {
    creature->collision_locator = creature->api.character->game->collision_locator;
    creature->api.scale = creature->api.character->scale;
    creature->radius = creature->api.character->radius;
    creature->min_y = creature->api.character->min_y;
    creature->max_y = creature->api.character->max_y;
    creature->bottom = creature->min_y;
    creature->top = creature->max_y;
    ScaleGameObject_(creature);
}

GameObject_s *AddCreature(int kind, int is_player) {
    NUVEC position;
    GameObject_s *creature;
    void **anims;
    int i;

    memset(&position, 0, sizeof(position));
    addcreature_override_id_check = 0;
    if (kind < 0) {
        return 0;
    }
    if (kind >= CHARACTER_COUNT) {
        return 0;
    }
    if (apicharsys->indices[kind] == -1) {
        return 0;
    }

    creature = AddGameObject();
    if (!creature) {
        return 0;
    }
    creature->api.character = &apicharsys->data[kind];
    creature->layers = creature->api.character->game->layers_high;
    creature->api.halves.low = 0;
    creature->packet = &creature->ownpacket;
    memset(&creature->ownpacket, 0, sizeof(creature->ownpacket));
    creature->api.player_number = -1;
    creature->packet->start_pos = creature->api.index;
    position = *PlayerStartPos_(creature);
    creature->api.halves.low |= APIOBJF_BIT1;
    if (is_player) {
        creature->api.halves.low |= APIOBJF_RESPAWNS;
    }
    if (!(WORLD->level_data->flags & LEVELFLAG_SPACE_BASED)) {
        creature->api.halves.low |= APIOBJF_CASTS_SHADOW;
    }

    creature->packet->controller = 0;
    for (i = 0; i < MAX_GAMEPADS; i++) {
        if (!GamePad[i].used) {
            creature->packet->controller = &GamePad[i];
            GamePad[i].used = 1;
            break;
        }
    }
    if (!creature->packet->controller) {
        NuErrorProlog(FILE_NAME, 8435)("AddCreature: unable to allocator gamepad");
    }
    creature->packet->controller->stick_kind = 1;
    creature->hit_points = creature->max_hit_points = creature->api.character->game->hit_points;
    ResetPlayerPacket(creature->packet, creature->api.character);
    creature->api.push = v000;
    creature->packet->shield_hit_points = creature->api.character->game->shield_hit_points;
    creature->packet->hearts = PLAYER_HIT_POINTS;
    creature->packet->coins.i_obj = -1;
    creature->character_id = kind;
    creature->api.model = &apicharsys->characters[apicharsys->indices[kind]];
    creature->ai.creature = NO_AICREATURE;
    SetGameObjectCharacterData_(creature);
    creature->api.before = position;
    creature->api.position = creature->api.before;
    creature->api.middle_before = position;
    creature->api.middle = creature->api.middle_before;
    creature->death_duration = 0.5f;
    GetTopBot_(creature);
    GameObjectDimensions_(creature);

    creature->api.anim.playing = ANIM_IDLE;
    if (creature->api.model) {
        anims = creature->api.model->anims;
        if (!anims[ANIM_IDLE]) {
            for (i = 0; i < ANIM_COUNT; i++) {
                if (anims[i]) {
                    break;
                }
            }
            if (i < ANIM_COUNT) {
                creature->api.anim.playing = i;
            }
        }
    }

    ResetAnimPacket_(&creature->api.anim, creature->api.anim.playing);
    ResetCharacterIdle_(creature, 2);
    ResetLights(&creature->api.position, &creature->lights);
    if (kind == CHAR_DESTROYER) {
        creature->ai.move_radius = creature->api.character->game->shield_radius + default_mover_extra;
    } else {
        creature->ai.move_radius = creature->api.width + default_mover_extra;
    }
    GameObjectOrigin_(creature);
    if (creature->character_id == CHAR_BOB) {
        SetBOB_(creature);
    } else if (creature->character_id == CHAR_GEONOSIAN) {
        creature->variant = coin();
    }
    creature->api.safe_position = creature->api.position;
    return creature;
}

void fn_800A5A3C(char *obj) {
    s32 list[0x60];
    s32 count = 0;
    s32 i;
    CreatureAnimSet *anim = *(CreatureAnimSet **)(obj + 0x60);

    for (i = 0; i < 0x60; i++) {
        if (anim->present[i] != 0 && (anim->entries[i]->flags & 0x10)) {
            list[count++] = i;
        }
    }

    if (count > 0) {
        s32 repeats;
        s32 min;
        s32 max;
        CreatureAnimEntry *entry;

    retry:
        if (count > 1) {
            i = qrand() / ((0xFFFF / count) + 1);
        } else {
            i = 0;
        }
        *(s16 *)(obj + 0x50) = list[i];
        if (count > 1 && *(s16 *)(obj + 0x50) == *(s16 *)(obj + 0x52)) {
            goto retry;
        }

        repeats = 1;
        entry = (*(CreatureAnimSet **)(obj + 0x60))->entries[*(s16 *)(obj + 0x50)];
        min = entry->min;
        if (min > 0) {
            repeats = min;
            max = entry->max;
            if (max > 0 && max > repeats) {
                repeats += qrand() / ((0xFFFF / (max - repeats)) + 1);
            }
        }
        *(s16 *)(obj + 0x52) = *(s16 *)(obj + 0x50);
        if (repeats > 1 && !((*(CreatureAnimSet **)(obj + 0x60))->entries[*(s16 *)(obj + 0x50)]->flags & 2)) {
            repeats = 1;
        }
        *(f32 *)(obj + 0x24) = 0.0f;
        *(f32 *)(obj + 0x28) = AnimDuration(*(s16 *)(obj + 0x1074), *(s16 *)(obj + 0x50), 0, 0.0f, 0.0f) * (f32)repeats - lbl_8040AF3C;
    } else {
        resetIdleHelper(obj, 0);
    }
}

void fn_800A5C64(char *obj)
{
    f32 dt;
    f32 a;
    f32 b;
    f32 lim;

    if (*(s32 *)(obj + 0x60) != 0) {
        if (*(s16 *)(obj + 0x4E) == 1) {
            dt = lbl_80408E9C;
            a = *(f32 *)(obj + 0x20);
            b = *(f32 *)(obj + 0x24);
            lim = *(f32 *)(obj + 0x28);
            a += dt;
            b += dt;
            *(f32 *)(obj + 0x20) = a;
            *(f32 *)(obj + 0x24) = b;
            if (b >= lim) {
                if (*(s16 *)(obj + 0x50) == 1) {
                    fn_800A5A3C(obj);
                } else {
                    creatureResetTimer(obj);
                }
            }
            *(s16 *)(obj + 0x4E) = *(s16 *)(obj + 0x50);
        } else {
            creatureResetTimer(obj);
        }
    }
}

#define TOGGLE_BACK PAD_L1
#define TOGGLE_FORTH PAD_R1

extern int PlaySfx(char *name, NUVEC *position) asm("fn_8006DCD4");
extern APICHARACTERMODELLIST PlrList[PLRLIST_COUNT] asm("lbl_801D5358");
extern void NewPlayerCharacter_(GameObject_s *obj, int kind, int from) asm("NewPlayerCharacter");
extern int Collected(int kind) asm("fn_800AC304");
extern int CollectIndex_(int kind) asm("CollectIndex");
extern int VehicleArea asm("lbl_8040AFB8");
extern float TOGGLEHOLDTIME asm("lbl_8040902C");
extern float TOGGLEREPEATTIME asm("lbl_80409030");
extern float FRAMETIME asm("lbl_80408E9C");
extern struct GAMEPAD_s *ViewCamGetGamePad(void) asm("fn_800AFF48");
extern int MiniCutCam asm("lbl_8040AFA8");

void TogglePlayerCharacter(GameObject_s *obj, int way, int sound) {
    float wait = obj->packet->toggle_time;
    int kind;
    int back;
    int forth;
    int back_buttons;
    int forth_buttons;
    int i;
    int tries;
    int found;
    int collectable;

    if (WORLD->area == AREA_MAP || VehicleArea || !FreePlay) {
        return;
    }
    if ((MiniCutCam && obj->api.is_player && !obj->api.ai_override) || obj->api.dead
        || obj->packet->controller == ViewCamGetGamePad()
        || obj->packet->context == CONTEXT_TELEPORT || obj->packet->context == CONTEXT_BIGJUMP) {
        obj->packet->toggle_time = TOGGLEHOLDTIME;
        return;
    }
    kind = obj->character_id;
    if (way) {
        back = 0;
        forth = 0;
        if (way > 1) {
            forth = 1;
        } else {
            back = 1;
        }
    } else {

        back_buttons = TOGGLE_BACK;
        forth_buttons = TOGGLE_FORTH;
        back = obj->packet->controller->pressed & back_buttons;
        forth = obj->packet->controller->pressed & forth_buttons;
        if (back && forth) {
            back = forth = 0;
        }

        if (!back && !forth && obj->api.is_player) {
            back = obj->packet->controller->held & back_buttons;
            forth = obj->packet->controller->held & forth_buttons;
            if (back && forth) {
                back = forth = 0;
            }
            if (back || forth) {
                obj->packet->toggle_time -= FRAMETIME;
                if (obj->packet->toggle_time <= 0.0f) {
                    obj->packet->toggle_time = TOGGLEREPEATTIME;
                } else {
                    back = forth = 0;
                }
            } else {
                obj->packet->toggle_time = TOGGLEHOLDTIME;
            }
        }
        wait = obj->packet->toggle_time;
    }

    if (back || forth) {
        for (i = 0; i < PLRLIST_COUNT; i++) {
            if (obj->character_id == PlrList[i].character_id) {
                break;
            }
        }
        if (i < PLRLIST_COUNT) {
            found = 0;
            tries = 0;
            do {
                if (back) {
                    i--;
                    if (i == -1) {
                        i = PLRLIST_COUNT - 1;
                    }
                } else {
                    i++;
                    if (i == PLRLIST_COUNT) {
                        i = 0;
                    }
                }
                tries++;
                if (apicharsys->indices[PlrList[i].character_id] == -1) {
                    found = 0;
                } else {
                    if (VehicleArea) {
                        if (!PlrList[i].animated) {
                            continue;
                        }
                    } else {
                        if (PlrList[i].animated) {
                            continue;
                        }
                        collectable = CollectIndex_(PlrList[i].character_id) != -1;
                        if (!obj->api.is_player && !collectable) {
                            continue;
                        }
                        if (!collectable || !Collected(PlrList[i].character_id)) {
                            continue;
                        }
                    }
                    found = 1;
                }
            } while (tries <= PLRLIST_COUNT && !found && PlrList[i].character_id != obj->character_id);
            if (tries < PLRLIST_COUNT) {
                NewPlayerCharacter_(obj, PlrList[i].character_id, kind);
                RememberPlayerIDs_(0, Player[0] ? Player[0]->character_id : -1,
                    Player[1] ? Player[1]->character_id : -1);
                obj->packet->toggle_time = wait;
                if (sound) {
                    PlaySfx("ToggleChar", &obj->api.middle);
                }
            }
        }
    }
}

void KeepGunshipOnScreen(struct NUGAMEOBJECT_s *obj)
{
    struct creature_vec_s v0;
    struct creature_vec_s rot;
    struct creature_vec_s out;
    struct creature_vec_s *vel = (struct creature_vec_s *)((char *)obj + 0x78);
    struct creature_vec_s *pos = (struct creature_vec_s *)((char *)obj + 0x90);
    f32 speed;
    f32 count;

    v0 = *vel;
    speed = *(f32 *)((char *)obj->characterData->config + 0x18) * 5.0f;
    count = 0.0f;
    if (OnOrInsidePlane(pos, &lbl_803E8340.pos, &lbl_803E8340.dir, NULL, NULL, 0.0f)) {
        NuVecRotateY(&rot, &lbl_803E8388, 0x6000);
        fn_800A616C_project_vel(&out, vel, &rot, speed);
        count += 1.0f;
    }
    if (OnOrInsidePlane(pos, &lbl_803E8328.pos, &lbl_803E8328.dir, NULL, NULL, 0.0f)) {
        NuVecRotateY(&rot, &lbl_803E8388, 0xA000);
        fn_800A616C_project_vel(&out, vel, &rot, speed);
        count += 1.0f;
    }
    if (OnOrInsidePlane(pos, &lbl_803E8310.pos, &lbl_803E8310.dir, NULL, NULL, 0.0f)) {
        NuVecRotateY(&rot, &lbl_803E8388, 0x2000);
        fn_800A616C_project_vel(&out, vel, &rot, speed);
        count += 1.0f;
    }
    if (OnOrInsidePlane(pos, &lbl_803E8358.pos, &lbl_803E8358.dir, NULL, NULL, 0.0f)) {
        NuVecRotateY(&rot, &lbl_803E8388, 0xE000);
        fn_800A616C_project_vel(&out, vel, &rot, speed);
        count += 1.0f;
    }
    if (count > 0.0f) {
        count = 1.0f / count;
        *(f32 *)((char *)obj + 0x210) = out.x * count;
        *(f32 *)((char *)obj + 0x218) = out.z * count;
    }
}

s32 MovePlayer_CIRCLE(void *);
s32 MovePlayer_IN(void *);
void MovePlayer_PIVOT(void *);
void MovePlayer_ROTATIONAL(void *);
s32 NuAngAdd(s32, s32);
s32 NuAngSub(s32, s32);
s32 fn_8000ABDC(f32, f32);
void APIObjectVelocities(void *);
s32 fn_800AFF48(void);
void GameObjectOrigin(void *);
s32 MovePlayer_POD(void *);
s32 MovePlayer_DIRECTIONAL(void *);
s32 MovePlayer_TWIST(void *);
s32 ShoveSystemCheckGameObject(void *);
s32 ChrisMovePlayer_JediStarFighter_Twist(void *);
extern s32 gDebugLiftPlayerEnabled;
extern struct nuvec_s lbl_801B0ECC;
extern s32 lbl_803E0278[];
extern u8 lbl_803E028C[];
extern s32 lbl_80409034;
extern s32 lbl_80409038;
extern s32 lbl_80409118;
extern s32 lbl_804093C8;
extern f32 lbl_804099AC;
extern f32 lbl_804099B0;
extern s32 lbl_8040AFA8;

struct mp_pad_s {
    u8 pad0[0x79];
    u8 lx;
    u8 ly;
};

struct mp_ctrl_s {
    struct mp_pad_s *pad;
    s32 btn4;
    s32 btn8;
    u8 padC[0x25 - 0xC];
    u8 b25;
    u16 u26;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    u8 pad40[0x54 - 0x40];
    s32 unk54;
    union {
        u16 h;
        u32 w;
    } u58;
};

struct mp_pl_s {
    u8 pad0[0x61C];
    struct mp_ctrl_s *ctrl;
    u8 pad620[0x730 - 0x620];
    f32 f730;
    u8 pad734[0x784 - 0x734];
    f32 f784;
    u8 pad788[0x7C4 - 0x788];
    s8 b7C4;
    u8 pad7C5[0x7D5 - 0x7C5];
    u8 b7D5;
    u8 pad7D6;
    u8 b7D7;
    u8 pad7D8[0x7E5 - 0x7D8];
    s8 b7E5;
};

struct mp_charinfo_s {
    u8 pad0[0x10];
    f32 walkSpd;
    f32 runSpd;
    f32 sprintSpd;
};

struct mp_sub64_s {
    u8 pad0[0x20];
    struct mp_charinfo_s *info;
};

struct mp_obj_s {
    u8 pad0[0x10];
    f32 f10;
    f32 f14;
    u8 pad18[0x45 - 0x18];
    u8 b45;
    s16 s46;
    s16 s48;
    u8 pad4A[0x60 - 0x4A];
    void *unk60;
    struct mp_sub64_s *unk64;
    u8 pad68[4];
    struct nuvec_s v6C;
    struct nuvec_s v78;
    struct nuvec_s v84;
    struct nuvec_s v90;
    struct nuvec_s v9C;
    struct nuvec_s vA8;
    u8 padB4[0x208 - 0xB4];
    s32 flags208;
    s32 flags20C;
    u8 pad210[0x21C - 0x210];
    f32 f21C;
    f32 f220;
    u8 pad224[0x270 - 0x224];
    struct nuvec_s v270;
    u16 u27C;
    u16 u27E;
    u8 pad280[4];
    s8 b284;
    u8 b285;
    u8 b286;
    u8 pad287[5];
    u8 b28C;
    u8 pad28D[2];
    s8 b28F;
    u8 pad290[0x330 - 0x290];
    struct nuvec_s v330;
    u8 pad33C[0x350 - 0x33C];
    u8 b350;
    u8 b351;
    u8 pad352[0x43C - 0x352];
    s32 unk43C;
    s32 flags440;
    u8 pad444[0xEEC - 0x444];
    struct mp_pl_s *pl;
    u8 padEF0[8];
    s32 unkEF8;
    u8 padEFC[8];
    f32 fF04;
    u8 padF08[8];
    f32 fF10;
    f32 fF14;
    u8 padF18[0xC];
    s32 flagsF24;
    union {
        s32 w;
        struct {
            u32 b31_25 : 7;
            u32 b24 : 1;
            u32 b23_18 : 6;
            u32 b17 : 1;
            u32 b16_14 : 3;
            u32 b13 : 1;
            u32 b12 : 1;
            u32 b11 : 1;
            u32 b10_0 : 11;
        } bf;
    } flagsF28;
    u8 padF2C[8];
    f32 fF34;
    u8 padF38[0x1064 - 0xF38];
    s16 s1064;
    u8 pad1066[0x1074 - 0x1066];
    s16 s1074;
    u8 pad1076[8];
    s8 b107E;
    u8 pad107F[6];
    s8 b1085;
    u8 pad1086[0x1090 - 0x1086];
    s16 s1090;
};

enum { SLIDE_NONE, SLIDE_WALKER, SLIDE_VEHICLE };

extern PLAYPLANE PlayPlane[6] asm("lbl_803E82F8");
extern GameCamera GameCam asm("MenuHeader");
extern int OnOrInsidePlane_(NUVEC *position, NUVEC *point, NUVEC *normal, NUVEC *to, float radius,
    float *to_distance) asm("OnOrInsidePlane");
extern void KeepGunshipOnScreen_(GameObject_s *creature) asm("KeepGunshipOnScreen");
extern int GetMenuID_(void) asm("GetMenuID");
extern int newgamecam asm("lbl_80409118");

static inline void DeflectPlayer(NUVEC *normal, NUVEC *move, NUVEC *to, int mode) {
    float up = ((normal->x * -move->x) + (normal->y * -move->y) + (normal->z * -move->z));

    if (mode == SLIDE_VEHICLE) {
        up += (FRAMETIME * 0.015f);
    } else if (mode == SLIDE_WALKER) {
        up -= (FRAMETIME * 0.006f);
    }
    to->x = (normal->x * up) + move->x;
    to->y = (normal->y * up) + move->y;
    to->z = (normal->z * up) + move->z;
}

void KeepOnScreen(GameObject_s *obj) {
    NUVEC way;
    float time = obj->packet->offscreen_time;
    float speed;
    int pushed;
    int side;

    obj->packet->offscreen_time = 0.0f;
    if (newgamecam) {
        return;
    }
    if (VehicleArea && WORLD->level != LEVEL_GUNSHIP_A) {
        return;
    }

    if (!obj->api.is_player || obj->api.dead || obj->packet->kill_state || !obj->seen_on_screen
        || obj->packet->context == CONTEXT_TELEPORT || obj->packet->context == CONTEXT_ZIPUP
        || obj->packet->context == CONTEXT_BIGJUMP || MiniCutCam
        || GetMenuID_() != MENU_NONE) {
        return;
    }
    if (WORLD->level == LEVEL_GUNSHIP_A) {
        if (GameCam.mode == CAMERA_GUNSHIP) {
            KeepGunshipOnScreen_(obj);
        }
        return;
    }

    if (obj == Player[0] && Player[1]
        && (!Player[1]->api.is_player || Player[1]->packet->kill_state)) {
        return;
    }
    if (obj == Player[1] && Player[0]
        && (!Player[0]->api.is_player || Player[0]->packet->kill_state)) {
        return;
    }
    speed = obj->api.character->game->walk_speed;
    way = obj->api.velocity;
    pushed = 0;
    if (OnOrInsidePlane_(&obj->api.middle, &PlayPlane[0].point, &PlayPlane[0].normal, 0, 0.0f, 0)) {
        DeflectPlayer(&PlayPlane[0].normal, &way, &way, SLIDE_NONE);
        way.x += (PlayPlane[0].normal.x * speed);
        way.z += (PlayPlane[0].normal.z * speed);
        pushed = 1;
    }

    if (OnOrInsidePlane_(&obj->api.middle, &PlayPlane[2].point, &PlayPlane[2].normal, 0, -obj->api.width, 0)) {
        DeflectPlayer(&PlayPlane[2].normal, &obj->api.velocity, &way, SLIDE_NONE);
        way.x += (PlayPlane[2].normal.x * speed);
        way.z += (PlayPlane[2].normal.z * speed);
        pushed = 1;
    } else if (OnOrInsidePlane_(&obj->api.middle, &PlayPlane[1].point, &PlayPlane[1].normal, 0, -obj->api.width, 0)) {
        DeflectPlayer(&PlayPlane[1].normal, &obj->api.velocity, &way, SLIDE_NONE);
        way.x += (PlayPlane[1].normal.x * speed);
        way.z += (PlayPlane[1].normal.z * speed);
        pushed = 1;
    }

    side = -1;
    if (OnOrInsidePlane_(&obj->api.middle, &PlayPlane[4].point, &PlayPlane[4].normal, 0, 0.0f, 0)) {
        if (GameCam.forward.y <= 0.0f) {
            side = 0;
        } else {
            side = 5;
        }
    } else if (OnOrInsidePlane_(&obj->api.middle, &PlayPlane[3].point, &PlayPlane[3].normal, 0, 0.0f, 0)) {
        if (GameCam.forward.y <= 0.0f) {
            side = 5;
        } else {
            side = 0;
        }
    }
    if (side != -1) {
        DeflectPlayer(&PlayPlane[side].normal, &obj->api.velocity, &way, SLIDE_NONE);
        way.x += (PlayPlane[side].normal.x * speed);
        way.z += (PlayPlane[side].normal.z * speed);
        pushed = 1;
    }
    if (pushed) {
        obj->api.push.x = way.x;
        obj->api.push.z = way.z;
        obj->packet->offscreen_time = time + FRAMETIME;
    } else {
        obj->packet->offscreen_time = 0.0f;
    }
}

void MovePlayer(void *arg0_v) {
    struct mp_obj_s *arg0 = (struct mp_obj_s *)arg0_v;
    struct nuvec_s sp8;
    struct nuvec_s sp18;
    struct nuvec_s sp28;
    struct mp_pl_s *pl = arg0->pl;
    struct mp_ctrl_s *ctrl = pl->ctrl;
    struct mp_pad_s *pad = ctrl->pad;
    f32 dist;
    f32 inv;
    f32 sx;
    f32 sy;

    if ((u8)pl->b7E5 != 1 || (s32)pl->ctrl != fn_800AFF48()) {
        arg0->pl->b7C4 = 0;
        arg0->v9C = arg0->v6C;
        arg0->vA8 = arg0->v90;
        arg0->b286 = arg0->b285;
        arg0->f21C = arg0->f220;
        ctrl->f38 = ctrl->f28;
        ctrl->u58.h = ctrl->u26;
        arg0->flagsF28.bf.b13 = 0;
        if (arg0->b28C != 0) {
            arg0->fF34 = 0.0f;
        } else {
            arg0->fF34 += lbl_80408E9C;
        }
        if (arg0->pl->b7D5 != 0) {
            arg0->pl->f784 += lbl_80408E9C;
        }
        if (!arg0->flagsF28.bf.b11) {
            s8 state = arg0->b28F;
            if (state != 0) {
                return;
            }
            ctrl->u58.w &= ~0x1000;
            ctrl->f3C = 0.0f;
            arg0->s1090 = -1;
            arg0->flagsF28.bf.b17 = 0;
            if ((arg0->flags20C & 0x01800000) != 0x01000000) {
                if (arg0->flagsF28.bf.b24) {
                    ctrl->f28 = 0.0f;
                    arg0->pl->ctrl->btn4 = state;
                    arg0->pl->ctrl->btn8 = state;
                } else if ((u32)((u8)arg0->pl->b7E5 - 1) <= 2U || arg0->b351 == 1) {
                    if (((lbl_80409410->unk1A8->flags & 0x20) && arg0->s1074 == 0x36) || arg0->b351 == 1) {
                        NuVecSub(&sp28, &arg0->v330, &arg0->v6C);
                        NuVecRotateY(&sp28, &sp28, -(s32)arg0->u27E);
                        NuVecRotateX(&sp28, &sp28, -(s32)arg0->u27C);
                        NuVecRotateY(&sp28, &sp28, 0x8000);
                        if (sp28.x != 0.0f || sp28.y != 0.0f || sp28.z != 0.0f) {
                            dist = NuFsqrt(sp28.z * sp28.z + (sp28.x * sp28.x + sp28.y * sp28.y));
                            ctrl->f28 = dist / 0.1f;
                            if (ctrl->f28 > 1.0f) {
                                ctrl->f28 = 1.0f;
                            }
                            inv = 1.0f / dist;
                            ctrl->f2C = -((f32)(f64)NuAngAdd(0, fn_8000ABDC(sp28.x, -sp28.z)) * inv) / (f32)(f64)lbl_80409038;
                            if (ctrl->f2C > 1.0f) {
                                ctrl->f2C = 1.0f;
                            } else if (ctrl->f2C < -1.0f) {
                                ctrl->f2C = -1.0f;
                            }
                            ctrl->f30 = -((f32)(f64)NuAngAdd(0, fn_8000ABDC(sp28.y, dist)) * inv) / (f32)(f64)lbl_80409034;
                            if (ctrl->f30 > 1.0f) {
                                ctrl->f30 = 1.0f;
                            } else if (ctrl->f30 < -1.0f) {
                                ctrl->f30 = -1.0f;
                            }
                            ctrl->u26 = fn_8000ABDC(ctrl->f2C, ctrl->f30);
                        } else {
                            ctrl->f28 = 0.0f;
                            ctrl->f2C = 0.0f;
                            ctrl->f30 = 0.0f;
                        }
                        ctrl->b25 = 1;
                    } else {
                        ctrl->f28 = 0.0f;
                        ctrl->f2C = 0.0f;
                        ctrl->f30 = 0.0f;
                        ctrl->b25 = 1;
                    }
                } else {
                    sp28.x = arg0->v330.x - arg0->v6C.x;
                    sp28.z = arg0->v330.z - arg0->v6C.z;
                    if (sp28.x != 0.0f || sp28.z != 0.0f) {
                        dist = NuFsqrt(sp28.x * sp28.x + sp28.z * sp28.z);
                        ctrl->f28 = dist / 0.1f;
                        if (ctrl->f28 > 1.0f) {
                            ctrl->f28 = 1.0f;
                        }
                        inv = 1.0f / dist;
                        ctrl->f2C = sp28.x * inv;
                        ctrl->f30 = sp28.z * inv;
                        ctrl->u26 = fn_8000ABDC(ctrl->f2C, ctrl->f30);
                        ctrl->u26 = NuAngSub(ctrl->u26, lbl_803E0278[0]);
                    } else {
                        ctrl->f28 = 0.0f;
                        ctrl->f2C = 0.0f;
                        ctrl->f30 = 0.0f;
                    }
                    ctrl->b25 = 1;
                }
                if (arg0->unkEF8 != 0) {
                    ctrl->f28 = 0.0f;
                } else {
                    f32 sprint = (arg0->fF10 != 0.0f) ? arg0->fF10 : arg0->unk64->info->sprintSpd;
                    f32 run = (arg0->fF14 != 0.0f) ? arg0->fF14 : arg0->unk64->info->runSpd;
                    if (arg0->flags440 & 0x1000) {
                        ctrl->f28 = 0.0f;
                    } else if (arg0->flagsF24 & 0x400) {
                        ctrl->f28 *= arg0->pl->f730 * arg0->fF04;
                        if (ctrl->f28 < 0.0f) {
                            ctrl->f28 = -ctrl->f28;
                        }
                    } else {
                        ctrl->f28 *= sprint;
                    }
                    if (!(arg0->flags440 & 0x800) && ctrl->f28 < arg0->unk64->info->walkSpd * 0.5f) {
                        ctrl->f28 = 0.0f;
                    }
                    if (!(arg0->flags440 & 0x10000000)) {
                        u8 mode = arg0->b350;
                        if (mode != 0) {
                            if (mode == 1) {
                                if (ctrl->f28 > run) {
                                    ctrl->f28 = run;
                                }
                            } else if (mode == 2) {
                                if (ctrl->f28 > arg0->unk64->info->walkSpd) {
                                    ctrl->f28 = arg0->unk64->info->walkSpd;
                                }
                            }
                        }
                    }
                    if (!(arg0->flags208 & 0x400) && (arg0->fF34 >= lbl_804099AC || (arg0->b28C == 0 && !(arg0->flagsF24 & 8) && lbl_804099B0 > 0.0f))) {
                        if (ctrl->f28 + 0.001f >= run) {
                            arg0->flagsF28.bf.b17 = 1;
                        }
                    }
                }
                arg0->pl->ctrl->unk54 = arg0->unk43C;
            } else if (lbl_80408F00 > -0.1f || lbl_80409118 != 0 || (lbl_80409410->unk19C == 0x15 && lbl_803E028C[0] == 5) || ((arg0->flags20C & 0x01000000) && (lbl_8040AFA8 == 2 || GetMenuID() != -1))) {
                sx = 0.0f;
                sp8.z = sx;
                sp8.x = sx;
                ctrl->f28 = sx;
                ctrl->f2C = sx;
                ctrl->f30 = sx;
                ctrl->b25 = 1;
            } else if ((s32)arg0->pl->ctrl == fn_800AFF48()) {
                ctrl->f28 = 0.0f;
            } else {
                f32 mag;
                if (ctrl->btn4 & 0xF) {
                    if (ctrl->btn4 & 4) {
                        sx = -127.5f;
                    } else if (ctrl->btn4 & 8) {
                        sx = 127.5f;
                    } else {
                        sx = 0.0f;
                    }
                    if (ctrl->btn4 & 2) {
                        sy = -127.5f;
                    } else if (ctrl->btn4 & 1) {
                        sy = 127.5f;
                    } else {
                        sy = 0.0f;
                    }
                    if (sx != 0.0f || sy != 0.0f) {
                        ctrl->b25 = 1;
                    }
                } else {
                    sx = (f32)(f64)pad->lx - 127.5f;
                    sy = -((f32)(f64)pad->ly - 127.5f);
                    if (sx * sx + sy * sy < 1806.25f) {
                        sy = 0.0f;
                        sx = sy;
                    }
                    if (sx != 0.0f || sy != 0.0f) {
                        ctrl->b25 = 2;
                    }
                }
                sp8.x = sx * 0.007843138f;
                sp8.z = sy * 0.007843138f;
                if (ctrl->b25 == 1) {
                    s32 ang = fn_8000ABDC(sp8.x, sp8.z);
                    f32 ax;
                    f32 maxc;
                    sp18.y = 0.0f;
                    sp18.x = 0.0f;
                    ax = fn_8000ED40(sp8.x);
                    if (ax > fn_8000ED40(sp8.z)) {
                        maxc = fn_8000ED40(sp8.x);
                    } else {
                        maxc = fn_8000ED40(sp8.z);
                    }
                    sp18.z = maxc;
                    NuVecRotateY(&sp8, &sp18, ang);
                }
                mag = NuFsqrt(sp8.x * sp8.x + sp8.z * sp8.z);
                if (mag < 0.2f) {
                    ctrl->f28 = 0.0f;
                } else if ((arg0->s1074 == 0x1D && (arg0->b284 != -1 ? arg0->pl->b7D7 <= 2 : arg0->b1085 <= 2))
                           || (arg0->s1074 == 0x1E && (arg0->b284 != -1 ? arg0->pl->b7D7 <= 2 : arg0->b1085 <= 2))) {
                    ctrl->f28 = arg0->unk64->info->runSpd;
                } else if (mag < 0.5f) {
                    ctrl->f28 = arg0->unk64->info->walkSpd;
                } else if (mag < 0.8f) {
                    ctrl->f28 = arg0->unk64->info->runSpd;
                } else {
                    ctrl->f28 = arg0->unk64->info->sprintSpd;
                }
                ctrl->f2C = sp8.x;
                ctrl->f30 = sp8.z;
                if (ctrl->f28 > 0.0f) {
                    ctrl->u26 = fn_8000ABDC(ctrl->f2C, ctrl->f30);
                }
            }
            if (ctrl->f28 > 0.0f) {
                ctrl->f34 = ctrl->f28;
            }
            arg0->b107E = 2;
            ShoveSystemCheckGameObject(arg0);
            if (lbl_80409410->unk198 == 0x56 && (u32)((u16)arg0->s1074 - 0x54) <= 1U) {
                ChrisMovePlayer_JediStarFighter_Twist(arg0);
            } else if (MovePlayer_TWIST(arg0) == 0) {
                s8 mode = arg0->pl->b7E5;
                if (mode == 1) {
                    if (arg0->b351 == 1) {
                        goto do_rot;
                    }
                    if (lbl_804093C8 == 3) {
                        MovePlayer_POD(arg0);
                    } else if (!(arg0->flags20C & 0x01000000) && arg0->s1074 == 0x36) {
do_rot:
                        MovePlayer_ROTATIONAL(arg0);
                    } else {
                        MovePlayer_IN(arg0);
                    }
                } else if (mode == 2) {
                    MovePlayer_PIVOT(arg0);
                } else if (MovePlayer_CIRCLE(arg0) == 0) {
                    MovePlayer_DIRECTIONAL(arg0);
                }
            }
            if ((arg0->flags20C & 0x01000000) && gDebugLiftPlayerEnabled != 0 && (ctrl->btn4 & 0x10) && GetMenuID() == -1) {
                if ((s32)arg0->pl->ctrl != fn_800AFF48() && arg0->b28F == 0) {
                    if (arg0->pl->b7D5 == 0) {
                        arg0->v6C.y += lbl_80408E9C * 1.5f;
                        arg0->v78.y = 0.0f;
                        arg0->b285 = 0;
                        arg0->s1064 = 0;
                    }
                }
            }
            arg0->v84.z = 0.0f;
            arg0->v84.y = 0.0f;
            arg0->v84.x = 0.0f;
            if (arg0->v270.x != 0.0f || arg0->v270.y != 0.0f || arg0->v270.z != 0.0f) {
                if (arg0->b45 != 0) {
                    s32 tbl = *(s32 *)((s8 *)arg0->unk60 + 8);
                    if ((*(u16 *)(*(s32 *)((arg0->s46 * 4) + tbl) + 8) & 0x20) && !(*(u16 *)(*(s32 *)((arg0->s48 * 4) + tbl) + 8) & 0x20)) {
                        f32 oneMinus;
                        inv = arg0->f10 / arg0->f14;
                        oneMinus = 1.0f - inv;
                        arg0->v84.x = arg0->v78.x * inv + arg0->v84.x * oneMinus;
                        arg0->v84.y = arg0->v78.y * inv + arg0->v84.y * oneMinus;
                        arg0->v84.z = arg0->v78.z * inv + arg0->v84.z * oneMinus;
                    }
                }
                arg0->v270 = lbl_801B0ECC;
            }
            if (arg0->v84.x != 0.0f || arg0->v84.y != 0.0f || arg0->v84.z != 0.0f) {
                arg0->flags20C &= ~0x8000;
            } else {
                arg0->flags20C |= 0x8000;
                arg0->v84.x = arg0->v78.x;
                arg0->v84.y = arg0->v78.y;
                arg0->v84.z = arg0->v78.z;
            }
        }
        APIObjectVelocities(arg0);
        GameObjectOrigin(arg0);
    }
}

/* Retail .rodata 0x8019FCAC..0x8019FCFC (stripped/unmatched pool). */
static const u32 unk_8019FCAC[20] = {
    0x3F800000, 0, 0x40A00000, 0x49F42400, 0x3C75C28F, 0x3BC49BA6, 0x3F34FDF4, 0x43300000,
    0x80000000, 0x37800080, 0x3F000000, 0x437F0000, 0x40000000, 0x3F19999A, 0x3DCCCCCD, 0xBF000000,
    0x3FC00000, 0xBF800000, 0x41F00000, 0x7F7FFFFF,
};

extern void NuRndrAddShadow(NUVEC *centre, float radius, int shade, int angle_x, int angle_y,
    int angle_z) asm("fn_80027C58");
extern int Paused asm("lbl_8040912C");
extern int APIDrawCharacterModel(CHARACTERMODEL_s *character, CHARACTERDATA *data, ANIMPACKET_s *packet, NUMTX *mtx,
    int unused, NUMTX *mirror, NUVEC *places, NUMTX *matrices, APIOBJECT_s *object, int mask, NUJOINTANIM *joint_anims,
    int joint_count, int no_effects, float time, NUMTX *joints, ANIMEFFECTFOOTPRINT *hit, APIDEBRISSYS *effects);
extern int game_keepmergeaction asm("lbl_80409048");
extern int drawcharactermodel_keepmergeaction asm("lbl_80408E04");

int GameDrawCharacterModel(CHARACTERMODEL_s *model, ANIMPACKET_s *packet, NUMTX *mtx, NUMTX *shadow, NUMTX *mirror,
    NUMTX *locators,
    GameObject_s *creature, int mask) {
    ALIGNED(32) NUMTX matrices[256];
    int drawn = 0;

    if (creature && creature->api.character->flags & CDATA_COMPLEX_SHADOW && !mirror) {
        model->hgobj->shadowoff = 0;
    } else {
        model->hgobj->shadowoff = 1;
    }
    drawcharactermodel_keepmergeaction = game_keepmergeaction;
    drawn = APIDrawCharacterModel(model, creature ? creature->api.character : 0, packet, mtx, shadow, mirror, 0,
        locators, &creature->api, mask,
        creature ? creature->joints : 0, creature ? creature->joint_count : 0, Paused, FRAMETIME, matrices, 0, WORLD->debris);
    if (drawn && !(creature && creature->api.character->flags & CDATA_COMPLEX_SHADOW) && shadow && creature
        && WORLD->level_data->blob_shadow_alpha > 0
        && creature->shadow_strength > 0.0f && creature->ground_normal.y > 0.0f
        && (creature->api.layer_height == -1.0f || !((TerLayer + creature->api.layer)->flags & TERSURFF_KILLS))) {
        int strength = creature->api.character->game->blob_shadow_alpha < 255
            ? creature->api.character->game->blob_shadow_alpha : WORLD->level_data->blob_shadow_alpha;

        if (strength > 0) {
            float radius = creature->api.character->game->blob_shadow_size < 99.0f ?
            creature->api.character->game->blob_shadow_size
                : creature->api.character->radius;

            if (radius > 0.0f) {
                NuRndrAddShadow((NUVEC *)shadow->m[3], radius * creature->api.scale,
                    strength * creature->shadow_strength * creature->ground_normal.y, creature->shadow_pitch, 0, creature->shadow_roll);
            }
        }
    }
    return drawn;
}

s32 fn_800A8FF4(void)
{
    s32 i = 0;
    struct NUGAMEOBJECT_s *obj = lbl_80409430;

    for (; i < lbl_8040B058; i++, obj++) {
        obj->motionFlags |= 0x800;
        if ((obj->flags20C & 0x80080000) == 0x80080000) {
            *(u8 *)((char *)obj->playerPacket + 0x7DE) = obj->drawUpdated;
            obj->drawUpdated = 0;
            if ((obj->unk28F == 0 || (!(obj->unk103C > 0.0f) && *(f32 *)((char *)obj + 0x1038) != 0.0f) ||
                 (*(u8 *)((char *)obj->characterData->config + 0xE5) == 8 && *(u8 *)((char *)obj->playerPacket + 0x7D5) != 0)) &&
                ((*(u32 *)((char *)obj->playerPacket + 0x7B0) & 0x04000000) == 0 ||
                 *(s8 *)((char *)obj->playerPacket + 0x7DF) != -1) &&
                (*(u8 *)((char *)obj->playerPacket + 0x7DF) != 0x12 ||
                 *(u8 *)((char *)obj->playerPacket + 0x7CA) != 2)) {
                struct CRVEC_s scale;
                struct CRVEC_s pos;
                struct CRMTX_s mtx;
                struct CRMTX_s shadowMtx;
                struct CRMTX_s reflMtx;

                pos.x = obj->position[0];
                pos.y = obj->position[1];
                if (obj->motionFlags & 0x100) {
                    pos.y += *(f32 *)((char *)obj + 0x101C) * *(f32 *)((char *)obj + 0xB8);
                }
                pos.z = obj->position[2];
                obj->drawResult = 1;
                if (*(u32 *)((char *)obj + 0xF24) & 0x40) {
                    if ((*(u32 *)((char *)obj + 0xF24) & 0x20) && !(obj->flags20C & 0x20000000)) {
                        *(s16 *)((char *)obj + 0x1078) =
                            (*(void **)((char *)lbl_80409410 + 0x1C0) != NULL)
                                ? NuPortalWhichRoom(*(void **)((char *)lbl_80409410 + 0x1C0), &obj->unk78[0x18])
                                : -1;
                    }
                    if (*(void **)((char *)lbl_80409410 + 0x1C0) != NULL) {
                        if (NuPortalClipTest(*(void **)((char *)lbl_80409410 + 0x1C0), &obj->unk78[0x18],
                                (*(f32 *)((char *)obj + 0x1F0) > *(f32 *)((char *)obj + 0x1EC))
                                    ? *(f32 *)((char *)obj + 0x1F0)
                                    : *(f32 *)((char *)obj + 0x1EC),
                                *(s16 *)((char *)obj + 0x1078)) == 0) {
                            obj->drawResult = 0;
                            continue;
                        }
                    }
                }
                {
                    f32 s = *(f32 *)((char *)obj + 0xB8);
                    scale.z = s;
                    scale.y = s;
                    scale.x = s;
                }
                fn_8000DCE0(&mtx, &scale);
                switch ((u8)obj->unk1064[0x1A]) {
                case 0:
                    fn_8000E3C0(&mtx, 0x8000);
                    if (*(u16 *)((char *)obj + 0x27C) != 0) {
                        fn_8000E250(&mtx, *(u16 *)((char *)obj + 0x27C));
                    }
                    if (*(u16 *)((char *)obj + 0x27E) != 0) {
                        fn_8000E3C0(&mtx, *(u16 *)((char *)obj + 0x27E));
                    }
                    if (*(u16 *)((char *)obj + 0x280) != 0) {
                        fn_8000E540(&mtx, *(u16 *)((char *)obj + 0x280));
                    }
                    NuMtxTranslate(&mtx, &pos);
                    break;
                case 1:
                    fn_8000E3C0(&mtx, *(u16 *)((char *)obj + 0x27E) + 0x8000);
                    if (*(u16 *)((char *)obj + 0x27C) != 0) {
                        fn_8000E250(&mtx, *(u16 *)((char *)obj + 0x27C));
                    }
                    if (*(u16 *)((char *)obj + 0x280) != 0) {
                        fn_8000E540(&mtx, *(u16 *)((char *)obj + 0x280));
                    }
                    NuMtxTranslate(&mtx, &pos);
                    break;
                default:
                    fn_8000E3C0(&mtx, *(u16 *)((char *)obj + 0x27E) + 0x8000);
                    if (*(u16 *)((char *)obj + 0x280) != 0) {
                        fn_8000E540(&mtx, *(u16 *)((char *)obj + 0x280));
                    }
                    if (*(u16 *)((char *)obj + 0x27C) != 0) {
                        fn_8000E250(&mtx, *(u16 *)((char *)obj + 0x27C));
                    }
                    NuMtxTranslate(&mtx, &pos);
                    break;
                case 3:
                    fn_8000E3C0(&mtx, 0x8000);
                    if (*(u16 *)((char *)obj + 0x280) != 0) {
                        fn_8000E540(&mtx, *(u16 *)((char *)obj + 0x280));
                    }
                    if (*(u16 *)((char *)obj + 0x27C) != 0) {
                        fn_8000E250(&mtx, *(u16 *)((char *)obj + 0x27C));
                    }
                    if (*(u16 *)((char *)obj + 0x27E) != 0) {
                        fn_8000E3C0(&mtx, *(u16 *)((char *)obj + 0x27E));
                    }
                    NuMtxTranslate(&mtx, &pos);
                    break;
                case 4:
                    mtx = *(struct CRMTX_s *)((char *)obj->playerPacket + 0x594);
                    NuMtxPreScale(&mtx, &scale);
                    fn_8000E498(&mtx, 0x8000);
                    NuMtxTranslate(&mtx, &pos);
                    break;
                case 5:
                    mtx = *(struct CRMTX_s *)((char *)obj->playerPacket + 0x594);
                    NuMtxPreScale(&mtx, &scale);
                    fn_8000E498(&mtx, 0x8000);
                    break;
                }
                if (obj->playerPacket != NULL) {
                    if (*(s16 *)((char *)obj->playerPacket + 0x7AA) != 0) {
                        fn_8000E608(&mtx, *(s16 *)((char *)obj->playerPacket + 0x7AA));
                    }
                    if (*(s16 *)((char *)obj->playerPacket + 0x7AC) != 0) {
                        fn_8000E318(&mtx, *(s16 *)((char *)obj->playerPacket + 0x7AC));
                    }
                    if (*(s16 *)((char *)obj->playerPacket + 0x7AE) != 0) {
                        fn_8000E498(&mtx, *(s16 *)((char *)obj->playerPacket + 0x7AE));
                    }
                }
                *(struct CRMTX_s *)((char *)obj + 0xC8) = mtx;
                if (scale.x == 0.0f && scale.y == 0.0f && scale.z == 0.0f) {
                    obj->drawResult = 0;
                } else {
                    obj->motionFlags ^= 0x800;
                    obj->flagsF28 &= ~0x200;
                    obj->drawMatrixEnabled = 0;
                    if ((u8)obj->unk1064[0x1B] != 0 && *(f32 *)((char *)obj + 0x1040) != 2000000.0f &&
                        *(f32 *)((char *)obj + 0x1048) < *(f32 *)(*(char **)((char *)lbl_80409410 + 0x1A8) + 0x88)) {
                        obj->drawMatrixEnabled = fn_800CF9D8(&mtx, (u8)obj->unk1064[0x1B], &reflMtx, *(f32 *)((char *)obj + 0x1040));
                        *(struct CRMTX_s *)((char *)obj + 0x148) = reflMtx;
                    }
                    if (obj->unk28F == 0 && *(f32 *)((char *)obj + 0x220) != 2000000.0f &&
                        (obj->motionFlags & 0x40) && *(u16 *)((char *)obj->characterData->config + 0xBA) == 0) {
                        NuMtxSetIdentity(&shadowMtx);
                        if (*(u16 *)((char *)obj + 0x106C) != 0) {
                            fn_8000E540(&shadowMtx, *(u16 *)((char *)obj + 0x106C));
                        }
                        if (*(u16 *)((char *)obj + 0x106A) != 0) {
                            fn_8000E250(&shadowMtx, *(u16 *)((char *)obj + 0x106A));
                        }
                        shadowMtx.m[3][0] = obj->position[0];
                        shadowMtx.m[3][1] = *(f32 *)((char *)obj + 0x220) + lbl_8040904C;
                        shadowMtx.m[3][2] = obj->position[2];
                        *(struct CRMTX_s *)((char *)obj + 0x108) = shadowMtx;
                        obj->flagsF28 |= 0x200;
                    }
                }
            }
        }
    }
    return 0;
}

#define SET_PARTS(a, b, c, d) \
    if (!creature->api.dead) { \
        parts[1] = a; \
        mirrored_parts[1] = b; \
        parts[2] = c; \
        mirrored_parts[2] = d; \
        if (creature->packet->deflecting) { \
            parts[3] = c; \
            mirrored_parts[3] = d; \
        } \
    } \
    is_blade = 1
#define SET_FIRST(a, b) \
    parts[0] = a; \
    mirrored_parts[0] = b; \
    if (creature->character_id == CHAR_JANGOFETT) { \
        angle = JANGOPREX * NU_TURN / 360; \
    }

extern void NuMtxPreScale_(NUMTX *m, NUVEC *scale) asm("NuMtxPreScale");
extern CHEAT_s Cheat[10] asm("lbl_801D5994");
extern void NuRndrEndReflectionRender(void) asm("fn_8001AF70");
extern int Draw3DObjectMtx_(int number, NUMTX *mtx) asm("Draw3DObjectMtx");
extern void NuRndrStartReflectionRender(int visible) asm("fn_8001AF60");
extern int MatrixReflection(NUMTX *from, int axis, float plane, NUMTX *to) asm("fn_800CF9D8");
extern void NuMtxMulC(NUMTX *out, NUMTX *a, NUMTX *b) asm("fn_8000D134");
extern void NuMtxPreRotateX(NUMTX *m, int angle) asm("fn_8000E318");
extern int JANGOPREX asm("lbl_80409050");

static inline int AnakinGreenSabre_(GameObject_s *obj) {
    if (!FreePlay && obj->character_id == CHAR_ANAKIN_PADAWAN
        && (WORLD->area == AREA_JEDI_BATTLE || WORLD->area == AREA_COUNT_DOOKU)) {
        return 1;
    }
    return 0;
}

void DrawWeapons(GameObject_s *creature, int mirrored) {
    NUVEC scale;
    NUVEC blade_scale;
    NUMTX turn;
    int i;
    int again;
    unsigned short angle = 0;
    int has_turn = 0;

    for (i = 0; i < 4; i++) {
        int number;

        if (i > 0) {
            if (creature->character_id != CHAR_JANGOFETT && creature->character_id != CHAR_GRIEVOUS) {
                continue;
            }
            if (i > 1 && creature->character_id != CHAR_GRIEVOUS) {
                continue;
            }
        }
        number = creature->api.character->game->weapon_locators[i];
        if (number != -1 && creature->api.model->points[number]) {
            int parts[4] = { -1, -1, -1, -1 };
            int main_part = -1;
            int mirrored_parts[4] = { -1, -1, -1, -1 };
            NUMTX16 matrix;
            NUMTX16 blade;
            NUMTX16 mirror;
            NUMTX16 saved;
            NUMTX *used;
            int is_simple = 0;
            int is_blade = 0;
            int k;

            switch (creature->character_id) {
            case CHAR_DARTHSIDIOUS:
            case CHAR_DARTHMAUL:
            case CHAR_COUNT_DOOKU:
            case CHAR_ANAKIN_VADER:
                if (creature->character_id == CHAR_DARTHMAUL) {
                    parts[0] = main_part = OBJ_DOUBLELIGHTSABREHANDLE;
                    mirrored_parts[0] = OBJ_DOUBLELIGHTSABREHANDLE_REF;
                    if (Cheat[CHEAT_PURPLE].on) {
                        goto extra;
                    }
                    SET_PARTS(OBJ_DOUBLELIGHTSABRERED, OBJ_DOUBLELIGHTSABRERED_REF, OBJ_DOUBLELIGHTSABREGLOW,
                        OBJ_DOUBLELIGHTSABREGLOW_REF);
                } else {
                    if (creature->character_id == CHAR_COUNT_DOOKU) {
                        parts[0] = main_part = OBJ_BENTLIGHTSABRE;
                        mirrored_parts[0] = OBJ_BENTLIGHTSABRE_REF;
                    } else {
                        parts[0] = main_part = OBJ_LIGHTSABREHANDLE;
                        mirrored_parts[0] = OBJ_LIGHTSABREHANDLE_REF;
                    }
                    if (Cheat[CHEAT_PURPLE].on) {
                        goto extra;
                    }
                    SET_PARTS(OBJ_LIGHTSABRERED, OBJ_LIGHTSABRERED_REF, OBJ_LIGHTSABREGLOWRED,
                        OBJ_LIGHTSABREGLOWRED_REF);
                }
                break;
            case CHAR_QUIGONJINN:
            case CHAR_YODA:
            case CHAR_GRIEVOUS:
            case CHAR_LUMINARA:
            case CHAR_KITFISTO:
                if (creature->character_id == CHAR_GRIEVOUS && (i == 0 || i == 3)) {
                    goto second;
                }
            first:
                parts[0] = main_part = OBJ_LIGHTSABREHANDLE;
                mirrored_parts[0] = OBJ_LIGHTSABREHANDLE_REF;
                if (Cheat[CHEAT_PURPLE].on) {
                    goto extra;
                }
                SET_PARTS(OBJ_LIGHTSABREGREEN, OBJ_LIGHTSABREGREEN_REF, OBJ_LIGHTSABREGLOWGREEN,
                    OBJ_LIGHTSABREGLOWGREEN_REF);
                break;
            case CHAR_OBIWANKENOBI:
            case CHAR_OBIWANKENOBI_JEDIMASTER:
            case CHAR_ANAKIN_PADAWAN:
            case CHAR_ANAKIN_JEDI:
            case CHAR_ANAKIN_JEDI_SCARRED:
            case CHAR_OBIWANKENOBI_EP3:
            case CHAR_SHAAKTI:
            case CHAR_KIADIMUNDI:
            case CHAR_BOB:
                if (creature->character_id == CHAR_BOB && creature->variant) {
                    goto first;
                }
                if (AnakinGreenSabre_(creature)) {
                    goto first;
                }
            second:
                parts[0] = main_part = OBJ_LIGHTSABREHANDLE;
                mirrored_parts[0] = OBJ_LIGHTSABREHANDLE_REF;
                if (Cheat[CHEAT_PURPLE].on) {
                    goto extra;
                }
                SET_PARTS(OBJ_LIGHTSABREBLUE, OBJ_LIGHTSABREBLUE_REF, OBJ_LIGHTSABREGLOW, OBJ_LIGHTSABREGLOW_REF);
                break;
            case CHAR_MACE_WINDU:
            case CHAR_MACE_WINDU_EP3:
                parts[0] = main_part = OBJ_LIGHTSABREHANDLE;
                mirrored_parts[0] = OBJ_LIGHTSABREHANDLE_REF;
            extra:
                SET_PARTS(OBJ_LIGHTSABREPURPLE, OBJ_LIGHTSABREPURPLE_REF, OBJ_LIGHTSABREGLOWPURPLE,
                    OBJ_LIGHTSABREGLOWPURPLE_REF);
                break;
            case CHAR_CLONE:
            case CHAR_DISGUISEDCLONE:
            case CHAR_CLONE_EP3:
            case CHAR_CLONE_EP3_PILOT:
            case CHAR_CLONE_EP3_SAND:
            case CHAR_CLONE_EP3_SWAMP:
            case CHAR_CLONE_EP3_WALKER:
                parts[0] = OBJ_BLASTER_BLUE;
                mirrored_parts[0] = OBJ_BLASTER_BLUE_REF;
                is_simple = 1;
                break;
            case CHAR_ROYAL_GUARD:
            case CHAR_PADME_CLAWED:
            case CHAR_CAPTAIN_PANAKA:
            case CHAR_REBEL_SCUM:
            case CHAR_STORMTROOPER:
            case CHAR_PRINCESS_LEIA:
                parts[0] = OBJ_BLASTER;
                mirrored_parts[0] = OBJ_BLASTER_REF;
                is_simple = 1;
                break;
            case CHAR_PADME:
            case CHAR_PADME_BATTLE:
            case CHAR_PADME_GEO:
            case CHAR_AMIDALA:
                parts[0] = OBJ_PISTOLCHROME;
                mirrored_parts[0] = OBJ_PISTOLCHROME_REF;
                is_simple = 1;
                break;
            case CHAR_JANGOFETT:
                parts[0] = OBJ_PISTOLGREY;
                mirrored_parts[0] = OBJ_PISTOLGREY_REF;
                is_simple = 1;
                break;
            case CHAR_CHEWBACCA:
            case CHAR_WOOKIE:
                parts[0] = OBJ_BOWCASTER;
                mirrored_parts[0] = OBJ_BOWCASTER_REF;
                is_simple = 1;
                break;
            }

            if (is_blade) {
                if (Cheat[CHEAT_MUGS].on || Cheat[CHEAT_BRUSHES].on) {
                    parts[0] = main_part = -1;
                    mirrored_parts[0] = main_part;
                    parts[2] = main_part;
                    mirrored_parts[2] = main_part;
                    parts[3] = main_part;
                    mirrored_parts[3] = main_part;
                    if (Cheat[CHEAT_BRUSHES].on) {
                        parts[1] = OBJ_BRUSH;
                        mirrored_parts[1] = OBJ_BRUSH_REF;
                    } else if (Cheat[CHEAT_MUGS].on) {
                        parts[1] = OBJ_MUG;
                        mirrored_parts[1] = OBJ_CUP_REF;
                        if (creature->character_id == CHAR_GRIEVOUS && (i == 1 || i == 3)) {
                            continue;
                        }
                    }
                }
            } else if (is_simple) {
                if (Cheat[CHEAT_MUGS].on) {
                    SET_FIRST(OBJ_MUG, OBJ_CUP_REF);
                } else if (Cheat[CHEAT_BIG_BLASTERS].on) {
                    SET_FIRST(OBJ_BLASTER_BIGGER, OBJ_BLASTER_BIGGER_REF);
                } else if (Cheat[CHEAT_CLASSIC_BLASTERS].on) {
                    SET_FIRST(OBJ_BLASTER_CLASSIC, OBJ_BLASTER_CLASSIC_REF);
                } else if (Cheat[CHEAT_SILLY_BLASTERS].on) {
                    SET_FIRST(OBJ_BLASTER_SILLY, OBJ_BLASTER_SILLY_REF);
                }
            }
            if (parts[0] == -1 && parts[1] == -1 && parts[2] == -1) {
                continue;
            }

            matrix = creature->packet->locators[number];
            scale.x = scale.y = scale.z = creature->packet->weapon_out_amount;
            if (main_part != -1) {
                blade = matrix;
                blade_scale.x = scale.x + scale.x;
                if (blade_scale.x > 1.0f) {
                    blade_scale.x = 1.0f;
                }
                blade_scale.y = blade_scale.z = blade_scale.x;
                NuMtxPreScale_(&blade, &blade_scale);
            }
            again = 0;
            if (angle) {
                NuMtxPreRotateX(&matrix, angle);
            }
            if (has_turn) {
                NuMtxMulC(&matrix, &turn, &matrix);
            }
            NuMtxPreScale_(&matrix, &scale);
            saved = matrix;
        draw:
            for (k = 0; k < 4; k++) {
                if (again && parts[k] == main_part) {
                    continue;
                }
                if (parts[k] != -1) {
                    if (k == 3) {
                        matrix._30 += creature->packet->weapon_shake.x;
                        matrix._31 += creature->packet->weapon_shake.y;
                        matrix._32 += creature->packet->weapon_shake.z;
                    }
                    used = parts[k] == main_part ? &blade : &matrix;
                    Draw3DObjectMtx_(parts[k], used);
                    if (mirrored) {
                        int model = mirrored_parts[k];

                        if (model == -1 || !WORLD->objects[model].obj.display) {
                            model = parts[k];
                        }
                        mirrored = MatrixReflection(used, creature->reflect_axis, creature->reflect_height, &mirror);
                        NuRndrStartReflectionRender(0);
                        Draw3DObjectMtx_(model, &mirror);
                        NuRndrEndReflectionRender();
                    }
                }
            }

            if (!again && creature->character_id == CHAR_DARTHMAUL
                && (Cheat[CHEAT_PURPLE].on || Cheat[CHEAT_BRUSHES].on)) {
                again = 1;
                scale.x = scale.z = 1.0f;
                scale.y = -1.0f;
                matrix = saved;
                NuMtxPreScale_(&matrix, &scale);
                goto draw;
            }
        }
    }
}

void DrawShield(char *arg0, s32 arg1)
{
    struct CRMTX_s mtx;
    struct CRMTX_s mtx2;
    struct CRVEC_s scale;
    char *charInfo = *(char **)(*(char **)(arg0 + 0x64) + 0x20);
    s8 idx = *(s8 *)(charInfo + 0xDC);

    if (idx != -1 && ((struct CRCHARMODEL_s *)*(void **)(arg0 + 0x60))->parts[idx] != NULL) {
        if (*(u8 *)(*(char **)(arg0 + 0xEEC) + 0x7D6) == 0 && *(u8 *)(charInfo + 0xC3) != 0 && *(f32 *)(*(char **)(arg0 + 0xEEC) + 0x6B0) > 0.0f) {
            if ((u32)(lbl_803E04B4[0] & 3) > 1U) {
                return;
            }
            scale.x = 1.0f;
        } else {
            f32 s = *(f32 *)(*(char **)(arg0 + 0xEEC) + 0x6AC);
            if (s <= 0.0f) {
                return;
            }
            scale.x = s;
        }
        scale.y = scale.z = scale.x;
        fn_8000DCE0(&mtx, &scale);
        NuMtxTranslate(&mtx, &((struct CRPKT_AA178_s *)*(void **)(arg0 + 0xEEC))->mats[idx].pos);
        Draw3DObjectMtx(*(f32 *)(*(char **)(arg0 + 0xEEC) + 0x6B0) > 0.0f ? 4 : 3, &mtx);
        if (arg1 != 0) {
            u8 *pFlag = (u8 *)(arg0 + 0x107F);
            fn_800CF9D8(&mtx, *pFlag, &mtx2, *(f32 *)(arg0 + 0x1040));
            fn_8001AF60(0);
            Draw3DObjectMtx(*(f32 *)(*(char **)(arg0 + 0xEEC) + 0x6B0) > 0.0f ? 0x2C : 0x2B, &mtx2);
            fn_8001AF70();
        }
    }
}

void DrawThingy(char *arg0, s32 arg1)
{
    struct CRMTX_s mtx0;
    struct CRMTX_s mtx;
    struct CRMTX_s mtx2;
    struct CRVEC_s scale;
    s8 idx = *(s8 *)(*(char **)(*(char **)(arg0 + 0x64) + 0x20) + 0xE1);

    if (idx != -1 && ((struct CRCHARMODEL_s *)*(void **)(arg0 + 0x60))->parts[idx] != NULL) {
        s32 id1 = -1;
        s32 id2 = -1;
        s32 doMul = 0;
        switch (*(s16 *)(arg0 + 0x1074)) {
        case 2:
        case 0x3F:
        case 0x40:
        case 0x41:
            id1 = 5;
            id2 = 0x2D;
            doMul = 0;
            break;
        }
        mtx = *(struct CRMTX_s *)(*(char **)(arg0 + 0xEEC) + (idx << 6) + 0x194);
        if (doMul != 0) {
            fn_8000D134(&mtx, &mtx0, &mtx);
        }
        {
            f32 s = *(f32 *)(*(char **)(arg0 + 0xEEC) + 0x6B4);
            if (s != 1.0f) {
                scale.z = s;
                scale.y = s;
                scale.x = s;
                NuMtxPreScale(&mtx, &scale);
            }
        }
        if (id1 != -1) {
            Draw3DObjectMtx(id1, &mtx);
        }
        if (arg1 != 0 && id2 != -1) {
            u8 *pFlag = (u8 *)(arg0 + 0x107F);
            fn_800CF9D8(&mtx, *pFlag, &mtx2, *(f32 *)(arg0 + 0x1040));
            fn_8001AF60(0);
            Draw3DObjectMtx(id2, &mtx2);
            fn_8001AF70();
        }
    }
}

void DrawParaphernalia(struct NUGAMEOBJECT_s *arg0)
{
    fn_800AAA2C(lbl_80409410, *(s16 *)((char *)arg0 + 0x1074),
        (struct CRMTX_s *)((char *)arg0 + 0xC8),
        arg0->drawMatrixEnabled ? (struct CRMTX_s *)((char *)arg0 + 0x148) : NULL);
    if (*(f32 *)((char *)arg0->playerPacket + 0x6BC) > 0.0f) {
        DrawWeapons(arg0, arg0->drawMatrixEnabled);
    }
    if (*(f32 *)((char *)arg0->playerPacket + 0x6AC) > 0.0f ||
        *(f32 *)((char *)arg0->playerPacket + 0x6B0) > 0.0f) {
        DrawShield((char *)arg0, arg0->drawMatrixEnabled);
    }
    if (*(f32 *)((char *)arg0->playerPacket + 0x6B4) > 0.0f) {
        DrawThingy((char *)arg0, arg0->drawMatrixEnabled);
    }
    {
        char *pkt = (char *)arg0->playerPacket;
        f32 t = *(f32 *)(pkt + 0x740);
        if (t > 0.0f && *(f32 *)(pkt + 0x74C) > 0.0f &&
            ((struct CRGAME774_s *)lbl_80409410)->entries[*(s16 *)(pkt + 0x7A8)].p != NULL) {
            DrawForceGlowSprite(pkt + 0x604, *(s16 *)(pkt + 0x7A8), *(f32 *)(pkt + 0x74C), t / lbl_80409808);
        }
    }
    if (lbl_8040AFB8 == 0 && lbl_801D59C6[0] != 0 && *(s32 *)((char *)lbl_80409410 + 0x1774) != 0) {
        drawExtra100(arg0, arg0->drawMatrixEnabled);
    }
    if (*(s16 *)((char *)arg0 + 0x1074) == 0xF) {
        s16 setIdx = *(s16 *)(*(char **)((char *)lbl_80408DF0 + 0x1C) + 0x92);
        if (setIdx != -1) {
            char *set = (char *)lbl_80408DF0->sets + setIdx * 0x54;
            if (((u8)arg0->unk0[0x45] == 0 && IS_CAPE_ANIM(*(u16 *)((char *)arg0 + 0x4A)) &&
                 (*(void ***)(set + 0xC))[(s16)*(u16 *)((char *)arg0 + 0x4A)] != NULL) ||
                ((u8)arg0->unk0[0x45] != 0 && IS_CAPE_ANIM(*(u16 *)((char *)arg0 + 0x46)) &&
                 (*(void ***)(set + 0xC))[(s16)*(u16 *)((char *)arg0 + 0x46)] != NULL &&
                 IS_CAPE_ANIM(*(u16 *)((char *)arg0 + 0x48)) &&
                 (*(void ***)(set + 0xC))[(s16)*(u16 *)((char *)arg0 + 0x48)] != NULL)) {
                struct CRMTX_s mtx;
                struct CRMTX_s *capeMtx = (struct CRMTX_s *)((char *)arg0->playerPacket + 0x150);
                void *reflMtx;
                if (AnimPlaying(&arg0->unk0[8], 0x4F, 1, 1) == 0) {
                    *capeMtx = *(struct CRMTX_s *)((char *)arg0 + 0xC8);
                    *(f32 *)((char *)capeMtx + 0x40) =
                        (arg0->drawMatrixEnabled != 0 && (u8)arg0->unk1064[0x1B] == 2)
                            ? *(f32 *)((char *)arg0 + 0x1040)
                            : 2000000.0f;
                }
                reflMtx = (*(f32 *)((char *)capeMtx + 0x40) != 2000000.0f &&
                           fn_800CF9D8(capeMtx, 2, &mtx, *(f32 *)((char *)capeMtx + 0x40)) != 0)
                              ? &mtx
                              : NULL;
                GameDrawCharacterModel(set, &arg0->unk0[8], capeMtx, NULL, reflMtx, NULL, NULL, 1U);
            }
        }
    }
}

/* Retail .rodata 0x8019FD44..0x8019FD54 (stripped/unmatched pool). */
static const u32 unk_8019FD44[4] = {
    0x63686172, 0x735C2573, 0x5C25732E, 0x67736300,
};

void fn_800AA92C(void)
{
    s32 i = 0;
    struct NUGAMEOBJECT_s* object = lbl_80409430;

    for (; i < lbl_8040B058; i++, object++) {
        if (!(object->motionFlags & 0x800)) {
            object->drawResult = GameDrawCharacterModel(object->characterModel,
                (char*)object + 8, (char*)object + 0xC8,
                (object->flagsF28 & 0x200) ? (char*)object + 0x108 : NULL,
                object->drawMatrixEnabled ? (char*)object + 0x148 : NULL,
                (char*)object->playerPacket + 0x194, object, object->drawFlags);
            if (object->drawResult) {
                DrawParaphernalia(object);
            }
            object->drawUpdated = 1;
            if (object->drawResult) {
                object->flagsF28 |= 0x100;
            }
            if (lbl_8040912C == 0 && object->characterData->drawFn != NULL) {
                object->characterData->drawFn(object);
            }
        }
    }
}

void fn_800AAA2C(char *arg0, s32 arg1, struct CRMTX_s *arg2, struct CRMTX_s *arg3)
{
    struct CRMTX_s aligned;
    void *special;

    switch (arg1) {
    case 0x79:
    case 0x39:
        special = arg0 + 0x1E4;
        break;
    case 0x24:
        special = arg0 + 0x1CC;
        break;
    case 0x38:
        special = arg0 + 0x1D8;
        break;
    case 0x1B:
        special = arg0 + 0x1F0;
        break;
    case 0x5A:
        special = arg0 + 0x1FC;
        break;
    default:
        special = NULL;
        break;
    }
    if (NuSpecialExists(special) != 0) {
        if (arg2 != NULL) {
            if ((u32)arg2 & 0xF) {
                aligned = *arg2;
                arg2 = &aligned;
            }
            NuSpecialDrawAt(special, arg2);
        }
        if (arg3 != NULL) {
            if ((u32)arg3 & 0xF) {
                aligned = *arg3;
                arg3 = &aligned;
            }
            NuSpecialDrawAt(special, arg3);
        }
    }
}

s32 AveragePlayerPos(struct nuvec_s *outPos, struct sockposition_s *outInfo)
{
    struct CRVEC_s sum;
    f32 count;
    s32 i;

    memset(&sum, 0, sizeof(sum));
    count = 0.0f;
    for (i = 0; i < 2; i++) {
        struct NUGAMEOBJECT_s *player = gPlayer1Pointer[i];
        if (player != NULL && (player->flags20C & 0x01000000)) {
            NuVecAdd(&sum, &sum, player->position);
            count += 1.0f;
        }
    }
    if (count > 0.0f) {
        NuVecScale(outPos, &sum, 1.0f / count);
        if (outInfo != NULL) {
            ComplexSockPosition(*(void **)((char *)lbl_80409410 + 0x2DC), outPos, -1, -1, outInfo);
        }
        return 1;
    }
    if (outInfo != NULL) {
        outInfo->sock = -1;
    }
    return 0;
}

/* Retail .rodata 0x8019FD5C..0x8019FE5C (stripped/unmatched pool). */
static const u32 unk_8019FD5C[64] = {
    0x42455138, 0x32480000, 0x4C353459, 0x554B0000, 0x41333243, 0x414D0000, 0x56523833, 0x32550000,
    0x4D533935, 0x324C0000, 0x52533645, 0x32350000, 0x4E335436, 0x50380000, 0x42485537, 0x32540000,
    0x45523333, 0x4A4E0000, 0x53463332, 0x31590000, 0x5A545933, 0x39320000, 0x31345047, 0x4D4E0000,
    0x45555738, 0x36320000, 0x43425239, 0x35340000, 0x44503535, 0x4D560000, 0x41373235, 0x58340000,
    0x4C413831, 0x31590000, 0x504C3437, 0x4E480000, 0x585A4E52, 0x32310000, 0x4C4B3432, 0x55360000,
    0x31394437, 0x4E420000, 0x46384234, 0x4C360000, 0x48333554, 0x55580000, 0x3932554A, 0x37440000,
    0x50503433, 0x4A580000, 0x44483338, 0x32550000, 0x454E3131, 0x4B350000, 0x39383755, 0x59520000,
    0x4B463939, 0x39410000, 0x52383430, 0x4A550000, 0x55363342, 0x32410000, 0x2D2D2D2D, 0x2D2D0000,
};

void *CollectIDUnlocked(s32 id)
{
    s32 index;
    s32 allowed;
    char *entry;
    index = CollectIndex(id);
    allowed = 0;
    if (index != -1) {
        if (!((((struct NUCHARACTERAVAILABILITY_s *)lbl_803E0298)->bits[id / 32] >> (id & 31)) & 1)) {
            entry = (char *)lbl_801D53C8 + index * 12;
            switch ((u8)entry[1]) {
            case 1:
                break;
            case 2:
                if (*(s16 *)(entry + 2) == -1 || (u8)((struct NULEVELAVAILABILITY_s *)lbl_803E0298)->levels[*(s16 *)(entry + 2)].available == 0) {
                    break;
                }
            case 0:
allow:
                allowed = 1;
                break;
            case 3:
                if (EpisodeComplete(0) && EpisodeComplete(1) && EpisodeComplete(2)) {
                    allowed = 1;
                } else {
                    allowed = 0;
                }
                break;
            }
        } else {
            goto allow;
        }
    }
    return allowed ? (char *)lbl_801D53C8 + index * 12 : NULL;
}

s32 fn_800AAE44(s32 id)
{
    if (creatureHasCharacter(id)) {
        return 0;
    }
    if (creatureCharacterIndex(id) == -1 || lbl_8040B044 == 63) {
        return 0;
    }
    {
        NuTimeBar_DefaultColours[lbl_8040B044] = id;
        NuTimeBar_DefaultColours[lbl_8040B044 + 1] = 255;
        lbl_8040B044++;
        ((struct NUCHARACTERBITS_s *)lbl_803E0298)->bits[id / 32] |= 1 << (id & 31);
        return 1;
    }
    return 0;
}

void DrawCollection(s32 arg0, s32 arg1, s32 arg4, f32 farg0, f32 farg1, f32 farg2)
{
    s32 sp8;
    f32 stepX = lbl_80409064 * farg1;
    f32 stepY = lbl_80409068 * farg1;
    f32 size = lbl_804094D8 * farg1;
    s32 count = 0;

    if (!(lbl_80408F00 > -0.1f)) {
        if (farg2 > 1.0f) {
            farg2 = 1.0f;
        }
        if (*lbl_801D53C8 != 255) {
            u8 *p = lbl_801D53C8;
            do {
                count++;
                if (count > 63) {
                    break;
                }
                p += 12;
            } while (*p != 255);
        }
        if (count > 0) {
            s32 cols = lbl_80409070;
            s32 rows = (count / cols) + 1;
            f32 y = farg0 - ((f32)(count / cols) * stepY * 0.5f);
            f32 startX = -((f32)(cols - 1) * stepX * 0.5f);
            s32 r;
            for (r = 0; r < rows; r++, y += stepY) {
                f32 x = startX;
                s32 c;
                for (c = 0; c < lbl_80409070; c++, x += stepX) {
                    s32 idx = r * lbl_80409070 + c;
                    if (idx < count) {
                        s32 ch;
                        lbl_803E808C[idx].x = x;
                        lbl_803E808C[idx].y = y;
                        ch = lbl_801D53C8[idx * 12];
                        if (!(farg2 <= 0.0f)) {
                            s32 icon = 0xCA;
                            f32 alpha = 1.0f;
                            if (arg0 != 0 && InModelList(arg0, ch, &sp8) != 0) {
                                s32 pulse;
                                if (arg1 != 0) {
                                    continue;
                                }
                                if (sp8 == 0) {
                                    icon = 0xC9;
                                    pulse = 1;
                                } else if (sp8 == 1) {
                                    icon = 0xC8;
                                    pulse = 1;
                                } else {
                                    alpha = 0.25f;
                                    pulse = 0;
                                }
                                if (pulse != 0) {
                                    alpha = NuSinApprox((s32)(lbl_803E8394[2] * 65536.0f)) * 0.125f + 0.375f;
                                }
                            }
                            if (!creatureHasCharacter(ch)) {
                                alpha = 0.25f;
                                ch = -1;
                            }
                            alpha *= farg2;
                            DrawPlayerIcon(ch, x, icon, y, 1, 0.002f, size, alpha, alpha);
                        }
                    }
                }
            }
        }
    }
}

typedef struct {
    int first;
    int second;
} PLAYERIDS;

extern int PlayerID[] asm("lbl_80409074");
extern LEVELDATA LData[LEVEL_COUNT] asm("lbl_801D68E0");
extern unsigned char CollectList[] asm("NuTimeBar_DefaultColours");

static inline int Collected_inline(int kind) {
    unsigned char *list;

    for (list = CollectList; *list != NO_CHARACTER; list++) {
        if (*list == kind) {
            return 1;
        }
    }
    return 0;
}

void ResetPlayerIDs(int number) {
    PLAYERIDS kinds = {LData[number].players[0], LData[number].players[1]};

    if (Collected_inline(kinds.first) && Collected_inline(kinds.second) && kinds.first != kinds.second) {
        PlayerID[0] = kinds.first;
        PlayerID[1] = kinds.second;
    } else if (Collected_inline(kinds.first) || Collected_inline(kinds.second)) {
        RememberPlayerIDs_(0, kinds.first, kinds.second);
    }
}

void RememberPlayerIDs(s32 force, s32 a, s32 b)
{
    s32 pair[2];
    s32 i;
    if (lbl_8040AFB8 == 0 && (force || ((*(u32 *)(*(char **)((char *)lbl_80409410 + 0x1A8) + 4) & 0x5002) == 2))) {
        pair[0] = a;
        pair[1] = b;
        for (i = 0; i < 2; i++) {
            if (pair[i] != -1 && pair[i] != i[lbl_80409074] && creatureHasCharacter(pair[i])) {
                if (pair[i] != lbl_80409074[(i + 1) & 1]) {
                    i[lbl_80409074] = pair[i];
                }
            }
        }
        if (a != b && a == lbl_80409074[1] && b == lbl_80409074[0]) {
            lbl_80409074[0] = a;
            lbl_80409074[1] = b;
        }
    }
}

void fn_800AB534(void)
{
    s32 candidates[134];
    s32 sp220[2];
    s32 state = GetMenuID();

    if (*(s32 *)((char *)lbl_80409410 + 0x198) == 0x7B && state != 0x16 &&
        (u32)(state - 0x18) > 1U && lbl_8040907C == -1 && lbl_80409080 == -1 &&
        fn_8009D158() == 0 && (u32)(lbl_80408F80 - lbl_80408F7C) > 0xFFFFFU) {
        s32 count = 0;
        s32 i;
        if (APICharacterLoaded(0x6A) == 0) {
            candidates[count++] = 0x6A;
        } else if (APICharacterLoaded(0x7F) == 0) {
            candidates[count++] = 0x7F;
        } else if (APICharacterLoaded(0x5E) == 0) {
            candidates[count++] = 0x5E;
        } else {
            for (i = 0; i < 0x85; i++) {
                if (creatureCharacterIndex(i) != -1 && creatureHasCharacter(i) && APICharacterLoaded(i) == 0) {
                    candidates[count++] = i;
                }
            }
        }
        if (count > 0) {
            i = (count > 1) ? (qrand() / ((0xFFFF / count) + 1)) : 0;
            lbl_8040907C = candidates[i];
            lbl_8040B020 = 0.0f;
            if (lbl_80408FD4 != 0 || gDebugLevelStreamingEnabled == 0) {
                struct {
                    u8 id;
                    u8 flag;
                    s16 end;
                } req;
                s32 *memEndPtr = sp220;
                req.id = (u8)(*(__typeof__(lbl_8040907C) *)((u8 *)&lbl_8040907F - 0x3));
                req.end = -0x100;
                req.flag = 1;
                lbl_80408DF4 = 1;
                sp220[0] = lbl_80408F80;
                APILoadCharacterModels((s32)&req, 0, &lbl_80408F7C, memEndPtr, 1);
                lbl_80409080 = lbl_8040907C;
                lbl_8040907C = -1;
            } else {
                fn_8009D160(LoadSingleCharacter, 0, 0, 0);
            }
        }
    }
}

/* Retail .rodata 0x8019FE90..0x8019FEB4 (stripped/unmatched pool). */
static const u32 unk_8019FE90[9] = {
    0x49F42400, 0x3DCCCCCD, 0xBF800000, 0, 0, 0x3E4CCCCD, 0, 0x3C75C28F,
    0x3BC49BA6,
};

void GameLoadCharacterModels(s32 arg0, s32 arg1)
{
    s32 sp8;
    s32 (*temp_r0)();
    const char *var_r4;

    temp_r0 = NuDebugMsgProlog(creatureSourceFile, 0x1A6B);
    if (arg1 != 0) {
        var_r4 = permanentModels;
    } else {
        var_r4 = temporaryModels;
    }
    temp_r0(loadCharacterModelsMessage, var_r4);
    if (arg1 != 0) {
        sp8 = lbl_80408F70;
        APILoadCharacterModels(arg0, arg1, &lbl_80408F6C, &sp8, 1);
        return;
    }
    sp8 = lbl_80408F80;
    APILoadCharacterModels(arg0, 0, &lbl_80408F7C, &sp8, 1);
}

void ClearAICreatures(void) {
    s32 var_r30;
    void *var_r31;

    var_r30 = 0;
    var_r31 = lbl_80409430;
    for (; var_r30 < (s32)lbl_8040B058; var_r30 += 1, var_r31 += 0x1098) {
            if (((s32) (*(s32 *)((s8 *)(var_r31) + (0x20C))) < 0) && ((*(s32 *)((s8 *)(var_r31) + (0x208))) & 0x400)) {
                RemoveGameObject(var_r31);
            }
    }
}

void StoreProgressAICharacter(void) {
    struct levels_turretmask_s *m = *(struct levels_turretmask_s **)((s8 *)lbl_80409410 + 0x1B4);
    if (m != NULL) {
        s8 *p = (s8 *)lbl_80409430;
        s32 i;
        m->mask = 0;
        for (i = 0; i < lbl_8040B058; i++, p += 0x1098) {
            if (*(s32 *)(p + 0x20C) < 0 && (*(s32 *)(p + 0x208) & 0x400) && *(u8 *)(p + 0x40C) == 3) {
                (*(struct levels_turretmask_s **)((s8 *)lbl_80409410 + 0x1B4))->mask |= (1ULL << i);
            }
        }
    }
}

void AICreatureResumeScript(void *arg0)
{
    void *script;

    script = *(void **)((s8 *)arg0 + 0x2A0);
    if (script != NULL) {
        AIScriptProcessorInit(*(void **)((s8 *)lbl_80409410 + 0x2E8), (s8 *)arg0 + 0x2A0, (s8 *)arg0 + 0x2A0, 0, 0, 0, 0, script,
                              *(void **)((s8 *)script + 0x38));
        *(s32 *)((s8 *)arg0 + 0x2D8) = 0;
    }
}

void MakeMapModelList(void)
{
    u8 first = (u8)lbl_80409074[0];
    u8 second = (u8)lbl_80409074[1];

    lbl_8040B048->byte0 = first;
    lbl_8040B048->byte1 = 1;
    lbl_8040B048->byte2 = second;
    lbl_8040B048->byte3 = 1;
    lbl_8040B048->byte4 = 0x49;
    lbl_8040B048->byte5 = 1;
    lbl_8040B024->byte1 = second;
    lbl_8040B048->byte6 = 0xFF;
    lbl_8040B024->byte0 = first;
    lbl_8040B024->byte2 = -1;
}

s32 PlayerStartPos(void *arg0) {
    s32 temp_r3;

    temp_r3 = lbl_803E8284[(*(u8 *)((s8 *)(*(void **)((s8 *)arg0 + 0xEEC)) + 0x7B1)) & 7];
    if (temp_r3 == 0) {
        return lbl_803E8284[0];
    }
    return temp_r3;
}

s32 ClearPlayerContext(void *arg0) {
    return ReleaseForce(arg0, 0);
}

s32 SetPlayerOnSurface(void *arg0, s32 arg1)
{
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f10;
  f32 temp_f11;
  f32 temp_f12;
  s32 var_r10;
  var_r10 = 0;
  if ((!((*((s32 *) (((s8 *) (*((void **) (((s8 *) lbl_80409410) + 0x1A8)))) + 4))) & 0x20)) && ((*((f32 *) (((s8 *) arg0) + 0x220))) != lbl_8019FE90[0]))
  {
    if (((s16) (*((s16 *) (((s8 *) arg0) + 0x1074)))) == 0xF)
    {
      temp_f0 = (*((f32 *) (((s8 *) arg0) + 0x101C))) * (*((f32 *) (((s8 *) arg0) + 0xB8)));
      *((f32 *) (((s8 *) arg0) + 0x70)) = (f32) ((*((f32 *) (((s8 *) arg0) + 0x70))) - temp_f0);
      *((f32 *) (((s8 *) arg0) + 0x94)) = (f32) ((*((f32 *) (((s8 *) arg0) + 0x94))) - temp_f0);
    }
    if (arg1 == 2)
    {
      temp_f0_2 = ((*((f32 *) (((s8 *) arg0) + 0x18C))) - ((*((f32 *) (((s8 *) arg0) + 0x101C))) * (*((f32 *) (((s8 *) arg0) + 0xB8))))) + lbl_8019FE94[0];
 do { *((f32 *) (((s8 *) arg0) + 0x94)) = temp_f0_2; } while (0);
      *((f32 *) (((s8 *) arg0) + 0x70)) = temp_f0_2;
      *((f32 *) (((s8 *) arg0) + 0xAC)) = temp_f0_2;
    }
    temp_f10 = *((f32 *) (((s8 *) arg0) + 0x220));
    temp_f11 = *((f32 *) (((s8 *) arg0) + 0x101C));
    temp_f12 = *((f32 *) (((s8 *) arg0) + 0xB8));
    if ((arg1 == 0) || (!(((temp_f11 * temp_f12) + (*((f32 *) (((s8 *) arg0) + 0x70)))) > (temp_f10 + lbl_8019FE94[0]))))
    {
      var_r10 = 1;
      temp_f0_3 = (temp_f10 - (temp_f11 * temp_f12)) + lbl_8019FE94[0];
      *((f32 *) (((s8 *) arg0) + 0x94)) = temp_f0_3;
      *((f32 *) (((s8 *) arg0) + 0x70)) = temp_f0_3;
      do { *((f32 *) (((s8 *) arg0) + 0xAC)) = temp_f0_3; } while (0);
    }
    *((f32 *) (((s8 *) arg0) + 0x7C)) = (f32) lbl_8019FE98[0];
  }
  return var_r10;
}

void fn_800ABB94(struct levels_abb94_s *arg0) {
    arg0->f3E4 = 0;
    arg0->f3E8 = 0;
    arg0->h342 = -1;
    arg0->h344 = -1;
    arg0->f3D8 = 0;
    arg0->b108A = 0;
    arg0->b108B = 0;
    arg0->f450 = 0;
    arg0->fF2C = 0;
    arg0->f440 &= ~0x06000000;
    arg0->f108C = lbl_8019FE9C[0];
    arg0->f440 &= ~0x00400000;
    arg0->bfF28_26 = 0;
    memset(arg0->arr3AC, 0, 0x18);
    arg0->b40B = 0;
    arg0->b40A = 0xFF;
    arg0->h340 = -1;
    AISysGetCharacterPathPos(*(void **)((s8 *)lbl_80409410 + 0x2E8), arg0, arg0->path2A0, 0xFF, 1);
}

void SetGameObjectCharacterData(void *arg0) {
    f32 temp_f0;
    f32 temp_f13;
    void *temp_r10;

    temp_r10 = (*(void **)((s8 *)(arg0) + (0x64)));
    (*(u8 *)((s8 *)(arg0) + (0x1087))) = (u8) (*(u8 *)((s8 *)((*(void **)((s8 *)(temp_r10) + (0x20)))) + (0xE0)));
    (*(f32 *)((s8 *)(arg0) + (0xB8))) = (f32) (*(f32 *)((s8 *)(temp_r10) + (0x38)));
    (*(f32 *)((s8 *)(arg0) + (0x1028))) = (f32) (*(f32 *)((s8 *)(temp_r10) + (0x2C)));
    temp_f0 = (*(f32 *)((s8 *)(temp_r10) + (0x30)));
    (*(f32 *)((s8 *)(arg0) + (0x1014))) = temp_f0;
    temp_f13 = (*(f32 *)((s8 *)(temp_r10) + (0x34)));
    (*(f32 *)((s8 *)(arg0) + (0x101C))) = temp_f0;
    (*(f32 *)((s8 *)(arg0) + (0x1018))) = temp_f13;
    (*(f32 *)((s8 *)(arg0) + (0x1020))) = temp_f13;
    ScaleGameObject(arg0);
}

void fn_800ABCAC(void *arg0, s32 arg1) {
    u8 max = *(u8 *)((s8 *)arg0 + 0x1084);
    *(s8 *)((s8 *)arg0 + 0x1085) = arg1;
    if ((s8)arg1 > max) {
        *(s8 *)((s8 *)arg0 + 0x1085) = max;
    }
}

void fn_800ABCC8(void) {
    if (((void *) (*(void **)((s8 *)(gPlayer1Pointer) + (0))) != NULL) && ((*(s32 *)((s8 *)((*(void **)((s8 *)(gPlayer1Pointer) + (0)))) + (0x20C))) & 0x01000000)) {
        lbl_80409004 = (*(void **)((s8 *)(gPlayer1Pointer) + (0)));
        if (((void *) (*(void **)((s8 *)(gPlayer1Pointer) + (4))) != NULL) && ((*(s32 *)((s8 *)((*(void **)((s8 *)(gPlayer1Pointer) + (4)))) + (0x20C))) & 0x01000000)) {
            lbl_80409008 = (*(void **)((s8 *)(gPlayer1Pointer) + (4)));
            return;
        }
        lbl_80409008 = NULL;
        return;
    }
    if (((void *) gPlayerPointers[0] != NULL) && ((*(s32 *)((s8 *)(gPlayerPointers[0]) + (0x20C))) & 0x01000000)) {
        lbl_80409004 = gPlayerPointers[0];
        lbl_80409008 = NULL;
        return;
    }
    lbl_80409004 = NULL;
}

void PlayerRumble(void *arg0) {
    f32 zero = lbl_8019FEA8[0];
    s8 *p = (s8 *)*(s32 *)((s8 *)*(void **)((s8 *)arg0 + 0xEEC) + 0x61C) + 0x40;
    if (*(f32 *)(p + 0xC) > zero) {
        *(f32 *)(p + 0xC) -= lbl_80408E9C;
    }
    if (*(f32 *)(p + 4) > zero) {
        *(f32 *)(p + 4) -= lbl_80408E9C;
    }
    if (*(u8 *)(p + 0x10) != 0) {
        *(u8 *)(p + 0x10) -= 1;
    }
}

void DrawGameObjects(void) {
    f32 old = lbl_80313268[0x54 / 4];

    lbl_80313268[0x54 / 4] = (lbl_8040AFB8 != 0) ? lbl_80408FFC : lbl_80408FF8;
    if (lbl_80313268[0x54 / 4] > old) {
        lbl_80313268[0x54 / 4] = old;
    }
    NuCameraCalcFrustrumPlanes(lbl_80313268);
    fn_800AA92C();
    lbl_80313268[0x54 / 4] = old;
    NuCameraCalcFrustrumPlanes(lbl_80313268);
}

extern int COMPLEXSHADOWA asm("lbl_80409054+4");
extern void NuRndrShadowDirCol(NUVEC *light, unsigned int colour, float fade, float far_fade) asm("fn_80027C0C");
extern float COMPLEXSHADOWLENGTH asm("lbl_80409054");

void ConfigureComplexShadow(void) {
    NUVEC force = {0.0f, -(COMPLEXSHADOWLENGTH * 0.25f), 0.0f};

    NuRndrShadowDirCol(&force, (COMPLEXSHADOWA & 0xFF) << 24, 50.0f, 50.0f);
}

/* Retail .rodata 0x8019FEC0..0x8019FEC8 (stripped/unmatched pool). */
static const u32 unk_8019FEC0[2] __attribute__((section(".rodata"))) = { 0, 0 };

void ResetCharacterIdle(void *arg0, s32 arg1) {
    f32 temp_f31;

    temp_f31 = lbl_8019FEC0[0];
    (*(s16 *)((s8 *)(arg0) + (0x50))) = 1;
    (*(f32 *)((s8 *)(arg0) + (0x24))) = temp_f31;
    (*(f32 *)((s8 *)(arg0) + (0x28))) = (f32) (((f32) (f64) qrand() * lbl_8019FED0[0] * lbl_8019FED4[0]) + lbl_8019FED8[0]);
    if (arg1 > 0) {
        (*(f32 *)((s8 *)(arg0) + (0x20))) = temp_f31;
        if (arg1 > 1) {
            (*(s16 *)((s8 *)(arg0) + (0x52))) = -1;
        }
    }
}

/* Retail .rodata 0x8019FED0..0x8019FEF0 (stripped/unmatched pool). */
static const u32 unk_8019FED0[8] = {
    0x37800080, 0x40E00000, 0x41000000, 0, 0, 0x437F0000, 0, 0,
};

void ResetRumble(u8* a)
{
    f32 t0 = lbl_8019FEDC[0];
    *(u8*)(a + 16) = 0;
    *(f32*)(a + 12) = t0;
    *(f32*)(a + 4) = t0;
}

void UpdateRumble(void *arg0) {
    f32 temp_f13;
    f32 temp_f13_2;
    u8 temp_r9;

    temp_f13 = (*(f32 *)((s8 *)(arg0) + (0xC)));
    if (temp_f13 > lbl_8019FEE0[0]) {
        (*(f32 *)((s8 *)(arg0) + (0xC))) = (f32) (temp_f13 - lbl_80408E9C);
    }
    temp_f13_2 = (*(f32 *)((s8 *)(arg0) + (4)));
    if (temp_f13_2 > lbl_8019FEE0[0]) {
        (*(f32 *)((s8 *)(arg0) + (4))) = (f32) (temp_f13_2 - lbl_80408E9C);
    }
    temp_r9 = (*(u8 *)((s8 *)(arg0) + (0x10)));
    if ((s32) temp_r9 != 0) {
        (*(u8 *)((s8 *)(arg0) + (0x10))) = (u8) (temp_r9 - 1);
    }
}

s32 NewBuzz(s32 arg0, f32 farg0) {
    if (arg0 != 0) {
        arg0 = fn_80044F28(arg0, 0, farg0, lbl_8019FEEC[0], lbl_8019FEEC[0]);
    }
    return arg0;
}

void NewBuzzFrames(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        fn_80044F28(arg0, 0, (f32) (f64) arg1 / lbl_8019FEF8[0], lbl_8019FEFC[0], lbl_8019FEFC[0]);
    }
}

/* Retail .rodata 0x8019FEF8..0x8019FF10 (stripped/unmatched pool). */
static const u32 unk_8019FEF8[6] = {
    0x42700000, 0, 0x437F0000, 0, 0, 0x3F800000,
};

f32 fn_800AC178(struct nuvec_s *arg0, f32 farg0, f32 farg1, f32 farg2) {
    struct nuvec_s sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f28;

    temp_f28 = lbl_8019FF08[0];
    if (!(farg2 <= temp_f28)) {
        NuVecSub(&sp8, arg0, lbl_8040AF5C + 0x30);
        temp_f0 = (*(f32 *)&(sp8));
        temp_f1 = (sp8.z * sp8.z) + ((temp_f0 * temp_f0) + (sp8.y * sp8.y));
        if (temp_f1 < (farg1 * farg1)) {
            if (temp_f1 > (farg0 * farg0)) {
                return farg2 * (lbl_8019FF0C[0] - ((NuFsqrt(temp_f1) - farg0) / (farg1 - farg0)));
            }
            return farg2;
        }
    }
    return temp_f28;
}

void LoadCharacterScene(s32 *cursor, s32 *limit, struct nuhspecial_s *handle, char *name, s32 enabled)
{
    char path[0x80];
    struct nuhspecial_s special;
    s32 limit_copy;
    register s32 original_limit asm("r28") = *limit;
    struct nugscn_s *scene;

    /* Schedule the limit load before the saved handle pointer move. */
    asm("" : "+r"(original_limit));
    handle->scene = NULL;
    handle->special = NULL;
    handle->display = NULL;

    if (enabled) {
        sprintf(path, lbl_8019FD44, name, name);
        limit_copy = original_limit;
        scene = (struct nugscn_s *)fn_8002A4B0(cursor, &limit_copy, (s32 *)path);
        handle->scene = scene;
        special = *handle;
        handle->display = NuSpecialFind((s32)scene, (s32 *)&special, (s32 *)name, 1)
                              ? special.display : NULL;
    }
}

s32 fn_800AC304(s32 arg0) {
    u8 *var_r9;
    u8 temp_r0;

    var_r9 = NuTimeBar_DefaultColours;
    if ((s32) NuTimeBar_DefaultColours[0] != 0xFF) {
loop_1:
        if ((s32) (*(u8 *)((s8 *)(var_r9) + (0))) == arg0) {
            return 1;
        }
        temp_r0 = (*(u8 *)((s8 *)(var_r9) + (1)));
        var_r9 += 1;
        if ((s32) temp_r0 == 0xFF) {
            /* Duplicate return node #4. Try simplifying control flow for better match */
            goto done;
        }
        goto loop_1;
    }
done:
    return 0;
}

s32 CollectIndex(s32 arg0) {
    s32 i;
    u8 *p;
    i = 0;
    p = lbl_801D53C8;
    while (*p != 0xFF) {
        if (*p == arg0) {
            return i;
        }
        p += 0xC;
        i++;
    }
    return -1;
}

void fn_800AC384(void) {
    s32 i;

    lbl_8040B044 = 0;
    NuTimeBar_DefaultColours[lbl_8040B044] = 0xFF;
    for (i = 0; i <= 0x84; i++) {
        if (((u32)lbl_803E0470[i / 32] >> (i & 0x1F)) & 1) {
            fn_800AAE44(i);
        }
    }
    for (lbl_8040B044 = 0; lbl_8040B044 < 0x3F && NuTimeBar_DefaultColours[lbl_8040B044] != 0xFF; lbl_8040B044++) {
    }
}

void PauseMenu_HandleEntry2(s32 arg0, s32 arg1)
{
    s32 i;
    u8 *p = (u8 *)lbl_801D53C8 + arg0 * 0xC;

    for (i = 0; i < arg1 && *p != 0xFF; i++, p += 0xC) {
        if (!creatureHasCharacter(*p)) {
            NuTimeBar_DefaultColours[lbl_8040B044++] = *p;
            NuTimeBar_DefaultColours[lbl_8040B044] = 0xFF;
            lbl_803E0470[*p >> 5] |= 1 << (*p & 0x1F);
        }
    }
}

void GetJediDebris(s32 arg0, s32 *arg1, s32 *arg2, s32 arg3) {
    switch (arg0) {
    case 3:
    case 0xF:
    case 0x6D:
    case 0x70:
        *arg1 = 1;
        *arg2 = 0xEC;
        break;
    case 4:
    case 5:
    case 0xD:
    case 0x5B:
    case 0x5C:
    case 0x61:
    case 0x6E:
    case 0x6F:
        *arg1 = 2;
        *arg2 = 0xF0;
        break;
    case 0x75:
        if (arg3 != 0) {
            *arg1 = 1;
            *arg2 = 0xEC;
        } else {
            *arg1 = 2;
            *arg2 = 0xF0;
        }
        break;
    case 6:
    case 8:
    case 0xE:
    case 0x4A:
    case 0x4E:
        *arg1 = 0;
        *arg2 = 0xEE;
        break;
    case 0x23:
    case 0x53:
    case 0x71:
        *arg1 = 3;
        *arg2 = 0xF2;
        break;
    default:
        *arg1 = -1;
        *arg2 = -1;
        break;
    }
}

s32 AnakinGreenSabre(void *arg0) {
    s32 temp_r0;

    if (((s32) lbl_804091F8 == 0) && ((s16) (*(s16 *)((s8 *)(arg0) + (0x1074))) == 0xD) && ((temp_r0 = (*(s32 *)((s8 *)(lbl_80409410) + (0x19C))), ((temp_r0 == 9) != 0)) || (temp_r0 == 0xB))) {
        return 1;
    }
    return 0;
}

void DestroyCharacterScenes(struct levels_ac698_s *arg0) {
    if (arg0->p1FC != NULL) {
        fn_8002A3A8(arg0->p1FC);
    }
    arg0->p1FC = NULL;
    if (arg0->p1F0 != NULL) {
        fn_8002A3A8(arg0->p1F0);
    }
    arg0->p1F0 = NULL;
    if (arg0->p1E4 != NULL) {
        fn_8002A3A8(arg0->p1E4);
    }
    arg0->p1E4 = NULL;
    if (arg0->p1D8 != NULL) {
        fn_8002A3A8(arg0->p1D8);
    }
    arg0->p1D8 = NULL;
    if (arg0->p1CC != NULL) {
        fn_8002A3A8(arg0->p1CC);
    }
    arg0->p1CC = NULL;
}

void PortalCreature(void *arg0, s32 arg1, s32 arg2, s16 arg3) {
    s16 r;
    AC728Flags *fl = (AC728Flags *)((s8 *)arg0 + 0xF24);
    if (arg1 != 0) {
        fl->b40 = 1;
        fl->b20 = arg2;
        if (arg3 != -1) {
            *(s16 *)((s8 *)arg0 + 0x1078) = arg3;
            return;
        }
        if (*(void **)((s8 *)lbl_80409410 + 0x1C0) != NULL) {
            r = NuPortalWhichRoom(*(void **)((s8 *)lbl_80409410 + 0x1C0), (s8 *)arg0 + 0x90);
        } else {
            r = -1;
        }
        *(s16 *)((s8 *)arg0 + 0x1078) = r;
        return;
    }
    fl->b40 = 0;
}

void StoreInitialOffsetRootFn(void *arg0, struct levels_ac7ac_s *arg1, struct nuvec_s *arg2) {
    arg1->x = arg2->x;
    arg1->y = 0.0f;
    arg1->z = arg2->z;
    if ((fn_8000ED40(arg2->x) > 0.1f) || (fn_8000ED40(arg2->z) > 0.1f)) {
        lbl_80409000 += 1;
    }
    if ((arg1->x == 0.0f) && (arg1->z == 0.0f)) {
        arg1->x = lbl_8019FF18[0];
    }
}

/* Retail .rodata 0x8019FF18..0x8019FF1C (stripped/unmatched pool; 4 trailing alignment padding bytes follow). */
static const u32 __attribute__((section(".rodata"))) unk_8019FF18[1] = {
    0x2D2FEBFF,
};

void LoadSingleCharacter(void) {
    s32 sp8;
    s32 *p = &sp8;
    struct levels_ac85c_s spC;
    s32 tmp;

    spC.b0 = lbl_8040907F;
    spC.h2 = -0x100;
    spC.b1 = 1;
    lbl_80408DF4 = 1;
    *p = lbl_80408F80;
    APILoadCharacterModels((s32)&spC, 0, &lbl_80408F7C, p, 1);
    tmp = lbl_8040907C;
    lbl_8040907C = -1;
    lbl_80409080 = tmp;
}

/* .bss: retail range, address order (tools/bss_promote.py) */
f32 lbl_802DA01C[0xC / sizeof(f32)] __attribute__((section(".bss")));
static u8 lbl_802DA028[0x1C0] __attribute__((section(".bss")));
