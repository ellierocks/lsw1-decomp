#include "types.h"
#include "numath/VuMath.h"

struct ngcstream_adpcm_loop_s {
    u16 pred_scale;
    u16 yn1;
    u16 yn2;
};

struct dsp_hdr_s {
    u32 num_samples;
    u32 num_adpcm_nibbles;
    u32 sample_rate;
    u16 loop_flag;
    u16 format;
    u32 sa;
    u32 ea;
    u32 ca;
    u16 coef[16];
    u16 gain;
    u16 ps;
    u16 yn1;
    u16 yn2;
    u16 lps;
    u16 lyn1;
    u16 lyn2;
    u16 pad[11];
};

struct ax_pb_addr_s {
    u16 loopFlag;
    u16 format;
    u16 loopAddressHi;
    u16 loopAddressLo;
    u16 endAddressHi;
    u16 endAddressLo;
    u16 currentAddressHi;
    u16 currentAddressLo;
};

struct ax_pb_adpcm_s {
    u16 a[8][2];
    u16 gain;
    u16 pred_scale;
    u16 yn1;
    u16 yn2;
};

struct ax_pb_src_s {
    u16 ratioHi;
    u16 ratioLo;
    u16 currentAddressFrac;
    u16 last_samples[4];
};

struct ax_pb_mix_s {
    u16 vL;
    u16 vDeltaL;
    u16 vR;
    u16 vDeltaR;
    u16 pad[14];
};

struct stream_track_s {
    char *name;
    u32 unk[4];
};

/* .bss: retail range, address order (tools/bss_promote.py) */
u8 lbl_802B0C20[0x20] __attribute__((section(".bss")));
char lbl_802B0C40[0x20] __attribute__((section(".bss")));
static u8 lbl_802B0C60[0x8] __attribute__((section(".bss")));
static u8 lbl_802B0C68[0xB8] __attribute__((section(".bss")));
static struct ax_pb_addr_s lbl_802B0D20[1] __attribute__((section(".bss")));
static struct ax_pb_addr_s lbl_802B0D30[1] __attribute__((section(".bss")));
static struct ax_pb_adpcm_s lbl_802B0D40[1] __attribute__((section(".bss")));
static struct ax_pb_adpcm_s lbl_802B0D68[1] __attribute__((section(".bss")));
struct ngcstream_adpcm_loop_s lbl_802B0D90[2] __attribute__((section(".bss")));
char lbl_802B0DA0[0x320] __attribute__((aligned(8), section(".bss")));
extern s32 OSSendMessage(void* q, s32 m, s32 f);

extern void fn_800455A4(void);
extern void AXRegisterCallback(void (*cb)(void));

struct ngcstream_ent_s {
    s32 active;
    s32 state;
    s32 id; /* fn_80046124 compares +0x08. */
    s32 requested;
    s32 stream;
    u8 unk14[0x2c];
};

extern struct ngcstream_ent_s lbl_802AFC20[];

extern volatile s32 lbl_804082D8;

extern volatile s32 lbl_804082E0;

extern s32 lbl_804082B4;

extern void (*NuWarningProlog(char *, s32))(char *, ...);
/* fn_80047078 initializes 64 records with a 0x14-byte stride. */
struct stream_voice {
    void *voice;
    s32 unk4;
    s32 state;
    s32 index;
    s32 status;
};
extern struct stream_voice lbl_8034C080[];
/* fn_8004730C reads the callback index at +0x18. */
struct stream_callback {
    u8 unk0[0x18];
    s32 index;
};
extern void OSInitMessageQueue(void *, void *, s32);
extern s32 OSCreateThread(void *, void *, s32, void *, s32, s32, s32);
extern void OSResumeThread(void *);
extern void fn_80047404(void);
extern char lbl_8034C580[], lbl_8035C580[], lbl_8036E57F[];
extern void *lbl_8040A4BC, *lbl_8040A4C0;
extern u32 lbl_8040A4E0[2];
extern u32 lbl_8040A4E4;
extern volatile s32 lbl_804082D4;
extern s32 lbl_804082DC;
extern s32 lbl_804082C8;
extern f32 lbl_804082F8;
void AXFreeVoice(void *);
void AXSetVoiceAdpcmLoop(void *, void *);
void AXSetVoiceState(void *, u16);
extern s32 lbl_8040A4DC;
extern void *lbl_8040A4EC;
extern void *lbl_8040A4F0;
extern volatile u32 lbl_8040A4F4;
extern s32 NuFilePos(s32);
extern s32 NuFileRead(s32, void *, s32);
extern s32 NuFileSeek(s32, s32, s32);
extern s32 memset();
extern void DCFlushRange(void *, s32);
extern s32 lbl_804082F0;
extern s32 lbl_804082C4;
extern s32 lbl_804082CC;
extern s32 lbl_804082D0;
extern s32 lbl_8040A4C4[2];
extern s32 lbl_8040A4C8[2];
extern s32 lbl_8040A4CC[2];
extern s32 lbl_8040A4D0[2];
extern s32 lbl_8040A4D4;

