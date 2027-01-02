#include "types.h"

extern f32 lbl_8040B240;
extern f32 lbl_8040B244;
extern f32 lbl_8040B248;
extern s32 lbl_8040B0AC;
extern f32 lbl_8040B0B0;
extern f32 lbl_8040B0B4;
extern f32 lbl_8040B0B8;
extern s32 lbl_801DEC0C[];

extern s32 NuStrICmp(const char*, const char*);
s32 NuMtxTranslate(s32, s32);
s32 fn_8000DD40(s32, u16);
s32 fn_8000E3C0(s32, u16);
s32 FindAnglesXY(s32, s32, s32);
extern u16 lbl_8040B05C;
extern u16 lbl_8040B120;
typedef struct { u8 pad[0x250]; u8 arr[1]; } D250;
s32 NuFileExists(void *);
s32 fn_8006A6C8(s32 *, s32, s32);
s32 InitGameDebris(void *, void *, s32, s32, s32 *, s32);
int sprintf(void *, void *, ...);
extern s32 lbl_801DE70C[];
void fn_80007610(void *, void *);
void fn_80007680(void *, void *);
s32 memset();
s32 TriggerObstacle(void *, void *);
extern void *lbl_80409410;
extern s32 lbl_804098E0;
extern s8 lbl_804098E3;
extern s32 lbl_804098E4;
extern s8 lbl_804098E7;
s32 fn_8006497C(s32);
s32 fn_8006638C(s32);
s32 edppStartPage(s8);
s32 fn_80075C78(s8);
s32 DebFreeAllCreatedEffects();
s32 fn_800663D8(s32);
s32 edppStopPage(s8);
s32 fn_80075CD8(s8);
s32 fn_80075760(s32 *, s32, s32);
s32 fn_80109550(void *, void *, s32, s32, s32 *, s32);
extern s32 lbl_801DEB0C[];
s32 NewRumble(s32, f32);
s32 fn_8006DCD4(s32 *, void *);
s32 AddGameDebrisXYZ(s32, s32, f32, f32, f32);
s32 NewBuzzFrames(s32, s32);
s32 fn_800282E4(f32, f32, f32);
s32 fn_80074D14(s32, s32, s32);
s32 fn_80013890(s32, void *);
s32 ResetForceObject(s32);
s32 AddExplosion(f32 *, void *, s8, s32 *, s32, f32, f32);
s32 fn_800ED36C(void *, f32 *, s32);
extern s32 UpdateExplosion_Slam[];
s32 CloseDoorObstacle(s32, void *);
s32 fn_80105DEC(void *, s32);
void SetGadgetOn(u8 *, u8 *, const char *);
extern s32 lbl_8040B18C;
s32 PlayFootStepSfx();
extern f32 lbl_801AA0E4[];
extern void *lbl_8040A738;
extern void *lbl_8040A740;
extern void *lbl_8040A744;
s32 ObjHitObj(s32, void *, s32);
s32 DebrisPreCheckCollisions(s32 *, f32);
s32 DebrisTorusCollisionCheckScaleY(void *, f32, f32);
s32 DebrisCollisionCheckScaleY(void *, f32, f32);
extern s32 gCameraState[];
extern u8 *gPlayer1Pointer[];
s32 NuStrCpy(void *, void *);
s32 fn_80074C00(void *, s32);
typedef struct PartDef { char name[0x28]; s8 enabled; u8 pad[0x87]; } PartDef;
extern PartDef lbl_803D5680[];
typedef struct PartName { s32 id; char name[0x10]; } PartName;
typedef struct PartTable { s32 n; s32 total; PartName *items; } PartTable;
void *fn_80024C18(s32);
void *fn_80024C40(s32, s32);
s32 fn_80024CD4(void *);
typedef struct VP { s32 p; } VP;
s32 fn_80024DC8(s32, VP *, VP);
typedef struct PoolA { struct PoolA *next; struct PoolA *prev; s32 pad8; s16 idx; u8 padE[0x12]; } PoolA;
typedef struct PoolB { struct PoolB *next; struct PoolB *prev; u8 pad8[0xE0]; } PoolB;
extern PoolB lbl_802E2320[128];
extern PoolA lbl_802E9720[32];
extern s32 lbl_8040A73C;
typedef struct CMtl {
    u8 pad0[0xB8];
    u8 b8, b9, ba, bb, bc, bd, be, bf, c0;
    u8 padC1[0x1F];
    f32 e0;
    u8 padE4[0xC];
    f32 f0;
    s32 f4;
    s16 f8;
    u8 padFA[0x17];
    u8 x111;
} CMtl;
extern void *lbl_8040A748;
extern void *lbl_8040A74C;
/* .bss: retail range, address order (tools/bss_promote.py) */
PoolB lbl_802E2320[128] __attribute__((section(".bss")));
PoolA lbl_802E9720[32] __attribute__((section(".bss")));


