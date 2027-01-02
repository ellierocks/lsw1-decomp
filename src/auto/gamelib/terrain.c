#include "types.h"
#include "numath/numath.h"

#include "lsw/nu2compiler.h"
#include "lsw/nucameratypes.h"
#include "lsw/nutrig.h"
#include "lsw/terraintypes.h"
#include "lsw/terrain.h"

typedef struct HVQM4AudioNode HVQM4AudioNode;

/* Retail .rodata before ReadTerrain's pool: the VuMath.h header copy that opens this TU (rodata_layout.py placeholders). */
static const char unk_80194C48[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_80194C70[] = "VuMtxInitRot NOT fully implemented!";

struct HVQM4AudioNode {
    HVQM4AudioNode* nextFree;
    HVQM4AudioNode* nextSend;
    u32 size;
    void* data;
};

typedef struct {
    HVQM4AudioNode* freeHead;
    HVQM4AudioNode* freeTail;
    HVQM4AudioNode* sendHead;
    HVQM4AudioNode* sendTail;
} HVQM4AudioQueue;

typedef struct HVQM4VideoNode HVQM4VideoNode;
struct HVQM4VideoNode {
    HVQM4VideoNode* nextFree;
    HVQM4VideoNode* prevFree;
    HVQM4VideoNode* nextDisplay;
    u32 size;
    void* data;
    s32 busy;
};

typedef struct {
    HVQM4VideoNode* freeHead;
    HVQM4VideoNode* displayHead;
    HVQM4VideoNode* displayTail;
} HVQM4VideoQueue;

typedef struct HVQM4DvdStream {
    u8 fileInfo[0x34];
    u32 fileLength;
    u8 unk38[4];
    void* buffer;
    u8* ringBuffer;
    u8* readPosition;
    u8* readEnd;
    s32 driveStatus;
    s32 endOffset;
    s32 limitOffset;
    s32 readOffset;
    void* bufferPos;
    s32 nextOffset;
    s32 result;
    s32 seeking;
    void (*onStatusChange)(s32, s32, s32);
    s32 callbackArg0;
    s32 callbackArg1;
} HVQM4DvdStream;

extern s32 lbl_80408388;
s32 DVDGetCommandBlockStatus(const void*);
s32 DVDClose(void*);
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);
s32 OSJoinThread(void*, void*);
s32 OSResumeThread(void*);
s32 fn_8004B66C(HVQM4DvdStream*);

typedef struct HVQM4FrameSlot {
    u8 unk00[4];
    s32 ready;
    u32 unk08;
    void* data;
    HVQM4VideoNode* node;
} HVQM4FrameSlot;

typedef struct HVQM4GopHeader {
    u32 prevSize;
    u32 nextSize;
    u32 vidFrames;
    u32 audFrames;
    u32 unk10;
} HVQM4GopHeader;

typedef struct HVQM4PlayerState {
    HVQM4DvdStream* stream;
    u8 unk04[0x18];
    u32 gopCount;
    u8 unk20[0x8];
    s32 usecPerFrame;
    u32 maxFrameSize;
    u8 unk30[0xe];
    u8 flags;
    u8 unk3f;
    u8 hasAudio;
    u8 unk41[3];
    s32 audioSamples;
    u8 seq[4];
    u16 width16;
    u16 height16;
    u8 unk50[4];
    s32 width;
    s32 height;
    s32 audioRate;
    void* work;
    HVQM4VideoQueue* video;
    HVQM4AudioQueue* audio;
    void* sound;
    s32 soundTrack;
    u32 unk74;
    u8 thread[0x318];
    void* stack;
    u32 readSize;
    void* readBuffer;
    volatile s32 started;
    volatile s32 executing;
    s32 buffering;
    s32 control;
    s32 unk3ac;
    s32 unk3b0;
    s32 wait;
    s32 drop;
    volatile s32 exiting;
    u32 interlaced;
    u32 field;
    volatile u64 elapsed;
    u64 nextTime;
    u32 frameTime;
    void (*firstFrameFunc)(struct HVQM4PlayerState*, void*);
    void* firstFrameArg;
    u32 unk3e4;
    HVQM4FrameSlot* slot0;
    HVQM4FrameSlot* slot1;
    HVQM4FrameSlot* slot2;
    u8 unk3f4[0x3c];
    s32 dispNums;
    s32 sendNums;
    s32 missedFrames;
} HVQM4PlayerState;

extern u32 lbl_80408380;
extern volatile s32 lbl_8040837C;
u32 VIGetNextField(void);
s32 HVQM4DecSoundClose(void*);

extern s32 lbl_804083B0;
extern s32 lbl_8040A604;
extern s32 lbl_8040A608;

void HVQM4BufaSetFree(HVQM4AudioQueue*, HVQM4AudioNode*);
HVQM4AudioNode* HVQM4BufaGetSend(HVQM4AudioQueue*);
HVQM4VideoNode* HVQM4BufvGetDisp(HVQM4VideoQueue*);

s32 fn_8004A578(s32, s32 *);
extern s32 lbl_80408378;

void fn_80049A10(void*);

s32 fn_8004BC1C(HVQM4DvdStream*);

f32 NuCosApprox(s32);
f32 NuSinApprox(s32);
f32 NuFsqrt(f32);

typedef struct nuvec_s terrainvec_s;

typedef struct terrainpoly_s {
    f32 min_x;
    f32 max_x;
    f32 min_y;
    f32 max_y;
    f32 min_z;
    f32 max_z;
    terrainvec_s verts[4];
    terrainvec_s normal;
    terrainvec_s normal2;
    u8 unk60;
    u8 unk61;
    u8 flags;
    u8 unk63;
} terrainpoly_s;

typedef struct terrainbatch_s {
    s16 marker;
    s16 count;
    f32 min_x;
    f32 max_x;
    f32 min_z;
    f32 max_z;
    terrainpoly_s polys[1];
} terrainbatch_s;

typedef struct terrainnode_s {
    terrainvec_s origin;
    terrainbatch_s *batches;
    terrainvec_s bmin;
    terrainvec_s bmax;
    u8 pad28[4];
    s32 unk2c;
    s16 index;
    u8 pad32[2];
    f32 radius;
} terrainnode_s;

typedef struct terrainsphere_s {
    terrainvec_s pos;
    f32 rad;
} terrainsphere_s;

typedef struct terrainwall_s {
    u16 count;
    u8 unk2;
    u8 flags;
    terrainvec_s pts[1];
} terrainwall_s;

typedef struct terrainwallpt_s {
    terrainvec_s pos;
    u8 unk_c;
    u8 unk_d;
    u8 unk_e;
    u8 unk_f;
} terrainwallpt_s;

typedef struct NUTERRAININDEXEDENTRY_s {
    u8 pad00[0x30];
    f32 prev_m30;
    u8 pad34[4];
    f32 prev_m32;
    u8 pad3C[4];
    u32 active;
    u8 pad44[4];
    s16 compactIndex;
    u8 pad4A[2];
    s32 unk4c;
    u8 pad50[0x18];
    s32 *unk68;
} TerrainIndexedEntry;

typedef struct NUTERRAINTRACKEDENTRY_s {
    u32 active;
    s16 index;
    u8 pad06[0x12];
} TerrainTrackedEntry;

typedef struct terrcell_s {
    s16 first;
    s16 count;
    f32 min_x;
    f32 min_z;
    f32 max_x;
    f32 max_z;
} terrcell_s;

typedef struct terrcache_s {
    f32 x;
    u8 pad04[4];
    f32 z;
    u8 pad0C[0xC];
    s16 age;
    u8 pad1A[2];
    s16 list[0x400];
} terrcache_s;

typedef struct terrainhdr_s {
    terrainnode_s *nodes;
    u8 pad004[0x64];
    TerrainIndexedEntry *indexedEntries;
    s16 platformList[0x60];
    s32 platformCount;
    terrainvec_s platMin;
    terrainvec_s platMax;
    terrainwall_s *walls;
    s16 compactCount;
    u8 pad14E[2];
    s32 remapCount;
    u8 pad154[0x44];
    TerrainTrackedEntry trackedEntries[64];
    terrcell_s cells[256];
    s16 remapStart;
    s16 remapLength;
    u8 pad1B9C[0x14];
    s32 cellCount;
    s16 *remap;
    terrcache_s caches[16];
    u8 pad9D78[0x824];
    s32 indexedCount;
} terrainhdr_s;

typedef struct terrainscan_s {
    u8 pad00[4];
    terrainvec_s saved_start;
    terrainvec_s saved_delta;
    terrainvec_s start;
    terrainvec_s delta;
    u8 unk34;
    s8 unk35;
    u8 pad36[6];
    f32 horiz_dist;
    u8 pad40[4];
    f32 rotationX;
    f32 rotationY;
    f32 len;
    f32 rad;
    f32 rad_sq;
    f32 field58;
    f32 unk5c;
    u8 pad60[4];
    f32 unk64;
    f32 field68;
    s16 unk6c;
    u8 pad6e[2];
    terrainvec_s pos;
    terrainvec_s end_pos;
    u8 type;
    u8 pad89;
    s16 unk8a;
    u8 pad8c[4];
    terrainpoly_s *hit_poly;
    terrainpoly_s *poly;
    f32 best_t;
    f32 raw_t;
    f32 fieldA0;
    f32 unk_a4;
    terrainvec_s norm;
    terrainvec_s scaledDirection;
    u8 padc0[0x3c];
    terrainvec_s local_verts[4];
    u8 pad12c[0x1c];
    s32 inline_list[1];
} terrainscan_s;

extern terrainscan_s *lbl_8040AE5C;
extern terrainhdr_s *lbl_8040AE4C;
extern s32 *lbl_8040A5F4;
extern s32 lbl_8040A588;
extern s32 lbl_8040A5CC;
extern s32 lbl_8040A5D0;
extern s32 lbl_8040839C;
extern u8 *lbl_804083A0;
extern terrainwallpt_s *lbl_8040A5B4;
extern s32 lbl_8040A5B8;
extern terrainpoly_s *lbl_8040A5BC;
extern s32 lbl_8040A5E8;
/* .bss: retail range, address order (tools/bss_promote.py) */
static u8 lbl_802B1374[0x40] __attribute__((section(".bss")));
terrainsphere_s lbl_802B13B4[0x100 / sizeof(terrainsphere_s)] __attribute__((section(".bss")));
static u8 lbl_802B14B4[0x40] __attribute__((section(".bss")));
static u8 lbl_802B14F4[0x10] __attribute__((section(".bss")));
u8 lbl_802B1504[0x64] __attribute__((section(".bss")));
u8 lbl_802B1568[0xC] __attribute__((section(".bss")));
u8 lbl_802B1574[0x64] __attribute__((section(".bss")));

s32 HitPoly(terrainpoly_s *, f32, f32, f32, f32);
s32 fn_8000AE18(f32, f32);

s32 fn_8004B8F0(s32, s32, HVQM4DvdStream*);

static inline void unlinkFreeVideoNode(HVQM4VideoNode* node)
{
    node->prevFree->nextFree = node->nextFree;
    node->nextFree->prevFree = node->prevFree;
}

void* NuFmvNgc_Alloc(s32);
void* memset();
void DCFlushRange(void*, u32);
s32 DVDOpen(const char*, void*);

extern s16 lbl_801BA620[];
extern s16 lbl_801BA820[];
extern s16 lbl_801BAA20[];
extern s16 lbl_801BAC20[];
extern u8 lbl_801BAE20[];

void TerrainMoveImpactData(void);

extern void (*NuErrorProlog(char *file, s32 line))(char *, ...);
extern u8 *lbl_804083A4;
extern u8 *lbl_8040A5F0;

extern u8 *lbl_8040A594;
extern s32 lbl_8040A5A0;

extern u32 lbl_8040AE6C;

typedef struct NUTERRAINPLANARADJUSTMENT_s {
    struct nuvec_s vector;
    f32 fieldC;
    f32 limit;
} TerrainPlanarAdjustment;

extern TerrainPlanarAdjustment *lbl_8040A5C0;

typedef struct TerrainFileChunk {
    s16 chunk_count;
    u16 version;
    s32 data_word_count;
    struct nuvec_s origin;
    s16 chunk_type;
    u16 field_0x16;
    u8 pad_0x18[0x14];
    s32 field_0x2c;
    u8 pad_0x30[2];
    u16 field_0x32;
} TerrainFileChunk;

typedef struct TerrainGroup {
    struct nuvec_s origin;
    void *data;
    u8 pad_0x10[0x18];
    s32 field_0x28;
    s32 chunk_type;
    u16 field_0x30;
    u16 field_0x32;
    u8 pad_0x34[4];
} TerrainGroup;

typedef struct TerrainSpatialNode {
    u16 point_count;
    u16 pad_0x02;
    struct nuvec_s points[1];
} TerrainSpatialNode;

typedef struct TerrSet {
    TerrainGroup *groups;
    u8 pad_0x04[0x144];
    TerrainSpatialNode *spatial_nodes;
    u16 pad_0x14c;
    u16 file_version;
} TerrSet;

extern void (*NuDebugMsgProlog(char *file, s32 line))(char *, ...);
extern s32 NuFileLoadBuffer(char *path, void *buf, s32 max_size);
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);
extern void *lbl_8040A5EC;

extern s32 lbl_8040AE54;
extern s32 lbl_8040AE58;
extern void fn_8002782C(s32 color, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1);

extern void NuVec4MtxTransformVU0(struct nuvec4_s *dst, struct nuvec4_s *src, struct numtx_s *m);

typedef struct TerrainSkinBone_s {
    struct numtx_s m;
    struct nuvec4_s scale;
    struct nuvec4_s offset;
} TerrainSkinBone;

typedef struct TerrainSkin_s {
    struct numtx_s *m0;
    TerrainSkinBone *m1;
    struct nuvec4_s (*table)[11];
    f32 length;
    u8 pad10[8];
    s16 flags;
    s16 mirrored;
} TerrainSkin;

struct nuvec_s fn_8004E434(TerrainSkin *skin, struct nuvec_s *pos, s32 mode, f32 t);

extern s32 lbl_801BAFA0[][4];

typedef struct TerrainSkinGroup_s {
    u8 pad00[0xC];
    void *data;
    u8 pad10[0x1C];
    s32 chunk_type;
} TerrainSkinGroup;

typedef struct TerrainBatch_s {
    s16 marker;
    s16 shape_count;
    f32 min_x;
    f32 max_x;
    f32 min_z;
    f32 max_z;
} TerrainBatch;

static inline struct nuvec_s terrain_cross(struct nuvec_s *a, struct nuvec_s *b)
{
    struct nuvec_s r;
    r.x = a->y * b->z - a->z * b->y;
    r.y = a->z * b->x - a->x * b->z;
    r.z = a->x * b->y - a->y * b->x;
    return r;
}

typedef struct HVQM4RecHeader {
    u16 type;
    u16 format;
    u32 size;
} HVQM4RecHeader;
extern void VIWaitForRetrace(void);
extern s32 fn_80049DC0(HVQM4PlayerState* player, u32 format, void* data);
extern s32 HVQM4DecSoundDecode(void* sound, HVQM4RecHeader* rec, u32 samples, const u8* src, s32 track, void* dst);
extern void DerotateMovementVector(void);
int HitTerrain(void);

extern void TerrainImpactNorm(void);
void TerrainImpact(NUVEC *out_pos, NUVEC *vel, unsigned char *ground_flags);

extern s32 lbl_8040A5C4;
/* Prototypes: definitions follow in retail .text order. */
void HVQM4PlayerExBufvSetBusyFlag(u8* a, s32 b);
void fn_8005A320(s32 a, u8* b, s32 c);
void HVQM4PlayerEx1stFrameFunc(u8* a, s32 b, s32 c);
s32 HVQM4PlayerExCheckExecute(u8* a);
s32 HVQM4PlayerExGetMicroSecPerFrame(u8* a);
s32 HVQM4PlayerExGetAudioSamples(u8* a);
s32 fn_8004ACE0(u8* a);
s32 fn_8004ADAC(u8* a);
s32 fn_8004ADB4(u8* a);
s32 HVQM4PlayerExControlExit(u8* a);
s32 fn_8004BCB0(u8* a);
s32 HVQM4BufaChkSend(void *arg0);
s32 HVQM4BufaGetSendNums(void *arg0);
s32 HVQM4BufvChkDisp(void *arg0);
s32 HVQM4BufvGetDispNums(void *arg0);
void HVQM4BufvSetFree(s32 **arg0, s32 *arg1);
void HVQM4PlayerExBufaSetFree(HVQM4PlayerState* player, HVQM4AudioNode* node);
s32 HVQM4PlayerExClose(s32 arg0, s32 *arg1);
s32 HVQM4PlayerExStart(s32 arg0);
s32 fn_8004B088(HVQM4AudioQueue* queue);
s32 fn_8004B3EC(HVQM4VideoQueue* queue);
s32 fn_8004BCB8(HVQM4DvdStream* stream);
s32 fn_8004BCD8(void *arg0);
void fn_8004BDD0(void *arg0);
void DerotateMovementVector(void);
void DeRotatePoint(void *arg0);
s32 HVQM4PlayerExControlCheckNormal(void *arg0);
void HVQM4BufaSetSend(void *arg0, void *arg1);
void HVQM4BufvSetDisp(void *arg0, void *arg1);
HVQM4VideoNode* fn_8004ACF0(HVQM4PlayerState* player);
HVQM4AudioNode* fn_8004ADE0(HVQM4PlayerState* player);
s32 fn_8004A578(s32 state, s32* error);
s32 fn_8004AEB4(HVQM4PlayerState* player);
s32 fn_8004BAB4(HVQM4DvdStream* stream, u32 offset);
void fn_8004BD4C(s32 length, HVQM4DvdStream* stream);
void HVQM4BufaSetFree(HVQM4AudioQueue* queue, HVQM4AudioNode* node);
HVQM4AudioNode* HVQM4BufaGetFree(HVQM4AudioQueue* queue);
HVQM4AudioNode* HVQM4BufaGetSend(HVQM4AudioQueue* queue);
HVQM4VideoNode* HVQM4BufvGetDisp(HVQM4VideoQueue* queue);
HVQM4VideoNode* HVQM4BufvGetFree(HVQM4VideoQueue* queue);
s32 fn_8004BC1C(HVQM4DvdStream* stream);
HVQM4DvdStream* fn_8004B79C(const char* path, void (*onStatusChange)(s32, s32, s32), s32 callbackArg0, s32 callbackArg1);
void fn_8004BE2C(u8* src, u32* dst, u32 width, u32 height);
s32 CheckSphereTer(terrainvec_s *p, f32 r);
s32 CheckSphere(s32 idx);
s32 TerrainImpactPlatform(u8 *flags);
void fn_8005A338(u8 **cursor, u8 **limit);
void TerrainMoveImpactData(void);
void TerrainImpactNorm(void);
void TerrainSideClamp(const struct nuvec_s *axis, struct nuvec_s *offset);
s32 fn_8005A160(s32 index);
s32 ReadTerrain(char *base_path, s32 first_group, s16 **buffer, TerrSet *terrain);
void DeRotateTerrain(terrainpoly_s *poly);
void fn_8004DB9C(terrainpoly_s *poly, s32 nodeIdx);
void fn_8004DE90(terrainpoly_s *poly, s32 nodeIdx);
void SkinPlatform(TerrainSkinGroup *group, u8 *buffer, TerrainSkin *info);
s32 fn_80049F24(HVQM4PlayerState* player, HVQM4GopHeader* gop);
s32 fn_8004A2AC(HVQM4PlayerState* player);
s32 TerrShapeSideStep(void);
static const char lbl_80194C94[] = "../gameapi.legogc/gamelib/ngc_obj/../terrain.c";
static const char lbl_80194CC4[] = "store adv (%d)";
static const char lbl_80194CD4[] __attribute__((section(".rodata"))) = ".ctr";
static const char lbl_80194CDC[] = "Terrain Try %s %d";
static const char lbl_80194CF0[] __attribute__((section(".rodata"))) = ".ter";
static const char lbl_80194CF8[] = "Found 458 in scene %s!!!!!!!!!!!!!!***********************!!!!!!!!!!!!!!!!!!!!!!!!*****************************!!!!!!!!!!!!!!!!!!!!!!!!";

s32 ReadTerrain(char *base_path, s32 first_group, s16 **buffer, TerrSet *terrain)
{
    char path[100];
    register s32 loaded asm("r29");
    s16 *file_start;
    TerrainFileChunk *chunks;
    s32 group_count;
    s32 i;
    TerrainSpatialNode *node;

    loaded = 0;
    lbl_8040A5EC = (void *)loaded;
    NuDebugMsgProlog(lbl_80194C94, 0x5D1)(lbl_80194CC4, buffer);

    strcpy(path, base_path);
    strcat(path, lbl_80194CD4);
    loaded = NuFileLoadBuffer(path, *buffer, 0x7FFFFFFF);
    NuDebugMsgProlog(lbl_80194C94, 0x5D9)(lbl_80194CDC, path, loaded);
    if (loaded == 0) {
        strcpy(path, base_path);
        strcat(path, lbl_80194CF0);
        loaded = NuFileLoadBuffer(path, *buffer, 0x7FFFFFFF);
        NuDebugMsgProlog(lbl_80194C94, 0x5F6)(lbl_80194CDC, path, loaded);
        if (loaded == 0) {
            return -1;
        }
    }

    file_start = *buffer;
    group_count = 0;
    chunks = (TerrainFileChunk *)(file_start + *(s32 *)file_start);
    *buffer = file_start + 2;

    for (i = 0; i < chunks[0].chunk_count; i++) {
        if (chunks[i].field_0x16 == 0x1CA) {
            NuDebugMsgProlog(lbl_80194C94, 0x606)(lbl_80194CF8, path);
        }
    }

    terrain->file_version = chunks[0].version;
    terrain->spatial_nodes = NULL;

    for (i = 0; i < chunks[0].chunk_count; i++) {
        if (chunks[i].chunk_type <= 1) {
            if (chunks[i].chunk_type >= 0) {
                goto chunk_group;
            }
            goto chunk_next;
        } else if (chunks[i].chunk_type == 2) {
            goto chunk_spatial;
        } else if (chunks[i].chunk_type == 3) {
            goto chunk_crash;
        }
        goto chunk_next;
chunk_group:
        group_count++;
        terrain->groups[first_group].field_0x32 = chunks[i].field_0x32;
        terrain->groups[first_group].chunk_type = chunks[i].chunk_type;
        terrain->groups[first_group].field_0x30 = chunks[i].field_0x16;
        terrain->groups[first_group].origin.x = chunks[i].origin.x;
        terrain->groups[first_group].origin.y = chunks[i].origin.y;
        terrain->groups[first_group].origin.z = chunks[i].origin.z;
        terrain->groups[first_group].data = *buffer;
        terrain->groups[first_group].field_0x28 = chunks[i].field_0x2c;
        first_group++;
        goto chunk_next;
chunk_spatial:
        if (*(s32 *)(*buffer) == 0x12345678) {
            *(TerrainSpatialNode **)(*buffer) = terrain->spatial_nodes;
            terrain->spatial_nodes = (TerrainSpatialNode *)((u8 *)(*buffer) + 4);
            terrain->spatial_nodes->point_count--;
        }
        goto chunk_next;
chunk_crash:
        lbl_8040A5EC = *buffer;
chunk_next:
        *buffer += chunks[i].data_word_count;
    }

    node = terrain->spatial_nodes;
    while (node != NULL) {
        s32 idx;
        for (idx = 0; idx < node->point_count; idx += 16) {
            if (node->points[idx].y != 2147483648.0f) {
                if (idx + 15 < node->point_count) {
                    f32 min_x = node->points[idx].x;
                    f32 max_x = min_x;
                    f32 min_z = node->points[idx].z;
                    f32 max_z = min_z;
                    s32 j;
                    for (j = idx + 1; j <= idx + 16; j++) {
                        if (node->points[j].x < min_x) {
                            min_x = node->points[j].x;
                        }
                        if (node->points[j].x > max_x) {
                            max_x = node->points[j].x;
                        }
                        if (node->points[j].z < min_z) {
                            min_z = node->points[j].z;
                        }
                        if (node->points[j].z > max_z) {
                            max_z = node->points[j].z;
                        }
                    }
                    node->points[idx].y = min_x;
                    node->points[idx + 1].y = max_x;
                    node->points[idx + 2].y = min_z;
                    node->points[idx + 3].y = max_z;
                } else {
                    node->points[idx].y = 2147483648.0f;
                }
            }
        }
        node = ((TerrainSpatialNode **)node)[-1];
    }

    return group_count;
}

/* fn_8005A338's message; retail emits it right after ReadTerrain's pool. */
static const char lbl_80194D84[] = "TerrTempMemory Buffer to TOO big";

/* Retail .rodata before fn_8004DB9C's pool: stripped data (rodata_layout.py placeholders). */
static const char unk_80194DA8[] = "maxterlist is smaller than maxter it should be at least as big";

static const char unk_80194DE8[] = "Buffer too small";

static const char unk_80194DFC[] = "Terrain buffer overflow";

static const char unk_80194E14[] = "out of range instance for platform availble for scene  %s!!!!!!!!!!!!!******";

static const char unk_80194E64[] = "no graphical scene to go with platforms availble for scene  %s!!!!!!!!!!!!!******";

static const char unk_80194EB8[] = "insuffecient platforms availble for scene  %s!!!!!!!!!!!!!******";

/* Retail .rodata 0x80194EFC..0x80194F28 (stripped/unmatched pool). */
static const u32 unk_80194EFC[11] = {
    0, 0x4D3EBC20, 0xCD3EBC20, 0x3F34FDF4, 0, 0x43300000, 0x80000000, 0x3F000000,
    0, 0x4D3EBC20, 0xCD3EBC20,
};

#define BOUNCE_FRAMES 128
#define BOUNCE_PUSH_FRAMES 4
#define CAMERA_X(side, side_part, ahead, ahead_part) \
    (global_camera.mtx._00 * (side) * (side_part) + global_camera.mtx._20 * (ahead) * (ahead_part))
#define CAMERA_Z(side, side_part, ahead, ahead_part) \
    (global_camera.mtx._02 * (side) * (side_part) + global_camera.mtx._22 * (ahead) * (ahead_part))
#define SPRING(y, tension) ((NuFabs(y) * (-(y)) * (tension) * 0.5f) - ((y) * (tension)))

extern TERRSET *CurTerr asm("lbl_8040AE4C");
extern float NuFabs(float x) asm("fn_8000ED40");
extern NUCAMERA global_camera asm("lbl_80313268");
extern float TerrPlatRange asm("lbl_804083B4");
extern int cntrots asm("lbl_8040AE50");
extern int PlatCodeCallback asm("lbl_8040A584");
extern TERPLATCALLBACK PlatCallback[] asm("lbl_802B1374");