void fn_8004605C(void)
{
    lbl_804082B4 = 0;
}

void fn_80046068(void)
{
    AXRegisterCallback(fn_800455A4);
}

void fn_80046090(void)
{
    s32 i;
    for (i = 0; i < 64; i++) {
        if (lbl_802AFC20[i].state == 3) {
            lbl_802AFC20[i].state = 4;
        }
    }
}

s32 fn_80046124(s32 id)
{
    struct ngcstream_ent_s *p = lbl_802AFC20;
    s32 i;
    for (i = 0; i < 64; p++, i++) {
        if (p->active && p->id == id)
            return i;
    }
    return -1;
}

void fn_80046168(void)
{
    void **buffer;
    s32 *sequence;
    s32 i;
    s32 *sizes = lbl_8040A4C4;
    s32 capacity = 0x10000;
    s32 *serial = &lbl_8040A4D4;
    sequence = lbl_8040A4CC;
    buffer = &lbl_8040A4BC;
    i = 0;
    do {
        if (*(s32 *)(i + (s32)sizes) == 0) {
            if (NuFilePos(lbl_804082F0) >= lbl_804082C4) {
                if (!lbl_804082CC) {
                    memset(*buffer, 0, 0x10000);
                    DCFlushRange(*buffer, 0x10000);
                    *sequence = (*serial)++;
                    *(s32 *)(i + (s32)sizes) = capacity;
                    lbl_804082D0++;
                    return;
                }
                NuFileSeek(lbl_804082F0, 0xc0, 0);
            }
            *(s32 *)(i + (s32)sizes) = NuFileRead(lbl_804082F0, *buffer, 0x10000);
            *sequence = (*serial)++;
            return;
        }
        sequence++;
        buffer++;
        i += 4;
    } while ((s32)sequence <= (s32)lbl_8040A4D0);
}


static const char ngcstreaming_file[] = "../nu2api.legogc/nusound3/ngc/ngc_obj/../NGCStreaming.c";
static const char unk_801943F4[] __attribute__((section(".rodata"))) = "!";
static const char ngcstreaming_voice0_dropped[] = "VOICE0 DROPPED\n";

void ARQPostRequest(void *, u32, u32, u32, u32, u32, u32, void *);
void fn_80047300(void);
extern s32 lbl_8040A4D8;
extern s32 lbl_8040A4E8;

struct ngcstream_arq_req_s {
    u32 data[8];
};

static inline void StreamARQCopy(u32 src, u32 dst, u32 len) {
    struct ngcstream_arq_req_s req;

    while (lbl_804082D8 != 0) {}
    if (((src + 0x1F) & ~0x1F) != src) {
        NuErrorProlog(ngcstreaming_file, 0x149)(unk_801943F4);
    }
    if (((dst + 0x1F) & ~0x1F) != dst) {
        NuErrorProlog(ngcstreaming_file, 0x14B)(unk_801943F4);
    }
    lbl_804082D8 = 1;
    ARQPostRequest(&req, 1, 0, 1, src, dst, len, (void *)fn_80047300);
    while (lbl_804082D8 != 0) {}
}

