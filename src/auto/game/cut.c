#include "types.h"

#include "numath/numath.h"

#include "nu3dx/nuanim.h"

#include "lsw/aiscript.h"
#include "lsw/world.h"
#include "lsw/effects.h"
#include "lsw/game.h"
#include "lsw/gameids.h"
#include "lsw/levels.h"
#include "lsw/main.h"
#include "lsw/nualign.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nutexanm.h"
#include "lsw/pad_buttons.h"

/* Retail .rodata 0x801ABE28..0x801AC99C (stripped/unmatched pool). */
static const u32 unk_801ABE28[733] = {
    0x3DCCCCCD, 0x42480000, 0, 0, 0, 0, 0, 0,
    0, 0x40490FDB, 0x43340000, 0x40490FDB, 0x43340000, 0x40490FDB, 0x43340000, 0x40490FDB,
    0x43340000, 0x40490FDB, 0x43340000, 0, 0, 0, 0x2E2E2F6E, 0x75326170,
    0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0,
    0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74,
    0x65642100, 0x6375745C, 0x6570345F, 0x65706973, 0x6F64655F, 0x6F757472, 0x6F000000, 0x6375745C,
    0x6570345F, 0x65706973, 0x6F64655F, 0x696E7472, 0x6F000000, 0x6375745C, 0x6570335F, 0x65706973,
    0x6F64655F, 0x6F757472, 0x6F330000, 0x6375745C, 0x6570335F, 0x65706973, 0x6F64655F, 0x6F757472,
    0x6F320000, 0x6375745C, 0x6570335F, 0x65706973, 0x6F64655F, 0x6F757472, 0x6F310000, 0x6375745C,
    0x6570335F, 0x64617274, 0x68766164, 0x65725F6F, 0x7574726F, 0x32000000, 0x6375745C, 0x6570335F,
    0x64617274, 0x68766164, 0x65725F6F, 0x7574726F, 0x31000000, 0x6375745C, 0x6570335F, 0x64617274,
    0x68766164, 0x65725F66, 0x69676874, 0x32000000, 0x6375745C, 0x6570335F, 0x64617274, 0x68766164,
    0x65725F66, 0x69676874, 0x31000000, 0x6375745C, 0x6570335F, 0x64617274, 0x68766164, 0x65725F69,
    0x6E74726F, 0x32000000, 0x6375745C, 0x6570335F, 0x64617274, 0x68766164, 0x65725F69, 0x6E74726F,
    0x31000000, 0x6375745C, 0x6570335F, 0x7275696E, 0x6F667468, 0x656A6564, 0x695F6F75, 0x74726F00,
    0x6375745C, 0x6570335F, 0x7275696E, 0x6F667468, 0x656A6564, 0x695F696E, 0x74726F32, 0,
    0x6375745C, 0x6570335F, 0x7275696E, 0x6F667468, 0x656A6564, 0x695F696E, 0x74726F31, 0,
    0x6375745C, 0x6570335F, 0x6B617368, 0x7979796B, 0x5F6F7574, 0x726F0000, 0x6375745C, 0x6570335F,
    0x6B617368, 0x7979796B, 0x5F6F7264, 0x65723636, 0, 0x6375745C, 0x6570335F, 0x6B617368,
    0x7979796B, 0x5F696E74, 0x726F3200, 0x6375745C, 0x6570335F, 0x6B617368, 0x7979796B, 0x5F696E74,
    0x726F3100, 0x6375745C, 0x6570335F, 0x67656E65, 0x72616C67, 0x72696576, 0x6F75735F, 0x6F757472,
    0x6F000000, 0x6375745C, 0x6570335F, 0x67656E65, 0x72616C67, 0x72696576, 0x6F75735F, 0x696E7472,
    0x6F320000, 0x6375745C, 0x6570335F, 0x67656E65, 0x72616C67, 0x72696576, 0x6F75735F, 0x696E7472,
    0x6F310000, 0x6375745C, 0x6570335F, 0x63727569, 0x7365725F, 0x6F757472, 0x6F320000, 0x6375745C,
    0x6570335F, 0x63727569, 0x7365725F, 0x6F757472, 0x6F310000, 0x6375745C, 0x6570335F, 0x63727569,
    0x7365725F, 0x6D656574, 0x67726965, 0x766F7573, 0, 0x6375745C, 0x6570335F, 0x63727569,
    0x7365725F, 0x64656665, 0x6174646F, 0x6F6B7500, 0x6375745C, 0x6570335F, 0x63727569, 0x7365725F,
    0x656E7465, 0x72646F6F, 0x6B750000, 0x6375745C, 0x6570335F, 0x63727569, 0x7365725F, 0x696E7472,
    0x6F000000, 0x6375745C, 0x6570335F, 0x62617474, 0x6C656F76, 0x6572636F, 0x72757363, 0x616E745F,
    0x6F757472, 0x6F000000, 0x6375745C, 0x6570335F, 0x646F6766, 0x69676874, 0x5F646965, 0,
    0x6375745C, 0x6570335F, 0x62617474, 0x6C656F76, 0x6572636F, 0x72757363, 0x616E745F, 0x696E7472,
    0x6F000000, 0x6375745C, 0x6570325F, 0x65706973, 0x6F64655F, 0x6F757472, 0x6F320000, 0x6375745C,
    0x6570325F, 0x65706973, 0x6F64655F, 0x6F757472, 0x6F310000, 0x6375745C, 0x6570325F, 0x636F756E,
    0x74646F6F, 0x6B755F6F, 0x7574726F, 0, 0x6375745C, 0x6570325F, 0x636F756E, 0x74646F6F,
    0x6B755F6D, 0x61737465, 0x72796F64, 0x61617272, 0x69766573, 0, 0x6375745C, 0x6570325F,
    0x636F756E, 0x74646F6F, 0x6B755F64, 0x6F6F6B75, 0x66696768, 0x74000000, 0x6375745C, 0x6570325F,
    0x636F756E, 0x74646F6F, 0x6B755F69, 0x6E74726F, 0, 0x6375745C, 0x6570325F, 0x67756E73,
    0x68697063, 0x6176616C, 0x72795F6F, 0x7574726F, 0, 0x6375745C, 0x6570325F, 0x67756E73,
    0x68697063, 0x6176616C, 0x72795F65, 0x78706C6F, 0x64650000, 0x6375745C, 0x6570325F, 0x67756E73,
    0x68697063, 0x6176616C, 0x72795F6D, 0x696E6964, 0x65617468, 0x73746172, 0, 0x6375745C,
    0x6570325F, 0x67756E73, 0x68697063, 0x6176616C, 0x72795F69, 0x6E74726F, 0, 0x6375745C,
    0x6570325F, 0x6A656469, 0x62617474, 0x6C655F6F, 0x7574726F, 0, 0x6375745C, 0x6570325F,
    0x6A656469, 0x62617474, 0x6C655F6D, 0x69647472, 0x6F000000, 0x6375745C, 0x6570325F, 0x6A656469,
    0x62617474, 0x6C655F69, 0x6E74726F, 0, 0x6375745C, 0x6570325F, 0x64726F69, 0x64666163,
    0x746F7279, 0x5F6F7574, 0x726F0000, 0x6375745C, 0x6570325F, 0x64726F69, 0x64666163, 0x746F7279,
    0x5F636F6E, 0x7665796F, 0x72000000, 0x6375745C, 0x6570325F, 0x64726F69, 0x64666163, 0x746F7279,
    0x5F696E74, 0x726F3300, 0x6375745C, 0x6570325F, 0x64726F69, 0x64666163, 0x746F7279, 0x5F696E74,
    0x726F3200, 0x6375745C, 0x6570325F, 0x64726F69, 0x64666163, 0x746F7279, 0x5F696E74, 0x726F3100,
    0x6375745C, 0x6570325F, 0x6B616D69, 0x6E6F5F6F, 0x7574726F, 0x32000000, 0x6375745C, 0x6570325F,
    0x6B616D69, 0x6E6F5F6F, 0x7574726F, 0x31000000, 0x6375745C, 0x6570325F, 0x6A616E67, 0x6F5F696E,
    0x74726F00, 0x6375745C, 0x6570325F, 0x6B616D69, 0x6E6F5F6A, 0x616E676F, 0x6D696E65, 0x73000000,
    0x6375745C, 0x6570325F, 0x6B616D69, 0x6E6F5F64, 0x6973636F, 0x7665726A, 0x616E676F, 0,
    0x6375745C, 0x6570325F, 0x6B616D69, 0x6E6F5F63, 0x6C6F6E65, 0x61726D79, 0, 0x6375745C,
    0x6570325F, 0x64697363, 0x6F766572, 0x796F6E6B, 0x616D696E, 0x6F5F7461, 0x756E7765, 0,
    0x6375745C, 0x6570325F, 0x6B616D69, 0x6E6F5F69, 0x6E74726F, 0x32000000, 0x6375745C, 0x6570325F,
    0x6B616D69, 0x6E6F5F69, 0x6E74726F, 0x31000000, 0x6375745C, 0x6570315F, 0x65706973, 0x6F646563,
    0x6F6D706C, 0x6574655F, 0x63656C65, 0x62726174, 0x696F6E73, 0, 0x6375745C, 0x6570315F,
    0x64617274, 0x686D6175, 0x6C5F6F75, 0x74726F00, 0x6375745C, 0x6570315F, 0x64617274, 0x686D6175,
    0x6C5F696E, 0x74726F00, 0x6375745C, 0x6570315F, 0x72657461, 0x6B657468, 0x65656470, 0x616C6163,
    0x655F6F75, 0x74726F00, 0x6375745C, 0x6570315F, 0x72657461, 0x6B657468, 0x65656470, 0x616C6163,
    0x655F696E, 0x74726F33, 0, 0x6375745C, 0x6570315F, 0x72657461, 0x6B657468, 0x65656470,
    0x616C6163, 0x655F696E, 0x74726F32, 0, 0x6375745C, 0x6570315F, 0x72657461, 0x6B657468,
    0x65656470, 0x616C6163, 0x655F696E, 0x74726F31, 0, 0x6375745C, 0x6570315F, 0x706F6472,
    0x6163655F, 0x6F75746F, 0x6674696D, 0x65000000, 0x6375745C, 0x6570315F, 0x706F6472, 0x6163655F,
    0x706F6465, 0x78706C6F, 0x64650000, 0x6375745C, 0x6570315F, 0x706F6472, 0x6163655F, 0x6F757472,
    0x6F320000, 0x6375745C, 0x6570315F, 0x706F6472, 0x6163655F, 0x6F757472, 0x6F310000, 0x6375745C,
    0x6570315F, 0x706F6472, 0x6163655F, 0x73656275, 0x6C626100, 0x6375745C, 0x6570315F, 0x706F6472,
    0x6163655F, 0x7475736B, 0x656E7261, 0x69646572, 0x73000000, 0x6375745C, 0x4570315F, 0x506F6452,
    0x6163655F, 0x6D757368, 0x726F6F6D, 0x32000000, 0x6375745C, 0x4570315F, 0x506F6452, 0x6163655F,
    0x6D757368, 0x726F6F6D, 0x31000000, 0x6375745C, 0x6570315F, 0x706F6472, 0x6163655F, 0x6D757368,
    0x726F6F6D, 0x30000000, 0x6375745C, 0x6570315F, 0x706F6472, 0x6163655F, 0x6176616C, 0x616E6368,
    0x65000000, 0x6375745C, 0x6570315F, 0x706F6472, 0x6163655F, 0x696E7472, 0x6F000000, 0x6375745C,
    0x6570315F, 0x706F6472, 0x6163655F, 0x61727269, 0x76616C34, 0, 0x6375745C, 0x6570315F,
    0x706F6472, 0x6163655F, 0x61727269, 0x76616C33, 0, 0x6375745C, 0x6570315F, 0x706F6472,
    0x6163655F, 0x61727269, 0x76616C32, 0, 0x6375745C, 0x6570315F, 0x706F6472, 0x6163655F,
    0x61727269, 0x76616C31, 0, 0x6375745C, 0x6570315F, 0x72657363, 0x75657468, 0x65717565,
    0x656E5F6F, 0x7574726F, 0, 0x6375745C, 0x6570315F, 0x72657363, 0x75657468, 0x65717565,
    0x656E5F69, 0x6E74726F, 0x34000000, 0x6375745C, 0x6570315F, 0x72657363, 0x75657468, 0x65717565,
    0x656E5F69, 0x6E74726F, 0x32000000, 0x6375745C, 0x6570315F, 0x72657363, 0x75657468, 0x65717565,
    0x656E5F69, 0x6E74726F, 0x31000000, 0x6375745C, 0x6570315F, 0x67756E67, 0x616E6369, 0x74795F6F,
    0x7574726F, 0x32000000, 0x6375745C, 0x6570315F, 0x67756E67, 0x616E6369, 0x74795F6F, 0x7574726F,
    0x31000000, 0x6375745C, 0x6570315F, 0x696E7661, 0x73696F6E, 0x6F666E61, 0x626F6F5F, 0x67756E67,
    0x616E615F, 0x6F757472, 0x6F320000, 0x6375745C, 0x6570315F, 0x696E7661, 0x73696F6E, 0x6F666E61,
    0x626F6F5F, 0x67756E67, 0x616E615F, 0x6F757472, 0x6F310000, 0x6375745C, 0x6570315F, 0x67756E67,
    0x616E6369, 0x74795F69, 0x6E74726F, 0x32000000, 0x6375745C, 0x6570315F, 0x67756E67, 0x616E6369,
    0x74795F69, 0x6E74726F, 0x31000000, 0x6375745C, 0x6570315F, 0x6661696C, 0x65646E65, 0x675F6F75,
    0x74726F00, 0x6375745C, 0x6570315F, 0x6661696C, 0x65646E65, 0x675F696E, 0x74726F33, 0,
    0x6375745C, 0x6570315F, 0x6661696C, 0x65646E65, 0x675F696E, 0x74726F32, 0x64000000, 0x6375745C,
    0x6570315F, 0x6661696C, 0x65646E65, 0x675F696E, 0x74726F32, 0x63000000, 0x6375745C, 0x6570315F,
    0x6661696C, 0x65646E65, 0x675F696E, 0x74726F32, 0x62000000, 0x6375745C, 0x6570315F, 0x6661696C,
    0x65646E65, 0x675F696E, 0x74726F32, 0x61000000, 0x6375745C, 0x6570315F, 0x6661696C, 0x65646E65,
    0x675F696E, 0x74726F31, 0, 0x626C6173, 0x74657200,
};

