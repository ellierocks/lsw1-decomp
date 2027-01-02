/*
 * auto/nufmv/ngc/HVQM4PlayerEx_2.c (0x80049DC0..0x8004C118, .rodata 0x80194C0C..0x80194C48)
 *
 * HVQM4 player, audio/video buffer queues and DVD streaming code that the provisional
 * split had folded into terrain.c. Retail evidence for the boundary: ReadTerrain
 * (0x8004C118) is the first function to load terrain.c's __FILE__, the VuMath.h header
 * copy at 0x80194C48 opens terrain.c's .rodata, and only with that start is every retail
 * terrain double 8-aligned in its object. This range has no path string or header copy,
 * so it may be the tail of HVQM4PlayerEx.c's original TU; it stays a separate unit
 * because HVQM4PlayerEx.c is promoted.
 */
#include "types.h"
#include "numath/numath.h"


typedef struct HVQM4AudioNode HVQM4AudioNode;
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

typedef struct terrainnode_s {
    terrainvec_s origin;
    u8 pad0c[0x20];
    s32 unk2c;
    s16 index;
    u8 pad32[6];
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
    u8 pad00[0x40];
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

typedef struct terrainhdr_s {
    terrainnode_s *nodes;
    u8 pad004[0x64];
    TerrainIndexedEntry *indexedEntries;
    u8 pad06C[0xDC];
    terrainwall_s *walls;
    s16 compactCount;
    u8 pad14E[2];
    s32 remapCount;
    u8 pad154[0x44];
    TerrainTrackedEntry trackedEntries[64];
    u8 pad798[0x1400];
    s16 remapStart;
    s16 remapLength;
    u8 pad1B9C[0x18];
    s16 *remap;
    u8 pad1BB8[0x89E4];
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
    u8 pad9c[4];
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
extern s32 lbl_8040A5BC;
extern s32 lbl_8040A5E8;
extern terrainsphere_s lbl_802B13B4[];

s32 HitPoly(terrainpoly_s *, f32, f32, f32, f32);
void HitWallSpline(void);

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
extern const f32 lbl_8019510C[];
extern const f32 lbl_80195110[];
extern const f32 lbl_80195114[];


extern void (*NuErrorProlog(char *file, s32 line))(char *, ...);
extern u8 *lbl_804083A4;
extern u8 *lbl_8040A5F0;


extern u8 lbl_802B1504[];
extern u8 lbl_802B1565[];
extern u8 lbl_802B1566[];
extern u8 lbl_802B1567[];
extern u8 *lbl_8040A594;
extern s32 lbl_8040A5A0;


extern const f32 lbl_801950CC[];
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
extern void HitTerrain(void);
extern void TerrainImpactNorm(void);
extern void TerrainImpact(void *, void *, void *);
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

s32 fn_80049F24(HVQM4PlayerState* player, HVQM4GopHeader* gop)
{
    u32 totalRecords;
    u32 i;
    HVQM4RecHeader rec;

    if (player->exiting != 0) {
        player->unk3b0 = 1;
    }

    if (player->control == 4) {
        player->unk3b0 = 1;
    } else if (player->control == 3) {
        player->unk3b0 = 1;
    } else if (player->control == 2) {
        player->unk3b0 = 1;
    } else {
        player->unk3b0 = 0;
    }

    totalRecords = gop->vidFrames + gop->audFrames;
    for (i = 0; i < totalRecords; ) {
        u32 size;
        s32 ok;
        void* buf;

        i++;
        if (lbl_80408378 != 0) {
            return 0;
        }
        if (fn_8004B8F0((s32)&rec, sizeof(rec), player->stream) <= 0) {
            return 0;
        }

        size = rec.size;
        if (size > player->readSize) {
            u32 newSize = (size + 0x7FFF) & ~0x7FFF;
            if (player->readBuffer != NULL) {
                fn_80049A10(player->readBuffer);
                player->readBuffer = NULL;
                player->readSize = 0;
            }
            player->readBuffer = NuFmvNgc_Alloc(newSize);
            if (player->readBuffer == NULL) {
                ok = 0;
            } else {
                player->readSize = newSize;
                ok = 1;
            }
        } else {
            ok = 1;
        }
        if (!ok) {
            return 0;
        }

        buf = player->readBuffer;
        if (fn_8004B8F0((s32)buf, size, player->stream) <= 0) {
            return 0;
        }

        {
            u16 type = rec.type;
            u16 format = rec.format;
            if (type == 1) {
                HVQM4VideoNode* vnode;
                while ((vnode = HVQM4BufvGetFree(player->video)) == NULL) {
                    player->buffering = 0;
                    if (player->executing != 0) {
                        if (player->elapsed == 0 && fn_8004BCD8(player->stream) == 0) {
                            player->elapsed = 1;
                            player->started = 1;
                            if (player->firstFrameFunc != NULL) {
                                player->firstFrameFunc(player, player->firstFrameArg);
                            }
                        }
                    }
                }
                HVQM4BufvSetFree((s32**)player->video, (s32*)player->slot1->node);
                player->slot1->node = vnode;
                player->slot1->data = vnode->data;
                if (fn_80049DC0(player, format, buf) == 0) {
                    return 0;
                }
                if (player->slot1->ready == 1) {
                    player->slot1->ready = 0;
                    player->slot1->node->busy = 1;
                    HVQM4BufvSetDisp(player->video, player->slot1->node);
                } else if (player->slot0->ready == 1) {
                    player->slot0->ready = 0;
                    player->slot0->node->busy = 1;
                    HVQM4BufvSetDisp(player->video, player->slot0->node);
                } else if (player->slot0->ready == 0 && player->slot1->ready == 0 && player->slot2->ready == 1) {
                    player->slot2->ready = 0;
                    player->slot2->node->busy = 1;
                    HVQM4BufvSetDisp(player->video, player->slot2->node);
                }
            } else if (type == 0) {
                HVQM4AudioNode* anode;
                while ((anode = HVQM4BufaGetFree(player->audio)) == NULL) {
                    if (lbl_80408378 != 0) {
                        goto skip_audio;
                    }
                    VIWaitForRetrace();
                }
                {
                    u32 samples = *(u32*)buf;
                    anode->size = samples * 4;
                    HVQM4DecSoundDecode(player->sound, &rec, samples, (u8*)buf + 4, player->soundTrack, anode->data);
                    HVQM4BufaSetSend(player->audio, anode);
                }
            skip_audio:;
            }
        }

        if (i > 3 && (i & 1) == 0 && player->unk3b0 != 0) {
            break;
        }
        if ((i & 1) == 0) {
            if (player->unk3ac == 0 && player->control == 1) {
                s32 irq = OSDisableInterrupts();
                player->wait++;
                OSRestoreInterrupts(irq);
                while (player->wait > 0) {
                    if (lbl_80408378 != 0 || player->exiting != 0) {
                        player->wait = 0;
                        break;
                    }
                    VIWaitForRetrace();
                }
            }
            player->unk3ac = 0;
        }
    }

    return 1;
}
s32 fn_8004A2AC(HVQM4PlayerState* player)
{
    HVQM4GopHeader gop;
    u32 gopIndex;
    u32 gopCount;

    player->elapsed = 0;
    player->frameTime = player->usecPerFrame;
    player->nextTime = 0;
    player->exiting = 0;
    gopCount = player->gopCount;

    for (gopIndex = 0; gopIndex < gopCount && player->exiting == 0 && lbl_80408378 == 0;) {
        u32 pos = fn_8004BCB0((u8*)player->stream);
        if (fn_8004B8F0((s32)&gop, sizeof(gop), player->stream) <= 0) {
            break;
        }
        {
            u32 prevPos = pos - gop.prevSize;
            u32 nextPos = (pos + gop.nextSize) + sizeof(gop);
            u32 control = player->control;

            if (fn_80049F24(player, &gop) == 0) {
                break;
            }
            switch (control) {
            case 4:
                if (gopIndex != 0) {
                    gopIndex--;
                    fn_8004BAB4(player->stream, prevPos);
                } else {
                    player->control = 2;
                    fn_8004BAB4(player->stream, pos);
                }
                break;

            case 3:
                if (gopIndex + 1 == gopCount) {
                    player->control = 2;
                    fn_8004BAB4(player->stream, pos);
                } else {
                    fn_8004BAB4(player->stream, nextPos);
                    gopIndex++;
                }
                break;

            case 2:
                fn_8004BAB4(player->stream, pos);
                {
                    s32 irq = OSDisableInterrupts();
                    player->wait++;
                    OSRestoreInterrupts(irq);
                }
                while (player->wait > 0) {
                    if (lbl_80408378 != 0 || player->exiting != 0) {
                        player->wait = 0;
                        break;
                    }
                    VIWaitForRetrace();
                }
                break;

            default:
                gopIndex++;
                fn_8004BAB4(player->stream, nextPos);
                break;
            }
        }
    }

    if (player->slot1->ready == 1) {
        player->slot1->ready = 0;
        player->slot1->node->busy = 1;
        HVQM4BufvSetDisp(player->video, player->slot1->node);
    } else if (player->slot0->ready == 1) {
        player->slot0->ready = 0;
        player->slot0->node->busy = 1;
        HVQM4BufvSetDisp(player->video, player->slot0->node);
    } else if (player->slot0->ready == 0 && player->slot1->ready == 0 && player->slot2->ready == 1) {
        player->slot2->ready = 0;
        player->slot2->node->busy = 1;
        HVQM4BufvSetDisp(player->video, player->slot2->node);
    }

    player->dispNums = HVQM4BufvGetDispNums(player->video);
    if (player->audio == NULL) {
        player->sendNums = 0;
    } else {
        player->sendNums = HVQM4BufaGetSendNums(player->audio);
    }
    player->buffering = 0;
    if (player->started != 0) {
        while (HVQM4BufvChkDisp(player->video) != 0) {
        }
        if (player->audio != NULL) {
            while (HVQM4BufaChkSend(player->audio) != 0) {
            }
        }
    }
    player->executing = 0;
    player->started = 0;
    return 0;
}
s32 fn_8004A578(s32 state, s32* error)
{
    HVQM4PlayerState* player = (HVQM4PlayerState*)state;
    s32 success = 1;
    s32 interrupts;

    if (player->readBuffer != NULL) {
        fn_80049A10(player->readBuffer);
        player->readBuffer = NULL;
        player->readSize = 0;
    }
    if (player->stream != NULL) {
        if (fn_8004BCB8(player->stream) == -1) {
            if (error != NULL) {
                *error = 12;
            }
            success = 0;
        }
        fn_8004BC1C(player->stream);
        player->stream = NULL;
    }
    if (player->work != NULL) {
        fn_80049A10(player->work);
        player->work = NULL;
    }
    if (player->video != NULL) {
        fn_8004B3EC(player->video);
        player->video = NULL;
    }
    if (player->audio != NULL) {
        fn_8004B088(player->audio);
        player->audio = NULL;
    }
    if (player->sound != NULL) {
        HVQM4DecSoundClose(player->sound);
        player->sound = NULL;
    }
    if (player->stack != NULL) {
        fn_80049A10(player->stack);
        player->stack = NULL;
    }
    fn_80049A10(player);
    interrupts = OSDisableInterrupts();
    if (lbl_8040837C > 0) {
        lbl_8040837C--;
    }
    OSRestoreInterrupts(interrupts);
    return success;
}
void HVQM4PlayerEx1stFrameFunc(u8* a, s32 b, s32 c)
{
    *(s32*)(a + 988) = b;
    *(s32*)(a + 992) = c;
}
s32 HVQM4PlayerExClose(s32 arg0, s32 *arg1) {
    s32 sp8;
    s32 var_r29;

    OSJoinThread((void*)(arg0 + 0x78), &sp8);
    var_r29 = 1;
    if (fn_8004A578(arg0, arg1) == 0) {
        var_r29 = 0;
    }
    if ((s32) lbl_80408378 != 0) {
        if (arg1 != NULL) {
            *arg1 = 0xD;
        }
        var_r29 = 0;
    }
    return var_r29;
}
s32 HVQM4PlayerExStart(s32 arg0) {
    OSResumeThread((void*)(arg0 + 0x78));
    return 1;
}
s32 HVQM4PlayerExCheckExecute(u8* a)
{
    return *(s32*)(a + 928);
}
s32 HVQM4PlayerExGetMicroSecPerFrame(u8* a)
{
    return *(s32*)(a + 40);
}
s32 HVQM4PlayerExGetAudioSamples(u8* a)
{
    return *(s32*)(a + 68);
}
s32 fn_8004ACE0(u8* a)
{
    return *(s32*)(a + 16);
}
void HVQM4PlayerExBufvSetBusyFlag(u8* a, s32 b)
{
    *(s32*)(a + 20) = b;
}
HVQM4VideoNode* fn_8004ACF0(HVQM4PlayerState* player)
{
    HVQM4VideoNode* node;
    HVQM4VideoNode* next;

    if (player->buffering) {
        return NULL;
    }
    if (lbl_80408378 != 0) {
        while ((node = HVQM4BufvGetDisp(player->video)) != NULL) {
            node->busy = 0;
        }
    } else {
        node = HVQM4BufvGetDisp(player->video);
        if (node != NULL && player->drop) {
            while ((next = HVQM4BufvGetDisp(player->video)) != NULL) {
                node->busy = 0;
                node = next;
            }
        }
        if (node == NULL) {
            player->missedFrames++;
        }
    }
    return node;
}
s32 fn_8004ADAC(u8* a)
{
    return *(s32*)(a + 12);
}
s32 fn_8004ADB4(u8* a)
{
    return *(s32*)(a + 8);
}
void HVQM4PlayerExBufaSetFree(HVQM4PlayerState* player, HVQM4AudioNode* node)
{
    HVQM4BufaSetFree(player->audio, node);
}
HVQM4AudioNode* fn_8004ADE0(HVQM4PlayerState* player)
{
    HVQM4AudioNode* node;
    HVQM4AudioNode* next;

    if (player->buffering || !player->started || player->audio == NULL) {
        return NULL;
    }
    if (lbl_80408378 != 0) {
        while ((node = HVQM4BufaGetSend(player->audio)) != NULL) {
            HVQM4BufaSetFree(player->audio, node);
        }
    } else {
        node = HVQM4BufaGetSend(player->audio);
        if (node != NULL && player->drop) {
            while ((next = HVQM4BufaGetSend(player->audio)) != NULL) {
                HVQM4BufaSetFree(player->audio, node);
                node = next;
            }
        }
    }
    return node;
}
s32 HVQM4PlayerExControlCheckNormal(void *arg0) {
    return (*(s32 *)((s8 *)(arg0) + (0x3A8))) == 0;
}
s32 fn_8004AEB4(HVQM4PlayerState* player)
{
    HVQM4AudioNode* audio;
    HVQM4VideoNode* video;
    s32 interrupts = OSDisableInterrupts();
    s32 decrementInterrupts;

    if (player->control) {
        if (player->audio != NULL) {
            while ((audio = HVQM4BufaGetSend(player->audio)) != NULL) {
                HVQM4BufaSetFree(player->audio, audio);
            }
        }
        while ((video = HVQM4BufvGetDisp(player->video)) != NULL) {
            video->busy = 0;
        }
        player->buffering = 1;
    }
    player->control = 0;
    OSRestoreInterrupts(interrupts);

    player->drop = 0;
    decrementInterrupts = OSDisableInterrupts();
    if (player->wait > 0) {
        player->wait--;
    }
    OSRestoreInterrupts(decrementInterrupts);
    return 1;
}
s32 HVQM4PlayerExControlExit(u8* a)
{
    *(s32*)(a + 956) = 1;
    *(s32*)(a + 944) = 1;
    return 1;
}
s32 fn_8004B088(HVQM4AudioQueue* queue) {
    fn_80049A10(queue);
    return 1;
}
void HVQM4BufaSetFree(HVQM4AudioQueue* queue, HVQM4AudioNode* node)
{
    s32 interrupts = OSDisableInterrupts();

    if (queue->freeHead == NULL) {
        queue->freeHead = node;
        queue->freeTail = node;
    } else {
        queue->freeTail->nextFree = node;
        queue->freeTail = node;
    }
    node->nextFree = NULL;
    OSRestoreInterrupts(interrupts);
}
void HVQM4BufaSetSend(void *arg0, void *arg1) {
    s32 interrupts = OSDisableInterrupts();
    if ((void *) (*(void **)((s8 *)(arg0) + (8))) == NULL) {
        (*(void **)((s8 *)(arg0) + (8))) = arg1;
        (*(void **)((s8 *)(arg0) + (0xC))) = arg1;
    } else {
        (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xC)))) + (4))) = arg1;
        (*(void **)((s8 *)(arg0) + (0xC))) = arg1;
    }
    (*(s32 *)((s8 *)(arg1) + (4))) = 0;
    OSRestoreInterrupts(interrupts);
}
HVQM4AudioNode* HVQM4BufaGetFree(HVQM4AudioQueue* queue)
{
    s32 interrupts = OSDisableInterrupts();
    HVQM4AudioNode* node = queue->freeHead;
    HVQM4AudioNode* next;

    if (node != NULL) {
        do {
            next = node->nextFree;
            if (next == NULL) {
                queue->freeTail = next;
            }
            queue->freeHead = next;
        } while (0);
        node->nextFree = NULL;
    }
    OSRestoreInterrupts(interrupts);
    return node;
}
HVQM4AudioNode* HVQM4BufaGetSend(HVQM4AudioQueue* queue)
{
    s32 interrupts = OSDisableInterrupts();
    HVQM4AudioNode* node = queue->sendHead;
    HVQM4AudioNode* next;

    if (node != NULL) {
        do {
            next = node->nextSend;
            if (next == NULL) {
                queue->sendTail = next;
            }
            queue->sendHead = next;
        } while (0);
        node->nextSend = NULL;
    }
    OSRestoreInterrupts(interrupts);
    return node;
}
s32 HVQM4BufaGetSendNums(void *arg0) {
    s32 interrupts;
    s32 var_r31;
    void *var_r9;

    var_r31 = 0;
    interrupts = OSDisableInterrupts();
    var_r9 = (*(void **)((s8 *)(arg0) + (8)));
    if (var_r9 != NULL) {
        do {
            var_r9 = (*(void **)((s8 *)(var_r9) + (4)));
            var_r31 += 1;
        } while (var_r9 != NULL);
    }
    OSRestoreInterrupts(interrupts);
    return var_r31;
}
s32 HVQM4BufaChkSend(void *arg0) {
    s32 interrupts;
    s32 temp_r29;

    interrupts = OSDisableInterrupts();
    temp_r29 = (*(s32 *)((s8 *)(arg0) + (8)));
    OSRestoreInterrupts(interrupts);
    return temp_r29;
}
s32 fn_8004B3EC(HVQM4VideoQueue* queue) {
    fn_80049A10(queue);
    return 1;
}
void HVQM4BufvSetFree(s32 **arg0, s32 *arg1) {
    s32 interrupts;
    s32 *temp_r11;
    s32 *temp_r9;

    interrupts = OSDisableInterrupts();
    temp_r11 = *arg0;
    if (temp_r11 == NULL) {
        (*(s32 **)((s8 *)(arg1) + (0))) = arg1;
        (*(s32 **)((s8 *)(arg1) + (4))) = arg1;
        *arg0 = arg1;
    } else {
        temp_r9 = (*(s32 **)((s8 *)(temp_r11) + (4)));
        (*(s32 **)((s8 *)(temp_r11) + (4))) = arg1;
        (*(s32 **)((s8 *)(arg1) + (0))) = temp_r11;
        (*(s32 **)((s8 *)(arg1) + (4))) = temp_r9;
        *temp_r9 = arg1;
    }
    OSRestoreInterrupts(interrupts);
}
void HVQM4BufvSetDisp(void *arg0, void *arg1) {
    s32 interrupts = OSDisableInterrupts();
    if ((void *) (*(void **)((s8 *)(arg0) + (4))) == NULL) {
        (*(void **)((s8 *)(arg0) + (4))) = arg1;
        (*(void **)((s8 *)(arg0) + (8))) = arg1;
    } else {
        (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (8)))) + (8))) = arg1;
        (*(void **)((s8 *)(arg0) + (8))) = arg1;
    }
    (*(s32 *)((s8 *)(arg1) + (8))) = 0;
    OSRestoreInterrupts(interrupts);
}
HVQM4VideoNode* HVQM4BufvGetFree(HVQM4VideoQueue* queue)
{
    HVQM4VideoNode* result = NULL;
    s32 interrupts = OSDisableInterrupts();
    HVQM4VideoNode* node = queue->freeHead;

    if (node != NULL) {
        do {
            if (node->busy == 0) {
                result = node;
                if (result == queue->freeHead) {
                    if (result->nextFree == result) {
                        queue->freeHead = NULL;
                    } else {
                        queue->freeHead = result->nextFree;
                        unlinkFreeVideoNode(result);
                    }
                } else {
                    unlinkFreeVideoNode(result);
                }
                node->prevFree = NULL;
                node->nextFree = NULL;
                break;
            }
            node = node->nextFree;
        } while (node != queue->freeHead);
    }
    OSRestoreInterrupts(interrupts);
    return result;
}
HVQM4VideoNode* HVQM4BufvGetDisp(HVQM4VideoQueue* queue)
{
    s32 interrupts = OSDisableInterrupts();
    HVQM4VideoNode* node = queue->displayHead;
    HVQM4VideoNode* next;

    if (node != NULL) {
        do {
            next = node->nextDisplay;
            if (next == NULL) {
                queue->displayTail = next;
            }
            queue->displayHead = next;
        } while (0);
        node->nextDisplay = NULL;
    }
    OSRestoreInterrupts(interrupts);
    return node;
}
s32 HVQM4BufvGetDispNums(void *arg0) {
    s32 interrupts;
    s32 var_r31;
    void *var_r9;

    var_r31 = 0;
    interrupts = OSDisableInterrupts();
    var_r9 = (*(void **)((s8 *)(arg0) + (4)));
    if (var_r9 != NULL) {
        do {
            var_r9 = (*(void **)((s8 *)(var_r9) + (8)));
            var_r31 += 1;
        } while (var_r9 != NULL);
    }
    OSRestoreInterrupts(interrupts);
    return var_r31;
}
s32 HVQM4BufvChkDisp(void *arg0) {
    s32 interrupts;
    s32 temp_r29;

    interrupts = OSDisableInterrupts();
    temp_r29 = (*(s32 *)((s8 *)(arg0) + (4)));
    OSRestoreInterrupts(interrupts);
    return temp_r29;
}
HVQM4DvdStream* fn_8004B79C(const char* path, void (*onStatusChange)(s32, s32, s32),
                            s32 callbackArg0, s32 callbackArg1)
{
    HVQM4DvdStream* stream;
    volatile HVQM4DvdStream* state;
    s32 initial = lbl_80408388;
    u8* readBase;
    u32 fileLength;
    s32 status;
    void (*callback)(s32, s32, s32);

    if (initial != 0) {
        return NULL;
    }
    stream = NuFmvNgc_Alloc(0x80);
    if (stream == NULL) {
        return NULL;
    }
    stream->buffer = NuFmvNgc_Alloc(0x210080);
    if (stream->buffer == NULL) {
        goto freeStream;
    }
    stream->ringBuffer = (u8*)(((u32)stream->buffer + 0x40) & ~0x3f);
    memset(stream->ringBuffer, 0, 0x210000);
    DCFlushRange(stream->ringBuffer, 0x210000);
    if (!DVDOpen(path, stream)) {
        goto freeBuffer;
    }
    state = stream;
    stream->driveStatus = initial;
    state->limitOffset = initial;
    readBase = stream->ringBuffer;
    state->readOffset = initial;
    fileLength = stream->fileLength;
    state->nextOffset = initial;
    state->seeking = initial;
    stream->onStatusChange = onStatusChange;
    stream->callbackArg0 = callbackArg0;
    stream->callbackArg1 = callbackArg1;
    stream->readEnd = readBase + 0x210000;
    stream->result = 1;
    stream->endOffset = fileLength;
    stream->readPosition = readBase;
    if (fn_8004B66C(stream)) {
        goto poll;
    }

freeBuffer:
    fn_80049A10(stream->buffer);
freeStream:
    fn_80049A10(stream);
    return NULL;

poll:
    status = DVDGetCommandBlockStatus(stream);
    if (status != stream->driveStatus) {
        callback = stream->onStatusChange;
        stream->driveStatus = status;
        if (callback != NULL) {
            callback(stream->callbackArg0, stream->callbackArg1, status);
        }
    }
    return stream;
}
s32 fn_8004BAB4(HVQM4DvdStream* stream, u32 offset)
{
    s32 status;
    u32 delta;
    u32 block;
    u32 start;
    void (*cb)(s32, s32, s32);
    volatile HVQM4DvdStream* v = stream;

    if (v->result == -1) {
        return 0;
    }
    if (offset == v->limitOffset) {
        return 1;
    }
    if ((u32)v->nextOffset > offset && offset >= (u32)v->limitOffset) {
        delta = offset - v->limitOffset;
        return (fn_8004B8F0(0, delta, stream) ^ delta) == 0;
    } else {
        stream->seeking = 1;
        if (stream->result == 0) {
            do {
                status = DVDGetCommandBlockStatus(stream);
                if (status != stream->driveStatus) {
                    cb = stream->onStatusChange;
                    stream->driveStatus = status;
                    if (cb != NULL) {
                        cb(stream->callbackArg0, stream->callbackArg1, status);
                    }
                }
            } while (stream->result == 0);
        }
        stream->seeking = 0;
        block = offset / 98304;
        start = block * 0x18000;
        v->limitOffset = start;
        v->readOffset = 0;
        v->nextOffset = start;
        *(s32*)((u8*)stream + 0x44) = (s32)stream->ringBuffer + (block * 0x18000) % 2162688;
        if (v->result == 2) {
            v->result = 1;
        }
        delta = offset % 98304;
    }
    return (fn_8004B8F0(0, delta, stream) ^ delta) == 0;
}
s32 fn_8004BC1C(HVQM4DvdStream* stream)
{
    s32 status;
    void (*onStatusChange)(s32, s32, s32);
    HVQM4DvdStream* state;
    u8* fileInfo;
    const void* commandBlock = stream;

    for (;;) {
        status = DVDGetCommandBlockStatus(commandBlock);
        state = stream;
        if (status != state->driveStatus) {
            onStatusChange = state->onStatusChange;
            state->driveStatus = status;
            if (onStatusChange != NULL) {
                onStatusChange(state->callbackArg0, state->callbackArg1, status);
            }
        }
        fileInfo = state->fileInfo;
        if (state->result != 0) {
            break;
        }
        commandBlock = fileInfo;
    }

    DVDClose(fileInfo);
    fn_80049A10(stream->buffer);
    fn_80049A10(stream);
    return lbl_80408388 == 0;
}
s32 fn_8004BCB0(u8* a)
{
    return *(s32*)(a + 84);
}
s32 fn_8004BCB8(HVQM4DvdStream* stream)
{
    return DVDGetCommandBlockStatus(stream);
}
s32 fn_8004BCD8(void *arg0) {
    s32 (*temp_r0)(s32, s32, s32);
    s32 temp_r3;

    if ((s32) (*(s32 *)((s8 *)(arg0) + (0x64))) == 0) {
        temp_r3 = DVDGetCommandBlockStatus(arg0);
        if (temp_r3 != (s32) (*(s32 *)((s8 *)(arg0) + (0x4C)))) {
            temp_r0 = (*(s32 (**)(s32, s32, s32))((s8 *)(arg0) + (0x6C)));
            (*(s32 *)((s8 *)(arg0) + (0x4C))) = temp_r3;
            if (temp_r0 != NULL) {
                temp_r0((*(s32 *)((s8 *)(arg0) + (0x70))), (*(s32 *)((s8 *)(arg0) + (0x74))), temp_r3);
            }
        }
        return 1;
    }
    return 0;
}
void fn_8004BD4C(s32 length, HVQM4DvdStream* stream)
{
    volatile HVQM4DvdStream* state = stream;

    fn_8004BDD0(stream);
    if (stream->result == 0) {
        if (length < 0) {
            stream->result = -1;
        } else if (length == state->readOffset - state->nextOffset) {
            if (lbl_80408388 != 0) {
                stream->result = -1;
            } else {
                state->nextOffset = state->readOffset;
                fn_8004B66C(stream);
            }
        }
    }
}
void fn_8004BDD0(void *arg0) {
    s32 (*temp_r0)(s32, s32, s32);
    s32 temp_r3;

    temp_r3 = DVDGetCommandBlockStatus(arg0);
    if (temp_r3 != (s32) (*(s32 *)((s8 *)(arg0) + (0x4C)))) {
        temp_r0 = (*(s32 (**)(s32, s32, s32))((s8 *)(arg0) + (0x6C)));
        (*(s32 *)((s8 *)(arg0) + (0x4C))) = temp_r3;
        if (temp_r0 != NULL) {
            temp_r0((*(s32 *)((s8 *)(arg0) + (0x70))), (*(s32 *)((s8 *)(arg0) + (0x74))), temp_r3);
        }
    }
}
void fn_8004BE2C(u8* src, u32* dst, u32 width, u32 height)
{
    u8* y0 = src;
    u8* u = y0 + width * height;
    u8* v = u + (width >> 1) * (height >> 1);
    u8* y1 = y0 + width;
    u32* out = dst;
    u32* out2 = dst + 4;
    u8* clamp = lbl_801BAE20;
    s16* tabR = lbl_801BA620;
    s16* tabGU = lbl_801BA820;
    s16* tabGV = lbl_801BAA20;
    s16* tabB = lbl_801BAC20;
    u32 y;

    for (y = 0; y < height; y += 2) {
        u32 x;
        for (x = 0; x < width; x += 4) {
            s32 r, g, b;
            u32 p0, p1;
            u32 uval, vval;

            vval = v[0];
            uval = u[0];
            r = tabR[vval] + 0x40;
            g = tabGU[uval] + tabGV[vval] + 0x40;
            b = tabB[uval] + 0x40;

            p1 = y0[1];
            p0 = y0[0];
            out[0] = 0xFF000000 | (clamp[p0 + r] << 16) | 0xFF00 | clamp[p1 + r];
            out[8] = (clamp[p0 + g] << 24) | (clamp[p0 + b] << 16) |
                     (clamp[p1 + g] << 8) | clamp[p1 + b];

            p1 = y1[1];
            p0 = y1[0];
            out[2] = 0xFF000000 | (clamp[p0 + r] << 16) | 0xFF00 | clamp[p1 + r];
            out[10] = (clamp[p0 + g] << 24) | (clamp[p0 + b] << 16) |
                      (clamp[p1 + g] << 8) | clamp[p1 + b];

            vval = v[1];
            uval = u[1];
            v += 2;
            u += 2;
            r = tabR[vval] + 0x40;
            g = tabGU[uval] + tabGV[vval] + 0x40;
            b = tabB[uval] + 0x40;

            p1 = y0[3];
            p0 = y0[2];
            y0 += 4;
            out[1] = 0xFF000000 | (clamp[p0 + r] << 16) | 0xFF00 | clamp[p1 + r];
            out[9] = (clamp[p0 + g] << 24) | (clamp[p0 + b] << 16) |
                     (clamp[p1 + g] << 8) | clamp[p1 + b];

            p1 = y1[3];
            p0 = y1[2];
            y1 += 4;
            out[3] = 0xFF000000 | (clamp[p0 + r] << 16) | 0xFF00 | clamp[p1 + r];
            out[11] = (clamp[p0 + g] << 24) | (clamp[p0 + b] << 16) |
                      (clamp[p1 + g] << 8) | clamp[p1 + b];

            out += 16;
        }
        {
            u32* tmp = out;
            out = out2;
            out2 = tmp;
        }
        y0 = y1;
        y1 += width;
    }
    DCFlushRange(dst, width * height * 4);
}

