#ifndef LSW_NUTRIG_H
#define LSW_NUTRIG_H

#define RADIANS_TO_ANGLE 10430.378f
#define DEGREES_TO_ANGLE 182.04445f // 65536 / 360

typedef int NUANG;

#define NU_QUARTER_TURN 0x4000
#define NU_HALF_TURN 0x8000
#define NU_THREE_QUARTERS (3 * NU_QUARTER_TURN)
#define NU_TURN 0x10000
#define NU_ANGLE_MASK 0xFFFF
#define SIN16(angle) NuSinApprox((int)(angle))
#define COS16(angle) NuCosApprox((int)(angle))

#endif
