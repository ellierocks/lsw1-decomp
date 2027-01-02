#include "game/ai.h"
#include "numath/VuMath.h"

#include "lsw/aiscript.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"

extern s32 lbl_80408D08;
extern s32 lbl_80408D0C;
extern s32 lbl_80408D10;
extern s32 lbl_80408D14;
extern s32 lbl_80408D18;
extern s32 lbl_80408D1C;
extern s32 lbl_80408D20;
extern s32 lbl_80408D24;
extern s32 lbl_80408D38;
extern s32 lbl_80408D3C;
extern s32 lbl_80408D40;
extern s32 lbl_80408D44;
extern s32 lbl_80408D48;
extern s32 lbl_80408D4C;

extern s32 NuStrICmp(char*, char*);
extern void* memset(void*, ...);

extern f32 NuVecDist(void*, void*, void*);
extern f32 NuVecXZDist(void*, void*, void*);

extern void* fn_8008386C(char*, u8*);
extern void fn_8008F3D4(void*, char*);

extern f32 fn_8000CD08(void*, void*, void*);
extern f32 NuFsqrt(f32);
extern u8* AIPAthFindPathCnx(void*, void*, char*, char*, s32*);

void ResetAIMessageSys(void *);

struct aimovevec_s { f32 x, y, z; };
extern void AIMoveInstruction(void*,void*,f32,void*,s32,f32);

extern f32 fn_8000CDFC(void*,void*,void*);

extern void AISysCharacterSetPath(void*,void*);
extern void NuVecRotateY(void*,void*,s32);
extern void NuVecAdd(void*,void*,void*);
extern void NuVecNorm(void*,void*);
extern f32 lbl_80408CFC;

extern s32 fn_8000ABDC(f32, f32);

struct aiturnbits_s { u32 pad0:16; u32 value:1; u32 pad17:15; };
s32 NuAngAdd(s32, s32);
s32 NuAngSub(s32, s32);
extern f32 lbl_80408D54;
extern f32 lbl_80408D58;

struct aipointertable_s { u8 pad0[0xc]; void *entries[16]; };

f32 NuCosApprox(s32);
f32 NuSinApprox(s32);
void NuVecScale(void *, void *, f32);

f32 fn_8000ED40(f32);

struct aiprocessbits_s {
    u32 upper:17;
    u32 initialized:1;
    u32 mid:3;
    u32 transient:4;
    u32 lower:2;
    u32 source:2;
    u32 active:1;
    u32 bit1:1;
    u32 bit0:1;
};

struct aiprocessnode_s {
    u8 pad0[0x2a];
    u8 field2a;
    u8 pad2b[0x2d];
};

struct aiprocesspath_s {
    u8 pad0[0x18];
    u8 updated[0x40];
    u8 inside[0x20];
    struct aiprocessnode_s *nodes;
};

struct aiprocesspacket_s {
    u8 pad0[4];
    void *script;
    void *state;
    u8 padc[0x74];
    struct aimovevec_s destination;
    f32 stopping;
    struct aimovevec_s result;
    f32 step;
    s16 node;
    u8 pada2[4];
    u8 creature;
    u8 fielda7;
    u8 pada8[0x54];
    u8 *locator;
    u8 pad100[0xc];
    struct aiprocesspath_s *path;
    u8 *connection;
    u32 field114;
    u32 flags118;
    u8 pad11c[8];
    struct aimovevec_s position;
    u8 pad130[8];
    void *field138;
    u8 pad13c[0x60];
    u32 field19c;
    union {
        u32 flags;
        struct aiprocessbits_s bits;
    };
    u32 flags1a4;
    f32 radius;
    u32 field1ac;
    u32 field1b0;
    u8 pad1b4[0xc];
    f32 timeOffPath;
};

struct aiprocessowner_s {
    u8 pad0[0x6c];
    struct aimovevec_s position;
    u8 pad78[0x190];
    u32 flags208;
    u32 flags20c;
    u8 pad210[0x72];
    s16 field282;
};

extern void AIPathNodeUpdatePos(void *, struct aiprocesspath_s *, struct aiprocessnode_s *);
extern void AISysGetCharacterPathPos(void *, void *, void *, s32, s32);
void AIScriptSetState(u8 *process, u8 *script);
extern s32 AIScriptSetStateByName(void *, void *);
extern void AIScriptProcess(void *, void *, void *, void *, f32);
extern void AISysCharacterMovement(void *, void *, void *, s32);
extern f32 NuVecDot(void *, void *);
extern f32 NuFdiv(f32, f32);
extern void NuVecSub(void *, void *, void *);

extern s32 (*lbl_80408D30)(void *);
extern s32 lbl_80408D50;

extern s32 NuStrCmp(char *, char *);

struct aiscriptname_s { char unk0[0x18]; char *name; };
struct aiinterruptproc_s {
    char unk0[0x44];
    u8 priority;
    u8 id;
    char unk46[2];
    f32 value;
    struct aiscriptname_s *script;
};

struct aiwslot_s {
    char unk0[0x8];
    u8 id;
    char unk9[0x47];
    u32 busy : 1;
    u32 flag1 : 1;
    u32 flag2 : 1;
    u32 pending : 1;
    u32 rest : 28;
    char unk54[0xd4];
    f32 pos[3];
};
struct aiwentry_s {
    char unk0[0x30];
    struct aiwslot_s slots[16];
};

struct aiantinode_s {
    f32 pos[3];
    f32 radius;
    f32 minY;
    char unk14[4];
    f32 maxY;
    char unk1C[0x2c];
    u8 used;
    u8 flags;
    char unk4A[2];
};

struct aivec3_s { f32 x, y, z; };
extern struct aiantinode_s lbl_801BC3F8[16];
extern f32 lbl_80408CDC;

struct aiwalkitem_s {
    char unk0[0x2d];
    u8 active;
    char unk2E[2];
    u32 flag0 : 1;
    u32 marked : 1;
    u32 rest : 30;
};
struct aiwalklist_s {
    u32 unk0;
    char unk4[2];
    u8 count;
    char unk7[0x49];
    u32 flag0 : 1;
    u32 flag1 : 1;
    u32 reverse : 1;
    u32 enabled : 1;
    u32 marked : 1;
    u32 rest : 27;
    struct aiwalkitem_s items[1];
};
typedef s32 (*aiwalkfn_t)(struct aiwalklist_s *, struct aiwalkitem_s *, struct aiwalkitem_s *, u32);

struct aipathnode_s {
    char *name;
    u8 pad4[0x24];
    u8 count;
    u8 pad29[7];
    u8 **connections;
    u8 pad34[0x24];
};
struct aipath_s {
    u8 pad0[0x10];
    u8 count;
    u8 pad11[0x67];
    struct aipathnode_s *nodes;
};
struct aipathsys_s {
    u8 count;
    u8 pad1[7];
    struct aipath_s *active;
};
struct aisysroot_s {
    u8 pad0[0xc];
    struct aipathsys_s *paths;
};

static inline struct aipathnode_s *aiPathFindNode(struct aisysroot_s *sys, struct aipath_s *path, char *name)
{
    s32 i;
    if (!path) {
        if (sys && sys->paths && sys->paths->count) path = sys->paths->active;
    }
    if (path) {
        for (i = 0; i < path->count; i++) {
            if (path->nodes[i].name && NuStrICmp(path->nodes[i].name, name) == 0) return &path->nodes[i];
        }
    }
    return 0;
}

struct aiscxcnx_s {
    u8 nodes[2];
    u8 pad2[2];
    u32 flags[2];
    u8 padc[8];
    s16 rotation;
    u16 mask;
    u8 pad18[4];
    f32 dist;
};
struct aiscxnode_s {
    char *name;
    f32 pos[3];
    u8 pad10[0x48];
};
struct aiscxpath_s {
    u8 pad0[0x14];
    u8 routecount;
    u8 pad15[0x63];
    struct aiscxnode_s *nodes;
};
struct aiscxpacket_s {
    u8 pad0[0x50];
    void *owner;
    u8 pad54[0x53];
    u8 state;
    u8 pada8[0x64];
    struct aiscxpath_s *path;
    struct aiscxcnx_s *connection;
    u8 direction;
    u8 pad115[3];
    u32 flags;
    f32 dist;
    f32 width;
    u8 pad124[0x44];
    u16 available;
    u8 route;
    u8 next;
    u8 pad16c[0x40];
    u32 caps;
};
struct aiscxvec_s { f32 x, y, z; };

static inline void aiSysFindRoute(struct aiscxpacket_s *packet)
{
    s32 route, first;

    if (!packet->path->routecount) return;
    if (!(packet->connection->mask & packet->available)) return;
    first = packet->next;
    if (first < 0 || first >= packet->path->routecount) first = 0;
    route = first;
    do {
        if ((s32)((u64)(packet->connection->mask & packet->available) >> route) & 1) {
            packet->route = route;
            packet->next = route + 1;
            return;
        }
        route++;
        if (route >= packet->path->routecount) route = 0;
    } while (route != first);
}

struct aiffpathinfo_s { u32 w[6]; };
struct aiffrow_s {
    struct aiffpathinfo_s info;
    f32 pos[3];
    s32 yrot;
    u8 pad28[0xc];
};
struct aiffgroup_s {
    u8 pad0[6];
    u8 rowcount;
    u8 pad7;
    u8 across;
    u8 pad9[0x47];
    u32 flags;
    struct aiffrow_s rows[1];
    u8 pad88[0xa0];
    f32 spacing;
};
struct aiffmove_s {
    u32 mode : 3;
    u32 follow : 1;
    u32 pad : 28;
};
struct aiffpacket_s {
    u8 pad0[0xc0];
    f32 actionpos[3];
    u8 padcc[0x24];
    struct aiffgroup_s *group;
    u8 padf4;
    u8 column;
    u8 row;
    u8 padf7[0x79];
    f32 dest[3];
    f32 stopping;
    f32 param;
    struct aiffpathinfo_s info;
    f32 *look;
    union { u32 flags; struct aiffmove_s move; } m;
};
struct aiffvec_s { f32 x, y, z; };

static inline void aiFFMoveInstruction(struct aiffpacket_s *packet, struct aiffvec_s *destination, f32 stopping, struct aiffpathinfo_s *info, s32 mode, f32 param)
{
    struct aiffgroup_s *group = packet->group;
    if (group && (group->flags & 0x10000000)) {
        if (mode == 5) mode = 1;
    }
    if (destination) *(struct aiffvec_s *)packet->dest = *destination;
    if (info) packet->info = *info;
    packet->stopping = stopping;
    packet->m.move.mode = mode;
    packet->param = param;
}

struct aiupdcnx_s {
    u8 nodes[2];
    u8 pad2[2];
    u32 flags[2];
    u8 padc[8];
    s16 rotation;
    u16 mask;
    u8 pad18[4];
    f32 dist;
    u8 pad20[4];
    f32 maxdist;
};
struct aiupdnode_s {
    char *name;
    f32 pos[3];
    f32 radius;
    u8 pad14[4];
    f32 minh;
    f32 minoff;
    f32 maxh;
    f32 maxoff;
    u8 count;
    u8 pad29;
    u8 special;
    u8 flags;
    u8 pad2c[4];
    struct aiupdcnx_s **connections;
    u8 pad34[8];
    u8 handle[0xc];
    f32 spos[3];
    u8 pad54[4];
};
struct aiupdpath_s {
    u8 pad0[0x18];
    u8 updated[0x60];
    struct aiupdnode_s *nodes;
};
struct aiupdvec_s { f32 x, y, z; };
struct aiupdanim_s { u8 pad0[0x40]; f32 speed; u8 pad44[0xc]; s32 flags; };

extern s32 NuSpecialGetVisibility(void *);
extern void *NuSpecialGetDrawMtx(void *);
extern struct aiupdanim_s *NuSpecialGetInstAnim(void *);
extern void NuVecMtxTransform(void *, void *, void *);
extern f32 NuAtan2(f32, f32);

struct aire2vec_s { f32 x, y, z; };
struct aire2info_s { u32 w[6]; };
struct aire2object_s { u8 pad0[0x6c]; struct aire2vec_s position; };
struct aire2packet_s {
    u8 pad0[0x80];
    struct aire2vec_s dest;
    f32 stopping;
    u8 pad90[0x7c];
    struct aire2info_s info;
    struct aire2vec_s pathpos;
    u8 pad130[0x40];
    struct aire2vec_s fallback;
    u8 pad17c[4];
    f32 param;
};

struct aiinscnx_s { u8 nodes[2]; u8 pad2[0x12]; s16 rotation; };
struct aiinsnode_s { u8 pad0[4]; f32 pos[3]; u8 pad10[0x48]; };
struct aiinspath_s { u8 pad0[0x78]; struct aiinsnode_s *nodes; };
struct aiinsobject_s { u8 pad0[0x291]; u8 field291; };
struct aiinsflags_s { u32 pad0 : 5; u32 right : 1; u32 left : 1; u32 pad7 : 25; };
struct aiinspacket_s {
    u8 pad0[0x10c];
    struct aiinspath_s *path;
    u8 pad110[0x34];
    struct aiinscnx_s *cnx;
    struct aiinscnx_s *target;
    u8 right[0xc];
    u8 left[0xc];
    u8 pad164[6];
    u8 route;
    u8 pad16b[0x35];
    union { u32 flags; struct aiinsflags_s bits; } m;
};

int WithinConnection(aisys_s *system, NUVEC *position, AIPATH_s *path, AIPATHCNX_s *connection, int on_ground,
    AIPATHCNX_s *last, int way, int index, AIPATHINFO_s *place, unsigned char (*tested)[32], float radius);

extern u32 CalculateRightIntersection(struct aiinsobject_s *, struct aiinscnx_s *, struct aiinscnx_s *, s32, s32, struct aiinsnode_s *, struct aiinsnode_s *, struct aiinsnode_s *, void *);

struct aiinsvec_s { f32 x, y, z; };
struct aiinsobjrad_s { u8 pad0[0xbc]; f32 radius; };
struct aiinscnxd_s { u8 pad0[0x1c]; f32 dist; };
struct aiinsnoder_s { u8 pad0[4]; struct aiinsvec_s pos; f32 radius; };

extern f32 lbl_80408D5C;
extern s32 fn_8000AEC4(f32);
extern s32 NuMtlGet3dBuffer(void *, void *, void *, void *, f32 *, f32 *);

struct aigpcnx_s { u8 nodes[2]; };
struct aigpnode_s { u8 pad0[0x28]; u8 count; u8 pad29[7]; struct aigpcnx_s **connections; u8 pad34[0x24]; };
struct aigppath_s { u8 pad0[0x10]; u8 count; u8 pad11[0x67]; struct aigpnode_s *nodes; };
struct aigpinfo_s {
    struct aigppath_s *path;
    struct aigpcnx_s *cnx;
    u8 direction;
    u8 pad9[3];
    u32 next : 16;
    u32 onpath : 1;
    u32 pad : 15;
};
struct aigppathsys_s { u8 count; u8 pad1[7]; struct aigppath_s *active; };
struct aigpsys_s { u8 pad0[0xc]; struct aigppathsys_s *pathsys; };
struct aigcflags_s {
    u32 next : 16;
    u32 onpath : 1;
    u32 wasonpath : 1;
    u32 bit2 : 1;
    u32 bit3 : 1;
    u32 pad : 12;
};
struct aigcpacket_s {
    u8 pad0[0xa7];
    u8 state;
    u8 pada8[0x64];
    struct aigppath_s *path;
    struct aigpcnx_s *cnx;
    u8 direction;
    u8 pad115[3];
    struct aigcflags_s flags;
    u8 pad11c[0x1c];
    s32 target;
};
struct aigcobject_s {
    u8 pad0[0x6c];
    f32 pos[3];
    u8 pad78[0x194];
    u32 flags;
};
int AISysCharacterTestPathCnx(aisys_s *system, APIOBJECT_s *object, AIPACKET_s *packet, AIPATHCNX_s *connection,
    int end, float *best, unsigned char (*tested)[32]);

static inline void aiClearChecked(u8 *buf)
{
    memset(buf, 0, 0x1fe0);
}

struct aimvvec_s { f32 x, y, z; };
struct aimvobject_s { u8 pad0[0x6c]; struct aimvvec_s position; };
struct aimvpacket_s {
    u8 pad0[0x80];
    struct aimvvec_s dest;
    f32 stopping;
    u8 pad90[0x7c];
    void *path;
    void *cnx;
    u8 pad114[4];
    u32 pathflags;
    u8 pad11c[0x54];
    struct aimvvec_s fallback;
    f32 fallbackstop;
    f32 param;
    u8 pad184[0x1c];
    u32 flags;
    u32 flags2;
};
extern s32 (*lbl_80408DA0)(void *, struct aimvpacket_s *, struct aimvobject_s *);
extern s32 lbl_80408D68;
extern void fn_8008CF0C(void *, struct aimvpacket_s *, struct aimvobject_s *, s32);
extern void fn_8008DCE0(void *, struct aimvpacket_s *, struct aimvobject_s *, s32);
extern void AIWander(void *, struct aimvpacket_s *, struct aimvobject_s *, s32);

static inline void aiMoveAvoidingCamera(void *system, struct aimvpacket_s *packet, struct aimvobject_s *object, s32 checks)
{
    struct aimvvec_s saved;

    saved = packet->fallback;
    fn_8008CF0C(system, packet, object, checks);
    packet->fallback = saved;
}

void fn_8008E494(void *system, struct aire2packet_s *packet, struct aire2object_s *object, s32 checks);

static inline void aiRetreat(void *system, struct aimvpacket_s *packet, struct aimvobject_s *object, s32 checks)
{
    struct aimvvec_s diff;
    f32 distance;

    if (lbl_80408D68) {
        fn_8008E494(system, (struct aire2packet_s *)packet, (struct aire2object_s *)object, checks);
        return;
    }
    if (packet->pathflags & 0x8000) {
        distance = NuVecXZDist(&object->position, &packet->fallback, &diff);
        if (distance == 0.0f) {
            diff.x = packet->param;
            diff.y = 0.0f;
            diff.z = 0.0f;
        } else {
            NuVecScale(&diff, &diff, packet->param / distance);
        }
        NuVecAdd(&packet->dest, &object->position, &diff);
        packet->stopping = 0.0f;
        return;
    }
    fn_8008DCE0(system, packet, object, checks);
}

static inline void aiCircle(void *system, struct aimvpacket_s *packet, struct aimvobject_s *object, s32 checks)
{
    f32 radius;
    struct aimvvec_s diff;
    s32 angle;
    struct aimvvec_s circle;

    radius = packet->param < packet->fallbackstop ? packet->fallbackstop : packet->param;
    NuVecSub(&diff, &object->position, &packet->fallback);
    angle = fn_8000ABDC(diff.x, diff.z);
    diff.x = 0.0f;
    diff.z = radius;
    NuVecRotateY(&diff, &diff, angle);
    NuVecAdd(&circle, &packet->fallback, &diff);
    if (packet->flags & 0x400000) {
        angle = NuAngSub(angle, 0x4000);
    } else {
        angle = NuAngAdd(angle, 0x4000);
    }
    diff.x = 0.0f;
    diff.y = 0.0f;
    diff.z = 0.5f;
    NuVecRotateY(&diff, &diff, angle);
    NuVecAdd(&packet->dest, &circle, &diff);
    packet->flags |= 0x200000;
    packet->stopping = 0.0f;
}

struct aiwdvec_s { f32 x, y, z; };
struct aiwdcnx_s {
    u8 nodes[2];
    u8 pad2[2];
    s32 blocked[2];
    u8 padc[8];
    s16 rotation;
    u16 routemask;
};
struct aiwdnode_s {
    u8 pad0[4];
    struct aiwdvec_s position;
    f32 approachRadius;
    f32 radiusSquared;
    u8 pad18[0x10];
    u8 count;
    u8 pad29[7];
    struct aiwdcnx_s **connections;
    u8 pad34[0x22];
    u16 boundarymask;
};
struct aiwdpath_s {
    u8 pad0[0x78];
    struct aiwdnode_s *nodes;
    u8 pad7c[4];
    u8 **routeTable;
};
struct aiwdpacket_s {
    u8 pad0[0x80];
    struct aiwdvec_s dest;
    f32 stopping;
    u8 pad90[0x67];
    u8 targetdir;
    u8 padf8[8];
    struct aiwdvec_s terrain;
    struct aiwdpath_s *path;
    struct aiwdcnx_s *cnx;
    u8 direction;
    u8 pad115[0x1b];
    struct aiwdnode_s *goal;
    u8 pad134[8];
    struct aiwdcnx_s *target;
    u8 pad140[0xc];
    struct aiwdvec_s right;
    struct aiwdvec_s left;
    u8 pad164[6];
    u8 route;
    u8 pad16b[0x35];
    u32 flags;
};
struct aiwdobject_s {
    u8 pad0[0x6c];
    struct aiwdvec_s position;
    u8 pad78[0x44];
    f32 radius;
    u8 padc0[0x1d1];
    u8 field291;
};
extern u32 NuRandInt(void);

struct airtvec_s { f32 x, y, z; };
struct airtcnx_s {
    u8 nodes[2];
    u8 pad2[2];
    u32 blocked[2];
    u8 padc[0xa];
    u16 routemask;
    f32 distance;
};
struct airtnode_s {
    u8 pad0[4];
    struct airtvec_s position;
    u8 pad10[0x18];
    u8 count;
    u8 pad29[7];
    struct airtcnx_s **connections;
    u8 pad34[0x20];
    u16 membership;
    u16 boundary;
};
struct airtpath_s { u8 pad0[0x78]; struct airtnode_s *nodes; };
struct airtpacket_s {
    u8 pad0[0x80];
    struct airtvec_s dest;
    f32 stopping;
    u8 pad90[0x67];
    u8 targetdir;
    u8 padf8[8];
    struct airtvec_s terrain;
    struct airtpath_s *path;
    struct airtcnx_s *cnx;
    u8 direction;
    u8 pad115[7];
    f32 dist;
    u8 pad120[0x10];
    struct airtnode_s *goal;
    u8 pad134[8];
    struct airtcnx_s *target;
    u8 pad140[0xc];
    struct airtvec_s right;
    struct airtvec_s left;
    u8 pad164[6];
    u8 route;
    u8 pad16b[0x19];
    struct airtpath_s *fpath;
    struct airtcnx_s *fcnx;
    u8 pad18c[8];
    f32 fdist;
    u8 pad198[8];
    u32 flags;
};
struct airtobject_s {
    u8 pad0[0x6c];
    struct airtvec_s position;
    u8 pad78[0x44];
    f32 radius;
    u8 padc0[0x1d1];
    u8 field291;
};
extern f32 AIPathNodeDistanceToPathNode(struct airtpath_s *, s32, s32, s32, s32);

struct aidncnx_s {
    u8 nodes[2];
    u8 pad2[0x14];
    u16 routemask;
    f32 distance;
};
struct aidnnode_s {
    u8 pad0[0x2e];
    u8 cachenodes[2];
    struct aidncnx_s **connections;
    f32 cache[2];
    u8 pad3c[0x18];
    u16 membership;
    u8 pad56[2];
};
struct aidnroute_s {
    char *name;
    u8 *noderoutes;
    u8 pad8[4];
    u8 *exitnodes;
    u8 routecount;
    u8 exitcount;
    u8 pad12[2];
    u8 **routenodes;
    u8 pad18[0x10];
};
struct aidnpath_s {
    u8 pad0[0x78];
    struct aidnnode_s *nodes;
    u8 pad7c[4];
    u8 **matrix;
    struct aidnroute_s *routes;
};

