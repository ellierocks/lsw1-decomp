#include "types.h"

#include "nu3dx/nuanim.h"

#include "lsw/nuanimtypes.h"
#include "lsw/nutrig.h"
#include "lsw/nujointtypes.h"
#include "lsw/nuanim.h"

struct nutimebarview_s {
    u32 unknown00;
    u32 vals[16][2];
    u32 start[16];
    u8 unknownC4[0xC0];
    s32 which[16];
    s32 arg[16];
    u8 active[16];
};

struct nuanimfilebuff_s {
    u32 addr;
};

extern f32 lbl_8040A318;

extern struct nutimebarview_s* lbl_8040A314;

extern u8 ObjectAnim[256];

extern s32 lbl_80407C18;

extern f32 fn_8002DE38(void);

extern u32 fn_8002DE18(void);

extern void fn_8002DE14(s32 a, struct nuanimfilebuff_s b);

extern struct nutimebarview_s* fn_800163F4(s32 a, struct nuanimfilebuff_s b, s32 c);

extern void* fn_8002163C(void* a, void* b);

extern f32 fn_8000B264(f32);

void fn_8001662C(f32 a);

static inline void buildBitCountTable(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 256; i++) {
        ObjectAnim[i] = 0;
        for (j = 0; j < 8; j++) {
            if ((i >> j) & 1) {
                ObjectAnim[i]++;
            }
        }
    }
    lbl_80407C18 = 1;
}

#define NUANIM_RELOC(p, off) ((p) != 0 ? (void*)((s32)(p) + (off)) : NULL)

struct nuani4hdr_s {
    s32 magic;
    u8 unknown04[6];
    u16 nframes;
};

extern char lbl_80190074[];

extern void (*NuErrorProlog(char* file, s32 line))();

struct nuanimkey2float_s {
    f32 time, reciprocal, value, tangent;
};

struct nuanimkey2packed_s {
    s16 value;
    s8 tangent;
    u8 time;
};

struct nuanimkey2wide_s {
    s16 value;
    s8 tangent;
    u8 unknown03;
    u16 time;
};

extern char lbl_8019017C[];

extern char str_NuAnimDataLoadBuff_OldFormatExpectedNew[];

extern void* NuMemAlloc(s32 size, char* file, s32 line);

extern void NuMemFree(void* p, char* file, s32 line);

extern void* memset();

extern s32 NuFileLoadBuffer(char* path, s32 addr, s32 size);

struct nuanimvariptr_s {
    s32 addr;
};

extern void* NuAnimBuffCreate(s32 max, s32* buf, struct nuanimvariptr_s end);

extern struct nuanimdata2_s* NuAnimData2FixPtrs(struct nuanimdata2_s* data, s32 off);

extern void (*NuWarningProlog(char* file, s32 line))();

void* NuAnimDataLoadBuff(void* path, s32* buf);

struct nuanimfilehdr_s {
    s32 version;
    s32 base;
    struct nuanimdata2_s* data;
};

void NuAnimCurve2SetApplyToJointTransLoc(NUANIMCURVE2 *curves, char *types, char flags, NUANIMTIME *time,
    NUJOINTDATA *joint, NUVEC *scale, NUVEC *parent, NUMTX *m, NUJOINTANIM *adjust, NUVEC *moved, NUVEC *located);

void NuAnimCurve2SetApplyBlendToJoint2TransLoc(NUANIMCURVE2 *curves, char *types, char curveflags, NUANIMTIME *time,
    NUANIMCURVE2 *curves2, char *types2, char curveflags2, NUANIMTIME *time2, float blend, NUJOINTDATA *joint,
    NUVEC *scale, NUVEC *parent, NUMTX *m, NUJOINTANIM *adjust, NUVEC *moved, NUVEC *moved2, NUVEC *located);

extern void fn_8000EB24(struct numtx_s* m, s32* ang);

extern void fn_8000EA94(struct numtx_s* m, struct nuvec_s* s);

extern void NuMtxSetIdentity(struct numtx_s* m);

float NuAnimCurveCalcVal2(NUANIMCURVE *curve, NUANIMTIME *time);

extern struct nuvec_s lbl_801B0ECC[];

extern void fn_8000EBC8(struct numtx_s*, struct numtx_s*, void*);

extern void NuVec4MtxTransformVU0x4(struct numtx_s*, struct nuvec_s*);

/* Forward declarations for retail .text order */
void fn_80016558(s32 a, struct nuanimfilebuff_s buf);

void fn_800165B4(struct nutimebarview_s* t, u32 i);

u32 fn_800165F8(struct nutimebarview_s* t, u32 i);

void fn_80016660(struct nutimebarview_s* t, u32 i, s32 arg);

u32 fn_800166C4(struct nutimebarview_s* t, u32 i);

void fn_80016944(struct nuanimdata_s* data, f32 time, struct nuanimtime_s* out);

void NuAnimData2CalcTime(struct nuanimdata2_s* data, struct nuanimtime_s* out, f32 time);

float NuAnimCurve2CalcValEx(NUANIMCURVE2 *curve, NUANIMTIME *time, NUANIMKEYTYPES type);

void NuAnimCurveSetApplyToMatrix(struct nuanimcurveset_s* cs, struct nuanimtime_s* time, struct numtx_s* mtx);

void NuAnimCurve2SetApplyToMatrix(struct nuanimcurve2_s* curves, char* flags, u32 mask, struct nuanimtime_s* time, struct numtx_s* mtx);

void* NuAnimInit(s32 max, s32* buf, struct nuanimvariptr_s* end);

struct nuanimdata_s* NuAnimDataCreate(s32 nchunks);

struct nuanimcurveset_s* NuAnimCurveSetCreate(s32 ncurves);

struct nuanimcurve_s* NuAnimCurveCreate(s32 numkeys);

