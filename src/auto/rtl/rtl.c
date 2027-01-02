#include "types.h"
#include "auto/rtl/rtl.h"

#include "lsw/edfile.h"
#include "lsw/listman.h"
#include "lsw/nucameratypes.h"
#include "lsw/nufiletypes.h"
#include "lsw/nufile.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"

/* Retail .rodata 0x80199094..0x8019913C (stripped/unmatched pool). */
static const u32 unk_80199094[42] = {
    0x3F800000, 0x40000000, 0x3F000000, 0x3DCCCCCD, 0, 0x2E2E2F67, 0x616D6561, 0x70692E6C,
    0x65676F67, 0x632F7274, 0x6C2F6E67, 0x635F6F62, 0x6A2F2E2E, 0x2F72746C, 0x2E630000, 0x42756666,
    0x6572206E, 0x6F742062, 0x69672065, 0x6E6F7567, 0x6820666F, 0x72202564, 0x2064796E, 0x616D6963,
    0x206C6967, 0x68747300, 0x4F757420, 0x6F662064, 0x61746520, 0x6C696768, 0x74207365, 0x74205631,
    0x202D2025, 0x73202D20, 0x506C6561, 0x73652064, 0x656C6574, 0x65000000, 0x41200000, 0x3F800000,
    0, 0x3F800000,
};

extern s32 lbl_804087E4;
extern s32 lbl_80408738;
extern s32 lbl_804087C8;
extern s32 lbl_804087D4;

s32 fn_8006EB90(void)
{
    return lbl_80408738;
}

extern int edfile_handle asm("lbl_804087CC");
extern NUFILE NuFileOpen(char *name, NUFILEMODE mode);
extern int edfile_write_flag asm("lbl_804087D0");
extern int edfile_media asm("lbl_804087C8");
extern int edfile_buffer_pointer asm("lbl_8040AEF8");
extern char edfile_buffer[EDFILE_BUFFER_SIZE] asm("lbl_803D4680");
extern int NuFileRead_(NUFILE file, void *data, int size) asm("NuFileRead");
extern int edfile_lock[2] asm("lbl_8040AEF0");

static inline void EdFileFillBuffer(void) {
    if (edfile_handle != -1) {
        switch (edfile_media) {
            case EDFILE_NONE:
                return;
            case EDFILE_DISC:
                NuFileRead_(edfile_handle, edfile_buffer, EDFILE_BUFFER_SIZE);
                edfile_buffer_pointer = 0;
                break;
            case EDFILE_MEMCARD:
                edfile_buffer_pointer = 0;
                break;
        }
    }
}

static inline void EdFileResetBuffers(void) {
    memset(edfile_buffer, 0, EDFILE_BUFFER_SIZE);
    edfile_buffer_pointer = 0;
    edfile_lock[1] = 0;
    edfile_lock[0] = 0;
}

int EdFileOpen(char *filename, int mode) {
    if (edfile_handle != -1) {
        return 0;
    }
    EdFileResetBuffers();
    edfile_handle = -1;
    edfile_write_flag = 0;
    switch (edfile_media) {
        case EDFILE_NONE:
            return 0;
        case EDFILE_DISC:
            switch (mode) {
                case EDFILE_WRITE:
                    edfile_write_flag = 1;
                    edfile_handle = NuFileOpen(filename, NUFILE_WRITE);
                    if (edfile_handle > 0) {
                        return 1;
                    }
                    edfile_handle = -1;
                    return 0;
                case EDFILE_READ:
                    edfile_handle = NuFileOpen(filename, NUFILE_READ);
                    if (edfile_handle > 0) {
                        EdFileFillBuffer();
                        return 1;
                    }
                    edfile_handle = -1;
                    return 0;
            }
            break;
        case EDFILE_MEMCARD:
        default:
            return 0;
    }
    return 0;
}

void fn_8006F7E0(s32 a)
{
    lbl_804087C8 = a;
}

void fn_8006F8A8(s32 a)
{
    lbl_804087D4 = a;
}

s32 fn_80071D90(s32 a)
{
    s32 t0 = lbl_804087E4;
    lbl_804087E4 = a;
    return t0;
}

extern void* lbl_804087D8;
extern s32 lbl_804087DC;
extern u8* NuLstGetByIdx(void*, s32);

struct RtlVec { u32 x, y, z; };

s32 rtlDynamicSetPos(s32 index, struct RtlVec* value)
{
    struct RtlVec* p;
    if (lbl_804087D8 && index >= 0 && index < lbl_804087DC &&
        (p = (struct RtlVec*)NuLstGetByIdx(lbl_804087D8, index)) && value) {
        *p = *value;
        return 1;
    }
    return 0;
}

s32 rtlDynamicSetRadii(s32 index, f32 a, f32 b)
{
    u8* p;
    if (lbl_804087D8 && index >= 0 && index < lbl_804087DC &&
        (p = NuLstGetByIdx(lbl_804087D8, index))) {
        *(f32*)(p + 0x3c) = a;
        if (a > b) *(f32*)(p + 0x40) = a;
        else *(f32*)(p + 0x40) = b;
        return 1;
    }
    return 0;
}

s32 rtlDynamicSetColours(s32 index, struct RtlVec* a, struct RtlVec* b)
{
    u8* p;
    if (lbl_804087D8 && index >= 0 && index < lbl_804087DC &&
        (p = NuLstGetByIdx(lbl_804087D8, index)) && (a || b)) {
        if (a) *(struct RtlVec*)(p + 0x24) = *a;
        if (b) *(struct RtlVec*)(p + 0x30) = *b;
        return 1;
    }
    return 0;
}

extern u8 lbl_803D4680[];
extern s32 lbl_8040AEF8;
extern s32 lbl_804087CC;
extern void* memcpy(void*, const void*, ...);
extern s32 NuFileRead(s32, void*, s32);

f32 EdFileReadFloat(void)
{
    f32 value;
    u8* dest = (u8*)&value;
    s32 remaining = 4;
    u8* bytes = dest;
    do {
        s32 n = 0x1000 - lbl_8040AEF8;
        if (n > remaining) n = remaining;
        memcpy(dest, lbl_803D4680 + lbl_8040AEF8, n);
        dest += n;
        remaining -= n;
        lbl_8040AEF8 += n;
        if (lbl_8040AEF8 == 0x1000 && lbl_804087CC != -1) {
            switch (lbl_804087C8) {
            case 0: break;
            case 1: NuFileRead(lbl_804087CC, lbl_803D4680, 0x1000);
            case 2: lbl_8040AEF8 = 0; break;
            }
        }
    } while (remaining > 0);
    if (lbl_804087D4) {
        u8 t = *(u8*)&value;
        *(u8*)&value = bytes[3];
        bytes[3] = t;
        t = bytes[1];
        bytes[1] = bytes[2];
        bytes[2] = t;
    }
    return value;
}

