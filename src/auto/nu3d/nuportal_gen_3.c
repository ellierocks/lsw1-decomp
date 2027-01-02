#include "types.h"
#include "numath/VuMath.h"
#include "numath/numath.h"

/* Retail pools -1.0f and 1.0f ahead of the camera-setup pool (0.0f, 0.5f, ...); as
 * literals GCC would emit 1.0f after 0.5f, so the inlines name the retail words. */
extern const f32 lbl_801907D4[], lbl_801907D8[];

typedef union {
    void* ptr;
    u32 addr;
} NuPortalVariptr;

extern void* lbl_80407C38;
extern f32 lbl_801905E8[];
extern void NuAnimData2Clone(void*, void*, void*, f32);
extern f32* NuCameraGetProjectionMtx(void);
typedef struct { f32 x, y, z, w; } NuPortalVec4;
typedef struct { f32 x, y, z; } NuPortalVec3;
typedef struct { f32 x, y, z, d; } NuPortalPlane;
typedef struct {
    f32 transposed[32];
    NuPortalPlane* planes;
    NuPortalVec3 minimum;
    NuPortalVec3 maximum;
    s16 plane_count;
    s16 room_id;
} NuPortalFrustum;
extern NuPortalPlane lbl_803145D0;
extern NuPortalVariptr lbl_8040A328;
extern NuPortalVariptr lbl_8040A32C;
extern s32* lbl_8040A330;
extern void** lbl_8040A334;
extern char lbl_80190974[];
extern char lbl_801909A4[];
extern char lbl_801909C4[];
extern f32 lbl_80190A28[];
extern void (*NuErrorProlog(char*, s32))(char*, ...);
typedef struct {
    s32 count;
    s32 max_joints;
    f32* data;
} NuPortalAnimBuff;
typedef struct {
    u8 pad0[0x50];
    u8 parent_ix;
    u8 pad51[0xf];
} NuPortalJoint;
typedef struct {
    u8 pad0[0x14];
    NuPortalJoint* joints;
    u8 pad18[0x64];
    u8 num_joints;
} NuPortalHGobj;
void NuAnimData2Apply(void* anim, NuPortalAnimBuff* buffer, s32 count, s32 first, f32 time);
void NuAnimData2CalcMatrix(void* anim, NuPortalAnimBuff* buffer, s32 count, s32 first, NuPortalVec3* root, f32 time);
static inline s32 portal_last_joint(NuPortalHGobj* hgobj, s32 start)
{
    u8 parent = hgobj->joints[start].parent_ix;
    s32 end = start + 1;
    for (; end < hgobj->num_joints; end++) {
        if (hgobj->joints[end].parent_ix == parent)
            return end - 1;
    }
    return end - 1;
}
static inline NuPortalAnimBuff* portal_buffer(NuPortalAnimBuff* buffer)
{
    if (!buffer)
        return lbl_80407C38;
    return buffer;
}
typedef struct {
    struct nuvec_s t;
    struct nuvec_s r;
    struct nuvec_s s;
} NuPortalJointKey;
typedef struct {
    u8 pad0[0x34];
    u8* flags;
} NuPortalAnimData;
void fn_8000EB24(struct numtx_s* m, struct nuangvec_s* ang);
void fn_8000EA94(struct numtx_s* m, struct nuvec_s* scale);
void NuMtxTranslate(struct numtx_s* m, struct nuvec_s* t);
#define _STDARG_H
#include "sn/include/va-ppc.h"
typedef __gnuc_va_list va_list;
extern char lbl_80407C40[8];
extern char* lbl_8040AD34;
extern char* lbl_8040AD38;
extern char lbl_803132D0[];
extern s32 lbl_80407C48;
extern char lbl_8019063C[];
extern char lbl_80190684[];
s32 vsprintf(char*, char*, va_list);
s32 NuStrLen(char*);
void NuFileWriteString(s32, char*);
extern f32 lbl_803132B0[];
extern f32 lbl_8040AD3C;
extern f32 lbl_8040AD40;
extern f32 lbl_8040AD44;
extern f32 lbl_8040AD48;
extern struct numtx_s lbl_80314430;
extern struct numtx_s lbl_80314470;
extern s32 lbl_80407C88;
void fn_8000DBA0(struct numtx_s* m);
static inline f32 portal_mul(f32 arg0, f32 arg1)
{
    return arg0 * arg1;
}
typedef struct { NuPortalVec4 rows[4]; } NuPortalMtx;
typedef struct { struct nuvec_s normal; f32 pad0c; struct nuvec_s point; } NuPortalCamPlane;
f32 fn_8000ED40(f32 value);
extern struct numtx_s lbl_801B1638;
extern NuPortalCamPlane lbl_80313288;
extern NuPortalMtx lbl_803144B0;
extern NuPortalMtx lbl_803144F0;
extern NuPortalVec4 lbl_80314530;
extern NuPortalVec4 lbl_80314540;
extern NuPortalMtx lbl_80314550;
extern NuPortalMtx lbl_80314590;
static inline void portal_abs_row(NuPortalVec4* out, NuPortalVec4* in)
{
    out->x = fn_8000ED40(in->x);
    out->y = fn_8000ED40(in->y);
    out->z = fn_8000ED40(in->z);
    out->w = fn_8000ED40(in->w);
}
static inline void portal_set_row(NuPortalVec4* row, f32 x, f32 y, f32 z, f32 w)
{
    row->x = x;
    row->y = y;
    row->z = z;
    row->w = w;
}
static inline void portal_abs_mtx(NuPortalMtx* out, NuPortalMtx* in)
{
    portal_abs_row(&out->rows[0], &in->rows[0]);
    portal_abs_row(&out->rows[1], &in->rows[1]);
    portal_abs_row(&out->rows[2], &in->rows[2]);
    portal_set_row(&out->rows[3], 0.0f, 0.0f, 0.0f, 0.0f);
}
static inline void portal_transform_point(NuPortalVec4* out, struct nuvec_s* v, NuPortalMtx* m)
{
    out->x = v->x * m->rows[0].x + v->y * m->rows[1].x + v->z * m->rows[2].x + m->rows[3].x;
    out->y = v->x * m->rows[0].y + v->y * m->rows[1].y + v->z * m->rows[2].y + m->rows[3].y;
    out->z = v->x * m->rows[0].z + v->y * m->rows[1].z + v->z * m->rows[2].z + m->rows[3].z;
    out->w = v->x * m->rows[0].w + v->y * m->rows[1].w + v->z * m->rows[2].w + m->rows[3].w;
}
static inline void portal_project_box(NuPortalVec4* clip_center, NuPortalVec4* clip_extent, struct nuvec_s* center,
                                      struct nuvec_s* extent, NuPortalMtx* mtx, NuPortalMtx* abs_mtx)
{
    portal_transform_point(clip_center, center, mtx);
    NuVecMtxTransform((struct nuvec_s*)clip_extent, extent, (struct numtx_s*)abs_mtx);
}
typedef struct {
    struct nuvec_s minimum;
    f32 pad0c;
    struct nuvec_s maximum;
    f32 pad1c;
} NuPortalBox;
typedef struct {
    u16 box;
    u16 total_leaves;
    u16 child_count;
    u16 first_child;
    u16 leaf_count;
    u16 first_leaf;
} NuPortalNode;
typedef struct {
    u8 pad0[8];
    u16* leaves;
    NuPortalBox* leaf_boxes;
    u8 pad10[4];
    NuPortalNode* nodes;
    NuPortalBox* node_boxes;
    u16 count;
    u8 pad1e[2];
    u16* roots;
    f32* distances;
    u8 pad28[4];
    u16* leaf_lods;
} NuPortalSet;
typedef struct {
    s32 count;
    u32* items;
    u8 pad8[4];
} NuPortalLodItems;
typedef struct {
    u8 pad0[0x14];
    NuPortalLodItems* lods;
    u8 pad18[0x10];
    f32* lod_distances;
    u8 pad2c[4];
    u8* lod_bits[10];
    u8* item_bits[4];
    s32 buffer;
} NuPortalLodObj;
typedef struct {
    u8 pad0[0x14];
    NuPortalSet* set;
    u8 pad18[0xc];
    s32 unk24;
    u32 flags0 : 4;
    u32 enabled : 1;
    u32 flags5 : 27;
} NuPortalOwner;
extern s32 lbl_80407C80;
void fn_8001D0D8(void);
void fn_8001D25C(void);
s32 fn_8001D4B8(struct nuvec_s* minimum, struct nuvec_s* maximum, f32 distance, s32 leaf);
void fn_8002C24C(NuPortalLodObj* obj, s32 leaf, u32 lod, s32 visibility, ...);
extern f32 lbl_803132B4[];
extern struct nuvec_s lbl_80313298;
static inline void portal_select_lod(u32* lod, f32* distances, struct nuvec_s* position)
{
    struct nuvec_s delta;
    f32 distance;
    if (distances[*lod] != 0.0f) {
        NuVecSub(&delta, position, &lbl_80313298);
        distance = NuVecMagSqr(&delta);
        while (distance < distances[*lod])
            (*lod)++;
    }
}
static inline void portal_add_leaf(NuPortalSet* set, NuPortalLodObj* obj, u32 leaf, NuPortalBox* box, s32 visibility)
{
    u32 lod = set->leaf_lods[leaf];
    NuPortalLodItems* items;
    u32* item;
    u32* end;
    u8* bits;
    u8* lod_bits;
    portal_select_lod(&lod, obj->lod_distances, &box->minimum);
    fn_8002C24C(obj, leaf, lod, visibility);
    bits = obj->item_bits[obj->buffer];
    items = &obj->lods[lod];
    item = items->items;
    end = item + items->count;
    for (; item != end; item++)
        bits[*item >> 3] |= 1 << (*item & 7);
    lod_bits = obj->lod_bits[obj->buffer];
    lod_bits[lod >> 2] |= visibility << ((lod & 3) * 2);
}
static inline void portal_add_all(NuPortalSet* set, NuPortalLodObj* obj, NuPortalNode* node, u8* mask)
{
    u16* leaf = &set->leaves[node->first_leaf];
    u16* end = leaf + node->total_leaves;
    NuPortalBox* box = &set->leaf_boxes[node->first_leaf];
    for (; leaf != end; box++) {
        u16 id = *leaf++;
        if (mask != NULL && !((s8)mask[id >> 3] >> (id & 7) & 1))
            continue;
        portal_add_leaf(set, obj, id, box, 1);
    }
}
typedef struct {
    u8 pad0[4];
    NuPortalPlane* planes;
    s16* portal_indices;
    u8 pad0c[2];
    u8 plane_count;
    u8 portal_count;
    s32 flags;
    u8 priority;
    u8 pad15[3];
} NuPortalRoom;
f32 NuPlnLine3(void* plane, struct nuvec_s* origin, struct nuvec_s* dir, struct nuvec_s* out);
typedef struct {
    NuPortalPlane plane;
    struct nuvec_s* vertices;
    s16 vertex_count;
    s16 front_room;
    s16 back_room;
    u8 pad1a[6];
} NuPortalPortal;
extern s32 lbl_80407C90;
extern struct nuvec_s lbl_8020D8E8;
void NuCameraTransformScreenClip(void);
void NuPs2CreateSkin(void);
void fn_8002782C(u32 colour, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1);
typedef struct {
    f32 x, y, z, w;
    u32 colour;
    f32 u, v;
} NuPortalLineVertex2D;
void fn_80027824(NuPortalLineVertex2D* lines, void* unused, s32 count);
extern s32 lbl_80407C90;
extern struct nuvec_s lbl_8020D8E8;
void NuCameraEnableClipping(struct nuvec_s* out, f32 x, f32 y);
void NuCameraTransformScreenClip(void);
void NuPs2CreateSkin(void);
void fn_8002782C(u32 colour, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1);
typedef struct {
    u8 pad0[4];
    NuPortalPortal* portals;
    s32 num_rooms;
    NuPortalRoom* rooms;
} NuPortalRoomSet;
extern char lbl_80190A08[];
typedef struct {
    u8 pad0[0x40];
    f32 fov;
    f32 aspect;
} NuPortalCamera;
extern NuPortalCamera* lbl_8040A320;
extern struct numtx_s lbl_8020D898;
f32 NuSinApprox(s32 angle);
f32 NuCosApprox(s32 angle);
void NuTexLoadTextureFromDDSFile(NuPortalPlane* out, NuPortalPlane* in, struct numtx_s* m);
static inline f32 portal_tan(f32 x)
{
    s32 angle = (s32)x;
    return NuSinApprox(angle) / NuCosApprox(angle);
}
static inline void portal_clear_codes(void* p)
{
    ((u32*)p)[0] = 0;
    ((u32*)p)[1] = 0;
}
extern struct numtx_s lbl_801B0F08;
struct nucam_s {
    struct numtx_s mtx;
    f32 fov, aspect, nearclip, farclip, nearclip_alt, farclip_alt, unk58;
    struct nuvec_s scale;
};
extern struct nucam_s lbl_80313268;
void fn_8000D134(struct numtx_s*, struct numtx_s*, struct numtx_s*);
void* memset(void*, int, unsigned int);
struct nuportal_viewport_s {
    u8 pad0[0x30];
    f32 clip_w, clip_h, scis_w, scis_h;
};
extern struct numtx_s lbl_803142D4;
extern struct numtx_s lbl_801B1678, lbl_801B16B8, lbl_801B16F8;
extern struct numtx_s lbl_801B1738, lbl_801B1778, lbl_801B17B8;
extern struct numtx_s lbl_801B17F8, lbl_801B1838, lbl_801B1878;
/* .bss: retail range, address order (tools/bss_promote.py) */
struct numtx_s lbl_8020D7D8 __attribute__((section(".bss")));
extern s32 lbl_80407C50, lbl_80407C60, lbl_80407C64;
extern f32 lbl_80407C5C, lbl_80408118, lbl_8040811C;
extern s32 lbl_8040AD4C, lbl_8040AD50;
s32 fn_8000ABDC(f32, f32);
void fn_80039BE0(void);
void NuVpUpdate(void);
void fn_8000EBE8(struct numtx_s*, struct numtx_s*);
void NuVec4MtxTransformVU0x4(struct numtx_s*, struct nuvec_s*);
void fn_8000E6B0(struct numtx_s*, struct numtx_s*);
void fn_800234A8(struct numtx_s*, f32, f32, f32, f32);
struct nuportal_viewport_s* NuGlassRenderStatic(void);
void fn_8000EB44(struct numtx_s*, struct numtx_s*, struct numtx_s*);
void NuGlassClose(struct numtx_s*);
s32 fn_80027BE4(struct numtx_s*, struct numtx_s*, struct numtx_s*);
s32 NuTexReadBitmapMM(struct nuvec_s*, struct nuvec_s*);
void fn_8002D0FC(void);
static inline f32 portal_cotan(f32 angle)
{
    s32 a = angle * 0.5f * 10430.378f;
    return NuCosApprox(a) / NuSinApprox(a);
}
static inline void portal_projection_clip(struct nucam_s* cam)
{
    struct nuportal_viewport_s* vp = NuGlassRenderStatic();
    f32 farclip;
    f32 nearclip;
    f32 aspect;
    f32 cot;
    f32 x;
    f32 y;
    f32 depth;
    if (cam->farclip_alt == 0.0f)
        farclip = cam->farclip - lbl_80407C5C;
    else
        farclip = cam->farclip_alt - lbl_80407C5C;
    nearclip = cam->nearclip_alt != 0.0f ? cam->nearclip_alt : cam->nearclip;
    aspect = cam->aspect;
    cot = portal_cotan(cam->fov);
    x = vp->clip_w * (aspect * cot);
    y = vp->clip_h * cot;
    memset(&lbl_801B17B8, 0, 0x40);
    depth = farclip - nearclip;
    lbl_801B17B8._00 = x;
    lbl_801B17B8._11 = y;
    lbl_801B17B8._23 = lbl_801907D8[0];
    lbl_801B17B8._22 = (farclip + nearclip) / depth;
    lbl_801B17B8._32 = (farclip * -2.0f * nearclip) / depth;
}
static inline void portal_projection_scissor(struct nucam_s* cam)
{
    struct nuportal_viewport_s* vp = NuGlassRenderStatic();
    f32 farclip;
    f32 nearclip;
    f32 aspect;
    f32 cot;
    f32 x;
    f32 y;
    f32 depth;
    if (cam->farclip_alt == 0.0f)
        farclip = cam->farclip - lbl_80407C5C;
    else
        farclip = cam->farclip_alt - lbl_80407C5C;
    nearclip = cam->nearclip_alt != 0.0f ? cam->nearclip_alt : cam->nearclip;
    aspect = cam->aspect;
    cot = portal_cotan(cam->fov);
    x = vp->scis_w * aspect * cot;
    y = vp->scis_h * cot;
    memset(&lbl_8020D7D8, 0, 0x40);
    depth = farclip - nearclip;
    lbl_8020D7D8._00 = x;
    lbl_8020D7D8._11 = y;
    lbl_8020D7D8._23 = lbl_801907D8[0];
    lbl_8020D7D8._22 = (farclip + nearclip) / depth;
    lbl_8020D7D8._32 = (farclip * -2.0f * nearclip) / depth;
}
static inline void portal_view_projection(struct numtx_s* out, struct numtx_s* view,
    struct nucam_s* cam, s32 fast, s32 scissor)
{
    if (!fast) {
        if (scissor)
            portal_projection_scissor(cam);
        else
            portal_projection_clip(cam);
    }
    if (scissor)
        fn_8000EB44(out, view, &lbl_8020D7D8);
    else
        fn_8000EB44(out, view, &lbl_801B17B8);
}
static inline f32 portal_plane_x(struct nucam_s* cam)
{
    f32 x = lbl_801B1878._22 / lbl_801B1878._12;
    return x / cam->aspect;
}
static inline void portal_fix_axes(struct numtx_s* m)
{
    fn_8000ABDC(-m->_20, -m->_22);
}








