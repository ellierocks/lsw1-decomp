#include "types.h"

#include "lsw/aiscript.h"
#include "lsw/gametypes.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/gameids.h"
#include "lsw/nudlisttypes.h"

s32 fn_80063E40(s32, void *, s32, s32, s32);
s32 ParticlesPerSecond(f32, f32);
extern f32 lbl_80408E9C;
extern void *lbl_80409410;
extern f32 lbl_80409A30;
struct RtlV { f32 x, y, z; };
void NuMtxTranslate(void *, struct RtlV *);
void fn_8000DDD0(void *, u16);
void fn_8000EFE0(void *, void *, s32 *);
extern s32 lbl_803E0158[];
f32 NuSinApprox(s32);
void NuVecAdd(struct RtlV *, void *, void *);
extern f32 lbl_80409A10;
extern f32 lbl_80409A14;
extern f32 lbl_80409A18;
f32 NuFmod(f32, f32);
s32 fn_8002D9E8(void *, void *, void *, void *, void *, void *);
s32 fn_8002DAD0(void *);
s32 SetZeroLights(void);
extern u8 lbl_801D59A6[];
extern f32 lbl_80409440;
extern f32 lbl_80409A48;
extern f32 lbl_80409A4C;
extern f32 lbl_80409A50;
int sprintf(char *, const char *, ...);
s32 fn_800701F8(char *, void *, u32 *);
void (*NuErrorProlog(const char *, s32))(void *, ...);

void PartUpdate_Heart(void *arg0) {
    struct RtlV v;
    s32 a;
    s32 b;
    v = *(struct RtlV *)((s8 *)arg0 + 0x30);
    b = *(u16 *)((s8 *)arg0 + 0x11E);
    a = (f32)b + lbl_80408E9C * 16384.0f;
    *(u16 *)((s8 *)arg0 + 0x11E) = a;
    fn_8000DDD0(arg0, (u16)a);
    if (*(s32 *)((s8 *)lbl_80409410 + 0x19C) == 0xD) {
        fn_8000EFE0(arg0, arg0, lbl_803E0158);
    }
    NuMtxTranslate(arg0, &v);
}

void PartMove_VehicleHeart(void *arg0) {
    struct RtlV v;
    f32 t;
    f32 k;
    s32 ang;
    s8 *p = *(s8 **)((s8 *)arg0 + 0xD8);
    t = 1.0f - (*(f32 *)((s8 *)arg0 + 0x100) / lbl_80409A10);
    if (*(s32 *)((s8 *)lbl_80409410 + 0x19C) == 3) {
        NuVecAdd(&v, p + 0x90, (s8 *)arg0 + 0xC8);
        k = lbl_80409A14;
    } else {
        v = *(struct RtlV *)((s8 *)arg0 + 0xC8);
        k = lbl_80409A18;
    }
    ang = (s32)(t * 32768.0f);
    *(f32 *)((s8 *)arg0 + 0x30) = (*(f32 *)(p + 0x90) - v.x) * t + v.x;
    *(f32 *)((s8 *)arg0 + 0x34) = NuSinApprox(ang) * k + ((*(f32 *)(p + 0x94) - v.y) * t + v.y);
    *(f32 *)((s8 *)arg0 + 0x38) = (*(f32 *)(p + 0x98) - v.z) * t + v.z;
}

/* Stripped words and VuMath.h header copies (0x801AEE24..0x801AEEC8; unreferenced). */
static const u32 unk_801AEE24[3] = { 0, 0x3F000000, 0 };

