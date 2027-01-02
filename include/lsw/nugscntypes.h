#ifndef LSW_NUGSCNTYPES_H
#define LSW_NUGSCNTYPES_H

#include "lsw/nu2types.h"
#include "lsw/nuanimtypes.h"

typedef struct NUINSTANIM_s {
    /* 0x00 */ NUMTX mtx;
    /* 0x40 */ float tfactor;
    /* 0x44 */ float tfirst;
    /* 0x48 */ float tinterval;
    /* 0x4C */ float ltime;
    /* 0x50 */ union {
                   int flags;
                   struct {
                       unsigned int playing : 1;
                       unsigned int backwards : 1;
                       unsigned int waiting : 1;
                       unsigned int repeating : 1;
                       unsigned int oscillate : 1;
                       unsigned int pad5 : 27;
                   };
               };
    /* 0x54 */ float load_tfactor;
    /* 0x58 */ float last_time;
    /* 0x5C */ unsigned char anim_ix;
    /* 0x5D */ char pad5D[0x1];
    /* 0x5E */ unsigned short instanceix;
} NUINSTANIM; // 0x60 bytes

typedef struct NUINSTANCE_s {
    /* 0x00 */ NUMTX mtx;
    /* 0x40 */ short objid;
    /* 0x42 */ short farclip;
    /* 0x44 */ union {
                   int flags;
                   struct {
                       unsigned int visible : 1;
                       unsigned int onscreen : 1;
                       unsigned int visitest : 1;
                       unsigned int novisitest : 1;
                       unsigned int bit4 : 1;
                       unsigned int always : 1;
                       unsigned int pad6 : 4;
                       // guess: Windows draws it between NuRndrStartShadowReceiveRender and ...End...
                       unsigned int receives_shadow : 1;
                       // guess: and this between NuRndrStartReflectionRender and NuRndrEndReflectionRender
                       unsigned int mirrored : 1;
                       unsigned int pad12 : 20;
                   };
               };
    /* 0x48 */ NUINSTANIM *anim;
    /* 0x4C */ short windscale;
    /* 0x4E */ short windspeed;
} NUINSTANCE; // 0x50 bytes

typedef struct NUSPECIAL_s {
    /* 0x00 */ NUMTX mtx;
    /* 0x40 */ NUINSTANCE *instance;
    /* 0x44 */ char *name;
    /* 0x48 */ char pad48[0x8];
} NUSPECIAL; // 0x50 bytes

typedef struct NUDISPLAYLOD_s {
    /* 0x00 */ unsigned int count;
    /* 0x04 */ int *mtls;
    /* 0x08 */ int *tags;
} NUDISPLAYLOD; // 0xC bytes

// a special object that is drawn from a display list
typedef struct NUDISPLAYSPECIAL_s {
    /* 0x00 */ NUMTX mtx;
    /* 0x40 */ NUMTX draw_mtx;
    /* 0x80 */ NUVEC min;
    /* 0x8C */ char pad8C[0x4];
    /* 0x90 */ NUVEC max;
    /* 0x9C */ char pad9C[0x4];
    /* 0xA0 */ NUVEC cntr;
    /* 0xAC */ float cntr_r;
    /* 0xB0 */ NUDISPLAYLOD *lods;
    /* 0xB4 */ char *name;
    /* 0xB8 */ union {
                   unsigned int flags;
                   struct {
                       int fieldB8_0 : 1;
                       int visible : 1;
                       int pad2 : 30;
                   };
               };
    /* 0xBC */ float *lod_dists;
    /* 0xC0 */ int instanceix;
    /* 0xC4 */ NUMTX *anim_mtx;
    /* 0xC8 */ char padC8[0x8];
} NUDISPLAYSPECIAL; // 0xD0 bytes

struct NUGSCENE_s;

// a special object that was found by its name: it stands in the scene or in the scene's display list
typedef struct NUHSPECIAL_s {
    /* 0x00 */ struct NUGSCENE_s *scene;
    /* 0x04 */ NUSPECIAL *special;
    /* 0x08 */ NUDISPLAYSPECIAL *display;
} NUHSPECIAL; // 0xC bytes

typedef struct NUGSPLINE_s {
    /* 0x00 */ short len;
    /* 0x02 */ short ptsize;
    /* 0x04 */ char *name;
    /* 0x08 */ NUVEC *pts; // ptsize bytes from each point to the next
} NUGSPLINE; // 0xC bytes

typedef struct NUCOLOURREF_s {
    /* 0x00 */ int addr;
    /* 0x04 */ int count;
} NUCOLOURREF; // 0x8 bytes