/* Retail .rodata 0x801907D4..0x801907DC: -1.0f, 1.0f (see lbl_801907D4 above). */
static const u32 __attribute__((section(".rodata"))) unk_801907D4[2] = { 0xBF800000, 0x3F800000 };
/* Historical symbol: camera setup (LightGameObject in the donors). */
void NuAnimCurveSetApplyBlendToJoint2(struct nucam_s* cam, s32 fast)
{
    struct numtx_s inverse;
    struct numtx_s reflect_inverse;
    struct numtx_s reflect;
    lbl_80313268 = *cam;
    portal_fix_axes(&lbl_80313268.mtx);
    fn_80039BE0();
    if (!fast)
        NuVpUpdate();
    if (!lbl_80407C50) {
        fn_8000EBE8(&lbl_801B1638, &lbl_80313268.mtx);
        NuVec4MtxTransformVU0x4(&lbl_801B1638, &lbl_80313268.scale);
    } else {
        reflect = lbl_801B0F08;
        reflect._11 = lbl_801907D4[0];
        fn_8000E6B0(&inverse, &lbl_80313268.mtx);
        fn_8000E6B0(&reflect_inverse, &lbl_803142D4);
        lbl_801B1638 = reflect_inverse;
        if (lbl_80407C50 == 1)
            fn_8000D134(&lbl_801B1638, &lbl_801B1638, &reflect);
        fn_8000D134(&lbl_801B1638, &lbl_801B1638, &lbl_803142D4);
        fn_8000D134(&lbl_801B1638, &lbl_801B1638, &inverse);
    }
    if (!fast)
        fn_800234A8(&lbl_801B1678, lbl_80313268.fov, lbl_80313268.aspect, lbl_80313268.nearclip, lbl_80313268.farclip);
    portal_view_projection(&lbl_801B1778, &lbl_801B1638, &lbl_80313268, fast, 0);
    if (lbl_80407C60 != lbl_80407C64) {
        lbl_80407C64 = lbl_80407C60;
        fast = 0;
    }
    if (lbl_80407C60) {
        portal_view_projection(&lbl_801B1738, &lbl_801B1638, &lbl_80313268, fast, 0);
    } else {
        portal_view_projection(&lbl_801B1738, &lbl_801B1638, &lbl_80313268, fast, 1);
    }
    NuGlassClose(&lbl_801B16B8);
    NuMtxMul(&lbl_801B16F8, &lbl_801B1638, &lbl_801B1678);
    NuMtxMul(&lbl_801B17F8, &lbl_801B16F8, &lbl_801B16B8);
    NuMtxMul(&lbl_801B1838, &lbl_801B1678, &lbl_801B16B8);
    if (!fast) {
        s32 a = lbl_80313268.fov * 0.5f * 10430.378f;
        f32 tangent = NuSinApprox(a) / NuCosApprox(a);
        f32 zero = 0.0f;
        f32 one;
        f32 x;
        f32 inv;
        lbl_801B1878._02 = zero;
        lbl_8040AD3C = tangent;
        lbl_8040AD40 = tangent / lbl_80313268.aspect;
        lbl_801B1878._12 = NuCosApprox(a);
        lbl_801B1878._22 = NuSinApprox(a);
        lbl_801B1878._23 = lbl_801B1878._22;
        lbl_801B1878._32 = zero;
        lbl_801B1878._03 = zero;
        lbl_801B1878._33 = zero;
        lbl_801B1878._13 = -lbl_801B1878._12;
        x = portal_plane_x(cam);
        one = lbl_801907D8[0];
        inv = one / NuFsqrt(x * x + one);
        lbl_801B1878._10 = zero;
        lbl_801B1878._30 = zero;
        lbl_801B1878._11 = zero;
        lbl_801B1878._31 = zero;
        lbl_801B1878._01 = inv;
        lbl_8040AD44 = (lbl_8040AD40 * lbl_80408118) / (f32)lbl_8040AD4C;
        x = x * inv;
        lbl_8040AD48 = (lbl_8040AD3C * lbl_8040811C) / (f32)lbl_8040AD50;
        lbl_801B1878._00 = -inv;
        lbl_801B1878._20 = x;
        lbl_801B1878._21 = x;
    }
    fn_80027BE4(&lbl_801B17F8, &lbl_801B1778, &lbl_801B1738);
    NuTexReadBitmapMM(0, 0);
    fn_8002D0FC();
}




















