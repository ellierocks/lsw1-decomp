#include "nucore/nufile.h"

#include "lsw/nufiletypes.h"
#include "lsw/numtltypes.h"
#include "lsw/nufile.h"

char* strcat(char*, char*);

extern s32 lbl_8040ACE8;

struct nufileentry_s *fn_8000556C(s32 arg0, s32 arg1)
{
    s32 i;
    if (arg0 == -3) return lbl_80407A68;
    if (arg0 == -2 || arg0 == -1) arg0 = 2;
    for (i = 0; i < lbl_8040ACE8; i++) {
        if (lbl_8030FE80[i].id == arg0 &&
            (arg1 < 0 || arg1 == lbl_8030FE80[i].device))
            return &lbl_8030FE80[i];
    }
    return 0;
}

void (*NuErrorProlog(char *, s32))(char *, ...);
extern char lbl_8018CB9C[];
extern char lbl_8018CBE0[];
extern char lbl_8030FF1C[];
void strcpy(char *, char *);

struct nufileentry_s *fn_800034A0(struct nufileentry_s *arg0)
{
    if (lbl_8040ACE8 > 15)
        NuErrorProlog(lbl_8018CB9C, 0x329)(lbl_8018CBE0);
    lbl_8030FE80[lbl_8040ACE8] = *arg0;
    strcpy(lbl_8030FF1C + lbl_8040ACE8 * 0x224, lbl_80407A68->currentDirectory);
    strcpy(lbl_8030FF1C + lbl_8040ACE8 * 0x224 + 0x80, lbl_80407A68->path11C);
    strcpy(lbl_8030FF1C + lbl_8040ACE8 * 0x224 + 0x100, lbl_80407A68->path19C);
    lbl_8040ACE8++;
    return (struct nufileentry_s *)(lbl_8030FF1C + lbl_8040ACE8 * 0x224 - 0x2c0);
}

void (*NuDebugMsgProlog(char *, s32))(char *, ...);
s32 NuFilePos(s32);

s32 NuStrCpy(char *, char *);
void NuStrCat(char *, char *);
extern char lbl_8018CC48[];
extern char lbl_8018CC44[];
#define FILE_NAME "../nu2api.legogc/nucore/ngc_obj/../nufile.c"
#define MAX_DEVICE_NAME 8
#define MESSAGE_(line) NuDebugMsgProlog_(FILE_NAME, line)

extern NuFileInfo file_info[] asm("lbl_80200080");
extern int nufile_lsn_allowed asm("lbl_80407A54");
extern int nufile_buffering_enabled asm("lbl_80407A5C");
extern int NuFileStatus_(NUFILE file) asm("NuFileStatus");
extern ErrorFunction *NuDebugMsgProlog_(char *file, int line) asm("NuDebugMsgProlog");
extern int NuFileSeek_(NUFILE file, int offset, int origin) asm("NuFileSeek");
extern int NuSoundFOpenSize(int file) asm("fn_80044AE0");
extern int NuPSFileOpen(char *name, int mode) asm("NuRndrTri3d");
extern int NuMcOpen(int port, int slot, char *name, int mode, int async) asm("fn_8003A214");
extern NUFILE_DEVICE *default_device asm("lbl_80407A68");
extern NUDATHDR *curr_dat asm("lbl_80407A4C");
extern NUFILE NuDatFileOpen_(NUDATHDR *dat, char *name, NUFILEMODE mode) asm("NuDatFileOpen");
extern NUFILE_DEVICE nufile_devices[NUFILE_MAXDEVICES] asm("lbl_8030FE80");
extern int NuStrNICmp(char *a, char *b, int size) asm("fn_800076E4");
extern int numdevices asm("lbl_8040ACE8");

static inline NUFILE_DEVICE *NuFileGetDeviceFromPath(char *path) {
    NUFILE_DEVICE *device = 0;
    int length;
    int i;

    for (length = 0; length < MAX_DEVICE_NAME; length++) {
        if (path[length] == ':') {
            break;
        }
    }
    if (length < MAX_DEVICE_NAME) {
        for (i = 0; i < numdevices; i++) {
            if (NuStrNICmp(path, nufile_devices[i].name, nufile_devices[i].match_length) == 0) {
                device = &nufile_devices[i];
                break;
            }
        }
    }
    return device;
}

