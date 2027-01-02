#include "game/levels.h"
#include "numath/VuMath.h"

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
extern u8 lbl_8040B02C[], lbl_8040B02D[];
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
extern const char lbl_801AA3A8[], lbl_801AA3B0[], lbl_801AA3B8[];
extern const f32 lbl_801AA3C0[];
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
extern const char lbl_801AA44C[], lbl_801AA468[];
extern char lbl_803ED4E0[];
extern s32 NuAToI(char *);
extern s32 lbl_8040B258;
extern char lbl_801DC9F4[];
extern char str_GameVar_COINTOTAL[], str_GameVar_LEVEL[], str_GameVar_NOSOUND[];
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















void ConfigureLevelBeforeLoad(struct level_before_s *arg0)
{
    s32 isFlag = 0;

    if (arg0->info->flags4 & 1) {
        isFlag = 1;
    }
    if (arg0->cfgLen > 0) {
        char *cfg = lbl_803ED4E0;
        if (!isFlag) {
            s32 mipmap;
            if (cfg_get_int(cfg, lbl_801AA470, &mipmap)) {
                arg0->info->unk41 = mipmap;
            }
            if (NuStrIStr(cfg, lbl_801AA47C) != NULL) {
                arg0->info->flags4 |= 0x80000;
            }
        }
    }
}









void LC_other_level(const u8 *text)
{
    char name[128];
    char *buffer;
    s32 length;
    u8 character;
    u8 *entryNameSlot;
    u8 *table;
    s32 level;
    s32 limit;

    if (*text == '"') {
        ++text;
        length = 0;
        /* Keep the initial scan as an indexed load before setting up buffer. */
        asm("" : "+r"(length) : "r"(text));
        character = text[length];
        asm volatile("" : : "r"(character) : "r10");
        buffer = name;
        if (character != '"') {
        scan:
            if ((u32)(character - 'a') <= 'z' - 'a' ||
                (u32)(character - 'A') <= 'Z' - 'A' ||
                (u32)(character - '0') <= '9' - '0' || character == '_') {
                buffer[length] = text[length];
                ++length;
                /* Keep the signed comparison against 127 in ProDG. */
                if (length < (limit = 127)) {
                    character = text[length];
                    if (character != '"')
                        goto scan;
                }
            }
        }
        buffer[length] = '\0';
        if (length > 0) {
            level = 0;
            table = (u8 *)&lbl_801D68E0;
            entryNameSlot = table + (u32)&((struct fn_800CCA80_area *)0)->unkC;
            do {
                char *entryName = *(char **)entryNameSlot;
                entryNameSlot += sizeof(lbl_801D68E0[0]);
                if (NuStrICmp(entryName, name) == 0) {
                    lbl_8040B250->unk46 = level;
                    return;
                }
                ++level;
            } while (level < 127);
        }
    }
}






void ConfigureModelLayers(char *arg0, char *arg1, u32 *arg2)
{
    s32 values[16];
    char *p;
    s32 count;
    s32 i;

    p = NuStrIStr(arg0, arg1);
    if (p != NULL && !cfg_in_anim_block(arg0, p, lbl_801AB750, lbl_801AB75C)) {
        p += NuStrLen(arg1);
        count = cfg_parse_ints(p, values, 8);
        if (count > 0) {
            *arg2 = 0;
            for (i = 0; i < count; i++) {
                if ((u32)values[i] < 32) {
                    *arg2 |= 1 << values[i];
                }
            }
        }
    }
}





void ConfigureAllCharacters(s32 arg0)
{
    char path[256];
    void *fileData;
    s32 fileSize;
    s32 fpk;
    s32 i;
    struct char_cfg_entry_s *entry;

    if (arg0 != 0) {
        if (lbl_80408E88 != 0) {
            fpk = lbl_80408E88;
        } else {
            VARIPTR bufStart;
            VARIPTR bufEnd;
            bufEnd = lbl_80408F8C;
            bufStart.intaddr = bufEnd.intaddr - 0x100000;
            fpk = NuFilePakLoad(str_Path_CharsTxtFpk, &bufStart, bufEnd, 4);
        }
    } else {
        fpk = 0;
    }

    entry = lbl_801D2DD0;
    for (i = 0; i < 0x85; i++, entry++) {
        if (arg0 != 0 || lbl_80408DF0->unk1C[i] != -1) {
            NuStrCpy(path, str_Path_CharsDir);
            NuStrCat(path, entry->dir);
            NuStrCat(path, str_Path_Quote);
            NuStrCat(path, entry->name);
            NuStrCat(path, str_Extension_Txt);
            if (fpk != 0) {
                s32 handle = NuFilePakGetItem(fpk, path);
                if (handle != 0) {
                    if (NuFilePakGetItemInfo(fpk, handle, &fileData, &fileSize) != 0) {
                        fn_80114AE8(i, NULL, &lbl_80408F6C, &lbl_80408F70, entry->unk10, 1, fileData, fileSize);
                    }
                }
            } else if (arg0 != 0) {
                fn_80114AE8(i, path, &lbl_80408F6C, &lbl_80408F70, entry->unk10, 1, NULL, 0);
            } else {
                fn_80114AE8(i, path, NULL, NULL, entry->unk10, 0, NULL, 0);
            }
        }
    }
}