extern void (*NuWarningProlog(char *file, s32 line))(char *fmt, ...);

struct airow_s {
    struct aiwdpath_s *path;
    struct aiwdcnx_s *connection;
    u8 direction;
    u8 pad9[7];
    f32 t;
    u8 pad14[4];
    struct aiffvec_s position;
    s32 rotation;
    struct aiwdcnx_s *next;
    u8 nextDirection;
    u8 pad2d[3];
    u32 flags;
};

struct airowpacket_s {
    u8 pad0[0xcc];
    struct aiwdpath_s *targetPath;
    struct aiwdcnx_s *targetCnx;
    u8 padd4[8];
    f32 targetT;
    u8 pade0[0x8a];
    u8 route;
};

struct airowobject_s {
    void *object;
    struct airowpacket_s *packet;
    u8 pad8[0x64];
    struct aiffvec_s position;
    u8 pad78[0x194];
    u32 flags;
    u8 pad210[0x7f];
    u8 field28f;
};

struct airowgroup_s {
    struct airowobject_s *leader;
    s16 rotationSpeed;
    u8 rowCount;
    u8 memberCount;
    u8 pad8[4];
    struct airowobject_s *members[17];
    union {
        u32 word;
        struct {
            u32 pad0 : 2;
            u32 reversed : 1;
            u32 pad3 : 29;
        } bits;
    } flags;
    struct airow_s rows[4];
    f32 radius;
};

extern f32 fn_8000BDD0(void *, void *, void *);

struct aimtdcnx_s {
    u8 nodes[2];
    u8 pad2[2];
    u32 blocked[2];
    u8 padc[0xa];
    u16 routemask;
    f32 distance;
};

struct aimtdnode_s {
    u8 pad0[4];
    struct airtvec_s position;
    u8 pad10[0x1a];
    u8 hasSpecial;
    u8 pad2b[0x29];
    u16 membership;
    u16 boundary;
};

struct aimtdpath_s {
    u8 pad0[0x14];
    u8 routeCount;
    u8 pad15[0x63];
    struct aimtdnode_s *nodes;
};

struct aimtdpacket_s {
    u8 pad0[0x80];
    struct airtvec_s dest;
    f32 stopping;
    u8 pad90[0x70];
    struct airtvec_s terrain;
    struct aimtdpath_s *path;
    struct aimtdcnx_s *cnx;
    u8 direction;
    u8 pad115[3];
    u32 pathflags;
    f32 dist;
    u8 pad120[0x10];
    struct aimtdnode_s *goal;
    u8 pad134[0x18];
    struct airtvec_s right;
    struct airtvec_s left;
    u8 pad164[4];
    u16 routeMask;
    u8 route;
    u8 nextRoute;
    u8 pad16c[4];
    struct airtvec_s fallback;
    f32 fallbackstop;
    f32 param;
    struct aimtdpath_s *fpath;
    struct aimtdcnx_s *fcnx;
    u8 pad18c[8];
    f32 fdist;
    u8 pad198[8];
    u32 flags;
    u32 flags2;
    u8 pad1a8[4];
    u32 capabilities;
    u32 frameState;
};

struct aimtdobject_s {
    u8 pad0[0x6c];
    struct airtvec_s position;
    u8 pad78[0x44];
    f32 radius;
    u8 padc0[0x1c2];
    s16 platformId;
    u8 pad284[0xd];
    u8 field291;
    u8 pad292[2];
    u16 flags294;
};

extern f32 lbl_80408D60;
extern f32 lbl_80408D64;
extern s32 (*lbl_80408D9C)(struct aimvpacket_s *, struct aimvobject_s *, s32);

void AISysCharacterSetPathCnx(struct aiscxpacket_s *packet, f32 *position, struct aiscxcnx_s *cnx, s32 direction);

#define FILE_NAME "../gameapi.legogc/ai/aisys/ngc_obj/../aisys.c"

extern unsigned char (*LevelCharacterTypeIDFn)(char *name) asm("lbl_80408D08");
extern void EdFileRead_(void *data, int size) asm("EdFileRead");
extern char EdFileReadChar_(void) asm("EdFileReadChar");
extern short EdFileReadShort_(void) asm("EdFileReadShort");
extern float EdFileReadFloat_(void) asm("EdFileReadFloat");
extern int NuSpecialFind_(NUGSCENE *scene, NUHSPECIAL *handle, char *name, int warn) asm("NuSpecialFind");
extern float default_path_heighttol asm("lbl_80408CDC");
extern int EdFileReadInt_(void) asm("EdFileReadInt");
extern ErrorFunction *NuErrorProlog_(char *file, int line) asm("NuErrorProlog");

static inline void *AISysBufferAlloc_(char **buffer, char **end, int size) {
    char *memory = 0;

    if (buffer && end) {
        if (*buffer + size < *end) {
            memory = (char *)(((unsigned int)*buffer + 15) & ~15);
            *buffer = memory + size;
        } else {
            NuErrorProlog_(FILE_NAME, 0x3BD)("AISysBufferAlloc: Level buffer not big enough!!!!!!!!!!!!");
        }
    } else {
        NuErrorProlog_(FILE_NAME, 0x3C1)("AISysBufferAlloc: No buffer!!!!!");
    }
    return memory;
}

