#ifndef LSW_NU2COMPILER_H
#define LSW_NU2COMPILER_H

/* What the compilers of the PlayStation 2 and the Windows version write in different ways. guess: the names */
typedef long long int64;

typedef unsigned long long uint64;

#define ALIGNED(bytes) __attribute__((aligned(bytes))) // in front: typedef ALIGNED(16) char NAME[16];
#define SOURCE_FILE(ps2, windows) ps2 // ... and __FILE__: there the path from the folder of the library
#define FORCE_INLINE __inline // GCC takes every __inline in place; Visual C++ leaves out the large ones
#define PS2_INLINE static __inline
#define PS2_INLINE_EXTERN __inline
#define PS2_INLINE_STATIC static __inline

#endif
