#include "nucore/nufile.h"

void NuFileClose(s32 handle);

s32 NuFileExists(char* name)
{
    s32 file = NuFileOpen(name, NUFILE_READ);
    if (file != 0) {
        NuFileClose(file);
        return 1;
    }
    return 0;
}