AIPATHSYS_s *AIPathSysLoad(int version, void *scene, char **buffer, char **end) {
    char text[0x100];
    AIPATHSYS_s *paths = 0;
    AIPATH_s *path;
    AIPATHCNX_s *connection;
    AIPATHNODE_s *node;
    AIPATHWAY_s *way;
    int count;
    int length;
    int kinds;
    int bit;
    int i;
    int j;
    int k;

    count = EdFileReadInt_();
    if (count) {
        paths = (AIPATHSYS_s *)AISysBufferAlloc_(buffer, end, sizeof(AIPATHSYS_s));
        if (paths) {
            paths->count = count;
            paths->all = (AIPATH_s **)AISysBufferAlloc_(buffer, end, paths->count * sizeof(AIPATH_s *));
            for (i = 0; i < paths->count; i++) {
                paths->all[i] = (AIPATH_s *)AISysBufferAlloc_(buffer, end, sizeof(AIPATH_s));
                path = paths->all[i];
                EdFileRead_(path->name, 16);
                path->node_count = EdFileReadChar_();
                path->flags = EdFileReadChar_();
                if (version == 1) {
                    path->connection_count = EdFileReadChar_();
                } else {
                    path->connection_count = EdFileReadShort_();
                }

                if (path->connection_count) {
                    path->connections = (AIPATHCNX_s *)AISysBufferAlloc_(buffer, end,
                        path->connection_count * sizeof(AIPATHCNX_s));
                    for (j = 0; j < path->connection_count; j++) {
                        connection = &path->connections[j];
                        connection->ends[0] = EdFileReadChar_();
                        connection->ends[1] = EdFileReadChar_();
                        if (version > 11) {
                            connection->flags[0] = EdFileReadInt_();
                            connection->flags[1] = EdFileReadInt_();
                        } else if (version > 8) {
                            connection->flags[0] = EdFileReadShort_();
                            connection->flags[1] = EdFileReadShort_();
                        } else {
                            connection->flags[0] = EdFileReadChar_();
                            connection->flags[1] = EdFileReadChar_();
                        }
                        connection->start_flags[0] = connection->flags[0];
                        connection->start_flags[1] = connection->flags[1];
                        connection->yaw = EdFileReadShort_();
                        connection->ways = EdFileReadShort_();
                        connection->route_length = EdFileReadFloat_();
                        connection->length = EdFileReadFloat_();
                    }
                }
                if (version == 1) {
                    EdFileReadChar_();
                }

                if (path->node_count) {
                    path->nodes = (AIPATHNODE_s *)AISysBufferAlloc_(buffer, end,
                        path->node_count * sizeof(AIPATHNODE_s));
                    for (j = 0; j < path->node_count; j++) {
                        node = &path->nodes[j];
                        length = EdFileReadInt_();
                        if (length) {
                            node->name = AISysBufferAlloc_(buffer, end, length + 1);
                            EdFileRead_(node->name, length);
                        }
                        node->position.x = EdFileReadFloat_();
                        node->position.y = EdFileReadFloat_();
                        node->position.z = EdFileReadFloat_();
                        node->radius = EdFileReadFloat_();
                        node->radius_squared = node->radius * node->radius;
                        if (version > 7) {
                            node->low = EdFileReadFloat_();
                            node->high = EdFileReadFloat_();
                        } else {
                            node->low = node->position.y - default_path_heighttol;
                            node->high = node->position.y + default_path_heighttol;
                        }
                        node->low_offset = node->low - node->position.y;
                        node->high_offset = node->high - node->position.y;
                        node->connection_count = EdFileReadChar_();
                        node->unused29 = EdFileReadChar_();
                        EdFileReadChar_();
                        node->flags = EdFileReadChar_();
                        node->level_connection = EdFileReadShort_();
                        EdFileReadChar_();
                        length = EdFileReadChar_();

                        if (length) {
                            EdFileRead_(text, length);
                            if (NuSpecialFind_(scene, &node->special, text, 1)) {
                                node->has_special = 1;
                            } else {
                                node->has_special = 0;
                            }
                            node->special_offset.x = EdFileReadFloat_();
                            node->special_offset.y = EdFileReadFloat_();
                            node->special_offset.z = EdFileReadFloat_();
                        }
                        if (path->connections && node->connection_count) {
                            node->connections = (AIPATHCNX_s **)AISysBufferAlloc_(buffer, end,
                                node->connection_count * sizeof(AIPATHCNX_s *));
                            for (k = 0; k < node->connection_count; k++) {
                                length = EdFileReadShort_();
                                node->connections[k] = &path->connections[length];
                            }
                            if (node->connection_count & 1) {
                                EdFileReadShort_();
                            }
                        }
                        if (version >= 5) {
                            node->ways = EdFileReadShort_();
                            node->way_junctions = EdFileReadShort_();
                        }
                        node->last_to[0] = 0xFF;
                        node->last_to[1] = 0xFF;
                    }
                }

                path->table = (unsigned char **)AISysBufferAlloc_(buffer, end,
                    path->node_count * sizeof(unsigned char *));
                for (j = 0; j < path->node_count; j++) {
                    path->table[j] = (unsigned char *)AISysBufferAlloc_(buffer, end, path->node_count);
                    EdFileRead_(path->table[j], path->node_count);
                }

                if (version >= 5) {
                    path->way_count = EdFileReadChar_();
                    if (path->way_count) {
                        path->ways = (AIPATHWAY_s *)AISysBufferAlloc_(buffer, end,
                            path->way_count * sizeof(AIPATHWAY_s));
                        for (j = 0; j < path->way_count; j++) {
                            way = &path->ways[j];
                            length = EdFileReadChar_();
                            if (length) {
                                way->name = AISysBufferAlloc_(buffer, end, length);
                                EdFileRead_(way->name, length);
                                way->node_count = EdFileReadChar_();
                                way->exit_count = EdFileReadChar_();
                                EdFileReadChar_();
                                EdFileReadChar_();
                                if (path->node_count && way->node_count) {
                                    way->places = (unsigned char *)AISysBufferAlloc_(buffer, end, path->node_count);
                                    EdFileRead_(way->places, path->node_count);
                                    way->nodes = (unsigned char *)AISysBufferAlloc_(buffer, end, way->node_count);
                                    EdFileRead_(way->nodes, way->node_count);
                                    way->table = (unsigned char **)AISysBufferAlloc_(buffer, end,
                                        way->node_count * sizeof(unsigned char *));
                                    for (k = 0; k < way->node_count; k++) {
                                        way->table[k] = (unsigned char *)AISysBufferAlloc_(buffer, end,
                                            way->node_count);
                                        EdFileRead_(way->table[k], way->node_count);
                                    }
                                    if (way->exit_count) {
                                        way->exits = (unsigned char *)AISysBufferAlloc_(buffer, end, way->exit_count);
                                        EdFileRead_(way->exits, way->exit_count);
                                    }
                                }
                            }

                            kinds = EdFileReadChar_();
                            for (k = 0; k < kinds; k++) {
                                length = EdFileReadChar_();
                                EdFileRead_(text, length);

                                if (LevelCharacterTypeIDFn) {
                                    bit = LevelCharacterTypeIDFn(text);
                                    if (bit >= 0) {
                                        if (bit < 64) {
                                            way->characters |= (uint64)1 << bit;
                                            way->unused20 |= (uint64)1 << bit;
                                        } else {
                                            way->characters = -1L;
                                            way->unused20 |= (int64)-1 << 63;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return paths;
}

void AddToAIGroup(void *arg0, void *arg1)
{
    f32 temp_f0;
    f32 temp_f7;
    s32 temp_r9;
    s32 var_r7;
    u32 temp_r10;
    u8 temp_r11;
    u8 temp_r9_2;

    if ((arg0 != NULL) && (arg1 != NULL)) {
        temp_r11 = (*(u8 *)((s8 *)(arg0) + (7)));
        if (temp_r11 <= 0xFU) {
            temp_r10 = (*(u8 *)((s8 *)(arg0) + (8)));
            temp_r9 = temp_r11 + 1;
            var_r7 = temp_r9 / (s32) temp_r10;
            if (temp_r9 != (s32) (var_r7 * temp_r10)) {
                var_r7 += 1;
            }
            if (var_r7 <= 4) {
                if ((s32) temp_r11 == 0) {
                    temp_f7 = (*(f32 *)((s8 *)(arg0) + (0x128)));
                    (*(void **)((s8 *)(arg0) + (0))) = arg1;
                    if (temp_f7 > 0.0f) {
                        temp_f0 = temp_f7 * ((f32) (f64) temp_r10 - 1.0f) * 0.5f;
                        (*(f32 *)((s8 *)(arg0) + (0x124))) = temp_f0;
                        (*(s16 *)((s8 *)(arg0) + (4))) = (s16) (((*(f32 *)((s8 *)(arg0) + (0x130))) / (temp_f0 * 6e+01f)) * 10430.378f);
                    } else {
                        (*(f32 *)((s8 *)(arg0) + (0x124))) = (f32) 0.0f;
                        (*(s16 *)((s8 *)(arg0) + (4))) = 0x64;
                    }
                }
                (*(s8 *)((s8 *)(arg0) + (6))) = (s8) var_r7;
                (*(void **)((s8 *)((*(void **)((s8 *)(arg1) + (4)))) + (0xF0))) = arg0;
                (*(u8 *)((s8 *)((*(void **)((s8 *)(arg1) + (4)))) + (0xF4))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
                (*(s8 *)((s8 *)((*(void **)((s8 *)(arg1) + (4)))) + (0xF6))) = (s8) ((u8) (*(u8 *)((s8 *)(arg0) + (7))) / (u8) (*(u8 *)((s8 *)(arg0) + (8))));
                (*(s8 *)((s8 *)((*(void **)((s8 *)(arg1) + (4)))) + (0xF5))) = (s8) ((*(u8 *)((s8 *)(arg0) + (7))) % (*(u8 *)((s8 *)(arg0) + (8))));
                ((struct aipointertable_s *)arg0)->entries[(*(u8 *)((u8 *)arg0 + 7))++] = arg1;
            }
        }
    }
}

/* Retail pool retained from unreconstructed or stripped definitions. */
extern char *strcpy(char *, const char *);
extern void AIScriptLoadScriptTxt(char *, u32 *, u32 *, void *);
extern s32 NuSpecialFind(void *, void *, char *, s32);
extern s32 EdFileOpen(char *, s32);
extern s32 EdFileClose(void);
extern f32 EdFileReadFloat(void);
extern s32 EdFileReadInt(void);
extern s16 EdFileReadShort(void);
extern s8 EdFileReadChar(void);
extern void fn_8006F7E0(s32);
extern void EdFileRead(void *, s32);
extern void fn_8006F8A8();
AIPATHSYS_s *AIPathSysLoad(int version, void *scene, char **buffer, char **end);

extern int sprintf(char *, const char *, ...);
extern u32 strlen(const char *);

extern u8 lbl_80408CE0;
extern u8 lbl_80408CE1;
extern u8 lbl_80408CE2;
extern f32 lbl_80408CE4;
extern f32 lbl_80408CE8;
extern f32 lbl_80408CF8;
extern s32 (*lbl_80408D34)(void *, s32, void *, u32 *, u32 *);

struct ai_loc_s {
    char name[16];      /* 0x00 */
    f32 pos[3];         /* 0x10 */
    f32 size[3];        /* 0x1C */
    u16 rot;            /* 0x28 */
    u8 pad2A[0x0E];     /* 0x2A..0x37 */
};                      /* 0x38 */

struct ai_cnx_s { u8 pad[0x28]; };
struct ai_mesh_s {
    u8 pad0[0x7C];
    struct ai_cnx_s *cnx;
};

struct ai_net_s {
    u8 pad0[4];
    struct ai_mesh_s **meshes;
    struct ai_mesh_s *curMesh;
};

struct ai_gizmo_s {
    char name[16];      /* 0x00 */
    f32 pos[3];         /* 0x10 */
    s32 rot;            /* 0x1C */
    struct ai_mesh_s *mesh; /* 0x20 */
    void *cnx;          /* 0x24 */
    u8 dir;             /* 0x28 */
    u8 pad29[7];        /* 0x29 */
    f32 f30;            /* 0x30 */
    f32 f34;            /* 0x34 */
    s32 f38;            /* 0x38 */
};                      /* 0x3C */

struct ai_char_s {
    char name[16];      /* 0x00 */
    u8 pad10[16];       /* 0x10 */
    char script[16];    /* 0x20 */
    f32 pos[3];         /* 0x30 */
    s32 rot;            /* 0x3C */
    struct ai_mesh_s *mesh; /* 0x40 */
    void *cnx;          /* 0x44 */
    u8 dir;             /* 0x48 */
    u8 pad49[0x0F];     /* 0x49 */
    s32 f58;            /* 0x58 */
    u8 pad5C;           /* 0x5C */
    u8 typeId;          /* 0x5D */
    u8 f5E;             /* 0x5E */
    u8 f5F;             /* 0x5F */
    s32 f60;            /* 0x60 */
    f32 f64;            /* 0x64 */
    f32 f68;            /* 0x68 */
    f32 f6C;            /* 0x6C */
    f32 f70;            /* 0x70 */
    f32 f74;            /* 0x74 */
    f32 f78;            /* 0x78 */
    struct ai_loc_s *f7C;   /* 0x7C */
    struct ai_loc_s *f80;   /* 0x80 */
    struct ai_gizmo_s *f84; /* 0x84 */
    u8 f88;             /* 0x88 */
    u8 f89;             /* 0x89 */
    u8 f8A;             /* 0x8A */
    u8 f8B;             /* 0x8B */
    f32 f8C;            /* 0x8C */
    f32 f90;            /* 0x90 */
    f32 f94;            /* 0x94 */
    f32 f98;            /* 0x98 */
    f32 f9C;            /* 0x9C */
    f32 fA0;            /* 0xA0 */
    f32 fA4;            /* 0xA4 */
};                      /* 0xA8 */

struct ai_obs_s {
    f32 pos[3];         /* 0x00 */
    f32 r0;             /* 0x0C */
    f32 y0;             /* 0x10 */
    f32 dy0;            /* 0x14 */
    f32 y1;             /* 0x18 */
    f32 dy1;            /* 0x1C */
    u8 special[0x0C];   /* 0x20 */
    f32 off[3];         /* 0x2C */
    s32 f38;            /* 0x38 */
    s32 f3C;            /* 0x3C */
    f32 f40;            /* 0x40 */
    f32 f44;            /* 0x44 */
    s8 f48;             /* 0x48 */
    u8 f49;             /* 0x49 */
    u8 f4A;             /* 0x4A */
    s8 f4B;             /* 0x4B */
};                      /* 0x4C */

struct ai_sys_s {
    void *buf;              /* 0x0000 */
    u32 bufEnd;             /* 0x0004 */
    s32 bufSize;            /* 0x0008 */
    struct ai_net_s *net;   /* 0x000C */
    s32 charCount;          /* 0x0010 */
    struct ai_char_s *chars;/* 0x0014 */
    u8 pad18[8];            /* 0x0018 */
    s32 gizmoCount;         /* 0x0020 */
    struct ai_gizmo_s *gizmos; /* 0x0024 */
    s32 locCount;           /* 0x0028 */
    struct ai_loc_s *locs;  /* 0x002C */
    u8 pad30[0x1340];       /* 0x0030 */
    s32 obsCount;           /* 0x1370 */
    struct ai_obs_s *obs;   /* 0x1374 */
    u8 pad1378[0x10];       /* 0x1378 */
    void *scene;            /* 0x1388 */
};                          /* 0x138C */

static inline void *AISysAlloc(u32 *current, u32 *end, u32 size)
{
    u32 result = 0;
    if (current && end) {
        if (*current + size < *end) {
            result = (*current + 15) & ~15;
            *current = result + size;
        } else {
            NuErrorProlog((char *)"../gameapi.legogc/ai/aisys/ngc_obj/../aisys.c",
                0x3BD)((char *)"AISysBufferAlloc: Level buffer not big enough!!!!!!!!!!!!");
        }
    } else {
        NuErrorProlog((char *)"../gameapi.legogc/ai/aisys/ngc_obj/../aisys.c",
            0x3C1)((char *)"AISysBufferAlloc: No buffer!!!!!");
    }
    return (void *)result;
}

void *fn_80086A04(u32 *arg0, u32 *arg1, s32 arg2, void *arg3, char *arg4, char *arg5, char *arg6)
{
    char typeName[0x20];
    char refName[0x10];
    char fname[0x80];
    char dir[0x80];
    char sname[0x100];
    u32 cur;
    struct ai_sys_s *sys;
    s32 i;
    u16 cnxIdx;
    struct ai_loc_s *loc;

    fn_8006F8A8(1);
    sprintf(fname, "levels\\%s\\%s\\%s.ai2", arg4, arg6, arg5);
    sys = (struct ai_sys_s *)AISysAlloc(arg0, arg1, sizeof(struct ai_sys_s));
    if (sys != NULL) {
        memset(sys, 0, sizeof(struct ai_sys_s));
        sys->bufSize = arg2;
        sys->buf = AISysAlloc(arg0, arg1, arg2);
        sys->bufEnd = *arg0;
        ((void *(*)(void *, s32, u32))memset)(sys->buf, 0, arg2);
        cur = (u32)sys->buf;
        fn_8006F7E0(1);
        if (EdFileOpen(fname, 0) != 0) {
            s32 ver = EdFileReadInt();
            sys->scene = arg3;
            sys->net = (struct ai_net_s *)AIPathSysLoad(ver, arg3, &cur, &sys->bufEnd);
            if (ver > 3) {
                sys->locCount = EdFileReadInt();
                if (sys->locCount != 0) {
                    sys->locs = (struct ai_loc_s *)AISysAlloc(&cur, &sys->bufEnd, sys->locCount * sizeof(struct ai_loc_s));
                    for (i = 0; i < sys->locCount; i++) {
                        loc = &sys->locs[i];
                        EdFileRead(loc->name, 0x10);
                        loc->pos[0] = EdFileReadFloat();
                        loc->pos[1] = EdFileReadFloat();
                        loc->pos[2] = EdFileReadFloat();
                        loc->size[0] = EdFileReadFloat();
                        loc->size[1] = EdFileReadFloat();
                        loc->size[2] = EdFileReadFloat();
                        loc->rot = EdFileReadShort();
                        EdFileReadChar();
                        EdFileReadChar();
                    }
                }
            }
            if (sys->net != NULL) {
                if (ver > 5) {
                    sys->gizmoCount = EdFileReadInt();
                    if (sys->gizmoCount != 0) {
                            sys->gizmos = (struct ai_gizmo_s *)AISysAlloc(&cur, &sys->bufEnd, sys->gizmoCount * sizeof(struct ai_gizmo_s));
                        for (i = 0; i < sys->gizmoCount; i++) {
                            struct ai_gizmo_s *g = &sys->gizmos[i];
                            u8 meshIdx;
                            EdFileRead(g->name, 0x10);
                            g->pos[0] = EdFileReadFloat();
                            g->pos[1] = EdFileReadFloat();
                            g->pos[2] = EdFileReadFloat();
                            g->rot = EdFileReadShort();
                            meshIdx = EdFileReadChar();
                            g->mesh = sys->net->meshes[meshIdx];
                            g->dir = EdFileReadChar();
                            cnxIdx = EdFileReadShort();
                            g->cnx = &g->mesh->cnx[cnxIdx];
                            g->f30 = EdFileReadFloat();
                            g->f34 = EdFileReadFloat();
                            if (ver > 0xE) {
                                g->f38 = EdFileReadInt();
                            }
                        }
                    }
                }
                sys->charCount = EdFileReadInt();
                if (sys->charCount != 0) {
                    sys->chars = (struct ai_char_s *)AISysAlloc(&cur, &sys->bufEnd, sys->charCount * sizeof(struct ai_char_s));
                    for (i = 0; i < sys->charCount; i++) {
                        struct ai_char_s *ch = &sys->chars[i];
                        u8 meshIdx;
                        EdFileRead(ch->name, 0x10);
                        EdFileRead(ch->script, 0x10);
                        if (strlen(ch->script) == 0) {
                            strcpy(ch->script, "default");
                        }
                        if (ver > 0xD) {
                            EdFileRead(typeName, 0x20);
                        } else {
                            EdFileRead(typeName, 0x10);
                        }
                        if ((u8 (*)(char *))lbl_80408D14 != NULL) {
                            ch->typeId = ((u8 (*)(char *))lbl_80408D14)(typeName);
                        }
                        ch->pos[0] = EdFileReadFloat();
                        ch->pos[1] = EdFileReadFloat();
                        ch->pos[2] = EdFileReadFloat();
                        ch->rot = EdFileReadShort();
                        ch->f5E = EdFileReadChar();
                        ch->f5F = EdFileReadChar();
                        ch->f60 = EdFileReadInt();
                        ch->f64 = EdFileReadFloat();
                        ch->f68 = EdFileReadFloat();
                        ch->f58 = EdFileReadInt();
                        meshIdx = EdFileReadChar();
                        ch->mesh = sys->net->meshes[meshIdx];
                        ch->dir = EdFileReadChar();
                        cnxIdx = EdFileReadShort();
                        ch->cnx = &ch->mesh->cnx[cnxIdx];
                        if (ver > 2) {
                            ch->f6C = EdFileReadFloat();
                            ch->f70 = EdFileReadFloat();
                            ch->f74 = EdFileReadFloat();
                            ch->f78 = EdFileReadFloat();
                        }
                        if (ver > 3 && EdFileReadInt() != 0) {
                            s32 j;
                            EdFileRead(refName, 0x10);
                            for (j = 0; j < sys->locCount; j++) {
                                loc = &sys->locs[j];
                                if (NuStrICmp(refName, loc->name) == 0) {
                                    ch->f80 = loc;
                                    break;
                                }
                            }
                        }
                        if (ver > 5 && EdFileReadInt() != 0) {
                            s32 j;
                            EdFileRead(refName, 0x10);
                            for (j = 0; j < sys->gizmoCount; j++) {
                                struct ai_gizmo_s *g = &sys->gizmos[j];
                                if (NuStrICmp(refName, g->name) == 0) {
                                    ch->f84 = g;
                                    break;
                                }
                            }
                        }
                        if (ver > 7) {
                            ch->f88 = EdFileReadChar();
                            ch->f89 = EdFileReadChar();
                            ch->f8A = EdFileReadChar();
                            ch->f8B = EdFileReadChar();
                            ch->f8C = EdFileReadFloat();
                            ch->f90 = EdFileReadFloat();
                        } else {
                            ch->f88 = lbl_80408CE0;
                            ch->f89 = lbl_80408CE1;
                            ch->f8A = lbl_80408CE2;
                            ch->f8C = lbl_80408CE4;
                            ch->f90 = lbl_80408CE8;
                        }
                        if (ver > 9) {
                            ch->f94 = EdFileReadFloat();
                        } else {
                            ch->f94 = lbl_80408CF8;
                        }
                        if (ch->f8B == 1) {
                            s32 j;
                            EdFileRead(refName, 0x10);
                            for (j = 0; j < sys->locCount; j++) {
                                loc = &sys->locs[j];
                                if (NuStrICmp(refName, loc->name) == 0) {
                                    ch->f7C = loc;
                                    break;
                                }
                            }
                        }
                        if (ver > 0xA) {
                            ch->f98 = EdFileReadFloat();
                            ch->f9C = EdFileReadFloat();
                            ch->fA0 = EdFileReadFloat();
                            ch->fA4 = EdFileReadFloat();
                            EdFileReadInt();
                        } else {
                            if ((f32 (*)(u8))lbl_80408D3C != NULL) {
                                ch->f98 = ((f32 (*)(u8))lbl_80408D3C)(ch->typeId);
                            } else {
                                ch->f98 = 1.0f;
                            }
                            if ((f32 (*)(u8))lbl_80408D40 != NULL) {
                                ch->f9C = ((f32 (*)(u8))lbl_80408D40)(ch->typeId);
                            } else {
                                ch->f9C = 1.0f;
                            }
                            if ((f32 (*)(u8))lbl_80408D44 != NULL) {
                                ch->fA0 = ((f32 (*)(u8))lbl_80408D44)(ch->typeId);
                            } else {
                                ch->fA0 = 1.0f;
                            }
                            if ((f32 (*)(u8))lbl_80408D48 != NULL) {
                                ch->fA4 = ((f32 (*)(u8))lbl_80408D48)(ch->typeId);
                            } else {
                                ch->fA4 = 1.0f;
                            }
                        }
                    }
                }
                if (ver > 0xC) {
                    sys->obsCount = EdFileReadInt();
                    if (sys->obsCount != 0) {
                            sys->obs = (struct ai_obs_s *)AISysAlloc(&cur, &sys->bufEnd, sys->obsCount * sizeof(struct ai_obs_s));
                        for (i = 0; i < sys->obsCount; i++) {
                            struct ai_obs_s *o = &sys->obs[i];
                            s8 slen;
                            o->f48 = 1;
                            o->pos[0] = EdFileReadFloat();
                            o->pos[1] = EdFileReadFloat();
                            o->pos[2] = EdFileReadFloat();
                            o->r0 = EdFileReadFloat(); o->f40 = o->r0; o->f44 = o->r0;
                            o->y0 = EdFileReadFloat();
                            o->y1 = EdFileReadFloat();
                            o->dy1 = o->y1 - o->pos[1];
                            o->dy0 = o->y0 - o->pos[1];
                            if (ver > 0xE) {
                                o->f38 = EdFileReadInt();
                                o->f40 = EdFileReadFloat();
                                o->f44 = EdFileReadFloat();
                                o->f4A = EdFileReadChar();
                                EdFileReadChar();
                                EdFileReadChar();
                            } else {
                                EdFileReadChar();
                                EdFileReadChar();
                                EdFileReadChar();
                            }
                            o->f49 = EdFileReadChar();
                            slen = EdFileReadChar();
                            if (slen != 0) {
                                EdFileRead(sname, slen);
                                if (NuSpecialFind(arg3, o->special, sname, 1) != 0) {
                                    o->f4B = 1;
                                } else {
                                    o->f4B = 0;
                                }
                                o->off[0] = EdFileReadFloat();
                                o->off[1] = EdFileReadFloat();
                                o->off[2] = EdFileReadFloat();
                                if (ver > 0xE) {
                                    o->f3C = EdFileReadInt();
                                }
                            }
                        }
                    }
                }
                if (ver > 6 && lbl_80408D34 != NULL) {
                    lbl_80408D34(sys, ver, arg3, arg0, arg1);
                }
            }
            EdFileClose();
        }
        sprintf(dir, "levels\\%s\\%s", arg4, arg6);
        AIScriptLoadScriptTxt(dir, arg0, arg1, sys);
        if (sys != NULL && sys->net != NULL) {
            struct ai_mesh_s *m = sys->net->meshes[0];
            if (m != NULL && m != sys->net->curMesh) {
                sys->net->curMesh = m;
            }
        }
    }
    fn_8006F8A8(0);
    return sys;
}

extern float NuAtan2_(float y, float x) asm("NuAtan2");
extern NUANG NuAngAdd_(NUANG a, NUANG b) asm("NuAngAdd");
extern void NuVecAdd_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecAdd");
extern void NuVecScale_(NUVEC *out, NUVEC *v, float scale) asm("NuVecScale");
extern float NuVecNorm_(NUVEC *out, NUVEC *v) asm("NuVecNorm");
extern void NuVecSub_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecSub");
extern NUANG NuAtan2D(float y, float x) asm("fn_8000ABDC");
extern void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
extern void NuVecMtxTransform_(NUVEC *out, NUVEC *v, NUMTX *m) asm("NuVecMtxTransform");
extern NUMTX *NuSpecialGetDrawMtx_(NUHSPECIAL *handle) asm("NuSpecialGetDrawMtx");
extern int NuSpecialGetVisibility_(NUHSPECIAL *handle) asm("NuSpecialGetVisibility");
extern AIFINDALTERNATIVE *FindAlternativeSpecialObjectFn asm("lbl_80408D4C");
extern AIANTINODE_s dynamic_antinodes[16] asm("lbl_801BC3F8");

void AISysProcess(aisys_s *system, APIOBJECT_s *player, APIOBJECT_s *other) {
    NUVEC turned;
    NUVEC forward = {0.0f, 0.0f, 1.0f};
    NUVEC along;
    NUVEC aside;
    NUVEC offset;
    AIANTINODE_s *antinode;
    AILOCATOR_s *locator;
    AIPATHNODE_s *from;
    AIPATHNODE_s *to;
    AIGROUP_s *group;
    void *matrix;
    float radius;
    float x;
    int i;

    if (system) {
        system->players[0] = player;
        system->players[1] = other;

        for (i = 0; i < system->antinode_count + 16; i++) {
            if (i < system->antinode_count) {
                antinode = &system->antinodes[i];
            } else {
                antinode = &dynamic_antinodes[i - system->antinode_count];
            }

            if (antinode->has_special) {
                if (FindAlternativeSpecialObjectFn && !NuSpecialGetVisibility_(&antinode->special)) {
                    FindAlternativeSpecialObjectFn(system, &antinode->special);
                }
                if (NuSpecialGetVisibility_(&antinode->special)) {
                    matrix = NuSpecialGetDrawMtx_(&antinode->special);
                    NuVecMtxTransform_(&antinode->position, &antinode->special_offset, matrix);
                    antinode->low = antinode->position.y + antinode->low_offset;
                    antinode->high = antinode->position.y + antinode->high_offset;
                    if (antinode->shape != ANTINODE_CIRCLE) {
                        NuVecMtxRotate(&turned, &forward, matrix);
                        antinode->yaw = NuAtan2D(turned.x, turned.z);
                        antinode->yaw = NuAngAdd_(antinode->yaw, antinode->yaw_offset);
                    }
                }
            }
        }

        for (i = 0, locator = system->locators; i < system->locator_count; i++, locator++) {
            if (locator->place.path->nodes[locator->place.connection->ends[0]].flags & NODEFLAG_MOVES
                || locator->place.path->nodes[locator->place.connection->ends[1]].flags & NODEFLAG_MOVES) {
                from = &locator->place.path->nodes[locator->place.connection->ends[0]];
                to = &locator->place.path->nodes[locator->place.connection->ends[1]];
                NuVecSub_(&along, &to->position, &from->position);
                NuVecNorm_(&aside, &along);
                if (locator->place.along > 1.0f) {
                    radius = to->radius;
                } else if (locator->place.along < 0.0f) {
                    radius = from->radius;
                } else {
                    radius = to->radius * locator->place.along + from->radius * (1.0f - locator->place.along);
                }
                x = aside.x;
                aside.x = aside.z * radius;
                aside.z = -x * radius;
                locator->position = from->position;
                NuVecScale_(&offset, &along, locator->place.along);
                NuVecAdd_(&locator->position, &locator->position, &offset);
                NuVecScale_(&offset, &aside, locator->place.across);
                NuVecAdd_(&locator->position, &locator->position, &offset);
                locator->yaw = NuAngAdd_(NuAtan2_(along.x, along.z) * RADIANS_TO_ANGLE, locator->yaw_offset);
            }
        }
        for (i = 0, group = system->groups; i < 16; i++, group++) {
            if (group->used) {
                if (group->alive != 0) {
                    group->empty = 0;
                } else {
                    group->empty = 1;
                }
            }
        }
    }
}

static const u8 str_AISysInitialise[] = "Initialise";

void AISysProcessCharacter(void *system, struct aiprocessowner_s *object,
    struct aiprocesspacket_s *packet, s32 checks, f32 elapsed, s32 use3d)
{
    struct aimovevec_s delta, movement;
    struct aiprocesspath_s *path;
    struct aiprocessnode_s *first, *second;
    struct aimovevec_s *position, *destination;
    f32 clearance, distance, step, stopping;
    u32 flags;

    if ((packet->flags & 0x20) || ((object->flags20c & 0x20000000) &&
        (packet->flags118 & 0x8000) && object->field282 == -1)) {
        path = packet->path;
        if (path && packet->connection) {
            u32 nodeIndex = packet->connection[0];
            first = &path->nodes[nodeIndex];
            second = &path->nodes[packet->connection[1]];
            if (first->field2a && !((path->updated[nodeIndex >> 3] >> (nodeIndex & 7)) & 1)) {
                AIPathNodeUpdatePos(system, path, first);
            }
            if (second->field2a && !((packet->path->updated[packet->connection[1] >> 3] >>
                (packet->connection[1] & 7)) & 1)) {
                AIPathNodeUpdatePos(system, packet->path, second);
            }
        }
        if (packet->node != -1 && packet->path) {
            s16 byteIndex = packet->node / 8;
            s16 bitIndex = packet->node % 8;
            packet->path->inside[byteIndex] |= 1 << bitIndex;
        }
        packet->timeOffPath = 0.0f;
    } else {
        if (packet->path) {
            if (object->flags20c & 0x2000) {
                AISysGetCharacterPathPos(system, object, packet, 0, checks);
            } else {
                AISysGetCharacterPathPos(system, object, packet, lbl_80408D50, checks);
            }
        } else {
            packet->position = object->position;
        }
        if (packet->flags118 & 0x8000) {
            packet->timeOffPath = 0.0f;
        } else {
            packet->timeOffPath += elapsed;
        }
    }
    flags = packet->flags & 0xefdff7df;
    packet->field19c = 0;
    packet->flags = flags;
    if (!packet->bits.initialized) {
        void *saved = packet->state;
        if (AIScriptSetStateByName(packet, (u8 *)str_AISysInitialise)) {
            AIScriptProcess(system, object, packet, packet, 0.0f);
            AIScriptSetState((u8 *)packet, (u8 *)saved);
        }
        packet->flags |= 0x4000;
    }
    if ((object->flags20c & 0x1800000) == 0x1000000) {
        packet->fielda7 = 0;
        packet->field138 = 0;
        packet->destination = object->position;
        position = &object->position;
        destination = &packet->destination;
        packet->flags &= 0xfffff87f;
        packet->flags &= ~1;
        packet->flags1a4 &= 0x3fffffff;
    } else {
        if (lbl_80408D30 && lbl_80408D30(object)) return;
        if (system && packet->script) AIScriptProcess(system, object, packet, packet, elapsed);
        packet->field1b0 = 0;
        packet->flags &= 0xfffff87f;
        packet->bits.bit0 = 0;
        packet->flags1a4 &= 0x3fffffff;
        if (packet->bits.active) {
            switch (packet->bits.source) {
            case 1:
                if (packet->creature != 0xff) {
                    u8 *creature = *(u8 **)((u8 *)system + 0x14) + packet->creature * 0xa8;
                    AIMoveInstruction(packet, creature + 0x30, 0.0f, creature + 0x40, 1, 0.0f);
                }
                break;
            case 2:
                if (packet->locator) AIMoveInstruction(packet, packet->locator + 0x10, 0.0f, packet->locator + 0x20, 1, 0.0f);
                break;
            default: packet->flags &= ~4; break;
            }
        }
        AISysCharacterMovement(system, packet, object, checks);
        if (((packet->flags >> 3) & 3) && !packet->field138 && packet->radius > 0.0f &&
            (object->flags208 & 0x400)) {
            struct aimovevec_s *source = 0;
            switch ((packet->flags >> 3) & 3) {
            case 1:
                source = (struct aimovevec_s *)(*(u8 **)((u8 *)system + 0x14) +
                    packet->creature * 0xa8 + 0x30);
                break;
            case 2:
                if (packet->locator) source = (struct aimovevec_s *)(packet->locator + 0x10);
                break;
            }
            position = &object->position;
            destination = &packet->destination;
            if (source) {
                distance = fn_8000CDFC(source, position, &delta);
                if (packet->flags & 4) {
                    if (distance < packet->radius * packet->radius) packet->flags &= ~4;
                } else {
                    f32 radius = packet->radius;
                    if (distance > radius * radius) {
                        f32 release = radius + 0.5f;
                        if (distance > release * release) packet->flags |= 4;
                        else {
                            f32 zero = 0.0f;
                            movement.x = packet->destination.x - object->position.x;
                            movement.y = zero;
                            movement.z = packet->destination.z - object->position.z;
                            if (NuVecDot(&movement, &delta) < zero) {
                                packet->destination = object->position;
                                packet->stopping = zero;
                            }
                        }
                    }
                }
            }
        }
    }
    position = &object->position;
    destination = &packet->destination;
    if (packet->stopping == 0.0f) clearance = 0.0f;
    else clearance = packet->step;
    if (use3d) {
        distance = NuVecDist(destination, position, &delta);
        step = packet->step;
        stopping = packet->stopping;
        if (distance > clearance + step + stopping) {
            NuVecScale(&delta, &delta, NuFdiv(step, distance));
            NuVecAdd(&packet->result, position, &delta);
        } else {
            NuVecScale(&delta, &delta, NuFdiv(clearance + stopping, distance));
            NuVecSub(&packet->result, destination, &delta);
        }
    } else {
        distance = NuVecXZDist(destination, position, &delta);
        step = packet->step;
        stopping = packet->stopping;
        if (distance > clearance + step + stopping) {
            NuVecScale(&delta, &delta, NuFdiv(step, distance));
            NuVecAdd(&packet->result, position, &delta);
        } else {
            NuVecScale(&delta, &delta, NuFdiv(clearance + stopping, distance));
            NuVecSub(&packet->result, destination, &delta);
        }
    }
}

void AISysCheckAntinode_Circle(void *object, void *region, void *relative, f32 radius)
{
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 startAngle;
    s32 endAngle;
    s32 angle;
    s32 var_r0;
    s32 maxTurn;
    s32 turn;
    void *temp_r11;
    void *temp_r9;
    void *temp_r9_2;

    temp_f0 = *(f32 *)((u8 *)relative + 8);
    temp_f13 = *(f32 *)((u8 *)relative + 0);
    if (((temp_f13 * temp_f13) + (temp_f0 * temp_f0)) < (radius * radius)) {
        temp_f1 = *(f32 *)((u8 *)object + 0x6c) - *(f32 *)((u8 *)region + 0);
        *(f32 *)((u8 *)relative + 0) = temp_f1;
        temp_f13_2 = *(f32 *)((u8 *)region + 8);
        temp_f0_2 = *(f32 *)((u8 *)object + 0x74) - temp_f13_2;
        *(f32 *)((u8 *)relative + 8) = temp_f0_2;
        startAngle = fn_8000ABDC(temp_f1, temp_f0_2);
        temp_f1_2 = (*(f32 *)((s8 *)((*(void **)((s8 *)(object) + (4)))) + (0x80))) - *(f32 *)((u8 *)region + 0);
        *(f32 *)((u8 *)relative + 0) = temp_f1_2;
        temp_f0_3 = (*(f32 *)((s8 *)((*(void **)((s8 *)(object) + (4)))) + (0x88))) - *(f32 *)((u8 *)region + 8);
        *(f32 *)((u8 *)relative + 8) = temp_f0_3;
        angle = fn_8000ABDC(temp_f1_2, temp_f0_3);
        turn = NuAngSub(angle, startAngle);
        temp_r11 = (*(void **)((s8 *)(object) + (4)));
        temp_f12 = *(f32 *)((u8 *)temp_r11 + 0x140);
        if (temp_f12 > 0.0f) {
            if ((((s32) (*(s32 *)((u8 *)temp_r11 + 0x118) & 0xC000) == 0x4000) || (*(f32 *)((u8 *)object + 0x1e8) > 1.0f)) && (temp_f12 < lbl_80408D54)) {
                ((struct aiturnbits_s *)((u8 *)temp_r11 + 0x1a0))->value = !((struct aiturnbits_s *)((u8 *)temp_r11 + 0x1a0))->value;
                (*(f32 *)((s8 *)((*(void **)((s8 *)(object) + (4)))) + (0x140))) = (f32) (lbl_80408D58 + lbl_80408D54);
            }
            if ((*(s32 *)((s8 *)((*(void **)((s8 *)(object) + (4)))) + (0x1A0))) & 0x8000) {
                if (turn < 0) {
                    turn += 0x10000;
                }
            } else if (turn > 0) {
                turn += 0xFFFF0000;
            }
        } else {
            if (turn > 0) {
                var_r0 = *(s32 *)((u8 *)temp_r11 + 0x1a0) | 0x8000;
            } else {
                var_r0 = *(s32 *)((u8 *)temp_r11 + 0x1a0) & 0xFFFF7FFF;
            }
            *(s32 *)((u8 *)temp_r11 + 0x1a0) = var_r0;
        }
        if (!(*(u8 *)((u8 *)region + 0x49) & 2)) {
            temp_r9 = (*(void **)((s8 *)(object) + (4)));
            if (*(f32 *)((u8 *)temp_r9 + 0x140) < lbl_80408D54) {
                *(f32 *)((u8 *)temp_r9 + 0x140) = (f32) lbl_80408D54;
            }
        }
        maxTurn = (s32) ((lbl_80408CFC / radius) * 10430.378f);
        if ((turn > maxTurn) || (maxTurn = -maxTurn, ((turn < maxTurn) != 0))) {
            turn = maxTurn;
        }
        endAngle = NuAngAdd(startAngle, turn);
        *(f32 *)((u8 *)relative + 0) = (f32) 0.0f;
        *(f32 *)((u8 *)relative + 4) = (f32) 0.0f;
        *(f32 *)((u8 *)relative + 8) = radius;
        NuVecRotateY(relative, relative, endAngle);
        (*(f32 *)((s8 *)((*(void **)((s8 *)(object) + (4)))) + (0x90))) = (f32) (*(f32 *)((u8 *)relative + 0) + *(f32 *)((u8 *)region + 0));
        temp_r9_2 = (*(void **)((s8 *)(object) + (4)));
        *(f32 *)((u8 *)temp_r9_2 + 0x94) = (f32) *(f32 *)((u8 *)temp_r9_2 + 0x84);
        (*(f32 *)((s8 *)((*(void **)((s8 *)(object) + (4)))) + (0x98))) = (f32) (*(f32 *)((u8 *)relative + 8) + *(f32 *)((u8 *)region + 8));
    }
}

void AISysCheckAntinode_Ellipse(void *arg0, f32 *arg1, f32 *arg2, f32 farg0)
{
    f32 boundary[3];
    f32 tangent[3];
    f32 outer[3];
    f32 sp38[3];
    f32 sp48[3];
    f32 sp58[3];
    f32 *temp_r3;
    f32 *temp_r3_2;
    f32 temp_f0;
    f32 x1, x2;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r0;
    s32 angle;
    s32 temp_r0_2;
    s32 temp_r27;

    s32 temp_r9_2;
    s32 var_r0;
    s32 var_r31;
    void *temp_r11;
    void *temp_r9;

    temp_f0 = (*(f32 *)((s8 *)(arg2) + (8)));
    temp_f13 = (*(f32 *)((s8 *)(arg2) + (0)));
    temp_f29 = (temp_f13 * temp_f13) + (temp_f0 * temp_f0);
    if (temp_f29 < (farg0 * farg0)) {
        temp_f13_2 = (*(f32 *)((s8 *)(arg1) + (0x44)));
        temp_f30 = 0.0f;
        temp_f31 = temp_f13_2 / (*(f32 *)((s8 *)(arg1) + (0x40)));
        (*(f32 *)((s8 *)(arg2) + (4))) = temp_f30;
        NuVecRotateY(sp38, arg2, -(*(s32 *)((s8 *)(arg1) + (0x38))));
        temp_r27 = fn_8000ABDC(sp38[0] * temp_f31, sp38[2]);
        temp_f1 = NuSinApprox(temp_r27);
        outer[1] = temp_f30;
        temp_f1_2 = temp_f1 * (*(f32 *)((s8 *)(arg1) + (0x40)));
        outer[0] = temp_f1_2;
        temp_f1_3 = NuCosApprox(temp_r27) * (*(f32 *)((s8 *)(arg1) + (0x44)));
        outer[2] = temp_f1_3;
        NuVecNorm(arg2, &outer[0]);
        NuVecScale(arg2, arg2, (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x9C))));
        NuVecAdd(&outer[0], &outer[0], arg2);
        if (temp_f29 < ((outer[0] * outer[0]) + (outer[2] * outer[2]))) {
            x1 = (*(f32 *)((s8 *)(arg0) + (0x6C))) - (*(f32 *)((s8 *)(arg1) + (0)));
            (*(f32 *)((s8 *)(arg2) + (4))) = temp_f30;
            (*(f32 *)((s8 *)(arg2) + (0))) = x1;
            (*(f32 *)((s8 *)(arg2) + (8))) = (f32) ((*(f32 *)((s8 *)(arg0) + (0x74))) - (*(f32 *)((s8 *)(arg1) + (8))));
            NuVecRotateY(sp48, arg2, -(*(s32 *)((s8 *)(arg1) + (0x38))));
            temp_r27 = fn_8000ABDC(sp48[0] * temp_f31, sp48[2]);
            temp_f1_4 = NuSinApprox(temp_r27);
            boundary[1] = temp_f30;
            temp_f1_5 = temp_f1_4 * (*(f32 *)((s8 *)(arg1) + (0x40)));
            boundary[0] = temp_f1_5;
            temp_f1_6 = NuCosApprox(temp_r27) * (*(f32 *)((s8 *)(arg1) + (0x44)));
            boundary[2] = temp_f1_6;
            NuVecNorm(arg2, &boundary[0]);
            NuVecScale(arg2, arg2, (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x9C))));
            NuVecAdd(&boundary[0], &boundary[0], arg2);
            x2 = (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x80))) - (*(f32 *)((s8 *)(arg1) + (0)));
            (*(f32 *)((s8 *)(arg2) + (4))) = temp_f30;
            (*(f32 *)((s8 *)(arg2) + (0))) = x2;
            (*(f32 *)((s8 *)(arg2) + (8))) = (f32) ((*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x88))) - (*(f32 *)((s8 *)(arg1) + (8))));
            NuVecRotateY(sp58, arg2, -(*(s32 *)((s8 *)(arg1) + (0x38))));
            angle = fn_8000ABDC(sp58[0] * temp_f31, sp58[2]);
            var_r31 = NuAngSub(angle, temp_r27);
            temp_r11 = (*(void **)((s8 *)(arg0) + (4)));
            temp_f12 = (*(f32 *)((s8 *)(temp_r11) + (0x140)));
            if (temp_f12 > temp_f30) {
                if ((((s32) ((*(s32 *)((s8 *)(temp_r11) + (0x118))) & 0xC000) == 0x4000) || ((*(f32 *)((s8 *)(arg0) + (0x1E8))) > 1.0f)) && (temp_f12 < lbl_80408D54)) {
                    temp_r0 = (*(s32 *)((s8 *)(temp_r11) + (0x1A0)));
                    ((struct aiturnbits_s *)((u8 *)temp_r11 + 0x1a0))->value = !((struct aiturnbits_s *)((u8 *)temp_r11 + 0x1a0))->value;
                    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x140))) = (f32) (lbl_80408D58 + lbl_80408D54);
                }
                if ((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x1A0))) & 0x8000) {
                    if (var_r31 < 0) {
                        var_r31 += 0x10000;
                    }
                } else if (var_r31 > 0) {
                    var_r31 += 0xFFFF0000;
                }
            } else {
                if (var_r31 > 0) {
                    var_r0 = (*(s32 *)((s8 *)(temp_r11) + (0x1A0))) | 0x8000;
                } else {
                    var_r0 = (*(s32 *)((s8 *)(temp_r11) + (0x1A0))) & 0xFFFF7FFF;
                }
                (*(s32 *)((s8 *)(temp_r11) + (0x1A0))) = var_r0;
            }
            if (!((*(u8 *)((s8 *)(arg1) + (0x49))) & 2)) {
                temp_r9 = (*(void **)((s8 *)(arg0) + (4)));
                if ((*(f32 *)((s8 *)(temp_r9) + (0x140))) < lbl_80408D54) {
                    (*(f32 *)((s8 *)(temp_r9) + (0x140))) = (f32) lbl_80408D54;
                }
            }
            temp_f1_7 = NuCosApprox(temp_r27) * (*(f32 *)((s8 *)(arg1) + (0x40)));
            tangent[0] = temp_f1_7;
            temp_f1_8 = -NuSinApprox(temp_r27) * (*(f32 *)((s8 *)(arg1) + (0x44)));
            tangent[2] = temp_f1_8;
            if (var_r31 < 0) {
                tangent[2] = -temp_f1_8;
                tangent[0] = -tangent[0];
            }
            temp_r9_2 = var_r31 >> 0x1F;
            temp_r0_2 = (temp_r9_2 ^ var_r31) - temp_r9_2;
            if (temp_r0_2 <= 0x71B) {
                temp_f0_2 = (f32) (f64) temp_r0_2 / 1820.0f;
                tangent[0] *= temp_f0_2;
                tangent[2] *= temp_f0_2;
            }
            (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x90))) = (f32) (boundary[0] + tangent[0]);
            (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x94))) = (f32) 0.0f;
            (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x98))) = (f32) (boundary[2] + tangent[2]);
            temp_r3 = (*(void **)((s8 *)(arg0) + (4))) + 0x90;
            NuVecRotateY(temp_r3, temp_r3, (*(s32 *)((s8 *)(arg1) + (0x38))));
            temp_r3_2 = (*(void **)((s8 *)(arg0) + (4))) + 0x90;
            NuVecAdd(temp_r3_2, temp_r3_2, arg1);
        }
    }
}