void ObjectControllerDestroy(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 != 0)) {
        fn_80007680(arg0 + 0x10, arg1);
        memset(arg1, 0, 0x160);
        fn_80007610(arg0 + 8, arg1);
    }
}

u8 ObstacleChainPhase(D250 *arg0, s32 arg1) { return arg0->arr[arg1]; }


void TriggerContactObstacles(void *arg0, void *arg1) {
    s32 var_r30;
    u8 temp_r0;
    void *var_r31;

    var_r31 = (*(void **)((s8 *)(arg0) + (0x238)));
    if (var_r31 != NULL) {
        var_r30 = 0;
        if (var_r30 < (s32) (*(s32 *)((s8 *)(lbl_80409410) + (0x23C)))) {
            do {
                if (((s32) (*(u8 *)((s8 *)(var_r31) + (0x22))) == 0) && !((*(s32 *)((s8 *)(var_r31) + (0x18))) & 0x20000) && ((s32) (*(u8 *)((s8 *)(var_r31) + (0x1F))) == 0)) {
                    temp_r0 = (*(u8 *)((s8 *)(var_r31) + (0x21)));
                    if (((s8) temp_r0 != -1) && ((s8) (*(u8 *)((s8 *)((*(void **)((s8 *)(arg1) + (0xEEC)))) + (0x7E7))) == (s8) temp_r0)) {
                        TriggerObstacle(var_r31, arg1);
                    }
                }
                var_r30 += 1;
                var_r31 += (*(u16 *)((s8 *)(var_r31) + (0x1C)));
            } while (var_r30 < (s32) (*(s32 *)((s8 *)(lbl_80409410) + (0x23C))));
        }
    }
}

u8* FindObstacle(u8* scene, const char* name)
{
    u8* entry = *(u8**)(scene + 0x238);
    s32 i;
    if (entry) {
        for (i = 0; i < *(s32*)(scene + 0x23c); i++) {
            if (NuStrICmp((char*)entry, name) == 0)
                return entry;
            entry += *(u16*)(entry + 0x1c);
        }
    }
    return 0;
}


void DebugMenu_HandleEntry3(u8 *arg0) {
    s32 i;
    s32 j;
    s32 c;
    s32 n;
    s32 flag;
    u8 *s;
    u8 *q;

    s = *(u8 **)(arg0 + 0x238);
    if (s != NULL) {
        for (i = 0; i < *(s32 *)((u8 *)lbl_80409410 + 0x23C); i++) {
            flag = 0;
            if (s[0x22] == 2) {
                if ((s8)s[0x31] == -1) {
                    n = 0;
                    c = s[0x1E];
                    for (j = 0; j < c; j++) {
                        q = s + 0xAC + j * 0x34;
                        if ((q[0x2C] & 8) && *(s32 *)q != 0) {
                            n++;
                        }
                    }
                    if (n > 0) {
                        flag = 1;
                    }
                } else {
                    flag = 1;
                }
            }
            if (flag != 0) {
                SetGadgetOn(arg0, s, 0);
            }
            s += *(u16 *)(s + 0x1C);
        }
    }
    if (lbl_8040B18C != 2) {
        lbl_8040B18C = 1;
    }
}

u8* FindDoorTrigger(u8* scene, const char* name)
{
    u8* entry;
    s32 i;
    if (scene) {
        entry = *(u8**)(scene + 0x248);
        for (i = 0; i < *(s32*)(scene + 0x24c); i++) {
            const char* entry_name = *(const char**)entry;
            if (entry_name && NuStrICmp(name, entry_name) == 0)
                return entry;
            entry += *(u16*)(entry + 4);
        }
    }
    return 0;
}


void ResetDoorTrigger(u8 *arg0, char *arg1) {
    s32 i;
    s32 j;
    u8 *e;

    if (arg0 != NULL) {
        e = *(u8 **)(arg0 + 0x248);
        for (i = 0; i < *(s32 *)(arg0 + 0x24C); i++) {
            char *n = *(char **)e;
            if (n != NULL && NuStrICmp(arg1, n) == 0) goto found;
            e += *(u16 *)(e + 4);
        }
    }
    e = NULL;
found:
    if (e != NULL) {
        *(u32 *)(*(u8 **)e + 0x18) &= ~0x20;
        *(u32 *)(*(u8 **)e + 0x18) |= 8;
        CloseDoorObstacle(0, *(void **)e);
        for (j = 0; j < e[6]; j++) {
            *(u32 *)(*(u8 **)(e + 0x14 + j * 4) + 0x18) &= ~0x20;
        }
    }
}


