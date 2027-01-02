#include "types.h"
#include "numath/VuMath.h"
#include "numath/numath.h"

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
extern struct numtx_s lbl_801B17F8, lbl_801B1838, lbl_801B1878, lbl_8020D7D8;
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
    lbl_801B17B8._23 = 1.0f;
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
    lbl_8020D7D8._23 = 1.0f;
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








void fn_8001D0D8(void)
{
    f32 scale;
    f32 scale_sq;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 inv_a;
    f32 inv_b;
    f32 inv_c;
    f32 inv_d;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    scale = lbl_803132B0[0];
    scale_sq = portal_mul(scale, scale);
    a = portal_mul(scale, lbl_8040AD40);
    b = portal_mul(scale, lbl_8040AD3C);
    lbl_80407C88 = 1;
    inv_a = 1.0f / NuFsqrt(portal_mul(a, a) + scale_sq);
    inv_b = 1.0f / NuFsqrt(portal_mul(b, b) + scale_sq);
    fn_8000DBA0(&lbl_80314430);
    c = portal_mul(scale, lbl_8040AD44);
    d = portal_mul(scale, lbl_8040AD48);
    x = portal_mul(-scale, inv_a);
    y = portal_mul(scale, inv_b);
    z = portal_mul(-a, inv_a);
    w = portal_mul(-b, inv_b);
    lbl_80314430._00 = x;
    lbl_80314430._12 = y;
    lbl_80314430._20 = z;
    lbl_80314430._21 = z;
    lbl_80314430._01 = -x;
    lbl_80314430._13 = -y;
    lbl_80314430._22 = w;
    lbl_80314430._23 = w;
    inv_c = 1.0f / NuFsqrt(portal_mul(c, c) + scale_sq);
    inv_d = 1.0f / NuFsqrt(portal_mul(d, d) + scale_sq);
    fn_8000DBA0(&lbl_80314470);
    x = portal_mul(-scale, inv_c);
    y = portal_mul(scale, inv_d);
    z = portal_mul(-c, inv_c);
    w = portal_mul(-d, inv_d);
    lbl_80314470._00 = x;
    lbl_80314470._12 = y;
    lbl_80314470._01 = -x;
    lbl_80314470._13 = -y;
    lbl_80314470._20 = z;
    lbl_80314470._21 = z;
    lbl_80314470._22 = w;
    lbl_80314470._23 = w;
}





void fn_8001D25C(void)
{
    NuMtxMul((struct numtx_s*)&lbl_803144B0, &lbl_801B1638, &lbl_80314430);
    NuMtxMul((struct numtx_s*)&lbl_803144F0, &lbl_801B1638, &lbl_80314470);
    *(struct nuvec_s*)&lbl_80314530 = lbl_80313288.normal;
    lbl_80314530.w = -NuVecDot(&lbl_80313288.point, &lbl_80313288.normal);
    portal_abs_row(&lbl_80314540, &lbl_80314530);
    lbl_80314540.w = 0.0f;
    portal_abs_mtx(&lbl_80314550, &lbl_803144B0);
    portal_abs_mtx(&lbl_80314590, &lbl_803144F0);
}



s32 fn_8001D4B8(struct nuvec_s* center, struct nuvec_s* extent, f32 distance, s32 leaf)
{
    NuPortalVec4 clip_extent;
    NuPortalVec4 clip_center;
    NuPortalVec4* plane;
    f32 radius;
    f32 plane_distance;
    f32 near_distance;
    f32 far_distance;
    radius = NuVecDot((struct nuvec_s*)&lbl_80314540, extent);
    plane = &lbl_80314530;
    plane_distance = NuVecDot((struct nuvec_s*)plane, center) + plane->w;
    near_distance = plane_distance - distance;
    far_distance = plane_distance - lbl_803132B0[0];
    if (near_distance > radius || far_distance < -radius)
        goto outside;
    portal_project_box(&clip_center, &clip_extent, center, extent, &lbl_803144B0, &lbl_80314550);
    if (clip_center.x > clip_extent.x || clip_center.y > clip_extent.y || clip_center.z > clip_extent.z
        || clip_center.w > clip_extent.w)
        goto outside;
    if (clip_center.x > -clip_extent.x || clip_center.y > -clip_extent.y || clip_center.z > -clip_extent.z
        || clip_center.w > -clip_extent.w) {
        if (leaf == 0)
            goto partial;
        portal_project_box(&clip_center, &clip_extent, center, extent, &lbl_803144F0, &lbl_80314590);
        if (clip_center.x > clip_extent.x || clip_center.y > clip_extent.y || clip_center.z > clip_extent.z
            || clip_center.w > clip_extent.w) {
outside:
            return 0;
        }
        if (clip_center.x > -clip_extent.x || clip_center.y > -clip_extent.y || clip_center.z > -clip_extent.z
            || clip_center.w > -clip_extent.w)
            goto partial;
        goto inside;
    }
    if (leaf != 0)
        goto inside;
    if (near_distance > -radius) {
partial:
        return 2;
    }
    if (far_distance < radius)
        return 2;
inside:
    return 1;
}




void fn_8001D7EC(NuPortalSet* set, s32 index, NuPortalLodObj* obj, u8* mask)
{
    NuPortalNode* stack[100];
    NuPortalNode** top = &stack[1];
    NuPortalNode* node;
    f32 distance;
    s32 visibility;
    u16* leaf;
    u16* end;
    NuPortalBox* box;
    stack[0] = &set->nodes[set->roots[index]];
    distance = set->distances[index];
    if (distance == 0.0f)
        distance = lbl_803132B4[0];
    while (top != stack) {
        node = *--top;
        visibility = fn_8001D4B8(&set->node_boxes[node->box].minimum, &set->node_boxes[node->box].maximum, distance, 0);
        if (visibility == 0)
            continue;
        if (visibility == 1) {
            portal_add_all(set, obj, node, mask);
        } else {
            if (node->child_count != 0) {
                NuPortalNode* child = &set->nodes[node->first_child];
                NuPortalNode* child_end = child + node->child_count;
                for (; child != child_end; child++)
                    *top++ = child;
            }
            if (node->leaf_count != 0) {
                leaf = &set->leaves[node->first_leaf];
                end = leaf + node->leaf_count;
                box = &set->leaf_boxes[node->first_leaf];
                for (; leaf != end; box++) {
                    u16 id = *leaf++;
                    if (mask != NULL && !((s8)mask[id >> 3] >> (id & 7) & 1))
                        continue;
                    visibility = fn_8001D4B8(&box->minimum, &box->maximum, distance, 1);
                    if (visibility != 0)
                        portal_add_leaf(set, obj, id, box, visibility);
                }
            }
        }
    }
}

void fn_8001DC4C(NuPortalOwner* owner, u8* scene)
{
    s32 i;
    owner->enabled = owner->set != NULL && lbl_80407C80 != 0;
    if (owner->enabled) {
        if (lbl_80407C88 == 0)
            fn_8001D0D8();
        fn_8001D25C();
        i = owner->set->count;
        while (--i >= 0)
            fn_8001D7EC(owner->set, i, *(NuPortalLodObj**)(scene + 0x1a0), (u8*)owner->unk24);
    }
}

/* Retail .rodata 0x80190924: stripped trailing zero word. */
static const u32 unk_80190924[1] __attribute__((section(".rodata"))) = { 0 };