NUFILE NuFileOpen(char *name, NUFILEMODE mode) {
    char path[NUFILE_PATH_SIZE];
    NUFILE_DEVICE *device;
    int slot;
    int fd;
    int size;
    int lsn;
    char *disc_name;

    device = NuFileGetDeviceFromPath(name);
    if (device == 0) {
        if (curr_dat != 0 && mode != NUFILE_WRITE && mode != NUFILE_APPEND) {
            NUFILE dat_file = NuDatFileOpen_(curr_dat, name, mode);

            if (dat_file != 0) {
                return dat_file;
            }
            return 0;
        }
        device = default_device;
    }
    device->format_name(device, path, name, sizeof(path));
    if (device->type == DEVICE_DISC) {
        strcat(path, DISC_VERSION);
    }

    if (device->type == DEVICE_CARD) {
        fd = NuMcOpen(path[2] - '0', path[3] - '0', &path[device->name_length], mode, 0);
        if (fd >= 0) {
            fd += NUFILE_CARD_BASE;
        } else {
            fd = 0;
        }
        return fd;
    }

    fd = NuPSFileOpen(path, mode);
    if (fd < 0) {
        MESSAGE_(1475)("!!!!!!!!!!!!!!!!!!! opening file %s failed!!!!!!!!!!!!!!!!!!!!1", path);
        return 0;
    }
    MESSAGE_(1479)("opening file %s ok!(%d)", path, fd + 1);
    slot = fd;
    memset(&file_info[slot], 0, sizeof(NuFileInfo));
    file_info[slot].fd = slot;
    file_info[slot].mode = mode;

    if (mode != NUFILE_WRITE) {
        if (slot >= FIRST_SOUND_FILE) {
            file_info[slot].size = NuSoundFOpenSize(slot);
        } else {
            do {
                size = NuFileSeek_(slot + 1, 0, NUFILE_SEEK_END);
                if (size < 0) {
                    MESSAGE_(1505)("NuFileOpen - size seek failed - retrying");
                }
            } while (size < 0);
            file_info[slot].size = size;
            if (mode == NUFILE_READ_NOWAIT) {
                while (NuFileStatus_(slot + 1)) {
                }
            }
            do {
                size = NuFileSeek_(slot + 1, 0, NUFILE_SEEK_START);
                if (size < 0) {
                    MESSAGE_(1516)("NuFileOpen - size seek restore failed - retrying");
                }
            } while (size < 0);
            if (mode == NUFILE_READ_NOWAIT) {
                while (NuFileStatus_(slot + 1)) {
                }
            }
        }
    } else {
        file_info[slot].size = 0;
    }
    if (mode == NUFILE_READ) {
        file_info[slot].buffered = nufile_buffering_enabled;
    }

    if (nufile_lsn_allowed != 0 && (device->type == DEVICE_CD || device->type == DEVICE_DVD)) {
        disc_name = &path[strlen(device->root) - 1];
        file_info[slot].lsn = lsn;
    } else {
        file_info[slot].lsn = 0;
    }
    return slot + 1;
}

void fn_800055EC(char *path)
{
    char separator[2];
    s32 len;
    s32 first = (s8)*path;
    *(u16*)separator = *(u16*)lbl_8018CC44;
    if (first) {
        len = NuStrCpy(lbl_80407A68->currentDirectory, path);
        if (len && path[len - 1] != '\\' && path[len - 1] != '/') {
            separator[0] = lbl_80407A68->dirSeparator;
            NuStrCat(lbl_80407A68->currentDirectory, separator);
        }
    } else {
        *(lbl_80407A68->currentDirectory) = first;
    }
    NuDebugMsgProlog(lbl_8018CB9C, 0x50c)(lbl_8018CC48);
    NuDebugMsgProlog(lbl_8018CB9C, 0x50d)(lbl_80407A68->currentDirectory);
}