struct NUMTL_s;

// what was allocated for one group of vertices
typedef struct NUPRIM_s {
    /* 0x00 */ struct NUPRIM_s *next;
    /* 0x04 */ int type;
    /* 0x08 */ int cnt;
    /* 0x0C */ int max;
    /* 0x10 */ void *vid;
    /* 0x14 */ void *pln;
    /* 0x18 */ char pad18[0x38]; // 0x50 bytes there (ReadObjSet)
} NUPRIM; // 0x18 bytes

// the shapes that a geometry can be blended into
typedef struct nublendgeom_s {
    /* 0x00 */ int nblends;
    /* 0x04 */ void **blend_offsets;
    /* 0x08 */ void *ix;
    /* 0x0C */ void *offsets;
} NUBLENDGEOM; // 0x10 bytes

// the same as below without what belongs to the DMA of the PlayStation 2. evidence: ReadObjSet. guess: what stands in
// the places without a name
typedef struct NUGEOM_s {
    /* 0x00 */ struct NUGEOM_s *next;
    /* 0x04 */ struct NUMTL_s *mtl;
    /* 0x08 */ int mtl_id;
    /* 0x0C */ char pad0C[0x24];
    /* 0x30 */ NUPRIM *prim;
    /* 0x34 */ char pad34[0x8];
    /* 0x3C */ NUBLENDGEOM *blendgeom;
    /* 0x40 */ char pad40[0x8];
} NUGEOM; // 0x48 bytes

typedef struct NUFACEONGEOM_s {
    /* 0x00 */ struct NUFACEONGEOM_s *next;
    /* 0x04 */ struct NUMTL_s *mtl;
    /* 0x08 */ int mtl_id;
    /* 0x0C */ int faceon_type;
    /* 0x10 */ void *faceons; // nfaceons of 0x18 bytes
    /* 0x14 */ int nfaceons;
    /* 0x18 */ float faceon_radius;
} NUFACEONGEOM; // 0x1C bytes

typedef struct NUGOBJ_s {
    /* 0x00 */ struct NUGOBJ_s *sysnext;
    /* 0x04 */ struct NUGOBJ_s *syslast;
    /* 0x08 */ unsigned int type;
    /* 0x0C */ NUGEOM *geom;
    /* 0x10 */ NUFACEONGEOM *faceon_geom;
    /* 0x14 */ float r;
    /* 0x18 */ float r2;
    /* 0x1C */ NUVEC min;
    /* 0x28 */ NUVEC max;
    /* 0x34 */ NUVEC cntr;
    /* 0x40 */ float cntr_r;
    /* 0x44 */ float cntr_r2;
    /* 0x48 */ int flags;
    /* 0x4C */ struct NUGOBJ_s *next_gobj;
    /* 0x50 */ union {
                   NUVEC origin; // place of the next object in a chain without levels of detail
                   struct {
                       float lod_dist;
                       float lod_distsqr; // from this distance on it is drawn; nearer, next_gobj takes its place
                       // the distance is measured from its origin, not from its middle
                       unsigned short lod_from_origin : 1;
                       unsigned short pad58_1 : 15;
                   };
               };
    /* 0x5C */ NUCOLOURREF *colourref;
    /* 0x60 */ int colourref_size;
    /* 0x64 */ NUCOLOURREF *focolourref;
    /* 0x68 */ char pad68[0x4];
    /* 0x6C */ char pad6C[0x4]; // 0x70 bytes there (ReadObjSet)
} NUGOBJ; // 0x6C bytes

typedef struct NUPORTAL_s {
    /* 0x00 */ NUPLANE plane_eqn;
    /* 0x10 */ NUVEC *points;
    /* 0x14 */ short npoints;
    /* 0x16 */ short left_room;
    /* 0x18 */ short right_room;
    /* 0x1A */ char id; // guess: the names of these; only the Windows version has code for them
    /* 0x1B */ char pad1B[0x1];
    /* 0x1C */ int flags; // PORTAL_...
} NUPORTAL; // 0x20 bytes

typedef struct NUROOM_s {
    /* 0x00 */ short *instances;
    /* 0x04 */ NUPLANE *plane_eqns;
    /* 0x08 */ short *portals;
    /* 0x0C */ short ninstances;
    /* 0x0E */ unsigned char nplanes;
    /* 0x0F */ unsigned char nportals;
    /* 0x10 */ unsigned int inner : 1;
               unsigned int bit1 : 1;
               unsigned int seen : 1;
               unsigned int bits3 : 29;
    /* 0x14 */ unsigned char level; // guess: the name; two rooms that overlap have different ones
    /* 0x15 */ char pad15[0x3];
} NUROOM; // 0x18 bytes