u8* FindTube(u8* scene, const char* name)
{
    u8* entry;
    s32 i;
    if (scene && (entry = *(u8**)(scene + 0x230))) {
        for (i = 0; i < *(s32*)(scene + 0x234); i++, entry += 0x30) {
            if (NuStrICmp(name, (char*)entry) == 0)
                return entry;
        }
    }
    return 0;
}

void UpdateTubes(u8* scene)
{
    u8* entry;
    s32 i;
    u8* selection;
    if (scene && (entry = *(u8**)(scene + 0x230))) {
        for (i = 0; i < *(s32*)(scene + 0x234); i++, entry += 0x30) {
            u8* object = *(u8**)(entry + 0x28);
            selection = scene + 0x250;
            if ((!object || (*(u16*)(object + 0x20) & 0x101)) &&
                (*(s8*)(entry + 0x2d) == -1 ||
                 selection[*(s8*)(entry + 0x2d)] == entry[0x2e]))
                entry[0x2c] = 1;
            else
                entry[0x2c] = 0;
        }
    }
}


void fn_801093A4(u8 *arg0, u8 *arg1) {
    s32 i;
    s32 j;
    u8 *e;
    u8 *p;

    if (arg1 != NULL) {
        p = arg1 + 0xA8;
        for (i = 0; i < arg1[0x1E]; i++) {
            u8 *q = arg1 + i * 0x34;
            if ((q[0xD8] & 0x18) == 0) {
                e = *(u8 **)(arg0 + 0x58C);
                for (j = 0; j < *(s32 *)(arg0 + 0x590); j++, e += 0xF4) {
                    if (fn_80013890((s32)(e + 4), p) != 0) {
                        ResetForceObject((s32)e);
                        break;
                    }
                }
            }
            p += 0x34;
        }
    }
}


void fn_80109458(u8 *arg0) {
    u8 *e;
    u8 *s;
    u8 *q;
    s32 k;
    s32 i;
    u8 *p;
    s32 j;

    s = *(u8 **)(arg0 + 0x238);
    if (s != NULL) {
        for (k = 0; k < *(s32 *)(arg0 + 0x23C); k++) {
            fn_80105DEC(s, 0);
            if (s != NULL) {
                p = s + 0xA8;
                for (i = 0; i < s[0x1E]; i++) {
                    q = s + i * 0x34;
                    if ((q[0xD8] & 0x18) == 0) {
                        e = *(u8 **)(arg0 + 0x58C);
                        for (j = 0; j < *(s32 *)(arg0 + 0x590); j++, e += 0xF4) {
                            if (fn_80013890((s32)(e + 4), p) != 0) {
                                ResetForceObject((s32)e);
                                break;
                            }
                        }
                    }
                    p += 0x34;
                }
            }
            s += *(u16 *)(s + 0x1C);
        }
    }
}



s32 fn_80109550(void *heap, void *end, s32 total, s32 n, s32 *names, s32 arg5) {
    PartTable *t;
    s32 i;
    PartDef *p;

    t = (PartTable *)((*(s32 *)heap + 0xF) & ~0xF);
    *(s32 *)heap = (s32)(t + 1);
    if (t != 0) {
        memset(t, 0, sizeof(PartTable));
        t->n = n;
        t->total = total;
        t->items = (PartName *)((*(s32 *)heap + 0xF) & ~0xF);
        *(s32 *)heap = ((*(s32 *)heap + 0xF) & ~0xF) + total * sizeof(PartName);
        if (t->items != 0) {
            i = 0;
            memset(t->items, -1, total * sizeof(PartName));
            for (; i < t->n; i++) {
                NuStrCpy(t->items[i].name, (void *)names[i]);
                t->items[i].id = -1;
                t->items[i].id = fn_80074C00(t->items[i].name, arg5);
            }
            if (i < t->total) {
                p = lbl_803D5680;
                do {
                    t->items[i].id = -1;
                    if (p->enabled > 0) {
                        NuStrCpy(t->items[i].name, p->name);
                        t->items[i].id = fn_80074C00(t->items[i].name, arg5);
                        i++;
                    }
                    p++;
                    if (i >= t->total) break;
                } while ((s32)p <= (s32)&lbl_803D5680[63]);
            }
            for (; i < t->total; i++)
                t->items[i].id = -1;
            return (s32)t;
        }
    }
    return 0;
}