s32 EdFileReadInt(void)
{
    s32 value;
    u8* dest = (u8*)&value;
    s32 remaining = 4;
    u8* bytes = dest;
    do {
        s32 n = 0x1000 - lbl_8040AEF8;
        if (n > remaining) n = remaining;
        memcpy(dest, lbl_803D4680 + lbl_8040AEF8, n);
        dest += n;
        remaining -= n;
        lbl_8040AEF8 += n;
        if (lbl_8040AEF8 == 0x1000 && lbl_804087CC != -1) {
            switch (lbl_804087C8) {
            case 0: break;
            case 1: NuFileRead(lbl_804087CC, lbl_803D4680, 0x1000);
            case 2: lbl_8040AEF8 = 0; break;
            }
        }
    } while (remaining > 0);
    if (lbl_804087D4) {
        u8 t = *(u8*)&value;
        *(u8*)&value = bytes[3];
        bytes[3] = t;
        t = bytes[1];
        bytes[1] = bytes[2];
        bytes[2] = t;
    }
    return value;
}

s16 EdFileReadShort(void)
{
    s16 value;
    u8* dest = (u8*)&value;
    s32 remaining = 2;
    u8* bytes = dest;
    do {
        s32 n = 0x1000 - lbl_8040AEF8;
        if (n > remaining) n = remaining;
        memcpy(dest, lbl_803D4680 + lbl_8040AEF8, n);
        dest += n;
        remaining -= n;
        lbl_8040AEF8 += n;
        if (lbl_8040AEF8 == 0x1000 && lbl_804087CC != -1) {
            switch (lbl_804087C8) {
            case 0: break;
            case 1: NuFileRead(lbl_804087CC, lbl_803D4680, 0x1000);
            case 2: lbl_8040AEF8 = 0; break;
            }
        }
    } while (remaining > 0);
    if (lbl_804087D4) {
        u8 t = *(u8*)&value;
        *(u8*)&value = bytes[1];
        bytes[1] = t;
    }
    return value;
}

u16 EdFileReadUnsignedShort(void)
{
    u16 value;
    u8* dest = (u8*)&value;
    s32 remaining = 2;
    u8* bytes = dest;
    do {
        s32 n = 0x1000 - lbl_8040AEF8;
        if (n > remaining) n = remaining;
        memcpy(dest, lbl_803D4680 + lbl_8040AEF8, n);
        dest += n;
        remaining -= n;
        lbl_8040AEF8 += n;
        if (lbl_8040AEF8 == 0x1000 && lbl_804087CC != -1) {
            switch (lbl_804087C8) {
            case 0: break;
            case 1: NuFileRead(lbl_804087CC, lbl_803D4680, 0x1000);
            case 2: lbl_8040AEF8 = 0; break;
            }
        }
    } while (remaining > 0);
    if (lbl_804087D4) {
        u8 t = *(u8*)&value;
        *(u8*)&value = bytes[1];
        bytes[1] = t;
    }
    return value;
}

s8 EdFileReadChar(void)
{
    s8 value;
    u8* dest = (u8*)&value;
    s32 remaining = 1;
    do {
        s32 n = 0x1000 - lbl_8040AEF8;
        if (n > remaining) n = remaining;
        memcpy(dest, lbl_803D4680 + lbl_8040AEF8, n);
        dest += n;
        remaining -= n;
        lbl_8040AEF8 += n;
        if (lbl_8040AEF8 == 0x1000 && lbl_804087CC != -1) {
            switch (lbl_804087C8) {
            case 0: break;
            case 1: NuFileRead(lbl_804087CC, lbl_803D4680, 0x1000);
            case 2: lbl_8040AEF8 = 0; break;
            }
        }
    } while (remaining > 0);
    return value;
}

void EdFileRead(u8* dest, s32 remaining)
{
    while (remaining > 0) {
        s32 n = 0x1000 - lbl_8040AEF8;
        if (n > remaining) n = remaining;
        memcpy(dest, lbl_803D4680 + lbl_8040AEF8, n);
        dest += n;
        remaining -= n;
        lbl_8040AEF8 += n;
        if (lbl_8040AEF8 == 0x1000 && lbl_804087CC != -1) {
            switch (lbl_804087C8) {
            case 0: break;
            case 1: NuFileRead(lbl_804087CC, lbl_803D4680, 0x1000);
            case 2: lbl_8040AEF8 = 0; break;
            }
        }
    }
}

extern s32 lbl_804087D0;
extern s32 fn_800059A0(s32, void*, s32);
extern s32 NuFileClose(s32);

s32 EdFileClose(void)
{
    if (lbl_804087CC != -1) {
        if (lbl_804087D0 && lbl_8040AEF8) {
            switch (lbl_804087C8) {
            case 0: break;
            case 1: fn_800059A0(lbl_804087CC, lbl_803D4680, lbl_8040AEF8);
            case 2: lbl_8040AEF8 = 0; break;
            }
        }
        switch (lbl_804087C8) {
        case 1:
            NuFileClose(lbl_804087CC);
            lbl_804087CC = -1;
            lbl_804087C8 = 0;
            return 1;
        case 0: return 0;
        case 2: return 0;
        }
    }
    return 0;
}

extern s32 lbl_80408758;
extern u32 lbl_802C4EC8[];
extern void fn_80027694(s32, s32, s32, s32, u32, u32);

void eduiDrawDisabled(u8* item, s32 x, s32 y, s32 w, s32 h)
{
    s32 a, b, c;
    if (*(u32*)(item + 0x10) & 0x40000000) {
        w *= 16;
        x *= 16;
        y *= 8;
        h *= 8;
        a = x + w / 4;
        fn_80027694(x, y, a, y + h, *(u32*)(item + 0x24), lbl_802C4EC8[lbl_80408758]);
        b = x + w / 2;
        fn_80027694(a, y, b, y + h, *(u32*)(item + 0x24), lbl_802C4EC8[lbl_80408758]);
        c = x + w * 3 / 4;
        fn_80027694(b, y, c, y + h, *(u32*)(item + 0x24), lbl_802C4EC8[lbl_80408758]);
        fn_80027694(c, y, x + w, y + h, *(u32*)(item + 0x24), lbl_802C4EC8[lbl_80408758]);
    }
}

extern s32 lbl_804087E0;
extern char lbl_801990A8[], lbl_801990D0[];
extern void* NuLstCreateBuff(s32, s32, void*, void*, s32);
extern void (*NuErrorProlog(char*, s32))();

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern float NuVecNorm_(NUVEC *out, NUVEC *v) asm("NuVecNorm");
extern void NuVecScale_(NUVEC *out, NUVEC *v, float scale) asm("NuVecScale");
extern NUVEC nuvec_zero asm("lbl_801B0ECC");
extern void NuVecMtxRotate_(NUVEC *out, NUVEC *v, NUMTX *m) asm("NuVecMtxRotate");
extern NUVEC nuvec_y asm("lbl_801B0EFC");
extern void NuVecSub_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecSub");
extern NUCAMERA global_camera asm("lbl_80313268");
extern void NuVecRotateY_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateY");
extern void NuVecRotateX_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateX");

static inline float ApplyAntilights(RTL *light, RTLIDATA *lights, float value) {
    float most = 0.0f;
    int i;

    for (i = 0; i < lights->nantilights; i++) {
        if (lights->antilights[i]->assocs == 0 || (lights->antilights[i]->assocs & light->assocs)) {
            most = MAX(most, lights->antilight_levels[i]);
        }
    }
    value *= 1.0f - most;
    return value;
}