/* Retail .rodata 0x801AA410..0x801ABA48 (before ConfigureCutScene) */
static const char unk_801AA410[] = "playtype=twist";
static const char unk_801AA420[] = "playtype=circle";
static const char unk_801AA430[] = "playtype=pivot";
static const char unk_801AA440[] = "playtype=in";
static const char unk_801AA44C[] = "levels\\status\\status.txt";
static const u32 unk_801AA468[2] __attribute__((section(".rodata"))) = { 0x25732E74, 0x78740000 };
static const char unk_801AA470[] = "mipmapmode=";
static const char unk_801AA47C[] = "fix_strobing_anims";
static const char unk_801AA490[] = "other_level=";
static const char unk_801AA4A0[] = "waterripple_life=";
static const char unk_801AA4B4[] = "waterripple_endcol_a=";
static const char unk_801AA4CC[] = "waterripple_endcol_b=";
static const char unk_801AA4E4[] = "waterripple_endcol_g=";
static const char unk_801AA4FC[] = "waterripple_endcol_r=";
static const char unk_801AA514[] = "waterripple_startcol_a=";
static const char unk_801AA52C[] = "waterripple_startcol_b=";
static const char unk_801AA544[] = "waterripple_startcol_g=";
static const char unk_801AA55C[] = "waterripple_startcol_r=";
static const u32 unk_801AA574[6] = { 0x7573655F, 0x666F6700, 0x2E677261, 0, 0x2E6F626A, 0 };
static const char unk_801AA58C[] = "cam_tilt=";
static const char unk_801AA598[] = "burnout_flare=";
static const char unk_801AA5A8[] = "burnout_intensity=";
static const char unk_801AA5BC[] = "burnout_threshold=";
static const char unk_801AA5D0[] = "flat_terrain";
static const u32 unk_801AA5E0[2] __attribute__((section(".rodata"))) = { 0x6D657461, 0x6C000000 };
static const char unk_801AA5E8[] = "space_based";
static const char unk_801AA5F4[] = "reflect_range=";
static const char unk_801AA604[] = "blobshadow_fadefar=";
static const char unk_801AA618[] = "blobshadow_fadenear=";
static const char unk_801AA630[] = "blobshadow_alpha=";
static const char unk_801AA644[] = "farclip_hack=";
static const char unk_801AA654[] = "camang_seek=";
static const char unk_801AA664[] = "campos_seek=";
static const char unk_801AA674[] = "start_z=";
static const char unk_801AA680[] = "start_y=";
static const char unk_801AA68C[] = "start_x=";
static const char unk_801AA698[] = "playtype=default";
static const char unk_801AA6AC[] = "current_speed=";
static const u32 unk_801AA6BC[4] = { 0x666F673D, 0x6F6C6400, 0x666F673D, 0x6E657700 };
static const char unk_801AA6CC[] = "sfx_default=\"";
static const char unk_801AA6DC[] = "sfx_default_form=\"";
static const char unk_801AA6F0[] = "sfx_default_switch=\"";
static const char unk_801AA708[] = "sfx_default_null=\"";
static const char *const unk_801AA71C[4] = { unk_801AA6CC, unk_801AA6DC, unk_801AA6F0, unk_801AA708 };
static const char unk_801AA72C[] = "ngc_obj/../config.c";
static const char unk_801AA740[] = "ConfigureLevel()";
static const char unk_801AA754[] = "sock_start";
static const char unk_801AA760[] = "sock_end";
static const char unk_801AA76C[] = "obstacle_start";
static const char unk_801AA77C[] = "obstacle_end";
static const char unk_801AA78C[] = "door_start";
static const char unk_801AA798[] = "door_end";
static const char unk_801AA7A4[] = "doortrigger_start";
static const char unk_801AA7B8[] = "doortrigger_end";
static const char unk_801AA7C8[] = "teleport_start";
static const char unk_801AA7D8[] = "teleport_end";
static const char unk_801AA7E8[] = "zipup_start";
static const char unk_801AA7F4[] = "zipup_end";
static const char unk_801AA800[] = "turret_start";
static const char unk_801AA810[] = "turret_end";
static const char unk_801AA81C[] = "blowup_start";
static const char unk_801AA82C[] = "blowup_end";
static const char unk_801AA838[] = "settings_start";
static const char unk_801AA848[] = "settings_end";
static const char unk_801AA858[] = "settings_start=";
static const char unk_801AA868[] = "farclip=";
static const char unk_801AA874[] = "nearclip=";
static const char unk_801AA880[] = "fognear=";
static const u32 unk_801AA88C[10] = { 0x666F6766, 0x61723D00, 0x666F6772, 0x3D000000, 0x666F6767, 0x3D000000, 0x666F6762, 0x3D000000, 0x666F6761, 0x3D000000 };
static const char unk_801AA8B4[] = "backr_top=";
static const char unk_801AA8C0[] = "backg_top=";
static const char unk_801AA8CC[] = "backb_top=";
static const char unk_801AA8D8[] = "backr_bottom=";
static const char unk_801AA8E8[] = "backg_bottom=";
static const char unk_801AA8F8[] = "backb_bottom=";
static const u32 unk_801AA908[2] __attribute__((section(".rodata"))) = { 0x6F626A3D, 0x22000000 };
static const char unk_801AA910[] = ",no_collision";
static const char unk_801AA920[] = ",ter_collision";
static const u32 unk_801AA930[2] __attribute__((section(".rodata"))) = { 0x2C73746F, 0x70000000 };
static const char unk_801AA938[] = ",trigger";
static const char unk_801AA944[] = ",anim_trigger";
static const char unk_801AA954[] = ",cam_follow";
static const u32 unk_801AA960[2] __attribute__((section(".rodata"))) = { 0x2C73686F, 0x76650000 };
static const char unk_801AA968[] = "any_contact";
static const char unk_801AA974[] = "non_tiptoe";
static const char unk_801AA980[] = "no_player_collision";
static const char unk_801AA994[] = "sfx_loop";
static const u32 unk_801AA9A0[2] __attribute__((section(".rodata"))) = { 0x6C6F636B, 0x65640000 };
static const char unk_801AA9A8[] = "lock=interface";
static const char unk_801AA9B8[] = "check_ground";
static const char unk_801AA9C8[] = "stay_open";
static const u32 unk_801AA9D4[2] __attribute__((section(".rodata"))) = { 0x64726F69, 0x64000000 };
static const char unk_801AA9DC[] = "protocol";
static const char unk_801AA9E8[] = "dooranim_waitoff";
static const char unk_801AA9FC[] = "auto_start";
static const char unk_801AAA08[] = "players_only";
static const char unk_801AAA18[] = "active_players_only";
static const char unk_801AAA2C[] = "players_1_and_2_only";
static const u32 unk_801AAA44[2] __attribute__((section(".rodata"))) = { 0x72656C6F, 0x636B0000 };
static const char unk_801AAA4C[] = "all_players";
static const char unk_801AAA58[] = "force_complete";
static const char unk_801AAA68[] = "no_camera_trigger";
static const char unk_801AAA7C[] = "door_become_normal";
static const char unk_801AAA90[] = "type=door";
static const char unk_801AAA9C[] = "type=gadget";
static const char unk_801AAAA8[] = "ter_type=";
static const u32 unk_801AAAB4[6] = { 0x6E616D65, 0x3D220000, 0x7366783D, 0x22000000, 0x6E756C6C, 0 };
static const char unk_801AAACC[] = "sfx_open=\"";
static const char unk_801AAAD8[] = "sfx_open1=\"";
static const char unk_801AAAE4[] = "sfx_close=\"";
static const char unk_801AAAF0[] = "sfx_locked=\"";
static const char unk_801AAB00[] = "sfx_animating=\"";
static const char unk_801AAB10[] = "sfx_animating_reverse=\"";
static const char unk_801AAB28[] = "camera_spline=\"";
static const char unk_801AAB38[] = "cam_start_time=";
static const char unk_801AAB48[] = "cam_end_time=";
static const char unk_801AAB58[] = "cam_blend_in_time=";
static const char unk_801AAB6C[] = "cam_blend_out_time=";
static const u32 unk_801AAB80[2] __attribute__((section(".rodata"))) = { 0x72616E67, 0x653D0000 };
static const char unk_801AAB88[] = "door_close_delay=";
static const char unk_801AAB9C[] = "lock_spline=\"";
static const char unk_801AABAC[] = "magnet_spline=\"";
static const char unk_801AABBC[] = "on_anim_start";
static const char unk_801AABCC[] = "reset_anims";
static const char unk_801AABD8[] = "cut_scene=\"";
static const char unk_801AABE4[] = "trigger_sock=";
static const u32 unk_801AABF4[2] __attribute__((section(".rodata"))) = { 0x63686169, 0x6E3D0000 };
static const char unk_801AABFC[] = "chain_interface=";
static const char unk_801AAC10[] = "start_wait=";
static const char unk_801AAC1C[] = "equivalentobject_start";
static const char unk_801AAC34[] = "equivalentobject_end";
static const char unk_801AAC4C[] = "spline=\"";
static const char unk_801AAC58[] = "duration=";
static const u32 unk_801AAC64[2] __attribute__((section(".rodata"))) = { 0x315F7761, 0x79000000 };
static const char unk_801AAC6C[] = "view_range=";
static const char unk_801AAC78[] = "fire_range=";
static const char unk_801AAC84[] = "fire_interval=";
static const char unk_801AAC94[] = "hitpoints=";
static const char unk_801AACA0[] = "fire_offset_x=";
static const char unk_801AACB0[] = "fire_offset_y=";
static const char unk_801AACC0[] = "fire_offset_z=";
static const char unk_801AACD0[] = "can_hit_platforms";
static const char unk_801AACE4[] = "fire_offset2_x=";
static const char unk_801AACF4[] = "fire_offset2_y=";
static const char unk_801AAD04[] = "fire_offset2_z=";
static const char unk_801AAD14[] = "inactive";
static const char unk_801AAD20[] = "predictive";
static const char unk_801AAD2C[] = "no_x_rot";
static const char unk_801AAD38[] = "snap_rot";
static const char unk_801AAD44[] = "range_x_rot=";
static const char unk_801AAD54[] = "min_x_rot=";
static const char unk_801AAD60[] = "max_x_rot=";
static const char unk_801AAD6C[] = "range_y_rot=";
static const char unk_801AAD7C[] = "min_y_rot=";
static const char unk_801AAD88[] = "max_y_rot=";
static const char unk_801AAD94[] = "disabled_rot_x=";
static const char unk_801AADA4[] = "disabled_rot_y=";
static const char unk_801AADB4[] = "disables";
static const char unk_801AADC0[] = "TUSKENRAIDER";
static const char unk_801AADD0[] = "SPACESHIP";
static const u32 unk_801AADDC[2] __attribute__((section(".rodata"))) = { 0x42414447, 0x55590000 };
static const char unk_801AADE4[] = "sfx_fire=\"";
static const u32 unk_801AADF0[3] = { 0x6C657665, 0x6C3D2200, 0x6D617000 };
static const char unk_801AADFC[] = "cam_spline=\"";
static const char unk_801AAE0C[] = "cam_wait=";
static const char unk_801AAE18[] = "cam_blend_time=";
static const char unk_801AAE28[] = "next_sock=";
static const char unk_801AAE34[] = "cam_lookatplayers";
static const char unk_801AAE48[] = "do_not_use";
static const char unk_801AAE54[] = "default_sfx_start";
static const char unk_801AAE68[] = "default_sfx_end";
static const u32 unk_801AAE78[9] = { 0, 0x41200000, 0x469C4000, 0x3A83126F, 0x3F800000, 0x40400000, 0x3F000000, 0x40A00000, 0x43360B61 };
static const char unk_801AAE9C[] = "sfx_hurt=";
static const char unk_801AAEA8[] = "sfx_die=";
static const char unk_801AAEB4[] = "turn_rate=";
static const char unk_801AAEC0[] = "podengine_damage_2=";
static const char unk_801AAED4[] = "podengine_damage=";
static const char unk_801AAEE8[] = "thingy_locator=";
static const char unk_801AAEF8[] = "lowres_swapdist=";
static const char unk_801AAF0C[] = "mediumres_swapdist=";
static const char unk_801AAF20[] = "min_viewheight=";
static const char unk_801AAF30[] = "max_viewheight=";
static const char unk_801AAF40[] = "heardistance=";
static const char unk_801AAF50[] = "viewrange=";
static const char unk_801AAF5C[] = "cloak_down_angle=";
static const char unk_801AAF70[] = "cloak_up_angle=";
static const char unk_801AAF80[] = "variant=jedistarfighterep3";
static const char unk_801AAF9C[] = "variant=republicgunship";
static const char unk_801AAFB4[] = "variant=naboostarfighter";
static const char unk_801AAFD0[] = "variant=anakinspod";
static const char unk_801AAFE4[] = "variant=battle";
static const char unk_801AAFF4[] = "variant=clone";
static const char unk_801AB004[] = "variant=macewindu";
static const char unk_801AB018[] = "variant=anakin";
static const char unk_801AB028[] = "variant=padme";
static const char unk_801AB038[] = "variant=obiwankenobi";
static const char unk_801AB050[] = "no_offpath_respawn";
static const char unk_801AB064[] = "cannotbigjump";
static const u32 unk_801AB074[2] __attribute__((section(".rodata"))) = { 0x67756E67, 0x616E0000 };
static const char unk_801AB07C[] = "headmovement2";
static const char unk_801AB08C[] = "headrotrate=";
static const char unk_801AB09C[] = "maxheadtilt=";
static const char unk_801AB0AC[] = "maxheadturn=";
static const char unk_801AB0BC[] = "coinvalue=";
static const char unk_801AB0C8[] = "hover_time=";
static const char unk_801AB0D4[] = "blobshadow_size=";
static const char unk_801AB0E8[] = "jump_speed_double=";
static const char unk_801AB0FC[] = "non_stick";
static const u32 unk_801AB108[2] __attribute__((section(".rodata"))) = { 0x6A657470, 0x61636B00 };
static const char unk_801AB110[] = "dontpush";
static const char unk_801AB11C[] = "big_vehicle";
static const char unk_801AB128[] = "can_shoot_offscreen";
static const char unk_801AB13C[] = "can_open_doors";
static const char unk_801AB14C[] = "complex_shadow";
static const u32 unk_801AB15C[3] = { 0x706F6400, 0x6E657574, 0x72616C00 };
static const char unk_801AB168[] = "orientate";
static const u32 unk_801AB174[2] __attribute__((section(".rodata"))) = { 0x73706865, 0x72650000 };
static const char unk_801AB17C[] = "untargetable";
static const u32 unk_801AB18C[2] __attribute__((section(".rodata"))) = { 0x7A697075, 0x70000000 };
static const char unk_801AB194[] = "teleport";
static const char unk_801AB1A0[] = "high_jump";
static const u32 unk_801AB1AC[2] __attribute__((section(".rodata"))) = { 0x626C6173, 0x74657200 };
static const char unk_801AB1B4[] = "astromech";
static const char unk_801AB1C0[] = "heavy_robot";
static const u32 unk_801AB1CC[4] = { 0x6A656469, 0, 0x62616464, 0x69650000 };
static const char unk_801AB1DC[] = "rocket_locator_2=";
static const char unk_801AB1F0[] = "rocket_locator=";
static const char unk_801AB200[] = "slam_jumpspeed=";
static const char unk_801AB210[] = "lunge_jumpspeed=";
static const char unk_801AB224[] = "lunge_speed=";
static const char unk_801AB234[] = "hit_points=";
static const char unk_801AB240[] = "streak_time=";
static const char unk_801AB250[] = "streak_a=";
static const char unk_801AB25C[] = "streak_b=";
static const char unk_801AB268[] = "streak_g=";
static const char unk_801AB274[] = "streak_r=";
static const char unk_801AB280[] = "bsa_default=off";
static const char unk_801AB290[] = "bsa_default=on";
static const char unk_801AB2A0[] = "acceleration=";
static const char unk_801AB2B0[] = "jump_2_speed=";
static const char unk_801AB2C0[] = "jump_speed=";
static const char unk_801AB2CC[] = "slam_gravity=";
static const char unk_801AB2DC[] = "lunge_gravity=";
static const char unk_801AB2EC[] = "water_gravity=";
static const char unk_801AB2FC[] = "air_gravity=";
static const char unk_801AB30C[] = "backwards_factor=";
static const char unk_801AB320[] = "run_speed=";
static const char unk_801AB32C[] = "walk_speed=";
static const char unk_801AB338[] = "tiptoe_speed=";
static const char unk_801AB348[] = "max_speed=";
static const char unk_801AB354[] = "min_speed=";
static const char unk_801AB360[] = "stop_speed=";
static const char unk_801AB36C[] = "cloak_joint2=";
static const char unk_801AB37C[] = "cloak_joint=";
static const char unk_801AB38C[] = "head_joint=";
static const char unk_801AB398[] = "head_locator=";
static const char unk_801AB3A8[] = "tag_locator=";
static const char unk_801AB3B8[] = "plasma_bolt_locator=";
static const char unk_801AB3D0[] = "shield_hit_points=";
static const char unk_801AB3E4[] = "shield_locator=";
static const char unk_801AB3F4[] = "weapon_shoot_locator_2=";
static const char unk_801AB40C[] = "weapon_shoot_locator_1=";
static const char unk_801AB424[] = "weapon_shoot_locator=";
static const char unk_801AB43C[] = "weapon_locator_4=";
static const char unk_801AB450[] = "weapon_locator_3=";
static const char unk_801AB464[] = "weapon_locator_2=";
static const char unk_801AB478[] = "weapon_locator_1=";
static const char unk_801AB48C[] = "weapon_locator=";
static const char unk_801AB49C[] = "collision_locator=";
static const u32 unk_801AB4B0[10] = { 0x7363616C, 0x653D0000, 0x6D617879, 0x3D000000, 0x6D696E79, 0x3D000000, 0x72616469, 0x75733D00, 0x6D617373, 0x3D000000 };
static const char unk_801AB4D8[] = "effect_start";
static const char unk_801AB4E8[] = "effect_end";
static const char unk_801AB4F4[] = "deb_name=\"";
static const char unk_801AB500[] = "condition=on_ground";
static const char unk_801AB514[] = "condition=under_water";
static const char unk_801AB52C[] = "condition=above_water";
static const char unk_801AB544[] = "condition=intersect_water";
static const u32 unk_801AB560[4] = { 0x696E5F6F, 0x6E6C7900, 0x6E6F745F, 0x696E0000 };
static const char unk_801AB570[] = "player_only";
static const char unk_801AB57C[] = "num_particles=";
static const u32 unk_801AB58C[12] = { 0x6672616D, 0x653D0000, 0x6672616D, 0x65323D00, 0x72616E64, 0x6F6D3D00, 0x72756D62, 0x6C653D00, 0x62757A7A, 0x3D000000, 0x6A756464, 0x65723D00 };
static const char unk_801AB5BC[] = "timing=constant";
static const char unk_801AB5CC[] = "timing=between";
static const char unk_801AB5DC[] = "particles_per_frame=";
static const char unk_801AB5F4[] = "particles_per_second=";
static const char unk_801AB60C[] = "locators=";
static const u32 unk_801AB618[4] = { 0x7366785F, 0x32640000, 0x766F6C75, 0x6D653D00 };
static const char unk_801AB628[] = "surfaces=non_solid";
static const char unk_801AB63C[] = "at_ter_surface";
static const char unk_801AB64C[] = "at_obj_bottom";
static const char unk_801AB65C[] = "at_locator_average";
static const char unk_801AB670[] = "at_ter_layer";
static const char unk_801AB680[] = "min_mode=xz_speed";
static const char unk_801AB694[] = "min_mode=xyz_speed";
static const char unk_801AB6A8[] = "max_mode=xz_speed";
static const char unk_801AB6BC[] = "max_mode=xyz_speed";
static const char unk_801AB6D0[] = "min_val=";
static const char unk_801AB6DC[] = "max_val=";
static const char unk_801AB6E8[] = "at_obj_speed";
static const char unk_801AB6F8[] = "left_footprint";
static const char unk_801AB708[] = "right_footprint";
static const char unk_801AB718[] = "use_locator_matrix";
static const char unk_801AB72C[] = "bits_on=";
static const char unk_801AB738[] = "bits_off=";
static const u32 unk_801AB744[3] = { 0x3F800000, 0, 0x437F0000 };
static const char unk_801AB750[] = "anim_start";
static const char unk_801AB75C[] = "anim_end";
static const char unk_801AB768[] = "layers_special=";
static const char unk_801AB778[] = "layers_high=";
static const char unk_801AB788[] = "layers_medium=";
static const char unk_801AB798[] = "layers_low=";
static const char unk_801AB7A4[] = "layers_dead=";
static const char unk_801AB7B4[] = "shadow_locators=";
static const char unk_801AB7C8[] = "streak_%i_locators=";
static const char unk_801AB7DC[] = "anim_start=\"";
static const u32 unk_801AB7EC[6] = { 0x6273613D, 0x6F6E0000, 0x6273613D, 0x6F666600, 0x66707365, 0x633D0000 };
static const char unk_801AB804[] = "blend_in=";
static const char unk_801AB810[] = "blend_out=";
static const char unk_801AB81C[] = "speedmul_speed=";
static const char unk_801AB82C[] = "speedmul_maxfps=";
static const char unk_801AB840[] = "cycle=on";
static const char unk_801AB84C[] = "cycle=off";
static const char unk_801AB858[] = "type=normal";
static const char unk_801AB864[] = "type=idle";
static const char unk_801AB870[] = "translate";
static const char unk_801AB87C[] = "can_play_backwards";
static const char unk_801AB890[] = "footsteps";
static const char unk_801AB89C[] = "minreps=";
static const char unk_801AB8A8[] = "maxreps=";
static const char unk_801AB8B4[] = "no_headturn";
static const char unk_801AB8C0[] = "headturn_off";
static const u32 unk_801AB8D0[4] = { 0x73706565, 0x643D0000, 0x6672616D, 0x65313D00 };
static const char unk_801AB8E0[] = "frame_hit=";
static const char unk_801AB8EC[] = "frame_end=";
static const u32 unk_801AB8F8[4] = { 0x6672616D, 0x65333D00, 0x6672616D, 0x65343D00 };
static const char unk_801AB908[] = "priority=";
static const u32 unk_801AB914[3] = { 0, 0x3F800000, 0x3F000000 };
static const char unk_801AB920[] = "chars\\charstxt.fpk";
static const u32 unk_801AB934[7] = { 0x63686172, 0x735C0000, 0x5C000000, 0x2E747874, 0, 0x726F7461, 0x74653D00 };
static const char unk_801AB950[] = "go_through_door=";
static const u32 unk_801AB964[2] __attribute__((section(".rodata"))) = { 0x6C6F6F70, 0x696E6700 };
static const char unk_801AB96C[] = "replace_players";
static const char unk_801AB97C[] = "cam_only";
static const char unk_801AB988[] = "new_mode";
static const char unk_801AB994[] = "wipe_out";
static const char unk_801AB9A0[] = "snap_out";
static const char unk_801AB9AC[] = "deb_page=character";
static const char unk_801AB9C0[] = "deb_page=level";
static const char unk_801AB9D0[] = "render_group=";
static const char unk_801AB9E0[] = "draw_world";
static const u32 unk_801AB9EC[2] __attribute__((section(".rodata"))) = { 0x6E6F5F66, 0x6F670000 };
static const char unk_801AB9F4[] = "lock_fog=off";
static const char unk_801ABA04[] = "lock_fog=on";
static const char unk_801ABA10[] = "sfx_start";
static const u32 unk_801ABA1C[2] __attribute__((section(".rodata"))) = { 0x7366785F, 0x656E6400 };
static const char unk_801ABA24[] = "next_cut_scene=\"";
static const char unk_801ABA38[] = "goto_level=\"";