extern s32 lbl_80407A40;
extern char str_NuFileBeginBlkRead_BlockHeaderMismatch[];
s32 NuFileBeginBlkRead(s32 file, s32 tag)
{
    s32 index = lbl_80407A40++;
    s32 pos = NuFilePos(file);
    if (index > 1 && pos >= lbl_801FD080[index - 1].pos + lbl_801FD080[index - 1].hdr.size) {
        lbl_80407A40--;
        return 0;
    }
    lbl_801FD080[index].pos = NuFilePos(file);
    NuFileRead(file, &lbl_801FD080[index], 8);
    if (lbl_801FD080[index].hdr.size < 0) lbl_801FD080[index].hdr.size = -lbl_801FD080[index].hdr.size;
    if (tag && tag != lbl_801FD080[index].hdr.blk)
        NuErrorProlog(lbl_8018CB9C, 0xa3c)(str_NuFileBeginBlkRead_BlockHeaderMismatch);
    return lbl_801FD080[index].hdr.blk;
}
char *NuStrStr(char *, char *);
s32 NuStrICmp(char *, char *);
static inline void normalize(char *p, char separator)
{

    if (*p) do {
        switch ((s8)*p) {
        case 'a' ... 'z': *p -= 32; break;
        case '/': case '\\': *p = separator; break;
        }
        p++;
    } while (*p);
}
s32 NuDatFileFindTree(struct nudathdr_s *header, char *name)
{
    char path[256];
    char *slash;
    s32 index;
    if (*name == '@') name += 4;
    NuStrCpy(path, name);
    normalize(path, '\\');
    name = path;
    index = header->filetree[0].childix;
    slash = NuStrStr(name, lbl_8018CC44);
    if (slash) *slash = 0;
    do {
        if (NuStrICmp(header->filetree[index].txt, name) == 0) {
            if (!slash) {
                s32 child = header->filetree[index].childix;
                if (child <= 0) return -child;
                return -1;
            }
            name = slash + 1;
            index = header->filetree[index].childix;
            slash = NuStrStr(name, lbl_8018CC44);
            if (slash) *slash = 0;
        } else index = header->filetree[index].sibix;
    } while (index);
    return -1;
}

extern s32 lbl_80407A5C;
extern char str_NuFileClose_CloseFailedRetrying[];
s32 NuFileSeek(s32, s32, s32);
void NuMemFileClose(s32);
s32 fn_80009C00(s32);
void fn_8003A22C(s32, s32);
extern void *memset();
static inline void close_file(s32 file)
{
    struct nufileslot_s *info;
    if (file >= 0x1000) fn_8003A22C(file - 0x1000, 0);
    else if (file >= 0x400) NuMemFileClose(file);
    else {
        file--;
        while (fn_80009C00(file) < 0) {
            NuDebugMsgProlog(lbl_8018CB9C, 0x626)(str_NuFileClose_CloseFailedRetrying);
            NuErrorProlog(lbl_8018CB9C, 0x627)(str_NuFileClose_CloseFailedRetrying);
        }
        info = &lbl_80200080[file];
        if (info->buffer) info->buffer->owner = 0;
        memset(info, 0, 0x28);
    }
}
s32 NuFileSize(char *name)
{
    s32 saved = lbl_80407A5C;
    s32 result;
    s32 file;
    lbl_80407A5C = 0;
    if (lbl_80407A4C) {
        s32 index = NuDatFileFindTree((struct nudathdr_s *)lbl_80407A4C, (char *)name);
        if (index) return lbl_80407A4C->finfo[index].uplen;
    }
    result = -1;
    if (name && *name) {
        file = NuFileOpen(name, 0);
        if (file) {
            while (NuFileSeek(file, 0, 2) < 0) {}
            result = NuFilePos(file);
            close_file(file);
        }
    }
    lbl_80407A5C = saved;
    return result;
}

s32 NuDatFilePos(s32);
s32 fn_8003A234(s32, s32, s32, s32);
s32 fn_8000A64C(s32, s32, s32);
extern char str_NuFilePos_SeekFailed[];
extern char str_NuFilePos_SeekFailedRetrying[];
static inline s32 mempos(s32 file)
{
    if (file >= 0x800) return NuDatFilePos(file);
    file -= 0x400;
    return lbl_803120C0[file].curr - lbl_803120C0[file].start;
}

s32 NuFilePos(s32 file)
{
    s32 pos;
    struct nufileslot_s *info;
    if (file >= 0x1000) {
        pos = fn_8003A234(file - 0x1000, 0, 2, 0);
        if (pos < 0) NuDebugMsgProlog(lbl_8018CB9C, 0x6e7)(str_NuFilePos_SeekFailed, pos);
        return pos;
    }
    if (file >= 0x400) {
        return mempos(file);
    }
    file--;
    info = &lbl_80200080[file];
    if (info->buffered) return info->position;
    while ((pos = fn_8000A64C(file, 0, 1)) < 0)
        NuDebugMsgProlog(lbl_8018CB9C, 0x6f4)(str_NuFilePos_SeekFailedRetrying, pos);
    return pos;
}