void TerrainPlatformNewUpdate(void) {
    int i;
    short *grid_ptr;
    float min_x;
    float max_x;
    float min_z;
    float max_z;
    float corner;

    if (CurTerr) {
        int j;

        for (j = 0; j < TERR_TRACKS; j++) {
            if (CurTerr->tracks[j].id) {
                if (CurTerr->tracks[j].plat_time > 0) {
                    CurTerr->tracks[j].plat_time--;
                }
                if (CurTerr->tracks[j].wall_time > 0) {
                    CurTerr->tracks[j].wall_time--;
                }
            }
        }
        for (j = 0; j < TERR_CACHES; j++) {
            if (CurTerr->cache[j].age > 0) {
                CurTerr->cache[j].age--;
            }
        }
    }

    for (i = 0; i < PlatCodeCallback; i++) {
        PlatCallback[i].func(PlatCallback[i].arg);
    }
    PlatCodeCallback = 0;
    cntrots = 0;
    if (!CurTerr) {
        return;
    }

    min_x = CAMERA_X(-TerrPlatRange, 0.25f, -TerrPlatRange, 0.25f);
    max_x = CAMERA_X(-TerrPlatRange, 0.25f, -TerrPlatRange, 0.25f);
    min_z = CAMERA_Z(-TerrPlatRange, 0.25f, -TerrPlatRange, 0.25f);
    max_z = CAMERA_Z(-TerrPlatRange, 0.25f, -TerrPlatRange, 0.25f);

    corner = CAMERA_X(-TerrPlatRange, 0.35f, TerrPlatRange, 1.0f);
    if (corner < min_x) {
        min_x = corner;
    }
    if (corner > max_x) {
        max_x = corner;
    }
    corner = CAMERA_Z(-TerrPlatRange, 0.35f, TerrPlatRange, 1.0f);
    if (corner < min_z) {
        min_z = corner;
    }
    if (corner > max_z) {
        max_z = corner;
    }

    corner = CAMERA_X(TerrPlatRange, 0.35f, TerrPlatRange, 1.0f);
    if (corner < min_x) {
        min_x = corner;
    }
    if (corner > max_x) {
        max_x = corner;
    }
    corner = CAMERA_Z(TerrPlatRange, 0.35f, TerrPlatRange, 1.0f);
    if (corner < min_z) {
        min_z = corner;
    }
    if (corner > max_z) {
        max_z = corner;
    }

    corner = CAMERA_X(TerrPlatRange, 0.25f, -TerrPlatRange, 0.25f);
    if (corner < min_x) {
        min_x = corner;
    }
    if (corner > max_x) {
        max_x = corner;
    }
    corner = CAMERA_Z(TerrPlatRange, 0.25f, -TerrPlatRange, 0.25f);
    if (corner < min_z) {
        min_z = corner;
    }
    if (corner > max_z) {
        max_z = corner;
    }

    min_x += global_camera.mtx._30 - 1.0f;
    max_x += global_camera.mtx._30 + 1.0f;
    min_z += global_camera.mtx._32 - 1.0f;
    max_z += global_camera.mtx._32 + 1.0f;

    CurTerr->cam_min.x = min_x;
    CurTerr->cam_max.x = max_x;
    CurTerr->cam_min.z = min_z;
    CurTerr->cam_max.z = max_z;
    CurTerr->num_active_plats = 0;

    grid_ptr = &CurTerr->grid_indices[CurTerr->cells[PLATFORM_CELL].start];
    for (i = 0; i < CurTerr->cells[PLATFORM_CELL].count; i++, grid_ptr++) {
        TERRSITU *item = &CurTerr->items[*grid_ptr];

        if (CurTerr->platforms[item->inst_id].inst_flags && !(*CurTerr->platforms[item->inst_id].inst_flags & 2)) {
            continue;
        }
        if (!item->type) {
            continue;
        }
        if (CurTerr->platforms[item->inst_id].mtx != 0) {
            if (CurTerr->platforms[item->inst_id].bounce_cnt != 0) {

                if (CurTerr->platforms[item->inst_id].bounce_cnt > BOUNCE_FRAMES - BOUNCE_PUSH_FRAMES) {
                    CurTerr->platforms[item->inst_id].bounce_speed +=
                        CurTerr->platforms[item->inst_id].bounce_gravity -
                        (CurTerr->platforms[item->inst_id].bounce_speed * CurTerr->platforms[item->inst_id].bounce_damping);
                } else {
                    CurTerr->platforms[item->inst_id].bounce_speed +=
                        -CurTerr->platforms[item->inst_id].bounce_speed * CurTerr->platforms[item->inst_id].bounce_damping;
                }
                CurTerr->platforms[item->inst_id].bounce_speed +=
                    SPRING(CurTerr->platforms[item->inst_id].bounce_y,
                        CurTerr->platforms[item->inst_id].bounce_tension);
                CurTerr->platforms[item->inst_id].bounce_y += CurTerr->platforms[item->inst_id].bounce_speed;
                CurTerr->platforms[item->inst_id].bounce_cnt--;
                CurTerr->platforms[item->inst_id].mtx->_31 += CurTerr->platforms[item->inst_id].bounce_y;
            }
            item->pos.x = CurTerr->platforms[item->inst_id].mtx->_30;
            item->pos.y = CurTerr->platforms[item->inst_id].mtx->_31;
            item->pos.z = CurTerr->platforms[item->inst_id].mtx->_32;
        }

        if (CurTerr->platforms[item->inst_id].stood_on) {
            CurTerr->platforms[item->inst_id].bounce_cnt = BOUNCE_FRAMES;
        }
        CurTerr->platforms[item->inst_id].stood_on = 0;
        CurTerr->platforms[item->inst_id].callback = 0;

        if (CurTerr->platforms[item->inst_id].rotates) {

            if (item->pos.x - item->radius > max_x ||
                  item->pos.x + item->radius < min_x ||
                  item->pos.z - item->radius > max_z ||
                  item->pos.z + item->radius < min_z) {
                continue;
            }
            if (CurTerr->num_active_plats < TERR_ACTIVE_PLATS) {
                CurTerr->active_plats[CurTerr->num_active_plats++] = *grid_ptr;
            }
        } else {
            if (item->pos.x + item->min.x > max_x ||
                  item->pos.x + item->max.x < min_x ||
                  item->pos.z + item->min.z > max_z ||
                  item->pos.z + item->max.z < min_z) {
                continue;
            }
            if (CurTerr->num_active_plats < TERR_ACTIVE_PLATS) {
                CurTerr->active_plats[CurTerr->num_active_plats++] = *grid_ptr;
            }
        }
    }
}

void fn_8004DB9C(terrainpoly_s *poly, s32 nodeIdx)
{
    s8 colLo = (s8)(nodeIdx & ~0x7F);
    s8 colHi = (s8)(nodeIdx << 6);
    s32 i;
    f32 scale;

    lbl_8040AE54++;
    if (lbl_8040AE58 > 0 && lbl_8040AE54 != lbl_8040AE58) {
        return;
    }

    if (!(poly->normal2.y > 65535.0f)) {
        for (i = 0; i <= 1; i++) {
            f32 ax = lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[0].x;
            f32 ay = lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[0].y;
            f32 az = lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[0].z;
            f32 bx = lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[2].x;
            f32 by = lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[2].y;
            f32 bz = lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[2].z;
            f32 t = (f32)i;
            fn_8002782C(
                (colHi << 8) + colLo,
                t * (poly->verts[1].x - poly->verts[0].x) + ax,
                t * (poly->verts[1].y - poly->verts[0].y) + ay,
                t * (poly->verts[1].z - poly->verts[0].z) + az,
                t * (poly->verts[3].x - poly->verts[2].x) + bx,
                t * (poly->verts[3].y - poly->verts[2].y) + by,
                t * (poly->verts[3].z - poly->verts[2].z) + bz);
        }
        for (i = 0; i <= 1; i++) {
            f32 ax = lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[0].x;
            f32 ay = lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[0].y;
            f32 az = lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[0].z;
            f32 bx = lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[1].x;
            f32 by = lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[1].y;
            f32 bz = lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[1].z;
            f32 t = (f32)i;
            fn_8002782C(
                (colHi << 8) + colLo,
                t * (poly->verts[2].x - poly->verts[0].x) + ax,
                t * (poly->verts[2].y - poly->verts[0].y) + ay,
                t * (poly->verts[2].z - poly->verts[0].z) + az,
                t * (poly->verts[3].x - poly->verts[1].x) + bx,
                t * (poly->verts[3].y - poly->verts[1].y) + by,
                t * (poly->verts[3].z - poly->verts[1].z) + bz);
        }
    }

    scale = 0.4f;
    fn_8002782C(
        0xFF,
        lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[0].x,
        lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[0].y,
        lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[0].z,
        poly->normal.x * scale + (lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[0].x),
        poly->normal.y * scale + (lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[0].y),
        poly->normal.z * scale + (lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[0].z));

    if (poly->normal2.y < 65536.0f) {
        fn_8002782C(
            0xFF,
            lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[3].x,
            lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[3].y,
            lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[3].z,
            poly->normal2.x * scale + (lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[3].x),
            poly->normal2.y * scale + (lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[3].y),
            poly->normal2.z * scale + (lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[3].z));
    }
}

/* Retail .rodata before fn_8004DE90's pool: stripped data (rodata_layout.py placeholders). */
static const u32 unk_80194F50[4] = { 0x477FFF00, 0, 0x43300000, 0x80000000 };

void fn_8004DE90(terrainpoly_s *poly, s32 nodeIdx)
{
    struct nuvec4_s v[4];
    struct nuvec4_s n;
    s8 colLo = (s8)(nodeIdx & ~0xF);
    s8 colHi = (s8)(nodeIdx << 4);
    s32 color;
    s32 i;
    s32 *unk68;

    unk68 = lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].unk68;
    if (unk68 != NULL && !(*unk68 & 2)) {
        return;
    }

    color = 0xFF0000;
    v[0].x = poly->verts[0].x;
    v[0].y = poly->verts[0].y;
    v[0].z = poly->verts[0].z;
    v[0].w = 0.0f;
    v[1].x = poly->verts[1].x;
    v[1].y = poly->verts[1].y;
    v[1].z = poly->verts[1].z;
    v[1].w = 0.0f;
    v[2].x = poly->verts[2].x;
    v[2].y = poly->verts[2].y;
    v[2].z = poly->verts[2].z;
    v[2].w = 0.0f;
    v[3].x = poly->verts[3].x;
    v[3].y = poly->verts[3].y;
    v[3].z = poly->verts[3].z;
    v[3].w = 0.0f;
    n.x = poly->normal.x * 0.4f;
    n.y = poly->normal.y * 0.4f;
    n.z = poly->normal.z * 0.4f;
    n.w = 0.0f;

    if (poly->flags & 0x80) {
        color = 0xFFFF;
    }

    if (lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].unk4c < 0) {
        NuVec4MtxTransformVU0(&v[0], &v[0], (struct numtx_s *)lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].active);
        NuVec4MtxTransformVU0(&v[1], &v[1], (struct numtx_s *)lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].active);
        NuVec4MtxTransformVU0(&v[2], &v[2], (struct numtx_s *)lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].active);
        NuVec4MtxTransformVU0(&v[3], &v[3], (struct numtx_s *)lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].active);
        NuVec4MtxTransformVU0(&n, &n, (struct numtx_s *)lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].active);
    }

    if (poly->normal2.y > 65535.0f) {
        for (i = 0; i <= 1; i++) {
            f32 ax = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[0].x;
            f32 ay = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[0].y;
            f32 az = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[0].z;
            f32 bx = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[1].x;
            f32 by = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[1].y;
            f32 bz = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[1].z;
            f32 t = (f32)i;
            fn_8002782C(
                color,
                ax,
                ay,
                az,
                t * (v[2].x - v[1].x) + bx,
                t * (v[2].y - v[1].y) + by,
                t * (v[2].z - v[1].z) + bz);
        }
        for (i = 0; i <= 1; i++) {
            f32 ax = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[1].x;
            f32 ay = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[1].y;
            f32 az = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[1].z;
            f32 bx = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[0].x;
            f32 by = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[0].y;
            f32 bz = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[0].z;
            f32 t = (f32)i;
            fn_8002782C(
                color,
                ax,
                ay,
                az,
                t * (v[2].x - v[0].x) + bx,
                t * (v[2].y - v[0].y) + by,
                t * (v[2].z - v[0].z) + bz);
        }
    } else {
        for (i = 0; i <= 1; i++) {
            f32 ax = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[0].x;
            f32 ay = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[0].y;
            f32 az = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[0].z;
            f32 bx = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[2].x;
            f32 by = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[2].y;
            f32 bz = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[2].z;
            f32 t = (f32)i;
            fn_8002782C(
                color,
                t * (v[1].x - v[0].x) + ax,
                t * (v[1].y - v[0].y) + ay,
                t * (v[1].z - v[0].z) + az,
                t * (v[3].x - v[2].x) + bx,
                t * (v[3].y - v[2].y) + by,
                t * (v[3].z - v[2].z) + bz);
        }
        for (i = 0; i <= 1; i++) {
            f32 ax = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[0].x;
            f32 ay = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[0].y;
            f32 az = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[0].z;
            f32 bx = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[1].x;
            f32 by = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[1].y;
            f32 bz = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[1].z;
            f32 t = (f32)i;
            fn_8002782C(
                color,
                t * (v[2].x - v[0].x) + ax,
                t * (v[2].y - v[0].y) + ay,
                t * (v[2].z - v[0].z) + az,
                t * (v[3].x - v[1].x) + bx,
                t * (v[3].y - v[1].y) + by,
                t * (v[3].z - v[1].z) + bz);
        }
    }

    fn_8002782C(
        (colHi << 8) + colLo,
        lbl_8040AE4C->nodes[nodeIdx].origin.x + v[0].x,
        lbl_8040AE4C->nodes[nodeIdx].origin.y + v[0].y,
        lbl_8040AE4C->nodes[nodeIdx].origin.z + v[0].z,
        lbl_8040AE4C->nodes[nodeIdx].origin.x + v[0].x + n.x,
        lbl_8040AE4C->nodes[nodeIdx].origin.y + v[0].y + n.y,
        lbl_8040AE4C->nodes[nodeIdx].origin.z + v[0].z + n.z);
}

/* Retail .rodata before fn_8004E434's pool: stripped data (rodata_layout.py placeholders). */
static const u32 unk_80194F78[6] = { 0, 0x3ECCCCCD, 0x477FFF00, 0, 0x43300000, 0x80000000 };

struct nuvec_s fn_8004E434(TerrainSkin *skin, struct nuvec_s *pos, s32 mode, f32 t)
{
    struct nuvec4_s v;
    struct nuvec4_s v2;
    struct nuvec_s out;
    struct numtx_s mtx;

    switch (mode) {
    case 1:
        v.x = pos->x;
        v.y = pos->y;
        v.z = pos->z;
        v.w = 1.0f;
        NuVec4MtxTransformVU0(&v, &v, skin->m0);
        out.x = v.x;
        out.y = v.y;
        out.z = v.z;
        return out;
    case 0:
    default:
        if (t < 0.0f) {
            t = pos->z / skin->length;
        }
        if (t < 0.0f) {
            t = 0.0f;
        }
        if (t > 1.0f) {
            t = 1.0f;
        }

        v2.x = pos->x;
        v2.y = pos->y;
        v.x = pos->x;
        v.y = pos->y;
        if (skin->table != NULL) {
            t = (f32)(s32)(t * 8.0f + 0.5f) / 8.0f;
        } else {
            t = (f32)(s32)(t * 10.0f + 0.5f) / 10.0f;
        }

        v2.z = pos->z - skin->length * t;
        v.z = v2.z;
        v2.w = 1.0f;
        v.w = 1.0f;

        if (skin->table != NULL) {
            s32 idx = (s32)(t * 8.0f);
            mtx._00 = skin->table[0][idx].x;
            mtx._01 = skin->table[0][idx].y;
            mtx._02 = skin->table[0][idx].z;
            mtx._03 = skin->table[0][idx].w;
            mtx._10 = skin->table[1][idx].x;
            mtx._11 = skin->table[1][idx].y;
            mtx._12 = skin->table[1][idx].z;
            mtx._13 = skin->table[1][idx].w;
            mtx._20 = skin->table[2][idx].x;
            mtx._21 = skin->table[2][idx].y;
            mtx._22 = skin->table[2][idx].z;
            mtx._23 = skin->table[2][idx].w;
            mtx._30 = skin->table[3][idx].x;
            mtx._31 = skin->table[3][idx].y;
            mtx._32 = skin->table[3][idx].z;
            mtx._33 = skin->table[3][idx].w;
        } else {
            f32 invT = 1.0f - t;
            s32 ang = (s32)(t * 32768.0f);
            mtx._00 = (skin->m0->_00 * invT + skin->m1->m._00 * t) * (NuSinApprox(ang) * skin->m1->scale.x + 1.0f);
            mtx._01 = (skin->m0->_01 * invT + skin->m1->m._01 * t) * (NuSinApprox(ang) * skin->m1->scale.x + 1.0f);
            mtx._02 = (skin->m0->_02 * invT + skin->m1->m._02 * t) * (NuSinApprox(ang) * skin->m1->scale.x + 1.0f);
            mtx._03 = (skin->m0->_03 * invT + skin->m1->m._03 * t) * (NuSinApprox(ang) * skin->m1->scale.x + 1.0f);
            mtx._10 = (skin->m0->_10 * invT + skin->m1->m._10 * t) * (NuSinApprox(ang) * skin->m1->scale.y + 1.0f);
            mtx._11 = (skin->m0->_11 * invT + skin->m1->m._11 * t) * (NuSinApprox(ang) * skin->m1->scale.y + 1.0f);
            mtx._12 = (skin->m0->_12 * invT + skin->m1->m._12 * t) * (NuSinApprox(ang) * skin->m1->scale.y + 1.0f);
            mtx._13 = (skin->m0->_13 * invT + skin->m1->m._13 * t) * (NuSinApprox(ang) * skin->m1->scale.y + 1.0f);
            mtx._20 = (skin->m0->_20 * invT + skin->m1->m._20 * t) * (NuSinApprox(ang) * skin->m1->scale.z + 1.0f);
            mtx._21 = (skin->m0->_21 * invT + skin->m1->m._21 * t) * (NuSinApprox(ang) * skin->m1->scale.z + 1.0f);
            mtx._22 = (skin->m0->_22 * invT + skin->m1->m._22 * t) * (NuSinApprox(ang) * skin->m1->scale.z + 1.0f);
            mtx._23 = (skin->m0->_23 * invT + skin->m1->m._23 * t) * (NuSinApprox(ang) * skin->m1->scale.z + 1.0f);
            mtx._30 = NuSinApprox(ang) * skin->m1->offset.x + (skin->m0->_30 * invT + skin->m1->m._30 * t);
            mtx._31 = NuSinApprox(ang) * skin->m1->offset.y + (skin->m0->_31 * invT + skin->m1->m._31 * t);
            mtx._32 = NuSinApprox(ang) * skin->m1->offset.z + (skin->m0->_32 * invT + skin->m1->m._32 * t);
            mtx._33 = skin->m0->_33 * invT + skin->m1->m._33 * t;
        }
        NuVec4MtxTransformVU0(&v, &v, &mtx);
        break;
    }

    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
    return out;
}

void SkinPlatform(TerrainSkinGroup *group, u8 *buffer, TerrainSkin *info)
{
    TerrainBatch *in;
    TerrainBatch *out;
    struct nuvec_s minB;
    struct nuvec_s maxB;
    struct nuvec_s minP;
    struct nuvec_s maxP;
    struct nuvec_s e1;
    struct nuvec_s e2;
    struct nuvec_s unused1;
    struct nuvec_s unused2;
    s32 count;
    terrainpoly_s *src;
    terrainpoly_s *dst;
    s32 v;
    f32 invLen;

    if (lbl_8040AE4C == NULL || (u32)group->chunk_type > 1U) {
        return;
    }

    in = (TerrainBatch *)group->data;
    out = (TerrainBatch *)buffer;
    while (!(in->marker & 0x8000)) {
        out->marker = in->marker;
        src = (terrainpoly_s *)(in + 1);
        dst = (terrainpoly_s *)(out + 1);
        out->shape_count = in->shape_count;
        count = in->shape_count;
        minB.x = minB.y = minB.z = 123456792.0f;
        maxB.x = maxB.y = maxB.z = -123456792.0f;
        while (count > 0) {
            v = 3;
            if (src->normal2.y > 65535.0f) {
                v = 2;
            }
            *dst = *src;
            minP.x = minP.y = minP.z = 123456792.0f;
            maxP.x = maxP.y = maxP.z = -123456792.0f;
            for (; v >= 0; v--) {
                dst->verts[v] = fn_8004E434(info, &src->verts[lbl_801BAFA0[info->mirrored][v]], info->flags, -1.0f);
                dst->verts[v].x -= info->m0->_30;
                dst->verts[v].y -= info->m0->_31;
                dst->verts[v].z -= info->m0->_32;
                if (dst->verts[v].x < minB.x) minB.x = dst->verts[v].x;
                if (dst->verts[v].x > maxB.x) maxB.x = dst->verts[v].x;
                if (dst->verts[v].y < minB.y) minB.y = dst->verts[v].y;
                if (dst->verts[v].y > maxB.y) maxB.y = dst->verts[v].y;
                if (dst->verts[v].z < minB.z) minB.z = dst->verts[v].z;
                if (dst->verts[v].z > maxB.z) maxB.z = dst->verts[v].z;
                if (dst->verts[v].x < minP.x) minP.x = dst->verts[v].x;
                if (dst->verts[v].x > maxP.x) maxP.x = dst->verts[v].x;
                if (dst->verts[v].y < minP.y) minP.y = dst->verts[v].y;
                if (dst->verts[v].y > maxP.y) maxP.y = dst->verts[v].y;
                if (dst->verts[v].z < minP.z) minP.z = dst->verts[v].z;
                if (dst->verts[v].z > maxP.z) maxP.z = dst->verts[v].z;
            }
            dst->min_x = minP.x - 0.05f;
            dst->min_y = minP.y - 0.05f;
            dst->min_z = minP.z - 0.05f;
            dst->max_x = maxP.x + 0.05f;
            dst->max_y = maxP.y + 0.05f;
            dst->max_z = maxP.z + 0.05f;
            if (src->normal2.y < 65535.0f) {
                e1.x = dst->verts[1].x - dst->verts[3].x;
                e1.y = dst->verts[1].y - dst->verts[3].y;
                e1.z = dst->verts[1].z - dst->verts[3].z;
                e2.x = dst->verts[2].x - dst->verts[3].x;
                e2.y = dst->verts[2].y - dst->verts[3].y;
                e2.z = dst->verts[2].z - dst->verts[3].z;
                dst->normal2 = terrain_cross(&e1, &e2);
                invLen = 1.0f / NuFsqrt(dst->normal2.z * dst->normal2.z + (dst->normal2.x * dst->normal2.x + dst->normal2.y * dst->normal2.y));
                dst->normal2.x *= invLen;
                dst->normal2.y *= invLen;
                dst->normal2.z *= invLen;
            }
            e1.x = dst->verts[2].x - dst->verts[0].x;
            e1.y = dst->verts[2].y - dst->verts[0].y;
            e1.z = dst->verts[2].z - dst->verts[0].z;
            e2.x = dst->verts[1].x - dst->verts[0].x;
            e2.y = dst->verts[1].y - dst->verts[0].y;
            e2.z = dst->verts[1].z - dst->verts[0].z;
            dst->normal = terrain_cross(&e1, &e2);
            invLen = 1.0f / NuFsqrt(dst->normal.z * dst->normal.z + (dst->normal.x * dst->normal.x + dst->normal.y * dst->normal.y));
            dst->normal.x *= invLen;
            dst->normal.y *= invLen;
            dst->normal.z *= invLen;
            src++;
            dst++;
            count--;
        }
        in = (TerrainBatch *)src;
        out->min_x = minB.x - 0.05f;
        out->max_x = maxB.x + 0.05f;
        out->min_z = minB.z - 0.05f;
        out->max_z = maxB.z + 0.05f;
        out = (TerrainBatch *)dst;
    }

    out->shape_count = out->marker = -1;
    group->data = buffer;
}
extern int TerrainUpadteCnt asm("lbl_8040A57C");
extern SKINMEMINFO *SkinMemInfo asm("lbl_8040A56C");
extern PLATSKININFO *PlatSkinInfo asm("lbl_8040A568");
extern int PlatSkinMaxSize asm("lbl_8040A574");
extern unsigned char *PlatSkinMem asm("lbl_8040A570");
extern void SkinPlatform_(TERRSITU *item, unsigned char *mem, PLATSKININFO *skin) asm("SkinPlatform");
extern int PlatSkinMaxStore asm("lbl_8040A580");
extern int PlatSkinCnt asm("lbl_8040A578");

void TerrainSkinAllocate(TERRSITU *item) {
    int slot;
    int i;
    int oldest;

    if (-1 - item->inst_id < PlatSkinCnt) {
        TerrainUpadteCnt++;
        if (item->data) {
            slot = PlatSkinInfo[-1 - item->inst_id].slot;
        } else {
            slot = 0;
            if (SkinMemInfo[0].skin != -1) {
                oldest = SkinMemInfo[0].time;
                for (i = 1; i < PlatSkinMaxStore; i++) {
                    if (SkinMemInfo[i].skin == -1) {
                        slot = i;
                        break;
                    }
                    if (SkinMemInfo[i].time < oldest) {
                        oldest = SkinMemInfo[i].time;
                        slot = i;
                    }
                }
            }
            if (SkinMemInfo[slot].skin >= 0) {
                CurTerr->items[PlatSkinInfo[SkinMemInfo[slot].skin].item_idx].data = 0;
                for (i = 0; i < TERR_CACHES; i++) {
                    CurTerr->cache[i].age = 0;
                }
            }

            item->data = PlatSkinInfo[-1 - item->inst_id].data;
            PlatSkinInfo[-1 - item->inst_id].slot = slot;
            SkinMemInfo[slot].skin = -1 - item->inst_id;
            SkinPlatform_(item, PlatSkinMem + slot * PlatSkinMaxSize, &PlatSkinInfo[-1 - item->inst_id]);
        }
        SkinMemInfo[slot].time = TerrainUpadteCnt;
    }
}

void DerotateMovementVector(void)
{
  lbl_8040AE5C->rotationY = (f32)fn_8000AE18(lbl_8040AE5C->delta.x, lbl_8040AE5C->delta.z);
  lbl_8040AE5C->rotationX = (f32)fn_8000AE18(-lbl_8040AE5C->delta.y, NuFsqrt(lbl_8040AE5C->delta.x * lbl_8040AE5C->delta.x + lbl_8040AE5C->delta.z * lbl_8040AE5C->delta.z));
  lbl_8040AE5C->len = NuFsqrt(lbl_8040AE5C->delta.z * lbl_8040AE5C->delta.z + (lbl_8040AE5C->delta.x * lbl_8040AE5C->delta.x + lbl_8040AE5C->delta.y * lbl_8040AE5C->delta.y));
}