void ConfigureCutScene(s32 arg0, s32 arg1, s32 arg2, char *arg3)
{
    char path[128];
    char key[32];
    char name[64];
    char fileBuf[0x8000];
    s32 size;
    s32 intVal;
    f32 floatVal;
    char *buf;

    NuStrCpy(path, arg3);
    lbl_8040A768 = &lbl_801DF4E0[arg1];
    buf = fileBuf;
    size = NuFileLoadBuffer(path, buf, 0x8000);
    if (size != 0) {
        s32 skip = 0;
        if (lbl_8040A768->flags3C & 0x10) {
            skip = 1;
        }
        buf[size] = 0;
        if (!skip) {
            struct cutscene_cmd_s *cmd;
            char *p;
            char *found;
            s32 keyLen;

            lbl_8040A768->unk11 = 0xFF;
            lbl_8040A768->unk14 = -1.0f;
            lbl_8040A768->unk18 = -1.0f;
            lbl_8040A768->unk1C = -1.0f;
            lbl_8040A768->flags3C &= ~0x2040;
            lbl_8040A768->unk2C = 0;

            for (cmd = lbl_801DF348; cmd->name != NULL; cmd++) {
                p = NuStrIStr(buf, cmd->name);
                if (p != NULL && !cfg_in_anim_block(buf, p, lbl_801ABA10, lbl_801ABA1C)) {
                    p += NuStrLen(cmd->name);
                    if (cmd->flags & 4) {
                        cmd->cb((s32)p, 0.0f);
                    } else if (cmd->flags & 1) {
                        if (cfg_parse_int(p, &intVal) != 0) {
                            cmd->cb(intVal, 0.0f);
                        }
                    } else if (cmd->flags & 2) {
                        if (cfg_parse_float(p, &floatVal) != 0) {
                            cmd->cb(0, floatVal);
                        }
                    } else {
                        cmd->cb(0, 0.0f);
                    }
                }
            }

            if (lbl_8040A768->unk14 > lbl_8040A768->unk18) {
                lbl_8040A768->unk14 = lbl_8040A768->unk18;
            }

            lbl_8040A768->nextCutScene = -1;
            NuStrCpy(key, lbl_801ABA24);
            found = buf;
            keyLen = NuStrLen(key);
            found = NuStrIStr(found, key);
            if (found != NULL) {
                found += keyLen;
                if (cfg_parse_ident((u8 *)found, name, 48) > 0) {
                    lbl_8040A768->nextCutScene = FindCutScene(name);
                }
            }

            lbl_8040A768->gotoLevel = -1;
            NuStrCpy(key, lbl_801ABA38);
            found = buf;
            keyLen = NuStrLen(key);
            found = NuStrIStr(found, key);
            if (found != NULL) {
                found += keyLen;
                if (cfg_parse_ident((u8 *)found, name, 48) > 0) {
                    if (NuStrICmp(lbl_801AADF8, name) == 0) {
                        lbl_8040A768->gotoLevel = 0x7B;
                    } else {
                        intVal = 0;
                        while (lbl_8040A768->gotoLevel == -1 && intVal < 0x7F) {
                            if (NuStrICmp(lbl_801D68EC[intVal].name, name) == 0) {
                                lbl_8040A768->gotoLevel = intVal;
                            } else {
                                intVal++;
                            }
                        }
                    }
                }
            }
        }
    }
}