static const char unk_801AEE30[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_801AEE58[] = "VuMtxInitRot NOT fully implemented!";

static const char unk_801AEE7C[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_801AEEA4[] = "VuMtxInitRot NOT fully implemented!";

void PartExtra_BlueCoin(void *arg0) {
    s32 temp_r31;
    s32 temp_r3;

    if ((*(s32 *)((s8 *)(arg0) + (0x128))) & 0x400000) {
        temp_r31 = (*(s32 *)((s8 *)((*(void **)((s8 *)((*(void **)((s8 *)(lbl_80409410) + (0x1B8)))) + (8)))) + (0x474)));
        if (temp_r31 != -1) {
            temp_r3 = ParticlesPerSecond(lbl_80409A30, lbl_80408E9C);
            if (temp_r3 > 0) {
                fn_80063E40(temp_r31, arg0 + 0x30, temp_r3, 0, 0);
            }
        }
    }
}
s32 GetCoinDataSize(void)
{
    return 16384;
}

extern float INVULNERABLETIME asm("lbl_80409440");
extern float NuFmod_(float x, float y) asm("NuFmod");
extern float NuSinApprox_(int angle) asm("NuSinApprox");
extern float HITBMUL asm("lbl_80409A50");
extern float HITGMUL asm("lbl_80409A4C");
extern float HITRMUL asm("lbl_80409A48");
extern void SetZeroLights_(void) asm("SetZeroLights");
extern CHEAT_s Cheat[10] asm("lbl_801D5994");
extern int NuRndrSetAmbientLight(NUVEC *colour) asm("fn_8002DAD0");
extern int NuRndrSetDirectionalLights(NUVEC *dir0, NUVEC *colour0, NUVEC *dir1, NUVEC *colour1, NUVEC *dir2,
    NUVEC *colour2) asm("fn_8002D9E8");

static inline void SetLights(NUVEC *colour0, NUVEC *direction0, NUVEC *colour1,
    NUVEC *direction1, NUVEC *colour2, NUVEC *direction2, NUVEC *ambient) {
    NuRndrSetDirectionalLights(direction0, colour0, direction1, colour1, direction2, colour2);
    NuRndrSetAmbientLight(ambient);
}

void SetCreatureLights(APIOBJECT_s *api) {
    NUVEC ambient;
    NUVEC dir[3];
    NUVEC colour[3];
    GameObject_s *obj = api->object;
    float red;
    float green;
    float blue;
    float scale;

    if (Cheat[CHEAT_SILHOUETTES].on) {
        SetZeroLights_();
        return;
    }
    if (obj->api.dead) {
        SetLights(&obj->lights.data.colours[0], &obj->lights.data.dirs[0], &obj->lights.data.colours[1],
            &obj->lights.data.dirs[1],
            &obj->lights.data.colours[2], &obj->lights.data.dirs[2], &obj->lights.data.ambient);
    } else {

        ambient = obj->ambient;
        colour[0] = obj->light_colour[0];
        dir[0] = obj->light_dir[0];
        colour[1] = obj->light_colour[1];
        dir[1] = obj->light_dir[1];
        colour[2] = obj->light_colour[2];
        dir[2] = obj->light_dir[2];
        blue = 1.0f;
        green = 1.0f;
        red = 1.0f;

        if (obj->hit_time > 0.0f) {
            scale = obj->hit_time / 0.4f;
            red = (HITRMUL - 1.0f) * scale + 1.0f;
            green = (HITGMUL - 1.0f) * scale + 1.0f;
            blue = (HITBMUL - 1.0f) * scale + 1.0f;
        } else if (obj->api.is_player && obj->packet->flash_time > 0.0f && (obj->packet->flash_time >= 2.0f ||
            NuFmod_(obj->packet->flash_time, 0.4f) >= 0.2f)) {

            if (obj->api.player_number == 1) {
                red = 1.7f;
                green = 2.0f;
                blue = 1.4f;
            } else {
                red = 1.4f;
                green = 1.85f;
                blue = 2.0f;
            }
        } else {

            if (obj->invulnerable_time > 0.0f && obj->api.player_number != -1) {
                red = green = blue = NuSinApprox_((unsigned short)((NuFmod_(INVULNERABLETIME - obj->invulnerable_time,
                    0.5f) / 0.5f) * NU_TURN)) + 1.0f;
            }

            if (obj->packet->shade > 0.0f) {
                if (obj->packet->shade >= 1.0f) {
                    scale = 0.666f;
                } else {
                    scale = 1.0f - obj->packet->shade * (1.0f - 0.666f);
                }
                if (scale != 1.0f) {
                    red *= scale;
                    green *= scale;
                    blue *= scale;
                }
            }

            if (obj->packet->glare > 0.0f) {
                if (obj->packet->shade >= 1.0f) {
                    scale = 1.5f;
                } else {
                    scale = 1.0f - obj->packet->glare * -0.5f;
                }
                if (scale != 1.0f) {
                    red *= scale;
                    green *= scale;
                    blue *= scale;
                }
            }
        }
        if (red != 1.0f) {
            ambient.x *= red;
            colour[0].x *= red;
            colour[1].x *= red;
            colour[2].x *= red;
        }
        if (green != 1.0f) {
            ambient.y *= green;
            colour[0].y *= green;
            colour[1].y *= green;
            colour[2].y *= green;
        }
        if (blue != 1.0f) {
            ambient.z *= blue;
            colour[0].z *= blue;
            colour[1].z *= blue;
            colour[2].z *= blue;
        }

        if (obj->character_id == CHAR_MTT) {
            colour[1].x = 0.0f;
            colour[1].y = 0.0f;
            colour[1].z = 0.0f;
            colour[2].x = 0.0f;
            colour[2].y = 0.0f;
            colour[2].z = 0.0f;
        }
        SetLights(&colour[0], &dir[0], &colour[1], &dir[1], &colour[2], &dir[2], &ambient);
    }
}

void LoadLights(void *arg0) {
    char name[256];
    u32 n;
    sprintf(name, "%s.rtl", (s8 *)arg0 + 0x80);
    n = *(u32 *)((s8 *)arg0 + 0x188);
    *(s32 *)((s8 *)arg0 + 0x760) = fn_800701F8(name, (s8 *)arg0 + 0x184, &n);
    if (*(u32 *)((s8 *)arg0 + 0x184) >= *(u32 *)((s8 *)arg0 + 0x188)) {
        NuErrorProlog("ngc_obj/../rtlif.c", 0x18F)((s32 *)"Ran out of buffer space in LoadLights.");
    }
}

/* Stripped trailing words (0x801AEF44..0x801AEF4C; unreferenced). */
static const u32 unk_801AEF44[2] __attribute__((section(".rodata"))) = { 0, 0x3F800000 };
