#include "types.h"
#include "numath/VuMath.h"
#include "nu3dx/nu3dx.h"

#include "lsw/nufpartypes.h"
#include "lsw/soundlib.h"
#include "lsw/nusound.h"
#include "lsw/audio.h"
#include "lsw/edobj.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nuhgobjtypes.h"
#include "lsw/numath.h"
#include "lsw/numemcpy.h"

/* Defined below fn_80066524, which retail .text order puts first. */
void fn_80066494(struct nuvec_s *pos, s32 id);
void fn_80068CB8(s32 index, s32 i);
void fn_80068DE0(s32 index, s32 i);
s32 fn_8006648C(const char *name);

extern s16 lbl_801BB44C[];
extern f32 lbl_801BB464[]; /* AudioStreamState fade; retail addresses it by its own label here */
extern s16 lbl_801BB452[];
extern s16 lbl_801BB456[];
extern f32 lbl_801BB460[];
extern s32 lbl_80408488;
extern s32 lbl_8040848C;
extern s32 lbl_80408490;
extern s32 lbl_804085C0;
extern f32 lbl_8040870C;

extern s32 fn_800076E4(const char*, const char*, s32);

extern s32 lbl_804086EC, lbl_804086E8, lbl_80408298;
extern void fn_80044BF4(s32);

extern s32 lbl_804086DC;
extern f32 lbl_804086FC;
extern void fn_80044C30(s32, s32);

extern void fn_80044BB8(s32);

/* 0x40-byte sound table entry: `next` chains a name-hash bucket (PauseMenu_HandleEntry1). */
struct AudioNameEntry {
    const char *name;
    signed int bankBit : 15;
    unsigned int flag16 : 1;
    unsigned int flag16_a : 1;
    unsigned int flag17 : 1;
    unsigned int flag18 : 1;
    unsigned int flag19 : 1;
    unsigned int flag20 : 1;
    unsigned int flag21 : 1;
    unsigned int flagRest : 10;
    s32 freq;
    u8 unkC;
    u8 padD[3];
    s16 next;
    s16 unk12;
    s16 linked;
    s16 unk16;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    s32 unk30;
    f32 unk34;
    f32 unk38;
    u8 pad3C[4];
};
extern struct AudioNameEntry lbl_803B6E04[];

extern void (*NuDebugMsgProlog(char*, s32))();

extern s32 fn_80044C78(s32);

extern s32 GroupBuffer_GetNumInGroup(s32);
extern s32 GroupBuffer_GetSampleByIndex(s32, s32);

s32 fn_8000759C(s32 *, s32, s32);
extern s32 lbl_803D45B8[];

s32 fn_80044F04();
s32 fn_80044F24(s32);
extern s32 lbl_804086E8;

extern s32 lbl_80408298;
extern s32 lbl_804086E8;
extern s32 lbl_804086EC;

extern s32 lbl_80408298;
extern s32 lbl_804086E8;
extern s32 lbl_804086EC;

f32 NuFParGetFloat();
extern f32 lbl_804086E4;

extern s32 lbl_803D45B8[];
extern s32 lbl_803D461C[];

extern f32 lbl_801BB460[];

void *memset(void *, s32, u32);

extern u32 lbl_803C3B24[];
extern s16 *lbl_8040AEEC;

extern void fn_8006B328(s32 id, void *pos, f32 a, f32 b);

extern void fn_80021738(struct nuhspecial_s *, struct nugscn_s *, s32);
extern s32 NuSpecialExists(struct nuhspecial_s *);
extern s32 NuSpecialGetInstanceix(struct nuhspecial_s *);

extern s32 fn_8002171C(struct nugscn_s *);
extern char *NuSpecialGetName(struct nuhspecial_s *);

extern s32 lbl_80399D8C[8];
extern s32 lbl_80399D60[8];
extern s32 lbl_80399D40[8];

struct AudioSceneObject {
    s32 id;
    u8 pad4[0x2d0 - 4];
    s8 group;
    u8 pad2D1[3];
};

struct AudioPath {
    s32 id;
    f32 unk04;
    s32 unk08;
    s32 unk0C;
    f32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 pointCount;
    s32 unk24;
    s32 unk28;
    struct nuvec_s unk2C[8];
    f32 unk8C[8];
    struct nuvec_s unkAC[8];
    s32 unk10C[8];
    s32 unk12C;
    s32 unk130;
    f32 unk134;
    f32 unk138;
    char slotNames[8][16];
    s32 tags[8];
    s32 unk1DC[8];
    s32 unk1FC[8];
    struct nuivec_s offsets[8];
    s16 unk27C[8];
    s16 unk28C[8];
    f32 unk29C;
    char pointNames[8][16];
    s32 pointModes[8];
    s32 pointTypes[8];
    f32 pointTimes[8];
    struct nuvec_s points[8];
    struct nuvec_s unk3E0;
};

struct AudioAnimState {
    struct numtx_s matrix;
    f32 tfactor;
    f32 unk44;
    f32 unk48;
    f32 time;
    u32 playing : 1;
    u32 backwards : 1;
    u32 repeating : 1;
    u32 oscillate : 1;
    u32 unkBit4 : 1;
    u32 padFlags : 27;
    u8 pad54[8];
    u8 animIdx;
    u8 pad5D[3];
};

struct AudioPathSlot {
    struct numtx_s matrix;
    s16 id;
    u8 pad42[2];
    u32 flag0 : 1;
    u32 visible : 1;
    u32 flagRest : 30;
    struct AudioAnimState *animation;
    u8 pad4C[4];
};

extern struct AudioSceneObject lbl_8038E840[64];
extern struct AudioPath lbl_8039B1AC[64];
extern struct AudioPathSlot lbl_80399DAC[64];

extern s32 lbl_8040846C;
extern s32 lbl_8040AECC;

struct AudioInstEntry {
    u8 pad0[0xb4];
    const char *name;
    u8 padB8[0xd0 - 0xb8];
};

struct AudioInstList {
    u8 pad0[0x6c];
    s32 count;
    struct AudioInstEntry *entries;
};

struct AudioInstOwner {
    u8 pad0[0x1a0];
    struct AudioInstList *list;
};

extern char *strcpy(char *, const char *);

extern s32 lbl_804086E0;

struct AudioTrackEntry {
    s32 id;
    s32 fields[4];
};

struct AudioIndexRange {
    s16 start;
    s16 count;
    u16 cur;
    u8 pad6[2];
};
extern struct AudioIndexRange lbl_803C3604[];

extern s16 lbl_803C3924[];

extern s16 lbl_801BB458[];

struct AudioVoice {
    struct nuvec_s pos;
    s32 unkC;
    s32 id;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 pad1E[2];
    f32 unk20;
    u8 unk24[0x10];
    s32 unk34;
    s32 unk38;
    f32 unk3C;
    s16 unk40;
    s16 unk42;
    f32 unk44;
    f32 unk48;
    s16 unk4C;
    u8 pad4E[3];
    s8 group;
    u8 pad52[2];
};

extern struct AudioVoice lbl_803AC5B8[512];
extern s32 lbl_8038E820[8];
extern s32 lbl_803B6DD8[8];
extern s32 lbl_804085E4;

#include "nucore/nufpar.h"

struct AudioRequestEntry {
    s32 fields[5];
};
struct numem_req_s;

extern s32 fn_80006398(struct nufpar_s *);
extern s32 NuWaterRender(struct nufpar_s *);
extern void NuFParDestroy(struct numem_req_s *);
extern s32 NuRndrWaterRip(struct AudioRequestEntry *);
extern void NuSoundSetRequestTable(s32, s32);
extern void fn_80044D4C(void);
extern struct nufpcom_s lbl_801BB42C[];
extern struct AudioRequestEntry lbl_803D0724[];
extern s32 lbl_804086C8;

extern void fn_80044B7C(s32);
extern void fn_80044D20(void);
extern void fn_80044D8C(void);

struct AudioStreamInit {
    s16 values[9];
    s8 pending[2];
    u8 pad14[4];
    f32 fade;
};

extern s32 lbl_8040AEDC;