/* Retail .rodata 0x801ABA50..0x801ABB58 (between ConfigureCutScene and ConfigureBlowUps) */
static const char unk_801ABA50[] = "force_name=\"";
static const u32 unk_801ABA60[3] = { 0x2C6F6666, 0, 0x2C6F6E00 };
static const char unk_801ABA6C[] = ",obstacle_trigger";
static const char unk_801ABA80[] = ",force_trigger";
static const char unk_801ABA90[] = "part_effect_name=\"";
static const char unk_801ABAA4[] = "player_speed=";
static const char unk_801ABAB4[] = "magnitude=";
static const char unk_801ABAC0[] = "gravity=";
static const char unk_801ABACC[] = "no_terrain";
static const char unk_801ABAD8[] = "add_within_bounds=";
static const char unk_801ABAEC[] = "add_explosion";
static const char unk_801ABAFC[] = "add_push_explosion";
static const char unk_801ABB10[] = "explode_radius=";
static const u32 unk_801ABB20[2] __attribute__((section(".rodata"))) = { 0x6D696E69, 0x6B697400 };
static const char unk_801ABB28[] = "Ran out of buffer space in ConfigureBlupUps.";

s32 ConfigureBlowUps(struct level_blup_s *arg0, char *arg1)
{
    char startTag[64];
    char endTag[64];
    char key[64];
    char subKey[64];
    char name[64];
    struct blupup_s *blup;
    char *blockStart;
    char *nextStart;
    char *blockEnd;
    char saved;
    char *found;
    char *scan;
    s32 keyLen;
    s32 n;
    f32 fval;

    if (arg1 == NULL) {
        return 0;
    }

    arg0->bufCur = (arg0->bufCur + 3) & ~3;
    blup = (struct blupup_s *)arg0->bufCur;
    arg0->blupups = blup;
    NuStrCpy(startTag, lbl_801AA81C);
    NuStrCpy(endTag, lbl_801AA82C);

loop:
    arg1 = NuStrIStr(arg1, startTag);
    if (arg1 != NULL) {
        blockStart = arg1 + NuStrLen(startTag);
        nextStart = NuStrIStr(blockStart, startTag);
        blockEnd = NuStrIStr(blockStart, endTag);
        if (blockEnd != NULL && (nextStart == NULL || nextStart >= blockEnd)) {
            saved = *blockEnd;
            *blockEnd = 0;
            blup->debris = -1;
            blup->partEffect = -1;
            blup->size = 0x24;
            blup->itemCount = 0;
            blup->unk1C = 0.0f;
            blup->sfx = -1;
            NuStrCpy(key, lbl_801ABA50);
            found = NuStrIStr(blockStart, key);
            if (found != NULL) {
                if (cfg_parse_ident((u8 *)(found + NuStrLen(key)), name, 32) > 0) {
                    blup->forceObj = (u8 *)FindForceObject(arg0, name, 0);
                    if (blup->forceObj != NULL) {
                        NuStrCpy(key, lbl_801AA908);
                        scan = blockStart;
                        keyLen = NuStrLen(key);
                    obj_loop:
                        scan = NuStrIStr(scan, key);
                        if (scan != NULL) {
                            n = cfg_parse_ident((u8 *)(scan + keyLen), name, 32);
                            if (n > 0) {
                                char *p2;
                                memset(&blup->items[blup->itemCount], 0, 0xC);
                                blup->items[blup->itemCount].flags = 0;
                                p2 = (scan + keyLen) + (n + 1);
                            flag_loop:
                                NuStrCpy(subKey, lbl_801ABA60);
                                if (NuStrIStr(p2, subKey) == p2) {
                                    blup->items[blup->itemCount].flags |= 1;
                                    p2 += NuStrLen(subKey);
                                    goto flag_loop;
                                }
                                NuStrCpy(subKey, lbl_801ABA68);
                                if (NuStrIStr(p2, subKey) == p2) {
                                    blup->items[blup->itemCount].flags |= 2;
                                    p2 += NuStrLen(subKey);
                                    goto flag_loop;
                                }
                                NuStrCpy(subKey, lbl_801ABA6C);
                                if (NuStrIStr(p2, subKey) == p2) {
                                    blup->items[blup->itemCount].flags |= 4;
                                    p2 += NuStrLen(subKey);
                                    goto flag_loop;
                                }
                                NuStrCpy(subKey, lbl_801ABA80);
                                if (NuStrIStr(p2, subKey) == p2) {
                                    blup->items[blup->itemCount].flags |= 8;
                                    p2 += NuStrLen(subKey);
                                    goto flag_loop;
                                }

                                if (blup->items[blup->itemCount].flags & 4) {
                                    blup->items[blup->itemCount].obj = FindObstacle(arg0, name);
                                } else if (blup->items[blup->itemCount].flags & 8) {
                                    blup->items[blup->itemCount].obj = (void *)FindForceObject(arg0, name, 0);
                                } else {
                                    NuSpecialFind(arg0->scene, &blup->items[blup->itemCount], name, 1);
                                }
                                if (NuSpecialExists(&blup->items[blup->itemCount]) != 0) {
                                    blup->size += 0x10;
                                    blup->itemCount++;
                                }
                                scan += keyLen + n + 1;
                            } else {
                                scan += n;
                            }
                            goto obj_loop;
                        }

                        NuStrCpy(key, lbl_801AAABC);
                        found = NuStrIStr(blockStart, key);
                        if (found != NULL) {
                            if (cfg_parse_ident_space(found + NuStrLen(key), name, 32) > 0) {
                                blup->sfx = PauseMenu_HandleEntry1(name);
                            }
                        }

                        NuStrCpy(key, lbl_801AB4F4);
                        found = NuStrIStr(blockStart, key);
                        if (found != NULL) {
                            if (cfg_parse_ident_space(found + NuStrLen(key), name, 32) > 0) {
                                blup->debris = FindGameDebris(arg0->debrisMgr, name);
                            }
                        }

                        NuStrCpy(key, lbl_801ABA90);
                        found = NuStrIStr(blockStart, key);
                        if (found != NULL) {
                            if (cfg_parse_ident_space(found + NuStrLen(key), name, 32) > 0) {
                                blup->partEffect = FindPartDebris(arg0->partMgr, name);
                            }
                        }

                        blup->flags = 0;
                        blup->unk10 = 1.0f;
                        blup->unk14 = 0.0f;
                        blup->unk18 = -5.0f;
                        blup->unk20 = 0.75f;

                        if (cfg_get_float(blockStart, lbl_801ABAA4, &fval)) {
                            blup->unk14 = fval;
                        }
                        if (cfg_get_float(blockStart, lbl_801ABAB4, &fval) && fval > 0.0f) {
                            blup->unk10 = fval;
                        }
                        if (cfg_get_float(blockStart, lbl_801ABAC0, &fval)) {
                            blup->unk18 = fval;
                        }
                        if (NuStrIStr(blockStart, lbl_801ABACC) != NULL) {
                            blup->flags |= 1;
                        }
                        if (NuStrIStr(blockStart, lbl_801AB174) != NULL) {
                            blup->flags |= 2;
                        }
                        if (cfg_get_float(blockStart, lbl_801ABAD8, &fval)) {
                            blup->unk1C = fn_8000ED40(fval);
                        }
                        if (NuStrIStr(blockStart, lbl_801ABAEC) != NULL) {
                            blup->flags |= 4;
                        }
                        if (NuStrIStr(blockStart, lbl_801ABAFC) != NULL) {
                            blup->flags |= 0x14;
                        }
                        if (cfg_get_float(blockStart, lbl_801ABB10, &fval)) {
                            blup->unk20 = fn_8000ED40(fval);
                        }
                        if (NuStrIStr(blockStart, lbl_801ABB20) != NULL) {
                            blup->flags |= 8;
                        }
                        if (blup->sfx != -1) {
                            fn_800E3928(arg0, blup->forceObj + 0x10, 0, blup->sfx);
                        }
                        if (blup->flags & 8) {
                            arg0->minikitCount++;
                        }
                        blup = (struct blupup_s *)((u8 *)blup + blup->size);
                        arg0->blupupCount++;
                    }
                }
            }
            *blockEnd = saved;
            arg1 = blockEnd + NuStrLen(endTag);
        } else {
            arg1 = arg1 + NuStrLen(startTag);
        }
        goto loop;
    }

    if (arg0->blupupCount > 0) {
        arg0->bufCur = ((u32)blup + 15) & ~15;
    } else {
        arg0->blupups = NULL;
    }
    if (arg0->bufCur > arg0->bufEnd) {
        NuErrorProlog(lbl_801AA72C, 0x1526)(str_Assert_ConfigureBlupUps_BufferOverflow);
    }
    return 1;
}







