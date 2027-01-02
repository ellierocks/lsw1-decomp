#include "game/levels.h"

#include "game/gamemenu.h"

struct NUCREDITENTRY_s {
    char *text;
    f32 x;
    f32 time;
    f32 scale;
    u8 red, green, blue;
    u8 style;
    u8 type;
};

extern s32 EpisodeComplete(s32);
extern char *lbl_803DF67C[], *lbl_803DF680[], *lbl_803DF684[];
extern f32 lbl_80409920, lbl_8040A750, lbl_8040B0E4;
extern u8 lbl_8040B060[];
extern struct lbl_80409410_s *lbl_80409410;
extern void LoadCredits(void **, void **);
extern void ResetStarFieldColours(void);
extern s32 lbl_804093B4;
extern f32 lbl_8040B0E0, lbl_8040B0E4, lbl_8040B0E8;
extern void ReadPads(void);
extern void UpdateTimer(f32 *);
extern f32 NuRndrHackWaterLevel[];
extern s32 lbl_80408FE0;
extern u8 lbl_8040B02C[];
extern u8 lbl_8040B02D[];
extern s32 lbl_8040B24C;
extern f32 lbl_80408E98, lbl_80408E9C;
struct NUPADSTATE_s {
    u8 pad0[8];
    u32 flags8;
    u8 padC[0x50];
};
extern struct NUPADSTATE_s lbl_803D9A58[];
extern s32 NuStrCpy(char *, const char *);
extern void NuStrCat(char *, const char *);
extern void fn_80044D20(void);
extern void fn_80044D4C(void);
extern void ResetTimer(f32 *, f32);
extern void FinishLoop(s32);
extern s32 fn_8004901C(s32, const char *, ...);
struct NUMOVIEENTRY_s {
    const char *name;
    u32 unk4;
};
extern struct NUMOVIEENTRY_s lbl_801DEC2C[];
extern s32 lbl_804086E8;
extern char lbl_803E04F0[];
extern struct NULEVELINFO_s *lbl_8040B250;
extern s32 NuStrICmp(char *, char *);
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
extern s32 sprintf(char *, const char *, ...);
extern s32 NuFileLoadBuffer(char *name, void *buffer, s32 size);
extern const char lbl_801AA44C[];
extern const char lbl_801AA468[];
extern char lbl_803ED4E0[];
extern s32 NuAToI(char *);
extern s32 lbl_8040B258;
extern char lbl_801DC9F4[];
extern char str_GameVar_COINTOTAL[];
extern char str_GameVar_LEVEL[];
extern char str_GameVar_NOSOUND[];
extern char *NuStrIStr(char *, char *);
extern s32 NuStrLen(char *);
extern s32 PauseMenu_HandleEntry1(char *);
extern void fn_8006DAC8(void *, s32);
extern void fn_8006DB64(void *);
extern char lbl_801ABDEC[];
extern char lbl_801ABDFC[];
typedef union variptr_u {
    void *voidptr;
    s32 intaddr;
} VARIPTR;
struct char_cfg_entry_s {
    u8 pad0[8];
    char *dir;
    char *name;
    void *unk10;
    u8 pad14[0x34];
};
struct lbl_80408DF0_s {
    u8 pad0[0x1C];
    s16 *unk1C;
};
extern s32 NuFilePakLoad(char *, VARIPTR *, VARIPTR, s32);
extern s32 NuFilePakGetItem(s32, char *);
extern s32 NuFilePakGetItemInfo(s32, s32, void **, s32 *);
extern void fn_80114AE8(s32, char *, s32 *, s8 *, void *, s32, void *, s32);
extern struct char_cfg_entry_s lbl_801D2DD0[];
extern struct lbl_80408DF0_s *lbl_80408DF0;
extern s32 lbl_80408E88;
extern s32 lbl_80408F6C;
extern s8 lbl_80408F70;
extern VARIPTR lbl_80408F8C;
extern char str_Extension_Txt[];
extern char str_Path_CharsDir[];
extern char str_Path_CharsTxtFpk[];
extern char str_Path_Quote[];
extern char lbl_801AB750[];
extern char lbl_801AB75C[];
static inline char *cfg_rev_find(char *buf, char *pos, char *str)
{
    s32 len = NuStrLen(str);
    s32 idx = len - 1;
    while (idx >= 0 && pos >= buf) {
        if (*pos != str[idx--]) {
            idx = len - 1;
        }
        pos--;
    }
    if (idx < 0) {
        return pos + 1;
    }
    return NULL;
}
static inline s32 cfg_in_anim_block(char *buf, char *pos, char *startTag, char *endTag)
{
    s32 prevStart = (s32)cfg_rev_find(buf, pos, startTag);
    s32 prevEnd = (s32)cfg_rev_find(buf, pos, endTag);
    s32 nextStart = (s32)NuStrIStr(pos, startTag);
    s32 nextEnd = (s32)NuStrIStr(pos, endTag);
    if (prevStart != 0 && (prevEnd == 0 || prevEnd <= prevStart) &&
        nextEnd != 0 && (nextStart == 0 || nextStart >= nextEnd)) {
        return 1;
    }
    return 0;
}
static inline s32 cfg_parse_int(char *p, s32 *out)
{
    char buf[32];
    s32 i = 0;
    while ((p[i] >= '0' && p[i] <= '9') || (i == 0 && p[i] == '-')) {
        buf[i] = p[i];
        i++;
    }
    if (i == 0) {
        return 0;
    }
    buf[i] = 0;
    *out = NuAToI(buf);
    return i;
}
static inline s32 cfg_parse_ints(char *p, s32 *out, s32 max)
{
    s32 count = 0;
again:
    if (count < max) {
        s32 n = cfg_parse_int(p, &out[count]);
        if (n != 0) {
            p += n;
            count++;
            if (*p == ',') {
                p++;
                goto again;
            }
        }
    }
    return count;
}
extern s32 FindForceObject(void *, char *, s32);
extern f32 fn_800077E8(char *);
extern f32 fn_8000CDFC(void *, void *, s32);
extern void (*NuErrorProlog(char *, s32))(char *, ...);
struct nuspline_s {
    s16 len;
    s16 ptSize;
    s32 unk4;
    u8 *pts;
};
extern struct nuspline_s *NuSplineFind(s32, char *);
struct zipup_s {
    struct nuspline_s *spline;
    s32 forceObj;
    s8 unk8;
    s8 unk9;
    s8 unkA;
    u8 padB;
};
struct tube_s {
    char name[16];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    s32 forceObj;
    s8 unk2C;
    s8 unk2D;
    s8 unk2E;
    u8 pad2F;
};
struct level_cfg_s {
    u8 pad0[0x184];
    u32 bufCur;
    u32 bufEnd;
    u8 pad18C[0x1C0 - 0x18C];
    s32 scene;
    u8 pad1C4[0x228 - 0x1C4];
    struct zipup_s *zipups;
    s32 zipupCount;
    struct tube_s *tubes;
    s32 tubeCount;
};
extern char lbl_801AA72C[];
extern char lbl_801AA7E8[];
extern char lbl_801AA7F4[];
extern char lbl_801AAC4C[];
extern char lbl_801AB8D0[];
extern char lbl_801ABBCC[];
extern char lbl_801ABBD4[];
extern char lbl_801ABD94[];
extern char lbl_801ABDA0[];
extern char lbl_801ABDAC[];
extern char *lbl_80409930;
extern char *lbl_8040A754;
extern char str_Assert_ConfigureZipUps_BufferOverflow[];
extern char str_Assert_ConfigureTubes_BufferOverflow[];
static inline s32 cfg_parse_ident(u8 *p, char *out, s32 maxLen)
{
    s32 i = 0;
    while (p[i] != '"') {
        if ((p[i] >= 'a' && p[i] <= 'z') ||
            (p[i] >= 'A' && p[i] <= 'Z') ||
            (p[i] >= '0' && p[i] <= '9') ||
            p[i] == '_') {
            out[i] = p[i];
            i++;
            if (i >= maxLen - 1) {
                break;
            }
        } else {
            break;
        }
    }
    out[i] = 0;
    return i;
}
static inline s32 cfg_parse_float(char *p, f32 *out)
{
    char buf[32];
    s32 i = 0;
    s32 hasDot = 0;
    while ((p[i] >= '0' && p[i] <= '9') || (p[i] == '.' && !hasDot) || (i == 0 && p[i] == '-')) {
        if (p[i] == '.') {
            hasDot = 1;
        }
        buf[i] = p[i];
        i++;
    }
    if (i == 0) {
        return 0;
    }
    buf[i] = 0;
    *out = fn_800077E8(buf);
    return i;
}
static inline s32 cfg_get_float(char *block, char *tag, f32 *out)
{
    char *p = NuStrIStr(block, tag);
    lbl_80409930 = p;
    if (p != NULL) {
        f32 val;
        lbl_8040A754 = p;
        if (cfg_parse_float(p + NuStrLen(tag), &val) != 0) {
            *out = val;
        }
        return 1;
    }
    lbl_8040A754 = p;
    return 0;
}
static inline s32 cfg_get_int(char *block, char *tag, s32 *out)
{
    char *p;
    p = lbl_80409930 = NuStrIStr(block, tag);
    if (p != NULL) {
        s32 val;
        p += NuStrLen(tag);
        if (cfg_parse_int(p, &val) != 0) {
            *out = val;
        }
        return 1;
    }
    return 0;
}
extern char lbl_801AA470[];
extern char lbl_801AA47C[];
struct level_info_sub_s {
    u8 pad0[4];
    u32 flags4;
    u8 pad8[0x41 - 8];
    s8 unk41;
};
struct level_before_s {
    u8 pad0[0x18C];
    s32 cfgLen;
    u8 pad190[0x1A8 - 0x190];
    struct level_info_sub_s *info;
};
extern void *memset();
extern void NuSpecialSetVisibility(void *, s32);
struct obs_sub_s {
    u8 pad0[0x1E];
    u8 count1E;
    u8 pad1F[0xA8 - 0x1F];
    u8 items[1][0x34];
};
extern struct obs_sub_s *FindObstacle(void *, char *);
struct doortrigger_s {
    struct obs_sub_s *door;
    u16 size;
    u8 triggerCount;
    u8 flags;
    u8 unk8;
    u8 pad9[3];
    s32 forces[2];
    struct obs_sub_s *triggers[1];
};
struct level_door_s {
    u8 pad0[0x184];
    u32 bufCur;
    u32 bufEnd;
    u8 pad18C[0x1C0 - 0x18C];
    s32 scene;
    u8 pad1C4[0x248 - 0x1C4];
    struct doortrigger_s *doors;
    s32 doorCount;
};
extern char lbl_801AA7A4[];
extern char lbl_801AA7B8[];
extern char lbl_801ABA50[];
extern char lbl_801ABB68[];
extern char lbl_801ABB70[];
extern char lbl_801ABB7C[];
extern char lbl_801ABB88[];
extern s32 lbl_804091F8;
extern char str_Assert_ConfigureDoorTriggers_BufferOverflow[];
extern void fn_800E3928(void *, void *, s32, s32);
struct force_sub4C_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
};
struct force_obj_s;
struct force_group_s {
    struct force_obj_s *items[128];
    s32 count;
};
struct force_obj_s {
    u8 pad0[0x10];
    u8 unk10[0x3C];
    struct force_sub4C_s *unk4C;
    u8 pad50[0x1C];
    struct force_group_s *unk6C;
    u8 pad70[0x70];
    s32 processSfx;
    s32 completeSfx;
    s32 returnSfx;
    u8 padEC[8];
};
struct level_forcesfx_s {
    u8 pad0[0x58C];
    struct force_obj_s *forceObjs;
    s32 forceObjCount;
};
extern char lbl_801ABD3C[];
extern char lbl_801ABD4C[];
extern char lbl_801ABD5C[];
extern char lbl_801ABD68[];
extern char lbl_801ABD78[];
extern char lbl_801ABD88[];
extern s32 FindCutScene(char *);
struct cutscene_s {
    u8 pad0[9];
    s8 nextCutScene;
    u8 padA[7];
    u8 unk11;
    s16 gotoLevel;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    u8 pad20[0xC];
    u8 unk2C;
    u8 pad2D[0xF];
    u32 flags3C;
};
struct cutscene_cmd_s {
    char *name;
    void (*cb)(s32, f32);
    u32 flags;
};
struct level_entry_a8_s {
    char *name;
    u8 pad4[0xA4];
};
extern struct cutscene_s lbl_801DF4E0[];
extern struct cutscene_s *lbl_8040A768;
extern struct cutscene_cmd_s lbl_801DF348[];
extern struct level_entry_a8_s lbl_801D68EC[];
extern char lbl_801ABA10[];
extern char lbl_801ABA1C[];
extern char lbl_801ABA24[];
extern char lbl_801ABA38[];
extern char lbl_801AADF8[];
extern void NuSpecialFind(s32, void *, char *, s32);
extern s32 NuSpecialExists(void *);
extern s32 FindGameDebris(s32, char *);
extern s32 FindPartDebris(s32, char *);
extern f32 fn_8000ED40(f32);
struct blup_item_s {
    s32 unk0;
    s32 unk4;
    void *obj;
    u8 flags;
    u8 padD[3];
};
struct blupup_s {
    u8 *forceObj;
    s16 debris;
    s16 partEffect;
    u16 size;
    u8 itemCount;
    u8 flags;
    s16 sfx;
    u16 padE;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    struct blup_item_s items[1];
};
struct level_blup_s {
    u8 pad0[0x184];
    u32 bufCur;
    u32 bufEnd;
    u8 pad18C[0x1B8 - 0x18C];
    s32 debrisMgr;
    s32 partMgr;
    s32 scene;
    u8 pad1C4[0x5D4 - 0x1C4];
    struct blupup_s *blupups;
    s32 blupupCount;
    s32 minikitCount;
};
extern char lbl_801AA81C[];
extern char lbl_801AA82C[];
extern char lbl_801AA908[];
extern char lbl_801AAABC[];
extern char lbl_801ABA60[];
extern char lbl_801ABA68[];
extern char lbl_801ABA6C[];
extern char lbl_801ABA80[];
extern char lbl_801ABA90[];
extern char lbl_801ABAA4[];
extern char lbl_801ABAB4[];
extern char lbl_801ABAC0[];
extern char lbl_801ABACC[];
extern char lbl_801ABAD8[];
extern char lbl_801ABAEC[];
extern char lbl_801ABAFC[];
extern char lbl_801ABB10[];
extern char lbl_801ABB20[];
extern char lbl_801AB174[];
extern char lbl_801AB4F4[];
extern char str_Assert_ConfigureBlupUps_BufferOverflow[];
static inline s32 cfg_parse_ident_space(char *p, char *out, s32 maxLen)
{
    s32 i = 0;
    while (p[i] != '"') {
        if (((u8)p[i] >= 'a' && (u8)p[i] <= 'z') ||
            ((u8)p[i] >= 'A' && (u8)p[i] <= 'Z') ||
            ((u8)p[i] >= '0' && (u8)p[i] <= '9') ||
            p[i] == '_' || p[i] == ' ') {
            out[i] = p[i];
            i++;
            if (i >= maxLen - 1) {
                break;
            }
        } else {
            break;
        }
    }
    out[i] = 0;
    return i;
}
extern s32 LookupRippleEffectIndex(char *);
extern void fn_8010B7D8(char *, s32 *, u32 *, u32 *);
struct ripple_s {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    char name[20];
    s32 unk28;
};
struct level_ripple_s {
    u8 pad0[0x184];
    u32 bufCur;
    u32 bufEnd;
    u8 pad18C[0x758 - 0x18C];
    struct ripple_s *ripples;
    s32 rippleCount;
};
extern u8 lbl_8040B1A0[];
extern char lbl_801ABC10[];
extern char lbl_801ABC24[];
extern char lbl_801ABC38[];
extern char lbl_801ABC48[];
extern char lbl_801ABC58[];
extern char lbl_801ABC68[];
extern char lbl_801ABC78[];
extern char lbl_801ABC88[];
extern char lbl_801ABC98[];
extern char lbl_801ABCA8[];
extern char lbl_801ABCB8[];
extern char lbl_801ABCC8[];
extern char lbl_801ABCD8[];
extern char lbl_801ABCE0[];
extern char lbl_801ABCF0[];
extern char str_Assert_ConfigureRippleEffects_BufferOverflow[];

