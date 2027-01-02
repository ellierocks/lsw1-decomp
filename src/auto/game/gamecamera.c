#include "game/levels.h"

#include "numath/VuMath.h"

#include "lsw/aiscript.h"
#include "lsw/gametypes.h"
#include "lsw/world.h"
#include "lsw/effects.h"
#include "lsw/game.h"
#include "lsw/gameids.h"
#include "lsw/nucameratypes.h"
#include "lsw/nudlisttypes.h"

extern s32 lbl_801D5744[];

extern s32 lbl_801D5768[];

extern s32 gPlayer1Pointer[];

extern void *lbl_80409004;

extern f32 lbl_80408E9C;

f32 fn_8000ED40(f32);

extern s32 lbl_8040AFA8;
extern s32 lbl_8040B0AC;
extern f32 lbl_804090B4;
extern f32 lbl_8040A644;

typedef struct {
    u8 pad[0x81];
    s8 b81;
    s16 h82;
    u8 pad84[0x130 - 0x84];
    f32 f130, f134, f138, f13c, f140, f144, f148, f14c, f150, f154, f158;
    u8 pad15c[0x174 - 0x15c];
    s8 b174, b175, b176, b177;
} AFFD8Obj;

s32 GetMenuID();

u16 qrand(void);

extern f32 NuRndrHackWaterLevel[];

extern f32 lbl_80408F00;

extern void *lbl_804093A8;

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

typedef struct { s32 v[3]; } DbgVec;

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

extern s32 lbl_8040AFB8;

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

extern struct nuvec_s lbl_803E83E4[2];

struct levels_vector_pair {
    s16 count;
    s16 stride;
    u8 pad4[4];
    struct nuvec_s *vectors;
};

extern struct levels_vector_pair lbl_803E8414;

/* Forward declarations for retail .text order */
void fn_800ACAF8(void *arg0, struct nuvec_s *arg1, struct nuvec_s *arg2);

void NuPs2CreateSkinNorm(void);

void ViewCamSetActive(s32 arg0, s32 arg1);

s32 DebugMenu_ToggleOption2(void);

s32 fn_800AFF48(void);

void fn_800AFF54(void);

void JudderGameCamera(AFFD8Obj *o, s8 arg1, s8 arg2, f32 farg0);

void BlendGameCamera(struct levels_fade_s *o, f32 a, f32 b);

void GameCameraMakeMiniCut(s32 arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3);

void GameCameraMakeMiniCut2(void *start, void *end, f32 a, f32 b, f32 c, f32 d, s32 use_end, s32 mode);

void NewGameCameraShake(f32 x, f32 y, f32 z, u8* a);

struct NUCAMERASHAKE_s {
    u8 pad0[0x40];
    struct numtx_s matrix;
    u8 pad80[0x10c - 0x80];
    struct nuvec_s shake;
    struct nuvec_s sample;
    struct nuvec_s target;
    u8 pad130[0x144 - 0x130];
    f32 strength;
    f32 timedStrength;
    f32 timer;
    f32 timedBlend;
};

f32 fn_8000CD08(struct nuvec_s *a, struct nuvec_s *b, struct nuvec_s *out);
void SeekVec(void *out, void *a, void *b, f32 blend);
void fn_8000E318(struct numtx_s *matrix, s32 angle);
void fn_8000E498(struct numtx_s *matrix, s32 angle);

/* The three zero loads share the first literal in the retail camera pool. */
extern f32 lbl_8019FF6C[];
static const f32 cameraShakeZero[] __asm__("lbl_8019FF6C") __attribute__((section(".rodata"))) = {0.0f};
extern f32 lbl_804090C0;
extern f32 lbl_804090C4;
extern f32 lbl_804090C8;
extern f32 lbl_804090CC;

