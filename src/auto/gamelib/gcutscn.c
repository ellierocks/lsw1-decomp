#include "types.h"

#include "lsw/nudlisttypes.h"
#include "lsw/nuerror.h"
#include "lsw/nugcutscntypes.h"

/* Retail .rodata before the first pool: the VuMath.h header copy that opens this TU (rodata_layout.py placeholders). */
static const char unk_80193040[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_80193068[] = "VuMtxInitRot NOT fully implemented!";

extern s32 lbl_804081EC;
extern s32 lbl_8040A42C;
extern s32 lbl_8040A428;
extern s32 lbl_804081B8;
extern s32 lbl_804081C0;
extern s32 lbl_804081C4;
extern s32 lbl_804081CC;
extern s32 lbl_804081D0;
extern s32 lbl_804081DC;

typedef struct gcut_matrix {
    f32 m[16];
} gcut_matrix;
typedef struct gcut_bounds {
    f32 min[3];
    f32 max[3];
} gcut_bounds;
typedef struct gcut_scene_view {
    s32 version;
    u8 pad04[0x1c];
    gcut_bounds* bounds;
} gcut_scene_view;
typedef struct gcut_instance_view {
    struct gcut_instance_view* next;
    struct gcut_instance_view* prev;
    u8 pad08[0x10];
    gcut_matrix matrix;
    gcut_scene_view* scene;
    u8 pad5c[4];
    f32 centre[3];
    u8 pad6c[0x1c];
    s32 flags;
} gcut_instance_view;
extern void NuVecMtxTransform(void*, void*, void*);

extern s32 lbl_80408190;
extern s32 lbl_8040819C;
extern s32 lbl_804081A0;
extern s32 lbl_804081A4;
extern s32 lbl_804081AC;
void fn_8003BA5C(instNUGCUTSCENE *inst, int paused, int quit, float time);

extern void* memset();
typedef struct gcut_camera_instance {
    s32 unused;
    void* states;
    s32 a;
    s32 b;
} gcut_camera_instance;
typedef struct gcut_trigger_instance {
    void* scene;
    void* states;
} gcut_trigger_instance;
extern void NuGCutLocatorSysFixUp(s32*, s32);
extern void* NuAnimData2FixPtrs(void*, s32);

typedef struct gcut_trigger_event {
    s32 unused;
    s32 name;
    void* anim;
} gcut_trigger_event;
typedef struct gcut_trigger_system {
    s32 count;
    gcut_trigger_event* events;
} gcut_trigger_system;
typedef struct gcut_rigid_view {
    u8 pad[0x40];
    s32 name;
    u8 pad44[8];
    void* anim;
    void* state;
    u8 pad54[8];
} gcut_rigid_view;
typedef struct gcut_rigid_system {
    gcut_rigid_view* rigids;
    u16 count;
} gcut_rigid_system;
typedef struct gcut_character_view {
    u8 pad[0x40];
    s32 name;
    void* anim;
    void* face;
    void* extra;
    u8 pad50[0x14];
} gcut_character_view;
typedef struct gcut_character_system {
    gcut_character_view* characters;
    u16 count;
} gcut_character_system;

typedef struct gcut_flag_bits {
    unsigned int unused : 2;
    unsigned int flag : 1;
    unsigned int rest : 29;
} gcut_flag_bits;

extern s32 lbl_804081C8;

typedef struct gcut_float_pair { f32 value; f32 other; } gcut_float_pair;
typedef struct gcut_float_array { gcut_float_pair* values; } gcut_float_array;
typedef struct gcut_count8 { u8 pad[8]; u8 count; } gcut_count8;

typedef struct gcut_trigger_byte { u8 value; u8 pad[3]; } gcut_trigger_byte;
typedef struct gcut_trigger_state { void* unused; gcut_trigger_byte* values; } gcut_trigger_state;

extern void instNuGCutSceneRender(gcut_instance_view*, s32);
extern void fn_8000DC80(gcut_matrix*);

typedef struct gcut_cam_state { u8 flags; u8 value; u8 pad[2]; } gcut_cam_state;
typedef struct gcut_cam_cut { f32* target; f32 start; f32 duration; s8 camera; u8 pad[3]; } gcut_cam_cut;
typedef struct gcut_cam_runtime { gcut_cam_cut* cuts; gcut_cam_state* states; u8 a; s8 b; u8 c; u8 pad; u8 count; } gcut_cam_runtime;
typedef struct gcut_cam_view { gcut_matrix matrix; u8 flags; u8 pad41; u8 index; u8 pad43[13]; } gcut_cam_view;
typedef struct gcut_cam_data {
    u32 count;
    gcut_cam_view* cameras;
    struct gcut_anim* anim;
    struct gcut_events* events;
    u8 value;
    s8 map[1];
} gcut_cam_data;

typedef struct gcut_rigid_runtime_item { u8 pad[12]; u8 a; u8 b; u8 pad2[2]; } gcut_rigid_runtime_item;
typedef struct gcut_rigid_runtime { gcut_rigid_runtime_item* items; } gcut_rigid_runtime;

typedef struct gcut_character_runtime_item { s32 value; u8 pad[20]; } gcut_character_runtime_item;
typedef struct gcut_character_runtime { gcut_character_runtime_item* items; } gcut_character_runtime;
extern s32 lbl_804081BC;

extern s32 lbl_804081D4;

extern void NuSpecialSetVisibility(gcut_rigid_runtime_item*, s32);
extern void fn_80013454(gcut_rigid_runtime_item*, gcut_rigid_view*);

typedef struct gcut_locator_record { u8 pad[0x59]; u8 event; u8 pad2[10]; } gcut_locator_record;
typedef struct gcut_locator_event { u8 pad[4]; u8 flags; u8 pad5; u16 index; u8 pad8[4]; } gcut_locator_event;
typedef struct gcut_locator_system { gcut_locator_record* records; gcut_locator_event* events; u8 count; } gcut_locator_system;
typedef struct gcut_locator_runtime_item { u8 pad[8]; } gcut_locator_runtime_item;
typedef struct gcut_locator_runtime { gcut_locator_runtime_item* items; } gcut_locator_runtime;
typedef struct gcut_event_callback { u8 pad[8]; s32 callback; u8 pad2[8]; } gcut_event_callback;

extern s32 lbl_804081E4;
extern void instNuGCutDebrisLocatorUpdate(gcut_locator_system*, gcut_locator_runtime_item*, gcut_locator_record*, f32, s32);

typedef struct gcut_area_entry { char* name; u8 pad[0x30]; } gcut_area_entry;
typedef struct gcut_area { u8 pad[8]; s32 count; gcut_area_entry* entries; } gcut_area;
extern s32 strcasecmp(char*, char*);
extern void (*NuErrorProlog(char*, s32))(char*, ...);

typedef struct gcut_area_flag { u8 pad[2]; u8 flags; u8 pad3; } gcut_area_flag;
typedef struct gcut_trigger_scene { u8 pad[12]; gcut_area_flag* flags; } gcut_trigger_scene;
typedef struct gcut_trigger_runtime { gcut_trigger_scene* scene; gcut_trigger_byte* states; } gcut_trigger_runtime;

extern s32 lbl_8040810C;

typedef struct gcut_special_result { s32 a, b, c; } gcut_special_result;
extern s32 NuSpecialFind(void*, gcut_special_result*, char*, s32);
extern void (*NuDebugMsgProlog(char*, s32))(char*, ...);

extern s8 lbl_804081B4;
extern void (*fn_80009984(char*, s32))(s32, char*, ...);

typedef struct gcut_anim { s32 magic; u8 pad[8]; f32* curves; s8* types; } gcut_anim;
extern f32* fn_8001BFC4(gcut_anim*, s32);
extern f32 NuAnimCurve2CalcValEx(f32*, void*, s32);

extern s32 NuSpecialGetVisibility(gcut_rigid_runtime_item*);
extern void NuGCutRigidCalcMtx(gcut_rigid_view*, f32, gcut_matrix*);
extern void fn_8000D134(gcut_matrix*, gcut_matrix*, gcut_matrix*);

extern void NuAnimDataFixPtrs(gcut_instance_view*);
extern s16 lbl_80346FFC[];
extern s32 fn_80044AE8(s32);
extern void fn_80044AF0(s32);
extern void fn_80044B20(s32);

typedef struct gcut_events { s32 count; f32* times; u8* values; } gcut_events;

extern void fn_80044D0C(void);

extern f32 lbl_80193440, lbl_80193444, lbl_80193448;
extern void NuVecMtxRotate(f32*, f32*, gcut_matrix*);

extern void fn_8000D010(gcut_matrix*, s32*);
extern void NuMtxSetIdentity(gcut_matrix*);
extern void NuMtxPreScale(gcut_matrix*, f32*);
extern void NuMtxTranslate(gcut_matrix*, f32*);

extern s32 lbl_80408184, lbl_80408188, lbl_8040818C;
extern void fn_8003E328(gcut_instance_view*, f32, s32);

extern s32 lbl_804081A8;
extern void fn_8003AEA4(gcut_instance_view*);

typedef struct gcut_data208 { u8 bytes[208]; } gcut_data208;
typedef struct gcut_data80 { u8 bytes[80]; } gcut_data80;
typedef struct gcut_model { u8 pad0[0x24]; gcut_data80* meshes; u8 pad28[0x178]; struct gcut_model_extra* extra; } gcut_model;
typedef struct gcut_model_extra { u8 pad[0x70]; gcut_data208* entries; } gcut_model_extra;

extern s32 lbl_804081F0;
extern void fn_80044D10(s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern void fn_80044D18(s32,s32,s32);
extern void fn_80044D48(void);
typedef struct { unsigned int high:4; unsigned int rest:28; } gcut_high_nibble;

extern void NuMtxGetScale(f32*, gcut_matrix*);

extern void NuAnimData2CalcTime(gcut_anim*, void*, f32);
#define GCUT_SAMPLE(dst, n) ((dst) = types[n] == 0 ? curves[n] : NuAnimCurve2CalcValEx(&curves[n], time, types[n]))

typedef struct gcut_lfx_event { char* name; u8 flags; u8 pad5; u16 index; u8 pad8[4]; } gcut_lfx_event;
typedef struct gcut_lfx_system { u8 pad[4]; gcut_lfx_event* events; u8 pad8; u8 count; } gcut_lfx_system;
typedef struct gcut_lfx_name { char* name; u8 pad[0x10]; } gcut_lfx_name;
extern u16 LookupDebrisEffectPageOnly(char*, s8);
extern u16 (*lbl_804081E0)(char*);

extern char* NuStrCpy(char*, char*);
extern char* NuStrStr(char*, char*);
extern s32 fn_8003A244(char*, s32*, s32*, s32);
extern s32 lbl_804081F8;

extern void NuSpecialDrawAt(gcut_rigid_runtime_item*, gcut_matrix*);
extern s32 lbl_804081D8;

typedef struct gcut_debris { u8 pad[0x14]; s16 rate; } gcut_debris;
extern gcut_debris** lbl_804083FC;
extern f32 lbl_804083C8;
extern void NuMtxPreTranslate(gcut_matrix*, f32*);
extern f32 NuAtan2(f32, f32);
extern s32 NuAngSub(s32, s32);
extern f32 NuFsqrt(f32);
extern void AddFiniteShotDebrisEffect(s32*, s32, f32*, s32);
extern void DebrisEmitterOrientation(s32, s32, s32, s32);
extern void AddVariableShotDebrisEffectTimed(s32, f32*, s32, s32, s32, f32);
typedef struct gcut_debris_item { f32 accum; s32 active; } gcut_debris_item;
static inline s32 gcut_debris_clip(gcut_locator_record* locator, void* time, f32* scale, f32 frame)
{
    gcut_anim* anim = *(gcut_anim**)((u8*)locator + 0x50);
    s32 visible;
    if (anim) {
        if (anim->magic == 0x414e4934) {
            f32* values = ((f32* (*)(gcut_anim*, s32, f32))fn_8001BFC4)(anim, 0, frame);
            s32 result = (s32)values[7];
            if (result)
                *scale = values[6];
            return result;
        } else {
            s8* types = anim->types;
            f32* curves = anim->curves;
            if (types[7] == 0)
                visible = (s32)curves[7];
            else
                visible = (s32)NuAnimCurve2CalcValEx(&curves[7], time, types[7]);
            if (visible && scale) {
                f32 value;
                if (types[6] == 0)
                    value = curves[6];
                else
                    value = NuAnimCurve2CalcValEx(&curves[6], time, types[6]);
                *scale = value;
            }
        }
    } else {
        visible = *((u8*)locator + 0x58) & 8;
        if (visible)
            *scale = *(f32*)((u8*)locator + 0x4c);
    }
    return visible;
}

#define GCUT_SAMPLE(dst, n) ((dst) = types[n] == 0 ? curves[n] : NuAnimCurve2CalcValEx(&curves[n], time, types[n]))

extern gcut_matrix lbl_8034701C;
extern s32 lbl_80408198;
extern s32 NuAnimData2GetEnd(gcut_anim*);
extern void fn_8001BE94(gcut_anim*, s32, gcut_matrix*, f32);
extern void NuAnimCurve2SetApplyToMatrix(f32*, s8*, s32, void*, gcut_matrix*);
extern f32 fn_8000ED40(f32);
extern f32 fn_8000B234(f32);
extern void NuMtxLookAtZ(gcut_matrix*, f32*);
extern void NuMtxMulR(gcut_matrix*, f32*);
extern void fn_8000BAFC(f32*, f32*, f32*, f32);
extern void fn_8000B518(f32*, gcut_matrix*);
typedef struct gcut_vec3 { f32 x, y, z; } gcut_vec3;

extern s8 lbl_80407CC8;

extern s32 NuFileLoadBuffer(char* name, s32 buf, s32 size);
extern s32 NuStrLen(char*);
extern s32 lbl_80408178;

/* Prototypes. The deferred (inline) functions are listed in retail .text order:
   GCC emits deferred inline functions at end of file in first-declaration order. */
s32 fn_8003A214(void);
s32 fn_8003A21C(void);
s32 fn_8003A224(void);
s32 fn_8003A22C(void);
s32 fn_8003A234(void);
s32 fn_8003A23C(void);
void fn_8003EF38(gcut_instance_view* instance);
void fn_8003B310(gcut_instance_view* instance);
gcut_character_runtime* instNuCGutCharSysCreate(s32* scene, u32* memory);
void fn_8003AA94(gcut_instance_view* instance);
void fn_8003ABC4(gcut_instance_view* instance);
gcut_locator_runtime* NuCGutLocatorSysCreateInst(gcut_locator_system* system, u32* memory);
void instNuGCutLocatorUpdate(u32 axis, gcut_matrix* matrix, f32* vector);
void instNuGCutRigidSysReset(gcut_rigid_view* rigid, gcut_matrix* matrix);
void fn_8003AD00(gcut_instance_view* instance);
void instNuGCutSceneRender(gcut_instance_view* instance, s32 arg);
void copyAnims(s32* dest, s32* src);
void quitStreamingCutscene(gcut_instance_view* instance, f32 delta);
gcut_rigid_runtime* instNuCGutRigidSysCreate(s32* scene, gcut_model* model, u32* memory);
void fn_8003AEA4(gcut_instance_view* instance);
void fn_8003E6EC(u8* object, gcut_matrix* matrix, s32* visible, s32* id, f32* x, f32* y, f32* z, s32* extra);
void NuGCutRigidCalcMtx(gcut_rigid_view* rigid, f32 frame, gcut_matrix* matrix);
void NuGCutLocatorSysFixUp(s32* scene, s32 arg);
void fn_8003E0B4(gcut_instance_view* instance, f32 frame, s32 skip);
void instNuGCutSceneServiceLoad(void);
void fn_8003E328(gcut_instance_view* instance, f32 frame, s32 skip);
void fn_8003CEE0(gcut_rigid_view* rigid, gcut_matrix* matrix, void* time, f32 frame);
void instNuGCutDebrisLocatorUpdate(gcut_locator_system* system, gcut_locator_runtime_item* item_, gcut_locator_record* record, f32 frame, s32 arg);
void NuGCutCharAnimProcess(u8* object, gcut_matrix* matrix, s32* visible, s32* id, f32* x, f32* y, f32* z, s32* extra, f32 frame);
void instNuGCutCamSysUpdate(gcut_instance_view* instance, f32 frame);
void NuAnimDataFixPtrs(gcut_instance_view* instance);
s32 fn_8003A244(char* name, s32* bufp, s32* endp, s32 noAlloc);
void NuGCutSceneSysInit(s32 a);
void NuGCutSceneSysUpdate(s32 paused, s32 skip, f32 elapsed);
void NuGCutSceneSysRender(s32 arg);
void fn_8003F178(s32 a);
void fn_8003F180(s32 a);
void fn_8003F188(s32 a);
void fn_8003F190(s32 a);
void fn_8003F198(s32 a);
void fn_8003F1A0(s32 a);
void NuGCutSceneDestroy(s32* scene);
void NuGCutSceneFixUp(s32* scene, s32 area, s32 flags, s32 id);
void instNuGCutSceneCreate(s32* scene, void* lookup);
s32 instNuGCutSceneIsFinished(gcut_instance_view* instance);
void instNuGCutScenePause(gcut_instance_view* instance, s32 value);
void instNuGCutSceneSetPos(gcut_instance_view* instance);
void instNuGCutSceneSetEndCallback(gcut_instance_view* instance, gcut_matrix* matrix);
s32 instNuGCutSceneClipTest(gcut_locator_record* locator, void* time, f32* scale);
void instNuGCutSceneUpdate(gcut_instance_view* instance, gcut_locator_system* system, gcut_locator_runtime_item* item, gcut_locator_record* record, f32 frame, s32 arg, s32 skip);
void NuGCutCamsSysFixPtrs(s32* scene, s32 delta, s32 animDelta);
void instNuGCutSceneCalculateCentre(gcut_instance_view* instance, gcut_matrix* matrix);
gcut_camera_instance* instNuCGutCamSysCreate(s32* camera, u32* buffer);
void instNuGCutCamSysStart(gcut_cam_runtime* runtime, gcut_cam_data* data);
void NuGCutLocatorSysFixPtrs(s32* scene, s32 delta, s32 animDelta);
void NuGCutLocatorCalcMtx(gcut_float_array* out, gcut_count8* count);
void NuGCutLocatorIsVisble(gcut_float_array* out, gcut_count8* count);
f32 gcutscn_stripped_8019361C(f32 radians);
void instNuGCutLocatorSysUpdate(gcut_instance_view* instance, f32 frame, s32 skip);
void instNuGCutLocatorSysReset(gcut_instance_view* instance);
void NuGCutRigidSysFixPtrs(s32* scene, s32 delta, s32 animDelta);
void NuGCutRigidSysFixUp(s32* scene, s32 lookup);
void NuGCutRigidSysFixUpExtra(s32* scene, void* lookup);
void instNuGCutRigidSysStart(gcut_instance_view* instance, f32 frame);
void instNuGCutRigidSysUpdate(gcut_rigid_runtime* runtime, gcut_rigid_system* system);
void instNuGCutRigidSysRender(gcut_rigid_runtime* runtime, gcut_rigid_system* system);
void NuGCutCharSysFixPtrs(s32* scene, s32 delta, s32 animDelta);
void NuGCutCharSysFixUp(s32* scene);
void NuGCutCharSysDestroy(s32* scene);
void instNuCGutCharSysDestroy(gcut_instance_view* instance);
void instNuGCutCharSysEnd(gcut_instance_view* instance, f32 frame);
void instNuGCutCharSysStop(gcut_instance_view* instance);
void instNuGCutCharSysRender(gcut_instance_view* instance, f32 frame, s32 arg);
void NuGCutTriggerSysFixPtrs(s32* scene, s32 delta);
void NuGCutTriggerSysFixUp(s32* scene, s32 area_value);
gcut_trigger_instance* instNuCGutTriggerSysCreate(s32* scene, void* instance, u32* buffer);
void fn_800406C8(gcut_instance_view* instance, f32 frame);
void instNuGCutTriggerSysStart(gcut_instance_view* instance);
s32 StateAnimEvaluate(void* events_ptr, gcut_trigger_byte* state, u8* output, f32 frame);
void* StateAnimFixPtrs(void* state, s32 delta);
s32 instNuGCutSceneSwapBuffers(gcut_instance_view* instance, s32 arg);

s32 fn_8003A214(void)
{
    return 0;
}
s32 fn_8003A21C(void)
{
    return 0;
}
s32 fn_8003A224(void)
{
    return 0;
}
s32 fn_8003A22C(void)
{
    return 0;
}
s32 fn_8003A234(void)
{
    return 0;
}
s32 fn_8003A23C(void)
{
    return 0;
}
s32 fn_8003A244(char* name, s32* bufp, s32* endp, s32 noAlloc)
{
    s32 buf;
    s32 size;
    s32* scene;
    s32 animDelta;
    s32 base;
    s32 str;
    s32 end;

    buf = *bufp;
    end = *endp;
    *bufp = (buf + 15) & ~15;
    size = NuFileLoadBuffer(name, *bufp, end - buf);
    if (size == 0) {
        return 0;
    }
    scene = (s32*)*bufp;
    if (scene[0] == 10) {
        scene[1] = (s32)scene - scene[1];
        animDelta = scene[10] = (s32)scene - scene[10];
        if (!(scene[14] & 0x10000000)) {
            scene[3] = scene[3] ? scene[3] + scene[1] : 0;
            if (scene[4]) NuGCutCamsSysFixPtrs(scene, scene[1], animDelta);
            if (scene[7]) NuGCutLocatorSysFixPtrs(scene, scene[1], animDelta);
            if (scene[5]) NuGCutRigidSysFixPtrs(scene, scene[1], animDelta);
            if (scene[6]) NuGCutCharSysFixPtrs(scene, scene[1], animDelta);
            if (scene[9]) NuGCutTriggerSysFixPtrs(scene, scene[1]);
            scene[8] = scene[8] ? scene[8] + scene[1] : 0;
            if (scene[14] < 0 && noAlloc == 0) {
                base = *bufp + scene[19];
                scene[12] = (base + 15) & ~15;
                { s32 t = scene[12] + 0x400; base = t + scene[15]; }
                if (lbl_80408178 == 0) {
                    scene[13] = (base + 15) & ~15;
                    { s32 t = scene[13] + 0x400; base = t + scene[15]; }
                }
                *bufp = base;
                size = NuStrLen(name);
                str = *bufp;
                {
                    s32 t = str + 4;
                    *bufp = t + size;
                }
                NuStrCpy((char*)str, name);
                scene[11] = str;
            } else {
                *bufp += size;
            }
        } else {
            scene[3] = scene[3] ? scene[3] + scene[1] : 0;
            if (scene[4]) NuGCutCamsSysFixPtrs(scene, scene[1], 0);
            if (scene[7]) NuGCutLocatorSysFixPtrs(scene, scene[1], 0);
            if (scene[5]) NuGCutRigidSysFixPtrs(scene, scene[1], 0);
            if (scene[6]) NuGCutCharSysFixPtrs(scene, scene[1], 0);
            if (scene[9]) NuGCutTriggerSysFixPtrs(scene, scene[1]);
            scene[8] = scene[8] ? scene[8] + scene[1] : 0;
            *bufp += size;
        }
        if ((u32)*bufp > (u32)*endp) {
            NuErrorProlog("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x41c)("Cutscene %s buffer overrun by %d bytes", name, *bufp - *endp);
            return (s32)scene;
        }
    } else {
        if (scene[0] > 2) {
            NuErrorProlog("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x428)("Out of date version of cutscene <%s>, you have version <%d>", name, scene[0]);
        }
        scene[1] = (s32)scene - scene[1];
        if (scene[0] > 1) {
            animDelta = scene[10] = (s32)scene - scene[10];
        } else {
            animDelta = scene[1];
        }
        if (scene[0] <= 1 || !(scene[14] & 0x10000000)) {
            scene[3] = scene[3] ? scene[3] + scene[1] : 0;
            if (scene[4]) NuGCutCamsSysFixPtrs(scene, scene[1], animDelta);
            if (scene[7]) NuGCutLocatorSysFixPtrs(scene, scene[1], animDelta);
            if (scene[5]) NuGCutRigidSysFixPtrs(scene, scene[1], animDelta);
            if (scene[6]) NuGCutCharSysFixPtrs(scene, scene[1], animDelta);
            if (scene[9]) NuGCutTriggerSysFixPtrs(scene, scene[1]);
            scene[8] = scene[8] ? scene[8] + scene[1] : 0;
            if (scene[0] > 1 && scene[14] < 0 && noAlloc == 0) {
                base = 0;
                if (scene[4] && ((s32*)scene[4])[2]) {
                    base = ((s32*)scene[4])[2];
                } else if (scene[5] && (*(s32**)scene[5])[19]) {
                    base = (*(s32**)scene[5])[19];
                } else if (scene[6]) {
                    s32* chr = *(s32**)scene[6];
                    if (chr[17]) {
                        base = chr[17];
                    } else if (chr[18]) {
                        base = chr[18];
                    }
                }
                if (scene[19]) {
                    base = *bufp + scene[19];
                }
                scene[12] = (base + 15) & ~15;
                { s32 t = scene[12] + 0x400; base = t + scene[15]; }
                if (lbl_80408178 == 0) {
                    scene[13] = (base + 15) & ~15;
                    { s32 t = scene[13] + 0x400; base = t + scene[15]; }
                }
                *bufp = base;
                size = NuStrLen(name);
                str = *bufp;
                {
                    s32 t = str + 4;
                    *bufp = t + size;
                }
                NuStrCpy((char*)str, name);
                scene[11] = str;
            } else {
                *bufp += size;
            }
        } else {
            scene[3] = scene[3] ? scene[3] + scene[1] : 0;
            if (scene[4]) NuGCutCamsSysFixPtrs(scene, scene[1], 0);
            if (scene[7]) NuGCutLocatorSysFixPtrs(scene, scene[1], 0);
            if (scene[5]) NuGCutRigidSysFixPtrs(scene, scene[1], 0);
            if (scene[6]) NuGCutCharSysFixPtrs(scene, scene[1], 0);
            if (scene[9]) NuGCutTriggerSysFixPtrs(scene, scene[1]);
            scene[8] = scene[8] ? scene[8] + scene[1] : 0;
            *bufp += size;
        }
        if ((u32)*bufp > (u32)*endp) {
            NuErrorProlog("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x47f)("Cutscene %s buffer overrun by %d bytes", name, *bufp - *endp);
            return (s32)scene;
        }
    }
    return (s32)scene;
}

/* Retail .rodata before fn_8003AD00's pool: stripped data (rodata_layout.py placeholders). */
static const char unk_80193120[] = "Out of buffer space fixing up cutscene.";

static const u32 unk_80193148[1] __attribute__((section(".rodata"))) = { 0x3F800000 };

void fn_8003AA94(gcut_instance_view* instance)
{
    gcut_instance_view* previous;
    if (instance->flags & 0x40000000)
        NuAnimDataFixPtrs(instance);
    if (*(s32*)((u8*)instance + 0xa4))
        instNuCGutCharSysDestroy(instance);
    if (instance->next)
        instance->next->prev = instance->prev;
    previous = instance->prev;
    if (previous)
        previous->next = instance->next;
    else
        lbl_8040A42C = (s32)instance->next;
    if (*(s16*)((u8*)instance + 0xd8)) {
        if (lbl_80346FFC[*(s8*)((u8*)instance + 0xde)] == *(s16*)((u8*)instance + 0xd8) && fn_80044AE8(*(s8*)((u8*)instance + 0xde)) == *(s16*)((u8*)instance + 0xd8))
            fn_80044AF0(*(s8*)((u8*)instance + 0xde));
        if (*(s16*)((u8*)instance + 0xda) && lbl_80346FFC[*(s8*)((u8*)instance + 0xde) + 1] == *(s16*)((u8*)instance + 0xda) && fn_80044AE8(*(s8*)((u8*)instance + 0xde) + 1) == *(s16*)((u8*)instance + 0xda))
            fn_80044AF0(*(s8*)((u8*)instance + 0xde) + 1);
        fn_80044B20(*(s16*)((u8*)instance + 0xd8));
        if (*(s16*)((u8*)instance + 0xda))
            fn_80044B20(*(s16*)((u8*)instance + 0xda));
    }
}
void fn_8003ABC4(gcut_instance_view* instance)
{
    s32 flags = instance->flags;
    instance->flags &= ~0x60000000;
    instance->flags &= ~0x80000;
    if (flags & 0x2000) {
        if (*(s32*)((u8*)instance + 0xa4))
            ((void (*)(gcut_instance_view*, f32))instNuGCutCharSysStop)(instance, *(f32*)((u8*)instance->scene + 8) - *(f32*)((u8*)instance + 0x94));
    } else {
        if (*(s32*)((u8*)instance + 0xa4))
            ((void (*)(gcut_instance_view*, f32))instNuGCutCharSysStop)(instance, *(f32*)((u8*)instance + 0x94));
    }
    if (*(s16*)((u8*)instance + 0xd8)) {
        if (lbl_80346FFC[*(s8*)((u8*)instance + 0xde)] == *(s16*)((u8*)instance + 0xd8) && fn_80044AE8(*(s8*)((u8*)instance + 0xde)) == *(s16*)((u8*)instance + 0xd8))
            fn_80044AF0(*(s8*)((u8*)instance + 0xde));
        if (*(s16*)((u8*)instance + 0xda) && lbl_80346FFC[*(s8*)((u8*)instance + 0xde) + 1] == *(s16*)((u8*)instance + 0xda) && fn_80044AE8(*(s8*)((u8*)instance + 0xde) + 1) == *(s16*)((u8*)instance + 0xda))
            fn_80044AF0(*(s8*)((u8*)instance + 0xde) + 1);
        if (!*(u8*)((u8*)instance + 0xde) && (*(s32*)((u8*)instance + 0x8c) & 0x100000)) {
            fn_80044D0C();
            *(s32*)((u8*)instance + 0x8c) &= ~0x100000;
        }
    }
}

void fn_8003AD00(gcut_instance_view* instance)
{
    s32* words = (s32*)instance;
    *(f32*)((u8*)instance + 0x90) = 1.0f;
    *(f32*)((u8*)instance + 0x94) = 1.0f;
    { instance->flags &= ~0xe0000000; instance->flags &= ~0x80000; }
    words[0xb0/4] = 0;
    words[0xb4/4] = 0;
    { words[0x8c/4] &= ~0x2000000; words[0x8c/4] &= ~0x80000; }
    if (*(f32*)((u8*)instance + 0x98) < 0.0f)
        *(f32*)((u8*)instance + 0x98) = -*(f32*)((u8*)instance + 0x98);
    if (words[0xa0/4])
        instNuGCutRigidSysUpdate((gcut_rigid_runtime*)words[0xa0/4], (gcut_rigid_system*)((s32*)instance->scene)[5]);
    if (words[0xa8/4])
        instNuGCutLocatorSysReset(instance);
    if (words[0xac/4])
        fn_8003EF38(instance);
    if (words[0xa4/4] && lbl_804081CC)
        ((void (*)(gcut_instance_view*))lbl_804081CC)(instance);
    if (*(s16*)((u8*)instance + 0xd8)) {
        if (lbl_80346FFC[*(s8*)((u8*)instance + 0xde)] == *(s16*)((u8*)instance + 0xd8) && fn_80044AE8(*(s8*)((u8*)instance + 0xde)) == *(s16*)((u8*)instance + 0xd8))
            fn_80044AF0(*(s8*)((u8*)instance + 0xde));
        if (*(s16*)((u8*)instance + 0xda) && lbl_80346FFC[*(s8*)((u8*)instance + 0xde) + 1] == *(s16*)((u8*)instance + 0xda) && fn_80044AE8(*(s8*)((u8*)instance + 0xde) + 1) == *(s16*)((u8*)instance + 0xda))
            fn_80044AF0(*(s8*)((u8*)instance + 0xde) + 1);
        if (!*(u8*)((u8*)instance + 0xde) && (*(s32*)((u8*)instance + 0x8c) & 0x100000)) {
            fn_80044D0C();
            *(s32*)((u8*)instance + 0x8c) &= ~0x100000;
        }
    }
}
void fn_8003AEA4(gcut_instance_view* instance)
{
    s32* words = (s32*)instance;
    *(f32*)((u8*)instance + 0x90) = 1.0f;
    *(f32*)((u8*)instance + 0x94) = 1.0f;
    {
    instance->flags |= 0x40000000;
    instance->flags &= ~0x80000000;
    instance->flags &= ~0x80000;
    }
    words[0x8c/4] &= ~0x80000;
    if (*(f32*)((u8*)instance + 0x98) < 0.0f)
        *(f32*)((u8*)instance + 0x98) = -*(f32*)((u8*)instance + 0x98);
    if (words[0x9c/4])
        instNuGCutCamSysStart((gcut_cam_runtime*)words[0x9c/4], (gcut_cam_data*)((s32*)instance->scene)[4]);
    if (words[0xa0/4])
        instNuGCutRigidSysRender((gcut_rigid_runtime*)words[0xa0/4], (gcut_rigid_system*)((s32*)instance->scene)[5]);
    if (words[0xa8/4])
        NuGCutLocatorIsVisble((gcut_float_array*)words[0xa8/4], (gcut_count8*)((s32*)instance->scene)[7]);
    if (words[0xac/4])
        instNuGCutTriggerSysStart(instance);
    if (*(s16*)((u8*)instance + 0xd8) && !*((u8*)instance + 0xdf)) {
        instance->flags |= 2;
        ((gcut_high_nibble*)((u8*)instance + 0x8c))->high = 10;
        if (*(s16*)((u8*)instance + 0xda)) {
            fn_80044D10(*(s16*)((u8*)instance + 0xd8), *(s8*)((u8*)instance + 0xde), *(s8*)((u8*)instance + 0xde), lbl_804081F0 * 16383 / 100, 0, 0, 1, 0, 16);
            fn_80044D10(*(s16*)((u8*)instance + 0xda), *(s8*)((u8*)instance + 0xde) + 1, *(s8*)((u8*)instance + 0xde) + 1, 0, lbl_804081F0 * 16383 / 100, 0, 1, 0, 16);
            lbl_80346FFC[*(s8*)((u8*)instance + 0xde)] = *(s16*)((u8*)instance + 0xd8);
            lbl_80346FFC[*(s8*)((u8*)instance + 0xde) + 1] = *(s16*)((u8*)instance + 0xda);
            fn_80044D18(*(s8*)((u8*)instance + 0xde), *(s8*)((u8*)instance + 0xde) + 1, *(s16*)((u8*)instance + 0xd4));
            if (!(words[0x8c/4] & 0x100000)) {
                fn_80044D48();
                words[0x8c/4] |= 0x100000;
            }
        } else {
            s32 volume = lbl_804081F0 * 16383 / 100;
            fn_80044D10(*(s16*)((u8*)instance + 0xd8), *(s8*)((u8*)instance + 0xde), *(s8*)((u8*)instance + 0xde), volume, volume, *(s16*)((u8*)instance + 0xd4), 1, 0, 16);
            lbl_80346FFC[*(s8*)((u8*)instance + 0xde)] = *(s16*)((u8*)instance + 0xd8);
        }
    }
}

/* Retail .rodata before fn_8003B310's pool: stripped data (rodata_layout.py placeholders). */
static const u32 unk_8019315C[2] __attribute__((section(".rodata"))) = { 0, 0x3F800000 };

void NuAnimDataFixPtrs(gcut_instance_view* instance)
{
    s32* words = (s32*)instance;
    s32* scene = (s32*)instance->scene;
    u32 flags = words[0x88/4] & ~0x40000000;
    *(f32*)((u8*)instance + 0x90) = *(f32*)((u8*)scene + 8);
    flags |= 0x80000;
    *(f32*)((u8*)instance + 0x94) = *(f32*)((u8*)scene + 8);
    words[0x88/4] = flags;
    words[0x8c/4] &= ~0x2000000;
    *(f32*)((u8*)instance + 0x90) = *(f32*)((u8*)scene + 8);
    words[0x88/4] = flags | 0x80000;
    lbl_80407CC8 = 1;
    if (instance->flags & 0x2000) {
        if (scene[5])
            instNuGCutRigidSysStart(instance, *(f32*)((u8*)instance->scene + 8) - *(f32*)((u8*)instance + 0x90));
        if (words[0xa4/4])
            instNuGCutCharSysEnd(instance, *(f32*)((u8*)instance->scene + 8) - *(f32*)((u8*)instance + 0x90));
        if (words[0xa8/4])
            ((void (*)(gcut_float_array*, gcut_count8*, f32))NuGCutLocatorCalcMtx)((gcut_float_array*)words[0xa8/4], (gcut_count8*)scene[7], *(f32*)((u8*)instance->scene + 8) - *(f32*)((u8*)instance + 0x90));
    } else {
        if (scene[5])
            instNuGCutRigidSysStart(instance, *(f32*)((u8*)instance + 0x90));
        if (words[0xa4/4])
            instNuGCutCharSysEnd(instance, *(f32*)((u8*)instance + 0x90));
        if (words[0xa8/4])
            ((void (*)(gcut_float_array*, gcut_count8*, f32))NuGCutLocatorCalcMtx)((gcut_float_array*)words[0xa8/4], (gcut_count8*)scene[7], *(f32*)((u8*)instance + 0x90));
    }
    lbl_80407CC8 = 0;
    if (*(s16*)((u8*)instance + 0xd8)) {
        if (lbl_80346FFC[*(s8*)((u8*)instance + 0xde)] == *(s16*)((u8*)instance + 0xd8) && fn_80044AE8(*(s8*)((u8*)instance + 0xde)) == *(s16*)((u8*)instance + 0xd8))
            fn_80044AF0(*(s8*)((u8*)instance + 0xde));
        if (*(s16*)((u8*)instance + 0xda) && lbl_80346FFC[*(s8*)((u8*)instance + 0xde) + 1] == *(s16*)((u8*)instance + 0xda) && fn_80044AE8(*(s8*)((u8*)instance + 0xde) + 1) == *(s16*)((u8*)instance + 0xda))
            fn_80044AF0(*(s8*)((u8*)instance + 0xde) + 1);
        if (!*(u8*)((u8*)instance + 0xde) && (*(s32*)((u8*)instance + 0x8c) & 0x100000)) {
            fn_80044D0C();
            *(s32*)((u8*)instance + 0x8c) &= ~0x100000;
        }
    }
}

void fn_8003B310(gcut_instance_view* instance)
{
    s32* words = (s32*)instance;
    s32 flags = words[0x88/4];
    s32* scene = (s32*)instance->scene;
    words[0x88/4] = flags & ~0x40000000;
    words[0x88/4] &= ~0x80000;
    *(f32*)((u8*)instance + 0x90) = 1.0f;
    words[0x8c/4] &= ~0x2000000;
    *(f32*)((u8*)instance + 0x94) = 1.0f;
    if (flags & 0x2000) {
        if (scene[5])
            instNuGCutRigidSysStart(instance, *(f32*)((u8*)instance->scene + 8) - *(f32*)((u8*)instance + 0x90));
        if (words[0xa4/4])
            instNuGCutCharSysEnd(instance, *(f32*)((u8*)instance->scene + 8) - *(f32*)((u8*)instance + 0x90));
        if (words[0xa8/4])
            ((void (*)(gcut_float_array*, gcut_count8*, f32))NuGCutLocatorCalcMtx)((gcut_float_array*)words[0xa8/4], (gcut_count8*)scene[7], *(f32*)((u8*)instance->scene + 8) - *(f32*)((u8*)instance + 0x90));
    } else {
        if (scene[5])
            instNuGCutRigidSysStart(instance, *(f32*)((u8*)instance + 0x90));
        if (words[0xa4/4])
            instNuGCutCharSysEnd(instance, *(f32*)((u8*)instance + 0x90));
        if (words[0xa8/4])
            ((void (*)(gcut_float_array*, gcut_count8*, f32))NuGCutLocatorCalcMtx)((gcut_float_array*)words[0xa8/4], (gcut_count8*)scene[7], *(f32*)((u8*)instance + 0x90));
    }
}

/* Retail .rodata before instNuGCutSceneServiceLoad's pool: stripped data (rodata_layout.py placeholders). */
static const char unk_80193168[] = "instNuGCutSceneSetRepeat: <%d> exceeds max num of repeats <32>";

static const char unk_801931A8[] = "Streaming cutscene chain error.";

static const char unk_801931C8[] = "instNuGCutSceneFind: Failed to find <%s>";

void copyAnims(s32* dest, s32* src)
{
    s32* dst_camera = (s32*)dest[4];
    s32* src_camera = (s32*)src[4];
    s32 i;
    if (src_camera[2])
        dst_camera[2] = src_camera[2];
    dst_camera[3] = src_camera[3];
    if (src[7]) {
        gcut_locator_system* from = (gcut_locator_system*)src[7];
        gcut_locator_system* to = (gcut_locator_system*)dest[7];
        if (from->records) {
            for (i = 0; i < from->count; i++) {
                gcut_locator_record* a = &from->records[i];
                gcut_locator_record* b = &to->records[i];
                if (*(s32*)((u8*)a + 0x50))
                    *(s32*)((u8*)b + 0x50) = *(s32*)((u8*)a + 0x50);
            }
        }
    }
    if (src[5]) {
        gcut_rigid_system* from = (gcut_rigid_system*)src[5];
        gcut_rigid_system* to = (gcut_rigid_system*)dest[5];
        if (from->rigids) {
            for (i = 0; i < from->count; i++) {
                gcut_rigid_view* a = &from->rigids[i];
                gcut_rigid_view* b = &to->rigids[i];
                if (a->anim)
                    b->anim = a->anim;
                b->state = a->state;
            }
        }
    }
    if (src[6]) {
        gcut_character_system* from = (gcut_character_system*)src[6];
        gcut_character_system* to = (gcut_character_system*)dest[6];
        if (from->characters) {
            for (i = 0; i < from->count; i++) {
                gcut_character_view* a = &from->characters[i];
                gcut_character_view* b = &to->characters[i];
                if (a->anim) b->anim = a->anim;
                if (a->face) b->face = a->face;
                if (a->extra) b->extra = a->extra;
            }
        }
    }
    if (src[9]) {
        gcut_trigger_system* from = (gcut_trigger_system*)src[9];
        gcut_trigger_system* to = (gcut_trigger_system*)dest[9];
        if (from->events) {
            for (i = 0; i < from->count; i++) {
                gcut_trigger_event* a;
                gcut_trigger_event* b;
                a = (gcut_trigger_event*)((u32)from->events + i * 12);
                b = (gcut_trigger_event*)((u32)to->events + i * 12);
                b->anim = a->anim;
            }
        }
    }
    *(f32*)&dest[2] = *(f32*)&src[2];
}

void instNuGCutSceneServiceLoad(void)
{
    char name[256];
    char suffix[8];
    s32 data;
    s32 end;
    s32 value;
    char* p;
    u8* inst;
    s32 tens;
    s32 ones;
    if (lbl_804081A8 && !(value = lbl_804081F8)) {
        NuStrCpy(name, (char*)((s32*)((gcut_instance_view*)lbl_804081A8)->scene)[11]);
        p = NuStrStr(name, ".");
        NuStrCpy(suffix, p);
        tens = (*((volatile u8*)lbl_804081A8 + 0xdf) + 1) / 10;
        ones = (*((volatile u8*)lbl_804081A8 + 0xdf) + 1) % 10;
        if (tens) {
            *p = tens + '0';
            p++;
        }
        *p = ones + '0';
        NuStrCpy(p + 1, suffix);
        inst = (u8*)lbl_804081A8;
        data = *(s32*)(inst + 0xe4);
        *(s32*)(inst + 0xe4) = value;
        if (!data) {
            fn_80009984("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x84a)(lbl_804081B4, "Load buffer locked streaming cutscene %s", name);
            return;
        }
        inst[0x8c] |= 1;
        end = data + ((s32*)((gcut_instance_view*)lbl_804081A8)->scene)[15];
        NuDebugMsgProlog("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x855)("Loading streaming cutscene %s to %x", name, data);
        fn_80009984("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x857)(lbl_804081B4, "Loading streaming cutscene %s", name);
        fn_8003A244(name, &data, &end, 1);
        fn_80009984("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x859)(lbl_804081B4, "Load complete streaming cutscene %s", name);
        *((u8*)lbl_804081A8 + 0x8b) |= 0x10;
        if (*((u8*)lbl_804081A8 + 0xdf) == 0 && (((s32*)((gcut_instance_view*)lbl_804081A8)->scene)[14] & 0x10000000)) {
            instNuGCutSceneSwapBuffers((gcut_instance_view*)lbl_804081A8, 1);
            copyAnims((s32*)((gcut_instance_view*)lbl_804081A8)->scene, (s32*)((s32*)((volatile gcut_instance_view*)lbl_804081A8)->scene)[13]);
            ((s32*)((gcut_instance_view*)lbl_804081A8)->scene)[14] &= ~0x10000000;
            *((u8*)lbl_804081A8 + 0x8b) &= ~0x10;
            *((u8*)lbl_804081A8 + 0xdf) = 1;
        }
        *((u8*)lbl_804081A8 + 0x8c) &= ~1;
        lbl_804081A8 = 0;
    }
}

/* Retail .rodata before quitStreamingCutscene's pool: stripped data (rodata_layout.py placeholders). */
static const char unk_8019328C[] = "Trying to pre-load a non-preloadable cutscene.";

static const char lbl_801932BC[] = "Trying to swap buffers before loaded in streaming cutscene %s";

static const char lbl_801932FC[] = "Trying to swap buffers before buffer locked in streaming cutscene %s";

static const char lbl_80193344[] = "Swapped buffers for streaming cutscene %s";

static const char lbl_80193370[] = "Streaming cutscene %s could not load in time, use bigger chunks.";

void quitStreamingCutscene(gcut_instance_view* instance, f32 delta)
{
    s32* words = (s32*)instance;
    if (*((u8*)instance + 0xdf) == *((u8*)instance->scene + 0x40))
        *(f32*)((u8*)instance + 0x90) = *(f32*)((u8*)instance->scene + 8) - 1.0f;
    {
    s32 pending = lbl_804081A8;
    *(f32*)((u8*)instance + 0x90) -= *(f32*)((u8*)instance + 0x98) * delta;
    if (!pending) {
        if (*((u8*)instance + 0xdf) == *((u8*)instance->scene + 0x40) - 1) {
            if (words[0x8c/4] & 0x1000000) {
                fn_80009984("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x8aa)(lbl_804081B4, lbl_801932BC,
                    ((s32*)instance->scene)[11]);
            } else if (words[0xe4/4]) {
                fn_80009984("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x8b1)(lbl_804081B4, lbl_801932FC,
                    ((s32*)instance->scene)[11]);
            } else {
                if (instance->flags & 8) {
                    words[0xe4/4] = words[0xc0/4];
                    instance->flags &= ~8;
                } else {
                    words[0xe4/4] = words[0xbc/4];
                    instance->flags |= 8;
                }
                fn_80009984("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x8c1)(lbl_804081B4, lbl_80193344,
                    ((s32*)instance->scene)[11]);
            }
            if (instance->flags & 8)
                copyAnims((s32*)instance->scene, (s32*)words[0xc0/4]);
            else
                copyAnims((s32*)instance->scene, (s32*)words[0xbc/4]);
            *((u8*)instance + 0xdf) = *((u8*)instance->scene + 0x40);
            fn_8003AEA4(instance);
            *(f32*)((u8*)instance + 0x90) = *(f32*)((u8*)instance->scene + 8) - 1.0f;
        } else {
            *((u8*)instance + 0xdf) = *((u8*)instance->scene + 0x40) - 1;
            if (instance->flags & 8)
                words[0xe4/4] = words[0xbc/4];
            else
                words[0xe4/4] = words[0xc0/4];
            lbl_804081A8 = (s32)instance;
        }
    }
 }
 {
    /* Retail emits this string between this function's strings and its float pool (placeholder). */
 }
}

#define GCUTSCN_FILE "../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c"
#define STREAM_MSG(line) NuDebugMsgPrologTTY(GCUTSCN_FILE, line)

extern void instNuGCutRigidSysUpdate_(instNUGCUTSCENE *inst, float frame, int paused) asm("fn_8003E0B4");
extern int do_rigids asm("lbl_80408184");
extern void instNuGCutTriggerSysUpdate(instNUGCUTSCENE *inst, float frame) asm("fn_800406C8");
extern void instNuGCutCamSysUpdate_(instNUGCUTSCENE *inst, float frame) asm("instNuGCutCamSysUpdate");
extern int do_cameras asm("lbl_80408180");
extern void instNuGCutSceneEnd(instNUGCUTSCENE *inst) asm("NuAnimDataFixPtrs");
extern void instNuGCutSceneStart(instNUGCUTSCENE *inst) asm("fn_8003AEA4");
extern void copyAnims_(NUGCUTSCENE *dest, NUGCUTSCENE *src) asm("copyAnims");
extern int cutscene_stream_mode asm("lbl_80408178");
extern int stream_stalled asm("lbl_804081FC");
extern int NUSOUND_STREAM_2 asm("lbl_80408294");
extern int NuSoundRestoreStreamPitch(int stream) asm("fn_80044D7C");
extern int NUSOUND_STREAM_1 asm("lbl_80408290");
extern int NUSOUND_STREAM_0 asm("lbl_8040828C");
extern void instNuGCutSceneEndFirstFrame(instNUGCUTSCENE *inst) asm("fn_8003B310");
extern void quitStreamingCutscene_(instNUGCUTSCENE *inst, float time) asm("quitStreamingCutscene");
extern int cutscene_lock_player asm("lbl_804081AC");
extern int cutscene_quit_prompt asm("lbl_804081A0");
extern int cutscene_has_quit asm("lbl_804081A4");
extern int termcutstream_hack asm("lbl_804081B0");
extern volatile instNUGCUTSCENE *cutscene_load_instance asm("lbl_804081A8");
extern int NuSoundStreamKeyStatus(int stream) asm("fn_80044D74");
extern void (*NuCutSceneRequestSFX)(instNUGCUTSCENE *) asm("lbl_804081E8");
extern NUMTX *NuCameraGetMtx(void) asm("NuCameraGetViewMtx");
extern int cutscene_synchro_counter asm("lbl_80408190");
extern NUMTX numtx_identity asm("lbl_801B0F08");
extern int NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, float farclip,
    int vport_only) asm("fn_80023628");
extern float NuCameraDistSqr(NUVEC *point);
extern ErrorFunction *NuDebugMsgProlog_(char *file, int line) asm("NuDebugMsgProlog");
extern void NuSoundStopSFX(void) asm("fn_80044F04");
extern int NUSOUND_STREAM_3 asm("lbl_80408298");
extern int NuSoundSetStreamPitch(int stream, int pitch, int pair) asm("fn_80044D6C");
extern char stream_msg asm("lbl_804081B4");
extern ErrorReportWithLevel *NuDebugMsgPrologTTY(char *file, int line) asm("fn_80009984");

static inline void instNuGCutSceneClipTest_(instNUGCUTSCENE *inst) {
    NUGCUTSCENE *scene;

    scene = inst->cutscene;
    inst->visible = 1;
    if (scene->extents) {
        if (inst->clip_distance && NuCameraDistSqr(&inst->centre) > inst->clip_dist_sqr) {
            inst->visible = 0;
        } else if (inst->clip_extents) {
            if (inst->has_mtx) {
                if (!NuCameraClipTestExtents(&scene->extents[0], &scene->extents[1], &inst->mtx, 0.0f, 0)) {
                    inst->visible = 0;
                }
            } else {
                if (!NuCameraClipTestExtents(&scene->extents[0], &scene->extents[1], &numtx_identity, 0.0f, 0)) {
                    inst->visible = 0;
                }
            }
        }
    }
}

static inline void changePart(instNUGCUTSCENE *inst) {
    NUGCUTSCENE *last;
    NUGCUTRIGIDSYS *last_rigids;
    NUGCUTRIGIDSYS *rigids;
    int i;

    last = inst->cutscene;
    inst->cutscene = inst->buffers[inst->buffer_ix];
    inst->cutscene->filename = last->filename;
    inst->cutscene->buffer0 = last->buffer0;
    inst->cutscene->buffer1 = last->buffer1;
    inst->cutscene->flag38_1 = last->flag38_1;
    inst->cutscene->nparts = last->nparts;
    last_rigids = last->rigids;
    if (last_rigids) {
        rigids = inst->cutscene->rigids;
        if (rigids->rigids) {
            for (i = 0; i < rigids->nrigids; i++) {
                rigids->rigids[i].flags = last_rigids->rigids[i].flags;
            }
        }
    }
}

static inline void stallStreamingCutscene(instNUGCUTSCENE *inst, int *stalled) {
    inst->current_frame = inst->cutscene->duration - 1.0f;
    if (!*stalled) {
        NuSoundSetStreamPitch(NUSOUND_STREAM_0, 0, 0);
        NuSoundSetStreamPitch(NUSOUND_STREAM_1, 0, 0);
        NuSoundSetStreamPitch(NUSOUND_STREAM_2, 0, 0);
        NuSoundSetStreamPitch(NUSOUND_STREAM_3, 0, 0);
        NuSoundStopSFX();
    }
    *stalled = 1;
    NuDebugMsgProlog_(GCUTSCN_FILE, 2273)(
        lbl_80193370, inst->cutscene->filename);
}

static inline int instNuGCutSceneSwapBuffers_(instNUGCUTSCENE *inst, int force) {
    if (inst->loading && !force) {
        STREAM_MSG(2218)(stream_msg, lbl_801932BC, inst->cutscene->filename);
        return 0;
    }
    if (inst->load_buffer) {
        STREAM_MSG(2225)(stream_msg, lbl_801932FC,
            inst->cutscene->filename);
        return 0;
    }
    if (inst->buffer_ix) {
        inst->buffer_ix = 0;
        inst->load_buffer = inst->buffers[1];
    } else {
        inst->buffer_ix = 1;
        inst->load_buffer = inst->buffers[0];
    }
    STREAM_MSG(2241)(stream_msg, lbl_80193344, inst->cutscene->filename);
    return 1;
}

void fn_8003BA5C(instNUGCUTSCENE *inst, int paused, int quit, float time) {
    NUGCUTSCENE *scene;
    NUMTX *camera;
    void (*callback)(instNUGCUTSCENE *);
    float f;

    scene = inst->cutscene;
    inst->update_count = cutscene_synchro_counter;
    inst->cam_changed = 0;
    if (inst->disabled || scene->needs_first_part) {
        return;
    }

    if (NuCutSceneRequestSFX && scene && scene->has_sfx && inst->wants_sfx) {
        camera = NuCameraGetMtx();
        if (camera && camera->_30 < inst->sfx_max.x && camera->_30 > inst->sfx_min.x && camera->_31 < inst->sfx_max.y
            && camera->_31 > inst->sfx_min.y && camera->_32 < inst->sfx_max.z && camera->_32 > inst->sfx_min.z) {
            NuCutSceneRequestSFX(inst);
        }
    }

    inst->waits_for_sound = 0;
    if (inst->stream_id && !inst->running) {
        if (inst->sound_delay) {
            inst->sound_delay--;
            inst->waits_for_sound = 1;
            paused = 1;
        } else if (inst->stream_id_right) {
            if (NuSoundStreamKeyStatus(inst->stream_channel) > 1
                || NuSoundStreamKeyStatus(inst->stream_channel + 1) > 1) {
                inst->waits_for_sound = 1;
                paused = 1;
            }
        } else {
            if (NuSoundStreamKeyStatus(inst->stream_channel) > 1) {
                inst->waits_for_sound = 1;
                paused = 1;
            }
        }
    }

    if (!inst->playing) {
        if (!inst->running && inst->autostart) {
            instNuGCutSceneStart(inst);
        } else {
            return;
        }
    }
    if (scene->needs_first_part && !inst->part_loaded) {
        return;
    }

    if (inst->cutscene->version >= 2 && inst->streams && !inst->part_loaded && !cutscene_load_instance
        && inst->cutscene->nparts) {
        cutscene_load_instance = inst;
    } else if (inst->cutscene->version >= 2 && inst->load_next && !cutscene_load_instance && inst->part == inst->cutscene->nparts) {
        cutscene_load_instance = inst->load_next;
        inst->load_next = 0;
    }
    instNuGCutSceneClipTest_(inst);
    if (!inst->visible) {
        return;
    }
    if (inst->paused) {
        paused = 1;
    }

    if ((termcutstream_hack || inst->can_quit) && scene->version >= 2 && scene->streaming) {
        if (quit) {
            inst->quitting = 1;
        } else {
            cutscene_quit_prompt = 1;
        }
    } else if (inst->can_quit && scene) {
        if (quit) {
            inst->current_frame = scene->duration - 1.0f - inst->rate * time;
            cutscene_has_quit = 1;
        } else {
            cutscene_quit_prompt = 1;
        }
    }
    if (inst->lock_player) {
        cutscene_lock_player = 1;
    }

    if (inst->running) {
        if (!paused) {
            inst->current_frame += inst->rate * time;
            if (inst->quitting) {
                quitStreamingCutscene_(inst, time);
            }

            if (inst->current_frame < 1.0f) {
                if (inst->pingpong) {
                    if (inst->looping) {
                        if (inst->rate < 0.0f) {
                            inst->rate = -inst->rate;
                        }
                        inst->current_frame = 2.0f - inst->current_frame;
                    } else if (inst->nrepeats > 0) {
                        inst->nrepeats--;
                        f = 1.0f - inst->current_frame;
                        instNuGCutSceneStart(inst);
                        inst->current_frame += f;
                        inst->running = 1;
                    } else if (inst->chained) {
                        f = 1.0f - inst->current_frame;
                        instNuGCutSceneEndFirstFrame(inst);
                        instNuGCutSceneStart(inst->chained);
                        inst->chained->current_frame += f;
                        instNuGCutSceneClipTest_(inst->chained);
                        fn_8003BA5C(inst->chained, paused, quit, time);
                        inst->chained = 0;
                        return;
                    } else {
                        instNuGCutSceneEndFirstFrame(inst);
                        return;
                    }
                } else if (inst->hold_at_start) {
                    inst->current_frame = 1.0f;
                } else {
                    instNuGCutSceneEndFirstFrame(inst);
                }

            } else if (inst->current_frame >= scene->duration - 1.0f) {
                if (inst->cutscene->version >= 2 && inst->cutscene->streaming) {
                    if (inst->part >= scene->nparts) {
                        if (inst->hold_at_end) {
                            inst->current_frame = scene->duration - 1.0f;
                        } else {
                            instNuGCutSceneEnd(inst);
                            inst->time_before_part = 0.0f;
                        }
                    } else if (!inst->part_loaded) {
                        stallStreamingCutscene(inst, &stream_stalled);
                    } else {

                        if (stream_stalled) {
                            NuSoundRestoreStreamPitch(NUSOUND_STREAM_0);
                            NuSoundRestoreStreamPitch(NUSOUND_STREAM_1);
                            NuSoundRestoreStreamPitch(NUSOUND_STREAM_2);
                            stream_stalled = 0;
                        }
                        f = inst->current_frame - (inst->cutscene->duration - 1.0f);
                        if (f > inst->cutscene->duration) {
                            f = 0.0f;
                        }
                        inst->part++;
                        inst->time_before_part += inst->cutscene->duration;
                        if (!instNuGCutSceneSwapBuffers_(inst, 0)) {
                            stallStreamingCutscene(inst, &stream_stalled);
                            inst->part--;
                        } else {
                            if (cutscene_stream_mode <= 1) {
                                copyAnims_(inst->cutscene, inst->buffers[inst->buffer_ix]);
                            } else {
                                changePart(inst);
                            }
                            inst->part_loaded = 0;
                            instNuGCutSceneStart(inst);
                            inst->running = 1;
                            inst->current_frame += f;
                        }
                    }

                } else if (inst->pingpong) {
                    f = inst->current_frame - (scene->duration - 1.0f);
                    inst->current_frame = scene->duration - 1.0f - f;
                    if (inst->rate > 0.0f) {
                        inst->rate = -inst->rate;
                    }
                } else if (inst->hold_at_end) {
                    inst->current_frame = scene->duration - 1.0f;
                    inst->finished = 1;
                } else {

                    if (inst->on_end) {
                        callback = inst->on_end;
                        inst->on_end = 0;
                        callback(inst);
                    }
                    if (inst->nrepeats > 0) {
                        inst->nrepeats--;
                        f = inst->current_frame - (scene->duration - 1.0f);
                        if (f > scene->duration) {
                            f = 0.0f;
                        }
                        instNuGCutSceneStart(inst);
                        inst->current_frame += f;
                        inst->running = 1;
                    } else if (inst->chained) {
                        f = inst->current_frame - (scene->duration - 1.0f);
                        if (f > scene->duration) {
                            f = 0.0f;
                        }
                        instNuGCutSceneEnd(inst);
                        instNuGCutSceneStart(inst->chained);
                        inst->chained->current_frame += f;
                        instNuGCutSceneClipTest_(inst->chained);
                        fn_8003BA5C(inst->chained, paused, quit, time);
                        inst->chained = 0;
                        return;
                    } else if (inst->looping) {
                        f = inst->current_frame - (scene->duration - 1.0f);
                        if (f > scene->duration) {
                            f = 0.0f;
                        }
                        instNuGCutSceneStart(inst);
                        inst->current_frame += f;
                        inst->running = 1;
                    } else {
                        instNuGCutSceneEnd(inst);
                    }
                }
            }
        }
    } else if (!paused) {
        inst->running = 1;
    }

    inst->display_frame = inst->current_frame;
    if (inst->reversed) {
        if (do_cameras && inst->cameras) {
            instNuGCutCamSysUpdate_(inst, scene->duration - inst->current_frame);
        }
        if (inst->triggers) {
            instNuGCutTriggerSysUpdate(inst, scene->duration - inst->display_frame);
        }
        if (do_rigids && inst->rigids) {
            instNuGCutRigidSysUpdate_(inst, scene->duration - inst->display_frame, paused);
        }
    } else {
        if (do_cameras && inst->cameras) {
            instNuGCutCamSysUpdate_(inst, inst->current_frame);
        }
        if (inst->triggers) {
            instNuGCutTriggerSysUpdate(inst, inst->display_frame);
        }
        if (do_rigids && inst->rigids) {
            instNuGCutRigidSysUpdate_(inst, inst->display_frame, paused);
        }
    }
}

void instNuGCutSceneRender(gcut_instance_view* instance, s32 arg)
{
    s32* words = (s32*)instance;
    if (!(instance->flags & 0x100000)) {
      if (instance->flags & 0x40000000) {
       if (instance->flags & 0x200000) {
        if (instance->flags & 0x2000) {
            if (lbl_80408184 && words[0xa0/4])
                fn_8003E328(instance, *(f32*)((u8*)instance->scene + 8) - *(f32*)((u8*)instance + 0x94), arg);
            if (lbl_80408188 && words[0xa4/4])
                instNuGCutCharSysRender(instance, *(f32*)((u8*)instance->scene + 8) - *(f32*)((u8*)instance + 0x94), arg);
            if ((words[0x8c/4] & 0x2000000) && *(f32*)((u8*)instance + 0x90) == *(f32*)((u8*)instance->scene + 8) - 1.0f)
                return;
            if (!(instance->flags & 2) && lbl_8040818C && words[0xa8/4])
                instNuGCutLocatorSysUpdate(instance, *(f32*)((u8*)instance->scene + 8) - *(f32*)((u8*)instance + 0x94), arg);
        } else {
            if (lbl_80408184 && words[0xa0/4])
                fn_8003E328(instance, *(f32*)((u8*)instance + 0x94), arg);
            if (lbl_80408188 && words[0xa4/4])
                instNuGCutCharSysRender(instance, *(f32*)((u8*)instance + 0x94), arg);
            if ((words[0x8c/4] & 0x2000000) && *(f32*)((u8*)instance + 0x90) == *(f32*)((u8*)instance->scene + 8) - 1.0f)
                return;
            if (!(instance->flags & 2) && lbl_8040818C && words[0xa8/4])
                instNuGCutLocatorSysUpdate(instance, *(f32*)((u8*)instance + 0x94), arg);
        }
    }
  }
 }
}
void instNuGCutCamSysUpdate(gcut_instance_view* instance, f32 frame)
{
    u8 time[24];
    gcut_matrix matrix;
    f32 from[4];
    f32 to[4];
    f32 result[4];
    gcut_vec3 saved;
    u8 value;
    s32* words = (s32*)instance;
    gcut_cam_runtime* runtime = (gcut_cam_runtime*)words[0x9c/4];
    gcut_cam_data* system = (gcut_cam_data*)((s32*)instance->scene)[4];
    gcut_events* events;
    gcut_cam_cut* cut;
    gcut_cam_state* state;

    if (system->events) {
        if (StateAnimEvaluate(system->events, (gcut_trigger_byte*)&runtime->a, &value, frame)) {
            runtime->b = value;
            words[0x8c/4] |= 0x80000;
            lbl_8040819C = 1;
        }
        events = system->events;
        if (runtime->a < events->count) {
            f32 t = events->times[runtime->a];
            if (t - frame < 1.0f && events->values[runtime->a] != runtime->b) {
                *(f32*)((u8*)instance + 0x94) = t - 1.0f;
                if (words[0x88/4] & 0x2000)
                    *(f32*)((u8*)instance + 0x94) = *(f32*)((u8*)instance->scene + 8) - (t - 1.0f);
                if (*(f32*)((u8*)instance + 0x94) < 1.0f)
                    *(f32*)((u8*)instance + 0x94) = 1.0f;
            }
        }
    }
    while (runtime->c < runtime->count && frame >= runtime->cuts[runtime->c].start) {
        cut = &runtime->cuts[runtime->c];
        state = &runtime->states[system->map[cut->camera]];
        state->flags |= 2;
        state->value = runtime->c;
        runtime->c++;
    }
    while (runtime->c != 0 && frame < runtime->cuts[runtime->c - 1].start) {
        runtime->c--;
        cut = &runtime->cuts[runtime->c];
        state = &runtime->states[system->map[cut->camera]];
        state->flags |= 2;
        state->value = runtime->c;
    }
    if (runtime->b >= 0) {
        gcut_cam_view* camera;
        if ((u32)runtime->b >= system->count)
            NuErrorProlog("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0xb7e)("instNuGCutCamSysUpdate: internal error");
        state = &runtime->states[runtime->b];
        camera = &system->cameras[runtime->b];
        if ((camera->flags & 1) && camera->index < NuAnimData2GetEnd(system->anim)) {
            if (system->anim->magic == 0x414e4934) {
                fn_8001BE94(system->anim, camera->index, &lbl_8034701C, *(f32*)((u8*)instance + 0x94));
            } else {
                gcut_anim* anim;
                ((void (*)(gcut_anim*, f32, void*))NuAnimData2CalcTime)(system->anim, *(f32*)((u8*)instance + 0x94), time);
                anim = system->anim;
                NuAnimCurve2SetApplyToMatrix(&anim->curves[*(s16*)((u8*)anim + 6) * camera->index],
                                             &anim->types[*(s16*)((u8*)anim + 6) * camera->index],
                                             (*(s8**)((u8*)anim + 0x14))[camera->index], time, &lbl_8034701C);
            }
        } else {
            lbl_8034701C = camera->matrix;
        }
        if (words[0x88/4] & 0x1000000)
            fn_8000D134(&lbl_8034701C, &lbl_8034701C, &instance->matrix);
        lbl_80408198 = 1;
        if (state->flags & 2) {
            s32 reverse = 0;
            f32 blend;
            f32 duration;
            cut = &runtime->cuts[state->value];
            duration = fn_8000ED40(cut->duration);
            if (fn_8000B234(cut->duration) < 0.0f)
                reverse = 1;
            if (reverse && frame >= cut->start + duration) {
                state->flags &= 0xfd;
            } else {
                saved = *(gcut_vec3*)&lbl_8034701C.m[12];
                matrix = lbl_8034701C;
                NuMtxLookAtZ(&matrix, cut->target);
                if (duration > 0.01f) {
                    blend = (frame - cut->start) / duration;
                    if (blend > 1.0f)
                        reverse = 1;
                    else if (blend < 0.0f)
                        reverse = 0;
                } else {
                    blend = 1.0f;
                }
                if (reverse)
                    blend = 1.0f - blend;
                NuMtxMulR(&matrix, to);
                NuMtxMulR(&lbl_8034701C, from);
                fn_8000BAFC(result, from, to, blend);
                fn_8000B518(result, &lbl_8034701C);
                *(gcut_vec3*)&lbl_8034701C.m[12] = saved;
            }
        }
    }
}
void fn_8003CEE0(gcut_rigid_view* rigid, gcut_matrix* matrix, void* time, f32 frame)
{
    gcut_anim* anim = *(gcut_anim**)((u8*)rigid + 0x50);
    f32 translate[3];
    f32 angles[3];
    s32 rotation[3];
    f32 translate2[3];
    f32 angles2[3];
    s32 rotation2[3];
    if (anim) {
        if (anim->magic == 0x414e4934) {
            f32* values = fn_8001BFC4(anim, 0);
            u8 flags = **(u8**)((u8*)*(gcut_anim**)((u8*)rigid + 0x50) + 0x34);
            if (flags & 1) {
                angles2[0] = values[3];
                angles2[1] = values[4];
                angles2[2] = values[5];
                rotation2[0] = (s32)(angles2[0] * 10430.3779296875f);
                rotation2[1] = (s32)(angles2[1] * 10430.3779296875f);
                rotation2[2] = (s32)(angles2[2] * 10430.3779296875f);
                fn_8000D010(matrix, rotation2);
            } else {
                NuMtxSetIdentity(matrix);
            }
            translate2[0] = values[0];
            translate2[1] = values[1];
            translate2[2] = values[2];
            NuMtxTranslate(matrix, translate2);
            matrix->m[2] = -matrix->m[2];
            matrix->m[6] = -matrix->m[6];
            matrix->m[8] = -matrix->m[8];
            matrix->m[9] = -matrix->m[9];
            matrix->m[11] = -matrix->m[11];
            matrix->m[14] = -matrix->m[14];
            NuMtxTranslate(matrix, (f32*)((u8*)rigid + 0x30));
        } else {
            f32* curves = anim->curves;
            s8* types = anim->types;
            if (**(u8**)((u8*)anim + 0x14) & 1) {
                angles[0] = types[3] == 0 ? curves[3] : NuAnimCurve2CalcValEx(&curves[3], time, types[3]);
                angles[1] = types[4] == 0 ? curves[4] : NuAnimCurve2CalcValEx(&curves[4], time, types[4]);
                angles[2] = types[5] == 0 ? curves[5] : NuAnimCurve2CalcValEx(&curves[5], time, types[5]);
                rotation[0] = (s32)(angles[0] * 10430.3779296875f);
                rotation[1] = (s32)(angles[1] * 10430.3779296875f);
                rotation[2] = (s32)(angles[2] * 10430.3779296875f);
                fn_8000D010(matrix, rotation);
            } else {
                NuMtxSetIdentity(matrix);
            }
            translate[0] = types[0] == 0 ? curves[0] : NuAnimCurve2CalcValEx(&curves[0], time, types[0]);
            translate[1] = types[1] == 0 ? curves[1] : NuAnimCurve2CalcValEx(&curves[1], time, types[1]);
            translate[2] = types[2] == 0 ? curves[2] : NuAnimCurve2CalcValEx(&curves[2], time, types[2]);
            NuMtxTranslate(matrix, translate);
            matrix->m[2] = -matrix->m[2];
            matrix->m[6] = -matrix->m[6];
            matrix->m[8] = -matrix->m[8];
            matrix->m[9] = -matrix->m[9];
            matrix->m[11] = -matrix->m[11];
            matrix->m[14] = -matrix->m[14];
            NuMtxTranslate(matrix, (f32*)((u8*)rigid + 0x30));
        }
    } else {
        *matrix = *(gcut_matrix*)rigid;
    }
}
gcut_locator_runtime* NuCGutLocatorSysCreateInst(gcut_locator_system* system, u32* memory)
{
    gcut_locator_runtime* result = 0;
    s32 i;
    if (system && system->count && memory) {
        gcut_locator_runtime* aligned = (gcut_locator_runtime*)((*memory + 15) & ~15);
        result = aligned;
        *memory = (u32)(result + 1);
        result->items = 0;
        *memory = (*memory + 15) & ~15;
        result->items = (gcut_locator_runtime_item*)*memory;
        *memory += system->count * sizeof(gcut_locator_runtime_item);
        memset(result->items, 0, system->count * sizeof(gcut_locator_runtime_item));
        for (i = 0; i < system->count; i++) {
            gcut_locator_record* record = &system->records[i];
            gcut_locator_event* event = &system->events[record->event];
            gcut_locator_runtime_item* item = &aligned->items[i];
            if (!(event->flags & 1)) {
                if (!(event->flags & 2)) {
                    if (event->flags & 4) {
                        *memory = (*memory + 15) & ~15;
                        *(void**)((u8*)item + 4) = (void*)*memory;
                        *memory += 16;
                        memset(*(void**)((u8*)item + 4), 0, 16);
                    }
                }
            }
        }
    }
    return result;
}
void NuGCutLocatorSysFixUp(s32* scene, s32 arg)
{
    u32 i;
    gcut_lfx_system* system = (gcut_lfx_system*)scene[7];
    for (i = 0; i < system->count; i++) {
        gcut_lfx_event* event = &system->events[i];
        if (event->flags & 1) {
            event->index = LookupDebrisEffectPageOnly(event->name, arg);
        } else if (event->flags & 2) {
            s32 j = 0;
            s32 r;
            char* name = event->name;
            s32 t = lbl_804081EC;
            s32 a;
            s32 b;
            if (t && *(s32*)t) {
                a = 0;
                b = 0;
                do {
                    if (strcasecmp(name, *(char**)(b + t)) == 0) {
                        r = j;
                        goto store;
                    }
                    t = lbl_804081EC;
                    a += 0x14;
                    b += 0x14;
                    j++;
                } while (*(s32*)(a + t) != 0);
            }
            r = -1;
store:
            event->index = r;
        } else if ((event->flags & 4) && lbl_804081E0) {
            event->index = lbl_804081E0(event->name);
            if (event->index == 0xFFFF) goto fail;
            scene[14] |= 0x20000000;
        }
        if (event->index == 0xFFFF) {
fail:
            NuDebugMsgProlog("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0xdaf)("NuGCutLocatorSysFixUp: cannot fixup locator <%s> in cutscene", event->name);
        }
    }
}
void instNuGCutLocatorUpdate(u32 axis, gcut_matrix* matrix, f32* vector)
{
    s32 rotate = 0;
    switch (axis) {
    case 0:
    case 1:
        vector[2] = 0.0f;
        vector[0] = 0.0f;
        vector[1] = 1.0f;
        break;
    case 2:
        vector[2] = 0.0f;
        vector[0] = 0.0f;
        vector[1] = -1.0f;
        break;
    case 3:
        rotate = 1;
        vector[0] = -1.0f;
        vector[1] = 0.0f;
        vector[2] = 0.0f;
        break;
    case 4:
        rotate = 1;
        vector[0] = 1.0f;
        vector[1] = 0.0f;
        vector[2] = 0.0f;
        break;
    case 5:
        rotate = 1;
        vector[0] = 0.0f;
        vector[1] = -1.0f;
        vector[2] = 0.0f;
        break;
    case 6:
        rotate = 1;
        vector[0] = 0.0f;
        vector[1] = 1.0f;
        vector[2] = 0.0f;
        break;
    case 7:
        rotate = 1;
        vector[0] = 0.0f;
        vector[1] = 0.0f;
        vector[2] = 1.0f;
        break;
    case 8:
        rotate = 1;
        vector[0] = 0.0f;
        vector[1] = 0.0f;
        vector[2] = -1.0f;
        break;
    }
    if (rotate)
        NuVecMtxRotate(vector, vector, matrix);
}
void instNuGCutDebrisLocatorUpdate(gcut_locator_system* system, gcut_locator_runtime_item* item_,
                                   gcut_locator_record* record, f32 frame, s32 arg)
{
    gcut_matrix matrix;
    u8 time[24];
    f32 dir[3];
    f32 scale;
    s32 handle;
    gcut_debris_item* item = (gcut_debris_item*)item_;
    gcut_locator_event* events = system->events;
    s32 index = events[record->event].index;
    s32 spawned = 0;
    s32 visible;

    if (index == 0xffff)
        return;
    if (lbl_804083FC[index] == 0)
        NuErrorProlog("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0xe31)("instNuGCutDebrisLocatorUpdate: Can no longer see debris effect %s",
                                         *(char**)&events[record->event]);
    if (*(gcut_anim**)((u8*)record + 0x50))
        ((void (*)(gcut_anim*, f32, void*))NuAnimData2CalcTime)(*(gcut_anim**)((u8*)record + 0x50), frame, time);

    visible = gcut_debris_clip(record, time, &scale, frame);
    if (visible) {
        if (scale < -0.5f)
            scale = (f32)lbl_804083FC[index]->rate / 60.0f;
        if (scale > 0.0f) {
            s32 count;
            spawned = 1;
            if ((*((u8*)record + 0x58) & 0x10) && item->active)
                return;
            item->accum += scale;
            count = 0;
            while (item->accum > 0.0f) {
                item->accum -= 1.0f;
                count++;
            }
            if (count) {
                s16 yaw, pitch;
                fn_8003CEE0((gcut_rigid_view*)record, &matrix, time, frame);
                if (*((u8*)record + 0x58) & 4)
                    NuMtxPreTranslate(&matrix, (f32*)((u8*)record + 0x40));
                if (arg)
                    fn_8000D134(&matrix, &matrix, (gcut_matrix*)arg);
                instNuGCutLocatorUpdate(*(u32*)((u8*)record + 0x54), &matrix, dir);
                yaw = NuAngSub((s32)(NuAtan2(dir[0], dir[2]) * 10430.378f), 0x4000);
                pitch = (s32)(NuAtan2(NuFsqrt(dir[0] * dir[0] + dir[2] * dir[2]), -dir[1]) * 10430.378f);
                if (*((u8*)record + 0x58) & 0x10) {
                    handle = -1;
                    AddFiniteShotDebrisEffect(&handle, index, &matrix.m[12], count);
                    DebrisEmitterOrientation(handle, pitch, yaw, 0);
                    item->active = 1;
                } else {
                    AddVariableShotDebrisEffectTimed(index, &matrix.m[12], count, pitch, yaw, lbl_804083C8);
                }
            }
        }
    }
    if (!spawned) {
        item->active = spawned;
        item->accum = 0.0f;
    }
}
inline void NuGCutSceneFixUp(s32* scene, s32 area, s32 flags, s32 id)
{
    if (scene) {
        if (scene[0] > 1) {
            scene[17] = area;
            scene[18] = flags;
        }
        if (scene[5]) {
            NuGCutRigidSysFixUp(scene, area);
        }
        if (scene[6]) {
            NuGCutCharSysFixUp(scene);
        }
        if (scene[7]) {
            NuGCutLocatorSysFixUp(scene, id);
        }
        if (scene[9] && flags) {
            NuGCutTriggerSysFixUp(scene, flags);
        }
    }
}
inline void NuGCutRigidSysFixUp(s32* scene, s32 lookup)
{
    gcut_rigid_system* system = (gcut_rigid_system*)scene[5];
    gcut_locator_system* locators = (gcut_locator_system*)scene[7];
    s32 i;
    if (lookup) {
        for (i = 0; i < system->count; i++) {
            gcut_special_result special;
            gcut_rigid_view* rigid = &system->rigids[i];
            u8* bytes = (u8*)rigid;
            if (NuSpecialFind((void*)lookup, &special, (char*)rigid->name, 1)) {
                bytes[0x58] |= 4;
                *(s32*)(bytes + 0x44) = special.a;
                if (special.c)
                    *(s32*)(bytes + 0x48) = special.c;
                else
                    *(s32*)(bytes + 0x48) = special.b;
            } else {
                NuDebugMsgProlog("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0xeb7)("NuGCutRigidSysFixUp: cannot fixup rigid object <%s> in cutscene", rigid->name);
            }
            if (bytes[0x59] && *(s32*)(bytes + 0x54) <= 0xfe) {
                bytes[0x5a] = bytes[0x57];
                *(s32*)(bytes + 0x54) = (s32)&locators->records[*(s32*)(bytes + 0x54)];
            } else {
                bytes[0x5a] = 0xff;
            }
        }
    }
}
gcut_rigid_runtime* instNuCGutRigidSysCreate(s32* scene, gcut_model* model, u32* memory)
{
    gcut_rigid_system* system = (gcut_rigid_system*)scene[5];
    gcut_rigid_runtime* result = 0;
    s32 i;
    if (system && system->count && memory) {
        gcut_rigid_runtime* aligned = (gcut_rigid_runtime*)((*memory + 15) & ~15);
        result = aligned;
        *memory = (u32)(result + 1);
        result->items = 0;
        *memory = (*memory + 15) & ~15;
        result->items = (gcut_rigid_runtime_item*)*memory;
        *memory += system->count * sizeof(gcut_rigid_runtime_item);
        memset(result->items, 0, system->count * sizeof(gcut_rigid_runtime_item));
        for (i = 0; i < system->count; i++) {
            gcut_rigid_view* rigid = &system->rigids[i];
            gcut_rigid_runtime_item* item = &aligned->items[i];
            if (model && model != *(gcut_model**)((u8*)rigid + 0x44)) {
                if (*(void**)((u8*)rigid + 0x48)) {
                    gcut_model_extra* extra;
                    *(gcut_model**)item = model;
                    extra = model->extra;
                    if (extra) {
                        gcut_data208* base = extra->entries;
                        gcut_data208* original = (*(gcut_model**)((u8*)rigid + 0x44))->extra->entries;
                        gcut_data208* ptr = *(gcut_data208**)((u8*)rigid + 0x48);
                        *(void**)((u8*)item + 4) = 0;
                        *(gcut_data208**)((u8*)item + 8) = base + (ptr - original);
                    } else {
                        gcut_data80* base = model->meshes;
                        gcut_data80* original = (*(gcut_model**)((u8*)rigid + 0x44))->meshes;
                        gcut_data80* ptr = *(gcut_data80**)((u8*)rigid + 0x48);
                        *(void**)((u8*)item + 8) = extra;
                        *(gcut_data80**)((u8*)item + 4) = base + (ptr - original);
                    }
                    if (*((u8*)rigid + 0x58) & 2)
                        item->b = *((u8*)rigid + 0x58) & 1;
                } else {
                    NuDebugMsgProlog("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0xf26)("instNuCGutRigidSysCreate: cannot reference rigid object <%s>, object was not fixed up", rigid->name);
                }
            } else {
                *(gcut_model**)item = *(gcut_model**)((u8*)rigid + 0x44);
                if (*(gcut_model**)item && (*(gcut_model**)item)->extra) {
                    *(void**)((u8*)item + 4) = 0;
                    *(void**)((u8*)item + 8) = *(void**)((u8*)rigid + 0x48);
                } else {
                    void* value = *(void**)((u8*)rigid + 0x48);
                    *(void**)((u8*)item + 8) = 0;
                    *(void**)((u8*)item + 4) = value;
                }
            }
        }
    }
    return result;
}
void instNuGCutRigidSysReset(gcut_rigid_view* rigid, gcut_matrix* matrix)
{
    f32* values = fn_8001BFC4((gcut_anim*)rigid->anim, 0);
    u8 flags = **(u8**)((u8*)rigid->anim + 0x34);
    f32 translation[9];
    f32 angles[3];
    s32 rotation[3];
    f32 scale[3];
    if (flags & 1) {
        angles[0] = values[3];
        angles[1] = values[4];
        angles[2] = values[5];
        rotation[0] = (s32)(angles[0] * 10430.3779296875f);
        rotation[1] = (s32)(angles[1] * 10430.3779296875f);
        rotation[2] = (s32)(angles[2] * 10430.3779296875f);
        fn_8000D010(matrix, rotation);
    } else {
        NuMtxSetIdentity(matrix);
    }
    if (flags & 8) {
        scale[0] = values[6];
        scale[1] = values[7];
        scale[2] = values[8];
        NuMtxPreScale(matrix, scale);
    }
    translation[6] = values[0];
    translation[7] = values[1];
    translation[8] = values[2];
    NuMtxTranslate(matrix, &translation[6]);
    matrix->m[2] = -matrix->m[2];
    matrix->m[6] = -matrix->m[6];
    matrix->m[8] = -matrix->m[8];
    matrix->m[9] = -matrix->m[9];
    matrix->m[11] = -matrix->m[11];
    matrix->m[14] = -matrix->m[14];
    NuMtxTranslate(matrix, (f32*)((u8*)rigid + 0x30));
}
void NuGCutRigidCalcMtx(gcut_rigid_view* rigid, f32 frame, gcut_matrix* matrix)
{
    gcut_anim* anim = (gcut_anim*)rigid->anim;
    if (anim) {
        if (anim->magic == 0x414e4934) {
            instNuGCutRigidSysReset(rigid, matrix);
        } else {
            f32* curves = anim->curves;
            s8* types = anim->types;
            s8 flags = **(s8**)((u8*)anim + 0x14);
            u8 time[24];
            f32 translate[3];
            f32 angles[3];
            s32 rotation[3];
            f32 scale[3];
            NuAnimData2CalcTime(anim, time, frame);
            if (flags & 1) {
                GCUT_SAMPLE(angles[0], 3);
                GCUT_SAMPLE(angles[1], 4);
                GCUT_SAMPLE(angles[2], 5);
                rotation[0] = (s32)(angles[0] * 10430.3779296875f);
                rotation[1] = (s32)(angles[1] * 10430.3779296875f);
                rotation[2] = (s32)(angles[2] * 10430.3779296875f);
                fn_8000D010(matrix, rotation);
            } else {
                NuMtxSetIdentity(matrix);
            }
            if (flags & 8) {
                GCUT_SAMPLE(scale[0], 6);
                GCUT_SAMPLE(scale[1], 7);
                GCUT_SAMPLE(scale[2], 8);
                NuMtxPreScale(matrix, scale);
            }
            GCUT_SAMPLE(translate[0], 0);
            GCUT_SAMPLE(translate[1], 1);
            GCUT_SAMPLE(translate[2], 2);
            NuMtxTranslate(matrix, translate);
            matrix->m[2] = -matrix->m[2];
            matrix->m[6] = -matrix->m[6];
            matrix->m[8] = -matrix->m[8];
            matrix->m[9] = -matrix->m[9];
            matrix->m[11] = -matrix->m[11];
            matrix->m[14] = -matrix->m[14];
            NuMtxTranslate(matrix, (f32*)((u8*)rigid + 0x30));
        }
    } else {
        *matrix = *(gcut_matrix*)rigid;
    }
}
void fn_8003E0B4(gcut_instance_view* instance, f32 frame, s32 skip)
{
    s32* scene = (s32*)instance->scene;
    gcut_rigid_runtime* runtime = *(gcut_rigid_runtime**)((u8*)instance + 0xa0);
    gcut_rigid_system* system = (gcut_rigid_system*)scene[5];
    u8 visible;
    gcut_matrix matrix;
    s32 i;
    for (i = 0; i < system->count; i++) {
        gcut_rigid_runtime_item* item = &runtime->items[i];
        gcut_rigid_view* rigid = &system->rigids[i];
        if (*((u8*)rigid + 0x58) & 2) continue;
        if (!(*((u8*)rigid + 0x58) & 4)) continue;
        if (rigid->state && StateAnimEvaluate(rigid->state, (gcut_trigger_byte*)&item->a, &visible, frame)) {
            if (visible)
                NuSpecialSetVisibility(item, 1);
            else
                NuSpecialSetVisibility(item, 0);
        }
        if (NuSpecialGetVisibility(item)) {
            NuGCutRigidCalcMtx(rigid, frame, &matrix);
            if (instance->flags & 0x1000000)
                fn_8000D134(&matrix, &matrix, &instance->matrix);
            fn_80013454(item, (gcut_rigid_view*)&matrix);
            if (NuSpecialGetVisibility(item) && *((u8*)rigid + 0x5a) != 0xff) {
                s32 j;
                gcut_locator_system* locsys = (gcut_locator_system*)scene[7];
                gcut_locator_runtime* locrt = *(gcut_locator_runtime**)((u8*)instance + 0xa8);
                for (j = 0; j < *((u8*)rigid + 0x59); j++) {
                    s32 k = *((u8*)rigid + 0x5a) + j;
                    s32 arg = (s32)&matrix;
                    gcut_locator_runtime_item* litem = (gcut_locator_runtime_item*)(k * 8 + (s32)locrt->items);
                    gcut_locator_record* record = (gcut_locator_record*)(k * 0x64 + (s32)locsys->records);
                    gcut_locator_event* event = &locsys->events[record->event];
                    if (event->flags & 1) {
                        if (!skip)
                            instNuGCutDebrisLocatorUpdate(locsys, litem, record, frame, arg);
                    } else if (event->flags & 2) {
                        s32 callback = *(s32*)((u8*)&((gcut_event_callback*)lbl_804081EC)[event->index] + 0x10);
                        if (callback && event->index != 0xffff)
                            ((void (*)(gcut_instance_view*, gcut_locator_system*, gcut_locator_runtime_item*, gcut_locator_record*, f32, s32, s32))callback)(instance, locsys, litem, record, frame, arg, skip);
                    } else if ((event->flags & 4) && lbl_804081E4 && *(f32*)((u8*)instance + 0x98) != 0.0f) {
                        ((void (*)(gcut_locator_system*, gcut_locator_runtime_item*, gcut_locator_record*, f32, s32, s32))lbl_804081E4)(locsys, litem, record, frame, arg, skip);
                    }
                }
            }
        }
    }
}
void fn_8003E328(gcut_instance_view* instance, f32 frame, s32 skip)
{
    s32* scene = (s32*)instance->scene;
    gcut_rigid_runtime* runtime = *(gcut_rigid_runtime**)((u8*)instance + 0xa0);
    gcut_rigid_system* system = (gcut_rigid_system*)scene[5];
    s8 visible;
    gcut_matrix matrix;
    s32 i;
    for (i = 0; i < system->count; i++) {
        gcut_rigid_runtime_item* item = &runtime->items[i];
        gcut_rigid_view* rigid = &system->rigids[i];
        if (!(*((u8*)rigid + 0x58) & 2)) continue;
        if (!(*((u8*)rigid + 0x58) & 4)) continue;
        if (rigid->state && StateAnimEvaluate(rigid->state, (gcut_trigger_byte*)&item->a, &visible, frame)) {
            if (visible)
                item->b = 1;
            else
                item->b = 0;
        }
        if (item->b) {
            NuGCutRigidCalcMtx(rigid, frame, &matrix);
            if (instance->flags & 0x1000000)
                fn_8000D134(&matrix, &matrix, &instance->matrix);
            NuSpecialDrawAt(item, &matrix);
            if (lbl_804081DC && (*(s32*)((u8*)rigid + 0x58) & 0x18000000))
                ((void (*)(gcut_rigid_view*, gcut_rigid_runtime_item*, gcut_matrix*))lbl_804081DC)(rigid, item, &matrix);
            if (lbl_804081D8)
                ((void (*)(gcut_rigid_view*, gcut_matrix*))lbl_804081D8)(rigid, &matrix);
            if (*((u8*)rigid + 0x5a) != 0xff) {
                s32 j;
                gcut_locator_system* locsys = (gcut_locator_system*)scene[7];
                gcut_locator_runtime* locrt = *(gcut_locator_runtime**)((u8*)instance + 0xa8);
                for (j = 0; j < *((u8*)rigid + 0x59); j++) {
                    s32 k = *((u8*)rigid + 0x5a) + j;
                    s32 arg = (s32)&matrix;
                    gcut_locator_runtime_item* litem = (gcut_locator_runtime_item*)(k * 8 + (s32)locrt->items);
                    gcut_locator_record* record = (gcut_locator_record*)(k * 0x64 + (s32)locsys->records);
                    gcut_locator_event* event = &locsys->events[record->event];
                    if (event->flags & 1) {
                        if (!skip)
                            instNuGCutDebrisLocatorUpdate(locsys, litem, record, frame, arg);
                    } else if (event->flags & 2) {
                        s32 callback = *(s32*)((u8*)&((gcut_event_callback*)lbl_804081EC)[event->index] + 0x10);
                        if (callback && event->index != 0xffff)
                            ((void (*)(gcut_instance_view*, gcut_locator_system*, gcut_locator_runtime_item*, gcut_locator_record*, f32, s32, s32))callback)(instance, locsys, litem, record, frame, arg, skip);
                    } else if ((event->flags & 4) && lbl_804081E4 && *(f32*)((u8*)instance + 0x98) != 0.0f) {
                        ((void (*)(gcut_locator_system*, gcut_locator_runtime_item*, gcut_locator_record*, f32, s32, s32))lbl_804081E4)(locsys, litem, record, frame, arg, skip);
                    }
                }
            }
        }
    }
}
gcut_character_runtime* instNuCGutCharSysCreate(s32* scene, u32* memory)
{
    gcut_character_system* system = (gcut_character_system*)scene[6];
    gcut_character_runtime* result = 0;
    s32 i;
    if (system && system->count && memory) {
        gcut_character_runtime* aligned = (gcut_character_runtime*)((*memory + 15) & ~15);
        result = aligned;
        *memory = (u32)(result + 1);
        result->items = 0;
        *memory = (*memory + 15) & ~15;
        result->items = (gcut_character_runtime_item*)*memory;
        *memory += system->count * sizeof(gcut_character_runtime_item);
        memset(result->items, 0, system->count * sizeof(gcut_character_runtime_item));
        for (i = 0; i < system->count; i++) {
            gcut_character_view* character = &system->characters[i];
            gcut_character_runtime_item* item = &aligned->items[i];
            ((u8*)item)[0x16] = 0xff;
            ((u8*)item)[0x15] = 0xff;
            if (((u8*)character)[0x5c] & 2) {
                if (lbl_804081D0)
                    ((void (*)(gcut_character_view*, gcut_character_runtime_item*, u32*))lbl_804081D0)(character, item, memory);
            } else {
                item->value = *(s32*)((u8*)character + 0x50);
            }
        }
    }
    return result;
}
void fn_8003E6EC(u8* object, gcut_matrix* matrix, s32* visible, s32* id, f32* x, f32* y, f32* z, s32* extra)
{
    gcut_anim* anim = *(gcut_anim**)(object + 0x44);
    f32* values = fn_8001BFC4(anim, 0);
    u8 flags = **(u8**)((u8*)anim + 0x34);
    u16 count = *(u16*)((u8*)anim + 0xc);
    s32 rotation[9];
    f32 scale[3];
    if (count > 6)
        *visible = (s32)(values[6] + 0.1f);
    else
        *visible = object[0x5c] & 1;
    if (id) {
        if (*(u16*)((u8*)anim + 0xc) > 7)
            *id = (s32)(values[7] + 0.5f);
        else
            *id = object[0x5d];
        if (z && *id && *id != 0xff) {
            if (*(u16*)((u8*)anim + 0xc) > 10)
                *z = values[10];
            else
                *z = (s8)object[0x63];
        }
    }
    if (*visible) {
        if (extra) {
            if (*(u16*)((u8*)anim + 0xc) > 11)
                *extra = (s32)values[11];
            else
                *extra = -1;
        }
        if (flags & 1) {
            rotation[6] = (s32)(values[3] * 10430.3779296875f);
            rotation[7] = (s32)(values[4] * 10430.3779296875f);
            rotation[8] = (s32)(values[5] * 10430.3779296875f);
            fn_8000D010(matrix, &rotation[6]);
        } else {
            NuMtxSetIdentity(matrix);
        }
        NuMtxTranslate(matrix, values);
        matrix->m[2] = -matrix->m[2];
        matrix->m[6] = -matrix->m[6];
        matrix->m[8] = -matrix->m[8];
        matrix->m[9] = -matrix->m[9];
        matrix->m[11] = -matrix->m[11];
        matrix->m[14] = -matrix->m[14];
        NuMtxGetScale(scale, (gcut_matrix*)object);
        NuMtxPreScale(matrix, scale);
        if (x) {
            if (*(u16*)((u8*)anim + 0xc) > 9)
                *x = values[9];
            else
                *x = *(f32*)(object + 0x58);
        }
        if (y) {
            if (*(u16*)((u8*)anim + 0xc) > 8)
                *y = values[8];
            else
                *y = object[0x61];
        }
    }
}
void NuGCutCharAnimProcess(u8* object, gcut_matrix* matrix, s32* visible, s32* id, f32* x, f32* y, f32* z, s32* extra, f32 frame)
{
    gcut_anim* anim = *(gcut_anim**)(object + 0x44);
    if (anim) {
        if (anim->magic == 0x414e4934) {
            fn_8003E6EC(object, matrix, visible, id, x, y, z, extra);
        } else {
            u8 time[24];
            f32 translate[3];
            f32 angles[3];
            f32 scale[3];
            s32 rotation[3];
            f32* curves;
            s8* types;
            s8 flags;
            gcut_anim* a;
            NuAnimData2CalcTime(anim, time, frame);
            a = *(gcut_anim**)(object + 0x44);
            flags = **(s8**)((u8*)a + 0x14);
            curves = a->curves;
            types = a->types;
            if (*(s16*)((u8*)a + 6) > 6)
                *visible = (s32)(types[6] == 0 ? curves[6] : NuAnimCurve2CalcValEx(&curves[6], time, types[6]));
            else
                *visible = object[0x5c] & 1;
            if (id) {
                if (*(s16*)((u8*)*(gcut_anim**)(object + 0x44) + 6) > 7) {
                    f32 value = types[7] == 0 ? curves[7] : NuAnimCurve2CalcValEx(&curves[7], time, types[7]);
                    if (value < 0.0f)
                        *id = 0xff;
                    else
                        *id = (s32)value;
                } else {
                    *id = object[0x5d];
                }
                if (z && *id && *id != 0xff) {
                    if (*(s16*)((u8*)*(gcut_anim**)(object + 0x44) + 6) > 10)
                        GCUT_SAMPLE(*z, 10);
                    else
                        *z = (s8)object[0x63];
                }
            }
            if (*visible) {
                if (extra) {
                    if (*(s16*)((u8*)*(gcut_anim**)(object + 0x44) + 6) > 11)
                        *extra = (s32)(types[11] == 0 ? curves[11] : NuAnimCurve2CalcValEx(&curves[11], time, types[11]));
                    else
                        *extra = -1;
                }
                if (flags & 1) {
                    GCUT_SAMPLE(angles[0], 3);
                    GCUT_SAMPLE(angles[1], 4);
                    GCUT_SAMPLE(angles[2], 5);
                    rotation[0] = (s32)(angles[0] * 10430.3779296875f);
                    rotation[1] = (s32)(angles[1] * 10430.3779296875f);
                    rotation[2] = (s32)(angles[2] * 10430.3779296875f);
                    fn_8000D010(matrix, rotation);
                } else {
                    NuMtxSetIdentity(matrix);
                }
                GCUT_SAMPLE(translate[0], 0);
                GCUT_SAMPLE(translate[1], 1);
                GCUT_SAMPLE(translate[2], 2);
                NuMtxTranslate(matrix, translate);
                matrix->m[2] = -matrix->m[2];
                matrix->m[6] = -matrix->m[6];
                matrix->m[8] = -matrix->m[8];
                matrix->m[9] = -matrix->m[9];
                matrix->m[11] = -matrix->m[11];
                matrix->m[14] = -matrix->m[14];
                NuMtxGetScale(scale, (gcut_matrix*)object);
                NuMtxPreScale(matrix, scale);
                if (x) {
                    if (*(s16*)((u8*)*(gcut_anim**)(object + 0x44) + 6) > 9)
                        GCUT_SAMPLE(*x, 9);
                    else
                        *x = *(f32*)(object + 0x58);
                }
                if (y) {
                    if (*(s16*)((u8*)*(gcut_anim**)(object + 0x44) + 6) > 8)
                        GCUT_SAMPLE(*y, 8);
                    else
                        *y = object[0x61];
                }
            }
        }
    } else {
        *visible = object[0x5c] & 1;
        if (id)
            *id = object[0x5d];
        if (visible) {
            *matrix = *(gcut_matrix*)object;
            if (x)
                *x = *(f32*)(object + 0x58);
            if (y)
                *y = object[0x61];
        }
    }
}
inline void instNuGCutRigidSysStart(gcut_instance_view* instance, f32 frame)
{
    gcut_rigid_system* system = (gcut_rigid_system*)((s32*)instance->scene)[5];
    gcut_rigid_runtime* runtime = *(gcut_rigid_runtime**)((u8*)instance + 0xa0);
    u8 visible;
    gcut_matrix matrix;
    s32 i;
    for (i = 0; i < system->count; i++) {
        gcut_rigid_view* rigid = &system->rigids[i];
        gcut_rigid_runtime_item* item = &runtime->items[i];
        if (*((u8*)rigid + 0x58) & 4) {
          if (!(*((u8*)rigid + 0x58) & 2)) {
            if (rigid->state && StateAnimEvaluate(rigid->state, (gcut_trigger_byte*)&item->a, &visible, frame)) {
                if (visible)
                    NuSpecialSetVisibility(item, 1);
                else
                    NuSpecialSetVisibility(item, 0);
            }
            if (NuSpecialGetVisibility(item)) {
                NuGCutRigidCalcMtx(rigid, frame, &matrix);
                if (instance->flags & 0x1000000)
                    fn_8000D134(&matrix, &matrix, &instance->matrix);
                fn_80013454(item, (gcut_rigid_view*)&matrix);
            }
          }
        }
    }
}
inline void fn_800406C8(gcut_instance_view* instance, f32 frame)
{
    gcut_trigger_system* system = (gcut_trigger_system*)((s32*)instance->scene)[9];
    gcut_trigger_runtime* runtime = *(gcut_trigger_runtime**)((u8*)instance + 0xac);
    s32 i;
    for (i = 0; i < system->count; i++) {
        u8 value;
        gcut_trigger_event* event = &system->events[i];
        if (event->anim && StateAnimEvaluate(event->anim, &runtime->states[i], &value, frame)) {
            if (value)
                runtime->scene->flags[*(s16*)event].flags |= 1;
            else
                runtime->scene->flags[*(s16*)event].flags &= ~1;
        }
    }
}
inline void NuGCutTriggerSysFixUp(s32* scene, s32 area_value)
{
    gcut_trigger_system* system = (gcut_trigger_system*)scene[9];
    gcut_area* area = (gcut_area*)area_value;
    s32 i, j;
    for (i = 0; i < system->count; i++) {
        gcut_trigger_event* event = &system->events[i];
        for (j = 0; j < area->count; j++) {
            *(s16*)event = -1;
            if (strcasecmp((char*)event->name, area->entries[j].name) == 0) {
                *(s16*)event = j;
                break;
            }
        }
        if (*(s16*)event == -1)
            NuErrorProlog("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x1345)("NuGCutTriggerSysFixUp: Unable to find trigger <%s>", event->name);
    }
}
void fn_8003EF38(gcut_instance_view* instance)
{
    gcut_trigger_system* system = (gcut_trigger_system*)((s32*)instance->scene)[9];
    gcut_trigger_runtime* runtime = *(gcut_trigger_runtime**)((u8*)instance + 0xac);
    s32 i;
    for (i = 0; i < system->count; i++) {
        u8 value;
        gcut_trigger_event* event = &system->events[i];
        gcut_trigger_byte* state = &runtime->states[i];
        state->value = 0;
        if (StateAnimEvaluate(event->anim, state, &value, 1.0f)) {
            if (value)
                runtime->scene->flags[*(s16*)event].flags |= 1;
            else
                runtime->scene->flags[*(s16*)event].flags &= ~1;
        }
    }
}
inline s32 StateAnimEvaluate(void* events_ptr, gcut_trigger_byte* state, u8* output, f32 frame)
{
    gcut_events* events = events_ptr;
    s32 changed = 0;
    if (state->value < events->count) do {
        if (!(frame >= events->times[state->value]))
            break;
        *output = events->values[state->value];
        changed = 1;
        state->value++;
    } while (state->value < events->count);
    if (!changed) {
        if (state->value) do {
            if (!(frame < events->times[state->value - 1]))
                break;
            state->value--;
            if (state->value)
                *output = events->values[state->value - 1];
            else {
                NuDebugMsgProlog("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x13d3)("StateAnimEvaluate problem, see Glyn");
                *output = events->values[0];
            }
            changed = 1;
        } while (state->value);
    }
    return changed;
}
inline void NuGCutSceneSysInit(s32 a)
{
    lbl_804081EC = a;
    lbl_8040A428 = 0;
    lbl_8040A42C = 0;
}
inline void NuGCutSceneSysUpdate(s32 paused, s32 skip, f32 elapsed)
{
    gcut_instance_view* instance = (gcut_instance_view*)lbl_8040A42C;
    lbl_80408190++;
    if (lbl_80408190 > 255) {
        lbl_80408190 = 1;
    }
    lbl_804081A0 = 0;
    lbl_804081A4 = 0;
    lbl_804081AC = 0;
    lbl_8040819C = 0;
    if (paused) {
        skip = 0;
    }
    for (; instance; instance = instance->next) {
        if ((instance->flags << 19 >> 24) != lbl_80408190)
            fn_8003BA5C(instance, paused, skip, elapsed);
    }
}
inline void NuGCutSceneSysRender(s32 arg)
{
    gcut_instance_view* instance = (gcut_instance_view*)lbl_8040A42C;
    for (; instance; instance = instance->next)
        instNuGCutSceneRender(instance, arg);
}
void NuGCutSceneSysPostBackgroundLoad(void)
{
    if (lbl_8040A428) {
        gcut_instance_view *item;
        gcut_instance_view *pending = (gcut_instance_view *)lbl_8040A428;
        register gcut_instance_view *head asm("r10") = (gcut_instance_view *)lbl_8040A42C;
        do {
            item = pending;
            pending = pending->next;
            item->next = head;
            if (head)
                head->prev = item;
            head = item;
            /* Keep the new list head live through the loop exit. */
            asm("" : "+r"(head));
            item->prev = NULL;
        } while (pending);
        lbl_8040A42C = (s32)head;
        lbl_8040A428 = (s32)pending;
    }
}

/* Retail .rodata 0x801935F4..0x80193608 (stripped/unmatched pool). */
static const u32 unk_801935F4[5] = {
    0, 0x3F800000, 0x7F7FFFFF, 0x3F800000, 0,
};

inline void fn_8003F178(s32 a)
{
    lbl_804081B8 = a;
}
inline void fn_8003F180(s32 a)
{
    lbl_804081C0 = a;
}
inline void fn_8003F188(s32 a)
{
    lbl_804081C4 = a;
}
inline void fn_8003F190(s32 a)
{
    lbl_804081CC = a;
}
inline void fn_8003F198(s32 a)
{
    lbl_804081D0 = a;
}
inline void fn_8003F1A0(s32 a)
{
    lbl_804081DC = a;
}
inline void NuGCutSceneDestroy(s32* scene)
{
    if (scene[6])
        NuGCutCharSysDestroy(scene);
}
inline void instNuGCutSceneCreate(s32* scene, void* lookup)
{
    if (scene && scene[5])
        NuGCutRigidSysFixUpExtra(scene, lookup);
}
inline s32 instNuGCutSceneIsFinished(gcut_instance_view* instance)
{
    return (instance->flags << 12) >> 31;
}
inline void instNuGCutScenePause(gcut_instance_view* instance, s32 value)
{
    ((gcut_flag_bits*)&instance->flags)->flag = value;
}
inline void instNuGCutSceneSetPos(gcut_instance_view* instance)
{
    instance->flags |= 0x1000000;
    fn_8000DC80(&instance->matrix);
    instNuGCutSceneCalculateCentre(instance, &instance->matrix);
}
inline void instNuGCutSceneSetEndCallback(gcut_instance_view* instance, gcut_matrix* matrix)
{
    instance->flags |= 0x1000000;
    instance->matrix = *matrix;
    instNuGCutSceneCalculateCentre(instance, &instance->matrix);
}
inline s32 instNuGCutSceneClipTest(gcut_locator_record* locator, void* time, f32* scale)
{
    gcut_anim* anim = *(gcut_anim**)((u8*)locator + 0x50);
    s32 visible;
    if (anim) {
        if (anim->magic == 0x414e4934) {
            f32* values = fn_8001BFC4(anim, 0);
            s32 result = (s32)values[7];
            if (result) {
                if (scale)
                    *scale = values[6];
            }
            return result;
        } else {
            s8* types = anim->types;
            f32* curves = anim->curves;
            if (types[7] == 0)
                visible = (s32)curves[7];
            else
                visible = (s32)NuAnimCurve2CalcValEx(&curves[7], time, types[7]);
            if (visible && scale) {
                f32 value;
                if (types[6] == 0)
                    value = curves[6];
                else
                    value = NuAnimCurve2CalcValEx(&curves[6], time, types[6]);
                *scale = value;
            }
        }
    } else {
        visible = *((u8*)locator + 0x58) & 8;
        if (visible && scale)
            *scale = *(f32*)((u8*)locator + 0x4c);
    }
    return visible;
}
inline void NuGCutCamsSysFixPtrs(s32* scene, s32 delta, s32 animDelta)
{
    if (scene[4]) {
        s32* camera = (s32*)(scene[4] + delta);
        scene[4] = (s32)camera;
        camera[1] = camera[1] ? camera[1] + delta : 0;
        if (animDelta) {
            if (camera[2]) {
                camera[2] = (s32)NuAnimData2FixPtrs((void*)camera[2], animDelta);
            }
            camera[3] = (s32)StateAnimFixPtrs((void*)camera[3], animDelta);
        }
    }
}

inline void instNuGCutSceneCalculateCentre(gcut_instance_view* instance, gcut_matrix* matrix)
{
    gcut_scene_view* scene = instance->scene;
    if (scene->bounds) {
        instance->centre[0] = (scene->bounds->max[0] + scene->bounds->min[0]) * 0.5f;
        instance->centre[1] = (scene->bounds->max[1] + scene->bounds->min[1]) * 0.5f;
        instance->centre[2] = (scene->bounds->max[2] + scene->bounds->min[2]) * 0.5f;
    } else {
        instance->centre[0] = 0.0f;
        instance->centre[1] = 0.0f;
        instance->centre[2] = 0.0f;
    }
    if (matrix) {
        NuVecMtxTransform(instance->centre, instance->centre, matrix);
    }
}
inline gcut_camera_instance* instNuCGutCamSysCreate(s32* camera, u32* buffer)
{
    gcut_camera_instance* result = 0;
    if (camera && *camera && buffer) {
        result = (gcut_camera_instance*)((*buffer + 15) & ~15);
        *buffer = (u32)(result + 1);
        memset(result, 0, 16);
        *buffer = (*buffer + 15) & ~15;
        result->states = (void*)*buffer;
        *buffer += *camera * 4;
        memset(result->states, 0, *camera * 4);
    }
    return result;
}
inline void instNuGCutCamSysStart(gcut_cam_runtime* runtime, gcut_cam_data* data)
{
    u32 i;
    runtime->a = 0;
    runtime->b = data->value;
    runtime->c = 0;
    for (i = 0; i < data->count; i++) {
        gcut_cam_state* state = &runtime->states[i];
        state->flags &= 0xfd;
        state->value = 0;
    }
}
inline void NuGCutLocatorSysFixPtrs(s32* scene, s32 delta, s32 animDelta)
{
    if (scene[7]) {
        gcut_locator_system* system = (gcut_locator_system*)(scene[7] + delta);
        s32 i;
        scene[7] = (s32)system;
        system->records = system->records ? (gcut_locator_record*)((s32)system->records + delta) : 0;
        if (system->records && animDelta) {
            for (i = 0; i < system->count; i++) {
                gcut_locator_record* record = &system->records[i];
                void** anim = (void**)((u8*)record + 0x50);
                if (*anim)
                    *anim = NuAnimData2FixPtrs(*anim, animDelta);
            }
        }
        system->events = system->events ? (gcut_locator_event*)((s32)system->events + delta) : 0;
        if (system->events) {
            for (i = 0; i < *((u8*)system + 9); i++) {
                s32* name = (s32*)&system->events[i];
                *name = scene[3] + *name - 1;
            }
        }
    }
}
inline void NuGCutLocatorCalcMtx(gcut_float_array* out, gcut_count8* count)
{
    u32 i;
    gcut_float_pair* values;
    f32* dest;
    for (i = 0; i < count->count; i++) {
        values = out->values;
        *(dest = (f32*)((u32)values + i * 8)) = 0.0f;
    }
}
inline void NuGCutLocatorIsVisble(gcut_float_array* out, gcut_count8* count)
{
    u32 i;
    gcut_float_pair* values;
    f32* dest;
    for (i = 0; i < count->count; i++) {
        values = out->values;
        *(dest = (f32*)((u32)values + i * 8)) = 0.0f;
    }
}
inline void instNuGCutLocatorSysUpdate(gcut_instance_view* instance, f32 frame, s32 skip)
{
    u32 i;
    gcut_locator_system* system = (gcut_locator_system*)((s32*)instance->scene)[7];
    gcut_locator_runtime* runtime = *(gcut_locator_runtime**)((u8*)instance + 0xa8);
    for (i = 0; i < system->count; i++) {
        gcut_locator_record* record = &system->records[i];
        if (*((u8*)record + 0x58) & 1) continue;
        if (*((u8*)record + 0x58) & 2) continue;
        {
            if (instance->flags & 0x1000000)
                instNuGCutSceneUpdate(instance, system, &runtime->items[i], record, frame, (s32)&instance->matrix, skip);
            else
                instNuGCutSceneUpdate(instance, system, &runtime->items[i], record, frame, 0, skip);
        }
    }
}
inline void instNuGCutSceneUpdate(gcut_instance_view* instance, gcut_locator_system* system,
                          gcut_locator_runtime_item* item, gcut_locator_record* record,
                          f32 frame, s32 arg, s32 skip)
{
    gcut_locator_event* event = &system->events[record->event];
    if (event->flags & 1) {
        if (!skip)
            instNuGCutDebrisLocatorUpdate(system, item, record, frame, arg);
    } else if (event->flags & 2) {
        s32 callback = *(s32*)((u8*)&((gcut_event_callback*)lbl_804081EC)[event->index] + 0x10);
        if (callback && event->index != 0xffff)
            ((void (*)(gcut_instance_view*, gcut_locator_system*, gcut_locator_runtime_item*, gcut_locator_record*, s32, s32, f32))callback)(instance, system, item, record, arg, skip, frame);
    } else if ((event->flags & 4) && lbl_804081E4 && *(f32*)((u8*)instance + 0x98) != 0.0f) {
        ((void (*)(gcut_locator_system*, gcut_locator_runtime_item*, gcut_locator_record*, s32, s32, f32))lbl_804081E4)(system, item, record, arg, skip, frame);
    }
}
inline void instNuGCutLocatorSysReset(gcut_instance_view* instance)
{
    u32 i;
    gcut_locator_system* system = (gcut_locator_system*)((s32*)instance->scene)[7];
    gcut_locator_runtime* runtime = *(gcut_locator_runtime**)((u8*)instance + 0xa8);
    for (i = 0; i < system->count; i++) {
        gcut_locator_runtime_item* item = &runtime->items[i];
        gcut_locator_record* record = &system->records[i];
        gcut_locator_event* event = &system->events[record->event];
        if ((event->flags & 2) && event->index != 0xffff) {
            s32 callback = ((gcut_event_callback*)lbl_804081EC)[event->index].callback;
            if (callback)
                ((void (*)(gcut_instance_view*, gcut_locator_system*, gcut_locator_runtime_item*, gcut_locator_record*))callback)(instance, system, item, record);
        }
    }
}
inline void NuGCutRigidSysFixPtrs(s32* scene, s32 delta, s32 animDelta)
{
    if (scene[5]) {
        gcut_rigid_system* sys = (gcut_rigid_system*)(scene[5] + delta);
        s32 i;
        scene[5] = (s32)sys;
        sys->rigids = sys->rigids ? (gcut_rigid_view*)((s32)sys->rigids + delta) : 0;
        if (sys->rigids) {
            for (i = 0; i < sys->count; i++) {
                gcut_rigid_view* rigid = &sys->rigids[i];
                if (rigid->name) {
                    rigid->name = scene[3] + rigid->name - 1;
                }
                if (animDelta) {
                    if (rigid->anim) {
                        rigid->anim = NuAnimData2FixPtrs(rigid->anim, animDelta);
                    }
                    rigid->state = StateAnimFixPtrs(rigid->state, animDelta);
                }
            }
        }
    }
}
inline void NuGCutRigidSysFixUpExtra(s32* scene, void* lookup)
{
    gcut_rigid_system* system = (gcut_rigid_system*)scene[5];
    s32 i;
    if (lookup) {
        for (i = 0; i < system->count; i++) {
            gcut_special_result special;
            gcut_rigid_view* rigid = &system->rigids[i];
            if (!(*((u8*)rigid + 0x58) & 4)) {
                if (NuSpecialFind(lookup, &special, (char*)rigid->name, 1)) {
                    *((u8*)rigid + 0x58) |= 4;
                    *(s32*)((u8*)rigid + 0x44) = special.a;
                    if (special.c) {
                        *(s32*)((u8*)rigid + 0x48) = special.c;
                        continue;
                    }
                    *(s32*)((u8*)rigid + 0x48) = special.b;
                } else {
                    NuDebugMsgProlog("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0xee7)("NuGCutRigidSysFixUp: cannot fixup rigid object <%s> in cutscene", rigid->name);
                }
            }
        }
    }
}
inline void instNuGCutRigidSysUpdate(gcut_rigid_runtime* runtime, gcut_rigid_system* system)
{
    u32 i;
    for (i = 0; i < system->count; i++) {
        gcut_rigid_view* rigid = &system->rigids[i];
        gcut_rigid_runtime_item* item = &runtime->items[i];
        item->a = 0;
        if (*((u8*)rigid + 0x58) & 4) {
            if (*((u8*)rigid + 0x58) & 2)
                item->b = *((u8*)rigid + 0x58) & 1;
            else {
                if (*((u8*)rigid + 0x58) & 1)
                    NuSpecialSetVisibility(item, 1);
                else
                    NuSpecialSetVisibility(item, 0);
                fn_80013454(item, rigid);
            }
        }
    }
}
inline void instNuGCutRigidSysRender(gcut_rigid_runtime* runtime, gcut_rigid_system* system)
{
    u32 i;
    for (i = 0; i < system->count; i++) {
        gcut_rigid_view* rigid = &system->rigids[i];
        gcut_rigid_runtime_item* item = &runtime->items[i];
        u32 flags;
        item->a = 0;
        flags = *(u32*)((u8*)rigid + 0x58);
        if ((flags & 0x06000000) == 0x06000000)
            item->b = *((u8*)rigid + 0x58) & 1;
    }
}
inline void NuGCutCharSysFixPtrs(s32* scene, s32 delta, s32 animDelta)
{
    if (scene[6]) {
        gcut_character_system* sys = (gcut_character_system*)(scene[6] + delta);
        s32 i;
        scene[6] = (s32)sys;
        sys->characters = sys->characters ? (gcut_character_view*)((s32)sys->characters + delta) : 0;
        if (sys->characters) {
            for (i = 0; i < sys->count; i++) {
                gcut_character_view* character = &sys->characters[i];
                if (character->name) {
                    character->name = scene[3] + character->name - 1;
                }
                if (animDelta) {
                    if (character->anim) {
                        character->anim = NuAnimData2FixPtrs(character->anim, animDelta);
                    }
                    if (character->face) {
                        character->face = NuAnimData2FixPtrs(character->face, animDelta);
                    }
                    if (character->extra) {
                        character->extra = NuAnimData2FixPtrs(character->extra, animDelta);
                    }
                }
            }
        }
    }
}
inline void NuGCutCharSysFixUp(s32* scene)
{
    if (lbl_804081C4)
        ((void (*)(s32*))lbl_804081C4)(scene);
}
inline void NuGCutCharSysDestroy(s32* scene)
{
    if (lbl_804081C8)
        ((void (*)(s32*))lbl_804081C8)(scene);
}
inline void instNuCGutCharSysDestroy(gcut_instance_view* instance)
{
    s32 i;
    gcut_character_runtime* runtime = *(gcut_character_runtime**)((u8*)instance + 0xa4);
    gcut_character_system* system = (gcut_character_system*)((s32*)instance->scene)[6];
    if (system && system->count) {
        for (i = 0; i < system->count; i++) {
            gcut_character_view* character = &system->characters[i];
            gcut_character_runtime_item* item = &runtime->items[i];
            if ((*((u8*)character + 0x5c) & 2) && lbl_804081D4)
                ((void (*)(gcut_character_view*, gcut_character_runtime_item*))lbl_804081D4)(character, item);
        }
    }
}
inline void instNuGCutCharSysEnd(gcut_instance_view* instance, f32 frame)
{
    s32 i;
    gcut_scene_view* scene = instance->scene;
    gcut_character_runtime* runtime = *(gcut_character_runtime**)((u8*)instance + 0xa4);
    gcut_character_system* system = (gcut_character_system*)((s32*)scene)[6];
    for (i = 0; i < system->count; i++) {
        gcut_character_view* character = &system->characters[i];
        gcut_character_runtime_item* item = &runtime->items[i];
        if (item->value) {
            if (!(*((u8*)character + 0x5c) & 2) && lbl_804081C0)
                ((void (*)(gcut_instance_view*, gcut_scene_view*, gcut_character_runtime_item*, gcut_character_view*, f32))lbl_804081C0)(instance, scene, item, character, frame);
            if (!lbl_8040810C && lbl_804081BC)
                ((void (*)(gcut_character_runtime_item*, gcut_character_view*))lbl_804081BC)(item, character);
        }
    }
}
inline void instNuGCutCharSysStop(gcut_instance_view* instance)
{
    s32 i;
    gcut_character_runtime* runtime = *(gcut_character_runtime**)((u8*)instance + 0xa4);
    gcut_character_system* system = (gcut_character_system*)((s32*)instance->scene)[6];
    for (i = 0; i < system->count; i++) {
        gcut_character_view* character = &system->characters[i];
        gcut_character_runtime_item* item = &runtime->items[i];
        if (item->value && lbl_804081BC)
            ((void (*)(gcut_character_runtime_item*, gcut_character_view*))lbl_804081BC)(item, character);
    }
}
inline void instNuGCutCharSysRender(gcut_instance_view* instance, f32 frame, s32 arg)
{
    s32 i;
    gcut_character_runtime* runtime = *(gcut_character_runtime**)((u8*)instance + 0xa4);
    gcut_scene_view* scene = instance->scene;
    gcut_character_system* system = (gcut_character_system*)((s32*)scene)[6];
    if (lbl_804081B8) {
        for (i = 0; i < system->count; i++) {
            gcut_character_view* character = &system->characters[i];
            gcut_character_runtime_item* item = &runtime->items[i];
            if (item->value)
                ((void (*)(gcut_instance_view*, gcut_scene_view*, gcut_character_runtime_item*, gcut_character_view*, f32, s32))lbl_804081B8)(instance, scene, item, character, frame, arg);
        }
    }
}
inline void NuGCutTriggerSysFixPtrs(s32* scene, s32 delta)
{
    if (scene[9]) {
        gcut_trigger_system* sys = (gcut_trigger_system*)(scene[9] + delta);
        s32 i;
        scene[9] = (s32)sys;
        sys->events = sys->events ? (gcut_trigger_event*)((s32)sys->events + delta) : 0;
        if (sys->events) {
            for (i = 0; i < sys->count; i++) {
                gcut_trigger_event* event = &sys->events[i];
                event->name = event->name ? event->name + delta : 0;
                event->anim = StateAnimFixPtrs(event->anim, delta);
            }
        }
    }
}
inline gcut_trigger_instance* instNuCGutTriggerSysCreate(s32* scene, void* instance, u32* buffer)
{
    s32 count = *(s32*)scene[9];
    gcut_trigger_instance* result = (gcut_trigger_instance*)((*buffer + 15) & ~15);
    *buffer = (u32)(result + 1);
    memset(result, 0, 8);
    result->scene = instance;
    result->states = (void*)*buffer;
    *buffer += count * 4;
    memset(result->states, 0, count * 4);
    return result;
}
inline void instNuGCutTriggerSysStart(gcut_instance_view* instance)
{
    s32 i;
    s32* system = (s32*)instance->scene;
    s32* trigger = (s32*)system[9];
    gcut_trigger_state* state = *(gcut_trigger_state**)((u8*)instance + 0xac);
    for (i = 0; i < *trigger; i++) {
        gcut_trigger_byte* values = state->values;
        u8* dest;
        *(dest = (u8*)((u32)values + i * 4)) = 0;
    }
}
inline void* StateAnimFixPtrs(void* state, s32 delta)
{
    s32* result = state ? (s32*)((u32)state + delta) : 0;
    if (result) {
        result[1] = result[1] ? result[1] + delta : 0;
        result[2] = result[2] ? result[2] + delta : 0;
    }
    return result;
}
inline s32 instNuGCutSceneSwapBuffers(gcut_instance_view* instance, s32 arg)
{
    s32* words = (s32*)instance;
    if ((words[0x8c / 4] & 0x1000000) && !arg) {
        fn_80009984("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x8aa)(lbl_804081B4, lbl_801932BC,
            ((s32*)instance->scene)[11]);
        return 0;
    }
    if (words[0xe4 / 4]) {
        fn_80009984("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x8b1)(lbl_804081B4, lbl_801932FC,
            ((s32*)instance->scene)[11]);
        return 0;
    }
    if (instance->flags & 8) {
        words[0xe4 / 4] = words[0xc0 / 4];
        instance->flags &= ~8;
    } else {
        words[0xe4 / 4] = words[0xbc / 4];
        instance->flags |= 8;
    }
    fn_80009984("../nu2api.legogc/gamelib/ngc_obj/../gcutscn.c", 0x8c1)(lbl_804081B4, lbl_80193344,
        ((s32*)instance->scene)[11]);
    return 1;
}

/* Stand-in for a deferred function the SN linker stripped: retail keeps only its pool word
 * 10430.378f (0x10000 / 2pi) at 0x8019361C, after NuGCutLocatorIsVisble's pool. */
inline f32 gcutscn_stripped_8019361C(f32 radians)
{
    return radians * 10430.378f;
}