extern s32 lbl_80409970;

extern s32 lbl_8040A758;

extern u8* lbl_8040A75C;

extern s32 lbl_8040A764;

extern f32 lbl_801ABE30[];

extern f32 lbl_801ABE34[];

extern f32 lbl_801ABE38[];

extern f32 lbl_801ABE74[];

extern f32 lbl_801ABE78[];

extern f32 lbl_801ABE7C[];

extern f32 lbl_801ABE3C[];

extern f32 lbl_801ABE40[];

extern f32 lbl_801ABE44[];

extern f32 lbl_801ABE48[];

extern f32 lbl_801ABE4C[];

extern f32 lbl_801ABE50[];

extern f32 lbl_801ABE54[];

extern f32 lbl_801ABE58[];

extern f32 lbl_801ABE5C[];

extern f32 lbl_801ABE60[];

extern f32 lbl_801ABE64[];

extern f32 lbl_801ABE68[];

extern f32 lbl_801ABE6C[];

extern f32 lbl_801ABE70[];

extern s32 lbl_8040A768;

extern s32 lbl_8040B250;

extern void *lbl_8040B254;

extern void *lbl_8040B254;

extern void *lbl_8040B254;

extern void *lbl_8040B254;

extern void *lbl_8040B254;

extern f32 lbl_801ABE28[];

extern f32 lbl_801ABE2C[];

extern s32 lbl_8040A764;

extern f32 lbl_801ACAAC[];

extern f32 lbl_801ACAB0[];

extern u8 lbl_803E028C[];

extern f32 lbl_80408E9C;

extern void *lbl_80409410;

extern f32 lbl_8040993C;

extern s32 lbl_8040AFAC;

extern s32 lbl_8040B08C;

s32 fn_8009D160(s32 *, s32 *, s32, s32);

void bgLoadStreamCutScene(void);

extern s32 lbl_804081A8;

extern s32 lbl_80409970;

s32 NuGCutSceneSysInit(s32 *);

s32 fn_8003F178(s32 *);

s32 fn_8003F180(s32 *);

struct CutSceneCharacters;

void fn_8003F188(void (*)(struct CutSceneCharacters *));

s32 fn_8003F190(s32 *);

s32 fn_8003F198(s32 *);

s32 fn_8003F1A0(s32 *);

void CUT_FindCharacters(struct CutSceneCharacters *);

extern s32 fn_8011C4B8[];

void CUT_RigidPostRender(void *, void *, struct numtx_s *);

void CUT_ResetCharacters(void *);

void CUT_EvalCharacter(void *, s32, void **, void *);

extern s32 lbl_801E0CE0[];

f32 fn_8000ED40(f32);

s32 (*NuDebugMsgProlog(s32 *, s32))();

s32 instNuGCutSceneServiceLoad();

extern s32 lbl_801ACAD4[];

extern s32 lbl_8040AE04;

extern s32 str_SourceFile_Cut[];

void ResetGameCamera(char *);

extern char MenuHeader[];

extern u8 *lbl_8040A774;

extern f32 lbl_8040AFA0;

extern s32 lbl_8040B25C;

void *FindCutChar(void *, const char *, s32);

extern void *lbl_80409414;

extern s32 str_Assert_CUT_FindCharacters[];

typedef struct CutCharacter {
    u8 unk0[0x40];
    const char *name;
    u8 unk44[0xC];
    void *instance;
    union {
        s32 index;
        struct CutCharacter *record;
        u8 bytes[4];
    } link;
    u8 unk58[4];
    u8 flags;
    u8 unk5D;
    u8 hasLink;
    u8 unk5F;
    u8 linkByte;
    u8 unk61[3];
} CutCharacter;

typedef struct CutCharacters {
    CutCharacter *entries;
    u16 count;
} CutCharacters;

typedef struct CutSceneCharacters {
    u8 unk0[0x18];
    CutCharacters *characters;
    CutCharacters *linkedCharacters;
} CutSceneCharacters;

void fn_8006497C(s32);

extern void *lbl_8040AFB0;

extern s32 lbl_8040AFE0;

extern s32 lbl_8040AFEC;

extern s32 lbl_8040B264;

extern s32 lbl_8040B268;

extern s32 lbl_8040B26C;

extern s32 lbl_8040B270;

extern s32 lbl_8040B274;

static inline u8 *CutSceneGetHeader(u8 *scene)
{
    return *(u8 **)(scene + 8);
}

static inline s32 CutSceneGetFlags(u8 *scene)
{
    return *(s32 *)(CutSceneGetHeader(scene) + 0x3C);
}

static inline s32 CutSceneReadFlag(u8 *scene, s32 mask)
{
    s32 flag = CutSceneGetFlags(scene) & mask;

    if (flag != 0) {
        flag = 1;
    }
    return flag;
}

extern s32 gDebugLevelStreamingEnabled;

extern const f32 lbl_801ACAFC[];

extern f32 lbl_80408F00;

extern s32 lbl_80408FE0;

extern s32 lbl_8040A770;

extern s32 lbl_8040AFB4;

s32 StartCutScene(s32);

extern u8 lbl_803EACC4[];

extern s32 lbl_80408EEC;

extern s32 lbl_80408EF0;

extern s32 lbl_80409158;

extern s32 lbl_80409940;

extern s32 lbl_80409944;

extern s32 lbl_8040B260;

typedef struct CutSceneFixupEntry {
    union {
        u32 marker;
        void *instance;
    } value;
    u8 unk4[0x10];
    u8 flags;
    u8 unk15[3];
} CutSceneFixupEntry;

typedef struct CutSceneFixups {
    CutSceneFixupEntry *entries;
} CutSceneFixups;

typedef struct CutSceneFixupOwner {
    u8 unk0[0x98];
    f32 unk98;
    u8 unk9C[0x8];
    CutSceneFixups *fixups;
} CutSceneFixupOwner;

typedef struct CutSceneSlot {
    CutSceneCharacters *scene;
    CutSceneFixupOwner *owner;
    void *pathEntry;
    f32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12[6];
} CutSceneSlot;

typedef struct CutSceneState {
    u8 unk0[0x184];
    s32 unk184;
    s32 unk188;
    u8 unk18C[0xC];
    s32 unk198;
    u8 unk19C[0xC];
    u8 *entry;
    u8 unk1AC[0x440];
    s8 indices[96];
    CutSceneSlot slots[8];
    s32 instanceCount;
} CutSceneState;

typedef struct CutSceneFlagRecord {
    u32 key;
    u8 unk4[4];
    u16 flags;
    u8 unkA[0x36];
} CutSceneFlagRecord;

extern CutSceneFlagRecord *lbl_8040A760;

typedef struct CutSceneController {
    u8 unk0[0x20];
    f32 value20;
    f32 value24;
    f32 value28;
    u8 unk2C[0x10];
    u32 flags;
} CutSceneController;

typedef struct gcut_instance_view gcut_instance_view;

void fn_8003AD00(gcut_instance_view *);

typedef struct CutSceneInstanceSlot {
    gcut_instance_view *instance;
    u8 pad04[9];
    s8 sceneIndex;
    u8 pad0E[0xA];
} CutSceneInstanceSlot;

s32 NuStrICmp(char *, char *);

char *NuStrIStr(char *, char *);

typedef struct CutScenePathEntry {
    char *path;
    u8 pad04[0x8];
    f32 unk0C;
    u8 pad10;
    u8 unk11;
    u8 pad12[2];
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    u8 pad20[0x1C];
    s32 unk3C;
} CutScenePathEntry;

extern CutScenePathEntry lbl_801DF4E0[];

extern const char str_Path_CutDir[];

typedef struct CutCharacterName {
    u8 pad00[0xC];
    char *name;
} CutCharacterName;

typedef struct CutCharacterType {
    CutCharacterName named;
    u8 pad10[0x38];
} CutCharacterType;

typedef struct CutCharacterInstance {
    u8 pad00[0x54];
} CutCharacterInstance;

typedef struct CutCharacterTable {
    u8 pad00[0x18];
    CutCharacterInstance *instances;
    u8 pad1C[4];
    CutCharacterType *types;
} CutCharacterTable;

typedef struct CutScenePlayer {
    u8 pad00[0x64];
    CutCharacterName *named;
    u8 pad68[0x1A4];
    s32 state;
} CutScenePlayer;

typedef struct CutCharacterIndex {
    u8 type;
    u8 unknown;
} CutCharacterIndex;

extern CutCharacterTable *lbl_80408DF0;

extern CutCharacterIndex *lbl_804093E8;

extern CutScenePlayer *gPlayer1Pointer[8];

void NuGCutSceneDestroy(s32 *);

void fn_8003AA94(gcut_instance_view *);

typedef struct CutSceneCommandList {
    u8 unknown[0x30];
    s8 *commands;
} CutSceneCommandList;

void CUT_Load(worldinfo_s *world, int cut);

typedef struct CutSceneLocator {
    struct numtx_s matrix;
    struct nuvec_s translation;
    f32 scale;
    struct nuanimdata2_s *animation;
    u32 axis;
    u8 flags;
} CutSceneLocator;

void NuAnimData2CalcTime(struct nuanimdata2_s *, struct nuanimtime_s *, f32);

s32 instNuGCutSceneClipTest(CutSceneLocator *, struct nuanimtime_s *, f32 *);

void fn_8003CEE0(CutSceneLocator *, struct numtx_s *, struct nuanimtime_s *, f32);

void fn_8000D134(struct numtx_s *, struct numtx_s *, struct numtx_s *);

s32 Draw3DObjectMtx(s32, struct numtx_s *);

f32 NuSinApprox(s32);

s32 fn_800274BC(s32);

void fn_80025C38(s32, s32, s32, s32, u32, void *);

void fn_80027564(void);

extern f32 lbl_80409968;

extern f32 lbl_8040996C;

extern void *lbl_8040AF70;

typedef struct {
    u8 pad0[0x64];
    f32 unk64;
    u8 pad68[0xC];
    f32 unk74;
    f32 unk78;
    u8 pad7C[0x10];
    f32 unk8C;
    f32 unk90;
    f32 unk94;
} CutLightState;

typedef struct {
    u8 pad0[0x6C];
    f32 unk6C;
    u8 pad70[0x1C];
    f32 unk8C;
    f32 unk90;
    u8 pad94[0x5C];
    f32 unkF0;
    f32 unkF4;
    f32 unkF8;
    u8 padFC[0x8];
} CutLightEntry;

typedef struct {
    CutLightEntry *entries;
} CutLightList;

typedef struct {
    u8 pad0[0x2DC];
    CutLightList *list;
} CutLightHolder;

s32 NuGCutCharAnimProcess(void *, struct numtx_s *, s32 *, s32, s32, s32, s32, s32);

s32 NuSpecialDrawAt(void *, struct numtx_s *);

char *NuSpecialGetName(void *);

f32 fn_8000CD08(struct nuvec_s *, void *, s32);

s32 fn_8001AF60(s32);

u32 fn_8001AF70(void);

f32 fn_8005A470(struct nuvec_s *, s32, f32, f32);

u32 fn_8005A5B0(void);

typedef struct CutSpecialNameEntry {
    s32 unk0;
    char *name;
} CutSpecialNameEntry;

typedef struct CutFloorMatEntry {
    u8 pad0[6];
    u16 unk6_0 : 14;
    u16 reflect : 1;
    u16 unk6_15 : 1;
} CutFloorMatEntry;

typedef struct CutReflectSpecial {
    u8 unk0[8];
    s32 active;
    u8 unkC[4];
} CutReflectSpecial;

typedef struct CutReflectState {
    u8 pad0[0x76C];
    CutReflectSpecial specials[82];
} CutReflectState;

extern CutSpecialNameEntry lbl_801D5AA0[];

extern CutFloorMatEntry lbl_801DCA34[];

extern s32 lbl_803E0188[];

extern f32 lbl_8040A790;

void fn_8000DDD0(struct numtx_s *, u16);

void NuMtxTranslate(struct numtx_s *, struct nuvec_s *);

s32 NuSpecialExists(s32 *);

void NuSpecialSetVisibility(s32 *, s32);

void fn_8003ABC4(void *);

void fn_8003AEA4(void *);

void fn_8006CF50(s32, s32, void *);

void fn_8006DCD4(char *, s32);

void fn_8006DEE4(s32);

void SetLinkedCutSceneMusic(void *, s32);

void ResetPanelPositions(void);

void SetObstacleVisibility(s32, s32);

void instNuGCutSceneSetPos(void *, struct nuvec_s *);

void instNuGCutSceneSetEndCallback(void *, struct numtx_s *);

void instNuGCutScenePause(void *, s32);

extern struct nuvec_s lbl_801DF480[];

extern struct nuvec_s lbl_801DF48C[];

extern struct nuvec_s lbl_801DF498[];

extern struct nuvec_s lbl_801DF4A4[];

extern struct nuvec_s lbl_801DF4B0[];

extern s32 lbl_803EAD24[];

extern s32 lbl_803EAE20[];

extern s32 lbl_803EAE44[];

extern u8 lbl_803ED44C[];

extern s32 lbl_80408EFC;

extern s32 lbl_80409938;

extern u16 lbl_80409950;

extern u16 lbl_80409952;