void UpdateGameCameraShake(struct NUCAMERASHAKE_s *camera, f32 strength)
{
    struct nuvec_s offset;
    struct nuvec_s *sample;
    struct nuvec_s *target;
    struct nuvec_s *shake;
    struct numtx_s *matrix;
    f32 timer = camera->timer;
    f32 zero = lbl_8019FF6C[0];
    f32 blendZero;
    register f32 goal asm("fr1");
    f32 current;
    f32 blend;
    f32 angleScale;

    if (timer > zero) {
        f32 step = lbl_80408E9C;
        step = timer - step;
        /* Keep the countdown result in the step register. */
        asm("" : "+f"(step));
        camera->timer = step;
    }
    if (camera->timer > zero) {
        goal = camera->timedStrength;
    } else {
        goal = strength;
        /* Keep the selected value in f1 and the input live for the comparison. */
        asm("" : "+f"(goal));
        if (!(strength > zero)) {
            goal = zero;
        }
    }

    current = camera->strength;
    if (current > goal) {
        f32 next = current - 2.0f * lbl_80408E9C;
        camera->strength = next;
        if (!(next < goal)) {
            goto adjusted;
        }
        goto clamp;
    } else if (current < goal) {
        f32 next = current + 2.0f * lbl_80408E9C;
        camera->strength = next;
        if (next > goal) {
clamp:
            camera->strength = goal;
        }
    }

adjusted:
    sample = &camera->sample;
    target = &camera->target;
    if (fn_8000CD08(sample, target, NULL) < lbl_804090C4 * lbl_804090C4) {
        f32 random;
        f32 y;
        f32 targetZero = lbl_8019FF6C[0];
        camera->target.x = targetZero;
        random = (f32)(s32)qrand();
        y = lbl_804090C0 * (random * (1.0f / 65535.0f));
        camera->target.z = targetZero;
        camera->target.y = y;
        NuVecRotateZ(target, target, qrand());
        camera->target.x *= (4.0f / 3.0f);
    }

    blendZero = lbl_8019FF6C[0];
    blend = lbl_804090C8;
    if (camera->timer > blendZero) {
        blend *= camera->timedBlend;
    }
    SeekVec(sample, sample, target, blend);

    blend = lbl_804090CC;
    if (camera->timer > blendZero) {
        blend *= camera->timedBlend;
    }
    shake = &camera->shake;
    SeekVec(shake, shake, sample, blend);

    matrix = &camera->matrix;
    NuVecScale(&offset, shake, camera->strength);
    angleScale = 910.0f;
    fn_8000E318(matrix, (s32)(camera->strength * angleScale * (offset.y / lbl_804090C0)));
    fn_8000E498(matrix, (s32)(camera->strength * angleScale * (offset.x / lbl_804090C0)));
}

void fn_800ACAF8(void *arg0, struct nuvec_s *arg1, struct nuvec_s *arg2) {
    f32 dist[2];
    f32 h;
    f32 t;
    struct nuvec_s *target;
    void *sub;

    h = (*(f32 *)((s8 *)arg0 + 0x1014) + *(f32 *)((s8 *)arg0 + 0x1018))
        * *(f32 *)(*(s8 **)((s8 *)arg0 + 0x64) + 0x38)
        * 0.5f;
    sub = *(void **)((s8 *)arg0 + 0xEEC);
    if (sub != NULL
        && (*(s8 *)((s8 *)arg0 + 0x28F) != 0 || *(u8 *)((s8 *)sub + 0x7D5) != 0)
        && !(*(s32 *)((s8 *)lbl_804093A8 + 4) & 0x20)) {
        if (*(s8 *)((s8 *)arg0 + 0x28F) != 0) {
            *arg1 = *(struct nuvec_s *)((s8 *)arg0 + 0x6C);
        } else {
            *arg1 = *(struct nuvec_s *)((s8 *)arg0 + 0x1D0);
        }
        arg1->y += h;
        return;
    }
    target = NULL;
    arg1->x = *(f32 *)((s8 *)arg0 + 0x6C);
    arg1->y = *(f32 *)((s8 *)arg0 + 0x70) + h;
    arg1->z = *(f32 *)((s8 *)arg0 + 0x74);
    {
        s8 *sub2 = *(s8 **)((s8 *)arg0 + 0xEEC);
        switch (*(s8 *)(sub2 + 0x7DF)) {
        case 9:
            target = (struct nuvec_s *)(*(s8 **)(sub2 + 0x620) + 0x78);
            break;
        case 31: {
            s8 *p = *(s8 **)(sub2 + 0x678);
            if (p != NULL) {
                target = (struct nuvec_s *)(p + 0x90);
            }
            break;
        }
        case 33: {
            s8 *p = *(s8 **)(sub2 + 0x64C);
            if (p != NULL && *(s32 *)(p + 0x128) < 0) {
                target = (struct nuvec_s *)(p + 0x30);
            }
            break;
        }
        }
    }
    if (target != NULL) {
        dist[0] = NuVecDist(arg2, arg1, NULL);
        dist[1] = NuVecDist(arg2, target, NULL);
        t = dist[0] / (dist[0] + dist[1]);
        arg1->x += (target->x - arg1->x) * t;
        arg1->y += (target->y - arg1->y) * t;
        arg1->z += (target->z - arg1->z) * t;
    }
}

