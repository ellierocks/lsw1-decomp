#ifndef LSW_NUHGOBJTYPES_H
#define LSW_NUHGOBJTYPES_H

#include "lsw/nu2types.h"
#include "lsw/numtltypes.h"
#include "lsw/nujointtypes.h"

typedef struct nupointofinterest_s {
    /* 0x00 */ NUMTX offset;
    /* 0x40 */ char *name;
    /* 0x44 */ unsigned char parent_joint_ix;
    /* 0x45 */ char pad45[0xB];
} NUPOINTOFINTEREST; // 0x50 bytes

typedef struct NUCOLLISIONHDR_s {
    /* 0x00 */ int type;
    /* 0x04 */ void *data;
} NUCOLLISIONHDR; // 0x8 bytes

typedef struct NUCOLLISIONDATA_s {
    /* 0x00 */ unsigned int nitems;
    /* 0x04 */ NUCOLLISIONHDR *hdrs;
} NUCOLLISIONDATA; // 0x8 bytes

typedef struct NUSHADOWMESH_s {
    /* 0x00 */ void *normals;
    /* 0x04 */ void *verts;
} NUSHADOWMESH; // 0x8 bytes

// what the shadow of a joint is made of; the last one of the list has joint 0xFF
typedef struct NUSHADOWDATA_s {
    /* 0x00 */ void *ellipsoids;
    /* 0x04 */ void *cylinders;
    /* 0x08 */ NUSHADOWMESH *shadow_meshes;
    /* 0x0C */ unsigned char nellipsoids;
    /* 0x0D */ unsigned char ncylinders;
    /* 0x0E */ unsigned char nshadow_meshes;
    /* 0x0F */ unsigned char joint;
} NUSHADOWDATA; // 0x10 bytes

struct NUGOBJ_s;

typedef struct nulayerdata_s {
    /* 0x00 */ char *name;
    /* 0x04 */ struct NUGOBJ_s **gobjs;
    /* 0x08 */ struct NUGOBJ_s *skin_gobj;
    /* 0x0C */ struct NUGOBJ_s **blend_gobjs;
    /* 0x10 */ struct NUGOBJ_s *blend_skin_gobj;
} NULAYERDATA; // 0x14 bytes

struct NUMTL_s;

typedef struct nuhgobj_s {
    /* 0x00 */ short *tids;
    /* 0x04 */ int numtid;
    /* 0x08 */ struct NUMTL_s **mtls;
    /* 0x0C */ int nummtl;
    /* 0x10 */ union {
                   int all;
                   unsigned int loadtype : 2;
               } flags;
    /* 0x14 */ NUJOINTDATA *joints;
    /* 0x18 */ NUMTX *T;
    /* 0x1C */ NUMTX *INV_WT; // from the character to each joint
    /* 0x20 */ unsigned char *joint_ixs;
    /* 0x24 */ NULAYERDATA *layers;
    /* 0x28 */ NUPOINTOFINTEREST *points_of_interest;
    /* 0x2C */ unsigned char *poi_ixs;
    /* 0x30 */ char *string_table;
    /* 0x34 */ int string_table_size;
    /* 0x38 */ float tbrdist;
    /* 0x3C */ NUSHADOWDATA *shadow_data;
    /* 0x40 */ float sphere_radius;
    /* 0x44 */ float sphere_yoff;
    /* 0x48 */ NUVEC min;
    /* 0x54 */ NUVEC max;
    /* 0x60 */ float cylinder_yoff;
    /* 0x64 */ float cylinder_height;
    /* 0x68 */ float cylinder_radius;
    /* 0x6C */ NUCOLLISIONDATA *collision_data;
    /* 0x70 */ int numtexanims;
    /* 0x74 */ struct NUTEXANIM_s *texanims;
    /* 0x78 */ short *texanim_tids;
    /* 0x7C */ unsigned char num_joints;
    /* 0x7D */ unsigned char num_joint_ixs;
    /* 0x7E */ unsigned char num_layers;
    /* 0x7F */ unsigned char num_points_of_interest;
    /* 0x80 */ unsigned char num_poi_ixs;
    /* 0x81 */ unsigned char shadowoff;
    /* 0x82 */ char pad82[0x2];
    /* 0x84 */ variptr_t data_start;
    /* 0x88 */ variptr_t data_end;
} NUHGOBJ; // 0x8C bytes

#endif