void AISysCheckAntinode_Rectangle(void *arg0, void *arg1, f32 *arg2, f32 farg0)
{
    f32 tangent[3];
    f32 sp18[3];
    f32 sp28[3];
    f32 *temp_r3_2;
    f32 temp_f0;
    f32 x;
    f32 sinAngle;
    f32 cosAngle;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f31;
    s32 temp_r0;
    s32 angle;
    s32 temp_r0_2;
    s32 temp_r28;
    s32 temp_r31;
    s32 temp_r9_5;
    s32 var_r0;
    s32 var_r27;
    void *temp_r11;
    void *temp_r11_4;
    void *temp_r11_5;
    void *temp_r3_3;
    void *temp_r9;

    temp_f0 = (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x90))) - (*(f32 *)((s8 *)(arg1) + (0)));
    (*(f32 *)((s8 *)(arg2) + (0))) = temp_f0;
    if (!(temp_f0 > farg0)) {
        temp_f12 = -farg0;
        if (!(temp_f0 < temp_f12)) {
            temp_f0_2 = (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x98))) - (*(f32 *)((s8 *)(arg1) + (8)));
            (*(f32 *)((s8 *)(arg2) + (8))) = temp_f0_2;
            if (!(temp_f0_2 > farg0) && !(temp_f0_2 < temp_f12) && !((*(f32 *)((s8 *)(arg0) + (0x18C))) > (*(f32 *)((s8 *)(arg1) + (0x18)))) && !((*(f32 *)((s8 *)(arg1) + (0x10))) > (*(f32 *)((s8 *)(arg0) + (0x198))))) {
                NuVecRotateY(arg2, arg2, -(*(s32 *)((s8 *)(arg1) + (0x38))));
                if ((fn_8000ED40((*(f32 *)((s8 *)(arg2) + (0)))) < ((*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x9C))) + (*(f32 *)((s8 *)(arg1) + (0x40))))) && (fn_8000ED40((*(f32 *)((s8 *)(arg2) + (8)))) < ((*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x9C))) + (*(f32 *)((s8 *)(arg1) + (0x44)))))) {
                    temp_f31 = 0.0f;
                    (*(f32 *)((s8 *)(arg2) + (0))) = (*(f32 *)((s8 *)(arg0) + (0x6C))) - (*(f32 *)((s8 *)(arg1) + (0)));
                    (*(f32 *)((s8 *)(arg2) + (4))) = temp_f31;
                    (*(f32 *)((s8 *)(arg2) + (8))) = (f32) ((*(f32 *)((s8 *)(arg0) + (0x74))) - (*(f32 *)((s8 *)(arg1) + (8))));
                    NuVecRotateY(sp18, arg2, -(*(s32 *)((s8 *)(arg1) + (0x38))));
                    temp_r28 = fn_8000ABDC(sp18[0], sp18[2]);
                    x = (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x80))) - (*(f32 *)((s8 *)(arg1) + (0)));
                    (*(f32 *)((s8 *)(arg2) + (4))) = temp_f31;
                    (*(f32 *)((s8 *)(arg2) + (0))) = x;
                    (*(f32 *)((s8 *)(arg2) + (8))) = (f32) ((*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x88))) - (*(f32 *)((s8 *)(arg1) + (8))));
                    NuVecRotateY(sp28, arg2, -(*(s32 *)((s8 *)(arg1) + (0x38))));
                    angle = fn_8000ABDC(sp28[0], sp28[2]);
                    var_r27 = NuAngSub(angle, temp_r28);
                    temp_r11 = (*(void **)((s8 *)(arg0) + (4)));
                    temp_f12_2 = (*(f32 *)((s8 *)(temp_r11) + (0x140)));
                    if (temp_f12_2 > temp_f31) {
                        if ((((s32) ((*(s32 *)((s8 *)(temp_r11) + (0x118))) & 0xC000) == 0x4000) || ((*(f32 *)((s8 *)(arg0) + (0x1E8))) > 1.0f)) && (temp_f12_2 < lbl_80408D54)) {
                            temp_r0 = (*(s32 *)((s8 *)(temp_r11) + (0x1A0)));
                            ((struct aiturnbits_s *)((u8 *)temp_r11 + 0x1a0))->value = !((struct aiturnbits_s *)((u8 *)temp_r11 + 0x1a0))->value;
                            (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x140))) = (f32) (lbl_80408D58 + lbl_80408D54);
                        }
                        if ((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x1A0))) & 0x8000) {
                            if (var_r27 < 0) {
                                var_r27 += 0x10000;
                            }
                        } else if (var_r27 > 0) {
                            var_r27 += 0xFFFF0000;
                        }
                    } else {
                        if (var_r27 > 0) {
                            var_r0 = (*(s32 *)((s8 *)(temp_r11) + (0x1A0))) | 0x8000;
                        } else {
                            var_r0 = (*(s32 *)((s8 *)(temp_r11) + (0x1A0))) & 0xFFFF7FFF;
                        }
                        (*(s32 *)((s8 *)(temp_r11) + (0x1A0))) = var_r0;
                    }
                    if (!((*(u8 *)((s8 *)(arg1) + (0x49))) & 2)) {
                        temp_r9 = (*(void **)((s8 *)(arg0) + (4)));
                        if ((*(f32 *)((s8 *)(temp_r9) + (0x140))) < lbl_80408D54) {
                            (*(f32 *)((s8 *)(temp_r9) + (0x140))) = (f32) lbl_80408D54;
                        }
                    }
                    temp_r31 = fn_8000ABDC((*(f32 *)((s8 *)(arg1) + (0x40))), (*(f32 *)((s8 *)(arg1) + (0x44))));
                    temp_r28 = NuAngAdd(temp_r28, 0);
                    if (temp_r28 > (s32)(0x8000U - temp_r31)) {
                        tangent[0] = -1.0f;
                        tangent[2] = 0.0f;
                        sinAngle = NuSinApprox(temp_r28);
                        *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x90) = (*(f32 *)((u8 *)arg1 + 0x40) + *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x9c)) * sinAngle;
                        *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x98) = -(*(f32 *)((u8 *)arg1 + 0x44) + *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x9c));
                    } else if (temp_r28 > temp_r31) {
                        tangent[0] = 0.0f;
                        tangent[2] = -1.0f;
                        *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x90) = *(f32 *)((u8 *)arg1 + 0x40) + *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x9c);
                        cosAngle = NuCosApprox(temp_r28);
                        *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x98) = (*(f32 *)((u8 *)arg1 + 0x44) + *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x9c)) * cosAngle;
                    } else if (temp_r28 > -temp_r31) {
                        tangent[0] = 1.0f;
                        tangent[2] = 0.0f;
                        sinAngle = NuSinApprox(temp_r28);
                        *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x90) = (*(f32 *)((u8 *)arg1 + 0x40) + *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x9c)) * sinAngle;
                        *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x98) = *(f32 *)((u8 *)arg1 + 0x44) + *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x9c);
                    } else if (temp_r28 > temp_r31 - 0x8000) {
                        tangent[0] = 0.0f;
                        tangent[2] = 1.0f;
                        *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x90) = -(*(f32 *)((u8 *)arg1 + 0x40) + *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x9c));
                        cosAngle = NuCosApprox(temp_r28);
                        *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x98) = (*(f32 *)((u8 *)arg1 + 0x44) + *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x9c)) * cosAngle;
                    } else {
                        tangent[0] = -1.0f;
                        tangent[2] = 0.0f;
                        sinAngle = NuSinApprox(temp_r28);
                        *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x90) = (*(f32 *)((u8 *)arg1 + 0x40) + *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x9c)) * sinAngle;
                        *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x98) = -(*(f32 *)((u8 *)arg1 + 0x44) + *(f32 *)(*(u8 **)((u8 *)arg0 + 4) + 0x9c));
                    }
                    if (var_r27 < 0) {
                        tangent[0] = -tangent[0];
                        tangent[2] = -tangent[2];
                    }
                    temp_r9_5 = var_r27 >> 0x1F;
                    temp_r0_2 = (temp_r9_5 ^ var_r27) - temp_r9_5;
                    if (temp_r0_2 <= 0x71B) {
                        temp_f0_3 = (f32) (f64) temp_r0_2 / 1820.0f;
                        tangent[0] *= temp_f0_3;
                        tangent[2] *= temp_f0_3;
                    }
                    temp_r11_4 = (*(void **)((s8 *)(arg0) + (4)));
                    (*(f32 *)((s8 *)(temp_r11_4) + (0x90))) = (f32) ((*(f32 *)((s8 *)(temp_r11_4) + (0x90))) + tangent[0]);
                    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + (4)))) + (0x94))) = (f32) 0.0f;
                    temp_r11_5 = (*(void **)((s8 *)(arg0) + (4)));
                    (*(f32 *)((s8 *)(temp_r11_5) + (0x98))) = (f32) ((*(f32 *)((s8 *)(temp_r11_5) + (0x98))) + tangent[2]);
                    temp_r3_2 = (*(void **)((s8 *)(arg0) + (4))) + 0x90;
                    NuVecRotateY(temp_r3_2, temp_r3_2, (*(s32 *)((s8 *)(arg1) + (0x38))));
                    temp_r3_3 = (*(void **)((s8 *)(arg0) + (4))) + 0x90;
                    NuVecAdd(temp_r3_3, temp_r3_3, arg1);
                }
            }
        }
    }
}

/* Retail pool retained from unreconstructed or stripped definitions. */
static const u32 unk_8019C81C[3] = { 0, 0x3F800000, 0 };

extern void AISysCheckAntinodes(aisys_s *system, int count, APIOBJECT_s **objects, int *still) asm("fn_80088AAC");
extern float antinode_time asm("lbl_80408D54");
extern float NuFsqrt_(float x) asm("NuFsqrt");

void LEGO_AISysCreatureInteraction2D(aisys_s *system, int count, APIOBJECT_s **objects, int *still, float time) {
    NUVEC offset;
    APIOBJECT_s *object;
    APIOBJECT_s *other;
    float reach;
    float distance;
    int object_stays;
    int other_stays;
    int i;
    int j;

    for (i = 0; i < count; i++) {
        object = objects[i];
        object->packet->antinode_time -= time;
        if (object->packet->antinode_time < 0.0f) {
            object->packet->antinode_time = 0.0f;
        }
    }

    for (i = 0; i < count - 1; i++) {
        object = objects[i];
        for (j = i + 1; j < count; j++) {
            other = objects[j];
            reach = object->packet->move_radius + other->packet->move_radius;

            offset.x = object->packet->next_position.x - other->packet->next_position.x;
            if (offset.x > reach || offset.x < -reach) {
                continue;
            }
            offset.z = object->packet->next_position.z - other->packet->next_position.z;
            if (offset.z > reach || offset.z < -reach) {
                continue;
            }
            if (object->box_min.y > other->box_max.y || other->box_min.y > object->box_max.y) {
                continue;
            }

            if (object->ignored == other || other->ignored == object) {
                continue;
            }
            if (object->packet->not_pushed_by & ((uint64)1 << other->index)) {
                object_stays = 1;
            } else {
                object_stays = still[i];
            }
            if (other->packet->not_pushed_by & ((uint64)1 << object->index)) {
                other_stays = 1;
            } else {
                other_stays = still[j];
            }
            if (object->is_player) {
                object_stays = 1;
            }
            if (other->is_player) {
                other_stays = 1;
            }
            if (object->push_priority > other->push_priority) {
                object_stays = 1;
            } else if (other->push_priority > object->push_priority) {
                other_stays = 1;
            } else {
                object_stays = 1;
                other_stays = 1;
            }
            if (object_stays && other_stays) {
                continue;
            }
            distance = NuFsqrt_((offset.x * offset.x) + (offset.z * offset.z));
            if (distance < reach) {
                reach -= distance;
                offset.y = 0;

                if (object_stays) {
                    if (object->push_priority > other->pushed_priority) {
                        reach /= distance;
                        NuVecScale_(&offset, &offset, reach);
                        NuVecSub_(&other->packet->next_position, &other->packet->next_position, &offset);
                        other->pushed_priority = object->push_priority;
                    }
                } else if (other_stays) {
                    if (other->push_priority > object->pushed_priority) {
                        reach /= distance;
                        NuVecScale_(&offset, &offset, reach);
                        NuVecAdd_(&object->packet->next_position, &object->packet->next_position, &offset);
                        object->pushed_priority = other->push_priority;
                    }
                } else {
                    NuErrorProlog_(FILE_NAME, 0xC07)("Should never reach here");
                    reach /= distance;
                        NuVecScale_(&offset, &offset, reach);
                    NuVecSub_(&other->packet->next_position, &other->packet->next_position, &offset);
                }

                if (object->packet->antinode_time > antinode_time && other->packet->antinode_time > antinode_time) {
                    if (object->packet->antinode_time > other->packet->antinode_time) {
                        other->packet->antinode_time = object->packet->antinode_time;
                        other->packet->antinode_turns_positive = object->packet->antinode_turns_positive;
                    } else {
                        object->packet->antinode_time = other->packet->antinode_time;
                        object->packet->antinode_turns_positive = other->packet->antinode_turns_positive;
                    }
                } else if (other->packet->antinode_time > antinode_time) {
                    object->packet->antinode_time = other->packet->antinode_time;
                    object->packet->antinode_turns_positive = other->packet->antinode_turns_positive;
                } else if (object->packet->antinode_time > 0.0f) {
                    other->packet->antinode_time = object->packet->antinode_time;
                    other->packet->antinode_turns_positive = object->packet->antinode_turns_positive;
                }
                if (object->is_baddie != other->is_baddie) {
                    object->packet->draws_attention = 2;
                    other->packet->draws_attention = 2;
                }
            }
        }
    }
    AISysCheckAntinodes(system, count, objects, still);
}

void AISysCreatureInteraction3D(aisys_s *system, int count, APIOBJECT_s **objects, int *still, float time) {
    NUVEC offset;
    APIOBJECT_s *object;
    APIOBJECT_s *other;
    float reach;
    float distance;
    float overlap;
    int object_stays;
    int other_stays;
    int i;
    int j;

    for (i = 0; i < count; i++) {
        object = objects[i];
        object->packet->antinode_time -= time;
        if (object->packet->antinode_time < 0.0f) {
            object->packet->antinode_time = 0.0f;
        }
    }

    for (i = 0; i < count - 1; i++) {
        object = objects[i];
        for (j = i + 1; j < count; j++) {
            other = objects[j];
            reach = object->packet->move_radius + other->packet->move_radius;
            if (object->ignored == other || other->ignored == object) {
                object_stays = 1;
                other_stays = 1;
            } else {
                if ((object->packet->not_pushed_by & ((uint64)1 << other->index))) {
                    object_stays = 1;
                } else {
                    object_stays = still[i];
                }
                if ((other->packet->not_pushed_by & ((uint64)1 << object->index))) {
                    other_stays = 1;
                } else {
                    other_stays = still[j];
                }
            }
            if (object->is_player) {
                object_stays = 1;
            }
            if (other->is_player) {
                other_stays = 1;
            }
            if (object_stays && other_stays) {
                continue;
            }
            offset.x = object->packet->next_position.x - other->packet->next_position.x;
            if (offset.x > reach || offset.x < -reach) {
                continue;
            }
            offset.z = object->packet->next_position.z - other->packet->next_position.z;
            if (offset.z > reach || offset.z < -reach) {
                continue;
            }
            offset.y = object->packet->next_position.y - other->packet->next_position.y;
            if (offset.y > reach || offset.y < -reach) {
                continue;
            }
            distance = NuFsqrt_((offset.x * offset.x) + (offset.y * offset.y) + (offset.z * offset.z));
            if (distance < reach) {
                overlap = reach - distance;
                if (object_stays) {
                    overlap /= distance;
                    NuVecScale_(&offset, &offset, overlap);
                    NuVecSub_(&other->packet->next_position, &other->packet->next_position, &offset);
                } else if (other_stays) {
                    overlap /= distance;
                    NuVecScale_(&offset, &offset, overlap);
                    NuVecAdd_(&object->packet->next_position, &object->packet->next_position, &offset);
                } else {
                    overlap /= distance;
                    NuVecScale_(&offset, &offset, overlap);
                    NuVecSub_(&other->packet->next_position, &other->packet->next_position, &offset);
                }
                if (object->is_baddie != other->is_baddie) {
                    object->packet->draws_attention = 2;
                    other->packet->draws_attention = 2;
                }
            }
        }
    }
    AISysCheckAntinodes(system, count, objects, still);
}

