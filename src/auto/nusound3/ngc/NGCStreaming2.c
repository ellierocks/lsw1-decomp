#include "types.h"
#include "numath/VuMath.h"

s32 OSYieldThread();
s32 VIWaitForRetrace();
s32 fn_800466E4();
s32 fn_80047978();

extern volatile s32 lbl_804082D4;
extern void *lbl_8040A4EC, *lbl_8040A4F0;
extern u16 lbl_801BA578[];
extern void AXSetVoiceMix(void *, void *);
struct stream_voice {
    void *voice;
    s32 unk4;
    s32 state;
    s32 index;
    s32 status;
};
void AXFreeVoice(void *);
void AXSetVoiceAdpcmLoop(void *, void *);
void AXSetVoiceState(void *, u16);
/* .bss: retail range, address order (0x802B10C0..0x802B1240) */
u8 lbl_802B10C0[0x20] __attribute__((section(".bss")));
s32 lbl_802B10E0[0x20 / sizeof(s32)] __attribute__((section(".bss")));
u8 lbl_802B1100[0x8] __attribute__((section(".bss")));
u8 lbl_802B1108[0xB8] __attribute__((section(".bss")));
u8 lbl_802B11C0[0x10] __attribute__((section(".bss")));
u8 lbl_802B11D0[0x10] __attribute__((section(".bss")));
u8 lbl_802B11E0[0x28] __attribute__((section(".bss")));
u8 lbl_802B1208[0x28] __attribute__((section(".bss")));
u16 lbl_802B1230[3] __attribute__((section(".bss")));
u16 lbl_802B1236[5] __attribute__((section(".bss")));
extern s32 lbl_8034C580[];
extern s32 lbl_8036E580[];
extern s32 lbl_8037E580[];
extern s32 lbl_8040A518;
extern s32 lbl_8040A51C;
extern s32 lbl_8040A520;
extern void *lbl_8040A528;
extern void *lbl_8040A52C;
extern volatile u32 lbl_8040A530;
extern void *lbl_8040A500;
extern void *lbl_8040A504;
extern s32 NuFilePos(s32);
extern s32 NuFileRead(s32, void *, s32);
extern s32 NuFileSeek(s32, s32, s32);
extern s32 memset();
extern void DCFlushRange(void *, s32);
extern s32 lbl_8040AE44;
extern f32 lbl_804082F8;
extern s32 lbl_80408300;
extern s32 lbl_80408304;
extern s32 lbl_80408308;
extern s32 lbl_8040830C;
extern volatile s32 lbl_80408310;
extern s32 lbl_80408314;
extern s32 lbl_8040A508[2];
extern s32 lbl_8040A4F8;
extern s32 lbl_8040A4FC;
extern s32 lbl_8040A510;
s32 OSInitMessageQueue(void *, void *, s32);
extern s32 OSSendMessage(void *, s32, s32);

void fn_80047384(void) {
    if (lbl_804082D4 == 1 || lbl_804082D4 == 3) {
        void *voice = lbl_8040A4EC;
        lbl_801BA578[0] = 0;
        lbl_801BA578[2] = 0;
        lbl_801BA578[20] = 0;
        lbl_801BA578[18] = 0;
        if (voice)
            AXSetVoiceMix(voice, lbl_801BA578);
        if (lbl_8040A4F0)
            AXSetVoiceMix(lbl_8040A4F0, lbl_801BA578 + 18);
    }
}
void fn_80047404(void) {
    for (;;) {
        OSYieldThread();
        fn_800466E4();
        fn_80047978();
        VIWaitForRetrace();
    }
}


