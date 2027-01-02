#include "game/ai.h"
#include "nucore/nufpar.h"
#include "numath/VuMath.h"

#include "lsw/aiscript.h"
#include "lsw/world.h"
static const char str_SourceFile_AIScriptC[] = "../gameapi.legogc/ai/aisys/ngc_obj/../aiscript.c";
static const char str_AIScriptBufferAlloc_BufferTooSmall[] = "AIScriptBufferAlloc: Buffer not big enough!!!!!!!!!!!!";
static const char str_AIScriptBufferAlloc_NoBuffer[] = "AIScriptBufferAlloc: No buffer!!!!!";
static const char str_ScriptToken_Default[] __attribute__((section(".rodata"))) = "default";
static const char str_ScriptToken_CloseBrace[] __attribute__((section(".rodata"))) = "}";
static const char str_ScriptToken_If[] __attribute__((section(".rodata"))) = "IF";
static const char str_ScriptToken_Assign[] __attribute__((section(".rodata"))) = "=";
static const char str_ScriptToken_Equals[] __attribute__((section(".rodata"))) = "==";
static const char str_ScriptToken_LessThan[] __attribute__((section(".rodata"))) = "<";
static const char str_ScriptToken_GreaterThan[] __attribute__((section(".rodata"))) = ">";
static const char str_ScriptToken_NotEquals[] __attribute__((section(".rodata"))) = "!=";
static const char str_ScriptToken_ParamLower[] __attribute__((section(".rodata"))) = "param";
static const char str_ScriptToken_Goto[] __attribute__((section(".rodata"))) = "goto";
static const char str_ScriptToken_And[] __attribute__((section(".rodata"))) = "and";

/* Retail pool retained from unreconstructed or stripped definitions. */
static const char unk_8019BD5C[] = "REFERENCESCRIPT";

static const u32 unk_8019BD6C[2] __attribute__((section(".rodata"))) = { 0x41435449, 0x4F4E5300 };

static const char str_ScriptSection_Conditions[] = "CONDITIONS";
static const char str_ScriptParam_From[] __attribute__((section(".rodata")));
static const char str_ScriptParam_To[] __attribute__((section(".rodata")));
static const char str_ScriptParam_BothWays[];
static const char str_ScriptParam_FalseUpper[] __attribute__((section(".rodata")));

/* AI script loader (`AIScript*`, `ScriptKeyword_*`). Shapes follow OpenSaga's
 * src/legoapi/ai/core/aisysall.cpp (a later engine); offsets are from GC accesses. */

struct AIACTIONDEF_s {
    char *name;
    u8 unk4[4];
};

struct AIACTION_s {
    u8 node[8];
    char **params;
    s32 param_count;
    struct AIACTIONDEF_s *def;
};

struct AIPARAM_s {
    char *name;
    f32 default_val;
};

struct AILIST_s {
    void *head;
    void *tail;
};

struct AISTATE_s {
    u8 node[8];
    struct AILIST_s conditions; /* 0x08 */
    struct AILIST_s actions; /* 0x10 */
    char *name; /* 0x18 */
    struct AILIST_s ref_scripts; /* 0x1C */
};

struct AICONDITIONDEF_s {
    char *name;
    u8 unk4[8];
};

struct AICONDITION_s {
    u8 node[8];
    f32 param_value;
    union {
        struct {
            u8 op;
            u8 param_idx;
        } fields;
        struct {
            u32 : 16;
            u32 and_next : 1;
            u32 uses_param : 1;
        } flags;
        u32 bits;
    } mode;
    char *arg;
    u32 unk14;
    struct AICONDITIONDEF_s *def;
    char *state_name;
    struct AISTATE_s *state;
};

enum {
    AI_COMPARE_EQUAL,
    AI_COMPARE_LESS,
    AI_COMPARE_GREATER,
    AI_COMPARE_NOT_EQUAL
};

enum {
    AI_COND_USES_PARAM = 0x4000,
    AI_COND_AND = 0x8000
};

struct AIREFSCRIPT_s {
    u8 node[8];
    char *name; /* 0x08 */
    u8 unkC[4];
    char *return_state_name; /* 0x10 */
    u8 unk14[4];
    u32 check_global_scripts : 1; /* 0x18 */
    u32 check_level_scripts : 1;
    struct AILIST_s conditions; /* 0x1C */
};

enum {
    AISCRIPT_DERIVED = 0x40000000,
    AISCRIPT_PARENT_IS_LEVEL = 0x20000000
};

struct AISYS_s {
    u8 unk0[0x18];
    struct AILIST_s scripts;
};

struct AISCRIPT_s {
    u8 unk0[8];
    char *name; /* 0x08 */
    char *derived_from; /* 0x0C */
    struct AILIST_s states; /* 0x10 */
    struct AIPARAM_s params[4]; /* 0x18 */
    u8 unk38[4];
    u32 flags; /* 0x3C */
    struct AILIST_s ref_scripts; /* 0x40 */
};

void (*NuWarningProlog(char *file, s32 line))();
char *NuStrIStr(char *haystack, char *needle);
s32 NuAToI(char *s);
s32 strcasecmp(const char *a, const char *b);
f32 fn_800077E8(char *s);
void xConditions(struct nufpar_s *parser);
s32 NuStrLen(char *s);
s32 NuStrCpy(char *dst, char *src);
s32 NuStrICmp(char *, char *);
void *memset();
s32 fn_80006398(struct nufpar_s *parser); /* NuFParGetLine */
void NuWaterRender(struct nufpar_s *parser); /* NuFParInterpretWord (symbol misnamed) */
void fn_80007610(struct AILIST_s *list, void *node); /* NuLinkedListAppend */
void fn_80007648(struct AILIST_s *list, void *node); /* NuLinkedListInsert */
u8 *fn_800081CC(u16 *dst, u8 *src);
s32 NuQFntSetCoordinateSystem(s32);
s32 fn_800203A4(void *, f32);
f32 NuQFntHeight(void *);
f32 NuQFntPrintLen(void *, u16 *);
void *fn_80024BF0(s32);
s32 fn_80024CD4(void *);
void *fn_8002C460(void *, void *, s32, s32, void *, void *);
s32 fn_8002CB8C(void *);
void fn_8002CB94(void *, f32, f32);
void fn_8002CC74(void *, f32, f32, f32);
void fn_8002CD00(void *, u32);
u16 fn_8002CD7C(void *, s32);
void fn_8002CDA8(void *, u16 *);
void *fn_8002CDF0(void *, s32, s32, void *, void *);
s32 fn_80042730();
s32 fn_8007A448();

extern f32 lbl_8019BC44[];
extern u8 lbl_801BC01C[];
extern u8 lbl_801BC028[];
extern u8 lbl_801BC034[];
extern struct nufpcom_s lbl_801BC040[]; /* cfgtab_State */

extern s32 lbl_80408224;
extern s32 lbl_80408234;
extern s32 lbl_80408A20;
extern s32 lbl_80408BDC;
extern s32 lbl_80408C48;
extern s32 lbl_80408C4C;
extern s32 lbl_80408C68;
extern s32 lbl_80408C78;
extern void *lbl_80408C7C; /* current font */
extern void *lbl_80408C80;
extern void *lbl_80408C84;
extern void *lbl_80408C88;
extern void *lbl_80408C8C;
extern s32 lbl_80408C90;
extern s32 lbl_80408C94;
extern s32 lbl_80408C98;
extern s32 lbl_80408C9C;
extern s32 lbl_80408CA4;
extern f32 lbl_80408CA8;
extern s32 lbl_80408CB0;
extern s32 lbl_80408CB4;
extern struct AICONDITIONDEF_s lbl_801BC090[];
extern struct AIACTIONDEF_s lbl_801BC288[];
extern u32 *lbl_80408CB8; /* load_buff */
extern u32 *lbl_80408CBC; /* load_endbuff */
extern struct AISCRIPT_s *lbl_80408CC0; /* load_aiscript */
extern struct AISTATE_s *lbl_80408CC4; /* load_aistate */
extern struct AICONDITIONDEF_s *lbl_80408CC8;
extern struct AIACTIONDEF_s *lbl_80408CCC;
extern struct AILIST_s *lbl_80408CD0; /* load_refscripthdr */
extern struct AILIST_s *lbl_80408CD4; /* load_conditionshdr */
extern f32 lbl_8040AF20;
extern f32 lbl_8040AF24;
extern void *lbl_8040AF28;
extern struct AILIST_s lbl_8040AF30;

struct AISTATE_s *fn_8007D550(struct AISTATE_s *state, u32 *buf, u32 *buf_end);
void Text3DEx(void *, f32, f32, f32, f32, f32, f32, s32, u8, u8, u8, u8);

static inline void *AIScriptBufferAlloc(u32 *buf, u32 *buf_end, u32 size)
{
    u32 ret = 0;
    if (buf != NULL && buf_end != NULL) {
        if (*buf + size < *buf_end) {
            ret = (*buf + 15) & ~15;
            *buf = ret + size;
        } else {
            NuErrorProlog((char *)str_SourceFile_AIScriptC, 0x2D4)((char *)str_AIScriptBufferAlloc_BufferTooSmall);
        }
    } else {
        NuErrorProlog((char *)str_SourceFile_AIScriptC, 0x2D7)((char *)str_AIScriptBufferAlloc_NoBuffer);
    }
    return (void *)ret;
}

static inline char *AIScriptCopyString(char *str, u32 *buf, u32 *buf_end)
{
    char *dst = NULL;
    s32 len;
    if (str != NULL) {
        len = NuStrLen(str);
        if (len != 0) {
            dst = AIScriptBufferAlloc(buf, buf_end, len + 1);
            NuStrCpy(dst, str);
        }
    }
    return dst;
}

static inline struct AICONDITIONDEF_s *AIConditionFind(char *name)
{
    struct AICONDITIONDEF_s *def;

    if (lbl_80408CC8 != NULL) {
        for (def = lbl_80408CC8; def->name != NULL; def++) {
            if (NuStrICmp(name, def->name) == 0) {
                return def;
            }
        }
    }

    for (def = lbl_801BC090; def->name != NULL; def++) {
        if (NuStrICmp(name, def->name) == 0) {
            return def;
        }
    }

    return NULL;
}

static inline struct AIACTIONDEF_s *AIActionFind(char *name)
{
    struct AIACTIONDEF_s *def;

    if (lbl_80408CCC != NULL) {
        for (def = lbl_80408CCC; def->name != NULL; def++) {
            if (NuStrICmp(name, def->name) == 0) {
                return def;
            }
        }
    }

    for (def = lbl_801BC288; def->name != NULL; def++) {
        if (NuStrICmp(name, def->name) == 0) {
            return def;
        }
    }

    return NULL;
}

#define AISCRIPT_UTF8_CONT(c) ((u8)((c) + 0x80) <= 0x3F)
#define AISCRIPT_IS_BREAK(c, p) \
    (((c) == ' ' && (p)[1] != '!' && (p)[1] != '?') || ((c) == '.' && (p)[1] != '.') || \
     (u32)((c) - ',') <= 1)
void NuFParDestroy(struct nufpar_s *parser); /* NuFParDestroy (symbol misnamed) */
void *fn_800076C4(void *list); /* NuLinkedListGetHead */
void *fn_800076CC(void *list, void *node); /* NuLinkedListGetNext */
int sprintf(char *s, const char *format, ...);

extern struct nufpcom_s lbl_801BC068[];

static inline struct AISTATE_s *AIScriptFindState(struct AILIST_s *states, char *name)
{
    struct AISTATE_s *state = fn_800076C4(states);
    if (name == NULL) {
        return NULL;
    }
    {
        while (state != NULL) {
            if (NuStrICmp(name, state->name) == 0) {
                return state;
            }
            state = fn_800076CC(states, state);
        }
    }
    return NULL;
}

static inline struct AISCRIPT_s *AIScriptFindParent(struct AISYS_s *sys, char *name, s32 level, s32 global)
{
    struct AISCRIPT_s *script;

    if (level && sys != NULL) {
        for (script = fn_800076C4(&sys->scripts); script != NULL; script = fn_800076CC(&sys->scripts, script)) {
            if (NuStrICmp(name, script->name) == 0) {
                return script;
            }
        }
    }
    if (global) {
        for (script = fn_800076C4(&lbl_8040AF30); script != NULL; script = fn_800076CC(&lbl_8040AF30, script)) {
            if (NuStrICmp(name, script->name) == 0) {
                return script;
            }
        }
    }
    return NULL;
}
extern s32 lbl_80408D3C;
extern s32 lbl_80408D40;
extern s32 lbl_80408D44;
extern s32 lbl_80408D48;

extern s32 NuStrICmp(char*, char*);

struct ai_action_owner_s {
    u8 pad0[0x208];
    u32 flags208;
    u32 flags20c;
};

struct ai_action_packet_s {
    u8 pad0[0x50];
    struct ai_action_owner_s* owner;
    u8 pad54[0x14c];
    u32 flags1a0;
};

extern u64 __ashldi3();

extern f32 fn_8000C038(void);

extern void* AIPathFindLocator(void*, char*);
extern void* AISysFindArea(void*, char*);

extern void* (*lbl_80408DA4)(void*, char*);
extern void* AIPathFindNode(void*, void*, char*);

extern f32 NuVecDist(void*, void*, void*);
extern f32 NuVecXZDist(void*, void*, void*);

extern void* fn_8008386C(char*, u8*);

extern char* NuStrIStr(char*, char*);
extern void fn_8008F3D4(void*, char*);

struct ai_level_node { u8 bytes[0x58]; };

extern f32 fn_8000CD08(void*, void*, void*);
extern f32 NuFsqrt(f32);

extern u8* AIPAthFindPathCnx(void*, void*, char*, char*, s32*);

struct aiscriptparam_s {
    char *name;
    f32 value;
};
struct aiscriptparams_s {
    u8 pad0[0x18];
    struct aiscriptparam_s params[4];
};
struct aiparamproc_s {
    u8 pad0[4];
    struct aiscriptparams_s *script;
    u8 pad8[0x38];
    f32 actionTimer;
};

extern s32 NuAToI(char *s);
extern s32 strcasecmp(const char *a, const char *b);
extern f32 fn_800077E8(char *s);

static inline f32 aiParamFloat(struct aiparamproc_s *processor, char *param)
{
    char *cursor;
    s32 i;
    if (param != NULL) {
        if (processor != NULL) {
            cursor = NuStrIStr(param, (char *)str_ScriptToken_ParamLower);
            if (cursor != NULL) {
                i = NuAToI(cursor);
                if ((u32)i < 4) return processor->script->params[i].value;
            } else if (processor->script != NULL) {
                for (i = 0; i < 4; i++) {
                    if (processor->script->params[i].name != NULL &&
                        strcasecmp(processor->script->params[i].name, param) == 0) {
                        return processor->script->params[i].value;
                    }
                }
            }
        }
        return fn_800077E8(param);
    }
    return 0.0f;
}

struct aimovevec_s { f32 x, y, z; };
struct aimoveview_s {
    u8 pad0[0x9c];
    f32 field9c;
    u8 padA0[0x6c];
    struct aimovevec_s field10c;
    u8 pad118[0xc];
    struct aimovevec_s field124;
};

extern s32 (*lbl_80408D2C)(char*, void*);
extern void AIMoveInstruction(void*,void*,f32,void*,s32,f32);

struct aicreatureview_s {
    u8 pad0[0x98];
    f32 field98;
    f32 field9c;
    f32 fielda0;
    f32 fielda4;
};

struct aisysview_s {
    u8 pad0[0x14];
    struct aicreatureview_s *creatures;
};

struct aicircleflags_s {
    u32 pad0 : 9;
    u32 direction : 1;
    u32 pad10 : 22;
};

extern u8* lbl_80408DF0;
extern s16 FindAnimIX(void*,char*);

struct aipathnodeview_s {
    u8 pad0[4];
    struct aimovevec_s field4;
    u8 pad10[4];
    f32 field14;
    u8 pad18[0x10];
    u8 count;
    u8 pad29[7];
    u8** connections;
    u8 pad34[0x24];
};

extern f32 fn_8000CDFC(void*,void*,void*);

extern void AISysCharacterSetPath(void*,void*);

extern void NuVecRotateY(void*,void*,s32);
extern void NuVecAdd(void*,void*,void*);

extern s32 NuRand(s32);

struct AISCRIPT_s *AIScriptLoad(char *name, char *path, u32 *buf, u32 *buf_end);

s32 fn_8007E064(struct AISCRIPT_s *script, u32 *buf, u32 *buf_end, struct AISYS_s *sys);

struct aiconnectionview_s { u8 nodes[2]; u8 pad2[2]; u32 flags[2]; };

static inline void aiBlockConnection(u8* path, char* from, char* to, s32 blocked)
{
    s32 direction = 0;
    u8* connection = 0;
    if (path && from && to) {
        struct aipathnodeview_s* first = AIPathFindNode(0,path,from);
        struct aipathnodeview_s* last = AIPathFindNode(0,path,to);
        if (first && last) {
            s32 index = last - *(struct aipathnodeview_s**)(path + 0x78);
            s32 i;
            for (i = 0; i < first->count; i++) {
                if (first->connections[i][0] == index) { connection = first->connections[i]; direction = 1; break; }
                if (first->connections[i][1] == index) { connection = first->connections[i]; direction = 0; break; }
            }
            if (connection) {
                if (blocked) ((struct aiconnectionview_s*)connection)->flags[direction] |= 0x80000000;
                else ((struct aiconnectionview_s*)connection)->flags[direction] &= 0x7fffffff;
            }
        }
    }
}

struct aifaceobj_s { u8 pad0[4]; void* field4; u8 pad8[0x64]; struct aimovevec_s position; };
extern void NuVecNorm(void*,void*);

extern f32 lbl_80408CFC;

static inline f32 aiLocatorParamFloat(struct aiparamproc_s *processor, char *param)
{
    char *cursor;
    s32 i;
    if (param != NULL) {
        if (processor != NULL) {
            cursor = NuStrIStr(param, (char *)str_ScriptToken_ParamLower);
            if (cursor != NULL) {
                i = NuAToI(cursor);
                if ((u32)i < 4) return processor->script->params[i].value;
            } else if (processor->script != NULL) {
                for (i = 0; i < 4; i++) {
                    if (processor->script->params[i].name != NULL &&
                        strcasecmp(processor->script->params[i].name, param) == 0) {
                        return processor->script->params[i].value;
                    }
                }
            }
        }
        return fn_800077E8(param);
    }
    return 0.0f;
}

extern s32 fn_8000ABDC(f32, f32);

static inline void *aiFindState(char *name, u8 *script)
{
    u8 *entry = fn_800076C4(script + 0x10);
    if (!name) return 0;
    for (; entry; entry = fn_800076CC(script + 0x10, entry))
        if (!NuStrICmp(name, *(char **)(entry + 0x18))) return entry;
    return 0;
}

struct aiignorebits_s { u32 pad0:17; u32 value:1; u32 pad18:14; };