/* Historical symbol: this body is the generic camera extents clip test. */
s32 NuAnimCurveSetApplyToJoint2(struct nuvec_s* minimum, struct nuvec_s* maximum, struct numtx_s* world, s32 flags, f32* minimum_depth, f32 far_clip)
{
    struct nuvec_s corners[8];
    struct nuvec_s view[8];
    struct numtx_s transform;
    u8 outcode[8];
    u8* codes = outcode;
    s32 i;
    if (far_clip == 0.0f)
        far_clip = lbl_803132B4[0];
    if (world == NULL || world == &lbl_801B0F08)
        transform = lbl_801B1638;
    else
        fn_8000D134(&transform, world, &lbl_801B1638);
    corners[0].x = minimum->x;
    corners[0].y = minimum->y;
    corners[0].z = minimum->z;
    corners[1].x = maximum->x;
    corners[1].y = maximum->y;
    corners[1].z = maximum->z;
    corners[2].x = minimum->x;
    corners[2].y = minimum->y;
    corners[2].z = maximum->z;
    corners[3].x = maximum->x;
    corners[3].y = maximum->y;
    corners[3].z = minimum->z;
    corners[4].x = minimum->x;
    corners[4].y = maximum->y;
    corners[4].z = minimum->z;
    corners[5].x = minimum->x;
    corners[5].y = maximum->y;
    corners[5].z = maximum->z;
    corners[6].x = maximum->x;
    corners[6].y = minimum->y;
    corners[6].z = minimum->z;
    corners[7].x = maximum->x;
    corners[7].y = minimum->y;
    corners[7].z = maximum->z;
    NuVecMtxTransform(&view[0], &corners[0], &transform);
    NuVecMtxTransform(&view[1], &corners[1], &transform);
    NuVecMtxTransform(&view[2], &corners[2], &transform);
    NuVecMtxTransform(&view[3], &corners[3], &transform);
    NuVecMtxTransform(&view[4], &corners[4], &transform);
    NuVecMtxTransform(&view[5], &corners[5], &transform);
    NuVecMtxTransform(&view[6], &corners[6], &transform);
    NuVecMtxTransform(&view[7], &corners[7], &transform);
    portal_clear_codes(codes);
    *minimum_depth = 3.4028234e+38f;
    for (i = 0; i < 8; i++) {
        if (view[i].z < *minimum_depth)
            *minimum_depth = view[i].z;
        if (view[i].z < lbl_80313268.nearclip && !(flags & 2))
            outcode[i] |= 0x20;
        if (view[i].z > far_clip)
            outcode[i] |= 0x10;
        if (view[i].x < -view[i].z * lbl_8040AD40)
            outcode[i] |= 1;
        if (view[i].x > view[i].z * lbl_8040AD40)
            outcode[i] |= 2;
        if (view[i].y < -view[i].z * lbl_8040AD3C)
            outcode[i] |= 8;
        if (view[i].y > view[i].z * lbl_8040AD3C)
            outcode[i] |= 4;
    }
    if (outcode[0] & outcode[1] & outcode[2] & outcode[3] & outcode[4] & outcode[5] & outcode[6] & outcode[7])
        return 0;
    if ((outcode[0] | outcode[1] | outcode[2] | outcode[3] | outcode[4] | outcode[5] | outcode[6] | outcode[7]) == 0)
        return 1;
    if (flags & 1)
        return 2;
    portal_clear_codes(codes);
    for (i = 0; i < 8; i++) {
        if (view[i].z < lbl_803132B0[0] && !(flags & 2))
            outcode[i] |= 0x20;
        if (view[i].z > far_clip)
            outcode[i] |= 0x10;
        if (view[i].x < -view[i].z * lbl_8040AD44)
            outcode[i] |= 1;
        if (view[i].x > view[i].z * lbl_8040AD44)
            outcode[i] |= 2;
        if (view[i].y < -view[i].z * lbl_8040AD48)
            outcode[i] |= 8;
        if (view[i].y > view[i].z * lbl_8040AD48)
            outcode[i] |= 4;
    }
    if (!(outcode[0] & outcode[1] & outcode[2] & outcode[3] & outcode[4] & outcode[5] & outcode[6] & outcode[7])) {
        if (outcode[0] | outcode[1] | outcode[2] | outcode[3] | outcode[4] | outcode[5] | outcode[6] | outcode[7])
            return 2;
    }
    return 1;
}






static const u32 unk_80190800[9] = { 0, 0x3F800000, 0, 0, 0x3F800000, 0, 0x3F800000, 0, 0x3F800000 };

void NuAnimCurveEval(f32* out)
{
    f32* projection = NuCameraGetProjectionMtx();
    out[0] = -projection[0];
    out[4] = projection[1];
    out[8] = -projection[2];
    out[1] = -projection[4];
    out[5] = projection[5];
    out[9] = -projection[6];
    out[2] = -projection[8];
    out[6] = projection[9];
    out[10] = -projection[10];
    out[11] = 0.0f;
    out[7] = 0.0f;
    out[3] = 0.0f;
    out[15] = 1.0f;
}

static const u32 unk_8019082C[11] = { 0, 0x3F000000, 0x4622F983, 0x3F800000, 0xC0000000, 0, 0x3F000000, 0x4622F983, 0x3F800000, 0xC0000000, 0 };
static const char unk_80190858[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_80190880[] = "VuMtxInitRot NOT fully implemented!";
static const u32 unk_801908A4[10] = { 0, 0xFF7FFFFF, 0x42480000, 0, 0x3F800000, 0x3F000000, 0, 0x3F800000, 0x3F000000, 0x40000000 };