void NuRndrShadPolys(void) {
    struct stream_voice *record;
    void **secondary;
    u32 state;
    s32 finished;
    u32 address;
    void *voice;

    record = (struct stream_voice *)lbl_8034C580;
    while (record > (struct stream_voice *)lbl_8034C580 - 64) {
        secondary = &lbl_8040A52C;
        --record;
        voice = record->voice;
        if ((voice != NULL) && ((s32) record->index >= 0) && ((s32) record->status == 1)) {
            state = record->state;
            finished = 0;
            switch (state) {
            case 0:
                break;
            case 1:
                AXSetVoiceState(voice, 1);
                AXSetVoiceState(lbl_8040A52C, 1);
                record->state = 2;
                break;
            case 2:
                record->state = 3;
                break;
            case 4:
                AXSetVoiceState(voice, 0);
                AXSetVoiceState(lbl_8040A52C, 0);
                record->state = 0;
                break;
            case 3:
                if ((s32) (*(u16 *)((s8 *)(voice) + (0x146))) != 0) {
                    address = ((*(u16 *)((s8 *)(voice) + (0x1B2))) << 0x10) | (*(u16 *)((s8 *)(voice) + (0x1B4)));
                    lbl_8040A530 = ((s32) address / 2) - lbl_8040A51C;
                    if ((s32) lbl_8040A518 != 0) {
                        lbl_8040A518 = 0;
                        if (lbl_8040A528 != NULL) {
                            AXSetVoiceAdpcmLoop(lbl_8040A528, lbl_802B1230);
                        }
                        if (lbl_8040A52C != NULL) {
                            AXSetVoiceAdpcmLoop(lbl_8040A52C, lbl_802B1236);
                        }
                    }
                } else {
                case 5:
                    finished = 1;
                }
                break;
            }
            if (finished != 0) {
                AXSetVoiceState(record->voice, 0);
                AXSetVoiceState(*secondary, 0);
                AXFreeVoice(record->voice);
                AXFreeVoice(*secondary);
                record->voice = 0;
                *secondary = 0;
                lbl_8040A528 = 0;
                record->state = 0;
            }
        }
    }
}

void fn_800475E0(void)
{
    void **buffer;
    s32 *sequence;
    s32 i;
    s32 *sizes = lbl_8040A508;
    s32 capacity = 0x10000;
    s32 *serial = &lbl_8040A510;
    sequence = &lbl_8040A4F8;
    buffer = &lbl_8040A500;
    i = 0;
    do {
        if (*(s32 *)(i + (s32)sizes) == 0) {
            if (NuFilePos(lbl_8040AE44) >= lbl_80408300) {
                if (!lbl_80408308) {
                    memset(*buffer, 0, 0x10000);
                    DCFlushRange(*buffer, 0x10000);
                    *sequence = (*serial)++;
                    *(s32 *)(i + (s32)sizes) = capacity;
                    lbl_8040830C++;
                    return;
                }
                NuFileSeek(lbl_8040AE44, 0xc0, 0);
            }
            *(s32 *)(i + (s32)sizes) = NuFileRead(lbl_8040AE44, *buffer, 0x10000);
            *sequence = (*serial)++;
            return;
        }
        sequence++;
        buffer++;
        i += 4;
    } while ((s32)sequence <= (s32)&lbl_8040A4FC);
}

/* Pools of asm-only fn_80047978 (retail .rodata 0x801944E4..0x80194570). */
static const char unk_801944E4[] = "../nu2api.legogc/nusound3/ngc/ngc_obj/../NGCStreaming2.c";
static const char unk_80194520[] __attribute__((section(".rodata"))) = "!";
static const char unk_80194524[] = "Unable to accquire B_voice!";
static const char unk_80194540[] = "unknown state";
static const u32 unk_80194550[8] = { 0x43300000, 0, 0x46FA0000, 0x47800000, 0x41E00000, 0, 0x43300000, 0x80000000 };

void ARQPostRequest(void *, u32, u32, u32, u32, u32, u32, void *);
void fn_80048534(void);
extern s32 lbl_8040A514;
extern s32 lbl_8040A524;
extern volatile s32 lbl_8040831C;

struct ngcstream2_arq_req_s {
    u32 data[8];
};

