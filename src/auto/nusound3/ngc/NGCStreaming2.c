#include "types.h"
#include "numath/VuMath.h"

s32 OSYieldThread();
s32 VIWaitForRetrace();
s32 fn_800466E4();
void fn_80047978(void);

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
struct stream_callback {
    u8 unk0[0x18];
    s32 index;
};
struct ngcstream2_adpcm_loop_s {
    u16 pred_scale;
    u16 yn1;
    u16 yn2;
};
struct dsp_hdr2_s {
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
struct ax_pb_addr2_s {
    u16 loopFlag;
    u16 format;
    u16 loopAddressHi;
    u16 loopAddressLo;
    u16 endAddressHi;
    u16 endAddressLo;
    u16 currentAddressHi;
    u16 currentAddressLo;
};
struct ax_pb_adpcm2_s {
    u16 a[8][2];
    u16 gain;
    u16 pred_scale;
    u16 yn1;
    u16 yn2;
};
struct ax_pb_src2_s {
    u16 ratioHi;
    u16 ratioLo;
    u16 currentAddressFrac;
    u16 last_samples[4];
};
struct ax_pb_mix2_s {
    u16 vL;
    u16 vDeltaL;
    u16 vR;
    u16 vDeltaR;
    u16 pad[14];
};
struct stream2_track_s {
    char *name;
    u32 unk[4];
};
void AXFreeVoice(void *);
void AXSetVoiceAdpcmLoop(void *, void *);
void AXSetVoiceState(void *, u16);
/* .bss: retail range, address order (0x802B10C0..0x802B1240) */
u8 lbl_802B10C0[0x20] __attribute__((section(".bss")));
s32 lbl_802B10E0[0x20 / sizeof(s32)] __attribute__((section(".bss")));
static u8 lbl_802B1100[0x8] __attribute__((section(".bss")));
static u8 lbl_802B1108[0xB8] __attribute__((section(".bss")));
struct ax_pb_addr2_s lbl_802B11C0[1] __attribute__((section(".bss")));
struct ax_pb_addr2_s lbl_802B11D0[1] __attribute__((section(".bss")));
struct ax_pb_adpcm2_s lbl_802B11E0[1] __attribute__((section(".bss")));
struct ax_pb_adpcm2_s lbl_802B1208[1] __attribute__((section(".bss")));
struct ngcstream2_adpcm_loop_s lbl_802B1230[1] __attribute__((section(".bss")));
u16 lbl_802B1236[5] __attribute__((section(".bss")));
extern struct stream_voice lbl_8034C080[];
extern s32 lbl_8034C580[];
extern s32 lbl_8036E580[];
extern s32 lbl_8037E580[];
extern s32 lbl_8040A518;
extern u32 lbl_8040A51C[2];
extern u32 lbl_8040A520;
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
extern volatile s32 lbl_80408314;
extern s32 lbl_8040A508[2];
extern s32 lbl_8040A50C[2];
extern s32 lbl_8040A4F8[2];
extern s32 lbl_8040A4FC[2];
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
                    lbl_8040A530 = ((s32) address / 2) - lbl_8040A51C[0];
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
    sequence = lbl_8040A4F8;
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
    } while ((s32)sequence <= (s32)lbl_8040A4FC);
}

static const char unk_801944E4[] = "../nu2api.legogc/nusound3/ngc/ngc_obj/../NGCStreaming2.c";
static const char unk_80194520[] __attribute__((section(".rodata"))) = "!";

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
        NuErrorProlog((char *)unk_801944E4, 0x164)((char *)unk_80194520);
    }
    if (((dst + 0x1F) & ~0x1F) != dst) {
        NuErrorProlog((char *)unk_801944E4, 0x166)((char *)unk_80194520);
    }
    lbl_8040831C = 1;
    ARQPostRequest(&req, 1, 0, 1, src, dst, len, (void *)fn_80048534);
    while (lbl_8040831C != 0) {}
}