void NuAnimCurveDestroy(struct nuanimcurve_s* c);

void* NuAnimData2LoadBuff(char* path, s32* buf, s32* end);

void* NuAnimData2LoadBuffEx(char* path, s32* buf, s32* end, s32* out);

struct nuanimdatachunk_s* NuAnimDataChunkCreate(s32 numnodes);

void fn_80016558(s32 a, struct nuanimfilebuff_s buf)
{
    fn_8002DE14(a, buf);
    lbl_8040A314 = fn_800163F4(a, buf, 0);
    fn_8001662C(1.0f);
}

/* Retail .rodata 0x8018FFD4..0x801901E4 (stripped/unmatched pool). */
static const u32 unk_8018FFD4[132] = {
    0x3F800000, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F,
    0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C,
    0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65,
    0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74,
    0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100,
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E7533, 0x642F6E67, 0x635F6F62, 0x6A2F2E2E,
    0x2F6E7561, 0x6E696D2E, 0x63000000, 0x7F7FFFFF, 0x4F62736F, 0x6C657465, 0x202D2064, 0x6F206E6F,
    0x74207573, 0x65212121, 0, 0x4E75416E, 0x696D4C6F, 0x6164203A, 0x20466169, 0x6C656420,
    0x746F206F, 0x70656E20, 0x616E696D, 0x6174696F, 0x6E206669, 0x6C652025, 0x73210000, 0x436F756C,
    0x64206E6F, 0x74207265, 0x61642066, 0x726F6D20, 0x3C25733E, 0x2C206569, 0x74686572, 0x2066696C,
    0x65206973, 0x206E6F74, 0x20746865, 0x7265206F, 0x72207468, 0x65206275, 0x66666572, 0x206D6179,
    0x20626520, 0x66756C6C, 0, 0x4E75416E, 0x696D4461, 0x74614C6F, 0x61644275, 0x66663A20,
    0x49732069, 0x6E206E65, 0x7720666F, 0x726D6174, 0x2C206578, 0x70656374, 0x696E6720, 0x6F6C6420,
    0x666F726D, 0x61742E00, 0x2A2A2A2A, 0x2A2A2A2A, 0x204D4953, 0x53494E47, 0x20414E49, 0x4D415449,
    0x4F4E2025, 0x73202A2A, 0x2A2A2A2A, 0x2A2A2A2A, 0x2A0A0000, 0x4E75416E, 0x696D4461, 0x74614C6F,
    0x61644275, 0x66663A20, 0x49732069, 0x6E206F6C, 0x6420666F, 0x726D6174, 0x2C206578, 0x70656374,
    0x696E6720, 0x6E657720, 0x666F726D, 0x61742E00,
};

void fn_800165B4(struct nutimebarview_s* t, u32 i)
{
    if (t == NULL) {
        t = lbl_8040A314;
    }
    i &= 0xF;
    t->which[i] ^= 1;
    t->vals[i][t->which[i] ? 0 : 1] = 0;
}

u32 fn_800165F8(struct nutimebarview_s* t, u32 i)
{
    if (t == NULL) {
        t = lbl_8040A314;
    }
    i &= 0xF;
    return t->vals[i][t->which[i]];
}

void fn_8001662C(f32 a)
{
    lbl_8040A318 = a * fn_8002DE38();
}

void fn_80016660(struct nutimebarview_s* t, u32 i, s32 arg)
{
    struct nutimebarview_s* tb;
    if (t == NULL) tb = lbl_8040A314; else tb = t;
    i &= 0xF;
    tb->start[i] = fn_8002DE18();
    tb->arg[i] = arg;
    tb->active[i] = 1;
}

u32 fn_800166C4(struct nutimebarview_s* t, u32 i)
{
    struct nutimebarview_s* tb;
    u32 d;

    if (t == NULL) tb = lbl_8040A314; else tb = t;
    if (tb->active[i] != 0) {
        tb->active[i] = 0;
        d = fn_8002DE18();
        i &= 0xF;
        d -= tb->start[(u16)i];
        if (d > 0xFFFF) {
            d += 0xFFFF;
        }
        tb->vals[i][1 - tb->which[i]] += d;
        return tb->vals[i][1 - tb->which[i]];
    }
    return 0;
}

struct nuanimdata2_s* NuAnimData2FixPtrs(struct nuanimdata2_s* data, s32 off)
{
    struct nuanimdata2_s* d;
    s32 i;
    s32 n;

    if (lbl_80407C18 == 0) {
        buildBitCountTable();
    }
    d = NUANIM_RELOC(data, off);
    if (d != NULL) {
        if (*(s32*)d == 0x414E4934) {
            fn_8002163C(d, d);
        } else {
            d->curves = NUANIM_RELOC(d->curves, off);
            d->curveflags = NUANIM_RELOC(d->curveflags, off);
            d->curvesetflags = NUANIM_RELOC(d->curvesetflags, off);
            n = d->nnodes * d->ncurves;
            for (i = 0; i < n; i++) {
                if (d->curveflags[i] != 0) {
                    struct nuanimcurve2_s* c = &d->curves[i];
                    struct nuanimcurvedata_s* cd;
                    cd = NUANIM_RELOC(c->data.curvedata, off);
                    c->data.curvedata = cd;
                    cd->mask = NUANIM_RELOC(cd->mask, off);
                    c->data.curvedata->key_ixs = NUANIM_RELOC(c->data.curvedata->key_ixs, off);
                    c->data.curvedata->key_array = NUANIM_RELOC(c->data.curvedata->key_array, off);
                }
            }
        }
    }
    return d;
}