/* Pool of asm-only SetGadgetOff, VuMath.h header copy, and LoadParticleFile/LoadPARTFile strings (0x801A9CA8..0x801A9D0C). */
static const u32 unk_801A9CA8[2] __attribute__((section(".rodata"))) = { 0x3F800000, 0 };
static const char unk_801A9CB0[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_801A9CD8[] = "VuMtxInitRot NOT fully implemented!";
static const char lbl_801A9CFC[] __attribute__((section(".rodata"))) = "%s.ptl";
static const char lbl_801A9D04[] __attribute__((section(".rodata"))) = "%s.par";

void DebrisKillPlayers(void) {
    s32 i;
    DebrisPreCheckCollisions(gCameraState, 5.0e+01f);
    for (i = 0; i < 8; i++) {
        u8 *t = gPlayer1Pointer[i];
        if (t != NULL && *(u8 *)(t + 0x28F) == 0) {
            if (*(f32 *)(t + 0x1044) <= 0.0f && !(*(f32 *)(t + 0x102C) > 0.0f) && !(*(s32 *)(t + 0xF28) & 0x10)) {
                void *q = t + 0x90;
                if (DebrisCollisionCheckScaleY(q, *(f32 *)(t + 0xBC), *(f32 *)(t + 0x1030)) != -1) {
                    ObjHitObj(0, t, 1);
                }
                if (DebrisTorusCollisionCheckScaleY(q, *(f32 *)(t + 0xBC), *(f32 *)(t + 0x1030)) != -1) {
                    ObjHitObj(0, t, 1);
                }
            }
        }
    }
}

/* Stripped particle strings (0x801A9D14..0x801AA050; unreferenced). */
static const u32 unk_801A9D14[4] = { 0x47656E6F, 0x47756E00, 0x4265616D, 0x48697400 };
static const char unk_801A9D24[] = "SandBlast";
static const char unk_801A9D30[] = "ComboPurple";
static const char unk_801A9D3C[] = "ComboBlue";
static const char unk_801A9D48[] = "ComboGreen";
static const char unk_801A9D54[] = "ComboRed";
static const u32 unk_801A9D60[2] __attribute__((section(".rodata"))) = { 0x4C617661, 0x44696500 };
static const char unk_801A9D68[] = "BlueTrail";
static const char unk_801A9D74[] = "rock_pop1";
static const char unk_801A9D80[] = "PodDust10";
static const u32 unk_801A9D8C[6] = { 0x506F6448, 0x617A6500, 0x44554B5F, 0x50320000, 0x4B5F426F, 0x6C740000 };
static const char unk_801A9DA4[] = "YODA_HOVER_01";
static const char unk_801A9DB4[] = "DogTrail";
static const char unk_801A9DC0[] = "DogSmoke";
static const char unk_801A9DCC[] = "DogEngine";
static const char unk_801A9DD8[] = "DogImpact";
static const char unk_801A9DE4[] = "ENG_BLOW";
static const char unk_801A9DF0[] = "WALKER_02";
static const char unk_801A9DFC[] = "WALKER_01";
static const char unk_801A9E08[] = "GUNSHIP_02";
static const char unk_801A9E14[] = "GUNSHIP_01";
static const char unk_801A9E20[] = "DOOKU_BALL";
static const char unk_801A9E2C[] = "JAR_JUMP";
static const char unk_801A9E38[] = "ZIP_TARGET";
static const char unk_801A9E44[] = "TAG_GREEN";
static const char unk_801A9E50[] = "TAG_BLUE";
static const char unk_801A9E5C[] = "TRAINING_01";
static const char unk_801A9E68[] = "MIKESTALL";
static const char unk_801A9E74[] = "EXPLO_11";
static const char unk_801A9E80[] = "EXPLO_07";
static const char unk_801A9E8C[] = "EXPLO_06";
static const char unk_801A9E98[] = "EXPLO_05";
static const char unk_801A9EA4[] = "MIKESMOKE";
static const char unk_801A9EB0[] = "NAB_BOOST";
static const char unk_801A9EBC[] = "NAB_SMOKE";
static const char unk_801A9EC8[] = "EXPLO_NAB";
static const char unk_801A9ED4[] = "EXPLO_DROID";
static const char unk_801A9EE0[] = "JANGOTHRUSTER";
static const char unk_801A9EF0[] = "CAVE_DUST";
static const char unk_801A9EFC[] = "POD_DUST";
static const char unk_801A9F08[] = "SPEEDERDUST";
static const char unk_801A9F14[] = "EXPOL_02";
static const char unk_801A9F20[] = "TER_SPARK2";
static const char unk_801A9F2C[] = "TER_SPARK";
static const u32 unk_801A9F38[6] = { 0x4D494E49, 0x5F303300, 0x4D494E49, 0x5F303200, 0x4D494E49, 0x5F303100 };
static const char unk_801A9F50[] = "EXPLOSION";
static const char unk_801A9F5C[] = "HEART_BIG";
static const u32 unk_801A9F68[6] = { 0x48454152, 0x54000000, 0x52495050, 0x4C450000, 0x53504C41, 0x53480000 };
static const char unk_801A9F80[] = "R2D2THRUSTER";
static const char unk_801A9F90[] = "COIN_SILVER";
static const char unk_801A9F9C[] = "COIN_GOLD";
static const char unk_801A9FA8[] = "COIN_BLUE";
static const char unk_801A9FB4[] = "S1_THRUST";
static const char unk_801A9FC0[] = "JS_THRUST";
static const char unk_801A9FCC[] = "EXPLD_1A";
static const char unk_801A9FD8[] = "SABER_PURPLE";
static const char unk_801A9FE8[] = "SABER_BLUE";
static const char unk_801A9FF4[] = "SABER_GREEN";
static const char unk_801AA000[] = "SABER_RED";
static const char unk_801AA00C[] = "MAUL_P_3";
static const char unk_801AA018[] = "MAUL_P_2";
static const char unk_801AA024[] = "MAUL_P_1";
static const char unk_801AA030[] = "DOOKU_PART";
static const u32 unk_801AA03C[2] __attribute__((section(".rodata"))) = { 0x454E475F, 0x504F5000 };
static const char unk_801AA044[] = "TRAINING_P";

void UpdateStreaks(f32 dt) {
    f32 *zp;
    u8 *p;
    u8 *c;
    u8 *nx;
    u8 *fr;
    u8 *t;
    if (dt == lbl_801AA0E4[0]) {
        return;
    }
    for (p = lbl_8040A744; p != NULL; p = nx) {
        zp = lbl_801AA0E4;
        nx = *(u8 **)p;
        if (*(u8 **)(p + 0x10) == NULL) {
            u8 **o = *(u8 ***)(p + 0x14);
            if (o != NULL && *o == p) {
                *o = NULL;
                *(u8 **)(p + 0x14) = NULL;
            }
        }
        c = *(u8 **)(p + 8);
        *(u8 **)(p + 0x10) = NULL;
        if (c != NULL) {
            f32 zero = *zp;
            fr = lbl_8040A738;
            do {
                f32 v = *(f32 *)(c + 0xE4) - dt;
                *(f32 *)(c + 0xE4) = v;
                if (v <= zero && *(u8 **)c == NULL) {
                    t = *(u8 **)(c + 4);
                    if (t != NULL) {
                        *(u8 **)t = NULL;
                    } else {
                        *(u8 **)(p + 8) = NULL;
                    }
                    t = *(u8 **)c;
                    if (t != NULL) {
                        *(u8 **)(t + 4) = *(u8 **)(c + 4);
                    }
                    *(u8 **)c = fr;
                    fr = c;
                    break;
                }
                c = *(u8 **)c;
            } while (c != NULL);
            lbl_8040A738 = fr;
        }
        if (*(u8 **)(p + 8) == NULL) {
            t = *(u8 **)(p + 4);
            if (t != NULL) {
                *(u8 **)t = *(u8 **)p;
            } else {
                lbl_8040A744 = *(u8 **)p;
            }
            t = *(u8 **)p;
            if (t != NULL) {
                *(u8 **)(t + 4) = *(u8 **)(p + 4);
            }
            *(u8 **)p = lbl_8040A740;
            lbl_8040A740 = p;
        }
    }
}


/* Pool of asm-only AddSurfaceRipples, PodDust, fn_8010A0D8, AddStreakPoints, UpdateStreaks, DrawStreaks (retail .rodata 0x801AA050..0x801AA110). */
static const char unk_801AA050[] = "SabFField";
static const u32 unk_801AA05C[45] = { 0, 0x3F000000, 0x41A00000, 0x3F800000, 0, 0x43300000, 0x80000000, 0x37800080, 0xBF000000, 0x49F42400, 0x3DCCCCCD, 0, 0x3F800000, 0x43300000, 0x80000000, 0x37800080, 0x3F800000, 0, 0x41F00000, 0x49F42400, 0, 0x43300000, 0x80000000, 0x37800080, 0x3EAAAAAB, 0x3F000000, 0, 0x43300000, 0x80000000, 0x3F800000, 0xBF800000, 0x40400000, 0x42700000, 0x41000000, 0, 0x43300000, 0, 0, 0x437F0000, 0x3C23D70A, 0x3F7D70A4, 0x3F8147AE, 0, 0x43300000, 0x80000000 };

void fn_8010B140(VP *arg0, VP *arg1, s32 arg2) {
    VP e;
    s32 i;
    f32 f31;
    f32 f30;

    e = *arg1;
    for (i = 0; i < 32; i++) {
        lbl_802E9720[i].idx = i;
        lbl_802E9720[i].next = &lbl_802E9720[i + 1];
        lbl_802E9720[i].prev = &lbl_802E9720[i - 1];
    }
    lbl_802E9720[i - 1].next = 0;
    lbl_802E9720[0].prev = 0;
    lbl_8040A740 = lbl_802E9720;
    lbl_8040A744 = 0;
    for (i = 0; i < 128; i++) {
        lbl_802E2320[i].next = &lbl_802E2320[i + 1];
        lbl_802E2320[i].prev = &lbl_802E2320[i - 1];
    }
    lbl_802E2320[0].prev = 0;
    lbl_802E2320[i - 1].next = 0;
    lbl_8040A738 = lbl_802E2320;
    lbl_8040A73C = 0;

    lbl_8040A748 = fn_80024C40(1, 0xF);
    *((u8 *)lbl_8040A748 + 0xbb) = 0;
    *((u8 *)lbl_8040A748 + 0xbc) = 0;
    ((CMtl *)lbl_8040A748)->f0 = 1.0f;
    *((u8 *)lbl_8040A748 + 0xbe) = 0;
    *((u8 *)lbl_8040A748 + 0xb8) = 1;
    *((u8 *)lbl_8040A748 + 0xb9) = 1;
    ((CMtl *)lbl_8040A748)->f8 = 0x1F4;
    *((u8 *)lbl_8040A748 + 0xbf) = 2;
    *((u8 *)lbl_8040A748 + 0xc0) = 1;
    arg0->p = (arg0->p + 0xF) & ~0xF;
    *((u8 *)lbl_8040A748 + 0x111) = 0x90;
    ((CMtl *)lbl_8040A748)->e0 = 5.0f;
    *((u8 *)lbl_8040A748 + 0xc0) = 1;
    {
        ((CMtl *)lbl_8040A748)->f4 = fn_80024DC8(arg2, arg0, e);
    }
    fn_80024CD4(lbl_8040A748);

    lbl_8040A74C = fn_80024C18(1);
    *((u8 *)lbl_8040A74C + 0xbb) = 0;
    *((u8 *)lbl_8040A74C + 0xbc) = 0;
    ((CMtl *)lbl_8040A74C)->f0 = 1.0f;
    *((u8 *)lbl_8040A74C + 0xbe) = 0;
    *((u8 *)lbl_8040A74C + 0xb8) = 1;
    *((u8 *)lbl_8040A74C + 0xb9) = 1;
    *((u8 *)lbl_8040A74C + 0xbf) = 2;
    *((u8 *)lbl_8040A74C + 0xc0) = 1;
    *((u8 *)lbl_8040A74C + 0x111) = 0x90;
    ((CMtl *)lbl_8040A74C)->e0 = 5.0f;
    ((CMtl *)lbl_8040A74C)->f8 = 1;
    ((CMtl *)lbl_8040A74C)->f4 = ((CMtl *)lbl_8040A748)->f4;
    fn_80024CD4(lbl_8040A74C);
}


static const char lbl_801AA118[] = "FS_WaterJump";

void AddFootSteps(u8 *arg0) {
    f32 a;
    f32 b;
    f32 f;
    f32 *p;
    s32 i;
    s32 hit;

    if (arg0[0x45] == 0) {
        s16 idx = *(s16 *)(arg0 + 0x4A);
        if (idx != -1) {
            u8 *t = *(u8 **)(arg0 + 0x60);
            if (((s32 *)*(u8 **)(t + 0xC))[idx] != 0) {
                p = (f32 *)((s32 *)*(u8 **)(t + 8))[idx];
                if (*(u16 *)((u8 *)p + 8) & 0x100) {
                    b = *(f32 *)(arg0 + 0xC);
                    a = *(f32 *)(arg0 + 8);
                    if (a != b) {
                        p += 9;
                        hit = 0;
                        i = 0;
                        for (; i < 4; p++, i++) {
                            if (i > 1 || *(s16 *)(arg0 + 0x1074) == 2 || *(s16 *)(arg0 + 0x1074) == 0x3F || *(s16 *)(arg0 + 0x1074) == 0x41 || *(s16 *)(arg0 + 0x1074) == 0x40) {
                                f = *p;
                                if (f >= 1.0f) {
                                    if (a >= f) {
                                        if (b > a) {
                                            hit = 1;
                                        } else if (b < f) {
                                            hit = 1;
                                        }
                                    } else if (b > a) {
                                        if (b < f) {
                                            hit = 1;
                                        }
                                    }
                                }
                            }
                        }
                        if (hit != 0) {
                            PlayFootStepSfx();
                        }
                    }
                }
            }
        }
    }
}


void StartDebris(void) {
    if (*(s32 *)((u8 *)lbl_80409410 + 0x5E0) != -1) {
        edppStartPage(*(s8 *)((u8 *)lbl_80409410 + 0x5E3));
    }
    if (*(s32 *)((u8 *)lbl_80409410 + 0x5E4) != -1) {
        fn_80075C78(*(s8 *)((u8 *)lbl_80409410 + 0x5E7));
    }
    fn_8006497C(1);
    {
        s32 v = *(s32 *)((u8 *)lbl_80409410 + 0x5E8);
        if (v >= 0) fn_8006638C(v);
    }
}

void StopDebris(void) {
    {
        s32 v = *(s32 *)((u8 *)lbl_80409410 + 0x5E8);
        if (v != -1) fn_800663D8(v);
    }
    if (*(s32 *)((u8 *)lbl_80409410 + 0x5E4) != -1) {
        fn_80075CD8(*(s8 *)((u8 *)lbl_80409410 + 0x5E7));
    }
    if (*(s32 *)((u8 *)lbl_80409410 + 0x5E0) != -1) {
        edppStopPage(*(s8 *)((u8 *)lbl_80409410 + 0x5E3));
    }
    if (lbl_804098E4 != -1) edppStopPage(lbl_804098E7);
    if (lbl_804098E0 != -1) edppStopPage(lbl_804098E3);
    DebFreeAllCreatedEffects();
}

s32 FindPartDebris(u8* table, const char* name)
{
    s32 i;
    if (table) {
        for (i = *(s32*)table; i < *(s32*)(table + 4); i++) {
            u8* entries = *(u8**)(table + 8);
            if (NuStrICmp(name, (char*)(entries + i * 0x14 + 4)) == 0)
                return *(s32*)(*(u8**)(table + 8) + i * 0x14);
        }
    }
    return -1;
}


void AddPartDebris(void *arg0, s32 arg1, s32 arg2) {
    if ((arg0 != NULL) && (arg1 >= 0) && (arg1 <= 5)) {
        arg1 = *(s32 *)((arg1 * 0x14) + (*(s32 *)((s8 *)(arg0) + (8))));
        if (arg1 != -1) {
            fn_80074D14(arg1, arg2, 1);
        }
    }
}


extern s32 lbl_80409918;
extern const f32 lbl_801AA140 __attribute__((section(".rodata")));
extern void fn_80024C64(void *);
extern void NuStrCat(char *, const char *);

void fn_8010B7D8(char *name, CMtl **out, VP *cur, VP *end) {
    char path[64] = "stuff\\";
    VP limit;

    if (name) {
        *out = fn_80024C18(1);
        if (!*(s32 *)((u8 *)*out + 0xcc))
            lbl_80409918++;
        (*out)->bb = 0;
        (*out)->bc = 0;
        (*out)->f0 = lbl_801AA140;
        (*out)->be = 1;
        (*out)->b8 = 2;
        (*out)->b9 = 1;
        (*out)->c0 = 1;
        NuStrCat(path, name);
        cur->p = (cur->p + 15) & ~15;
        NuStrCat(path, ".pnt");
        cur->p = (cur->p + 15) & ~15;
        limit = *end;
        (*out)->f4 = fn_80024DC8((s32)path, cur, limit);
        if (!(*out)->f4) {
            fn_80024C64(*out);
            *out = NULL;
        } else {
            fn_80024CD4(*out);
        }
    } else {
        *out = NULL;
    }
}

/* Shared pool for BurnoutUpdate and fn_8010B7D8. */
const f32 lbl_801AA13C __attribute__((section(".rodata"))) = 0.5f;
const f32 lbl_801AA140 __attribute__((section(".rodata"))) = 1.0f;

void BuildRippleMtx(s32 arg0, s32 arg1, s32 arg2) {
    FindAnglesXY(arg1, 0, 0);
    fn_8000DD40(arg0, lbl_8040B05C);
    fn_8000E3C0(arg0, lbl_8040B120);
    NuMtxTranslate(arg0, arg2);
}


void AddWaterSplash(void *arg0, void *arg1) {
    AddGameDebrisXYZ((*(s32 *)((s8 *)(lbl_80409410) + (0x1B8))), 0xB, (*(f32 *)((s8 *)(arg1) + (0))), (*(f32 *)((s8 *)(arg0) + (0x224))), (*(f32 *)((s8 *)(arg1) + (8))));
    fn_8006DCD4((s32 *)lbl_801AA118, arg0 + 0x90);
    NewRumble(*(s32 *)(*(s32 **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C))), 0.5f);
    NewBuzzFrames(*(s32 *)(*(s32 **)((s8 *)((*(void **)((s8 *)(arg0) + (0xEEC)))) + (0x61C))), 1);
}


