#include "numath/numath.h"
#include "nu3dx/nu3dx.h"

struct nudlist_poi_s {
    struct numtx_s matrix;
    u8 pad40[4];
    u8 joint;
    u8 pad45[0xb];
};

struct nudlist_hgobj_s {
    u8 pad0[0x28];
    struct nudlist_poi_s* pois;
    u8* poiLookup;
};

void fn_8000EB44(struct numtx_s*, struct numtx_s*, struct numtx_s*);

struct nudlist_scene_s {
    s16* textures;
    s32 textureCount;
    struct numtl_s** materials;
    s32 materialCount;
    u32 flags;
    u8 pad14[0x60];
    void* allocations;
    u8 pad78[0xc];
    void* displayScene;
};
void fn_8002A5DC(struct nudlist_scene_s*);
void NuTexAnimRemoveList(void*);
void fn_80024D44(struct numtl_s*);
void fn_80024C64(struct numtl_s*);
void NuFileWrite(s16);
void fn_80011070(void*);

void fn_8002B3A0(struct nudlist_scene_s* scene)
{
    s32 i;
    if (scene != 0) {
        switch (scene->flags & 3) {
        default:
        case 0:
            fn_8002A5DC(scene);
            break;
        case 1:
            if (scene->allocations != 0) {
                NuTexAnimRemoveList(scene->allocations);
            }
            for (i = 0; i < scene->materialCount; i++) {
                while (scene->materials[i]->next != 0) {
                    fn_80024D44(scene->materials[i]);
                }
                fn_80024C64(scene->materials[i]);
            }
            for (i = 0; i < scene->textureCount; i++) {
                NuFileWrite(scene->textures[i]);
            }
        }
    }
    fn_80011070(scene->displayScene);
}

u8* NuHGobjGetPOI(u8* p, u32 i)
{
    u8 j;
    if (i < p[0x80]) {
        j = (*(u8**)(p + 0x2c))[i];
        if (j != 0xff) {
            return *(u8**)(p + 0x28) + j * 0x50;
        }
    }
    return 0;
}

void fn_8002B49C(struct nudlist_hgobj_s* obj, s32 index, struct numtx_s* basis,
                 struct numtx_s* joints, struct numtx_s* dst)
{
    struct nudlist_poi_s* poi = &obj->pois[obj->poiLookup[index]];
    u8 joint = poi->joint;
    if (joint == 0xff) {
        fn_8000EB44(dst, &poi->matrix, basis);
    } else {
        fn_8000EB44(dst, &poi->matrix, &joints[joint]);
        fn_8000EB44(dst, dst, basis);
    }
}

typedef struct {
    f32 m[4][4];
} NgcMtx;

typedef struct {
    struct nuvec_s pos;
    f32 w;
    f32 h;
    u32 col;
} NgcFaceonPt;

typedef struct {
    s32 unk0;
    s32 type;
    u32 count;
    NgcFaceonPt *pts;
} NgcFaceon;

typedef struct {
    f32 x, y, z;
    u32 col;
    s16 u, v;
} NgcQuadVtx;

typedef struct {
    u8 unk00;
    u8 pad01[3];
    u32 unk04;
    u16 unk08;
    u8 pad0A[2];
    u32 unk0C;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 dl;
    u32 dlSize;
    u16 unk2C;
    u8 pad2E[2];
    u32 unk30;
    u8 pad34[0x1C];
} NgcFaceonGeom;

typedef union {
    u32 addr;
    u8 *u8ptr;
    NgcQuadVtx *vtx;
    NgcFaceonGeom *geom;
} NgcVp;

extern NgcMtx *NuCameraGetProjectionMtx(void);
extern void DCFlushRange(void *, u32);