void rtlCalcLights(NUVEC *position, NUMTX *mtx, float scale, RTLDATA *data) {
    RTLIDATA *lights = &data->data;
    NUVEC zero = {0.0f, 0.0f, 0.0f};
    float level;
    int none;
    int i;

    for (i = 0; i < 3; i++) {

        if (lights->lights[i]) {
            none = 0;
            switch (lights->lights[i]->type) {

                case RTL_CAMDIR:
                default:
                    lights->lights[i]->colour = lights->lights[i]->on_colour;
                    lights->dirs[i].x = 0.0f;
                    lights->dirs[i].y = 0.0f;
                    lights->dirs[i].z = 1.0f;
                    NuVecRotateX_(&lights->dirs[i], &lights->dirs[i], lights->lights[i]->angle_x);
                    NuVecRotateY_(&lights->dirs[i], &lights->dirs[i], lights->lights[i]->angle_y);
                    NuVecMtxRotate_(&lights->dirs[i], &lights->dirs[i], &global_camera.mtx);
                    lights->levels[i] = 1.0f;
                    break;
                case RTL_DIRECTIONAL:
                    lights->lights[i]->colour = lights->lights[i]->on_colour;
                    lights->dirs[i] = lights->lights[i]->dir;
                    break;
                case RTL_POINT:
                    if (position) {
                        lights->lights[i]->colour = lights->lights[i]->on_colour;
                        NuVecSub_(&lights->dirs[i], &lights->lights[i]->pos, position);
                        NuVecNorm_(&lights->dirs[i], &lights->dirs[i]);
                    } else {
                        none = 1;
                    }
                    break;
                case RTL_POINT_FLICKER:
                case RTL_POINT_BLEND:
                case RTL_JON_FLICKER:
                    if (position) {
                        NuVecSub_(&lights->dirs[i], &lights->lights[i]->pos, position);
                        NuVecNorm_(&lights->dirs[i], &lights->dirs[i]);
                    } else {
                        none = 1;
                    }
                    break;
            }
            if (none) {
                lights->colours[i] = zero;
            } else {
                level = lights->levels[i] * lights->lights[i]->multiplier;
                level = ApplyAntilights(lights->lights[i], lights, level);
                lights->colours[i].x = lights->lights[i]->colour.x * level;
                lights->colours[i].y = lights->lights[i]->colour.y * level;
                lights->colours[i].z = lights->lights[i]->colour.z * level;
                if (lights->lights[i]->specular) {
                    lights->specular_dir.x += lights->dirs[i].x * level;
                    lights->specular_dir.y += lights->dirs[i].y * level;
                    lights->specular_dir.z += lights->dirs[i].z * level;
                    data->specular_level += level;
                }
            }
        } else {
            lights->colours[i] = zero;
            lights->dirs[i] = nuvec_y;
        }

        if (mtx) {
            NuVecMtxRotate_(&lights->dirs[i], &lights->dirs[i], mtx);
        }
    }
    if (scale != 1.0f) {
        NuVecScale_(&lights->colours[0], &lights->colours[0], scale);
        NuVecScale_(&lights->colours[1], &lights->colours[1], scale);
        NuVecScale_(&lights->colours[2], &lights->colours[2], scale);
    }

    lights->ambient = nuvec_zero;
    for (i = 0; i < 3; i++) {
        if (lights->ambients[i]) {
            level = lights->ambients[i]->multiplier * lights->ambient_levels[i];
            level = ApplyAntilights(lights->ambients[i], lights, level);
            lights->ambient.x = MIN(1.0f, lights->ambient.x + lights->ambients[i]->on_colour.x * level);
            lights->ambient.y = MIN(1.0f, lights->ambient.y + lights->ambients[i]->on_colour.y * level);
            lights->ambient.z = MIN(1.0f, lights->ambient.z + lights->ambients[i]->on_colour.z * level);
        }
    }
    if (scale != 1.0f) {
        NuVecScale_(&lights->ambient, &lights->ambient, scale);
    }
    NuVecNorm_(&lights->specular_dir, &lights->specular_dir);
}

#define RTL_GROUP_ONLY 16
#define RTL_GROUP_MASK 15
#define IN_GROUP(groups, group) ((groups) & (1 << (group)))
#define STRENGTH_(value, light, distance) \
    if ((light)->falloff <= (light)->radius) { \
        value = 1.0f; \
    } else { \
        length = NuFsqrt_(distance); \
        value = 1.0f - MAX(0.0f, MIN(1.0f, (length - (light)->radius) / ((light)->falloff - (light)->radius))); \
    }

extern void InsertLight_(RTL *light, RTLIDATA *lights, float value) asm("InsertLight");
extern float NuFsqrt_(float x) asm("NuFsqrt");
extern void *rtl_dynamic_pool asm("lbl_804087D8");
extern void *NuLstGetNext_(LISTHEAD *list, void *item) asm("NuLstGetNext");

static inline RTL *GetNextRTL(RTLSET *data, RTL *light) {
    RTL *next;

    if (data) {
        next = light + 1;
    } else {
        next = NuLstGetNext_(rtl_dynamic_pool, light);
    }
    return next;
}

static inline FORCE_INLINE void InsertAntiLight(RTL *light, RTLIDATA *lights, float value) {
    if (lights->nantilights < 3) {
        lights->antilights[lights->nantilights] = light;
        lights->antilight_levels[lights->nantilights] = value;
        lights->nantilights++;
    }
}

static inline FORCE_INLINE float Square(float value) {
    return value * value;
}

static inline FORCE_INLINE float length_squared(float x, float y, float z) {
    return x * x + y * y + z * z;
}

static inline FORCE_INLINE float DistanceSquared(RTL *light, NUVEC *position) {
    if (position) {
        return length_squared(position->x - light->pos.x, position->y - light->pos.y, position->z - light->pos.z);
    }
    return 0.0f;
}

