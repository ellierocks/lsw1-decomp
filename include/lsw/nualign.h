#ifndef LSW_NUALIGN_H
#define LSW_NUALIGN_H

/* Rounds an address up to a multiple of 4, 16, 32, 64, 128 or 256. guess: the names.
   The Xbox version rounds nothing: no function of it that takes memory from a buffer has the mask, while NuMemAllocFn keeps its own. */
#define ALIGN4(address) (((unsigned int)(address) + 3) & ~3)
#define ALIGN16(address) (((unsigned int)(address) + 15) & ~15)
#define ALIGN64(address) (((unsigned int)(address) + 63) & ~63)

#endif