NgcFaceonGeom *fn_8002B54C(NgcVp *vp, NgcFaceon *faceon, NgcMtx *mtx) {
    f32 right[4];
    f32 up[4];
    u8 col[4];
    u8 *dlStart;
    NgcMtx *proj;
    f32 scale;
    u32 i;
    u32 pad;
    u32 dlSize;
    NgcFaceonGeom *geom;

    dlStart = (u8 *)((vp->addr + 0x1F) & ~0x1F);
    vp->addr = (u32)(dlStart + 4);
    proj = NuCameraGetProjectionMtx();
    scale = NuFsqrt((NuVecMagSqr((struct nuvec_s *)&mtx->m[0][0]) + NuVecMagSqr((struct nuvec_s *)&mtx->m[1][0])) * 0.5f);

    for (i = 0; i < faceon->count; i++) {
        f32 px, py, pz;
        NgcQuadVtx *v;
        u8 *c;

        if (mtx != NULL) {
            f32 x = faceon->pts[i].pos.x;
            f32 y = faceon->pts[i].pos.y;
            f32 z = faceon->pts[i].pos.z;
            px = (x * mtx->m[0][0] + y * mtx->m[1][0] + z * mtx->m[2][0]) + mtx->m[3][0];
            py = (x * mtx->m[0][1] + y * mtx->m[1][1] + z * mtx->m[2][1]) + mtx->m[3][1];
            pz = (x * mtx->m[0][2] + y * mtx->m[1][2] + z * mtx->m[2][2]) + mtx->m[3][2];
        } else {
            px = faceon->pts[i].pos.x;
            py = faceon->pts[i].pos.y;
            pz = faceon->pts[i].pos.z;
        }

        right[0] = scale * faceon->pts[i].w * proj->m[0][0];
        right[1] = scale * faceon->pts[i].w * proj->m[1][0];
        right[2] = scale * faceon->pts[i].w * proj->m[2][0];
        if (faceon->type == 0) {
            up[0] = scale * faceon->pts[i].h * proj->m[0][1];
            up[1] = scale * faceon->pts[i].h * proj->m[1][1];
            up[2] = scale * faceon->pts[i].h * proj->m[2][1];
        } else {
            up[0] = 0.0f;
            up[1] = scale * faceon->pts[i].h;
            up[2] = 0.0f;
        }

        v = vp->vtx;
        c = (u8 *)&faceon->pts[i].col;
        col[0] = c[1];
        col[1] = c[2];
        col[2] = c[3];
        col[3] = ((u8 *)&faceon->pts[i].col)[0] >> 1;

        v[0].u = 0;
        v[0].v = 0;
        v[0].col = *(u32 *)col;
        v[0].x = (px - right[0]) + up[0];
        v[0].y = (py - right[1]) + up[1];
        v[0].z = (pz - right[2]) + up[2];

        v[1].u = 0x3FFF;
        v[1].v = 0;
        v[1].col = *(u32 *)col;
        v[1].x = (px + right[0]) + up[0];
        v[1].y = (py + right[1]) + up[1];
        v[1].z = (pz + right[2]) + up[2];

        v[2].u = 0x3FFF;
        v[2].v = 0x3FFF;
        v[2].col = *(u32 *)col;
        v[2].x = (px + right[0]) - up[0];
        v[2].y = (py + right[1]) - up[1];
        v[2].z = (pz + right[2]) - up[2];

        v[3].u = 0;
        v[3].v = 0x3FFF;
        v[3].col = *(u32 *)col;
        v[3].x = (px - right[0]) - up[0];
        v[3].y = (py - right[1]) - up[1];
        v[3].z = (pz - right[2]) - up[2];

        vp->vtx += 4;
    }

    dlStart[0] = 0;
    dlStart[1] = 0x80;
    *(u16 *)(dlStart + 2) = faceon->count * 4;

    pad = ((vp->addr + 0x1F) & ~0x1F) - vp->addr;
    for (i = 0; i < pad; i++) {
        *vp->u8ptr++ = 0;
    }

    dlSize = vp->addr - (u32)dlStart;
    DCFlushRange(dlStart, dlSize);

    vp->addr = (vp->addr + 3) & ~3;
    geom = vp->geom++;
    geom->unk00 = 1;
    geom->unk04 = 0x10E80;
    geom->unk0C = 0;
    geom->unk10 = 0;
    geom->unk14 = 0;
    geom->unk1C = 0;
    geom->unk18 = 0;
    geom->unk08 = 0;
    geom->unk2C = 0;
    geom->unk30 = 0;
    geom->dl = (u32)dlStart;
    geom->dlSize = dlSize;
    return geom;
}
