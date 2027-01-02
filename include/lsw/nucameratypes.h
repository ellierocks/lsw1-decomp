#ifndef LSW_NUCAMERATYPES_H
#define LSW_NUCAMERATYPES_H

#include "lsw/nu2types.h"

// what the scene is seen from
typedef struct NUCAMERA_s {
    NUMTX mtx;
    float fov;
    float aspect;
    float nearclip;
    float farclip;
    float nearclip_override; // replaces nearclip when nonzero
    float farclip_override;  // replaces farclip when nonzero
    float portalnearclip;
    float scale[3];
} NUCAMERA;

#endif