void rtlApplySetScaleLoop(RTLSET *data, RTLIDATA *lights, NUVEC *position, NUMTX *mtx, int group, float scale) {
    RTL *light;
    float length;
    float distance;
    float level;
    int own;
    int kind;

    if (data) {
        light = data->lights;
    } else {
        light = NuLstGetNext_(rtl_dynamic_pool, 0);
    }

    if (group < 0) {
        own = 0;
    } else {
        own = (group & RTL_GROUP_ONLY) != 0;
        group &= RTL_GROUP_MASK;
    }
    while (light) {
        if (!light->type) {
            break;
        }

        if (group >= 0 && light->type != RTL_ANTILIGHT) {
            if (IN_GROUP(light->exclusions, group)) {
                light = GetNextRTL(data, light);
                continue;
            }
            if (light->assocs && light->type == RTL_CAMDIR && (group == -1 || !IN_GROUP(light->assocs, group))) {
                light = GetNextRTL(data, light);
                continue;
            }
            if (own && !light->assocs) {
                light = GetNextRTL(data, light);
                continue;
            }
        }
        if (!light || !light->type) {
            break;
        }

        if (!light->off) {
            switch (light->type) {
                case RTL_AMBIENT:
                    distance = DistanceSquared(light, position);
                    if (distance < Square(light->falloff)) {
                        STRENGTH_(level, light, distance)
                        if (level != 0.0f && level >= lights->ambient_levels[2]) {
                            InsertLight_(light, lights, level);
                        }
                    }
                    break;
                case RTL_POINT:
                case RTL_POINT_FLICKER:
                case RTL_DIRECTIONAL:
                case RTL_POINT_BLEND:
                case RTL_JON_FLICKER:
                    distance = DistanceSquared(light, position);
                    if (distance < Square(light->falloff)) {
                        STRENGTH_(level, light, distance)
                        if (level != 0.0f && level >= lights->levels[2]) {
                            InsertLight_(light, lights, level);
                        }

                        if (position && light->casts_shadow) {
                            if (light != lights->shadow_light) {
                                if (level != 0.0f && level > lights->shadow_target_level) {
                                    lights->shadow_light = light;
                                    lights->shadow_light_id = light->id;
                                    lights->shadow_target_level = level;
                                    if (light->type == RTL_DIRECTIONAL) {
                                        NuVecScale_(&lights->shadow_target, &light->dir, -1.0f);
                                    } else {
                                        NuVecSub_(&lights->shadow_target, position, &light->pos);
                                    }
                                    lights->shadow_blend = 1.0f;
                                }
                            } else {
                                lights->shadow_target_level = level;
                                if (light->type == RTL_DIRECTIONAL) {
                                    NuVecScale_(&lights->shadow_target, &light->dir, -1.0f);
                                } else {
                                    NuVecSub_(&lights->shadow_target, position, &light->pos);
                                }
                            }
                        }
                    }
                    break;
                case RTL_ANTILIGHT:
                    if (position) {
                        distance = length_squared(position->x - light->pos.x, position->y - light->pos.y,
                            position->z - light->pos.z);
                        if (distance < Square(light->falloff)) {
                            STRENGTH_(level, light, distance)
                            if (level != 0.0f) {
                                InsertAntiLight(light, lights, level);
                            }
                        }
                    }
                    break;

                case RTL_CAMDIR:
                    InsertLight_(light, lights, 2.0f);
                    break;
            }
        }
        light = GetNextRTL(data, light);
    }
}

/* Retail .rodata 0x80199154..0x80199164 (stripped/unmatched pool). */
static const u32 unk_80199154[4] = { 0, 0x3F000000, 0x3F800000, 0x3F7FBE77 };

extern float NuRandFloat(void) asm("fn_8000C038");

void rtlProcessLight(RTL *light, float time) {
    float t;

    switch (light->type) {
        case RTL_NONE:
            return;
        case RTL_POINT_FLICKER:

            if (light->timer >= 0.0f) {
                light->timer -= time;
                light->colour = light->on_colour;
                if (light->timer <= 0.0f) {
                    light->timer = -light->off_time - (NuRandFloat() * light->off_time_random);
                }
            } else {
                light->timer += time;
                light->colour = light->off_colour;
                if (light->timer >= 0.0f) {
                    light->timer = light->on_time + (NuRandFloat() * light->on_time_random);
                }
            }
            break;
        case RTL_POINT_BLEND:

            if (light->flicker_time >= 0.0f) {
                light->timer += time;
                t = MIN(1.0f, MAX(0.0f, light->timer / light->flicker_time));
                light->colour.x = (light->on_colour.x * t) + (light->off_colour.x * (1.0f - t));
                light->colour.y = (light->on_colour.y * t) + (light->off_colour.y * (1.0f - t));
                light->colour.z = (light->on_colour.z * t) + (light->off_colour.z * (1.0f - t));
                if (light->timer >= light->flicker_time) {
                    light->flicker_time = -light->off_time - (NuRandFloat() * light->off_time_random);
                    light->timer = 0.0f;
                }
            } else {
                light->timer -= time;
                t = MIN(1.0f, MAX(0.0f, light->timer / light->flicker_time));
                light->colour.x = (light->off_colour.x * t) + (light->on_colour.x * (1.0f - t));
                light->colour.y = (light->off_colour.y * t) + (light->on_colour.y * (1.0f - t));
                light->colour.z = (light->off_colour.z * t) + (light->on_colour.z * (1.0f - t));
                if (light->timer <= light->flicker_time) {
                    light->flicker_time = light->on_time + (NuRandFloat() * light->on_time_random);
                    light->timer = 0.0f;
                }
            }
            break;
        case RTL_JON_FLICKER:

            light->colour.x = (light->off_colour.x * light->blend) + (light->on_colour.x * (1.0f - light->blend));
            light->colour.y = (light->off_colour.y * light->blend) + (light->on_colour.y * (1.0f - light->blend));
            light->colour.z = (light->off_colour.z * light->blend) + (light->on_colour.z * (1.0f - light->blend));
            light->blend += light->blend_rate * time;
            light->blend = MAX(0.0f, MIN(1.0f, light->blend));
            light->timer -= time;
            if (light->timer <= 0.0f) {
                light->timer = light->off_time;
                if (light->blend_rate >= 0.0f) {
                    light->blend_rate = -(light->on_time + (NuRandFloat() * light->on_time_random));
                } else {
                    light->blend_rate = light->on_time + (NuRandFloat() * light->on_time_random);
                }
            }
            break;
    }
}