#define HAS_WAY(all, way) ((all) & ((uint64)1 << (way)))
#define NODE_BIT(node) (1 << ((node) % 8))

extern void NuVecRotateY_(NUVEC *out, NUVEC *v, NUANG angle) asm("NuVecRotateY");
extern void AISysCharacterSetPathCnx_(AIPACKET_s *packet, NUVEC *position, AIPATHCNX_s *connection,
    int end) asm("AISysCharacterSetPathCnx");
extern float NuVecXZDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta) asm("fn_8000CDFC");
extern float NuFabs(float x) asm("fn_8000ED40");
extern float NuVecXZDist_(NUVEC *a, NUVEC *b, NUVEC *delta) asm("NuVecXZDist");
extern float NuCosApprox_(int angle) asm("NuCosApprox");
extern short NuASin(float x) asm("fn_8000AEC4");
extern void AIPathNodeUpdatePos_(aisys_s *system, AIPATH_s *path, AIPATHNODE_s *node) asm("AIPathNodeUpdatePos");
extern float pathtol asm("lbl_80408D5C");

int AISysCharacterTestPathCnx(aisys_s *system, APIOBJECT_s *object, AIPACKET_s *packet, AIPATHCNX_s *connection,
    int end, float *best,
    unsigned char (*tested)[32]) {
    NUVEC along;
    NUVEC delta;
    NUVEC turned;
    NUVEC offset;
    AIPATH_s *path = packet->now.path;
    AIPATHCNX_s *last;
    AIPATHNODE_s *node;
    AIPATHNODE_s *other;
    float width;
    float other_width;
    float height;
    float distance;
    float away;
    float limit;
    float middle;
    float low;
    float high;
    float t;
    int angle;
    int narrow;
    int index;

    if (tested[connection->ends[1]][connection->ends[0] >> 3] & NODE_BIT(connection->ends[0])) {
        return 0;
    }
    tested[connection->ends[1]][connection->ends[0] >> 3] |= NODE_BIT(connection->ends[0]);
    tested[connection->ends[0]][connection->ends[1] >> 3] |= NODE_BIT(connection->ends[1]);

    if (object->character && (connection->flags[0] | connection->flags[1])) {
        if (end == -1) {
            if (!((connection->flags[0] | connection->flags[1]) & packet->cnx_flags) ||
                ((connection->flags[0] | connection->flags[1]) & CNXFLAGS_CLOSED)) {
                return 0;
            }
        } else if (connection->flags[end]) {
            if (!(connection->flags[end] & packet->cnx_flags) || (connection->flags[end] & CNXFLAGS_CLOSED)) {
                return 0;
            }
        }
    }

    if (!object->is_player && packet->way != NO_WAY && !HAS_WAY(connection->ways, packet->way)) {
        last = packet->now.connection;
        node = 0;
        if (last && last != connection) {
            if (last->ends[0] == connection->ends[0]) {
                node = &path->nodes[last->ends[0]];
            } else if (last->ends[0] == connection->ends[1]) {
                node = &path->nodes[last->ends[0]];
            } else if (last->ends[1] == connection->ends[0]) {
                node = &path->nodes[last->ends[1]];
            } else if (last->ends[1] == connection->ends[1]) {
                node = &path->nodes[last->ends[1]];
            }
        }
        if (!node || !HAS_WAY(node->way_junctions, packet->way)) {
            return 0;
        }
    }
    if (end == -1) {
        end = 0;
    }
    node = &path->nodes[connection->ends[0]];
    other = &path->nodes[connection->ends[1]];
    narrow = 0;

    if (node->radius > object->radius + pathtol) {
        width = node->radius - object->radius;
    } else {
        narrow = 1;
        width = node->radius;
    }
    if (other->radius > object->radius + pathtol) {
        other_width = other->radius - object->radius;
    } else {
        narrow = 1;
        other_width = other->radius;
    }
    if (node->has_special && !(path->moved[connection->ends[0] >> 3] & NODE_BIT(connection->ends[0]))) {
        AIPathNodeUpdatePos_(system, path, node);
    }
    if (other->has_special && !(path->moved[connection->ends[1] >> 3] & NODE_BIT(connection->ends[1]))) {
        AIPathNodeUpdatePos_(system, path, other);
    }
    offset.x = object->position.x - node->position.x;
    offset.z = object->position.z - node->position.z;
    NuVecRotateY_(&along, &offset, -connection->yaw);

    if (connection->length < NuFabs(other_width - width)) {
        if (other_width > width) {
            node = other;
            width = other_width;
        }

        height = NuFabs(node->position.y - packet->origin.y);
        distance = NuVecXZDist_(&object->position, &node->position, &delta);
        if (packet->origin.y < node->low || packet->origin.y > node->high) {
            away = distance - width;
            if (height > away) {
                away = height;
            }
        } else if (distance <= width) {
            packet->now.on_path = 1;
            packet->now.narrow = narrow;
            AISysCharacterSetPathCnx_(packet, &object->position, connection, end);
            packet->now.along = along.z / connection->length;
            packet->now.across = along.x;
            packet->path_position = object->position;
            index = node - path->nodes;
            path->reached[index / 8] |= 1 << (index % 8);
            packet->node = index;
            distance = NuVecXZDistSqr(&object->position, &other->position, &delta);
            if (distance <= other_width * other_width) {
                index = other - path->nodes;
                path->reached[index / 8] |= 1 << (index % 8);
                packet->node = index;
            }
            return 1;
        } else {
            away = distance - width;
        }
        if (away < *best) {
            *best = away;
            AISysCharacterSetPathCnx_(packet, &object->position, connection, end);
            packet->now.along = along.z / connection->length;
            packet->now.across = along.x;
            if (distance <= width) {
                packet->path_position.x = object->position.x;
                packet->path_position.z = object->position.z;
            } else {

                packet->path_position.x = (delta.x * width) / distance;
                packet->path_position.x += node->position.x;
                packet->path_position.z = (delta.z * width) / distance;
                packet->path_position.z += node->position.z;
            }
            packet->path_position.y = node->position.y;
            packet->node = -1;
        }
        return 0;
    }

    angle = NuASin((other_width - width) / connection->length);
    turned = along;
    if (turned.x < 0.0f) {
        turned.x = -turned.x;
    }
    NuVecRotateY_(&turned, &turned, -angle);
    limit = connection->length * NuCosApprox_(angle);

    if (turned.z < 0.0f) {
        height = NuFabs(node->position.y - packet->origin.y);
        distance = NuVecXZDist_(&object->position, &node->position, &delta);
        if (packet->origin.y < node->low || packet->origin.y > node->high) {
            away = distance - width;
            if (height > away) {
                away = height;
            }
        } else if (distance <= width) {
            packet->now.on_path = 1;
            packet->now.narrow = narrow;
            AISysCharacterSetPathCnx_(packet, &object->position, connection, end);
            packet->now.along = along.z / connection->length;
            packet->now.across = along.x;
            packet->path_position = object->position;
            path->reached[connection->ends[0] >> 3] |= NODE_BIT(connection->ends[0]);
            packet->node = connection->ends[0];
            return 1;
        } else {
            away = distance - width;
        }
        if (away < *best) {
            *best = away;
            AISysCharacterSetPathCnx_(packet, &object->position, connection, end);
            packet->now.along = along.z / connection->length;
            packet->now.across = along.x;
            if (distance <= width) {
                packet->path_position.x = object->position.x;
                packet->path_position.z = object->position.z;
            } else {
                packet->path_position.x = (delta.x * width) / distance;
                packet->path_position.x += node->position.x;
                packet->path_position.z = (delta.z * width) / distance;
                packet->path_position.z += node->position.z;
            }
            packet->path_position.y = node->position.y;
            packet->node = -1;
        }
        if (!(turned.z > limit)) {
            return 0;
        }
    }

    if (turned.z > limit) {
        height = NuFabs(other->position.y - packet->origin.y);
        distance = NuVecXZDist_(&object->position, &other->position, &delta);
        if (packet->origin.y < other->low || packet->origin.y > other->high) {
            away = distance - other_width;
            if (height > away) {
                away = height;
            }
        } else if (distance <= other_width) {
            packet->now.on_path = 1;
            packet->now.narrow = narrow;
            AISysCharacterSetPathCnx_(packet, &object->position, connection, end);
            packet->now.along = along.z / connection->length;
            packet->now.across = along.x;
            packet->path_position = object->position;
            path->reached[connection->ends[1] >> 3] |= NODE_BIT(connection->ends[1]);
            packet->node = connection->ends[1];
            return 1;
        } else {
            away = distance - other_width;
        }
        if (away < *best) {
            *best = away;
            AISysCharacterSetPathCnx_(packet, &object->position, connection, end);
            packet->now.along = along.z / connection->length;
            packet->now.across = along.x;
            if (distance <= other_width) {
                packet->path_position.x = object->position.x;
                packet->path_position.z = object->position.z;
            } else {
                packet->path_position.x = (delta.x * other_width) / distance;
                packet->path_position.x += other->position.x;
                packet->path_position.z = (delta.z * other_width) / distance;
                packet->path_position.z += other->position.z;
            }
            packet->path_position.y = other->position.y;
            packet->node = -1;
        }
        return 0;
    }

    if (along.z < width) {
        middle = node->position.y;
        low = node->low;
        high = node->high;
        if (along.z > connection->length - other_width) {
            if (other->low < low) {
                low = other->low;
            }
            if (other->high > high) {
                high = other->high;
            }
        }
    } else if (along.z > connection->length - other_width) {
        middle = other->position.y;
        low = other->low;
        high = other->high;
    } else {
        t = (along.z - width) / (connection->length - (width + other_width));
        middle = other->position.y * t + node->position.y * (1.0f - t);
        low = other->low * t + node->low * (1.0f - t);
        high = other->high * t + node->high * (1.0f - t);
    }
    height = NuFabs(middle - packet->origin.y);
    if (height > 0.0f && (packet->origin.y < low || packet->origin.y > high)) {
        away = turned.x - width;
        if (height > away) {
            away = height;
        }
    } else if (turned.x < width) {
        packet->now.on_path = 1;
        packet->now.narrow = narrow;
        AISysCharacterSetPathCnx_(packet, &object->position, connection, end);
        packet->now.along = along.z / connection->length;
        packet->now.across = along.x;
        packet->path_position = object->position;
        packet->node = -1;

        if (along.z < width) {
            distance = NuVecXZDistSqr(&object->position, &node->position, &delta);
            if (distance <= width * width) {
                path->reached[connection->ends[0] >> 3] |= NODE_BIT(connection->ends[0]);
                packet->node = connection->ends[0];
            }
        } else if (along.z > limit - other_width) {
            distance = NuVecXZDistSqr(&object->position, &other->position, &delta);
            if (distance <= other_width * other_width) {
                path->reached[connection->ends[1] >> 3] |= NODE_BIT(connection->ends[1]);
                packet->node = connection->ends[1];
            }
        }
        return 1;
    } else {
        away = turned.x - width;
    }
    if (away < *best) {
        *best = away;
        AISysCharacterSetPathCnx_(packet, &object->position, connection, end);
        packet->now.along = along.z / connection->length;
        packet->now.across = along.x;
        if (turned.x < width) {
            packet->path_position.x = object->position.x;
            packet->path_position.z = object->position.z;
        } else {

            turned.x = width;
            NuVecRotateY_(&turned, &turned, angle);
            if (along.x < 0.0f) {
                turned.x = -turned.x;
            }
            NuVecRotateY_(&turned, &turned, connection->yaw);
            packet->path_position.x = node->position.x + turned.x;
            packet->path_position.z = node->position.z + turned.z;
        }
        packet->path_position.y = node->position.y;
        packet->node = -1;
    }
    return 0;
}

void AISysGetCharacterPathPos(void *systemArg, void *objectArg, void *packetArg, s32 checks, s32 adjacent)
{
    struct aigpsys_s *system = systemArg;
    struct aigcobject_s *object = objectArg;
    struct aigcpacket_s *packet = packetArg;
    u8 checked[0x1fe0];
    f32 distance;
    struct aigppath_s *path;
    struct aigpcnx_s *current;
    struct aigpcnx_s *cnx;
    struct aigpnode_s *node;
    u8 direction;
    u8 other;
    s32 dir;
    s32 i;
    s32 remaining;

    aiClearChecked(checked);
    distance = 3.40282347e+38f;
    packet->flags.wasonpath = packet->flags.onpath;
    packet->flags.onpath = 0;
    packet->flags.bit3 = 0;
    if (system && system->pathsys && system->pathsys->count) {
        path = packet->path;
        if (!path) {
            AISysCharacterSetPath(packet, system->pathsys->active);
            AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, object->pos, 0, 0);
            packet->flags.next = (s32)path;
        }
        current = packet->cnx;
        if (current) {
            direction = packet->direction;
            if (AISysCharacterTestPathCnx(system, object, packet, current, direction, &distance, checked)) {
                return;
            }
            if (!(object->flags & 0x01000000) && (packet->target || packet->state || !adjacent)) {
                return;
            }
            node = &packet->path->nodes[current->nodes[direction]];
            for (i = 0; i < node->count; i++) {
                cnx = node->connections[i];
                if (cnx != current) {
                    dir = 1;
                    if (cnx->nodes[0] == current->nodes[direction]) {
                        dir = 0;
                    }
                    if (AISysCharacterTestPathCnx(system, object, packet, cnx, dir, &distance, checked)) {
                        return;
                    }
                }
            }
            node = &packet->path->nodes[current->nodes[direction == 0]];
            for (i = 0; i < node->count; i++) {
                cnx = node->connections[i];
                if (cnx != current) {
                    dir = 1;
                    if (cnx->nodes[0] == current->nodes[direction == 0]) {
                        dir = 0;
                    }
                    if (AISysCharacterTestPathCnx(system, object, packet, cnx, dir, &distance, checked)) {
                        return;
                    }
                }
            }
        }
        remaining = checks;
        if (remaining > packet->path->count) {
            remaining = packet->path->count;
        }
        while (remaining) {
            node = &packet->path->nodes[packet->flags.next];
            for (i = 0; i < node->count; i++) {
                if (AISysCharacterTestPathCnx(system, object, packet, node->connections[i], -1, &distance, checked)) {
                    return;
                }
            }
            remaining--;
            packet->flags.next = (packet->flags.next + 1) % packet->path->count;
        }
    } else {
        packet->flags.onpath = 0;
        AISysCharacterSetPath(packet, 0);
        AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, object->pos, 0, 0);
    }
}

static const char str_AIPathNodeDistanceToPathNode_SpecialRouteProblem[] =
    "AIPathNodeDistanceToPathNode: Problem with special route <%s>. Check nodes %d and %d";

f32 AIPathNodeDistanceToPathNode(struct airtpath_s *pathArg, s32 start, s32 dest, s32 routeIndex, s32 mask)
{
    struct aidnpath_s *path = (struct aidnpath_s *)pathArg;
    struct aidnnode_s *startnode;
    struct aidnnode_s *node;
    struct aidnnode_s *destination;
    struct aidncnx_s *cnx;
    struct aidncnx_s *previous;
    struct aidnroute_s *route;
    f32 *cached;
    f32 distance;
    f32 nearest;
    f32 first;
    f32 second;
    f32 candidate;
    s32 index;
    s32 i;
    u32 bit;
    u8 from;
    u8 to;
    u8 ci;

    distance = 0.0f;
    previous = 0;
    route = 0;
    cached = 0;
    if (!path->matrix) {
        return 3.4028235e38f;
    }
    if (start == dest) {
        return distance;
    }
    startnode = &path->nodes[start];
    destination = &path->nodes[dest];
    if (mask == 0 && routeIndex == 0xff) {
        if (startnode->cachenodes[0] == dest) {
            return startnode->cache[0];
        }
        if (startnode->cachenodes[1] == dest) {
            return startnode->cache[1];
        }
        startnode->cachenodes[1] = startnode->cachenodes[0];
        startnode->cache[1] = startnode->cache[0];
        startnode->cachenodes[0] = dest;
        cached = &startnode->cache[0];
        *cached = distance;
    }
    node = startnode;
    index = node - path->nodes;
    if (routeIndex != 0xff) {
        route = &path->routes[routeIndex];
        if (!((s32)((u64)node->membership >> routeIndex) & 1)) {
            return 3.4028235e38f;
        }
    }
    while (node != destination) {
        if (route) {
            if ((s32)((u64)destination->membership >> routeIndex) & 1) {
                from = route->noderoutes[index];
                if (from < route->routecount && (to = route->noderoutes[dest]) < route->routecount) {
                    ci = route->routenodes[from][to];
                } else {
                    NuWarningProlog((char *)"../gameapi.legogc/ai/aisys/ngc_obj/../aisys.c",
                        0xebb)((char *)str_AIPathNodeDistanceToPathNode_SpecialRouteProblem, route->name, index, dest);
                    ci = 0xff;
                }
            } else {
                nearest = 3.4028235e38f;
                for (i = 0; i < route->exitcount; i++) {
                    if (route->exitnodes[i] == start) {
                        first = 0.0f;
                    } else {
                        first = AIPathNodeDistanceToPathNode(pathArg, start, route->exitnodes[i], routeIndex, 0);
                    }
                    if (route->exitnodes[i] == dest) {
                        second = 0.0f;
                    } else {
                        second = AIPathNodeDistanceToPathNode(pathArg, route->exitnodes[i], dest, 0xff, (u32)((u64)1 << routeIndex));
                    }
                    candidate = first + second;
                    if (candidate < nearest) {
                        nearest = candidate;
                    }
                }
                if (nearest != 3.4028235e38f) {
                    distance += nearest;
                    break;
                }
                if (cached) {
                    *cached = 3.4028235e38f;
                }
                return 3.4028235e38f;
            }
        } else {
            ci = path->matrix[index][dest];
        }
        if (ci == 0xff) {
            if (cached) {
                *cached = 3.4028235e38f;
            }
            return 3.4028235e38f;
        }
        cnx = node->connections[ci];
        if (!cnx) {
            return 3.4028235e38f;
        }
        if (cnx->routemask & mask) {
            if (cached) {
                *cached = 3.4028235e38f;
            }
            return 3.4028235e38f;
        }
        if (previous == cnx) {
            break;
        }
        previous = cnx;
        if (index == cnx->nodes[0]) {
            index = cnx->nodes[1];
        } else {
            index = cnx->nodes[0];
        }
        distance += cnx->distance;
        node = &path->nodes[index];
    }
    if (cached) {
        *cached = distance;
    }
    return distance;
}

u8 *AIPAthFindPathCnx(void *sysArg, void *pathArg, char *fromName, char *toName, s32 *direction)
{
    struct aisysroot_s *sys = sysArg;
    struct aipath_s *path = pathArg;
    struct aipathnode_s *from, *to;
    s32 index, i;

    if (!path) {
        if (sys && sys->paths && sys->paths->count) path = sys->paths->active;
    }
    if (path) {
        from = aiPathFindNode(sys, path, fromName);
        to = aiPathFindNode(sys, path, toName);
        if (from && to && from != to) {
            index = to - path->nodes;
            for (i = 0; i < from->count; i++) {
                if (from->connections[i][0] == index) {
                    *direction = 1;
                    return from->connections[i];
                }
                if (from->connections[i][1] == index) {
                    *direction = 0;
                    return from->connections[i];
                }
            }
        }
    }
    return 0;
}

void AIPathNodeUpdatePos(void *system, struct aiprocesspath_s *pathArg, struct aiprocessnode_s *nodeArg)
{
    struct aiupdpath_s *path = (struct aiupdpath_s *)pathArg;
    struct aiupdnode_s *node = (struct aiupdnode_s *)nodeArg;
    struct aiupdnode_s *other;
    struct aiupdcnx_s *cnx;
    struct aiupdvec_s prev;
    struct aiupdvec_s dir;
    struct aiupdanim_s *anim;
    void *mtx;
    s32 index;
    s32 i;
    if (node->special) {
        index = node - path->nodes;
        if (!((path->updated[index / 8] >> (index % 8)) & 1)) {
            path->updated[index / 8] |= 1 << (index % 8);
            if (node->flags & 4) {
                if (!NuSpecialGetVisibility(node->handle)) {
                    return;
                }
                node->flags &= ~4;
                for (i = 0; i < node->count; i++) {
                    cnx = node->connections[i];
                    if (cnx->nodes[0] == index) {
                        other = &path->nodes[cnx->nodes[1]];
                    } else {
                        other = &path->nodes[cnx->nodes[0]];
                    }
                    if (!(other->flags & 4)) {
                        cnx->flags[0] &= ~0x10000000;
                        cnx->flags[1] &= ~0x10000000;
                    }
                }
            } else if (!NuSpecialGetVisibility(node->handle)) {
                if ((!lbl_80408D4C) || (!((s32 (*)(void *, void *))lbl_80408D4C)(system, node->handle))) {
                    node->flags |= 4;
                    for (i = 0; i < node->count; i++) {
                        cnx = node->connections[i];
                        cnx->flags[0] |= 0x10000000;
                        cnx->flags[1] |= 0x10000000;
                    }

                    return;
                }
            }
            prev = *((struct aiupdvec_s *)node->pos);
            mtx = NuSpecialGetDrawMtx(node->handle);
            NuVecMtxTransform(node->pos, node->spos, mtx);
            node->minh = node->pos[1] + node->minoff;
            node->maxh = node->pos[1] + node->maxoff;
            for (i = 0; i < node->count; i++) {
                cnx = node->connections[i];
                if (cnx->nodes[0] == index) {
                    other = &path->nodes[cnx->nodes[1]];
                    cnx->dist = NuVecXZDist(other->pos, node->pos, &dir);
                    cnx->rotation = NuAtan2(dir.x, dir.z) * 10430.378f;
                } else {
                    other = &path->nodes[cnx->nodes[0]];
                    cnx->dist = NuVecXZDist(node->pos, other->pos, &dir);
                    cnx->rotation = NuAtan2(dir.x, dir.z) * 10430.378f;
                }
                if (cnx->maxdist != 0.0f) {
                    if (cnx->dist > ((cnx->maxdist + node->radius) + other->radius)) {
                        cnx->flags[0] |= 0x08000000;
                        cnx->flags[1] |= 0x08000000;
                    } else {
                        cnx->flags[0] &= ~0x08000000;
                        cnx->flags[1] &= ~0x08000000;
                    }
                }
            }

            if (((node->pos[0] != prev.x) || (node->pos[1] != prev.y)) || (node->pos[2] != prev.z)) {
                node->flags |= 2;
            } else if (((anim = NuSpecialGetInstAnim(node->handle)) && (anim->flags < 0)) && (anim->speed != 0.0f)) {
                node->flags |= 2;
            } else {
                node->flags &= ~2;
            }
        }
    }
}