void fn_80016944(struct nuanimdata_s* data, f32 time, struct nuanimtime_s* out)
{
    s32 tmp;
    s32 byte;

    if (time >= data->time) {
        if (data->time == 1.0f) {
            out->time = 1.0f;
            out->chunk = 0;
            out->time_byte = 0;
            out->time_mask = 1;
            return;
        }
        out->time = data->time - 0.01f;
    } else if (time < 1.0f) {
        out->time = 1.0f;
    } else {
        out->time = time;
    }
    out->chunk = ((s32)out->time - 1) >> 5;
    if (out->chunk >= data->nchunks) {
        out->chunk = data->nchunks - 1;
    }
    out->time_offset = out->time - (f32)(out->chunk * 32);
    tmp = (s32)fn_8000B264(out->time_offset) - 1;
    out->unk14 = tmp;
    byte = tmp / 8;
    out->time_byte = (u8)byte;
    out->time_mask = (u8)((1 << (tmp - byte * 8 + 1)) - 1);
}

void NuAnimData2CalcTime(struct nuanimdata2_s* data, struct nuanimtime_s* out, f32 time)
{
    s32 tmp;
    s32 byte;

    if (*(s32*)data == 0x414E4934) {
        if (time < 1.0f) {
            out->time = 1.0f;
        } else {
            u32 n = ((struct nuani4hdr_s*)data)->nframes;
            if (time >= (f32)(s32)n) {
                out->time = (f32)n - 0.01f;
            } else {
                out->time = time;
            }
        }
        return;
    }
    if (time >= data->endframe) {
        if (data->endframe == 1.0f) {
            out->time = 1.0f;
            out->chunk = 0;
            out->time_byte = 0;
            out->time_mask = 1;
            return;
        }
        out->time = data->endframe - 0.01f;
    } else if (time < 1.0f) {
        out->time = 1.0f;
    } else {
        out->time = time;
    }
    out->chunk = ((s32)out->time - 1) >> 5;
    if (out->chunk >= data->nchunks) {
        out->chunk = data->nchunks - 1;
    }
    out->time_offset = out->time - (f32)(out->chunk * 32);
    tmp = (s32)fn_8000B264(out->time_offset) - 1;
    out->unk14 = tmp;
    byte = tmp / 8;
    out->time_byte = (u8)byte;
    out->time_mask = (u8)((1 << (tmp - byte * 8 + 1)) - 1);
}

extern unsigned char BitCountTable[256] asm("ObjectAnim");

float NuAnimCurveCalcVal2(NUANIMCURVE *curve, NUANIMTIME *time) {
    unsigned char *mask = (unsigned char *)&curve->mask;
    int count = 0;
    NUANIMKEY *left;
    NUANIMKEY *right;
    float result;
    float t;
    float span;
    float a;
    float b;
    float delta;

    switch (time->time_byte) {
    case 0:
        count = BitCountTable[mask[3] & time->time_mask];
        break;
    case 1:
        count = BitCountTable[mask[3]];
        count += BitCountTable[mask[2] & time->time_mask];
        break;
    case 2:
        count = BitCountTable[mask[3]];
        count += BitCountTable[mask[2]];
        count += BitCountTable[mask[1] & time->time_mask];
        break;
    case 3:
        count = BitCountTable[mask[3]];
        count += BitCountTable[mask[2]];
        count += BitCountTable[mask[1]];
        count += BitCountTable[mask[0] & time->time_mask];
        break;
    }

    right = &curve->animkeys[count];
    left = right - 1;

    if (curve->flags & CURVE_STEP) {
        if ((curve->flags & CURVE_NEAREST) && count - 1 < curve->numkeys) {
            if (time->time - left->time > left[1].time - time->time) {
                result = left[1].val;
            } else {
                result = left->val;
            }
        } else {
            result = left->val;
        }
    } else {

        t = (time->time - left->time) * left->dtime;
        span = right->time - left->time;
        a = left->grad * span;
        b = right->grad * span;
        delta = left->val - right->val;
        result = t * (2.0f * delta + a + b) + (-3.0f * delta) - 2.0f * a - b;
        result = t * (t * result + a) + left->val;
    }
    return result;
}

#define FILE_NAME lbl_80190074

extern ErrorFunction *NuErrorProlog_(char *file, int line) asm("NuErrorProlog");
extern float NuFloor(float x) asm("fn_8000B264");