static inline f32 aiParamFloatFace(struct aiparamproc_s *processor, char *param)
{
    char *cursor;
    s32 i;
    if (param != NULL) {
        if (processor != NULL) {
            cursor = NuStrIStr(param, (char *)str_ScriptToken_ParamLower);
            if (cursor != NULL) {
                i = NuAToI(cursor);
                if ((u32)i < 4) return processor->script->params[i].value;
            } else if (processor->script != NULL) {
                for (i = 0; i < 4; i++) {
                    if (processor->script->params[i].name != NULL &&
                        strcasecmp(processor->script->params[i].name, param) == 0) {
                        return processor->script->params[i].value;
                    }
                }
            }
        }
        return fn_800077E8(param);
    }
    return 0.0f;
}

struct aioriginobject_s {
    u8 pad0[0x6c];
    struct aimovevec_s position;
    u8 pad78[0x190];
    u32 flags208;
};
struct aiorigincreature_s {
    u8 pad0[0x30];
    struct aimovevec_s position;
    u8 pad3c[0x6c];
};
struct aioriginsys_s {
    u8 pad0[0x14];
    struct aiorigincreature_s *creatures;
};
struct aioriginpacket_s {
    u8 pad0[0x50];
    struct aioriginobject_s *owner;
    u8 pad54[0x52];
    u8 index;
};
extern s32 AIScriptSetStateByName(void *, void *);
extern void AIScriptProcess(void *, void *, void *, void *, f32);

struct aisys_state_s {
    u8 pad0[0x10];
    u8 actions[8];
    char *name;
};

struct aisys_script_s {
    u8 pad0[0x10];
    u8 states[8];
};

struct aisys_proc_s {
    u8 pad0[4];
    struct aisys_script_s *script;
    struct aisys_state_s *state;
    void *action;
    s32 unk10;
    u8 pad14[0x28];
    u32 flags;
};

static inline struct aisys_state_s *aisys_find_state(struct aisys_script_s *script, char *name)
{
    struct aisys_state_s *state;
    for (state = (struct aisys_state_s *)fn_800076C4(&script->states); state != 0; state = (struct aisys_state_s *)fn_800076CC(&script->states, state)) {
        if (NuStrICmp(name, state->name) == 0) {
            return state;
        }
    }
    return 0;
}

static inline void aisys_set_state(struct aisys_proc_s *proc, struct aisys_state_s *state)
{
    void *action;
    if (proc != 0) {
        proc->state = state;
        proc->action = 0;
        proc->unk10 = 0;
        action = fn_800076C4(&state->actions);
        if (action != 0) {
            proc->action = action;
            proc->flags |= 0x80000000;
        } else {
            proc->action = 0;
        }
    }
}

struct aisys_cond_desc_s {
    char *name;
    f32 (*fn)(void *, void *, void *, void *, void *);
};

struct aisys_cond_s {
    u8 pad0[8];
    f32 value;
    s8 op;
    s8 varIdx;
    u32 isAnd : 1;
    u32 isVar : 1;
    void *param0;
    void *param1;
    struct aisys_cond_desc_s *desc;
};

struct aisys_proc_cond_s {
    u8 pad0[0x14];
    f32 vars[8];
};

extern void fn_80007680(void *, void *);

struct aisys_rr_cond_desc_s {
    char *name;
    void *fn;
    void *(*resolve)(void *, void *);
};

struct aisys_rr_cond_s {
    u8 pad0[0x10];
    void *param0;
    void *param1;
    struct aisys_rr_cond_desc_s *desc;
};

struct aisys_rr_override_s {
    u8 pad0[8];
    char *scriptName;
    void *script;
    char *returnStateName;
    void *returnState;
    u32 searchGlobal : 1;
    u32 searchLocal : 1;
    u32 pad18 : 30;
    u8 condList[8];
};

struct aisys_rr_state_s {
    u8 pad0[0x18];
    char *name;
    u8 overrides[8];
};

struct aisys_rr_script_s {
    u8 pad0[8];
    char *name;
    u8 padC[4];
    u8 states[8];
    u8 pad18[0x28];
    u8 overrides[8];
};

struct aisys_rr_sys_s {
    u8 pad0[0x18];
    u8 scripts[8];
};

static inline struct aisys_rr_script_s *aisys_rr_find_script(struct aisys_rr_sys_s *sys, char *name, u32 searchLocal, u32 searchGlobal)
{
    struct aisys_rr_script_s *s;
    if (name != 0) {
        if (searchLocal != 0 && sys != 0) {
            for (s = (struct aisys_rr_script_s *)fn_800076C4(&sys->scripts); s != 0; s = (struct aisys_rr_script_s *)fn_800076CC(&sys->scripts, s)) {
                if (NuStrICmp(name, s->name) == 0) {
                    return s;
                }
            }
        }
        if (searchGlobal != 0) {
            for (s = (struct aisys_rr_script_s *)fn_800076C4(&lbl_8040AF30); s != 0; s = (struct aisys_rr_script_s *)fn_800076CC(&lbl_8040AF30, s)) {
                if (NuStrICmp(name, s->name) == 0) {
                    return s;
                }
            }
        }
    }
    for (s = (struct aisys_rr_script_s *)fn_800076C4(&lbl_8040AF30); s != 0; s = (struct aisys_rr_script_s *)fn_800076CC(&lbl_8040AF30, s)) {
        if (NuStrICmp((char *)str_ScriptToken_Default, s->name) == 0) {
            return s;
        }
    }
    return 0;
}

static inline struct aisys_rr_state_s *aisys_rr_find_state(void *stateList, char *name)
{
    struct aisys_rr_state_s *st = (struct aisys_rr_state_s *)fn_800076C4(stateList);
    if (!name) {
        return 0;
    }
    for (; st != 0; st = (struct aisys_rr_state_s *)fn_800076CC(stateList, st)) {
        if (NuStrICmp(name, st->name) == 0) {
            return st;
        }
    }
    return 0;
}

struct aisys_init_state_s {
    u8 pad0[0x10];
    u8 actions[8];
    char *name;
};

struct aisys_init_var_s {
    f32 value;
    u32 pad4;
};

struct aisys_init_script_s {
    u8 pad0[8];
    char *name;
    u8 padC[4];
    u8 states[8];
    u8 pad18[4];
    struct aisys_init_var_s vars[4];
};

struct aisys_init_sys_s {
    u8 pad0[0x18];
    u8 scripts[8];
};

struct aisys_init_override_s {
    u8 pad0[0x58];
    s32 varMask;
    u8 pad5C[0x10];
    f32 vars[4];
};

struct aisys_init_proc_s {
    struct aisys_init_script_s *rootScript;
    struct aisys_init_script_s *script;
    struct aisys_init_state_s *state;
    void *action;
    s32 unk10;
    f32 vars[4];
    u8 pad24[0x18];
    u32 flags;
    u8 pad40[4];
    u8 unk44;
    u8 unk45;
    u8 pad46[2];
    f32 unk48;
    s32 unk4C;
};

static inline struct aisys_init_script_s *aisys_find_script_init(struct aisys_init_sys_s *sys, char *name, s32 useDefault)
{
    struct aisys_init_script_s *script;
    if (name != 0) {
        if (sys != 0) {
            for (script = (struct aisys_init_script_s *)fn_800076C4(&sys->scripts); script != 0; script = (struct aisys_init_script_s *)fn_800076CC(&sys->scripts, script)) {
                if (NuStrICmp(name, script->name) == 0) {
                    return script;
                }
            }
        }
        for (script = (struct aisys_init_script_s *)fn_800076C4(&lbl_8040AF30); script != 0; script = (struct aisys_init_script_s *)fn_800076CC(&lbl_8040AF30, script)) {
            if (NuStrICmp(name, script->name) == 0) {
                return script;
            }
        }
    }
    if (!useDefault) {
        return 0;
    }
    for (script = (struct aisys_init_script_s *)fn_800076C4(&lbl_8040AF30); script != 0; script = (struct aisys_init_script_s *)fn_800076CC(&lbl_8040AF30, script)) {
        if (NuStrICmp((char *)str_ScriptToken_Default, script->name) == 0) {
            return script;
        }
    }
    return 0;
}

static inline struct aisys_init_state_s *aisys_find_state_init(struct aisys_init_script_s *script, char *name)
{
    struct aisys_init_state_s *state;
    for (state = (struct aisys_init_state_s *)fn_800076C4(&script->states); state != 0; state = (struct aisys_init_state_s *)fn_800076CC(&script->states, state)) {
        if (NuStrICmp(name, state->name) == 0) {
            return state;
        }
    }
    return 0;
}

static inline void aisys_set_state_init(struct aisys_init_proc_s *proc, struct aisys_init_state_s *state)
{
    void *action;
    if (proc != 0 && state != 0) {
        proc->state = state;
        proc->action = 0;
        proc->unk10 = 0;
        action = fn_800076C4(&state->actions);
        if (action != 0) {
            proc->action = action;
            proc->flags |= 0x80000000;
        } else {
            proc->action = 0;
        }
    }
}

extern void (*lbl_80408D28)(void *, void *, void *);

struct aisys_p_action_desc_s {
    char *name;
    s32 (*fn)(void *, void *, void *, void *, s32, s32, f32);
};

struct aisys_p_action_s {
    u8 pad0[8];
    void *params;
    s32 paramCount;
    struct aisys_p_action_desc_s *desc;
};

struct aisys_p_cond_s {
    u8 pad0[0x20];
    struct aisys_p_state_s *targetState;
};

struct aisys_p_state_s {
    u8 pad0[8];
    u8 conds[8];
    u8 actions[8];
    u8 pad18[4];
    u8 overrides[8];
};

struct aisys_p_script_s {
    u8 pad0[0x10];
    u8 states[8];
    u8 pad18[0x20];
    struct aisys_p_state_s *baseState;
    u8 pad3C[4];
    u8 overrides[8];
};

struct aisys_p_override_s {
    u8 pad0[0xc];
    struct aisys_p_script_s *subScript;
    u8 pad10[4];
    struct aisys_p_state_s *returnState;
    u8 pad18[4];
    u8 condList[8];
};

struct aisys_p_sys_s {
    u8 pad0[0x14];
    u8 *charTable;
};

struct aisys_p_packet_s {
    u8 pad0[0xa6];
    u8 charIdx;
    u8 padA7[9];
    u8 unkB0;
    u8 padB1;
    u8 unkB2;
    u8 unkB3;
    s32 unkB4;
    f32 unkB8;
    f32 unkBC;
    u8 padC0[0x70];
    s32 unk130;
    f32 unk134;
};

struct aisys_p_proc_s {
    struct aisys_p_script_s *rootScript;
    struct aisys_p_script_s *script;
    struct aisys_p_state_s *state;
    struct aisys_p_action_s *action;
    struct aisys_p_state_s *nextState;
    u8 pad14[0x10];
    f32 timer;
    struct aisys_p_override_s *stack[4];
    s32 stackDepth;
    u32 flags;
    f32 unk40;
    u8 unk44;
    u8 pad45[3];
    f32 interruptTimer;
    struct aisys_p_state_s *interruptState;
};

static inline void aisys_p_set_state(struct aisys_p_proc_s *proc, struct aisys_p_state_s *state)
{
    struct aisys_p_action_s *action;
    if (proc != 0 && state != 0) {
        proc->state = state;
        proc->action = 0;
        proc->nextState = 0;
        action = (struct aisys_p_action_s *)fn_800076C4(&state->actions);
        if (action != 0) {
            proc->action = action;
            proc->flags |= 0x80000000;
        } else {
            proc->action = 0;
        }
    }
}

static inline s32 aisys_p_next_action(struct aisys_p_proc_s *proc)
{
    struct aisys_p_action_s *action;
    if (proc != 0) {
        if (proc->action != 0) {
            action = (struct aisys_p_action_s *)fn_800076CC(&proc->state->actions, proc->action);
        } else {
            action = (struct aisys_p_action_s *)fn_800076C4(&proc->state->actions);
        }
        if (action != 0) {
            proc->action = action;
            proc->flags |= 0x80000000;
        } else {
            proc->action = 0;
        }
        return 1;
    }
    return 0;
}

void fn_8007AC0C(void)
{
    fn_80042730();
    if (lbl_80408224 != 0) {
        lbl_80408C4C = 1;
    }
    fn_8007A448();
}

s32 fn_8007AC44(void)
{
    if (lbl_80408C68 != 0 && lbl_80408C48 != 0 && lbl_80408234 != -1) {
        lbl_80408BDC = 1;
        return 1;
    }
    return 0;
}

static inline void fn_8007BD64_inl(u8 *s, u16 *out)
{
    u16 c;

    if (*s != 0) do {
        s = fn_800081CC(&c, s);
        if (c == 0x7E) {
            if (*s == 0) {
                break;
            }
            s = fn_800081CC(&c, s);
        } else {
            *out = fn_8002CD7C(lbl_80408C7C, c);
            if (*out == 0xFFFF) {
                *out = fn_8002CD7C(lbl_80408C7C, 0x3F);
            }
            out++;
        }
    } while (*s != 0);
    *out = 0;
}

extern const f32 lbl_8019BBCC[];
extern const f32 lbl_8019BBD0[];
extern const f32 lbl_8019BBD4[];
extern const f32 lbl_8019BBD8[];

void Text3DEx(void *arg0, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 unused, s32 flags, u8 r, u8 g, u8 b, u8 a)
{
    u8 spans[8][0x100];
    u32 colors[8];
    u16 glyphs[0x100];
    u8 *text = (u8 *)arg0;
    f32 width;
    f32 height;
    s32 i;
    s32 j;
    s32 nspans;

    lbl_8040AF24 = lbl_8019BBCC[0];
    lbl_8040AF20 = lbl_8019BBCC[0];
    if (lbl_80408CA4 == 0 || text == NULL || *text == 0 || lbl_80408A20 != 0) {
        return;
    }

    fn_8007BD64_inl(text, glyphs);
    fn_8002CB94(lbl_80408C7C, sx * lbl_80408CA8, sy * lbl_80408CA8);
    width = NuQFntPrintLen(lbl_80408C7C, glyphs);
    lbl_8040AF24 = width;
    height = NuQFntHeight(lbl_80408C7C);
    lbl_8040AF20 = height;

    y -= height * lbl_8019BBD0[0];
    if (flags & 4) {
        y -= height * lbl_8019BBD0[0];
    } else if (flags & 1) {
        y += height * lbl_8019BBD0[0];
    }
    if (!(flags & 2)) {
        if (flags & 8) {
            x -= width;
        } else {
            x -= width * lbl_8019BBD0[0];
        }
    }

    i = 0;
    j = 0;
    nspans = 0;
    colors[0] = ((u32)a << 24) | (((u32)b >> 1) << 16) | (((u32)g >> 1) << 8) | ((u32)r >> 1);
    while (text[i] != 0) {
        if (text[i] == '~') {
            spans[nspans][j] = 0;
            i++;
            nspans++;
            if (nspans < 8) {
                u8 c = text[i];
                j = 0;
                if (c == '~') {
                    colors[nspans] = ((u32)a << 24) | (((u32)b >> 1) << 16) | (((u32)g >> 1) << 8) | ((u32)r >> 1);
                } else {
                    s32 idx = c - '0';
                    colors[nspans] = ((u32)a << 24) | ((u32)lbl_801BC034[idx] << 16) | ((u32)lbl_801BC028[idx] << 8) | lbl_801BC01C[idx];
                }
            } else {
                nspans--;
            }
        } else {
            spans[nspans][j] = text[i];
            j++;
            if (j > 0x7F) {
                j = 0x7F;
            }
        }
        i++;
    }
    spans[nspans][j] = 0;

    for (i = 0; i <= nspans; i++) {
        f32 sw;
        fn_8007BD64_inl(spans[i], glyphs);
        sw = NuQFntPrintLen(lbl_80408C7C, glyphs);
        if (x <= lbl_8019BBD4[0] && (x + sw) >= lbl_8019BBD8[0] && y >= lbl_8019BBD8[0] && y <= lbl_8019BBD4[0] - height) {
            if (i != 0 || lbl_80408CB0 == 0) {
                fn_8002CD00(lbl_80408C7C, colors[i]);
            }
            fn_8002CC74(lbl_80408C7C, x, y, z);
            x += sw;
            fn_8002CDA8(lbl_80408C7C, glyphs);
        }
    }
}

#define UTF8_BEHIND(c) ((c) >= 0x80 && (c) < 0xC0)

extern unsigned int strlen(char *text) asm("NuStrLen");

int FindNearestBreakAscii(unsigned char *text, int at) {
    int right;
    int left;
    int length;
    int i;

    while (UTF8_BEHIND(text[at])) {
        at--;
    }
    left = right = at;
    length = strlen(text);

    for (i = 0; i <= 10; i++) {
        if (right < length) {

            if (text[right] == ' ' && text[right + 1] != '!' && text[right + 1] != '?') {
                return right;
            }
            if (text[right] == '.' && text[right + 1] != '.') {
                return right;
            }
            if (text[right] == '-' || text[right] == ',') {
                return right;
            }
        }
        if (right < length - 1) {
            right++;
        }
        while (UTF8_BEHIND(text[right])) {
            right++;
        }
        if (left >= 0) {
            if (text[left] == ' ' && text[left + 1] != '!' && text[left + 1] != '?') {
                return left;
            }
            if (text[left] == '.' && text[left + 1] != '.') {
                return left;
            }
            if (text[left] == '-' || text[left] == ',') {
                return left;
            }
            if (left > 0) {
                left--;
            }
        }
        while (UTF8_BEHIND(text[left])) {
            left--;
        }
    }

    if (text[at] == '~') {
        if (at > 0 && text[at - 1] == '~') {
            at--;
        }
    } else if (at > 0 && text[at - 1] == '~' && at > 1 && text[at - 2] != '~') {
        at--;
    }
    return at;
}

s32 LoadGameFont(void *name, void *texname, void *buf, void *end, s32 size)
{
    lbl_80408C7C = fn_8002C460(name, texname, 4, size, buf, end);
    if (lbl_80408C90 != 0) {
        lbl_80408C80 = fn_8002CDF0(lbl_80408C7C, 4, size - 1, buf, end);
    }
    if (lbl_80408C94 != 0) {
        lbl_80408C84 = fn_8002CDF0(lbl_80408C7C, 4, 0x40000, buf, end);
    }
    if (lbl_80408C98 != 0) {
        lbl_80408C88 = fn_8002CDF0(lbl_80408C7C, 0x18, size, buf, end);
    }
    if (lbl_80408C9C != 0) {
        lbl_80408C8C = fn_8002CDF0(lbl_80408C7C, 0x4C, size, buf, end);
    }
    lbl_80408CA4 = 1;
    return lbl_80408C78;
}

void fn_8007BD64(u8 *s, u16 *out)
{
    u16 c;

    if (*s != 0) do {
        s = fn_800081CC(&c, s);
        if (c == 0x7E) {
            if (*s == 0) {
                break;
            }
            s = fn_800081CC(&c, s);
        } else {
            *out = fn_8002CD7C(lbl_80408C7C, c);
            if (*out == 0xFFFF) {
                *out = fn_8002CD7C(lbl_80408C7C, 0x3F);
            }
            out++;
        }
    } while (*s != 0);
    *out = 0;
}

