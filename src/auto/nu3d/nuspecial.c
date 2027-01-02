#include "nu3dx/nu3dx.h"

#include "lsw/clib.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nuhgobjtypes.h"
#include "lsw/nutexanm.h"

/* Retail .rodata 0x8018F914..0x8018F954 (stripped/unmatched pool). */
static const u32 unk_8018F914[16] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E7533, 0x642F6E67, 0x635F6F62, 0x6A2F2E2E,
    0x2F6E7573, 0x70656369, 0x616C2E63, 0, 0x4F626A20, 0x25642920, 0x3C25733E, 0,
};

extern s32 lbl_80407BA8;
extern s32 lbl_80407BAC;
extern f32 lbl_80407BB0;
extern u32 lbl_80407BB8;
extern char lbl_8018F914[];
extern char str_NuSpecialFind_NotFound[];
extern char str_NuSpecialFindMulti_SceneNull[];
extern f32 lbl_8018F9EC[];

void (*NuDebugMsgProlog(char* file, s32 line))();
s32 strcasecmp(char* a, char* b);
char* NuStrIStr(char* haystack, char* needle);
s32 fn_800119C8(struct nuhspecial_s* special, struct numtx_s* mtx, s32 mode, s32 a, s32 b);
s32 fn_80027688(struct nugobj_s* gobj, struct numtx_s* mtx);
f32 fn_8000CB50(struct nuvec_s* v);
s32 fn_80023628(struct nuvec_s* min, struct nuvec_s* max, struct numtx_s* mtx, f32 margin, s32 flags);

struct nuvtxstateattr_s {
    s8 unknown00;
    u8 unknown01;
    u8 unknown02[2];
    s32 unknown04;
};

struct nuvtxstate_s {
    u8 unknown00[8];
    struct nuvtxstateattr_s attr;
};

struct nuvtxstates_s {
    s32 count;
    u8* bytes;
    void* blocks;
    struct nuvtxstate_s* states;
};

struct nuspecialglobals_s {
    u8 unknown000[0x530];
    struct nuvtxstates_s vtxStates;
};

extern struct nuspecialglobals_s lbl_801B0F88;

static inline void NuVtxStateAttrInit(struct nuvtxstateattr_s* attr, u8 a, s32 b, s8 c)
{
    attr->unknown00 = c;
    attr->unknown04 = b;
    attr->unknown01 = a;
}

void fn_80012C44(u8** buffer, s32 unused, s32 count)
{
    s32 i;

    lbl_801B0F88.vtxStates.count = count;
    lbl_801B0F88.vtxStates.bytes = *buffer;
    *buffer += count;
    lbl_801B0F88.vtxStates.blocks = (void*)(((u32)*buffer + 3) & ~3);
    *buffer = (u8*)((((u32)*buffer + 3) & ~3) + count * 0x24);
    lbl_801B0F88.vtxStates.states = (struct nuvtxstate_s*)(((u32)*buffer + 0xF) & ~0xF);
    *buffer = (u8*)((((u32)*buffer + 0xF) & ~0xF) + count * 0x10);
    for (i = 0; i < count; i++) {
        lbl_801B0F88.vtxStates.bytes[i] = 0;
        NuVtxStateAttrInit(&lbl_801B0F88.vtxStates.states[i].attr, 4, 0, -0x7C);
    }
}

#define FILE_NAME lbl_8018F914

extern ErrorFunction *NuDebugMsgProlog_(char *file, int line) asm("NuDebugMsgProlog");
extern int special_debug asm("lbl_80407BA8");

static inline int SpecialFindDisplayList(NUGSCENE *scene, NUHSPECIAL *handle, char *name, int warn) {
    int i;
    NUDISPLAYSPECIAL *display;

    if (!scene) {
        return 0;
    }
    display = scene->display_scene->specials;
    for (i = 0; i < scene->display_scene->nspecials; display++, i++) {
        if (strcasecmp(name, display->name) == 0) {
            handle->scene = scene;
            handle->display = display;
            handle->special = 0;
            return 1;
        }
    }
    if (warn && special_debug) {
        NuDebugMsgProlog_(FILE_NAME, 340)("NuSpecialFind: Unable to find special object <%s>", name);
    }
    handle->scene = 0;
    handle->special = 0;
    handle->display = 0;
    return 0;
}

