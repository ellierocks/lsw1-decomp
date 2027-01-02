#include "types.h"
#include "nucore/nufile.h"

extern struct numemfile_s lbl_803120C0[];
extern struct BlockInfo lbl_801FD080[];
extern s32 lbl_80407A40;
extern char lbl_8018CB9C[];
extern char lbl_8018CBC8[];
extern char str_NuFileEndBlockRead_ReadPastEnd[];

extern void* memcpy();
extern s32 strlen(char* s);
extern s32 fn_8003A224(s32 handle, void* data, s32 size, s32 flag);
extern s32 fn_8000A604(s32 slot, void* data, s32 size);
extern s32 NuFileSeek(s32 handle, s32 offset, s32 origin);
extern void (*NuErrorProlog(char* file, s32 line))();
extern void (*NuDebugMsgProlog(char* file, s32 line))();

inline s32 fn_800059A0(s32 handle, void* data, s32 size)
{
    if (handle >= 0x1000) {
        return fn_8003A224(handle - 0x1000, data, size, 0);
    } else if (handle >= 0x400) {
        s32 n = size;
        s32 avail = lbl_803120C0[handle - 0x400].end - lbl_803120C0[handle - 0x400].curr + 1;
        if (n > avail) {
            n = avail;
        }
        if (n != 0) {
            memcpy(lbl_803120C0[handle - 0x400].curr, data, n);
            lbl_803120C0[handle - 0x400].curr += n;
        }
        return n;
    } else {
        return fn_8000A604(handle - 1, data, size);
    }
}

s32 NuFileWriteString(s32 handle, char* str)
{
    struct {
        s32 size;
        s32 handle;
    } args;
    s32 size;

    /* This block preserves the handle move before the inlined writer's branches. */
    do {
        args.size = strlen(str);
        args.handle = handle;
        size = args.size;
    } while (0);
    return fn_800059A0(args.handle, str, size);
}

void NuFileEndBlkRead(s32 handle)
{
    s32 pos;
    s32 i = --lbl_80407A40;

    pos = NuFilePos(handle);
    if (pos != lbl_801FD080[i].pos + lbl_801FD080[i].hdr.size) {
        if (pos > lbl_801FD080[i].pos + lbl_801FD080[i].hdr.size) {
            NuDebugMsgProlog(lbl_8018CB9C, 0xA59)(str_NuFileEndBlockRead_ReadPastEnd);
        }
        NuFileSeek(handle, lbl_801FD080[i].pos + lbl_801FD080[i].hdr.size, 0);
    }
}

void NuFileReldirFix(struct nufileentry_s* dev, char* path)
{
    char* start = path;
    char* src = path;
    char* dst = path;

    while (*src != 0) {
        if (*src == dev->dirSeparator && src[1] == '.' && src[2] == '.' && src[3] == *src) {
            dst = src;
            while (dst > start) {
                if (*--dst == src[3]) {
                    src += 3;
                    break;
                }
                if (*dst == ':') {
                    dst++;
                    src += 4;
                    break;
                }
            }
            if (dst <= start) {
                NuErrorProlog(lbl_8018CB9C, 0x2F0)(lbl_8018CBC8);
            }
        }
        *dst++ = *src++;
    }
    *dst = 0;
}