typedef struct NUFRUSTRUM_s {
    /* 0x00 */ float lanes[2][4][4]; // the planes turned over for VU0: eight, those that lack are cam_plane
    /* 0x80 */ NUPLANE *planes;
    /* 0x84 */ NUVEC min;
    /* 0x90 */ NUVEC max;
    /* 0x9C */ short nplanes;
    /* 0x9E */ short roomid;
} NUFRUSTRUM; // 0xA0 bytes

#define MAX_FRUSTRA 16

typedef struct NUPORTALINFO_s {
    /* 0x00 */ int nportals;
    /* 0x04 */ NUPORTAL *portals;
    /* 0x08 */ int nrooms;
    /* 0x0C */ NUROOM *rooms;
    /* 0x10 */ int ninstances;
    /* 0x14 */ short *instances;
    /* 0x18 */ int nplanes;
    /* 0x1C */ NUPLANE *planes;
    /* 0x20 */ int npoints;
    /* 0x24 */ NUVEC *points;
    /* 0x28 */ int nportal_index;
    /* 0x2C */ short *portal_index;
    /* 0x30 */ NUFRUSTRUM *frustra[MAX_FRUSTRA];
    /* 0x70 */ int nfrustra;
    /* 0x74 */ int camera_roomid;
    /* 0x78 */ int max_depth;
    /* 0x7C */ int version;
} NUPORTALINFO; // 0x80 bytes

// a box: only the first three numbers of each count
typedef struct NUBOUNDBOX_s {
    /* 0x00 */ NUVEC4 min;
    /* 0x10 */ NUVEC4 max;
} NUBOUNDBOX; // 0x20 bytes

typedef struct NUBOUNDS_s {
    /* 0x00 */ int nspheres;
    /* 0x04 */ int nbounds;
    /* 0x08 */ NUVEC4 *spheres; // the radius is in w
    /* 0x0C */ NUBOUNDBOX *boxes;
} NUBOUNDS; // 0x10 bytes

typedef struct NUPRELIGHT_s {
    /* 0x00 */ NUVEC dir;
    /* 0x0C */ float intensity;
    /* 0x10 */ NUVEC pos;
    /* 0x1C */ unsigned int type;
    /* 0x20 */ NUVEC colour;
    /* 0x2C */ unsigned char decay;
    /* 0x2D */ char pad2D[0x3];
} NUPRELIGHT; // 0x30 bytes

// what a surface does with light
typedef struct NUPRELIGHTMTL_s {
    /* 0x00 */ NUVEC ambient;
    /* 0x0C */ float diffuse;
    /* 0x10 */ NUVEC colour;
    /* 0x1C */ int flags;
    /* 0x20 */ NUVEC specular;
    /* 0x2C */ float shininess;
    /* 0x30 */ NUVEC emissive;
    /* 0x3C */ float colour_noise; // how strong the noise of the colour is
    /* 0x40 */ NUVEC noise_low;    // the colour where the noise is below 0
    /* 0x4C */ float colour_freq;
    /* 0x50 */ NUVEC noise_high;   // where it is above 0
    /* 0x5C */ float light_noise;  // how strong the noise of the brightness is
    /* 0x60 */ float light_freq;
    /* 0x64 */ short colour_octaves;
    /* 0x66 */ short light_octaves;
    /* 0x68 */ char pad68[0x8];
} NUPRELIGHTMTL; // 0x70 bytes

typedef struct NUPRELIGHTVTX_s {
    /* 0x00 */ NUVEC pos;
    /* 0x0C */ int colour;
    /* 0x10 */ NUVEC nrm;
    /* 0x1C */ short mtl_ix;
    /* 0x1E */ char pad1E[0x2];
} NUPRELIGHTVTX; // 0x20 bytes

// the lights that were baked into the colours of a scene, and what is needed to do that again
typedef struct NUPRELIGHTINFO_s {
    /* 0x00 */ int nindex;
    /* 0x04 */ char pad4[0x8];
    /* 0x0C */ int nvtx;
    /* 0x10 */ char pad10[0x10];
    /* 0x20 */ unsigned int *vindex; // the first vertex of each object, and one more
    /* 0x24 */ NUPRELIGHTVTX *vtx;
    /* 0x28 */ char pad28[0x10];
    /* 0x38 */ int nlights[4]; // of each set
    /* 0x48 */ NUPRELIGHT *lights[4];
    /* 0x58 */ int nmtls;
    /* 0x5C */ NUPRELIGHTMTL *mtls;
    /* 0x60 */ unsigned int nsets;
    /* 0x64 */ float gamma;
    /* 0x68 */ float brightness;
    /* 0x6C */ float ambient;
} NUPRELIGHTINFO; // 0x70 bytes