float NuAnimCurve2CalcValEx(NUANIMCURVE2 *curve, NUANIMTIME *time, NUANIMKEYTYPES type) {
    NUANIMCURVEDATA *data;
    unsigned char *mask;
    int count = 0;
    float result;
    int first;

    data = curve->curvedata;
    mask = (unsigned char *)&data->mask[time->chunk];

    if (type == NUANIMKEYTYPE_BOOLEAN) {
        int bit = (int)NuFloor(time->time_offset) - 1;

        return *(unsigned int *)mask >> bit & 1;
    }

    switch (time->time_byte) {
    case 0:
        count = BitCountTable[mask[3] & time->time_mask];
        break;
    case 1:
        count = BitCountTable[mask[3]];
        count += BitCountTable[mask[2] & time->time_mask];
        break;
    case 2:
        count = BitCountTable[mask[3]];
        count += BitCountTable[mask[2]];
        count += BitCountTable[mask[1] & time->time_mask];
        break;
    case 3:
        count = BitCountTable[mask[3]];
        count += BitCountTable[mask[2]];
        count += BitCountTable[mask[1]];
        count += BitCountTable[mask[0] & time->time_mask];
        break;
    }
    first = curve->curvedata->key_ixs[time->chunk];
    switch (type) {
    case NUANIMKEYTYPE_NONE:
        NuErrorProlog_(FILE_NAME, 1477)("NuAnimCurve2CalcVal: should have already evaluated NUANIMKEYTYPE_NONE");
        break;
    case NUANIMKEYTYPE_BIG: {
        NUANIMKEYBIG *left = (NUANIMKEYBIG *)curve->curvedata->key_array + (first + count - 1);
        NUANIMKEYBIG *right = left + 1;
        float t;
        float span;
        float a;
        float b;

        t = (time->time - left->time) * left->dtime;
        span = right->time - left->time;
        a = left->grad * span;
        b = right->grad * span;
        result = t * (t * (t * (2.0f * (left->val - right->val) + a + b) + -3.0f * (left->val - right->val) - 2.0f * a - b) + a) + left->val;
        return result;
    }
    case NUANIMKEYTYPE_LONG: {
        NuLongKeyArray *packed = curve->curvedata->key_array;
        NUANIMKEYLONG *left = &packed->keys[first + count];
        NUANIMKEYLONG *right = left + 1;
        float gradient = packed->gradient;
        float value = packed->value;
        float offset = packed->offset;
        float now = time->time - 1.0f;
        float t0 = (float)left->time;
        float t1 = (float)right->time;
        float span = t1 - t0;
        float a = left->grad * gradient * span;
        float b = right->grad * gradient * span;
        float start = left->val * value + offset;
        float end = right->val * value + offset;
        float t = (now - t0) * (1.0f / span);

        return t * (t * (t * (2.0f * (start - end) + a + b) - 3.0f * (start - end) - 2.0f * a - b) + a) + start;
    }
    case NUANIMKEYTYPE_SCALED: {
        NuScaledKeyArray *packed = curve->curvedata->key_array;
        NUANIMKEYSMALL *left = &packed->keys[first + count - 1];
        NUANIMKEYSMALL *right = left + 1;
        float gradient = packed->gradient;
        float value = packed->value;
        float offset = packed->offset;
        float scale = packed->scale;
        float t0 = (float)left->time * scale;
        float t1 = (float)right->time * scale;
        float span;
        float start;
        float t;
        float a;
        float end;
        float b;
        float part;

        if (t1 == t0) {
            t1 = t0 + 1.0f;
        }
        span = t1 - t0;
        part = 1.0f / span;
        a = left->grad * gradient * span;
        b = right->grad * gradient * span;
        start = left->val * value + offset;
        end = right->val * value + offset;
        t = ((time->time - 1.0f) - t0) * part;
        return t * (t * (t * (2.0f * (start - end) + a + b) - 3.0f * (start - end) - 2.0f * a - b) + a) + start;
    }
    case NUANIMKEYTYPE_SMALL: {
        NUANIMKEYSMALL *left = &((NuSmallKeyArray *)curve->curvedata->key_array)->keys[first + count - 1];
        NUANIMKEYSMALL *right = left + 1;
        float t0 = (float)left->time;
        float span = (float)right->time - t0;
        float part;
        float gradient;
        float value;
        float a;
        float b;
        float start;
        float end;
        float t;

        if (span == 0.0f) {
            part = 0.0f;
        } else {
            part = 1.0f / span;
        }
        gradient = ((NuSmallKeyArray *)curve->curvedata->key_array)->gradient;
        value = ((NuSmallKeyArray *)curve->curvedata->key_array)->value;
        a = left->grad * gradient * span;
        b = right->grad * gradient * span;
        start = left->val * value;
        end = right->val * value;
        t = ((time->time - 1.0f) - t0) * part;

        return t * (t * (t * (2.0f * (start - end) + a + b) - 3.0f * (start - end) - 2.0f * a - b) + a) + start;
    }
    case NUANIMKEYTYPE_INTEGER:
        {
            NUANIMKEYINTEGER *key = (NUANIMKEYINTEGER *)curve->curvedata->key_array + (first + count - 1);

            return key->val;
        }
    case NUANIMKEYTYPE_BOOLEAN:
        NuErrorProlog_(FILE_NAME, 1635)("NuAnimCurve2CalcVal: should have already evaluated NUANIMKEYTYPE_BOOLEAN");
        break;
    }
    return 0.0f;
}

/* Retail .rodata 0x801902D0..0x801902E4 (stripped pool). */
static const u32 unk_801902D0[5] = {
    0x3F800000, 0x40490FDB, 0x40C90FDB, 0, 0x4622F983,
};

#define TO_ANGLES(to, from) { \
    (to).x = (from).x * RADIANS_TO_ANGLE; \
    (to).y = (from).y * RADIANS_TO_ANGLE; \
    (to).z = (from).z * RADIANS_TO_ANGLE; \
}
#define LIMIT_ANGLE(angle, low, high) { \
    (angle) &= NU_ANGLE_MASK; \
    if ((angle) >= NU_HALF_TURN) { \
        (angle) -= NU_TURN; \
    } \
    if ((angle) > (high)) { \
        (angle) = (high); \
    } else if ((angle) < (low)) { \
        (angle) = (low); \
    } \
}
#define JOINT_ANGLES(to, from, adjust, flags) { \
    if ((flags) & ADD_ROTATION) { \
        (from).x += (adjust)->rx; \
        (from).y += (adjust)->ry; \
        (from).z += (adjust)->rz; \
        TO_ANGLES(to, from); \
        if ((flags) & LIMIT_X) { \
            LIMIT_ANGLE((to).x, (adjust)->min_rx, (adjust)->max_rx); \
        } \
        if ((flags) & LIMIT_Y) { \
            LIMIT_ANGLE((to).y, (adjust)->min_ry, (adjust)->max_ry); \
        } \
        if ((flags) & LIMIT_Z) { \
            LIMIT_ANGLE((to).z, (adjust)->min_rz, (adjust)->max_rz); \
        } \
    } else { \
        TO_ANGLES(to, from); \
    } \
}
#define PI 3.1415927f
#define INVERSE_SCALE(inverse, scale) { \
    if ((scale)->x == 0.0f || (scale)->y == 0.0f || (scale)->z == 0.0f) { \
        (inverse).x = 0.0f; \
        (inverse).y = 0.0f; \
        (inverse).z = 0.0f; \
    } else { \
        (inverse).x = 1.0f / (scale)->x; \
        (inverse).y = 1.0f / (scale)->y; \
        (inverse).z = 1.0f / (scale)->z; \
    } \
}
#define CHANNEL_(curves, types, time, i) \
    ((types)[i] == NUANIMKEYTYPE_NONE ? (curves)[i].constant : (NuAnimCurve2CalcValEx_(&(curves)[i], (time), (types)[i])))