static inline void Stream2ARQCopy(u32 src, u32 dst, u32 len) {
    struct ngcstream2_arq_req_s req;

    while (lbl_8040831C != 0) {}
    if (((src + 0x1F) & ~0x1F) != src) {
        fn_80009948((char *)unk_801944E4, 0x164)((char *)unk_80194520);
    }
    if (((dst + 0x1F) & ~0x1F) != dst) {
        fn_80009948((char *)unk_801944E4, 0x166)((char *)unk_80194520);
    }
    lbl_8040831C = 1;
    ARQPostRequest(&req, 1, 0, 1, src, dst, len, (void *)fn_80048534);
    while (lbl_8040831C != 0) {}
}

void fn_800476DC(s32 arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_8040A508[i] != 0 && (&lbl_8040A4F8)[i] == lbl_8040A514) {
            u32 start = lbl_8040A524 * 0x8000;
            u32 end = start + 0x8000;
            if (lbl_8040A530 >= start && lbl_8040A530 < end && arg0 == 0) {
                return;
            }
            {
                u8 *p = (u8 *)(&lbl_8040A500)[i];
                Stream2ARQCopy((u32)p, lbl_8040A51C + (lbl_8040A524 << 15), 0x8000);
            }
            {
                u8 *p = (u8 *)(&lbl_8040A500)[i];
                Stream2ARQCopy((u32)(p + 0x8000), lbl_8040A520 + (lbl_8040A524 << 15), 0x8000);
            }
            if (lbl_8040A524 == 0 && arg0 == 0) {
                u8 *buf = (u8 *)(&lbl_8040A500)[i];
                lbl_802B1230[0] = buf[0];
                lbl_802B1230[1] = 0;
                lbl_802B1230[2] = 0;
                lbl_802B1230[3] = buf[0x8000];
                lbl_802B1230[4] = 0;
                lbl_802B1230[5] = 0;
                lbl_8040A518 = 1;
            }
            lbl_8040A508[i] = 0;
            lbl_8040A524 = 1 - lbl_8040A524;
            lbl_8040A514++;
            return;
        }
    }
}

void fn_80048348(s32 *buffer)
{
    s32 next;

    OSInitMessageQueue(lbl_802B10C0, lbl_802B10E0, 8);
    lbl_8040A500 = lbl_8036E580;
    lbl_8040A504 = lbl_8037E580;
    lbl_8040A51C = *buffer;
    next = *buffer + 0x10000;
    *buffer = next;
    lbl_8040A520 = next;
    *buffer += 0x10000;
    lbl_80408310 = 0;
    lbl_8040AE44 = 0;
}

void fn_800483D0(s32 movie, s32 volume, s32 loop, s32 option)
{
    if (movie >= 0) {
        lbl_80408304 = movie;
        lbl_80408314 = (s32)((f32)volume * lbl_804082F8);
        if (option != 0) {
            if (loop != 0) {
                OSSendMessage(lbl_802B10C0, 4, 1);
            } else {
                OSSendMessage(lbl_802B10C0, 2, 1);
            }
        } else if (loop != 0) {
            OSSendMessage(lbl_802B10C0, 3, 1);
        } else {
            OSSendMessage(lbl_802B10C0, 1, 1);
        }
    }
}

void fn_80048498(void)
{
    OSSendMessage(lbl_802B10C0, 6, 1);
}

void fn_800484C8(void)
{
    OSSendMessage(lbl_802B10C0, 5, 1);
}

void fn_800484F8(void)
{
    OSSendMessage(lbl_802B10C0, 7, 1);
}

/* Stripped TU with no surviving code (retail .rodata 0x80194578..0x801945D8). */
static const char unk_80194578[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_801945A0[] = "VuMtxInitRot NOT fully implemented!";
static const u64 unk_801945C8[2] = { 0x4330000080000000ULL, 0x3D23D70A3D088889ULL };