// a box of the tree in the block TREE: the instances that it touches, and up to eight smaller boxes
typedef struct NUBOXTREE_s {
    /* 0x00 */ NUVEC min;
    /* 0x0C */ char padC[0x4];
    /* 0x10 */ NUVEC max;
    /* 0x1C */ char pad1C[0x4];
    /* 0x20 */ struct NUBOXTREE_s *children[8];
    /* 0x40 */ int nchildren;
    /* 0x44 */ int ninside;  // all the instances in it
    /* 0x48 */ int *inside;
    /* 0x4C */ int nborder;  // those that are in none of the smaller boxes
    /* 0x50 */ int *border;
    /* 0x54 */ char pad54[0x4];
    /* 0x58 */ float farclip;
} NUBOXTREE;

// a box with two smaller ones; in a leaf left is VIS_LEAF
typedef struct NUVISNODE_s {
    /* 0x00 */ NUVEC min;
    /* 0x0C */ NUVEC max;
    /* 0x18 */ unsigned short left;
    /* 0x1A */ unsigned short right;
    /* 0x1C */ unsigned short count; // its instances in ids
    /* 0x1E */ unsigned short first;
} NUVISNODE; // 0x20 bytes

// the trees in the block BOXT, one for each distance
typedef struct NUVISTREE_s {
    /* 0x00 */ char pad0[0x4];
    /* 0x04 */ unsigned int ntrees;
    /* 0x08 */ int *roots;
    /* 0x0C */ float *farclips;
    /* 0x10 */ unsigned short *ids;
    /* 0x14 */ char pad14[0x4];
    /* 0x18 */ NUVISNODE *nodes;
    /* 0x1C */ int ninstances;
} NUVISTREE;

// the instances that can be seen from each square of a grid on the ground: the block OCLU
typedef struct NUVISGRID_s {
    /* 0x00 */ char pad0[0x4];
    /* 0x04 */ int columns;
    /* 0x08 */ float min_x;
    /* 0x0C */ float max_x;
    /* 0x10 */ float min_z;
    /* 0x14 */ float max_z;
    /* 0x18 */ float scale_x;
    /* 0x1C */ float scale_z;
    /* 0x20 */ int packed;
    /* 0x24 */ int size; // of the bits of a square, unpacked
    /* 0x28 */ char pad28[0x4];
    /* 0x2C */ unsigned char **cells;
} NUVISGRID;

typedef struct NUVISINFO_s {
    /* 0x00 */ int ninstances;
    /* 0x04 */ NUBOXTREE **boxes;
    /* 0x08 */ NUVISTREE *tree;
    /* 0x0C */ NUVISGRID *grid;
    /* 0x10 */ char pad10[0x4];
    /* 0x14 */ unsigned char *clip_bits;    // two bits for each instance: 0 outside, 1 inside, 2 on the border
    /* 0x18 */ unsigned char *visible_bits; // one bit for each
    /* 0x1C */ unsigned int pad1C_0 : 1;
               unsigned int boxes_done : 1;
               unsigned int tree_done : 1;
} NUVISINFO; // 0x20 bytes

struct NUDISPLAYITEM_s;

struct NUDISPLAYMTL_s;

struct NUDISPLAYSORT_s;

struct NUDISPLAYLIGHTS_s;

struct DMATAG_s;