s32 NuDatFileSeek(s32, s32, s32);
static inline s32 memseek(s32 file, s32 offset, s32 whence)
{
    if (file >= 0x800) return NuDatFileSeek(file, offset, whence);
    file -= 0x400;
    switch (whence) {
    case 0:
    default: lbl_803120C0[file].curr = lbl_803120C0[file].start + offset; break;
    case 1: lbl_803120C0[file].curr += offset; break;
    case 2: lbl_803120C0[file].curr = lbl_803120C0[file].end - offset; break;
    }
    offset = lbl_803120C0[file].curr - lbl_803120C0[file].start;
    return offset;
}
s32 NuFileSeek(s32 file, s32 offset, s32 whence)
{
    struct nufileslot_s *info;
    if (file >= 0x1000) return fn_8003A234(file - 0x1000, offset, whence, 0);
    if (file >= 0x400) return memseek(file, offset, whence);
    file--;
    info = &lbl_80200080[file];
    if (info->buffered) {
        switch (whence) {
        case 0:
        default: info->position = offset; break;
        case 1: info->position += offset; break;
        case 2: info->position = info->size - offset; break;
        }
        return info->position;
    }
    return fn_8000A64C(file, offset, whence);
}


void NuTexCreate(void);
s32 fn_8000A788(void);
extern s32 lbl_8040A2C0;
s32 NuDatFileOpenSize(s32 arg0)
{
    NuTexCreate();
    memset(&lbl_803120C0, 0, 0x190);
    memset(&lbl_80312250, 0, 0x280);
    lbl_8040A2C0 = fn_8000A788();
    return arg0;
}

extern s32 lbl_80407A54;
extern s32 lbl_8040A2C0;
void fn_8000A834(s32);
void fn_8000A86C(s32);
extern s32 lbl_80312248[];
extern char str_NuDatFileOpen_FileNotFound[];
extern char str_NuDatFileOpen_NoFreeHandles[];
extern char str_NuDatFileOpen_Opened[];
extern char str_NuDatFileOpen_SeekErrorRetrying[];

s32 NuPPUnpack(void*, void*);
extern char str_NuDatFileLoadBuffer_LsnReadingFile[];
extern char str_NuDatFileLoadBuffer_LsnReadingPacked[];
extern char str_NuDatFileLoadBuffer_NotAligned[];

s32 NuDatFileLoadBufferLsn(struct nudathdr_s* ndh, char* name, void* buffer, s32 size)
{
    struct nudatinfo_s* info;
    s32 index;
    s32 packed;
    s32 length;
    s32 readSize;
    s32 offset;
    void* src;
    if (lbl_80407A54 && ndh->start_lsn && size > 0x7ff && !ndh->dfhandle) {
        index = NuDatFileFindTree(ndh, name);
        if (index >= 0) {
            info = index + ndh->finfo;
            if (info->ppack) {
                packed = info->flen;
                length = info->uplen;
                offset = packed - 256;
                offset = length - offset;
                readSize = (packed + 0x7ff) & ~0x7ff;
                offset += (64 - ((s32)buffer + offset & 63)) & 63;
                src = (char*)buffer + offset;
                if (readSize + offset > size) goto overflow;
                NuDebugMsgProlog(lbl_8018CB9C, 0xbda)(str_NuDatFileLoadBuffer_LsnReadingPacked, name, packed, length);
                NuPPUnpack(src, buffer);
                return length;
            } else {
                length = info->flen;
                readSize = (length + 0x7ff) & ~0x7ff;
                if (readSize > size) goto overflow;
                NuDebugMsgProlog(lbl_8018CB9C, 0xbec)(str_NuDatFileLoadBuffer_LsnReadingFile, name, length);
                if ((s32)buffer & 63) {
                    NuDebugMsgProlog(lbl_8018CB9C, 0xbee)(str_NuDatFileLoadBuffer_NotAligned);
                }
            }
            return length;
        }
    }
    return 0;
overflow:
    return -1;
}

s32 NuDatFileRead(s32, void*, s32);
s32 fn_8003A21C(s32, void*, s32, s32);
s32 fn_80009E94(s32, void*, s32);
void* memcpy();
extern s32 lbl_80407A58;

static inline s32 read_memory(s32 handle, void* data, s32 size)
{
    s32 n = size;
    s32 avail;
    if (handle >= 0x800) return NuDatFileRead(handle, data, size);
    handle -= 0x400;
    avail = lbl_803120C0[handle].end - lbl_803120C0[handle].curr + 1;
    if (size > avail) n = avail;
    if (n) {
        memcpy(data, lbl_803120C0[handle].curr, n);
        lbl_803120C0[handle].curr += n;
    }
    return n;
}

static inline void allocate_buffer(struct nufileslot_s* file)
{
    s32 i;
    s32 age = lbl_80407A58;
    s32 index = 0;
    struct nufilebuffer_s* buffer;
    for (i = 0; i < 4; i++) {
        if (lbl_802005A8[i].age < age) {
            age = lbl_802005A8[i].age;
            index = i;
        }
    }
    buffer = &lbl_802005A8[index];
    if (buffer->owner) buffer->owner->buffer = 0;
    buffer->owner = file;
    buffer->age = lbl_80407A58++;
    file->buffer = buffer;
    if (file->bufferSize) {
        fn_8000A64C(file->handle, -file->bufferSize, 1);
        fn_80009E94(file->handle, buffer->data, file->bufferSize);
    }
}