s32 ConfigureDoorTriggers(struct level_door_s *arg0, char *arg1)
{
    char startTag[64];
    char endTag[64];
    char key[64];
    char name[64];
    struct doortrigger_s *door;
    char *blockStart;
    char *nextStart;
    char *blockEnd;
    char saved;
    char *found;
    char *scan;
    s32 keyLen;
    s32 forceCount;
    s32 i;
    s32 j;

    if (arg1 == NULL || arg0->scene == 0) {
        return 0;
    }

    arg0->bufCur = (arg0->bufCur + 3) & ~3;
    door = (struct doortrigger_s *)arg0->bufCur;
    arg0->doors = door;
    arg0->doorCount = 0;
    NuStrCpy(startTag, lbl_801AA7A4);
    NuStrCpy(endTag, lbl_801AA7B8);

loop:
    arg1 = NuStrIStr(arg1, startTag);
    if (arg1 != NULL) {
        memset(door, 0, sizeof(struct doortrigger_s));
        blockStart = arg1 + NuStrLen(startTag);
        nextStart = NuStrIStr(blockStart, startTag);
        blockEnd = NuStrIStr(blockStart, endTag);
        if (blockEnd != NULL && (nextStart == NULL || nextStart >= blockEnd)) {
            saved = *blockEnd;
            *blockEnd = 0;
            door->triggerCount = 0;
            NuStrCpy(key, lbl_801ABB68);
            keyLen = NuStrLen(key);
            found = NuStrIStr(blockStart, key);
            if (found != NULL) {
                if (cfg_parse_ident((u8 *)(found + keyLen), name, 32) > 0) {
                    door->door = FindObstacle(arg0, name);
                    if (door->door != NULL) {
                        NuStrCpy(key, lbl_801ABB70);
                        keyLen = NuStrLen(key);
                        scan = blockStart;
                    trig_loop:
                        found = NuStrIStr(scan, key);
                        if (found != NULL) {
                            i = cfg_parse_ident((u8 *)(found + keyLen), name, 32);
                            if (i > 0) {
                                door->triggers[door->triggerCount] = FindObstacle(arg0, name);
                                if (door->triggers[door->triggerCount] != NULL) {
                                    door->triggerCount++;
                                }
                                scan = found + keyLen + i + 1;
                            } else {
                                scan = found + i;
                            }
                            goto trig_loop;
                        }

                        NuStrCpy(key, lbl_801ABA50);
                        forceCount = 0;
                        keyLen = NuStrLen(key);
                        scan = blockStart;
                    force_loop:
                        if (forceCount < 2) {
                            found = NuStrIStr(scan, key);
                            if (found != NULL) {
                                i = cfg_parse_ident((u8 *)(found + keyLen), name, 32);
                                if (i > 0) {
                                    door->forces[forceCount] = FindForceObject(arg0, name, 0);
                                    if (door->forces[forceCount] != 0) {
                                        forceCount++;
                                    }
                                    scan = found + keyLen + i + 1;
                                } else {
                                    scan = found + i;
                                }
                                goto force_loop;
                            }
                        }

                        if (NuStrIStr(blockStart, lbl_801ABB7C) != NULL) {
                            door->flags |= 1;
                        }
                        if (lbl_804091F8 != 0) {
                            s32 val;
                            if (cfg_get_int(blockStart, lbl_801ABB88, &val)) {
                                door->unk8 = val;
                                for (i = door->unk8; i < door->triggerCount; i++) {
                                    for (j = 0; j < door->triggers[i]->count1E; j++) {
                                        NuSpecialSetVisibility(&door->triggers[i]->items[j], 0);
                                    }
                                }
                                door->triggerCount = door->unk8;
                            }
                        }
                        door->size = door->triggerCount * 4 + 0x14;
                        door = (struct doortrigger_s *)((u8 *)door + door->size);
                        arg0->doorCount++;
                    }
                }
            }
            *blockEnd = saved;
            arg1 = blockEnd + NuStrLen(endTag);
        } else {
            arg1 = arg1 + NuStrLen(startTag);
        }
        goto loop;
    }

    if (arg0->doorCount > 0) {
        arg0->bufCur = ((u32)door + 15) & ~15;
    } else {
        arg0->doors = NULL;
    }
    if (arg0->bufCur > arg0->bufEnd) {
        NuErrorProlog(lbl_801AA72C, 0x15C3)(str_Assert_ConfigureDoorTriggers_BufferOverflow);
    }
    return 1;
}

s32 ConfigureZipUps(struct level_cfg_s *arg0, char *arg1)
{
    char startTag[64];
    char endTag[64];
    char key[64];
    char name[64];
    struct zipup_s *zipup;
    char *blockStart;
    char *nextStart;
    char *blockEnd;
    s32 saved;
    char *found;
    struct nuspline_s *spline;

    if (arg1 == NULL || arg0->scene == 0) {
        return 0;
    }

    arg0->bufCur = (arg0->bufCur + 3) & ~3;
    zipup = (struct zipup_s *)arg0->bufCur;
    arg0->zipups = zipup;
    NuStrCpy(startTag, lbl_801AA7E8);
    NuStrCpy(endTag, lbl_801AA7F4);

loop:
    arg1 = NuStrIStr(arg1, startTag);
    if (arg1 != NULL) {
        blockStart = arg1 + NuStrLen(startTag);
        nextStart = NuStrIStr(blockStart, startTag);
        blockEnd = NuStrIStr(blockStart, endTag);
        if (blockEnd != NULL && (nextStart == NULL || nextStart >= blockEnd)) {
            saved = *blockEnd;
            *blockEnd = 0;
            NuStrCpy(key, lbl_801AAC4C);
            found = NuStrIStr(blockStart, key);
            if (found != NULL) {
                if (cfg_parse_ident((u8 *)(found + NuStrLen(key)), name, 32) > 0) {
                    spline = NuSplineFind(arg0->scene, name);
                    zipup->spline = spline;
                    if (spline != NULL && spline->len == 3) {
                        zipup->unk8 = 0;
                        zipup->forceObj = 0;
                        NuStrCpy(key, lbl_801ABBCC);
                        found = NuStrIStr(blockStart, key);
                        if (found != NULL) {
                            if (cfg_parse_ident((u8 *)(found + NuStrLen(key)), name, 32) > 0) {
                                zipup->forceObj = FindForceObject(arg0, name, 0);
                            }
                        }
                        zipup->unk9 = -1;
                        NuStrCpy(key, lbl_801ABBD4);
                        found = NuStrIStr(blockStart, key);
                        if (found != NULL) {
                            s32 vals[2];
                            found += NuStrLen(key);
                            if (cfg_parse_ints(found, vals, 2) == 2 &&
                                vals[0] > 0 && vals[0] <= 64 &&
                                vals[1] > 0 && vals[1] <= 127) {
                                zipup->unk9 = vals[0] - 1;
                                zipup->unkA = vals[1] - 1;
                            }
                        }
                        zipup++;
                        arg0->zipupCount++;
                    }
                }
            }
            *blockEnd = saved;
            arg1 = blockEnd + NuStrLen(endTag);
        } else {
            arg1 = arg1 + NuStrLen(startTag);
        }
        goto loop;
    }

    if (arg0->zipupCount > 0) {
        arg0->bufCur = ((u32)zipup + 15) & ~15;
    } else {
        arg0->zipups = NULL;
    }
    if (arg0->bufCur > arg0->bufEnd) {
        NuErrorProlog(lbl_801AA72C, 0x1628)(str_Assert_ConfigureZipUps_BufferOverflow);
    }
    return 1;
}





/* Retail .rodata 0x801ABB68..0x801ABD30 (between ConfigureBlowUps and ConfigureRippleEffects) */
static const u32 unk_801ABB68[2] __attribute__((section(".rodata"))) = { 0x646F6F72, 0x3D220000 };
static const char unk_801ABB70[] = "trigger=\"";
static const char unk_801ABB7C[] = "no_finish";
static const char unk_801ABB88[] = "freeplay_count=";
static const char unk_801ABB98[] = "Ran out of buffer space in ConfigureDoorTriggers.";
static const u32 unk_801ABBCC[2] __attribute__((section(".rodata"))) = { 0x666F7263, 0x653D2200 };
static const char unk_801ABBD4[] = "trigger_chain=";
static const char unk_801ABBE4[] = "Ran out of buffer space in ConfigureZipUps.";
static const char unk_801ABC10[] = "rippleeffects_start";
static const char unk_801ABC24[] = "rippleeffects_end";
static const char unk_801ABC38[] = "texture_name=\"";
static const char unk_801ABC48[] = "effect_type=\"";
static const char unk_801ABC58[] = "start_colour_r=";
static const char unk_801ABC68[] = "start_colour_g=";
static const char unk_801ABC78[] = "start_colour_b=";
static const char unk_801ABC88[] = "start_colour_a=";
static const char unk_801ABC98[] = "end_colour_r=";
static const char unk_801ABCA8[] = "end_colour_g=";
static const char unk_801ABCB8[] = "end_colour_b=";
static const char unk_801ABCC8[] = "end_colour_a=";
static const u32 unk_801ABCD8[2] __attribute__((section(".rodata"))) = { 0x6C696665, 0x3D000000 };
static const char unk_801ABCE0[] = "start_radius=";
static const char unk_801ABCF0[] = "end_radius=";
static const char unk_801ABCFC[] = "Ran out of buffer space in ConfigureRippleEffects.";