extern PLAYPLANE PlayPlane[6] asm("lbl_803E82F8");
extern float PP_dist asm("lbl_804090D0");
extern float NuVecNorm_(NUVEC *out, NUVEC *v) asm("NuVecNorm");
extern void NuVecAdd_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecAdd");
extern void NuVecMtxRotate_(NUVEC *out, NUVEC *v, NUMTX *m) asm("NuVecMtxRotate");
extern NUVEC PP_pos[4] asm("lbl_801D5714");
extern float PANEL3DMULY asm("lbl_8040B094");
extern float PANEL3DMULX asm("lbl_8040B098");
extern void NuVecCross_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecCross");
extern void NuVecSub_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecSub");

static inline void MakePlayPlane(PLAYPLANE *side, NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d) {
    NUVEC first;
    NUVEC second;

    side->point.x = (a->x + b->x + c->x + d->x) * 0.25f;
    side->point.y = (a->y + b->y + c->y + d->y) * 0.25f;
    side->point.z = (a->z + b->z + c->z + d->z) * 0.25f;
    NuVecSub_(&first, b, a);
    NuVecSub_(&second, c, a);
    NuVecCross_(&side->normal, &first, &second);
    NuVecNorm_(&side->normal, &side->normal);
}

void MakePlayPlanes(GameCamera *camera) {
    NUVEC way;
    NUVEC corners[4][2];
    int i;

    for (i = 0; i < 4; i++) {
        way.x = PP_pos[i].x * PANEL3DMULX;
        way.y = PP_pos[i].y * PANEL3DMULY;
        way.z = PP_pos[i].z;
        NuVecMtxRotate_(&way, &way, &camera->mtx);
        NuVecAdd_(&corners[i][0], &way, &camera->pos);
        NuVecNorm_(&way, &way);
        corners[i][1].x = corners[i][0].x + way.x * PP_dist;
        corners[i][1].y = corners[i][0].y + way.y * PP_dist;
        corners[i][1].z = corners[i][0].z + way.z * PP_dist;
        corners[i][0].x = corners[i][0].x - (way.x * 0.333f);
        corners[i][0].y = corners[i][0].y - (way.y * 0.333f);
        corners[i][0].z = corners[i][0].z - (way.z * 0.333f);
    }

    MakePlayPlane(&PlayPlane[1], &corners[0][0], &corners[0][1], &corners[2][1], &corners[2][0]);
    MakePlayPlane(&PlayPlane[2], &corners[1][1], &corners[1][0], &corners[3][0], &corners[3][1]);
    MakePlayPlane(&PlayPlane[3], &corners[0][0], &corners[1][0], &corners[1][1], &corners[0][1]);
    MakePlayPlane(&PlayPlane[4], &corners[2][0], &corners[2][1], &corners[3][1], &corners[3][0]);
    MakePlayPlane(&PlayPlane[0], &corners[0][0], &corners[2][0], &corners[3][0], &corners[1][0]);
    MakePlayPlane(&PlayPlane[5], &corners[0][1], &corners[1][1], &corners[3][1], &corners[2][1]);
}

void NuPs2CreateSkinNorm(void) {
    struct nuvec_s sp8;
    struct nuvec_s sp18;
    s32 i;

    if (lbl_8040AFB8 == 0 && *(s32 *)((s8 *)lbl_80409410 + 0x198) != 0x31) {
        for (i = 0; i < 2; i++) {
            struct levels_skin_p_s *p = (struct levels_skin_p_s *)gPlayer1Pointer[i];
            if (p != NULL && (p->f20C & 0x01000000)) {
                if (lbl_80408F00 != -0.1f
                    || p->b28F != 0
                    || *(u8 *)((s8 *)p->pEEC + 0x7D5) != 0
                    || *(f32 *)((s8 *)p->pEEC + 0x6F8) > 0.0f
                    || GetMenuID() != -1
                    || *(u8 *)((s8 *)p->pEEC + 0x7DF) == 0x12) {
                    *(u32 *)((s8 *)p + 0xF28) &= ~0xC0;
                    *(f32 *)((s8 *)p + 0xF20) = 0.0f;
                } else {
                    s32 prev = p->bf_bit7;
                    if ((((struct levels_water_s *)NuRndrHackWaterLevel)->fC & 1) == i) {
                        sp8.y = 0.0f;
                        sp8.x = 0.0f;
                        sp8.z = (f32)(s32)qrand() * (1.0f / 65535.0f) * p->f1EC;
                        NuVecRotateX(&sp8, &sp8, (s32)((f32)(s32)qrand() * (1.0f / 65535.0f) * -16384.0f));
                        sp8.y *= p->f1F0 / p->f1EC;
                        NuVecRotateY(&sp8, &sp8, qrand());
                        NuVecAdd(&sp8, &sp8, &p->pos90);
                        NuVecSub(&sp18, &sp8, gCameraState);
                        p->bf_bit7 = NewRayCast(gCameraState, &sp18, 0.0f, NULL);
                    }
                    if ((s32)p->bf_bit7 == prev) {
                        if (p->fF20 < lbl_804090D4) {
                            p->fF20 += lbl_80408E9C;
                            if (p->fF20 >= lbl_804090D4) {
                                p->fF20 = lbl_804090D4;
                                p->bf_bit6 = p->bf_bit7;
                            }
                        }
                    } else {
                        p->fF20 = 0.0f;
                    }
                }
            }
        }
    }
}