s32 NuFileRead(s32 handle, void* data, s32 size)
{
    struct nufileslot_s* file;
    s32 read;
    s32 offset;
    s32 avail;
    s32 n;
    char* dest;
    if (handle >= 0x1000) return fn_8003A21C(handle - 0x1000, data, size, 0);
    if (handle >= 0x400) return read_memory(handle, data, size);
    handle--;
    file = &lbl_80200080[handle];
    if (file->buffered) {
        if (!file->buffer) allocate_buffer(file);
        dest = data;
        read = 0;
        if (size > 0) do {
            if (file->position >= file->size) break;
            if (file->position < file->bufferStart || file->position >= file->bufferStart + file->bufferSize) {
                if (file->position != file->devicePosition) {
                    fn_8000A64C(file->handle, file->position, 0);
                    file->devicePosition = file->position;
                }
                file->bufferSize = fn_80009E94(file->handle, file->buffer->data, 0x400);
                file->bufferStart = file->devicePosition;
                file->devicePosition += file->bufferSize;
            }
            n = size;
            offset = file->position - file->bufferStart;
            avail = file->bufferSize - offset;
            if (size > avail) n = avail;
            if (n) memcpy(dest, (void*)(offset + (u32)file->buffer + 8), n);
            dest += n;
            read += n;
            size -= n;
            file->position += n;
        } while (size > 0);
        return read;
    }
    return fn_80009E94(handle, data, size);
}

s32 NuRndrTri3d(char*, s32);
s32 fn_800076E4(char*, char*, s32);
s32 NuFileStatus(s32);
s32 fn_8003A214(s32, s32, char*, s32, s32);
s32 fn_80044AE0(s32);
s32 strlen(char*);
extern char lbl_8018CC68[];
extern char lbl_8018CCAC[];
extern char str_NuFile_OpenFailed[];
extern char str_NuFileOpen_SizeSeekFailedRetrying[];
extern char str_NuFileOpen_SizeSeekRestoreFailedRetrying[];

static inline struct nufileentry_s* device_from_path(char* path)
{
    s32 i;
    s32 j;
    struct nufileentry_s* device = 0;
    for (i = 0; i < 8; i++) if (path[i] == ':') break;
    if (i < 8) {
        for (j = 0; j < lbl_8040ACE8; j++) {
            if (!fn_800076E4(path, lbl_8030FE80[j].prefix, lbl_8030FE80[j].prefixLength)) {
                device = &lbl_8030FE80[j];
                break;
            }
        }
    }
    return device;
}

s32 NuPPLoadBuffer(s32, void*, s32);
s32 fn_8003A23C(s32);
s32 fn_80005FF4(s32);
extern s32 lbl_80407A60;
extern s32 lbl_80407A6C;
extern char str_NuFileLoadBuffer_ReadFailureRetrying[];
extern char str_NuFileLoadBuffer_SeekFailureRetrying[];
extern char str_NuFileLoadBuffer_Trace[];

static inline s32 file_size(s32 handle)
{
    if (handle >= 0x1000) return fn_8003A23C(handle - 0x1000);
    if (handle >= 0x800) return fn_80005FF4(handle);
    if (handle >= 0x400) return lbl_803120C0[handle - 0x400].end - lbl_803120C0[handle - 0x400].start;
    return lbl_80200080[handle - 1].size;
}

s32 NuFileLoadBuffer(char* name, void* buffer, s32 size)
{
    s32 length;
    s32 handle;
    lbl_80407A6C = 0;
    length = 0;
    if (lbl_80407A4C) {
        length = NuDatFileLoadBuffer(lbl_80407A4C, name, buffer, size);
        lbl_80407A6C = 100;
    }
    if (!length) {
        lbl_80407A6C = 1;
        if (NuFileExists(name)) {
            lbl_80407A6C = 2;
            handle = NuFileOpen(name, 0);
            if (handle) {
                lbl_80407A6C = 3;
                if (lbl_80407A60) {
                    lbl_80407A6C = 4;
                    length = NuPPLoadBuffer(handle, buffer, size);
                } else {
                    lbl_80407A6C = 5;
                    length = file_size(handle);
                    if (length <= size && length) {
                        lbl_80407A6C = 6;
                        while (NuFileRead(handle, buffer, length) < 0) {
                            lbl_80407A6C = 7;
                            NuDebugMsgProlog(lbl_8018CB9C, 0x7a0)(str_NuFileLoadBuffer_ReadFailureRetrying);
                            while (NuFileSeek(handle, 0, 0) < 0) {
                                NuDebugMsgProlog(lbl_8018CB9C, 0x7a2)(str_NuFileLoadBuffer_SeekFailureRetrying);
                            }
                        }
                    } else {
                        length = 0;
                        lbl_80407A6C = 8;
                    }
                }
                close_file(handle);
            }
        }
    }
    if (length) NuDebugMsgProlog(lbl_8018CB9C, 0x7b4)(str_NuFileLoadBuffer_Trace, name, buffer, length);
    return length;
}