int NuSpecialFind(NUGSCENE *scene, NUHSPECIAL *handle, char *name, int warn) {
    int i;
    NUSPECIAL *special;

    if (!scene) {
        handle->scene = 0;
        handle->special = 0;
        handle->display = 0;
        return 0;
    }
    if (scene->display_scene) {
        return SpecialFindDisplayList(scene, handle, name, 1);
    }
    special = scene->specials;
    for (i = 0; i < scene->numspecial; special++, i++) {
        if (strcasecmp(name, special->name) == 0) {
            handle->scene = scene;
            handle->special = special;
            handle->display = 0;
            return 1;
        }
    }
    if (warn) {
        NuDebugMsgProlog_(FILE_NAME, 394)("NuSpecialFind: Unable to find special object <%s>", name);
    }
    handle->scene = 0;
    handle->special = 0;
    handle->display = 0;
    return 0;
}

/* Retail .rodata 0x8018F988..0x8018FBB4 (stripped/unmatched pool). */
static const u32 unk_8018F988[139] = {
    0x4E755370, 0x65636961, 0x6C46696E, 0x644D756C, 0x74692073, 0x63656E65, 0x20697320, 0x4E554C4C,
    0, 0x4E755370, 0x65636961, 0x6C476574, 0x46697273, 0x743A2053, 0x63656E65, 0x20636F6E,
    0x7461696E, 0x73206E6F, 0x20737065, 0x6369616C, 0x206F626A, 0x65637473, 0, 0,
    0, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F,
    0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54,
    0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x2E2E2F6E, 0x75326170, 0x692E6C65,
    0x676F6763, 0x2F6E7533, 0x642F6E67, 0x635F6F62, 0x6A2F2E2E, 0x2F6E7573, 0x706C696E, 0x652E6300,
    0x53706C69, 0x6E652025, 0x6429203C, 0x25733E00, 0x43300000, 0x80000000, 0x38000000, 0,
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100, 0x4E6F726D, 0x616C6973, 0x65642048, 0x65696768, 0x743A2566,
    0x0A000000, 0x48656967, 0x68743A25, 0x640A0000, 0x56657273, 0x696F6E3A, 0x25640A00, 0x4E75416C,
    0x6C6F6365, 0x643A2564, 0x0A000000, 0x4E6F726D, 0x616C6973, 0x65642042, 0x61736520, 0x6C696E65,
    0x206F6666, 0x7365743A, 0x25660A00, 0x42617365, 0x206C696E, 0x65206F66, 0x66736574, 0x3A25640A,
    0, 0x496E7465, 0x72204368, 0x61722047, 0x61703A25, 0x640A0000, 0x4E756D20, 0x43686172,
    0x733A2564, 0x0A000000, 0x41736369, 0x6920252E, 0x30326420, 0x28256329, 0x203D2025, 0x640A0000,
    0x43686172, 0x20252E30, 0x3264203A, 0x20256478, 0x25640000, 0x2025642C, 0x25642074, 0x6F202564,
    0x2C25640A, 0, 0x43800000,
};

s32 NuSpecialFindMulti(struct nugscn_s* scene, struct nuhspecial_s* dest, char* name, s32 max, s32 warn)
{
    struct nudisplayspecial_s* legacyDs = NULL;
    struct nudisplayspecial_s* ds;
    struct nuspecial_s* sp;
    s32 c1;
    s32 i1;
    s32 c2;
    s32 i2;

    if (scene != NULL) {
        if (scene->displayScene == NULL) {
            goto legacy;
        }
    {
        c1 = 0;
        ds = scene->displayScene->specials;
        for (i1 = 0; i1 < scene->displayScene->numSpecials; i1++, ds++) {
            if (NuStrIStr(ds->name, name) != NULL) {
                dest->scene = scene;
                c1++;
                dest->display = ds;
                dest->special = NULL;
                dest++;
                if (c1 >= max) {
                    goto done;
                }
            }
        }
        if (warn != 0 && lbl_80407BA8 != 0) {
            (*NuDebugMsgProlog(lbl_8018F914, 0x1B0))(str_NuSpecialFind_NotFound, name);
        }
    done:
        return c1;
    }
    }
    (*NuDebugMsgProlog(lbl_8018F914, 0x1CF))(str_NuSpecialFindMulti_SceneNull);
    return 0;
legacy:
    c2 = 0;
    sp = scene->specials;
    for (i2 = 0; i2 < scene->numSpecial; i2++, sp++, legacyDs++) {
        if (NuStrIStr(sp->name, name) != NULL) {
            dest->scene = scene;
            dest->special = sp;
            if (scene->displayScene != NULL) {
                dest->display = legacyDs;
            } else {
                dest->display = NULL;
            }
            c2++;
            dest++;
            if (c2 >= max) {
                return c2;
            }
        }
    }
    if (warn != 0 && lbl_80407BA8 != 0) {
        (*NuDebugMsgProlog(lbl_8018F914, 0x1EC))(str_NuSpecialFind_NotFound, name);
    }
    return c2;
}