/* Retail .rodata 0x8019FFA8..0x801A0024 (stripped/unmatched pool). */
static const u32 unk_8019FFA8[31] = {
    0, 0x3F000000, 0x3F800000, 0x3FC00000, 0x40000000, 0, 0x43300000, 0x80000000,
    0x46000000, 0x41200000, 0x40A00000, 0x49F42400, 0x43300000, 0, 0x40800000, 0x3DCCCCCD,
    0x42C80000, 0x41000000, 0x411522D1, 0x47800000, 0x40B95810, 0x3D4CCCCD, 0x40E5DB23, 0x40400000,
    0x44088000, 0x3EAA7EFA, 0x3F000000, 0x3F800000, 0, 0x3E800000, 0x3E800000,
};

extern int NuRndrSetSpecularLight(NUVEC *place, NUCOLOUR4F *colour) asm("NuTexReadBitmapMM");
extern worldinfo_s *WORLD asm("lbl_80409410");
extern int Level asm("lbl_804093AC");
extern LEVELDATA LData[LEVEL_COUNT] asm("lbl_801D68E0");
extern int NuRndrSetFxMtx(NUMTX *mtx) asm("fn_80027BEC");
extern void NuMtxScale_(NUMTX *m, NUVEC *scale) asm("NuMtxScale");
extern NUCAMERA global_camera asm("lbl_80313268");
extern void NuMtxInvR(NUMTX *out, NUMTX *m) asm("fn_8000E76C");

static inline void SetEnviroMtx(void) {
    NUMTX mtx;
    NUVEC scale = {0.5f, 0.5f, 0.5f};

    NuMtxInvR(&mtx, &global_camera.mtx);
    NuMtxScale_(&mtx, &scale);
    mtx._30 = 0.5f;
    mtx._31 = 0.5f;
    mtx._32 = 0.0f;
    mtx._33 = 1.0f;
    mtx._23 = 0.0f;
    mtx._13 = 0.0f;
    mtx._03 = 0.0f;
    NuRndrSetFxMtx(&mtx);
}

void SetCameraMatrices(void) {
    NUVEC direction = {0.75f, 0.9f, 0.25f};

    if (Level == LEVEL_STATUS || LData[Level].flags & LEVELFLAG_STATUS) {
        direction.x = -0.7071068f;
        direction.y = -0.7071068f;
        direction.z = -0.7071068f;
    }
    if (WORLD->light_position) {
        direction = *(NUVEC *)WORLD->light_position;
    }
    NuRndrSetSpecularLight(&direction, 0);
    SetEnviroMtx();
}

void ViewCamSetActive(s32 arg0, s32 arg1) {
    if (lbl_80409004 != NULL) {
        lbl_801D5744[0] = arg0;
        if (arg0 != 0) {
            lbl_801D5744[9] = arg1;
            *(DbgVec *)&lbl_801D5744[1] = *(DbgVec *)((s8 *)lbl_80409004 + 0x90);
            return;
        }
        lbl_801D5744[9] = arg0;
    }
}

s32 DebugMenu_ToggleOption2(void)
{
    return lbl_801D5744[0];
}

s32 fn_800AFF48(void)
{
    return lbl_801D5768[0];
}

void fn_800AFF54(void)
{

}