extern u16 lbl_80409954;

extern u16 lbl_80409956;

extern u16 lbl_80409958;

extern s32 lbl_8040A76C;

extern s32 NuStrCpy(char *, char *);

extern s32 PauseMenu_HandleEntry1(const char *);

static inline void CutSetQuotedNameId(u8 *text, s16 *nameId)
{
    if (*text == '"') {
        char name[32];
        char *buffer;
        s32 length;
        u8 character;

        ++text;
        length = 0;
        /* Keep ProDG's initial indexed read ahead of the buffer address. */
        asm("" : "+r"(length) : "r"(text));
        character = text[length];
        asm volatile("" : : "r"(character) : "r10");
        buffer = name;

        if (character != '"') {
            s32 limit = sizeof(name) - 1;
            do {
                if (!((u32)(character - 'a') <= 'z' - 'a' ||
                      (u32)(character - 'A') <= 'Z' - 'A' ||
                      (u32)(character - '0') <= '9' - '0' || character == '_')) {
                    break;
                }
                buffer[length] = text[length];
            } while (++length < limit && (character = text[length]) != '"');
        }
        buffer[length] = '\0';
        if (length > 0) {
            *nameId = PauseMenu_HandleEntry1(name);
        }
    }
}

/* Forward declarations for retail .text order */
void LC_fognew(void);

void LC_fogold(void);

void LC_current_speed(f32 farg0);

void LC_playtype_DEFAULT(void);

void LC_playtype_IN(void);

void LC_playtype_PIVOT(void);

void LC_playtype_CIRCLE(void);

void LC_playtype_TWIST(void);

void LC_start_x(f32 x);

void LC_start_y(f32 x);

void LC_start_z(f32 x);

void LC_campos_seek(f32 farg0);
void LC_camang_seek(f32 farg0);

void LC_farclip_hack(f32 farg0);

void LC_blobshadow_alpha(s32 a);

void LC_blobshadow_fadenear(f32 x);

void LC_blobshadow_fadefar(f32 x);

void LC_reflect_range(f32 x);

void LC_space_based(void);

void LC_metal(void);

void fn_8011ADE0(void);

void LC_burnout_threshold(f32 farg0);

void LC_burnout_intensity(f32 farg0);

void LC_burnout_flare(f32 farg0);

void LC_cam_tilt(f32 x);

void LC_waterripple_startcol_r(s32 a);

void LC_waterripple_startcol_g(s32 a);

void LC_waterripple_startcol_b(s32 a);

void LC_waterripple_startcol_a(s32 a);

void LC_waterripple_endcol_r(s32 a);

void LC_waterripple_endcol_g(s32 a);

void LC_waterripple_endcol_b(s32 a);

void LC_waterripple_endcol_a(s32 a);

void LC_waterripple_life(f32 x);

void fn_8011AFA4(void);

void LC_gra(void);

void LC_use_fog(void);

void fn_8011AFE0(f32 x);

void fn_8011AFEC(f32 value);

void fn_8011B020(f32 x);

void fn_8011B02C(f32 x);

void fn_8011B038(f32 x);

void fn_8011B044(s32 a);

void fn_8011B06C(s32 a);

void fn_8011B094(s32 a);

void fn_8011B0BC(s32 a);

void fn_8011B0E4(s32 a);

void fn_8011B10C(s32 a);

void fn_8011B134(s32 a);

void fn_8011B15C(s32 a);

void fn_8011B184(s32 a);

void fn_8011B1A4(s32 a);

void fn_8011B1CC(s32 a);

void fn_8011B1F4(s32 a);

void fn_8011B21C(s32 a);

void fn_8011B244(s32 a);

void fn_8011B26C(s32 a);

void fn_8011B294(f32 value);

void fn_8011B2C8(f32 x);

void fn_8011B2F0(f32 x);

void fn_8011B318(f32 x);

void fn_8011B330(f32 x);

void fn_8011B348(f32 x);

void fn_8011B360(f32 x);

void CC_air_gravity(f32 x);

void CC_water_gravity(f32 x);

void CC_lunge_gravity(f32 x);

void CC_slam_gravity(f32 x);

void CC_jump_speed(f32 x);

void CC_jump_2_speed(f32 x);

void CC_acceleration(f32 x);

void CC_bsa_default_on(void);

void CC_bsa_default_off(void);

void CC_streak_r(s32 a);

void CC_streak_g(s32 a);

void CC_streak_b(s32 a);

void CC_streak_a(s32 a);

void CC_streak_time(f32 x);

void CC_hit_points(s32 a);

void fn_8011B5D0(f32 x);

void fn_8011B5E8(f32 x);

void fn_8011B600(f32 x);

void fn_8011B618(s32 a);

void fn_8011B640(s32 a);

void fn_8011B668(s32 a);

void fn_8011B690(s32 a);

void fn_8011B6B8(s32 a);

void fn_8011B6E0(f32 x);

void fn_8011B708(void);

void CC_jedi(void);

void fn_8011B730(void);

void fn_8011B744(void);

void fn_8011B75C(void);

void fn_8011B770(void);

void fn_8011B784(void);

void fn_8011B798(void);

void fn_8011B7AC(void);

void CC_zipup(void);

void CC_untargetable(void);

void CC_sphere(void);

void CC_orientate(void);

void fn_8011B810(void);

void CC_pod(void);

void CC_complex_shadow(void);

void CC_can_open_doors(void);

void CC_non_stick(void);

void CC_can_shoot_offscreen(void);

void CC_big_vehicle(void);

void fn_8011B89C(void);

void CC_jetpack(void);

void CC_headmovement2(void);

void CC_gungan(void);

void CC_cannotbigjump(void);

void CC_no_offpath_respawn(void);

void fn_8011B914(void);

void fn_8011B930(void);

void fn_8011B94C(void);

void fn_8011B968(void);

void fn_8011B984(void);

void fn_8011B9A0(void);

void fn_8011B9BC(void);

void fn_8011B9D8(void);

void fn_8011B9F4(void);

void fn_8011BA10(void);

void fn_8011BA2C(f32 x);

void fn_8011BA44(f32 x);

void CC_blobshadow_alpha(s32 a);

void fn_8011BAA0(f32 x);

void fn_8011BACC(f32 x);

void fn_8011BAFC(f32 x);

void fn_8011BB2C(f32 x);

void fn_8011BB5C(f32 x);

void fn_8011BB8C(f32 x);

void fn_8011BBBC(f32 x);

void fn_8011BBD4(f32 x);

void fn_8011BBEC(f32 x);

void fn_8011BC04(f32 x);

void fn_8011BC1C(f32 value);

void fn_8011BC54(f32 x);

void CC_coinvalue(s32 arg0);

void fn_8011BCBC(u8 *text);

void fn_8011BD80(u8 *text);

void CSC_fpsec(f32 x);

void CSC_lock_fog_on(void);

void CSC_lock_fog_off(void);

void CSC_no_fog(void);

void CSC_translate(void);

void CSC_draw_world(void);

void CSC_blobshadow_alpha(s32 a);

void CSC_blobshadow_fadenear(f32 x);

void CSC_blobshadow_fadefar(f32 x);

void CSC_reflect_range(f32 x);

void fn_8011BF44(s32 a);

void fn_8011BF50(void);

void fn_8011BF64(void);

void fn_8011BF7C(void);

void fn_8011BF90(void);

void fn_8011BFA4(void);

void fn_8011BFB8(void);

void fn_8011BFCC(void);

void fn_8011BFE0(void);

void fn_8011BFF4(f32 value);

void fn_8011C028(f32 value);

void fn_8011C05C(f32 value);

void fn_8011C090(u8 *text);

void fn_8011C13C(s32 arg0);

void ResetCutScenes(void);

void SetStopCutFlags(u8 *scene);

void UpdateCutBorders(void);

void InitCutSceneSystem(void);

void LoadCutScenes(CutSceneState *scene);

void EndCutScene(void);

s32 NewCutScene(s32 index);

s32 FindCutScene(char *name);

void NextCutScene(void);

s32 CutSkippable(void *scene);

void Cut_BGLoadManager(void);

void DestroyCutScenes(CutSceneState *scene);

gcut_instance_view *FindCutSceneInst(CutSceneState *state, s32 index);

void StopCutScenes(u8 *scene);

void DrawCutBorders(CutSceneState *scene);

void LocatorFunction_Blaster(s32 unused0, s32 unused1, s32 unused2, CutSceneLocator *locator, struct numtx_s *transform, f32 frame);

void CUT_CreateCharacterInstance(void *arg0, s32 *arg1);

void fn_8011F118(void);

void LC_fognew(void)
{
    volatile s32* p = (volatile s32*)(lbl_8040B250 + 4);
    *p |= 0x10;
    *p ^= 0x10;
}

void LC_fogold(void)
{
    *(s32*)(lbl_8040B250 + 4) = (*(s32*)(lbl_8040B250 + 4) | 0x10);
}

void LC_current_speed(f32 farg0)
{
    s32 i;

    ((CutLightState *)lbl_8040B250)->unk64 = farg0;
    if (((CutLightHolder *)lbl_8040B254)->list != NULL) {
        for (i = 0; i < 0x20; i++) {
            ((CutLightHolder *)lbl_8040B254)->list->entries[i].unk6C = ((CutLightState *)lbl_8040B250)->unk64;
        }
    }
}