void fn_8000A714(s32, s32, s32*);
extern char str_NuDatFileLoadBuffer_LsnBufferOverrun[];
extern char str_NuDatFileLoadBuffer_ReadErrorRetrying[];
extern char str_NuDatFileLoadBuffer_SeekErrorRetrying[];
extern char str_NuDatFileLoadBuffer_Unpacking[];

static inline s32 status(s32 handle)
{
    s32 result = 0;
    if (handle <= 0x3ff) {
        fn_8000A714(handle - 1, 0, &result);
        return result;
    }
    return 0;
}

NUFILE NuDatFileOpen(NUDATHDR *dat, char *name, NUFILEMODE mode);

s32 NuDatFileLoadBuffer(struct nudathdr_s* ndh, char* name, void* buffer, s32 size)
{
    s32 result;
    s32 handle;
    s32 index;
    s32 length;
    s32 packed;
    void* src;
    if (lbl_80407A54 && ndh->start_lsn) {
        result = NuDatFileLoadBufferLsn(ndh, name, buffer, size);
        if (result >= 0) return result;
        NuDebugMsgProlog(lbl_8018CB9C, 0xc0b)(str_NuDatFileLoadBuffer_LsnBufferOverrun, name);
    }
    handle = NuDatFileOpen(ndh, name, 0);
    if (handle) {
        index = handle - 0x800;
        if (ndh->openmode == 3) while (status(ndh->fh)) {}
        if (lbl_80312250[index].packed) {
            length = lbl_80312250[index].unpackedSize;
            packed = lbl_80312250[index].len;
            src = (char*)buffer + (length + 256);
            src = (char*)src - packed;
            if (length + 256 <= size && length) {
                while (NuDatFileRead(handle, src, packed) < 0) {
                    NuDebugMsgProlog(lbl_8018CB9C, 0xc1c)(str_NuDatFileLoadBuffer_ReadErrorRetrying);
                    while (NuDatFileSeek(handle, 0, 0) < 0) {
                        NuDebugMsgProlog(lbl_8018CB9C, 0xc1f)(str_NuDatFileLoadBuffer_SeekErrorRetrying);
                    }
                }
                if (ndh->openmode == 3) while (status(ndh->fh)) {}
                close_file(handle);
                NuDebugMsgProlog(lbl_8018CB9C, 0xc24)(str_NuDatFileLoadBuffer_Unpacking, name);
                NuPPUnpack(src, buffer);
                return length;
            }
        } else {
            length = lbl_80312250[index].len;
            if (length <= size && length) {
                while (NuDatFileRead(handle, buffer, length) < 0) {
                    NuDebugMsgProlog(lbl_8018CB9C, 0xc35)(str_NuDatFileLoadBuffer_ReadErrorRetrying);
                    while (NuDatFileSeek(handle, 0, 0) < 0) {
                        NuDebugMsgProlog(lbl_8018CB9C, 0xc38)(str_NuDatFileLoadBuffer_SeekErrorRetrying);
                    }
                }
                if (ndh->openmode == 3) while (status(ndh->fh)) {}
                close_file(handle);
                return length;
            }
        }
        close_file(handle);
    }
    return 0;
}

s32 NuStrLen(char*);
/* This retail call retains the allocator diagnostic file and line arguments. */
void* NuMemAlloc(s32, char*, s32);
extern char str_NuDatOpenEx_ReadErrorRetrying[];
extern char str_NuDatOpenEx_SeekErrorRetrying[];

/* .bss: retail range, address order (tools/bss_promote.py) */
struct BlockInfo lbl_801FD080[0x3000 / sizeof(struct BlockInfo)] __attribute__((section(".bss")));
struct nufileslot_s lbl_80200080[0x528 / sizeof(struct nufileslot_s)] __attribute__((section(".bss")));
struct nufilebuffer_s lbl_802005A8[0x1020 / sizeof(struct nufilebuffer_s)] __attribute__((section(".bss")));
extern NuDatFile datfiles[NUDAT_MAX_FILES] asm("lbl_80312250");
extern int NuDatFileFindTree_(NUDATHDR *dat, char *name) asm("NuDatFileFindTree");
extern int file_criticalsection asm("lbl_8040A2C0");
extern void NuThreadCriticalSectionEnd(int section) asm("fn_8000A86C");
extern void NuThreadCriticalSectionBegin(int section) asm("fn_8000A834");