/* Retail .rodata before DeRotateTerrain's pool: stripped data (rodata_layout.py placeholders). */
static const u32 unk_80194FD8[1] __attribute__((section(".rodata"))) = { 0x47800000 };

void DeRotateTerrain(terrainpoly_s *poly)
{
    volatile f32 distBefore[4];
    volatile f32 distAfter[4];
    f32 sinX;
    f32 cosX;
    f32 sinY;
    f32 cosY;
    f32 rotZ;

    sinX = NuSinApprox((s32)(-lbl_8040AE5C->rotationX));
    cosX = NuCosApprox((s32)(-lbl_8040AE5C->rotationX));
    sinY = NuSinApprox((s32)(-lbl_8040AE5C->rotationY));
    cosY = NuCosApprox((s32)(-lbl_8040AE5C->rotationY));

    distBefore[0] =
        (poly->verts[0].x - lbl_8040AE5C->pos.x) * (poly->verts[0].x - lbl_8040AE5C->pos.x) +
        (poly->verts[0].y - lbl_8040AE5C->pos.y) * (poly->verts[0].y - lbl_8040AE5C->pos.y) +
        (poly->verts[0].z - lbl_8040AE5C->pos.z) * (poly->verts[0].z - lbl_8040AE5C->pos.z);

    distBefore[1] =
        (poly->verts[1].x - lbl_8040AE5C->pos.x) * (poly->verts[1].x - lbl_8040AE5C->pos.x) +
        (poly->verts[1].y - lbl_8040AE5C->pos.y) * (poly->verts[1].y - lbl_8040AE5C->pos.y) +
        (poly->verts[1].z - lbl_8040AE5C->pos.z) * (poly->verts[1].z - lbl_8040AE5C->pos.z);

    distBefore[2] =
        (poly->verts[2].x - lbl_8040AE5C->pos.x) * (poly->verts[2].x - lbl_8040AE5C->pos.x) +
        (poly->verts[2].y - lbl_8040AE5C->pos.y) * (poly->verts[2].y - lbl_8040AE5C->pos.y) +
        (poly->verts[2].z - lbl_8040AE5C->pos.z) * (poly->verts[2].z - lbl_8040AE5C->pos.z);

    distBefore[3] =
        (poly->verts[3].x - lbl_8040AE5C->pos.x) * (poly->verts[3].x - lbl_8040AE5C->pos.x) +
        (poly->verts[3].y - lbl_8040AE5C->pos.y) * (poly->verts[3].y - lbl_8040AE5C->pos.y) +
        (poly->verts[3].z - lbl_8040AE5C->pos.z) * (poly->verts[3].z - lbl_8040AE5C->pos.z);

    {
        f32 px = lbl_8040AE5C->pos.x;
        f32 pz = lbl_8040AE5C->pos.z;
        f32 py = lbl_8040AE5C->pos.y;
        f32 dx0 = poly->verts[0].x - px;
        f32 dz0 = poly->verts[0].z - pz;
        f32 dx1, dz1, dx2, dz2;

        lbl_8040AE5C->local_verts[0].x = dz0 * sinY + dx0 * cosY;
        rotZ = dz0 * cosY - dx0 * sinY;
        lbl_8040AE5C->local_verts[0].y = (poly->verts[0].y - py) * cosX - rotZ * sinX;
        lbl_8040AE5C->local_verts[0].z = (poly->verts[0].y - py) * sinX + rotZ * cosX;

        dx1 = poly->verts[1].x - px;
        dz1 = poly->verts[1].z - pz;
        lbl_8040AE5C->local_verts[1].x = dz1 * sinY + dx1 * cosY;
        rotZ = dz1 * cosY - dx1 * sinY;
        lbl_8040AE5C->local_verts[1].y = (poly->verts[1].y - py) * cosX - rotZ * sinX;
        lbl_8040AE5C->local_verts[1].z = (poly->verts[1].y - py) * sinX + rotZ * cosX;

        dx2 = poly->verts[2].x - px;
        dz2 = poly->verts[2].z - pz;
        lbl_8040AE5C->local_verts[2].x = dz2 * sinY + dx2 * cosY;
        rotZ = dz2 * cosY - dx2 * sinY;
        lbl_8040AE5C->local_verts[2].y = (poly->verts[2].y - py) * cosX - rotZ * sinX;
        lbl_8040AE5C->local_verts[2].z = (poly->verts[2].y - py) * sinX + rotZ * cosX;

        if (poly->normal2.y < 65536.0f) {
            f32 dx3 = poly->verts[3].x - px;
            f32 dz3 = poly->verts[3].z - pz;
            lbl_8040AE5C->local_verts[3].x = dz3 * sinY + dx3 * cosY;
            rotZ = dz3 * cosY - dx3 * sinY;
            lbl_8040AE5C->local_verts[3].y = (poly->verts[3].y - py) * cosX - rotZ * sinX;
            lbl_8040AE5C->local_verts[3].z = (poly->verts[3].y - py) * sinX + rotZ * cosX;
        }
    }

    distAfter[0] = lbl_8040AE5C->local_verts[0].x * lbl_8040AE5C->local_verts[0].x +
                   lbl_8040AE5C->local_verts[0].y * lbl_8040AE5C->local_verts[0].y +
                   lbl_8040AE5C->local_verts[0].z * lbl_8040AE5C->local_verts[0].z;
    distAfter[1] = lbl_8040AE5C->local_verts[1].x * lbl_8040AE5C->local_verts[1].x +
                   lbl_8040AE5C->local_verts[1].y * lbl_8040AE5C->local_verts[1].y +
                   lbl_8040AE5C->local_verts[1].z * lbl_8040AE5C->local_verts[1].z;
    distAfter[2] = lbl_8040AE5C->local_verts[2].x * lbl_8040AE5C->local_verts[2].x +
                   lbl_8040AE5C->local_verts[2].y * lbl_8040AE5C->local_verts[2].y +
                   lbl_8040AE5C->local_verts[2].z * lbl_8040AE5C->local_verts[2].z;
    distAfter[3] = lbl_8040AE5C->local_verts[3].x * lbl_8040AE5C->local_verts[3].x +
                   lbl_8040AE5C->local_verts[3].y * lbl_8040AE5C->local_verts[3].y +
                   lbl_8040AE5C->local_verts[3].z * lbl_8040AE5C->local_verts[3].z;
}
void DeRotatePoint(void *arg0)
{
  f32 temp_f11;
  f32 *new_var3;
  f32 temp_f12;
  f32 temp_f13;
  f32 temp_f13_2;
  f32 temp_f1;
  f32 temp_f29;
  f32 *new_var;
  s8 *new_var2;
  f32 temp_f30;
  f32 temp_f31;
  new_var2 = (s8 *) arg0;
  temp_f29 = NuSinApprox((s32) (-(*((f32 *) (((s8 *) lbl_8040AE5C) + 0x44)))));
  temp_f30 = NuCosApprox((s32) (-(*((f32 *) (((s8 *) lbl_8040AE5C) + 0x44)))));
  temp_f31 = NuSinApprox((s32) (-(*((f32 *) (((s8 *) lbl_8040AE5C) + 0x48)))));
  temp_f1 = NuCosApprox((s32) (-(*((f32 *) (((s8 *) lbl_8040AE5C) + 0x48)))));
  temp_f11 = (*((f32 *) (((s8 *) arg0) + 0))) - (*((f32 *) (((s8 *) lbl_8040AE5C) + 0x1C)));
  temp_f12 = *((f32 *) (new_var2 + 4));
  temp_f13 = (*((f32 *) (new_var2 + 8))) - (*((f32 *) (((s8 *) lbl_8040AE5C) + 0x24)));
  new_var3 = (f32 *) (((s8 *) lbl_8040AE5C) + 0x20);
  new_var = (f32 *) (((s8 *) lbl_8040AE5C) + 0x50);
  if (!temp_f11)
  {
  }
  *((f32 *) (((s8 *) arg0) + 0)) = (f32) ((temp_f13 * temp_f31) + (temp_f11 * temp_f1));
  temp_f13_2 = (temp_f13 * temp_f1) - (temp_f11 * temp_f31);
  *((f32 *) (((s8 *) arg0) + 8)) = (f32) ((((temp_f12 + (*new_var)) - (*new_var3)) * temp_f29) + (temp_f13_2 * temp_f30));
  *((f32 *) (((s8 *) arg0) + 4)) = (f32) ((((temp_f12 + (*new_var)) - (*new_var3)) * temp_f30) - (temp_f13_2 * temp_f29));
}

static inline short InsideLineF(float px, float py, float x1, float y1, float x2, float y2) {
    if ((px - x1) * (y2 - y1) + (py - y1) * (x1 - x2) < 0.0f) {
        return 0;
    }
    return 1;
}