s32 ConfigureRippleEffects(struct level_ripple_s *arg0, char *arg1)
{
    char startTag[64];
    char endTag[64];
    char name[64];
    char key[64];
    char subKey[64];
    struct ripple_s *ripple;
    char *blockStart;
    char *nextStart;
    char *blockEnd;
    char saved;
    char *scan;
    char *nextItem;
    char *found;
    s32 keyLen;
    s32 ival;
    f32 fval;
    s32 i;

    if (arg1 == NULL) {
        return 0;
    }

    ripple = (struct ripple_s *)arg0->bufCur;
    arg0->ripples = ripple;
    NuStrCpy(startTag, lbl_801ABC10);
    NuStrCpy(endTag, lbl_801ABC24);

loop:
    arg1 = NuStrIStr(arg1, startTag);
    if (arg1 != NULL) {
        blockStart = arg1 + NuStrLen(startTag);
        nextStart = NuStrIStr(blockStart, startTag);
        blockEnd = NuStrIStr(blockStart, endTag);
        if (blockEnd != NULL && (nextStart == NULL || nextStart >= blockEnd)) {
            saved = *blockEnd;
            *blockEnd = 0;
            arg0->rippleCount = 0;
            scan = blockStart;
        inner_loop:
            if (arg0->rippleCount < 2) {
                NuStrCpy(key, lbl_801ABC38);
                keyLen = NuStrLen(key);
                if (scan != NULL) {
                    scan = NuStrIStr(scan, key);
                    i = cfg_parse_ident((u8 *)(scan + keyLen), name, 16);
                    if (i > 0) {
                        ripple = &arg0->ripples[arg0->rippleCount];
                        NuStrCpy(ripple->name, name);
                        scan += keyLen + NuStrLen(name);
                        nextItem = NuStrIStr(scan, key);

                        NuStrCpy(subKey, lbl_801ABC48);
                        found = NuStrIStr(scan, subKey);
                        if (found != NULL) {
                            if (cfg_parse_ident_space(found + NuStrLen(subKey), name, 32) > 0) {
                                s32 idx = LookupRippleEffectIndex(name);
                                if (idx != -1) {
                                    lbl_8040B1A0[idx] = arg0->rippleCount;
                                }
                            }
                        }

                        arg0->rippleCount++;

                        if (cfg_get_int(scan, lbl_801ABC58, &ival)) {
                            ripple->unk0 = ival;
                        } else {
                            ripple->unk0 = 0x40;
                        }
                        if (cfg_get_int(scan, lbl_801ABC68, &ival)) {
                            ripple->unk1 = ival;
                        } else {
                            ripple->unk1 = 0x40;
                        }
                        if (cfg_get_int(scan, lbl_801ABC78, &ival)) {
                            ripple->unk2 = ival;
                        } else {
                            ripple->unk2 = 0x40;
                        }
                        if (cfg_get_int(scan, lbl_801ABC88, &ival)) {
                            ripple->unk3 = ival;
                        } else {
                            ripple->unk3 = 0xFF;
                        }
                        if (cfg_get_int(scan, lbl_801ABC98, &ival)) {
                            ripple->unk4 = ival;
                        } else {
                            ripple->unk4 = 0;
                        }
                        if (cfg_get_int(scan, lbl_801ABCA8, &ival)) {
                            ripple->unk5 = ival;
                        } else {
                            ripple->unk5 = 0;
                        }
                        if (cfg_get_int(scan, lbl_801ABCB8, &ival)) {
                            ripple->unk6 = ival;
                        } else {
                            ripple->unk6 = 0;
                        }
                        if (cfg_get_int(scan, lbl_801ABCC8, &ival)) {
                            ripple->unk7 = ival;
                        } else {
                            ripple->unk7 = 0;
                        }

                        if (cfg_get_float(scan, lbl_801ABCD8, &fval)) {
                            ripple->unk8 = fval;
                        } else {
                            ripple->unk8 = 2.0f;
                        }
                        if (cfg_get_float(scan, lbl_801ABCE0, &fval)) {
                            ripple->unkC = fval;
                        } else {
                            ripple->unkC = 0.0f;
                        }
                        if (cfg_get_float(scan, lbl_801ABCF0, &fval)) {
                            ripple->unk10 = fval;
                        } else {
                            ripple->unk10 = 1.0f;
                        }

                        scan = nextItem;
                    } else {
                        scan += keyLen + i + 1;
                    }
                    goto inner_loop;
                }
            }
            *blockEnd = saved;
            arg1 = blockEnd + NuStrLen(endTag);
        } else {
            arg1 = arg1 + NuStrLen(startTag);
        }
        goto loop;
    }

    if (arg0->rippleCount > 0) {
        arg0->bufCur = ((u32)&arg0->ripples[arg0->rippleCount] + 15) & ~15;
    } else {
        arg0->ripples = NULL;
    }

    for (i = 0; i < arg0->rippleCount; i++) {
        fn_8010B7D8(arg0->ripples[i].name, &arg0->ripples[i].unk28, &arg0->bufCur, &arg0->bufEnd);
    }

    if (arg0->bufCur > arg0->bufEnd) {
        NuErrorProlog(lbl_801AA72C, 0x173F)(str_Assert_ConfigureRippleEffects_BufferOverflow);
    }
    return 1;
}








s32 ConfigureForceSfx(struct level_forcesfx_s *arg0, char *arg1)
{
    char startTag[64];
    char endTag[64];
    char name[64];
    char key[64];
    s32 done[128];
    s32 i;
    char *blockStart;
    char *nextStart;
    char *blockEnd;
    char saved;
    char *scan;
    s32 keyLen;
    s32 n;
    struct force_obj_s *fobj;

    memset(done, 0, sizeof(done));
    if (arg1 == NULL) {
        return 0;
    }

    NuStrCpy(startTag, lbl_801ABD3C);
    NuStrCpy(endTag, lbl_801ABD4C);
    for (i = 0; i < arg0->forceObjCount; i++) {
        fobj = &arg0->forceObjs[i];
        fobj->processSfx = -1;
        fobj->completeSfx = -1;
        fobj->returnSfx = -1;
    }

loop:
    arg1 = NuStrIStr(arg1, startTag);
    if (arg1 != NULL) {
        blockStart = arg1 + NuStrLen(startTag);
        nextStart = NuStrIStr(blockStart, startTag);
        blockEnd = NuStrIStr(blockStart, endTag);
        if (blockEnd != NULL && (nextStart == NULL || nextStart >= blockEnd)) {
            saved = *blockEnd;
            *blockEnd = 0;
            scan = blockStart;
        inner_loop:
            NuStrCpy(key, lbl_801ABD5C);
            keyLen = NuStrLen(key);
            if (scan != NULL) {
                scan = NuStrIStr(scan, key);
                if (scan != NULL) {
                    n = cfg_parse_ident((u8 *)(scan + keyLen), name, 22);
                    if (n > 0 && scan != NULL) {
                        fobj = (struct force_obj_s *)FindForceObject(arg0, name, 0);
                        scan += keyLen + NuStrLen(name);
                        if (fobj != NULL) {
                            NuStrCpy(key, lbl_801ABD68);
                            keyLen = NuStrLen(key);
                            if (scan != NULL) {
                                scan = NuStrIStr(scan, key);
                                if (scan != NULL) {
                                    if (cfg_parse_ident((u8 *)(scan + keyLen), name, 32) > 0 && scan != NULL) {
                                        fobj->processSfx = -1;
                                        fobj->processSfx = PauseMenu_HandleEntry1(name);
                                        scan += keyLen + NuStrLen(name);
                                    }
                                }
                            }
                            NuStrCpy(key, lbl_801ABD78);
                            keyLen = NuStrLen(key);
                            if (scan != NULL) {
                                scan = NuStrIStr(scan, key);
                                if (scan != NULL) {
                                    if (cfg_parse_ident((u8 *)(scan + keyLen), name, 32) > 0 && scan != NULL) {
                                        fobj->completeSfx = -1;
                                        fobj->completeSfx = PauseMenu_HandleEntry1(name);
                                        scan += keyLen + NuStrLen(name);
                                    }
                                }
                            }
                            NuStrCpy(key, lbl_801ABD88);
                            keyLen = NuStrLen(key);
                            if (scan != NULL) {
                                scan = NuStrIStr(scan, key);
                                if (scan != NULL) {
                                    if (cfg_parse_ident((u8 *)(scan + keyLen), name, 32) > 0 && scan != NULL) {
                                        fobj->returnSfx = -1;
                                        fobj->returnSfx = PauseMenu_HandleEntry1(name);
                                        scan += keyLen + NuStrLen(name);
                                        name[0] = 0;
                                    }
                                }
                            }
                            if (fobj->processSfx != -1) {
                                fn_800E3928(arg0, fobj->unk10, 0, fobj->processSfx);
                            }
                            if (fobj->completeSfx != -1) {
                                fn_800E3928(arg0, fobj->unk10, 0, fobj->completeSfx);
                            }
                            if (fobj->returnSfx != -1) {
                                fn_800E3928(arg0, fobj->unk10, 0, fobj->returnSfx);
                            }
                            if ((fobj->processSfx != -1 || fobj->completeSfx != -1 || fobj->returnSfx != 0) &&
                                fobj->unk4C->unk4 == 8 && done[fobj->unk4C->unk8] == 0) {
                                s32 j;
                                for (j = 0; j < fobj->unk6C->count; j++) {
                                    struct force_obj_s *other = fobj->unk6C->items[j];
                                    if (other != fobj) {
                                        if (other->processSfx == -1 && fobj->processSfx != -1) {
                                            other->processSfx = fobj->processSfx;
                                        }
                                        if (other->completeSfx == -1 && fobj->completeSfx != -1) {
                                            other->completeSfx = fobj->completeSfx;
                                        }
                                        if (other->returnSfx == -1 && fobj->returnSfx != -1) {
                                            other->returnSfx = fobj->returnSfx;
                                        }
                                    }
                                }
                                done[fobj->unk4C->unk8] = 1;
                            }
                        }
                    } else {
                        scan += keyLen + n + 1;
                    }
                }
                goto inner_loop;
            }
            *blockEnd = saved;
            arg1 = blockEnd + NuStrLen(endTag);
        } else {
            arg1 = arg1 + NuStrLen(startTag);
        }
        goto loop;
    }

    return 1;
}

