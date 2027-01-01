#include "numath/numath.h"
#include "numath/nuvec_ps.h"

struct fn_800127D8_inner {
    u8 pad0[0x8];
    s32 f8;
    u8 padC[0x8];
    s32 f14;
    u8 pad18[0x6];
    s16 f1e;
    s32 f20;
    s16 f24;
    s16 f26;
    s16 f28;
};

struct fn_800127D8_outer {
    u8 pad0[0x8];
    struct fn_800127D8_inner* inner;
    u8* info;
    s32 f10;
    s32 f14;
    s32* f18;
};

s32 fn_8000D010();

void fn_8000EFE0(struct numtx_s*, struct numtx_s*, struct numtx_s*);

s32 fn_8000F65C(s32, s32, s32);
extern s32 lbl_80407B84;

extern f64 nan();

void NuVec4MtxTransformVU0x3(struct nuvec4_s* dst, struct nuvec4_s* src, struct numtx_s* m)
{
    s32 i;
    for (i = 0; i < 3; i++) {
        f32 x = src->x * m->_00 + src->y * m->_10 + src->z * m->_20 + src->w * m->_30;
        f32 y = src->x * m->_01 + src->y * m->_11 + src->z * m->_21 + src->w * m->_31;
        f32 z = src->x * m->_02 + src->y * m->_12 + src->z * m->_22 + src->w * m->_32;
        f32 w = src->x * m->_03 + src->y * m->_13 + src->z * m->_23 + src->w * m->_33;
        dst->x = x;
        dst->y = y;
        dst->z = z;
        dst->w = w;
        src++;
        dst++;
    }
}

void NuVec4MtxTransformVU0x4(struct numtx_s *arg0, struct nuvec_s *arg1) {
    NuMtxScale(arg0, arg1);
}

void fn_8000EA94(struct numtx_s *arg0, struct nuvec_s *arg1) {
    NuMtxPreScale(arg0, arg1);
}

void NuMtxPreScaleUVU0(struct numtx_s* m, f32 scale)
{
    f32 a = m->_00 * scale;
    f32 b = m->_01 * scale;
    f32 c = m->_02 * scale;
    f32 d = m->_10 * scale;
    f32 e = m->_11 * scale;
    f32 f = m->_12 * scale;
    f32 g = m->_20 * scale;
    f32 h = m->_21 * scale;
    f32 i = m->_22 * scale;
    m->_00 = a;
    m->_01 = b;
    m->_02 = c;
    m->_10 = d;
    m->_11 = e;
    m->_12 = f;
    m->_20 = g;
    m->_21 = h;
    m->_22 = i;
}

void fn_8000EB24(void) {
    fn_8000D010();
}

void fn_8000EB44(struct numtx_s *arg0, struct numtx_s *arg1, struct numtx_s *arg2) {
    NuMtxMul(arg0, arg1, arg2);
}

void fn_8000EB64(struct numtx_s* dst, struct numtx_s* a, struct numtx_s* b, s32 count)
{
    struct numtx_s* right;
    struct numtx_s* left;
    struct numtx_s* out;
    s32 remaining;
    if (count > 0) {
        right = b;
        left = a;
        out = dst;
        remaining = count;
        do {
            NuMtxMul(out, left, right);
            left++;
            right++;
            out++;
            remaining--;
        } while (remaining != 0);
    }
}

void fn_8000EBC8(struct numtx_s* dst, struct numtx_s* a, struct numtx_s* b) {
    fn_8000EFE0(dst, a, b);
}

void fn_8000EBE8(struct numtx_s* dst, struct numtx_s* src)
{
    f32 x = -src->_30;
    f32 y = -src->_31;
    f32 z = -src->_32;
    f32 t;
    t = src->_01;
    dst->_01 = src->_10;
    dst->_10 = t;
    t = src->_02;
    dst->_02 = src->_20;
    dst->_20 = t;
    t = src->_12;
    dst->_12 = src->_21;
    dst->_21 = t;
    dst->_00 = src->_00;
    dst->_11 = src->_11;
    dst->_22 = src->_22;
    dst->_30 = x * dst->_00 + y * dst->_10 + z * dst->_20;
    dst->_31 = x * dst->_01 + y * dst->_11 + z * dst->_21;
    dst->_32 = x * dst->_02 + y * dst->_12 + z * dst->_22;
    dst->_03 = dst->_13 = dst->_23 = 0.0f;
    dst->_33 = 1.0f;
}

// Nothing in retail references this stripped constant-pool word.
static const u32 unk_8018F134[1] __attribute__((section(".rodata"))) = { 0 };

f32 NuFsqrt(f32 x) {
    f32 y;
    f32 h;

    if (x > 0.0f) {
        asm("frsqrte %0, %1" : "=f"(y) : "f"(x));
        h = x * 0.5f;
        y = y * (1.5f - h * y * y);
        y = y * (1.5f - h * y * y);
        y = y * (1.5f - h * y * y);
        y = y * (1.5f - h * y * y);
        return y * x;
    }
    if (x == 0.0f) {
        return 0.0f;
    }
    return nan();
}

static const u32 unk_8018F144[2] __attribute__((section(".rodata"))) = { 0, 0x3F800000 };