void Text3D(void *text, s32 a1, u8 a2, u8 a3, u8 a4, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5)
{
    Text3DEx(text, f0, f1, f2, f3, f4, f5, a1, a2, a3, a4, 0x80);
}

void Text3DEx2(void *text, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, s32 a1, u8 a2, u8 a3, u8 a4, u8 a5)
{
    void *old;

    if (lbl_80408C80 != NULL) {
        old = lbl_80408C7C;
        lbl_80408C7C = lbl_80408C80;
        fn_8002CB8C(lbl_80408C80);
        Text3DEx(text, f0, f1, f2, f3, f4, f5, a1, a2, a3, a4, a5);
        lbl_80408C7C = old;
        fn_8002CB8C(old);
    }
}

void SetQFont2D(void)
{
    NuQFntSetCoordinateSystem(3);
    fn_8002CB8C(lbl_80408C7C);
    fn_800203A4(lbl_80408C7C, lbl_8019BC44[0]);
}

void fn_8007BF60(void)
{
    u8 *mtl;

    mtl = fn_80024BF0(1);
    lbl_8040AF28 = mtl;
    mtl[0xBE] = 3;
    ((u8 *)lbl_8040AF28)[0xB9] = 1;
    ((u8 *)lbl_8040AF28)[0xBF] = 2;
    ((u8 *)lbl_8040AF28)[0xBB] = 1;
    ((u8 *)lbl_8040AF28)[0xBC] = 1;
    ((u8 *)lbl_8040AF28)[0xC0] = 1;
    ((u8 *)lbl_8040AF28)[0xB8] = 1;
    fn_80024CD4(lbl_8040AF28);
    lbl_80408CB4 = 1;
}

void xConditions(struct nufpar_s *parser)
{
    while (fn_80006398(parser) != 0) {
        struct AICONDITIONDEF_s *def;
        struct AICONDITION_s *cond;
        char *word;
        char *param;
        s32 i;

        NuFParGetWord(parser);
        if (NuStrICmp((char *)parser->word.b, (char *)str_ScriptToken_CloseBrace) == 0) {
            return;
        }
        if (NuStrICmp((char *)parser->word.b, (char *)str_ScriptToken_If) != 0) {
            continue;
        }
        NuFParGetWord(parser);
        def = AIConditionFind((char *)parser->word.b);
        if (def == NULL) {
            continue;
        }
        cond = AIScriptBufferAlloc(lbl_80408CB8, lbl_80408CBC, sizeof(*cond));
        if (cond == NULL) {
            continue;
        }
        memset(cond, 0, sizeof(*cond));
        fn_80007610(lbl_80408CD4, cond);
        cond->def = def;
        NuFParGetWord(parser);
        word = (char *)parser->word.b;

        if (NuStrICmp(word, (char *)str_ScriptToken_Assign) == 0 || NuStrICmp(word, (char *)str_ScriptToken_Equals) == 0) {
            cond->mode.fields.op = AI_COMPARE_EQUAL;
        } else if (NuStrICmp(word, (char *)str_ScriptToken_LessThan) == 0) {
            cond->mode.fields.op = AI_COMPARE_LESS;
        } else if (NuStrICmp(word, (char *)str_ScriptToken_GreaterThan) == 0) {
            cond->mode.fields.op = AI_COMPARE_GREATER;
        } else if (NuStrICmp(word, (char *)str_ScriptToken_NotEquals) == 0) {
            cond->mode.fields.op = AI_COMPARE_NOT_EQUAL;
        } else {
            cond->arg = AIScriptCopyString(word, lbl_80408CB8, lbl_80408CBC);
            NuFParGetWord(parser);
            if (NuStrICmp(word, (char *)str_ScriptToken_Assign) == 0 || NuStrICmp(word, (char *)str_ScriptToken_Equals) == 0) {
                cond->mode.fields.op = AI_COMPARE_EQUAL;
            } else if (NuStrICmp(word, (char *)str_ScriptToken_LessThan) == 0) {
                cond->mode.fields.op = AI_COMPARE_LESS;
            } else if (NuStrICmp(word, (char *)str_ScriptToken_GreaterThan) == 0) {
                cond->mode.fields.op = AI_COMPARE_GREATER;
            } else if (NuStrICmp(word, (char *)str_ScriptToken_NotEquals) == 0) {
                cond->mode.fields.op = AI_COMPARE_NOT_EQUAL;
            }
        }

        NuFParGetWord(parser);
        param = NuStrIStr(word, (char *)str_ScriptToken_ParamLower);
        if (param != NULL) {
            cond->mode.fields.param_idx = NuAToI(param);
            if (cond->mode.fields.param_idx < 4) {
                cond->mode.bits |= AI_COND_USES_PARAM;
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (lbl_80408CC0->params[i].name != NULL && strcasecmp(lbl_80408CC0->params[i].name, word) == 0) {
                    cond->mode.bits |= AI_COND_USES_PARAM;
                    cond->mode.fields.param_idx = i;
                    break;
                }
            }
        }
        if (!(cond->mode.bits & AI_COND_USES_PARAM)) {
            cond->param_value = fn_800077E8(word);
        }

        NuFParGetWord(parser);
        if (NuStrICmp(word, (char *)str_ScriptToken_Goto) == 0) {
            NuFParGetWord(parser);
            cond->state_name = AIScriptCopyString(word, lbl_80408CB8, lbl_80408CBC);
        } else if (NuStrICmp(word, (char *)str_ScriptToken_And) == 0) {
            cond->mode.bits |= AI_COND_AND;
        }
    }
}

void xActions(struct nufpar_s *parser)
{
    while (fn_80006398(parser) != 0) {
        char *param_word;
        struct AIACTIONDEF_s *def;
        struct AIACTION_s *action;
        char params[16][64]; /* Retail allocates 0x400 bytes but checks a 64-token limit. */
        s32 count;
        s32 i;

        NuFParGetWord(parser);
        if (NuStrICmp((char *)parser->word.b, (char *)str_ScriptToken_CloseBrace) == 0) {
            return;
        }

        def = AIActionFind((char *)parser->word.b);
        if (def == NULL) {
            continue;
        }

        action = AIScriptBufferAlloc(lbl_80408CB8, lbl_80408CBC, sizeof(*action));
        if (action == NULL) {
            continue;
        }

        count = 0;
        memset(action, 0, sizeof(*action));
        fn_80007610(&lbl_80408CC4->actions, action);
        action->def = def;

        param_word = (char *)parser->word.b;
        while (NuFParGetWord(parser) != 0 && count < 64) {
            NuStrCpy(params[count++], param_word);
        }

        if (count != 0) {
            action->params = AIScriptBufferAlloc(lbl_80408CB8, lbl_80408CBC, count * sizeof(*action->params));
            if (action->params != NULL) {
                action->param_count = count;
                for (i = 0; i < count; i++) {
                    action->params[i] = AIScriptCopyString(params[i], lbl_80408CB8, lbl_80408CBC);
                }
            }
        }
    }
}

void xState(struct nufpar_s *parser)
{
    if (lbl_80408CC0 != NULL && NuFParGetWord(parser) != 0) {
        lbl_80408CC4 = AIScriptBufferAlloc(lbl_80408CB8, lbl_80408CBC, sizeof(struct AISTATE_s));
        lbl_80408CD0 = &lbl_80408CC4->ref_scripts;
        if (lbl_80408CC4 != NULL) {
            memset(lbl_80408CC4, 0, sizeof(struct AISTATE_s));
            lbl_80408CC4->name = AIScriptCopyString((char *)parser->word.b, lbl_80408CB8, lbl_80408CBC);
            if (NuStrICmp(lbl_80408CC4->name, (char *)"Base") == 0) {
                fn_80007648(&lbl_80408CC0->states, lbl_80408CC4);
            } else {
                fn_80007610(&lbl_80408CC0->states, lbl_80408CC4);
            }
            NuFParPushCom(parser, lbl_801BC040);
            while (fn_80006398(parser) != 0) {
                NuFParGetWord(parser);
                lbl_80408CD4 = &lbl_80408CC4->conditions;
                NuWaterRender(parser);
            }
            NuFParPopCom(parser);
            lbl_80408CD0 = NULL;
            lbl_80408CC4 = NULL;
            lbl_80408CD4 = NULL;
        }
    }
}

/* Retail pool retained from unreconstructed or stripped definitions. */
static const char unk_8019BD88[] = "DERIVEFROMSCRIPT";

static const u32 unk_8019BD9C[4] = { 0x50415241, 0x4D000000, 0x53544154, 0x45000000 };

static const char str_ScriptSource_Script[] __attribute__((section(".rodata"))) = "Script";

static const char str_ScriptSource_Source[] __attribute__((section(".rodata"))) = "Source";

static const char str_ScriptSource_Global[] __attribute__((section(".rodata"))) = "Global";

static const char str_ScriptSource_Level[] __attribute__((section(".rodata"))) = "Level";

static const char str_ScriptState_ReturnState[] = "ReturnState";

static const char str_ScriptCmd_xRefScript[] = "xRefScript";

static const char str_ScriptExt_Scp[] __attribute__((section(".rodata"))) = ".scp";

static const char str_ScriptPath_SubdirFormat[] __attribute__((section(".rodata"))) = "%s\\%s";

static const char str_ScriptPath_ScriptTxtFormat[] = "%s\\script.txt";

static const char str_ScriptPath_ScpFormat[] __attribute__((section(".rodata"))) = "%s.scp";

void xParam(struct nufpar_s *parser)
{
    u32 idx;

    if (lbl_80408CC0 != NULL) {
        idx = NuFParGetInt(parser);
        if (idx < 4 && NuFParGetWord(parser) != 0) {
            lbl_80408CC0->params[idx].name = AIScriptCopyString((char *)parser->word.b, lbl_80408CB8, lbl_80408CBC);
            lbl_80408CC0->params[idx].default_val = NuFParGetFloat(parser);
        }
    }
}

void fn_8007CC34(struct nufpar_s *parser)
{
    s32 done = 0;
    char *str;

    if (lbl_80408CC0 != NULL && lbl_80408CC0->derived_from == NULL) {
        lbl_80408CC0->flags &= ~0x20000000;
        while (!done && fn_80006398(parser) != 0) {
            while (!done && NuFParGetWord(parser) != 0) {
                if (NuStrICmp((char *)parser->word.b, (char *)str_ScriptToken_CloseBrace) == 0) {
                    done = 1;
                } else if ((str = NuStrIStr((char *)parser->word.b, (char *)str_ScriptSource_Script)) != NULL) {
                    str += 7;
                    lbl_80408CC0->derived_from = AIScriptCopyString(str, lbl_80408CB8, lbl_80408CBC);
                } else if (NuStrIStr((char *)parser->word.b, (char *)str_ScriptSource_Source) != NULL) {
                    if (NuStrIStr((char *)parser->word.b, (char *)str_ScriptSource_Global) != NULL) {
                        lbl_80408CC0->flags &= ~0x20000000;
                    } else if (NuStrIStr((char *)parser->word.b, (char *)str_ScriptSource_Level) != NULL) {
                        lbl_80408CC0->flags |= 0x20000000;
                    }
                }
            }
        }
        if (lbl_80408CC0->derived_from != NULL) {
            lbl_80408CC0->flags |= 0x40000000;
        }
    }
}

void AIScriptXRefScript(struct nufpar_s *parser)
{
    struct AIREFSCRIPT_s *ref;
    u32 orig_buf;
    s32 done = 0;

    if (lbl_80408CD0 == NULL) {
        return;
    }

    orig_buf = *lbl_80408CB8;
    ref = AIScriptBufferAlloc(lbl_80408CB8, lbl_80408CBC, sizeof(*ref));
    if (ref == NULL) {
        return;
    }

    memset(ref, 0, sizeof(*ref));
    while (!done && fn_80006398(parser) != 0) {
        while (!done && NuFParGetWord(parser) != 0) {
            char *word = (char *)parser->word.b;
            char *value;

            if (NuStrICmp(word, (char *)str_ScriptToken_CloseBrace) == 0) {
                done = 1;
            } else if ((value = NuStrIStr(word, (char *)str_ScriptSource_Script)) != NULL) {
                value += sizeof(str_ScriptSource_Script);
                ref->name = AIScriptCopyString(value, lbl_80408CB8, lbl_80408CBC);
            } else if ((value = NuStrIStr(word, (char *)str_ScriptState_ReturnState)) != NULL) {
                value += sizeof(str_ScriptState_ReturnState);
                ref->return_state_name = AIScriptCopyString(value, lbl_80408CB8, lbl_80408CBC);
            } else if (NuStrICmp(word, (char *)str_ScriptSection_Conditions) == 0) {
                lbl_80408CD4 = &ref->conditions;
                xConditions(parser);
                lbl_80408CD4 = NULL;
            } else if (NuStrIStr(word, (char *)str_ScriptSource_Source) != NULL) {
                if (NuStrIStr(word, (char *)str_ScriptSource_Global) != NULL) {
                    ref->check_global_scripts = 1;
                } else if (NuStrIStr(word, (char *)str_ScriptSource_Level) != NULL) {
                    ref->check_level_scripts = 1;
                }
            }
        }
    }

    if (ref->name != NULL) {
        if (!ref->check_global_scripts && !ref->check_level_scripts) {
            ref->check_global_scripts = 1;
            ref->check_level_scripts = 1;
        }
        fn_80007610(lbl_80408CD0, ref);
    } else {
        NuWarningProlog((char *)str_SourceFile_AIScriptC, 0x4B8)((char *)str_ScriptCmd_xRefScript);
        *lbl_80408CB8 = orig_buf;
    }
}

struct AISCRIPT_s *AIScriptLoad(char *name, char *path, u32 *buf, u32 *buf_end)
{
    char base[0x40];
    char filename[0x80];
    struct AISCRIPT_s *script = NULL;
    struct nufpar_s *parser;
    struct AISCRIPT_s *sc;
    struct AILIST_s *states;
    struct AISTATE_s *state;
    struct AICONDITION_s *ref;
    char *ext;

    NuStrCpy(base, name);
    ext = NuStrIStr(base, (char *)str_ScriptExt_Scp);
    if (ext != NULL) {
        *ext = 0;
        sprintf(filename, (char *)str_ScriptPath_SubdirFormat, path, name);
        parser = NuFParCreate(filename);
        if (parser != NULL) {
            sc = AIScriptBufferAlloc(buf, buf_end, sizeof(struct AISCRIPT_s));
            script = sc;
            if (script != NULL) {
                memset(script, 0, sizeof(struct AISCRIPT_s));
                sc->name = AIScriptCopyString(base, buf, buf_end);
                lbl_80408CB8 = buf;
                lbl_80408CBC = buf_end;
                lbl_80408CC0 = sc;
                NuFParPushCom(parser, lbl_801BC068);
                /* Keep the state-list address calculation after NuFParPushCom. */
                do {
                    states = &sc->states;
                } while (0);
                goto next_line;
            line:
                NuFParGetWord(parser);
                lbl_80408CD0 = &sc->ref_scripts;
                NuWaterRender(parser);
            next_line:
                if (fn_80006398(parser) != 0) {
                    goto line;
                }
                lbl_80408CB8 = NULL;
                lbl_80408CBC = NULL;
                lbl_80408CC0 = NULL;
                lbl_80408CD0 = NULL;
                for (state = fn_800076C4(states); state != NULL; state = fn_800076CC(states, state)) {
                    for (ref = fn_800076C4(&state->conditions); ref != NULL; ref = fn_800076CC(&state->conditions, ref)) {
                        ref->state = AIScriptFindState(states, ref->state_name);
                    }
                }
            }
            NuFParDestroy(parser);
        }
    }
    return script;
}

static inline void AIScriptCopyConditionFields(struct AICONDITION_s *dst, struct AICONDITION_s *src, u32 *buf,
                                               u32 *buf_end)
{
    dst->param_value = src->param_value;
    dst->mode.fields.op = src->mode.fields.op;
    dst->mode.fields.param_idx = src->mode.fields.param_idx;
    dst->mode.flags.and_next = src->mode.flags.and_next;
    dst->mode.flags.uses_param = src->mode.flags.uses_param;
    dst->arg = AIScriptCopyString(src->arg, buf, buf_end);
    dst->unk14 = src->unk14;
    dst->def = src->def;
    dst->state_name = AIScriptCopyString(src->state_name, buf, buf_end);
    dst->state = src->state;
}

struct AISTATE_s *fn_8007D550(struct AISTATE_s *state, u32 *buf, u32 *buf_end)
{
    struct AISTATE_s *copy = AIScriptBufferAlloc(buf, buf_end, sizeof(*copy));
    if (copy != NULL) {
        struct AICONDITION_s *dst_condition;
        struct AICONDITION_s *condition;
        struct AIACTION_s *action;
        struct AIREFSCRIPT_s *ref;
        copy->name = AIScriptCopyString(state->name, buf, buf_end);

        for (condition = fn_800076C4(&state->conditions); condition != NULL;
             condition = fn_800076CC(&state->conditions, condition)) {
            dst_condition = AIScriptBufferAlloc(buf, buf_end, sizeof(*dst_condition));
            if (dst_condition != NULL) {
                AIScriptCopyConditionFields(dst_condition, condition, buf, buf_end);
                fn_80007610(&copy->conditions, dst_condition);
            }
        }

        for (action = fn_800076C4(&state->actions); action != NULL;
             action = fn_800076CC(&state->actions, action)) {
            struct AIACTION_s *dst = AIScriptBufferAlloc(buf, buf_end, sizeof(*dst));
            if (dst != NULL) {
                s32 i;
                dst->params = AIScriptBufferAlloc(buf, buf_end, action->param_count * sizeof(*dst->params));
                dst->param_count = action->param_count;
                for (i = 0; i < dst->param_count; ++i) {
                    dst->params[i] = AIScriptCopyString(action->params[i], buf, buf_end);
                }

                dst->def = action->def;
                fn_80007610(&copy->actions, dst);
            }
        }

        for (ref = fn_800076C4(&state->ref_scripts); ref != NULL;
             ref = fn_800076CC(&state->ref_scripts, ref)) {
            struct AIREFSCRIPT_s *dst = AIScriptBufferAlloc(buf, buf_end, sizeof(*dst));
            if (dst != NULL) {
                dst->name = AIScriptCopyString(ref->name, buf, buf_end);
                dst->return_state_name = AIScriptCopyString(ref->return_state_name, buf, buf_end);
                dst->check_global_scripts = ref->check_global_scripts;
                dst->check_level_scripts = ref->check_level_scripts;

                for (condition = fn_800076C4(&ref->conditions); condition != NULL;
                     condition = fn_800076CC(&ref->conditions, condition)) {
                    dst_condition = AIScriptBufferAlloc(buf, buf_end, sizeof(*dst_condition));
                    if (dst_condition != NULL) {
                        AIScriptCopyConditionFields(dst_condition, condition, buf, buf_end);
                        fn_80007610(&dst->conditions, dst_condition);
                    }
                }

                fn_80007610(&copy->ref_scripts, dst);
            }
        }
    }
    return copy;
}