void fn_80046264(s32 arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_8040A4C4[i] != 0 && lbl_8040A4CC[i] == lbl_8040A4D8) {
            u32 start = lbl_8040A4E8 * 0x8000;
            u32 end = start + 0x8000;
            if (lbl_8040A4F4 >= start && lbl_8040A4F4 < end && arg0 == 0) {
                return;
            }
            {
                u8 *p = (u8 *)(&lbl_8040A4BC)[i];
                StreamARQCopy((u32)p, lbl_8040A4E0[0] + (lbl_8040A4E8 << 15), 0x8000);
            }
            {
                u8 *p = (u8 *)(&lbl_8040A4BC)[i];
                StreamARQCopy((u32)(p + 0x8000), lbl_8040A4E4 + (lbl_8040A4E8 << 15), 0x8000);
            }
            if (lbl_8040A4E8 == 0 && arg0 == 0) {
                u8 *buf = (u8 *)(&lbl_8040A4BC)[i];
                lbl_802B0D90[0].pred_scale = buf[0];
                lbl_802B0D90[0].yn1 = 0;
                lbl_802B0D90[0].yn2 = 0;
                lbl_802B0D90[1].pred_scale = buf[0x8000];
                lbl_802B0D90[1].yn1 = 0;
                lbl_802B0D90[1].yn2 = 0;
                lbl_8040A4DC = 1;
            }
            lbl_8040A4C4[i] = 0;
            lbl_8040A4E8 = 1 - lbl_8040A4E8;
            lbl_8040A4D8++;
            return;
        }
    }
}

void fn_80046500(void) {
    struct stream_voice *record;
    void **secondary;
    u32 state;
    s32 finished;
    u32 address;
    void *voice;

    record = (struct stream_voice *)lbl_8034C580;
    while (record > (struct stream_voice *)lbl_8034C580 - 64) {
        secondary = &lbl_8040A4F0;
        --record;
        voice = record->voice;
        if ((voice != NULL) && ((s32) record->index >= 0) && ((s32) record->status == 0)) {
            state = record->state;
            finished = 0;
            switch (state) {
            case 0:
                break;
            case 1:
                AXSetVoiceState(voice, 1);
                AXSetVoiceState(lbl_8040A4F0, 1);
                record->state = 2;
                break;
            case 2:
                record->state = 3;
                break;
            case 4:
                AXSetVoiceState(voice, 0);
                AXSetVoiceState(lbl_8040A4F0, 0);
                record->state = 0;
                break;
            case 3:
                if ((s32) (*(u16 *)((s8 *)(voice) + (0x146))) != 0) {
                    address = ((*(u16 *)((s8 *)(voice) + (0x1B2))) << 0x10) | (*(u16 *)((s8 *)(voice) + (0x1B4)));
                    lbl_8040A4F4 = ((s32) address / 2) - lbl_8040A4E0[0];
                    if ((s32) lbl_8040A4DC != 0) {
                        lbl_8040A4DC = 0;
                        if (lbl_8040A4EC != NULL) {
                            AXSetVoiceAdpcmLoop(lbl_8040A4EC, &lbl_802B0D90[0]);
                        }
                        if (lbl_8040A4F0 != NULL) {
                            AXSetVoiceAdpcmLoop(lbl_8040A4F0, &lbl_802B0D90[1]);
                        }
                    }
                } else {
                case 5:
                    finished = 1;
                }
                break;
            }
            if (finished != 0) {
                NuWarningProlog(ngcstreaming_file, 0x1EF)((s32 *)"VOICE0 DROPPED FROM STOP\n");
                AXSetVoiceState(record->voice, 0);
                AXSetVoiceState(*secondary, 0);
                AXFreeVoice(record->voice);
                AXFreeVoice(*secondary);
                record->voice = 0;
                *secondary = 0;
                lbl_8040A4EC = 0;
                record->state = 0;
            }
        }
    }
}

extern s32 OSReceiveMessage(void *, void *, s32);
extern void NuFileClose(s32);
extern s32 NuFileOpen(char *, s32);
extern s32 NuFileSize(char *);
extern void *AXAcquireVoice(s32, void (*)(struct stream_callback *), s32);
extern void (*NuDebugMsgProlog(const char *, s32))(const char *, ...);
extern void AXSetVoiceType(void *, u16);
extern void AXSetVoiceAddr(void *, void *);
extern void AXSetVoiceAdpcm(void *, void *);
extern void AXSetVoiceMix(void *, void *);
extern void AXSetVoiceVe(void *, void *);
extern void AXSetVoiceSrcType(void *, u32);
extern void AXSetVoiceSrc(void *, void *);
extern void fn_8004730C(struct stream_callback *);

extern struct stream_track_s *lbl_8040AE40;
extern s32 lbl_804082C0;
extern f32 lbl_804082AC;
extern f32 lbl_804082B0;
extern s32 lbl_804082EC;
extern s32 lbl_804082F4;
extern struct ax_pb_mix_s lbl_801BA578[2];
extern struct ax_pb_mix_s lbl_801BA59C[];