/* Retail .rodata of this range; fn_8004AF88 and fn_8004B2B0 (asm only) load the strings. */
static const char unk_80194C0C[] = "HVQM4 bufa alloc error !\n";
static const char unk_80194C28[] = "HVQM4 bufv alloc error !\n";
static const u32 unk_80194C44[1] __attribute__((section(".rodata"))) = { 0 };

extern s32 DVDCancel(void *);

s32 fn_8004B8F0(s32 arg0, s32 arg1, HVQM4DvdStream *arg2)
{
    u8 *dst = (u8 *)arg0;
    s32 total = 0;

    while (total < arg1) {
        s32 chunk = arg2->nextOffset - arg2->limitOffset;
        s32 rem = arg1 - total;
        s32 status;

        if (chunk > rem) {
            chunk = rem;
        }

        status = DVDGetCommandBlockStatus(arg2);
        if (status != arg2->driveStatus) {
            arg2->driveStatus = status;
            if (arg2->onStatusChange != NULL) {
                arg2->onStatusChange(arg2->callbackArg0, arg2->callbackArg1, status);
            }
        }

        if (arg2->result == 1) {
            fn_8004B66C(arg2);
        }
        if (arg2->result == -1) {
            return -1;
        }

        if (lbl_80408388 != 0) {
            DVDCancel(arg2);
            chunk = 0;
        }

        if (chunk > 0) {
            s32 nextTotal;
            if (dst == NULL) {
                u8 *pos = arg2->readPosition + chunk;
                u8 *end = arg2->readEnd;
                u8 *base = arg2->ringBuffer;
                if (pos >= end) {
                    pos = base + (pos - end);
                }
                arg2->readPosition = pos;
                nextTotal = total + chunk;
            } else {
                u8 *dstEnd = dst + chunk;
                u8 *src = arg2->readPosition;
                u8 *base = arg2->ringBuffer;
                u8 *end = arg2->readEnd;
                nextTotal = total + chunk;
                while (dst < dstEnd) {
                    *dst++ = *src++;
                    if (src == end) {
                        src = base;
                    }
                }
                arg2->readPosition = src;
            }
            total = nextTotal;
            arg2->limitOffset += chunk;
        }
    }

    if (arg2->result == 1) {
        fn_8004B66C(arg2);
    }
    if (arg2->result == -1) {
        return -1;
    } else {
        s32 status = DVDGetCommandBlockStatus(arg2);
        if (status != arg2->driveStatus) {
            arg2->driveStatus = status;
            if (arg2->onStatusChange != NULL) {
                arg2->onStatusChange(arg2->callbackArg0, arg2->callbackArg1, status);
            }
        }
    }
    return total;
}