void LC_playtype_DEFAULT(void) {
    s32 var_ctr;
    s32 var_r8;

    (*(u8 *)((s8 *)(lbl_8040B250) + (0x43))) = 0U;
    if ((s32 *) (*(s32 **)((s8 *)(lbl_8040B254) + (0x2DC))) != NULL) {
        var_r8 = 0;
        var_ctr = 0x20;
        do {
            (*(u8 *)((s8 *)((var_r8 + *(*(s32 **)((s8 *)(lbl_8040B254) + (0x2DC))))) + (0x68))) = (u8) (*(u8 *)((s8 *)(lbl_8040B250) + (0x43)));
            var_r8 += 0x104;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
}

void LC_playtype_IN(void) {
    s32 var_ctr;
    s32 var_r8;

    (*(u8 *)((s8 *)(lbl_8040B250) + (0x43))) = 1U;
    if ((s32 *) (*(s32 **)((s8 *)(lbl_8040B254) + (0x2DC))) != NULL) {
        var_r8 = 0;
        var_ctr = 0x20;
        do {
            (*(u8 *)((s8 *)((var_r8 + *(*(s32 **)((s8 *)(lbl_8040B254) + (0x2DC))))) + (0x68))) = (u8) (*(u8 *)((s8 *)(lbl_8040B250) + (0x43)));
            var_r8 += 0x104;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
}

void LC_playtype_PIVOT(void) {
    s32 var_ctr;
    s32 var_r8;

    (*(u8 *)((s8 *)(lbl_8040B250) + (0x43))) = 2U;
    if ((s32 *) (*(s32 **)((s8 *)(lbl_8040B254) + (0x2DC))) != NULL) {
        var_r8 = 0;
        var_ctr = 0x20;
        do {
            (*(u8 *)((s8 *)((var_r8 + *(*(s32 **)((s8 *)(lbl_8040B254) + (0x2DC))))) + (0x68))) = (u8) (*(u8 *)((s8 *)(lbl_8040B250) + (0x43)));
            var_r8 += 0x104;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
}

void LC_playtype_CIRCLE(void) {
    s32 var_ctr;
    s32 var_r8;

    (*(u8 *)((s8 *)(lbl_8040B250) + (0x43))) = 3U;
    if ((s32 *) (*(s32 **)((s8 *)(lbl_8040B254) + (0x2DC))) != NULL) {
        var_r8 = 0;
        var_ctr = 0x20;
        do {
            (*(u8 *)((s8 *)((var_r8 + *(*(s32 **)((s8 *)(lbl_8040B254) + (0x2DC))))) + (0x68))) = (u8) (*(u8 *)((s8 *)(lbl_8040B250) + (0x43)));
            var_r8 += 0x104;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
}

void LC_playtype_TWIST(void) {
    s32 var_ctr;
    s32 var_r8;

    (*(u8 *)((s8 *)(lbl_8040B250) + (0x43))) = 4U;
    if ((s32 *) (*(s32 **)((s8 *)(lbl_8040B254) + (0x2DC))) != NULL) {
        var_r8 = 0;
        var_ctr = 0x20;
        do {
            (*(u8 *)((s8 *)((var_r8 + *(*(s32 **)((s8 *)(lbl_8040B254) + (0x2DC))))) + (0x68))) = (u8) (*(u8 *)((s8 *)(lbl_8040B250) + (0x43)));
            var_r8 += 0x104;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
}

void LC_start_x(f32 x)
{
    *(f32*)(lbl_8040B250 + 104) = x;
}

void LC_start_y(f32 x)
{
    *(f32*)(lbl_8040B250 + 108) = x;
}

void LC_start_z(f32 x)
{
    *(f32*)(lbl_8040B250 + 112) = x;
}

void LC_campos_seek(f32 farg0)
{
    s32 i;

    ((CutLightState *)lbl_8040B250)->unk74 = fn_8000ED40(farg0);
    if (((CutLightHolder *)lbl_8040B254)->list != NULL) {
        for (i = 0; i < 0x20; i++) {
            ((CutLightHolder *)lbl_8040B254)->list->entries[i].unk8C = ((CutLightState *)lbl_8040B250)->unk74;
        }
    }
}

void LC_camang_seek(f32 farg0)
{
    s32 i;

    ((CutLightState *)lbl_8040B250)->unk78 = fn_8000ED40(farg0);
    if (((CutLightHolder *)lbl_8040B254)->list != NULL) {
        for (i = 0; i < 0x20; i++) {
            ((CutLightHolder *)lbl_8040B254)->list->entries[i].unk90 = ((CutLightState *)lbl_8040B250)->unk78;
        }
    }
}

void LC_farclip_hack(f32 farg0) {
    f32 var_f0;
    f32 var_f1;

    var_f1 = farg0;
    var_f0 = lbl_801ABE28[0];
    if ((var_f1 < var_f0) || (var_f0 = lbl_801ABE2C[0], ((var_f1 > var_f0) != 0))) {
        var_f1 = var_f0;
    }
    (*(f32 *)((s8 *)(lbl_8040B250) + (0x7C))) = var_f1;
}

void LC_blobshadow_alpha(s32 a)
{
    if (a > 255) {
        a = 255;
    } else if (a < 0) {
        a = 0;
    }
    *(u8*)(lbl_8040B250 + 66) = a;
}

void LC_blobshadow_fadenear(f32 x)
{
    if (x < lbl_801ABE30[0]) {
        x = lbl_801ABE30[0];
    }
    *(f32*)(lbl_8040B250 + 128) = x;
}

void LC_blobshadow_fadefar(f32 x)
{
    if (x < lbl_801ABE34[0]) {
        x = lbl_801ABE34[0];
    }
    *(f32*)(lbl_8040B250 + 132) = x;
}

void LC_reflect_range(f32 x)
{
    if (x < lbl_801ABE38[0]) {
        x = lbl_801ABE38[0];
    }
    *(f32*)(lbl_8040B250 + 136) = x;
}

void LC_space_based(void)
{
    *(s32*)(lbl_8040B250 + 4) = (*(s32*)(lbl_8040B250 + 4) | 0x20);
}

void LC_metal(void)
{
    *(s32*)(lbl_8040B250 + 4) = (*(s32*)(lbl_8040B250 + 4) | 0x20000);
}

void fn_8011ADE0(void)
{
    *(s32*)(lbl_8040B250 + 4) = (*(s32*)(lbl_8040B250 + 4) | 0x200);
}

void LC_burnout_threshold(f32 farg0)
{
    s32 i;

    ((CutLightState *)lbl_8040B250)->unk8C = fn_8000ED40(farg0);
    if (((CutLightHolder *)lbl_8040B254)->list != NULL) {
        for (i = 0; i < 0x20; i++) {
            ((CutLightHolder *)lbl_8040B254)->list->entries[i].unkF0 = ((CutLightState *)lbl_8040B250)->unk8C;
        }
    }
}

void LC_burnout_intensity(f32 farg0)
{
    s32 i;

    ((CutLightState *)lbl_8040B250)->unk90 = fn_8000ED40(farg0);
    if (((CutLightHolder *)lbl_8040B254)->list != NULL) {
        for (i = 0; i < 0x20; i++) {
            ((CutLightHolder *)lbl_8040B254)->list->entries[i].unkF4 = ((CutLightState *)lbl_8040B250)->unk90;
        }
    }
}

void LC_burnout_flare(f32 farg0)
{
    s32 i;

    ((CutLightState *)lbl_8040B250)->unk94 = fn_8000ED40(farg0);
    if (((CutLightHolder *)lbl_8040B254)->list != NULL) {
        for (i = 0; i < 0x20; i++) {
            ((CutLightHolder *)lbl_8040B254)->list->entries[i].unkF8 = ((CutLightState *)lbl_8040B250)->unk94;
        }
    }
}

void LC_cam_tilt(f32 x)
{
    *(f32*)(lbl_8040B250 + 152) = x;
}

void LC_waterripple_startcol_r(s32 a)
{
    *(u8*)(lbl_8040B250 + 156) = a;
}

void LC_waterripple_startcol_g(s32 a)
{
    *(u8*)(lbl_8040B250 + 157) = a;
}

void LC_waterripple_startcol_b(s32 a)
{
    *(u8*)(lbl_8040B250 + 158) = a;
}

void LC_waterripple_startcol_a(s32 a)
{
    *(u8*)(lbl_8040B250 + 159) = a;
}

void LC_waterripple_endcol_r(s32 a)
{
    *(u8*)(lbl_8040B250 + 160) = a;
}

void LC_waterripple_endcol_g(s32 a)
{
    *(u8*)(lbl_8040B250 + 161) = a;
}

void LC_waterripple_endcol_b(s32 a)
{
    *(u8*)(lbl_8040B250 + 162) = a;
}

void LC_waterripple_endcol_a(s32 a)
{
    *(u8*)(lbl_8040B250 + 163) = a;
}

void LC_waterripple_life(f32 x)
{
    *(f32*)(lbl_8040B250 + 164) = x;
}

void fn_8011AFA4(void)
{
    *(s32*)(lbl_8040B250 + 4) = (*(s32*)(lbl_8040B250 + 4) | 0x8000);
}

void LC_gra(void)
{
    *(s32*)(lbl_8040B250 + 4) = (*(s32*)(lbl_8040B250 + 4) | 0x10000);
}

void LC_use_fog(void)
{
    *(s32*)(lbl_8040B250 + 4) = (*(s32*)(lbl_8040B250 + 4) | 0x40000);
}

void fn_8011AFE0(f32 x)
{
    *(f32*)(lbl_8040A758 + 40) = x;
}

void fn_8011AFEC(f32 value) {
    f32 temp_f1;

    temp_f1 = fn_8000ED40(value);
    {
        s8 *lbl_8040A758_p = (s8 *)lbl_8040A758;
        (*(f32 *)(lbl_8040A758_p + (0x30))) = (f32) -temp_f1;
        (*(f32 *)(lbl_8040A758_p + (0x2C))) = temp_f1;
        (*(f32 *)(lbl_8040A758_p + (0x34))) = temp_f1;
    }
}

void fn_8011B020(f32 x)
{
    *(f32*)(lbl_8040A758 + 48) = x;
}

void fn_8011B02C(f32 x)
{
    *(f32*)(lbl_8040A758 + 52) = x;
}

void fn_8011B038(f32 x)
{
    *(f32*)(lbl_8040A758 + 56) = x;
}

void fn_8011B044(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[224] = a;
    }
}

void fn_8011B06C(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[204] = a;
    }
}

void fn_8011B094(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[205] = a;
    }
}

void fn_8011B0BC(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[206] = a;
    }
}

void fn_8011B0E4(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[207] = a;
    }
}

void fn_8011B10C(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[208] = a;
    }
}

void fn_8011B134(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[209] = a;
    }
}

void fn_8011B15C(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[220] = a;
    }
}

void fn_8011B184(s32 a)
{
    if (lbl_8040A764 != 0 && a > 0) {
        lbl_8040A75C[195] = a;
    }
}

void fn_8011B1A4(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[221] = a;
    }
}

void fn_8011B1CC(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[223] = a;
    }
}

void fn_8011B1F4(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[222] = a;
    }
}

void fn_8011B21C(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[201] = a;
    }
}

void fn_8011B244(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[202] = a;
    }
}

void fn_8011B26C(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[203] = a;
    }
}

void fn_8011B294(f32 value)
{
    if (lbl_8040A764 != 0) {
        *(f32 *)lbl_8040A75C = fn_8000ED40(value);
    }
}

void fn_8011B2C8(f32 x)
{
    if (lbl_8040A764 != 0 && x <= *(f32*)(lbl_8040A75C + 12)) {
        *(f32*)(lbl_8040A75C + 8) = x;
    }
}

void fn_8011B2F0(f32 x)
{
    if (lbl_8040A764 != 0 && x >= *(f32*)(lbl_8040A75C + 8)) {
        *(f32*)(lbl_8040A75C + 12) = x;
    }
}

void fn_8011B318(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 16) = x;
    }
}

void fn_8011B330(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 20) = x;
    }
}

void fn_8011B348(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 24) = x;
    }
}

void fn_8011B360(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 28) = x;
    }
}

void CC_air_gravity(f32 x)
{
    if (lbl_8040A764 != 0) {
        u8* p = lbl_8040A75C;
        *(f32*)(p + 32) = x;
        *(f32*)(p + 40) = x;
        *(f32*)(p + 44) = x;
    }
}

void CC_water_gravity(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 36) = x;
    }
}

void CC_lunge_gravity(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 40) = x;
    }
}

void CC_slam_gravity(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 44) = x;
    }
}

void CC_jump_speed(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 52) = x;
    }
}

void CC_jump_2_speed(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 64) = x;
    }
}

void CC_acceleration(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 76) = x;
    }
}

void CC_bsa_default_on(void)
{
    CutSceneFlagRecord *record = lbl_8040A760;

    if (record != NULL) {
        for (; record->key != 0; ++record) {
            record->flags |= 8;
        }
    }
}

void CC_bsa_default_off(void)
{
    CutSceneFlagRecord *record = lbl_8040A760;

    if (record != NULL) {
        for (; record->key != 0; ++record) {
            /* Preserve the retail ori/xori pair for clearing bit 3. */
            record->flags = (record->flags | 8) ^ 8;
        }
    }
}

void CC_streak_r(s32 a)
{
    u8* q = lbl_8040A75C + 197;
    if (lbl_8040A764 != 0) {
        if (a > 255) {
            a = 255;
        } else if (a < 0) {
            a = 0;
        }
        *q = a;
    }
}

void CC_streak_g(s32 a)
{
    u8* q = lbl_8040A75C + 198;
    if (lbl_8040A764 != 0) {
        if (a > 255) {
            a = 255;
        } else if (a < 0) {
            a = 0;
        }
        *q = a;
    }
}

void CC_streak_b(s32 a)
{
    u8* q = lbl_8040A75C + 199;
    if (lbl_8040A764 != 0) {
        if (a > 255) {
            a = 255;
        } else if (a < 0) {
            a = 0;
        }
        *q = a;
    }
}

void CC_streak_a(s32 a)
{
    u8* q = lbl_8040A75C + 200;
    if (lbl_8040A764 != 0) {
        if (a > 255) {
            a = 255;
        } else if (a < 0) {
            a = 0;
        }
        *q = a;
    }
}

void CC_streak_time(f32 x)
{
    if (lbl_8040A764 != 0 && x > lbl_801ABE3C[0]) {
        *(f32*)(lbl_8040A75C + 104) = x;
    }
}

void CC_hit_points(s32 a)
{
    if (lbl_8040A764 != 0) {
        if (a > 255) {
            a = 255;
        } else if (a < 0) {
            a = 0;
        }
        lbl_8040A75C[194] = a;
    }
}

void fn_8011B5D0(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 84) = x;
    }
}

void fn_8011B5E8(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 88) = x;
    }
}

void fn_8011B600(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 92) = x;
    }
}

void fn_8011B618(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[218] = a;
    }
}

void fn_8011B640(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[219] = a;
    }
}

void fn_8011B668(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[225] = a;
    }
}

void fn_8011B690(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[226] = a;
    }
}

void fn_8011B6B8(s32 a)
{
    if (lbl_8040A764 != 0 && a >= 0 && a <= 15) {
        lbl_8040A75C[227] = a;
    }
}

void fn_8011B6E0(f32 x)
{
    if (lbl_8040A764 != 0 && x > lbl_801ABE40[0]) {
        *(f32*)(lbl_8040A75C + 152) = x;
    }
}

void fn_8011B708(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x4);
}

void CC_jedi(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x8);
}

void fn_8011B730(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x10);
}

void fn_8011B744(void)
{
    *(s32*)(lbl_8040A758 + 4) = ((*(s32*)(lbl_8040A758 + 4) | 0x80000) | 0x10);
}

void fn_8011B75C(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x30);
}

void fn_8011B770(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x50);
}

void fn_8011B784(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x80);
}

void fn_8011B798(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x200000);
}

void fn_8011B7AC(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x400000);
}

void CC_zipup(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x1000000);
}

void CC_untargetable(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x800000);
}

void CC_sphere(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x1000);
}

void CC_orientate(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x100);
}

void fn_8011B810(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x200);
}

void CC_pod(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x20000);
}

void CC_complex_shadow(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x40000);
}

void CC_can_open_doors(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x400);
}

void CC_non_stick(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x800);
}

void CC_can_shoot_offscreen(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x2000);
}

void CC_big_vehicle(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x4000);
}

void fn_8011B89C(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x8000);
}

void CC_jetpack(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x10000);
}

void CC_headmovement2(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x100000);
}

void CC_gungan(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x2000000);
}

void CC_cannotbigjump(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x4000000);
}

void CC_no_offpath_respawn(void)
{
    *(s32*)(lbl_8040A758 + 4) = (*(s32*)(lbl_8040A758 + 4) | 0x8000000);
}

void fn_8011B914(void)
{
    if (lbl_8040A764 != 0) {
        lbl_8040A75C[229] = 0;
    }
}

void fn_8011B930(void)
{
    if (lbl_8040A764 != 0) {
        lbl_8040A75C[229] = 1;
    }
}

void fn_8011B94C(void)
{
    if (lbl_8040A764 != 0) {
        lbl_8040A75C[229] = 2;
    }
}

void fn_8011B968(void)
{
    if (lbl_8040A764 != 0) {
        lbl_8040A75C[229] = 3;
    }
}

void fn_8011B984(void)
{
    if (lbl_8040A764 != 0) {
        lbl_8040A75C[229] = 4;
    }
}

void fn_8011B9A0(void)
{
    if (lbl_8040A764 != 0) {
        lbl_8040A75C[229] = 5;
    }
}

void fn_8011B9BC(void)
{
    if (lbl_8040A764 != 0) {
        lbl_8040A75C[229] = 6;
    }
}

void fn_8011B9D8(void)
{
    if (lbl_8040A764 != 0) {
        lbl_8040A75C[229] = 7;
    }
}

void fn_8011B9F4(void)
{
    if (lbl_8040A764 != 0) {
        lbl_8040A75C[229] = 8;
    }
}

void fn_8011BA10(void)
{
    if (lbl_8040A764 != 0) {
        lbl_8040A75C[229] = 9;
    }
}

void fn_8011BA2C(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 96) = x;
    }
}