extern void NuVecSub_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecSub");
extern void NuVecMtxRotate_(NUVEC *out, NUVEC *v, NUMTX *m) asm("NuVecMtxRotate");
extern void NuMtxTranslate_(NUMTX *m, NUVEC *t) asm("NuMtxTranslate");
extern void NuMtxPreTranslate_(NUMTX *m, NUVEC *t) asm("NuMtxPreTranslate");
extern float NuAnimCurve2CalcValEx_(NUANIMCURVE2 *curve, NUANIMTIME *time,
    NUANIMKEYTYPES type) asm("NuAnimCurve2CalcValEx");
extern void NuMtxScaleVU0(NUMTX *m, NUVEC *scale) asm("NuVec4MtxTransformVU0x4");
extern void NuMtxPreScaleVU0(NUMTX *m, NUVEC *scale) asm("fn_8000EA94");
extern void NuMtxMulRVU0(NUMTX *out, NUMTX *a, NUMTX *b) asm("fn_8000EBC8");
extern void NuMtxSetIdentity_(NUMTX *m) asm("NuMtxSetIdentity");
extern void NuMtxSetRotateXYZVU0(NUMTX *m, NUIVEC *angles) asm("fn_8000EB24");
extern NUVEC nuvec_zero asm("lbl_801B0ECC");

static inline void flipZ(NUMTX *m) {
    m->_02 = -m->_02;
    m->_12 = -m->_12;
    m->_20 = -m->_20;
    m->_21 = -m->_21;
    m->_23 = -m->_23;
    m->_32 = -m->_32;
}

void NuAnimCurve2SetApplyBlendToJoint2TransLoc(NUANIMCURVE2 *curves, char *types, char curveflags, NUANIMTIME *time,
    NUANIMCURVE2 *curves2, char *types2,
    char curveflags2, NUANIMTIME *time2, float blend, NUJOINTDATA *joint, NUVEC *scale, NUVEC *parent, NUMTX *m, NUJOINTANIM *adjust, NUVEC *moved,
    NUVEC *moved2, NUVEC *located) {
    NUVEC offset;
    NUIVEC angles;
    NUVEC rotation;
    float rot_a[3];
    float rot_b[3];
    float scale_a[3];
    float scale_b[3];
    NUVEC pos;
    float *position;
    float *out;
    float *out2;
    int i;
    float a;
    float b;
    float weight = 1.0f - blend;
    char extra;

    if (moved) {
        *moved = nuvec_zero;
    }
    if (moved2) {
        *moved2 = nuvec_zero;
    }
    if (located) {
        *located = nuvec_zero;
    }
    if (adjust) {
        extra = adjust->flags;
    } else {
        extra = 0;
    }

    if ((curveflags & CURVE_ROTATE) || (curveflags2 & CURVE_ROTATE) || (extra & ADD_ROTATION)) {
        for (i = NUANIM_X_ROTATION; i <= NUANIM_Z_ROTATION; i++) {
            rot_a[i - NUANIM_X_ROTATION] = CHANNEL_(curves, types, time, i);
            rot_b[i - NUANIM_X_ROTATION] = CHANNEL_(curves2, types2, time2, i);
        }

        rot_a[0] -= (rot_a[0] - rot_b[0] > PI) * (2.0f * PI);
        rot_b[0] -= (rot_b[0] - rot_a[0] > PI) * (2.0f * PI);
        rot_a[1] -= (rot_a[1] - rot_b[1] > PI) * (2.0f * PI);
        rot_b[1] -= (rot_b[1] - rot_a[1] > PI) * (2.0f * PI);
        rot_a[2] -= (rot_a[2] - rot_b[2] > PI) * (2.0f * PI);
        rot_b[2] -= (rot_b[2] - rot_a[2] > PI) * (2.0f * PI);
        rotation.x = rot_a[0] * weight + rot_b[0] * blend;
        rotation.y = rot_a[1] * weight + rot_b[1] * blend;
        rotation.z = rot_a[2] * weight + rot_b[2] * blend;
        JOINT_ANGLES(angles, rotation, adjust, extra);
        NuMtxSetRotateXYZVU0(m, &angles);
    } else {
        NuMtxSetIdentity_(m);
    }

    if ((curveflags & CURVE_ORIENT) || (curveflags2 & CURVE_ORIENT)) {
        NuMtxMulRVU0(m, m, &joint->orient);
    }

    if ((curveflags & CURVE_SCALE) || (curveflags2 & CURVE_SCALE) || (extra & ADD_SCALE)) {
        for (i = NUANIM_X_SCALE; i <= NUANIM_Z_SCALE; i++) {
            scale_a[i - NUANIM_X_SCALE] = CHANNEL_(curves, types, time, i);
            scale_b[i - NUANIM_X_SCALE] = CHANNEL_(curves2, types2, time2, i);
        }
        scale->x = scale_a[0] * weight + scale_b[0] * blend;
        scale->y = scale_a[1] * weight + scale_b[1] * blend;
        scale->z = scale_a[2] * weight + scale_b[2] * blend;
        if (extra & ADD_SCALE) {
            scale->x += adjust->sx;
            scale->y += adjust->sy;
            scale->z += adjust->sz;
        }
        NuMtxPreScaleVU0(m, scale);
        scale->x *= parent->x;
        scale->y *= parent->y;
        scale->z *= parent->z;
    } else {
        *scale = *parent;
    }

    if ((curveflags | curveflags2) & CURVE_COMPENSATE) {
        NUVEC inverse;

        INVERSE_SCALE(inverse, parent);
        NuMtxScaleVU0(m, &inverse);
        scale->x *= inverse.x;
        scale->y *= inverse.y;
        scale->z *= inverse.z;
    }

    out2 = &moved2->x;
    out = &moved->x;
    position = &pos.x;
    for (i = 0; i <= 2; i++) {
        a = CHANNEL_(curves, types, time, i);
        b = CHANNEL_(curves2, types2, time2, i);
        if (moved) {
            if (i == 2) {
                *out = -a;
            } else {
                *out = a;
            }
        }
        if (moved2) {
            if (i == 2) {
                *out2 = -b;
            } else {
                *out2 = b;
            }
        }
        *position = weight * a + blend * b;
        out2++;
        out++;
        position++;
    }

    if (extra & ADD_POSITION) {
        pos.x += adjust->tx;
        pos.y += adjust->ty;
        pos.z += adjust->tz;
    }
    NuMtxTranslate_(m, &pos);

    if (joint->flags & BONE_LOCATOR) {
        NuMtxPreTranslate_(m, &joint->locator_offset);
        offset.x = -joint->locator_offset.x;
        offset.y = -joint->locator_offset.y;
        offset.z = -joint->locator_offset.z;
        NuMtxTranslate_(m, &offset);
        if (located) {
            NuVecMtxRotate_(located, &joint->locator_offset, m);
            NuVecSub_(located, located, &joint->locator_offset);
            located->z *= -1.0f;
        }
    }
    flipZ(m);
}