static inline FORCE_INLINE int take_dat_file(void) {
    int slot;
    int i;

    NuThreadCriticalSectionBegin(file_criticalsection);
    slot = -1;
    for (i = 0; i < NUDAT_MAX_FILES; i++) {
        if (datfiles[i].used == 0) {
            datfiles[i].used = 1;
            slot = i;
            break;
        }
    }
    NuThreadCriticalSectionEnd(file_criticalsection);
    return slot;
}

NUFILE NuDatFileOpen(NUDATHDR *dat, char *name, NUFILEMODE mode) {
    int slot;
    int index;
    int pos;

    if (mode == NUFILE_READ && dat->dfhandle == 0) {
        slot = take_dat_file();
        if (slot != -1) {
            index = NuDatFileFindTree_(dat, name);
            if (index >= 0) {
                datfiles[slot].dat = dat;
                datfiles[slot].foffset = dat->finfo[index].foffset;
                datfiles[slot].pos = datfiles[slot].foffset;
                datfiles[slot].flen = dat->finfo[index].flen;
                if (datfiles[slot].flen == 0) {
                    datfiles[slot].used = 0;
                    return 0;
                }
                datfiles[slot].uplen = dat->finfo[index].uplen;
                datfiles[slot].ppack = dat->finfo[index].ppack;
                do {
                    pos = NuFileSeek_(dat->fh, dat->finfo[index].foffset, NUFILE_SEEK_START);
                    if (pos < 0) {
                        MESSAGE_(3323)("NuDatFileOpen - recoverable seek error - retrying");
                    }
                } while (pos < 0);
                dat->fhpos = datfiles[slot].pos;
                dat->dfhandle = slot + NUFILE_DAT_BASE;
                MESSAGE_(3328)("NuDatFileOpen - opened %s", name);
                return slot + NUFILE_DAT_BASE;
            } else {
                datfiles[slot].used = 0;
                MESSAGE_(3334)("NuDatFileOpen - File %s not found in datfile", name);
            }
        } else {

            datfiles[slot].used = 0;
            MESSAGE_(3339)("NuDatFileOpen - No free dat handles");
        }
    }
    return 0;
}


#define IOCTL_GET_STATUS 0
#define ERROR_(line) NuErrorProlog_(FILE_NAME, line)

extern int NuFileRead_(NUFILE file, void *data, int size) asm("NuFileRead");
extern int NuStrCpy_(char *out, char *in) asm("NuStrCpy");
extern void *NuMemAllocFn(int size, char *file, int line) asm("NuMemAlloc");
extern int NuStrLen_(char *s) asm("NuStrLen");
extern NUFILE NuFileOpen_(char *name, NUFILEMODE mode) asm("NuFileOpen");
extern ErrorFunction *NuErrorProlog_(char *file, int line) asm("NuErrorProlog");
extern int NuPSFileClose(int fd) asm("fn_80009C00");
extern void NuMemFileClose_(NUFILE file) asm("NuMemFileClose");
extern int NuMcClose(int fd, int async) asm("fn_8003A22C");
extern void NuPSFileIoctl(int fd, int command, int *result) asm("fn_8000A714");

static inline void NuFileClose_(NUFILE file) {
    NuFileInfo *info;

    if (file >= NUFILE_CARD_BASE) {
        NuMcClose(file - NUFILE_CARD_BASE, 0);
    } else if (file >= NUFILE_MEM_BASE) {
        NuMemFileClose_(file);
    } else {
        file--;
        while (NuPSFileClose(file) < 0) {
            MESSAGE_(1574)("NuFileClose - close failed, retrying");
            ERROR_(1575)("NuFileClose - close failed, retrying");
        }
        info = &file_info[file];
        if (info->buffer != 0) {
            info->buffer->owner = 0;
        }
        memset(info, 0, sizeof(NuFileInfo));
    }
}