void fn_8011BA44(f32 x)
{
    if (lbl_8040A764 != 0 && x > lbl_801ABE44[0]) {
        *(f32*)(lbl_8040A75C + 148) = x;
    }
}

void CC_blobshadow_alpha(s32 a)
{
    if (lbl_8040A764 != 0) {
        if (a > 255) {
            a = 255;
        } else if (a < 0) {
            a = 0;
        }
        lbl_8040A75C[196] = a;
    }
}

void fn_8011BAA0(f32 x)
{
    if (lbl_8040A764 != 0) {
        if (x < lbl_801ABE48[0]) {
            x = lbl_801ABE48[0];
        }
        *(f32*)(lbl_8040A75C + 100) = x;
    }
}

void fn_8011BACC(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 112) = x * lbl_801ABE4C[0] / lbl_801ABE50[0];
    }
}

void fn_8011BAFC(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 116) = x * lbl_801ABE54[0] / lbl_801ABE58[0];
    }
}

void fn_8011BB2C(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 120) = x * lbl_801ABE5C[0] / lbl_801ABE60[0];
    }
}

void fn_8011BB5C(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 124) = x * lbl_801ABE64[0] / lbl_801ABE68[0];
    }
}

void fn_8011BB8C(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 128) = x * lbl_801ABE6C[0] / lbl_801ABE70[0];
    }
}

void fn_8011BBBC(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 132) = x;
    }
}

void fn_8011BBD4(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 136) = x;
    }
}

void fn_8011BBEC(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 140) = x;
    }
}

void fn_8011BC04(f32 x)
{
    if (lbl_8040A764 != 0) {
        *(f32*)(lbl_8040A75C + 144) = x;
    }
}

void fn_8011BC1C(f32 value)
{
  f32 temp_f1;
  s8 *new_var;
  temp_f1 = fn_8000ED40(value);
  new_var = (s8 *) lbl_8040A75C;
  *((f32 *) (((s8 *) lbl_8040A75C) + 0xB0)) = temp_f1;
  if ((*((f32 *) (new_var + 0xB4))) < temp_f1)
  {
    *((f32 *) (new_var + 0xB4)) = temp_f1;
  }
}

void fn_8011BC54(f32 x)
{
    if (x > *(f32*)(lbl_8040A75C + 176)) {
        *(f32*)(lbl_8040A75C + 176) = x;
    }
}

void CC_coinvalue(s32 arg0) {
    s32 var_r3;

    var_r3 = arg0;
    if ((s32) lbl_8040A764 != 0) {
        if (var_r3 > 0x2710) {
            var_r3 = 0x2710;
        } else if (var_r3 < 0) {
            var_r3 = 0;
        }
        (*(s16 *)((s8 *)(lbl_8040A75C) + (0xB8))) = (s16) ((var_r3 / 10) * 0xA);
    }
}

void fn_8011BCBC(u8 *text)
{
    if (lbl_8040A764 != 0) {
        CutSetQuotedNameId(text, (s16 *)(lbl_8040A75C + 0xBC));
    }
}

void fn_8011BD80(u8 *text)
{
    if (lbl_8040A764 != 0) {
        CutSetQuotedNameId(text, (s16 *)(lbl_8040A75C + 0xBE));
    }
}

void CSC_fpsec(f32 x)
{
    *(f32*)(lbl_8040A768 + 12) = x;
}

void CSC_lock_fog_on(void)
{
    *(s32*)(lbl_8040A768 + 60) = (*(s32*)(lbl_8040A768 + 60) | 0x20);
}

void CSC_lock_fog_off(void)
{
    if (*(s32*)(lbl_8040A768 + 60) & 32) {
        *(s32*)(lbl_8040A768 + 60) ^= 32;
    }
}

void CSC_no_fog(void)
{
    *(s32*)(lbl_8040A768 + 60) = (*(s32*)(lbl_8040A768 + 60) | 0x40);
}

void CSC_translate(void)
{
    *(s32*)(lbl_8040A768 + 60) = (*(s32*)(lbl_8040A768 + 60) | 0x8);
}

void CSC_draw_world(void)
{
    *(s32*)(lbl_8040A768 + 60) = (*(s32*)(lbl_8040A768 + 60) | 0x4);
}

void CSC_blobshadow_alpha(s32 a)
{
    if (a > 254) {
        a = 254;
    } else if (a < 0) {
        a = 0;
    }
    *(u8*)(lbl_8040A768 + 17) = a;
}

void CSC_blobshadow_fadenear(f32 x)
{
    if (x < lbl_801ABE74[0]) {
        x = lbl_801ABE74[0];
    }
    *(f32*)(lbl_8040A768 + 20) = x;
}

void CSC_blobshadow_fadefar(f32 x)
{
    if (x < lbl_801ABE78[0]) {
        x = lbl_801ABE78[0];
    }
    *(f32*)(lbl_8040A768 + 24) = x;
}

void CSC_reflect_range(f32 x)
{
    if (x < lbl_801ABE7C[0]) {
        x = lbl_801ABE7C[0];
    }
    *(f32*)(lbl_8040A768 + 28) = x;
}

void fn_8011BF44(s32 a)
{
    *(u8*)(lbl_8040A768 + 8) = a;
}

void fn_8011BF50(void)
{
    *(s32*)(lbl_8040A768 + 60) = (*(s32*)(lbl_8040A768 + 60) | 0x80);
}

void fn_8011BF64(void)
{
    *(s32*)(lbl_8040A768 + 60) = ((*(s32*)(lbl_8040A768 + 60) | 0x80) ^ 0x80);
}

void fn_8011BF7C(void)
{
    *(s32*)(lbl_8040A768 + 60) = (*(s32*)(lbl_8040A768 + 60) | 0x100);
}

void fn_8011BF90(void)
{
    *(s32*)(lbl_8040A768 + 60) = (*(s32*)(lbl_8040A768 + 60) | 0x200);
}

void fn_8011BFA4(void)
{
    *(s32*)(lbl_8040A768 + 60) = (*(s32*)(lbl_8040A768 + 60) | 0x1000);
}

void fn_8011BFB8(void)
{
    *(s32*)(lbl_8040A768 + 60) = (*(s32*)(lbl_8040A768 + 60) | 0x4000);
}

void fn_8011BFCC(void)
{
    *(s32*)(lbl_8040A768 + 60) = (*(s32*)(lbl_8040A768 + 60) | 0x400);
}

void fn_8011BFE0(void)
{
    *(s32*)(lbl_8040A768 + 60) = (*(s32*)(lbl_8040A768 + 60) | 0x2000);
}

void fn_8011BFF4(f32 value)
{
    f32 magnitude = fn_8000ED40(value);
    CutSceneController *controller = (CutSceneController *)lbl_8040A768;

    controller->value20 = magnitude;
    controller->flags |= 0x800;
}

void fn_8011C028(f32 value)
{
    f32 magnitude = fn_8000ED40(value);
    CutSceneController *controller = (CutSceneController *)lbl_8040A768;

    controller->value24 = magnitude;
    controller->flags |= 0x800;
}

void fn_8011C05C(f32 value)
{
    f32 magnitude = fn_8000ED40(value);
    CutSceneController *controller = (CutSceneController *)lbl_8040A768;

    controller->value28 = magnitude;
    controller->flags |= 0x800;
}

void fn_8011C090(u8 *text)
{
    u8 name[16];
    u8 *buffer;
    s32 length;
    u8 character;

    if (*text == '"') {
        ++text;
        length = 0;
        /* Keep ProDG's initial indexed read ahead of the buffer address. */
        asm("" : "+r"(length) : "r"(text));
        character = text[length];
        asm volatile("" : : "r"(character) : "r10");
        buffer = name;

        if (character != '"') {
            s32 limit = sizeof(name) - 1;
            do {
                if (!((u32)(character - 'a') <= 'z' - 'a' ||
                      (u32)(character - 'A') <= 'Z' - 'A' ||
                      (u32)(character - '0') <= '9' - '0' || character == '_')) {
                    break;
                }
                buffer[length] = text[length];
            } while (++length < limit && (character = text[length]) != '"');
        }
        buffer[length] = '\0';
        if (length > 0) {
            NuStrCpy((char *)((CutSceneController *)lbl_8040A768)->unk2C, (char *)name);
        }
    }
}

void fn_8011C13C(s32 arg0) {
    (*(s16 *)((s8 *)(lbl_8040A768) + (0xA))) = (s16) ((arg0 << 0x10) / 360);
}

extern float DEFAULTFRAMETIME asm("lbl_80408E98");
extern int NuStrLen(char *s);
extern instNUGCUTSCENE *instNuGCutSceneCreate(NUGCUTSCENE *scene, NUGSCENE *gscene, instNUTRIGGERSYS *trigger_sys,
    char *name, unsigned int *buffer, int background) asm("fn_8003A878");
extern NUGSCENE *things_scene asm("lbl_80408F60");
extern void NuGCutSceneFixUpExtra(NUGCUTSCENE *scene, void *gscene) asm("instNuGCutSceneCreate");
extern int DEBPAGE_CHARACTER asm("lbl_804098E4");
extern void NuGCutSceneFixUp(NUGCUTSCENE *scene, void *gscene, NUTRIGGERSYS *trigger_sys, int page);
extern void ConfigureCutScene(void *scene, int cut, void *inst, char *path, unsigned int *memory, unsigned int *limit);
extern void NuStrCat(char *dst, char *src);
extern int NuStrCpy_(char *out, char *in) asm("NuStrCpy");
extern NUGCUTSCENE *NuGCutSceneLoad(char *name, unsigned int *buffer, unsigned int *end,
    int streamed) asm("fn_8003A244");
extern CUTDATA CutData[] asm("lbl_801DF4E0");
extern int FreePlay asm("lbl_804091F8");

void CUT_Load(worldinfo_s *world, int cut) {
    char path[256];
    CUTDATA *data;
    CUTINFO *info;

    if (FreePlay && !(world->level_data->flags & LEVELFLAG_STATUS) && (CutData[cut].flags & CUTDATA_STOP_GAME)) {
        return;
    }
    if (world->ncutscenes < LEVEL_CUTSCENES) {
        data = &CutData[cut];
        info = &world->cutscenes[world->ncutscenes];
        NuStrCpy_(path, data->file);
        NuStrCat(path, ".cc2");
        world->memory_pos = ALIGN64(world->memory_pos);
        info->file = NuGCutSceneLoad(path, &world->memory_pos, &world->memory_end, 0);
        if (!info->file) {
            NuStrCpy_(path, data->file);
            NuStrCat(path, ".cct");
            info->file = NuGCutSceneLoad(path, &world->memory_pos, &world->memory_end, 0);
        }
        if (info->file) {
            world->memory_pos = ALIGN16(world->memory_pos);
            NuStrCpy_(path, data->file);
            NuStrCat(path, ".txt");
            ConfigureCutScene(world, cut, info, path, &world->memory_pos, &world->memory_end);
            info->render_group = data->render_group;
            NuGCutSceneFixUp(info->file, world->scene, 0,
                (data->flags & CUTDATA_LEVEL_DEBRIS) ? world->debris_page : DEBPAGE_CHARACTER);
            NuGCutSceneFixUpExtra(info->file, things_scene);
            info->instance = instNuGCutSceneCreate(info->file, 0, 0,
                data->file + ((NuStrLen(data->file) - 16 > 0) ? NuStrLen(data->file) - 16 : 0), &world->memory_pos, 0);
            if (info->instance) {
                world->memory_pos = ALIGN16(world->memory_pos);
                info->info = data;
                info->fps = data->fps;
                info->instance->rate = info->fps * DEFAULTFRAMETIME;
                world->cutscene_ix[cut] = world->ncutscenes;
            }
            info->cut = cut;
            world->ncutscenes++;
        }
    }
}

/* Retail .rodata 0x801AC9B4..0x801ACA24 (stripped/unmatched pool). */
static const u32 unk_801AC9B4[28] = {
    0x6E67635F, 0x6F626A2F, 0x2E2E2F63, 0x75742E63, 0, 0x4355545F, 0x46696E64, 0x43686172,
    0x61637465, 0x72733A20, 0x63616E6E, 0x6F742066, 0x69787570, 0x20637574, 0x7363656E, 0x65206368,
    0x61726163, 0x74657220, 0x3C25733E, 0, 0, 0x3F800000, 0x42700000, 0x49F42400,
    0x42C60000, 0x43300000, 0x80000000, 0x40A00000,
};

void *FindCutChar(void *scene, const char *name, s32 useCharacterTable)
{
    if (useCharacterTable) {
        /* Integer address arithmetic preserves the retail index-first byte load. */
        u32 indices = (u32)lbl_804093E8;
        if (indices != 0) {
            s32 i = 0;
            while (*(u8 *)(i * sizeof(CutCharacterIndex) + indices) != 255 && i < 64) {
                u8 type = *(u8 *)(i * sizeof(CutCharacterIndex) + indices);
                if (NuStrICmp((char *)name, lbl_80408DF0->types[type].named.name) == 0) {
                    return &lbl_80408DF0->instances[i];
                }
                ++i;
                indices = (u32)lbl_804093E8;
            }
        }
    } else {
        s32 offset = 0;
        CutScenePlayer **playerSlot = gPlayer1Pointer;
        CutScenePlayer **base = playerSlot;
        CutScenePlayer **last = playerSlot + 7;
        do {
            CutScenePlayer *player = *playerSlot++;
            if (player != NULL && player->state < 0 &&
                NuStrICmp(player->named->name, (char *)name) == 0) {
                return *(CutScenePlayer **)((u8 *)base + offset);
            }
            offset += sizeof(*base);
        } while ((s32)playerSlot <= (s32)last);
    }
    return NULL;
}