/* Retail .rodata 0x8019916C..0x80199694 (stripped/unmatched pool). */
static const u32 unk_8019916C[330] = {
    0x72746C53, 0x6574556E, 0x646F4275, 0x66666572, 0x202D2062, 0x75666665, 0x72206861, 0x73206F76,
    0x6572666C, 0x6F776564, 0, 0x43300000, 0, 0x437F0000, 0, 0x43300000,
    0x80000000, 0x3C000000, 0x62617200, 0x666F6F00, 0x25732573, 0x2E72746C, 0, 0x80000000,
    0x800000FF, 0x80808080, 0x80F0F0F0, 0x4173736F, 0x63204944, 0, 0x4578636C, 0x75646520,
    0x49440000, 0x55736572, 0x20494400, 0x4C696768, 0x74205479, 0x70650000, 0x506F696E, 0x74000000,
    0x4A6F6E20, 0x466C6963, 0x6B657200, 0x506F696E, 0x7420466C, 0x69636B65, 0x72000000, 0x506F696E,
    0x7420426C, 0x656E6400, 0x416D6269, 0x656E7400, 0x44697265, 0x6374696F, 0x6E616C00, 0x416E7469,
    0x6C696768, 0x74000000, 0x43616D64, 0x69720000, 0x466C6963, 0x6B657220, 0x4C696768, 0x74204F70,
    0x74696F6E, 0x73000000, 0x4C6F7720, 0x436F6C6F, 0x75722E2E, 0x2E000000, 0x48696768, 0x2054696D,
    0x65000000, 0x52616E64, 0x6F6D2048, 0x69676820, 0x54696D65, 0, 0x4C6F7720, 0x54696D65,
    0, 0x52616E64, 0x6F6D204C, 0x6F772054, 0x696D6500, 0x53746570, 0, 0x52616E64,
    0x6F6D2053, 0x74657000, 0x44757261, 0x74696F6E, 0, 0x4C696768, 0x74205072, 0x6F706572,
    0x74696573, 0, 0x54797065, 0x2E2E2E00, 0x436F6C6F, 0x75722E2E, 0x2E000000, 0x466C6963,
    0x6B657220, 0x4C696768, 0x74204F70, 0x74696F6E, 0x732E2E2E, 0, 0x4173736F, 0x63696174,
    0x65204944, 0x2873292E, 0x2E2E0000, 0x4578636C, 0x75646520, 0x49442873, 0x292E2E2E, 0,
    0x55736572, 0x2049442E, 0x2E2E0000, 0x4D756C74, 0x69706C69, 0x65720000, 0x252E3066, 0,
    0x47726F75, 0x70204944, 0, 0x43617374, 0x20536861, 0x646F7700, 0x48617320, 0x53706563,
    0x756C6172, 0, 0x48696465, 0x204C6967, 0x68747300, 0x44656C65, 0x7465204C, 0x69676874,
    0x3F000000, 0x59657300, 0x4E6F0000, 0x4C696768, 0x74204564, 0x69746F72, 0x204F7074, 0x696F6E73,
    0, 0x4C696768, 0x74205072, 0x6F706572, 0x74696573, 0x2E2E2E00, 0x436F7079, 0,
    0x50617374, 0x65204E65, 0x77000000, 0x50617374, 0x6520496E, 0x746F0000, 0x436F7079, 0x20546F20,
    0x47726F75, 0x70000000, 0x556E646F, 0, 0x5265646F, 0, 0x4E6F205A, 0x20427566,
    0x66657200, 0x4E656172, 0x20436C69, 0x70204174, 0x20437572, 0x736F7200, 0x48696465, 0x204C6967,
    0x6874732E, 0x2E2E0000, 0x53617665, 0x204C6967, 0x6874732F, 0x466F6700, 0x4C6F6164, 0x204C6967,
    0x6874732F, 0x466F6700, 0x52616C70, 0x6820436F, 0x6E74726F, 0x6C730000, 0x53746576, 0x6520436F,
    0x6E74726F, 0x6C730000, 0x466F6720, 0x53657474, 0x696E6773, 0, 0x466F6720, 0x436F6C6F,
    0x75722E2E, 0x2E000000, 0x466F6720, 0x44656E73, 0x69747900, 0x466F6720, 0x53746172, 0x74000000,
    0x466F6720, 0x456E6400, 0x48617A65, 0x20436F6C, 0x6F75722E, 0x2E2E0000, 0x48617A65, 0x2044656E,
    0x73697479, 0, 0x426C7572, 0x2044656E, 0x73697479, 0, 0x466F6720, 0x45646974,
    0x6F72204F, 0x7074696F, 0x6E730000, 0x466F6720, 0x53657474, 0x696E6773, 0x2E2E2E00, 0,
    0x40800000, 0x41200000, 0x3F800000, 0x42FE0000, 0x43000000, 0x44FA0000, 0x7F7FFFFF, 0x3F800000,
    0, 0x43300000, 0x80000000, 0x3F000000, 0x3DCCCCCD, 0x7F7FFFFF, 0x3F800000, 0x43300000,
    0x80000000, 0x41200000, 0x42C80000, 0x437F0000, 0x40000000, 0x4C312D50, 0x5245562C, 0x2052312D,
    0x4E455854, 0, 0x583D4144, 0x442C2054, 0x52493D44, 0x454C2C4C, 0x2D55503D, 0x4C4F434B,
    0x2C4F3D41, 0x444A5553, 0x542C2053, 0x454C4543, 0x543D5345, 0x4C454354, 0, 0x583D4144,
    0x442C2053, 0x454C4543, 0x543D5345, 0x4C454354, 0, 0x4C2D4C45, 0x46543D50, 0x5245562C,
    0x204C2D52, 0x49474854, 0x3D4E4558, 0x54000000, 0x5351523D, 0x4144442C, 0x20545249, 0x3D44454C,
    0x2C204C2D, 0x55503D4C, 0x4F434B2C, 0x20583D41, 0x444A5553, 0x542C204F, 0x3D53454C, 0x45435400,
    0x4C2D5550, 0x2F444F57, 0x4E3D4144, 0x4A204641, 0x4C4C4F46, 0x462C204C, 0x2D4C4546, 0x542F5249,
    0x4748543D, 0x41444A20, 0x494E4E45, 0x52205241, 0x44495553, 0x0A4C2D53, 0x5449434B, 0x3D4D4F56,
    0x452C2052, 0x2D535449, 0x434B3D41, 0x444A2044, 0x49520000, 0x5351523D, 0x4144442C, 0x204F3D53,
    0x454C4543, 0x54000000,
};

s32 rtlInitDynamic(void* arg, s32* data, s32 count)
{
    s32 local = *data;
    lbl_804087D8 = NuLstCreateBuff(count, 0x8c, arg, &local, 0x10);
    if (!lbl_804087D8)
        (*NuErrorProlog(lbl_801990A8, 0x26f))(lbl_801990D0, count);
    lbl_804087E0 = 0;
    lbl_804087DC = count;
    return count;
}

s32 fn_8006EB98();
extern void *lbl_80408720;
extern s32 lbl_80408724;

void fn_8006EB40(void) {
    s32 (*temp_r0)();

    if (((s32) lbl_80408724 != 0) && ((void *) lbl_80408720 != NULL)) {
        temp_r0 = (*(s32 (**)())((s8 *)(lbl_80408720) + (0x30)));
        if (temp_r0 != NULL) {
            temp_r0();
        }
    } else {
        fn_8006EB98();
    }
}

s32 fn_8002D9E8(s32, s32, s32, s32, s32, s32);
s32 fn_8002DAD0(s32);

void fn_800716D4(s32 arg0) {
    fn_8002D9E8(arg0 + 0x9C, arg0 + 0x78, arg0 + 0xA8, arg0 + 0x84, arg0 + 0xB4, arg0 + 0x90);
    fn_8002DAD0(arg0 + 0xC0);
}

extern s32 lbl_804087DC;

s32 rtlDynamicSetType(s32 arg0, s8 arg1) {
    void *temp_r3;

    if (((s32) lbl_804087D8 != 0) && (arg0 >= 0) && (arg0 < (s32) lbl_804087DC) && ((u32) (arg1 - 1) <= 7U)) {
        temp_r3 = NuLstGetByIdx(lbl_804087D8, arg0);
        if (temp_r3 != NULL) {
            (*(s8 *)((s8 *)(temp_r3) + (0x58))) = arg1;
            return 1;
        }
    }
    return 0;
}

s32 rtlGetDirection(s32 arg0, u32 arg1, s32 *arg2) {
    if ((arg0 != 0) && (arg2 != NULL)) {
        if (arg1 > 0x80U) {
            return 0;
        }
        *arg2 = (arg1 * 0x8C) + arg0 + 0x10;
        return 1;
    }
    return 0;
}

s32 fn_8006ECF0();
extern s32 lbl_80408728;

s32 fn_8006EB98(void) {
    s32 var_r3;

    var_r3 = lbl_80408728;
    if (var_r3 != 0) {
        var_r3 = fn_8006ECF0();
    }
    return var_r3;
}