s32 NuSpecialExists(struct nuhspecial_s* special)
{
    if (special != NULL && (special->special != NULL || special->display != NULL)) {
        return 1;
    }
    return 0;
}

s32 NuSpecialGetVisibility(struct nuhspecial_s* special)
{
    if (special->scene != NULL) {
        if (special->special != NULL) {
            return special->special->instance->visible;
        }
        if (special->display != NULL) {
            return special->display->flags & NUDISPLAYSPECIAL_VISIBLE;
        }
    }
    return 0;
}

void NuSpecialSetVisibility(struct nuhspecial_s* special, s32 visible)
{
    if (special->scene == NULL) {
        return;
    }
    if (special->special != NULL) {
        struct nuinstance_s* inst = special->special->instance;
        if (inst != NULL) {
            inst->visible = visible;
        }
    } else if (special->display != NULL) {
        if (visible != 0) {
            special->display->flags |= NUDISPLAYSPECIAL_VISIBLE;
        } else {
            special->display->flags &= ~NUDISPLAYSPECIAL_VISIBLE;
        }
    }
}

void fn_80013268(struct nuhspecial_s* special, s32 enable)
{
    if (special->scene == NULL) {
        return;
    }
    if (special->special != NULL) {
        special->special->instance->noVisiTest = enable;
    } else if (special->display != NULL) {
        if (enable != 0) {
            special->display->flags |= NUDISPLAYSPECIAL_NOVISITEST;
        } else {
            special->display->flags &= ~NUDISPLAYSPECIAL_NOVISITEST;
        }
    }
}

s32 fn_800132C8(struct nuhspecial_s* special)
{
    if (special->scene != NULL) {
        if (special->special != NULL) {
            return special->special->instance->noVisiTest;
        }
        if (special->display != NULL) {
            return special->display->flags & NUDISPLAYSPECIAL_NOVISITEST;
        }
    }
    return 0;
}

s32 fn_80013310(struct nuhspecial_s* special)
{
    if (special->scene != NULL) {
        if (special->special != NULL) {
            return special->special->instance->onScreen;
        }
        if (special->display != NULL) {
            return 1;
        }
    }
    return 1;
}

struct nuvec_s* fn_80013350(struct nuhspecial_s* special)
{
    if (special->display != NULL) {
        return (struct nuvec_s*)&special->display->mtx._30;
    }
    if (special->special != NULL) {
        return (struct nuvec_s*)&special->special->mtx._30;
    }
    return NULL;
}

struct nuvec_s* NuSpecialGetDrawPos(struct nuhspecial_s* special)
{
    if (special->display != NULL) {
        struct numtx_s* m = special->display->animMtx;
        if (m != (struct numtx_s*)-1 && m != NULL) {
            return (struct nuvec_s*)&m->_30;
        }
        return (struct nuvec_s*)&special->display->mtx._30;
    }
    if (special->special != NULL) {
        struct nuinstance_s* inst = special->special->instance;
        if (inst->animMtx != NULL) {
            return (struct nuvec_s*)&inst->animMtx->_30;
        }
        return (struct nuvec_s*)&inst->mtx._30;
    }
    return NULL;
}

struct numtx_s* fn_800133E4(struct nuhspecial_s* special)
{
    if (special->display != NULL) {
        return &special->display->mtx;
    }
    return &special->special->mtx;
}

struct numtx_s* NuSpecialGetDrawMtx(struct nuhspecial_s* special)
{
    if (special->special != NULL) {
        struct nuinstance_s* inst = special->special->instance;
        if (inst->animMtx != NULL) {
            return inst->animMtx;
        }
        return &inst->mtx;
    }
    if (special->display != NULL) {
        struct numtx_s* m = special->display->animMtx;
        if (m != (struct numtx_s*)-1 && m != NULL) {
            return m;
        }
        return &special->display->drawMtx;
    }
    return NULL;
}