void ResetGameCamera(AFFD8Obj *cam)
{
    f32 x;
    struct NULEVELINFO_s *info;
    cam->b174 = cam->b175 = -1;
    cam->f130 = 0.0f;
    cam->f150 = 1.0f;
    cam->f144 = 0.0f;
    cam->f148 = 0.0f;
    cam->f14c = 0.0f;
    cam->f13c = 0.0f;
    cam->f138 = 0.0f;
    cam->b81 = cam->h82 = -1;
    lbl_8040AFA8 = 0;
    info = lbl_80409410->unk1A8;
    lbl_8040B0AC = 1;
    x = *(f32 *)((u8 *)info + 0x74);
    lbl_8040B06C = 0;
    /* Keep the global float load after the reset stores. */
    asm("" : "+m"(lbl_804090B4));
    cam->f154 = x;
    cam->f158 = *(f32 *)((u8 *)lbl_80409410->unk1A8 + 0x78);
    lbl_8040A644 = lbl_804090B4;
}

void JudderGameCamera(AFFD8Obj *o, s8 arg1, s8 arg2, f32 farg0) {
    f32 temp_f1;
    f32 d;
    f32 v;

    temp_f1 = fn_8000ED40(farg0);
    if (temp_f1 > o->f130) {
        if (arg2 != 0) {
            d = NuVecDist((s8 *)o + 0xDC, (void *)arg2, 0);
            if (d < 1.0e+01f) {
                v = temp_f1 * ((1.0e+01f - d) / 1.0e+01f);
                o->f130 = o->f134 = v;
                if (farg0 < 0.0f) {
                    o->b176 = 1;
                } else {
                    o->b176 = 0;
                }
            }
        } else {
            o->f130 = o->f134 = temp_f1;
            if (farg0 < 0.0f) {
                o->b176 = 1;
            } else {
                o->b176 = arg2;
            }
        }
        o->b177 = arg1;
    }
}

void BlendGameCamera(struct levels_fade_s *o, f32 a, f32 b) {
    f32 zero = 0.0f;
    if (a > zero) {
        s8 *p = (s8 *)MenuHeader;
        o->vE8 = *(struct nuvec_s *)(p + 0xF4);
        o->f140 = b;
        o->h168 = o->h16A;
        o->h16C = o->h16E;
        o->h170 = o->h172;
        o->f138 = zero;
        o->f13C = a;
        o->b178 = o->b175;
    }
}

void GameCameraMakeMiniCut(s32 arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    if (arg0 != 0) {
        lbl_8040B06C = arg0;
        lbl_8040B074 = farg1;
        lbl_8040B078 = farg3;
        lbl_80409088 = 0;
        lbl_8040B07C = farg0;
        lbl_8040B070 = 0.0f;
        lbl_8040B088 = farg2;
        lbl_8040B08C = arg1;
        if ((arg1 != 0) && (farg0 == 0.0f) && ((farg2 <= 0.0f))) {
            lbl_8040993C = 1.0f;
        }
        if (((lbl_8040B07C <= 0.0f)) && ((lbl_8040B088 <= 0.0f))) {
            s8 *p = (s8 *)MenuHeader;
            *(s8 *)(p + 0x174) = -1;
            *(f32 *)(p + 0x138) = *(f32 *)(p + 0x13C);
        }
    }
}

void GameCameraMakeMiniCut2(void *start, void *end, f32 a, f32 b, f32 c, f32 d,
                 s32 use_end, s32 mode)
{
    struct levels_vector_pair *pair = &lbl_803E8414;
    struct nuvec_s *vectors = lbl_803E83E4;

    pair->count = 2;
    pair->stride = sizeof(*vectors);
    pair->vectors = vectors;

    if (start != NULL) {
        vectors[0] = *(struct nuvec_s *)start;
    }
    if (end != NULL) {
        vectors[1] = *(struct nuvec_s *)end;
    }

    if ((s32)pair != 0) {
        lbl_8040B06C = (s32)pair;
        lbl_8040B074 = b;
        lbl_8040B078 = d;
        lbl_80409088 = 0;
        lbl_8040B07C = a;
        lbl_8040B070 = 0.0f;
        lbl_8040B088 = c;
        lbl_8040B08C = mode;
        if (mode != 0 && a == 0.0f && c <= 0.0f) {
            lbl_8040993C = 1.0f;
        }
        if (lbl_8040B07C <= 0.0f && lbl_8040B088 <= 0.0f) {
            s8 *header = (s8 *)MenuHeader;
            *(s8 *)(header + 0x174) = -1;
            *(f32 *)(header + 0x138) = *(f32 *)(header + 0x13C);
        }
    }
    if (end != NULL && use_end != 0) {
        lbl_80409088 = (s32)end;
    }
}

void NewGameCameraShake(f32 x, f32 y, f32 z, u8* a)
{
    *(f32*)(a + 328) = x;
    *(f32*)(a + 332) = y;
    *(f32*)(a + 336) = z;
}