void fn_800466E4(void) {
    switch ((u32)lbl_804082D4) {
    case 1:
    case 2: {
        s32 track;
        s32 i, j;
        u32 ratio;
        struct ax_pb_src_s src;

        if (lbl_804082F0 != 0) {
            NuFileClose(lbl_804082F0);
            lbl_804082F0 = 0;
        }
        track = lbl_804082C8;
        lbl_804082F0 = NuFileOpen(lbl_8040AE40[track].name, 0);
        if (lbl_804082F0 != 0) {
            lbl_804082C4 = NuFileSize(lbl_8040AE40[track].name);
            NuFileRead(lbl_804082F0, lbl_802B0C60, 0xC0);
            for (i = 0; i < 2; i++) {
                u32 aram;
                u32 addr;
                lbl_802B0D20[i].loopFlag = 1;
                lbl_802B0D20[i].format = 0;
                aram = lbl_8040A4E0[i] * 2;
                addr = aram + 2;
                lbl_802B0D20[i].loopAddressHi = addr >> 16;
                lbl_802B0D20[i].loopAddressLo = addr;
                addr = aram + 0x1FFFF;
                lbl_802B0D20[i].endAddressHi = addr >> 16;
                lbl_802B0D20[i].endAddressLo = addr;
                addr = aram + 2;
                lbl_802B0D20[i].currentAddressHi = addr >> 16;
                lbl_802B0D20[i].currentAddressLo = addr;
                for (j = 0; j < 8; j++) {
                    lbl_802B0D40[i].a[j][0] = ((struct dsp_hdr_s *)lbl_802B0C60)[i].coef[j * 2];
                    lbl_802B0D40[i].a[j][1] = ((struct dsp_hdr_s *)lbl_802B0C60)[i].coef[j * 2 + 1];
                }
                lbl_802B0D40[i].gain = ((struct dsp_hdr_s *)lbl_802B0C60)[i].gain;
                lbl_802B0D40[i].pred_scale = ((struct dsp_hdr_s *)lbl_802B0C60)[i].ps;
                lbl_802B0D40[i].yn1 = ((struct dsp_hdr_s *)lbl_802B0C60)[i].yn1;
                lbl_802B0D40[i].yn2 = ((struct dsp_hdr_s *)lbl_802B0C60)[i].yn2;
                lbl_802B0D90[i].pred_scale = ((struct dsp_hdr_s *)lbl_802B0C60)[i].lps;
                lbl_802B0D90[i].yn1 = ((struct dsp_hdr_s *)lbl_802B0C60)[i].lyn1;
                lbl_802B0D90[i].yn2 = ((struct dsp_hdr_s *)lbl_802B0C60)[i].lyn2;
            }
            lbl_8040A4F4 = 0;
            lbl_8040A4C4[0] = lbl_8040A4C8[0] = 0;
            lbl_8040A4CC[0] = lbl_8040A4D0[0] = 0;
            lbl_8040A4E8 = 0;
            lbl_8040A4D4 = 0;
            lbl_8040A4D8 = 0;
            lbl_8040A4DC = 0;
            fn_80046168();
            fn_80046168();
            fn_80046264(1);
            fn_80046264(1);
            lbl_8040A4EC = AXAcquireVoice(0x1F, fn_8004730C, 0);
            if (lbl_8040A4EC == NULL) {
                NuDebugMsgProlog(ngcstreaming_file, 0x25A)("Unable to accquire voice!");
                break;
            }
            lbl_8040A4F0 = AXAcquireVoice(0x1F, fn_8004730C, 0);
            if (lbl_8040A4F0 == NULL) {
                NuDebugMsgProlog(ngcstreaming_file, 0x260)("Unable to accquire voice!");
                break;
            }
            ratio = (u32)(((f32)((struct dsp_hdr_s *)lbl_802B0C60)[0].sample_rate / 32000.0f) * 65536.0f);
            src.ratioHi = ratio >> 16;
            src.ratioLo = ratio;
            src.currentAddressFrac = 0;
            src.last_samples[0] = 0;
            src.last_samples[1] = 0;
            src.last_samples[2] = 0;
            src.last_samples[3] = 0;
            {
                void **v0 = &lbl_8040A4EC;
                void **v1 = &lbl_8040A4F0;
                AXSetVoiceType(*v0, 1);
                AXSetVoiceType(*v1, 1);
                AXSetVoiceAddr(*v0, &lbl_802B0D20[0]);
                AXSetVoiceAdpcm(*v0, &lbl_802B0D40[0]);
                AXSetVoiceAdpcmLoop(*v0, &lbl_802B0D90[0]);
                AXSetVoiceAddr(*v1, &lbl_802B0D30[0]);
                AXSetVoiceAdpcm(*v1, &lbl_802B0D68[0]);
                AXSetVoiceAdpcmLoop(*v1, &lbl_802B0D90[1]);
            }
            if (lbl_804082C0 != 0) {
                f32 scale = lbl_804082AC * lbl_804082B0;
                lbl_801BA578[0].vL = (s16)((f32)lbl_804082E0 * scale);
                lbl_801BA578[0].vR = 0;
                lbl_801BA578[1].vL = 0;
                lbl_801BA578[1].vR = (s16)((f32)lbl_804082E0 * scale);
            } else {
                s32 v = lbl_804082E0;
                s32 v0 = lbl_804082E0;
                s32 v1 = lbl_804082E0;
                lbl_801BA578[0].vL = v0;
                lbl_801BA578[0].vR = v0;
                lbl_801BA578[1].vR = v1;
                lbl_801BA578[1].vL = v1;
                (void)v;
            }
            {
                void **v0 = &lbl_8040A4EC;
                void **v1 = &lbl_8040A4F0;
                AXSetVoiceMix(*v0, &lbl_801BA578[0]);
                AXSetVoiceVe(*v0, &lbl_804082EC);
                AXSetVoiceMix(*v1, lbl_801BA59C);
                AXSetVoiceVe(*v1, &lbl_804082EC);
                AXSetVoiceSrcType(*v0, 1);
                AXSetVoiceSrc(*v0, &src);
                AXSetVoiceSrcType(*v1, 1);
                AXSetVoiceSrc(*v1, &src);
                {
                    struct stream_callback *v = (struct stream_callback *)lbl_8040A4EC;
                    lbl_8034C080[v->index].status = 0;
                    lbl_8034C080[v->index].index = 0;
                    lbl_8034C080[v->index].unk4 = 0;
                    lbl_8034C080[v->index].voice = *v0;
                    if (lbl_804082D4 != 2) {
                        lbl_8034C080[v->index].state = 1;
                    }
                }
            }
            lbl_804082F4 = track;
            if (lbl_804082D4 == 2) {
                lbl_804082D4 = 4;
            } else {
                lbl_804082D4 = 3;
            }
            lbl_804082D0 = 0;
        } else {
            lbl_804082D0 = 0;
            lbl_804082F4 = -1;
            lbl_804082D4 = 0;
        }
        break;
    }
    case 3: {
        void *recv;
        u32 msg;
        fn_80046168();
        fn_80046264(0);
        if (lbl_804082C0 != 0) {
            f32 scale = lbl_804082AC * lbl_804082B0;
            s32 vL = (s32)((f32)lbl_804082E0 * scale);
            s32 vR = (s32)((f32)lbl_804082E0 * scale);
            if (vL != lbl_801BA578[0].vL || vR != lbl_801BA578[1].vR) {
                lbl_801BA578[0].vL = vL;
                lbl_801BA578[0].vR = 0;
                lbl_801BA578[1].vL = 0;
                lbl_801BA578[1].vR = vR;
                if (lbl_8040A4EC != NULL) {
                    AXSetVoiceMix(lbl_8040A4EC, &lbl_801BA578[0]);
                }
                if (lbl_8040A4F0 != NULL) {
                    AXSetVoiceMix(lbl_8040A4F0, &lbl_801BA578[1]);
                }
            }
        } else {
            s32 v = (s32)((f32)(lbl_804082E0 >> 1) * (lbl_804082AC * lbl_804082B0));
            if (v != lbl_801BA578[0].vL || v != lbl_801BA578[1].vR) {
                lbl_801BA578[0].vL = v;
                lbl_801BA578[0].vR = v;
                lbl_801BA578[1].vR = v;
                lbl_801BA578[1].vL = v;
                if (lbl_8040A4EC != NULL) {
                    AXSetVoiceMix(lbl_8040A4EC, &lbl_801BA578[0]);
                }
                if (lbl_8040A4F0 != NULL) {
                    AXSetVoiceMix(lbl_8040A4F0, &lbl_801BA578[1]);
                }
            }
        }
        msg = 0;
        if (OSReceiveMessage(lbl_802B0C20, &recv, 0) != 0) {
            msg = (u32)recv;
        }
        if (lbl_804082D0 > 3) {
            msg = 7;
        }
        switch (msg) {
        case 1:
        case 2:
            if (lbl_804082C8 != lbl_804082F4) {
                lbl_8034C080[((struct stream_callback *)lbl_8040A4EC)->index].state = 5;
                NuFileClose(lbl_804082F0);
                lbl_804082F0 = 0;
                lbl_804082D4 = 1;
                if (msg == 2) {
                    lbl_804082CC = 1;
                } else {
                    lbl_804082CC = 0;
                }
            }
            break;
        case 6:
            lbl_804082D4 = 4;
            lbl_8034C080[((struct stream_callback *)lbl_8040A4EC)->index].state = 4;
            break;
        case 7:
            lbl_8034C080[((struct stream_callback *)lbl_8040A4EC)->index].state = 5;
            NuFileClose(lbl_804082F0);
            lbl_804082F4 = -1;
            lbl_804082F0 = 0;
            lbl_804082D4 = 0;
            break;
        }
        break;
    }
    case 0: {
        void *recv;
        u32 msg = 0;
        if (OSReceiveMessage(lbl_802B0C20, &recv, 0) != 0) {
            msg = (u32)recv;
        }
        switch (msg) {
        case 1:
        case 2:
        case 3:
        case 4:
            lbl_804082D4 = (msg == 3) ? 2 : 1;
            if (msg == 4 || msg == 2) {
                lbl_804082CC = 1;
            } else {
                lbl_804082CC = 0;
            }
            break;
        }
        break;
    }
    case 4: {
        void *recv;
        u32 msg = 0;
        if (OSReceiveMessage(lbl_802B0C20, &recv, 0) != 0) {
            msg = (u32)recv;
        }
        switch (msg) {
        case 7:
            lbl_8034C080[((struct stream_callback *)lbl_8040A4EC)->index].state = 5;
            NuFileClose(lbl_804082F0);
            lbl_804082F4 = -1;
            lbl_804082F0 = 0;
            lbl_804082D4 = 0;
            break;
        case 5:
            lbl_8034C080[((struct stream_callback *)lbl_8040A4EC)->index].state = 1;
            lbl_804082D4 = 3;
            break;
        }
        break;
    }
    default:
        NuErrorProlog(ngcstreaming_file, 0x35D)("unknown state");
        break;
    }
}