static const char unk_801AA320[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_801AA348[] = "VuMtxInitRot NOT fully implemented!";
static const char unk_801AA36C[] = "PC Demo Outro";
static const char unk_801AA37C[] = "demooutro";
static const char unk_801AA388[] = "PC Demo Intro";
static const char unk_801AA398[] = "demointro";




s32 fn_8010C920(void)
{
    s32 applied;
    s32 active;

    ReadPads();
    applied = 0;
    if (NuRndrHackWaterLevel[0] >= 0.2f) {
        active = 0;
        if (lbl_803D9A58[0].flags8 & 0x10) {
            active = 1;
            if (lbl_80409410 && lbl_80409410->unk198 == 0x7C && !lbl_80408FE0)
                lbl_8040B02C[0] = 1;
        } else if (lbl_803D9A58[1].flags8 & 0x10) {
            active = 1;
            if (lbl_80409410 && lbl_80409410->unk198 == 0x7C && !lbl_80408FE0)
                lbl_8040B02D[0] = 1;
        }
        if (active) {
            applied = 1;
            lbl_8040B24C = applied;
        }
    }
    lbl_80408E9C = lbl_80408E98;
    UpdateTimer(NuRndrHackWaterLevel);
    return applied;
}




void fn_8010CA18(s32 movie, void **buffer, void **bufferEnd)
{
    void *end;
    s32 offset = movie * sizeof(struct NUMOVIEENTRY_s);

    lbl_8040B24C = 0;
    if (((struct NUMOVIEENTRY_s *)(offset + (u8 *)lbl_801DEC2C))->name) {
        NuStrCpy(lbl_803E04F0, "movies\\");
        NuStrCat(lbl_803E04F0, "pal\\");
        NuStrCat(lbl_803E04F0, ((struct NUMOVIEENTRY_s *)(offset + (u8 *)lbl_801DEC2C))->name);
        NuStrCat(lbl_803E04F0, ".h4m");
    }
    if (lbl_804086E8 == 0) {
        fn_80044D20();
        fn_80044D4C();
    }
    ResetTimer(NuRndrHackWaterLevel, 0.0f);
    if (((struct NUMOVIEENTRY_s *)(offset + (u8 *)lbl_801DEC2C))->name && buffer && bufferEnd) {
        end = *bufferEnd;
        fn_8004901C(2, lbl_803E04F0, 3, 4, 0, 7, fn_8010C920, 0xA, 0, 8, buffer, &end, 1);
    }
    FinishLoop(2);
}