#define SET_PLACE(info, cnx, position, is_narrow) \
    if (info) { \
        (info)->on_path = 1; \
        (info)->narrow = is_narrow; \
        (info)->end = 0; \
        (info)->connection = cnx; \
        (info)->along = (position).z / (cnx)->length; \
        (info)->across = (position).x; \
    }

int WithinConnection(aisys_s *system, NUVEC *position, AIPATH_s *path, AIPATHCNX_s *connection, int on_ground,
                 AIPATHCNX_s *last, int way, int index, AIPATHINFO_s *place, unsigned char (*tested)[32], float radius) {
    NUVEC along;
    NUVEC delta;
    NUVEC turned;
    NUVEC offset;
    AIPATHNODE_s *node;
    AIPATHNODE_s *other;
    float width;
    float other_width;
    float low;
    float high;
    float distance;
    float t;
    float far_side;
    int narrow;
    int angle;

    if (tested) {
        if (tested[connection->ends[1]][connection->ends[0] / 8] & NODE_BIT(connection->ends[0])) {
            return 0;
        }
        tested[connection->ends[1]][connection->ends[0] / 8] |= NODE_BIT(connection->ends[0]);
        tested[connection->ends[0]][connection->ends[1] / 8] |= NODE_BIT(connection->ends[1]);
    }

    if (way != NO_WAY && last && !HAS_WAY(connection->ways, way)) {
        node = 0;
        if (last->ends[0] == connection->ends[0]) {
            node = &path->nodes[last->ends[0]];
        } else if (last->ends[0] == connection->ends[1]) {
            node = &path->nodes[last->ends[0]];
        } else if (last->ends[1] == connection->ends[0]) {
            node = &path->nodes[last->ends[1]];
        } else if (last->ends[1] == connection->ends[1]) {
            node = &path->nodes[last->ends[1]];
        }
        if (!node || !HAS_WAY(node->way_junctions, way)) {
            return 0;
        }
    }
    narrow = 0;
    node = &path->nodes[connection->ends[0]];
    other = &path->nodes[connection->ends[1]];

    if (node->radius > radius + pathtol) {
        width = node->radius - radius;
    } else {
        narrow = 1;
        width = node->radius;
    }
    if (other->radius > radius + pathtol) {
        other_width = other->radius - radius;
    } else {
        narrow = 1;
        other_width = other->radius;
    }
    if (node->has_special && !(path->moved[connection->ends[0] / 8] & NODE_BIT(connection->ends[0]))) {
        AIPathNodeUpdatePos_(system, path, node);
    }
    if (other->has_special && !(path->moved[connection->ends[1] / 8] & NODE_BIT(connection->ends[1]))) {
        AIPathNodeUpdatePos_(system, path, other);
    }

    offset.x = position->x - node->position.x;
    offset.z = position->z - node->position.z;
    NuVecRotateY_(&along, &offset, -connection->yaw);

    if (connection->length < NuFabs(other_width - width)) {
        if (other_width > width) {
            node = other;
            width = other_width;
        }
        if (position->y < node->low || position->y > node->high) {
            return 0;
        }
        offset.x = position->x - node->position.x;
        offset.z = position->z - node->position.z;
        distance = offset.x * offset.x + offset.z * offset.z;
        if (distance <= width * width) {
            SET_PLACE(place, connection, along, narrow);
            return 1;
        }
        return 0;
    }
    if (along.x < 0.0f) {
        if (-along.x > width && -along.x > other_width) {
            return 0;
        }
    } else if (along.x > width && along.x > other_width) {
        return 0;
    }
    if (along.z < -width) {
        return 0;
    }
    if (along.z > connection->length + other_width) {
        return 0;
    }

    angle = NuASin((other_width - width) / connection->length);
    turned = along;
    if (turned.x < 0.0f) {
        turned.x = -turned.x;
    }
    NuVecRotateY_(&turned, &turned, -angle);

    if (turned.z < 0.0f) {
        if (position->y < node->low || position->y > node->high) {
            return 0;
        }
        distance = NuVecXZDistSqr(position, &node->position, &delta);
        if (distance <= width * width) {
            SET_PLACE(place, connection, along, narrow);
            return 1;
        }
        return 0;
    }
    far_side = connection->length * NuCosApprox_(angle);
    if (turned.z > far_side) {
        if (position->y < other->low || position->y > other->high) {
            return 0;
        }
        distance = NuVecXZDistSqr(position, &other->position, &delta);
        if (distance <= other_width * other_width) {
            SET_PLACE(place, connection, along, narrow);
            return 1;
        }
        return 0;
    }

    if (along.z < width) {
        low = node->low;
        high = node->high;
    } else if (along.z > connection->length - other_width) {
        low = other->low;
        high = other->high;
    } else {
        t = (along.z - width) / (connection->length - (width + other_width));
        low = other->low * t + node->low * (1.0f - t);
        high = other->high * t + node->high * (1.0f - t);
    }
    if (position->y < low || position->y > high) {
        return 0;
    }
    if (turned.x < width) {
        SET_PLACE(place, connection, along, narrow);
        return 1;
    }
    return 0;
}

void AISysCharacterSetPathCnx(struct aiscxpacket_s *packet, f32 *position, struct aiscxcnx_s *cnx, s32 direction)
{
    struct aiscxvec_s rotated;
    struct aiscxvec_s delta;
    struct aiscxnode_s *node;
    u32 flags;

    if (cnx && packet->owner) {
        if (packet->connection == cnx && packet->direction == direction && (packet->flags & 0xa000) != 0x8000) return;
        flags = cnx->flags[direction];
        if (flags) {
            if (flags & 0x98000000) {
                aiSysFindRoute(packet);
                return;
            }
            if (!(flags & packet->caps)) return;
        }
        if (packet->connection != cnx || packet->direction != direction) {
            packet->direction = direction;
            packet->state = 0;
            packet->connection = cnx;
            node = &packet->path->nodes[cnx->nodes[0]];
            delta.x = position[0] - node->pos[0];
            delta.z = position[2] - node->pos[2];
            NuVecRotateY(&rotated, &delta, -cnx->rotation);
            packet->dist = rotated.z / cnx->dist;
            packet->width = rotated.x;
            packet->flags &= ~0x2000;
        }
        if ((packet->flags & 0xa000) == 0x8000) {
            if (packet->route != 0xff && !((s32)((u64)packet->connection->mask >> packet->route) & 1)) packet->route = 0xff;
            if (packet->route == 0xff) aiSysFindRoute(packet);
            packet->flags |= 0x2000;
        }
    } else {
        packet->connection = cnx;
        packet->route = 0xff;
        packet->next = 0;
    }
}

void AISysGetPathPos(struct aigpsys_s *system, f32 *pos, struct aigpinfo_s *info, struct aigppath_s *path, s32 checks)
{
    u8 checked[0x1fe0];
    struct aigpcnx_s *current;
    struct aigpnode_s *node;
    s32 i;
    s32 remaining;
    s32 zero;

    aiClearChecked(checked);
    info->onpath = 0;
    if (system && system->pathsys && system->pathsys->count) {
        if (!path) {
            path = system->pathsys->active;
        }
        if (info->path != path) {
            zero = 0;
            info->path = path;
            info->cnx = (void *)zero;
            info->next = zero;
        }
        current = info->cnx;
        if (current) {
            if (WithinConnection(system, pos, (struct aiinspath_s *)path, (struct aiinscnx_s *)current, 1, 0, 0xff,
                0xff, info, checked, 0.0f)) {
                return;
            }
            node = &info->path->nodes[current->nodes[info->direction]];
            for (i = 0; i < node->count; i++) {
                if (node->connections[i] != current && WithinConnection(system, pos, (struct aiinspath_s *)path,
                    (struct aiinscnx_s *)node->connections[i], 1, 0, 0xff, 0xff, info, checked, 0.0f)) {
                    return;
                }
            }
            node = &info->path->nodes[current->nodes[info->direction == 0]];
            for (i = 0; i < node->count; i++) {
                if (node->connections[i] != current && WithinConnection(system, pos, (struct aiinspath_s *)path,
                    (struct aiinscnx_s *)node->connections[i], 1, 0, 0xff, 0xff, info, checked, 0.0f)) {
                    return;
                }
            }
        }
        remaining = checks;
        if (remaining > info->path->count) {
            remaining = info->path->count;
        }
        while (remaining) {
            node = &info->path->nodes[info->next];
            for (i = 0; i < node->count; i++) {
                if (WithinConnection(system, pos, (struct aiinspath_s *)path, (struct aiinscnx_s *)node->connections[i],
                    1, 0, 0xff, 0xff, info, checked, 0.0f)) {
                    return;
                }
            }
            info->next = (info->next + 1) % info->path->count;
            remaining--;
        }
    }
}

struct airtcnx_s *GetNextConnection(struct airtpacket_s *packet, s32 *direction)
{
    struct airtcnx_s *cnx = 0;
    s32 exitNode = 0;

    struct airtnode_s *goal = packet->goal;

    if (goal) {
        struct airtpath_s *path = packet->path;
        struct airtnode_s *nodes = path->nodes;
        s32 start = packet->cnx->nodes[packet->direction == 0];
        s32 dest = goal - nodes;
        s32 index = ((struct aidnpath_s *)path)->matrix[start][dest];
        struct airtnode_s *node = &nodes[start];
        s32 routeIndex;

        if (index < node->count) {
            cnx = node->connections[index];
            if (cnx->nodes[0] == start) {
                *direction = 0;
            } else {
                *direction = 1;
            }
        }
        routeIndex = packet->route;
        if (routeIndex != 0xff) {
            struct aidnroute_s *route;
            struct airtnode_s *destNode;
            s32 reverse;

            if (!((s32)((u64)node->membership >> routeIndex) & 1)) {
                goto no_connection;
            }
            if ((s32)((u64)node->boundary >> routeIndex) & 1) {
                if (!cnx || !((s32)((u64)cnx->routemask >> routeIndex) & 1)) {
                    goto done;
                }
            }
            route = &((struct aidnpath_s *)packet->path)->routes[routeIndex];
            destNode = &packet->path->nodes[dest];
            cnx = 0;
            if ((s32)((u64)destNode->membership >> routeIndex) & 1) {
                index = route->routenodes[route->noderoutes[start]][route->noderoutes[dest]];
            } else {
                f32 nearest = 3.4028235e38f;
                s32 i;

                for (i = 0; i < route->exitcount; i++) {
                    f32 first = AIPathNodeDistanceToPathNode(packet->path, start, route->exitnodes[i], packet->route, 0);
                    f32 distance = first + AIPathNodeDistanceToPathNode(packet->path, route->exitnodes[i], dest, 0xff,
                                                    (u32)((u64)1 << packet->route));

                    if (distance < nearest) {
                        nearest = distance;
                        exitNode = route->exitnodes[i];
                    }
                }
                if (nearest == 3.4028235e38f) {
no_connection:
                    return 0;
                }
                index = route->routenodes[route->noderoutes[start]][route->noderoutes[exitNode]];
            }
            if (index < node->count) {
                cnx = node->connections[index];
                if (cnx->nodes[0] == start) {
                    /* Reuse the exit-node temporary after the route lookup. */
                    exitNode = 0;
                    reverse = exitNode;
                } else {
                    reverse = 1;
                }
                *direction = reverse;
            }
        }
done:
        return cnx;
    }
    goto no_connection;
}

u32 CalculateRightIntersection(struct aiinsobject_s *objectArg, struct aiinscnx_s *cnxArg, struct aiinscnx_s *targetArg, s32 first, s32 second, struct aiinsnode_s *beforeArg, struct aiinsnode_s *sharedArg, struct aiinsnode_s *afterArg, void *result)
{
    struct aiinsobjrad_s *object = (struct aiinsobjrad_s *)objectArg;
    struct aiinscnxd_s *cnx = (struct aiinscnxd_s *)cnxArg;
    struct aiinscnxd_s *target = (struct aiinscnxd_s *)targetArg;
    struct aiinsnoder_s *before = (struct aiinsnoder_s *)beforeArg;
    struct aiinsnoder_s *shared = (struct aiinsnoder_s *)sharedArg;
    struct aiinsnoder_s *after = (struct aiinsnoder_s *)afterArg;
    struct aiinsvec_s firstStart;
    struct aiinsvec_s firstEnd;
    struct aiinsvec_s secondStart;
    struct aiinsvec_s secondEnd;
    struct aiinsvec_s firstOrigin;
    struct aiinsvec_s firstDir;
    struct aiinsvec_s secondOrigin;
    struct aiinsvec_s secondDir;
    f32 firstParam;
    f32 secondParam;
    f32 clearance;
    f32 beforeRadius;
    f32 sharedRadius;
    f32 afterRadius;
    s32 angle;

    clearance = object->radius + lbl_80408D5C;
    beforeRadius = before->radius - clearance;
    if (beforeRadius < 0.0f) {
        beforeRadius = 0.0f;
    }
    sharedRadius = shared->radius - clearance;
    if (sharedRadius < 0.0f) {
        sharedRadius = 0.0f;
    }
    afterRadius = after->radius - clearance;
    if (afterRadius < 0.0f) {
        afterRadius = 0.0f;
    }
    firstStart.x = beforeRadius;
    firstStart.y = 0.0f;
    firstStart.z = 0.0f;
    firstEnd.x = beforeRadius;
    firstEnd.y = 0.0f;
    firstEnd.z = cnx->dist;
    angle = NuAngAdd(first, fn_8000AEC4((sharedRadius - beforeRadius) / cnx->dist));
    NuVecRotateY(&firstStart, &firstStart, angle);
    NuVecRotateY(&firstEnd, &firstEnd, angle);
    NuVecAdd(&firstStart, &firstStart, &before->pos);
    NuVecAdd(&firstEnd, &firstEnd, &before->pos);
    secondStart.x = -afterRadius;
    secondStart.y = 0.0f;
    secondStart.z = 0.0f;
    secondEnd.x = -afterRadius;
    secondEnd.y = 0.0f;
    secondEnd.z = target->dist;
    angle = NuAngSub(second, fn_8000AEC4((sharedRadius - afterRadius) / target->dist));
    NuVecRotateY(&secondStart, &secondStart, angle);
    NuVecRotateY(&secondEnd, &secondEnd, angle);
    NuVecAdd(&secondStart, &secondStart, &after->pos);
    NuVecAdd(&secondEnd, &secondEnd, &after->pos);
    firstOrigin = firstStart;
    NuVecSub(&firstDir, &firstEnd, &firstOrigin);
    secondOrigin = secondStart;
    NuVecSub(&secondDir, &secondEnd, &secondOrigin);
    if (NuMtlGet3dBuffer(&firstOrigin, &firstDir, &secondOrigin, &secondDir, &firstParam, &secondParam) && firstParam >= 0.0f && secondParam >= 0.0f && firstParam <= 1.0f && secondParam <= 1.0f) {
        NuVecScale(&firstDir, &firstDir, firstParam);
        NuVecAdd(result, &firstOrigin, &firstDir);
        return 1;
    }
    return 0;
}

u32 CalculateIntersection(void *system, struct aiinspacket_s *packet, struct aiinsobject_s *object, struct aiinscnx_s *cnx, struct aiinscnx_s *target)
{
    struct aiinspath_s *path;
    struct aiinsnode_s *before;
    struct aiinsnode_s *shared;
    struct aiinsnode_s *after;
    s32 first;
    s32 second;

    if (cnx == packet->cnx && target == packet->target) {
        return packet->m.bits.right | packet->m.bits.left;
    }
    {
        packet->m.flags &= ~0x06000000;
        packet->cnx = cnx;
        packet->target = target;
        path = packet->path;
        if (cnx->nodes[0] == target->nodes[0]) {
            before = &path->nodes[cnx->nodes[1]];
            shared = &path->nodes[cnx->nodes[0]];
            after = &path->nodes[target->nodes[1]];
            first = NuAngAdd(cnx->rotation, 0x8000);
            second = NuAngAdd(target->rotation, 0x8000);
        } else if (cnx->nodes[0] == target->nodes[1]) {
            before = &path->nodes[cnx->nodes[1]];
            shared = &path->nodes[cnx->nodes[0]];
            after = &path->nodes[target->nodes[0]];
            first = NuAngAdd(cnx->rotation, 0x8000);
            second = target->rotation;
        } else if (cnx->nodes[1] == target->nodes[0]) {
            before = &path->nodes[cnx->nodes[0]];
            shared = &path->nodes[cnx->nodes[1]];
            after = &path->nodes[target->nodes[1]];
            first = cnx->rotation;
            second = NuAngAdd(target->rotation, 0x8000);
        } else if (cnx->nodes[1] == target->nodes[1]) {
            before = &path->nodes[cnx->nodes[0]];
            shared = &path->nodes[cnx->nodes[1]];
            after = &path->nodes[target->nodes[0]];
            first = cnx->rotation;
            second = target->rotation;
        } else {
            return 0;
        }
        if (WithinConnection(system, after->pos, path, cnx, 1, cnx, packet->route, object->field291, 0, 0, 0.0f)) {
            return 0;
        }
        packet->m.bits.right = CalculateRightIntersection(object, cnx, target, first, second, before, shared, after, packet->right);
        packet->m.bits.left = CalculateRightIntersection(object, target, cnx, second, first, after, shared, before, packet->left);
    }
    return packet->m.bits.right | packet->m.bits.left;
}

void AIFormationFollow(struct aiffpacket_s *packet)
{
    struct aiffgroup_s *group = packet->group;
    struct aiffrow_s *row;
    u8 column;
    struct aiffvec_s destination;
    struct aiffvec_s offset;
    f32 colOffset;
    s32 half;

    if (packet->row < group->rowcount) {
        row = &group->rows[packet->row];
        half = (packet->column + 1) / 2;
        column = packet->column;
        if (packet->m.flags & 0x40) {
            if (group->across & 1) offset.x = 0.0f; else offset.x = -(group->spacing * 0.5f);
            if (packet->group->flags & 0x20000000) offset.x = -offset.x;
        } else {
            colOffset = group->spacing * half;
            offset.x = (column & 1) ? -colOffset : colOffset;
            if (packet->group->flags & 0x20000000) offset.x = -offset.x;
        }
        offset.y = 0.0f;
        offset.z = 0.0f;
        NuVecRotateY(&offset, &offset, row->yrot);
        NuVecAdd(&destination, &offset, row->pos);
        packet->m.move.follow = 1;
        aiFFMoveInstruction(packet, &destination, 0.0f, &row->info, 5, 0.0f);
        packet->actionpos[0] = 0.0f;
        packet->actionpos[1] = 0.0f;
        packet->actionpos[2] = 100.0f;
        NuVecRotateY(packet->actionpos, packet->actionpos, row->yrot);
        NuVecAdd(packet->actionpos, packet->actionpos, row->pos);
        packet->look = packet->actionpos;
    }
}

s32 RowMoveWander(struct airowgroup_s *group, struct airow_s *row,
                struct airow_s *previous, struct airowobject_s *leader)
{
    struct aiffvec_s rotated;
    struct aiffvec_s offset;
    struct aiffvec_s centre;
    struct aiffvec_s *position;
    struct aiwdcnx_s *current;
    struct aiwdcnx_s *next;
    struct aiwdnode_s *node;
    struct aiwdnode_s *nodes;
    struct aiwdcnx_s *candidate;
    struct aiwdcnx_s *replacement;
    s32 count;
    struct airowobject_s *member, *reverse;
    s32 nodeIndex;
    s32 offsetIndex, sourceNodeIndex, nextNodeIndex;
    struct aiwdcnx_s *turnConnection, *turnNext;
    struct aiwdcnx_s *currentNext, *begin;
    struct aiwdcnx_s *postNext;
    struct aiwdnode_s *other;
    struct aiwdcnx_s *initialNext;
    s32 first;
    s32 direction;
    s32 currentAngle;
    s32 angle;
    s32 step;
    s32 i;
    u8 route;
    f32 distance;

    if (!row->connection) {
        return 0;
    }
    current = row->connection;
    nodeIndex = current->nodes[row->direction == 0];
    node = &row->path->nodes[nodeIndex];
    initialNext = row->next;
    if (!initialNext) {
        if (previous) {
            replacement = previous->connection;
            if (current == replacement) {
                replacement = previous->next;
            }
        } else {
            first = NuRandInt() % node->count;
            for (i = 0; i < node->count; i++) {
                candidate = node->connections[(i + first) % node->count];
                row->next = candidate;
                if (candidate != row->connection) {
                    route = leader->packet->route;
                    if (route == 0xff || ((s32)((u64)candidate->routemask >> route) & 1) ||
                        ((s32)((u64)node->boundarymask >> route) & 1)) {
                        next = row->next;
                        direction = 1;
                        if (next->nodes[0] == nodeIndex) {
                            direction = 0;
                        }
                        other = &row->path->nodes[next->nodes[direction ^ 1]];
                        if (other->approachRadius > group->radius && !next->blocked[direction]) {
                            break;
                        }
                    }
                }
                row->next = 0;
            }
            if (row->next) {
                goto nextReady;
            }
            replacement = row->connection;
        }
        /* Keep the store separate from the following null check. */
        *(struct aiwdcnx_s *volatile *)&row->next = replacement;
        if (!row->next) {
            return 0;
        }
    nextReady:
        direction = 1;
        postNext = row->next;
        if (postNext->nodes[0] == nodeIndex) {
            direction = 0;
        }
        if (postNext->blocked[direction] == 0) {
            if (row->direction) {
                currentAngle = NuAngAdd(0x8000, row->connection->rotation);
            } else {
                currentAngle = row->connection->rotation;
            }
            offsetIndex = row->direction;
            turnConnection = row->connection;
            turnNext = row->next;
            sourceNodeIndex = turnConnection->nodes[offsetIndex == 0];
            nextNodeIndex = turnNext->nodes[0];
            if (sourceNodeIndex == nextNodeIndex) {
                row->nextDirection = 0;
                angle = turnNext->rotation;
            } else {
                row->nextDirection = 1;
                angle = NuAngAdd(0x8000, turnNext->rotation);
            }
            if (NuAngSub(angle, currentAngle) < 0) {
                row->flags |= 0x80000000;
            } else {
                row->flags &= ~0x80000000;
            }
        }
        if (!row->next) {
            return 0;
        }
    }
    offset.y = 0.0f;
    offset.z = 0.0f;
    if (row->flags & 0x80000000) {
        offset.x = -group->radius;
    } else {
        offset.x = group->radius;
    }
    NuVecRotateY(&rotated, &offset, row->rotation);
    NuVecAdd(&centre, &rotated, &row->position);