void rtlResetEx(void *, s32);

void fn_800716B0(void *arg0) {
    rtlResetEx(arg0, 0);
}

extern void NuLstFree(void*);
void rtlDynamicFree(s32 id)
{
    u8* light;

    if (lbl_804087D8 && id >= 0 && id < lbl_804087DC) {
        light = NuLstGetByIdx(lbl_804087D8, id);
        if (light) {
            NuLstFree(light);
            lbl_804087E0 -= 1;
        }
    }
}

extern void* NuLstGetNext(void*, void*);
s32 rtlResetDynamic(void)
{
    void* next;
    void* light;

    if (lbl_804087D8) {
        light = NuLstGetNext(lbl_804087D8, NULL);
        if (light) {
            do {
                next = NuLstGetNext(lbl_804087D8, light);
                NuLstFree(light);
                light = next;
            } while (light);
        }
        lbl_804087E0 = 0;
    }
    return lbl_804087DC;
}

s32 rtlFindByUserId(u8* set, s32 id)
{
    s32 i;
    if (set) {
        for (i = 0; i < 128; ++i) {
            if (set[0x5c] && *(u16*)(set + 0x6c) == id) return i;
            set += 0x8c;
        }
    }
    return -1;
}

extern f32 lbl_804087FC;
void rtlProcessLight(RTL *light, float time);

void fn_80071848(u8* set, f32 dt)
{
    void* p;
    u8* light;
    s32 i;
    lbl_804087FC = dt;
    if (lbl_804087D8) {
        p = NuLstGetNext(lbl_804087D8, 0);
        while (p) {
            rtlProcessLight(p, dt);
            p = NuLstGetNext(lbl_804087D8, p);
        }
    }
    if (set) {
        light = set + 4;
        i = 0;
        if (light[0x58]) {
            do {
                rtlProcessLight(light, dt);
                ++i;
                light += 0x8c;
            } while (i <= 127 && light[0x58]);
        }
    }
}

extern s32 lbl_804087F4;
void InsertLight(struct rtl_s* light, struct rtldata_s* data, f32 strength)
{
    s32 i, j;
    if (light->type != 1) {
        for (i = 0; i < 3; ++i) {
            if (strength > data->directionalStrength[i]) {
                for (j = 2; j != i; --j) {
                    data->directional[j] = data->directional[j - 1];
                    data->directionalStrength[j] = data->directionalStrength[j - 1];
                }
                data->directional[i] = light;
                data->directionalStrength[i] = strength;
                return;
            }
        }
    } else {
        for (i = 0; i < 3; ++i) {
            if (strength > data->ambientStrength[i]) {
                for (j = 2; j != i; --j) {
                    data->ambient[j] = data->ambient[j - 1];
                    data->ambientStrength[j] = data->ambientStrength[j - 1];
                }
                data->ambient[i] = light;
                data->ambientStrength[i] = strength;
                return;
            }
        }
    }
    lbl_804087F4 = 1;
}

void rtlCalcLights(NUVEC *position, NUMTX *mtx, float scale, RTLDATA *data);

void rtlApplySetScaleLoop(RTLSET *data, RTLIDATA *lights, NUVEC *position, NUMTX *mtx, int group, float scale);

extern void rtlCalcShadow(struct rtldata_s*);
extern const f32 lbl_80199898[];
void fn_80071720(void* set, struct rtldata_s* data, void* pos, void* rot, s32 identity, f32 scale)
{
    struct rtldata_s local;
    struct rtldata_s* p;
    f32 zero;
    if (!data) {
        p = &local;
        p->field140 = lbl_80199898[0];
        rtlResetEx(p, 1);
    } else {
        p = data;
        zero = lbl_80199898[0];
        p->field140 = zero;
        rtlResetEx(p, 0);
        if (p->cachedLight && p->cachedLight->uid != p->cachedUid) {
            p->cachedLight = 0;
            p->cachedUid = 0;
            p->cachedValue = zero;
        }
    }
    /* Separate passes preserve ProDG's floating-point register lifetimes. */
    do {
        if (lbl_804087D8 && lbl_804087E4)
            rtlApplySetScaleLoop(0, p, pos, rot, identity, scale);
    } while (0);
    do {
        if (set) rtlApplySetScaleLoop(set, p, pos, rot, identity, scale);
    } while (0);
    rtlCalcLights(pos, rot, scale, p);
    rtlCalcShadow(p);
}

s32 EdFileReadUnsignedInt(void)
{
    s32 value;
    u8* dest = (u8*)&value;
    s32 remaining = 4;
    u8* bytes = dest;
    do {
        s32 n = 0x1000 - lbl_8040AEF8;
        if (n > remaining) n = remaining;
        memcpy(dest, lbl_803D4680 + lbl_8040AEF8, n);
        dest += n;
        remaining -= n;
        lbl_8040AEF8 += n;
        if (lbl_8040AEF8 == 0x1000 && lbl_804087CC != -1) {
            switch (lbl_804087C8) {
            case 0: break;
            case 1: NuFileRead(lbl_804087CC, lbl_803D4680, 0x1000);
            case 2: lbl_8040AEF8 = 0; break;
            }
        }
    } while (remaining > 0);
    if (lbl_804087D4) {
        u8 a = *(u8*)&value;
        u8 b = bytes[1];
        u8 d = bytes[3];
        *(u8*)&value = d;
        bytes[3] = a;
        bytes[1] = bytes[2];
        bytes[2] = b;
    }
    return value;
}

extern void *memset();
extern const f32 lbl_80199134[], lbl_80199138[];
extern struct nuvec_s lbl_801B0EF0[];
void rtlResetEx(void* arg, s32 reset)
{
    struct rtldata_s* p = arg;
    struct nuvec_s black;
    struct nuvec_s* blackP = &black;
    struct rtldata_s* cursor;
    s32 i;
    memset(blackP, 0, 12);
    cursor = p;
    for (i = 0; i < 3; ++i) {
        cursor->ambient[0] = 0;
        cursor->directional[0] = 0;
        cursor->ambientStrength[0] = lbl_80199134[0];
        cursor->directionalStrength[0] = lbl_80199134[0];
        cursor = (struct rtldata_s*)((u8*)cursor + 4);
    }
    p->antiCount = 0;
    p->field120 = lbl_80199138[0];
    p->intensity[0] = p->intensity[1] = p->intensity[2] = p->colour = black;
    p->direction[0] = p->direction[1] = p->direction[2] = lbl_801B0EF0[0];
    if (reset) {
        p->cachedLight = 0;
        p->cachedUid = 0;
        p->cachedValue = lbl_80199134[0];
        p->shadowBlend = lbl_80199134[0];
        p->blendedValue = lbl_80199134[0];
    }
}

s32 rtlDynamicEnable(s32 id, s32 enabled)
{
    struct rtl_s* p;
    s32 previous;
    u32 oldDisabled;
    if (!lbl_804087D8 || id < 0 || id >= lbl_804087DC ||
        !(p = (struct rtl_s*)NuLstGetByIdx(lbl_804087D8, id))) return 0;
    previous = p->disabled;
    oldDisabled = previous;
    previous = ~oldDisabled;
    p->disabled = enabled == 0;
    return previous & 1;
}