s32 fn_8007E064(struct AISCRIPT_s *script, u32 *buf, u32 *buf_end, struct AISYS_s *sys)
{
    struct AISCRIPT_s *parent;
    struct AILIST_s *states;
    struct AISTATE_s *state;
    struct AISTATE_s *parent_state;
    struct AICONDITION_s *cond;
    char *parent_name;
    s32 i;
    u32 level;

    if (script == NULL || (parent_name = script->derived_from) == NULL || !(script->flags & AISCRIPT_DERIVED)) {
        goto done;
    }
    level = script->flags & AISCRIPT_PARENT_IS_LEVEL;
    parent = AIScriptFindParent(sys, parent_name, level, !level);
    if (parent != NULL && parent != script) {
        if (parent->flags & AISCRIPT_DERIVED) {
            return 0;
        }

        states = &script->states;
        for (parent_state = fn_800076C4(&parent->states); parent_state != NULL; parent_state = fn_800076CC(&parent->states, parent_state)) {
            s32 should_copy = 1;
            for (state = fn_800076C4(states); state != NULL; state = fn_800076CC(states, state)) {
                if (NuStrICmp(parent_state->name, state->name) == 0) {
                    should_copy = 0;
                    break;
                }
            }
            if (should_copy) {
                state = fn_8007D550(parent_state, buf, buf_end);
                if (state != NULL) {
                    fn_80007610(states, state);
                }
            }
        }

        for (i = 0; i < 4; i++) {
            if (parent->params[i].name != NULL && script->params[i].name == NULL) {
                script->params[i].name = AIScriptCopyString(parent->params[i].name, buf, buf_end);
                script->params[i].default_val = parent->params[i].default_val;
            }
        }

        for (state = fn_800076C4(states); state != NULL; state = fn_800076CC(states, state)) {
            for (cond = fn_800076C4(&state->conditions); cond != NULL; cond = fn_800076CC(&state->conditions, cond)) {
                cond->state = AIScriptFindState(states, cond->state_name);
            }
        }
    }

    script->flags &= ~AISCRIPT_DERIVED;
done:
    return 1;
}

void AIScriptLoadScriptTxt(char* path, void* arg1, void* arg2, u8* sys)
{
    char names[128][32];
    char filename[128];
    s32 n = 0;
    void* list;
    u8* parser;
    u8* script;
    s32 i;
    s32 done;
    list = sys ? sys + 0x18 : &lbl_8040AF30;
    sprintf(filename, (char *)str_ScriptPath_ScriptTxtFormat, path);
    parser = NuFParCreate(filename);
    if (parser) {
        while (fn_80006398(parser)) {
            NuFParGetWord(parser);
            sprintf(names[n++], (char *)str_ScriptPath_ScpFormat, parser + 0x30a);
        }
        NuFParDestroy(parser);
    }
    for (i = 0; i < n; i++) {
        script = (u8 *)AIScriptLoad(names[i], path, arg1, arg2);
        if (script) {
            fn_80007610(list, script);
            if (sys) *(u32*)(script + 0x3c) |= 0x80000000;
        }
    }
    if (sys) {
        void* lastList = sys + 0x18;
        do {
            done = 1;
            for (script = fn_800076C4(lastList); script; script = fn_800076CC(lastList, script))
                if (!fn_8007E064(script, arg1, arg2, sys)) done = 0;
        } while (!done);
    }
}

void AIScriptFindRefScripts(struct aisys_rr_sys_s *sys, struct aisys_rr_script_s *script)
{
    struct aisys_rr_override_s *ov;
    struct aisys_rr_override_s *nextOv;
    struct aisys_rr_state_s *state;
    struct aisys_rr_cond_s *cond;

    if (sys != 0 && script != 0) {
        for (ov = (struct aisys_rr_override_s *)fn_800076C4(&script->overrides); ov != 0; ov = nextOv) {
            nextOv = (struct aisys_rr_override_s *)fn_800076CC(&script->overrides, ov);
            ov->script = aisys_rr_find_script(sys, ov->scriptName, ov->searchLocal, ov->searchGlobal);
            if (ov->script == 0 || ov->script == script) {
                fn_80007680(&script->overrides, ov);
            } else {
                ov->returnState = aisys_rr_find_state(&script->states, ov->returnStateName);
                for (cond = (struct aisys_rr_cond_s *)fn_800076C4(&ov->condList); cond != 0; cond = (struct aisys_rr_cond_s *)fn_800076CC(&ov->condList, cond)) {
                    if (cond->desc->resolve != 0) {
                        cond->param1 = cond->desc->resolve(sys, cond->param0);
                    }
                }
            }
        }
        for (state = (struct aisys_rr_state_s *)fn_800076C4(&script->states); state != 0; state = (struct aisys_rr_state_s *)fn_800076CC(&script->states, state)) {
            for (ov = (struct aisys_rr_override_s *)fn_800076C4(&state->overrides); ov != 0; ov = nextOv) {
                nextOv = (struct aisys_rr_override_s *)fn_800076CC(&state->overrides, ov);
                ov->script = aisys_rr_find_script(sys, ov->scriptName, ov->searchLocal, ov->searchGlobal);
                if (ov->script == 0 || ov->script == script) {
                    fn_80007680(&script->overrides, ov);
                }
                ov->returnState = aisys_rr_find_state(&script->states, ov->returnStateName);
                for (cond = (struct aisys_rr_cond_s *)fn_800076C4(&ov->condList); cond != 0; cond = (struct aisys_rr_cond_s *)fn_800076CC(&ov->condList, cond)) {
                    if (cond->desc->resolve != 0) {
                        cond->param1 = cond->desc->resolve(sys, cond->param0);
                    }
                }
            }
        }
    }
}

extern void AIScriptFindRefScripts_(aisys_s *system, aiscript_s *script) asm("AIScriptFindRefScripts");
extern NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *link) asm("fn_800076CC");
extern NULISTLNK *NuListGetHead(NULISTHDR *list) asm("fn_800076C4");
extern NULISTHDR global_aiscripts asm("lbl_8040AF30");
extern int NuStrICmp_(char *a, char *b) asm("NuStrICmp");

static inline aistate_s *AIStateFind(char *name, aiscript_s *script) {
    aistate_s *state;

    state = NuListGetHead(&script->states);
    if (name == 0) {
        return 0;
    }
    while (state) {
        if (NuStrICmp_(name, state->name) == 0) {
            return state;
        }
        state = NuListGetNext(&script->states, state);
    }
    return 0;
}

void AIScriptInitConditions(aisys_s *system) {
    aiscript_s *script;
    aistate_s *state;
    AISCRIPTCONDITION_s *condition;

    script = NuListGetHead(&global_aiscripts);
    if (system) {
        for (script = NuListGetHead(&system->scripts); script; script = NuListGetNext(&system->scripts, script)) {
            for (state = NuListGetHead(&script->states); state; state = NuListGetNext(&script->states, state)) {
                for (condition = NuListGetHead(&state->conditions); condition; condition = NuListGetNext(&state->conditions, condition)) {
                    if (condition->type->init) {
                        condition->value = condition->type->init(system, condition->text);
                    }
                }
            }
            script->base = AIStateFind("Base", script);
            AIScriptFindRefScripts_(system, script);
        }
    }
    for (script = NuListGetHead(&global_aiscripts); script; script = NuListGetNext(&global_aiscripts, script)) {
        for (state = NuListGetHead(&script->states); state; state = NuListGetNext(&script->states, state)) {
            for (condition = NuListGetHead(&state->conditions); condition; condition = NuListGetNext(&state->conditions,
                condition)) {
                if (condition->type->init) {
                    condition->value = condition->type->init(system, condition->text);
                }
            }
        }
        script->base = AIStateFind("Base", script);
        AIScriptFindRefScripts_(system, script);
    }
}

s32 AIScriptSetStateByName(void *procArg, void *nameArg)
{
    struct aisys_proc_s *proc = (struct aisys_proc_s *)procArg;
    char *name = (char *)nameArg;
    struct aisys_state_s *state;

    if (name != 0 && proc != 0 && proc->script != 0) {
        state = aisys_find_state(proc->script, name);
        if (state != 0) {
            aisys_set_state(proc, state);
            return 1;
        }
    }
    return 0;
}

void AIScriptProcessorInit(struct aisys_init_sys_s *sys, void *packet, struct aisys_init_proc_s *proc,
    struct aisys_init_override_s *overrideData, char *scriptName, char *stateName, s32 useDefault,
    struct aisys_init_script_s *script, struct aisys_init_state_s *state)
{
    s32 i;

    if (proc != 0) {
        if (script == 0) {
            script = aisys_find_script_init(sys, scriptName, useDefault);
        }
        if (script != 0) {
            proc->unk10 = 0;
            proc->script = script;
            if (proc->rootScript == 0) {
                proc->rootScript = script;
            }
            if (overrideData != 0) {
                for (i = 0; i < 4; i++) {
                    proc->vars[i] = overrideData->vars[i];
                }
                for (i = 0; i < 4; i++) {
                    if (!((u64)overrideData->varMask & ((u64)2 << i))) {
                        proc->vars[i] = script->vars[i].value;
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    proc->vars[i] = script->vars[i].value;
                }
            }
            if (state == 0) {
                if (stateName != 0) {
                    state = aisys_find_state_init(script, stateName);
                }
            }
            if (state != 0) {
                aisys_set_state_init(proc, state);
            } else {
                AIScriptSetStateByName(proc, (char *)"Base");
            }
        }
        proc->unk44 = 0;
        proc->unk45 = 0;
        proc->unk48 = 0.0f;
        proc->unk4C = 0;
    }
}

struct aisys_cond_s *fn_8007EFA0(void *sys, void *condList, void *unused, void *packet, struct aisys_proc_cond_s *proc, f32 time)
{
    struct aisys_cond_s *cond;
    f32 val = 0.0f;
    f32 cmpVal;
    s32 ok;