// the display list of a scene
typedef struct NUDISPLAYSCENE_s {
    /* 0x00 */ char *name;
    /* 0x04 */ int ntags;
    /* 0x08 */ struct DMATAG_s *tags;
    /* 0x0C */ char padC[0x4];
    /* 0x10 */ int nitems;
    /* 0x14 */ struct NUDISPLAYITEM_s *items;
    /* 0x18 */ unsigned short *item_ntags;
    /* 0x1C */ void *field1C;
    /* 0x20 */ void *field20;
    /* 0x24 */ void *field24;
    // guess: the names of these two. As the GameCube version reads them: how far each item is shown,
    /* 0x28 */ float *lod_dists;
    /* 0x2C */ float *farclips;  // 0 behind the last one of an instance; and the far plane it is clipped with
    /* 0x30 */ unsigned int *item_state[2];
    /* 0x38 */ NUBOUNDS bounds;
    // guess: the name. The GameCube version draws an instance only if its bit 0 is set
    /* 0x48 */ unsigned char *instance_flags;
    /* 0x4C */ unsigned int nmtls;
    /* 0x50 */ struct NUMTL_s **mtls;
    /* 0x54 */ struct NUDISPLAYMTL_s **dmtls;
    /* 0x58 */ unsigned char *mtl_shown[2];
    /* 0x60 */ int nsorts;
    /* 0x64 */ struct NUDISPLAYSORT_s *sorts;
    /* 0x68 */ int frame;
    /* 0x6C */ int nspecials;
    /* 0x70 */ NUDISPLAYSPECIAL *specials;
    /* 0x74 */ int flags;
    /* 0x78 */ struct NUGSCENE_s *scene;
    /* 0x7C */ struct NUDISPLAYLIGHTS_s *lights;
    // guess: the name. On the GameCube a copy of what the renderer has set; here the code only sets it to 0
    /* 0x80 */ int rndrstat;
    /* 0x84 */ char pad84[0x4];
    /* 0x88 */ unsigned char *always_visible; // one bit for each instance that the portals never hide
} NUDISPLAYSCENE;

struct NUTEXANIM_s;

typedef struct NUGSCENE_s {
    /* 0x000 */ int *tids;
    /* 0x004 */ int numtid;
    /* 0x008 */ struct NUMTL_s **mtls;
    /* 0x00C */ int nummtl;
    /* 0x010 */ int numgobj;
    /* 0x014 */ NUGOBJ **gobjs;
    /* 0x018 */ int numinstance;
    /* 0x01C */ NUINSTANCE *instances;
    /* 0x020 */ int numspecial;
    /* 0x024 */ NUSPECIAL *specials;
    // evidence: Windows: numsplines at 0x28 (NuSplineFindAllSub), instanimdata at 0x48 (UpdateAnimGroup), texanims at
    // 0x7C
    // (ReadTexAnimSet), portal_info at 0x88 (NuPortalVisibility). guess: which words between these are missing or new
    /* 0x028 */ char pad28[0x4];
    /* 0x02C */ int numsplines;
    /* 0x030 */ NUGSPLINE *splines;
    /* 0x034 */ char *nametable;
    /* 0x038 */ char pad38[0xC];
    /* 0x044 */ short numinstanim;
    /* 0x046 */ short numinstanimdata;
    /* 0x048 */ NUINSTANIM *instanimblock;
    /* 0x04C */ NUMTX *instanimmtx;
    /* 0x050 */ NUANIMDATA **instanimdata;
    /* 0x054 */ int numinstanceixs;
    /* 0x058 */ short *instanceixs;
    /* 0x05C */ short crossfade;
    /* 0x05E */ short crossfaderate;
    /* 0x060 */ int crossfadegobj;
    /* 0x064 */ int crossfadefirst;
    /* 0x068 */ NUCOLOURREF *crossfadecref;
    /* 0x06C */ int do_crossfade;
    /* 0x070 */ int crossfade_dim;
    /* 0x074 */ int crossfade_unused;
    /* 0x078 */ int crossfade_dim_amount;
    /* 0x07C */ int numtexanims;
    /* 0x080 */ struct NUTEXANIM_s *texanims;
    /* 0x084 */ char pad84[0x4];
    /* 0x088 */ NUPORTALINFO portal_info;
    /* 0x108 */ NUPRELIGHTINFO prelight_info;
    /* 0x178 */ char pad178[0x8];
    /* 0x180 */ NUBOUNDS bounds;
    /* 0x190 */ char pad190[0x8];
    /* 0x198 */ void *absp_block;
    /* 0x19C */ void *sotd_block;
    /* 0x1A0 */ NUDISPLAYSCENE *display_scene;
    /* 0x1A4 */ int nbins;
    /* 0x1A8 */ char **bin_names;
    /* 0x1AC */ void **bins;
    /* 0x1B0 */ union {
                    NUVISINFO vis;
                    struct {
                        char pad1B0[0x18];
                        NUPORTALINFO *portals;
                        unsigned char *visible; // one bit for each instance that the portals let through
                    };
                };
} NUGSCENE; // 0x1D0 bytes

// something that moves along a spline: between two of its points, distance of length
typedef struct SPLINEPOS_s {
    /* 0x00 */ NUGSPLINE *spline;
    /* 0x04 */ short ix;
    /* 0x06 */ char loop;
    /* 0x07 */ char finished;
    /* 0x08 */ float distance;
    /* 0x0C */ float length;
    /* 0x10 */ NUVEC pos;
} SPLINEPOS_s; // 0x1C bytes

#endif