extern void* NuLstAllocTail(void*);
extern const f32 lbl_80199094[], lbl_80199098[], lbl_8019909C[], lbl_801990A0[], lbl_801990A4[];
extern struct nuvec_s lbl_801B0ECC[];
extern u16 lbl_80408804;
s32 rtlDynamicAlloc(void)
{
    struct rtl_s* p;
    if (!lbl_804087D8) return -1;
    p = NuLstAllocTail(lbl_804087D8);
    if (p) {
        p->type = 4;
        p->position = lbl_801B0ECC[0];
        p->innerRadius = lbl_80199094[0];
        p->outerRadius = lbl_80199098[0];
        p->primaryColour.x = lbl_80199094[0];
        p->primaryColour.y = lbl_80199094[0];
        p->primaryColour.z = lbl_80199094[0];
        p->secondaryColour.x = lbl_8019909C[0];
        p->secondaryColour.y = lbl_8019909C[0];
        p->secondaryColour.z = lbl_8019909C[0];
        p->type = 2;
        p->disabled = 0;
        p->field5e = 0;
        p->field60 = 0;
        p->onTime = lbl_801990A0[0];
        p->onRandom = lbl_801990A0[0];
        p->offTime = lbl_801990A0[0];
        p->offRandom = lbl_801990A0[0];
        p->timer = lbl_801990A4[0];
        p->yaw = p->pitch = 0;
        p->direction.x = lbl_801990A4[0];
        p->direction.y = lbl_801990A4[0];
        p->direction.z = lbl_80199094[0];
        p->period = lbl_801990A4[0];
        p->intensity = lbl_80199094[0];
        NuVecRotateX(&p->direction, &p->direction, p->pitch);
        NuVecRotateY(&p->direction, &p->direction, p->yaw);
        p->uid = lbl_80408804++;
        if (!lbl_80408804) ++lbl_80408804;
        {
            s32 id = *(u16*)((u8*)p - 4);
            ++lbl_804087E0;
            return id;
        }
    }
    return -1;
}

static inline s32 rtlFindTemplate(u8* set, s32 id)
{
    s32 i;
    if (set) {
        u8* p;
        i = 0;
        p = set;
        for (; i < 128; ++i) {
            if (p[0x5c] && *(u16*)(p + 0x6c) == id) return i;
            p += 0x8c;
        }
    }
    return -1;
}
s32 rtlDynamicAllocTemplate(u8* set, s32 id)
{
    u8* source;
    s32 alloc;
    s32 found = rtlFindTemplate(set, id);
    if (found >= 0) {
        alloc = rtlDynamicAlloc();
        if (alloc >= 0) {
            struct rtl_s* light = (struct rtl_s*)NuLstGetByIdx(lbl_804087D8, alloc);
            source = set + found * 0x8c;
            *light = *(struct rtl_s*)(source + 4);
            return alloc;
        }
    }
    return -1;
}

extern f32 lbl_80199154[], lbl_80199158[], lbl_8019915C[], lbl_80199160[];
extern struct nuvec_s lbl_801BB46C[];
extern f32 lbl_804087FC, lbl_80408800;
extern f32 fn_8000C038(void);
extern void fn_8000CE8C(struct nuvec_s*, struct nuvec_s*, struct nuvec_s*, f32);
void rtlCalcShadow(struct rtldata_s* p)
{
    f32 half, zero, one;
    if (p->cachedLight && lbl_804087FC != lbl_80199154[0] &&
        (p->cachedLight->type == 3 || p->cachedLight->type == 8)) {
        f32 random = fn_8000C038();
        half = lbl_80199158[0];
        p->shadowDirection.x = (random - half) * lbl_801BB46C[0].x + p->shadowDirection.x;
        p->shadowDirection.y = (fn_8000C038() - half) * lbl_801BB46C[0].y + p->shadowDirection.y;
        p->shadowDirection.z = (fn_8000C038() - half) * lbl_801BB46C[0].z + p->shadowDirection.z;
    }
    zero = lbl_80199154[0];
    if (p->cachedValue != zero) NuVecNorm(&p->shadowDirection, &p->shadowDirection);
    if (p->shadowBlend != zero) {
        one = lbl_8019915C[0];
        if (p->shadowBlend == one) {
            p->previousShadowDirection = p->blendedShadowDirection;
            p->shadowBlend = lbl_80199160[0];
            p->previousValue = p->blendedValue;
        }
        fn_8000CE8C(&p->blendedShadowDirection, &p->previousShadowDirection, &p->shadowDirection, p->shadowBlend);
        NuVecNorm(&p->blendedShadowDirection, &p->blendedShadowDirection);
        p->blendedValue = p->previousValue * p->shadowBlend + p->cachedValue * (one - p->shadowBlend);
        /* Keep the MAX operand order and repeated expression for ProDG. */
        p->shadowBlend = (p->shadowBlend - lbl_804087FC * lbl_80408800) < zero ?
            zero : (p->shadowBlend - lbl_804087FC * lbl_80408800);
    } else {
        p->blendedShadowDirection = p->shadowDirection;
        p->blendedValue = p->cachedValue;
    }
}

/* Retail .rodata 0x80199694..0x8019972C (light type strings and pointer table). */
static const char unk_80199694[8] __attribute__((section(".rodata"))) = "INVALID";
static const char unk_8019969C[8] __attribute__((section(".rodata"))) = "AMBIENT";
static const char unk_801996A4[8] __attribute__((section(".rodata"))) = "POINT";
static const char unk_801996AC[16] = "POINT FLICKER";
static const char unk_801996BC[12] = "DIRECTIONAL";
static const char unk_801996C8[8] __attribute__((section(".rodata"))) = "CAMDIR";
static const char unk_801996D0[12] = "POINT BLEND";
static const char unk_801996DC[12] = "ANTILIGHT";
static const char unk_801996E8[12] = "JON FLICKER";
static const char unk_801996F4[16] = "ALSO INVALID";
static const char *const unk_80199704[10] = {
    unk_80199694, unk_8019969C, unk_801996A4, unk_801996AC, unk_801996BC,
    unk_801996C8, unk_801996D0, unk_801996DC, unk_801996E8, unk_801996F4,
};

/* Retail .rodata 0x8019972C..0x8019981C. */
static const u32 unk_8019972C[60] = {
    0x52544C20, 0x45646974, 0x6F720000, 0x504F533A, 0x20252E30, 0x33662025, 0x2E303366, 0x20252E30,
    0x33660000, 0x54595045, 0x3A202573, 0, 0x52414449, 0x55533A20, 0x252E3033, 0x66000000,
    0x46414C4C, 0x204F4646, 0x3A20252E, 0x30336600, 0x4D554C54, 0x49504C49, 0x45523A20, 0x252E3066,
    0, 0x43415354, 0x20534841, 0x444F573A, 0x20257300, 0x59455300, 0x4E4F0000, 0x53504543,
    0x554C4152, 0x3A202573, 0, 0x55534552, 0x2049443A, 0x20282564, 0x29257300, 0x5B484153,
    0x20415353, 0x4F43535D, 0, 0x5B484153, 0x20455843, 0x4C555349, 0x4F4E535D, 0,
    0x47524F55, 0x50204944, 0x3A202825, 0x64290000, 0x2A2A4C4F, 0x434B4544, 0x2A2A0000, 0x554E444F,
    0x2025642F, 0x25642F25, 0x64000000, 0x3F000000,
};