/* Retail .rodata 0x801902F8..0x80190304 (stripped pool). */
static const u32 unk_801902F8[3] = {
    0, 0x4622F983, 0x3F800000,
};

void NuAnimCurve2SetApplyToJointTransLoc(NUANIMCURVE2 *curves, char *types, char flags, NUANIMTIME *time,
    NUJOINTDATA *joint, NUVEC *scale,
    NUVEC *parent, NUMTX *m, NUJOINTANIM *adjust, NUVEC *moved, NUVEC *located) {
    NUVEC pos;
    NUVEC rotation;
    NUVEC offset;
    NUIVEC angles;
    char extra;

    if (moved) {
        *moved = nuvec_zero;
    }
    if (located) {
        *located = nuvec_zero;
    }
    if (adjust) {
        extra = adjust->flags;
    } else {
        extra = 0;
    }

    if ((flags & CURVE_ROTATE) || (extra & ADD_ROTATION)) {
        if (flags & CURVE_ROTATE) {
            rotation.x = CHANNEL_(curves, types, time, NUANIM_X_ROTATION);
            rotation.y = CHANNEL_(curves, types, time, NUANIM_Y_ROTATION);
            rotation.z = CHANNEL_(curves, types, time, NUANIM_Z_ROTATION);
        } else {
            rotation.x = rotation.y = rotation.z = 0.0f;
        }
        JOINT_ANGLES(angles, rotation, adjust, extra);
        NuMtxSetRotateXYZVU0(m, &angles);
    } else {
        NuMtxSetIdentity_(m);
    }

    if (flags & CURVE_ORIENT) {
        NuMtxMulRVU0(m, m, &joint->orient);
    }

    if ((flags & CURVE_SCALE) || (extra & ADD_SCALE)) {
        if (flags & CURVE_SCALE) {
            scale->x = CHANNEL_(curves, types, time, NUANIM_X_SCALE);
            scale->y = CHANNEL_(curves, types, time, NUANIM_Y_SCALE);
            scale->z = CHANNEL_(curves, types, time, NUANIM_Z_SCALE);
        } else {
            scale->x = scale->y = scale->z = 0.0f;
        }
        if (extra & ADD_SCALE) {
            scale->x += adjust->sx;
            scale->y += adjust->sy;
            scale->z += adjust->sz;
        }
        NuMtxPreScaleVU0(m, scale);
        scale->x *= parent->x;
        scale->y *= parent->y;
        scale->z *= parent->z;
    } else {
        *scale = *parent;
    }

    if ((flags & CURVE_COMPENSATE) && parent) {
        NUVEC inverse;

        INVERSE_SCALE(inverse, parent);
        NuMtxScaleVU0(m, &inverse);
        scale->x *= inverse.x;
        scale->y *= inverse.y;
        scale->z *= inverse.z;
    }

    pos.x = CHANNEL_(curves, types, time, NUANIM_X_TRANSLATION);
    pos.y = CHANNEL_(curves, types, time, NUANIM_Y_TRANSLATION);
    pos.z = CHANNEL_(curves, types, time, NUANIM_Z_TRANSLATION);
    if (moved) {
        moved->x = pos.x;
        moved->y = pos.y;
        moved->z = -pos.z;
    }

    if (extra & ADD_POSITION) {
        pos.x += adjust->tx;
        pos.y += adjust->ty;
        pos.z += adjust->tz;
    }
    NuMtxTranslate_(m, &pos);

    if (joint->flags & BONE_LOCATOR) {
        NuMtxPreTranslate_(m, &joint->locator_offset);
        offset.x = -joint->locator_offset.x;
        offset.y = -joint->locator_offset.y;
        offset.z = -joint->locator_offset.z;
        NuMtxTranslate_(m, &offset);
        if (located) {
            NuVecMtxRotate_(located, &joint->locator_offset, m);
            NuVecSub_(located, located, &joint->locator_offset);
            located->z *= -1.0f;
        }
    }
    flipZ(m);
}

/* Retail .rodata 0x80190310..0x80190314 (stripped pool). */
static const u32 unk_80190310[1] __attribute__((section(".rodata"))) = {
    0x4622F983,
};