short InsidePolLines(float px, float py, float pz, float ax, float ay, float az,
                   float bx, float by, float bz, NUVEC *norm) {
    if (NuFabs(norm->y) >= NuFabs(norm->x) && NuFabs(norm->y) >= NuFabs(norm->z)) {
        if (norm->y < 0.0f) {
            if (InsideLineF(px, pz, 0.0f, 0.0f, ax, az) &&
                InsideLineF(px, pz, bx, bz, 0.0f, 0.0f) &&
                InsideLineF(px, pz, ax, az, bx, bz)) {
                return 1;
            }
        } else {
            if (InsideLineF(px, pz, ax, az, 0.0f, 0.0f) &&
                InsideLineF(px, pz, 0.0f, 0.0f, bx, bz) &&
                InsideLineF(px, pz, bx, bz, ax, az)) {
                return 1;
            }
        }
    } else if (NuFabs(norm->x) >= NuFabs(norm->y) && NuFabs(norm->x) >= NuFabs(norm->z)) {
        if (norm->x < 0.0f) {
            if (InsideLineF(py, pz, ay, az, 0.0f, 0.0f) &&
                InsideLineF(py, pz, 0.0f, 0.0f, by, bz) &&
                InsideLineF(py, pz, by, bz, ay, az)) {
                return 1;
            }
        } else {
            if (InsideLineF(py, pz, 0.0f, 0.0f, ay, az) &&
                InsideLineF(py, pz, by, bz, 0.0f, 0.0f) &&
                InsideLineF(py, pz, ay, az, by, bz)) {
                return 1;
            }
        }
    } else {
        if (norm->z < 0.0f) {
            if (InsideLineF(py, px, 0.0f, 0.0f, ay, ax) &&
                InsideLineF(py, px, by, bx, 0.0f, 0.0f) &&
                InsideLineF(py, px, ay, ax, by, bx)) {
                return 1;
            }
        } else {
            if (InsideLineF(py, px, ay, ax, 0.0f, 0.0f) &&
                InsideLineF(py, px, 0.0f, 0.0f, by, bx) &&
                InsideLineF(py, px, by, bx, ay, ax)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Retail .rodata 0x80194FE4..0x80194FFC (stripped/unmatched pool). */
static const u32 unk_80194FE4[6] = { 0x3F800000, 0x40000000, 0, 0x3DCCCCCD, 0x3D4CCCCD, 0x3FC00000 };

#define CACHE_FRAMES 8
#define CACHE_FREE_FRAMES 6
#define BOX_MARGIN 0.05f
#define LOAD_CORNER(corner) \
    v[corner].x = face->v[corner].x; \
    v[corner].y = face->v[corner].y; \
    v[corner].z = face->v[corner].z; \
    v[corner].w = 0.0f
#define CLOSE_FACE_LIST(owner)                                                                                  \
    list_head[0] = count;                                                                                            \
    list_head[1] = owner;                                                                                            \
    list_head = (short *)list;                                                                                       \
    list = (TERTYPE **)(list_head + 2)
#define FACE_NORMAL_(face, which, a, b, c, length) \
    v[0].x = (face).v[b].x - (face).v[a].x; \
    v[0].y = (face).v[b].y - (face).v[a].y; \
    v[0].z = (face).v[b].z - (face).v[a].z; \
    v[1].x = (face).v[c].x - (face).v[a].x; \
    v[1].y = (face).v[c].y - (face).v[a].y; \
    v[1].z = (face).v[c].z - (face).v[a].z; \
    (face).norm[which] = TerCrossProduct(&v[0], &v[1]); \
    length = 1.0f / NuFsqrt_((face).norm[which].x * (face).norm[which].x + (face).norm[which].y * (face).norm[which].y + \
        (face).norm[which].z * (face).norm[which].z); \
    (face).norm[which].x *= length; \
    (face).norm[which].y *= length; \
    (face).norm[which].z *= length

extern void NuScratchRelease(void);
extern void ShowTerrPoly(TERTYPE *face, short item_idx) asm("fn_8004DB9C");
extern int TerrShowPolys asm("lbl_80408390");
extern TERTYPE *ScaleTerrain asm("lbl_8040A5BC");
extern float NuFsqrt_(float x) asm("NuFsqrt");
extern void ShowPlatPoly(TERTYPE *face, short item_idx) asm("fn_8004DE90");
extern void NuVec4MtxTransformVU0_(NUVEC4 *out, NUVEC4 *v, NUMTX *mtx) asm("NuVec4MtxTransformVU0");
extern void NuVec4MtxTransformVU0x3(NUVEC4 *result, NUVEC4 *, NUMTX *);
extern short NuTerrPlatsOff asm("lbl_8040A5FC");
extern TERSEARCH *TerI asm("lbl_8040AE5C");
extern void TerrainSkinAllocate(TERRSITU *item);
extern void *NuScratchAlloc32(int size);
extern int TerrShowCount asm("lbl_8040AE54");

static inline NUVEC TerCrossProduct(NUVEC4 *a, NUVEC4 *b) {
    NUVEC res;

    res.x = a->y * b->z - a->z * b->y;
    res.y = a->z * b->x - a->x * b->z;
    res.z = a->x * b->y - a->y * b->x;
    return res;
}

void NewScanRot(NUVEC *pos, int mask) {
    NUVEC centre;
    int made;
    NUVEC4 *v;
    TERRSITU *piece;
    TERGROUP *head;
    TERTYPE *face;
    TERTYPE **list;
    TERTYPE **end;
    TERTYPE **in;
    short *list_head;
    short *from;
    short *grid_ptr;
    float minx;
    float maxx;
    float minz;
    float maxz;
    float left;
    float right;
    float front;
    float back;
    float length;
    int count;
    int faces;
    int found;
    int oldest;
    int i;
    int j;
    int k;
    int which;

    made = 0;
    TerrShowCount = 0;
    v = (NUVEC4 *)(((int)NuScratchAlloc32(sizeof(*v) * 13) + 31) & 0xFFFFFFF0);
    centre = *pos;
    oldest = -1;
    j = 0x7FFFFFFF;
    found = -1;

    for (i = 0; i < TERR_CACHES; i++) {
        if (CurTerr->cache[i].age > 0 && centre.x + 1.0f - CurTerr->cache[i].pos.x < 2.0f &&
            centre.z + 1.0f - CurTerr->cache[i].pos.z < 2.0f && centre.x + 1.0f - CurTerr->cache[i].pos.x > 0.0f &&
            centre.z + 1.0f - CurTerr->cache[i].pos.z > 0.0f) {
            found = i;
            break;
        }
        if (CurTerr->cache[i].age < j) {
            j = CurTerr->cache[i].age;
            oldest = i;
        }
    }
    if (found >= 0) {

        list_head = (short *)TerI->scan_buf;
        CurTerr->cache[found].age = CACHE_FRAMES;
        maxx = centre.x + 0.1f;
        maxz = centre.z + 0.1f;
        minx = centre.x - 0.1f;
        minz = centre.z - 0.1f;
        list = (TERTYPE **)&((short *)TerI->scan_buf)[2];
        end = list + TERR_SCAN_SLOTS - 4;
        count = 0;
        from = (short *)CurTerr->cache[found].polys;
        while (from[0] > 0) {
            which = from[1];
            piece = &CurTerr->items[which];
            in = (TERTYPE **)(from + 2);
            if (maxx >= piece->min.x && maxz >= piece->min.z && minx <= piece->max.x && minz < piece->max.z
                && piece->type != TERR_OFF) {
                right = maxx - piece->pos.x;
                front = maxz - piece->pos.z;
                left = minx - piece->pos.x;
                back = minz - piece->pos.z;
                for (i = from[0]; i > 0; i--, in++) {
                    face = *in;
                    if (right >= face->min_x && left < face->max_x && front >= face->min_z && back < face->max_z) {
                        if (TerrShowPolys) {
                            ShowTerrPoly(face, which);
                        }
                        if (list < end && (!face->extra || (face->extra & mask))) {
                            *list++ = face;
                            count++;
                        }
                    }
                }
                if (count) {
                    CLOSE_FACE_LIST(which);
                    count = 0;
                }
                from = (short *)in;
            } else {
                from = (short *)(in + from[0]);
            }
        }
    } else {

        if (CurTerr->cache[oldest].age < CACHE_FREE_FRAMES) {
            list = (TERTYPE **)&CurTerr->cache[oldest].polys[1];
            list_head = (short *)CurTerr->cache[oldest].polys;
            maxx = centre.x + 1.0f;
            maxz = centre.z + 1.0f;
            minx = centre.x - 1.0f;
            minz = centre.z - 1.0f;
        } else {
            list = (TERTYPE **)&((short *)TerI->scan_buf)[2];
            list_head = (short *)TerI->scan_buf;
            maxx = centre.x + 0.1f;
            maxz = centre.z + 0.1f;
            minx = centre.x - 0.1f;
            minz = centre.z - 0.1f;
        }
        end = list + TERR_SCAN_SLOTS - 4;
        count = 0;
        for (k = 0; k < CurTerr->num_cells; k++) {
            if (maxx >= CurTerr->cells[k].min_x && maxz >= CurTerr->cells[k].min_z && minx <= CurTerr->cells[k].max_x
                && minz <= CurTerr->cells[k].max_z) {
                grid_ptr = CurTerr->grid_indices + CurTerr->cells[k].start;
                for (j = 0; j < CurTerr->cells[k].count; j++, grid_ptr++) {
                    piece = &CurTerr->items[*grid_ptr];
                    if (maxx >= piece->min.x && maxz >= piece->min.z && minx <= piece->max.x && minz < piece->max.z
                        && piece->type != TERR_OFF) {
                        right = maxx - piece->pos.x;
                        front = maxz - piece->pos.z;
                        left = minx - piece->pos.x;
                        back = minz - piece->pos.z;
                        if (piece->inst_id < 0) {
                            TerrainSkinAllocate(piece);
                        }
                        head = (TERGROUP *)piece->data;
                        while (head->id >= 0) {
                            face = (TERTYPE *)(head + 1);
                            faces = head->num_polys;
                            if (right >= head->min_x && left < head->max_x) {
                                if (front >= head->min_z && back < head->max_z) {
                                    for (; faces > 0; faces--, face++) {
                                        if (right >= face->min_x && left < face->max_x && front >= face->min_z
                                            && back < face->max_z) {
                                            if (TerrShowPolys) {
                                                ShowTerrPoly(face, *grid_ptr);
                                            }
                                            if (list < end) {
                                                *list++ = face;
                                                count++;
                                            }
                                        }
                                    }
                                    head = (TERGROUP *)face;
                                } else {
                                    head = (TERGROUP *)(face + faces);
                                }
                            } else {
                                head = (TERGROUP *)(face + faces);
                            }
                        }
                        if (count) {
                            CLOSE_FACE_LIST(*grid_ptr);
                            count = 0;
                        }
                    }
                }
            }
        }

        if (CACHE_FREE_FRAMES > CurTerr->cache[oldest].age) {
            CurTerr->cache[oldest].age = CACHE_FRAMES;
            CurTerr->cache[oldest].pos.x = pos->x;
            CurTerr->cache[oldest].pos.z = pos->z;
            list_head[0] = 0;
            list_head[1] = 0;
            list_head = (short *)TerI->scan_buf;
            maxx = centre.x + 0.1f;
            maxz = centre.z + 0.1f;
            minx = centre.x - 0.1f;
            minz = centre.z - 0.1f;
            list = (TERTYPE **)&((short *)TerI->scan_buf)[2];
            end = list + TERR_SCAN_SLOTS - 4;
            count = 0;
            from = (short *)CurTerr->cache[oldest].polys;
            while (0 < from[0]) {
                which = from[1];
                piece = &CurTerr->items[which];
                in = (TERTYPE **)(from + 2);
                if (maxx >= piece->min.x && maxz >= piece->min.z && minx <= piece->max.x && minz < piece->max.z
                    && piece->type != TERR_OFF) {
                    right = maxx - piece->pos.x;
                    front = maxz - piece->pos.z;
                    left = minx - piece->pos.x;
                    back = minz - piece->pos.z;
                    for (i = from[0]; i > 0; i--, in++) {
                        face = *in;
                        if (right >= face->min_x && left < face->max_x && front >= face->min_z && back < face->max_z) {
                            if (TerrShowPolys) {
                                ShowTerrPoly(face, which);
                            }
                            if (list < end && (!face->extra || (face->extra & mask))) {
                                *list++ = face;
                                count++;
                            }
                        }
                    }
                    if (count) {
                        CLOSE_FACE_LIST(which);
                        count = 0;
                    }
                    from = (short *)in;
                } else {
                    from = (short *)(in + from[0]);
                }
            }
        }
    }

    if (!NuTerrPlatsOff) {
        k = PLATFORM_CELL;
        minx -= BOX_MARGIN;
        maxx += BOX_MARGIN;
        minz -= BOX_MARGIN;
        maxz += BOX_MARGIN;

        if (minx > CurTerr->cam_min.x && maxx < CurTerr->cam_max.x && minz > CurTerr->cam_min.z
            && maxz < CurTerr->cam_max.z) {
            grid_ptr = CurTerr->active_plats;
            j = CurTerr->num_active_plats;
        } else {
            grid_ptr = CurTerr->grid_indices + CurTerr->cells[k].start;
            j = CurTerr->cells[k].count;
        }
        for (; j > 0; j--, grid_ptr++) {
            piece = &CurTerr->items[*grid_ptr];
            if (CurTerr->platforms[piece->inst_id].mtx) {
                if (CurTerr->platforms[piece->inst_id].mtx->_30 > CurTerr->platforms[piece->inst_id].old_mtx.m[3][0]) {
                    left = minx - piece->pos.x;
                    right = maxx + ((CurTerr->platforms[piece->inst_id].mtx->_30 - CurTerr->platforms[piece->inst_id].old_mtx.m[3][0]) * 1.5f) - piece->pos.x;
                } else {
                    right = maxx - piece->pos.x;
                    left = minx + ((CurTerr->platforms[piece->inst_id].mtx->_30 - CurTerr->platforms[piece->inst_id].old_mtx.m[3][0]) * 1.5f) - piece->pos.x;
                }
                if (CurTerr->platforms[piece->inst_id].mtx->_32 > CurTerr->platforms[piece->inst_id].old_mtx.m[3][2]) {
                    back = minz - piece->pos.z;
                    front = maxz + ((CurTerr->platforms[piece->inst_id].mtx->_32 - CurTerr->platforms[piece->inst_id].old_mtx.m[3][2]) * 1.5f) - piece->pos.z;
                } else {
                    front = maxz - piece->pos.z;
                    back = minz + ((CurTerr->platforms[piece->inst_id].mtx->_32 - CurTerr->platforms[piece->inst_id].old_mtx.m[3][2]) * 1.5f) - piece->pos.z;
                }
            } else {
                right = maxx - piece->pos.x;
                left = minx - piece->pos.x;
                front = maxz - piece->pos.z;
                back = minz - piece->pos.z;
            }
            if (CurTerr->platforms[piece->inst_id].rotates) {

                length = (((maxx + minx) * 0.5f - piece->pos.x) * ((maxx + minx) * 0.5f - piece->pos.x)) +
                    (((maxz + minz) * 0.5f - piece->pos.z) * ((maxz + minz) * 0.5f - piece->pos.z));
                if (piece->type != TERR_OFF && length < ((piece->radius + 0.00001f) * (piece->radius + 0.00001f)) &&
                    (!CurTerr->platforms[piece->inst_id].inst_flags
                        || (*CurTerr->platforms[piece->inst_id].inst_flags & 2))) {
                    head = (TERGROUP *)piece->data;
                    while (head->id >= 0) {
                        faces = head->num_polys;
                        face = (TERTYPE *)(head + 1);
                        for (; faces > 0; faces--, face++) {
                            if (list < end && (!face->extra || (face->extra & mask))) {
                                LOAD_CORNER(0);
                                LOAD_CORNER(1);
                                LOAD_CORNER(2);
                                NuVec4MtxTransformVU0x3(v, v, CurTerr->platforms[piece->inst_id].mtx);
                                if (face->norm[1].y < NO_SECOND_TRIANGLE - 1.0f) {
                                    LOAD_CORNER(3);
                                    NuVec4MtxTransformVU0_(&v[3], &v[3], CurTerr->platforms[piece->inst_id].mtx);
                                } else {
                                    v[3] = v[2];
                                }
                                if ((v[0].x > left || v[1].x > left || v[2].x > left || v[3].x > left) &&
                                    (v[0].x < right || v[1].x < right || v[2].x < right || v[3].x < right) &&
                                    (v[0].z > back || v[1].z > back || v[2].z > back || v[3].z > back) &&
                                    (v[0].z < front || v[1].z < front || v[2].z < front || v[3].z < front)) {
                                    if (TerrShowPolys) {
                                        ShowPlatPoly(face, *grid_ptr);
                                    }
                                    *(int *)&ScaleTerrain[made].surface = *(int *)&face->surface;
                                    ScaleTerrain[made].v[0].x = v[0].x;
                                    ScaleTerrain[made].v[0].y = v[0].y;
                                    ScaleTerrain[made].v[0].z = v[0].z;
                                    ScaleTerrain[made].v[1].x = v[1].x;
                                    ScaleTerrain[made].v[1].y = v[1].y;
                                    ScaleTerrain[made].v[1].z = v[1].z;
                                    ScaleTerrain[made].v[2].x = v[2].x;
                                    ScaleTerrain[made].v[2].y = v[2].y;
                                    ScaleTerrain[made].v[2].z = v[2].z;
                                    if (face->norm[1].y < NO_SECOND_TRIANGLE - 1.0f) {
                                        ScaleTerrain[made].v[3].x = v[3].x;
                                        ScaleTerrain[made].v[3].y = v[3].y;
                                        ScaleTerrain[made].v[3].z = v[3].z;
                                        FACE_NORMAL_(ScaleTerrain[made], 1, 3, 1, 2, length);
                                    } else {
                                        ScaleTerrain[made].norm[1].y = NO_SECOND_TRIANGLE;
                                    }
                                    FACE_NORMAL_(ScaleTerrain[made], 0, 0, 2, 1, length);
                                    *list = &ScaleTerrain[made];
                                    list++;
                                    count++;
                                    made++;
                                }
                            }
                        }
                        head = (TERGROUP *)face;
                    }
                    if (count) {
                        CLOSE_FACE_LIST(*grid_ptr);
                        count = 0;
                    }
                }
            } else if (right >= piece->min.x && front >= piece->min.z && left <= piece->max.x && back < piece->max.z &&
                piece->type != TERR_OFF && (!CurTerr->platforms[piece->inst_id].inst_flags ||
                (*CurTerr->platforms[piece->inst_id].inst_flags & 2))) {
                head = (TERGROUP *)piece->data;
                while (head->id >= 0) {
                    faces = head->num_polys;
                    face = (TERTYPE *)(head + 1);
                    if (right >= head->min_x && left < head->max_x) {
                        if (front >= head->min_z && back < head->max_z) {
                            for (; faces > 0; faces--, face++) {
                                if (right >= face->min_x && left < face->max_x && front >= face->min_z
                                    && back < face->max_z) {
                                    if (TerrShowPolys) {
                                        ShowTerrPoly(face, *grid_ptr);
                                    }
                                    if (list < end && (!face->extra || (face->extra & mask))) {
                                        *list++ = face;
                                        count++;
                                    }
                                }
                            }
                            head = (TERGROUP *)face;
                        } else {
                            head = (TERGROUP *)(face + faces);
                        }
                    } else {
                        head = (TERGROUP *)(face + faces);
                    }
                }
                if (count) {
                    CLOSE_FACE_LIST(*grid_ptr);
                    count = 0;
                }
            }
        }
    }

    NuScratchRelease();
    list_head[0] = 0;
    list_head[1] = 0;
}

#define SIDE_UP 1
#define SIDE_DOWN 2

extern TERTYPE *ShadPoly asm("lbl_8040A5A4");
extern NUVEC ShadNorm asm("lbl_80348074");
extern short shadhit asm("lbl_8040A5DC");
extern short castnum asm("lbl_8040A5D4");
extern TERTYPE *ShadRoofPoly asm("lbl_8040A5AC");
extern float ShadRoofY asm("lbl_8040AE68");
extern short castroofnum asm("lbl_8040A5D8");
extern NUVEC ShadRoofNorm asm("lbl_8038E598");
extern short shadroofhit asm("lbl_8040A5E0");
extern TERTYPE *EShadPoly asm("lbl_8040A5A8");
extern NUVEC EShadNorm asm("lbl_8038E58C");
extern float EShadY asm("lbl_8040AE64");
extern short eshadhit asm("lbl_8040A5DE");
extern short ecastnum asm("lbl_8040A5D6");
extern TERTYPE *EShadRoofPoly asm("lbl_8040A5B0");
extern float EShadRoofY asm("lbl_8040AE60");
extern short ecastroofnum asm("lbl_8040A5DA");
extern NUVEC EShadRoofNorm asm("lbl_8038E580");
extern short eshadroofhit asm("lbl_8040A5E2");

float NewCast(NUVEC *pos, float max_height, float roof_height) {
    NUVEC below_norm;
    NUVEC above_norm;
    NUVEC e_below_norm;
    NUVEC e_above_norm;
    TERTYPE *below_poly;
    TERTYPE *above_poly;
    TERTYPE *e_below_poly;
    TERTYPE *e_above_poly;
    TERTYPE *poly;
    TERSCANSLOT *poly_ptr;
    short *hdr_ptr;
    float below_y;
    float above_y;
    float e_below_y;
    float e_above_y;
    float x;
    float y;
    float z;
    short above_item;
    short e_above_item;
    int item_idx;
    int poly_count;
    int hit;
    int in_first_tri;

    below_y = -NO_GROUND;
    below_poly = 0;
    above_y = NO_GROUND;
    above_poly = 0;
    e_below_y = -NO_GROUND;
    e_below_poly = 0;
    e_above_y = NO_GROUND;
    e_above_poly = 0;
    in_first_tri = 0;
    castnum = above_item = -1;
    ecastnum = e_above_item = -1;
    z = 0.0f;
    hdr_ptr = (short *)TerI->scan_buf;
    while (hdr_ptr[0] > 0) {
        item_idx = hdr_ptr[1];
        x = pos->x - CurTerr->items[item_idx].pos.x;
        z = pos->z - CurTerr->items[item_idx].pos.z;
        poly_ptr = (TERSCANSLOT *)(hdr_ptr + 2);
        for (poly_count = hdr_ptr[0]; poly_count > 0; poly_count--, poly_ptr++) {
            poly = poly_ptr->poly;

            if (poly->norm[1].y > NO_SECOND_TRIANGLE - 1.0f) {
                hit = 0;
                if (poly->norm[0].y > 0.0f) {
                    if (InsideLineF(x, z, poly->v[1].x, poly->v[1].z, poly->v[0].x, poly->v[0].z) &&
                        InsideLineF(x, z, poly->v[0].x, poly->v[0].z, poly->v[2].x, poly->v[2].z) &&
                        InsideLineF(x, z, poly->v[2].x, poly->v[2].z, poly->v[1].x, poly->v[1].z)) {
                        hit = SIDE_UP;
                    }
                } else if (poly->norm[0].y < 0.0f) {
                    if (InsideLineF(x, z, poly->v[0].x, poly->v[0].z, poly->v[1].x, poly->v[1].z) &&
                        InsideLineF(x, z, poly->v[2].x, poly->v[2].z, poly->v[0].x, poly->v[0].z) &&
                        InsideLineF(x, z, poly->v[1].x, poly->v[1].z, poly->v[2].x, poly->v[2].z)) {
                        hit = SIDE_DOWN;
                    }
                }
                if (hit) {
                    y = (poly->norm[0].x * (x - poly->v[0].x) + poly->norm[0].z * (z - poly->v[0].z)) / -poly->norm[0].y
                    +
                        (poly->v[0].y + CurTerr->items[item_idx].pos.y);

                    if (poly->extra) {
                        if (y <= pos->y && y > e_below_y && hit == SIDE_UP) {
                            e_below_poly = poly;
                            e_below_y = y;
                            e_below_norm = poly->norm[0];
                            ecastnum = item_idx;
                        } else if (y > pos->y && y <= e_above_y && (y != e_above_y
                            || poly->norm[0].y < e_above_norm.y)) {
                            e_above_poly = poly;
                            e_above_y = y;
                            e_above_norm = poly->norm[0];
                            e_above_item = item_idx;
                        }
                    } else {
                        if (y <= pos->y && y > below_y && hit == SIDE_UP) {
                            below_poly = poly;
                            below_y = y;
                            below_norm = poly->norm[0];
                            castnum = item_idx;
                        } else if (y > pos->y && y <= above_y && (y != above_y || poly->norm[0].y < above_norm.y)) {
                            above_poly = poly;
                            above_y = y;
                            above_norm = poly->norm[0];
                            above_item = item_idx;
                        }
                    }
                }
            } else {

                hit = 0;
                if (poly->norm[0].y > 0.0f) {
                    in_first_tri = InsideLineF(x, z, poly->v[2].x, poly->v[2].z, poly->v[1].x, poly->v[1].z);
                    if (in_first_tri) {
                        if (InsideLineF(x, z, poly->v[1].x, poly->v[1].z, poly->v[0].x, poly->v[0].z) &&
                            InsideLineF(x, z, poly->v[0].x, poly->v[0].z, poly->v[2].x, poly->v[2].z)) {
                            hit = SIDE_UP;
                        }
                    } else {
                        if (InsideLineF(x, z, poly->v[3].x, poly->v[3].z, poly->v[1].x, poly->v[1].z) &&
                            InsideLineF(x, z, poly->v[2].x, poly->v[2].z, poly->v[3].x, poly->v[3].z)) {
                            hit = SIDE_UP;
                        }
                    }
                } else if (poly->norm[0].y < 0.0f) {
                    in_first_tri = InsideLineF(x, z, poly->v[1].x, poly->v[1].z, poly->v[2].x, poly->v[2].z);
                    if (in_first_tri) {
                        if (InsideLineF(x, z, poly->v[0].x, poly->v[0].z, poly->v[1].x, poly->v[1].z) &&
                            InsideLineF(x, z, poly->v[2].x, poly->v[2].z, poly->v[0].x, poly->v[0].z)) {
                            hit = SIDE_DOWN;
                        }
                    } else {
                        if (InsideLineF(x, z, poly->v[1].x, poly->v[1].z, poly->v[3].x, poly->v[3].z) &&
                            InsideLineF(x, z, poly->v[3].x, poly->v[3].z, poly->v[2].x, poly->v[2].z)) {
                            hit = SIDE_DOWN;
                        }
                    }
                }
                if (hit) {
                    if (in_first_tri || poly->norm[1].y == 0.0f) {
                        y = (poly->norm[0].x * (x - poly->v[0].x) + poly->norm[0].z * (z - poly->v[0].z)) /
                        -poly->norm[0].y +
                            (poly->v[0].y + CurTerr->items[item_idx].pos.y);
                        if (poly->extra) {
                            if (y <= pos->y && y > e_below_y && hit == SIDE_UP) {
                                e_below_poly = poly;
                                e_below_y = y;
                                e_below_norm = poly->norm[0];
                                ecastnum = item_idx;
                            } else if (y > pos->y && y <= e_above_y && (y != e_above_y
                                || poly->norm[0].y < e_above_norm.y)) {
                                e_above_poly = poly;
                                e_above_y = y;
                                e_above_norm = poly->norm[0];
                                e_above_item = item_idx;
                            }
                        } else {
                            if (y <= pos->y && y > below_y && hit == SIDE_UP) {
                                below_poly = poly;
                                below_y = y;
                                below_norm = poly->norm[0];
                                castnum = item_idx;
                            } else if (y > pos->y && y <= above_y && (y != above_y || poly->norm[0].y < above_norm.y)) {
                                above_poly = poly;
                                above_y = y;
                                above_norm = poly->norm[0];
                                above_item = item_idx;
                            }
                        }
                    } else {
                        y = (poly->norm[1].x * (x - poly->v[3].x) + poly->norm[1].z * (z - poly->v[3].z)) /
                        -poly->norm[1].y +
                            (poly->v[3].y + CurTerr->items[item_idx].pos.y);
                        if (poly->extra) {
                            if (y <= pos->y && y > e_below_y && hit == SIDE_UP) {
                                e_below_poly = poly;
                                e_below_y = y;
                                e_below_norm = poly->norm[1];
                                ecastnum = item_idx;
                            } else if (y > pos->y && y <= e_above_y && (y != e_above_y
                                || poly->norm[1].y < e_above_norm.y)) {
                                e_above_poly = poly;
                                e_above_y = y;
                                e_above_norm = poly->norm[1];
                                e_above_item = item_idx;
                            }
                        } else {
                            if (y <= pos->y && y > below_y && hit == SIDE_UP) {
                                below_poly = poly;
                                below_y = y;
                                below_norm = poly->norm[1];
                                castnum = item_idx;
                            } else if (y > pos->y && y <= above_y && (y != above_y || poly->norm[1].y < above_norm.y)) {
                                above_poly = poly;
                                above_y = y;
                                above_norm = poly->norm[1];
                                above_item = item_idx;
                            }
                        }
                    }
                }
            }
        }
        hdr_ptr = (short *)poly_ptr;
    }

    if (e_above_y < NO_GROUND && e_above_norm.y < 0.0f && e_above_y < pos->y + roof_height) {
        if (above_y < NO_GROUND && above_norm.y < 0.0f && above_y < pos->y + roof_height && above_y < e_above_y) {
            EShadRoofY = NO_GROUND;
            EShadRoofPoly = 0;
        } else {
            eshadroofhit = 1;
            EShadRoofY = e_above_y;
            EShadRoofNorm.x = e_above_norm.x;
            EShadRoofNorm.y = e_above_norm.y;
            EShadRoofNorm.z = e_above_norm.z;
            EShadRoofPoly = e_above_poly;
            ecastroofnum = e_above_item;
        }
    } else {
        EShadRoofY = NO_GROUND;
        EShadRoofPoly = 0;
    }

    if (e_above_y < NO_GROUND && e_above_norm.y > 0.0f && e_above_y < pos->y + roof_height) {
        if (above_y < NO_GROUND && above_norm.y < 0.0f && above_y < pos->y + roof_height && above_y < e_above_y) {
            eshadhit = TERR_FOUND_NONE;
            EShadY = NO_GROUND;
            EShadNorm.y = 1.0f;
            EShadPoly = 0;
        } else {
            eshadhit = TERR_FOUND_ABOVE;
            EShadY = e_above_y;
            EShadNorm.x = e_above_norm.x;
            EShadNorm.y = e_above_norm.y;
            EShadNorm.z = e_above_norm.z;
            EShadPoly = e_above_poly;
            ecastnum = e_above_item;
        }
    } else if (e_below_y > -NO_GROUND) {
        if (below_y > -NO_GROUND && below_y > e_below_y) {
            eshadhit = TERR_FOUND_NONE;
            EShadY = NO_GROUND;
            EShadNorm.y = 1.0f;
            EShadPoly = 0;
        } else {
            eshadhit = TERR_FOUND_BELOW;
            EShadY = e_below_y;
            EShadNorm.x = e_below_norm.x;
            EShadNorm.y = e_below_norm.y;
            EShadNorm.z = e_below_norm.z;
            EShadPoly = e_below_poly;
        }
    } else {
        eshadhit = TERR_FOUND_NONE;
        EShadY = NO_GROUND;
        EShadNorm.y = 1.0f;
        EShadPoly = 0;
    }

    if (above_y < NO_GROUND && above_norm.y < 0.0f && above_y < pos->y + roof_height) {
        shadroofhit = 1;
        ShadRoofY = above_y;
        ShadRoofNorm.x = above_norm.x;
        ShadRoofNorm.y = above_norm.y;
        ShadRoofNorm.z = above_norm.z;
        ShadRoofPoly = above_poly;
        castroofnum = above_item;
    } else {
        ShadRoofY = NO_GROUND;
        ShadRoofPoly = 0;
    }

    if (above_y < NO_GROUND && above_norm.y > 0.0f && above_y < pos->y + max_height) {
        shadhit = TERR_FOUND_ABOVE;
        pos->y = above_y;
        ShadNorm.x = above_norm.x;
        ShadNorm.y = above_norm.y;
        ShadNorm.z = above_norm.z;
        ShadPoly = above_poly;
        castnum = above_item;
    } else if (below_y > -NO_GROUND) {
        shadhit = TERR_FOUND_BELOW;
        ShadNorm.x = below_norm.x;
        ShadNorm.y = below_norm.y;
        ShadNorm.z = below_norm.z;
        ShadPoly = below_poly;
        pos->y = below_y;
    } else {
        shadhit = TERR_FOUND_NONE;
        pos->y = NO_GROUND;
        ShadNorm.y = 1.0f;
        ShadPoly = 0;
    }
    return 0.0f;
}

#define SIN16_(angle) NuSinApprox_((int)(angle))
#define COS16_(angle) NuCosApprox_((int)(angle))

extern float NuFpDiv(float a, float b) asm("NuFdiv");
extern void NuVecCross_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecCross");
extern float NuCosApprox_(int angle) asm("NuCosApprox");
extern float NuSinApprox_(int angle) asm("NuSinApprox");

static inline void RotateVec(NUVEC *src, NUVEC *dst) {
    float z;

    z = src->y * SIN16_(TerI->rot_x) + src->z * COS16_(TerI->rot_x);
    dst->y = src->y * COS16_(TerI->rot_x) - src->z * SIN16_(TerI->rot_x);
    dst->z = z * COS16_(TerI->rot_y) - src->x * SIN16_(TerI->rot_y);
    dst->x = z * SIN16_(TerI->rot_y) + src->x * COS16_(TerI->rot_y);
}

int CheckCylinder(int from, int to, int *vert_mask, int clear_mask) {
    NUVEC perp;
    NUVEC edge;
    NUVEC side;
    NUVEC v;
    float d;
    float s;
    float perp_dist_sqr;
    float edge_len;
    float hit_z;
    float half_chord;

    if ((TerI->rot_v[from].x > TerI->y_offset && TerI->rot_v[to].x > TerI->y_offset) ||
        (TerI->rot_v[from].x < -TerI->y_offset && TerI->rot_v[to].x < -TerI->y_offset) ||
        (TerI->rot_v[from].y > TerI->y_offset && TerI->rot_v[to].y > TerI->y_offset) ||
        (TerI->rot_v[from].y < -TerI->y_offset && TerI->rot_v[to].y < -TerI->y_offset) ||
        (TerI->rot_v[from].z < -TerI->y_offset && TerI->rot_v[to].z < -TerI->y_offset) ||
        (TerI->rot_v[from].z > TerI->y_offset + TerI->move_len
            && TerI->rot_v[to].z > TerI->y_offset + TerI->move_len)) {
        *vert_mask &= clear_mask;
        return 0;
    }

    edge.x = TerI->rot_v[to].x - TerI->rot_v[from].x;
    edge.y = TerI->rot_v[to].y - TerI->rot_v[from].y;
    d = edge.x * edge.x + edge.y * edge.y;
    if (d < 1e-12f) {
        if ((TerI->rot_v[from].z <= 0.0f && TerI->rot_v[to].z >= 0.0f) ||
            (TerI->rot_v[from].z >= 0.0f && TerI->rot_v[to].z <= 0.0f)) {
            d = TerI->rot_v[to].x * TerI->rot_v[to].x + TerI->rot_v[to].y * TerI->rot_v[to].y;
            if (d <= TerI->radius_sqr) {
                d = NuFsqrt_(d);
                if (d - TerI->y_offset < TerI->hit_time) {
                    perp.x = -TerI->rot_v[to].x;
                    perp.y = -TerI->rot_v[to].y;
                    perp.z = 0.0f;
                    RotateVec(&perp, &perp);
                    if (perp.x * TerI->test_poly->norm[0].x + perp.y * TerI->test_poly->norm[0].y +
                        perp.z * TerI->test_poly->norm[0].z > 0.0f) {
                        TerI->hit_time = d - TerI->y_offset;
                        d = NuFpDiv(1.0f, d);
                        TerI->hit_type = TERR_HIT_EDGE | TERR_HIT_INSIDE;
                        TerI->hit_norm.x = -TerI->rot_v[to].x * d;
                        TerI->hit_norm.y = -TerI->rot_v[to].y * d;
                        TerI->hit_norm.z = 0.0f;
                        return 1;
                    }
                }
            }
        }
        return 0;
    }

    s = TerI->rot_v[from].x * edge.y - TerI->rot_v[from].y * edge.x;
    if (s * s > TerI->radius_sqr * d) {
        *vert_mask &= clear_mask;
        return 0;
    }

    perp_dist_sqr = s * NuFpDiv(s, d);
    edge.z = TerI->rot_v[to].z - TerI->rot_v[from].z;
    edge_len = NuFsqrt_(edge.x * edge.x + edge.y * edge.y + edge.z * edge.z);
    d = NuFpDiv(1.0f, edge_len);
    edge.x *= d;
    edge.y *= d;
    edge.z *= d;

    perp.x = -edge.y;
    perp.y = edge.x;
    s = perp.x * perp.x + perp.y * perp.y;

    v.x = -TerI->rot_v[from].x;
    v.y = -TerI->rot_v[from].y;
    v.z = -TerI->rot_v[from].z;
    NuVecCross_(&v, &v, &edge);

    hit_z = -NuFpDiv(v.x * perp.x + v.y * perp.y, s);
    side.x = perp.y * edge.z;
    side.y = -(perp.x * edge.z);
    side.z = perp.x * edge.y - perp.y * edge.x;
    s = NuFsqrt_(side.x * side.x + side.y * side.y + side.z * side.z);
    side.z = NuFpDiv(side.z, s);

    half_chord = NuFpDiv(NuFsqrt_(TerI->radius_sqr - perp_dist_sqr), side.z);
    if (half_chord < 0.0f) {
        hit_z += half_chord;
    } else {
        hit_z -= half_chord;
    }

    if (hit_z >= 0.0f && hit_z <= TerI->move_len) {
        s = edge.x * -TerI->rot_v[from].x + edge.y * -TerI->rot_v[from].y + edge.z * (hit_z - TerI->rot_v[from].z);
        if (s > 0.0f && s <= edge_len) {
            if (NuFpDiv(hit_z, TerI->move_len) < TerI->hit_time) {
                TerI->hit_type = TERR_HIT_EDGE;
                TerI->hit_time = NuFpDiv(hit_z, TerI->move_len);
                TerI->hit_norm.x = -(TerI->rot_v[from].x + edge.x * s);
                TerI->hit_norm.y = -(TerI->rot_v[from].y + edge.y * s);
                TerI->hit_norm.z = hit_z - (TerI->rot_v[from].z + edge.z * s);
                *vert_mask &= clear_mask;
                return 1;
            }
            *vert_mask &= clear_mask;
            return 0;
        }
    }

    if ((TerI->rot_v[from].z >= -TerI->y_offset || TerI->rot_v[to].z >= -TerI->y_offset) &&
        (TerI->rot_v[from].z <= TerI->y_offset || TerI->rot_v[to].z <= TerI->y_offset)) {
        d = -edge.x * TerI->rot_v[from].x - edge.y * TerI->rot_v[from].y - edge.z * TerI->rot_v[from].z;
        s = edge.x * (TerI->rot_v[to].x - TerI->rot_v[from].x) +
            edge.y * (TerI->rot_v[to].y - TerI->rot_v[from].y) +
            edge.z * (TerI->rot_v[to].z - TerI->rot_v[from].z);
        if (d < 0.0f || d > s) {
            return 0;
        }

        edge.x = edge.x * d + TerI->rot_v[from].x;
        edge.y = edge.y * d + TerI->rot_v[from].y;
        edge.z = edge.z * d + TerI->rot_v[from].z;
        d = edge.x * edge.x + edge.y * edge.y + edge.z * edge.z;
        if (d < TerI->radius_sqr) {
            d = NuFsqrt_(d);
            if (d - TerI->y_offset < TerI->hit_time) {
                RotateVec(&edge, &perp);
                if (perp.x * TerI->test_poly->norm[0].x + perp.y * TerI->test_poly->norm[0].y +
                    perp.z * TerI->test_poly->norm[0].z < 0.0f) {
                    TerI->hit_time = d - TerI->y_offset;
                    TerI->hit_type = TERR_HIT_EDGE | TERR_HIT_INSIDE;
                    d = 1.0f / d;
                    TerI->hit_norm.x = -edge.x * d;
                    TerI->hit_norm.y = -edge.y * d;
                    TerI->hit_norm.z = -edge.z * d;
                    return 1;
                }
            }
        }
    }

    return 0;
}

s32 CheckSphere(s32 idx) {
    f32 d_sq;
    f32 dz;
    f32 t;

    if (lbl_8040AE5C->local_verts[idx].z < -lbl_8040AE5C->rad) {
        return 0;
    }
    if (lbl_8040AE5C->local_verts[idx].z > lbl_8040AE5C->rad + lbl_8040AE5C->len) {
        return 0;
    }
    d_sq = lbl_8040AE5C->local_verts[idx].x * lbl_8040AE5C->local_verts[idx].x +
           lbl_8040AE5C->local_verts[idx].y * lbl_8040AE5C->local_verts[idx].y;
    if (d_sq > lbl_8040AE5C->rad_sq) {
        return 0;
    }
    dz = NuFsqrt(lbl_8040AE5C->rad_sq - d_sq);
    t = lbl_8040AE5C->local_verts[idx].z - dz;
    if (t < 0.0f || t > lbl_8040AE5C->len) {
        d_sq += lbl_8040AE5C->local_verts[idx].z * lbl_8040AE5C->local_verts[idx].z;
        if (d_sq < lbl_8040AE5C->rad_sq) {
            f32 pen;
            d_sq = NuFsqrt(d_sq);
            pen = d_sq - lbl_8040AE5C->rad;
            if (pen < lbl_8040AE5C->best_t) {
                terrainpoly_s *poly = lbl_8040AE5C->poly;
                dz = (lbl_8040AE5C->pos.x - poly->verts[idx].x) * poly->normal.x +
                     (lbl_8040AE5C->pos.y - poly->verts[idx].y) * poly->normal.y +
                     (lbl_8040AE5C->pos.z - poly->verts[idx].z) * poly->normal.z;
                if (dz > 0.0f) {
                    dz = 1.0f / d_sq;
                    lbl_8040AE5C->best_t = pen;
                    lbl_8040AE5C->type = 19;
                    lbl_8040AE5C->norm.x = -lbl_8040AE5C->local_verts[idx].x * dz;
                    lbl_8040AE5C->norm.y = -lbl_8040AE5C->local_verts[idx].y * dz;
                    lbl_8040AE5C->norm.z = -lbl_8040AE5C->local_verts[idx].z * dz;
                    return 1;
                }
            }
        }
        return 0;
    }
    d_sq = t / lbl_8040AE5C->len;
    if (d_sq < lbl_8040AE5C->best_t) {
        lbl_8040AE5C->type = 3;
        lbl_8040AE5C->best_t = d_sq;
        lbl_8040AE5C->norm.x = -lbl_8040AE5C->local_verts[idx].x;
        lbl_8040AE5C->norm.y = -lbl_8040AE5C->local_verts[idx].y;
        lbl_8040AE5C->norm.z = -dz;
        return 1;
    }
    return 0;
}
s32 CheckSphereTer(terrainvec_s *p, f32 r) {
    f32 sum_r;
    f32 r_sq;
    f32 d_sq;
    f32 dz;
    f32 t;

    if (p->z < -lbl_8040AE5C->rad - r) {
        return 0;
    }
    sum_r = lbl_8040AE5C->rad + r;
    if (p->z > sum_r + lbl_8040AE5C->len) {
        return 0;
    }
    r_sq = sum_r * sum_r;
    d_sq = p->x * p->x + p->y * p->y;
    if (d_sq > r_sq) {
        return 0;
    }
    dz = NuFsqrt(r_sq - d_sq);
    t = p->z - dz;
    if (t < 0.0f || t > lbl_8040AE5C->len) {
        d_sq += p->z * p->z;
        if (d_sq < r_sq) {
            dz = 1.0f / NuFsqrt(d_sq);
            lbl_8040AE5C->type = 20;
            lbl_8040AE5C->best_t = 0.0f;
            lbl_8040AE5C->norm.x = -p->x * dz;
            lbl_8040AE5C->norm.y = -p->y * dz;
            lbl_8040AE5C->norm.z = -p->z * dz;
            return 1;
        }
        return 0;
    }
    d_sq = t / lbl_8040AE5C->len;
    if (d_sq < lbl_8040AE5C->best_t) {
        lbl_8040AE5C->type = 4;
        lbl_8040AE5C->best_t = d_sq;
        lbl_8040AE5C->norm.x = -p->x;
        lbl_8040AE5C->norm.y = -p->y;
        lbl_8040AE5C->norm.z = -dz;
        return 1;
    }
    return 0;
}
short InsidePolLines(float px, float py, float pz, float ax, float ay, float az, float bx, float by, float bz,
    NUVEC *norm);

int CheckCylinder(int from, int to, int *vert_mask, int clear_mask);

extern const f32 lbl_80195054[];
extern const f32 lbl_80195058[];

s32 HitPoly(terrainpoly_s *poly, f32 start1, f32 end1, f32 start2, f32 end2) {
    terrainvec_s candidate;
    f32 lastZ;
    s32 edgeMask;
    f32 min1;
    f32 best;
    f32 min2;
    f32 minEdge1;
    f32 minEdge2;
    f32 minVertex;
    f32 rawTime;
    f32 y1;
    f32 originZ1;
    f32 y2;
    f32 originZ2;
    f32 z1;
    f32 offset1;
    f32 originY1;
    f32 z2;
    f32 offset2;
    f32 originY2;
    f32 originX1;
    f32 originX2;
    f32 x1;
    f32 x2;
    f32 normalY;
    f32 t;
    s32 testFirst;
    s32 testSecond;
    s32 hit;
    u8 edgeFlags;
    u8 vertexFlags1;
    u8 vertexFlags2;

    x1 = (lbl_8040AE5C->pos.x - (lbl_8040AE5C->rad * poly->normal.x)) - poly->verts[0].x;
    candidate.x = x1;
    t = lbl_80195054[0];
    hit = 0;
    testFirst = 0;
    y1 = (lbl_8040AE5C->pos.y - (lbl_8040AE5C->rad * poly->normal.y)) - poly->verts[0].y;
    candidate.y = y1;
    z1 = (lbl_8040AE5C->pos.z - (lbl_8040AE5C->rad * poly->normal.z)) - poly->verts[0].z;
    candidate.z = z1;
    if ((start1 > t) && (end1 < t)) {
        t = start1 / (start1 - end1);
        testFirst = 1;
        candidate.x = (lbl_8040AE5C->delta.x * t) + x1;
        candidate.y = (lbl_8040AE5C->delta.y * t) + y1;
        candidate.z = (lbl_8040AE5C->delta.z * t) + z1;
    } else if ((start1 <= lbl_80195054[0]) && (end1 <= lbl_80195054[0])) {
        min1 = -lbl_8040AE5C->rad;
        if ((start1 >= min1) && (end1 >= min1)) {
            offset1 = -start1;
            t = start1;
            testFirst = 1;
            candidate.x += offset1 * poly->normal.x;
            candidate.y += offset1 * poly->normal.y;
            candidate.z += offset1 * poly->normal.z;
        }
    }
    if (testFirst != 0) {
        originZ1 = poly->verts[0].z;
        originX1 = poly->verts[0].x;
        originY1 = poly->verts[0].y;
        lastZ = poly->verts[2].z - originZ1;
        if (InsidePolLines(candidate.x, candidate.y, candidate.z, poly->verts[1].x - originX1,
            poly->verts[1].y - originY1, poly->verts[1].z - originZ1, poly->verts[2].x - originX1,
            poly->verts[2].y - originY1, lastZ, &poly->normal) != 0) {
            best = lbl_8040AE5C->best_t;
            if (t <= best) {
                lbl_8040AE5C->type = start1 > lbl_80195054[0] ? 1 : 0x11;
                hit = 1;
                lbl_8040AE5C->best_t = t;
                lbl_8040AE5C->norm.x = poly->normal.x;
                lbl_8040AE5C->norm.y = poly->normal.y;
                lbl_8040AE5C->norm.z = poly->normal.z;
                lbl_8040AE5C->unk35 = poly->unk63 & 1;
            }
        }
    }
    normalY = poly->normal2.y;
    if (normalY < lbl_80195058[0]) {
        testSecond = 0;
        x2 = (lbl_8040AE5C->pos.x - (lbl_8040AE5C->rad * poly->normal2.x)) - poly->verts[3].x;
        candidate.x = x2;
        y2 = (lbl_8040AE5C->pos.y - (lbl_8040AE5C->rad * normalY)) - poly->verts[3].y;
        candidate.y = y2;
        z2 = (lbl_8040AE5C->pos.z - (lbl_8040AE5C->rad * poly->normal2.z)) - poly->verts[3].z;
        candidate.z = z2;
        if ((start2 > 0.0f) && (end2 < 0.0f)) {
            t = start2 / (start2 - end2);
            testSecond = 1;
            candidate.x = (lbl_8040AE5C->delta.x * t) + x2;
            candidate.y = (lbl_8040AE5C->delta.y * t) + y2;
            candidate.z = (lbl_8040AE5C->delta.z * t) + z2;
        } else if ((start2 <= lbl_80195054[0]) && (end2 <= lbl_80195054[0])) {
            min2 = -lbl_8040AE5C->rad;
            if ((start2 >= min2) && (end2 >= min2)) {
                offset2 = -start2;
                t = start2;
                testSecond = 1;
                candidate.x += offset2 * poly->normal2.x;
                candidate.y += offset2 * poly->normal2.y;
                candidate.z += offset2 * poly->normal2.z;
            }
        }
        if (testSecond != 0) {
            originZ2 = poly->verts[3].z;
            originX2 = poly->verts[3].x;
            originY2 = poly->verts[3].y;
            lastZ = poly->verts[1].z - originZ2;
            if ((InsidePolLines(candidate.x, candidate.y, candidate.z, poly->verts[2].x - originX2,
                poly->verts[2].y - originY2, poly->verts[2].z - originZ2, poly->verts[1].x - originX2,
                poly->verts[1].y - originY2, lastZ, &poly->normal2) != 0) && (t < lbl_8040AE5C->best_t)) {
                lbl_8040AE5C->type = start2 > lbl_80195054[0] ? 1 : 0x11;
                lbl_8040AE5C->best_t = t;
                lbl_8040AE5C->norm.x = poly->normal2.x;
                lbl_8040AE5C->norm.y = poly->normal2.y;
                lbl_8040AE5C->norm.z = poly->normal2.z;
                /* Finish the normal before recording the second face flag. */
                asm("" : : "m"(lbl_8040AE5C->norm.z));
                lbl_8040AE5C->unk35 = ((u8) poly->unk63 >> 1U) & 1;
                hit = 1;
            }
        }
    }
    /* Test the remaining edges and vertices for a nonzero radius. */
    if (lbl_8040AE5C->rad != lbl_80195054[0]) {
        lbl_8040AE5C->poly = poly;
        edgeMask = 0xF;
        DeRotateTerrain(poly);
        minEdge1 = -lbl_8040AE5C->rad;
        if (start1 >= minEdge1) {
            if (CheckCylinder(0, 1, &edgeMask, 0xC) != 0) {
                hit |= 1;
                lbl_8040AE5C->pad89 = 1;
                lbl_8040AE5C->unk35 = poly->unk63 & 1;
            }
            if (CheckCylinder(2, 0, &edgeMask, 0xA) != 0) {
                hit |= 1;
                lbl_8040AE5C->pad89 = 3;
                lbl_8040AE5C->unk35 = poly->unk63 & 1;
            }
        }
        if (CheckCylinder(1, 2, &edgeMask, 9) != 0) {
            hit |= 1;
            lbl_8040AE5C->pad89 = 2;
            edgeFlags = poly->unk63;
            lbl_8040AE5C->unk35 = (edgeFlags & 1) | ((edgeFlags & 2) >> 1);
        }
        if (poly->normal2.y < lbl_80195058[0]) {
            minEdge2 = -lbl_8040AE5C->rad;
            if (start2 >= minEdge2) {
                if (CheckCylinder(1, 3, &edgeMask, 5) != 0) {
                    hit |= 1;
                    lbl_8040AE5C->pad89 = 4;
                    lbl_8040AE5C->unk35 = ((u8) poly->unk63 >> 1U) & 1;
                }
                if (CheckCylinder(3, 2, &edgeMask, 3) != 0) {
                    hit |= 1;
                    lbl_8040AE5C->pad89 = 5;
                    lbl_8040AE5C->unk35 = ((u8) poly->unk63 >> 1U) & 1;
                }
                if ((edgeMask & 8) && (CheckSphere(3) != 0)) {
                    hit = 1;
                    lbl_8040AE5C->unk35 = ((u8) poly->unk63 >> 1U) & 1;
                }
            }
        }
        minVertex = -lbl_8040AE5C->rad;
        if (start1 >= minVertex) {
            if ((edgeMask & 1) && (CheckSphere(0) != 0)) {
                hit = 1;
                lbl_8040AE5C->unk35 = poly->unk63 & 1;
            }
            if ((edgeMask & 2) && (CheckSphere(1) != 0)) {
                vertexFlags1 = poly->unk63;
                hit = 1;
                lbl_8040AE5C->unk35 = (vertexFlags1 & 1) | ((vertexFlags1 & 2) >> 1);
            }
        }
        if ((edgeMask & 4) && (CheckSphere(2) != 0)) {
            vertexFlags2 = poly->unk63;
            hit = 1;
            lbl_8040AE5C->unk35 = (vertexFlags2 & 1) | ((vertexFlags2 & 2) >> 1);
        }
    }
    if (hit != 0) {
        lbl_8040AE5C->hit_poly = poly;
    }
    rawTime = lbl_8040AE5C->best_t;
    lbl_8040AE5C->raw_t = rawTime;
    if (rawTime < lbl_80195054[0]) {
        lbl_8040AE5C->best_t = lbl_80195054[0];
    }
    return hit;
}

/* Retail .rodata 0x80195058..0x8019505C (stripped/unmatched pool). */
static const u32 unk_80195058[1] __attribute__((section(".rodata"))) = { 0x47800000 };

#define WALL_SPLINE_RANGE 64.0f
#define WALL_SPLINE_TOLERANCE 0.0005f

extern TERWALLPOINT *WallSplList asm("lbl_8040A5B4");
extern unsigned char TerrWallTab[4] asm("lbl_8040A59C");
extern unsigned char TerrWallInfo asm("lbl_8040A598");
extern float NuVecNorm_(NUVEC *out, NUVEC *v) asm("NuVecNorm");
extern int WallSplCount asm("lbl_8040A5B8");

int HitWallSpline(void) {
    NUVEC norm;
    NUVEC edge;
    NUVEC pt;
    float hit;
    float d_start;
    float d_end;
    float t;
    float along;
    float d;
    float dist_sq;
    int i;

    norm.y = 0.0f;
    if (!WallSplCount) {
        return 0;
    }
    hit = 0.0f;
    for (i = 0; i < WallSplCount; i += 2) {

        if (NuFabs(TerI->pos.x - WallSplList[i].pos.x) < WALL_SPLINE_RANGE
            && NuFabs(TerI->pos.z - WallSplList[i].pos.z) < WALL_SPLINE_RANGE) {
            norm.x = WallSplList[i + 1].pos.z - WallSplList[i].pos.z;
            norm.z = WallSplList[i].pos.x - WallSplList[i + 1].pos.x;
            NuVecNorm_(&norm, &norm);
            d_end = norm.x * (TerI->pos.x + TerI->move.x - WallSplList[i].pos.x) +
                norm.z * (TerI->pos.z + TerI->move.z - WallSplList[i].pos.z) - TerI->y_offset;
            d_start = (norm.x * (TerI->pos.x - WallSplList[i].pos.x)) + norm.z * (TerI->pos.z - WallSplList[i].pos.z) - TerI->y_offset;
            if ((d_end < 0.0f || d_start < 0.0f) && d_start > -TerI->y_offset) {
                edge.x = WallSplList[i + 1].pos.x - WallSplList[i].pos.x;
                edge.z = WallSplList[i + 1].pos.z - WallSplList[i].pos.z;
                if (d_start < 0.0f) {
                    t = d_start;
                    pt.x = TerI->pos.x - norm.x * t - TerI->y_offset * norm.x;
                    pt.z = TerI->pos.z - norm.z * t - TerI->y_offset * norm.z;
                } else {
                    t = d_start / (d_start - d_end);
                    pt.x = TerI->pos.x + TerI->move.x * t - TerI->y_offset * norm.x;
                    pt.z = TerI->pos.z + TerI->move.z * t - TerI->y_offset * norm.z;
                }
                along = (edge.x * (pt.x - WallSplList[i].pos.x)) + (edge.z * (pt.z - WallSplList[i].pos.z));

                if (along >= -0.00005f) {
                    d = -edge.x * (pt.x - WallSplList[i + 1].pos.x) - edge.z * (pt.z - WallSplList[i + 1].pos.z);
                    if (d >= -0.00005f && t < TerI->hit_time) {
                        if (d_start > 0.0f) {
                            TerI->hit_type = TERR_HIT_FACE;
                        } else {
                            TerI->hit_type = TERR_HIT_FACE | TERR_HIT_INSIDE;
                        }
                        TerI->hit_time = t;
                        TerI->hit_norm.x = norm.x;
                        TerI->hit_norm.y = norm.y;
                        TerI->hit_norm.z = norm.z;
                        TerI->hit_item = -1;
                        hit = 1.0f;
                        TerI->wall_hit = TERR_KIND_ALWAYS_WALL;
                        TerI->hit_poly = 0;
                        TerrWallInfo = 1;
                        TerrWallTab[0] = WallSplList[i].surface;
                        TerrWallTab[1] = WallSplList[i].extra;
                    }
                }
            }

            along = (TerI->y_offset + 0.005f + TerI->move_xz_len) * (TerI->y_offset + 0.005f + TerI->move_xz_len);
            if (NuFabs(WallSplList[i].pos.x - TerI->pos.x) < WALL_SPLINE_RANGE) {
                if (NuFabs(WallSplList[i].pos.z - TerI->pos.z) < WALL_SPLINE_RANGE &&
                    (WallSplList[i].pos.x - TerI->pos.x) * (WallSplList[i].pos.x - TerI->pos.x) +
                    (WallSplList[i].pos.z - TerI->pos.z) * (WallSplList[i].pos.z - TerI->pos.z) < along) {
                    edge.x = TerI->move.x;
                    edge.y = 0.0f;
                    edge.z = TerI->move.z;
                    NuVecNorm_(&edge, &edge);
                    along = (edge.x * (WallSplList[i].pos.x - TerI->pos.x)) + (edge.z * (WallSplList[i].pos.z - TerI->pos.z));
                    if (along >= 0.0f) {
                        pt.x = TerI->pos.x + edge.x * along;
                        pt.z = TerI->pos.z + edge.z * along;
                        if ((TerI->y_offset + WALL_SPLINE_TOLERANCE) * (TerI->y_offset + WALL_SPLINE_TOLERANCE) >=
                            (WallSplList[i].pos.x - pt.x) * (WallSplList[i].pos.x - pt.x) +
                            (WallSplList[i].pos.z - pt.z) * (WallSplList[i].pos.z - pt.z)) {
                            d = NuFsqrt_(TerI->y_offset * TerI->y_offset -
                                (WallSplList[i].pos.x - pt.x) * (WallSplList[i].pos.x - pt.x) -
                                (WallSplList[i].pos.z - pt.z) * (WallSplList[i].pos.z - pt.z));
                            along -= d;

                            if (along >= -WALL_SPLINE_TOLERANCE
                                && along * along <= TerI->move.x * TerI->move.x + TerI->move.z * TerI->move.z) {
                                d = NuFsqrt_(TerI->move.x * TerI->move.x + TerI->move.z * TerI->move.z);
                                d = NuFpDiv(along, d);
                                if (d < 0.0f) {
                                    d = 0.0f;
                                }
                                if (d < TerI->hit_time) {
                                    norm.x = TerI->pos.x + edge.x * along - WallSplList[i].pos.x;
                                    norm.z = TerI->pos.z + edge.z * along - WallSplList[i].pos.z;
                                    NuVecNorm_(&norm, &norm);
                                    TerI->hit_type = TERR_HIT_FACE;
                                    TerI->hit_time = d;
                                    TerI->hit_norm.x = norm.x;
                                    TerI->hit_norm.y = norm.y;
                                    TerI->hit_norm.z = norm.z;
                                    TerI->wall_hit = TERR_KIND_ALWAYS_WALL;
                                    TerI->hit_item = -1;
                                    TerI->hit_poly = 0;
                                    hit = 1.0f;
                                    TerrWallInfo = 1;
                                    TerrWallTab[0] = WallSplList[i].surface;
                                    TerrWallTab[1] = WallSplList[i].extra;
                                }
                            } else {

                                dist_sq = (WallSplList[i].pos.x - TerI->pos.x) * (WallSplList[i].pos.x - TerI->pos.x) +
                                    (WallSplList[i].pos.z - TerI->pos.z) * (WallSplList[i].pos.z - TerI->pos.z);
                                if ((TerI->y_offset + WALL_SPLINE_TOLERANCE) * (TerI->y_offset + WALL_SPLINE_TOLERANCE) >= dist_sq) {
                                    norm.x = TerI->pos.x - WallSplList[i].pos.x;
                                    norm.z = TerI->pos.z - WallSplList[i].pos.z;
                                    NuVecNorm_(&norm, &norm);
                                    TerI->hit_type = TERR_HIT_FACE | TERR_HIT_INSIDE;
                                    TerI->hit_time = NuFsqrt_(dist_sq) - TerI->y_offset - WALL_SPLINE_TOLERANCE;
                                    TerI->hit_norm.x = norm.x;
                                    TerI->hit_norm.y = norm.y;
                                    TerI->hit_norm.z = norm.z;
                                    TerI->wall_hit = TERR_KIND_ALWAYS_WALL;
                                    TerI->hit_item = -1;
                                    TerI->hit_poly = 0;
                                    hit = 1.0f;
                                    TerrWallInfo = 1;
                                    TerrWallTab[0] = WallSplList[i].surface;
                                    TerrWallTab[1] = WallSplList[i].extra;
                                }
                            }
                        } else {

                            dist_sq = (WallSplList[i].pos.x - TerI->pos.x) * (WallSplList[i].pos.x - TerI->pos.x) +
                                (WallSplList[i].pos.z - TerI->pos.z) * (WallSplList[i].pos.z - TerI->pos.z);
                            if ((TerI->y_offset + WALL_SPLINE_TOLERANCE) * (TerI->y_offset + WALL_SPLINE_TOLERANCE) >= dist_sq) {
                                norm.x = TerI->pos.x - WallSplList[i].pos.x;
                                norm.z = TerI->pos.z - WallSplList[i].pos.z;
                                NuVecNorm_(&norm, &norm);
                                TerI->hit_type = TERR_HIT_FACE | TERR_HIT_INSIDE;
                                TerI->hit_time = NuFsqrt_(dist_sq) - TerI->y_offset - WALL_SPLINE_TOLERANCE;
                                TerI->hit_norm.x = norm.x;
                                TerI->hit_norm.y = norm.y;
                                TerI->hit_norm.z = norm.z;
                                TerI->wall_hit = TERR_KIND_ALWAYS_WALL;
                                TerI->hit_item = -1;
                                TerI->hit_poly = 0;
                                hit = 1.0f;
                                TerrWallInfo = 1;
                                TerrWallTab[0] = WallSplList[i].surface;
                                TerrWallTab[1] = WallSplList[i].extra;
                            }
                        }
                    } else {

                        dist_sq = (WallSplList[i].pos.x - TerI->pos.x) * (WallSplList[i].pos.x - TerI->pos.x) +
                            (WallSplList[i].pos.z - TerI->pos.z) * (WallSplList[i].pos.z - TerI->pos.z);
                        if ((TerI->y_offset + WALL_SPLINE_TOLERANCE) * (TerI->y_offset + WALL_SPLINE_TOLERANCE) >= dist_sq) {
                            norm.x = TerI->pos.x - WallSplList[i].pos.x;
                            norm.z = TerI->pos.z - WallSplList[i].pos.z;
                            NuVecNorm_(&norm, &norm);
                            TerI->hit_type = TERR_HIT_FACE | TERR_HIT_INSIDE;
                            TerI->hit_time = NuFsqrt_(dist_sq) - TerI->y_offset - WALL_SPLINE_TOLERANCE;
                            TerI->hit_norm.x = norm.x;
                            TerI->hit_norm.y = norm.y;
                            TerI->hit_norm.z = norm.z;
                            TerI->wall_hit = TERR_KIND_ALWAYS_WALL;
                            TerI->hit_item = -1;
                            TerI->hit_poly = 0;
                            hit = 1.0f;
                            TerrWallInfo = 1;
                            TerrWallTab[0] = WallSplList[i].surface;
                            TerrWallTab[1] = WallSplList[i].extra;
                        }
                    }
                }
            }
        }
    }
    TerI->unclamped_hit_time = TerI->hit_time;
    if (TerI->hit_time < 0.0f) {
        TerI->hit_time = 0.0f;
    }
    return hit;
}

#define NO_HIT_TIME 999.9f

extern short *TerrOverRideScan asm("lbl_8040A5F4");
extern int plathitid asm("lbl_8040A5D0");
extern TERSPHERE SphereData[] asm("lbl_802B13B4");
extern int CheckSphereTer_(NUVEC *point, float radius) asm("CheckSphereTer");
extern void DeRotatePoint_(NUVEC *pt) asm("DeRotatePoint");
extern int curSphereter asm("lbl_8040A588");
extern int PlatCrush asm("lbl_8040A5CC");
extern int HitPoly_(float d0_start, float d0_end, float d1_start, float d1_end, TERTYPE *face) asm("HitPoly");
extern int HitWallSpline_(void) asm("HitWallSpline");
extern int abs(int value);

int HitTerrain(void) {
    NUVEC pt;
    float d0_start = 0.0f;
    float d0_end = 0.0f;
    float d1_start = 0.0f;
    float d1_end = 0.0f;
    float radius;
    TERSCANSLOT *scan_ptr;
    TERSCANSLOT *poly_ptr;
    TERTYPE *poly;
    int hit;
    int check_poly;
    int i;

    if (!TerrOverRideScan) {
        scan_ptr = TerI->scan_buf;
    } else {
        scan_ptr = (TERSCANSLOT *)TerrOverRideScan;
    }
    radius = TerI->y_offset;
    hit = 0;
    TerI->wall_hit = 0;
    TerI->hit_type = TERR_HIT_NONE;
    TerI->hit_time = NO_HIT_TIME;
    TerI->hit_item = -1;
    HitWallSpline_();
    TerI->move_xz_len = NuFsqrt_(TerI->move.x * TerI->move.x + TerI->move.z * TerI->move.z);
again:
    while (scan_ptr->hdr.count > 0) {

        TerI->rel_pos.x = TerI->pos.x - CurTerr->items[scan_ptr->hdr.item_idx].pos.x;
        TerI->rel_pos.y = TerI->pos.y - CurTerr->items[scan_ptr->hdr.item_idx].pos.y;
        TerI->rel_pos.z = TerI->pos.z - CurTerr->items[scan_ptr->hdr.item_idx].pos.z;
        TerI->rel_end.x = TerI->pos.x + TerI->move.x - CurTerr->items[scan_ptr->hdr.item_idx].pos.x;
        TerI->rel_end.y = TerI->pos.y + TerI->move.y - CurTerr->items[scan_ptr->hdr.item_idx].pos.y;
        TerI->rel_end.z = TerI->pos.z + TerI->move.z - CurTerr->items[scan_ptr->hdr.item_idx].pos.z;
        poly_ptr = scan_ptr + 1;
        for (i = scan_ptr->hdr.count; i > 0; i--) {
            poly = poly_ptr->poly;
            check_poly = 0;

            d0_end = (poly->norm[0].x * (TerI->rel_end.x - poly->v[0].x) + poly->norm[0].y * (TerI->rel_end.y -
            poly->v[0].y)) +
                poly->norm[0].z * (TerI->rel_end.z - poly->v[0].z) - radius - TerI->plane_bias;
            if (d0_end < 0.0f) {
                d0_start = poly->norm[0].x * (TerI->rel_pos.x - poly->v[0].x) +
                    poly->norm[0].y * (TerI->rel_pos.y - poly->v[0].y) + poly->norm[0].z * (TerI->rel_pos.z -
                    poly->v[0].z) -
                    radius;
                if (d0_start > -radius) {
                    check_poly = 1;
                }
            }
            if (poly->norm[1].y < NO_SECOND_TRIANGLE) {
                d1_end = poly->norm[1].x * (TerI->rel_end.x - poly->v[3].x) + poly->norm[1].y * (TerI->rel_end.y -
                poly->v[3].y) +
                    (poly->norm[1].z * (TerI->rel_end.z - poly->v[3].z)) - radius - TerI->plane_bias;
                if (d1_end < 0.0f) {
                    d1_start = poly->norm[1].x * (TerI->rel_pos.x - poly->v[3].x) +
                        (poly->norm[1].y * (TerI->rel_pos.y - poly->v[3].y)) + (poly->norm[1].z * (TerI->rel_pos.z -
                        poly->v[3].z)) -
                        radius;
                    if (d1_start > -radius) {
                        check_poly = 1;
                    }
                }
            }
            if (check_poly && HitPoly_(d0_start, d0_end, d1_start, d1_end, poly)) {
                hit = 1;
                TerI->hit_item = scan_ptr->hdr.item_idx;

                if (TerI->hit_type & TERR_HIT_INSIDE) {
                    if (TerI->hit_poly->scan_flags & TERR_CRUSH) {
                        PlatCrush = TerI->hit_poly->surface + 1;
                    }
                }
            }
            poly_ptr++;
        }
        scan_ptr = poly_ptr;
    }

    if (scan_ptr->hdr.count < 0) {
        while (scan_ptr->hdr.count < 0) {
            scan_ptr += abs(scan_ptr->hdr.count) + 1;
        }
        goto again;
    }

    for (i = 0; i < curSphereter; i++) {
        pt = SphereData[i].pos;
        pt.y = pt.y * TerI->sphere_y_scale - TerI->y_offset * TerI->sphere_y_off_scale;
        DeRotatePoint_(&pt);
        hit |= CheckSphereTer_(&pt, SphereData[i].radius);
    }
    if (TerI->hit_type && TerI->hit_item != -1) {
        if (CurTerr->items[TerI->hit_item].type == TERR_PLATFORM) {
            plathitid = CurTerr->items[TerI->hit_item].inst_id;
        }
    }
    TerrOverRideScan = 0;
    return hit;
}

/* Retail .rodata 0x80195084..0x80195090 (stripped/unmatched pool). */
static const u32 unk_80195084[3] = { 0, 0x4479F99A, 0x47800000 };

extern int platinrange asm("lbl_8040A5E8");
extern void *ScaleTerrainT1 asm("lbl_804083A0");
extern int ScanWallsOnly asm("lbl_8040839C");

void fn_80053860(int platforms, int mask, int without) {
    int kind[2];
    TERWALLSPLINE *box;
    short *list_head;
    int j;
    float minx;
    float maxx;
    float miny;
    float maxy;
    float maxz;
    float minz;
    float reach;
    int faces;
    int i;

    ScanWallsOnly = 0;
    ScaleTerrain = ScaleTerrainT1;
    platinrange = 0;
    TerI->unused86 = -1;
    list_head = ((short *)TerI->scan_buf);
    switch (TerI->scan_mode) {
    default:

        reach = NuFsqrt_(TerI->move.x * TerI->move.x + TerI->move.y * TerI->move.y + TerI->move.z * TerI->move.z);
        reach += TerI->y_offset + 0.1f;
        maxx = TerI->pos.x + BOX_MARGIN + reach;
        maxy = TerI->pos.y + BOX_MARGIN + reach * TerI->sphere_y_off_scale;
        maxz = TerI->pos.z + BOX_MARGIN + reach;
        minx = TerI->pos.x - BOX_MARGIN - reach;
        miny = TerI->pos.y - BOX_MARGIN - reach * TerI->sphere_y_off_scale;
        minz = TerI->pos.z - BOX_MARGIN - reach;
        break;
    case TERR_SCAN_RAY:
        if (TerI->move.x > 0.0f) {
            minx = TerI->pos.x - 0.02f - TerI->y_offset;
            maxx = TerI->pos.x + TerI->move.x + 0.02f + TerI->y_offset;
        } else {
            minx = TerI->pos.x + TerI->move.x - 0.02f - TerI->y_offset;
            maxx = TerI->pos.x + 0.02f + TerI->y_offset;
        }
        if (TerI->move.y > 0.0f) {
            miny = TerI->pos.y - 0.02f - TerI->y_offset;
            maxy = TerI->pos.y + TerI->move.y + 0.02f + TerI->y_offset;
        } else {
            miny = TerI->pos.y + TerI->move.y - 0.02f - TerI->y_offset;
            maxy = TerI->pos.y + 0.02f + TerI->y_offset;
        }
        if (TerI->move.z > 0.0f) {
            minz = TerI->pos.z - 0.02f - TerI->y_offset;
            maxz = TerI->pos.z + TerI->move.z + 0.02f + TerI->y_offset;
        } else {
            minz = TerI->pos.z + TerI->move.z - 0.02f - TerI->y_offset;
            maxz = TerI->pos.z + 0.02f + TerI->y_offset;
        }
        reach = (minx - maxx) * (minx - maxx) + (miny - maxy) * (miny - maxy) + (minz - maxz) * (minz - maxz);
        reach = NuFsqrt_(reach);
        break;
    }
    if (TerI->sphere_y_off_scale > 1.0f) {
        reach += TerI->y_offset * (TerI->sphere_y_off_scale - 1.0f);
    }
    list_head[0] = 0;
    list_head[1] = 0;
    minx -= 0.02f;
    minz -= 0.02f;
    maxx += 0.02f;
    maxz += 0.02f;
    WallSplCount = 0;
    box = CurTerr->wall_splines;
    for (; box; box = ((TERWALLSPLINE **)box)[-1]) {
        if (!box->extra || (box->extra & mask)) {
            kind[0] = box->surface;
            kind[1] = box->extra;
            for (i = 0; i < box->count; i += TERR_BOX_POINTS) {

                if (box->pts[i].y != TERR_NO_BOX) {
                    if (box->pts[i + 1].y >= minx && box->pts[i].y <= maxx && box->pts[i + 3].y >= minz
                        && box->pts[i + 2].y <= maxz) {
                        faces = i + TERR_BOX_POINTS;
                        if (faces > box->count) {
                            faces = box->count;
                        }
                    } else {
                        faces = 0;
                    }
                } else {
                    faces = box->count;
                }
                for (j = i; j < faces; j++) {
                    if (((box->pts[j].x >= minx && box->pts[j + 1].x <= maxx) ||
                        (box->pts[j + 1].x >= minx && box->pts[j].x <= maxx)) &&
                        ((box->pts[j].z >= minz && box->pts[j + 1].z <= maxz) ||
                        (box->pts[j + 1].z >= minz && box->pts[j].z <= maxz)) && WallSplCount < 64) {
                        WallSplList[WallSplCount].pos = box->pts[j];
                        WallSplList[WallSplCount].surface = kind[0];
                        WallSplList[WallSplCount].extra = kind[1];
                        WallSplList[WallSplCount].scan_flags = 0;
                        WallSplList[WallSplCount].wall_flags = 0;
                        WallSplCount++;
                        WallSplList[WallSplCount].pos = box->pts[j + 1];
                        WallSplList[WallSplCount].surface = kind[0];
                        WallSplList[WallSplCount].extra = kind[1];
                        WallSplList[WallSplCount].scan_flags = 0;
                        WallSplList[WallSplCount].wall_flags = 0;
                        WallSplCount++;
                    }
                }
            }
        }
    }
    TerrOverRideScan = 0;
}

/* Retail .rodata 0x801950A4..0x801950CC (stripped/unmatched pool). */
static const u32 unk_801950A4[10] = {
    0x3DCCCCCD, 0x3D4CCCCD, 0, 0x3CA3D70A, 0x3F800000, 0x477FFF00, 0x47800000, 0x3F000000,
    0x4F000000, 0x4F000000,
};

void TerrainMoveImpactData(void)
{
    s32 mode = lbl_8040AE5C->type;
    terrainpoly_s *source;
    s32 index;
    u8 flag;

    switch (mode) {
        case 1:
        case 2:
        case 3:
        case 4:
            break;

        case 17:
        case 18:
        case 19:
        case 20:
            break;

        case 0:
            return;

        default:
            return;
    }
    if (lbl_8040AE5C->unk6c == -1) {
        return;
    }

    source = lbl_8040AE5C->hit_poly;
    if (source != NULL) {
        flag = source->unk60;
        if (flag != 0) {
            lbl_802B1504[0x60] = flag;
        }
        flag = lbl_8040AE5C->hit_poly->unk61;
        if (flag != 0) {
            lbl_802B1504[0x61] = flag;
        }
        flag = lbl_8040AE5C->hit_poly->flags;
        if (flag != 0) {
            lbl_802B1504[0x62] = flag;
        }
        flag = lbl_8040AE5C->hit_poly->unk63;
        if (flag != 0) {
            lbl_802B1504[0x63] = flag;
        }
    }
    index = lbl_8040AE5C->unk6c;
    lbl_8040A594 = lbl_802B1504;
    lbl_8040A5A0 = index;
}

void TerrainImpactNorm(void)
{
    terrainscan_s *motion;
    terrainvec_s *direction;
    f32 sinX;
    f32 cosX;
    f32 cosY;
    f32 sinY;
    f32 rotatedZ;
    f32 inverseLength;
    f32 x;
    f32 y;
    f32 z;
    f32 unit;

    TerrainMoveImpactData();
    switch ((s32)lbl_8040AE5C->type) {
        case 4:
        case 20:
            lbl_8040AE6C |= 4;
            /* fall through */
        case 2:
        case 3:
        case 18:
        case 19:
            motion = lbl_8040AE5C;
            direction = &motion->norm;
            sinX = NuSinApprox((s32)motion->rotationX);
            rotatedZ = direction->y * sinX
                     + direction->z * NuCosApprox((s32)lbl_8040AE5C->rotationX);
            cosX = NuCosApprox((s32)lbl_8040AE5C->rotationX);
            direction->y = direction->y * cosX
                         - direction->z * NuSinApprox((s32)lbl_8040AE5C->rotationX);
            cosY = NuCosApprox((s32)lbl_8040AE5C->rotationY);
            direction->z = rotatedZ * cosY
                         - motion->norm.x * NuSinApprox((s32)lbl_8040AE5C->rotationY);
            sinY = NuSinApprox((s32)lbl_8040AE5C->rotationY);
            motion->norm.x = rotatedZ * sinY
                                 + motion->norm.x * NuCosApprox((s32)lbl_8040AE5C->rotationY);

            if ((lbl_8040AE5C->type & 0x10) == 0) {
                f32 directionScale = lbl_8040AE5C->field58;
                lbl_8040AE5C->norm.x *= directionScale;
                lbl_8040AE5C->norm.y *= directionScale;
                lbl_8040AE5C->norm.z *= directionScale;
            }
            /* fall through */
        case 1:
        case 17:
            unit = 1.0f;
            if (lbl_8040AE5C->unk5c == unit) {
                lbl_8040AE5C->scaledDirection.x = lbl_8040AE5C->norm.x;
                lbl_8040AE5C->scaledDirection.y =
                lbl_8040AE5C->norm.y;
                lbl_8040AE5C->scaledDirection.z = lbl_8040AE5C->norm.z;
                return;
            }
            y = lbl_8040AE5C->norm.y;
            x = lbl_8040AE5C->norm.x;
            z = lbl_8040AE5C->norm.z;
            inverseLength = unit / NuFsqrt(z * z + (x * x + y * y * lbl_8040AE5C->field68));
            lbl_8040AE5C->scaledDirection.x = lbl_8040AE5C->norm.x * inverseLength;
            lbl_8040AE5C->scaledDirection.y =
                lbl_8040AE5C->norm.y * lbl_8040AE5C->unk64 * inverseLength;
            lbl_8040AE5C->scaledDirection.z = lbl_8040AE5C->norm.z * inverseLength;
            return;
    }
}

#define DEFLECT_MARGIN 0.0003f
#define PUSH_OUT 0.0035f
#define ALWAYS_WALL 1.1f
#define NEVER_WALL -1.1f
#define TRACK_FRAMES 4
#define AGAINST(norm, v) (((norm)->x * -(v)->x) + ((norm)->y * -(v)->y) + ((norm)->z * -(v)->z))

extern int *TerImpactDataCount asm("lbl_8040A604");
extern TERIMPACTDATA *TerImpactData asm("lbl_804083B0");
extern int TerImpactDataMax asm("lbl_8040A608");
extern TERTRACK *CurTrackInfo asm("lbl_8040A590");
extern int terrhitflags asm("lbl_8040AE6C");
extern NUVEC TerrWallNorm asm("lbl_8038E5A4");
extern float wallover asm("lbl_8040A5F8");
extern void TerrainMoveImpactData_(void) asm("TerrainMoveImpactData");
extern float TerrWallDeflectYScale asm("lbl_8040A600");

static inline void FullDeflect(NUVEC *norm, NUVEC *v, NUVEC *out) {
    float dot;

    dot = AGAINST(norm, v);
    dot += DEFLECT_MARGIN;
    out->x = norm->x * dot + v->x;
    out->y = norm->y * dot + v->y;
    out->z = norm->z * dot + v->z;
}

static inline TERTRACK *AllocTerrId(void) {
    int i;

    if (!CurTerr) {
        return 0;
    }
    for (i = 0; i < TERR_TRACKS; i++) {
        if (!CurTerr->tracks[i].id) {
            return &CurTerr->tracks[i];
        }
    }
    return 0;
}

static inline void PlatformConnect(void *track_id, NUVEC *move, NUVEC *vel, int plat_idx) {
    if (CurTrackInfo) {
        CurTrackInfo->plat_idx = plat_idx;
        CurTrackInfo->plat_time = TRACK_FRAMES;
        CurTrackInfo->flags |= TERTRACK_ON_PLATFORM;
    } else {
        CurTrackInfo = AllocTerrId();
        if (CurTrackInfo) {
            CurTrackInfo->id = track_id;
            CurTrackInfo->flags |= TERTRACK_ON_PLATFORM;
            CurTrackInfo->plat_idx = plat_idx;
            CurTrackInfo->plat_time = TRACK_FRAMES;
            move->y = 0.0f;
            vel->y = 0.0f;
        }
    }
    castnum = CurTerr->platforms[plat_idx].terr_idx;
}

static inline void FullDeflectSmallY(NUVEC *norm, NUVEC *v, NUVEC *out) {
    float dot;

    dot = AGAINST(norm, v);
    dot += DEFLECT_MARGIN;
    out->x = norm->x * dot + v->x;
    out->y = norm->y * dot * TerrWallDeflectYScale + v->y;
    out->z = norm->z * dot + v->z;
}

void TerrainImpact(NUVEC *out_pos, NUVEC *vel, unsigned char *ground_flags) {
    float wall_thresh;

    wall_thresh = 0.0f;
    TerrainMoveImpactData_();

    if (TerI->hit_type != TERR_HIT_NONE) {
        if (TerI->hit_poly != 0) {
            wall_thresh = TerI->hit_norm.x * TerI->hit_poly->norm[0].x +
                         TerI->hit_norm.y * TerI->hit_poly->norm[0].y +
                         TerI->hit_norm.z * TerI->hit_poly->norm[0].z;
        } else {
            wall_thresh = TERR_WALL_SLOPE;
        }

        if (TerI->hit_item != -1 && CurTerr->items[TerI->hit_item].type == TERR_PLATFORM) {
            if ((TerI->hit_type & TERR_HIT_KIND) > TERR_HIT_FACE && wall_thresh < 0.95f) {
                wall_thresh = 0.98f;
            } else {
                wall_thresh = TERR_WALL_SLOPE;
            }
        } else {
            if (TerI->wall_hit != 0) {
                wall_thresh = ALWAYS_WALL;
            } else {
                wall_thresh = NEVER_WALL;
            }
        }

        if (TerI->hit_item >= 0 && (TerI->hit_poly->wall_flags & TERR_KIND_MASK) == TERR_KIND_ALWAYS_WALL) {
            TerI->pos.x += TerI->hit_norm.x * 0.0015f;
            TerI->pos.z += TerI->hit_norm.z * 0.0015f;
            wall_thresh = ALWAYS_WALL;
        }
        if (wallover != 0.0f) {
            wall_thresh = wallover;
        }
    }

    switch (TerI->hit_type) {
    case TERR_HIT_NONE:
        ground_flags[0] = 0;
        out_pos->x = TerI->pos.x + TerI->move.x;
        out_pos->y = (TerI->pos.y + TerI->move.y) * TerI->sphere_y_off_scale - TerI->y_offset * TerI->sphere_y_off_scale;
        out_pos->z = TerI->pos.z + TerI->move.z;
        TerI->was_inside = 0;
        break;

    case TERR_HIT_EDGE:
    case TERR_HIT_CORNER:
    case TERR_HIT_SPHERE:
        if (TerI->hit_item < 0 || (TerI->hit_poly->wall_flags & TERR_KIND_MASK) != TERR_KIND_ALWAYS_WALL) {
            wall_thresh = TERR_WALL_SLOPE;
        }

    case TERR_HIT_FACE: {

        TerI->hit_time -= TerI->hit_time_bias;
        if (TerI->hit_time < 0.0f) {
            TerI->hit_time = 0.0f;
        }

        TerI->pos.x += TerI->move.x * TerI->hit_time;
        TerI->pos.y += TerI->move.y * TerI->hit_time;
        TerI->pos.z += TerI->move.z * TerI->hit_time;
        TerI->move.x -= TerI->move.x * TerI->hit_time;
        TerI->move.y -= TerI->move.y * TerI->hit_time;
        TerI->move.z -= TerI->move.z * TerI->hit_time;

        if (TerI->world_norm.y < wall_thresh) {
            ground_flags[0] = 0;
            terrhitflags |= TERR_TOUCH_WALL;
            if (TerI->hit_item == -1 || CurTerr->items[TerI->hit_item].type != TERR_PLATFORM) {
                terrhitflags |= TERR_TOUCH_WALL_FIXED;
            }

            TerI->pos.x += TerI->hit_norm.x * 0.0006f;
            TerI->pos.z += TerI->hit_norm.z * 0.0006f;
            TerI->move.x += TerI->hit_norm.x * 0.0006f;
            TerI->move.z += TerI->hit_norm.z * 0.0006f;
            vel->x += TerI->hit_norm.x * 0.0009f;
            vel->z += TerI->hit_norm.z * 0.0009f;

            FullDeflect(&TerI->hit_norm, &TerI->move, &TerI->move);
            FullDeflectSmallY(&TerI->world_norm, vel, vel);

            if (CurTrackInfo == 0) {
                CurTrackInfo = AllocTerrId();
                CurTrackInfo->id = TerI->track_id;
                CurTrackInfo->flags = 0;
                CurTrackInfo->plat_idx = 0;
                CurTrackInfo->plat_time = 0;
            }
            CurTrackInfo->wall_time = TRACK_FRAMES;
            CurTrackInfo->wall_norm = TerI->world_norm;
            TerrWallNorm = TerI->world_norm;
        } else {

            FullDeflect(&TerI->hit_norm, &TerI->move, &TerI->move);
            FullDeflect(&TerI->world_norm, vel, vel);
            terrhitflags |= TERR_TOUCH_GROUND;
            ground_flags[0] = 1;
            ground_flags[1] = 1;
            TerI->pos.y += TerI->hit_norm.y * DEFLECT_MARGIN;
            if (TerI->hit_item != -1 && CurTerr->items[TerI->hit_item].type == TERR_PLATFORM) {
                CurTerr->platforms[CurTerr->items[TerI->hit_item].inst_id].stood_on = 1;
            }
        }
        TerI->was_inside = 0;
        break;
    }

    case TERR_HIT_EDGE | TERR_HIT_INSIDE:
    case TERR_HIT_CORNER | TERR_HIT_INSIDE:
    case TERR_HIT_SPHERE | TERR_HIT_INSIDE:
        wall_thresh = TERR_WALL_SLOPE;

    case TERR_HIT_FACE | TERR_HIT_INSIDE: {
        NUVEC norm;
        NUVEC along;
        float len;

        norm = TerI->hit_norm;
        if (TerI->was_inside) {
            if (TerI->inside_norm.x * norm.x + TerI->inside_norm.y * norm.y + TerI->inside_norm.z * norm.z < 0.0f) {
                FullDeflect(&norm, &TerI->inside_norm, &along);
                len = along.x * norm.x + along.y * norm.y + along.z * norm.z;
                if (len > 0.25f) {
                    norm.x = along.x / len;
                    norm.y = along.y / len;
                    norm.z = along.z / len;
                }
            }
        }
        if (TerI->world_norm.y < wall_thresh) {
            TerI->pos.x += norm.x * (PUSH_OUT - TerI->unclamped_hit_time * 1.05f);
            TerI->pos.y += norm.y * (PUSH_OUT - TerI->unclamped_hit_time * 1.05f);
            TerI->pos.z += norm.z * (PUSH_OUT - TerI->unclamped_hit_time * 1.05f);
            TerI->move.x += norm.x * (PUSH_OUT - TerI->unclamped_hit_time * 0.35f);
            TerI->move.y += norm.y * (PUSH_OUT - TerI->unclamped_hit_time * 0.35f);
            TerI->move.z += norm.z * (PUSH_OUT - TerI->unclamped_hit_time * 0.35f);
            ground_flags[0] = 1;

            FullDeflect(&norm, &TerI->move, &TerI->move);
            FullDeflectSmallY(&TerI->world_norm, vel, vel);

            if (CurTrackInfo == 0) {
                CurTrackInfo = AllocTerrId();
                CurTrackInfo->id = TerI->track_id;
                CurTrackInfo->flags = 0;
                CurTrackInfo->plat_idx = 0;
                CurTrackInfo->plat_time = 0;
            }
            CurTrackInfo->wall_time = TRACK_FRAMES;
            CurTrackInfo->wall_norm = TerI->world_norm;
        } else {
            TerI->pos.x += norm.x * (PUSH_OUT - TerI->unclamped_hit_time * 1.05f);
            TerI->pos.y += norm.y * (PUSH_OUT - TerI->unclamped_hit_time * 1.05f);
            TerI->pos.z += norm.z * (PUSH_OUT - TerI->unclamped_hit_time * 1.05f);
            TerI->pos.y += norm.y * 0.01f;
            TerI->move.y += norm.y * 0.01f;
            FullDeflect(&norm, &TerI->move, &TerI->move);
            FullDeflect(&TerI->world_norm, vel, vel);
        }
        TerI->was_inside = 1;
        TerI->inside_norm = TerI->hit_norm;
        break;
    }
    }

    if (TerI->hit_type != TERR_HIT_NONE && TerI->hit_type < TERR_HIT_INSIDE &&
        TerI->hit_item != -1 &&
        CurTerr->items[TerI->hit_item].type == TERR_PLATFORM &&
        TerI->world_norm.y >= wall_thresh) {
        PlatformConnect(TerI->track_id, &TerI->move, vel,
            CurTerr->items[TerI->hit_item].inst_id);
    }

    if (TerImpactData && *TerImpactDataCount < TerImpactDataMax && TerI->hit_type) {
        TerImpactData[*TerImpactDataCount].pos.x = TerI->pos.x - TerI->hit_norm.x * TerI->y_offset;
        TerImpactData[*TerImpactDataCount].pos.y = (TerI->pos.y - TerI->hit_norm.y * TerI->y_offset) * TerI->sphere_y_off_scale;
        TerImpactData[*TerImpactDataCount].pos.z = TerI->pos.z - TerI->hit_norm.z * TerI->y_offset;
        TerImpactData[*TerImpactDataCount].norm = TerI->hit_norm;
        if (TerI->hit_poly) {
            TerImpactData[*TerImpactDataCount].surface[0] = TerI->hit_poly->surface;
            TerImpactData[*TerImpactDataCount].surface[1] = TerI->hit_poly->extra;
            TerImpactData[*TerImpactDataCount].surface[2] = TerI->hit_poly->scan_flags;
            TerImpactData[*TerImpactDataCount].surface[3] = TerI->hit_poly->wall_flags;
        } else if (TerrWallInfo) {
            TerImpactData[*TerImpactDataCount].surface[0] = TerrWallTab[0];
            TerImpactData[*TerImpactDataCount].surface[1] = TerrWallTab[1];
            TerImpactData[*TerImpactDataCount].surface[2] = 0;
            TerImpactData[*TerImpactDataCount].surface[3] = 0;
        }
        (*TerImpactDataCount)++;
    }
}

s32 TerrainImpactPlatform(u8 *flags)
{
    terrainscan_s *motion;
    f32 scale;
    f32 threshold;
    s32 mode;

    TerrainMoveImpactData();
    motion = lbl_8040AE5C;
    mode = motion->type;
    switch (mode) {
        case 0:
            flags[0] = mode;
            lbl_8040AE5C->start.x += lbl_8040AE5C->delta.x;
            lbl_8040AE5C->start.y += lbl_8040AE5C->delta.y;
            lbl_8040AE5C->start.z += lbl_8040AE5C->delta.z;
            return 0;

        case 1:
        case 2:
        case 3:
        case 4:
            motion->best_t -= motion->fieldA0;
            if (motion->best_t < 0.0f) {
                motion->best_t = 0.0f;
            }

            threshold = 0.707f;
            scale = lbl_8040AE5C->best_t;
            lbl_8040AE5C->start.x += lbl_8040AE5C->delta.x * scale;
            lbl_8040AE5C->start.y += lbl_8040AE5C->delta.y * scale;
            lbl_8040AE5C->start.z += lbl_8040AE5C->delta.z * scale;
            if (lbl_8040AE5C->scaledDirection.y < threshold) {
                flags[0] = 0;
            } else {
                flags[0] = 1;
                flags[1] = 1;
                lbl_8040AE5C->start.y += lbl_8040AE5C->norm.y * 0.004f;
            }
            return 0;

        case 17:
        case 18:
        case 19:
        case 20:
            return 1;
    }
    return 1;
}

extern int TerrainImpactPlatform_(unsigned char *ground_flags) asm("TerrainImpactPlatform");
extern void TerrainImpactNorm_(void) asm("TerrainImpactNorm");
extern int HitTerrain_(void) asm("HitTerrain");
extern void DerotateMovementVector_(void) asm("DerotateMovementVector");

int TerrainPlatformMoveCheck(NUVEC *pos, NUVEC *norm, int plat_idx, int resolve, int keep_masked) {
    NUVEC saved_move;
    NUVEC saved_hit_norm;
    NUVEC saved_world_norm;
    TERSCANSLOT *scan_ptr;
    int item_idx;
    short saved_hit_item;
    short saved_unused86;
    short saved_hit_type;
    float saved_hit_time;
    float saved_unclamped_hit_time;
    TERTYPE *saved_hit_poly;

    item_idx = CurTerr->platforms[plat_idx].terr_idx;
    scan_ptr = TerI->plat_scan_start;
    while (scan_ptr->hdr.count > 0) {
        if (scan_ptr->hdr.item_idx == item_idx) {
            scan_ptr->hdr.count = -abs(scan_ptr->hdr.count);
        }
        scan_ptr += abs(scan_ptr->hdr.count) + 1;
    }

    if (pos->y > TerI->pos.y && pos->y < TerI->pos.y + 0.01f) {
        TerI->pos.y = pos->y;
    }

    saved_move = TerI->move;
    saved_hit_item = TerI->hit_item;
    saved_hit_poly = TerI->hit_poly;
    saved_hit_type = TerI->hit_type;
    saved_unused86 = TerI->unused86;
    saved_hit_time = TerI->hit_time;
    saved_unclamped_hit_time = TerI->unclamped_hit_time;
    saved_hit_norm = TerI->hit_norm;
    saved_world_norm = TerI->world_norm;

    TerI->move.x = pos->x - TerI->pos.x;
    TerI->move.y = pos->y - TerI->pos.y;
    TerI->move.z = pos->z - TerI->pos.z;
    DerotateMovementVector_();
    HitTerrain_();

    if (resolve != 0 && TerI->hit_type != TERR_HIT_NONE) {
        TerrainImpactNorm_();
        TerrainImpactPlatform_(TerI->track_id);
        if (norm != 0) {
            *norm = TerI->hit_norm;
        }
        *pos = TerI->pos;
    }

    TerI->move = saved_move;
    TerI->hit_item = saved_hit_item;
    TerI->hit_poly = saved_hit_poly;
    TerI->unused86 = saved_unused86;
    TerI->hit_time = saved_hit_time;
    TerI->unclamped_hit_time = saved_unclamped_hit_time;
    TerI->hit_norm = saved_hit_norm;
    TerI->world_norm = saved_world_norm;

    scan_ptr = TerI->plat_scan_start;
    if (TerI->hit_type < TERR_HIT_INSIDE || keep_masked == 0) {
        while (scan_ptr->hdr.count != 0) {
            if (scan_ptr->hdr.item_idx == item_idx) {
                scan_ptr->hdr.count = abs(scan_ptr->hdr.count);
            }
            scan_ptr += abs(scan_ptr->hdr.count) + 1;
        }
    }

    if (TerI->hit_type != TERR_HIT_NONE) {
        TerI->hit_type = saved_hit_type;
        return 0;
    }
    TerI->hit_type = saved_hit_type;
    return 1;
}

#define SQUASH_CORNER(corner, from) \
    ScaleTerrain[made].v[corner].x = (from).x; \
    ScaleTerrain[made].v[corner].z = (from).z; \
    ScaleTerrain[made].v[corner].y = ((from).y + piece->pos.y) * TerI->sphere_y_scale - piece->pos.y
#define SQUASH_NORMAL_(which) \
    length = 1.0f / NuFsqrt_(face->norm[which].x * face->norm[which].x + \
        (face->norm[which].y * face->norm[which].y * TerI->sphere_y_scale_sqr) + face->norm[which].z * face->norm[which].z); \
    ScaleTerrain[made].norm[which].x = face->norm[which].x * length; \
    ScaleTerrain[made].norm[which].y = face->norm[which].y * TerI->sphere_y_off_scale * length; \
    ScaleTerrain[made].norm[which].z = face->norm[which].z * length

extern int TerrainPlatformMoveCheck(NUVEC *pos, NUVEC *norm, int plat_idx, int resolve, int keep_masked);
extern NUVEC4 tertempvec4 asm("lbl_802B14F4");
extern NUMTX tertempmat asm("lbl_802B14B4");
extern void NuMtxInvRSS(NUMTX *out, NUMTX *m) asm("fn_8000D364");
extern void *ScaleTerrainT2 asm("lbl_804083A4");

int TerrainPlatformEmbedded(NUVEC *move) {
    char hit[2];
    TERSEARCH *before;
    TERSEARCH *search;
    int keep;
    int made;
    short *list_head;
    int plat_idx;
    TERSEARCH *old;
    NUVEC4 *v;
    TERRSITU *piece;
    TERGROUP *head;
    TERTYPE *face;
    TERTYPE **list;
    void *block;
    NUVEC *place;
    float length;
    float lift;
    int faces;
    int count;

    plat_idx = CurTerr->items[TerI->hit_item].inst_id;
    made = 0;
    if (CurTerr->platforms[plat_idx].mtx) {

        if (CurTerr->platforms[plat_idx].old_mtx.m[3][0] == CurTerr->platforms[plat_idx].mtx->_30 &&
            CurTerr->platforms[plat_idx].old_mtx.m[3][1] == CurTerr->platforms[plat_idx].mtx->_31 &&
            CurTerr->platforms[plat_idx].old_mtx.m[3][2] == CurTerr->platforms[plat_idx].mtx->_32) {
            if (!CurTerr->platforms[plat_idx].rotates) {
                return 1;
            }
            if (CurTerr->platforms[plat_idx].old_mtx.m[0][0] == CurTerr->platforms[plat_idx].mtx->_00 &&
                CurTerr->platforms[plat_idx].old_mtx.m[0][1] == CurTerr->platforms[plat_idx].mtx->_01 &&
                CurTerr->platforms[plat_idx].old_mtx.m[0][2] == CurTerr->platforms[plat_idx].mtx->_02 &&
                CurTerr->platforms[plat_idx].old_mtx.m[1][0] == CurTerr->platforms[plat_idx].mtx->_10 &&
                CurTerr->platforms[plat_idx].old_mtx.m[1][1] == CurTerr->platforms[plat_idx].mtx->_11 &&
                CurTerr->platforms[plat_idx].old_mtx.m[1][2] == CurTerr->platforms[plat_idx].mtx->_12 &&
                CurTerr->platforms[plat_idx].old_mtx.m[2][0] == CurTerr->platforms[plat_idx].mtx->_20 &&
                CurTerr->platforms[plat_idx].old_mtx.m[2][1] == CurTerr->platforms[plat_idx].mtx->_21 &&
                CurTerr->platforms[plat_idx].old_mtx.m[2][2] == CurTerr->platforms[plat_idx].mtx->_22) {
                return 1;
            }
        }

        before = TerI;
        keep = curSphereter;
        curSphereter = 0;
        ScaleTerrain = ScaleTerrainT2;
        old = search = TerI = NuScratchAlloc32(sizeof(*search));
        block = NuScratchAlloc32(sizeof(*v) * 13);
        v = (NUVEC4 *)(((int)block + 31) & 0xFFFFFFF0);
        TerI->y_offset = before->y_offset;
        TerI->sphere_y_off_scale = before->sphere_y_off_scale;
        TerI->inv_sphere_y_scale_sqr = before->inv_sphere_y_scale_sqr;
        TerI->inv_radius = before->inv_radius;
        TerI->hit_time_bias = before->hit_time_bias;
        TerI->sphere_y_scale = before->sphere_y_scale;
        TerI->plane_bias = before->plane_bias;
        TerI->radius_sqr = before->radius_sqr;
        TerI->sphere_y_scale_sqr = before->sphere_y_scale_sqr;
        TerI->mover_index = before->mover_index;
        TerI->track_id = before->track_id;
        TerI->scan_mode = before->scan_mode;
        TerI->min_move = before->min_move;

        TerI->move.x = (CurTerr->platforms[plat_idx].old_mtx.m[3][0] - CurTerr->platforms[plat_idx].mtx->_30) * 1.73f;
        TerI->move.y = (CurTerr->platforms[plat_idx].old_mtx.m[3][1] - CurTerr->platforms[plat_idx].mtx->_31) * 1.73f * TerI->sphere_y_scale;
        TerI->move.z = (CurTerr->platforms[plat_idx].old_mtx.m[3][2] - CurTerr->platforms[plat_idx].mtx->_32) * 1.73f;

        if (CurTerr->platforms[plat_idx].rotates) {
            NuMtxInvRSS(&tertempmat, &CurTerr->platforms[plat_idx].old_mtx);
            tertempvec4.x = before->pos.x - CurTerr->platforms[plat_idx].old_mtx.m[3][0];
            tertempvec4.y = (before->pos.y - TerI->y_offset) * TerI->sphere_y_off_scale - CurTerr->platforms[plat_idx].old_mtx.m[3][1];
            tertempvec4.z = before->pos.z - CurTerr->platforms[plat_idx].old_mtx.m[3][2];
            tertempvec4.w = 1.0f;
            NuVec4MtxTransformVU0_(&tertempvec4, &tertempvec4, &tertempmat);
            NuVec4MtxTransformVU0_(&tertempvec4, &tertempvec4, CurTerr->platforms[plat_idx].mtx);
            TerI->move.x = (before->pos.x - tertempvec4.x) * 1.3f;
            TerI->move.y = (before->pos.y - (tertempvec4.y * TerI->sphere_y_scale + TerI->y_offset)) * 1.3f;
            TerI->move.z = (before->pos.z - tertempvec4.z) * 1.3f;
        }

        TerI->move.x -= before->hit_norm.x * 0.01f;
        TerI->move.y -= before->hit_norm.y * 0.01f;
        TerI->move.z -= before->hit_norm.z * 0.01f;
        TerI->pos.x = before->pos.x - TerI->move.x * 0.91f;
        TerI->pos.y = before->pos.y - TerI->move.y * 0.91f;
        TerI->pos.z = before->pos.z - TerI->move.z * 0.91f;

        list_head = (short *)TerI->scan_buf;
        list = (TERTYPE **)&((short *)TerI->scan_buf)[2];
        count = 0;
        piece = &CurTerr->items[before->hit_item];
        head = (TERGROUP *)piece->data;
        if (TerI->sphere_y_off_scale == 1.0f) {
            if (CurTerr->platforms[plat_idx].rotates) {
                while (head->id >= 0) {
                    faces = head->num_polys;
                    face = (TERTYPE *)(head + 1);
                    for (; faces > 0; faces--, face++) {
                        if (!face->extra) {
                            LOAD_CORNER(0);
                            LOAD_CORNER(1);
                            LOAD_CORNER(2);
                            NuVec4MtxTransformVU0x3(v, v, CurTerr->platforms[piece->inst_id].mtx);
                            if (face->norm[1].y < NO_SECOND_TRIANGLE - 1.0f) {
                                LOAD_CORNER(3);
                                NuVec4MtxTransformVU0_(&v[3], &v[3], CurTerr->platforms[piece->inst_id].mtx);
                            } else {
                                v[3] = v[2];
                            }
                            *(int *)&ScaleTerrain[made].surface = *(int *)&face->surface;
                            ScaleTerrain[made].v[0].x = v[0].x;
                            ScaleTerrain[made].v[0].z = v[0].z;
                            ScaleTerrain[made].v[0].y = v[0].y;
                            ScaleTerrain[made].v[1].x = v[1].x;
                            ScaleTerrain[made].v[1].z = v[1].z;
                            ScaleTerrain[made].v[1].y = v[1].y;
                            ScaleTerrain[made].v[2].x = v[2].x;
                            ScaleTerrain[made].v[2].z = v[2].z;
                            ScaleTerrain[made].v[2].y = v[2].y;
                            if (face->norm[1].y < NO_SECOND_TRIANGLE - 1.0f) {
                                ScaleTerrain[made].v[3].x = v[3].x;
                                ScaleTerrain[made].v[3].z = v[3].z;
                                ScaleTerrain[made].v[3].y = v[3].y;
                                FACE_NORMAL_(ScaleTerrain[made], 1, 3, 1, 2, length);
                            } else {
                                ScaleTerrain[made].norm[1].y = NO_SECOND_TRIANGLE;
                            }
                            FACE_NORMAL_(ScaleTerrain[made], 0, 0, 2, 1, length);
                            *list = &ScaleTerrain[made];
                            list++;
                            count++;
                            made++;
                        }
                    }
                    head = (TERGROUP *)face;
                }
            } else {
                while (head->id >= 0) {
                    faces = head->num_polys;
                    face = (TERTYPE *)(head + 1);
                    for (; faces > 0; faces--, face++) {
                        if (!face->extra) {
                            *list++ = face;
                            count++;
                        }
                    }
                    head = (TERGROUP *)face;
                }
            }
        } else {
            if (CurTerr->platforms[plat_idx].rotates) {
                while (head->id >= 0) {
                    faces = head->num_polys;
                    face = (TERTYPE *)(head + 1);
                    for (; faces > 0; faces--, face++) {
                        if (!face->extra) {
                            LOAD_CORNER(0);
                            LOAD_CORNER(1);
                            LOAD_CORNER(2);
                            NuVec4MtxTransformVU0x3(v, v, CurTerr->platforms[piece->inst_id].mtx);
                            if (face->norm[1].y < NO_SECOND_TRIANGLE - 1.0f) {
                                LOAD_CORNER(3);
                                NuVec4MtxTransformVU0_(&v[3], &v[3], CurTerr->platforms[piece->inst_id].mtx);
                            } else {
                                v[3] = v[2];
                            }
                            *(int *)&ScaleTerrain[made].surface = *(int *)&face->surface;
                            SQUASH_CORNER(0, v[0]);
                            SQUASH_CORNER(1, v[1]);
                            SQUASH_CORNER(2, v[2]);
                            if (face->norm[1].y < NO_SECOND_TRIANGLE - 1.0f) {
                                SQUASH_CORNER(3, v[3]);
                                FACE_NORMAL_(ScaleTerrain[made], 1, 3, 1, 2, length);
                            } else {
                                ScaleTerrain[made].norm[1].y = NO_SECOND_TRIANGLE;
                            }
                            FACE_NORMAL_(ScaleTerrain[made], 0, 0, 2, 1, length);
                            *list = &ScaleTerrain[made];
                            list++;
                            count++;
                            made++;
                        }
                    }
                    head = (TERGROUP *)face;
                }
            } else {
                while (head->id >= 0) {
                    faces = head->num_polys;
                    face = (TERTYPE *)(head + 1);
                    for (; faces > 0; faces--, face++) {
                        if (!face->extra) {
                            *(int *)&ScaleTerrain[made].surface = *(int *)&face->surface;
                            SQUASH_CORNER(0, face->v[0]);
                            SQUASH_CORNER(1, face->v[1]);
                            SQUASH_CORNER(2, face->v[2]);
                            if (face->norm[1].y < NO_SECOND_TRIANGLE - 1.0f) {
                                SQUASH_CORNER(3, face->v[3]);
                                SQUASH_NORMAL_(1);
                            } else {
                                ScaleTerrain[made].norm[1].y = NO_SECOND_TRIANGLE;
                            }
                            SQUASH_NORMAL_(0);
                            *list = &ScaleTerrain[made];
                            list++;
                            count++;
                            made++;
                        }
                    }
                    head = (TERGROUP *)face;
                }
            }
        }
        if (count) {
            list_head[0] = count;
            list_head[1] = before->hit_item;
            list_head = (short *)list;
        }
        list_head[0] = 0;
        list_head[1] = 0;
        hit[0] = 0;
        hit[1] = 0;

        DerotateMovementVector_();
        HitTerrain_();
        TerrainImpactNorm_();
        if (TerrainImpactPlatform_(hit)) {
            NuScratchRelease();
            NuScratchRelease();
            ScaleTerrain = ScaleTerrainT1;
            curSphereter = keep;
            TerI = before;
            return 1;
        }

        search->start_pos = search->pos;
        TerI->pos.y = old->start_pos.y + 0.025f;
        TerI->move.x = 0.0f;
        TerI->move.y = -0.05f;
        TerI->move.z = 0.0f;
        DerotateMovementVector_();
        TerrOverRideScan = ((short *)before->scan_buf);
        HitTerrain_();
        place = &old->pos;
        TerI->pos.y = old->start_pos.y;
        if (TerI->hit_type != TERR_HIT_NONE && TerI->hit_type < TERR_HIT_INSIDE) {
            old->start_pos.y = TerI->move.y * TerI->hit_time + TerI->pos.y + 0.001f + 0.025f;
        } else {
            old->start_pos.y = NO_GROUND;
        }
        hit[0] = 0;
        TerI = before;
        if (old->start_pos.y >= NO_GROUND) {
            old->start_pos.y = old->pos.y;
        } else {
            lift = old->start_pos.y - old->pos.y;
            if (lift < -0.008f) {
                goto check;
            }
            if (lift < 0.01f) {
                search->pos.y += lift;
                hit[0] = 1;
            } else if ((lift - 0.0025f) * (lift - 0.0025f) < old->move.x * old->move.x + old->move.z * old->move.z) {
                search->pos.y += lift;
                hit[0] = 1;
            }
        }

    check:
        if (!TerrainPlatformMoveCheck(place, 0, plat_idx, 1, 1)) {
            hit[0] = 0;
        }
        TerI->pos.x = old->pos.x;
        TerI->pos.y = old->pos.y;
        TerI->pos.z = old->pos.z;
        if (hit[0] && CurTerr->items[castnum].type == TERR_PLATFORM) {
            TerI->track_id[1] = 1;
            PlatformConnect(before->track_id, &before->move, move, CurTerr->items[castnum].inst_id);
        } else if (CurTrackInfo) {
            CurTrackInfo->flags &= ~TERTRACK_ON_PLATFORM;
        }
        NuScratchRelease();
        NuScratchRelease();
        ScaleTerrain = ScaleTerrainT1;
        curSphereter = keep;
        TerI = before;
        return 0;
    }
    return 1;
}

extern TERTYPE *TerrPoly asm("lbl_8040A594");
extern float TerConTol asm("lbl_804083AC");
extern void StorePlatImpact(void);

static inline int FullDeflectTest(NUVEC *norm, NUVEC *src, NUVEC *dst) {
    float dot;

    dot = AGAINST(norm, src);
    dot += DEFLECT_MARGIN;
    dst->x = norm->x * dot + src->x;
    dst->y = norm->y * dot + src->y;
    dst->z = norm->z * dot + src->z;
    if (dot > 0.0f) {
        return 1;
    }
    return 0;
}

int PlatformChecks(int steps, NUVEC *move) {
    TERLINE line;
    unsigned char hit[2];
    TERSEARCH *before;
    TERSEARCH *search;
    TERSEARCH *old;
    short *from;
    short *to;
    float keep;
    float scale;
    int count;
    int plat_idx;
    int found;

    before = TerI;
    if (!before->plat_scan_start) {
        return steps;
    }
    if (!((short *)before->plat_scan_start)[0]) {
        return steps;
    }
    if (!CurTrackInfo) {
        return steps;
    }
    if (!CurTrackInfo->plat_time || TerConTol == 0.0f) {
        return steps;
    }
    old = before;
    search = NuScratchAlloc32(sizeof(*search));
    TerI = search;
    from = (short *)before->plat_scan_start;
    to = ((short *)search->scan_buf);

    while (from[0] > 0) {
        count = to[0] = from[0];
        to[1] = from[1];
        to += 2;
        from += 2;
        for (; count > 0; count--) {
            *to++ = *from++;
            *to++ = *from++;
        }
    }
    to[0] = 0;
    to[1] = 0;
    TerI->y_offset = before->y_offset;
    TerI->sphere_y_off_scale = before->sphere_y_off_scale;
    TerI->inv_sphere_y_scale_sqr = before->inv_sphere_y_scale_sqr;
    TerI->inv_radius = before->inv_radius;
    TerI->hit_time_bias = before->hit_time_bias;
    TerI->sphere_y_scale = before->sphere_y_scale;
    TerI->plane_bias = before->plane_bias;
    TerI->radius_sqr = before->radius_sqr;
    TerI->sphere_y_scale_sqr = before->sphere_y_scale_sqr;

    TerI->plat_pos = old->pos;
    if (CurTrackInfo && (CurTrackInfo->flags & TERTRACK_ON_PLATFORM)) {
        if (CurTerr->platforms[CurTrackInfo->plat_idx].rotates) {
            NuMtxInvRSS(&tertempmat, &CurTerr->platforms[CurTrackInfo->plat_idx].old_mtx);
            tertempvec4.x = before->pos.x - CurTerr->platforms[CurTrackInfo->plat_idx].old_mtx.m[3][0];
            tertempvec4.y = (before->pos.y - TerI->y_offset) * TerI->sphere_y_off_scale - CurTerr->platforms[CurTrackInfo->plat_idx].old_mtx.m[3][1];
            tertempvec4.z = before->pos.z - CurTerr->platforms[CurTrackInfo->plat_idx].old_mtx.m[3][2];
            tertempvec4.w = 1.0f;
            NuVec4MtxTransformVU0_(&tertempvec4, &tertempvec4, &tertempmat);
            NuVec4MtxTransformVU0_(&tertempvec4, &tertempvec4, CurTerr->platforms[CurTrackInfo->plat_idx].mtx);
            TerI->plat_pos.x = tertempvec4.x;
            TerI->plat_pos.y = tertempvec4.y * TerI->sphere_y_scale + TerI->y_offset;
            TerI->plat_pos.z = tertempvec4.z;
        } else {
            TerI->plat_pos.x += CurTerr->platforms[CurTrackInfo->plat_idx].mtx->_30 - CurTerr->platforms[CurTrackInfo->plat_idx].old_mtx.m[3][0];
            TerI->plat_pos.y += (CurTerr->platforms[CurTrackInfo->plat_idx].mtx->_31 -
                CurTerr->platforms[CurTrackInfo->plat_idx].old_mtx.m[3][1]) * before->sphere_y_scale;
            TerI->plat_pos.z += CurTerr->platforms[CurTrackInfo->plat_idx].mtx->_32 - CurTerr->platforms[CurTrackInfo->plat_idx].old_mtx.m[3][2];
        }
    }
    TerI->pos = TerI->plat_norm = TerI->plat_pos;

    TerI->move.x = 0.0f;
    TerI->move.z = 0.0f;
    TerI->pos.y += TerConTol;
    TerI->move.y = -2.0f * TerConTol;
    DerotateMovementVector_();
    keep = TerI->hit_time_bias;
    TerI->hit_time_bias = 0.0f;
    HitTerrain_();
    StorePlatImpact();
    TerI->hit_time_bias = keep;
    TerrainImpactNorm_();
    TerrainImpactPlatform_(hit);
    if (TerI->hit_type) {
        ShadNorm = TerI->world_norm;
    }
    TerI->plat_pos.y = TerI->pos.y - TerI->y_offset;
    TerI = before;
    if (!search->hit_type) {
        NuScratchRelease();
        return steps;
    }

    if (NuFabs(search->plat_norm.y - search->plat_pos.y - before->y_offset) > TerConTol * 0.5f) {
        NuScratchRelease();
        return steps;
    }
    if (search->hit_norm.y < TERR_WALL_SLOPE) {
        NuScratchRelease();
        return steps;
    }
    plat_idx = CurTerr->items[search->hit_item].inst_id;
    if (move->y > TerConTol * 0.5f
        && move->y > TerConTol * 0.5f + CurTerr->platforms[plat_idx].mtx->_31 - CurTerr->platforms[plat_idx].old_mtx.m[3][1]) {
        NuScratchRelease();
        return steps;
    }
    if (search->hit_type && search->hit_norm.y >= TERR_WALL_SLOPE && search->hit_item >= 0
        && CurTerr->items[search->hit_item].type == TERR_PLATFORM) {
        CurTerr->platforms[CurTerr->items[search->hit_item].inst_id].stood_on = 1;
    }

    TerI->plat_pos.x = search->plat_pos.x;
    if (CurTerr->platforms[CurTrackInfo->plat_idx].rotates) {
        TerI->plat_pos.y = search->plat_pos.y + TerI->y_offset;
    } else {
        TerI->plat_pos.y = search->plat_pos.y + TerI->y_offset + 0.0025f;
    }
    TerI->plat_pos.z = search->plat_pos.z;
    line.dir.x = TerI->plat_pos.x - TerI->pos.x;
    line.dir.y = TerI->plat_pos.y - TerI->pos.y;
    line.dir.z = TerI->plat_pos.z - TerI->pos.z;
    line.length = NuFsqrt_(line.dir.x * line.dir.x + line.dir.y * line.dir.y + line.dir.z * line.dir.z);
    line.dir.x = NuFpDiv(line.dir.x, line.length);
    line.dir.y = NuFpDiv(line.dir.y, line.length);
    line.dir.z = NuFpDiv(line.dir.z, line.length);
    line.start.x = TerI->pos.x;
    line.start.y = TerI->pos.y;
    line.start.z = TerI->pos.z;

    found = TerrainPlatformMoveCheck(&TerI->plat_pos, &TerI->plat_norm, plat_idx, 1, 0);
    if (TerI->hit_type && TerI->hit_item >= 0) {
        if (CurTerr->items[TerI->hit_item].type == TERR_PLATFORM) {
            CurTrackInfo->plat_idx = CurTerr->items[TerI->hit_item].inst_id;
        }
        if (line.dir.x * TerI->plat_norm.x + line.dir.y * TerI->plat_norm.y + line.dir.z * TerI->plat_norm.z < -0.7f) {
            found = 1;
        }
    }
    steps--;

    if (!found && steps > 0) {
        keep = line.dir.x * (TerI->pos.x - line.start.x) + line.dir.y * (TerI->pos.y - line.start.y) + line.dir.z * (TerI->pos.z - line.start.z);
        if (keep < line.length && FullDeflectTest(&TerI->plat_norm, &line.dir, &TerI->plat_pos)) {
            scale = line.dir.x * TerI->plat_pos.x + line.dir.y * TerI->plat_pos.y + line.dir.z * TerI->plat_pos.z;
            if (scale > 0.0f) {
                scale = (line.length - keep) / scale;
                if (scale < 0.8f) {
                    TerI->plat_pos.x = TerI->plat_pos.x * scale + TerI->pos.x;
                    TerI->plat_pos.y = TerI->plat_pos.y * scale + TerI->pos.y;
                    TerI->plat_pos.z = TerI->plat_pos.z * scale + TerI->pos.z;
                }
            }
        }
    }

    if (found) {
        TerrPoly = search->hit_poly;
        TerI->pos = TerI->plat_pos;
        if (move->y < 0.0f) {
            FullDeflect(&ShadNorm, &TerI->move, &TerI->move);
            FullDeflect(&ShadNorm, move, move);
        } else {
            TerI->move.y *= 0.75f;
        }
        TerI->track_id[1] = 1;
        PlatformConnect(before->track_id, &before->move, move, CurTerr->items[search->hit_item].inst_id);
    }
    NuScratchRelease();
    TerI = before;
    return steps;
}

extern TERTYPE PlatImpactTer asm("lbl_802B1574");
extern NUVEC PlatImpactNorm asm("lbl_802B1568");
extern int PlatImpactId asm("lbl_8040A5C8");

void StorePlatImpact(void) {
    NUVEC norm;

    if (TerI->hit_type == TERR_HIT_NONE || TerI->hit_item == -1 ||
        CurTerr->items[TerI->hit_item].type != TERR_PLATFORM) {
        return;
    }

    castnum = TerI->hit_item;
    norm = TerI->hit_norm;
    switch (TerI->hit_type) {
    case TERR_HIT_EDGE:
    case TERR_HIT_CORNER:
    case TERR_HIT_SPHERE:
    case TERR_HIT_EDGE | TERR_HIT_INSIDE:
    case TERR_HIT_CORNER | TERR_HIT_INSIDE:
    case TERR_HIT_SPHERE | TERR_HIT_INSIDE:
        RotateVec(&norm, &norm);
        if (!(TerI->hit_type & TERR_HIT_INSIDE)) {
            norm.x *= TerI->inv_radius;
            norm.y *= TerI->inv_radius;
            norm.z *= TerI->inv_radius;
        }

    case TERR_HIT_FACE:
    case TERR_HIT_FACE | TERR_HIT_INSIDE:
        if (TerI->sphere_y_off_scale != 1.0f) {
            float inv_len;

            inv_len = 1.0f / NuFsqrt_(norm.x * norm.x +
                                    norm.y * norm.y * TerI->inv_sphere_y_scale_sqr +
                                    norm.z * norm.z);
            norm.x *= inv_len;
            norm.y *= TerI->sphere_y_scale * inv_len;
            norm.z *= inv_len;
        }
        PlatImpactId = CurTerr->items[TerI->hit_item].inst_id;
        PlatImpactNorm = norm;
        PlatImpactTer = *TerI->hit_poly;
        break;
    }
}

/* Retail .rodata 0x80195180..0x8019518C (stripped/unmatched pool). */
static const u32 unk_80195180[3] = { 0, 0, 0x3F800000 };

void TerrainSideClamp(const struct nuvec_s *axis, struct nuvec_s *offset)
{
    TerrainPlanarAdjustment *adjustment = lbl_8040A5C0;
    f32 vectorZ = adjustment->vector.z;
    f32 vectorX = adjustment->vector.x;
    f32 axisX = axis->x;
    f32 axisZ = axis->z;
    f32 limit = adjustment->limit;
    f32 along = vectorX * axisX + vectorZ * axisZ;
    f32 across = vectorX * axisZ - vectorZ * axisX;
    f32 lower;
    f32 acrossScale;
    f32 acrossLimit;

    if (along > limit) {
        along = limit;
    }
    lower = -limit;
    if (along < lower) {
        along = lower;
    }
    acrossScale = 0.2f;
    acrossLimit = limit * acrossScale;
    if (across > acrossLimit) {
        across = acrossLimit;
    }
    acrossLimit = lower * acrossScale;
    if (across < acrossLimit) {
        across = acrossLimit;
    }

    offset->x -= (along * axisX + across * axisZ) - vectorX;
    offset->z -= (along * axis->z - across * axis->x) - adjustment->vector.z;
    adjustment->vector.x = along * axis->x + across * axis->z;
    adjustment->vector.z = along * axis->z - across * axis->x;
}
s32 TerrShapeSideStep(void)
{
    terrainvec_s dir;
    s32 sp18[4];
    s32 sp28;
    s32 mode;

    switch (lbl_8040AE5C->type) {
    case 0:
        return 1;
    default:
        if (lbl_8040AE5C->scaledDirection.y >= 0.707f || lbl_8040AE5C->scaledDirection.y < -0.8f) {
            return 1;
        }
        mode = 0;
        break;
    case 2:
    case 3:
        mode = 1;
        if (lbl_8040AE5C->scaledDirection.y < 0.5f) {
            mode = 0;
        }
        break;
    }

    dir.x = NuCosApprox((s32)lbl_8040A5C0->fieldC);
    dir.y = 0.0f;
    dir.z = -NuSinApprox((s32)lbl_8040A5C0->fieldC);

    lbl_8040AE5C->saved_start.x = lbl_8040AE5C->start.x;
    lbl_8040AE5C->saved_start.y = lbl_8040AE5C->start.y;
    lbl_8040AE5C->saved_start.z = lbl_8040AE5C->start.z;
    lbl_8040AE5C->saved_delta.x = lbl_8040AE5C->delta.x;
    lbl_8040AE5C->saved_delta.y = lbl_8040AE5C->delta.y;
    lbl_8040AE5C->saved_delta.z = lbl_8040AE5C->delta.z;
    lbl_8040AE5C->delta.y = 0.0f;

    if (mode == 1) {
        lbl_8040AE5C->delta.x = lbl_8040AE5C->norm.x * lbl_8040A5C0->limit * 0.15f;
        lbl_8040AE5C->delta.z = lbl_8040AE5C->norm.z * lbl_8040A5C0->limit * 0.15f;
        lbl_8040A5C0->vector.x += lbl_8040AE5C->norm.x * lbl_8040A5C0->limit * 0.05f;
        lbl_8040A5C0->vector.z += lbl_8040AE5C->norm.z * lbl_8040A5C0->limit * 0.05f;
    } else {
        f32 d = dir.x * lbl_8040AE5C->scaledDirection.x + dir.z * lbl_8040AE5C->scaledDirection.z;
        f32 s;
        if (d == 0.0f) {
            d = (lbl_8040A5C0->vector.x * dir.x + lbl_8040A5C0->vector.z * dir.z) / lbl_8040A5C0->limit;
            if (d == 0.0f) {
                return 1;
            }
        }
        if (d < 0.0f) {
            s = -NuFsqrt(-d);
        } else {
            s = NuFsqrt(d);
        }
        lbl_8040AE5C->delta.x = s * dir.x * lbl_8040A5C0->limit + lbl_8040A5C0->vector.x;
        lbl_8040AE5C->delta.z = s * dir.z * lbl_8040A5C0->limit + lbl_8040A5C0->vector.z;
    }

    do {
        DerotateMovementVector();
        HitTerrain();
        TerrainImpactNorm();
        TerrainImpact(sp18, sp18, &sp28);
        lbl_8040A5C4--;
    } while (lbl_8040A5C4 > 0 && lbl_8040AE5C->type != 0);

    if (lbl_8040AE5C->type == 0) {
        lbl_8040AE5C->start.x += lbl_8040AE5C->delta.x;
        lbl_8040AE5C->start.y += lbl_8040AE5C->delta.y;
        lbl_8040AE5C->start.z += lbl_8040AE5C->delta.z;
    }
    lbl_8040A5C0->vector.x += lbl_8040AE5C->saved_start.x - lbl_8040AE5C->start.x;
    lbl_8040A5C0->vector.z += lbl_8040AE5C->saved_start.z - lbl_8040AE5C->start.z;
    lbl_8040AE5C->type = 1;
    lbl_8040AE5C->delta.x = lbl_8040AE5C->saved_delta.x;
    lbl_8040AE5C->delta.y = lbl_8040AE5C->saved_delta.y;
    lbl_8040AE5C->delta.z = lbl_8040AE5C->saved_delta.z;
    TerrainSideClamp(&dir, &lbl_8040AE5C->start);
    return 0;
}

/* Retail .rodata 0x801951A8..0x8019521C (stripped/unmatched pool). */
static const u32 unk_801951A8[29] = {
    0xBF800000, 0xBF800000, 0xBF800000, 0x3F800000, 0xBF800000, 0xBF800000, 0x3F800000, 0x3F800000,
    0xBF800000, 0xBF800000, 0x3F800000, 0xBF800000, 0xBF800000, 0xBF800000, 0x3F800000, 0x3F800000,
    0xBF800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0xBF800000, 0x3F800000, 0x3F800000,
    0x461C4000, 0, 0, 0x399D4952, 0x3ECCCCCD,
};

#define MOVE_STEPS 6

extern void TerrainImpact_(NUVEC *out_pos, NUVEC *vel, unsigned char *ground_flags) asm("TerrainImpact");
extern NUVEC TerrImpactNormal asm("lbl_8038E5CC");
extern NUVEC TerrImpactPos asm("lbl_8038E5C0");
extern short TerrImpact asm("lbl_8040AE70");
extern NUVEC4 TerrLastImpact asm("lbl_8038E5B0");
extern int TerrShapeSideStep_(NUVEC *pos, NUVEC *vel, unsigned char *flags) asm("TerrShapeSideStep");
extern int TerrShapeAdjCnt asm("lbl_8040A5C4");
extern int TerrainPlatformEmbedded(NUVEC *move);
extern int PlatformChecks(int steps, NUVEC *move);
extern int PadRecPtr(void) asm("fn_80039D28");
extern void ScanTerrain(int platforms, int mask, int without) asm("fn_80053D70");
extern int TerrPolyObj asm("lbl_8040A5A0");
extern TERTYPE TerrPolyInfo asm("lbl_802B1504");

static inline void TerrFlush(void) {
    TerrShapeAdjCnt = 0;
}

static inline void NewTerrStoreAnyInfo(void) {
    if (TerI->hit_poly && TerI->hit_item != -1) {
        if (TerI->hit_poly->surface != 0) {
            TerrPolyInfo.surface = TerI->hit_poly->surface;
        }
        if (TerI->hit_poly->extra != 0) {
            TerrPolyInfo.extra = TerI->hit_poly->extra;
        }
        if (TerI->hit_poly->scan_flags != 0) {
            TerrPolyInfo.scan_flags = TerI->hit_poly->scan_flags;
        }
        if (TerI->hit_poly->wall_flags != 0) {
            TerrPolyInfo.wall_flags = TerI->hit_poly->wall_flags;
        }
    }
}

static inline TERTRACK *ScanTerrId(void *id) {
    int i;

    for (i = 0; i < TERR_TRACKS; i++) {
        if (CurTerr->tracks[i].id == id) {
            return &CurTerr->tracks[i];
        }
    }
    return 0;
}

void NewTerrainScaleYMask(NUVEC *pos, NUVEC *vel, unsigned char *ground_flags, int mover_index,
                          float min_move, float radius, float y_scale, int snap_down, int flags, int mask) {
    NUVEC before;
    float wall_thresh;
    int steps;
    int do_impact;
    short kind;

    TerrPolyInfo.surface = 0;
    TerrPolyInfo.extra = 0;
    TerrPolyInfo.scan_flags = 0;
    TerrPolyInfo.wall_flags = 0;
    TerrImpact = 0;
    plathitid = -1;
    TerrPolyObj = -1;
    TerrPoly = 0;
    TerrWallInfo = 0;
    PlatCrush = 0;
    terrhitflags = 0;
    castnum = -1;
    if (!CurTerr) {
        TerImpactData = 0;
        return;
    }
    TerrLastImpact.w = 0.0f;
    CurTrackInfo = ScanTerrId(ground_flags);
    TerrOverRideScan = 0;
    TerI = NuScratchAlloc32(sizeof(TERSEARCH));

    TerI->sphere_y_off_scale = y_scale;
    TerI->sphere_y_scale_sqr = TerI->sphere_y_off_scale * TerI->sphere_y_off_scale;
    TerI->sphere_y_scale = NuFpDiv(1.0f, y_scale);
    TerI->inv_sphere_y_scale_sqr = TerI->sphere_y_scale * TerI->sphere_y_scale;
    TerI->y_offset = radius;
    TerI->inv_radius = 1.0f / TerI->y_offset;
    TerI->radius_sqr = TerI->y_offset * TerI->y_offset;
    TerI->start_pos.x = TerI->pos.x = pos->x;
    TerI->start_pos.y = TerI->pos.y = pos->y + TerI->y_offset * y_scale;
    TerI->start_pos.z = TerI->pos.z = pos->z;
    TerI->start_move.x = TerI->move.x = vel->x;
    TerI->start_move.y = TerI->move.y = vel->y;
    TerI->start_move.z = TerI->move.z = vel->z;
    TerI->mover_index = mover_index;
    TerI->min_move = min_move;
    TerI->track_id = ground_flags;
    TerI->scan_mode = TERR_SCAN_BALL;
    TerI->hit_time_bias = 0.005f;
    TerI->plane_bias = 0.000005f;
    TerI->was_inside = 0;
    castnum = -1;

    if (flags == 0) {
        flags = 0;
    } else {
        flags = TERR_OPTIONAL;
    }
    ScanTerrain(1, mask, flags);

    if (ground_flags[1] && NuFabs(vel->x) < min_move && NuFabs(vel->y) < min_move && NuFabs(vel->z) < min_move
        && !platinrange) {
        NuScratchRelease();
        TerrFlush();
        terrhitflags |= TERR_TOUCH_GROUND;
        ShadNorm.x = 0.0f;
        ShadNorm.y = 1.0f;
        ShadNorm.z = 0.0f;
        TerImpactData = 0;
        return;
    }
    TerI->pos.y *= TerI->sphere_y_scale;
    TerI->move.y *= TerI->sphere_y_scale;
    ground_flags[0] = 0;
    ground_flags[1] = 0;

    if (PadRecPtr() < 0x37F) {
        steps = PlatformChecks(MOVE_STEPS, vel);
    } else {
        steps = PlatformChecks(MOVE_STEPS, vel);
    }
    do {
        DerotateMovementVector_();
        HitTerrain_();
        TerrainImpactNorm_();
        StorePlatImpact();

        if (TerI->hit_type <= TERR_HIT_INSIDE || TerI->hit_item == -1
            || CurTerr->items[TerI->hit_item].type != TERR_PLATFORM) {
            do_impact = 1;
        } else {
            steps--;
            NewTerrStoreAnyInfo();
            before = TerI->pos;
            do_impact = TerrainPlatformEmbedded(vel);
            if (!do_impact && before.x == TerI->pos.x && before.y == TerI->pos.y && before.z == TerI->pos.z) {
                do_impact = 1;
            }
        }
        if (do_impact) {
            steps--;

            if (TerI->hit_type && TerI->hit_item >= 0) {
                ShadNorm = TerI->world_norm;
                if (TerI->hit_poly) {
                    wall_thresh = TerI->hit_norm.x * TerI->hit_poly->norm[0].x + TerI->hit_norm.y *
                    TerI->hit_poly->norm[0].y +
                        TerI->hit_norm.z * TerI->hit_poly->norm[0].z;
                } else {
                    wall_thresh = TERR_WALL_SLOPE;
                }
                if (CurTerr->items[TerI->hit_item].type == TERR_PLATFORM) {
                    if ((TerI->hit_type & TERR_HIT_KIND) > TERR_HIT_FACE && wall_thresh < 0.95f) {
                        wall_thresh = 0.98f;
                    } else {
                        wall_thresh = TERR_WALL_SLOPE;
                    }
                } else {
                    if (TerI->wall_hit) {
                        wall_thresh = ALWAYS_WALL;
                    } else {
                        wall_thresh = NEVER_WALL;
                    }
                }
                if (wallover != 0.0f) {
                    wall_thresh = wallover;
                }
                if ((TerI->hit_type & TERR_HIT_KIND) != TERR_HIT_FACE) {
                    wall_thresh = TERR_WALL_SLOPE;
                }
                if (TerI->hit_poly && TerI->hit_item >= 0
                    && (TerI->hit_poly->wall_flags & TERR_KIND_MASK) == TERR_KIND_ALWAYS_WALL) {
                    TerI->pos.x += TerI->hit_norm.x * 0.001f;
                    TerI->pos.z += TerI->hit_norm.z * 0.001f;
                    wall_thresh = ALWAYS_WALL;
                }
                if (TerI->world_norm.y >= wall_thresh && CurTerr->items[TerI->hit_item].type == TERR_PLATFORM) {
                    CurTerr->platforms[CurTerr->items[TerI->hit_item].inst_id].stood_on = 1;
                }
            }
            if (TerrShapeAdjCnt) {
                if (TerrShapeSideStep_(pos, vel, ground_flags)) {
                    TerrainImpact_(pos, vel, ground_flags);
                }
            } else {
                TerrainImpact_(pos, vel, ground_flags);
            }
            TerrLastImpact.x = TerI->pos.x - TerI->hit_norm.x * TerI->y_offset;
            TerrLastImpact.y = (TerI->pos.y - TerI->hit_norm.y * TerI->y_offset) * TerI->sphere_y_off_scale;
            TerrLastImpact.z = TerI->pos.z - TerI->hit_norm.z * TerI->y_offset;
            TerrLastImpact.w = TerI->hit_type;
        }

        if (TerI->hit_type) {
            if (TerI->hit_poly) {
                kind = TERR_IMPACT_POLY;
                TerrImpact = kind;
            } else {
                kind = TERR_IMPACT_OTHER;
                TerrImpact = kind;
            }
            TerrImpactPos.x = TerI->pos.x - TerI->hit_norm.x * TerI->y_offset;
            TerrImpactPos.y = (TerI->pos.y - TerI->hit_norm.y * TerI->y_offset) * TerI->sphere_y_off_scale;
            TerrImpactPos.z = TerI->pos.z - TerI->hit_norm.z * TerI->y_offset;
            TerrImpactNormal = TerI->world_norm;
        }
        if (!TerI->hit_type) {
            break;
        }
    } while (steps > 0 && TerI->hit_norm.x * TerI->hit_norm.x + TerI->hit_norm.y * TerI->hit_norm.y + TerI->hit_norm.z * TerI->hit_norm.z <= 1.5f);

    if (TerI->hit_type) {
        pos->x = TerI->pos.x;
        pos->y = TerI->pos.y * TerI->sphere_y_off_scale - TerI->y_offset * TerI->sphere_y_off_scale;
        pos->z = TerI->pos.z;
    } else if (steps > 3 && !ground_flags[0] && !ground_flags[1] && snap_down) {

        TerI->pos.x = pos->x;
        TerI->pos.y = pos->y * TerI->sphere_y_scale + TerI->y_offset + 0.003f;
        TerI->pos.z = pos->z;
        TerI->move.x = 0.0f;
        TerI->move.y = -0.007f;
        TerI->move.z = 0.0f;
        DerotateMovementVector_();
        HitTerrain_();
        if (TerI->hit_type && (TerI->hit_item < 0
            || (TerI->hit_poly->wall_flags & TERR_KIND_MASK) != TERR_KIND_ALWAYS_WALL)) {
            TerrainImpactNorm_();
            ShadNorm = TerI->world_norm;
            TerI->start_move.x = vel->x;
            TerI->start_move.y = vel->y;
            TerI->start_move.z = vel->z;
            TerrainImpact_(pos, vel, ground_flags);
            pos->x = TerI->pos.x;
            pos->y = TerI->pos.y * TerI->sphere_y_off_scale - TerI->y_offset * TerI->sphere_y_off_scale;
            pos->z = TerI->pos.z;
            vel->x = TerI->start_move.x;
            vel->y = TerI->start_move.y;
            vel->z = TerI->start_move.z;
        }
    }
    NuScratchRelease();
    TerrFlush();
    TerImpactData = 0;
}

static inline void RayImpact(NUVEC *ray) {
    TerrainMoveImpactData_();

    switch (TerI->hit_type) {
    case TERR_HIT_NONE:
        break;
    case TERR_HIT_FACE:
    case TERR_HIT_EDGE:
    case TERR_HIT_CORNER:
    case TERR_HIT_SPHERE:
        TerI->hit_time -= TerI->hit_time_bias;
        if (TerI->hit_time < 0.0f) {
            TerI->hit_time = 0.0f;
        }
        ray->x = TerI->move.x * TerI->hit_time;
        ray->y = TerI->move.y * TerI->hit_time;
        ray->z = TerI->move.z * TerI->hit_time;
        break;
    case TERR_HIT_FACE | TERR_HIT_INSIDE:
    case TERR_HIT_EDGE | TERR_HIT_INSIDE:
    case TERR_HIT_CORNER | TERR_HIT_INSIDE:
    case TERR_HIT_SPHERE | TERR_HIT_INSIDE:
        ray->x = 0.0f;
        ray->y = 0.0f;
        ray->z = 0.0f;
        break;
    }
}

int NewRayCast(NUVEC *start, NUVEC *ray, float radius, int flags) {
    plathitid = -1;
    TerrPolyObj = -1;
    TerrPoly = 0;
    TerrWallInfo = 0;
    castnum = -1;
    if (!CurTerr) {
        return 0;
    }

    TerI = NuScratchAlloc32(sizeof(TERSEARCH));
    TerrOverRideScan = 0;
    TerI->sphere_y_off_scale = 1.0f;
    TerI->sphere_y_scale_sqr = 1.0f;
    TerI->sphere_y_scale = 1.0f;
    TerI->inv_sphere_y_scale_sqr = 1.0f;
    TerI->y_offset = radius;
    if (TerI->y_offset == 0.0f) {
        TerI->inv_radius = 0.0f;
    } else {
        TerI->inv_radius = 1.0f / TerI->y_offset;
    }
    TerI->radius_sqr = TerI->y_offset * TerI->y_offset;
    TerI->start_pos.x = TerI->pos.x = start->x;
    TerI->start_pos.y = TerI->pos.y = start->y;
    TerI->start_pos.z = TerI->pos.z = start->z;
    TerI->start_move = TerI->move = *ray;
    TerI->mover_index = -1;
    TerI->track_id = 0;
    TerI->scan_mode = TERR_SCAN_RAY;
    TerI->hit_time_bias = 0.01f;
    TerI->plane_bias = 0.00001f;

    if (flags == 0) {
        flags = 0;
    } else {
        flags = TERR_OPTIONAL;
    }
    ScanTerrain(1, 0, flags);
    DerotateMovementVector_();
    HitTerrain_();

    if (TerI->hit_type != TERR_HIT_NONE) {
        RayImpact(ray);
        TerrainImpactNorm_();
        ShadNorm = TerI->hit_norm;
    }

    NuScratchRelease();
    return TerI->hit_type;
}

/* Retail .rodata 0x8019526C..0x8019529C (stripped/unmatched pool). */
static const u32 unk_8019526C[12] = {
    0x3F800000, 0, 0x3C23D70A, 0x3727C5AC, 0x3F800000, 0, 0x3C23D70A, 0x3727C5AC,
    0x3F800000, 0, 0x3F800000, 0,
};

int NewPlatInst(NUMTX *mtx, int inst_id) {
    int i;
    int plat_idx;
    int src_idx;

    if (!CurTerr) {
        return -1;
    }
    if (CurTerr->num_grid_entries >= CurTerr->maxterlist) {
        return -1;
    }
    if (CurTerr->num_terr >= CurTerr->maxter) {
        return -1;
    }
    if (!mtx) {
        return -1;
    }

    plat_idx = -1;
    for (i = 0; i < CurTerr->maxplat; i++) {
        if (CurTerr->platforms[i].mtx == 0) {
            plat_idx = i;
            break;
        }
    }
    if (plat_idx == -1) {
        return -1;
    }

    src_idx = -1;
    for (i = 0; i < CurTerr->maxplat; i++) {
        if (CurTerr->platforms[i].mtx != 0 && CurTerr->platforms[i].inst_id == inst_id) {
            src_idx = i;
            break;
        }
    }
    if (src_idx == -1) {
        return -1;
    }

    CurTerr->items[CurTerr->num_terr] = CurTerr->items[CurTerr->platforms[src_idx].terr_idx];
    CurTerr->items[CurTerr->num_terr].inst_id = plat_idx;
    CurTerr->items[CurTerr->num_terr].type = TERR_PLATFORM;
    CurTerr->platforms[plat_idx].mtx = mtx;
    CurTerr->platforms[plat_idx].terr_idx = CurTerr->num_terr;
    CurTerr->platforms[plat_idx].inst_id = inst_id;
    CurTerr->platforms[plat_idx].inst_flags = 0;
    CurTerr->platforms[plat_idx].rotates = CurTerr->platforms[src_idx].rotates;
    CurTerr->grid_indices[CurTerr->num_grid_entries++] = CurTerr->num_terr;
    CurTerr->platforms[plat_idx].bounce_gravity = 0.0f;
    CurTerr->platforms[plat_idx].bounce_y = 0.0f;
    CurTerr->platforms[plat_idx].bounce_speed = 0.0f;
    CurTerr->platforms[plat_idx].bounce_damping = 0.0f;
    CurTerr->platforms[plat_idx].bounce_tension = 0.0f;
    CurTerr->num_terr++;
    CurTerr->cells[PLATFORM_CELL].count++;

    return plat_idx;
}

/* Retail .rodata 0x801952A0..0x801953A8 (stripped/unmatched pool). */
static const u32 unk_801952A0[66] = {
    0, 0, 0, 0x3CA3D70A, 0x3D4CCCCD, 0x3FC00000, 0x3F000000, 0x477FFF00,
    0x3F800000, 0x47800000, 0x4F000000, 0, 0x3CA3D70A, 0x3D4CCCCD, 0x3FC00000, 0x3F000000,
    0x3F800000, 0x3CA3D70A, 0x3F800000, 0, 0x3F828F5C, 0x3FC00000, 0x3F000000, 0x3F800000,
    0, 0x49F42400, 0, 0x3F800000, 0x3DCCCCCD, 0x41A00000, 0x42200000, 0x3F800000,
    0x3F000000, 0x3F4CCCCD, 0, 0x3CA3D70A, 0x3F800000, 0, 0x3F828F5C, 0x3D4CCCCD,
    0x3FC00000, 0x3F000000, 0x477FFF00, 0x47800000, 0x3F800000, 0, 0x3F800000, 0x3DCCCCCD,
    0x40000000, 0x40800000, 0, 0x3C23D70A, 0x3727C5AC, 0x4CEB79A3, 0xCCEB79A3, 0,
    0x477FFF00, 0xBF800000, 0x3F800000, 0x3DCCCCCD, 0, 0x4D3EBC20, 0xCD3EBC20, 0x3F000000,
    0x43300000, 0x80000000,
};

static const char unk_801953A8[] = "ERR_NOINSTANCE";

static const char unk_801953B8[] = "ERR_PLATSKINMAX";

static const char unk_801953C8[] = "ERR_INOUT";

static const char unk_801953D4[] = "ERR_MAXTERR";

static const char unk_801953E0[] = "ERR_MAXTERLIST";

static const char unk_801953F0[] = "ERR_NOTERR";

static const char unk_801953FC[] = "ERR_UNKNOWN";

s32 fn_8005A160(s32 index)
{
    s32 i;
    s32 remapIndex;

    if (index < 0 || index >= lbl_8040AE4C->indexedCount ||
        lbl_8040AE4C->indexedEntries[index].active == 0) {
        return 0;
    }

    lbl_8040AE4C->compactCount--;
    lbl_8040AE4C->remapCount--;
    lbl_8040AE4C->indexedEntries[
        lbl_8040AE4C->nodes[lbl_8040AE4C->compactCount].index].compactIndex =
        lbl_8040AE4C->indexedEntries[index].compactIndex;
    lbl_8040AE4C->nodes[lbl_8040AE4C->indexedEntries[index].compactIndex] =
        lbl_8040AE4C->nodes[lbl_8040AE4C->compactCount];
    lbl_8040AE4C->nodes[lbl_8040AE4C->compactCount].unk2c = -1;
    lbl_8040AE4C->indexedEntries[index].active = 0;

    for (i = 0, remapIndex = lbl_8040AE4C->remapStart;
         i < lbl_8040AE4C->remapLength;
         i++, remapIndex++) {
        if (lbl_8040AE4C->remap[remapIndex] == lbl_8040AE4C->compactCount) {
            lbl_8040AE4C->remap[remapIndex] = lbl_8040AE4C->remap[lbl_8040AE4C->remapCount];
            break;
        }
    }

    lbl_8040AE4C->remapLength--;
    for (i = 0; i < 64; i++) {
        if (lbl_8040AE4C->trackedEntries[i].index == index) {
            lbl_8040AE4C->trackedEntries[i].active = 0;
        }
    }
    return 1;
}
void fn_8005A320(s32 a, u8* b, s32 c)
{
    lbl_804083B0 = a;
    lbl_8040A604 = b;
    *(s32*)b = 0;
    lbl_8040A608 = c;
}
void fn_8005A338(u8 **cursor, u8 **limit)
{
    u8 *end = *limit;
    u8 *secondStart;
    u8 *thirdStart;
    u8 *regionEnd;
    u8 *fourthStart;
    u8 *previous;

    if (lbl_804083A0 == NULL) {
        lbl_804083A0 = *cursor;
    }
    previous = lbl_804083A4;
    secondStart = *cursor + 0xC800;
    *cursor = secondStart;
    if (previous == NULL) {
        lbl_804083A4 = secondStart;
    }
    previous = lbl_8040A5F0;
    thirdStart = secondStart + 0xC800;
    *cursor = thirdStart;
    if (previous == NULL) {
        lbl_8040A5F0 = thirdStart;
    }
    previous = (u8 *)lbl_8040A5B4;
    fourthStart = thirdStart + 0x2000;
    *cursor = fourthStart;
    if (previous == NULL) {
        lbl_8040A5B4 = (terrainwallpt_s *)fourthStart;
    }
    regionEnd = fourthStart + 0x600;
    *cursor = regionEnd;
    if (regionEnd > end) {
        NuErrorProlog(lbl_80194C94, 0x665)(lbl_80194D84);
    }
}
