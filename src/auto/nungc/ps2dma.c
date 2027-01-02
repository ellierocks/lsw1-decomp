#include "types.h"
#include "numath/VuMath.h"

extern s32* lbl_80408120;
typedef struct nudma_s {
    u32 words[4];
} nudma_s;
extern nudma_s* lbl_8040AE08[1];
typedef struct nudmacursor_s {
    u32 address;
} nudmacursor_s;
extern nudmacursor_s fn_80039D74();
extern nudmacursor_s fn_80039DB4();
void fn_80034A9C(s32, f32);
extern void* memset();
extern s32 lbl_80408110;
extern s32 lbl_8040AD4C;
extern s32 lbl_8040AD50;
extern s32 lbl_8040AD60;
extern s32 lbl_8040AD64;
typedef struct nudmaview_s {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    f32 depth;
    f32 zero;
    u8 unk18[0x28];
} nudmaview_s;
extern char lbl_80192E0C[];
extern char lbl_80192E38[];
extern char lbl_80192E68[];







extern void (*NuDebugMsgProlog(char*, s32))();

nudmacursor_s fn_80039DB4(nudmacursor_s in)
{
    s32 size;
    u32 end;
    nudmacursor_s out;

    end = in.address;
    if (lbl_8040AE08[0] == NULL) {
        NuErrorProlog("../nu2api.legogc/nungc/ngc_obj/../ps2dma.c", 0xDB)("Attempted to DmaTag_End without Begin or Add");
    }
    size = ((end - (u32)lbl_8040AE08[0]) >> 4) - 1;
    if (size > 0xFFFF) {
        NuDebugMsgProlog("../nu2api.legogc/nungc/ngc_obj/../ps2dma.c", 0xDF)("Warning - dma packet exceeds 1MB");
    }
    *(s16*)lbl_8040AE08[0] = size;
    lbl_8040AE08[0] = NULL;
    out.address = end;
    return out;
}

/* Stripped string (0x80192E8C..0x80192EA4; nothing references it). */
static const char unk_80192E8C[24] = "Call to invalid memory";