void AddSlamDebris(u8 *arg0) {
    f32 sp8[3];

    fn_800ED36C(arg0, sp8, 0);
    AddExplosion(sp8, arg0, *(u8 *)(*(u8 **)(arg0 + 0xEEC) + 0x7E1), UpdateExplosion_Slam, 0, 0.6f, 0.4f);
    if ((*(s16 *)(arg0 + 0x1074) == 0xF) && (*(u8 *)(arg0 + 0x287) == 1) && (sp8[1] < *(f32 *)(arg0 + 0x224))) {
        AddGameDebrisXYZ(*(s32 *)((u8 *)lbl_80409410 + 0x1B8), 0xB, sp8[0], *(f32 *)(arg0 + 0x224), sp8[2]);
        fn_8006DCD4((s32 *)lbl_801AA118, arg0 + 0x90);
        NewRumble(**(s32 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C), 0.5f);
        NewBuzzFrames(**(s32 **)(*(u8 **)(arg0 + 0xEEC) + 0x61C), 1);
    }
}
void BurnoutInit(u8* a)
{
    f32 x = *(f32*)(a + 140);
    f32 y = *(f32*)(a + 144);
    f32 z = *(f32*)(a + 148);
    s32 one = 1;
    lbl_8040B0B0 = x;
    lbl_8040B0B4 = y;
    lbl_8040B0B8 = z;
    lbl_8040B240 = x;
    lbl_8040B244 = y;
    lbl_8040B248 = z;
    lbl_8040B0AC = one;
}