extern void NuVecSub(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
extern struct nuvec_s lbl_803AADAC;
extern s32 lbl_8040AED8;

extern struct nuvec_s lbl_803B6DF8;
extern s32 lbl_8040AEE8;

struct AudioEntry2EC {
    u8 pad0[0x102];
    s16 unk102;
    u8 pad104[0x2EC - 0x104];
};

extern void DebReAlloc(struct AudioEntry2EC *, s16);
extern void **lbl_804083FC;
extern struct AudioEntry2EC *lbl_80408404;

struct AudioEmitter {
    u8 pad0[0x11];
    s8 group;
    s16 unk12;
    s16 unk14;
    u8 pad16[6];
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    u8 pad28[0x7c];
    f32 unkA4;
    u8 padA8[0x200];
    s32 unk2A8;
    u8 pad2AC[0x15C];
    s16 unk408;
};

extern f32 NuFsqrt(f32);
extern s32 fn_80027688(void *, void *);

struct AudioCam7114 {
    u8 pad0[0x30];
    struct nuvec_s pos;
};

extern struct AudioCam7114 lbl_80313268;
extern s32 lbl_8040AED0;
extern s32 lbl_8040AED4;

struct AudioScene7114 {
    u8 pad0[0x14];
    void **objs;
};

static inline s32 audio_in_range(struct nuvec_s *pos, f32 maxDist)
{
    f32 dx = pos->x - lbl_80313268.pos.x;
    f32 dy = pos->y - lbl_80313268.pos.y;
    f32 dz = pos->z - lbl_80313268.pos.z;
    if (NuFsqrt(dx * dx + dy * dy + dz * dz) > maxDist)
        return 0;
    return 1;
}

/* .bss: retail range, address order (tools/bss_promote.py) */
struct nuvec_s lbl_802B15D8 __attribute__((section(".bss")));
char lbl_802B15E4[0xC840 / sizeof(char[64])][64] __attribute__((section(".bss")));
static u8 lbl_802BDE24[0xC84] __attribute__((section(".bss")));
char lbl_802BEAA8[0x6420 / sizeof(char[32])][32] __attribute__((section(".bss")));
extern struct AudioNameEntry lbl_803C3F24[];
extern s32 lbl_804086D0;

extern void AddDebrisEffect(s32 *, s32, f32, f32, f32);
extern void DebrisOrientation(s32, s16, s16);
extern void DebrisEmitterOrientation(s32, s16, s16, s16);
extern void DebrisReflectionOrientation(s32, s16, s16, f32, f32);
extern void DebrisStartOffset(s32, f32);
extern void DebrisSetTrigger(s32, s32, s32, f32);
extern void DebrisSetGroupID(s32, s16);
extern void DebrisSetRoomID(s32, s32);
extern s32 fn_80064A04(u8 *, s32);
extern s32 lbl_803B6DB8[];

extern void DebFreeInstantly(s32 *);
extern void DebFreeOrphansInstantly(void *);
extern s32 *lbl_804083EC;
extern s32 lbl_804083F0;
extern s32 lbl_804083F4;
extern s32 lbl_804085D8;
extern s32 lbl_8040AEAC;

extern void fn_80044668(s32, ...);
extern s32 lbl_801BB468[];
extern f32 lbl_80408700;

struct AudioStreamState {
    s16 state;
    s16 unk2;
    s16 chan;
    s16 curTrack;
    s16 timer;
    s16 prevTrack;
    s16 pendingFlag;
    s16 waitTimer;
    s16 lastChan;
    u8 pending[2];
    f32 fadeIn;
    f32 fade;
    u8 *obj;
};

extern s32 NuFileSize(char *);
extern void NuStrCat(char *, const char *);
extern void NuStrCatW(char *, const char *, const char *, s32);
extern void NuStrCpy(char *, const char *);
extern void fn_80037E1C(void);
extern void fn_80037FEC(void);
extern s32 fn_8009D320();
extern s32 fn_8009D414(void);
extern s32 lbl_804086CC;
extern s32 lbl_80408710;

extern s32 NuRandInt(void);
extern u32 NuRandIntPtr(u32 *);
extern f32 fn_8000C038(void);
extern void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
extern void fn_80044B24(s32, s32, s32, s32, f32, s32, f32, f32);
extern void fn_80044B50(s32, s32, s32, s32, f32, s32, f32, s8, f32);
extern void fn_80044D90(struct nuvec_s *, s32, s32, s32, s32, f32, s32, f32, f32);
extern void fn_80044E0C(struct nuvec_s *, s32, s32, s32, s32, f32, s32, f32, f32);
extern void fn_80044E88(struct nuvec_s *, s32, s32, s32, s32, f32, s32, f32, s8, f32);
extern struct nuvec_s lbl_80313298;
extern f32 lbl_80408284;
extern f32 lbl_80408288;
extern u32 lbl_80408708;

extern f32 EdFileReadFloat(void);
extern s32 EdFileReadInt(void);
extern s32 EdFileReadShort(void);
extern u8 EdFileReadChar(void);
extern void EdFileRead(char *, s32);

struct ParticleColorKey {
    f32 time;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct ParticleFloatKey {
    f32 time;
    f32 val;
};

struct ParticleSoundEntry {
    s32 id;
    s32 unk4;
    s32 unk8;
};

struct ParticleDef {
    char name[0x10];
    s8 unk10;
    u8 pad11;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    f32 unk68;
    f32 unk6C;
    f32 unk70;
    f32 unk74;
    f32 unk78;
    f32 unk7C;
    f32 unk80;
    f32 unk84;
    f32 unk88;
    f32 unk8C;
    f32 unk90;
    f32 unk94;
    f32 unk98;
    f32 unk9C;
    f32 unkA0;
    f32 unkA4;
    s16 unkA8;
    u8 unkAA;
    u8 unkAB;
    f32 unkAC;
    f32 unkB0;
    f32 unkB4;
    f32 unkB8;
    f32 unkBC;
    struct ParticleColorKey col[8];
    struct ParticleFloatKey arr100[8];
    f32 unk140;
    f32 unk144;
    f32 unk148;
    f32 unk14C;
    struct ParticleFloatKey arr150[8];
    struct ParticleFloatKey arr190[8];
    f32 unk1D0;
    f32 unk1D4;
    struct ParticleFloatKey arr1D8[8];
    struct ParticleFloatKey arr218[8];
    struct ParticleFloatKey arr258[8];
    f32 unk298;
    f32 unk29C;
    f32 unk2A0;
    f32 unk2A4;
    u8 pad2A8[4];
    struct ParticleFloatKey arr2AC[8];
    u8 unk2EC;
    u8 unk2ED;
    u8 unk2EE;
    u8 unk2EF;
    f32 unk2F0;
    f32 unk2F4;
    f32 unk2F8;
    f32 unk2FC;
    f32 unk300;
    f32 unk304;
    struct ParticleFloatKey arr308[8];
    struct ParticleFloatKey arr348[8];
    struct ParticleFloatKey arr388[8];
    s16 unk3C8[8];
    struct ParticleSoundEntry sounds[4];
    s16 unk408;
    s16 unk40A;
    f32 unk40C;
    f32 unk410;
    f32 unk414;
};

extern void fn_8006F7E0(s32);
extern s32 EdFileOpen(const char *, s32);
extern void EdFileClose(void);
int edobjConvertPathToAnim(int idx);

extern s32 lbl_8040AEE0;
extern s32 lbl_8040AEE4;

struct AudioAnimTime {
    f32 time;
    f32 time_offset;
    s32 chunk;
    u8 padC[12];
};

struct AudioAnimChunk {
    u8 pad0[8];
    void **animcurvesets;
};

struct AudioAnimData {
    f32 time;
    u8 pad4[8];
    struct AudioAnimChunk **chunks;
};

extern s32 PlatImpactInfo(struct nuvec_s *, s32 *, s32 *);
extern void NuMtxSetIdentity(struct numtx_s *);
extern void NuMtxTranslate(struct numtx_s *, struct nuvec_s *);
extern void NuVecMtxTransform(struct nuvec_s *, struct nuvec_s *, struct numtx_s *);
extern f32 NuVecDist(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
extern struct nuvec_s *fn_8006EB90(void);
extern void fn_80016944(struct AudioAnimData *, struct AudioAnimTime *, f32);
extern void NuAnimCurveSetApplyToMatrix(void *, struct AudioAnimTime *, struct numtx_s *);
extern void fn_8000E540(struct numtx_s *, s32);
extern void fn_8000E3C0(struct numtx_s *, s32);
extern void fn_8000D134(struct numtx_s *, struct numtx_s *, struct numtx_s *);
extern void AddVariableShotDebrisEffectMtx2(s32, struct nuvec_s *, s32, struct numtx_s *, struct numtx_s *);
extern s32 LookupDebrisEffect(const char *);
extern struct AudioAnimData *lbl_803AACAC[];
extern u8 lbl_8038E7A0[];
extern struct numtx_s lbl_801B0F08;
extern f32 lbl_804085D0;

/* Prototypes: definitions follow in retail .text order. */
void fn_80066524(f32 dt);
void edobjRenderObjects(struct AudioScene7114 *arg0);
void fn_80067294(f32 bestDist);
void fn_80066290(void);
void fn_80066474(s32 a);
void fn_8006647C(s32 a);
void fn_80066484(s32 a);
s32 fn_8006648C(const char *name);
void fn_80066494(struct nuvec_s *pos, s32 id);
void fn_800698B0(s32 a);
void fn_8006DEB0(f32 x);
void fn_8006DF18(void);
s32 fn_8006DF50(void);
s32 fn_8006DF5C(void);
s32 fn_8006E2C0(void);
void SetPreSeekStartPoint(f32 x);
s32 fn_80069900(const char* name);
void PauseGameMusic(void);
void SetMusicVolume(f32 volume);
void RestoreGameMusic(void);
s32 GetSfxIdN(const char* name, s32 length);
s32 fn_8006CECC(void);
void fn_8006DC1C(s32* list, void (*callback)(s32));
void fn_8006DBB8(s32 arg0);
void fn_8006DEE4(void);
void PauseGameCut(void);
void RestoreGameCut(void);
void fnAudioAudio(void);
void fn_8006DBE8(void);
void ResetPreSeek(void);
void fn_8006DB8C(s32 *arg0);
void fn_8006DB3C(s32 arg0, s32 arg1);
void fn_8006DB64(void *arg0);
s32 PauseMenu_HandleEntry1(const char *name);
void fn_8006DCD4(const char *name, void *pos);
void fn_8006DD1C(const char *name, void *pos, f32 a);
void fn_8006DD70(const char *name, void *pos, f32 b);
void fn_8006DE5C(s32 id, void *pos);
void fn_8006DE88(s32 id, void *pos, f32 a);
s32 fn_8006624C(s32 index, struct nugscn_s *scene);
s32 fn_80066294(const char *name, struct nugscn_s *scene);
void fn_8006638C(s32 index);
void fn_800663D8(s32 index);
void fn_80066328(void);
void fn_800663F0(s32 index);
s32 fn_80066498(const char *name, struct AudioInstOwner *owner);
void fn_80068CB8(s32 index, s32 i);
void fn_80068DE0(s32 index, s32 i);
void fn_8006DF1C(struct AudioTrackEntry *entry);
s32 GroupBuffer_GetNumInGroup(s32 index);
s32 GroupBuffer_GetSampleByIndex(s32 index, s32 offset);
void SetLinkedCutSceneMusic(s32 value, s32 mode);
s32 MusicSeeking(void);
void fn_8006B1E0(void);
void LoadSfx(char *name);
s32 fn_8006DEB8(s32 id);
void SoundKillAll(void);
void fn_8006DAC8(u16 *table, s32 id);
void fn_800698B8(void);
void fn_80069810(void);
void fn_8006998C(f32 bestDist);
void UpdateTotalPtls(struct AudioEmitter *arg0);
void fn_8006BA54(s32 arg0);
void edppStartPage(s32 arg0);
void edppStopPage(s32 arg0);
void fn_8006B03C(s32 arg0);
void fn_8006D4F0(s32 arg0);
void fn_8006C9E0(s32 arg0);
void fn_8006CC1C(s16 arg0, f32 fade);
void fn_8006CF50(s16 arg0, s16 arg1, s32 arg2);
void fn_8006D1BC(s32 arg0, s32 arg1);
void InitSfx(u32 *arg0, u32 *arg1, char *arg2);
void fn_8006D69C(f32 dt);
void fn_8006DA58(s32 id);
void fn_8006B328(s32 id, void *pos_arg, f32 a, f32 b);
void FileLoadSingleEffectType(struct ParticleDef *p, s32 version, s8 arg2);
s32 fn_80068F14(const char *path);

s32 fn_8006624C(s32 index, struct nugscn_s *scene)
{
    struct nuhspecial_s special;

    fn_80021738(&special, scene, index);
    if (NuSpecialExists(&special))
        return NuSpecialGetInstanceix(&special);
    return -1;
}
void fn_80066290(void)
{

}
s32 fn_80066294(const char *name, struct nugscn_s *scene)
{
    struct nuhspecial_s special;
    s32 i;

    if (scene != NULL) {
        for (i = 0; i < fn_8002171C(scene); i++) {
            fn_80021738(&special, scene, i);
            if (NuSpecialExists(&special) &&
                fn_800076E4(NuSpecialGetName(&special), name, 0x13) == 0)
                return i;
        }
    }
    return -1;
}
void fn_80066328(void)
{
    s32 i;

    for (i = 63; i >= 0; i--)
        lbl_8038E840[i].id = -1;

    lbl_8040AECC = 0;
    lbl_8040846C = 0;
    for (i = 0; i < 8; i++) {
        lbl_80399D8C[i] = 0;
        lbl_80399D40[i] = 0;
    }
}
void fn_8006638C(s32 index)
{
    if (lbl_80399D8C[index] && lbl_80399D60[index] && !lbl_80399D40[index])
        lbl_80399D40[index] = 1;
}
void fn_800663D8(s32 index)
{
    lbl_80399D40[index] = 0;
}
void fn_800663F0(s32 index)
{
    s32 i;

    if (lbl_80399D40[index] != 0)
        lbl_80399D40[index] = 0;
    for (i = 0; i < 64; i++) {
        if (lbl_8038E840[i].group == index) {
            lbl_8038E840[i].id = -1;
            lbl_8040846C--;
        }
    }
    lbl_80399D8C[index] = 0;
    lbl_80399D60[index] = 0;
}
void fn_80066474(s32 a)
{
    lbl_80408488 = a;
}
void fn_8006647C(s32 a)
{
    lbl_8040848C = a;
}
void fn_80066484(s32 a)
{
    lbl_80408490 = a;
}
s32 fn_8006648C(const char *name)
{
    return -1;
}
void fn_80066494(struct nuvec_s *pos, s32 id)
{

}
s32 fn_80066498(const char *name, struct AudioInstOwner *owner)
{
    s32 i;
    char pad[16];

    if (owner != NULL) {
        for (i = 0; i < owner->list->count; i++) {
            if (fn_800076E4(owner->list->entries[i].name, name, 0x13) == 0)
                return i;
        }
    }
    return -1;
}
void fn_80066524(f32 dt)
{
    struct nuvec_s vec;
    s32 spB0;
    s32 spB4;
    s32 i;
    s32 trig;
    s32 j;
    s32 k;

    trig = PlatImpactInfo(&vec, &spB0, &spB4);
    for (i = 0; i < 64; i++) {
        f32 t = 1.0f;
        struct AudioPathSlot *slot = &lbl_80399DAC[i];

        if (slot->id != -1) {
            struct AudioAnimState *anim = slot->animation;

            NuMtxSetIdentity(&slot->matrix);
            slot->matrix._30 = lbl_8039B1AC[i].unk2C[0].x;
            slot->matrix._31 = lbl_8039B1AC[i].unk2C[0].y;
            slot->matrix._32 = lbl_8039B1AC[i].unk2C[0].z;

            if (anim != NULL && lbl_803AACAC[anim->animIdx] != NULL) {
                struct AudioAnimData *ad;

                switch (lbl_8039B1AC[i].unk12C) {
                case 0:
                    anim->playing = 1;
                    break;
                case 1:
                    anim->playing = 0;
                    if (lbl_8039B1AC[i].unk130 != -1 && lbl_8038E7A0[lbl_8039B1AC[i].unk130] != 0) {
                        anim->playing = 1;
                    }
                    break;
                case 2:
                    anim->oscillate = 0;
                    if (lbl_8039B1AC[i].unk130 != -1 && lbl_8038E7A0[lbl_8039B1AC[i].unk130] != 0 && !anim->playing) {
                        anim->time = 1.0f;
                        anim->playing = 1;
                        anim->backwards = 0;
                        anim->repeating = 0;
                    }
                    break;
                case 3:
                    anim->oscillate = 1;
                    if (lbl_8039B1AC[i].unk130 != -1 && lbl_8038E7A0[lbl_8039B1AC[i].unk130] != 0) {
                        anim->playing = 1;
                    }
                    break;
                case 4: {
                    f32 dist;
                    if (fn_8006EB90() != NULL) {
                        dist = NuVecDist((struct nuvec_s *)&lbl_80399DAC[i].matrix._30, fn_8006EB90(), NULL);
                    } else {
                        dist = 0.0f;
                    }
                    if (dist < lbl_8039B1AC[i].unk134) {
                        anim->playing = 1;
                    } else {
                        anim->playing = 0;
                    }
                    break;
                }
                case 5: {
                    f32 dist;
                    anim->oscillate = 0;
                    if (fn_8006EB90() != NULL) {
                        dist = NuVecDist((struct nuvec_s *)&lbl_80399DAC[i].matrix._30, fn_8006EB90(), NULL);
                    } else {
                        dist = 0.0f;
                    }
                    if (dist < lbl_8039B1AC[i].unk134 && !anim->playing) {
                        anim->time = 1.0f;
                        anim->playing = 1;
                        anim->backwards = 0;
                        anim->repeating = 0;
                    }
                    break;
                }
                case 6: {
                    f32 dist;
                    anim->oscillate = 1;
                    if (fn_8006EB90() != NULL) {
                        dist = NuVecDist((struct nuvec_s *)&lbl_80399DAC[i].matrix._30, fn_8006EB90(), NULL);
                    } else {
                        dist = 0.0f;
                    }
                    if (dist < lbl_8039B1AC[i].unk134) {
                        anim->playing = 1;
                    }
                    break;
                }
                case 7:
                    if (lbl_8039B1AC[i].unk28 == trig) {
                        lbl_8039B1AC[i].unk134 = 10.0f;
                    }
                    if (lbl_8039B1AC[i].unk134 > 0.0f) {
                        lbl_8039B1AC[i].unk134 -= dt;
                        anim->playing = 1;
                    } else {
                        anim->playing = 0;
                    }
                    break;
                case 8:
                    anim->oscillate = 0;
                    if (lbl_8039B1AC[i].unk28 == trig && !anim->playing) {
                        anim->time = 1.0f;
                        anim->playing = 1;
                        anim->repeating = 0;
                        if (lbl_8039B1AC[i].unk138 > 0.0f) {
                            anim->unk44 = lbl_8039B1AC[i].unk138 + 1.0f;
                            anim->repeating = 1;
                        }
                        anim->backwards = 0;
                    }
                    break;
                case 9:
                    anim->oscillate = 1;
                    if (lbl_8039B1AC[i].unk28 == trig) {
                        anim->playing = 1;
                    }
                    break;
                }

                ad = lbl_803AACAC[anim->animIdx];
                if (ad != NULL && anim->playing) {
                    anim->time += dt * anim->tfactor;
                    if (anim->repeating) {
                        if (anim->time >= anim->unk44) {
                            anim->repeating = 0;
                            anim->time -= anim->unk44 - 1.0f;
                        }
                    }
                    if (!anim->repeating) {
                        if (anim->time >= ad->time + anim->unk48) {
                            if (anim->oscillate) {
                                if (anim->unkBit4) {
                                    anim->backwards = !anim->backwards;
                                }
                                anim->time = 1.0f;
                            } else if (!anim->unkBit4 || anim->backwards) {
                                anim->playing = 0;
                                if (lbl_8039B1AC[i].unk130 != -1) {
                                    lbl_8038E7A0[lbl_8039B1AC[i].unk130] = 0;
                                }
                            } else {
                                anim->time = 1.0f;
                                anim->backwards = !anim->backwards;
                            }
                        }
                        if (anim->time > ad->time) {
                            t = ad->time;
                        } else {
                            t = anim->time;
                        }
                    }
                } else {
                    t = anim->time;
                }

                if (anim->backwards) {
                    t = (ad->time + 1.0f) - t;
                }

                {
                    struct AudioAnimTime atime;
                    struct numtx_s mtx;

                    fn_80016944(ad, &atime, t);
                    NuAnimCurveSetApplyToMatrix(ad->chunks[atime.chunk]->animcurvesets[0], &atime, &mtx);
                    anim->matrix = mtx;
                    NuMtxTranslate(&anim->matrix, (struct nuvec_s *)&slot->matrix._30);
                }
            }

            for (k = 0; k < (s32)dt; k++) {
                for (j = 0; j < lbl_8039B1AC[i].unk1C; j++) {
                    if (lbl_8039B1AC[i].tags[j] != -1) {
                        if (lbl_8039B1AC[i].unk1FC[j] == 0 ||
                            (anim != NULL && anim->playing && !(anim->time >= lbl_803AACAC[anim->animIdx]->time))) {
                            struct numtx_s *m;
                            struct nuvec_s pos;
                            struct numtx_s rotMtx;
                            struct numtx_s tmpMtx;
                            s32 rate;

                            m = &slot->matrix;
                            if (anim != NULL) {
                                m = &anim->matrix;
                            }
                            if ((lbl_8040AED0 || lbl_8040AED4) && lbl_8040AED8 == i) {
                                m = &slot->matrix;
                            }
                            NuVecMtxTransform(&pos, (struct nuvec_s *)&lbl_8039B1AC[i].offsets[j], m);
                            tmpMtx = lbl_801B0F08;
                            fn_8000E540(&tmpMtx, lbl_8039B1AC[i].unk27C[j]);
                            fn_8000E3C0(&tmpMtx, lbl_8039B1AC[i].unk28C[j]);
                            fn_8000D134(&rotMtx, &tmpMtx, m);
                            rate = lbl_8039B1AC[i].unk1DC[j];
                            if (rate > 0) {
                                AddVariableShotDebrisEffectMtx2(lbl_8039B1AC[i].tags[j], &pos, rate, &rotMtx, &lbl_801B0F08);
                            } else if (rate < 0) {
                                s32 absRate = rate < 0 ? -rate : rate;
                                s32 frame = (s32)(lbl_804085D0 + (f32)k);
                                if (frame == (frame / absRate) * absRate) {
                                    AddVariableShotDebrisEffectMtx2(lbl_8039B1AC[i].tags[j], &pos, 1, &rotMtx, &lbl_801B0F08);
                                }
                            }
                        }
                    } else if (lbl_8039B1AC[i].slotNames[j][0] != '\0') {
                        lbl_8039B1AC[i].tags[j] = LookupDebrisEffect(lbl_8039B1AC[i].slotNames[j]);
                        if (lbl_8039B1AC[i].tags[j] == -1) {
                            fn_80068DE0(i, j);
                            j--;
                        }
                    }
                }
            }

            for (k = 0; k < lbl_8039B1AC[i].pointCount; k++) {
                if (lbl_8039B1AC[i].pointModes[k] != -1) {
                    s32 triggerId = -1;
                    if (lbl_8039B1AC[i].pointTypes[k] == 1) {
                        if ((s32)(lbl_804085D0 + dt) / (s32)lbl_8039B1AC[i].pointTimes[k] >
                            (s32)lbl_804085D0 / (s32)lbl_8039B1AC[i].pointTimes[k]) {
                            triggerId = lbl_8039B1AC[i].pointModes[k];
                        }
                    } else {
                        if (t >= lbl_8039B1AC[i].pointTimes[k] &&
                            lbl_8039B1AC[i].pointTimes[k] > lbl_8039B1AC[i].unk29C) {
                            triggerId = lbl_8039B1AC[i].pointModes[k];
                        }
                        if (lbl_8039B1AC[i].unk08 != 0) {
                            if (t <= lbl_8039B1AC[i].pointTimes[k]) {
                                s32 prev = (s32)lbl_8039B1AC[i].unk29C;
                                s32 absPrev = prev < 0 ? -prev : prev;
                                if (lbl_8039B1AC[i].pointTimes[k] < (f32)absPrev) {
                                    triggerId = lbl_8039B1AC[i].pointModes[k];
                                }
                            }
                        }
                    }
                    if (triggerId != -1) {
                        struct numtx_s *m;
                        struct nuvec_s pos;

                        if (anim != NULL) {
                            m = &anim->matrix;
                        } else {
                            m = &slot->matrix;
                        }
                        if ((lbl_8040AED0 || lbl_8040AED4) && lbl_8040AED8 == i) {
                            m = &slot->matrix;
                        }
                        NuVecMtxTransform(&pos, &lbl_8039B1AC[i].points[k], m);
                        fn_80066494(&pos, triggerId);
                    }
                } else if (lbl_8039B1AC[i].pointNames[k][0] != '\0') {
                    lbl_8039B1AC[i].pointModes[k] = fn_8006648C(lbl_8039B1AC[i].pointNames[k]);
                    if (lbl_8039B1AC[i].pointModes[k] == -1) {
                        fn_80068CB8(i, k);
                        k--;
                    }
                }
            }

            if (lbl_8039B1AC[i].unk08 != 0) {
                lbl_8039B1AC[i].unk29C = -t;
            } else {
                lbl_8039B1AC[i].unk29C = t;
            }
        }
    }
    lbl_804085D0 += dt;
}
void edobjRenderObjects(struct AudioScene7114 *arg0)
{
    s32 i;

    for (i = 0; i < 64; i++) {
        struct AudioPathSlot *slot = &lbl_80399DAC[i];
        if (slot->id != -1) {
            struct AudioAnimState *anim = slot->animation;
            if ((lbl_8040AED0 || lbl_8040AED4) && lbl_8040AED8 == i) {
                slot->visible = fn_80027688(arg0->objs[slot->id], slot);
            } else if (anim != NULL) {
                if (audio_in_range((struct nuvec_s *)&anim->matrix._30, 40.0f)) {
                    slot->visible = fn_80027688(arg0->objs[slot->id], anim);
                }
            } else {
                if (audio_in_range((struct nuvec_s *)&slot->matrix._30, 40.0f)) {
                    slot->visible = fn_80027688(arg0->objs[slot->id], slot);
                }
            }
        }
    }
}
void fn_80067294(f32 bestDist)
{
    struct nuvec_s diff;
    s32 i;
    f32 dist;

    if (lbl_8040AED8 != -1) {
        NuVecSub(&diff, &lbl_803AADAC, (struct nuvec_s *)&lbl_80399DAC[lbl_8040AED8].matrix._30);
        dist = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        if (dist == 0.0f)
            return;
    }

    lbl_8040AED8 = -1;
    for (i = 0; i < 64; i++) {
        if (lbl_80399DAC[i].id != -1) {
            NuVecSub(&diff, &lbl_803AADAC, (struct nuvec_s *)&lbl_80399DAC[i].matrix._30);
            dist = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
            if (bestDist < 0.0f || dist < bestDist) {
                lbl_8040AED8 = i;
                bestDist = dist;
            }
        }
    }
}

/* Retail .rodata 0x80196A60..0x80196A6C (stripped/unmatched pool). */
static const u32 unk_80196A60[3] = { 0, 0, 0 };

#define WAYPOINT_FRAME 1.0f
#define WAYPOINT_CURVES ObjectAnim[idx]->chunks[0]->animcurvesets[0]
#define WAYPOINT_DIFFERENCE(points, axis, from, to) (ObjectPath[idx].points[to].axis - ObjectPath[idx].points[from].axis)
#define MAKE_WAYPOINT_CURVE(curve, points, axis, middle, value)                                                                 \
    WAYPOINT_CURVES->constants[curve] = FLT_MAX;                                                                                \
    if (!WAYPOINT_CURVES->set[curve]) {                                                                                         \
        WAYPOINT_CURVES->set[curve] = NuAnimCurveCreate(count);                                                                 \
    }                                                                                                                           \
    if (WAYPOINT_CURVES->set[curve]->numkeys != count) {                                                                        \
        NuAnimCurveDestroy(WAYPOINT_CURVES->set[curve]);                                                                        \
        WAYPOINT_CURVES->set[curve] = NuAnimCurveCreate(count);                                                                 \
    }                                                                                                                           \
    WAYPOINT_CURVES->set[curve]->mask = mask;                                                                                   \
    for (i = 0; i < count; i++) {                                                                                               \
        key = &WAYPOINT_CURVES->set[curve]->animkeys[i];                                                                        \
        key->time = 1.0f;                                                                                                       \
        for (j = 0; j < i; j++) {                                                                                               \
            key->time += (float)ObjectPath[idx].waypoint_times[j];                                                        \
        }                                                                                                                       \
        if (i == count - 1) {                                                                                                   \
            key->dtime = 0.0f;                                                                                                  \
        } else {                                                                                                                \
            key->dtime = 1.0f / ((float)ObjectPath[idx].waypoint_times[i] * WAYPOINT_FRAME);                              \
        }                                                                                                                       \
        if (i == 0) {                                                                                                           \
            key->grad = WAYPOINT_DIFFERENCE(points, axis, i, i + 1) / 2.0f * ObjectPath[idx].waypoint_speeds[i];          \
        } else if (i == count - 1) {                                                                                            \
            key->grad = WAYPOINT_DIFFERENCE(points, axis, i - 1, i) / 2.0f * ObjectPath[idx].waypoint_speeds[i];          \
        } else {                                                                                                                \
            key->grad = middle * ObjectPath[idx].waypoint_speeds[i];                                                      \
        }                                                                                                                       \
        key->val = value;                                                                                                       \
    }
#define CLEAR_WAYPOINT_CURVE(curve, value)                                                                                      \
    WAYPOINT_CURVES->constants[curve] = value;                                                                                  \
    if (WAYPOINT_CURVES->set[curve]) {                                                                                          \
        NuAnimCurveDestroy(WAYPOINT_CURVES->set[curve]);                                                                        \
        WAYPOINT_CURVES->set[curve] = 0;                                                                                        \
    }

extern EDOBJECT ObjectPath[] asm("lbl_8039B1AC");
extern NUINSTANIM ObjectInstAnim[] asm("lbl_803AADB8");
extern void PlatInstRotate(int plat_idx, int rotates);
extern NUINSTANCE ObjectInstance[] asm("lbl_80399DAC");
extern void UpdatePlatinst(int plat_idx, NUMTX *mtx);
extern NUANIMDATA *ObjectAnim[] asm("lbl_803AACAC");
extern void NuAnimCurveDestroy(NUANIMCURVE *curve);
extern NUANIMCURVE *NuAnimCurveCreate(int numkeys);
extern NUANIMCURVESET *NuAnimCurveSetCreate(int ncurves);
extern NUANIMDATACHUNK *NuAnimDataChunkCreate(int numnodes);
extern NUANIMDATA *NuAnimDataCreate(int nchunks);
extern void PlatInstBounce(int plat_idx, float gravity, float tension, float damping);
extern int NewPlatInst(NUMTX *mtx, int inst_id);
extern void NuMtxSetIdentity_(NUMTX *m) asm("NuMtxSetIdentity");
extern NUGSCENE *edobj_base_scene asm("lbl_804085C0");

static inline int edobjLookupInstanceIndex(int special) {
    int i;

    if (!edobj_base_scene) {
        return -1;
    }
    for (i = 0; i < edobj_base_scene->numinstance; i++) {
        if (&edobj_base_scene->instances[i] == edobj_base_scene->specials[special].instance) {
            return i;
        }
    }
    return -1;
}

int edobjConvertPathToAnim(int idx) {
    NUANIMKEY *key;
    int mask;
    int i;
    int j;
    int count;
    int changed;
    int turning;
    int total;

    ObjectInstance[idx].anim = 0;
    NuMtxSetIdentity_(&ObjectInstance[idx].mtx);
    ObjectInstance[idx].mtx._30 = ObjectPath[idx].waypoints[0].x;
    ObjectInstance[idx].mtx._31 = ObjectPath[idx].waypoints[0].y;
    ObjectInstance[idx].mtx._32 = ObjectPath[idx].waypoints[0].z;
    count = ObjectPath[idx].nwaypoints;

    if (ObjectPath[idx].platinst == -1) {
        ObjectPath[idx].platinst = NewPlatInst(&ObjectInstance[idx], edobjLookupInstanceIndex(ObjectPath[idx].special));
    } else {
        UpdatePlatinst(ObjectPath[idx].platinst, &ObjectInstance[idx]);
        PlatInstRotate(ObjectPath[idx].platinst, 0);
    }
    PlatInstBounce(ObjectPath[idx].platinst, ObjectPath[idx].player_grav, ObjectPath[idx].tension,
        ObjectPath[idx].damping);
    if (count > 1) {

        if (!ObjectAnim[idx]) {
            ObjectAnim[idx] = NuAnimDataCreate(1);
            ObjectAnim[idx]->chunks[0] = NuAnimDataChunkCreate(1);
            ObjectAnim[idx]->nchunks = 1;
            ObjectAnim[idx]->chunks[0]->animcurvesets[0] = NuAnimCurveSetCreate(9);
            ObjectAnim[idx]->chunks[0]->animcurvesets[0]->flags = 1;
        }
        ObjectAnim[idx]->time = 1.0f;

        total = 0;
        mask = 1;
        for (i = 0; i < count - 1; i++) {
            ObjectAnim[idx]->time += (float)ObjectPath[idx].waypoint_times[i];
            total += ObjectPath[idx].waypoint_times[i];
            mask |= 1 << total;
        }

        changed = 0;
        for (i = 1; i < count; i++) {
            if (ObjectPath[idx].waypoints[i].x != ObjectPath[idx].waypoints[0].x) {
                changed = 1;
                break;
            }
        }
        if (changed) {
            MAKE_WAYPOINT_CURVE(0, waypoints, x, WAYPOINT_DIFFERENCE(waypoints, x, i - 1, i + 1),
                WAYPOINT_DIFFERENCE(waypoints, x, 0, i));
        } else {
            CLEAR_WAYPOINT_CURVE(0, 0.0f);
        }

        changed = 0;
        for (i = 1; i < count; i++) {
            if (ObjectPath[idx].waypoints[i].y != ObjectPath[idx].waypoints[0].y) {
                changed = 1;
                break;
            }
        }
        if (changed) {
            MAKE_WAYPOINT_CURVE(1, waypoints, y, WAYPOINT_DIFFERENCE(waypoints, y, i - 1, i + 1),
                WAYPOINT_DIFFERENCE(waypoints, y, 0, i));
        } else {
            CLEAR_WAYPOINT_CURVE(1, 0.0f);
        }

        changed = 0;
        for (i = 1; i < count; i++) {
            if (ObjectPath[idx].waypoints[i].z != ObjectPath[idx].waypoints[0].z) {
                changed = 1;
                break;
            }
        }
        if (changed) {
            MAKE_WAYPOINT_CURVE(2, waypoints, z, -WAYPOINT_DIFFERENCE(waypoints, z, i - 1, i + 1),
                -WAYPOINT_DIFFERENCE(waypoints, z, 0, i));
        } else {
            CLEAR_WAYPOINT_CURVE(2, 0.0f);
        }

        turning = 0;
        changed = 0;
        for (i = 1; i < count; i++) {
            if (ObjectPath[idx].waypoint_rots[i].x != ObjectPath[idx].waypoint_rots[0].x) {
                changed = 1;
                turning = 1;
                break;
            }
        }
        if (changed) {
            MAKE_WAYPOINT_CURVE(3, waypoint_rots, x, WAYPOINT_DIFFERENCE(waypoint_rots, x, i - 1, i + 1),
                ObjectPath[idx].waypoint_rots[i].x);
        } else {
            CLEAR_WAYPOINT_CURVE(3, ObjectPath[idx].waypoint_rots[0].x);
        }

        changed = 0;
        for (i = 1; i < count; i++) {
            if (ObjectPath[idx].waypoint_rots[i].y != ObjectPath[idx].waypoint_rots[0].y) {
                changed = 1;
                turning = 1;
                break;
            }
        }
        if (changed) {
            MAKE_WAYPOINT_CURVE(4, waypoint_rots, y, WAYPOINT_DIFFERENCE(waypoint_rots, y, i - 1, i + 1),
                ObjectPath[idx].waypoint_rots[i].y);
        } else {
            CLEAR_WAYPOINT_CURVE(4, ObjectPath[idx].waypoint_rots[0].y);
        }

        changed = 0;
        for (i = 1; i < count; i++) {
            if (ObjectPath[idx].waypoint_rots[i].z != ObjectPath[idx].waypoint_rots[0].z) {
                changed = 1;
                turning = 1;
                break;
            }
        }
        if (changed) {
            MAKE_WAYPOINT_CURVE(5, waypoint_rots, z, WAYPOINT_DIFFERENCE(waypoint_rots, z, i - 1, i + 1),
                ObjectPath[idx].waypoint_rots[i].z);
        } else {
            CLEAR_WAYPOINT_CURVE(5, ObjectPath[idx].waypoint_rots[0].z);
        }

        if (ObjectPath[idx].waypoint_rots[0].x != 0.0f || ObjectPath[idx].waypoint_rots[0].y != 0.0f
            || ObjectPath[idx].waypoint_rots[0].z != 0.0f) {
            turning = 1;
        }

        ObjectInstance[idx].anim = &ObjectInstAnim[idx];
        if (ObjectPath[idx].platinst != -1) {
            UpdatePlatinst(ObjectPath[idx].platinst, ObjectInstance[idx].anim);
            if (turning) {
                PlatInstRotate(ObjectPath[idx].platinst, 1);
            }
        }
        ObjectInstAnim[idx].tfactor = ObjectPath[idx].anim_speed;
        ObjectInstAnim[idx].playing = 0;
        ObjectInstAnim[idx].repeating = ObjectPath[idx].repeating;
        ObjectInstAnim[idx].oscillate = ObjectPath[idx].oscillate;
        if (!ObjectPath[idx].oscillate) {
            ObjectInstAnim[idx].backwards = 0;
        }
        ObjectInstAnim[idx].anim_ix = idx;
        ObjectInstAnim[idx].tinterval = ObjectPath[idx].anim_pause;
    }
}

/* Retail .rodata 0x80196A84..0x80196AAC (stripped/unmatched pool). */
static const u32 unk_80196A84[10] = {
    0x42480000, 0, 0x3E800000, 0x3C23D70A, 0, 0xBF800000, 0x3E800000, 0x43300000,
    0x80000000, 0x3F000000,
};

static const char unk_80196AAC[] = "Info Box";

static const char unk_80196AB8[] = "Curr Inst: <none>";

static const char unk_80196ACC[] = "Curr Inst: %s";

static const char unk_80196ADC[] = "Highlight: <none>";

static const char unk_80196AF0[] = "Locked to: %s";

static const char unk_80196B00[] = "Waypoints: %d (Max %d)";

static const char unk_80196B18[] = "HiLite WP: <none>";

static const char unk_80196B2C[] = "HiLite WP: %d";

static const char unk_80196B3C[] = "Particles: %d (Max %d)";

static const char unk_80196B54[] = "Select Type: <none>";

static const char unk_80196B68[] = "Select Type: %s";

static const char unk_80196B78[] = "Sounds: %d (Max %d)";

static const char unk_80196B8C[] = "Highlight: %s";

static const u32 unk_80196B9C[5] = { 0x25352E32, 0x66000000, 0x3F000000, 0, 0x3EC00000 };

void fn_80068CB8(s32 index, s32 i)
{

    for (; i < lbl_8039B1AC[index].pointCount - 1; i++) {
        lbl_8039B1AC[index].pointModes[i] = lbl_8039B1AC[index].pointModes[i + 1];
        lbl_8039B1AC[index].pointTimes[i] = lbl_8039B1AC[index].pointTimes[i + 1];
        lbl_8039B1AC[index].points[i] = lbl_8039B1AC[index].points[i + 1];
        strcpy(lbl_8039B1AC[index].pointNames[i], lbl_8039B1AC[index].pointNames[i + 1]);

    }
    --lbl_8039B1AC[index].pointCount;
}
void fn_80068DE0(s32 index, s32 i)
{

    for (; i < lbl_8039B1AC[index].unk1C - 1; i++) {
        lbl_8039B1AC[index].tags[i] = lbl_8039B1AC[index].tags[i + 1];
        lbl_8039B1AC[index].unk1DC[i] = lbl_8039B1AC[index].unk1DC[i + 1];
        lbl_8039B1AC[index].unk1FC[i] = lbl_8039B1AC[index].unk1FC[i + 1];
        lbl_8039B1AC[index].offsets[i] = lbl_8039B1AC[index].offsets[i + 1];
        strcpy(lbl_8039B1AC[index].slotNames[i], lbl_8039B1AC[index].slotNames[i + 1]);

    }
    --lbl_8039B1AC[index].unk1C;
}

s32 fn_80068F14(const char *path)
{
    char nameBuf[0x14];
    struct nuvec_s vecBuf;
    char slotBuf[0x10];
    s32 version;
    s32 count;
    s32 i;
    s32 j;
    s32 extra;

    fn_8006F7E0(1);
    if (EdFileOpen(path, 0) == 0) {
        goto fail;
    }
    version = EdFileReadInt();
    if (version > 0xD) {
        EdFileClose();
    fail:
        return 0;
    }
    count = EdFileReadInt();
    for (i = 0; i < count; i++) {
        s32 id;
        if (version == 1) {
            lbl_8039B1AC[i].id = EdFileReadInt();
        } else {
            EdFileRead(nameBuf, 0x14);
            lbl_8039B1AC[i].id = fn_80069900(nameBuf);
        }
        id = lbl_8039B1AC[i].id;
        if (id != -1) {
            u8 *entries = *(u8 **)((u8 *)lbl_804085C0 + 0x24);
            void *ptr = *(void **)(entries + id * 0x50 + 0x40);
            lbl_80399DAC[i].id = *(s16 *)((u8 *)ptr + 0x40);
        } else {
            lbl_80399DAC[i].id = id;
        }
            lbl_8039B1AC[i].unk04 = EdFileReadFloat();
            lbl_8039B1AC[i].unk08 = EdFileReadInt();
            if (version > 5) {
                lbl_8039B1AC[i].unk0C = EdFileReadInt();
            } else {
                lbl_8039B1AC[i].unk0C = 1;
            }
            lbl_8039B1AC[i].unk10 = EdFileReadFloat();
            lbl_8039B1AC[i].unk14 = EdFileReadInt();
            if (version > 8) {
                lbl_8039B1AC[i].unk1C = EdFileReadInt();
            } else {
                lbl_8039B1AC[i].unk1C = 0;
            }
            if (version > 9) {
                lbl_8039B1AC[i].pointCount = EdFileReadInt();
            } else {
                lbl_8039B1AC[i].pointCount = 0;
            }
            lbl_8039B1AC[i].unk28 = -1;
            if (version > 5) {
                lbl_8039B1AC[i].unk12C = EdFileReadInt();
                lbl_8039B1AC[i].unk130 = EdFileReadInt();
                lbl_8039B1AC[i].unk134 = EdFileReadFloat();
            } else {
                lbl_8039B1AC[i].unk12C = 0;
                lbl_8039B1AC[i].unk130 = -1;
                lbl_8039B1AC[i].unk134 = 0.0f;
            }
            if (version > 7) {
                lbl_8039B1AC[i].unk138 = EdFileReadFloat();
            } else {
                lbl_8039B1AC[i].unk138 = 0.0f;
            }
            if (version > 8) {
                extra = 0;
                if (lbl_8039B1AC[i].unk1C > 8) {
                    extra = 8 - lbl_8039B1AC[i].unk1C;
                    lbl_8039B1AC[i].unk1C = 8;
                }
                for (j = 0; j < lbl_8039B1AC[i].unk1C; j++) {
                    EdFileRead(lbl_8039B1AC[i].slotNames[j], 0x10);
                    lbl_8039B1AC[i].tags[j] = -1;
                    lbl_8039B1AC[i].unk1DC[j] = EdFileReadInt();
                    lbl_8039B1AC[i].unk1FC[j] = EdFileReadInt();
                    EdFileRead((char *)&lbl_8039B1AC[i].offsets[j], 0xC);
                    if (version > 0xC) {
                        lbl_8039B1AC[i].unk27C[j] = EdFileReadShort();
                        lbl_8039B1AC[i].unk28C[j] = EdFileReadShort();
                    } else {
                        lbl_8039B1AC[i].unk27C[j] = 0;
                        lbl_8039B1AC[i].unk28C[j] = 0;
                    }
                }
                for (j = 0; j < extra; j++) {
                    EdFileRead(slotBuf, 0x10);
                    EdFileReadInt();
                    EdFileReadInt();
                    EdFileRead((char *)&vecBuf, 0xC);
                    if (version > 0xC) {
                        EdFileReadShort();
                        EdFileReadShort();
                    }
                }
            } else if (version > 6) {
                EdFileRead(lbl_8039B1AC[i].slotNames[0], 0x10);
                lbl_8039B1AC[i].tags[0] = -1;
                lbl_8039B1AC[i].unk1DC[0] = EdFileReadInt();
                lbl_8039B1AC[i].unk1FC[0] = EdFileReadInt();
                if (lbl_8039B1AC[i].slotNames[0][0] != '\0') {
                    lbl_8039B1AC[i].unk1C = 1;
                }
            }
            if (version > 4) {
                lbl_8039B1AC[i].unk24 = EdFileReadInt();
            } else {
                lbl_8039B1AC[i].unk24 = 0;
            }
            extra = 0;
            if (lbl_8039B1AC[i].unk14 > 8) {
                extra = 8 - lbl_8039B1AC[i].unk14;
                lbl_8039B1AC[i].unk14 = 8;
            }
            lbl_8039B1AC[i].unk18 = 0;
            for (j = 0; j < lbl_8039B1AC[i].unk14; j++) {
                EdFileRead((char *)&lbl_8039B1AC[i].unk2C[j], 0xC);
                lbl_8039B1AC[i].unk8C[j] = EdFileReadFloat();
                if (version > 2) {
                    EdFileRead((char *)&lbl_8039B1AC[i].unkAC[j], 0xC);
                } else {
                    memset(&lbl_8039B1AC[i].unkAC[j], 0, 0xC);
                }
                if (version > 3) {
                    lbl_8039B1AC[i].unk10C[j] = EdFileReadInt();
                } else if (j < lbl_8039B1AC[i].unk14 - 1) {
                    lbl_8039B1AC[i].unk10C[j] = 2;
                } else {
                    lbl_8039B1AC[i].unk10C[j] = 0;
                }
                lbl_8039B1AC[i].unk18 += lbl_8039B1AC[i].unk10C[j];
            }
            for (j = 0; j < extra; j++) {
                EdFileRead((char *)&vecBuf, 0xC);
                EdFileReadFloat();
                if (version > 2) {
                    EdFileRead((char *)&vecBuf, 0xC);
                }
                if (version > 3) {
                    EdFileReadInt();
                }
            }
            extra = 0;
            lbl_8039B1AC[i].unk29C = 0.99f;
            if (lbl_8039B1AC[i].pointCount > 8) {
                extra = 8 - lbl_8039B1AC[i].pointCount;
                lbl_8039B1AC[i].pointCount = 8;
            }
            if (version > 0xA) {
                for (j = 0; j < lbl_8039B1AC[i].pointCount; j++) {
                    EdFileRead(lbl_8039B1AC[i].pointNames[j], 0x10);
                    lbl_8039B1AC[i].pointModes[j] = -1;
                    lbl_8039B1AC[i].pointTypes[j] = EdFileReadInt();
                    lbl_8039B1AC[i].pointTimes[j] = EdFileReadFloat();
                    EdFileRead((char *)&lbl_8039B1AC[i].points[j], 0xC);
                }
                for (j = 0; j < extra; j++) {
                    EdFileRead(slotBuf, 0x10);
                    EdFileReadInt();
                    EdFileReadFloat();
                    EdFileRead((char *)&vecBuf, 0xC);
                }
            } else if (version == 0xA) {
                for (j = 0; j < lbl_8039B1AC[i].pointCount; j++) {
                    lbl_8039B1AC[i].pointModes[j] = (s32)EdFileReadFloat();
                    lbl_8039B1AC[i].pointTypes[j] = 1;
                    lbl_8039B1AC[i].pointTimes[j] = EdFileReadFloat();
                    EdFileRead((char *)&lbl_8039B1AC[i].points[j], 0xC);
                }
                for (j = 0; j < extra; j++) {
                    EdFileReadFloat();
                    EdFileReadFloat();
                    EdFileRead((char *)&vecBuf, 0xC);
                }
            }
            if (version > 0xB) {
                lbl_8039B1AC[i].unk3E0.x = EdFileReadFloat();
                lbl_8039B1AC[i].unk3E0.y = EdFileReadFloat();
                lbl_8039B1AC[i].unk3E0.z = EdFileReadFloat();
            } else {
                lbl_8039B1AC[i].unk3E0.x = 0.0f;
                lbl_8039B1AC[i].unk3E0.y = 0.0f;
                lbl_8039B1AC[i].unk3E0.z = 0.0f;
            }
        }
        EdFileClose();
        for (i = 0; i < count; i++) {
            if (lbl_8039B1AC[i].id != -1) {
                edobjConvertPathToAnim(i);
            }
        }
        {
            s32 k;
            for (k = 0; k < 64; k++) {
                struct AudioPathSlot *slot = &lbl_80399DAC[k];
                lbl_8039B1AC[k].tags[0] = -1;
                if (slot->id != -1) {
                    struct AudioAnimState *anim = slot->animation;
                    if (anim != NULL) {
                        anim->unk44 = 0.0f;
                        anim->repeating = 1;
                        anim->time = (f32)lbl_8039B1AC[k].unk24;
                        anim->playing = 0;
                        anim->backwards = 0;
                    }
                }
            }
        }
        lbl_8040AEDC = count;
        lbl_8040AEE4 = 0;
        lbl_8040AEE0 = 0;
        lbl_8040AED0 = 0;
        lbl_8040AED4 = 0;
        lbl_8040AED8 = -1;
        fn_80067294(1.0f);
        return 1;
}

/* Retail .rodata before fn_80069810's pool: stripped editor menu strings (rodata_layout.py placeholders). */
static const char unk_80196BC4[] = "%s\\Objects.dat";

static const char unk_80196BD4[] = "Saved OK";

static const char unk_80196BE0[] = "File Save Error";

static const u32 unk_80196BF0[2] __attribute__((section(".rodata"))) = { 0x25732E6F, 0x626A0000 };

static const char unk_80196BF8[] = "Loaded OK";

static const char unk_80196C04[] = "File Load Error";

static const u32 unk_80196C14[4] = { 0x80000000, 0x80FF0000, 0x80808080, 0x80404040 };

static const char unk_80196C24[] = "Instance Select";

static const u32 unk_80196C34[2] __attribute__((section(".rodata"))) = { 0x4E6F6E65, 0 };

static const char unk_80196C3C[] = "Switch Type";

static const u32 unk_80196C48[2] __attribute__((section(".rodata"))) = { 0x53776974, 0x63680000 };

static const char unk_80196C50[] = "Switch One Cycle";

static const char unk_80196C64[] = "Switch Continuous";

static const char unk_80196C78[] = "Proximity";

static const char unk_80196C84[] = "Proximity One Cycle";

static const char unk_80196C98[] = "Proximity Continuous";

static const u32 unk_80196CB0[2] __attribute__((section(".rodata"))) = { 0x54657272, 0x61696E00 };

static const char unk_80196CB8[] = "Terrain One Cycle";

static const char unk_80196CCC[] = "Terrain Continuous";

static const char unk_80196CE0[] = "Switch Menu";

static const char unk_80196CEC[] = "Switch Type...";

static const char unk_80196CFC[] = "Switch ID";

static const char unk_80196D08[] = "Switch Delay";

static const char unk_80196D18[] = "Switch Var";

static const u32 unk_80196D24[2] __attribute__((section(".rodata"))) = { 0, 0x41A00000 };

static const char unk_80196D2C[] = "Anim Properties";

static const char unk_80196D3C[] = "Anim Speed";

static const char unk_80196D48[] = "Anim Pause";

static const char unk_80196D54[] = "Start Offset";

static const char unk_80196D64[] = "Switch Menu...";

static const char unk_80196D74[] = "Oscillate";

static const u32 unk_80196D80[3] = { 0, 0x3DCCCCCD, 0x41200000 };

static const char unk_80196D8C[] = "Waypoint Properties";

static const u32 unk_80196DA0[4] = { 0x53706565, 0x64000000, 0x5820526F, 0x74000000 };

static const char unk_80196DB0[] = "(%1.01f)";

static const u32 unk_80196DBC[4] = { 0x5920526F, 0x74000000, 0x5A20526F, 0x74000000 };

static const char unk_80196DCC[] = "Time to next WP";

static const u32 unk_80196DDC[6] = { 0, 0x3F800000, 0x42652EE0, 0xC4B40000, 0x45340000, 0x3DCCCCCD };

static const char unk_80196DF4[] = "Sound Type";

static const u32 unk_80196E00[2] __attribute__((section(".rodata"))) = { 0x4E4F4E45, 0 };

static const char unk_80196E08[] = "Highlighted Sound Type";

static const char unk_80196E20[] = "Current Sound Settings";

static const char unk_80196E38[] = "Highlighted Sound Type...";

static const char unk_80196E54[] = "Repeating Sound";

static const char unk_80196E64[] = "Repeat Every";

static const char unk_80196E74[] = "Sound Trigger Time";

static const u32 unk_80196E88[4] = { 0x43300000, 0x80000000, 0x3F800000, 0x3DCCCCCD };

static const char unk_80196E98[] = "Particle Type";

static const char unk_80196EA8[] = "Highlighted Particle Type";

static const char unk_80196EC4[] = "Highlighted Particle Settings";

static const char unk_80196EE4[] = "Highlighted Particle Type...";

static const char unk_80196F04[] = "Particle Rate";

static const char unk_80196F14[] = "Only On Moving";

static const char unk_80196F24[] = "Attached Particles";

static const char unk_80196F38[] = "Particle Type...";

static const char unk_80196F4C[] = "Highlighted Ptle Settings...";

static const char unk_80196F6C[] = "Attached Sounds";

static const char unk_80196F7C[] = "Sound Type...";

static const char unk_80196F8C[] = "Current Sound Settings...";

static const char unk_80196FA8[] = "Bounciness";

static const char unk_80196FB4[] = "Player Grav";

static const u32 unk_80196FC0[10] = { 0x54656E73, 0x696F6E00, 0x44616D70, 0x696E6700, 0xBDCCCCCD, 0x3E4CCCCD, 0, 0x3F800000, 0x4F707469, 0x6F6E7300 };

static const char unk_80196FE8[] = "Anim Properties...";

static const char unk_80196FFC[] = "Waypoint Properties...";

static const char unk_80197014[] = "Attached Particles...";

static const char unk_8019702C[] = "Attached Sounds...";

static const char unk_80197040[] = "Bounciness...";

static const char unk_80197050[] = "Save Objects";

static const char unk_80197060[] = "Load Objects";

static const char unk_80197070[] = "Reset Anims";

static const u32 unk_8019707C[10] = { 0x536E6170, 0x20590000, 0x536E6170, 0x20585A00, 0x3F000000, 0x3F800000, 0x3E800000, 0x3E800000, 0x3E800000, 0x3F000000 };

static const char unk_801970A4[] = "Object Editor";

void fn_80069810(void)
{
    s32 i;

    for (i = 0; i < 64; i++) {
        struct AudioPathSlot *slot = &lbl_80399DAC[i];
        lbl_8039B1AC[i].tags[0] = -1;
        if (slot->id != -1) {
            struct AudioAnimState *anim = slot->animation;
            if (anim != NULL) {
                anim->unk44 = 0.0f;
                anim->repeating = 1;
                anim->time = (f32)lbl_8039B1AC[i].unk24;
                anim->playing = 0;
                anim->backwards = 0;
            }
        }
    }
}

/* Retail .rodata before fn_8006998C's pool: stripped data (rodata_layout.py placeholders). */
static const u32 unk_801970C0[12] = { 0, 0x42200000, 0, 0, 0x43300000, 0x80000000, 0x3C8EFA35, 0x3C8EFA35, 0x3C8EFA35, 0x3F800000, 0x42480000, 0x3F800000 };

static const char unk_801970F0[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_80197118[] = "VuMtxInitRot NOT fully implemented!";

static const u32 unk_8019713C[12] = { 0, 0x3F666666, 0xBF800000, 0x43300000, 0, 0x459C4000, 0x3D4CCCCD, 0x40000000, 0x3C23D70A, 0, 0, 0 };

static const char unk_8019716C[] = "WARNING: %d Orphan(s)";

static const char unk_80197184[] = "Info Box";

static const char unk_80197190[] = "Co-ordinates";

static const char unk_801971A0[] = "Current List: Level";

static const char unk_801971B4[] = "Current List: General";

static const char unk_801971CC[] = "Current List: Character";

static const char unk_801971E4[] = "Current Type: <none>";

static const char unk_801971FC[] = "Current Type: %s";

static const char unk_80197210[] = "Clipboard: <none>";

static const char unk_80197224[] = "Clipboard: %d items";

static const char unk_80197238[] = "Clipboard: %s";

static const char unk_80197248[] = "Enclosed: %d";

static const char unk_80197258[] = "Highlight: <none>";

static const char unk_8019726C[] = "Highlight: %s";

static const char unk_8019727C[] = "Particles:";

static const u32 unk_80197288[2] __attribute__((section(".rodata"))) = { 0x25642028, 0x25642900 };

static const char unk_80197290[] = "Multiple Copy Mode";

static const char unk_801972A4[] = "Dpad Mode: Emit Rotate";

static const char unk_801972BC[] = "Dpad Mode: Grav Rotate";

static const char unk_801972D4[] = "Dpad Mode: Offset (%0.2f)";

static const char unk_801972F0[] = "Dpad Mode: Reflections";

static const char unk_80197308[] = "XYZ: %0.2f %0.2f %0.2f";

static const char unk_80197320[] = "RotZ: %d";

static const char unk_8019732C[] = "RotY: %d";

static const char unk_80197338[] = "EmitRotZ: %d";

static const char unk_80197348[] = "EmitRotY: %d";

static const u32 unk_80197358[12] = { 0x3F000000, 0, 0x3F0CCCCD, 0x3D4CCCCD, 0x3F19999A, 0xBD4CCCCD, 0x3F266666, 0xBCCCCCCD, 0x3CCCCCCD, 0x3EC00000, 0x3E000000, 0x3E800000 };

void fn_800698B0(s32 a)
{
    lbl_804085C0 = a;
}
void fn_800698B8(void)
{
    s32 i;
    s16 none = -1;

    for (i = 0; i < 64; i++) {
        lbl_80399DAC[i].id = none;
        lbl_8039B1AC[i].id = -1;
    }
    lbl_8040AEDC = 0;
}
s32 fn_80069900(const char* name)
{
    s32 i;
    if (lbl_804085C0) {
        for (i = 0; i < *(s32*)((u8*)lbl_804085C0 + 0x20); i++) {
            u8* entries = *(u8**)((u8*)lbl_804085C0 + 0x24);
            if (fn_800076E4(*(const char**)(entries + i * 0x50 + 0x44), name, 0x13) == 0)
                return i;
        }
    }
    return -1;
}

void fn_8006998C(f32 bestDist)
{
    struct nuvec_s diff;
    s32 i;
    f32 dist;

    if (lbl_8040AEE8 != -1 &&
        lbl_803AC5B8[lbl_8040AEE8].id != -1 &&
        lbl_803AC5B8[lbl_8040AEE8].id != 99999) {
        NuVecSub(&diff, &lbl_803B6DF8, (struct nuvec_s *)&lbl_803AC5B8[lbl_8040AEE8]);
        dist = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        if (dist == 0.0f)
            return;
    }

    lbl_8040AEE8 = -1;
    for (i = 0; i < 512; i++) {
        if (lbl_803AC5B8[i].id != -1 && lbl_803AC5B8[i].id != 99999) {
            NuVecSub(&diff, &lbl_803B6DF8, (struct nuvec_s *)&lbl_803AC5B8[i]);
            dist = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
            if (bestDist < 0.0f || dist < bestDist) {
                lbl_8040AEE8 = i;
                bestDist = dist;
            }
        }
    }
}

/* Retail .rodata before UpdateTotalPtls's pool: stripped data (rodata_layout.py placeholders). */
static const u32 unk_8019738C[3] = { 0x3D4CCCCD, 0x3F000000, 0x437F0000 };

static const char unk_80197398[] = "Name Duplicate";

static const u32 unk_801973A8[4] = { 0x80000000, 0x80FF0000, 0x80808080, 0x80404040 };

static const char unk_801973B8[] = "Type Name";

static const u32 unk_801973C4[14] = { 0x3F800000, 0x4E657725, 0x64000000, 0x25732530, 0x33640000, 0x25730000, 0x43360B61, 0x43300000, 0x80000000, 0x43360B61, 0, 0x43300000, 0x80000000, 0x46800000 };

void UpdateTotalPtls(struct AudioEmitter *arg0)
{
    f32 onTime = 0.0f;
    f32 totalTime = 0.0f;
    s32 i;

    while (totalTime < arg0->unkA4) {
        f32 rem = arg0->unkA4 - totalTime;
        f32 pulse = arg0->unk1C + arg0->unk20;
        if (rem < pulse) {
            onTime += rem;
            totalTime += rem;
        } else {
            onTime += pulse;
            totalTime += pulse;
        }
        rem = arg0->unkA4 - totalTime;
        if (rem < arg0->unk24) {
            totalTime += rem;
        } else {
            totalTime += arg0->unk24;
        }
    }

    arg0->unk12 = (s16)((f32)arg0->unk14 * (onTime / totalTime) * arg0->unkA4);
    if (arg0->unk12 <= 0) {
        arg0->unk12 = 1;
    }
    arg0->unk12 *= (arg0->unk408 + 1);

    for (i = 0; i < 512; i++) {
        s32 id = lbl_803AC5B8[i].id;
        if (id != -1 && id != 99999) {
            if (lbl_804083FC[lbl_80408404[id].unk102] == arg0) {
                DebReAlloc(&lbl_80408404[id], arg0->unk12);
            }
        }
    }
}

/* Retail .rodata before FileLoadSingleEffectType's pool: stripped data (rodata_layout.py placeholders). */
static const char unk_80197408[] = "Particles per Second";

static const u32 unk_80197420[3] = { 0x43300000, 0x80000000, 0x44960000 };

static const char unk_8019742C[] = "Particle Life";

static const u32 unk_8019743C[15] = { 0, 0x41200000, 0x3F800000, 0x3DCCCCCD, 0x43360B61, 0x43300000, 0x80000000, 0x3F000000, 0, 0x800000C0, 0x80FF0000, 0x80808080, 0x80404040, 0x4D657373, 0x61676500 };

static const char unk_80197478[] = "Effect List";

static const u32 unk_80197484[6] = { 0x47656E65, 0x72616C00, 0x4C657665, 0x6C000000, 0x43686172, 0 };

static const char unk_8019749C[] = "Switch Type";

static const u32 unk_801974A8[2] __attribute__((section(".rodata"))) = { 0x4E6F6E65, 0 };

static const char unk_801974B0[] = "Global Switch";

static const char unk_801974C0[] = "Switch Menu";

static const char unk_801974CC[] = "Switch Type...";

static const char unk_801974DC[] = "Switch ID";

static const char unk_801974E8[] = "Switch Var";

static const u32 unk_801974F4[2] __attribute__((section(".rodata"))) = { 0, 0x41A00000 };

static const char unk_801974FC[] = "Draw Flag";

static const char unk_80197508[] = "Before Fog";

static const char unk_80197514[] = "After Fog";

static const char unk_80197520[] = "Super Early";

static const char unk_8019752C[] = "Panel Mode";

static const char unk_80197538[] = "Render Settings";

static const char unk_80197548[] = "Draw Flag...";

static const char unk_80197558[] = "Group ID";

static const char unk_80197564[] = "Master Test Switch";

static const char unk_80197578[] = "Test Page Menu";

static const char unk_80197588[] = "Start Page 1";

static const char unk_80197598[] = "Start Page 2";

static const char unk_801975A8[] = "Stop Page 1";

static const char unk_801975B4[] = "Stop Page 2";

static const char unk_801975C0[] = "Clear Page 1";

static const char unk_801975D0[] = "Clear Page 2";

static const char unk_801975E0[] = "Dpad Mode";

static const char unk_801975EC[] = "Emitter Rotate";

static const char unk_801975FC[] = "Gravity Rotate";

static const u32 unk_8019760C[2] __attribute__((section(".rodata"))) = { 0x4F666673, 0x65740000 };

static const char unk_80197614[] = "Reflections";

static const char unk_80197620[] = "Orphan List";

static const char unk_8019762C[] = "Particle Type";

static const char unk_8019763C[] = "Add Effect";

static const char unk_80197648[] = "Quick Delete";

static const char unk_80197658[] = "Particle Colour";

static const char unk_80197668[] = "Colour Grad";

static const char unk_80197674[] = "Distortion Grad";

static const char unk_80197684[] = "Alpha Grad";

static const char unk_80197690[] = "X-axis Distortion";

static const char unk_801976A4[] = "Y-axis Distortion";

static const u32 unk_801976B8[5] = { 0x43300000, 0, 0x437F0000, 0x3F800000, 0 };

static const char unk_801976CC[] = "Particle Jibber";

static const char unk_801976DC[] = "Jibber X Freq";

static const char unk_801976EC[] = "Jibber X Amp";

static const char unk_801976FC[] = "Jibber Y Freq";

static const char unk_8019770C[] = "Jibber Y Amp";

static const u32 unk_8019771C[3] = { 0, 0x42000000, 0x447A0000 };

static const char unk_80197728[] = "Particle Bounce";

static const char unk_80197738[] = "Plane Offset";

static const char unk_80197748[] = "Bounce Factor";

static const u32 unk_80197758[6] = { 0x43300000, 0x80000000, 0xC0000000, 0x40800000, 0, 0x40000000 };

static const char unk_80197770[] = "Particle Ghosts";

static const char unk_80197780[] = "Number of Ghosts";

static const char unk_80197794[] = "Ghost Separation";

static const u32 unk_801977A8[2] __attribute__((section(".rodata"))) = { 0, 0x3F800000 };

static const char unk_801977B0[] = "Star Settings";

static const char unk_801977C0[] = "Number of Points";

static const char unk_801977D4[] = "Radius Ratio";

static const u32 unk_801977E4[2] __attribute__((section(".rodata"))) = { 0x3DCCCCCD, 0x3F4CCCCD };

static const char unk_801977EC[] = "Sound ID";

static const u32 unk_801977F8[2] __attribute__((section(".rodata"))) = { 0x4E4F4E45, 0 };

static const char unk_80197800[] = "Sound Control";

static const u32 unk_80197810[3] = { 0x4F666600, 0x4F6E2045, 0x64676500 };

static const char unk_8019781C[] = "Off Edge";

static const char unk_80197828[] = "Per Particle";

static const char unk_80197838[] = "Continuous";

static const char unk_80197844[] = "Sound %d Menu";

static const char unk_80197854[] = "Sound ID...";

static const char unk_80197860[] = "Sound Control...";

static const char unk_80197874[] = "Attached Sounds";

static const char unk_80197884[] = "Sound %d...";

static const char unk_80197890[] = "Collision Spheres";

static const char unk_801978A4[] = "Collision Envelope";

static const char unk_801978B8[] = "Num Spheres";

static const char unk_801978C4[] = "Default Envelope";

static const u32 unk_801978D8[2] __attribute__((section(".rodata"))) = { 0x3F800000, 0x461C4000 };

static const char unk_801978E0[] = "Collision Torus";

static const char unk_801978F0[] = "Torus Life";

static const char unk_801978FC[] = "Base Major Radius";

static const char unk_80197910[] = "Base Minor Radius";

static const char unk_80197924[] = "Major Radius Envelope";

static const char unk_8019793C[] = "Minor Radius Envelope 1";

static const char unk_80197954[] = "Minor Radius Envelope 2";

static const u32 unk_8019796C[7] = { 0, 0x43300000, 0x80000000, 0x40A00000, 0, 0x3C23D70A, 0x3F800000 };

static const char unk_80197988[] = "Damage Flags";

static const u32 unk_80197998[4] = { 0x476F6F64, 0, 0x4576696C, 0 };

static const char unk_801979A8[] = "Particle Damage";

static const char unk_801979B8[] = "Damage Flags...";

static const char unk_801979C8[] = "Collision Spheres...";

static const char unk_801979E0[] = "Collision Torus...";

static const char unk_801979F4[] = "Particle Size";

static const char unk_80197A04[] = "Width Envelope";

static const char unk_80197A14[] = "Height Envelope";

static const char unk_80197A24[] = "Min Size";

static const char unk_80197A30[] = "(%1.01f)";

static const char unk_80197A3C[] = "Max Size";

static const char unk_80197A48[] = "Copy Width to Height";

static const char unk_80197A60[] = "Copy Height to Width";

static const u32 unk_80197A78[7] = { 0x3F800000, 0, 0x43300000, 0x80000000, 0x459C4000, 0, 0x3DCCCCCD };

static const char unk_80197A94[] = "Particle Rotation";

static const char unk_80197AA8[] = "Rotation Envelope";

static const char unk_80197ABC[] = "Min Rotation";

static const char unk_80197ACC[] = "Max Rotation";

static const u32 unk_80197ADC[5] = { 0x3F800000, 0x3BB40000, 0xC4340000, 0x44B40000, 0x3DCCCCCD };

static const char unk_80197AF0[] = "Repeat Box";

static const u32 unk_80197AFC[2] __attribute__((section(".rodata"))) = { 0x585A204C, 0x6F636B00 };

static const char unk_80197B04[] = "Repeat Box X";

static const char unk_80197B14[] = "Repeat Box Y";

static const char unk_80197B24[] = "Repeat Box Z";

static const u32 unk_80197B34[5] = { 0, 0x43300000, 0x80000000, 0x40A00000, 0x3DCCCCCD };

static const char unk_80197B48[] = "Repeat / Radii";

static const u32 unk_80197B58[2] __attribute__((section(".rodata"))) = { 0x52657065, 0x61740000 };

static const char unk_80197B60[] = "Repeat Box...";

static const char unk_80197B70[] = "CutOff Rad";

static const char unk_80197B7C[] = "CutOn Rad";

static const char unk_80197B88[] = "DrawCutOff Rad";

static const char unk_80197B98[] = "SoundCutOff Rad";

static const char unk_80197BA8[] = "CameraCutOff Rad";

static const u32 unk_80197BBC[6] = { 0, 0x43300000, 0x80000000, 0x41C80000, 0, 0x40A00000 };

static const char unk_80197BD4[] = "Emitter Variation";

static const char unk_80197BE8[] = "Rand Emit X";

static const char unk_80197BF4[] = "Rand Emit Y";

static const char unk_80197C00[] = "Rand Emit Z";

static const char unk_80197C0C[] = "Rand Mag X";

static const char unk_80197C18[] = "Rand Rot Y";

static const char unk_80197C24[] = "Rand Rot Z";

static const char unk_80197C30[] = "Rand Mag";

static const char unk_80197C3C[] = "Step Rot Y";

static const char unk_80197C48[] = "Step Rot Z";

static const u32 unk_80197C54[10] = { 0, 0x43300000, 0x80000000, 0x40A00000, 0, 0x3BB40000, 0x43340000, 0x3DCCCCCD, 0xC2B40000, 0x42B40000 };

static const char unk_80197C7C[] = "Random Start";

static const char unk_80197C8C[] = "Base Emit Vector";

static const char unk_80197CA0[] = "Rand Start X";

static const char unk_80197CB0[] = "Rand Start Y";

static const char unk_80197CC0[] = "Rand Start Z";

static const char unk_80197CD0[] = "Base Mag";

static const char unk_80197CDC[] = "Base Rot Y";

static const char unk_80197CE8[] = "Base Rot Z";

static const char unk_80197CF4[] = "Ramp Time";

static const u32 unk_80197D00[10] = { 0x43300000, 0x80000000, 0x40A00000, 0, 0x3BB40000, 0xC3340000, 0x43B40000, 0x3DCCCCCD, 0x43340000, 0xC2B40000 };

static const char unk_80197D28[] = "Start Velocity";

static const char unk_80197D38[] = "Emit Point Velocity";

static const char unk_80197D4C[] = "Start Vel X";

static const char unk_80197D58[] = "Start Vel Y";

static const char unk_80197D64[] = "Start Vel Z";

static const char unk_80197D70[] = "Mag Velocity";

static const char unk_80197D80[] = "Rot Y Vel";

static const char unk_80197D8C[] = "Rot Z Vel";

static const u32 unk_80197D98[12] = { 0x43300000, 0x80000000, 0x41200000, 0xC0A00000, 0x40A00000, 0, 0x3BB40000, 0xC3340000, 0x43B40000, 0x3DCCCCCD, 0x43340000, 0xC2B40000 };

static const char unk_80197DC8[] = "Scale Effect";

static const char unk_80197DD8[] = "Scale Factor";

static const char unk_80197DE8[] = "Super Scale";

static const char unk_80197DF4[] = "Instance Settings";

static const char unk_80197E08[] = "Base Priority";

static const char unk_80197E18[] = "Dynamic Priority";

static const char unk_80197E2C[] = "Scale Effect...";

static const char unk_80197E3C[] = "Texture Select";

static const u32 unk_80197E4C[4] = { 0x49000000, 0x3B800000, 0x54657874, 0x75726500 };

static const char unk_80197E5C[] = "Addative";

static const char unk_80197E68[] = "Modulative";

static const char unk_80197E74[] = "Subtractive";

static const u32 unk_80197E80[2] __attribute__((section(".rodata"))) = { 0x476C6173, 0x73000000 };

static const char unk_80197E88[] = "Texture Selector...";

static const char unk_80197E9C[] = "Emitter Timing";

static const u32 unk_80197EAC[2] __attribute__((section(".rodata"))) = { 0x4F6E2054, 0x696D6500 };

static const char unk_80197EB4[] = "Random On Time";

static const char unk_80197EC4[] = "Off Time";

static const char unk_80197ED0[] = "Random Off Time";

static const u32 unk_80197EE0[5] = { 0x43300000, 0x80000000, 0x40A00000, 0x3C23D70A, 0 };

static const char unk_80197EF4[] = "Emitter Vel";

static const u32 unk_80197F00[11] = { 0x43300000, 0x80000000, 0x41200000, 0x41A00000, 0x47726176, 0x69747900, 0x43300000, 0x80000000, 0xC1200000, 0x41A00000, 0x2E000000 };

static const char unk_80197F2C[] = "particle";

static const u32 unk_80197F38[1] __attribute__((section(".rodata"))) = { 0x70746C00 };

static const char unk_80197F3C[] = "%s\\%s.%s";

static const char unk_80197F48[] = "%s\\%s.bak";

static const char unk_80197F54[] = "%s\\char.%s";

static const char unk_80197F60[] = "%s\\char.bak";

static const char unk_80197F6C[] = "Saved OK";

static const char unk_80197F78[] = "Saved OK - Backup Failed";

static const char unk_80197F94[] = "File Save Error";

static const u32 unk_80197FA4[1] __attribute__((section(".rodata"))) = { 0 };

void FileLoadSingleEffectType(struct ParticleDef *p, s32 version, s8 arg2)
{
    struct nuvec_s dummy;
    s32 i;
    s32 val;
    s32 count;
    char buf[16];

    EdFileRead(p->name, 0x10);
    p->unk10 = arg2;
    if (version <= 0x1B) {
        val = EdFileReadShort();
        if (val > 0) {
            p->unk14 = val * 0x3C;
        } else if (val < 0) {
            p->unk14 = 0x3C / -val;
        } else {
            p->unk14 = 0;
        }
    } else {
        p->unk14 = EdFileReadShort();
    }
    p->unk12 = EdFileReadShort();
    if (version <= 0x1B) {
        p->unk18 = (f32)EdFileReadShort() / 60.0f;
        p->unk1C = (f32)EdFileReadShort() / 60.0f;
        p->unk20 = (f32)EdFileReadShort() / 60.0f;
        p->unk24 = (f32)EdFileReadShort() / 60.0f;
        p->unk28 = (f32)EdFileReadShort() / 60.0f;
    } else {
        p->unk18 = EdFileReadFloat();
        p->unk1C = EdFileReadFloat();
        p->unk20 = EdFileReadFloat();
        p->unk24 = EdFileReadFloat();
        p->unk28 = EdFileReadFloat();
    }
    p->unk2C = EdFileReadChar();
    p->unk2D = EdFileReadChar();
    p->unk2E = EdFileReadChar();
    p->unk2F = EdFileReadChar();
    p->unk30 = EdFileReadFloat();
    if (version <= 5) {
        p->unk34 = 0.0f;
        p->unk38 = 25.0f;
    } else {
        p->unk34 = EdFileReadFloat();
        p->unk38 = EdFileReadFloat();
    }
    if (version <= 9) {
        p->unk3C = 0.0f;
    } else {
        p->unk3C = EdFileReadFloat();
    }
    if (version <= 0x16) {
        p->unk40 = 0.0f;
    } else {
        p->unk40 = EdFileReadFloat();
    }
    if (version > 0x17) {
        p->unk44 = EdFileReadFloat();
    } else {
        p->unk44 = 0.5f;
    }
    if (version <= 6) {
        EdFileReadInt();
        EdFileReadInt();
    }
    p->unk48 = EdFileReadFloat();
    p->unk4C = EdFileReadFloat();
    p->unk50 = EdFileReadFloat();
    p->unk54 = EdFileReadFloat();
    if (version <= 0x11) {
        dummy.x = EdFileReadFloat();
        dummy.y = EdFileReadFloat();
        dummy.z = EdFileReadFloat();
    }
    p->unk58 = EdFileReadFloat();
    p->unk5C = EdFileReadFloat();
    p->unk60 = EdFileReadFloat();
    if (version <= 0x11) {
        dummy.x = EdFileReadFloat();
        dummy.y = EdFileReadFloat();
        dummy.z = EdFileReadFloat();
    }
    if ((version == 0x12 || version == 0x13) && p->unk2C == 6) {
        p->unk54 *= 2.0f;
        p->unk60 *= 2.0f;
    }
    if (version > 0x1C) {
        p->unk64 = EdFileReadFloat();
        p->unk68 = EdFileReadFloat();
        p->unk6C = EdFileReadFloat();
    } else {
        p->unk6C = 0.0f;
        p->unk68 = 0.0f;
        p->unk64 = 0.0f;
    }
    p->unk70 = EdFileReadFloat();
    p->unk74 = EdFileReadFloat();
    p->unk78 = EdFileReadFloat();
    p->unk7C = EdFileReadFloat();
    p->unk80 = EdFileReadFloat();
    p->unk84 = EdFileReadFloat();
    p->unk88 = EdFileReadFloat();
    p->unk8C = EdFileReadFloat();
    p->unk90 = EdFileReadFloat();
    p->unk94 = EdFileReadFloat();
    p->unk98 = EdFileReadFloat();
    p->unk9C = EdFileReadFloat();
    p->unkA0 = EdFileReadFloat();
    p->unkA4 = EdFileReadFloat();
    p->unkA8 = EdFileReadShort();
    p->unkAA = EdFileReadChar();
    p->unkAB = EdFileReadChar();
    p->unkAC = EdFileReadFloat();
    p->unkB0 = EdFileReadFloat();
    p->unkB4 = EdFileReadFloat();
    p->unkB8 = EdFileReadFloat();
    p->unkBC = EdFileReadFloat();
    if (version > 0x20) {
        for (i = 0; i < 8; i++) {
            p->col[i].time = EdFileReadFloat();
            p->col[i].r = EdFileReadChar();
            p->col[i].g = EdFileReadChar();
            p->col[i].b = EdFileReadChar();
            EdFileReadChar();
        }
    } else {
        for (i = 0; i < 8; i++) {
            p->col[i].time = EdFileReadFloat();
            p->col[i].r = (s8)EdFileReadFloat();
            p->col[i].g = (s8)EdFileReadFloat();
            p->col[i].b = (s8)EdFileReadFloat();
        }
    }
    for (i = 0; i < 8; i++) {
        p->arr100[i].time = EdFileReadFloat();
        p->arr100[i].val = EdFileReadFloat();
    }
    if (version <= 0x14) {
        p->unk140 = 0.125f;
        p->unk144 = 0.125f;
    } else {
        p->unk140 = EdFileReadFloat();
        p->unk144 = EdFileReadFloat();
    }
    p->unk148 = EdFileReadFloat();
    p->unk14C = EdFileReadFloat();
    for (i = 0; i < 8; i++) {
        p->arr150[i].time = EdFileReadFloat();
        p->arr150[i].val = EdFileReadFloat();
    }
    for (i = 0; i < 8; i++) {
        p->arr190[i].time = EdFileReadFloat();
        p->arr190[i].val = EdFileReadFloat();
    }
    p->unk1D0 = EdFileReadFloat();
    p->unk1D4 = EdFileReadFloat();
    for (i = 0; i < 8; i++) {
        p->arr1D8[i].time = EdFileReadFloat();
        p->arr1D8[i].val = EdFileReadFloat();
    }
    for (i = 0; i < 8; i++) {
        p->arr218[i].time = EdFileReadFloat();
        p->arr218[i].val = EdFileReadFloat();
    }
    for (i = 0; i < 8; i++) {
        p->arr258[i].time = EdFileReadFloat();
        p->arr258[i].val = EdFileReadFloat();
    }
    p->unk298 = EdFileReadFloat();
    p->unk29C = EdFileReadFloat();
    p->unk2A0 = EdFileReadFloat();
    p->unk2A4 = EdFileReadFloat();
    if (version > 2) {
        for (i = 0; i < 8; i++) {
            p->arr2AC[i].time = EdFileReadFloat();
            p->arr2AC[i].val = EdFileReadFloat();
        }
        p->unk2EC = EdFileReadChar();
    } else {
        p->unk2EC = 0;
    }
    if (version > 0x10) {
        p->unk2ED = EdFileReadChar();
    } else {
        p->unk2ED = 0;
    }
    if (p->unk2E == 7) {
        p->unk2ED = 2;
    }
    if (version > 0x1E) {
        p->unk2EE = EdFileReadChar();
    } else {
        p->unk2EE = 3;
    }
    if (version > 0x1F) {
        p->unk2EF = EdFileReadChar();
        p->unk2F0 = EdFileReadFloat();
        p->unk2F4 = EdFileReadFloat();
        p->unk2F8 = EdFileReadFloat();
    } else {
        p->unk2EF = 0;
        p->unk2F0 = 1.0f;
        p->unk2F4 = 1.0f;
        p->unk2F8 = 1.0f;
    }
    if (version > 0x1D) {
        p->unk2FC = EdFileReadFloat();
        p->unk300 = EdFileReadFloat();
        p->unk304 = EdFileReadFloat();
        for (i = 0; i < 8; i++) {
            p->arr308[i].time = EdFileReadFloat();
            p->arr308[i].val = EdFileReadFloat();
        }
        for (i = 0; i < 8; i++) {
            p->arr348[i].time = EdFileReadFloat();
            p->arr348[i].val = EdFileReadFloat();
        }
        for (i = 0; i < 8; i++) {
            p->arr388[i].time = EdFileReadFloat();
            p->arr388[i].val = EdFileReadFloat();
        }
    } else {
        p->unk2FC = 1.0f;
        p->unk300 = 0.1f;
        p->unk304 = 0.0f;
        p->arr308[0].time = 0.0f;
        p->arr308[0].val = 0.0f;
        p->arr308[1].time = 1.0f;
        p->arr308[1].val = 1.0f;
        p->arr348[0].time = 0.0f;
        p->arr348[0].val = 0.0f;
        p->arr348[1].time = 1.0f;
        p->arr348[1].val = 1.0f;
        p->arr388[0].time = 0.0f;
        p->arr388[0].val = 0.0f;
        p->arr388[1].time = 1.0f;
        p->arr388[1].val = 1.0f;
    }
    for (i = 7; i >= 0; i--) {
        p->unk3C8[i] = -1;
    }
    if (version > 0x16) {
        count = EdFileReadInt();
        for (i = 0; i < count; i++) {
            EdFileRead(buf, 0x10);
            p->sounds[i].id = GetSfxIdN(buf, 0x10);
            p->sounds[i].unk4 = EdFileReadInt();
            p->sounds[i].unk8 = EdFileReadInt();
        }
        for (i = count; i < 4; i++) {
            p->sounds[i].id = -1;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (version > 10) {
                p->sounds[i].id = EdFileReadInt();
                p->sounds[i].unk4 = EdFileReadInt();
                p->sounds[i].unk8 = EdFileReadInt();
            } else {
                p->sounds[i].id = -1;
                p->sounds[i].unk4 = 0;
                p->sounds[i].unk8 = 0;
            }
        }
    }
    if (version > 0xF) {
        p->unk408 = EdFileReadInt();
        p->unk40C = EdFileReadFloat();
    } else {
        p->unk408 = 0;
        p->unk40C = 0.0f;
    }
    if (version > 0x18) {
        p->unk40A = EdFileReadInt();
        p->unk414 = EdFileReadFloat();
    } else {
        p->unk40A = 5;
        p->unk414 = 0.5f;
    }
    if (version > 0x19) {
        p->unk410 = EdFileReadFloat();
    } else {
        p->unk410 = 0.0f;
    }
}

/* Retail .rodata before fn_8006B328's pool: stripped debug-menu data, then GetSfxIdN's __FILE__ and message (rodata_layout.py placeholders). */
static const u32 unk_80197FCC[8] = { 0, 0x43300000, 0x80000000, 0x42700000, 0, 0x3F666666, 0x3F800000, 0x3F800000 };

static const char unk_80197FEC[] = "Loaded OK";

static const char unk_80197FF8[] = "Clipboard Menu";

static const char unk_80198008[] = "General List";

static const char unk_80198018[] = "Level List";

static const char unk_80198024[] = "Char List";

static const char unk_80198030[] = "Paste %s into %s";

static const char unk_80198044[] = "Empty Clipboard";

static const char unk_80198054[] = "Cut %s from %s";

static const char unk_80198064[] = "Info Box Style";

static const u32 unk_80198074[2] __attribute__((section(".rodata"))) = { 0x4E6F726D, 0x616C0000 };

static const char unk_8019807C[] = "Data Menu";

static const char unk_80198088[] = "Type Name...";

static const char unk_80198098[] = "Delete Effect";

static const char unk_801980A8[] = "Copy Effect";

static const char unk_801980B4[] = "Save General list";

static const char unk_801980C8[] = "Save Level list";

static const char unk_801980D8[] = "Save Char list";

static const char unk_801980E8[] = "Load all from file";

static const char unk_801980FC[] = "Clipboard...";

static const char unk_8019810C[] = "List Orphans...";

static const char unk_8019811C[] = "Delete Orphans";

static const char unk_8019812C[] = "Quick Delete Types...";

static const char unk_80198144[] = "Info Box Style...";

static const u32 unk_80198158[4] = { 0x80303030, 0x80FF0000, 0x80808080, 0x80404040 };

static const char unk_80198168[] = "Emitter Settings";

static const char unk_8019817C[] = "Emitter Vel...";

static const char unk_8019818C[] = "Gravity...";

static const char unk_80198198[] = "Random Start...";

static const char unk_801981A8[] = "Base Emit Vector...";

static const char unk_801981BC[] = "Start Velocity...";

static const char unk_801981D0[] = "Emit Point Velocity...";

static const char unk_801981E8[] = "Emitter Variation...";

static const char unk_80198200[] = "Particles per Sec...";

static const char unk_80198218[] = "Particle Life...";

static const char unk_8019822C[] = "Emitter Timing...";

static const char unk_80198240[] = "Repeat / Radii...";

static const char unk_80198254[] = "Particle Ghosts...";

static const char unk_80198268[] = "Star Settings...";

static const char unk_8019827C[] = "GenSort Type";

static const u32 unk_8019828C[2] __attribute__((section(".rodata"))) = { 0x52616469, 0x616C0000 };

static const char unk_80198294[] = "Radial Rotor";

static const char unk_801982A4[] = "Spheroid";

static const u32 unk_801982B0[2] __attribute__((section(".rodata"))) = { 0x426F756E, 0x63655900 };

static const char unk_801982B8[] = "BounceXZ";

static const char unk_801982C4[] = "Improved Radial";

static const char unk_801982D4[] = "Star Radial";

static const char unk_801982E0[] = "GenCode Type";

static const u32 unk_801982F0[7] = { 0x506F7300, 0x506F7352, 0x65760000, 0x53706C61, 0x73680000, 0x41736852, 0x6F636B00 };

static const char unk_8019830C[] = "PosRevTree";

static const u32 unk_80198318[4] = { 0x506F7341, 0x6C6C0000, 0x4F707469, 0x6F6E7300 };

static const char unk_80198328[] = "Effect List...";

static const char unk_80198338[] = "Particle Type...";

static const char unk_8019834C[] = "Data Menu...";

static const char unk_8019835C[] = "GenSort Type...";

static const char unk_8019836C[] = "Particle Colour...";

static const char unk_80198380[] = "Particle Texture...";

static const char unk_80198394[] = "Emitter Settings...";

static const char unk_801983A8[] = "Particle Size...";

static const char unk_801983BC[] = "Particle Rotation...";

static const char unk_801983D4[] = "Particle Jibber...";

static const char unk_801983E8[] = "Particle Bounces...";

static const char unk_801983FC[] = "Attached Sounds...";

static const char unk_80198410[] = "Particle Damage...";

static const char unk_80198424[] = "Instance Settings...";

static const char unk_8019843C[] = "Super Scale...";

static const char unk_8019844C[] = "Dpad Mode...";

static const char unk_8019845C[] = "Switch Menu...";

static const char unk_8019846C[] = "Render Settings...";

static const char unk_80198480[] = "Test Page Menu...";

static const char unk_80198494[] = "Reset Particles";

static const u32 unk_801984A4[2] __attribute__((section(".rodata"))) = { 0x536E6170, 0 };

static const char unk_801984AC[] = "Jump To Game Location";

static const u32 unk_801984C4[2] __attribute__((section(".rodata"))) = { 0x3F000000, 0x3F800000 };

static const char unk_801984CC[] = "Particle Positioner";

static const u32 unk_801984E0[8] = { 0x3F800000, 0x461C4000, 0x461C4000, 0x3DCCCCCD, 0x411E6666, 0x43800000, 0x49000000, 0 };

static const char unk_80198500[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_80198528[] = "VuMtxInitRot NOT fully implemented!";

void edppStartPage(s32 arg0)
{
    s32 i;

    for (i = 0; i < 512; i++) {
        if (lbl_803AC5B8[i].group == arg0) {
            s32 savedId = lbl_803AC5B8[i].id;
            if (savedId == 99999) {
                lbl_803AC5B8[i].id = -1;
                lbl_803AC5B8[i].unkC = fn_80064A04(lbl_803AC5B8[i].unk24, arg0);
                AddDebrisEffect(&lbl_803AC5B8[i].id, lbl_803AC5B8[i].unkC, lbl_803AC5B8[i].pos.x, lbl_803AC5B8[i].pos.y, lbl_803AC5B8[i].pos.z);
                if (lbl_803AC5B8[i].id != -1) {
                    lbl_80408404[lbl_803AC5B8[i].id].pad104[0x175] = 0;
                    DebrisOrientation(lbl_803AC5B8[i].id, lbl_803AC5B8[i].unk14, lbl_803AC5B8[i].unk16);
                    DebrisEmitterOrientation(lbl_803AC5B8[i].id, lbl_803AC5B8[i].unk18, lbl_803AC5B8[i].unk1A, lbl_803AC5B8[i].unk1C);
                    DebrisStartOffset(lbl_803AC5B8[i].id, lbl_803AC5B8[i].unk20);
                    DebrisSetTrigger(lbl_803AC5B8[i].id, lbl_803AC5B8[i].unk34, lbl_803AC5B8[i].unk38, lbl_803AC5B8[i].unk3C);
                    DebrisReflectionOrientation(lbl_803AC5B8[i].id, lbl_803AC5B8[i].unk40, lbl_803AC5B8[i].unk42, lbl_803AC5B8[i].unk44, lbl_803AC5B8[i].unk48);
                    DebrisSetGroupID(lbl_803AC5B8[i].id, lbl_803AC5B8[i].unk4C);
                    DebrisSetRoomID(lbl_803AC5B8[i].id, lbl_803B6DB8[lbl_803AC5B8[i].group]);
                } else {
                    lbl_803AC5B8[i].id = savedId;
                }
            }
        }
    }
    lbl_803B6DD8[arg0] = 1;
}
void edppStopPage(s32 arg0)
{
    s32 i;
    s32 j;
    s32 none = -1;

    lbl_803B6DD8[arg0] = 0;
    for (i = 0; i < 512; i++) {
        if (lbl_803AC5B8[i].id != -1 && lbl_803AC5B8[i].id != 99999) {
            if (lbl_803AC5B8[i].group == arg0) {
                if (lbl_803AC5B8[i].id != -1 && lbl_803AC5B8[i].id != 99999) {
                    DebFreeInstantly(&lbl_803AC5B8[i].id);
                    lbl_803AC5B8[i].id = 99999;
                }
            } else if (lbl_803AC5B8[i].unkC > 0) {
                struct AudioEmitter *em = (struct AudioEmitter *)lbl_804083FC[lbl_803AC5B8[i].unkC];
                if (em != NULL && em->group == arg0) {
                    if (lbl_803AC5B8[i].id != -1) {
                        if (lbl_803AC5B8[i].id != 99999) {
                            DebFreeInstantly(&lbl_803AC5B8[i].id);
                        }
                        lbl_803AC5B8[i].id = none;
                        lbl_804085E4--;
                    }
                }
            }
        }
    }
    for (i = 1; i < lbl_804083F4; i++) {
        struct AudioEmitter *em = (struct AudioEmitter *)lbl_804083FC[i];
        if (em != NULL && em->group == arg0) {
            for (j = 0; j < lbl_804083F0; j++) {
                if (lbl_80408404[j].unk102 == i) {
                    s32 tmp = j;
                    DebFreeInstantly(&tmp);
                }
            }
            DebFreeOrphansInstantly(lbl_804083FC[i]);
        }
    }
}
void fn_8006B03C(s32 arg0)
{
    s32 i;
    s32 j;
    s32 sentinel = 99999;
    s32 none = -1;

    lbl_803B6DD8[arg0] = 0;
    lbl_8038E820[arg0] = 0;
    for (i = 0; i < 512; i++) {
        if (lbl_803AC5B8[i].group == arg0) {
            if (lbl_803AC5B8[i].id != -1) {
                if (lbl_803AC5B8[i].id != sentinel) {
                    DebFreeInstantly(&lbl_803AC5B8[i].id);
                }
                lbl_803AC5B8[i].id = none;
                lbl_804085E4--;
            }
        }
    }
    for (i = 1; i < lbl_804083F4; i++) {
        struct AudioEmitter *em = (struct AudioEmitter *)lbl_804083FC[i];
        if (em != NULL && em->group == arg0) {
            for (j = 0; j < lbl_804083F0; j++) {
                if (lbl_80408404[j].unk102 == i) {
                    s32 tmp = j;
                    DebFreeInstantly(&tmp);
                }
            }
            DebFreeOrphansInstantly(lbl_804083FC[i]);
            if (((struct AudioEmitter *)lbl_804083FC[i])->unk2A8 != 0) {
                lbl_8040AEAC--;
                lbl_804083EC[lbl_8040AEAC] = ((struct AudioEmitter *)lbl_804083FC[i])->unk2A8;
                ((struct AudioEmitter *)lbl_804083FC[i])->unk2A8 = 0;
            }
            lbl_804083FC[i] = NULL;
            lbl_804085D8--;
        }
    }
}
void fn_8006B1E0(void)
{
    s32 i;

    for (i = 511; i >= 0; i--)
        lbl_803AC5B8[i].id = -1;

    for (i = 0; i < 8; i++) {
        lbl_8038E820[i] = 0;
        lbl_803B6DD8[i] = 0;
    }
    lbl_804085E4 = 0;
}
/* Sound id for a name: upper-cased CRC32 (table lbl_803C3B24) whose low byte picks a bucket
 * of lbl_8040AEEC; entries of lbl_803B6E04 chain through `next`. -1 when absent. */
s32 PauseMenu_HandleEntry1(const char *name) {
    u32 hash = 0;
    s32 i = 0;
    s16 id;
    s8 c;
    u8 bucket;

    while (name[i] != 0) {
        u32 top = hash >> 24;
        c = name[i++];
        if ((u32)(c - 'a') <= 'z' - 'a') {
            c -= 0x20;
        }
        top ^= c;
        hash = (hash << 8) ^ lbl_803C3B24[top];
    }
    bucket = hash;
    if (lbl_8040AEEC == NULL) {
        return -1;
    }
    id = lbl_8040AEEC[bucket];
    /* The do-while(0) scopes are what give retail its register allocation (r28 name,
     * r29 table base). */
next:
    do {
        if (id == -1) {
            return -1;
        }
    } while (0);
    do {
        if (fn_800076E4(name, lbl_803B6E04[id].name, 0x20) != 0) {
            id = lbl_803B6E04[id].next;
            goto next;
        }
    } while (0);
    return id;
}
static const char lbl_8019854C[] = "../gameapi.legogc/gamelib/ngc_obj/../audio.c";
static const char lbl_8019857C[] = "Sfx \"%s\" not found!";

void fn_8006B328(s32 id, void *pos_arg, f32 a, f32 b)
{
    struct nuvec_s *pos = (struct nuvec_s *)pos_arg;
    f32 savedMaxDist = 0.0f;
    f32 savedMinDist = 0.0f;
    s8 unkC;
    s16 linked;
    s32 bankBit;
    s32 flag16;
    s32 pitch;
    s32 unk30 = 0;
    f32 unk18;
    f32 unk2C;
    f32 unk34;
    f32 unk38;
    s32 vol;
    s32 volL;
    s32 volR;

    if (id != -1) {
        struct AudioNameEntry *entry = &lbl_803B6E04[id];
        if (!entry->flag18) {
            if (!entry->flag19) {
            unkC = (s8)entry->unkC;
            if (entry->linked != -1) {
                s16 start = lbl_803C3604[entry->linked].start;
                s16 count = lbl_803C3604[entry->linked].count;
                s32 idx;
                if (entry->flag16_a) {
                    idx = (s16)lbl_803C3604[entry->linked].cur++;
                    if ((s16)lbl_803C3604[entry->linked].cur >= count) {
                        lbl_803C3604[entry->linked].cur = 0;
                    }
                } else {
                    u32 r = NuRandIntPtr(&lbl_80408708);
                    lbl_80408708 = r;
                    idx = (r >> 16) % count;
                }
                id = lbl_803C3924[start + idx];
            }

            unk18 = lbl_803B6E04[id].unk18;
            unk2C = lbl_803B6E04[id].unk2C;
            unk30 = lbl_803B6E04[id].unk30;
            unk34 = lbl_803B6E04[id].unk34;
            unk38 = lbl_803B6E04[id].unk38;
            bankBit = lbl_803B6E04[id].bankBit;
            flag16 = lbl_803B6E04[id].flag16;
            pitch = (s32)(((f32)lbl_803B6E04[id].freq * 3763.0f) / 44100.0f);

            if (lbl_803B6E04[id].unk24 != 0.0f || lbl_803B6E04[id].unk28 != 0.0f) {
                savedMaxDist = lbl_80408288;
                savedMinDist = lbl_80408284;
                lbl_80408284 = lbl_803B6E04[id].unk24 * savedMinDist * 0.5f;
                lbl_80408288 = (lbl_803B6E04[id].unk28 * savedMaxDist) / 15.0f;
            }

            if (pos == NULL ||
                !(((pos->x - lbl_80313268.pos.x) * (pos->x - lbl_80313268.pos.x) +
                   (pos->y - lbl_80313268.pos.y) * (pos->y - lbl_80313268.pos.y) +
                   (pos->z - lbl_80313268.pos.z) * (pos->z - lbl_80313268.pos.z)) >
                  lbl_80408288 * lbl_80408288)) {
                if (b != 1.0f) {
                    pitch = (s32)(((f32)lbl_803B6E04[id].freq * b * 3763.0f) / 44100.0f);
                }
                if (a != 1.0f) {
                    if (a > 1.0f) {
                        a = 1.0f;
                    }
                    vol = (s32)((f32)lbl_803B6E04[id].unk12 * a);
                } else {
                    vol = lbl_803B6E04[id].unk12;
                }
                vol = (s32)((f32)vol * lbl_8040870C);
                if (lbl_803B6E04[id].unk1C != 0.0f) {
                    f32 r = fn_8000C038() * lbl_803B6E04[id].unk1C;
                    if (NuRandInt() & 1) {
                        r = r + 1.0f;
                    } else {
                        r = 1.0f - r * 0.5f;
                    }
                    pitch = (s32)((f32)pitch * r);
                    if (lbl_803B6E04[id].flag16) {
                        pitch = -pitch;
                    }
                }
                if (lbl_803B6E04[id].unk20 != 0.0f) {
                    vol = (s32)((f32)vol * (fn_8000C038() * lbl_803B6E04[id].unk20 + 1.0f));
                }
                if ((u32)bankBit <= 0x31FU) {
                    if (pos != NULL) {
                        if (flag16 != 0) {
                            fn_80044D90(pos, bankBit, vol, vol, pitch, unk2C, unk30, unk34, unk38);
                        } else if (unkC != 0) {
                            fn_80044E88(pos, bankBit, vol, vol, pitch, unk2C, unk30, unk34, unkC, unk38);
                        } else {
                            fn_80044E0C(pos, bankBit, vol, vol, pitch, unk2C, unk30, unk34, unk38);
                        }
                    } else {
                        if (unk18 < 0.0f) {
                            volL = vol;
                        } else {
                            volL = (s32)((1.0f - unk18) * (f32)vol);
                        }
                        if (unk18 > 0.0f) {
                            volR = vol;
                        } else {
                            volR = (s32)((unk18 + 1.0f) * (f32)vol);
                        }
                        if (flag16 == 0) {
                            if (unkC != 0) {
                                fn_80044B50(bankBit, volL, volR, pitch, unk2C, unk30, unk34, unkC, unk38);
                            } else {
                                fn_80044B24(bankBit, volL, volR, pitch, unk2C, unk30, unk34, unk38);
                            }
                        } else {
                            lbl_802B15D8 = lbl_80313298;
                            NuVecAdd(&lbl_802B15D8, &lbl_802B15D8, (struct nuvec_s *)((u8 *)&lbl_80313298 - 0x10));
                            fn_80044D90(&lbl_802B15D8, bankBit, volL, volR, pitch, unk2C, unk30, unk34, unk38);
                        }
                    }
                }
            }

            if (lbl_803B6E04[id].unk24 != 0.0f || lbl_803B6E04[id].unk28 != 0.0f) {
                lbl_80408284 = savedMinDist;
                lbl_80408288 = savedMaxDist;
            }
            }
        }
    }
}
void fn_8006BA54(s32 arg0)
{
    lbl_803B6E04[arg0].bankBit = -1;
    lbl_803B6E04[arg0].freq = 22050;
    lbl_803B6E04[arg0].name = lbl_802BEAA8[lbl_804086D0];
    lbl_803B6E04[arg0].unkC = 0;
    lbl_803B6E04[arg0].unk18 = 0.0f;
    lbl_803B6E04[arg0].unk12 = 0x3FFF;
    lbl_803B6E04[arg0].unk1C = 0.0f;
    lbl_803B6E04[arg0].unk20 = 0.0f;
    lbl_803B6E04[arg0].linked = -1;
    lbl_803B6E04[arg0].flag16 = 0;
    lbl_803B6E04[arg0].flag16_a = 0;
    lbl_803B6E04[arg0].flag17 = 0;
    lbl_803B6E04[arg0].flag18 = 0;
    lbl_803B6E04[arg0].flag20 = 0;
    lbl_803B6E04[arg0].unk24 = 0.0f;
    lbl_803B6E04[arg0].unk28 = 0.0f;
    lbl_803B6E04[arg0].unk2C = 0.0f;
    lbl_803B6E04[arg0].unk30 = 0;
    lbl_803B6E04[arg0].unk34 = 0.0f;
    lbl_803B6E04[arg0].unk38 = 0.0f;
    lbl_803B6E04[arg0].unk16 = 0;
    lbl_803B6E04[arg0].flag21 = 0;
    lbl_803C3F24[arg0] = lbl_803B6E04[arg0];
}
#define SOUND_FILE_ENDING ".wav"

extern int NumSfxInst asm("lbl_804086D0");
extern SOUNDINFO g_soundInfo[] asm("lbl_803B6E04");
extern SOUNDINFO g_revertSoundInfo[SFX_COUNT] asm("lbl_803C3F24");
extern void (NuMemCpy)(void *out, void *in, int size) asm("fn_8000759C");
extern int NuFParGetInt_(NUFPAR *fp) asm("NuFParGetInt");
extern int NuStrICmp(char *a, char *b);
extern float NuFParGetFloat_(NUFPAR *fp) asm("NuFParGetFloat");
extern int NumSfx asm("lbl_804086C8");
extern int sfx_refcount[] asm("lbl_802BDE24");
extern nusound_filename_info_s SfxInfo[] asm("lbl_803D0724");
extern int NumSfxNames asm("lbl_804086CC");
extern char sfx_filename[][64] asm("lbl_802B15E4");
extern int NuStrNCpy(char *out, char *in, int size);
extern int SFX_MUSIC_COUNT asm("lbl_804086E0");
extern void NuStrCat_(char *dst, char *src) asm("NuStrCat");
extern int NuFParGetWord_(NUFPAR *fp) asm("NuFParGetWord");
extern short *g_soundMap asm("lbl_8040AEEC");
extern char sfx_name[][SFX_NAME_SIZE] asm("lbl_802BEAA8");
extern void InitSoundInfo(int sfx) asm("fn_8006BA54");
extern unsigned int g_crc_table[256] asm("lbl_803C3B24");
extern void *memcpy();

static inline unsigned int CRC_ProcessString(char *name) {
    unsigned int hash = 0;
    unsigned int top;
    char letter;
    int i;

    for (i = 0; name[i];) {
        letter = name[i++];
        top = hash >> 24;
        if (letter >= 'a' && letter <= 'z') {
            letter -= 'a' - 'A';
        }
        top ^= letter;
        hash = (hash << 8) ^ g_crc_table[top];
    }
    return hash;
}

void fnAudioSample(NUFPAR *fp) {
    unsigned int hash;
    int i;
    float amount;
    int first;
    int big;

    InitSoundInfo(NumSfxInst);
    while (NuFParGetWord_(fp)) {
        if (NuStrICmp(fp->wbuff.bytes, "disable") == 0) {
            g_soundInfo[NumSfxInst].disabled = 1;
        } else if (NuStrICmp(fp->wbuff.bytes, "comment") == 0) {
            g_soundInfo[NumSfxInst].comment = 1;
        } else if (NuStrICmp(fp->wbuff.bytes, "name") == 0) {
            NuFParGetWord_(fp);
            NuStrNCpy(sfx_name[NumSfxInst], fp->wbuff.bytes, SFX_NAME_SIZE);
            g_soundInfo[NumSfxInst].name = sfx_name[NumSfxInst];

            hash = CRC_ProcessString(g_soundInfo[NumSfxInst].name) & 0xFF;
            if (g_soundMap[hash] != -1) {
                g_soundInfo[NumSfxInst].next = g_soundMap[hash];
                g_soundMap[hash] = NumSfxInst;
            } else {
                g_soundMap[hash] = NumSfxInst;
                g_soundInfo[NumSfxInst].next = -1;
            }
        } else if (NuStrICmp(fp->wbuff.bytes, "fname") == 0) {
            NuFParGetWord_(fp);
            NuStrCat_(fp->wbuff.bytes, SOUND_FILE_ENDING);

            if (g_soundInfo[NumSfxInst].disabled || g_soundInfo[NumSfxInst].comment) {
                g_soundInfo[NumSfxInst].id = -1;
                for (i = 0; i < NumSfx; i++) {
                    if (NuStrICmp(SfxInfo[i].file, fp->wbuff.bytes) == 0) {
                        g_soundInfo[NumSfxInst].file = SfxInfo[i].file;
                        sfx_refcount[i]++;
                        break;
                    }
                }
                if (i == NumSfx) {
                    NuStrNCpy(sfx_filename[NumSfxNames++], fp->wbuff.bytes, SFX_FILENAME_LETTERS);
                    g_soundInfo[NumSfxInst].file = sfx_filename[NumSfxNames - 1];
                }
            } else {

                for (i = 0; i < NumSfx; i++) {
                    if (NuStrICmp(SfxInfo[i].file, fp->wbuff.bytes) == 0) {
                        g_soundInfo[NumSfxInst].id = i;
                        g_soundInfo[NumSfxInst].file = SfxInfo[i].file;
                        sfx_refcount[i]++;
                        break;
                    }
                }
                if (i == NumSfx) {
                    SfxInfo[NumSfx].file = sfx_filename[NumSfxNames];
                    SfxInfo[NumSfx].pitch = 1882;
                    first = SFX_MUSIC_COUNT - 0x1000;
                    SfxInfo[NumSfx].id = i - first;
                    SfxInfo[NumSfx].mode = 0;
                    NuStrNCpy(sfx_filename[NumSfxNames++], fp->wbuff.bytes, SFX_FILENAME_LETTERS);
                    g_soundInfo[NumSfxInst].file = SfxInfo[NumSfx].file;
                    sfx_refcount[NumSfx] = 1;
                    g_soundInfo[NumSfxInst].id = NumSfx++;
                }
            }
        } else if (NuStrICmp(fp->wbuff.bytes, "pitch") == 0) {
            g_soundInfo[NumSfxInst].frequency = NuFParGetInt_(fp);
        } else if (NuStrICmp(fp->wbuff.bytes, "pan") == 0) {
            float value = NuFParGetFloat_(fp);

            if (value < -1.0f) {
                value = -1.0f;
            }
            if (value > 1.0f) {
                value = 1.0f;
            }
            g_soundInfo[NumSfxInst].pan = value;
        } else if (NuStrICmp(fp->wbuff.bytes, "pri") == 0) {
            int value = NuFParGetInt_(fp);

            if (value < -128) {
                value = -128;
            }
            if (value > 127) {
                value = 127;
            }
            g_soundInfo[NumSfxInst].priority = value;
        } else if (NuStrICmp(fp->wbuff.bytes, "loop") == 0) {
            g_soundInfo[NumSfxInst].loop = 1;
        } else if (NuStrICmp(fp->wbuff.bytes, "pitch_rnd") == 0) {
            float value = NuFParGetFloat_(fp);

            if (value < 0.0f) {
                value = 0.0f;
            }
            if (value > 1.0f) {
                value = 1.0f;
            }
            g_soundInfo[NumSfxInst].pitch_rnd = value;
        } else if (NuStrICmp(fp->wbuff.bytes, "volume") == 0) {
            int value = NuFParGetInt_(fp);

            if (value < 0) {
                value = 0;
            }
            if (value > SOUND_MAX_VOLUME) {
                value = SOUND_MAX_VOLUME;
            }
            g_soundInfo[NumSfxInst].volume = value;
        } else if (NuStrICmp(fp->wbuff.bytes, "volume_rnd") == 0) {
            float value = NuFParGetFloat_(fp);

            if (value < -1.0f) {
                value = -1.0f;
            }
            if (value > 0.0f) {
                value = 0.0f;
            }
            g_soundInfo[NumSfxInst].volume_rnd = value;
        } else if (NuStrICmp(fp->wbuff.bytes, "near") == 0) {
            float value = NuFParGetFloat_(fp);

            if (value < 0.0f) {
                value = 0.0f;
            }
            if (value > 250.0f) {
                value = 250.0f;
            }
            g_soundInfo[NumSfxInst].near_dist = value;
        } else if (NuStrICmp(fp->wbuff.bytes, "far") == 0) {
            float value = NuFParGetFloat_(fp);

            if (value < 0.0f) {
                value = 0.0f;
            }
            if (value > 250.0f) {
                value = 250.0f;
            }
            g_soundInfo[NumSfxInst].far_dist = value;
        } else if (NuStrICmp(fp->wbuff.bytes, "global") == 0) {
            g_soundInfo[NumSfxInst].global = 1;
        } else if (NuStrICmp(fp->wbuff.bytes, "rumble") == 0) {
            amount = NuFParGetFloat_(fp);
            big = NuFParGetInt_(fp);
            if (amount < 0.0f) {
                amount = 0.0f;
            }
            if (amount > 5.0f) {
                amount = 5.0f;
            }
            g_soundInfo[NumSfxInst].rumble_small = amount;
            if (big < 0) {
                big = 0;
            }
            if (big > 255) {
                big = 255;
            }
            g_soundInfo[NumSfxInst].rumble_big = big;
            amount = NuFParGetFloat_(fp);
            if (amount < 0.0f) {
                amount = 0.0f;
            }
            if (amount > 5.0f) {
                amount = 5.0f;
            }
            g_soundInfo[NumSfxInst].rumble_time = amount;
            amount = NuFParGetFloat_(fp);
            if (amount < 0.0f) {
                amount = 0.0f;
            }
            if (amount > 5.0f) {
                amount = 5.0f;
            }
            g_soundInfo[NumSfxInst].rumble_fade = amount;
        } else if (NuStrICmp(fp->wbuff.bytes, "fcat") == 0) {
            int value = NuFParGetInt_(fp);

            if (value < 0) {
                value = 0;
            }
            if (value > 0xFFFF) {
                value = 0xFFFF;
            }
            g_soundInfo[NumSfxInst].category = value;
        }
    }
    g_soundInfo[NumSfxInst].unused4_20 = 0;

    g_soundInfo[NumSfxInst].loaded = 1;
    (NuMemCpy)(&g_revertSoundInfo[NumSfxInst], &g_soundInfo[NumSfxInst], sizeof(SOUNDINFO));
    NumSfxInst++;
}

/* Retail .rodata 0x80198650..0x80198668 (stripped/unmatched pool). */
static const u32 unk_80198650[6] = { 0x47726F75, 0x70000000, 0x53616D70, 0x6C650000, 0x41756469, 0x6F000000 };

extern int GetSfxId(char *name) asm("PauseMenu_HandleEntry1");
extern SOUNDGROUP g_groups[] asm("lbl_803C3604");
extern int g_lenGroupBuffer asm("lbl_804086D4");
extern short g_groupBuffer[] asm("lbl_803C3924");
extern int g_numGroups asm("lbl_804086D8");

static inline void GroupBuffer_AddToGroup(int group, int sfx) {
    g_groupBuffer[g_lenGroupBuffer++] = sfx;
    g_groups[group].count++;
    g_groups[group].next = 0;

}

static inline int GroupBuffer_MakeGroup(int sfx) {
    g_groups[g_numGroups].first = g_lenGroupBuffer;
    g_groups[g_numGroups].count = 1;
    g_groups[g_numGroups].next = 0;
    g_soundInfo[sfx].group = g_numGroups;
    g_groupBuffer[g_lenGroupBuffer++] = sfx;
    return g_numGroups++;
}

void fnAudioGroup(NUFPAR *fp) {
    int first;
    int group;
    int sfx;
    int other;

    first = 1;
    group = -1;
    while (NuFParGetWord_(fp)) {
        sfx = GetSfxId(fp->wbuff.bytes);
        if (first) {
            if (sfx == -1) {
                return;
            }
            group = GroupBuffer_MakeGroup(sfx);
            first = 0;
        } else {
            other = GetSfxId(fp->wbuff.bytes);
            if (other != -1) {
                GroupBuffer_AddToGroup(group, other);
            }
        }
    }
}

void LoadSfx(char *name)
{
    s32 *mask;
    s32 index;
    struct nufpar_s *parser = NuFParCreate(name);

    if (parser != NULL) {
        NuFParPushCom(parser, lbl_801BB42C);
        while (fn_80006398(parser)) {
            NuFParGetWord(parser);
            if (parser->word.b[0] != 0)
                NuWaterRender(parser);
        }
        NuFParDestroy((struct numem_req_s *)parser);
    }
    index = lbl_804086C8;
    lbl_803D0724[index].fields[2] = 0;
    lbl_803D0724[index].fields[1] = 0;
    lbl_803D0724[index].fields[0] = 0;
    lbl_803D0724[index].fields[3] = -1;
    NuRndrWaterRip(lbl_803D0724);
    mask = lbl_803D45B8;
    ((void *(*)())memset)(mask, 0, 0x64);
    if (!lbl_804086E8)
        NuSoundSetRequestTable((s32)mask, 0x32);
    fn_80044D4C();
}

void InitSfx(u32 *arg0, u32 *arg1, char *arg2)
{
    char buf[1024];
    u32 end;
    u32 saved;
    u32 i;
    s32 j;
    s32 count;
    u32 base;
    u32 savedEnd = *arg1;

    base = (*arg0 + 3) & ~3u;
    *arg0 = base;
    lbl_8040AEEC = (s16 *)base;
    *arg0 = base + 0x200;

    for (i = 0; i < 256; i++) {
        u32 crc = i << 24;
        for (j = 0; j < 8; j++) {
            u32 bit = crc >> 31;
            crc <<= 1;
            if (bit) {
                crc ^= 0x04C11DB7;
            }
        }
        lbl_803C3B24[i] = crc;
    }

    for (j = 255; j >= 0; j--) {
        lbl_8040AEEC[j] = -1;
    }

    lbl_804086C8 = 0;
    lbl_804086D0 = 0;
    for (count = 0; count < lbl_804086E0; count++) {
        lbl_803D0724[count] = ((struct AudioRequestEntry *)lbl_804086DC)[count];
        lbl_803D0724[count].fields[3] = count;
        NuStrCpy(lbl_802B15E4[count], (const char *)lbl_803D0724[count].fields[0]);
        NuStrCat(lbl_802B15E4[count], ".wav");
        lbl_803D0724[count].fields[0] = (s32)lbl_802B15E4[count];
        lbl_804086C8++;
        lbl_804086CC++;
    }

    lbl_803D0724[count].fields[1] = 0;
    lbl_803D0724[count].fields[0] = 0;
    lbl_803D0724[count].fields[2] = 0;
    lbl_803D0724[count].fields[3] = -1;

    NuStrCatW(buf, arg2, "fpk", 0x400);
    if (NuFileSize(buf) != 0) {
        fn_80037E1C();
    }
    end = savedEnd;
    saved = *arg0;
    lbl_80408710 = fn_8009D320(buf, arg0, &end);
    while (fn_8009D414() != 0) {
        fn_80037FEC();
    }
    *arg0 = saved;
    LoadSfx(arg2);
    {
        u16 *mask = (u16 *)lbl_803D461C;
        ((void *(*)())memset)(mask, 0, 0x64);
    }
    for (j = 0; j < lbl_804086D0; j++) {
        if (lbl_803B6E04[j].flag17) {
            s32 bank = lbl_803B6E04[j].bankBit;
            ((u16 *)lbl_803D461C)[bank >> 4] |= 1 << (bank & 15);
        }
    }
    fn_8000759C(lbl_803D45B8, (s32)lbl_803D461C, 0x64);
}
void fn_8006C9E0(s32 arg0)
{
    if (!lbl_804086E8 && !lbl_804086EC) {
        if (arg0 >= 0 && arg0 <= lbl_804086E0 - 1 && ((struct AudioStreamState *)lbl_801BB44C)->state == 4 &&
            (((struct AudioStreamState *)lbl_801BB44C)->unk2 != arg0 || ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag != 0)) {
            ((struct AudioStreamState *)lbl_801BB44C)->prevTrack = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->unk2 = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->pending[((struct AudioStreamState *)lbl_801BB44C)->chan] = 0;
            if (((struct AudioStreamState *)lbl_801BB44C)->timer > 63) {
                s32 chan = 1 - ((struct AudioStreamState *)lbl_801BB44C)->chan;
                s32 one = 1;
                f32 fade = ((struct AudioStreamState *)lbl_801BB44C)->fadeIn;
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 0;
                fn_80044B7C(chan);
                fn_80044668(2, chan, 3, arg0, 6, 0, 10, 12, fade, one);
                fn_80044D4C();
                ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
                ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                ((struct AudioStreamState *)lbl_801BB44C)->fadeIn = 0.0f;
            } else {
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 1;
            }
        }
        if (arg0 >= 0 && arg0 <= lbl_804086E0 - 1 && (u32)((u16)((struct AudioStreamState *)lbl_801BB44C)->state - 11) <= 2 &&
            (((struct AudioStreamState *)lbl_801BB44C)->curTrack != arg0 || ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag != 0)) {
            ((struct AudioStreamState *)lbl_801BB44C)->state = 11;
            ((struct AudioStreamState *)lbl_801BB44C)->curTrack = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->prevTrack = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->unk2 = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->pending[((struct AudioStreamState *)lbl_801BB44C)->chan] = 0;
            if (((struct AudioStreamState *)lbl_801BB44C)->timer > 63) {
                s32 chan;
                f32 fade;
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 0;
                chan = ((struct AudioStreamState *)lbl_801BB44C)->chan;
                fade = ((struct AudioStreamState *)lbl_801BB44C)->fadeIn;
                if (!lbl_804086E8 && !lbl_804086EC) {
                    fn_80044B7C(chan);
                    fn_80044668(2, chan, 3, arg0, 6, 0, 10, 12, fade, 1);
                    fn_80044D4C();
                    ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
                    ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                }
                ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                ((struct AudioStreamState *)lbl_801BB44C)->fadeIn = 0.0f;
            } else {
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 1;
            }
        }
    }
}
void fn_8006CC1C(s16 arg0, f32 fade)
{
    if (fade < 0.0f) {
        fade = lbl_801BB460[0];
    }
    if (arg0 >= 0 && arg0 <= lbl_804086E0 - 1 && (u32)((u16)((struct AudioStreamState *)lbl_801BB44C)->state - 11) <= 2) {
        if (((struct AudioStreamState *)lbl_801BB44C)->curTrack != arg0 || ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag != 0) {
            ((struct AudioStreamState *)lbl_801BB44C)->state = 11;
            ((struct AudioStreamState *)lbl_801BB44C)->unk2 = -1;
            ((struct AudioStreamState *)lbl_801BB44C)->curTrack = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->prevTrack = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->pending[((struct AudioStreamState *)lbl_801BB44C)->chan] = 0;
            if (((struct AudioStreamState *)lbl_801BB44C)->timer > 63) {
                s32 chan;
                s32 vol;
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 0;
                chan = ((struct AudioStreamState *)lbl_801BB44C)->chan;
                vol = (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_804086FC);
                if (!lbl_804086E8 && !lbl_804086EC) {
                    fn_80044B7C(chan);
                    fn_80044668(2, chan, 3, arg0, 6, vol, 10, 12, fade, 1);
                    fn_80044D4C();
                    ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
                    ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                }
                ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                ((struct AudioStreamState *)lbl_801BB44C)->fadeIn = 0.0f;
            } else {
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 1;
            }
        }
    } else if (arg0 >= 0 && arg0 <= lbl_804086E0 - 1) {
        s32 chan;
        s32 vol;
        ((struct AudioStreamState *)lbl_801BB44C)->state = 4;
        ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 0;
        ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
        ((struct AudioStreamState *)lbl_801BB44C)->curTrack = arg0;
        ((struct AudioStreamState *)lbl_801BB44C)->prevTrack = arg0;
        ((struct AudioStreamState *)lbl_801BB44C)->unk2 = arg0;
        ((struct AudioStreamState *)lbl_801BB44C)->pending[((struct AudioStreamState *)lbl_801BB44C)->chan] = 0;
        chan = ((struct AudioStreamState *)lbl_801BB44C)->chan;
        vol = (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_804086FC);
        if (!lbl_804086E8 && !lbl_804086EC) {
            fn_80044B7C(chan);
            fn_80044668(2, chan, 3, arg0, 6, vol, 10, 12, fade, 1);
            fn_80044D4C();
            ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
            ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
        }
    }
}
s32 fn_8006CECC(void)
{
    s32 index = 1 - lbl_801BB44C[2];
    u8* pending = (u8*)lbl_801BB44C + 0x12;
    if (pending[index]) {
        pending[index]--;
        return 0;
    }
    if (lbl_804086E8 || lbl_804086EC)
        return 0;
    if (fn_80044C78(index) == 2) return 0;
    return 1;
}
void fn_8006CF50(s16 arg0, s16 arg1, s32 arg2)
{
    if (!lbl_804086E8 && !lbl_804086EC && arg0 >= 0 && arg0 <= lbl_804086E0 - 1) {
        ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
        ((struct AudioStreamState *)lbl_801BB44C)->prevTrack = arg0;
        ((struct AudioStreamState *)lbl_801BB44C)->pending[1 - ((struct AudioStreamState *)lbl_801BB44C)->chan] = 6;
        fn_80044BF4(((struct AudioStreamState *)lbl_801BB44C)->chan);
        fn_80044C30(((struct AudioStreamState *)lbl_801BB44C)->chan, (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_80408700));
        if (((struct AudioStreamState *)lbl_801BB44C)->unk2 == arg0 && ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag == 0) {
            fn_80044BB8(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan);
            fn_80044C30(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan, (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_80408700));
            fn_80044D4C();
        } else {
            s32 chan = 1 - ((struct AudioStreamState *)lbl_801BB44C)->chan;
            s32 vol = (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_80408700);
            if (!lbl_804086E8 && !lbl_804086EC) {
                fn_80044B7C(chan);
                fn_80044668(2, chan, 3, arg0, 6, vol, 0, 1);
                fn_80044D4C();
                ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
                ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
            }
        }
        ((struct AudioStreamState *)lbl_801BB44C)->unk2 = -1;
        ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 0;
        ((struct AudioStreamState *)lbl_801BB44C)->fade = 1.0f;
        if (arg1 == 13) {
            ((struct AudioStreamState *)lbl_801BB44C)->state = arg1;
        } else {
            if (((struct AudioStreamState *)lbl_801BB44C)->state == 0) {
                ((struct AudioStreamState *)lbl_801BB44C)->state = 12;
            } else {
                ((struct AudioStreamState *)lbl_801BB44C)->state = 11;
            }
        }
        lbl_801BB468[0] = arg2;
    }
}
void fn_8006D1BC(s32 arg0, s32 arg1)
{
    if (!lbl_804086E8 && !lbl_804086EC && arg0 >= 0 && arg0 <= lbl_804086E0 - 1) {
        ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
        ((struct AudioStreamState *)lbl_801BB44C)->prevTrack = ((struct AudioStreamState *)lbl_801BB44C)->curTrack;
        ((struct AudioStreamState *)lbl_801BB44C)->curTrack = arg0;
        if (((struct AudioStreamState *)lbl_801BB44C)->state == 0 || arg1 == 1 || lbl_80408298 == -1) {
            ((struct AudioStreamState *)lbl_801BB44C)->pending[((struct AudioStreamState *)lbl_801BB44C)->chan] = 0;
            if (((struct AudioStreamState *)lbl_801BB44C)->unk2 == arg0) {
                ((struct AudioStreamState *)lbl_801BB44C)->chan = 1 - ((struct AudioStreamState *)lbl_801BB44C)->chan;
            }
            fn_80044B7C(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan);
            if (((struct AudioStreamState *)lbl_801BB44C)->unk2 == arg0 && ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag == 0) {
                fn_80044BB8(((struct AudioStreamState *)lbl_801BB44C)->chan);
                fn_80044C30(((struct AudioStreamState *)lbl_801BB44C)->chan, (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_804086FC));
                fn_80044D4C();
            } else {
                s32 chan = ((struct AudioStreamState *)lbl_801BB44C)->chan;
                s32 vol = (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_804086FC);
                if (!lbl_804086E8 && !lbl_804086EC) {
                    fn_80044B7C(chan);
                    fn_80044668(2, chan, 3, arg0, 6, vol, 0, 1);
                    fn_80044D4C();
                    ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
                    ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                }
            }
            ((struct AudioStreamState *)lbl_801BB44C)->fade = 1.0f;
            ((struct AudioStreamState *)lbl_801BB44C)->state = 4;
        } else {
            ((struct AudioStreamState *)lbl_801BB44C)->chan = 1 - ((struct AudioStreamState *)lbl_801BB44C)->chan;
            ((struct AudioStreamState *)lbl_801BB44C)->pending[((struct AudioStreamState *)lbl_801BB44C)->chan] = 0;
            if (((struct AudioStreamState *)lbl_801BB44C)->unk2 == arg0 && ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag == 0) {
                ((struct AudioStreamState *)lbl_801BB44C)->state = (arg1 == 3) ? 9 : 7;
                fn_80044BB8(((struct AudioStreamState *)lbl_801BB44C)->chan);
                fn_80044C30(((struct AudioStreamState *)lbl_801BB44C)->chan, 0);
                fn_80044D4C();
            } else {
                s32 chan;
                if (arg1 == 3) {
                    ((struct AudioStreamState *)lbl_801BB44C)->state = 10;
                } else {
                    ((struct AudioStreamState *)lbl_801BB44C)->state = 8;
                }
                chan = ((struct AudioStreamState *)lbl_801BB44C)->chan;
                if (!lbl_804086E8 && !lbl_804086EC) {
                    fn_80044B7C(chan);
                    fn_80044668(2, chan, 3, arg0, 6, 0, 0, 1);
                    fn_80044D4C();
                    ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
                    ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                }
            }
            lbl_801BB464[0] = 0.0f;
        }
        ((struct AudioStreamState *)lbl_801BB44C)->unk2 = -1;
        ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 0;
    }
}
void fn_8006D4F0(s32 arg0)
{
    s32 prev;
    s32 old;

    if (!lbl_804086E8 && !lbl_804086EC) {
        lbl_801BB44C[2] = 1 - lbl_801BB44C[2];
        old = lbl_801BB44C[3];
        lbl_801BB44C[3] = lbl_801BB44C[5];
        lbl_801BB44C[5] = old;
        prev = lbl_801BB44C[3];
        fn_80044BB8(lbl_801BB44C[2]);
        if (arg0 == 1) {
            fn_80044C30(lbl_801BB44C[2], (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[prev].fields[2] * lbl_804086FC));
            fn_80044BF4(1 - lbl_801BB44C[2]);
            fn_80044C30(lbl_801BB44C[2], 0);
            lbl_801BB44C[0] = 4;
            *(f32 *)((u8 *)lbl_801BB44C + 0x18) = 1.0f;
        } else {
            if ((u32)((u16)lbl_801BB44C[0] - 5) <= 1) {
                *(f32 *)((u8 *)lbl_801BB44C + 0x18) = 1.0f - *(f32 *)((u8 *)lbl_801BB44C + 0x18);
            } else {
                *(f32 *)((u8 *)lbl_801BB44C + 0x18) = 0.0f;
            }
            fn_80044C30(lbl_801BB44C[2], (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[prev].fields[2] * *(f32 *)((u8 *)lbl_801BB44C + 0x18)));
            lbl_801BB44C[0] = (arg0 == 3) ? 6 : 5;
        }
        fn_80044D4C();
    }
}
void fn_8006D69C(f32 dt)
{
    if (dt != 0.0f) {
        switch (((struct AudioStreamState *)lbl_801BB44C)->state) {
        case 8:
        case 10:
            if (fn_80044C78(((struct AudioStreamState *)lbl_801BB44C)->chan) != 2) {
                ((struct AudioStreamState *)lbl_801BB44C)->state = 7;
            }
            break;

        case 5:
        case 6:
        case 7:
        case 9:
            if (((struct AudioStreamState *)lbl_801BB44C)->state == 9 ||
                ((struct AudioStreamState *)lbl_801BB44C)->state == 6) {
                ((struct AudioStreamState *)lbl_801BB44C)->fade += 2.0f * dt;
            } else {
                ((struct AudioStreamState *)lbl_801BB44C)->fade += dt * 0.2f;
            }
            if (((struct AudioStreamState *)lbl_801BB44C)->fade >= 1.0f) {
                ((struct AudioStreamState *)lbl_801BB44C)->fade = 1.0f;
                if ((u32)((u16)((struct AudioStreamState *)lbl_801BB44C)->state - 5) > 1) {
                    fn_80044B7C(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan);
                } else {
                    fn_80044BF4(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan);
                }
                ((struct AudioStreamState *)lbl_801BB44C)->state = 4;
                ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
            }
            {
                s32 vol0 = (s32)(((struct AudioStreamState *)lbl_801BB44C)->fade *
                                 (f32)((struct AudioTrackEntry *)lbl_804086DC)[((struct AudioStreamState *)lbl_801BB44C)->curTrack].fields[2] *
                                 lbl_804086FC);
                s32 vol1 = (s32)((1.0f - ((struct AudioStreamState *)lbl_801BB44C)->fade) *
                                 (f32)((struct AudioTrackEntry *)lbl_804086DC)[((struct AudioStreamState *)lbl_801BB44C)->prevTrack].fields[2] *
                                 lbl_804086FC);
                fn_80044C30(((struct AudioStreamState *)lbl_801BB44C)->chan, vol0);
                fn_80044C30(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan, vol1);
            }
            break;

        case 11:
        case 12:
        case 13:
            if (*(u32 *)(((struct AudioStreamState *)lbl_801BB44C)->obj + 0x88) & 0x40000000) {
                ((struct AudioStreamState *)lbl_801BB44C)->waitTimer = 0;
            } else if (((struct AudioStreamState *)lbl_801BB44C)->waitTimer <= 63) {
                ((struct AudioStreamState *)lbl_801BB44C)->waitTimer++;
            }
            if (((struct AudioStreamState *)lbl_801BB44C)->waitTimer > 8 &&
                ((struct AudioStreamState *)lbl_801BB44C)->curTrack != -1 &&
                ((struct AudioStreamState *)lbl_801BB44C)->state != 13 &&
                fn_80044C78(((struct AudioStreamState *)lbl_801BB44C)->chan) != 2 &&
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag == 0) {
                ((struct AudioStreamState *)lbl_801BB44C)->state = 4;
                ((struct AudioStreamState *)lbl_801BB44C)->fade = 1.0f;
                fn_80044B7C(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan);
                fn_80044BB8(((struct AudioStreamState *)lbl_801BB44C)->chan);
                fn_80044C30(((struct AudioStreamState *)lbl_801BB44C)->chan,
                            (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[((struct AudioStreamState *)lbl_801BB44C)->curTrack].fields[2] * lbl_804086FC));
                fn_80044D4C();
                ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                ((struct AudioStreamState *)lbl_801BB44C)->unk2 = -1;
            }
            if (fn_80044C78(((struct AudioStreamState *)lbl_801BB44C)->lastChan) != 2) {
                if (((struct AudioStreamState *)lbl_801BB44C)->timer <= 127) {
                    ((struct AudioStreamState *)lbl_801BB44C)->timer++;
                }
                if (((struct AudioStreamState *)lbl_801BB44C)->timer > 64 &&
                    ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag != 0) {
                    fn_8006C9E0(((struct AudioStreamState *)lbl_801BB44C)->unk2);
                }
            }
            break;

        case 4:
            if (fn_80044C78(((struct AudioStreamState *)lbl_801BB44C)->lastChan) != 2) {
                if (((struct AudioStreamState *)lbl_801BB44C)->timer <= 127) {
                    ((struct AudioStreamState *)lbl_801BB44C)->timer++;
                }
                if (((struct AudioStreamState *)lbl_801BB44C)->timer > 64 &&
                    ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag != 0) {
                    fn_8006C9E0(((struct AudioStreamState *)lbl_801BB44C)->unk2);
                }
            }
            break;
        }
    }
}
void fn_8006DA58(s32 id)
{
    s32 bank;
    s32 bankBit;
    s32 bit;
    s32 index;
    u16 *table;
    u16 *entry;
    u16 value;

    if (id < 0)
        return;
    bank = lbl_803B6E04[id].bankBit;
    bankBit = bank;
    if ((u32)bank > 799)
        return;
    index = bank / 16;
    if (index > 49)
        return;
    bit = bankBit & 15;
    table = (u16 *)lbl_803D45B8;
    /* Keep the table base first in the indexed halfword accesses. */
    asm("" : "+r"(table));
    entry = &table[index];
    value = *entry;
    /* Schedule the halfword load before materializing the bit mask. */
    asm volatile("" : "+r"(value));
    *entry = value | (1u << bit);
}
void fn_8006DAC8(u16 *table, s32 id)
{
    s32 bank;
    s32 bankBit;
    s32 bit;
    s32 index;
    u16 *entry;

    if (id < 0)
        return;
    bank = lbl_803B6E04[id].bankBit;
    bankBit = bank;
    if ((u32)bank > 799)
        return;
    index = bank / 16;
    if (index > 49)
        return;
    bit = bankBit & 15;
    entry = &table[index];
    *entry &= 0xffffu - (1u << bit);
}
void fn_8006DB3C(s32 arg0, s32 arg1) {
    s32 var_ctr;
    s32 var_r11;

    var_r11 = 0;
    var_ctr = 0x32;
    do {
        *(s16 *)((var_r11 + arg0)) = *(u16 *)((var_r11 + arg0)) & *(u16 *)((var_r11 + arg1));
        var_r11 += 2;
        var_ctr -= 1;
    } while (var_ctr != 0);
}
void fn_8006DB64(void *arg0) {
    memset(arg0, -1, 0x64);
}
void fn_8006DB8C(s32 *arg0) {
    fn_8000759C(arg0, (s32) lbl_803D45B8, 0x64);
}
void fn_8006DBB8(s32 arg0) {
    fn_8000759C(lbl_803D45B8, arg0, 0x64);
}
void fn_8006DBE8(void) {
    fn_8000759C(lbl_803D45B8, lbl_803D461C, 0x64);
}
void fn_8006DC1C(s32* list, void (*callback)(s32))
{
    s32 value = *list++;
    while (value != -1) {
        if (value >= 0) {
            s32 linked;
            callback(value);
            linked = lbl_803B6E04[value].linked;
            if (linked != -1) {
                s32 i;
                s32 count = GroupBuffer_GetNumInGroup(linked);
                for (i = 0; i < count; i++)
                    callback(GroupBuffer_GetSampleByIndex(linked, i));
            }
        }
        value = *list++;
    }
}
/* Play the sound named `name` at `pos`. */
void fn_8006DCD4(const char *name, void *pos) {
    s32 id = PauseMenu_HandleEntry1(name);
    if (id != -1) {
        fn_8006B328(id, pos, 1.0f, 1.0f);
    }
}
void fn_8006DD1C(const char *name, void *pos, f32 a)
{
    s32 id = PauseMenu_HandleEntry1(name);

    if (id != -1)
        fn_8006B328(id, pos, a, 1.0f);
}
void fn_8006DD70(const char *name, void *pos, f32 b)
{
    s32 id = PauseMenu_HandleEntry1(name);

    if (id != -1)
        fn_8006B328(id, pos, 1.0f, b);
}
s32 GetSfxIdN(const char* name, s32 length)
{
    struct AudioNameEntry* entry = lbl_803B6E04;
    s32 i;
    for (i = 0; i < 800; i++) {
        if (fn_800076E4(name, (entry++)->name, length) == 0)
            return i;
    }
    (*NuDebugMsgProlog(lbl_8019854C, 0x3ef))(lbl_8019857C, name);
    return -1;
}
void fn_8006DE5C(s32 id, void *pos) {
    fn_8006B328(id, pos, 1.0f, 1.0f);
}
void fn_8006DE88(s32 id, void *pos, f32 a)
{
    fn_8006B328(id, pos, a, 1.0f);
}

/* Retail .rodata before SetMusicVolume's pool: stripped data (rodata_layout.py placeholders). */
static const u32 unk_801986DC[1] __attribute__((section(".rodata"))) = { 0x3F800000 };

void fn_8006DEB0(f32 x)
{
    lbl_8040870C = x;
}
s32 fn_8006DEB8(s32 id)
{
    if (id != -1)
        return lbl_803B6E04[id].flag16;
    return -1;
}
void fn_8006DEE4(void) {
    if ((s32) lbl_804086E8 == 0) {
        fn_80044F04();
        fn_80044F24(0);
    }
}
void fn_8006DF18(void)
{

}
void fn_8006DF1C(struct AudioTrackEntry *entry)
{
    s32 count;

    lbl_804086E0 = 0;
    lbl_804086DC = (s32)entry;
    if (entry->id != 0) {
        count = 0;
        do {
            entry++;
            count++;
        } while (entry->id != 0);
        lbl_804086E0 = count;
    }
}
s32 fn_8006DF50(void)
{
    return lbl_801BB452[0];
}
s32 fn_8006DF5C(void)
{
    return lbl_801BB456[0];
}

void SetMusicVolume(f32 volume)
{
    if (!lbl_804086E8 && !lbl_804086EC) {
        lbl_804086FC = volume;
        if (lbl_801BB44C[0] == 4) {
            s32 index = lbl_801BB44C[3];
            s32* entries = (s32*)lbl_804086DC;
            fn_80044C30(lbl_801BB44C[2], (s32)((f32)entries[index * 5 + 3] * volume));
        }
    }
}

/* Retail .rodata before SoundKillAll's pool: stripped data (rodata_layout.py placeholders). */
static const u32 unk_801986E8[1] __attribute__((section(".rodata"))) = { 0 };

void PauseGameMusic(void)
{
    s32 minimum;
    if (!lbl_804086EC && !lbl_804086E8 && lbl_80408298 != -1 &&
        (u32)((u16)lbl_801BB44C[0] - 11) > 2) {
        minimum = 5;
        fn_80044BF4(lbl_801BB44C[2]);
        if (lbl_801BB44C[0] > 10) return;
        if (lbl_801BB44C[0] >= minimum)
            fn_80044BF4(1 - lbl_801BB44C[2]);
    }
}
void RestoreGameMusic(void)
{
    s32 minimum;
    if ((!lbl_804086EC || !lbl_804086E8) && lbl_80408298 != -1 &&
        (u32)((u16)lbl_801BB44C[0] - 11) > 2) {
        minimum = 5;
        fn_80044BB8(lbl_801BB44C[2]);
        if (lbl_801BB44C[0] > 10) return;
        if (lbl_801BB44C[0] >= minimum)
            fn_80044BF4(1 - lbl_801BB44C[2]);
    }
}
void PauseGameCut(void) {
    if (((s32) lbl_804086EC == 0) && ((s32) lbl_804086E8 == 0) && ((s32) lbl_80408298 != -1) && (((s16) (*(s16 *)((s8 *)(lbl_801BB44C) + (0))) == 0xB) || ((s16) (*(s16 *)((s8 *)(lbl_801BB44C) + (0))) == 0xD))) {
        fn_80044BF4(1 - (*(s16 *)((s8 *)(lbl_801BB44C) + (4))));
    }
}
void RestoreGameCut(void) {
    if ((((s32) lbl_804086EC == 0) || ((s32) lbl_804086E8 == 0)) && ((s32) lbl_80408298 != -1) && (((s16) (*(s16 *)((s8 *)(lbl_801BB44C) + (0))) == 0xB) || ((s16) (*(s16 *)((s8 *)(lbl_801BB44C) + (0))) == 0xD))) {
        fn_80044BB8(1 - (*(s16 *)((s8 *)(lbl_801BB44C) + (4))));
    }
}

void SoundKillAll(void)
{
    s32 state;

    if (lbl_804086E8 == 0) {
        state = lbl_804086EC;
        if (state == 0) {
            fn_80044B7C(0);
            fn_80044B7C(1);
            {
                struct AudioStreamInit *stream = (struct AudioStreamInit *)lbl_801BB44C;
                stream->values[7] = state;
                stream->values[1] = -1;
                stream->values[3] = -1;
                stream->values[2] = state;
                stream->values[5] = -1;
                stream->fade = 0.0f;
                stream->values[4] = state;
                stream->values[6] = state;
                stream->pending[0] = 0;
                stream->pending[1] = 0;
                stream->values[0] = state;
            }
        }
    }
    fn_80044D8C();
    fn_80044D20();
    fn_80044D4C();
}
void SetLinkedCutSceneMusic(s32 value, s32 mode)
{
    u16 current = lbl_801BB44C[0];

    *(s32 *)(lbl_801BB44C + 14) = value;
    if ((u32)(current - 11) > 2)
        return;

    if (mode != 13)
        lbl_801BB44C[0] = 11;
    else
        lbl_801BB44C[0] = mode;
}
s32 fn_8006E2C0(void)
{
    return lbl_801BB44C[0];
}
s32 MusicSeeking(void)
{
    if (lbl_801BB458[0] != 0)
        return 1;
    if (fn_80044C78(0) == 2 || fn_80044C78(1) == 2)
        return 1;
    return 0;
}
void ResetPreSeek(void)
{
  if (((s16) (*((s16 *) (((s8 *) lbl_801BB44C) + 0)))) == 0xB)
  {
    *((s16 *) (((s8 *) lbl_801BB44C) - -6)) = -1;
  }
  else
  {
    *((s16 *) (((s8 *) lbl_801BB44C) + 2)) = (*((s16 *) (((s8 *) lbl_801BB44C) + 0xA)) = -1);
    *((s16 *) (((s8 *) lbl_801BB44C) + 0xC)) = 0;
  }
  lbl_801BB460[0] = 0.0f;
}

/* Retail .rodata 0x801986F4..0x80199094 (stripped/unmatched pool). */
static const u32 unk_801986F4[616] = {
    0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F,
    0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C,
    0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x467FFC00, 0x49000000, 0x437F0000, 0,
    0, 0x43300000, 0x80000000, 0x3C800000, 0x47800000, 0x3E800000, 0x3F000000, 0x3A000000,
    0, 0x43300000, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D,
    0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74,
    0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x4F6B6179, 0,
    0x4C6F6164, 0x65642061, 0x6C6C0000, 0x4C6F6164, 0x65642063, 0x75727265, 0x6E740000, 0x57726974,
    0x74656E20, 0x616C6C00, 0x45646974, 0x6F722043, 0x6F6E6669, 0x67000000, 0x43616D65, 0x72612053,
    0x70656564, 0, 0x50726F70, 0x6F727469, 0x6F6E616C, 0x20437572, 0x736F7220, 0x53706565,
    0x64000000, 0x45646974, 0x6F72204F, 0x7074696F, 0x6E730000, 0x52657475, 0x726E2054, 0x6F204170,
    0x70000000, 0x3F800000, 0x41100000, 0x44000000, 0x3E4CCCCD, 0x3F800000, 0x3E19999A, 0x3E4CCCCD,
    0x3C23D70A, 0x3DCCCCCD, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D,
    0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74,
    0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0, 0x43300000,
    0x80000000, 0x3F000000, 0x3F800000, 0x3E4CCCCD, 0x3F7FBE77, 0x2E2E2F67, 0x616D6561, 0x70692E6C,
    0x65676F67, 0x632F6564, 0x746F6F6C, 0x732F6E67, 0x635F6F62, 0x6A2F2E2E, 0x2F656475, 0x692E6300,
    0, 0x80000000, 0, 0, 0x43B40000, 0x42700000, 0, 0x43300000,
    0x80000000, 0x3F800000, 0x437F0000, 0x5A584356, 0x424E4D3C, 0x3E3F0000, 0x41534446, 0x47484A4B,
    0x4C5F0000, 0x51574552, 0x54595549, 0x4F500000, 0x31323334, 0x35363738, 0x39300000, 0x7A786376,
    0x626E6D3C, 0x3E3F0000, 0x61736466, 0x67686A6B, 0x6C5F0000, 0x71776572, 0x74797569, 0x6F700000,
    0x22257322, 0, 0x456E7465, 0x72205465, 0x78740000, 0, 0x41A00000, 0,
    0x3E2AAAAB, 0x40000000, 0x30000000, 0x25732573, 0, 0x2F000000, 0x44697265, 0x63746F72,
    0x79000000, 0x546F6F20, 0x6D616E79, 0x2066696C, 0x65732069, 0x6E206469, 0x72656374, 0x6F727921,
    0x21210000, 0x3C2E2E3E, 0, 0x3C25733E, 0, 0x25732020, 0x28207369, 0x7A653D25,
    0x64202064, 0x6174653D, 0x25642F25, 0x642F2564, 0x2025643A, 0x25642029, 0, 0x4E6F2046,
    0x696C6573, 0, 0, 0x3F800000, 0x3F000000, 0x47726164, 0x5069636B, 0x2041646A,
    0x75737400, 0x436F6C6F, 0x75727069, 0x636B0000, 0x45646974, 0, 0x41646400, 0x44656C00,
    0x436F7079, 0, 0x50617374, 0x65000000, 0, 0x40000000, 0x40800000, 0x42700000,
    0x43B40000, 0, 0x43B40000, 0x42700000, 0, 0x43300000, 0x80000000, 0x3F800000,
    0x437F0000, 0, 0x40000000, 0x40800000, 0x42700000, 0x43B40000, 0, 0x43B40000,
    0x42700000, 0x43300000, 0x80000000, 0x3F800000, 0x437F0000, 0, 0x3F800000, 0x43300000,
    0x80000000, 0x46700000, 0x25312E30, 0x33660000, 0, 0x43300000, 0x80000000, 0,
    0x40000000, 0x40800000, 0x42700000, 0x43B40000, 0x3F000000, 0x43B40000, 0x3F800000, 0x43300000,
    0x80000000, 0x39000000, 0, 0x3F800000, 0x3C23D70A, 0x43B40000, 0x42700000, 0x43300000,
    0x80000000, 0x45830000, 0, 0x3F800000, 0, 0x3E2AAAAB, 0x3EAAAAAB, 0x3F000000,
    0x3F2AAAAB, 0x3F555555, 0x3F800000, 0x43300000, 0x80000000, 0x43B40000, 0x42700000, 0x437F0000,
    0, 0x43300000, 0x80000000, 0x3ECCCCCD, 0x3F000000, 0x3F800000, 0, 0x43300000,
    0x80000000, 0x46000000, 0, 0x3F800000, 0x45830000, 0x41800000, 0x43800000, 0x3FE00000,
    0, 0x3B800000, 0x25312E30, 0x33662C25, 0x312E3033, 0x66000000, 0, 0x3FE00000,
    0, 0x3FF00000, 0, 0x3F800000, 0, 0x43300000, 0x80000000, 0x43800000,
    0x546F6F20, 0x6D616E79, 0x206F6E69, 0x6F6E736B, 0x696E2067, 0x72617068, 0x73210000, 0x43300000,
    0x80000000, 0x39000000, 0, 0x3F800000, 0, 0x43300000, 0, 0x3CA3D70A,
    0x437F0000, 0x3C23D70A, 0, 0x3F847AE1, 0x47AE147B, 0, 0, 0x43300000,
    0x80000000, 0x3F800000, 0x3C23D70A, 0x42C80000, 0x496E7661, 0x6C696420, 0x47726170, 0x6820506F,
    0x696E7465, 0x72000000, 0x25312E30, 0x31660000, 0x302E3000, 0x5363616C, 0x696E6720, 0x25632041,
    0x78697300, 0x506F696E, 0x74202564, 0x203D2025, 0x312E3032, 0x662C2025, 0x312E3032, 0x66000000,
    0x43757273, 0x6F722070, 0x6F73203D, 0x2025312E, 0x3032662C, 0x2025312E, 0x30326600, 0x3F800000,
    0, 0x43300000, 0x80000000, 0x41200000, 0x3D4CCCCD, 0x2825312E, 0x30336629, 0,
    0x3A83126F, 0x28256429, 0, 0x37888889, 0, 0, 0, 0,
    0, 0x3FE00000, 0, 0x43300000, 0x80000000, 0x3F800000, 0, 0x3FF0CCCC,
    0xCCCCCCCD, 0x43300000, 0, 0x42C80000, 0, 0, 0, 0x3FF00000,
    0, 0x43300000, 0x80000000, 0x43300000, 0x80000000, 0x800000C0, 0x80FF0000, 0x80808080,
    0x80404040, 0x4D657373, 0x61676500, 0x8000C000, 0x80FF0000, 0x80808080, 0x80404040, 0x3EAAAAAB,
    0, 0x3E2AAAAB, 0x80000000, 0x80FF0000, 0x80808080, 0x80404040, 0x5375624D, 0x656E7531,
    0, 0x53756220, 0x53656C20, 0x30000000, 0x53756220, 0x53656C20, 0x31000000, 0x53756220,
    0x53656C20, 0x32000000, 0x5375624D, 0x656E7530, 0, 0x53756220, 0x53656C00, 0x53756220,
    0x4D656E75, 0x20312E2E, 0, 0x4D61696E, 0x204D656E, 0x75000000, 0x53756220, 0x4D656E75,
    0x20302E2E, 0, 0x47726164, 0x5069636B, 0, 0x47726579, 0x47726164, 0x5069636B,
    0, 0x53656C00, 0, 0x3F800000, 0x37888889, 0, 0, 0,
    0, 0x406FE000, 0, 0x437F0000, 0, 0x3FE00000, 0, 0x43300000,
    0x80000000, 0x3F000000, 0, 0x3FF0CCCC, 0xCCCCCCCD, 0x43300000, 0, 0x42C80000,
    0x3F800000, 0, 0, 0x43300000, 0x80000000, 0x3F800000, 0x43B40000, 0x3F000000,
    0x3F800000, 0, 0x3F800000, 0x43300000, 0x80000000, 0x3F800000, 0, 0x3F800000,
    0, 0x3C888889, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D,
    0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74,
    0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0, 0x3C888889,
    0x3F800000, 0x43300000, 0, 0x43300000, 0x80000000, 0x3C888889, 0, 0x2E2E2F6E,
    0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68,
    0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65,
    0x6D656E74, 0x65642100, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D,
    0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74,
    0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x49442031, 0x35000000,
    0x49442031, 0x34000000, 0x49442031, 0x33000000, 0x49442031, 0x32000000, 0x49442031, 0x31000000,
    0x49442031, 0x30000000, 0x49442039, 0, 0x49442038, 0, 0x49442037, 0,
    0x49442036, 0, 0x49442035, 0, 0x49442034, 0, 0x49442033, 0,
    0x49442032, 0, 0x49442031, 0, 0x49442030, 0, 0x4E4F2049, 0x44000000,
};

void SetPreSeekStartPoint(f32 x)
{
    lbl_801BB460[0] = x;
}
s32 GroupBuffer_GetNumInGroup(s32 index)
{
    return lbl_803C3604[index].count;
}
s32 GroupBuffer_GetSampleByIndex(s32 index, s32 offset)
{
    return lbl_803C3924[lbl_803C3604[index].start + offset];
}
void fnAudioAudio(void) {
    /* Retail calls it without loading a parser argument. */
    lbl_804086E4 = ((f32 (*)())NuFParGetFloat)();
}