/* Retail .rodata 0x8019981C..0x80199834 (fog shape string and pointer table). */
static const char unk_8019981C[12] = "SPHERICAL";
static const char *const unk_80199828[3] = {
    unk_80199694, unk_8019981C, unk_801996F4,
};

/* Retail .rodata 0x80199834..0x801999B8. */
static const u32 unk_80199834[97] = {
    0x466F6720, 0x45646974, 0x6F720000, 0x464F474D, 0x4F44453A, 0x2053454C, 0x45435449, 0x4F4E0000,
    0x464F474D, 0x4F44453A, 0x2043414D, 0x45524120, 0x504F5300, 0x3F800000, 0x3E19999A, 0x5265616C,
    0x74696D65, 0x204C6967, 0x68742045, 0x6469746F, 0x72000000, 0, 0x3F800000, 0x461C4000,
    0, 0, 0x43000000, 0, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65,
    0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74,
    0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100,
    0x523A2531, 0x2E326620, 0x473A2531, 0x2E326620, 0x423A2531, 0x2E326600, 0, 0x43300000,
    0, 0x437F0000, 0x80000000, 0x800000FF, 0x80808080, 0x80F0F0F0, 0x5069636B, 0x20436F6C,
    0x6F757200, 0, 0x523A3F3F, 0x20473A3F, 0x3F20423A, 0x3F3F0000, 0x436F7079, 0x20546F20,
    0x436C6970, 0x626F6172, 0x64000000, 0x50617374, 0x65204672, 0x6F6D2043, 0x6C697062, 0x6F617264,
    0, 0xBF800000, 0xBF800000, 0x3F800000, 0xBF800000, 0x3F800000, 0x3F800000, 0xBF800000,
    0x3F800000, 0, 0, 0, 0x3F000000, 0x437F0000, 0x437F0000, 0x437F0000,
    0,
};

/* .bss: retail range, address order (tools/bss_promote.py) */
u32 lbl_802C4EC8[0x14 / sizeof(u32)] __attribute__((section(".bss")));

extern void fn_800140EC(void *);
extern void fn_80014248(u32);
extern void fn_80025C38(s32, s32, s32, s32, u32, u32);
extern void fn_80027A48(s32, s32, s32, s32, u32, u32);
extern void fn_80027EA4(s32, s32, s32, const char *, ...);
extern s32 lbl_8040A614;
extern s32 lbl_8040AD04;
extern s32 lbl_8040AD14;

struct rtl_item_s {
    struct rtl_item_s *next;
    u8 pad04[0x38];
    s32 (*draw)(s32, struct rtl_item_s *, s32, s32, s32, s32);
};

struct rtl_menu_s {
    struct rtl_item_s *first;
    u8 pad04[4];
    struct rtl_item_s *sel;
    struct rtl_item_s *top;
    struct rtl_item_s *cur;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    void *font;
    u8 pad28[4];
    const char *title;
    u8 pad30[4];
    struct rtl_menu_s *child;
};

s32 fn_8006ECF0(struct rtl_menu_s *menu)
{
    s32 y;
    s32 h;

    y = menu->y;
    if (menu->font != NULL) {
        fn_800140EC(menu->font);
    }

    if (menu->title != NULL) {
        s32 ty, toff;
        h = (lbl_8040AD04 + (lbl_8040AD04 >> 2)) >> 3;
        ty = y << 3;
        toff = (((h << 3) - lbl_8040AD04) >> 1) + lbl_8040AD14;
        fn_80025C38(menu->x << 4, ty, menu->w << 4, h << 3, 0x80000000, lbl_802C4EC8[lbl_80408758]);
        y += h;
        fn_80014248(0x80FFFFFF);
        fn_80027EA4((menu->x + 1) << 4, ty + toff, 0, menu->title);
    }

    if (menu->top != NULL) {
        struct rtl_item_s *item = menu->top;
        s32 scrollDown = 0;
        if (menu->sel != NULL) {
            scrollDown = 1;
        }

        if (item != menu->first) {
            s32 nextY;
            h = (lbl_8040AD04 + (lbl_8040AD04 >> 2)) >> 4;
            fn_80025C38(menu->x << 4, y << 3, menu->w << 4, h << 3, 0x80000000, lbl_802C4EC8[lbl_80408758]);
            nextY = y + h;
            fn_80027694((menu->x * 2 + menu->w) << 3, (y + 1) << 3, ((menu->x * 2 + menu->w) << 3) - ((h - 2) << 4), (nextY - 2) << 3, 0x80FFFFFF, lbl_802C4EC8[0]);
            fn_80027694((menu->x * 2 + menu->w) << 3, (y + 1) << 3, ((menu->x * 2 + menu->w) << 3) + ((h - 2) << 4), (nextY - 2) << 3, 0x80FFFFFF, lbl_802C4EC8[0]);
            y = nextY;
        }

        menu->cur = item;
        do {
            s32 selected;
            s32 ix, iw, ih;

            if (item == menu->sel) {
                scrollDown = 0;
            }
            selected = (item == menu->sel && menu->child == NULL);
            ix = menu->x;
            iw = menu->w;
            lbl_8040A614 = iw;
            ih = item->draw(0, item, ix, y, iw, selected);
            if (selected) {
                fn_80027A48((ix + 1) << 4, y << 3, (lbl_8040A614 - 1) << 4, (ih - 1) << 3, 0x80FFFFFF, lbl_802C4EC8[0]);
            }
            eduiDrawDisabled((u8 *)item, ix, y, iw, ih);
            y += ih;
            item = item->next;
            if (item != NULL) {
                if (y >= menu->y + menu->h) {
                    h = (lbl_8040AD04 + (lbl_8040AD04 >> 2)) >> 4;
                    fn_80025C38(menu->x << 4, y << 3, menu->w << 4, h << 3, 0x80000000, lbl_802C4EC8[lbl_80408758]);
                    fn_80027694((menu->x * 2 + menu->w) << 3, (y + h - 2) << 3, ((menu->x * 2 + menu->w) << 3) - ((h - 2) << 4), (y + 1) << 3, 0x80FFFFFF, lbl_802C4EC8[0]);
                    fn_80027694((menu->x * 2 + menu->w) << 3, (y + h - 2) << 3, ((menu->x * 2 + menu->w) << 3) + ((h - 2) << 4), (y + 1) << 3, 0x80FFFFFF, lbl_802C4EC8[0]);
                    break;
                }
                menu->cur = item;
            }
        } while (item != NULL);

        if (scrollDown != 0) {
            if (menu->top->next != NULL) {
                menu->top = menu->top->next;
            }
        }
    }

    fn_80027A48((menu->x - 1) << 4, (menu->y - 1) << 3, (menu->w + 2) << 4, (y - menu->y + 2) << 3, 0x80000000, lbl_802C4EC8[0]);
    if (menu->child != NULL) {
        fn_8006ECF0(menu->child);
    }
}