/* Retail .rodata 0x801ABD3C..0x801ABDE8 (between ConfigureRippleEffects and ConfigureTubes) */
static const char unk_801ABD3C[] = "forcesfx_start";
static const char unk_801ABD4C[] = "forcesfx_end";
static const char unk_801ABD5C[] = "forcename=\"";
static const char unk_801ABD68[] = "processsfx=\"";
static const char unk_801ABD78[] = "completesfx=\"";
static const char unk_801ABD88[] = "returnsfx=\"";
static const char unk_801ABD94[] = "tube_start";
static const char unk_801ABDA0[] = "tube_end";
static const char unk_801ABDAC[] = "trigger_force=\"";
static const char unk_801ABDBC[] = "Ran out of buffer space in ConfigureTubes.";

s32 ConfigureTubes(struct level_cfg_s *arg0, char *arg1)
{
    char startTag[64];
    char endTag[64];
    char key[64];
    char name[64];
    struct tube_s *tube;
    char *blockStart;
    char *nextStart;
    char *blockEnd;
    char saved;
    char *found;
    struct nuspline_s *spline;
    s32 keyLen;
    f32 speed;

    if (arg1 == NULL) {
        return 0;
    }

    tube = (struct tube_s *)arg0->bufCur;
    arg0->tubes = tube;
    NuStrCpy(startTag, lbl_801ABD94);
    NuStrCpy(endTag, lbl_801ABDA0);

loop:
    arg1 = NuStrIStr(arg1, startTag);
    if (arg1 != NULL) {
        blockStart = arg1 + NuStrLen(startTag);
        nextStart = NuStrIStr(blockStart, startTag);
        blockEnd = NuStrIStr(blockStart, endTag);
        if (blockEnd != NULL && (nextStart == NULL || nextStart >= blockEnd)) {
            saved = *blockEnd;
            *blockEnd = 0;
            NuStrCpy(key, lbl_801AAC4C);
            found = NuStrIStr(blockStart, key);
            if (found != NULL) {
                keyLen = NuStrLen(key);
                if (cfg_parse_ident((u8 *)(found + keyLen), name, 128) > 0) {
                    spline = NuSplineFind(arg0->scene, name);
                    if (spline != NULL && spline->len == 3) {
                        if (keyLen < 15) {
                            NuStrCpy(tube->name, name);
                        }
                        tube->unk10 = *(f32 *)(spline->pts + spline->ptSize);
                        tube->unk14 = *(f32 *)(spline->pts + spline->ptSize + 8);
                        tube->unk18 = *(f32 *)(spline->pts + spline->ptSize + 4);
                        tube->unk1C = *(f32 *)(spline->pts + spline->ptSize * 2 + 4);
                        tube->unk20 = fn_8000CDFC(spline->pts + spline->ptSize, spline->pts, 0);
                        tube->unk2C = 0;
                        if (cfg_get_float(blockStart, lbl_801AB8D0, &speed)) {
                            tube->unk24 = speed;
                        } else {
                            tube->unk24 = 1.0f;
                        }
                        tube->forceObj = 0;
                        NuStrCpy(key, lbl_801ABDAC);
                        found = NuStrIStr(blockStart, key);
                        if (found != NULL) {
                            if (cfg_parse_ident((u8 *)(found + NuStrLen(key)), name, 64) > 0) {
                                tube->forceObj = FindForceObject(arg0, name, 0);
                            }
                        }
                        tube->unk2D = -1;
                        NuStrCpy(key, lbl_801ABBD4);
                        found = NuStrIStr(blockStart, key);
                        if (found != NULL) {
                            s32 vals[2];
                            found += NuStrLen(key);
                            if (cfg_parse_ints(found, vals, 2) == 2 &&
                                vals[0] > 0 && vals[0] <= 64 &&
                                vals[1] > 0 && vals[1] <= 127) {
                                tube->unk2D = vals[0] - 1;
                                tube->unk2E = vals[1] - 1;
                            }
                        }
                        tube++;
                        arg0->tubeCount++;
                    }
                }
            }
            *blockEnd = saved;
            arg1 = blockEnd + NuStrLen(endTag);
        } else {
            arg1 = arg1 + NuStrLen(startTag);
        }
        goto loop;
    }

    if (arg0->tubeCount > 0) {
        arg0->bufCur = ((u32)tube + 15) & ~15;
    } else {
        arg0->tubes = NULL;
    }
    if (arg0->bufCur > arg0->bufEnd) {
        NuErrorProlog(lbl_801AA72C, 0x1981)(str_Assert_ConfigureTubes_BufferOverflow);
    }
    return 1;
}