void fn_80013454(struct nuhspecial_s* special, struct numtx_s* mtx)
{
    if (special == NULL || special->scene == NULL) {
        return;
    }
    if (special->special != NULL) {
        special->special->instance->mtx = *mtx;
    } else {
        special->display->drawMtx = *mtx;
    }
}

struct numtx_s* fn_80013550(struct nuhspecial_s* special)
{
    if (special->special != NULL) {
        return &special->special->instance->mtx;
    }
    if (special->display != NULL) {
        return &special->display->drawMtx;
    }
    return NULL;
}

char* NuSpecialGetName(struct nuhspecial_s* special)
{
    if (special->display != NULL) {
        return special->display->name;
    }
    if (special->special != NULL) {
        return special->special->name;
    }
    return NULL;
}

s32 NuSpecialGetInstanceix(struct nuhspecial_s* special)
{
    struct nuspecial_s* sp = special->special;

    if (sp != NULL) {
        struct nugscn_s* scene = special->scene;
        s32 i;
        for (i = 0; i < scene->numInstance; i++) {
            if (&scene->instances[i] == sp->instance) {
                return i;
            }
        }
    } else if (special->display != NULL) {
        return special->display->instanceIx;
    }
    return -1;
}

void NuSpecialGetBounds(struct nuhspecial_s* special, struct nuvec_s* min, struct nuvec_s* max)
{
    if (special->special != NULL) {
        struct nugobj_s* gobj = special->scene->gobjs[special->special->instance->objid];
        while (gobj->nextGobj != NULL) {
            gobj = gobj->nextGobj;
        }
        *min = gobj->boundingBoxMin;
        *max = gobj->boundingBoxMax;
    } else if (special->display != NULL) {
        *min = special->display->boundsMin;
        *max = special->display->boundsMax;
    }
}

void NuSpecialGetRadius(struct nuhspecial_s* special, struct nuvec_s* pos, f32* radius)
{
    if (special->special != NULL) {
        *radius = special->scene->gobjs[special->special->instance->objid]->boundingRadiusFromCenter;
        *pos = special->scene->gobjs[special->special->instance->objid]->boundingBoxCenter;
    } else {
        *pos = special->display->center;
        *radius = special->display->radius;
    }
}

f32 NuSpecialGetOriginRadius(struct nuhspecial_s* special)
{
    f32 r;

    if (special->special != NULL) {
        r = special->scene->gobjs[special->special->instance->objid]->boundingRadiusFromOrigin;
    } else {
        r = fn_8000CB50(&special->display->center) + special->display->radius;
    }
    return r;
}

s32 NuSpecialClipTestExtents(struct nuhspecial_s* special, struct numtx_s* mtx)
{
    if (special->special != NULL) {
        struct nugobj_s* gobj = special->scene->gobjs[special->special->instance->objid];
        return fn_80023628(&gobj->boundingBoxMin, &gobj->boundingBoxMax, mtx, lbl_8018F9EC[0], 0);
    }
    return fn_80023628(&special->display->boundsMin, &special->display->boundsMax, mtx, lbl_8018F9EC[0], 0);
}

s32 NuSpecialDrawAt(struct nuhspecial_s* special, struct numtx_s* mtx)
{
    if (special == NULL || special->scene == NULL) {
        return 0;
    }
    if (special->special != NULL) {
        return fn_80027688(special->scene->gobjs[special->special->instance->objid], mtx);
    }
    if (special->display != NULL) {
        return fn_800119C8(special, mtx, 0, 0, 0);
    }
    return 0;
}

s32 fn_80013124(struct nuhspecial_s* special, s32 a, struct numtx_s* mtx, s32 b)
{
    if (special->scene == NULL) {
        return 0;
    }
    if (special->display == NULL) {
        return 0;
    }
    return fn_800119C8(special, mtx, 2, a, b);
}

void fn_80013184(s32 enable, f32 alpha)
{
    if (enable != 0) {
        lbl_80407BAC = enable;
        lbl_80407BB0 = alpha;
        lbl_80407BB8 |= 1;
    } else {
        lbl_80407BAC = enable;
        lbl_80407BB8 &= ~1;
    }
}