f32 fn_8000ED40(f32 x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

f32 NuFdiv(f32 numerator, f32 denominator) {
    if ((denominator == 0.0f) || (numerator == 0.0f)) {
        return 0.0f;
    }
    return numerator / denominator;
}

void NuVecMtxTransform(struct nuvec_s *dst, struct nuvec_s *src, struct numtx_s *mtx) {
    NuVecMtxTransformPS(dst, src, mtx);
}

void NuVecAdd(struct nuvec_s *arg0, struct nuvec_s *arg1, struct nuvec_s *arg2) {
    NuVecAddPS(arg0, arg1, arg2);
}

void NuVecSub(struct nuvec_s *arg0, struct nuvec_s *arg1, struct nuvec_s *arg2) {
    NuVecSubPS(arg0, arg1, arg2);
}

void NuVecCross(struct nuvec_s* dst, struct nuvec_s* a, struct nuvec_s* b)
{
    /* Retail uses Gekko paired-single operations. */
    asm volatile(
        "psq_l 2, 0x0(%2), 0, 0\n\t"
        "lfs 3, 0x8(%1)\n\t"
        "psq_l 1, 0x0(%1), 0, 0\n\t"
        "ps_merge10 7, 2, 2\n\t"
        "lfs 4, 0x8(%2)\n\t"
        "ps_mul 5, 2, 3\n\t"
        "ps_muls0 8, 2, 1\n\t"
        "ps_msub 6, 1, 4, 5\n\t"
        "ps_msub 9, 1, 7, 8\n\t"
        "ps_merge11 10, 6, 6\n\t"
        "ps_merge01 11, 6, 9\n\t"
        "psq_st 10, 0x0(%0), 1, 0\n\t"
        "ps_neg 11, 11\n\t"
        "psq_st 11, 0x4(%0), 0, 0\n\t"
        :
        : "b"(dst), "b"(a), "b"(b)
        : "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "memory");
}

f32 NuVecMagSqr(struct nuvec_s* v)
{
    register f32 result asm("fr1");
    /* Retail uses Gekko paired-single operations. */
    asm volatile(
        "psq_l 2, 0x0(%1), 0, 0\n\t"
        "ps_mul 2, 2, 2\n\t"
        "lfs 3, 0x8(%1)\n\t"
        "ps_madd %0, 3, 3, 2\n\t"
        "ps_sum0 %0, %0, 2, 2\n\t"
        : "=f"(result)
        : "b"(v)
        : "fr2", "fr3", "memory");
    return result;
}

void fn_8000EE70(struct nuvec4_s* dst, struct nuvec4_s* src, struct numtx_s* m)
{
    f32 x = src->x * m->_00 + src->y * m->_10 + src->z * m->_20;
    f32 y = src->x * m->_01 + src->y * m->_11 + src->z * m->_21;
    f32 z = src->x * m->_02 + src->y * m->_12 + src->z * m->_22;
    dst->x = x;
    dst->y = y;
    dst->z = z;
    dst->w = src->w;
}

void NuMtxMul(struct numtx_s* dst, struct numtx_s* a, struct numtx_s* b)
{
    /* Retail uses Gekko paired-single operations. */
    asm volatile(
        "psq_l 0, 0x0(%1), 0, 0\n\t"
        "psq_l 2, 0x0(%2), 0, 0\n\t"
        "ps_muls0 6, 2, 0\n\t"
        "psq_l 3, 0x10(%2), 0, 0\n\t"
        "psq_l 4, 0x20(%2), 0, 0\n\t"
        "ps_madds1 6, 3, 0, 6\n\t"
        "psq_l 1, 0x8(%1), 0, 0\n\t"
        "psq_l 5, 0x30(%2), 0, 0\n\t"
        "ps_madds0 6, 4, 1, 6\n\t"
        "psq_l 0, 0x10(%1), 0, 0\n\t"
        "ps_madds1 6, 5, 1, 6\n\t"
        "psq_l 1, 0x18(%1), 0, 0\n\t"
        "ps_muls0 8, 2, 0\n\t"
        "ps_madds1 8, 3, 0, 8\n\t"
        "psq_l 0, 0x20(%1), 0, 0\n\t"
        "ps_madds0 8, 4, 1, 8\n\t"
        "ps_madds1 8, 5, 1, 8\n\t"
        "psq_l 1, 0x28(%1), 0, 0\n\t"
        "ps_muls0 10, 2, 0\n\t"
        "ps_madds1 10, 3, 0, 10\n\t"
        "psq_l 0, 0x30(%1), 0, 0\n\t"
        "ps_madds0 10, 4, 1, 10\n\t"
        "ps_madds1 10, 5, 1, 10\n\t"
        "psq_l 1, 0x38(%1), 0, 0\n\t"
        "ps_muls0 12, 2, 0\n\t"
        "psq_l 2, 0x8(%2), 0, 0\n\t"
        "ps_madds1 12, 3, 0, 12\n\t"
        "psq_l 0, 0x0(%1), 0, 0\n\t"
        "ps_madds0 12, 4, 1, 12\n\t"
        "psq_l 3, 0x18(%2), 0, 0\n\t"
        "ps_madds1 12, 5, 1, 12\n\t"
        "psq_l 1, 0x8(%1), 0, 0\n\t"
        "ps_muls0 7, 2, 0\n\t"
        "psq_l 4, 0x28(%2), 0, 0\n\t"
        "ps_madds1 7, 3, 0, 7\n\t"
        "psq_l 5, 0x38(%2), 0, 0\n\t"
        "ps_madds0 7, 4, 1, 7\n\t"
        "psq_l 0, 0x10(%1), 0, 0\n\t"
        "ps_madds1 7, 5, 1, 7\n\t"
        "psq_l 1, 0x18(%1), 0, 0\n\t"
        "ps_muls0 9, 2, 0\n\t"
        "psq_st 6, 0x0(%0), 0, 0\n\t"
        "ps_madds1 9, 3, 0, 9\n\t"
        "psq_l 0, 0x20(%1), 0, 0\n\t"
        "ps_madds0 9, 4, 1, 9\n\t"
        "psq_st 8, 0x10(%0), 0, 0\n\t"
        "ps_madds1 9, 5, 1, 9\n\t"
        "psq_l 1, 0x28(%1), 0, 0\n\t"
        "ps_muls0 11, 2, 0\n\t"
        "psq_st 10, 0x20(%0), 0, 0\n\t"
        "ps_madds1 11, 3, 0, 11\n\t"
        "psq_l 0, 0x30(%1), 0, 0\n\t"
        "ps_madds0 11, 4, 1, 11\n\t"
        "psq_st 12, 0x30(%0), 0, 0\n\t"
        "ps_madds1 11, 5, 1, 11\n\t"
        "psq_l 1, 0x38(%1), 0, 0\n\t"
        "ps_muls0 13, 2, 0\n\t"
        "psq_st 7, 0x8(%0), 0, 0\n\t"
        "ps_madds1 13, 3, 0, 13\n\t"
        "psq_st 9, 0x18(%0), 0, 0\n\t"
        "ps_madds0 13, 4, 1, 13\n\t"
        "psq_st 11, 0x28(%0), 0, 0\n\t"
        "ps_madds1 13, 5, 1, 13\n\t"
        "psq_st 13, 0x38(%0), 0, 0\n\t"
        :
        : "b"(dst), "b"(a), "b"(b)
        : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "memory");
}

#include "numath/VuMath.h"

// An additional TU header copy retained by the retail linker; unreferenced.
static const char unk_8018F1A0[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_8018F1C8[] = "VuMtxInitRot NOT fully implemented!";

void fn_8000EFE0(struct numtx_s* dst, struct numtx_s* a, struct numtx_s* b)
{
    /* Retail multiplies the 3x3 basis with paired-single operations. */
    asm volatile(
        "psq_l 0, 0x0(%1), 0, 0\n\t"
        "psq_l 2, 0x0(%2), 0, 0\n\t"
        "psq_l 3, 0x10(%2), 0, 0\n\t"
        "ps_muls0 6, 2, 0\n\t"
        "psq_l 4, 0x20(%2), 0, 0\n\t"
        "ps_madds1 6, 3, 0, 6\n\t"
        "psq_l 1, 0x8(%1), 1, 0\n\t"
        "ps_madds0 6, 4, 1, 6\n\t"
        "psq_l 5, 0x8(%2), 1, 0\n\t"
        "psq_st 6, 0x0(%0), 0, 0\n\t"
        "ps_mul 9, 5, 0\n\t"
        "psq_l 7, 0x18(%2), 1, 0\n\t"
        "psq_l 8, 0x28(%2), 1, 0\n\t"
        "ps_madds1 9, 7, 0, 9\n\t"
        "psq_l 0, 0x10(%1), 0, 0\n\t"
        "ps_madds0 9, 8, 1, 9\n\t"
        "ps_muls0 6, 2, 0\n\t"
        "psq_l 1, 0x18(%1), 1, 0\n\t"
        "ps_madds1 6, 3, 0, 6\n\t"
        "psq_st 9, 0x8(%0), 1, 0\n\t"
        "ps_madds0 6, 4, 1, 6\n\t"
        "ps_mul 9, 5, 0\n\t"
        "psq_st 6, 0x10(%0), 0, 0\n\t"
        "ps_madds1 9, 7, 0, 9\n\t"
        "psq_l 0, 0x20(%1), 0, 0\n\t"
        "ps_madds0 9, 8, 1, 9\n\t"
        "ps_muls0 6, 2, 0\n\t"
        "psq_l 1, 0x28(%1), 1, 0\n\t"
        "ps_madds1 6, 3, 0, 6\n\t"
        "psq_st 9, 0x18(%0), 1, 0\n\t"
        "ps_mul 9, 5, 0\n\t"
        "ps_madds0 6, 4, 1, 6\n\t"
        "ps_madds1 9, 7, 0, 9\n\t"
        "psq_st 6, 0x20(%0), 0, 0\n\t"
        "ps_madds0 9, 8, 1, 9\n\t"
        "psq_st 9, 0x28(%0), 1, 0\n\t"
        :
        : "b"(dst), "b"(a), "b"(b)
        : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "memory");
    dst->_30 = 0.0f;
    dst->_33 = 1.0f;
    dst->_31 = 0.0f;
    dst->_32 = 0.0f;
}

void NuCameraTransformScreenClip(void);
void NuPortalInit(void);
s32 NuPortalVisibility(void *);
void fn_8000F200(void *, void *);
s32 fn_8000F2B8(void *);
void fn_8000F840(void *);
s32 fn_8001DC4C();
void fn_80023B50(s32);
void *memset(void *, s32, u32);
extern s32 lbl_80407B64;
extern s32 lbl_80407B70;
extern s32 lbl_80407B74;
extern s32 lbl_80407B78;
extern s32 lbl_80407B7C;
extern s32 lbl_80407C80;
extern s32 lbl_80407C94;

struct nudlist_skin_s {
    u8 pad0[0x4];
    u32 count;
    s32* indices;
    f32* weights;
    u16* map;
    u8 pad14[0x4];
    s32 base;
};
struct nudlist_skinref_s {
    s32 _00;
    u8 pad4[0x4];
    struct nudlist_skin_s* skin;
    u8 padC[0x14];
    s32 _20;
    u8 pad24[0x4];
    u32 flags;
};
struct nudlist_node_s {
    u8 pad0[0x18];
    u16 left;
    u16 right;
    u16 count;
    u16 first;
};
extern u8 lbl_801B0F08[];
s32 fn_80023628(struct nudlist_node_s*, void*, void*, f32 margin, s32 flags);
void fn_8000F094(struct nudlist_skin_s* skin, s32 bitsArg, s32 nodeArg, s32 a3, f32 f, void* a4)
{
    struct nudlist_node_s* node = (struct nudlist_node_s*)nodeArg;
    u8* bits = (u8*)bitsArg;
    s32 r;
    s32 i;
    if (node->left == 0xffff) {
        u16 idx;
        r = fn_80023628(node, (u8*)node + 0xc, lbl_801B0F08, f, 0);
        idx = skin->map[node->first];
        bits[idx >> 2] |= r << ((idx & 3) * 2);
        return;
    }
    r = fn_80023628(node, (u8*)node + 0xc, lbl_801B0F08, f, 1);
    if (r == 0) {
        return;
    }
    if (r == 1) {
        for (i = 0; i < node->count; i++) {
            u16 idx = skin->map[node->first + i];
            bits[idx >> 2] |= 1 << ((idx & 3) * 2);
        }
    } else {
        fn_8000F094(skin, bitsArg, skin->base + (node->left << 5), a3, f, a4);
        fn_8000F094(skin, bitsArg, skin->base + (node->right << 5), a3, f, a4);
    }
}
void fn_8000F200(void* arg0, void* arg1)
{
    struct nudlist_skinref_s* ref = arg0;
    struct nudlist_skin_s* skin = ref->skin;
    u32 i;
    if (skin != NULL && lbl_80407B64 != 0) {
        for (i = 0; i < ref->skin->count; i++) {
            fn_8000F094(ref->skin, ref->_20, ref->skin->base + (ref->skin->indices[i] << 5), ref->_00,
                        ref->skin->weights[i], arg1);
        }
        ref->flags |= 0x10000000;
    } else {
        ref->flags &= ~0x10000000;
    }
}

/* Visibility result embedded at scene+0x1B0; OpenSaga's NuVisiEvaluate is the equivalent. */
struct nudlist_vis_s {
    s32 size;
    s32 _04;
    s32* _08;
    s32 _0c;
    s32 _10;
    s32 _14;
    s32 _18;
    s32 _1c;
    void* buf;
    s32 _24;
    u32 flags;
};

struct nudlist_scene_s {
    u8 pad0[0x18];
    s32 _18;
    u8 pad1c[0x1B0 - 0x1C];
    struct nudlist_vis_s vis;
};

struct nudlist_vis_s* fn_8000F488(struct nudlist_scene_s* scene, void* buf)
{
    struct nudlist_vis_s* vis;

    if (buf == NULL || lbl_80407B70 == 0) {
        return NULL;
    }
    vis = &scene->vis;
    fn_80023B50(lbl_80407B7C);
    vis->buf = NULL;
    vis->_24 = 0;
    if (vis->_08 != NULL) {
        vis->size = vis->_08[7];
    } else {
        vis->size = scene->_18;
    }
    vis->flags &= 0x57FFFFFF;
    lbl_80407B78 = vis != NULL;
    if (lbl_80407B74 != 0 && vis->_0c != 0) {
        fn_8000F2B8(vis);
    }
    if (vis->_08 != NULL && lbl_80407B64 == 1) {
        memset(buf, 0, vis->size / 4 + 1);
        vis->buf = buf;
        fn_8000F200(vis, scene);
        if (((vis->flags >> 28) & 1) == 0) {
            vis->buf = NULL;
        }
    } else if (vis->_04 != 0) {
        memset(buf, 0, vis->size / 4 + 1);
        vis->buf = buf;
        fn_8000F840(vis);
        if (((vis->flags >> 29) & 1) == 0) {
            vis->buf = NULL;
        }
    }
    if (vis->_18 != 0 && lbl_80407C94 != 0) {
        NuPortalInit();
        NuPortalVisibility(scene);
    } else if (vis->_14 != 0 && lbl_80407C80 != 0) {
        vis->buf = NULL;
        fn_8001DC4C(vis, scene);
        vis->flags |= 0x80000000;
    }
    NuCameraTransformScreenClip();
    return vis;
}

s32 NuAnimCurveSetApplyToJoint2(void *, void *, void *, s32, void *, f32);
s32 NuAnimCurveSetLoad(void *, void *, void *, s32);
extern s32 lbl_80407B80;

struct nudlist_visnode_s {
    u8 pad0[0x10];
    u8 bounds[0x10];
    struct nudlist_visnode_s *children[8];
    s32 numChildren;
    s32 count1;
    s32 *list1;
    s32 count2;
    s32 *list2;
    u8 pad54[4];
    f32 radius;
};

struct nudlist_visstack_s {
    struct nudlist_visnode_s *node;
    s32 childIdx;
};

static inline void mark_vis_list(u8 *arg0, s32 *p, s32 count, s32 mask) {
    s32 i;
    for (i = 0; i < count; i++) {
        s32 idx = p[i];
        arg0[idx >> 2] |= (mask << ((idx % 4) << 1));
    }
}

s32 fn_8000F65C(s32 arg0_i, s32 arg1_i, s32 arg2) {
    u8 *arg0 = (u8 *)arg0_i;
    struct nudlist_visnode_s *node = (struct nudlist_visnode_s *)arg1_i;
    struct nudlist_visstack_s stack[128];
    s32 outFlags;
    s32 depth = 0;

    if (node != NULL && arg2 != 0) {
        stack[0].node = node;
        stack[0].childIdx = 0;
        do {
            s32 res;
            node = stack[depth].node;
            res = NuAnimCurveSetApplyToJoint2(node, node->bounds, lbl_801B0F08, 1, &outFlags, node->radius);
            if (res != 0) {
                if (res == 1) {
                    if (lbl_80407B80 != 0) {
                        NuAnimCurveSetLoad(node, node->bounds, lbl_801B0F08, 0xFF0000FF);
                    }
                    mark_vis_list(arg0, node->list1, node->count1, 1);
                    depth--;
                } else {
                    s32 childIdx;
                    mark_vis_list(arg0, node->list2, node->count2, 2);
                    if (node->numChildren == 0 && lbl_80407B80 != 0) {
                        NuAnimCurveSetLoad(node, node->bounds, lbl_801B0F08, 0xFF00FF00);
                    }
                    childIdx = stack[depth].childIdx;
                    stack[depth].childIdx = childIdx + 1;
                    if (childIdx != node->numChildren) {
                        depth++;
                        stack[depth].childIdx = 0;
                        stack[depth].node = node->children[childIdx];
                    } else {
                        depth--;
                    }
                }
            } else {
                depth--;
            }
        } while (depth >= 0);
    }
}

struct nudlist_mtlbuf_s {
    u8 pad0[0x10];
    s32 bits;
    u8 pad14[0x1c];
    s32 masks[2];
    u8 pad38[0x14];
    u32 count;
    s32* ids;
    struct fn_800127D8_outer** items;
    s32 marks[2];
    u8 pad60[0x8];
    s32 page;
    u8 pad6c[0x8];
    u32 flags;
    u8 pad78[0x8];
    s32 tex;
};
void fn_800075EC(s32, s32, s32);
void fn_8000F8A8(u8* arg0, s32 reset)
{
    struct nudlist_mtlbuf_s* m = (struct nudlist_mtlbuf_s*)arg0;
    u32 i;
    if (reset != 0 || (m->flags & 0x60000000)) {
        if (m->count) {
            s32 b = ((m->count + 7) / 8);
            b = b / 16 + 1;
            fn_800075EC(m->marks[m->page], 0, b);
        }
        if (m->bits != 0) {
            s32 bytes = (m->bits + 7) / 8 * 2;
            s32 words = bytes / 16 + 1;
            fn_800075EC(m->masks[m->page], 0, words);
            if (reset != 0) {
                fn_800075EC(m->masks[m->page ^ 1], 0xff, words);
            }
        }
        for (i = 0; i < m->count; i++) {
            struct fn_800127D8_outer* o = m->items[i];
            struct fn_800127D8_inner* p = o->inner;
            /* fn_800127D8's resets, in its order. */
            o->f14 = o->f10;
            p->f8 = 0;
            p->f14 = -1;
            p->f20 = -1;
            p->f24 = -1;
            p->f26 = -1;
            p->f28 = -1;
            p->f1e = -1;
        }
        m->flags &= ~0x70000000;
    }
}

struct nudlist_cmd_s {
    s8 op;
    u8 len;
    u8 pad2[2];
    s32 arg;
};
extern s32 lbl_80407B90;
void fn_8002BE28(struct nudlist_cmd_s*, s32);
void fn_8002BE40(struct nudlist_cmd_s*, s32);
void fn_8002BE58(struct nudlist_cmd_s*, u8*);
void fn_8002BE70(struct nudlist_cmd_s*, u8*);
void fn_8002BE88(struct nudlist_cmd_s*, u8*);
static inline void nudlist_cmd_set(struct nudlist_cmd_s* p, s32 op, s32 len, s32 arg)
{
    p->op = op;
    p->arg = arg;
    p->len = len;
}
struct nudlist_cmd_s* fn_8000FF20(s32 unused, u8* obj, struct nudlist_cmd_s** cursor)
{
    struct nudlist_cmd_s* c = *cursor;
    s32 n = lbl_80407B90;
    *cursor = c + 8;
    nudlist_cmd_set(c, -0x7b, 1, (s32)(c + n - 1));
    fn_8002BE28(c + 1, *(s32*)(obj + 0xf4));
    fn_8002BE40(c + 2, *(s32*)(obj + 0xf4));
    fn_8002BE58(c + 3, obj);
    fn_8002BE70(c + 4, obj);
    fn_8002BE88(c + 5, obj);
    nudlist_cmd_set(c + 6, -0x75, 1, (s32)(c + lbl_80407B90 - 1));
    nudlist_cmd_set(c + 7, -0x7c, 4, 0);
    return c;
}



void fn_8000F840(void *arg0) {
    s32 *temp_r4;
    s32 var_r0;

    temp_r4 = (*(s32 **)((s8 *)(arg0) + (4)));
    if ((temp_r4 != NULL) && ((s32) lbl_80407B84 != 0)) {
        fn_8000F65C((*(s32 *)((s8 *)(arg0) + (0x20))), *temp_r4, (*(s32 *)((s8 *)(arg0) + (0))));
        var_r0 = (*(s32 *)((s8 *)(arg0) + (0x28))) | 0x20000000;
    } else {
        var_r0 = (*(s32 *)((s8 *)(arg0) + (0x28))) & 0xDFFFFFFF;
    }
    (*(s32 *)((s8 *)(arg0) + (0x28))) = var_r0;
}

void (*fn_8000995C(char *, s32))(char *, ...);
void fn_8002DC74(void *);
void fn_80011214(void *, void *);
void fn_8002C324();
s32 fn_800119C8(void *, void *, s32, s32, s32);
extern char lbl_8018F3E0[];
extern char lbl_8018F59C[];

struct nudlist_special_ctx_s {
    void *scene;
    s32 unk4;
    u8 *special;
    s32 unkC;
};

struct nudlist_dummy_scene_s {
    u8 pad0[0x1A0];
    void *gscene;
    u8 pad1A4[0x3C];
};

struct nudlist_gscene_entry_s {
    u8 pad0[0x40];
    u8 mtx[0x78];
    u32 flags;
    u8 padBC[0x8];
    s32 mtx_ptr;
    u8 padC8[0x8];
};

void fn_80011864(u8 *arg0) {
    struct nudlist_special_ctx_s ctx;
    struct nudlist_dummy_scene_s dummy;
    u8 visbuf[0x2800];
    struct nudlist_vis_s *vis;
    s32 i;

    if (*(u32 *)(arg0 + 0x74) & 0x20000000) {
        fn_8000995C(lbl_8018F3E0, 0x9F2)(lbl_8018F59C);
        return;
    }

    fn_8002DC74(*(void **)(arg0 + 0x80));
    vis = ((struct nudlist_vis_s *(*)())fn_8000F488)(*(struct nudlist_scene_s **)(arg0 + 0x78), visbuf);
    if (vis == NULL || (s32)vis->flags >= 0) {
        fn_80011214(arg0, vis);
    }
    if (*(s32 *)(arg0 + 0x10) != 0) {
        *(u32 *)(arg0 + 0x74) |= 0x20000000;
    }
    fn_8002C324(arg0);

    if (*(void **)(arg0 + 0x78) != NULL) {
        ctx.scene = *(void **)(arg0 + 0x78);
    } else {
        ctx.scene = &dummy;
        dummy.gscene = arg0;
    }

    for (i = 0; i < *(s32 *)(arg0 + 0x6C); i++) {
        struct nudlist_gscene_entry_s *entry = (struct nudlist_gscene_entry_s *)((s32)(i * sizeof(struct nudlist_gscene_entry_s)) + (s32)*(void **)(arg0 + 0x70));
        if (entry->flags & 2) {
            ctx.special = (u8 *)entry;
            if (entry != NULL && entry->mtx_ptr != -1 && entry->mtx_ptr != 0) {
                fn_800119C8(&ctx, (void *)entry->mtx_ptr, 0, 0, 0);
            } else {
                fn_800119C8(&ctx, ctx.special + 0x40, 0, 0, 0);
            }
        }
    }
}

s32 fn_80011EC4(u8 *, s32, s32, s32 *, s32);
s32 fn_8001C00C();
s32 fn_8001C110();
extern s32 lbl_8018F860[];
extern s32 lbl_8018F87C[];
extern s32 lbl_8018F89C[];
extern s32 lbl_80407BA0;
extern s32 lbl_8040ACF4;

struct nudlist_dump_name_s {
    char* name;
};
struct nudlist_dump_s {
    s32 count;
    u8* commands;
    u8 pad8[0x14];
    struct nudlist_dump_name_s* info;
};
void fn_80012420(struct nudlist_dump_s* scene)
{
    struct nudlist_dump_name_s* info;
    s32 flags;
    s32 ordinal;
    u8* command;
    if (lbl_80407BA0 != 0) {
        info = scene->info;
        if ((info != NULL) && (info->name != NULL)) {
            fn_8001C110(lbl_8018F87C, info->name, scene->count);
        } else {
            fn_8001C110(lbl_8018F89C, scene->count);
        }
        ordinal = 0;
        fn_8001C00C(lbl_8018F860);
        command = scene->commands;
        flags = lbl_8040ACF4;
        if (command != NULL) {
            do {
                fn_80011EC4(command, ordinal, 0, 0, flags);
                if (command[1] == 1) {
                    command = *(u8**)(command + 4);
                } else {
                    command += 8;
                }
                ordinal++;
            } while (*command != 0x84);
            fn_80011EC4(command, ordinal, 0, 0, flags);
        }
    }
}

struct nudlist_state_s {
    u8 pad0[0x450];
    u32 materialCount;
    struct numtl_s** materials;
    u8 pad458[0x38];
    s32 insertCount;
    struct numtl_s** inserts;
    s32 deleteCount;
    struct numtl_s** deletes;
    u8 pad4a0[0xa0];
    s32 mutex;
};
extern struct nudlist_state_s lbl_801B0F88;
struct nudlist_pair_s {
    s32 a;
    s32 b;
};
struct nudlist_texnode_s {
    u8 pad0[0x4];
    s32 id;
    struct nudlist_texnode_s* next;
    u8 padC[0x10];
    struct nudlist_mtlbuf_s* mtl;
    u16 count;
    u16 first;
};
void fn_8002D770(struct fn_800127D8_outer*, s32);
void fn_8002DBA4(struct fn_800127D8_inner*, s32, u8*);
void fn_8002DBE0(struct fn_800127D8_inner*, s32);
void fn_8002DBE4(s32);
void NuTexSetTextureStates(void)
{
    struct nudlist_state_s* state = &lbl_801B0F88;
    struct fn_800127D8_inner tmp;
    struct fn_800127D8_inner* p = &tmp;
    struct nudlist_texnode_s* node = *(struct nudlist_texnode_s**)((u8*)state + 0x508);
    s32 cur = 0;
    s32 i;
    /* fn_800127D8's resets, in its order. */
    p->f8 = 0;
    p->f14 = -1;
    p->f20 = -1;
    p->f24 = -1;
    p->f26 = -1;
    p->f28 = -1;
    p->f1e = -1;
    while (node != NULL) {
        struct nudlist_mtlbuf_s* m = node->mtl;
        if (m == NULL) {
            fn_8002DBE0(&tmp, node->id);
        } else if (m->flags & 0x60000000) {
            for (i = 0; i < node->count; i++) {
                struct fn_800127D8_outer* o = m->items[node->first + i];
                if (o->info[1] == 0) {
                    s32 id = m->ids[node->first + i];
                    if (m->tex != 0 && (m->flags & 0x20000000)) {
                        if (o->f14 != o->f10 || cur != m->tex) {
                            fn_8002D770(o, m->tex);
                            cur = m->tex;
                        }
                    } else {
                        cur = 0;
                    }
                    if (o->f14 != o->f10) {
                        *(struct nudlist_pair_s*)o->f18 = *(struct nudlist_pair_s*)o->f10;
                        if (!(m->flags & 0x20000000)) {
                            ((s32*)o->f14)[1] = *(s32*)(o->info + 4);
                        }
                    } else {
                        o->f18[1] = (s32)(o->f18 + 2);
                    }
                    o->f14 = o->f10;
                    fn_8002DBA4(&tmp, id, o->info);
                }
            }
        }
        node = node->next;
    }
    for (i = 0; i < *(s32*)state; i++) {
        struct nudlist_mtlbuf_s* m = ((struct nudlist_mtlbuf_s**)((u8*)state + 4))[i];
        if (m->tex != 0) {
            fn_8002DBE4(m->tex);
        }
    }
}

void fn_80012514(u8 *arg0)
{
    struct nudlist_mtlbuf_s *m = (struct nudlist_mtlbuf_s *)arg0;
    if (*m->ids) {
        struct fn_800127D8_outer **items = m->items;
        u8 *cur = (u8 *)m->marks[m->page];
        u8 *prev = (u8 *)m->marks[m->page ^ 1];
        s32 nbytes = (m->count + 7) / 8;
        s32 i = 0;
        s32 index = 0;
        if (i < nbytes) {
            u8 *p = prev;
            u8 *c = cur;
            do {
                register s32 raw asm("r0") = *c++;
                s32 old = *p++;
                s32 bits = raw;
                /* Equal mark bytes skip eight unchanged items. */
                if (bits == old) {
                    index += 8;
                } else {
                    s32 j;
                    for (j = 0; j < 8; j++) {
                        if ((bits >> j) & 1)
                            items[index]->info[1] = 0;
                        else
                            items[index]->info[1] = 1;
                        if (++index >= m->count)
                            return;
                    }
                }
                i++;
            } while (i < nbytes);
        }
    }
}

void fn_800127D8(struct fn_800127D8_outer* o)
{
    struct fn_800127D8_inner* p = o->inner;
    s32 m = -1;
    p->f8 = 0;
    p->f14 = m;
    p->f20 = m;
    p->f24 = m;
    p->f26 = m;
    p->f28 = m;
    p->f1e = m;
    o->f14 = o->f10;
}

void fn_8000A834(s32);
void fn_8000A86C(s32);
void fn_80010120(void);
void fn_8002C2D8(void);
void fn_8001168C(u8*);
void fn_8001280C(void)
{
    struct nudlist_state_s* state = &lbl_801B0F88;
    s32 i = 0;
    u8** list;
    fn_8000A834(state->mutex);
    fn_80010120();
    fn_8002C2D8();
    fn_80012514((u8*)state + 0x404);
    if (i < *(s32*)state) {
        list = (u8**)((u8*)state + 4);
        do {
            u8* m = *list;
            list++;
            if (*(s32*)(m + 0x74) & 0x20000000) {
                fn_8001168C(m);
            }
            if (*(s32*)(m + 0x74) & 0x60000000) {
                fn_80012514(m);
            }
            i++;
        } while (i < *(s32*)state);
    }
    NuTexSetTextureStates();
    fn_8000A86C(state->mutex);
}

void fn_8002DC2C(void);
void fn_800128B0(void)
{
    struct nudlist_state_s* state = &lbl_801B0F88;
    s32 i = 0;
    u8** list;
    u8* node;
    fn_8000A834(state->mutex);
    *(s32*)((u8*)state + 0x46c) = *(s32*)((u8*)state + 0x46c) == 0;
    fn_8000F8A8((u8*)state + 0x404, 0);
    if (i < *(s32*)state) {
        list = (u8**)((u8*)state + 4);
        do {
            u8* m = *list;
            i++;
            list++;
            *(s32*)(m + 0x68) = *(s32*)(m + 0x68) == 0;
            fn_8000F8A8(m, 0);
        } while (i < *(s32*)state);
    }
    node = *(u8**)((u8*)state + 0x508);
    *(s32*)((u8*)state + 0x52c) = 0;
    while (node != NULL) {
        *(u32*)(node + 0x14) &= ~0x40000000;
        node = *(u8**)(node + 8);
    }
    fn_8002DC2C();
    fn_8000A86C(state->mutex);
}

struct nudlist_group_s {
    s32 count;
    struct nudlist_dump_s* items[1];
};
extern s32 lbl_8040ACF8;
void fn_8002BFC0(void*, void*);
struct nudlist_groups_view_s {
    u8 pad0[0x50c];
    struct nudlist_group_s* groups[1];
};
void fn_80012980(s32 slot)
{
    struct nudlist_state_s* state = &lbl_801B0F88;
    s32 n;
    s32 i;
    fn_8000A834(state->mutex);
    n = ((struct nudlist_groups_view_s*)state)->groups[slot]->count;
    for (i = 0; i < n; i++) {
        /* Pointer arithmetic, not items[i]: the index adds first, as in retail. */
        struct nudlist_dump_s* scene = *(((struct nudlist_groups_view_s*)state)->groups[slot]->items + i);
        lbl_8040ACF8 = scene->count;
        fn_80012420(scene);
        fn_8002BFC0(scene->commands, scene);
    }
    fn_8000A86C(state->mutex);
}

extern s32 lbl_8040A2E4;
extern s32 lbl_8040A2E8;
void fn_80012A1C(void)
{
    struct nudlist_state_s* state = &lbl_801B0F88;
    struct fn_800127D8_outer* o = (struct fn_800127D8_outer*)((u8*)state + 0x4b4);
    fn_8000A834(state->mutex);
    if (o->f14 != o->f10) {
        s8* cmd = (s8*)o->f14;
        cmd[1] = 4;
        *(s32*)(cmd + 4) = 0;
        cmd[0] = -0x7c;
        *(struct nudlist_pair_s*)&lbl_8040A2E4 = *(struct nudlist_pair_s*)o->f10;
        fn_8002BFC0(&lbl_8040A2E4, 0);
        o->f14 = o->f10;
    }
    fn_800127D8(o);
    fn_8000A86C(state->mutex);
}

extern char lbl_8018F3E0[];
extern char lbl_8018F40C[];
void fn_80012AB4(struct numtl_s* material)
{
    struct nudlist_state_s* state = &lbl_801B0F88;
    fn_8000A834(state->mutex);
    if (state->insertCount == 64) {
        fn_80009948(lbl_8018F3E0, 0x3ef)(lbl_8018F40C);
    } else {
        state->inserts[state->insertCount] = material;
        state->insertCount++;
        fn_8000A86C(state->mutex);
    }
}

extern char lbl_8018F438[];
void fn_80012B44(struct numtl_s* material)
{
    struct nudlist_state_s* state = &lbl_801B0F88;
    s32 index = -1;
    u32 i;
    s32 count;
    fn_8000A834(state->mutex);
    if (*(s32*)((u8*)material + 0xcc) == 0) {
        goto unlock;
    }
    for (i = 0; i < state->materialCount; i++) {
        if (state->materials[i] == material) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        goto unlock;
    }
    /* Preserve the retail unlock block and GCC loop notes for allocation. */
    do {
        if ((count = state->deleteCount) == 64) {
            fn_80009948(lbl_8018F3E0, 0x420)(lbl_8018F438);
unlock:
            fn_8000A86C(state->mutex);
            return;
        }
    } while (0);
    state->deletes[count] = material;
    state->deleteCount++;
    fn_8000A86C(state->mutex);
}

/* Retail .rodata 0x8018F1F4..0x8018F914 (stripped/unmatched pools). */
static const u32 unk_8018F1F4[456] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D,
    0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74,
    0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0, 0x43300000,
    0x80000000, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F,
    0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C,
    0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763,
    0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69,
    0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x2E2E2F6E,
    0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68,
    0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65,
    0x6D656E74, 0x65642100, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E7533, 0x642F6E75,
    0x646C6973, 0x745F6765, 0x6E2E6800, 0x44697370, 0x6C617920, 0x6C697374, 0x20627566, 0x66657220,
    0x6F766572, 0x666C6F77, 0x2E000000, 0x44796E61, 0x6D696320, 0x4D617465, 0x7269616C, 0x20446973,
    0x706C6179, 0x20536365, 0x6E650000, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E7533,
    0x642F6E67, 0x635F6F62, 0x6A2F2E2E, 0x2F6E7564, 0x6C697374, 0x2E630000, 0x4F757420, 0x6F662073,
    0x70616365, 0x20666F72, 0x20696E73, 0x65727469, 0x6F6E206F, 0x66206479, 0x6E616D69, 0x63206D74,
    0x6C0A0000, 0x4F757420, 0x6F662073, 0x70616365, 0x20666F72, 0x2064656C, 0x6574696F, 0x6E206F66,
    0x2064796E, 0x616D6963, 0x206D746C, 0x0A000000, 0x4E6F2066, 0x72656520, 0x736C6F74, 0x20666F72,
    0x2064796E, 0x616D6963, 0x206D6179, 0x65726961, 0x6C0A0000, 0x4E6F2066, 0x72656520, 0x62756666,
    0x65722073, 0x6C6F7420, 0x666F7220, 0x64796E61, 0x6D696320, 0x6D617965, 0x7269616C, 0x0A000000,
    0x4D617820, 0x6E756D62, 0x6572206F, 0x66206176, 0x61696C61, 0x626C6520, 0x736F7274, 0x20707269,
    0x6F726974, 0x69657320, 0x65786365, 0x65646564, 0x2E000000, 0x646C6973, 0x742E6874, 0x6D000000,
    0x3C626F64, 0x79206267, 0x636F6C6F, 0x723D2343, 0x30433043, 0x303E0000, 0x44697370, 0x6C617920,
    0x6C697374, 0x206D616E, 0x61676572, 0x206F7665, 0x72666C6F, 0x77202D20, 0x6D757374, 0x20646573,
    0x74726F79, 0x20646973, 0x706C6179, 0x206C6973, 0x74732077, 0x68656E20, 0x66726565, 0x64206672,
    0x6F6D206D, 0x656D6F72, 0x792E0000, 0x44697370, 0x6C617920, 0x7363656E, 0x65206861, 0x7320616C,
    0x72656164, 0x79206265, 0x656E2064, 0x65737472, 0x6F796564, 0x2E000000, 0, 0x3F000000,
    0, 0x3F000000, 0x43616E6E, 0x6F742072, 0x656E6465, 0x72206120, 0x64697370, 0x6C617920,
    0x7363656E, 0x65207477, 0x69636520, 0x696E2061, 0x20667261, 0x6D652E00, 0, 0x3F000000,
    0x3C666F6E, 0x7420636F, 0x6C6F7220, 0x3D202223, 0x30306130, 0x3030223E, 0, 0x3C666F6E,
    0x7420636F, 0x6C6F7220, 0x3D202223, 0x30303030, 0x6130223E, 0, 0x25643A20, 0,
    0x44554D4D, 0x59202020, 0x20202020, 0x20202020, 0x20000000, 0x4D544C20, 0x20202020, 0x20202020,
    0x20202020, 0x20000000, 0x54585452, 0x4C4F4144, 0x20202020, 0x20202020, 0x20000000, 0x47454F4D,
    0x43414C4C, 0x20202020, 0x20202020, 0x20000000, 0x47454F4D, 0x43414C4C, 0x32442020, 0x20202020,
    0x20000000, 0x4C494E45, 0x43414C4C, 0x32442020, 0x20202020, 0x20000000, 0x4C494E45, 0x42554646,
    0x45522020, 0x20202020, 0x20000000, 0x46414345, 0x4F4E2020, 0x20202020, 0x20202020, 0x20000000,
    0x4D54584C, 0x4F414420, 0x20202020, 0x20202020, 0x20000000, 0x46414345, 0x4F4E5F54, 0x52414E53,
    0x464F524D, 0x20000000, 0x5445524D, 0x494E4154, 0x45202020, 0x20202020, 0x20000000, 0x4D544C5F,
    0x434C4950, 0x20202020, 0x20202020, 0x20000000, 0x434C5554, 0x20202020, 0x20202020, 0x20202020,
    0x20000000, 0x444C4953, 0x54202020, 0x20202020, 0x20202020, 0x20000000, 0x5452414E, 0x53464F52,
    0x4D5F5245, 0x46202020, 0x20000000, 0x4E455854, 0x20202020, 0x20202020, 0x20202020, 0x20000000,
    0x44594E41, 0x4D494320, 0x47454F4D, 0x45545259, 0x20000000, 0x4C494748, 0x54532020, 0x20202020,
    0x20202020, 0x20000000, 0x43414D45, 0x52412020, 0x20202020, 0x20202020, 0x20000000, 0x44454255,
    0x47204745, 0x4F4D4341, 0x4C4C2020, 0x20000000, 0x46582053, 0x43524545, 0x4E20434F, 0x50592020,
    0x20000000, 0x46582053, 0x554E2046, 0x4C415245, 0x20202020, 0x20000000, 0x46582053, 0x43524545,
    0x4E204649, 0x4C544552, 0x20000000, 0x46582053, 0x50454544, 0x20424C55, 0x52202020, 0x20000000,
    0x47454F4D, 0x20434C49, 0x50504544, 0x20202020, 0x20000000, 0x454E4420, 0x4954454D, 0x20202020,
    0x20202020, 0x20000000, 0x4552524F, 0x523A2055, 0x6E6B6E6F, 0x776E2069, 0x74656D2E, 0,
    0x28257829, 0, 0x3C2F6272, 0x3E0A0000, 0x3C666F6E, 0x7420636F, 0x6C6F7220, 0x3D202223,
    0x30303030, 0x3030223E, 0, 0x3C666F6E, 0x74206661, 0x63653D63, 0x6F757269, 0x6572206E,
    0x65773E0A, 0, 0x44697370, 0x6C617920, 0x5363656E, 0x65203A20, 0x25732028, 0x736F7274,
    0x3A202564, 0x29000000, 0x44697370, 0x6C617920, 0x5363656E, 0x65203A20, 0x554E4B4E, 0x4F574E20,
    0x28736F72, 0x743A2025, 0x64290000, 0, 0x7F7FFFFF, 0x2E2E2F6E, 0x75326170, 0x692E6C65,
    0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74,
    0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100,
};

extern void NuStrCat(char *, char *);
extern s32 (*fn_80009970(char *, s32))();
extern void fn_8002C240(u8 *, s32);
extern s32 fn_8002C244(u8 *, char *);
extern int sprintf(char *, const char *, ...);
extern char lbl_8018F5D4[];
extern char lbl_8018F5F0[];
extern char lbl_8018F60C[];
extern char lbl_8018F614[];
extern char lbl_8018F628[];
extern char lbl_8018F63C[];
extern char lbl_8018F650[];
extern char lbl_8018F664[];
extern char lbl_8018F678[];
extern char lbl_8018F68C[];
extern char lbl_8018F6A0[];
extern char lbl_8018F6B4[];
extern char lbl_8018F6C8[];
extern char lbl_8018F6DC[];
extern char lbl_8018F6F0[];
extern char lbl_8018F704[];
extern char lbl_8018F718[];
extern char lbl_8018F72C[];
extern char lbl_8018F740[];
extern char lbl_8018F754[];
extern char lbl_8018F768[];
extern char lbl_8018F77C[];
extern char lbl_8018F790[];
extern char lbl_8018F7A4[];
extern char lbl_8018F7B8[];
extern char lbl_8018F7CC[];
extern char lbl_8018F7E0[];
extern char lbl_8018F7F4[];
extern char lbl_8018F808[];
extern char lbl_8018F81C[];
extern char lbl_8018F834[];
extern char lbl_8018F83C[];
extern char lbl_8018F844[];
extern s32 lbl_80407B8C;

s32 fn_80011EC4(u8 *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 arg4) {
    char buf[256];
    char tmp[256];
    s32 show;
    s32 i;

    buf[0] = 0;
    if (arg4 != 0) {
        if (arg0[1] == 0) {
            sprintf(buf, lbl_8018F5D4);
        } else {
            sprintf(buf, lbl_8018F5F0);
        }
    }
    sprintf(tmp, lbl_8018F60C, arg1);
    NuStrCat(buf, tmp);
    switch (arg0[0]) {
    case 0x87: sprintf(tmp, lbl_8018F614); break;
    case 0x80: sprintf(tmp, lbl_8018F628); break;
    case 0x81: sprintf(tmp, lbl_8018F63C); break;
    case 0x82: sprintf(tmp, lbl_8018F650); break;
    case 0x93: sprintf(tmp, lbl_8018F664); break;
    case 0x97: sprintf(tmp, lbl_8018F678); break;
    case 0x9F: sprintf(tmp, lbl_8018F68C); break;
    case 0x8F: sprintf(tmp, lbl_8018F6A0); break;
    case 0x83: sprintf(tmp, lbl_8018F6B4); break;
    case 0x90: sprintf(tmp, lbl_8018F6C8); break;
    case 0x84: sprintf(tmp, lbl_8018F6DC); break;
    case 0x85: sprintf(tmp, lbl_8018F6F0); break;
    case 0x86: sprintf(tmp, lbl_8018F704); break;
    case 0x88: sprintf(tmp, lbl_8018F718); break;
    case 0x8C: sprintf(tmp, lbl_8018F72C); break;
    case 0x8D: sprintf(tmp, lbl_8018F740); break;
    case 0x8B: sprintf(tmp, lbl_8018F754); break;
    case 0x94: sprintf(tmp, lbl_8018F768); break;
    case 0x9A: sprintf(tmp, lbl_8018F77C); break;
    case 0x95: sprintf(tmp, lbl_8018F790); break;
    case 0x9B: sprintf(tmp, lbl_8018F7A4); break;
    case 0x9C: sprintf(tmp, lbl_8018F7B8); break;
    case 0x9D: sprintf(tmp, lbl_8018F7CC); break;
    case 0x9E: sprintf(tmp, lbl_8018F7E0); break;
    case 0xA0: sprintf(tmp, lbl_8018F7F4); break;
    case 0x8E: sprintf(tmp, lbl_8018F808); break;
    default:
        if (fn_8002C244(arg0, tmp) != 0) {
            sprintf(tmp, lbl_8018F81C);
        }
        break;
    }
    NuStrCat(buf, tmp);
    sprintf(tmp, lbl_8018F834, *(s32 *)(arg0 + 4));
    NuStrCat(buf, tmp);
    if (arg2 == 0) {
        show = 1;
    } else {
        show = 0;
        for (i = 0; i < arg2; i++) {
            if (arg3[i] == arg0[0]) {
                show = 1;
                break;
            }
        }
    }
    if (lbl_80407B8C > 0 && show != 0) {
        if (arg4 != 0) {
            fn_8001C00C(buf);
            fn_8001C00C(lbl_8018F83C);
            if (arg0[1] == 0) {
                fn_8001C00C(lbl_8018F844);
            }
        } else {
            fn_80009970(lbl_8018F3E0, 0xBD3)(buf);
        }
    }
    if (arg4 != 0) {
        fn_8002C240(arg0, arg4);
    }
}

typedef union {
    void *voidptr;
    u32 intaddr;
    u32 *u32ptr;
    struct nudlist_cmd_s *cmdptr;
    struct nudlist_node2_s *nodeptr;
} dl_variptr_t;
extern dl_variptr_t *lbl_8040ACF0;
struct nudlist_cmd_u8_s {
    u8 op;
    u8 len;
    u8 pad2[2];
    s32 arg;
};

struct nudlist_node2_s {
    u32 f0;
    struct nudlist_cmd_u8_s *cmds;
    struct nudlist_node2_s *next;
    u8 padC[8];
    u32 flags;
    u8 pad18[4];
    struct nudlist_mtlbuf_s *mtl;
    u16 count;
    u16 first;
};

struct nudlist_state2_s {
    u8 pad0[0x504];
    s32 f504;
    struct nudlist_node2_s *f508;
    u32 *f50c[8];
    s32 f52c;
};

s32 fn_80010C30(void)
{
    struct nudlist_state2_s *state = (struct nudlist_state2_s *)&lbl_801B0F88;
    dl_variptr_t *vp = lbl_8040ACF0;
    s32 count = 0;
    u32 *list;
    struct nudlist_node2_s *node;
    s32 ret;

    list = (u32 *)((vp->intaddr + 3) & ~3);
    vp->u32ptr = list;
    vp->intaddr = (u32)list + (state->f504 + 1) * 4;

    node = state->f508;
    while (node != NULL) {
        s32 zero = 0;
        if (node->mtl != NULL && (node->mtl->flags & 0x08000000)) {
            if (node->mtl->flags & 0x40000000) {
                struct nudlist_node2_s *copy;
                s32 n = 0;
                s32 i;

                copy = (struct nudlist_node2_s *)((vp->intaddr + 3) & ~3);
                vp->intaddr = (u32)copy + 0x24;
                copy->f0 = node->f0;
                copy->cmds = (struct nudlist_cmd_u8_s *)vp->voidptr;
                copy->mtl = node->mtl;
                copy->flags |= 0x40000000;

                for (i = 0; i < node->count; i++) {
                    struct fn_800127D8_outer *o = node->mtl->items[node->first + i];
                    if (o->f14 != o->f10) {
                        u8 *cmd;
                        struct fn_800127D8_inner *p;

                        if (o->info[8] == 0x80) {
                            *(struct nudlist_pair_s *)&copy->cmds[n] = *(struct nudlist_pair_s *)(o->info + 8);
                        } else {
                            *(struct nudlist_pair_s *)&copy->cmds[n] = *(struct nudlist_pair_s *)(o->info + 0x18);
                        }
                        n++;

                        cmd = (u8 *)o->f10;
                        while ((s32)cmd != o->f14) {
                            switch (cmd[1]) {
                            case 3:
                                *(struct nudlist_pair_s *)&copy->cmds[n] = *(struct nudlist_pair_s *)cmd;
                                n++;
                                cmd += 8;
                                break;
                            case 0:
                                cmd += 8;
                                break;
                            case 1:
                                cmd = *(u8 **)(cmd + 4);
                                break;
                            }
                        }

                        o->f14 = o->f10;
                        p = o->inner;
                        p->f8 = 0;
                        p->f14 = -1;
                        p->f20 = -1;
                        p->f24 = -1;
                        p->f26 = -1;
                        p->f28 = -1;
                        p->f1e = -1;
                    }
                }

                copy->cmds[n].len = 4;
                copy->cmds[n].arg = zero;
                copy->cmds[n].op = 0x84;
                n++;
                vp->intaddr += n * 8;
                list[count + 1] = (u32)copy;
                count++;
            }
        } else if (!(node->flags & 0x40000000)) {
            if (node->mtl == NULL || (node->mtl->flags & 0x60000000)) {
                list[count + 1] = (u32)node;
                count++;
                node->flags |= 0x40000000;
            }
        }
        node = node->next;
    }

    if (count != 0) {
        list[0] = count;
        state->f50c[state->f52c] = list;
        ret = state->f52c++;
    } else {
        ret = -1;
    }
    return ret;
}

struct Fn80010EF8Item {
    s32 key;
    u8 pad4[4];
    struct Fn80010EF8Item *next;
    u8 padC[0x18];
};

struct Fn80010EF8Scene {
    u8 pad0[0x60];
    s32 count;
    struct Fn80010EF8Item *items;
    u8 pad68[0xC];
    u32 flags;
};

struct Fn80010EF8Mgr {
    s32 count;
    struct Fn80010EF8Scene *scenes[0x140];
    s32 itemCount;
    struct Fn80010EF8Item *head;
    u8 pad50C[0x34];
    s32 mutex;
};

extern s32 lbl_80407D20;
extern char lbl_8018F3E0[];
extern char lbl_8018F50C[];
void fn_8000A86C(s32);

static inline void fn_80010EF8_insert(struct Fn80010EF8Item *item)
{
    struct Fn80010EF8Mgr *mgr = (struct Fn80010EF8Mgr *)&lbl_801B0F88;
    struct Fn80010EF8Item *cur = mgr->head;
    struct Fn80010EF8Item *prev = NULL;

    if (cur == NULL) {
        mgr->head = item;
        item->next = NULL;
    } else {
        while (cur != NULL && cur->key < item->key) {
            prev = cur;
            cur = cur->next;
        }
        if (prev == NULL) {
            item->next = mgr->head;
            mgr->head = item;
        } else {
            item->next = cur;
            prev->next = item;
        }
    }
    mgr->itemCount++;
}

void fn_80010EF8(struct Fn80010EF8Scene *arg0)
{
    struct Fn80010EF8Mgr *mgr = (struct Fn80010EF8Mgr *)&lbl_801B0F88;
    s32 i;

    fn_8000A834(mgr->mutex);
    if (mgr->count > 0xFF) {
        fn_80009948(lbl_8018F3E0, 0x76E)(lbl_8018F50C);
    }
    mgr->scenes[mgr->count++] = arg0;
    fn_8000F8A8((u8 *)arg0, 1);

    for (i = 0; i < arg0->count; i++) {
        if (lbl_80407D20 != 0) {
            arg0->items[i].key += lbl_80407D20 << 17;
        }
        fn_80010EF8_insert(&arg0->items[i]);
    }

    arg0->flags &= ~0x08000000;
    fn_8000A86C(mgr->mutex);
}