void NuAnimCurveSetApplyToMatrix(struct nuanimcurveset_s* cs, struct nuanimtime_s* time, struct numtx_s* mtx)
{
    struct nuvec_s t;
    struct nuvec_s r;
    s32 ang[3];
    struct nuvec_s s;

    if (cs->flags & 1) {
        if (cs->set[3]) {
            r.x = NuAnimCurveCalcVal2(cs->set[3], time);
        } else {
            r.x = cs->constants[3];
        }
        if (cs->set[4]) {
            r.y = NuAnimCurveCalcVal2(cs->set[4], time);
        } else {
            r.y = cs->constants[4];
        }
        if (cs->set[5]) {
            r.z = NuAnimCurveCalcVal2(cs->set[5], time);
        } else {
            r.z = cs->constants[5];
        }
        ang[0] = (s32)(r.x * 10430.378f);
        ang[1] = (s32)(r.y * 10430.378f);
        ang[2] = (s32)(r.z * 10430.378f);
        fn_8000EB24(mtx, ang);
    } else {
        NuMtxSetIdentity(mtx);
    }
    if (cs->flags & 8) {
        if (cs->set[6]) {
            s.x = NuAnimCurveCalcVal2(cs->set[6], time);
        } else {
            s.x = cs->constants[6];
        }
        if (cs->set[7]) {
            s.y = NuAnimCurveCalcVal2(cs->set[7], time);
        } else {
            s.y = cs->constants[7];
        }
        if (cs->set[8]) {
            s.z = NuAnimCurveCalcVal2(cs->set[8], time);
        } else {
            s.z = cs->constants[8];
        }
        fn_8000EA94(mtx, &s);
    }
    if (cs->set[0]) {
        t.x = NuAnimCurveCalcVal2(cs->set[0], time);
    } else {
        t.x = cs->constants[0];
    }
    if (cs->set[1]) {
        t.y = NuAnimCurveCalcVal2(cs->set[1], time);
    } else {
        t.y = cs->constants[1];
    }
    if (cs->set[2]) {
        t.z = NuAnimCurveCalcVal2(cs->set[2], time);
    } else {
        t.z = cs->constants[2];
    }
    NuMtxTranslate(mtx, &t);
    mtx->_02 = -mtx->_02;
    mtx->_12 = -mtx->_12;
    mtx->_20 = -mtx->_20;
    mtx->_21 = -mtx->_21;
    mtx->_23 = -mtx->_23;
    mtx->_32 = -mtx->_32;
}

void NuAnimCurve2SetApplyToMatrix(struct nuanimcurve2_s* curves, char* flags, u32 mask, struct nuanimtime_s* time,
                                  struct numtx_s* mtx)
{
    struct nuvec_s t;
    struct nuvec_s r;
    s32 ang[3];
    struct nuvec_s s;

    if (mask & 1) {
        r.x = flags[3] == 0 ? curves[3].data.constant : NuAnimCurve2CalcValEx(&curves[3], time, flags[3]);
        r.y = flags[4] == 0 ? curves[4].data.constant : NuAnimCurve2CalcValEx(&curves[4], time, flags[4]);
        r.z = flags[5] == 0 ? curves[5].data.constant : NuAnimCurve2CalcValEx(&curves[5], time, flags[5]);
        ang[0] = (s32)(r.x * 10430.378f);
        ang[1] = (s32)(r.y * 10430.378f);
        ang[2] = (s32)(r.z * 10430.378f);
        fn_8000EB24(mtx, ang);
    } else {
        NuMtxSetIdentity(mtx);
    }
    if (mask & 8) {
        s.x = flags[6] == 0 ? curves[6].data.constant : NuAnimCurve2CalcValEx(&curves[6], time, flags[6]);
        s.y = flags[7] == 0 ? curves[7].data.constant : NuAnimCurve2CalcValEx(&curves[7], time, flags[7]);
        s.z = flags[8] == 0 ? curves[8].data.constant : NuAnimCurve2CalcValEx(&curves[8], time, flags[8]);
        fn_8000EA94(mtx, &s);
    }
    t.x = flags[0] == 0 ? curves[0].data.constant : NuAnimCurve2CalcValEx(&curves[0], time, flags[0]);
    t.y = flags[1] == 0 ? curves[1].data.constant : NuAnimCurve2CalcValEx(&curves[1], time, flags[1]);
    t.z = flags[2] == 0 ? curves[2].data.constant : NuAnimCurve2CalcValEx(&curves[2], time, flags[2]);
    NuMtxTranslate(mtx, &t);
    mtx->_02 = -mtx->_02;
    mtx->_12 = -mtx->_12;
    mtx->_20 = -mtx->_20;
    mtx->_21 = -mtx->_21;
    mtx->_23 = -mtx->_23;
    mtx->_32 = -mtx->_32;
}

/* Retail .rodata 0x80190320..0x80190328 (stripped tail). */
static const u32 unk_80190320[2] __attribute__((section(".rodata"), aligned(8))) = {
    0x43300000, 0x80000000,
};

void* NuAnimInit(s32 max, s32* buf, struct nuanimvariptr_s* end)
{
    struct nuanimvariptr_s e = *end;
    s32 i;
    s32 j;

    for (i = 0; i < 256; i++) {
        ObjectAnim[i] = 0;
        for (j = 0; j < 8; j++) {
            if ((i >> j) & 1) {
                ObjectAnim[i]++;
            }
        }
    }
    lbl_80407C18 = 1;
    return NuAnimBuffCreate(max, buf, e);
}

struct nuanimdata_s* NuAnimDataCreate(s32 nchunks)
{
    struct nuanimdata_s* d;
    s32 size;