    if (!(row->flags & 0x40000000)) {
        begin = row->connection;
        currentNext = row->next;
        if (begin == currentNext) {
            node = &row->path->nodes[currentNext->nodes[row->direction == 0]];
            distance = fn_8000CDFC(&row->position, &node->position, &rotated);
            if (distance < node->radiusSquared) {
                i = 0;
                if (i < group->rowCount) {
                    do {
                        group->rows[i].next = 0;
                        group->rows[i].rotation = NuAngAdd(group->rows[i].rotation, 0x8000);
                        group->rows[i].direction = !group->rows[i].direction;
                    } while (++i < group->rowCount);
                }
                group->leader = 0;
                group->flags.bits.reversed = !group->flags.bits.reversed;
                if (group->flags.bits.reversed) {
                    i = group->memberCount - 1;
                    if (i >= 0) {
                        do {
                            reverse = group->members[i];
                            if (reverse && (reverse->flags & 0x80080000) == 0x80080000 &&
                                !reverse->field28f) {
                                group->leader = reverse;
                                goto reversed;
                            }
                        } while (--i >= 0);
                    }
                } else {
                    count = group->memberCount;
                    i = 0;
                    if (i < count) {
                        do {
                            member = group->members[i];
                            if (member->object && (member->flags & 0x80080000) == 0x80080000 &&
                                !member->field28f) {
                                group->leader = member;
                                goto reversed;
                            }
                        } while (++i < group->memberCount);
                    }
                }
            reversed:
                return 1;
            }
        } else {
            nodes = row->path->nodes;
            other = &nodes[currentNext->nodes[0]];
            distance = fn_8000BDD0(&other->position, &nodes[currentNext->nodes[1]].position, &centre);
            if (distance <= group->radius * group->radius) {
                row->flags |= 0x40000000;
            }
        }
    }
    if (row->flags & 0x40000000) {
        angle = row->next->rotation;
        if (row->nextDirection) {
            angle = NuAngAdd(angle, 0x8000);
        }
        angle = NuAngSub(angle, row->rotation);
        step = group->rotationSpeed;
        if (angle > step) {
            angle = step;
        } else if (angle < -step) {
            angle = -step;
        } else {
            row->flags &= ~0x40000000;
            row->connection = row->next;
            row->direction = row->nextDirection;
            row->next = 0;
        }
        row->rotation = NuAngAdd(angle, row->rotation);
        NuVecRotateY(&rotated, &offset, row->rotation);
        NuVecSub(&row->position, &centre, &rotated);
    } else if (!(group->flags.word & 0x08000000)) {
        position = &row->position;
        angle = row->connection->rotation;
        if (row->direction) {
            angle = NuAngAdd(angle, 0x8000);
        }
        angle = NuAngSub(angle, row->rotation);
        step = group->rotationSpeed;
        if (angle > step) {
            angle = step;
        } else if (angle < -step) {
            angle = -step;
        }
        row->rotation = NuAngAdd(angle, row->rotation);
        rotated.x = 0.0f;
        rotated.y = 0.0f;
        rotated.z = 0.0f;
        if (lbl_80408D38) {
            rotated.z = ((f32 (*)(struct airowobject_s *))lbl_80408D38)(leader);
        }
        NuVecRotateY(&rotated, &rotated, row->rotation);
        NuVecAdd(position, position, &rotated);
        row->position.y = leader->position.y;
    }
    return 0;
}

s32 RowMoveTowards(struct airowgroup_s *group, struct airow_s *row,
                struct airow_s *previous, struct airowobject_s *leader)
{
    struct aiffvec_s rotated;
    struct aiffvec_s offset;
    struct aiffvec_s centre;
    struct aiffvec_s *position;
    struct aiwdpath_s *path;
    struct aiwdcnx_s *current;
    struct aiwdnode_s *node;
    struct aiwdnode_s *nodes;
    struct aiwdcnx_s *candidate;
    struct aiwdcnx_s *replacement;
    struct airowpacket_s *leaderPacket;
    s32 count;
    struct airowobject_s *member, *reverse;
    u8 nodeIndex;
    u8 fromNode;
    u8 cnxIdx;
    s32 offsetIndex, sourceNodeIndex, nextNodeIndex;
    struct aiwdcnx_s *turnConnection, *turnNext;
    struct aiwdcnx_s *currentNext, *begin;
    struct aiwdcnx_s *postNext;
    struct aiwdnode_s *other;
    s32 direction;
    s32 currentAngle;
    s32 angle;
    s32 step;
    s32 i;
    f32 distance;

    if (row->connection) {
        current = row->connection;
        nodeIndex = current->nodes[row->direction == 0];
        path = row->path;
        if (!row->next) {
            if (previous) {
                replacement = previous->connection;
                if (current == replacement) {
                    replacement = previous->next;
                }
                row->next = replacement;
            } else {
                if (group->leader) {
                    leaderPacket = group->leader->packet;
                    if (leaderPacket->targetPath == path) {
                        fromNode = nodeIndex;
                        if (leaderPacket->targetT > 0.5f) {
                            nodeIndex = leaderPacket->targetCnx->nodes[1];
                        } else {
                            nodeIndex = leaderPacket->targetCnx->nodes[0];
                        }
                        cnxIdx = path->routeTable[fromNode][nodeIndex];
                        if (cnxIdx != 0xff) {
                            candidate = path->nodes[fromNode].connections[cnxIdx];
                            row->next = candidate;
                            direction = 1;
                            if (candidate->nodes[0] == fromNode) {
                                direction = 0;
                            }
                            if (candidate->blocked[direction]) {
                                row->next = 0;
                            }
                        }
                    }
                }
            }
            postNext = row->next;
            if (!postNext) {
                goto noNext;
            }
            {
                direction = 1;
                if (postNext->nodes[0] == nodeIndex) {
                    direction = 0;
                }
                if (postNext->blocked[direction] == 0) {
                    if (row->direction) {
                        currentAngle = NuAngAdd(0x8000, row->connection->rotation);
                    } else {
                        currentAngle = row->connection->rotation;
                    }
                    offsetIndex = row->direction;
                    turnConnection = row->connection;
                    turnNext = row->next;
                    sourceNodeIndex = turnConnection->nodes[offsetIndex == 0];
                    nextNodeIndex = turnNext->nodes[0];
                    if (sourceNodeIndex == nextNodeIndex) {
                        row->nextDirection = 0;
                        angle = turnNext->rotation;
                    } else {
                        row->nextDirection = 1;
                        angle = NuAngAdd(0x8000, turnNext->rotation);
                    }
                    if (NuAngSub(angle, currentAngle) < 0) {
                        row->flags |= 0x80000000;
                    } else {
                        row->flags &= ~0x80000000;
                    }
                }
            }
        }
        if (row->next) {
            offset.y = 0.0f;
            offset.z = 0.0f;
            if (row->flags & 0x80000000) {
                offset.x = -group->radius;
            } else {
                offset.x = group->radius;
            }
            NuVecRotateY(&rotated, &offset, row->rotation);
            NuVecAdd(&centre, &rotated, &row->position);

            if (!(row->flags & 0x40000000)) {
                begin = row->connection;
                currentNext = row->next;
                if (begin == currentNext) {
                    node = &row->path->nodes[currentNext->nodes[row->direction == 0]];
                    distance = fn_8000CDFC(&row->position, &node->position, &rotated);
                    if (distance < node->radiusSquared) {
                        i = 0;
                        if (i < group->rowCount) {
                            do {
                                group->rows[i].next = 0;
                                group->rows[i].rotation = NuAngAdd(group->rows[i].rotation, 0x8000);
                                group->rows[i].direction = !group->rows[i].direction;
                            } while (++i < group->rowCount);
                        }
                        group->leader = 0;
                        group->flags.bits.reversed = !group->flags.bits.reversed;
                        if (group->flags.bits.reversed) {
                            i = group->memberCount - 1;
                            if (i >= 0) {
                                do {
                                    reverse = group->members[i];
                                    if (reverse && (reverse->flags & 0x80080000) == 0x80080000 &&
                                        !reverse->field28f) {
                                        group->leader = reverse;
                                        goto reversed;
                                    }
                                } while (--i >= 0);
                            }
                        } else {
                            count = group->memberCount;
                            i = 0;
                            if (i < count) {
                                do {
                                    member = group->members[i];
                                    if (member->object && (member->flags & 0x80080000) == 0x80080000 &&
                                        !member->field28f) {
                                        group->leader = member;
                                        goto reversed;
                                    }
                                } while (++i < group->memberCount);
                            }
                        }
                    reversed:
                        return 1;
                    }
                } else {
                    nodes = row->path->nodes;
                    other = &nodes[currentNext->nodes[0]];
                    distance = fn_8000BDD0(&other->position, &nodes[currentNext->nodes[1]].position, &centre);
                    if (distance <= group->radius * group->radius) {
                        row->flags |= 0x40000000;
                    }
                }
            }
            if (row->flags & 0x40000000) {
                angle = row->next->rotation;
                if (row->nextDirection) {
                    angle = NuAngAdd(angle, 0x8000);
                }
                angle = NuAngSub(angle, row->rotation);
                step = group->rotationSpeed;
                if (angle > step) {
                    angle = step;
                } else if (angle < -step) {
                    angle = -step;
                } else {
                    row->flags &= ~0x40000000;
                    row->connection = row->next;
                    row->direction = row->nextDirection;
                    row->next = 0;
                }
                row->rotation = NuAngAdd(angle, row->rotation);
                NuVecRotateY(&rotated, &offset, row->rotation);
                NuVecSub(&row->position, &centre, &rotated);
            } else if (!(group->flags.word & 0x08000000)) {
                position = &row->position;
                angle = row->connection->rotation;
                if (row->direction) {
                    angle = NuAngAdd(angle, 0x8000);
                }
                angle = NuAngSub(angle, row->rotation);
                step = group->rotationSpeed;
                if (angle > step) {
                    angle = step;
                } else if (angle < -step) {
                    angle = -step;
                }
                row->rotation = NuAngAdd(angle, row->rotation);
                rotated.x = 0.0f;
                rotated.y = 0.0f;
                rotated.z = 0.0f;
                if (lbl_80408D38) {
                    rotated.z = ((f32 (*)(struct airowobject_s *))lbl_80408D38)(leader);
                }
                NuVecRotateY(&rotated, &rotated, row->rotation);
                NuVecAdd(position, position, &rotated);
                row->position.y = leader->position.y;
            }
        } else {
        noNext:
            if (row->direction) {
                if (row->t < 0.0f) {
                    return 1;
                }
            } else {
                if (row->t > 1.0f) {
                    return 1;
                }
            }
            angle = row->connection->rotation;
            if (row->direction) {
                angle = NuAngAdd(angle, 0x8000);
            }
            angle = NuAngSub(angle, row->rotation);
            step = group->rotationSpeed;
            if (angle > step) {
                angle = step;
            } else if (angle < -step) {
                angle = -step;
            }
            row->rotation = NuAngAdd(angle, row->rotation);
            rotated.x = 0.0f;
            rotated.y = 0.0f;
            rotated.z = 0.0f;
            if (lbl_80408D38) {
                rotated.z = ((f32 (*)(struct airowobject_s *))lbl_80408D38)(leader);
            }
            NuVecRotateY(&rotated, &rotated, row->rotation);
            NuVecAdd(&row->position, &row->position, &rotated);
            row->position.y = leader->position.y;
        }
    }
    return 0;
}

void FormationMove(struct aiwalklist_s *list, aiwalkfn_t fn)
{
    struct aiwalkitem_s *prev = 0;
    s32 marked = 0;
    s32 i;
    struct aiwalkitem_s *item;
    if (fn && list->enabled) {
        if (list->reverse) {
            for (i = list->count - 1; i >= 0; i--) {
                item = &list->items[i];
                if (item->active) {
                    if (fn(list, item, prev, list->unk0)) break;
                    if (item->marked) marked = 1;
                    prev = item;
                }
            }
        } else {
            for (i = 0; i < list->count; i++) {
                item = &list->items[i];
                if (item->active) {
                    if (fn(list, item, prev, list->unk0)) break;
                    if (item->marked) marked = 1;
                    prev = item;
                }
            }
        }
    }
    list->marked = marked;
}

void fn_8008CF0C(void *system, struct aimvpacket_s *packetArg, struct aimvobject_s *objectArg, s32 checks)
{
    struct aimtdpacket_s *packet = (struct aimtdpacket_s *)packetArg;
    struct aimtdobject_s *object = (struct aimtdobject_s *)objectArg;
    struct airtvec_s offset;
    struct airtvec_s target;
    struct airtvec_s diff;
    f32 endDist[2];
    s32 direction = 0;
    struct aimtdpath_s *path = packet->path;
    struct aimtdcnx_s *dcnx = packet->fcnx;
    struct aimtdcnx_s *cnx = packet->cnx;
    struct aimtdcnx_s *next;
    struct aimtdcnx_s *prevNext;
    struct aimtdnode_s *shared;
    u32 triedRoutes = 0;
    f32 distSq;
    f32 param;
    f32 destA;
    f32 destB;
    f32 best = 3.4028235e38f;
    u8 goalIdx;
    s32 searching;
    u64 cflags;
    s32 useLeft;
    s32 angle;

    distSq = fn_8000CD08(&packet->fallback, &object->position, &diff);
    if (object->platformId == -1 ||
        (path->nodes[cnx->nodes[0]].hasSpecial != 0 && path->nodes[cnx->nodes[1]].hasSpecial != 0)) {
        if (packet->param != 0.0f && diff.y < lbl_80408D60 && diff.y > lbl_80408D64 &&
            distSq < packet->param * packet->param) {
            packet->dest = object->position;
            packet->stopping = 0.0f;
            return;
        }
    }

    if (packet->path != packet->fpath || packet->fcnx == 0) {
        packet->dest = packet->fallback;
        packet->stopping = 0.0f;
        return;
    }

    if (packet->cnx != packet->fcnx) {
        if (WithinConnection(system, (f32 *)&packet->terrain, (struct aiinspath_s *)packet->path,
            (struct aiinscnx_s *)packet->fcnx, checks, (struct aiinscnx_s *)packet->cnx, packet->route,
            object->field291, 0, 0, object->radius) != 0) {
            if (packet->fcnx->nodes[0] == packet->cnx->nodes[0] ||
                packet->fcnx->nodes[0] == packet->cnx->nodes[1]) {
                direction = 0;
            } else {
                direction = 1;
            }
            AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, (f32 *)&object->position,
                                     (struct aiscxcnx_s *)packet->fcnx, direction);
        }
        if (packet->cnx != packet->fcnx) {
            direction = packet->direction;
            best = 3.4028235e38f;
            param = packet->dist;
            goalIdx = dcnx->nodes[0];
            if (param > 1.0f) {
                param = 1.0f;
            } else if (param < 0.0f) {
                param = 0.0f;
            }
            endDist[0] = fn_8000ED40(param * cnx->distance);
            endDist[1] = fn_8000ED40((1.0f - param) * cnx->distance);
            destA = fn_8000ED40(packet->fdist * dcnx->distance);
            destB = fn_8000ED40((1.0f - packet->fdist) * dcnx->distance);
            if (packet->route != 0xff) {
                packet->flags |= 0x400;
            }
            searching = 1;
            do {
                if (packet->route != 0xff && !((s32)((u64)dcnx->routemask >> packet->route) & 1)) {
                    shared = &path->nodes[dcnx->nodes[0]];
                    if ((s32)((u64)(shared->membership & ~shared->boundary) >> packet->route) & 1) {
                        destA = 3.4028235e38f;
                    }
                    shared = &path->nodes[dcnx->nodes[1]];
                    if ((s32)((u64)(shared->membership & ~shared->boundary) >> packet->route) & 1) {
                        destB = 3.4028235e38f;
                    }
                }
                if (!(cnx->blocked[packet->direction] & 0x40000000)) {
                    param = AIPathNodeDistanceToPathNode((struct airtpath_s *)packet->path, cnx->nodes[packet->direction == 0],
                                        dcnx->nodes[0], packet->route, 0) +
                            endDist[packet->direction == 0] + destA;
                    if (param < best) {
                        best = param;
                        goalIdx = dcnx->nodes[0];
                        direction = packet->direction;
                        packet->flags &= ~0x400;
                    }
                    param = AIPathNodeDistanceToPathNode((struct airtpath_s *)packet->path, cnx->nodes[packet->direction == 0],
                                        dcnx->nodes[1], packet->route, 0) +
                            endDist[packet->direction == 0] + destB;
                    if (param < best) {
                        best = param;
                        goalIdx = dcnx->nodes[1];
                        direction = packet->direction;
                        packet->flags &= ~0x400;
                    }
                }
                if (!(cnx->blocked[packet->direction == 0] & 0x40000000)) {
                    param = AIPathNodeDistanceToPathNode((struct airtpath_s *)packet->path, cnx->nodes[packet->direction],
                                        dcnx->nodes[0], packet->route, 0) +
                            endDist[packet->direction] + destA;
                    if (param < best) {
                        goalIdx = dcnx->nodes[0];
                        best = param;
                        direction = packet->direction == 0;
                        packet->flags &= ~0x400;
                    }
                    param = AIPathNodeDistanceToPathNode((struct airtpath_s *)packet->path, cnx->nodes[packet->direction],
                                        dcnx->nodes[1], packet->route, 0) +
                            endDist[packet->direction] + destB;
                    if (param < best) {
                        goalIdx = dcnx->nodes[1];
                        best = param;
                        direction = packet->direction == 0;
                        packet->flags &= ~0x400;
                    }
                }
                if (packet->flags & 0x400) {
                    if (packet->route != 0xff) {
                        triedRoutes |= 1 << packet->route;
                    }
                    aiSysFindRoute((struct aiscxpacket_s *)packet);
                    if ((triedRoutes >> packet->route) & 1) {
                        return;
                    }
                    destA = fn_8000ED40(packet->fdist * dcnx->distance);
                    destB = fn_8000ED40((1.0f - packet->fdist) * dcnx->distance);
                } else {
                    searching = 0;
                }
            } while (searching);
            packet->goal = &path->nodes[goalIdx];
            prevNext = 0;
            AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, (f32 *)&object->position,
                                     (struct aiscxcnx_s *)cnx, direction);
            next = (struct aimtdcnx_s *)GetNextConnection((struct airtpacket_s *)packet, &direction);
            if (next != 0) {
                while (next != 0 && next != prevNext &&
                       WithinConnection(system, (f32 *)&packet->terrain, (struct aiinspath_s *)packet->path,
                           (struct aiinscnx_s *)next, checks, (struct aiinscnx_s *)packet->cnx, packet->route,
                           object->field291, 0, 0, object->radius) != 0 &&
                       cnx != dcnx) {
                    cnx = next;
                    prevNext = cnx;
                    AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, (f32 *)&object->position,
                                             (struct aiscxcnx_s *)cnx, direction);
                    if (packet->cnx == cnx && packet->direction == direction) {
                        next = (struct aimtdcnx_s *)GetNextConnection((struct airtpacket_s *)packet, &direction);
                    } else {
                        next = 0;
                    }
                }
            } else {
                u32 bf;
                u64 bf64;
                next = dcnx;
                bf = (next->blocked[0] | next->blocked[1]) & 0xdfffffff;
                bf64 = bf;
                if ((bf64 & 0xd8000000) == 0 && (bf == 0 || (bf & packet->capabilities))) {
                    if (WithinConnection(system, (f32 *)&packet->terrain, (struct aiinspath_s *)packet->path,
                        (struct aiinscnx_s *)next, checks, (struct aiinscnx_s *)packet->cnx, packet->route,
                        object->field291, 0, 0, object->radius) != 0) {
                        AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, (f32 *)&object->position,
                                                 (struct aiscxcnx_s *)next, 0);
                    }
                }
            }
        }
    }

    if (lbl_80408D9C != 0) {
        if (cnx != dcnx) {
            packet->flags |= 2;
        }
        if (lbl_80408D9C((struct aimvpacket_s *)packet, (struct aimvobject_s *)object, checks) != 0) {
            packet->flags |= 0x801;
            return;
        }
    }

    cnx = packet->cnx;
    if (cnx->blocked[packet->direction] & 0xd8000000) {
        packet->dest = path->nodes[cnx->nodes[packet->direction]].position;
        packet->stopping = 0.0f;
        packet->flags |= 0x100;
        packet->frameState = cnx->blocked[packet->direction];
        return;
    }

    if (cnx == dcnx && (packet->route == 0xff || ((s32)((u64)cnx->routemask >> packet->route) & 1))) {
        if (packet->pathflags & 0x8000) {
            if (packet->param != 0.0f) {
                if (distSq < packet->param * packet->param) {
                    packet->dest = object->position;
                    packet->stopping = 0.0f;
                    return;
                }
                NuVecScale(&diff, &diff, packet->param / NuFsqrt(distSq));
                packet->dest.x = packet->fallback.x - diff.x;
                packet->dest.y = packet->fallback.y;
                packet->dest.z = packet->fallback.z - diff.z;
                if (packet->param > packet->fallbackstop) {
                    packet->stopping = 0.0f;
                    return;
                }
                packet->stopping = packet->fallbackstop;
                return;
            }
        }
        packet->dest = packet->fallback;
        packet->stopping = packet->fallbackstop;
        return;
    }

    if (cnx->nodes[0] == dcnx->nodes[0]) {
        shared = &path->nodes[dcnx->nodes[0]];
        direction = 0;
    } else if (cnx->nodes[0] == dcnx->nodes[1]) {
        shared = &path->nodes[dcnx->nodes[1]];
        direction = 1;
    } else if (cnx->nodes[1] == dcnx->nodes[0]) {
        shared = &path->nodes[cnx->nodes[1]];
        direction = 0;
    } else if (cnx->nodes[1] == dcnx->nodes[1]) {
        shared = &path->nodes[cnx->nodes[1]];
        direction = 1;
    } else {
        shared = 0;
    }

    if (shared != 0) {
        if (packet->route != 0xff && !((s32)((u64)dcnx->routemask >> packet->route) & 1) &&
            !((s32)((u64)shared->boundary >> packet->route) & 1)) {
            shared = 0;
        }
    }
    if (shared != 0) {
        next = dcnx;
    } else {
        next = (struct aimtdcnx_s *)GetNextConnection((struct airtpacket_s *)packet, &direction);
    }

    if (next != 0) {
        u32 cf = next->blocked[direction];
        cflags = cf;
        if (cflags & ~0x20000000ULL) {
            if (cf & 0xd8000000) {
                packet->dest = object->position;
                packet->stopping = 0.0f;
                packet->flags |= 0x100;
                packet->frameState = next->blocked[direction];
                return;
            }
            if (!(cf & packet->capabilities)) {
                packet->flags |= 0x300;
                packet->frameState = next->blocked[direction];
                next = 0;
            } else {
                object->flags294 |= 0x800;
                packet->flags2 |= 0x40000000;
            }
        }
        if (next != 0) {
            if (next == dcnx) {
                target = packet->fallback;
            } else {
                target = path->nodes[next->nodes[direction]].position;
                packet->flags |= 0x800;
            }
            if (WithinConnection(system, (f32 *)&target, (struct aiinspath_s *)packet->path, (struct aiinscnx_s *)cnx,
                checks, (struct aiinscnx_s *)packet->cnx, packet->route, object->field291, 0, 0, object->radius) == 0) {
                if (CalculateIntersection(system, (struct aiinspacket_s *)packet, (struct aiinsobject_s *)object,
                                (struct aiinscnx_s *)cnx, (struct aiinscnx_s *)next) != 0) {
                    useLeft = 0;
                    if (packet->flags & 0x02000000) {
                        NuVecSub(&offset, &packet->left, &object->position);
                        angle = fn_8000ABDC(offset.x, offset.z);
                        NuVecSub(&offset, &target, &object->position);
                        if (NuAngSub(fn_8000ABDC(offset.x, offset.z), angle) < 0) {
                            useLeft = 1;
                            target = packet->left;
                            packet->flags |= 0x800;
                        }
                    }
                    if (!useLeft && (packet->flags & 0x04000000)) {
                        NuVecSub(&offset, &packet->right, &object->position);
                        angle = fn_8000ABDC(offset.x, offset.z);
                        NuVecSub(&offset, &target, &object->position);
                        if (NuAngSub(fn_8000ABDC(offset.x, offset.z), angle) > 0) {
                            target = packet->right;
                            packet->flags |= 0x800;
                        }
                    }
                } else {
                    target = path->nodes[next->nodes[direction]].position;
                }
            }
            packet->dest = target;
            packet->stopping = 0.0f;
            return;
        }
    }

    packet->dest = path->nodes[packet->cnx->nodes[packet->direction == 0]].position;
    packet->stopping = 0.0f;
    if (fn_8000CD08(&packet->dest, &object->position, &offset) < 1.0f) {
        packet->dest = object->position;
    }
}