s32 ConfigureSfxRemove(u8 *arg0, char *text)
{
    char openTag[64];
    char closeTag[64];
    char token[64];
    char *p;
    char *nextStart;
    char *end;
    char saved;
    s32 len;
    s32 id;

    if (text == NULL)
        return 0;

    NuStrCpy(openTag, lbl_801ABDEC);
    NuStrCpy(closeTag, lbl_801ABDFC);
    fn_8006DB64(arg0 + 0x1D9C);

loop:
    text = NuStrIStr(text, openTag);
    if (text != NULL) {
        p = text + NuStrLen(openTag);
        nextStart = NuStrIStr(p, openTag);
        end = NuStrIStr(p, closeTag);
        if (end != NULL && (nextStart == NULL || nextStart >= end)) {
            saved = *end;
            *end = 0;
            while (*p != 0) {
                while (*p == '\t' || *p == '\n' || *p == '\r' || *p == ' ')
                    p++;
                len = 0;
                while (((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') ||
                        (*p >= '0' && *p <= '9') || *p == '_' || *p == '-') &&
                       len < 63) {
                    token[len++] = *p++;
                }
                token[len] = 0;
                id = PauseMenu_HandleEntry1(token);
                if (id != -1)
                    fn_8006DAC8(arg0 + 0x1D9C, id);
            }
            *end = saved;
            text = end + NuStrLen(closeTag);
        } else {
            text = text + NuStrLen(openTag);
        }
        goto loop;
    }
    return 1;
}


s32 fn_8011A83C(s32 *argc, char ***argv)
{
    lbl_8040B258 = 0;
    if (NuStrICmp(**argv, str_GameVar_COINTOTAL) == 0) {
        ++*argv;
        if (--*argc != 0) {
            s32 total = lbl_8040B258 = NuAToI(**argv);

            if (total < 0)
                total = 0;
            if (total > 1000000000)
                total = 1000000000;
            lbl_8040B258 = total;
        }
    } else if (NuStrICmp(**argv, str_GameVar_LEVEL) == 0) {
        ++*argv;
        if (--*argc != 0)
            NuStrCpy(lbl_801DC9F4, **argv);
    } else if (NuStrICmp(**argv, str_GameVar_NOSOUND) == 0) {
        lbl_804086E8 = 1;
    } else {
        return 0;
    }
    return 1;
}


void LoadLevelConfigFile(struct lbl_80409410_s *level)
{
    char path[128];
    s32 size;

    if (level->unk1A8->flags & 0x4000) {
        NuStrCpy(path, lbl_801AA44C);
    } else {
        sprintf(path, lbl_801AA468, (char *)&level->pad0[0x80]);
    }

    size = NuFileLoadBuffer(path, lbl_803ED4E0, 0x10000);
    level->configSize = size;
    if (size > 0) {
        lbl_803ED4E0[size] = '\0';
    }
}

/* Retail .rodata 0x801ABDEC..0x801ABE28 (after ConfigureTubes) */
static const char unk_801ABDEC[] = "sfxremove_start";
static const char unk_801ABDFC[] = "sfxremove_end";
static const char unk_801ABE0C[] = "COINTOTAL";
static const u32 unk_801ABE18[4] = { 0x4C455645, 0x4C000000, 0x4E4F534F, 0x554E4400 };

extern char lbl_801AB4D8[];
extern char lbl_801AB4E8[];
extern char lbl_801AB500[];
extern char lbl_801AB514[];
extern char lbl_801AB52C[];
extern char lbl_801AB544[];
extern char lbl_801AB560[];
extern char lbl_801AB568[];
extern char lbl_801AB570[];
extern char lbl_801AB57C[];
extern char lbl_801AB58C[];
extern char lbl_801AB594[];
extern char lbl_801AB59C[];
extern char lbl_801AB5A4[];
extern char lbl_801AB5AC[];
extern char lbl_801AB5B4[];
extern char lbl_801AB5BC[];
extern char lbl_801AB5CC[];
extern char lbl_801AB5DC[];
extern char lbl_801AB5F4[];
extern char lbl_801AB60C[];
extern char lbl_801AB618[];
extern char lbl_801AB620[];
extern char lbl_801AB628[];
extern char lbl_801AB63C[];
extern char lbl_801AB64C[];
extern char lbl_801AB65C[];
extern char lbl_801AB670[];
extern char lbl_801AB680[];
extern char lbl_801AB694[];
extern char lbl_801AB6A8[];
extern char lbl_801AB6BC[];
extern char lbl_801AB6D0[];
extern char lbl_801AB6DC[];
extern char lbl_801AB6E8[];
extern char lbl_801AB6F8[];
extern char lbl_801AB708[];
extern char lbl_801AB718[];
extern char lbl_801AB72C[];
extern char lbl_801AB738[];
extern s32 lbl_80408F74;
extern u16 lbl_8040B1B4;

struct anim_effect_info_s {
    u8 pad0[4];
    u16 unk4;
};

struct anim_effect_entry_s {
    s16 animIdx;
    s16 debris;
    u16 unk4;
    u8 bitsOn;
    u8 bitsOff;
    f32 frame;
    f32 frame2;
    f32 particleRate;
    u32 flags;
    u16 locators;
    u8 random;
    u8 numParticles;
    f32 rumble;
    f32 buzz;
    f32 judder;
    s16 sfx;
    u16 surfaces;
    f32 minVal;
    f32 maxVal;
};

extern const f32 lbl_801AB744[];
extern const f32 lbl_801AB748[];
extern const f32 lbl_801AB74C[];



void ExtractAnimEffectEntries(char *text, struct anim_effect_info_s *info, s16 animIdx, struct anim_effect_entry_s *entries, s32 *entryCount)
{
    char startTag[32];
    char endTag[32];
    char nameBuf[32];
    char keyBuf[32];
    s32 ints[32];
    s32 intVal;
    f32 floatVal;
    s32 found;

    NuStrCpy(startTag, lbl_801AB4D8);
    NuStrCpy(endTag, lbl_801AB4E8);
    found = 0;

loop:
    text = NuStrIStr(text, startTag);
    if (text != NULL && *entryCount < 32) {
        char *block = text + NuStrLen(startTag);
        char *nextStart = NuStrIStr(block, startTag);
        char *end = NuStrIStr(block, endTag);
        if (end != NULL && (nextStart == NULL || nextStart >= end)) {
            char saved = *end;
            struct anim_effect_entry_s *entry;
            char *p;

            *end = 0;
            entry = &entries[*entryCount];
            entry->animIdx = animIdx;
            entry->debris = -1;
            entry->unk4 = info->unk4;
            entry->frame = lbl_801AB744[0];
            entry->frame2 = lbl_801AB744[0];
            entry->flags = 0;
            entry->locators = 0;
            entry->random = 0;
            entry->numParticles = 0;
            entry->rumble = lbl_801AB748[0];
            entry->buzz = lbl_801AB748[0];
            entry->judder = lbl_801AB748[0];
            entry->sfx = -1;
            entry->surfaces = 0xFFFF;
            entry->minVal = lbl_801AB748[0];
            entry->maxVal = lbl_801AB748[0];
            entry->bitsOn = 0;
            entry->bitsOff = 0;

            NuStrCpy(keyBuf, lbl_801AB4F4);
            p = NuStrIStr(block, keyBuf);
            if (p != NULL) {
                intVal = cfg_parse_ident_space(p + NuStrLen(keyBuf), nameBuf, 16);
                if (intVal > 0) {
                    if (lbl_80408F74 != 0) {
                        entry->debris = FindGameDebris(lbl_80408F74, nameBuf);
                    } else {
                        entry->debris = -1;
                    }
                }
            }

            if (NuStrIStr(block, lbl_801AB500) != NULL) {
                entry->flags |= 0x10;
            }
            if (NuStrIStr(block, lbl_801AB514) != NULL) {
                entry->flags |= 0x20;
            } else if (NuStrIStr(block, lbl_801AB52C) != NULL) {
                entry->flags |= 0x40;
            } else if (NuStrIStr(block, lbl_801AB544) != NULL) {
                entry->flags |= 0x80;
            }

            if (NuStrIStr(block, lbl_801AB560) != NULL) {
                entry->flags |= 0x100;
            } else if (NuStrIStr(block, lbl_801AB568) != NULL) {
                entry->flags |= 0x200;
            }

            if (NuStrIStr(block, lbl_801AB570) != NULL) {
                entry->flags |= 0x400;
            }

            if (cfg_get_int(block, lbl_801AB57C, &intVal) && intVal > 0) {
                entry->numParticles = intVal;
                entry->flags |= 1;
            }

            if (cfg_get_float(block, lbl_801AB58C, &floatVal) && floatVal > lbl_801AB744[0]) {
                entry->frame = floatVal;
            }
            if (cfg_get_float(block, lbl_801AB594, &floatVal) && floatVal > lbl_801AB744[0]) {
                entry->frame2 = floatVal;
            }
            if (cfg_get_float(block, lbl_801AB59C, &floatVal)) {
                f32 v = floatVal;
                asm("" : "+f"(v));
                if (v < lbl_801AB748[0]) {
                    floatVal = lbl_801AB748[0];
                } else if (v > lbl_801AB744[0]) {
                    floatVal = lbl_801AB744[0];
                }
                entry->random = (s32)(floatVal * lbl_801AB74C[0]);
            }
            if (cfg_get_float(block, lbl_801AB5A4, &floatVal)) {
                if (floatVal != lbl_801AB748[0]) {
                    entry->rumble = fn_8000ED40(floatVal);
                    if (entry->rumble > lbl_801AB744[0]) {
                        entry->rumble = lbl_801AB744[0];
                    }
                }
            }
            if (cfg_get_float(block, lbl_801AB5AC, &floatVal)) {
                if (floatVal != lbl_801AB748[0]) {
                    entry->buzz = fn_8000ED40(floatVal);
                }
            }
            if (cfg_get_float(block, lbl_801AB5B4, &floatVal)) {
                if (floatVal != lbl_801AB748[0]) {
                    entry->judder = floatVal;
                }
            }

            if (NuStrIStr(block, lbl_801AB5BC) != NULL) {
                entry->flags |= 4;
            } else if (NuStrIStr(block, lbl_801AB5CC) != NULL) {
                entry->flags |= 8;
            }

            if (cfg_get_float(block, lbl_801AB5DC, &floatVal)) {
                if (floatVal > lbl_801AB748[0]) {
                    entry->particleRate = floatVal;
                    entry->flags |= 1;
                }
            }
            if (cfg_get_float(block, lbl_801AB5F4, &floatVal)) {
                if (floatVal > lbl_801AB748[0]) {
                    entry->particleRate = floatVal;
                    entry->flags |= 0x800001;
                }
            }

            NuStrCpy(keyBuf, lbl_801AB60C);
            p = NuStrIStr(block, keyBuf);
            if (p != NULL) {
                s32 count = cfg_parse_ints(p + NuStrLen(keyBuf), ints, 32);
                for (intVal = 0; intVal < count; intVal++) {
                    if (ints[intVal] >= 0 && ints[intVal] < 16) {
                        entry->locators |= 1 << ints[intVal];
                    }
                }
            }

            NuStrCpy(keyBuf, lbl_801AAABC);
            p = NuStrIStr(block, keyBuf);
            if (p != NULL) {
                intVal = cfg_parse_ident_space(p + NuStrLen(keyBuf), nameBuf, 32);
                if (intVal > 0) {
                    entry->sfx = PauseMenu_HandleEntry1(nameBuf);
                    if (entry->sfx != -1) {
                        if (NuStrIStr(block, lbl_801AB618) == NULL) {
                            entry->flags |= 0x8000;
                        }
                        if (cfg_get_float(block, lbl_801AB620, &floatVal)) {
                            if (floatVal > lbl_801AB748[0]) {
                                entry->minVal = floatVal;
                                entry->flags |= 0x10000;
                            }
                        }
                    }
                }
            }

            if (NuStrIStr(block, lbl_801AB628) != NULL) {
                entry->surfaces = ~lbl_8040B1B4;
            }

            if (NuStrIStr(block, lbl_801AB63C) != NULL) {
                entry->flags |= 0x2000;
            } else if (NuStrIStr(block, lbl_801AB64C) != NULL) {
                entry->flags |= 0x1000;
            } else if (NuStrIStr(block, lbl_801AB65C) != NULL) {
                entry->flags |= 0x800;
            } else if (NuStrIStr(block, lbl_801AB670) != NULL) {
                entry->flags |= 0x4000;
            }

            if (NuStrIStr(block, lbl_801AB680) != NULL) {
                entry->flags |= 0x40000;
            } else if (NuStrIStr(block, lbl_801AB694) != NULL) {
                entry->flags |= 0x100000;
            }

            if (NuStrIStr(block, lbl_801AB6A8) != NULL) {
                entry->flags |= 0x80000;
            } else if (NuStrIStr(block, lbl_801AB6BC) != NULL) {
                entry->flags |= 0x200000;
            }

            if (cfg_get_float(block, lbl_801AB6D0, &floatVal)) {
                entry->minVal = floatVal;
            }
            if (cfg_get_float(block, lbl_801AB6DC, &floatVal)) {
                entry->maxVal = floatVal;
            }

            if (NuStrIStr(block, lbl_801AB6E8) != NULL) {
                entry->flags |= 0x400000;
            }

            if (NuStrIStr(block, lbl_801AB6F8) != NULL) {
                entry->flags |= 0x1000000;
            } else if (NuStrIStr(block, lbl_801AB708) != NULL) {
                entry->flags |= 0x2000000;
            }

            if (NuStrIStr(block, lbl_801AB718) != NULL) {
                entry->flags |= 0x4000000;
            }

            NuStrCpy(keyBuf, lbl_801AB72C);
            p = NuStrIStr(block, keyBuf);
            if (p != NULL) {
                s32 count = cfg_parse_ints(p + NuStrLen(keyBuf), ints, 8);
                for (intVal = 0; intVal < count; intVal++) {
                    if (ints[intVal] >= 0 && ints[intVal] < 8) {
                        entry->bitsOn |= 1 << ints[intVal];
                    }
                }
            }

            NuStrCpy(keyBuf, lbl_801AB738);
            p = NuStrIStr(block, keyBuf);
            if (p != NULL) {
                s32 count = cfg_parse_ints(p + NuStrLen(keyBuf), ints, 8);
                for (intVal = 0; intVal < count; intVal++) {
                    if (ints[intVal] >= 0 && ints[intVal] < 8) {
                        entry->bitsOff |= 1 << ints[intVal];
                    }
                }
            }

            *end = saved;
            found++;
            (*entryCount)++;
            text = end + NuStrLen(endTag);
        } else {
            text += NuStrLen(startTag);
        }
        goto loop;
    }

    if (found > 0) {
        startTag[0] = endTag[0];
    }
}