    size = nchunks * 4 + 0x10;
    d = NuMemAlloc(size, lbl_80190074, 0x321);
    memset(d, 0, size);
    d->nchunks = nchunks;
    d->chunks = (struct nuanimdatachunk_s**)(d + 1);
    return d;
}

struct nuanimcurveset_s* NuAnimCurveSetCreate(s32 ncurves)
{
    struct nuanimcurveset_s* cs;
    s32 size;

    cs = NULL;
    if (ncurves != 0) {
        cs = NuMemAlloc(0x10, lbl_80190074, 0x6A2);
        size = ncurves * 4;
        memset(cs, 0, 0x10);
        cs->ncurves = ncurves;
        cs->set = NuMemAlloc(size, lbl_80190074, 0x6A9);
        memset(cs->set, 0, size);
        cs->constants = NuMemAlloc(size, lbl_80190074, 0x6AE);
        memset(cs->constants, 0, size);
    }
    return cs;
}

struct nuanimcurve_s* NuAnimCurveCreate(s32 numkeys)
{
    struct nuanimcurve_s* c;
    s32 size;

    size = numkeys * 0x10;
    c = NuMemAlloc(0x10, lbl_80190074, 0x536);
    memset(c, 0, 0x10);
    c->numkeys = numkeys;
    c->animkeys = NuMemAlloc(size, lbl_80190074, 0x53A);
    memset(c->animkeys, 0, size);
    return c;
}

void NuAnimCurveDestroy(struct nuanimcurve_s* c)
{
    if (c->animkeys != NULL) {
        NuMemFree(c->animkeys, lbl_80190074, 0x544);
    }
    NuMemFree(c, lbl_80190074, 0x545);
}

void* NuAnimData2LoadBuff(char* path, s32* buf, s32* end)
{
    s32 out;

    return NuAnimData2LoadBuffEx(path, buf, end, &out);
}

void* NuAnimData2LoadBuffEx(char* path, s32* buf, s32* end, s32* out)
{
    s32 n;

    *buf = (*buf + 0xF) & ~0xF;
    n = NuFileLoadBuffer(path, *buf, *end - *buf);
    if (n == 0) {
        NuWarningProlog(lbl_80190074, 0x3E5)(lbl_8019017C, path);
        return NULL;
    }
    *out = *buf;
    *buf += n;
    return NuAnimDataLoadBuff((void*)n, out);
}

void* NuAnimDataLoadBuff(void* size, s32* buf)
{
    struct nuanimfilehdr_s* hdr;
    s32 version;

    hdr = (struct nuanimfilehdr_s*)*buf;
    version = hdr->version;
    if ((u32)(version - 0x414E4933) <= 1) {
        fn_8002163C(hdr, hdr);
        return hdr;
    }
    if (version != 2) {
        NuErrorProlog(lbl_80190074, 0x411)(str_NuAnimDataLoadBuff_OldFormatExpectedNew);
    }
    ((struct nuanimfilehdr_s*)*buf)->version = (s32)size;
    ((struct nuanimfilehdr_s*)*buf)->data = NuAnimData2FixPtrs(((struct nuanimfilehdr_s*)*buf)->data,
                                                        *buf - ((struct nuanimfilehdr_s*)*buf)->base);
    ((struct nuanimfilehdr_s*)*buf)->base = *buf;
    return ((struct nuanimfilehdr_s*)*buf)->data;
}

extern void NuAnimCurve2SetApplyToJointTransLoc_(NUANIMCURVE2 *curves, char *types, char flags, NUANIMTIME *time,
    NUJOINTDATA *joint, NUVEC *scale, NUVEC *parent, NUMTX *m, NUJOINTANIM *adjust, NUVEC *moved,
    NUVEC *located) asm("NuAnimCurve2SetApplyToJointTransLoc");

void NuAnimCurve2SetApplyToJoint(NUANIMCURVE2 *curves, char *types, char flags, NUANIMTIME *time, NUJOINTDATA *joint,
    NUVEC *scale, NUVEC *parent,
    NUMTX *m, NUJOINTANIM *adjust) {
    NuAnimCurve2SetApplyToJointTransLoc_(curves, types, flags, time, joint, scale, parent, m, adjust, 0, 0);
}

extern void NuAnimCurve2SetApplyBlendToJoint2TransLoc_(NUANIMCURVE2 *curves, char *types, char curveflags,
    NUANIMTIME *time, NUANIMCURVE2 *curves2, char *types2, char curveflags2, NUANIMTIME *time2, float blend,
    NUJOINTDATA *joint, NUVEC *scale, NUVEC *parent, NUMTX *m, NUJOINTANIM *adjust, NUVEC *moved, NUVEC *moved2,
    NUVEC *located) asm("NuAnimCurve2SetApplyBlendToJoint2TransLoc");

void NuAnimCurve2SetApplyBlendToJoint2(NUANIMCURVE2 *curves, char *types, char curveflags, NUANIMTIME *time,
    NUANIMCURVE2 *curves2, char *types2,
    char curveflags2, NUANIMTIME *time2, float blend, NUJOINTDATA *joint, NUVEC *scale, NUVEC *parent, NUMTX *m, NUJOINTANIM *adjust) {
    NuAnimCurve2SetApplyBlendToJoint2TransLoc_(curves, types, curveflags, time, curves2, types2, curveflags2, time2,
        blend, joint, scale, parent, m,
        adjust, 0, 0, 0);
}

struct nuanimdatachunk_s* NuAnimDataChunkCreate(s32 numnodes)
{
    struct nuanimdatachunk_s* ch;
    s32 size;

    size = numnodes * 4;
    ch = NuMemAlloc(0x14, lbl_80190074, 0x30D);
    memset(ch, 0, 0x14);
    ch->numnodes = numnodes;
    ch->animcurvesets = NuMemAlloc(size, lbl_80190074, 0x311);
    memset(ch->animcurvesets, 0, size);
    return ch;
}