    if (proc != 0 && condList != 0) {
        cond = (struct aisys_cond_s *)fn_800076C4(condList);
        while (cond != 0) {
            ok = 0;
            if (cond->desc != 0) {
                if (cond->desc->fn != 0) {
                    val = cond->desc->fn(sys, proc, packet, cond->param0, cond->param1);
                }
                if (cond->isVar) {
                    cmpVal = proc->vars[cond->varIdx];
                } else {
                    cmpVal = cond->value;
                }
                switch (cond->op) {
                    case 0:
                        if (val == cmpVal) ok = 1;
                        break;
                    case 1:
                        if (val < cmpVal) ok = 1;
                        break;
                    case 2:
                        if (val > cmpVal) ok = 1;
                        break;
                    case 3:
                        if (val != cmpVal) ok = 1;
                        break;
                }
            }
            if (ok) {
                if (!cond->isAnd) {
                    return cond;
                }
                cond = (struct aisys_cond_s *)fn_800076CC(condList, cond);
                continue;
            } else {
                while (cond != 0 && cond->isAnd) {
                    cond = (struct aisys_cond_s *)fn_800076CC(condList, cond);
                }
                if (cond == 0) {
                    break;
                }
            }
            cond = (struct aisys_cond_s *)fn_800076CC(condList, cond);
        }
    }
    return 0;
}

s32 fn_8007F130(void *sys, void *obj, void *packet, void *procArg, f32 time)
{
    struct aisys_p_proc_s *proc = procArg;
    struct aisys_p_override_s *ov;
    struct aisys_p_cond_s *cond;
    struct aisys_p_state_s *state;

    if (sys != 0 && proc != 0 && proc->script != 0 && proc->stackDepth < 4) {
        ov = fn_800076C4(proc->script->overrides);
        if (ov != 0) {
            struct aisys_p_override_s **stack = proc->stack;

            for (; ov != 0; ov = fn_800076CC(proc->script->overrides, ov)) {
                void *conds = ov->condList;

                if (fn_800076C4(conds) == 0 || fn_8007EFA0(sys, conds, obj, packet, (void *)proc, time) != 0) {
                    cond = (void *)fn_8007EFA0(sys, ov->subScript->baseState->conds, obj, packet, (void *)proc, time);
                    if (cond != 0 && cond->targetState != ov->subScript->baseState) {
                        stack[proc->stackDepth++] = ov;
                        AIScriptProcessorInit(sys, packet, (void *)proc, 0, 0, 0, 0,
                            (void *)ov->subScript, (void *)cond->targetState);
                        return 1;
                    }
                }
            }
        }

        state = proc->state;
        if (state != 0) {
            ov = fn_800076C4(state->overrides);
            if (ov != 0) {
                struct aisys_p_override_s **stack = proc->stack;

                for (; ov != 0; ov = fn_800076CC(state->overrides, ov)) {
                    void *conds = ov->condList;

                    if (fn_800076C4(conds) == 0 || fn_8007EFA0(sys, conds, obj, packet, (void *)proc, time) != 0) {
                        cond = (void *)fn_8007EFA0(sys, ov->subScript->baseState->conds, obj, packet, (void *)proc, time);
                        if (cond != 0 && cond->targetState != ov->subScript->baseState) {
                            stack[proc->stackDepth++] = ov;
                            AIScriptProcessorInit(sys, packet, (void *)proc, 0, 0, 0, 0,
                                (void *)ov->subScript, (void *)cond->targetState);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

void AIScriptProcess(void *sysArg, void *arg1, void *packetArg, void *procArg, f32 time)
{
    struct aisys_p_sys_s *sys = (struct aisys_p_sys_s *)sysArg;
    struct aisys_p_packet_s *packet = (struct aisys_p_packet_s *)packetArg;
    struct aisys_p_proc_s *proc = (struct aisys_p_proc_s *)procArg;
    s32 i;
    struct aisys_p_override_s *ov;
    void *overrideData;
    struct aisys_p_cond_s *cond;

    if (proc == 0) {
        return;
    }
    proc->timer += time;
    for (i = 0; i < proc->stackDepth; i++) {
        ov = proc->stack[i];
        if (fn_800076C4(&ov->condList) != 0 && fn_8007EFA0(sys, &ov->condList, arg1, packet, proc, time) == 0) {
            proc->stackDepth = i;
            if (proc->stackDepth == 0) {
                if (packet->charIdx == 0xff) {
                    overrideData = 0;
                } else {
                    overrideData = (void *)(sys->charTable + packet->charIdx * 0xa8);
                }
                AIScriptProcessorInit(sys, packet, proc, overrideData, 0, 0, 0, proc->rootScript, ov->returnState);
            } else {
                goto pop_nested_ref;
            }
            break;
        }
    }
after_ref_check:
    if (proc->stackDepth != 0 && proc->nextState == 0) {
        if (proc->script->baseState == proc->state) {
            ov = proc->stack[proc->stackDepth - 1];
            proc->stackDepth--;
            if (proc->stackDepth != 0) {
                AIScriptProcessorInit(sys, packet, proc, 0, 0, 0, 0, proc->stack[proc->stackDepth - 1]->subScript, ov->returnState);
                if (0) {
pop_nested_ref:
                    AIScriptProcessorInit(sys, packet, proc, 0, 0, 0, 0, proc->stack[proc->stackDepth - 1]->subScript, ov->returnState);
                    goto after_ref_check;
                }
            } else {
                if (packet->charIdx == 0xff) {
                    overrideData = 0;
                } else {
                    overrideData = (void *)(sys->charTable + packet->charIdx * 0xa8);
                }
                AIScriptProcessorInit(sys, packet, proc, overrideData, 0, 0, 0, proc->rootScript, ov->returnState);
            }
        }
    }
    if (proc->nextState != 0) {
        aisys_p_set_state(proc, proc->nextState);
        proc->nextState = 0;
    } else if (proc->state == 0) {
        aisys_p_set_state(proc, (struct aisys_p_state_s *)fn_800076C4(&proc->script->states));
    }
    if (proc->state != 0) {
action_loop:
        {
            struct aisys_p_action_s *action = proc->action;
            s32 first;
            if (action != 0) {
                if (action->desc != 0 && action->desc->fn != 0) {
                    if ((s32)proc->flags < 0) {
                        proc->unk40 = 0.0f;
                        if (packet != 0) {
                            packet->unkB0 = 0;
                            packet->unk130 = 0;
                            packet->unkB2 = 0;
                            packet->unkB3 = 0;
                            packet->unkB8 = 0.0f;
                            packet->unkB4 = 0;
                            packet->unkBC = 0.0f;
                            packet->unk134 = 0.0f;
                            if (lbl_80408D28 != 0) {
                                lbl_80408D28(sys, packet, proc);
                            }
                        }
                        first = 1;
                        proc->flags &= ~0x80000000;
                    } else {
                        first = 0;
                    }
                    if (action->desc->fn(sys, proc, packet, action->params, action->paramCount, first, time) == 0) {
                        goto actions_done;
                    }
                } else {
                    proc->flags &= ~0x80000000;
                }
                if ((s32)proc->flags < 0) {
                    goto action_loop;
                }
                if (aisys_p_next_action(proc)) {
                    goto action_loop;
                }
            }
        }
    }
actions_done:
    if (!fn_8007F130(sys, arg1, packet, proc, time)) {
        f32 prevTimer = proc->interruptTimer;
        if (prevTimer > 0.0f) {
            proc->interruptTimer -= time;
        }
        if (prevTimer > 0.0f && proc->interruptTimer <= 0.0f && proc->interruptState != 0) {
            aisys_p_set_state(proc, proc->interruptState);
            proc->unk44 = 0;
            proc->interruptState = 0;
        } else if (proc->state != 0) {
            cond = (struct aisys_p_cond_s *)fn_8007EFA0(sys, &proc->state->conds, arg1, packet, proc, time);
            if (cond != 0) {
                aisys_p_set_state(proc, cond->targetState);
            }
        }
    }
}

static const char str_ScriptParam_MinTime[] __attribute__((section(".rodata"))) = "mintime";
static const char str_ScriptParam_MaxTime[] __attribute__((section(".rodata"))) = "maxtime";

s32 Action_Idle(void* sys, struct aiparamproc_s* processor, void* packet, char** params, s32 count, s32 firstTime, f32 elapsed)
{
    f32 min = 0.0f;
    f32 max = min;
    s32 i;
    if (firstTime) {
        for (i = 0; i < count; i++) {
            char* found = NuStrIStr(params[i],(char *)str_ScriptParam_MinTime);
            if (found) { found += 8; min = aiParamFloat(processor,found); }
            else if ((found = NuStrIStr(params[i],(char *)str_ScriptParam_MaxTime))) { found += 8; max = aiParamFloat(processor,found); }
            else processor->actionTimer = aiParamFloat(processor,params[0]);
        }
        if (processor->actionTimer == 0.0f) {
            if (min != 0.0f && max != 0.0f) processor->actionTimer = fn_8000C038() * (max - min) + min;
            else processor->actionTimer = 0.01f;
        }
    } else if (processor->actionTimer > min) {
        processor->actionTimer -= elapsed;
        if (processor->actionTimer <= min) {
            processor->actionTimer = min;
            return 1;
        }
    }
    return 0;
}

s32 Action_FollowOpponent(void* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    s32 i;
    u8* target;
    if (!packet) return 1;
    if (firstTime) {
        for (i = 0; i < count; i++) {
            if (lbl_80408D2C && lbl_80408D2C(params[i], packet + 0xb0)) continue;
            *(f32*)(packet + 0x134) = aiParamFloat(processor, params[i]);
        }
    }
    target = *(u8**)(packet + 0x64);
    if (target && *(u8**)(target + 4)) {
        struct aimoveview_s* ai = *(struct aimoveview_s**)(target + 4);
        AIMoveInstruction(packet, &ai->field124, ai->field9c, &ai->field10c, 1, *(f32*)(packet + 0x134));
    }
    return 0;
}

static const char str_ScriptParam_Face[] __attribute__((section(".rodata"))) = "face";

s32 Action_MoveAwayFromOpponent(u8* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    s32 i;
    u8* target;
    if (!packet) return 1;
    if (firstTime) {
        for (i = 0; i < count; i++) {
            if (lbl_80408D2C && lbl_80408D2C(params[i], packet + 0xb0)) continue;
            if (!NuStrICmp(params[i], (char *)str_ScriptParam_Face)) packet[0xb2] = 1;
            else *(f32*)(packet + 0x134) = aiParamFloat(processor, params[i]);
        }
    }
    target = *(u8**)(packet + 0x64);
    if (target && *(u8**)(target + 4)) {
        struct aimoveview_s* ai = *(struct aimoveview_s**)(target + 4);
        AIMoveInstruction(packet, &ai->field124, ai->field9c, &ai->field10c, 2, *(f32*)(packet + 0x134));
        if (packet[0xb2]) *(void**)(packet + 0x19c) = *(u8**)(packet + 0x64) + 0x6c;
    }
    return 0;
}

s32 Action_FollowPlayer(u8* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    s32 i;
    u8* target;
    if (!packet || !sys || !*(void**)(sys + 0x1380)) return 1;
    if (firstTime) {
        for (i = 0; i < count; i++) {
            if (lbl_80408D2C && lbl_80408D2C(params[i], packet + 0xb0)) continue;
            *(f32*)(packet + 0x134) = aiParamFloat(processor, params[i]);
        }
    }
    target = *(u8**)(sys + 0x1380);
    if (target) {
        struct aimoveview_s* ai = *(struct aimoveview_s**)(target + 4);
        AIMoveInstruction(packet, &ai->field124, ai->field9c, &ai->field10c, 1, *(f32*)(packet + 0x134));
    }
    return 0;
}

static const char str_ScriptDir_AntiClockwise_2[] = "ANTICLOCKWISE";
static const char str_ScriptDir_Clockwise_2[] = "CLOCKWISE";
static const char str_ScriptDir_Reverse_2[] __attribute__((section(".rodata"))) = "REVERSE";
static const char str_ScriptParam_Facing[] __attribute__((section(".rodata"))) = "facing";

s32 Action_CirclePlayer(u8* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    s32 i;
    u8* target;
    if (!packet || !sys || !*(void**)(sys + 0x1380)) return 1;
    if (firstTime) {
        for (i = 0; i < count; i++) {
            if (lbl_80408D2C && lbl_80408D2C(params[i], packet + 0xb0)) continue;
            if (!NuStrICmp(params[i], (char *)str_ScriptDir_AntiClockwise_2)) *(u32*)(packet + 0x1a0) &= ~0x400000;
            else if (!NuStrICmp(params[i], (char *)str_ScriptDir_Clockwise_2)) *(u32*)(packet + 0x1a0) |= 0x400000;
            else if (!NuStrICmp(params[i], (char *)str_ScriptDir_Reverse_2)) {
                ((struct aicircleflags_s*)(packet + 0x1a0))->direction = !((struct aicircleflags_s*)(packet + 0x1a0))->direction;
            }
            else if (!NuStrICmp(params[i], (char *)str_ScriptParam_Facing)) packet[0xb2] = 1;
            else *(f32*)(packet + 0x134) = aiParamFloat(processor, params[i]);
        }
    }
    target = *(u8**)(sys + 0x1380);
    if (target) {
        struct aimoveview_s* ai = *(struct aimoveview_s**)(target + 4);
        AIMoveInstruction(packet, &ai->field124, ai->field9c, &ai->field10c, 3, *(f32*)(packet + 0x134));
        if (packet[0xb2]) *(void**)(packet + 0x19c) = *(u8**)(packet + 0x64) + 0x6c;
    }
    return 0;
}

s32 Action_CircleOpponent(u8* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    s32 i;
    u8* target;
    if (!packet) return 1;
    if (firstTime) {
        for (i = 0; i < count; i++) {
            if (lbl_80408D2C && lbl_80408D2C(params[i], packet + 0xb0)) continue;
            if (!NuStrICmp(params[i], (char *)str_ScriptDir_AntiClockwise_2)) *(u32*)(packet + 0x1a0) &= ~0x400000;
            else if (!NuStrICmp(params[i], (char *)str_ScriptDir_Clockwise_2)) *(u32*)(packet + 0x1a0) |= 0x400000;
            else if (!NuStrICmp(params[i], (char *)str_ScriptDir_Reverse_2)) {
                ((struct aicircleflags_s*)(packet + 0x1a0))->direction = !((struct aicircleflags_s*)(packet + 0x1a0))->direction;
            }
            else if (!NuStrICmp(params[i], (char *)str_ScriptParam_Facing)) packet[0xb2] = 1;
            else *(f32*)(packet + 0x134) = aiParamFloat(processor, params[i]);
        }
    }
    target = *(u8**)(packet + 0x64);
    if (target && *(u8**)(target + 4)) {
        struct aimoveview_s* ai = *(struct aimoveview_s**)(target + 4);
        AIMoveInstruction(packet, &ai->field124, ai->field9c, &ai->field10c, 3, *(f32*)(packet + 0x134));
        if (packet[0xb2]) *(void**)(packet + 0x19c) = *(u8**)(packet + 0x64) + 0x6c;
    }
    return 0;
}

s32 Action_MoveAwayFromPlayer(u8* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    s32 i;
    u8* target;
    if (!packet) return 1;
    if (firstTime) {
        for (i = 0; i < count; i++) {
            if (lbl_80408D2C && lbl_80408D2C(params[i], packet + 0xb0)) continue;
            if (!NuStrICmp(params[i], (char *)str_ScriptParam_Face)) packet[0xb2] = 1;
            else *(f32*)(packet + 0x134) = aiParamFloat(processor, params[i]);
        }
    }
    target = *(u8**)(sys + 0x1380);
    if (target) {
        struct aimoveview_s* ai = *(struct aimoveview_s**)(target + 4);
        AIMoveInstruction(packet, &ai->field124, ai->field9c, &ai->field10c, 2, *(f32*)(packet + 0x134));
    }
    return 0;
}

s32 Action_RetreatFromOpponent(void* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    s32 i;
    u8* target;
    if (!packet) return 1;
    if (firstTime) {
        *(f32*)(packet + 0x134) = 1.0f;
        for (i = 0; i < count; i++) {
            if (lbl_80408D2C && lbl_80408D2C(params[i], packet + 0xb0)) continue;
            *(f32*)(packet + 0x134) = aiParamFloat(processor, params[i]);
        }
    }
    target = *(u8**)(packet + 0x64);
    if (target && *(u8**)(target + 4)) {
        struct aimoveview_s* ai = *(struct aimoveview_s**)(target + 4);
        AIMoveInstruction(packet, &ai->field124, ai->field9c, &ai->field10c, 2, *(f32*)(packet + 0x134));
    }
    return 0;
}

s32 Action_RetreatFromNearestOpponent(void* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    s32 i;
    u8* target;
    if (!packet) return 1;
    if (firstTime) {
        *(f32*)(packet + 0x134) = 1.0f;
        for (i = 0; i < count; i++) {
            if (lbl_80408D2C && lbl_80408D2C(params[i], packet + 0xb0)) continue;
            *(f32*)(packet + 0x134) = aiParamFloat(processor, params[i]);
        }
    }
    target = *(u8**)(packet + 0x54);
    if (target) {
        struct aimoveview_s* ai = *(struct aimoveview_s**)(target + 4);
        AIMoveInstruction(packet, &ai->field124, ai->field9c, &ai->field10c, 2, *(f32*)(packet + 0x134));
    }
    return 0;
}

static const char str_ScriptParam_FaceOffset[] = "faceoffset";

s32 Action_FaceOpponent(void* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime, f32 elapsed)
{
    f32 min = 0.0f;
    f32 max = min;
    s32 i;
    if (!packet) return 1;
    if (firstTime) {
        packet[0xb2] = 0;
        for (i = 0; i < count; i++) {
            char* found;
            found = NuStrIStr(params[i],(char *)str_ScriptParam_MinTime);
            if (found) { found += 8; min = aiParamFloat(processor,found); }
            else if ((found = NuStrIStr(params[i],(char *)str_ScriptParam_MaxTime))) { found += 8; max = aiParamFloat(processor,found); }
            else if ((found = NuStrIStr(params[i],(char *)str_ScriptParam_FaceOffset))) { found += 11; *(f32*)(packet + 0xb8) = aiParamFloat(processor,found); }
            else processor->actionTimer = aiParamFloat(processor,params[i]);
        }
        if (processor->actionTimer == 0.0f) {
            if (min != 0.0f && max != 0.0f) processor->actionTimer = fn_8000C038() * (max - min) + min;
            else processor->actionTimer = 0.01f;
        }
    }
    {
        struct aifaceobj_s* opponent = *(struct aifaceobj_s**)(packet + 0x64);
        if (opponent && opponent->field4) {
            if (*(f32*)(packet + 0xb8) == 0.0f) *(void**)(packet + 0x19c) = &opponent->position;
            else {
                struct aimovevec_s direction;
                struct aifaceobj_s* object = *(struct aifaceobj_s**)(packet + 0x50);
                direction.x = opponent->position.z - object->position.z;
                {
                    f32 objectX = object->position.x;
                    f32 opponentX = opponent->position.x;
                    direction.y = 0.0f;
                    direction.z = objectX - opponentX;
                }
                NuVecNorm(&direction,&direction);
                {
                    struct aifaceobj_s* target = *(struct aifaceobj_s**)(packet + 0x64);
                    *(f32*)(packet + 0xc0) = direction.x * *(f32*)(packet + 0xb8) + target->position.x;
                    *(f32*)(packet + 0xc4) = target->position.y;
                    *(f32*)(packet + 0xc8) = direction.z * *(f32*)(packet + 0xb8) + target->position.z;
                    *(void**)(packet + 0x19c) = packet + 0xc0;
                }
            }
        }
    }
    if (processor->actionTimer > 0.0f) {
        processor->actionTimer -= elapsed;
        if (processor->actionTimer <= 0.0f) {
            processor->actionTimer = 0.0f;
            return 1;
        }
    }
    return 0;
}

static const char str_ScriptParam_False[] __attribute__((section(".rodata"))) = "false";

s32 Action_SetViewDistance(struct aisysview_s* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    u8* object;
    if (packet && (object = *(u8**)(packet + 0x50)) && *(void**)(packet + 0x10c) && *(void**)(packet + 0x110) && firstTime) {
        if (packet[0xa6] != 0xff) {
            struct aicreatureview_s* creature = sys->creatures + packet[0xa6];
            *(f32*)(object + 0x234) = creature->field98;
        } else if (lbl_80408D3C) {
            *(f32*)(*(u8**)(packet + 0x50) + 0x234) = ((f32 (*)(s32))lbl_80408D3C)(**(s16**)(object + 0x60));
        } else {
            *(f32*)(object + 0x234) = 1.0f;
        }
        if (count && NuStrICmp(params[0], (char *)str_ScriptToken_Default))
            *(f32*)(*(u8**)(packet + 0x50) + 0x234) = aiParamFloat(processor, params[0]);
    }
    return 1;
}

s32 Action_SetMinViewHeight(struct aisysview_s* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    u8* object;
    if (packet && (object = *(u8**)(packet + 0x50)) && *(void**)(packet + 0x10c) && *(void**)(packet + 0x110) && firstTime) {
        if (packet[0xa6] != 0xff) {
            struct aicreatureview_s* creature = sys->creatures + packet[0xa6];
            *(f32*)(object + 0x240) = creature->fielda4;
        } else if (lbl_80408D48) {
            *(f32*)(*(u8**)(packet + 0x50) + 0x240) = ((f32 (*)(s32))lbl_80408D48)(**(s16**)(object + 0x60));
        } else {
            *(f32*)(object + 0x240) = 1.0f;
        }
        if (count && NuStrICmp(params[0], (char *)str_ScriptToken_Default))
            *(f32*)(*(u8**)(packet + 0x50) + 0x240) = aiParamFloat(processor, params[0]);
    }
    return 1;
}

s32 Action_SetMaxViewHeight(struct aisysview_s* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    u8* object;
    if (packet && (object = *(u8**)(packet + 0x50)) && *(void**)(packet + 0x10c) && *(void**)(packet + 0x110) && firstTime) {
        if (packet[0xa6] != 0xff) {
            struct aicreatureview_s* creature = sys->creatures + packet[0xa6];
            *(f32*)(object + 0x23c) = creature->fielda0;
        } else if (lbl_80408D44) {
            *(f32*)(*(u8**)(packet + 0x50) + 0x23c) = ((f32 (*)(s32))lbl_80408D44)(**(s16**)(object + 0x60));
        } else {
            *(f32*)(object + 0x23c) = 1.0f;
        }
        if (count && NuStrICmp(params[0], (char *)str_ScriptToken_Default))
            *(f32*)(*(u8**)(packet + 0x50) + 0x23c) = aiParamFloat(processor, params[0]);
    }
    return 1;
}

s32 Action_SetHearDistance(struct aisysview_s* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    u8* object;
    if (packet && (object = *(u8**)(packet + 0x50)) && *(void**)(packet + 0x10c) && *(void**)(packet + 0x110) && firstTime) {
        if (packet[0xa6] != 0xff) {
            struct aicreatureview_s* creature = sys->creatures + packet[0xa6];
            *(f32*)(object + 0x238) = creature->field9c;
        } else if (lbl_80408D40) {
            *(f32*)(*(u8**)(packet + 0x50) + 0x238) = ((f32 (*)(s32))lbl_80408D40)(**(s16**)(object + 0x60));
        } else {
            *(f32*)(object + 0x238) = 1.0f;
        }
        if (count && NuStrICmp(params[0], (char *)str_ScriptToken_Default))
            *(f32*)(*(u8**)(packet + 0x50) + 0x238) = aiParamFloat(processor, params[0]);
    }
    return 1;
}

s32 Action_GoToNode(void* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    struct aimovevec_s out;
    struct aipathnodeview_s* node;
    if (packet && *(void**)(packet + 0x50) && *(void**)(packet + 0x10c) && *(void**)(packet + 0x110)) {
        if (firstTime) {
            if (count) {
                struct aipathnodeview_s* selected;
                s32 i;
                for (i = 1; i < count; i++) {
                    if (!lbl_80408D2C || !lbl_80408D2C(params[i], packet + 0xb0))
                        *(f32*)(packet + 0x134) = aiParamFloat(processor, params[i]);
                }
                selected = AIPathFindNode(sys,*(void**)(packet + 0x10c),params[0]);
                *(void**)(packet + 0xb4) = selected;
                node = selected;
                if (node && node->count) {
                    u8* path = *(u8**)(packet + 0x10c);
                    u8* connection;
                    s32 nodeIndex = node - *(struct aipathnodeview_s**)(path + 0x78);
                    *(u8**)(packet + 0xcc) = path;
                    connection = node->connections[0];
                    *(u8**)(packet + 0xd0) = connection;
                    if (connection[0] == nodeIndex) *(f32*)(packet + 0xdc) = 0.0f;
                    else *(f32*)(packet + 0xdc) = 1.0f;
                    packet[0xd4] = 0;
                    *(u32*)(packet + 0xd8) |= 0x8000;
                    *(f32*)(packet + 0xe0) = 0.0f;
                    AIMoveInstruction(packet,&selected->field4,0.0f,packet + 0xcc,1,*(f32*)(packet + 0x134));
                } else return 1;
            }
        } else {
            node = *(struct aipathnodeview_s**)(packet + 0xb4);
            if (node) {
                f32 distance = fn_8000CDFC(packet + 0x100,&node->field4,&out);
                AIMoveInstruction(packet,&node->field4,0.0f,packet + 0xcc,1,*(f32*)(packet + 0x134));
                if (distance < node->field14) return 1;
            } else return 1;
        }
        goto finished;
    }
    return 1;
finished:
    return 0;
}

s32 Action_GoToNodeRandom(void* sys, void* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    struct aimovevec_s out;
    struct aipathnodeview_s* node;
    if (packet && *(void**)(packet + 0x50) && *(void**)(packet + 0x10c) && *(void**)(packet + 0x110)) {
        if (firstTime) {
            if (count) {
                struct aipathnodeview_s* selected;
                s32 index = (s32)((f32)count * fn_8000C038());
                if (index >= count) index = count - 1;
                selected = AIPathFindNode(sys,*(void**)(packet + 0x10c),params[index]);
                *(void**)(packet + 0xb4) = selected;
                node = selected;
                if (node && node->count) {
                    u8* path = *(u8**)(packet + 0x10c);
                    u8* connection;
                    s32 nodeIndex = node - *(struct aipathnodeview_s**)(path + 0x78);
                    *(u8**)(packet + 0xcc) = path;
                    connection = node->connections[0];
                    *(u8**)(packet + 0xd0) = connection;
                    if (connection[0] == nodeIndex) *(f32*)(packet + 0xdc) = 0.0f;
                    else *(f32*)(packet + 0xdc) = 1.0f;
                    packet[0xd4] = 0;
                    *(u32*)(packet + 0xd8) |= 0x8000;
                    *(f32*)(packet + 0xe0) = 0.0f;
                    AIMoveInstruction(packet,&selected->field4,0.0f,packet + 0xcc,1,*(f32*)(packet + 0x134));
                } else return 1;
            }
        } else {
            node = *(struct aipathnodeview_s**)(packet + 0xb4);
            if (node) {
                f32 distance = fn_8000CDFC(packet + 0x100,&node->field4,&out);
                AIMoveInstruction(packet,&node->field4,0.0f,packet + 0xcc,1,*(f32*)(packet + 0x134));
                if (distance < node->field14) return 1;
            } else return 1;
        }
        goto finished;
    }
    return 1;
finished:
    return 0;
}

s32 Action_GoToOrigin(struct aisysview_s* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    struct aimovevec_s out;
    struct aicreatureview_s* creature;
    u8* object;
    s32 i;
    if (!packet || !(object = *(u8**)(packet + 0x50)) || !*(void**)(packet + 0x10c) || !*(void**)(packet + 0x110) || !(*(u32*)(object + 0x208) & 0x400) || packet[0xa6] == 0xff) return 1;
    creature = sys->creatures + packet[0xa6];
    if (firstTime) {
        *(f32*)(packet + 0x134) = 0.2f;
        if (count) {
            for (i = 0; i < count; i++)
                if (!lbl_80408D2C || !lbl_80408D2C(params[i],packet + 0xb0))
                    *(f32*)(packet + 0x134) = aiParamFloat(processor,params[i]);
        }
        AIMoveInstruction(packet,(u8*)creature + 0x30,0.0f,(u8*)creature + 0x40,1,*(f32*)(packet + 0x134));
        *(f32*)(packet + 0xc0) = 0.0f;
        *(f32*)(packet + 0xc4) = 0.0f;
        *(f32*)(packet + 0xc8) = 1.0f;
        NuVecRotateY(packet + 0xc0,packet + 0xc0,*(s32*)((u8*)creature + 0x3c));
        NuVecAdd(packet + 0xc0,packet + 0xc0,(u8*)creature + 0x30);
    } else {
        f32 distance;
        AIMoveInstruction(packet,(u8*)creature + 0x30,0.0f,(u8*)creature + 0x40,1,*(f32*)(packet + 0x134));
        distance = fn_8000CDFC(packet + 0x100,(u8*)creature + 0x30,&out);
        if (distance < *(f32*)(packet + 0x134) * *(f32*)(packet + 0x134)) {
            *(void**)(packet + 0x19c) = packet + 0xc0;
            return 1;
        }
    }
    return 0;
}

static const char str_ScriptParam_Name[] __attribute__((section(".rodata"))) = "name";
static const char str_ScriptParam_Personal[] = "personal";
static const char str_ScriptParam_Indexed[] __attribute__((section(".rodata"))) = "indexed";
static const char str_ScriptParam_Random[] __attribute__((section(".rodata"))) = "random";
static const char str_ScriptLocator_IndexFormat[] __attribute__((section(".rodata"))) = "%s_%d";
static const char str_ScriptLocator_NameFormat[] __attribute__((section(".rodata"))) = "%s_%s";

s32 Action_SetLocator(void* sys, void* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    char filename[64];
    s32 a = 0;
    s32 b = 0;
    s32 n = 0;
    char* name = 0;
    u8* object;
    s32 i;
    if (packet && (object = *(u8**)(packet + 0x50)) && *(void**)object && *(void**)(packet + 0x10c) && *(void**)(packet + 0x110) && firstTime) {
        *(void**)(packet + 0xfc) = 0;
        if (count) {
            for (i = 0; i < count; i++) {
                char* found = NuStrIStr(params[i],(char *)str_ScriptParam_Name);
                if (found) name = found + 5;
                else if (NuStrIStr(params[i],(char *)str_ScriptParam_Personal)) a = 1;
                else if (NuStrIStr(params[i],(char *)str_ScriptParam_Indexed)) b = 1;
                else if ((found = NuStrIStr(params[i],(char *)str_ScriptParam_Random))) { found += 9; n = (s32)aiParamFloat((struct aiparamproc_s*)packet,found); }
            }
            if (name) {
                if (b && *(s8*)(*(u8**)(packet + 0x50) + 0x284) != -1)
                    sprintf(filename,(char *)str_ScriptLocator_IndexFormat,name,*(s8*)(*(u8**)(packet + 0x50) + 0x284));
                else if (a && *(void**)(*(u8**)(packet + 0x50) + 0x64))
                    sprintf(filename,(char *)str_ScriptLocator_NameFormat,name,*(s32*)(*(u8**)(*(u8**)(packet + 0x50) + 0x64) + 0xc));
                else if (n) sprintf(filename,(char *)str_ScriptLocator_IndexFormat,name,NuRand(0) % n);
                else sprintf(filename,name);
                *(void**)(packet + 0xfc) = AIPathFindLocator(sys,filename);
            }
        }
    }
    return 1;
}

static const char str_ScriptParam_Teleport[] = "teleport";
static const char str_ScriptParam_WaitTime[] = "waittime";
static const char str_ScriptParam_OnGround[] = "on_ground";
static const char str_ScriptParam_XZRangeCheck[] = "xz_rangecheck";

s32 Action_GoToLocator(void* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime, f32 elapsed)
{
    struct aimovevec_s difference;
    char filename[64];
    f32 min = 0.0f;
    s32 personal = 0, indexed = 0, random = 0;
    f32 max = min;
    s32 i;
    u8* object;
    u8* locator;
    if (!packet || !(object = *(u8**)(packet + 0x50)) || !*(void**)object || !*(void**)(packet + 0x10c) || !*(void**)(packet + 0x110)) goto complete;
    if (firstTime) {
        *(void**)(packet + 0xb4) = *(void**)(packet + 0xfc);
        if (count) for (i = 0; i < count; i++) {
            char* found;
            if (lbl_80408D2C && lbl_80408D2C(params[i],packet + 0xb0)) continue;
            if (NuStrIStr(params[i],(char *)str_ScriptParam_Name) || NuStrIStr(params[i],(char *)str_ScriptParam_Teleport)) {
                i++;
                if (i < count) {
                    if (indexed && *(s8*)(*(u8**)(packet + 0x50) + 0x284) != -1)
                        sprintf(filename,(char *)str_ScriptLocator_IndexFormat,params[i],*(s8*)(*(u8**)(packet + 0x50) + 0x284));
                    else if (personal && *(void**)(*(u8**)(packet + 0x50) + 0x64))
                        sprintf(filename,(char *)str_ScriptLocator_NameFormat,params[i],*(s32*)(*(u8**)(*(u8**)(packet + 0x50) + 0x64) + 0xc));
                    else if (random) { s32 value = NuRand(0); sprintf(filename,(char *)str_ScriptLocator_IndexFormat,params[i],value % random); }
                    else sprintf(filename,params[i]);
                    *(void**)(packet + 0xb4) = AIPathFindLocator(sys,filename);
                }
                if (NuStrIStr(params[i-1],(char *)str_ScriptParam_Teleport)) {
                    locator = *(u8**)(packet + 0xb4);
                    if (locator) *(struct aimovevec_s*)(*(u8**)(packet + 0x50) + 0x6c) = *(struct aimovevec_s*)(locator + 0x10);
                    goto complete;
                }
            } else if (NuStrIStr(params[i],(char *)str_ScriptParam_Personal)) personal = 1;
            else if (NuStrIStr(params[i],(char *)str_ScriptParam_Indexed)) indexed = 1;
            else if ((found = NuStrIStr(params[i],(char *)str_ScriptParam_Random))) { found += 9; random = (s32)aiLocatorParamFloat(processor,found); }
            else if ((found = NuStrIStr(params[i],(char *)str_ScriptParam_WaitTime))) { found += 9; processor->actionTimer = aiLocatorParamFloat(processor,found); }
            else if ((found = NuStrIStr(params[i],(char *)str_ScriptParam_MinTime))) { found += 8; min = aiLocatorParamFloat(processor,found); }
            else if ((found = NuStrIStr(params[i],(char *)str_ScriptParam_MaxTime))) { found += 8; max = aiLocatorParamFloat(processor,found); }
            else if (!NuStrICmp(params[i],(char *)str_ScriptParam_OnGround)) packet[0xb2] = 1;
            else if (!NuStrICmp(params[i],(char *)str_ScriptParam_XZRangeCheck)) packet[0xb3] = 1;
            else *(f32*)(packet + 0x134) = aiLocatorParamFloat(processor,params[i]);
        }
        if (processor->actionTimer == 0.0f) {
            if (min != 0.0f && max != 0.0f) processor->actionTimer = fn_8000C038() * (max-min) + min;
            else processor->actionTimer = 0.01f;
        }
        locator = *(u8**)(packet + 0xb4);
        if (!locator) goto complete;
        AIMoveInstruction(packet,locator + 0x10,0.0f,locator + 0x20,1,*(f32*)(packet + 0x134));
        {
            f32 zero = 0.0f;
            f32 one = 1.0f;
            struct ailocatorpacket_s { u8 pad[0xc0]; struct aimovevec_s facing; };
            struct ailocatorpacket_s* view = (struct ailocatorpacket_s*)packet;
            view->facing.x = zero; view->facing.z = one; view->facing.y = zero;
        }
        NuVecRotateY(packet + 0xc0,packet + 0xc0,*(s32*)(locator + 0x1c));
        NuVecAdd(packet + 0xc0,packet + 0xc0,locator + 0x10);
    } else {
        f32 distance, radius;
        s32 near;
        locator = *(u8**)(packet + 0xb4);
        if (!locator) goto complete;
        near = 0;
        AIMoveInstruction(packet,locator + 0x10,min,locator + 0x20,1,*(f32*)(packet + 0x134));
        if (packet[0xb2] && !(*(u8**)(packet + 0x50))[0x285]) goto running;
        if (packet[0xb3]) distance = fn_8000CDFC(packet + 0x100,locator + 0x10,&difference);
        else distance = fn_8000CD08(packet + 0x100,locator + 0x10,&difference);
        radius = *(f32*)(packet + 0x134) + lbl_80408CFC;
        if (distance < radius * radius) near = 1;
        if (near) {
            f32 zero;
            f32 time;
            *(void**)(packet + 0x19c) = packet + 0xc0;
            zero = 0.0f;
            time = processor->actionTimer;
            if (time > zero) {
                time -= elapsed;
                processor->actionTimer = time;
                if (time < zero) processor->actionTimer = zero;
            } else goto complete;
        }
    }
    goto running;
complete:
    return 1;
running:
    return 0;
}

s32 Action_MoveAwayFromNode(void* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    struct aimovevec_s out;
    struct aipathnodeview_s* node;
    if (packet && *(void**)(packet + 0x50) && *(void**)(packet + 0x10c) && *(void**)(packet + 0x110)) {
        if (firstTime) {
            if (count) {
                struct aipathnodeview_s* selected;
                s32 i;
                for (i = 1; i < count; i++) {
                    if (!lbl_80408D2C || !lbl_80408D2C(params[i], packet + 0xb0))
                        *(f32*)(packet + 0x134) = aiParamFloat(processor, params[i]);
                }
                selected = AIPathFindNode(sys,*(void**)(packet + 0x10c),params[0]);
                *(void**)(packet + 0xb4) = selected;
                node = selected;
                if (node && node->count) {
                    u8* path = *(u8**)(packet + 0x10c);
                    u8* connection;
                    s32 nodeIndex = node - *(struct aipathnodeview_s**)(path + 0x78);
                    AISysCharacterSetPath(packet,path);
                    connection = node->connections[0];
                    *(u8**)(packet + 0xd0) = connection;
                    if (connection[0] == nodeIndex) *(f32*)(packet + 0xdc) = 0.0f;
                    else *(f32*)(packet + 0xdc) = 1.0f;
                    packet[0xd4] = 0;
                    *(u32*)(packet + 0xd8) |= 0x8000;
                    *(f32*)(packet + 0xe0) = 0.0f;
                    AIMoveInstruction(packet,&selected->field4,0.0f,packet + 0xcc,2,*(f32*)(packet + 0x134));
                } else return 1;
            }
        } else {
            node = *(struct aipathnodeview_s**)(packet + 0xb4);
            if (node) {
                f32 distance = fn_8000CDFC(packet + 0x100,&node->field4,&out);
                if (distance < node->field14) return 1;
                AIMoveInstruction(packet,&node->field4,0.0f,packet + 0xcc,2,*(f32*)(packet + 0x134));
            } else return 1;
        }
        goto finished;
    }
    return 1;
finished:
    return 0;
}

static const char str_ScriptParam_FromAll[] = "from=All";
static const char str_ScriptParam_FromPrefix[] __attribute__((section(".rodata"))) = "from=";
static const char str_ScriptParam_ToPrefix[] __attribute__((section(".rodata"))) = "to=";

s32 Action_OverrideAnimation(void* sys, struct aiparamproc_s* processor, u8* packet, char** params, s32 count, s32 firstTime)
{
    s16 a = -1;
    s16 b = -1;
    s32 i;
    u8* object;
    if (packet && (object = *(u8**)(packet + 0x50)) && *(void**)object && firstTime) {
        for (i = 0; i < count; i++) {
            char* found;
            if (!NuStrICmp(params[i], (char *)str_ScriptParam_FromAll)) a = *(s16*)(lbl_80408DF0 + 0xa);
            else if ((found = NuStrIStr(params[i], (char *)str_ScriptParam_FromPrefix))) a = FindAnimIX(*(void**)(*(u8**)(packet + 0x50) + 0x64), found + 5);
            else if ((found = NuStrIStr(params[i], (char *)str_ScriptParam_ToPrefix))) b = FindAnimIX(*(void**)(*(u8**)(packet + 0x50) + 0x64), found + 3);
            else processor->actionTimer = aiParamFloat(processor,params[0]);
        }
        if (b == -1) a = -1;
        *(s16*)(packet + 0xa2) = a;
        *(s16*)(packet + 0xa4) = b;
    }
    return 1;
}

s32 Action_BlockPath(u8* sys, void* processor, void* packet, char** params, s32 count, s32 firstTime)
{
    s32 blocked = 1;
    s32 both = 0;
    char* from = 0;
    char* to = 0;
    s32 i;
    u8* pathsys;
    if (sys && (pathsys = *(u8**)(sys + 0xc)) && pathsys[0] && firstTime) {
        for (i = 0; i < count; i++) {
            char* found = NuStrIStr(params[i],(char *)str_ScriptParam_From);
            if (found) from = found + 5;
            else if ((found = NuStrIStr(params[i],(char *)str_ScriptParam_To))) to = found + 3;
            else if (!NuStrICmp(params[i],(char *)str_ScriptParam_BothWays)) both = 1;
            else if (!NuStrICmp(params[i],(char *)str_ScriptParam_FalseUpper)) blocked = 0;
        }
        if (from && to) {
            aiBlockConnection(*(u8**)(*(u8**)(sys + 0xc) + 8),from,to,blocked);
            if (both) aiBlockConnection(*(u8**)(*(u8**)(sys + 0xc) + 8),to,from,blocked);
        }
    }
    return 1;
}

static const char str_ScriptParam_From[] __attribute__((section(".rodata"))) = "from";
static const char str_ScriptParam_To[] __attribute__((section(".rodata"))) = "to";
static const char str_ScriptParam_BothWays[] = "bothways";
static const char str_ScriptParam_FalseUpper[] __attribute__((section(".rodata"))) = "FALSE";
static const char str_ScriptParam_Length[] __attribute__((section(".rodata"))) = "length";

s32 Action_PathConnectionMaxLength(u8* sys, struct aiparamproc_s* processor, void* packet, char** params, s32 count, s32 firstTime)
{
    s32 direction = 0;
    char* from = 0;
    f32 length = 0.0f;
    char* to = 0;
    s32 i;
    if (sys && firstTime) {
        for (i = 0; i < count; i++) {
            char* found = NuStrIStr(params[i], (char *)str_ScriptParam_From);
            if (found) from = found + 5;
            else if ((found = NuStrIStr(params[i], (char *)str_ScriptParam_To))) to = found + 3;
            else if ((found = NuStrIStr(params[i], (char *)str_ScriptParam_Length))) { found += 7; length = aiParamFloat(processor,found); }
        }
        if (from && to) {
            u8* connection = AIPAthFindPathCnx(sys, *(void**)(*(u8**)(sys + 0xc) + 8), from,to,&direction);
            if (connection) {
                *(f32*)(connection + 0x24) = length;
                if (length != 0.0f && *(f32*)(connection + 0x1c) > length + *(f32*)(*(u8**)(*(u8**)(*(u8**)(sys + 0xc) + 8) + 0x78) + 0x10) + *(f32*)(*(u8**)(*(u8**)(*(u8**)(sys + 0xc) + 8) + 0x78) + 0x10)) {
                    *(u32*)(connection + 4) |= 0x08000000;
                    *(u32*)(connection + 8) |= 0x08000000;
                } else {
                    *(u32*)(connection + 4) &= ~0x08000000;
                    *(u32*)(connection + 8) &= ~0x08000000;
                }
            }
        }
    }
    return 1;
}

static const char str_ScriptParam_Open[] __attribute__((section(".rodata"))) = "open";
static const char str_ScriptParam_Priority[] = "priority";
static const char str_ScriptParam_Id[] __attribute__((section(".rodata"))) = "id";
static const char str_ScriptParam_State[] __attribute__((section(".rodata"))) = "state";
static const char str_ScriptParam_Time[] __attribute__((section(".rodata"))) = "time";

s32 fn_8008F35C(u8 *process, u32 priority, u32 id, char *name, f32 value);

s32 Action_SetInterrupt(void* sys, struct aiparamproc_s* processor, void* packet, char** params, s32 count, s32 firstTime)
{
    f32 time = 0.0f;
    u8 priority = 0;
    u8 id = 0;
    char* state = 0;
    s32 i;
    if (firstTime && processor) {
        for (i = 0; i < count; i++) {
            char* found = NuStrIStr(params[i], (char *)str_ScriptParam_Priority);
            if (found) { found += 9; priority = (s32)aiParamFloat(processor,found); }
            else if ((found = NuStrIStr(params[i], (char *)str_ScriptParam_Id))) { found += 3; id = (s32)aiParamFloat(processor,found); }
            else if ((found = NuStrIStr(params[i], (char *)str_ScriptParam_State))) state = found + 6;
            else if ((found = NuStrIStr(params[i], (char *)str_ScriptParam_Time))) { found += 5; time = aiParamFloat(processor,found); }
        }
        if (state) fn_8008F35C((u8 *)processor,priority,id,state,time);
    }
    return 1;
}

struct aisys_rr_script_s *AIScriptFind(struct aisys_rr_sys_s *sys, char *name,
                                      s32 useDefault, s32 searchLocal, s32 searchGlobal)
{
    struct aisys_rr_script_s *script;

    if (name != 0) {
        if (searchLocal != 0 && sys != 0) {
            for (script = fn_800076C4(&sys->scripts); script != 0; script = fn_800076CC(&sys->scripts, script)) {
                if (NuStrICmp(name, script->name) == 0) {
                    return script;
                }
            }
        }
        if (searchGlobal != 0) {
            for (script = fn_800076C4(&lbl_8040AF30); script != 0; script = fn_800076CC(&lbl_8040AF30, script)) {
                if (NuStrICmp(name, script->name) == 0) {
                    return script;
                }
            }
        }
    }
    if (useDefault == 0) {
        return 0;
    }
    for (script = fn_800076C4(&lbl_8040AF30); script != 0; script = fn_800076CC(&lbl_8040AF30, script)) {
        if (NuStrICmp((char *)str_ScriptToken_Default, script->name) == 0) {
            return script;
        }
    }
    return 0;
}

void* fn_8008386C(char* name, u8* script)
{
    u8* entry = fn_800076C4(script + 0x10);
    if (!name) return 0;
    for (; entry; entry = fn_800076CC(script + 0x10, entry))
        if (!NuStrICmp(name, *(char**)(entry + 0x18))) return entry;
    return 0;
}

void AIScriptSetState(u8* process, u8* script)
{
    void* state;
    if (process && script) {
        *(u8**)(process + 8) = script;
        *(void**)(process + 0xc) = 0;
        *(void**)(process + 0x10) = 0;
        state = fn_800076C4(script + 0x10);
        if (state) {
            *(void**)(process + 0xc) = state;
            *(u32*)(process + 0x3c) |= 0x80000000;
        } else *(void**)(process + 0xc) = state;
    }
}

static const char str_ScriptParam_Character[] = "character";

/* Retail pool retained from unreconstructed or stripped definitions. */
static const char unk_8019BFEC[] = "StuckTime";

static const u32 unk_8019BFF8[1] __attribute__((section(".rodata"))) = { 0x49416D00 };

static const char unk_8019BFFC[] = "InterruptID";

static const char unk_8019C008[] = "PathBlocked";

static const char unk_8019C014[] = "TimeOffPath";

static const u32 unk_8019C020[2] __attribute__((section(".rodata"))) = { 0x4F6E5061, 0x74680000 };

static const char unk_8019C028[] = "NearestPlayerToLocator";

static const char unk_8019C040[] = "PlayerToLocator";

static const char unk_8019C050[] = "OpponentToLocatorY";

static const char unk_8019C064[] = "OpponentToLocatorXZ";

static const char unk_8019C078[] = "OpponentToLocator";

static const char unk_8019C08C[] = "PlayerToOrigin";

static const char unk_8019C09C[] = "OpponentToOrigin";

static const char unk_8019C0B0[] = "OriginRange";

static const char unk_8019C0BC[] = "OpponentBelow";

static const char unk_8019C0CC[] = "YawToOpponent";

static const char unk_8019C0DC[] = "NearestOpponentRange";

static const char unk_8019C0F4[] = "OpponentRange";

static const char unk_8019C104[] = "OpponentOnSamePath";

static const char unk_8019C118[] = "OpponentIsAThreat";

static const char unk_8019C12C[] = "GotOpponent";

static const char unk_8019C138[] = "OpponentInTriggerArea";

static const char unk_8019C150[] = "GoodyInTriggerArea";

static const char unk_8019C164[] = "BaddyInTriggerArea";

static const char unk_8019C178[] = "EitherPlayerInTriggerArea";

static const char unk_8019C194[] = "Player2InTriggerArea";

static const char unk_8019C1AC[] = "PlayerInTriggerArea";

static const char unk_8019C1C0[] = "GotTriggerArea";

static const char unk_8019C1D0[] = "NodeRange";

static const char unk_8019C1DC[] = "EitherPlayerInLevelNode";

static const char unk_8019C1F4[] = "PlayerInLevelNode";

static const char unk_8019C208[] = "InLevelNode";

static const char unk_8019C214[] = "NearestPlayerRange";

static const char unk_8019C228[] = "PlayerRange";

static const char unk_8019C234[] = "InTriggerArea";

static const char unk_8019C244[] = "CurrentLocatorIs";

static const char unk_8019C258[] = "GotLocator";

static const u32 unk_8019C264[4] = { 0x52616E64, 0x6F6D0000, 0x54696D65, 0x72000000 };

static const char unk_8019C274[] = "LocatorRangeXZ";

static const char unk_8019C284[] = "LocatorRange";

static const char unk_8019C294[] = "NoShadows";

static const char unk_8019C2A0[] = "SetIgnoreAntinodes";

static const char unk_8019C2B4[] = "ClearInterrupt";

static const char unk_8019C2C4[] = "SetInterrupt";

static const char unk_8019C2D4[] = "ResetToOrigin";

static const char unk_8019C2E4[] = "NoLosCheck";

static const char unk_8019C2F0[] = "PathConnectionMaxLength";

static const char unk_8019C308[] = "PathConnectionObstacle";

static const char unk_8019C320[] = "BlockPath";

static const char unk_8019C32C[] = "OverrideAnimation";

static const char unk_8019C340[] = "MoveAwayFromNode";

static const char unk_8019C354[] = "FollowPath";

static const char unk_8019C360[] = "SetLocator";

static const char unk_8019C36C[] = "GoToLocator";

static const char unk_8019C378[] = "GoToOrigin";

static const char unk_8019C384[] = "GoToNodeRandom";

static const char unk_8019C394[] = "GoToNode";

static const char unk_8019C3A0[] = "SetMoveRadius";

static const char unk_8019C3B0[] = "SetHearDistance";

static const char unk_8019C3C0[] = "SetMinViewHeight";

static const char unk_8019C3D4[] = "SetMaxViewHeight";

static const char unk_8019C3E8[] = "SetViewDistance";

static const char unk_8019C3F8[] = "SetFullPathSearch";

static const char unk_8019C40C[] = "RequiresLOS";

static const char unk_8019C418[] = "CanSeeBehind";

static const char unk_8019C428[] = "DontPush";

static const char unk_8019C434[] = "DontUseShadowTerrain";

static const char unk_8019C44C[] = "ShadowTerrain";

static const char unk_8019C45C[] = "FlatTerrain";

static const char unk_8019C468[] = "NoTerrain";

static const char unk_8019C474[] = "CheckWallSplines";

static const char unk_8019C488[] = "IgnoreWallSplines";

static const char unk_8019C49C[] = "FaceOpponent";

static const char unk_8019C4AC[] = "FacePlayer";

static const char unk_8019C4B8[] = "FollowOpponent";

static const char unk_8019C4C8[] = "MoveAwayFromOpponent";

static const char unk_8019C4E0[] = "FollowPlayer";

static const char unk_8019C4F0[] = "CirclePlayer";

static const char unk_8019C500[] = "CircleOpponent";

static const char unk_8019C510[] = "MoveAwayFromPlayer";

static const char unk_8019C524[] = "RetreatFromOpponent";

static const char unk_8019C538[] = "RetreatFromNearestOpponent";

static const char unk_8019C554[] = "ResetTimer";

static const char unk_8019C560[] = "SetState";

static const u32 unk_8019C56C[2] __attribute__((section(".rodata"))) = { 0x49646C65, 0 };

f32 AIParamToFloat(struct aiparamproc_s *processor, char *param) {
    char *cursor;
    u32 n;
    s32 i;

    if (param != NULL) {
        if (processor != NULL) {
            cursor = NuStrIStr(param, (char *)str_ScriptToken_ParamLower);
            if (cursor != NULL) {
                i = NuAToI(cursor);
                if ((u32)i < 4) return processor->script->params[i].value;
            } else if (processor->script != NULL) {
                for (i = 0; i < 4; i++) {
                    if (processor->script->params[i].name != NULL &&
                        strcasecmp(processor->script->params[i].name, param) == 0) {
                        return processor->script->params[i].value;
                    }
                }
            }
        }
        return fn_800077E8(param);
    }
    return 0.0f;
}

void fn_80083A3C(s32 a)
{
    lbl_80408CCC = (struct AIACTIONDEF_s *)a;
}

void fn_80083A44(s32 a)
{
    lbl_80408CC8 = (struct AICONDITIONDEF_s *)a;
}

void xEndState(void* parser)
{
    NuFParPopCom(parser);
}

f32 Condition_Timer(s32 unused3, struct NUAISCRIPTPROCESS_s* a)
{
    return a->timer;
}

f32 Condition_Random(void)
{
    return fn_8000C038();
}

void* Condition_LocatorRangeInit(void* sys, char* arg)
{
    if (arg)
        return AIPathFindLocator(sys, arg);
    return 0;
}

f32 Condition_LocatorRange(void* sys, void* process, u8* packet, char* params, u8* inputLocator)
{
    u8* object;
    u8* locator;
    f32 out[3], result;
    if (packet && (object = *(u8**)(packet + 0x50))) {
        if (inputLocator) locator = inputLocator;
        else locator = *(u8**)(packet + 0xfc);
        if (locator) result = NuVecDist(packet + 0x100, locator + 0x10, out);
        else result = 3.40282347e+38f;
    } else result = 3.40282347e+38f;
    return result;
}

f32 Condition_LocatorRangeXZ(void* sys, void* process, u8* packet, char* params, u8* inputLocator)
{
    u8* object;
    u8* locator;
    f32 out[3], result;
    if (packet && (object = *(u8**)(packet + 0x50))) {
        if (inputLocator) locator = inputLocator;
        else locator = *(u8**)(packet + 0xfc);
        if (locator) result = NuVecXZDist(packet + 0x100, locator + 0x10, out);
        else result = 3.40282347e+38f;
    } else result = 3.40282347e+38f;
    return result;
}

f32 Condition_GotLocator(void* sys, void* proc, struct NUAIPACKET_s* p)
{
    if (p && p->locator) return 1.0f;
    return 0.0f;
}

f32 Condition_OnPath(void* sys, void* proc, struct NUAIPACKET_s* p)
{
    if (p && (p->pathFlags & 0x8000)) return 1.0f;
    return 0.0f;
}

f32 Condition_TimeOffPath(void* sys, void* proc, struct NUAIPACKET_s* p)
{
    if (!p) return 0.0f;
    /* The redundant guard preserves retail null-path block placement. */
    if (p) return p->timeOffPath;
    return p->timeOffPath;
}

void* Condition_CurrentLocatorIsInit(void* sys, char* arg)
{
    if (arg)
        return AIPathFindLocator(sys, arg);
    return 0;
}

f32 Condition_CurrentLocatorIs(void* sys, void* process, struct NUAIPACKET_s* packet, char* params, void* locator)
{
    if (locator && packet && packet->locator == locator)
        return 1.0f;
    return 0.0f;
}

void* Condition_InTriggerAreaInit(void* sys, char* arg)
{
    if (arg)
        return AISysFindArea(sys, arg);
    return 0;
}

f32 Condition_InTriggerArea(void* sys, void* process, u8* packet, char* params, u8* inputArea)
{
    u8* owner;
    u8* area;

    if (packet != 0 && (owner = *(u8**)(packet + 0x50)) != 0) {
        if (inputArea == 0) {
            area = *(u8**)(packet + 0xf8);
        } else {
            area = inputArea;
        }
        if (area != 0) {
            if ((*(u64*)(area + 0x30) & __ashldi3(0, 1, owner[0x291])) != 0) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

f32 Condition_PlayerRange(u8* sys, void* process, u8* packet)
{
    u8* owner;
    u8* player;
    f32 out[3], result;
    if (packet && (owner = *(u8**)(packet + 0x50)) && sys && (player = *(u8**)(sys + 0x1380)))
        result = NuVecDist(player + 0x6c, owner + 0x6c, out);
    else result = 3.40282347e+38f;
    return result;
}

f32 Condition_NearestPlayerRange(u8* sys, void* process, u8* packet)
{
    f32 distance = 3.40282347e+38f;
    f32 out[3];
    if (packet && *(u8**)(packet + 0x50) && sys) {
        u8* player = *(u8**)(sys + 0x1380);
        if (player)
            distance = fn_8000CD08(player + 0x6c, *(u8**)(packet + 0x50) + 0x6c, out);
        player = *(u8**)(sys + 0x1384);
        if (player) {
            f32 other = fn_8000CD08(player + 0x6c, *(u8**)(packet + 0x50) + 0x6c, out);
            if (other < distance) distance = other;
        }
        if (distance != 3.40282347e+38f) distance = NuFsqrt(distance);
    }
    return distance;
}

void* Condition_InLevelNodeInit(u8* sys, char* arg)
{
    u8* level;
    if (sys && (level = *(u8**)(sys + 0xc)) && *level)
        return AIPathFindNode(sys, *(void**)(level + 8), arg);
    return 0;
}

f32 Condition_InLevelNode(u8* sys, void* process, u8* packet, char* params, struct ai_level_node* node)
{
    if (packet && node && sys) {
        u8* level = *(u8**)(sys + 0xc);
        u8* data = *(u8**)(level + 8);
        if (*(s16*)(packet + 0xa0) == node - *(struct ai_level_node**)(data + 0x78))
            return 1.0f;
    }
    return 0.0f;
}

void* Condition_PlayerInLevelNodeInit(u8* sys, char* arg)
{
    u8* level;
    if (sys && (level = *(u8**)(sys + 0xc)) && *level)
        return AIPathFindNode(sys, *(void**)(level + 8), arg);
    return 0;
}

f32 Condition_PlayerInLevelNode(u8* sys, void* process, void* packet, char* params, struct ai_level_node* node)
{
    u8* player;
    if (sys && (player = *(u8**)(sys + 0x1380)) && node) {
        u8* level = *(u8**)(sys + 0xc);
        u8* data = *(u8**)(level + 8);
        u8* ai = *(u8**)(player + 4);
        if (*(s16*)(ai + 0xa0) == node - *(struct ai_level_node**)(data + 0x78))
            return 1.0f;
    }
    return 0.0f;
}

f32 Condition_EitherPlayerInLevelNode(u8* sys, void* process, void* packet, char* params, struct ai_level_node* node)
{
    u8* player;
    if (sys && node) {
        player = *(u8**)(sys + 0x1380);
        if (player && *(s16*)(*(u8**)(player + 4) + 0xa0) == node - *(struct ai_level_node**)(*(u8**)(*(u8**)(sys + 0xc) + 8) + 0x78))
            return 1.0f;
        player = *(u8**)(sys + 0x1384);
        if (player && *(s16*)(*(u8**)(player + 4) + 0xa0) == node - *(struct ai_level_node**)(*(u8**)(*(u8**)(sys + 0xc) + 8) + 0x78))
            return 1.0f;
    }
    return 0.0f;
}

void* fn_80084058(u8* sys, char* arg)
{
    u8* level;
    if (sys && (level = *(u8**)(sys + 0xc)) && *level)
        return AIPathFindNode(sys, *(void**)(level + 8), arg);
    return 0;
}

f32 Condition_LevelNodeRange(void* sys, void* process, u8* packet, char* params, u8* node)
{
    u8* owner;
    f32 out[3], result;
    if (packet && (owner = *(u8**)(packet + 0x50)) && node)
        result = NuVecDist(node + 4, owner + 0x6c, out);
    else result = 3.40282347e+38f;
    return result;
}

f32 Condition_GotTriggerArea(void* sys, void* proc, struct NUAIPACKET_s* p)
{
    if (p && p->triggerArea) return 1.0f;
    return 0.0f;
}

void* Condition_PlayerInTriggerAreaInit(void* sys, char* arg)
{
    if (arg)
        return AISysFindArea(sys, arg);
    return 0;
}

f32 Condition_PlayerInTriggerArea(u8* sys, void* process, u8* packet, char* params, u8* inputArea)
{
    u8* area = 0;

    if (sys != 0 && *(u8**)(sys + 0x1380) != 0) {
        if (inputArea != 0) {
            area = inputArea;
        } else if (packet != 0) {
            area = *(u8**)(packet + 0xf8);
        }
        if (area != 0) {
            if ((*(u64*)(area + 0x30) & __ashldi3(0, 1, (*(u8**)(sys + 0x1380))[0x291])) != 0) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

f32 Condition_Player2InTriggerArea(u8* sys, void* process, u8* packet, char* params, u8* inputArea)
{
    u8* area = 0;

    if (sys != 0 && *(u8**)(sys + 0x1384) != 0) {
        if (inputArea != 0) {
            area = inputArea;
        } else if (packet != 0) {
            area = *(u8**)(packet + 0xf8);
        }
        if (area != 0) {
            if ((*(u64*)(area + 0x30) & __ashldi3(0, 1, (*(u8**)(sys + 0x1384))[0x291])) != 0) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

f32 Condition_EitherPlayerInTriggerArea(u8 *sys, void *process, u8 *packet, char *params, u8 *inputArea)
{
    u8 *area = 0;
    u8 *player;

    if (sys) {
        if (inputArea) area = inputArea;
        else if (packet) area = *(u8 **)(packet + 0xf8);
        if (area) {
            player = *(u8 **)(sys + 0x1380);
            if (player && (*(u64 *)(area + 0x30) & __ashldi3(1ULL, player[0x291])))
                return 1.0f;
            if (*(u8 **)(sys + 0x1384) && (*(u64 *)(area + 0x30) & __ashldi3(1ULL, (*(u8 **)(sys + 0x1384))[0x291])))
                return 1.0f;
        }
    }
    return 0.0f;
}

void* Condition_BaddyInTriggerAreaInit(void* sys, char* arg)
{
    if (arg)
        return AISysFindArea(sys, arg);
    return 0;
}

f32 Condition_BaddyInTriggerArea(void* sys, void* process, u8* packet, char* params, u8* inputArea)
{
    u8* area = 0;
    if (inputArea) area = inputArea;
    else if (packet) area = *(u8**)(packet + 0xf8);
    if (area && (area[0x2a] & 4)) return 1.0f;
    return 0.0f;
}

void* Condition_GoodyInTriggerAreaInit(void* sys, char* arg)
{
    if (arg)
        return AISysFindArea(sys, arg);
    return 0;
}

f32 Condition_GoodyInTriggerArea(void* sys, void* process, u8* packet, char* params, u8* inputArea)
{
    u8* area = 0;
    if (inputArea) area = inputArea;
    else if (packet) area = *(u8**)(packet + 0xf8);
    if (area && (area[0x2a] & 2)) return 1.0f;
    return 0.0f;
}

void* Condition_OpponentInTriggerAreaInit(void* sys, char* arg)
{
    if (arg)
        return AISysFindArea(sys, arg);
    return 0;
}

f32 Condition_OpponentInTriggerArea(void* sys, void* process, u8* packet, char* params, u8* inputArea)
{
    u8* owner;
    u8* area;

    if (packet != 0 && (owner = *(u8**)(packet + 0x64)) != 0 && *(u8**)(packet + 0x50) != 0) {
        if (inputArea == 0) {
            area = *(u8**)(packet + 0xf8);
        } else {
            area = inputArea;
        }
        if (area != 0) {
            if ((*(u64*)(area + 0x30) & __ashldi3(0, 1, owner[0x291])) != 0) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

f32 Condition_GotOpponent(void* sys, void* proc, struct NUAIPACKET_s* p)
{
    if (p && p->opponent) return 1.0f;
    return 0.0f;
}

f32 Condition_OpponentIsAThreat(void* sys, void* process, struct NUAIPACKET_s* packet)
{
    if (packet && packet->opponent && (packet->movementFlags & 0x100000))
        return 1.0f;
    return 0.0f;
}

f32 Condition_OpponentOnSamePath(void* sys, void* process, u8* packet)
{
    u8* opponent;
    u8* otherPacket;
    void* path;
    if (packet && (opponent = *(u8**)(packet + 0x64)) && (path = *(void**)(packet + 0x10c)) &&
        (otherPacket = *(u8**)(opponent + 4)) && path == *(void**)(otherPacket + 0x10c))
        return 1.0f;
    return 0.0f;
}

f32 Condition_OpponentRange(void* sys, void* proc, struct NUAIPACKET_s* p)
{
    if (p && p->opponent) return p->opponentRange;
    return 3.402823466e+38f;
}

f32 Condition_NearestOpponentRange(void* sys, void* proc, struct NUAIPACKET_s* p)
{
    if (p && p->nearestOpponent) return p->nearestOpponentRange;
    return 3.402823466e+38f;
}

f32 Condition_YawToOpponent(void *sys, void *process, u8 *packet)
{
    f32 relative[3];
    u8 *opponent;
    u8 *owner;
    if (packet && (opponent = *(u8 **)(packet + 0x64))) {
        owner = *(u8 **)(packet + 0x50);
        relative[0] = *(f32 *)(opponent + 0x6c) - *(f32 *)(owner + 0x6c);
        relative[2] = *(f32 *)(opponent + 0x74) - *(f32 *)(owner + 0x74);
        NuVecRotateY(relative, relative, -*(u16 *)(owner + 0x27e));
        return (f32)fn_8000ABDC(relative[0], relative[2]) * 0.00549316406f;
    }
    return -180.0f;
}

f32 Condition_OpponentBelow(void* sys, void* process, u8* packet)
{
    u8* opponent;
    if (packet && (opponent = *(u8**)(packet + 0x64))) {
        u8* owner = *(u8**)(packet + 0x50);
        if (*(f32*)(opponent + 0x70) < *(f32*)(owner + 0x70) - 0.1f)
            return 1.0f;
    }
    return 0.0f;
}

f32 Condition_OriginRange(u8* sys, void* process, u8* packet)
{
    f32 out[3], result;
    if (packet && *(void**)(packet + 0x50) && packet[0xa6] != 0xff && sys)
        result = NuVecDist(packet + 0x100, *(u8**)(sys + 0x14) + packet[0xa6] * 0xa8 + 0x30, out);
    else result = 0.0f;
    return result;
}

f32 Condition_OpponentToOrigin(u8* sys, void* process, u8* packet)
{
    u8* opponent;
    f32 out[3], result;
    if (sys && packet && (opponent = *(u8**)(packet + 0x64)) && packet[0xa6] != 0xff)
        result = NuVecDist(opponent + 0x6c, *(u8**)(sys + 0x14) + packet[0xa6] * 0xa8 + 0x30, out);
    else result = 3.40282347e+38f;
    return result;
}

f32 Condition_PlayerToOrigin(u8* sys, void* process, u8* packet)
{
    u8* player;
    f32 out[3], result;
    if (sys && packet && (player = *(u8**)(sys + 0x1380)) && packet[0xa6] != 0xff)
        result = NuVecDist(player + 0x6c, *(u8**)(sys + 0x14) + packet[0xa6] * 0xa8 + 0x30, out);
    else result = 3.40282347e+38f;
    return result;
}

void* Condition_OpponentToLocatorInit(void* sys, char* arg)
{
    if (arg)
        return AIPathFindLocator(sys, arg);
    return 0;
}

f32 Condition_OpponentToLocator(void* sys, void* process, u8* packet, char* params, u8* inputLocator)
{
    u8* object;
    u8* locator;
    f32 out[3], result;
    if (packet && (object = *(u8**)(packet + 0x64))) {
        if (inputLocator) locator = inputLocator;
        else locator = *(u8**)(packet + 0xfc);
        if (locator) result = NuVecDist(object + 0x6c, locator + 0x10, out);
        else result = 3.40282347e+38f;
    } else result = 3.40282347e+38f;
    return result;
}

f32 Condition_OpponentToLocatorXZ(void* sys, void* process, u8* packet, char* params, u8* inputLocator)
{
    u8* object;
    u8* locator;
    f32 out[3], result;
    if (packet && (object = *(u8**)(packet + 0x64))) {
        if (inputLocator) locator = inputLocator;
        else locator = *(u8**)(packet + 0xfc);
        if (locator) result = NuVecXZDist(object + 0x6c, locator + 0x10, out);
        else result = 3.40282347e+38f;
    } else result = 3.40282347e+38f;
    return result;
}

f32 Condition_OpponentToLocatorY(void* sys, void* process, u8* packet, char* params, u8* inputLocator)
{
    u8* opponent;
    u8* locator;
    if (packet && (opponent = *(u8**)(packet + 0x64))) {
        if (inputLocator) locator = inputLocator;
        else locator = *(u8**)(packet + 0xfc);
        if (locator) return *(f32*)(opponent + 0x70) - *(f32*)(locator + 0x14);
    }
    return 3.40282347e+38f;
}

void* Condition_PlayerToLocatorInit(void* sys, char* arg)
{
    if (arg)
        return AIPathFindLocator(sys, arg);
    return 0;
}

f32 Condition_PlayerToLocator(u8* sys, void* process, u8* packet, char* params, u8* inputLocator)
{
    u8* player;
    u8* locator;
    f32 out[3], result;
    if (packet && sys && (player = *(u8**)(sys + 0x1380))) {
        if (inputLocator) locator = inputLocator;
        else locator = *(u8**)(packet + 0xfc);
        if (locator) result = NuVecDist(player + 0x6c, locator + 0x10, out);
        else result = 3.40282347e+38f;
    } else result = 3.40282347e+38f;
    return result;
}

f32 Condition_NearestPlayerToLocator(u8* sys, void* process, u8* packet, char* params, u8* inputLocator)
{
    f32 distance = 3.40282347e+38f;
    f32 out[3];
    if (packet && sys) {
        u8* locator;
        if (inputLocator) locator = inputLocator;
        else locator = *(u8**)(packet + 0xfc);
        if (locator) {
            u8* player = *(u8**)(sys + 0x1380);
            if (player) distance = fn_8000CD08(player + 0x6c, locator + 0x10, out);
            player = *(u8**)(sys + 0x1384);
            if (player) {
                f32 other = fn_8000CD08(player + 0x6c, locator + 0x10, out);
                if (other < distance) distance = other;
            }
        }
        if (distance != 3.40282347e+38f) distance = NuFsqrt(distance);
    }
    return distance;
}

f32 Condition_PathBlocked(void* sys, void* proc, struct NUAIPACKET_s* p)
{
    if (p && (p->movementFlags & 0x100)) return 1.0f;
    return 0.0f;
}

/* Retail pool retained from unreconstructed or stripped definitions. */
static const u32 unk_8019C664[1] __attribute__((section(".rodata"))) = { 0 };

f32 Condition_InterruptID(void* sys, u8* process)
{
    if (process) return (f32)process[0x45];
    return -1.0f;
}

void* Condition_IAmInit(void* sys, char* arg)
{
    if (arg && lbl_80408DA4)
        return lbl_80408DA4(sys, arg);
    return 0;
}

f32 Condition_IAm(void* sys, void* process, u8* packet, char* name, void* actor)
{
    u8* owner;
    u8* model;
    f32 result;
    if (packet && (owner = *(u8**)(packet + 0x50)) &&
        (owner == actor || ((model = *(u8**)(owner + 0x64)) && *(char**)(model + 0xc) && NuStrICmp(*(char**)(model + 0xc), name) == 0)))
        result = 1.0f;
    else result = 0.0f;
    return result;
}

f32 Condition_StuckTime(void* sys, void* proc, struct NUAIPACKET_s* p)
{
    struct NUAPIOBJECT_s* owner;
    if (p && (owner = p->owner)) return owner->stuckTime;
    return 0.0f;
}

s32 Action_SetState(void *sys, u8 *process, void *packet, char **params, s32 count, s32 firstTime)
{
    if (firstTime && count)
        *(void **)(process + 0x10) = aiFindState(params[0], *(u8 **)(process + 4));
    return 0;
}

s32 Action_ResetTimer(void* sys, struct NUAISCRIPTPROCESS_s* proc,
    struct NUAIPACKET_s* packet, void* params, s32 count, s32 start)
{
    if (start) proc->timer = 0.0f;
    return 1;
}

s32 Action_FacePlayer(u8 *sys, struct aiparamproc_s *process, u8 *packet, char **params, s32 count, s32 firstTime, f32 elapsed)
{
    u8 *player;
    f32 timer, zero;
    if (!packet) return 1;
    if (firstTime && count) process->actionTimer = aiParamFloatFace(process, params[0]);
    player = *(u8 **)(sys + 0x1380);
    if (player) *(void **)(packet + 0x19c) = player + 0x6c;
    timer = process->actionTimer;
    zero = 0.0f;
    if (timer > zero) {
        timer -= elapsed;
        process->actionTimer = timer;
        if (timer <= zero) {
            process->actionTimer = zero;
            return 1;
        }
    }
    return 0;
}

s32 Action_IgnoreWallSplines(void* sys, void* process, struct ai_action_packet_s* packet,
                           char** params, s32 count, s32 firstTime, f32 time)
{
    s32 index;

    if (packet != 0 && firstTime != 0) {
        packet->flags1a0 |= 0x01000000;
        for (index = 0; index < count; index++) {
            if (NuStrICmp(params[index], (char *)str_ScriptParam_False) == 0) {
                packet->flags1a0 &= ~0x01000000;
            }
        }
    }
    return 1;
}

s32 Action_CheckWallSplines(void* sys, void* process, struct ai_action_packet_s* packet,
                           char** params, s32 count, s32 firstTime, f32 time)
{
    s32 index;

    if (packet != 0 && firstTime != 0) {
        packet->flags1a0 |= 0x00800000;
        for (index = 0; index < count; index++) {
            if (NuStrICmp(params[index], (char *)str_ScriptParam_False) == 0) {
                packet->flags1a0 &= ~0x00800000;
            }
        }
    }
    return 1;
}

s32 Action_NoTerrain(void* sys, void* process, struct ai_action_packet_s* packet,
                           char** params, s32 count, s32 firstTime, f32 time)
{
    s32 index;

    if (packet != 0 && packet->owner != 0 && firstTime != 0) {
        packet->owner->flags20c |= 0x04000000;
        for (index = 0; index < count; index++) {
            if (NuStrICmp(params[index], (char *)str_ScriptParam_False) == 0) {
                packet->owner->flags20c &= ~0x04000000;
            }
        }
    }
    return 1;
}

s32 Action_NoLosCheck(void* sys, void* process, struct ai_action_packet_s* packet,
                           char** params, s32 count, s32 firstTime, f32 time)
{
    s32 index;

    if (packet != 0 && packet->owner != 0 && firstTime != 0) {
        packet->owner->flags20c |= 0x00200000;
        for (index = 0; index < count; index++) {
            if (NuStrICmp(params[index], (char *)str_ScriptParam_False) == 0) {
                packet->owner->flags20c &= ~0x00200000;
            }
        }
    }
    return 1;
}

s32 Action_FlatTerrain(void* sys, void* process, struct ai_action_packet_s* packet,
                           char** params, s32 count, s32 firstTime, f32 time)
{
    s32 index;

    if (packet != 0 && packet->owner != 0 && firstTime != 0) {
        packet->owner->flags20c |= 0x08000000;
        for (index = 0; index < count; index++) {
            if (NuStrICmp(params[index], (char *)str_ScriptParam_False) == 0) {
                packet->owner->flags20c &= ~0x08000000;
            }
        }
    }
    return 1;
}

s32 Action_ShadowTerrain(void* sys, void* process, struct ai_action_packet_s* packet,
                           char** params, s32 count, s32 firstTime, f32 time)
{
    s32 index;

    if (packet != 0 && packet->owner != 0 && firstTime != 0) {
        packet->owner->flags20c |= 0x10000000;
        for (index = 0; index < count; index++) {
            if (NuStrICmp(params[index], (char *)str_ScriptParam_False) == 0) {
                packet->owner->flags20c &= ~0x10000000;
            }
        }
    }
    return 1;
}

s32 Action_DontUseShadowTerrain(void* sys, void* process, struct ai_action_packet_s* packet,
                           char** params, s32 count, s32 firstTime, f32 time)
{
    s32 index;

    if (packet != 0 && packet->owner != 0 && firstTime != 0) {
        packet->owner->flags20c |= 0x02000000;
        for (index = 0; index < count; index++) {
            if (NuStrICmp(params[index], (char *)str_ScriptParam_False) == 0) {
                packet->owner->flags20c &= ~0x02000000;
            }
        }
    }
    return 1;
}

s32 Action_DontPush(void* sys, void* process, struct ai_action_packet_s* packet,
                           char** params, s32 count, s32 firstTime, f32 time)
{
    s32 index;

    if (packet != 0 && packet->owner != 0 && firstTime != 0) {
        packet->owner->flags20c |= 0x40000000;
        for (index = 0; index < count; index++) {
            if (NuStrICmp(params[index], (char *)str_ScriptParam_False) == 0) {
                packet->owner->flags20c &= ~0x40000000;
            }
        }
    }
    return 1;
}

s32 Action_CanSeeBehind(void* sys, void* process, struct ai_action_packet_s* packet,
                           char** params, s32 count, s32 firstTime, f32 time)
{
    s32 index;

    if (packet != 0 && packet->owner != 0 && firstTime != 0) {
        packet->owner->flags20c |= 0x00100000;
        for (index = 0; index < count; index++) {
            if (NuStrICmp(params[index], (char *)str_ScriptParam_False) == 0) {
                packet->owner->flags20c &= ~0x00100000;
            }
        }
    }
    return 1;
}

s32 Action_RequiresLOS(void* sys, void* process, struct ai_action_packet_s* packet,
                           char** params, s32 count, s32 firstTime, f32 time)
{
    s32 index;

    if (packet != 0 && firstTime != 0) {
        packet->flags1a0 |= 0x00002000;
        for (index = 0; index < count; index++) {
            if (NuStrICmp(params[index], (char *)str_ScriptParam_False) == 0) {
                packet->flags1a0 &= ~0x00002000;
            }
        }
    }
    return 1;
}

s32 Action_SetFullPathSearch(void* sys, void* process, struct ai_action_packet_s* packet,
                           char** params, s32 count, s32 firstTime, f32 time)
{
    s32 index;

    if (packet != 0 && packet->owner != 0 && firstTime != 0) {
        packet->owner->flags20c &= ~0x00002000;
        for (index = 0; index < count; index++) {
            if (NuStrICmp(params[index], (char *)str_ScriptParam_False) == 0) {
                packet->owner->flags20c |= 0x00002000;
            }
        }
    }
    return 1;
}

s32 Action_SetMoveRadius(void *sys, struct aiparamproc_s *process, u8 *packet, char **params, s32 count, s32 firstTime)
{
    u8 *owner;
    if (packet && (owner = *(u8 **)(packet + 0x50)) && *(void **)(packet + 0x10c) && *(void **)(packet + 0x110) && firstTime) {
        *(f32 *)(packet + 0x9c) = 2.0f * *(f32 *)(owner + 0xbc);
        if (count && NuStrICmp(params[0], (char *)str_ScriptToken_Default))
            *(f32 *)(packet + 0x9c) = aiParamFloat(process, params[0]);
    }
    return 1;
}

s32 Action_FollowPath(void *sys, void *process, void *packet, char **params, s32 count, s32 firstTime)
{
    s32 *owner;
    char **param;
    s32 remaining;

    if ((packet == NULL) || (owner = (*(s32 **)((s8 *)(packet) + (0x50))), ((owner == NULL) != 0)) || ((s32) *owner == 0)) {
        return 1;
    }
    if (!*(void **)((u8 *)packet + 0x10c) || !*(void **)((u8 *)packet + 0x110)) return 0;
    {
        if (firstTime != 0) {
            (*(s32 *)((s8 *)(packet) + (0x13C))) = 0;
            if (count > 0) {
                param = params;
                remaining = count;
                do {
                    if (lbl_80408D2C != NULL) {
                        lbl_80408D2C(*param, packet + 0xB0);
                    }
                    param += 1;
                    remaining -= 1;
                } while (remaining != 0);
            }
        }
        AIMoveInstruction(packet, 0, 0.0f, 0, 4, (*(f32 *)((s8 *)(packet) + (0x134))));
    }
    return 0;
}

s32 Action_PathConnectionObstacle(void* sys, void* process, void* packet, char** args, s32 count, void* active)
{
    s32 enabled = 0;
    s32 unused = 0;
    char* from = 0;
    char* to = 0;
    s32 i;
    if (sys && active) {
        for (i = 0; i < count; i++) {
            char* found = NuStrIStr(args[i], (char *)str_ScriptParam_From);
            if (found) from = found + 5;
            else if ((found = NuStrIStr(args[i], (char *)str_ScriptParam_To))) to = found + 3;
            else if (!NuStrICmp(args[i], (char *)str_ScriptParam_Open)) enabled = 1;
        }
        if (from && to) {
            u8* connection = AIPAthFindPathCnx(sys, 0, from, to, &unused);
            if (connection && (*(u32*)(connection + 4) & 0x20000000)) connection[0x21] = enabled;
        }
    }
    return 1;
}

s32 Action_ResetToOrigin(struct aioriginsys_s *sys, void *process, struct aioriginpacket_s *packet)
{
    struct aioriginobject_s *owner = packet->owner;
    if ((owner->flags208 & 0x400) && packet->index != 0xff) {
        struct aiorigincreature_s *creature = sys->creatures + packet->index;
        owner->position = creature->position;
    }
    return 1;
}

s32 Action_ClearInterrupt(void* sys, void* process, void* packet, char** args, s32 count, void* active)
{
    char* name = 0;
    s32 i;
    if (active && process) {
        for (i = 0; i < count; i++) {
            char* found = NuStrIStr(args[i], (char *)str_ScriptParam_State);
            if (found) name = found + 6;
        }
        if (name) fn_8008F3D4(process, name);
    }
    return 1;
}

s32 Action_SetIgnoreAntinodes(void *sys, void *process, u8 *packet, char **params, s32 count, s32 firstTime)
{
    u8 *object = 0;
    s32 ignore = 1;
    s32 i;
    char *value;
    if (firstTime) {
        if (packet && *(u8 **)(packet + 0x50)) object = *(u8 **)(packet + 0x50);
        for (i = 0; i < count; i++) {
            value = NuStrIStr(params[i], (char *)str_ScriptParam_Character);
            if (value) {
                value += 10;
                if (lbl_80408DA4) object = lbl_80408DA4(sys, value);
            } else if (NuStrICmp((char *)str_ScriptParam_FalseUpper, params[0]) == 0) ignore = 0;
        }
        if (object) ((struct aiignorebits_s *)(object + 0x20c))->value = ignore;
    }
    return 1;
}

s32 Action_NoShadows(void* sys, void* process, struct ai_action_packet_s* packet,
                           char** params, s32 count, s32 firstTime, f32 time)
{
    s32 index;

    if (packet != 0 && firstTime != 0 && packet->owner != 0) {
        packet->owner->flags208 |= 0x00002000;
        for (index = 0; index < count; index++) {
            if (NuStrICmp(params[index], (char *)str_ScriptParam_False) == 0) {
                packet->owner->flags208 &= ~0x00002000;
            }
        }
    }
    return 1;
}

/* Name the trailing pools at their retail labels so objdiff keeps both the bytes and the relocations. */
asm(".section .rodata\n"
    ".type lbl_8019C668, @object\n"
    ".size lbl_8019C668, 8\n"
    "lbl_8019C668 = . - 40\n"
    ".type lbl_8019C670, @object\n"
    ".size lbl_8019C670, 4\n"
    "lbl_8019C670 = . - 32\n"
    ".type lbl_8019C674, @object\n"
    ".size lbl_8019C674, 4\n"
    "lbl_8019C674 = . - 28\n"
    ".type lbl_8019C678, @object\n"
    ".size lbl_8019C678, 4\n"
    "lbl_8019C678 = . - 24\n"
    ".type lbl_8019C67C, @object\n"
    ".size lbl_8019C67C, 4\n"
    "lbl_8019C67C = . - 20\n"
    ".type lbl_8019C680, @object\n"
    ".size lbl_8019C680, 4\n"
    "lbl_8019C680 = . - 16\n"
    ".type lbl_8019C684, @object\n"
    ".size lbl_8019C684, 4\n"
    "lbl_8019C684 = . - 12\n"
    ".type lbl_8019C688, @object\n"
    ".size lbl_8019C688, 4\n"
    "lbl_8019C688 = . - 8\n"
    ".type lbl_8019C68C, @object\n"
    ".size lbl_8019C68C, 4\n"
    "lbl_8019C68C = . - 4\n");