void fn_80047078(s32 *p)
{
    struct stream_voice *v;
    s32 n;
    OSInitMessageQueue(lbl_802B0C20, lbl_802B0C40, 8);
    lbl_8040A4BC = lbl_8034C580;
    lbl_8040A4C0 = lbl_8035C580;
    lbl_8040A4E0[0] = *p;
    *p += 0x10000;
    lbl_8040A4E4 = *p;
    *p += 0x10000;
    lbl_804082D4 = 0;
    v = lbl_8034C080;
    for (n = 64; n; n--, v++) {
        v->index = -1;
        v->voice = 0;
        v->state = 0;
        v->status = -59;
    }
    if (!OSCreateThread(lbl_802B0DA0, fn_80047404, 0, lbl_8036E57F, 0x2000, lbl_804082DC, 0))
        NuErrorProlog(ngcstreaming_file, 0x3c4)("unable to create music thread");
    OSResumeThread(lbl_802B0DA0);
}

void fn_80047198(s32 id, s32 volume, s32 a, s32 b) {
    if (id >= 0) {
        lbl_804082C8 = id;
        lbl_804082E0 = (s32)((f32)volume * lbl_804082F8);
        if (b) {
            if (a)
                OSSendMessage(lbl_802B0C20, 4, 1);
            else
                OSSendMessage(lbl_802B0C20, 2, 1);
        } else {
            if (a)
                OSSendMessage(lbl_802B0C20, 3, 1);
            else
                OSSendMessage(lbl_802B0C20, 1, 1);
        }
    }
}

void fn_80047260(void)
{
    OSSendMessage(lbl_802B0C20, 6, 1);
}

void fn_80047290(void)
{
    OSSendMessage(lbl_802B0C20, 5, 1);
}

void fn_800472C0(void)
{
    OSSendMessage(lbl_802B0C20, 7, 1);
}

void fn_800472F0(s32 a)
{
    lbl_804082E0 = a << 1;
}
void fn_800472FC(void)
{
}

void fn_80047300(void)
{
    lbl_804082D8 = 0;
}

void fn_8004730C(struct stream_callback *p)
{
    NuWarningProlog(ngcstreaming_file, 0x1A8)(ngcstreaming_voice0_dropped);
    lbl_8034C080[p->index].voice = 0;
    lbl_8034C080[p->index].state = 0;
}