void CUT_RigidPostRender(void *arg0, void *arg1, struct numtx_s *arg2)
{
    f32 floorY = 2000000.0f;

    if (*(u8 *)((s8 *)arg0 + 0x58) & 0x10) {
        struct nuvec_s *pos = (struct nuvec_s *)&arg2->_30;
        if (fn_8000CD08(pos, lbl_803E0188, 0) < lbl_8040A790) {
            floorY = fn_8005A470(pos, -1, 0.0f, 5.0f);
            if (floorY != 2000000.0f) {
                u32 mat = fn_8005A5B0();
                if (mat <= 0x1EU && lbl_801DCA34[mat].reflect) {
                    struct numtx_s mtx = *arg2;
                    void *special = NULL;
                    s32 i = 2;

                    mtx._31 = floorY - (mtx._31 - floorY);
                    mtx._01 = -mtx._01;
                    mtx._11 = -mtx._11;
                    mtx._21 = -mtx._21;
                    do {
                        if (((CutReflectState *)lbl_80409410)->specials[i + 40].active != 0 &&
                            NuStrICmp(NuSpecialGetName(arg1), lbl_801D5AA0[i].name) == 0) {
                            special = &((CutReflectState *)lbl_80409410)->specials[i + 40];
                        } else {
                            i++;
                        }
                        if (special != NULL) {
                            break;
                        }
                    } while (i < 42);
                    if (special == NULL) {
                        special = arg1;
                    }
                    fn_8001AF60(0);
                    NuSpecialDrawAt(special, &mtx);
                    fn_8001AF70();
                }
            }
        }
    }
}

const char str_Path_CutDir[] __attribute__((section(".rodata"))) = "cut\\";

void ResetCutScenes(void)
{
    s32 slotIndex = 0;
    CutSceneSlot *slot = ((CutSceneState *)lbl_80409410)->slots;

    do {
        CutSceneFixupOwner *owner = slot->owner;
        if (owner != NULL) {
            CutSceneFixups *fixups = owner->fixups;
            CutCharacters *characters = slot->scene->characters;
            if (characters != NULL && fixups != NULL) {
                s32 i = 0;
                if (i < characters->count) {
                    void *empty = NULL;
                    s32 fixupOffset = 0;
                    s32 characterOffset = 0;
                    do {
                        CutSceneFixupEntry *entries = fixups->entries;
                        CutSceneFixupEntry *fixup = (CutSceneFixupEntry *)((u8 *)entries + fixupOffset);
                        CutCharacter *character = (CutCharacter *)((u8 *)characters->entries + characterOffset);
                        if (fixup->value.marker == 1) {
                            if (fixup->flags & 2) {
                                fixup->value.instance = empty;
                            } else {
                                fixup->value.instance = FindCutChar(lbl_80409410, character->name, 0);
                            }
                            character->instance = fixup->value.instance;
                        }
                        i++;
                        fixupOffset += sizeof(CutSceneFixupEntry);
                        characterOffset += sizeof(CutCharacter);
                    } while (i < characters->count);
                }
            }
        }
        slotIndex++;
        slot++;
    } while (slotIndex <= 7);

    lbl_8040AFB4 = 0;
    lbl_8040A770 = 0;
    lbl_8040B25C = -1;
    lbl_8040993C = 0.0f;
    if (lbl_80409158 != 0) {
        CutSceneState *state = lbl_80409410;
        s8 sceneIndex = *(s8 *)(state->entry + 0x40);

        if (sceneIndex != -1 && state->indices[sceneIndex] != -1 &&
            lbl_80408EF0 == 0 && lbl_80408EEC == 0 && lbl_803EACC4[sceneIndex] == 0) {
            StartCutScene(sceneIndex);
            if (!(*(s32 *)(((CutSceneState *)lbl_80409410)->entry + 4) & 0x4000)) {
                lbl_8040993C = 1.0f;
            }
        }
    }
    lbl_80409940 = -1;
    lbl_8040B260 = -1;
    lbl_80409944 = 0;
}

void SetStopCutFlags(u8 *scene)
{
    s32 flag2;
    u8 *header;

    header = CutSceneGetHeader(scene);
    lbl_8040AFAC = 1;
    flag2 = *(s32 *)(header + 0x3C) & 2;
    lbl_8040AFB0 = scene;
    if (flag2 != 0) {
        lbl_8040AFE0 = 1;
    } else {
        lbl_8040AFE0 = 0;
    }
    lbl_8040AFEC = CutSceneReadFlag(scene, 4);
    lbl_8040B264 = CutSceneReadFlag(scene, 8);
    lbl_8040B268 = CutSceneReadFlag(scene, 0x20);
    lbl_8040B26C = CutSceneReadFlag(scene, 0x40);
    header = CutSceneGetHeader(scene);
    lbl_8040B270 = *(s8 *)(header + 0x10);
    fn_8006497C(*(s8 *)(scene + 0x10));
    if (*(s16 *)(CutSceneGetHeader(scene) + 4) != -1) {
        lbl_8040B274 = 1;
    } else {
        lbl_8040B274 = 0;
    }
}

extern int BurnoutSnap asm("lbl_8040B0AC");
extern CUTINFO *CutStopInfo asm("lbl_8040AFB0");
extern instNUGCUTSCENE *ForceCutInstEnd asm("lbl_8040A774");
extern int CUTFOGSETTINGS asm("lbl_8040B270");
extern int CUTNOFOG asm("lbl_8040B26C");
extern int CUTLOCKFOG asm("lbl_8040B268");
extern int PlaySfx(char *name, NUVEC *position) asm("fn_8006DCD4");
extern int nextgrab_resetcutborders asm("lbl_80408ECC");
extern float FadeSpeed asm("lbl_80408F04");
extern int grab_screen_image asm("lbl_80408F2C");
extern int NextFadeUp_Wipe asm("lbl_80408F14");
extern float Fade asm("lbl_80408F00");
extern void GoThroughDoor(DOOR_s *door, int grab);
extern worldinfo_s *WORLD asm("lbl_80409410");
extern DOOR_s *FindDoor(worldinfo_s *world, char *name);
extern int GameMode asm("lbl_8040AFF4");
extern int new_mode asm("lbl_8040913C");
extern int newcutscene asm("lbl_80409940");
extern int newlevel_resumecutaudio asm("lbl_8040995C");
extern void NuSoundUpdate(void) asm("fn_80044D4C");
extern void PauseGameCut(void);
extern int cut_waiting_for_new_level asm("lbl_80409944");
extern volatile int waiting_for_level asm("lbl_8040AF64");
extern int NextFadeUp_Snap asm("lbl_80408F18");
extern int new_level asm("lbl_804093B0");
extern void CompleteLevel(void);
extern int finishloop_pause asm("lbl_80408ED0");
extern LEVELDATA LData[LEVEL_COUNT] asm("lbl_801D68E0");
extern unsigned char LevFlag[] asm("lbl_8040B060");
extern unsigned int texanimbits asm("lbl_80408EFC");
extern void FindPlayerAndSetWeapon(int kind, int out);
extern int instNuGCutSceneIsFinished(instNUGCUTSCENE *inst);
extern int CUTSKIPLOCK asm("lbl_8040B238");
extern void instNuGCutSceneEnd(instNUGCUTSCENE *inst) asm("NuAnimDataFixPtrs");
extern GameObject_s *Player[MAX_PLAYERS] asm("gPlayer1Pointer");
extern NUVEC StampPos[] asm("lbl_801DF4BC");
extern int PlaySfxById(int sfx, NUVEC *position) asm("fn_8006DE5C");
extern int GetSfxId(char *name) asm("PauseMenu_HandleEntry1");
extern float STAMPSFXTIME2 asm("lbl_80409964");
extern float STAMPSFXTIME1 asm("lbl_80409960");
extern int FactoryBConveyor asm("lbl_8040B18C");
extern float FactoryBConveyorStopFrameStoppedAt asm("lbl_8040B198");
extern float FactoryBConveyorStopFrame asm("lbl_804092BC");
extern void NuGCutSceneSysUpdate(int paused, int quit, float time);
extern int ACTIVECUTCOUNT asm("lbl_80409938");
extern GameCamera GameCam asm("MenuHeader");
extern void NewGameCameraShake(GameCamera *camera, float amount, float time, float speed);
extern int qrand(void);
extern void NewRumbleAllPlayers(float amount, float buzz);
extern float PodAvalanchePeakDist asm("lbl_8040994C");
extern NUVEC PodAvalanchePeakPos asm("lbl_801DF474");
extern float NuVecDist_(NUVEC *a, NUVEC *b, NUVEC *delta) asm("NuVecDist");
extern float PodAvalanchePeakFrame asm("lbl_80409948");
extern float NuFabs(float x) asm("fn_8000ED40");
extern void instNuGCutScenePause_(instNUGCUTSCENE *inst, int on) asm("instNuGCutScenePause");
extern int cutaudiopaused asm("lbl_8040A770");
extern int CutSceneWaiting asm("lbl_8040AFB4");
extern float FRAMETIME asm("lbl_80408E9C");
extern int PlayingCutMusic(void) asm("fn_8006CECC");
extern int NOMUSIC asm("lbl_804086EC");
extern int NOSOUND asm("lbl_804086E8");
extern void DebrisSetRenderGroup(int group) asm("fn_8006497C");
extern int CUTCAMONLY asm("lbl_8040B09C");
extern int CutFrame asm("lbl_8040A76C");
extern void SetStopCutFlags_(CUTINFO *info) asm("SetStopCutFlags");
extern int CUTCAM asm("lbl_8040AF9C");
extern int old_CUTCAM asm("lbl_8040B260");
extern int CUTTRANSLATE asm("lbl_8040B264");
extern int CUTFADEMUSIC asm("lbl_8040B274");
extern int CUTDRAWWORLD asm("lbl_8040AFEC");
extern int CUTSTOPDRAW asm("lbl_8040AFE0");
extern int CUTSTOPGAME asm("lbl_8040AFAC");
extern int GAMEDEMO asm("lbl_80408FE0");

static inline int CutSkippable_(CUTINFO *info) {
    if (Fade != FADE_NONE) {
        return 0;
    }
    if (!info) {
        return 0;
    }
    if (CutStopInfo == info && CutSceneWaiting && cutaudiopaused) {
        return 0;
    }
    if (GAMEDEMO) {
        return 0;
    }
    if (CUTSKIPLOCK) {
        return 0;
    }
    return 0;
}