void BurnoutReset(u8* a)
{
    f32 x = *(f32*)(a + 140);
    f32 y = *(f32*)(a + 144);
    f32 z = *(f32*)(a + 148);
    lbl_8040B0B0 = x;
    lbl_8040B0B4 = y;
    lbl_8040B0B8 = z;
}


void BurnoutApply(void) {
    if (lbl_8040B244 > 0.0f) {
        fn_800282E4(lbl_8040B240, lbl_8040B244, lbl_8040B248);
    }
}


void LoadParticleFile(void *arg0) {
    char sp8[0x100];

    (*(s32 *)((s8 *)(arg0) + (0x5E0))) = -1;
    sprintf(sp8, (s32 *)lbl_801A9CFC, arg0 + 0x80);
    if (NuFileExists(sp8) != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x5E0))) = fn_8006A6C8(sp8, 1, (*(s32 *)((s8 *)(arg0) + (0x1C0))));
    }
    (*(s32 *)((s8 *)(arg0) + (0x1B8))) = InitGameDebris(arg0 + 0x184, arg0 + 0x188, 0x100, 0x42, lbl_801DE70C, (*(s32 *)((s8 *)(arg0) + (0x5E0))));
}


void LoadPARTFile(void *arg0) {
    char sp8[0x100];

    (*(s32 *)((s8 *)(arg0) + (0x5E4))) = -1;
    if ((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0x1A8)))) + (4)) & 0x5000) == 0) {
        sprintf(sp8, (s32 *)lbl_801A9D04, arg0 + 0x80);
        if (NuFileExists(sp8) > 0) {
            (*(s32 *)((s8 *)(arg0) + (0x5E4))) = fn_80075760((s32 *)sp8, 1, (*(s32 *)((s8 *)(arg0) + (0x1C0))));
        }
        (*(s32 *)((s8 *)(arg0) + (0x1BC))) = fn_80109550(arg0 + 0x184, arg0 + 0x188, 0x40, 6, lbl_801DEB0C, (*(s32 *)((s8 *)(arg0) + (0x5E4))));
    }
}