static inline void NuFileUpCase(NUFILE_DEVICE *device, char *path) {
    char separator = device != 0 ? device->separator : '\\';

    while (*path != 0) {
        switch (*path) {
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
        case 'g':
        case 'h':
        case 'i':
        case 'j':
        case 'k':
        case 'l':
        case 'm':
        case 'n':
        case 'o':
        case 'p':
        case 'q':
        case 'r':
        case 's':
        case 't':
        case 'u':
        case 'v':
        case 'w':
        case 'x':
        case 'y':
        case 'z':
            *path -= 'a' - 'A';
            break;
        case '/':
        case '\\':
            *path = separator;
            break;
        }
        path++;
    }
}

static inline void NuFileFormatName(char *out, char *name, int size) {
    default_device->format_name(default_device, out, name, size);
}

static inline int NuFileStatus_inline(NUFILE file) {
    int result = 0;

    if (file < NUFILE_MEM_BASE) {
        NuPSFileIoctl(file - 1, IOCTL_GET_STATUS, &result);
        return result;
    }
    return 0;
}

static inline void wait_for_file(NUFILE file, int mode) {
    if (mode == NUFILE_READ_NOWAIT) {
        while (NuFileStatus_inline(file)) {
        }
    }
}

NUDATHDR *NuDatOpenEx(char *name, variptr_t *buffer, int *size, short mode) {
    char path[NUFILE_PATH_SIZE];
    int table[2];
    int lsn;
    int buffering = nufile_buffering_enabled;
    int file = NuFileOpen_(name, mode);
    NUDATHDR *dat;
    char *cursor;
    char *dat_path;
    int path_size;
    int dat_size;
    int bytes;
    int i;

    if (file != 0) {
        wait_for_file(file, mode);

        while (NuFileRead_(file, (char *)table, sizeof(table)) < 0) {
            MESSAGE_(3458)("NuDatOpenEx - recoverable read error, retrying");
            while (NuFileSeek_(file, 0, NUFILE_SEEK_START) < 0) {
                MESSAGE_(3460)("NuDatOpenEx - recoverable seek error, retrying");
            }
        }
        wait_for_file(file, mode);
        while (NuFileSeek_(file, table[0], NUFILE_SEEK_START) < 0) {
            MESSAGE_(3466)("NuDatOpenEx - recoverable seek error, retrying");
        }
        wait_for_file(file, mode);

        NuFileFormatName(path, name, sizeof(path));
        path_size = (NuStrLen_(path) + 16) & 0xFFFFFFF0;
        dat_size = table[1] + sizeof(NUDATHDR);
        bytes = path_size + dat_size;
        if (buffer != 0) {
            dat = buffer->any;
            buffer->bytes = (char *)dat + bytes;
            if (size != 0) {
                *size = bytes;
            }
            dat->intalloc = 0;
        } else {
            dat = NuMemAllocFn(bytes, FILE_NAME, 3492);
            dat->intalloc = 1;
        }
        if (dat != 0) {
            cursor = (char *)(dat + 1);
            dat_path = cursor;
            cursor += path_size;
            dat->path = dat_path;
            NuStrCpy_(dat_path, path);

            while (NuFileRead_(file, cursor, table[1]) < 0) {
                MESSAGE_(3502)("NuDatOpenEx - recoverable read error, retrying");
                while (NuFileSeek_(file, table[0], NUFILE_SEEK_START) < 0) {
                    MESSAGE_(3504)("NuDatOpenEx - recoverable seek error, retrying");
                }
            }
            wait_for_file(file, mode);

            dat->ver = ((int *)cursor)[0];
            dat->nfiles = ((int *)cursor)[1];
            cursor += 8;
            dat->finfo = (NUDATFINFO *)cursor;
            cursor += dat->nfiles * sizeof(NUDATFINFO);
            dat->treecnt = *(int *)cursor;
            cursor += 4;
            dat->filetree = (NUDFNODE *)cursor;
            cursor += dat->treecnt * sizeof(NUDFNODE);
            dat->leafnamesize = *(int *)cursor;
            cursor += 4;
            dat->leafnames = cursor;

            for (i = 0; i < dat->treecnt; i++) {
                dat->filetree[i].txt += (int)cursor;
            }
            dat->filetree[0].txt = 0;
            dat->fh = file;
            dat->openmode = mode;
            dat->dfhandle = 0;
            dat->fhpos = 0;
            if (nufile_lsn_allowed != 0 && default_device->type == DEVICE_DISC) {
                __builtin_strcpy(path, "\\");
                strcat(path, default_device->working_dir);
                strcat(path, name);
                strcat(path, DISC_VERSION);
                NuFileUpCase(default_device, path);
                dat->start_lsn = lsn;
            } else {
                dat->start_lsn = 0;
            }
            nufile_buffering_enabled = buffering;
            return dat;
        }
        NuFileClose_(file);
    }
    nufile_buffering_enabled = buffering;
    return 0;
}