void UpdateCutScenes(int paused) {
    CUTINFO *old = CutStopInfo;
    instNUGCUTSCENE *conveyor = 0;
    instNUGCUTSCENE *inst = 0;
    CUTINFO *info;
    float start = 0.0f;
    int stamp = 0;
    float shake;
    float distance;
    void *door;
    int i;
    int j;
    int id;
    int n;
    LEVELDATA *level;

    ForceCutInstEnd = 0;
    CUTSTOPGAME = 0;
    CUTCAMONLY = 0;
    CutStopInfo = 0;
    CUTSTOPDRAW = 0;
    CUTDRAWWORLD = 0;
    CUTFADEMUSIC = 0;
    CUTTRANSLATE = 0;
    old_CUTCAM = CUTCAM;
    CUTCAM = 0;
    CUTLOCKFOG = 0;
    CUTNOFOG = 0;
    CUTFOGSETTINGS = -1;
    CUTSKIPLOCK = 0;

    info = WORLD->cutscenes;
    for (i = 0; i < LEVEL_CUTSCENES; i++, info++) {
        if (info->instance && (info->instance->flags & INSTNUGCUT_PLAYING)) {
            if (info->info->flags & CUTDATA_STOP_GAME) {
                SetStopCutFlags_(info);
                CutFrame++;
                goto found;
            }
            if (info->info->flags & CUTDATA_CAM_ONLY) {
                CUTCAMONLY = 1;
            }
        }
    }
    i = -1;
    DebrisSetRenderGroup(1);
found:
    ACTIVECUTCOUNT = 0;

    info = WORLD->cutscenes;
    for (j = 0; j < LEVEL_CUTSCENES; j++, info++) {
        if (info->instance && (info->instance->flags & INSTNUGCUT_PLAYING)) {
            info->last_frame = info->instance->current_frame;
            if (i != -1 && j != i) {
                info->instance->rate = 0.0f;
                instNuGCutScenePause_(WORLD->cutscenes[j].instance, 1);
            } else {
                if (!NOSOUND && !NOMUSIC && j == i && info->info->music != -1 && info->instance->rate == 0.0f
                    && cutaudiopaused && !PlayingCutMusic()) {
                    info->instance->rate = 0.0f;
                    CutSceneWaiting = 1;
                } else {
                    info->instance->rate = info->fps * FRAMETIME;
                    if (j == i && CutSceneWaiting) {
                        CutSceneWaiting = 0;
                        cutaudiopaused = 0;
                    }
                }
                instNuGCutScenePause_(WORLD->cutscenes[j].instance, 0);

                switch (WORLD->cutscenes[j].cut) {
                case CUT_EP1_DARTHMAUL_OUTRO:
                    if (!(texanimbits & TEXANIM_SIGNAL(1)) && info->instance->current_frame >= 1082.0f) {
                        texanimbits |= TEXANIM_SIGNAL(1);
                    }
                    break;
                case CUT_EP2_DROIDFACTORY_CONVEYOR:
                    stamp = 1;
                    inst = info->instance;
                    start = inst->current_frame;
                    switch (FactoryBConveyor) {
                    case CONVEYOR_STOPS:
                        if (inst->current_frame < FactoryBConveyorStopFrame) {
                            conveyor = inst;
                        }
                        break;
                    case CONVEYOR_STOPPED:
                        inst->current_frame = FactoryBConveyorStopFrameStoppedAt;
                        info->instance->rate = 0.0f;
                        break;
                    }
                    break;
                case CUT_EP3_KASHYYYK_ORDER66:
                    if (!(texanimbits & TEXANIM_SIGNAL(2)) && info->instance->current_frame >= 68.0f) {
                        texanimbits |= TEXANIM_SIGNAL(2);
                    }
                    break;
                case CUT_EP3_RUINOFTHEJEDI_OUTRO:
                    if (!(texanimbits & TEXANIM_SIGNAL(3)) && info->instance->current_frame >= 149.0f) {
                        texanimbits |= TEXANIM_SIGNAL(3);
                    }
                    if (!(texanimbits & TEXANIM_SIGNAL(4)) && info->instance->current_frame >= 338.0f) {
                        texanimbits |= TEXANIM_SIGNAL(4);
                    }
                    break;
                case CUT_EP1_PODRACE_AVALANCHE:
                    shake = PodAvalanchePeakFrame - info->instance->current_frame;
                    if (shake < -(PodAvalanchePeakFrame - 1.0f)) {
                        shake = -(PodAvalanchePeakFrame - 1.0f);
                    }
                    shake = 1.0f - NuFabs(shake) / (PodAvalanchePeakFrame - 1.0f);
                    distance = NuVecDist_(&GameCam.pos, &PodAvalanchePeakPos, 0);
                    if (distance < PodAvalanchePeakDist) {
                        shake *= 1.0f - distance / PodAvalanchePeakDist;
                    }
                    NewRumbleAllPlayers((qrand() * (1.0f / 65535.0f)) * shake, 0.0f);
                    NewGameCameraShake(&GameCam, shake + shake, 0.1f, 1.25f);
                    break;
                case CUT_EP3_EPISODE_OUTRO1:
                    if (!(texanimbits & TEXANIM_SIGNAL(1)) && info->instance->current_frame >= 398.0f) {
                        texanimbits |= TEXANIM_SIGNAL(1);
                    }
                    break;
                case CUT_EP2_DROIDFACTORY_INTRO2:
                    if (!(texanimbits & TEXANIM_SIGNAL(4)) && info->instance->current_frame >= 271.0f) {
                        texanimbits |= TEXANIM_SIGNAL(4);
                    }
                    break;
                }
            }
            ACTIVECUTCOUNT++;
        }
    }
    NuGCutSceneSysUpdate(paused, 0, 1.0f);

    if (conveyor && conveyor->current_frame >= FactoryBConveyorStopFrame) {
        FactoryBConveyor = CONVEYOR_STOPPED;
        FactoryBConveyorStopFrameStoppedAt = conveyor->current_frame;
    }
    if (stamp && FactoryBConveyor != CONVEYOR_STOPPED) {
        if (start < STAMPSFXTIME1 && inst->current_frame >= STAMPSFXTIME1) {
            id = GetSfxId("Fac_StampHydros");
        } else if (start < STAMPSFXTIME2 && inst->current_frame >= STAMPSFXTIME2) {
            id = GetSfxId("Fac_StampImpacts");
        } else {
            id = -1;
        }
        if (id != -1) {
            for (j = 0; j < 3; j++) {
                PlaySfxById(id, &StampPos[j]);
            }
        }
    }

    if (i != -1) {
        info = &WORLD->cutscenes[i];
        if (Player[0] && Player[0]->api.is_player && (Player[0]->packet->controller->pressed & PAD_TRIANGLE)) {
            j = 1;
        } else if (Player[1] && Player[1]->api.is_player && (Player[1]->packet->controller->pressed & PAD_TRIANGLE)) {
            j = 1;
        } else {
            j = 0;
        }
        if (j && CutSkippable_(info)) {
            instNuGCutSceneEnd(info->instance);
            CUTSKIPLOCK = 1;
        }
        if (instNuGCutSceneIsFinished(info->instance)) {

            switch (info->cut) {
            case CUT_EP1_FAILEDNEG_INTRO3:
                FindPlayerAndSetWeapon(CHAR_QUIGONJINN, 1);
                FindPlayerAndSetWeapon(CHAR_OBIWANKENOBI, 1);
                break;
            case CUT_EP1_DARTHMAUL_OUTRO:
                texanimbits &= ~TEXANIM_SIGNAL(1);
                break;
            case CUT_EP2_JANGO_INTRO:
                FindPlayerAndSetWeapon(CHAR_OBIWANKENOBI_JEDIMASTER, 1);
                break;
            case CUT_EP3_KASHYYYK_ORDER66:
                texanimbits &= ~TEXANIM_SIGNAL(2);
                break;
            case CUT_EP3_RUINOFTHEJEDI_OUTRO:
                texanimbits &= ~TEXANIM_SIGNAL(3);
                texanimbits &= ~TEXANIM_SIGNAL(4);
                break;
            case CUT_EP1_PODRACE_TUSKENRAIDERS:
            case CUT_EP3_CRUISER_INTRO:
                LevFlag[0] = 1;
                break;
            case CUT_EP3_EPISODE_OUTRO1:
                texanimbits |= TEXANIM_SIGNAL(1);
                break;
            case CUT_EP2_DROIDFACTORY_INTRO2:
                texanimbits |= TEXANIM_SIGNAL(4);
                break;
            case CUT_EP2_GUNSHIPCAVALRY_MINIDEATHSTAR:
                LevFlag[3] = 1;
                break;
            }

            j = info->info->next_level;
            if (j != -1) {
                level = &LData[j];
                if (level->area == AREA_MAP) {
                    if (WORLD->area_data && (WORLD->area_data->flags & AREAFLAG_ENDING)) {
                        grab_screen_image = 1;
                        new_level = LEVEL_CREDITS;
                        NextFadeUp_Wipe = 1;
                        finishloop_pause = 1;
                    } else {
                        CompleteLevel();
                    }
                } else {
                    new_level = j;
                }
                grab_screen_image = 1;
                if (info->info->flags & CUTDATA_SNAP_OUT) {
                    NextFadeUp_Snap = 1;
                }
                if (waiting_for_level != -1) {
                    cut_waiting_for_new_level = 1;
                    PauseGameCut();
                    NuSoundUpdate();
                    newlevel_resumecutaudio = 1;
                }
            } else {
                n = info->info->next_cut;
                if (n != -1) {
                    if (n >= 0 && n < NCUTS && WORLD->cutscene_ix[n] != -1) {
                        newcutscene = n;
                    }
                }
                if (info->info->flags & CUTDATA_NEW_MODE) {
                    grab_screen_image = 1;
                    new_mode = GameMode;
                } else if (info->info->door[0]) {
                    door = FindDoor(WORLD, info->info->door);
                    if (door) {
                        GoThroughDoor(door, 1);
                    }
                } else if (info->info->flags & CUTDATA_WIPE_OUT) {
                    Fade = 1.0f;
                    NextFadeUp_Wipe = 1;
                    grab_screen_image = 2;
                    FadeSpeed = -1.0f;
                    nextgrab_resetcutborders = 1;
                    PlaySfx("WipeScreen", 0);
                }
            }
            CUTLOCKFOG = 0;
            CUTNOFOG = 0;
            CUTFOGSETTINGS = -1;
            ForceCutInstEnd = info->instance;
            info->instance->flags |= INSTNUGCUT_PLAYING;
        }
    }
    if (old && !CutStopInfo) {
        BurnoutSnap = 1;
    }
}

/* Retail .rodata 0x801ACAAC..0x801ACAB4 (stripped/unmatched pool). */
static const u32 unk_801ACAAC[2] __attribute__((section(".rodata"))) = { 0x3F800000, 0 };

void UpdateCutBorders(void) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f12;

    if ((((s32) lbl_8040AFAC != 0) && !((*(s32 *)((s8 *)((*(void **)((s8 *)(lbl_80409410) + (0x1A8)))) + (4))) & 0x4000)) || (((s32) (*(s32 *)((s8 *)(lbl_80409410) + (0x19C))) != 3) && (((s8) lbl_803E028C[0] == 5) || (((s8) lbl_803E028C[0] == 2) && ((s32) lbl_8040B08C != 0))))) {
        var_f12 = lbl_801ACAAC[0];
    } else {
        var_f12 = lbl_801ACAB0[0];
    }
    if (lbl_8040993C > var_f12) {
        temp_f0 = lbl_8040993C - (2.0f * lbl_80408E9C);
        lbl_8040993C = temp_f0;
        if (temp_f0 < var_f12) {
            lbl_8040993C = var_f12;
        }
    } else if (lbl_8040993C < var_f12) {
        temp_f0_2 = lbl_8040993C + (2.0f * lbl_80408E9C);
        lbl_8040993C = temp_f0_2;
        if (temp_f0_2 > var_f12) {
            lbl_8040993C = var_f12;
        }
    }
}

void NuGCutSceneSysRender(s32);
void fn_8002933C(void *);
s32 fn_80043328();
s32 fn_80043D8C();
void edobjRenderObjects(void *);
void SetLevelLights(void);
extern s32 lbl_8040912C;
extern u8 lbl_8040A778;
extern f32 lbl_8040A77C;
extern f32 lbl_8040A780;
extern f32 lbl_8040A784;
extern f32 lbl_8040A788;
extern f32 lbl_8040A78C;
extern f32 lbl_8040A790;
extern s32 lbl_8040AFEC;

void DrawCutScenes(void)
{
    if (lbl_80409938 > 0) {
        SetLevelLights();
        if (lbl_8040B25C != -1) {
            lbl_8040A778 = lbl_801DF4E0[lbl_8040B25C].unk11;
            lbl_8040A77C = lbl_801DF4E0[lbl_8040B25C].unk14;
            lbl_8040A784 = lbl_801DF4E0[lbl_8040B25C].unk18;
            lbl_8040A78C = lbl_801DF4E0[lbl_8040B25C].unk1C;
        } else {
            struct { u8 pad0[0x80]; f32 x; f32 y; f32 z; } *p;
            lbl_8040A778 = *(u8 *)(*(u8 **)((u8 *)lbl_80409410 + 0x1A8) + 0x42);
            p = *(void **)((u8 *)lbl_80409410 + 0x1A8);
            lbl_8040A77C = p->x;
            lbl_8040A784 = p->y;
            lbl_8040A78C = p->z;
        }
        lbl_8040A790 = lbl_8040A78C * lbl_8040A78C;
        lbl_8040A780 = lbl_8040A77C * lbl_8040A77C;
        lbl_8040A788 = lbl_8040A784 * lbl_8040A784;
        NuGCutSceneSysRender(lbl_8040912C);
        if (lbl_8040AFEC != 0 && *(void **)((u8 *)lbl_80409410 + 0x1C0) != NULL) {
            SetLevelLights();
            fn_8002933C(*(void **)((u8 *)lbl_80409410 + 0x1C0));
            fn_80043D8C(*(void **)((u8 *)lbl_80409410 + 0x1C0));
            fn_80043328(*(void **)((u8 *)lbl_80409410 + 0x1C0));
            edobjRenderObjects(*(void **)((u8 *)lbl_80409410 + 0x1C0));
        }
    }
}

s32 StartCutScene(s32 arg0)
{
    struct nuvec_s pos;
    struct numtx_s mtx;
    s32 result = 0;

    if (arg0 != -1) {
        CutSceneState *state = (CutSceneState *)lbl_80409410;
        s32 slotIdx = state->indices[arg0];
        if (slotIdx != -1) {
            CutSceneSlot *slot = &state->slots[slotIdx];
            if (slot->owner != NULL) {
                CutScenePathEntry *entry;
                u16 rot;
                struct nuvec_s *vec;

                fn_8003AD00((gcut_instance_view *)slot->owner);
                entry = (CutScenePathEntry *)slot->pathEntry;
                if (*(u16 *)((s8 *)entry + 0xA) != 0) {
                    fn_8000DDD0(&mtx, *(u16 *)((s8 *)entry + 0xA));
                    instNuGCutSceneSetEndCallback(slot->owner, &mtx);
                } else if (arg0 == 0x1E || arg0 == 0x1F) {
                    s32 level = ((CutSceneState *)lbl_80409410)->unk198;
                    if (level == 0x1D) {
                        rot = (u16)((lbl_80409950 << 16) / 360);
                        vec = lbl_801DF480;
                    } else if (level == 0x1B) {
                        rot = (u16)((lbl_80409952 << 16) / 360);
                        vec = lbl_801DF48C;
                    } else {
                        rot = (u16)((lbl_80409954 << 16) / 360);
                        vec = lbl_801DF498;
                    }
                    goto apply_mtx;
                } else if (arg0 == 0x3A) {
                    if (((CutSceneState *)lbl_80409410)->unk198 == 0x4C) {
                        rot = (u16)((lbl_80409956 << 16) / 360);
                        vec = lbl_801DF4A4;
                    } else {
                        rot = (u16)((lbl_80409958 << 16) / 360);
                        vec = lbl_801DF4B0;
                    }
                apply_mtx:
                    fn_8000DDD0(&mtx, rot);
                    NuMtxTranslate(&mtx, vec);
                    instNuGCutSceneSetEndCallback(slot->owner, &mtx);
                } else if (entry->unk3C & 8) {
                    pos.z = 0.0f;
                    pos.x = 0.0f;
                    pos.y = (f32)slotIdx * 100.0f + 1000.0f;
                    instNuGCutSceneSetPos(slot->owner, &pos);
                }

                slot->owner->unk98 = slot->unkC * lbl_80408E9C;
                fn_8003AEA4(slot->owner);
                if (((CutScenePathEntry *)slot->pathEntry)->unk3C & 0x2000) {
                    *(s32 *)((s8 *)slot->owner + 0x88) |= 0x10000000;
                } else {
                    *(s32 *)((s8 *)slot->owner + 0x88) &= ~0x10000000;
                }

                entry = (CutScenePathEntry *)slot->pathEntry;
                if (*(s16 *)((s8 *)entry + 4) != -1) {
                    s32 kind = (*(u16 *)((s8 *)entry + 6) != 0) ? 0xD : 0xB;
                    fn_8006CF50(*(s16 *)((s8 *)entry + 4), kind, slot->owner);
                    slot->owner->unk98 = 0.0f;
                    if (((CutScenePathEntry *)slot->pathEntry)->unk3C & 1) {
                        lbl_8040AFB4 = 1;
                        fn_8006DEE4(0);
                        lbl_8040A770 = 1;
                    } else {
                        lbl_8040A770 = 0;
                    }
                } else {
                    fn_8006DEE4(0);
                    SetLinkedCutSceneMusic(slot->owner, (*(u16 *)((s8 *)slot->pathEntry + 6) != 0) ? 0xD : 0xB);
                    slot->owner->unk98 = slot->unkC * lbl_80408E9C;
                    if (((CutScenePathEntry *)slot->pathEntry)->unk3C & 1) {
                        lbl_8040AFB4 = 0;
                        lbl_8040A770 = 0;
                    }
                }

                if (((CutScenePathEntry *)slot->pathEntry)->unk3C & 1) {
                    s32 i;
                    ResetPanelPositions();
                    lbl_8040A76C = 0;
                    if (lbl_803ED44C[arg0] < 0xFF) {
                        lbl_803ED44C[arg0]++;
                    }
                    if (lbl_803EACC4[arg0] < 0xFF) {
                        lbl_803EACC4[arg0]++;
                    }
                    for (i = 0; i < ((CutSceneState *)lbl_80409410)->instanceCount; i++) {
                        CutSceneState *st = (CutSceneState *)lbl_80409410;
                        CutSceneFixupOwner *own = st->slots[i].owner;
                        if (*(s32 *)((s8 *)own + 0x88) & 0x40000000) {
                            if (i != slotIdx && own != NULL &&
                                (((CutScenePathEntry *)st->slots[i].pathEntry)->unk3C & 1)) {
                                own->unk98 = 0.0f;
                                fn_8003ABC4(st->slots[i].owner);
                            } else {
                                ((CutSceneState *)lbl_80409410)->slots[i].owner->unk98 = 0.0f;
                                instNuGCutScenePause(((CutSceneState *)lbl_80409410)->slots[i].owner, 1);
                            }
                        }
                    }
                    SetStopCutFlags((u8 *)slot);
                    lbl_80409938 = 1;
                    lbl_8040993C = 1.0f;
                    if (((CutScenePathEntry *)slot->pathEntry)->unk3C & 0x20) {
                        lbl_8040B268 = 1;
                    } else {
                        lbl_8040B268 = 0;
                    }
                    lbl_8040B25C = arg0;
                    lbl_80409944 = 0;
                }

                result = 1;
                switch (arg0) {
                case 5:
                    fn_8006DCD4("SaberOn", 0);
                    break;
                case 0x50:
                    lbl_80408EFC &= ~4;
                    break;
                case 0x45:
                    if (NuSpecialExists(lbl_803EAD24) != 0) {
                        NuSpecialSetVisibility(lbl_803EAD24, 0);
                    }
                    break;
                case 0x54:
                    lbl_80408EFC &= ~0x18;
                    break;
                case 0x5B:
                case 37:
                    lbl_80408EFC &= ~2;
                    break;
                case 49:
                    lbl_80408EFC &= ~0x10;
                    break;
                case 0x3B:
                    if (NuSpecialExists(lbl_803EAE20) != 0) {
                        NuSpecialSetVisibility(lbl_803EAE20, 0);
                    }
                    SetObstacleVisibility(lbl_803EAE44[0], 0);
                    break;
                }
            }
        }
    }
    return result;
}