void PodKeyReset(void)
{
    s32 v = -1;
    lbl_801DEC0C[1] = v;
    lbl_801DEC0C[2] = v;
    lbl_801DEC0C[3] = v;
    lbl_801DEC0C[4] = v;
    lbl_801DEC0C[5] = v;
    lbl_801DEC0C[6] = v;
    lbl_801DEC0C[7] = v;
    lbl_801DEC0C[0] = v;
}

/* Stripped words and extra TU VuMath.h header copy (0x801AA158..0x801AA1B4; unreferenced). */
static const u32 unk_801AA158[4] = { 0xBF800000, 0x3F800000, 0x40400000, 0 };
static const char unk_801AA168[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_801AA190[] = "VuMtxInitRot NOT fully implemented!";

/* Pool of asm-only LoadCredits (retail .rodata 0x801AA1B4..0x801AA2E0). */
static const char unk_801AA1B4[] = "ngc_obj/../credits.c";
static const char unk_801AA1CC[] = "CreditBufferAlloc: Buffer not big enough!!!!!!!!!!!!";
static const char unk_801AA204[] = "CreditBufferAlloc: No buffer!!!!!";
static const char unk_801AA228[] = "stuff\\english_credits.txt";
static const char unk_801AA244[] = "stuff\\french_credits.txt";
static const char unk_801AA260[] = "stuff\\italian_credits.txt";
static const char unk_801AA27C[] = "stuff\\spanish_credits.txt";
static const char unk_801AA298[] = "stuff\\dutch_credits.txt";
static const u32 unk_801AA2B0[12] = { 0, 0x3E088888, 0x3ECCCCCD, 0x3DCCCCCD, 0x3E4CCCCD, 0x3F19999A, 0xBC75C28F, 0x3EB33333, 0x3C75C28F, 0x3EE66666, 0x3E199999, 0x400CCCCD };