void fn_800476DC(s32 arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_8040A508[i] != 0 && lbl_8040A4F8[i] == lbl_8040A514) {
            u32 start = lbl_8040A524 * 0x8000;
            u32 end = start + 0x8000;
            if (lbl_8040A530 >= start && lbl_8040A530 < end && arg0 == 0) {
                return;
            }
            {
                u8 *p = (u8 *)(&lbl_8040A500)[i];
                Stream2ARQCopy((u32)p, lbl_8040A51C[0] + (lbl_8040A524 << 15), 0x8000);
            }
            {
                u8 *p = (u8 *)(&lbl_8040A500)[i];
                Stream2ARQCopy((u32)(p + 0x8000), lbl_8040A520 + (lbl_8040A524 << 15), 0x8000);
            }
            if (lbl_8040A524 == 0 && arg0 == 0) {
                u8 *buf = (u8 *)(&lbl_8040A500)[i];
                lbl_802B1230[0].pred_scale = buf[0];
                lbl_802B1230[0].yn1 = 0;
                lbl_802B1230[0].yn2 = 0;
                lbl_802B1230[1].pred_scale = buf[0x8000];
                lbl_802B1230[1].yn1 = 0;
                lbl_802B1230[1].yn2 = 0;
                lbl_8040A518 = 1;
            }
            lbl_8040A508[i] = 0;
            lbl_8040A524 = 1 - lbl_8040A524;
            lbl_8040A514++;
            return;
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
extern void AXSetVoiceVe(void *, void *);
extern void AXSetVoiceSrcType(void *, u32);
extern void AXSetVoiceSrc(void *, void *);
extern void fn_80048540(struct stream_callback *);
extern void fn_800472FC(void);

extern struct stream2_track_s *lbl_8040AE40;
extern s32 lbl_804082C0;
extern f32 lbl_804082AC;
extern f32 lbl_804082B0;
extern s32 lbl_80408318;
extern s32 lbl_80408320;
extern struct ax_pb_mix2_s lbl_801BA5C0[2];
extern struct ax_pb_mix2_s lbl_801BA5E4[];

void fn_80047978(void) {
    switch ((u32)lbl_80408310) {
    case 1:
    case 2: {
        s32 track;
        s32 i, j;
        u32 ratio;
        struct ax_pb_src2_s src;

        if (lbl_8040AE44 != 0) {
            NuFileClose(lbl_8040AE44);
            lbl_8040AE44 = 0;
        }
        track = lbl_80408304;
        lbl_8040AE44 = NuFileOpen(lbl_8040AE40[track].name, 0);
        if (lbl_8040AE44 != 0) {
            lbl_80408300 = NuFileSize(lbl_8040AE40[track].name);
            NuFileRead(lbl_8040AE44, lbl_802B1100, 0xC0);
            for (i = 0; i < 2; i++) {
                u32 aram;
                u32 addr;
                lbl_802B11C0[i].loopFlag = 1;
                lbl_802B11C0[i].format = 0;
                aram = lbl_8040A51C[i] * 2;
                addr = aram + 2;
                lbl_802B11C0[i].loopAddressHi = addr >> 16;
                lbl_802B11C0[i].loopAddressLo = addr;
                addr = aram + 0x1FFFF;
                lbl_802B11C0[i].endAddressHi = addr >> 16;
                lbl_802B11C0[i].endAddressLo = addr;
                addr = aram + 2;
                lbl_802B11C0[i].currentAddressHi = addr >> 16;
                lbl_802B11C0[i].currentAddressLo = addr;
                for (j = 0; j < 8; j++) {
                    lbl_802B11E0[i].a[j][0] = ((struct dsp_hdr2_s *)lbl_802B1100)[i].coef[j * 2];
                    lbl_802B11E0[i].a[j][1] = ((struct dsp_hdr2_s *)lbl_802B1100)[i].coef[j * 2 + 1];
                }
                lbl_802B11E0[i].gain = ((struct dsp_hdr2_s *)lbl_802B1100)[i].gain;
                lbl_802B11E0[i].pred_scale = ((struct dsp_hdr2_s *)lbl_802B1100)[i].ps;
                lbl_802B11E0[i].yn1 = ((struct dsp_hdr2_s *)lbl_802B1100)[i].yn1;
                lbl_802B11E0[i].yn2 = ((struct dsp_hdr2_s *)lbl_802B1100)[i].yn2;
                lbl_802B1230[i].pred_scale = ((struct dsp_hdr2_s *)lbl_802B1100)[i].lps;
                lbl_802B1230[i].yn1 = ((struct dsp_hdr2_s *)lbl_802B1100)[i].lyn1;
                lbl_802B1230[i].yn2 = ((struct dsp_hdr2_s *)lbl_802B1100)[i].lyn2;
            }
            lbl_8040A530 = 0;
            lbl_8040A508[0] = lbl_8040A50C[0] = 0;
            lbl_8040A4F8[0] = lbl_8040A4FC[0] = 0;
            lbl_8040A524 = 0;
            lbl_8040A510 = 0;
            lbl_8040A514 = 0;
            lbl_8040A518 = 0;
            fn_800475E0();
            fn_800475E0();
            fn_800476DC(1);
            fn_800476DC(1);
            lbl_8040A528 = AXAcquireVoice(0x1F, fn_80048540, 0);
            if (lbl_8040A528 == NULL) {
                NuDebugMsgProlog(unk_801944E4, 0x215)("Unable to accquire B_voice!");
                break;
            }
            lbl_8040A52C = AXAcquireVoice(0x1F, fn_80048540, 0);
            if (lbl_8040A52C == NULL) {
                NuDebugMsgProlog(unk_801944E4, 0x21B)("Unable to accquire B_voice!");
                break;
            }
            ratio = (u32)(((f32)((struct dsp_hdr2_s *)lbl_802B1100)[0].sample_rate / 32000.0f) * 65536.0f);
            src.ratioHi = ratio >> 16;
            src.ratioLo = ratio;
            src.currentAddressFrac = 0;
            src.last_samples[0] = 0;
            src.last_samples[1] = 0;
            src.last_samples[2] = 0;
            src.last_samples[3] = 0;
            {
                void **v0 = &lbl_8040A528;
                void **v1 = &lbl_8040A52C;
                AXSetVoiceType(*v0, 1);
                AXSetVoiceType(*v1, 1);
                AXSetVoiceAddr(*v0, &lbl_802B11C0[0]);
                AXSetVoiceAdpcm(*v0, &lbl_802B11E0[0]);
                AXSetVoiceAdpcmLoop(*v0, &lbl_802B1230[0]);
                AXSetVoiceAddr(*v1, &lbl_802B11D0[0]);
                AXSetVoiceAdpcm(*v1, &lbl_802B1208[0]);
                AXSetVoiceAdpcmLoop(*v1, lbl_802B1236);
            }
            if (lbl_804082C0 != 0) {
                f32 scale = lbl_804082AC * lbl_804082B0;
                lbl_801BA5C0[0].vL = (s16)((f32)lbl_80408314 * scale);
                lbl_801BA5C0[0].vR = 0;
                lbl_801BA5C0[1].vL = 0;
                lbl_801BA5C0[1].vR = (s16)((f32)lbl_80408314 * scale);
            } else {
                s32 v = (s32)((f32)(lbl_80408314 >> 1) * (lbl_804082AC * lbl_804082B0));
                lbl_801BA5C0[0].vL = v;
                lbl_801BA5C0[0].vR = v;
                lbl_801BA5C0[1].vR = v;
                lbl_801BA5C0[1].vL = v;
            }
            {
                void **v0 = &lbl_8040A528;
                void **v1 = &lbl_8040A52C;
                AXSetVoiceMix(*v0, &lbl_801BA5C0[0]);
                AXSetVoiceVe(*v0, &lbl_80408318);
                AXSetVoiceMix(*v1, lbl_801BA5E4);
                AXSetVoiceVe(*v1, &lbl_80408318);
                AXSetVoiceSrcType(*v0, 1);
                AXSetVoiceSrc(*v0, &src);
                AXSetVoiceSrcType(*v1, 1);
                AXSetVoiceSrc(*v1, &src);
                {
                    struct stream_callback *v = (struct stream_callback *)lbl_8040A528;
                    lbl_8034C080[v->index].status = 1;
                    lbl_8034C080[v->index].index = 0;
                    lbl_8034C080[v->index].unk4 = 0;
                    lbl_8034C080[v->index].voice = *v0;
                    if (lbl_80408310 != 2) {
                        lbl_8034C080[v->index].state = 1;
                    }
                }
            }
            lbl_80408320 = track;
            if (lbl_80408310 == 2) {
                lbl_80408310 = 4;
            } else {
                lbl_80408310 = 3;
            }
            lbl_8040830C = 0;
        } else {
            lbl_8040830C = 0;
            lbl_80408320 = -1;
            lbl_80408310 = 0;
        }
        break;
    }
    case 3: {
        void *recv;
        u32 msg;
        fn_800475E0();
        fn_800476DC(0);
        if (lbl_804082C0 != 0) {
            f32 scale = lbl_804082AC * lbl_804082B0;
            s32 vL = (s32)((f32)lbl_80408314 * scale);
            s32 vR = (s32)((f32)lbl_80408314 * scale);
            if (vL != lbl_801BA5C0[0].vL || vR != lbl_801BA5C0[1].vR) {
                lbl_801BA5C0[0].vL = vL;
                lbl_801BA5C0[0].vR = 0;
                lbl_801BA5C0[1].vL = 0;
                lbl_801BA5C0[1].vR = vR;
                if (lbl_8040A528 != NULL) {
                    AXSetVoiceMix(lbl_8040A528, &lbl_801BA5C0[0]);
                }
                if (lbl_8040A52C != NULL) {
                    AXSetVoiceMix(lbl_8040A52C, &lbl_801BA5C0[1]);
                }
            }
        } else {
            s32 v = (s32)((f32)(lbl_80408314 >> 1) * (lbl_804082AC * lbl_804082B0));
            if (v != lbl_801BA5C0[0].vL || v != lbl_801BA5C0[1].vR) {
                lbl_801BA5C0[0].vL = v;
                lbl_801BA5C0[0].vR = v;
                lbl_801BA5C0[1].vR = v;
                lbl_801BA5C0[1].vL = v;
                if (lbl_8040A528 != NULL) {
                    AXSetVoiceMix(lbl_8040A528, &lbl_801BA5C0[0]);
                }
                if (lbl_8040A52C != NULL) {
                    AXSetVoiceMix(lbl_8040A52C, &lbl_801BA5C0[1]);
                }
            }
        }
        msg = 0;
        if (OSReceiveMessage(lbl_802B10C0, &recv, 0) != 0) {
            msg = (u32)recv;
        }
        if (lbl_8040830C > 3) {
            msg = 7;
        }
        switch (msg) {
        case 1:
        case 2:
            if (lbl_80408304 != lbl_80408320) {
                lbl_8034C080[((struct stream_callback *)lbl_8040A528)->index].state = 5;
                NuFileClose(lbl_8040AE44);
                lbl_8040AE44 = 0;
                lbl_80408310 = 1;
                if (msg == 2) {
                    lbl_80408308 = 1;
                } else {
                    lbl_80408308 = 0;
                }
                fn_800472FC();
            }
            break;
        case 6:
            lbl_80408310 = 4;
            lbl_8034C080[((struct stream_callback *)lbl_8040A528)->index].state = 4;
            break;
        case 7:
            lbl_8034C080[((struct stream_callback *)lbl_8040A528)->index].state = 5;
            NuFileClose(lbl_8040AE44);
            lbl_80408320 = -1;
            lbl_8040AE44 = 0;
            lbl_80408310 = 0;
            break;
        }
        break;
    }
    case 0: {
        void *recv;
        u32 msg = 0;
        if (OSReceiveMessage(lbl_802B10C0, &recv, 0) != 0) {
            msg = (u32)recv;
        }
        switch (msg) {
        case 1:
        case 2:
        case 3:
        case 4:
            lbl_80408310 = (msg == 3) ? 2 : 1;
            if (msg == 4 || msg == 2) {
                lbl_80408308 = 1;
            } else {
                lbl_80408308 = 0;
            }
            fn_800472FC();
            break;
        }
        break;
    }
    case 4: {
        void *recv;
        u32 msg = 0;
        if (OSReceiveMessage(lbl_802B10C0, &recv, 0) != 0) {
            msg = (u32)recv;
        }
        switch (msg) {
        case 7:
            lbl_8034C080[((struct stream_callback *)lbl_8040A528)->index].state = 5;
            NuFileClose(lbl_8040AE44);
            lbl_80408320 = -1;
            lbl_8040AE44 = 0;
            lbl_80408310 = 0;
            break;
        case 5:
            lbl_8034C080[((struct stream_callback *)lbl_8040A528)->index].state = 1;
            lbl_80408310 = 3;
            fn_800472FC();
            break;
        }
        break;
    }
    default:
        NuErrorProlog(unk_801944E4, 0x317)("unknown state");
        break;
    }
}

void fn_80048348(s32 *buffer)
{
    s32 next;

    OSInitMessageQueue(lbl_802B10C0, lbl_802B10E0, 8);
    lbl_8040A500 = lbl_8036E580;
    lbl_8040A504 = lbl_8037E580;
    lbl_8040A51C[0] = *buffer;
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