/* Retail .rodata 0x801ACAD4..0x801ACAF8 (stripped/unmatched pool). */
static const u32 unk_801ACAD4[9] = {
    0x42474C6F, 0x61645374, 0x7265616D, 0x43757453, 0x63656E65, 0x20536572, 0x76696365, 0x64206174,
    0x20256400,
};

void InitCutSceneSystem(void) {
    NuGCutSceneSysInit(lbl_801E0CE0);
    fn_8003F178(fn_8011C4B8);
    fn_8003F188(CUT_FindCharacters);
    fn_8003F198(CUT_CreateCharacterInstance);
    fn_8003F190((s32 *)CUT_ResetCharacters);
    fn_8003F180((s32 *)CUT_EvalCharacter);
    fn_8003F1A0((s32 *)CUT_RigidPostRender);
}

void LoadCutScenes(CutSceneState *scene)
{
    s32 remaining = 96;
    s8 *slot = (s8 *)scene + 0x64B;
    CutSceneCommandList *list;

    do {
        *slot-- = -1;
    } while (--remaining != 0);

    list = (CutSceneCommandList *)scene->entry;
    scene->instanceCount = 0;
    if (list->commands != NULL) {
        s32 index = 0;
        while (list->commands[index] != -1) {
            /* The retail loop reloads the command pointer for the dispatch. */
            s8 *commands = *(s8 *volatile *)&list->commands;
            s32 command = commands[index++];
            CUT_Load(scene, command);
            list = (CutSceneCommandList *)scene->entry;
        }
    }
}

void EndCutScene(void) {
    if (lbl_8040A774 != NULL) {
        *(u32 *)(lbl_8040A774 + 0x88) &= ~0x40000000u;
        lbl_8040AFAC = 0;
        lbl_8040B25C = -1;
        lbl_8040AFA0 = 0.0f;
        ResetGameCamera(MenuHeader);
    }
}

s32 NewCutScene(s32 index)
{
    if ((u32)index < 96 && ((CutSceneState *)lbl_80409410)->indices[index] != -1) {
        lbl_80409940 = index;
        return 1;
    }
    return 0;
}

s32 FindCutScene(char *name) {
    CutScenePathEntry *entry = lbl_801DF4E0;
    s32 index;

    for (index = 0; index < 96; index++) {
        char *path = entry->path;
        char *cutName;
        entry++;
        cutName = NuStrIStr(path, str_Path_CutDir);
        if (cutName != NULL && NuStrICmp(cutName + 4, name) == 0) {
            return index;
        }
    }
    return -1;
}

void NextCutScene(void)
{
    s32 index = lbl_80409940;

    if (index != -1) {
        StartCutScene(index);
        lbl_80409940 = -1;
    }
}

/* Keep the separate zero returns for the retail guard branches. */
s32 CutSkippable(void *scene)
{
    if (lbl_80408F00 != lbl_801ACAFC[0]) {
        return 0;
    }
    if (scene == NULL || (lbl_8040AFB0 == scene && lbl_8040AFB4 != 0 && lbl_8040A770 != 0)) {
        return 0;
    }
    if (lbl_80408FE0 != 0) {
        return 0;
    }
    if (gDebugLevelStreamingEnabled != 0) {
        return 0;
    }
    return 0;
}

void Cut_BGLoadManager(void) {
    if (((s32) lbl_804081A8 != 0) && ((s32) lbl_80409970 == 0)) {
        lbl_80409970 = 1;
        fn_8009D160(bgLoadStreamCutScene, fn_8011F118, 0, 0);
    }
}

void DestroyCutScenes(CutSceneState *scene)
{
    CutSceneInstanceSlot *slot = (CutSceneInstanceSlot *)((u8 *)scene + 0x650);
    gcut_instance_view *emptyInstance = NULL;
    s32 remaining = 8;
    s32 offset;
    u32 sceneSlots;
    s32 *emptyScene;

    /* The do/while (0) wraps keep each slot pointer in the call argument register. */
    do {
        do {
            gcut_instance_view *instance = slot->instance;
            do {
                if (instance != NULL) {
                    fn_8003AA94(instance);
                    slot->instance = emptyInstance;
                }
            } while (0);
            slot++;
        } while (--remaining != 0);
        sceneSlots = (u32)scene->slots;
    } while (0);

    emptyScene = NULL;
    offset = 0;
    remaining = 8;
    do {
        s32 **entry = (s32 **)(offset + sceneSlots);
        s32 *cutscene = *entry;
        do {
            if (cutscene != NULL) {
                NuGCutSceneDestroy(cutscene);
                *entry = emptyScene;
            }
        } while (0);
        offset += sizeof(CutSceneSlot);
    } while (--remaining != 0);
}

gcut_instance_view *FindCutSceneInst(CutSceneState *state, s32 index)
{
    s32 i;

    for (i = 0; i < state->instanceCount; ++i) {
        CutSceneInstanceSlot *slots = (CutSceneInstanceSlot *)((u8 *)state + 0x650);
        if (slots[i].sceneIndex == index) {
            return slots[i].instance;
        }
    }
    return NULL;
}

void StopCutScenes(u8 *scene) {
    CutSceneInstanceSlot *slot = (CutSceneInstanceSlot *)(scene + 0x650);
    s32 remaining = 8;

    do {
        gcut_instance_view *instance = slot->instance;
        slot++;
        if (instance != NULL) {
            fn_8003AD00(instance);
        }
    } while (--remaining != 0);
}

const f32 lbl_801ACAFC[] __attribute__((section(".rodata"))) = { -0.1f };

void DrawCutBorders(CutSceneState *scene)
{
    if (lbl_8040993C > 0.0f && fn_800274BC(-1) != 0) {
        f32 scale;
        f32 sine;
        s32 height;
        s32 fullHeight = 0xE00;

        if (scene != NULL && (scene->unk198 == 0x77 || lbl_8040B25C == 0x5F)) {
            scale = lbl_8040996C;
        } else {
            scale = lbl_80409968;
        }
        sine = NuSinApprox((s32)(lbl_8040993C * 16384.0f));
        height = (s32)((f32)(s32)(fullHeight * scale) * sine);
        fn_80025C38(0, 0, 0x2800, height, 0x80000000u, lbl_8040AF70);
        fn_80025C38(0, fullHeight - height, 0x2800, height, 0x80000000u, lbl_8040AF70);
        fn_80027564();
    }
}

void LocatorFunction_Blaster(s32 unused0, s32 unused1, s32 unused2, CutSceneLocator *locator,
                 struct numtx_s *transform, f32 frame)
{
    struct numtx_s matrix;
    struct nuanimtime_s time;
    struct nuanimtime_s *animationTime = &time;

    NuAnimData2CalcTime(locator->animation, animationTime, frame);
    /* Keep frame in f1 at both retail call sites. */
    if (((s32 (*)(CutSceneLocator *, f32, struct nuanimtime_s *, f32 *))instNuGCutSceneClipTest)(
            locator, frame, animationTime, NULL)) {
        ((void (*)(f32, CutSceneLocator *, struct numtx_s *, struct nuanimtime_s *))fn_8003CEE0)(
            frame, locator, &matrix, animationTime);
        if (locator->flags & 4) {
            NuMtxPreTranslate(&matrix, &locator->translation);
        }
        if (transform != NULL) {
            fn_8000D134(&matrix, &matrix, transform);
        }
        Draw3DObjectMtx(10, &matrix);
        Draw3DObjectMtx(11, &matrix);
    }
}

void CUT_FindCharacters(CutSceneCharacters *scene)
{
    s32 i;
    CutCharacters *characters = scene->characters;

    for (i = 0; i < characters->count; ++i) {
        CutCharacters *linkedCharacters = scene->linkedCharacters;
        CutCharacter *character = &characters->entries[i];
        u8 flags = (character->flags |= 2);

        if ((character->instance = FindCutChar(lbl_80409414, character->name, flags & 2)) == NULL) {
            NuDebugMsgProlog(str_SourceFile_Cut, 0x651)(str_Assert_CUT_FindCharacters, character->name);
        }
        if (character->hasLink && character->link.index <= 254) {
            character->linkByte = character->link.bytes[3];
            character->link.record = &linkedCharacters->entries[character->link.index];
        } else {
            character->linkByte = 255;
        }
    }
}

void CUT_ResetCharacters(void *arg0)
{
    s32 i;
    s8 *entry;
    s8 *sub = *(s8 **)(*(s8 **)((s8 *)arg0 + 0x58) + 0x18);
    s32 **arr = *(s32 ***)((s8 *)arg0 + 0xA4);

    for (i = 0; i < *(u16 *)(sub + 4); i++) {
        entry = (s8 *)(*arr) + i * 0x18;
        *(f32 *)(entry + 4) = 0.0f;
        *(u8 *)(entry + 0x14) = 0;
        *(u8 *)(entry + 0x15) = 0xFF;
    }
}

/* Retail .rodata 0x801ACB14..0x801ACB18: the low word of the trailing zero
 * double. Four bytes or fewer would land in .sdata2. */
static const u32 unk_801ACB14[1] __attribute__((section(".rodata"))) = { 0 };

void CUT_EvalCharacter(void *arg0, s32 arg1, void **arg2, void *arg3)
{
    struct numtx_s mtx;
    s32 sp48;
    void *target = NULL;

    if (!(*(u8 *)((s8 *)arg3 + 0x5C) & 2)) {
        target = *arg2;
    }
    NuGCutCharAnimProcess(arg3, &mtx, &sp48, 0, 0, 0, 0, 0);
    if (*(s32 *)((s8 *)arg0 + 0x88) & 0x01000000) {
        fn_8000D134(&mtx, &mtx, (struct numtx_s *)((s8 *)arg0 + 0x18));
    }
    if (target != NULL) {
        *(struct numtx_s *)((s8 *)target + 0xC8) = mtx;
        *(struct nuvec_s *)((s8 *)target + 0x6C) = *(struct nuvec_s *)&mtx._30;
    }
}

void CUT_CreateCharacterInstance(void *arg0, s32 *arg1) {
    if (((s32) (*(u8 *)((s8 *)(arg0) + (0x5F))) != 0xFF) && ((*(u8 *)((s8 *)(arg0) + (0x5C))) & 2)) {
        *arg1 = (*(s32 *)((s8 *)(arg0) + (0x50)));
    }
}

void fn_8011F118(void)
{
    lbl_80409970 = 0;
}

void bgLoadStreamCutScene(void) {
    if ((s32) lbl_804081A8 != 0) {
        NuDebugMsgProlog(str_SourceFile_Cut, 0xE0E)(lbl_801ACAD4, lbl_8040AE04);
        instNuGCutSceneServiceLoad();
    }
}