void fn_8008DCE0(void *system, struct aimvpacket_s *packetArg, struct aimvobject_s *objectArg, s32 checks)
{
    struct airtpacket_s *packet = (struct airtpacket_s *)packetArg;
    struct airtobject_s *object = (struct airtobject_s *)objectArg;
    struct airtvec_s diff;
    struct airtvec_s *pos;
    struct airtpath_s *path;
    struct airtcnx_s *cnx;
    struct airtcnx_s *dcnx;
    struct airtcnx_s *target;
    struct airtnode_s *node;
    struct airtnode_s *enode;
    struct airtnode_s *rnode;
    f32 param;
    f32 partA;
    f32 partB;
    f32 destA;
    f32 destB;
    f32 best;
    f32 candidate;
    s32 direction;
    s32 endnode;
    s32 index;
    s32 start;
    s32 i;
    s32 angle;
    s32 done;

    if (!packet->cnx || !packet->fcnx || (path = packet->path) != packet->fpath) {
        return;
    }
    dcnx = packet->fcnx;
    if (packet->cnx == dcnx) {
        direction = 0;
        if (packet->dist < packet->fdist) {
            direction = 1;
        }
        AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, (f32 *)&object->position, (struct aiscxcnx_s *)dcnx, direction);
    } else {
        param = packet->dist;
        best = 0.0f;
        direction = 0;
        if (param > 1.0f) {
            param = 1.0f;
        } else if (param < 0.0f) {
            param = 0.0f;
        }
        partA = fn_8000ED40(param * packet->cnx->distance);
        partB = fn_8000ED40((1.0f - param) * packet->cnx->distance);
        destA = fn_8000ED40(packet->fdist * packet->fcnx->distance);
        destB = fn_8000ED40((1.0f - packet->fdist) * packet->fcnx->distance);
        if (packet->route != 0xff && !((s32)((u64)packet->fcnx->routemask >> packet->route) & 1)) {
            dcnx = packet->fcnx;
            rnode = &path->nodes[dcnx->nodes[0]];
            if ((s32)((u64)(rnode->membership & ~rnode->boundary) >> packet->route) & 1) {
                destA = 3.4028235e38f;
            }
            rnode = &path->nodes[dcnx->nodes[1]];
            if ((s32)((u64)(rnode->membership & ~rnode->boundary) >> packet->route) & 1) {
                destB = 3.4028235e38f;
            }
        }
        if (!(packet->cnx->blocked[1] & 0x40000000)) {
            param = AIPathNodeDistanceToPathNode(packet->path, packet->cnx->nodes[0], packet->fcnx->nodes[0], packet->route, 0) + partA + destA;
            if (param > best) {
                best = param;
                direction = 1;
            }
            param = AIPathNodeDistanceToPathNode(packet->path, packet->cnx->nodes[0], packet->fcnx->nodes[1], packet->route, 0) + partA + destB;
            if (param > best) {
                best = param;
                direction = 1;
            }
        }
        if (!(packet->cnx->blocked[0] & 0x40000000)) {
            param = AIPathNodeDistanceToPathNode(packet->path, packet->cnx->nodes[1], packet->fcnx->nodes[0], packet->route, 0) + partB + destA;
            if (param > best) {
                best = param;
                direction = 0;
            }
            param = AIPathNodeDistanceToPathNode(packet->path, packet->cnx->nodes[1], packet->fcnx->nodes[1], packet->route, 0) + partB + destB;
            if (param > best) {
                direction = 0;
            }
        }
        AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, (f32 *)&object->position, (struct aiscxcnx_s *)packet->cnx, direction);
    }
    pos = &object->position;
    endnode = packet->cnx->nodes[packet->direction == 0];
    packet->goal = &path->nodes[endnode];
    if (packet->target) {
        index = packet->cnx->nodes[packet->direction == 0];
        if (packet->target->nodes[0] != index && packet->target->nodes[1] != index) {
            packet->target = 0;
        }
    }
    if (!packet->target) {
        index = packet->cnx->nodes[packet->direction == 0];
        node = &packet->path->nodes[index];
        start = NuRandInt() % node->count;
        for (i = 0; i < node->count; i++) {
            packet->target = target = node->connections[(i + start) % node->count];
            if (target != packet->cnx &&
                (packet->route == 0xff || ((s32)((u64)target->routemask >> packet->route) & 1) ||
                 ((s32)((u64)node->boundary >> packet->route) & 1))) {
                direction = 1;
                if (packet->target->nodes[0] == index) {
                    direction = 0;
                }
                if (!packet->target->blocked[direction]) {
                    break;
                }
            }
            packet->target = 0;
        }
    }
    if (!packet->target) {
        cnx = packet->cnx;
        start = cnx->nodes[packet->direction];
        enode = &path->nodes[start];
        for (i = 0; i < enode->count; i++) {
            packet->target = target = enode->connections[i];
            if (target != cnx) {
                direction = 1;
                if (target->nodes[0] == start) {
                    direction = 0;
                }
                if (target->blocked[direction]) {
                    goto next;
                }
                AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, (f32 *)pos, (struct aiscxcnx_s *)cnx, packet->direction == 0);
                endnode = packet->cnx->nodes[packet->direction == 0];
                packet->goal = &path->nodes[endnode];
                break;
            }
        next:
            packet->target = 0;
        }
    }
    if (packet->target) {
        if (WithinConnection(system, (f32 *)&packet->terrain, (struct aiinspath_s *)packet->path,
            (struct aiinscnx_s *)packet->target, checks, (struct aiinscnx_s *)packet->cnx, packet->route,
            object->field291, 0, 0, object->radius)) {
            if (packet->target->nodes[0] == endnode) {
                AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, (f32 *)pos, (struct aiscxcnx_s *)packet->target, 0);
            } else {
                AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, (f32 *)pos, (struct aiscxcnx_s *)packet->target, 1);
            }
            endnode = packet->cnx->nodes[packet->direction == 0];
            packet->goal = &path->nodes[endnode];
            packet->dest = packet->goal->position;
            packet->stopping = 0.0f;
            packet->target = 0;
        } else {
            index = packet->target->nodes[packet->targetdir == 0];
            node = &packet->path->nodes[index];
            packet->dest = node->position;
            packet->stopping = 0.0f;
            if (CalculateIntersection(system, (struct aiinspacket_s *)packet, (struct aiinsobject_s *)object, (struct aiinscnx_s *)packet->cnx, (struct aiinscnx_s *)packet->target)) {
                done = 0;
                if (packet->flags & 0x02000000) {
                    NuVecSub(&diff, &packet->left, pos);
                    angle = fn_8000ABDC(diff.x, diff.z);
                    NuVecSub(&diff, &packet->dest, pos);
                    if (NuAngSub(fn_8000ABDC(diff.x, diff.z), angle) < 0) {
                        packet->dest = packet->left;
                        done = 1;
                    }
                }
                if (!done && (packet->flags & 0x04000000)) {
                    NuVecSub(&diff, &packet->right, pos);
                    angle = fn_8000ABDC(diff.x, diff.z);
                    NuVecSub(&diff, &packet->dest, pos);
                    if (NuAngSub(fn_8000ABDC(diff.x, diff.z), angle) > 0) {
                        packet->dest = packet->right;
                    }
                }
            }
        }
    } else {
        packet->dest = packet->goal->position;
        packet->stopping = 0.0f;
    }
}

void fn_8008E494(void *system, struct aire2packet_s *packet, struct aire2object_s *object, s32 checks)
{
    struct aire2vec_s difference;
    f32 distance;
    struct aire2info_s info;
    struct aire2vec_s position;
    struct aire2vec_s pathpos;

    distance = NuVecXZDist(&object->position, &packet->fallback, &difference);
    if (distance == 0.0f) {
        difference.x = packet->param;
        difference.y = 0.0f;
        difference.z = 0.0f;
    } else {
        NuVecScale(&difference, &difference, packet->param / distance);
    }
    NuVecAdd(&packet->dest, &packet->fallback, &difference);
    packet->stopping = 0.0f;
    info = packet->info;
    position = object->position;
    pathpos = packet->pathpos;
    object->position = packet->dest;
    AISysGetCharacterPathPos(system, object, packet, 0, 1);
    packet->dest = packet->pathpos;
    packet->info = info;
    object->position = position;
    packet->pathpos = pathpos;
}

void AIWander(void *system, struct aimvpacket_s *packetArg, struct aimvobject_s *objectArg, s32 checks)
{
    struct aiwdpacket_s *packet = (struct aiwdpacket_s *)packetArg;
    struct aiwdobject_s *object = (struct aiwdobject_s *)objectArg;
    struct aiwdvec_s diff;
    struct aiwdnode_s *node;
    struct aiwdcnx_s *target;
    s32 index;
    s32 start;
    s32 i;
    s32 angle;
    s32 done;

    if (packet->target) {
        index = packet->cnx->nodes[packet->direction == 0];
        if (packet->target->nodes[0] != index && packet->target->nodes[1] != index) {
            packet->target = 0;
        }
    }
    if (!packet->target) {
        index = packet->cnx->nodes[packet->direction == 0];
        node = &packet->path->nodes[index];
        start = NuRandInt() % node->count;
        for (i = 0; i < node->count; i++) {
            packet->target = target = node->connections[(i + start) % node->count];
            if (target != packet->cnx) {
                if (packet->route == 0xff || ((s32)((u64)target->routemask >> packet->route) & 1) ||
                    ((s32)((u64)node->boundarymask >> packet->route) & 1)) {
                    if (packet->target->nodes[0] == index) {
                        packet->targetdir = 0;
                    } else {
                        packet->targetdir = 1;
                    }
                    if (!packet->target->blocked[packet->targetdir]) {
                        break;
                    }
                }
            }
            packet->target = 0;
        }
    }
    if (packet->target) {
        packet->flags |= 0x800;
        if (WithinConnection(system, (f32 *)&packet->terrain, (struct aiinspath_s *)packet->path,
            (struct aiinscnx_s *)packet->target, checks, (struct aiinscnx_s *)packet->cnx, packet->route,
            object->field291, 0, 0, object->radius)) {
            AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, (f32 *)&object->position, (struct aiscxcnx_s *)packet->target, packet->targetdir);
            index = packet->cnx->nodes[packet->direction == 0];
            packet->goal = &packet->path->nodes[index];
            packet->dest = packet->goal->position;
            packet->stopping = 0.0f;
            packet->target = 0;
        } else {
            index = packet->target->nodes[packet->targetdir == 0];
            node = &packet->path->nodes[index];
            packet->dest = node->position;
            packet->stopping = 0.0f;
            if (CalculateIntersection(system, (struct aiinspacket_s *)packet, (struct aiinsobject_s *)object, (struct aiinscnx_s *)packet->cnx, (struct aiinscnx_s *)packet->target)) {
                done = 0;
                if (packet->flags & 0x02000000) {
                    NuVecSub(&diff, &packet->left, &object->position);
                    angle = fn_8000ABDC(diff.x, diff.z);
                    NuVecSub(&diff, &packet->dest, &object->position);
                    if (NuAngSub(fn_8000ABDC(diff.x, diff.z), angle) < 0) {
                        packet->dest = packet->left;
                        done = 1;
                    }
                }
                if (!done && (packet->flags & 0x04000000)) {
                    NuVecSub(&diff, &packet->right, &object->position);
                    angle = fn_8000ABDC(diff.x, diff.z);
                    NuVecSub(&diff, &packet->dest, &object->position);
                    if (NuAngSub(fn_8000ABDC(diff.x, diff.z), angle) > 0) {
                        packet->dest = packet->right;
                    }
                }
            }
        }
    } else {
        index = packet->cnx->nodes[packet->direction == 0];
        node = &packet->path->nodes[index];
        if (fn_8000CDFC(&object->position, &node->position, &diff) < node->radiusSquared) {
            AISysCharacterSetPathCnx((struct aiscxpacket_s *)packet, (f32 *)&object->position, (struct aiscxcnx_s *)packet->cnx, packet->direction == 0);
            index = packet->cnx->nodes[packet->direction == 0];
            node = &packet->path->nodes[index];
            packet->goal = node;
        }
        packet->dest = node->position;
        packet->stopping = 0.0f;
    }
}

void AISysCharacterMovement(void *system, void *packetArg, void *objectArg, s32 checks)
{
    struct aimvpacket_s *packet = packetArg;
    struct aimvobject_s *object = objectArg;

    packet->flags &= ~2;
    if (lbl_80408DA0 && lbl_80408DA0(system, packet, object)) {
        packet->flags |= 0x800;
        packet->flags2 |= 0x80000000;
        return;
    }
    if (!packet->path || !packet->cnx) {
        packet->dest = object->position;
        packet->stopping = 0.0f;
        if ((packet->flags >> 29) == 1) {
            packet->dest = packet->fallback;
            packet->stopping = packet->fallbackstop;
        }
        return;
    }
    packet->dest = object->position;
    packet->stopping = 0.0f;
    switch ((s32)(packet->flags >> 29)) {
    case 0:
        break;
    case 1:
        fn_8008CF0C(system, packet, object, checks);
        break;
    case 6:
        aiMoveAvoidingCamera(system, packet, object, checks);
        break;
    case 2:
        aiRetreat(system, packet, object, checks);
        break;
    case 3:
        aiCircle(system, packet, object, checks);
        break;
    case 4:
        AIWander(system, packet, object, checks);
        break;
    }
    packet->flags &= 0x1fffffff;
}

/* Retail pool retained from unreconstructed or stripped definitions. */
static const u32 unk_8019C924[3] = { 0x3F800000, 0x25732E62, 0x616B0000 };

static const char unk_8019C930[] = "AIEDITOR_PATHS";

static const char unk_8019C940[] = "AIEDITOR_ROUTES";

static const char unk_8019C950[] = "AIEDITOR_AREAS";

static const char unk_8019C960[] = "AIEDITOR_LOCATORS";

static const char unk_8019C974[] = "AIEDITOR_CREATURES";

static const char unk_8019C988[] = "AIEDITOR_ANTINODES";

static const char unk_8019C99C[] = "Permanent Block link this way";

static const char unk_8019C9BC[] = "Temporary Block link this way";

static const char unk_8019C9DC[] = "Link Obstacle";

static const u32 unk_8019C9EC[4] = { 0x3F000000, 0x3F800000, 0x3C23D70A, 0 };

static const char unk_8019C9FC[] = "aieditor_Register:Too many modules registered. Increase MAXAIEDITORMODULES.";

static const u32 unk_8019CA48[1] __attribute__((section(".rodata"))) = { 0 };

static const char unk_8019CA4C[] = "NuSpecialFindByPlatformID wont work with new format";

static const u32 unk_8019CA80[10] = {
    0x5761726E, 0x696E6700, 0x3F800000, 0, 0x40A00000, 0x49F42400,
    0x25352E32, 0x66000000, 0x3F000000, 0x3E800000,
};

void *CreateAIMessageSys(s32 *arg0, u32 *arg1, s32 arg2) {
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r11_2;
    s32 var_r28;
    s32 var_r29;

    var_r29 = 0;
    if ((arg0 != NULL) && (arg1 != NULL)) {
        temp_r11 = *arg0;
        if ((u32) (temp_r11 + 0x18) < (u32) *arg1) {
            var_r29 = (temp_r11 + 0xF) & 0xFFFFFFF0;
            *arg0 = var_r29 + 0x18;
        } else {
            NuErrorProlog((char *)"../gameapi.legogc/ai/aisys/ngc_obj/../aisys.c",
                0x3BD)((char *)"AISysBufferAlloc: Level buffer not big enough!!!!!!!!!!!!");
        }
    } else {
        NuErrorProlog((char *)"../gameapi.legogc/ai/aisys/ngc_obj/../aisys.c",
            0x3C1)((char *)"AISysBufferAlloc: No buffer!!!!!");
    }
    if (var_r29 != 0) {
        var_r28 = 0;
        memset((void *) var_r29, 0, 0x18);
        temp_r10 = arg2 * 0x2C;
        if ((arg0 != NULL) && (arg1 != NULL)) {
            temp_r11_2 = *arg0;
            if ((u32) (temp_r11_2 + temp_r10) < (u32) *arg1) {
                var_r28 = (temp_r11_2 + 0xF) & 0xFFFFFFF0;
                *arg0 = var_r28 + temp_r10;
            } else {
                NuErrorProlog((char *)"../gameapi.legogc/ai/aisys/ngc_obj/../aisys.c",
                    0x3BD)((char *)"AISysBufferAlloc: Level buffer not big enough!!!!!!!!!!!!");
            }
        } else {
            NuErrorProlog((char *)"../gameapi.legogc/ai/aisys/ngc_obj/../aisys.c",
                0x3C1)((char *)"AISysBufferAlloc: No buffer!!!!!");
        }
        (*(s32 *)((s8 *)(var_r29) + (4))) = var_r28;
        if (var_r28 != 0) {
            (*(s32 *)((s8 *)(var_r29) + (0))) = arg2;
            ResetAIMessageSys((void *) var_r29);
        }
    }
    return (void *) var_r29;
}

struct aiantinode_s *AIAntindodeCreate(struct aivec3_s *pos, f32 radius)
{
    s32 i;
    for (i = 0; i < 16; i++) {
        struct aiantinode_s *node = &lbl_801BC3F8[i];
        if (!node->used) {
            memset(node, 0, 0x4c);
            node->used = 1;
            node->flags |= 1;
            *(struct aivec3_s *)node->pos = *pos;
            node->radius = radius;
            node->minY = node->pos[1] - lbl_80408CDC;
            node->maxY = node->pos[1] + lbl_80408CDC;
            return node;
        }
    }
    return 0;
}

void AIAntindodeDestroy(u8* p)
{
    if (p[0x49] & 1)
        memset(p, 0, 0x4c);
}

void* AISysBufferAlloc(u32* current, u32* end, u32 size)
{
    u32 result = 0;
    if (current && end) {
        if (*current + size < *end) {
            result = (*current + 15) & ~15;
            *current = result + size;
        } else NuErrorProlog((char *)"../gameapi.legogc/ai/aisys/ngc_obj/../aisys.c", 0x3bd)((char *)"AISysBufferAlloc: Level buffer not big enough!!!!!!!!!!!!");
    } else NuErrorProlog((char *)"../gameapi.legogc/ai/aisys/ngc_obj/../aisys.c", 0x3c1)((char *)"AISysBufferAlloc: No buffer!!!!!");
    return (void*)result;
}

struct aiwslot_s *CreateAIGroup(struct aiwentry_s *sys, s32 id, f32 x, f32 y, f32 z)
{
    s32 i;
    struct aiwslot_s *slot;
    if (sys && id) {
        slot = sys->slots;
        for (i = 0; i < 16; i++, slot++) {
            if (!slot->busy) {
                sys->slots[i].busy = 1;
                slot->id = id;
                slot->pos[0] = x;
                slot->pos[1] = y;
                slot->pos[2] = z;
                slot->pending = 0;
                return slot;
            }
        }
    }
    return 0;
}

void DestroyAIGroup(void* packet)
{
    if (packet)
        memset(packet, 0, 0x134);
}

void fn_8008F224(s32 a)
{
    lbl_80408D08 = a;
}

void fn_8008F22C(s32 a)
{
    lbl_80408D0C = a;
}

void fn_8008F234(s32 a)
{
    lbl_80408D10 = a;
}

void fn_8008F23C(s32 a)
{
    lbl_80408D14 = a;
}

void fn_8008F244(s32 a)
{
    lbl_80408D18 = a;
}

void fn_8008F24C(s32 a)
{
    lbl_80408D1C = a;
}

void fn_8008F254(s32 a)
{
    lbl_80408D20 = a;
}

void fn_8008F25C(s32 a)
{
    lbl_80408D24 = a;
}

void fn_8008F264(s32 a)
{
    lbl_80408D38 = a;
}

void fn_8008F26C(s32 a)
{
    lbl_80408D3C = a;
}

void fn_8008F274(s32 a)
{
    lbl_80408D40 = a;
}

void fn_8008F27C(s32 a)
{
    lbl_80408D44 = a;
}

void fn_8008F284(s32 a)
{
    lbl_80408D48 = a;
}

void fn_8008F28C(s32 a)
{
    lbl_80408D4C = a;
}

s32 AISysSetLevelPath(u8* sys, char* name)
{
    char* selected = 0;
    if (sys && *(u8**)(sys + 0xc)) {
        if (name) {
            s32 i;
            for (i = 0; i < **(u8**)(sys + 0xc); i++) {
                u8* level = *(u8**)(sys + 0xc);
                char** names = *(char***)(level + 4);
                if (NuStrICmp(names[i], name) == 0) {
                    selected = (*(char***)(*(u8**)(sys + 0xc) + 4))[i];
                    break;
                }
            }
        } else selected = **(char****)(*(u8**)(sys + 0xc) + 4);
        if (selected && selected != *(char**)(*(u8**)(sys + 0xc) + 8)) {
            *(char**)(*(u8**)(sys + 0xc) + 8) = selected;
            return 1;
        }
    }
    return 0;
}

s32 fn_8008F35C(u8* process, u32 priority, u32 id, char* name, f32 value)
{
    void* script;
    if (priority >= process[0x44] && (script = fn_8008386C(name, *(void**)(process + 4)))) {
        process[0x44] = priority;
        process[0x45] = id;
        *(f32*)(process + 0x48) = value;
        *(void**)(process + 0x4c) = script;
        return 1;
    }
    return 0;
}

void fn_8008F3D4(void *processArg, char *name)
{
    struct aiinterruptproc_s *process = processArg;
    if (process->script && NuStrCmp(name, process->script->name) == 0) {
        process->priority = 0;
        process->value = 0.0f;
        process->id = 0;
        process->script = 0;
    }
}

/* Retail pool retained from unreconstructed or stripped definitions. */
static const u32 unk_8019CAAC[5] = { 0, 0, 0, 0, 0x3F000000 };
