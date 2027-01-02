#include "types.h"
#include "numath/VuMath.h"

extern s32 lbl_80407F30;

struct ngcsound_mix_s { u16 value[18]; };
struct ngcsound_voice_s {
    void *voice;
    s32 state;
    void *position;
    s32 requested;
    s32 stream;
    struct ngcsound_mix_s mix;
    f32 minDistance;
    f32 maxDistance;
};
/* One 0x58-byte slot per sample: retail clears all 1024 with memset(lbl_80299C20, 0, 0x16000)
   and indexes them with mulli 0x58. */
struct ngcsound_slot_s {
    u32 aramAddr;
    u32 aramSize;
    u16 loopFlag;
    u16 format;
    u16 loopAddressHi;
    u16 loopAddressLo;
    u16 endAddressHi;
    u16 endAddressLo;
    u16 currentAddressHi;
    u16 currentAddressLo;
    u16 coef[16];
    u16 gain;
    u16 pred_scale;
    u16 yn1;
    u16 yn2;
    u16 ratioHi;
    u16 ratioLo;
    u16 currentAddressFrac;
    u16 last_samples[4];
    u16 loop_pred_scale;
    u16 loop_yn1;
    u16 loop_yn2;
    s32 initialized;
};
static struct ngcsound_slot_s lbl_80299C20[1024] __attribute__((section(".bss")));
/* Global, yet in this unit's .bss after the slots: NGCStreaming reads it too. Both objects
   name .bss so they stay in declaration order (as puts .lcomm statics after section data);
   -fno-common would lay them out the same. */
struct ngcsound_voice_s lbl_802AFC20[64] __attribute__((section(".bss")));
extern f32 lbl_804082AC, lbl_804082B0;
extern void AXSetVoiceMix(void *, void *);
void AXFreeVoice(void *);
void AXSetVoiceState(void *, u16);
struct nusound_vec_s {
    f32 x, y, z;
};
void NuGobjCalcDims(s32, struct nusound_vec_s *, struct nusound_vec_s *);
void NuRndrShadPolys();
void fn_80046500();
extern s32 lbl_80313298[];
extern f32 NuFsqrt(f32);
void fn_800451B4(s32 a)
{
    lbl_80407F30 = a;
}

static const char ngcsound_file[] = "../nu2api.legogc/nusound3/ngc/ngc_obj/../NGCSound.c";

void fn_800451BC(s32 index)
{
    struct ngcsound_mix_s mix;
    f32 volume = lbl_804082AC * lbl_804082B0;
    mix = lbl_802AFC20[index].mix;
    mix.value[0] = lbl_802AFC20[index].mix.value[0] * volume;
    mix.value[2] = lbl_802AFC20[index].mix.value[2] * volume;
    AXSetVoiceMix(lbl_802AFC20[index].voice, &mix);
}

void NuGobjCalcDims(s32 index, struct nusound_vec_s *listener, struct nusound_vec_s *direction)
{
    struct ngcsound_mix_s mix;
    struct nusound_vec_s delta;
    struct nusound_vec_s *position = lbl_802AFC20[index].position;
    f32 distance;
    f32 falloff;
    f32 left, right;
    f32 volume;
    delta.x = position->x - listener->x;
    delta.y = position->y - listener->y;
    delta.z = position->z - listener->z;
    distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (distance > lbl_802AFC20[index].maxDistance * lbl_802AFC20[index].maxDistance)
        return;
    if (distance > 0.0f)
        distance = NuFsqrt(distance);
    else
        distance = 0.0f;
    if (distance > lbl_802AFC20[index].minDistance)
        falloff = (lbl_802AFC20[index].maxDistance - distance) / (lbl_802AFC20[index].maxDistance - lbl_802AFC20[index].minDistance);
    else
        falloff = 1.0f;
    right = 0.0f;
    if (distance > right) {
        f32 inv = 1.0f / distance;
        f32 pan;
        delta.z *= inv;
        delta.x *= inv;
        delta.y *= inv;
        pan = delta.x * direction->z + delta.z * direction->x;
        if (pan > right) {
            left = 1.0f - pan * 0.5f;
            right = 1.0f;
        } else {
            left = 1.0f;
            right = left - -pan * 0.5f;
        }
    } else {
        left = right = 1.0f;
    }
    volume = lbl_804082AC * lbl_804082B0;
    left *= falloff;
    right *= falloff;
    left *= volume;
    right *= volume;
    mix = lbl_802AFC20[index].mix;
    mix.value[0] = lbl_802AFC20[index].mix.value[0] * left;
    mix.value[2] = lbl_802AFC20[index].mix.value[2] * right;
    AXSetVoiceMix(lbl_802AFC20[index].voice, &mix);
}


void fn_800455A4(void)
{
    s32 index;
    struct ngcsound_voice_s *base;
    struct ngcsound_voice_s *voice;
    u32 state;
    s32 mixIndex;
    u16 active;
    void **voiceSlot;
    void **positionSlot;
    void *position;
    void *direction;

    index = 0;
    do {
        voice = &lbl_802AFC20[index];
        state = voice->state;
        switch (state) {
        case 2:
            AXSetVoiceState(voice->voice, 1);
            voice->state = 3;
            break;
        case 4:
            AXSetVoiceState(voice->voice, 0);
            AXFreeVoice(voice->voice);
            voice->state = 0;
            voice->voice = NULL;
            break;
        case 3:
            active = *(u16 *)((s8 *)voice->voice + 0x146);
            if (active == 0) {
                AXSetVoiceState(voice->voice, 0);
                voiceSlot = &voice->voice;
                AXFreeVoice(*voiceSlot);
                voice->state = active;
                *voiceSlot = (void *)active;
            }
            break;
        }
        index++;
    } while (index <= 63);
    position = lbl_80313298;
    direction = (s8 *)position - 0x10;
    base = lbl_802AFC20;
    positionSlot = (void **)((s8 *)base + 8);
    mixIndex = 0;
    do {
        if (((s32 *)positionSlot)[-1] == 3) {
            if (*positionSlot != NULL) {
                NuGobjCalcDims(mixIndex, position, direction);
            } else {
                fn_800451BC(mixIndex);
            }
        }
        positionSlot = (void **)((s8 *)positionSlot + 64);
        mixIndex++;
    } while (mixIndex <= 63);
    fn_80046500();
    NuRndrShadPolys();
}

void AIInit(void *);
u32 ARGetBaseAddress(void);
u32 ARGetSize(void);
u32 ARInit(void *, u32);
void ARQInit(void);
void ARQPostRequest(void *, u32, u32, u32, u32, u32, u32, void *);
void AXInit(void);
void *AXRegisterCallback(void *);
void AXSetCompressor(u32);
void AXSetMode(u32);
void fn_80047078(u32 *);
void fn_80048348(u32 *);
void fn_8004605C(void);
s32 memset();
extern u32 lbl_804082A0;
extern u32 lbl_804082A4;
extern u32 lbl_804082A8;
extern volatile s32 lbl_804082B4;
struct ngcsound_arq_req_s { u32 data[8]; };

static inline void NGCSound_ARQUpload(u8 *buf) {
    struct ngcsound_arq_req_s req;
    lbl_804082B4 = 1;
    ARQPostRequest(&req, 0, 0, 1, (u32)buf, lbl_804082A4, 0x100, (void *)fn_8004605C);
    while (lbl_804082B4 != 0) {}
}

void fn_800456D8(void) {
    u8 buf[0x100];
    s32 i;
    ARInit(0, 0);
    ARQInit();
    AIInit(0);
    AXInit();
    AXSetCompressor(0);
    memset(lbl_80299C20, 0, 0x16000);
    lbl_804082A0 = ARGetBaseAddress();
    lbl_804082A8 = ARGetSize();
    lbl_804082A4 = lbl_804082A0;
    AXRegisterCallback((void *)fn_800455A4);
    for (i = 0; i < 0x100; i++) {
        buf[i] = 0;
    }
    NGCSound_ARQUpload(buf);
    lbl_804082A4 += 0x100;
    fn_80047078(&lbl_804082A4);
    fn_80048348(&lbl_804082A4);
    AXSetMode(0);
}

void (*NuWarningProlog(char *, s32))(char *, ...);

void fn_80045F70(s32 arg0) {
    struct ngcsound_voice_s *voice;
    u32 count;
    s32 index;

    voice = lbl_802AFC20;
    count = 0;
    index = 0;
    do {
        if (voice->voice == (void *)arg0) {
            voice->state = 0;
            voice->voice = 0;
            NuWarningProlog(ngcsound_file, 0x16B)("VOICE %d DROPPED\n", index);
            if (count++ != 0) {
                NuWarningProlog(ngcsound_file, 0x16F)(" DROPPED MORE THAN ONE VOICE INSTANCE !");
            }
        }
        index += 1;
        voice++;
    } while (index <= 0x3F);
    if (count == 0) {
        NuWarningProlog(ngcsound_file, 0x174)("DROPPED VOICE NOT FOUND - THIS IS VERY BAD.\n");
    }
}

struct ngcsound_dsp_hdr_s {
    u32 numSamples;
    u32 numNibbles;
    u32 sampleRate;
    u16 loopFlag;
    u16 format;
    u32 loopStartOffset;
    u32 loopEndOffset;
    u32 currentAddress;
    u16 coef[16];
    u16 gain;
    u16 pred_scale;
    u16 yn1;
    u16 yn2;
    u16 loop_pred_scale;
    u16 loop_yn1;
    u16 loop_yn2;
    u16 pad[11];
};

u32 strlen(const char *);
s32 NuFilePakGetItem(void *, char *);
s32 NuFilePakGetItemInfo(void *, s32, void **, s32 *);
s32 NuFileOpen(char *, s32);
s32 NuFileSize(char *);
s32 NuFileRead(s32, void *, s32);
void NuFileClose(s32);
extern void *lbl_80408710;

static inline void NGCSound_ARQUploadEx(void *src, u32 dst, u32 len) {
    struct ngcsound_arq_req_s req;
    lbl_804082B4 = 1;
    ARQPostRequest(&req, 0, 0, 1, (u32)src, dst, len, (void *)fn_8004605C);
    while (lbl_804082B4 != 0) {}
}

void fn_800457D4(char *filename, s32 index) {
    u8 pad[0x40];
    struct ngcsound_arq_req_s req0;
    struct ngcsound_dsp_hdr_s hdr;
    struct ngcsound_dsp_hdr_s *pHdr;
    void *pakData;
    u32 addr;
    u32 ratio;
    s32 i;

    memset(&req0, 0, 0x20);
    if (index > 0x400) {
        NuErrorProlog(ngcsound_file, 0x1E4)("Not enough space for SFX\n");
    }
    i = strlen(filename);
    filename[i - 3] = 'd';
    filename[i - 2] = 's';
    filename[i - 1] = 'p';
    if (lbl_80408710 != NULL) {
        s32 entry = NuFilePakGetItem(lbl_80408710, filename);
        u32 size;
        if (entry == 0) {
            NuWarningProlog(ngcsound_file, 0x1F5)("Missing PAK file entry <%s>\n", filename);
            return;
        }
        NuFilePakGetItemInfo(lbl_80408710, entry, &pakData, NULL);
        hdr = *(struct ngcsound_dsp_hdr_s *)pakData;
        size = ((hdr.numNibbles + 0x3f) >> 1) & ~0x1f;
        lbl_80299C20[index].aramAddr = lbl_804082A4;
        lbl_80299C20[index].aramSize = size;
        NGCSound_ARQUploadEx((u8 *)pakData + 0x60, lbl_804082A4, size);
        lbl_804082A4 += size;
    } else {
        s32 fh = NuFileOpen(filename, 0);
        u32 size;
        if (NuFileSize(filename) < 0) {
            NuWarningProlog(ngcsound_file, 0x20F)("WARNING! File size is less than zero <%s>\n", filename);
            return;
        }
        NuFileRead(fh, &hdr, 0x60);
        lbl_80299C20[index].aramAddr = lbl_804082A4;
        size = ((hdr.numNibbles + 0x3f) >> 1) & ~0x1f;
        lbl_80299C20[index].aramSize = size;
        NuFileRead(fh, (void *)lbl_80299C20[index].aramAddr, size);
        NuFileClose(fh);
        lbl_804082A4 += lbl_80299C20[index].aramSize;
    }

    pHdr = &hdr;
    lbl_80299C20[index].loopFlag = pHdr->loopFlag;
    lbl_80299C20[index].format = pHdr->format;
    if (lbl_80299C20[index].loopFlag != 0) {
        lbl_80299C20[index].loop_pred_scale = pHdr->loop_pred_scale;
        lbl_80299C20[index].loop_yn1 = pHdr->loop_yn1;
        lbl_80299C20[index].loop_yn2 = pHdr->loop_yn2;
        addr = pHdr->loopStartOffset + (lbl_80299C20[index].aramAddr << 1);
    } else {
        addr = (lbl_804082A0 << 1) + 2;
    }
    lbl_80299C20[index].loopAddressLo = addr;
    lbl_80299C20[index].loopAddressHi = addr >> 16;

    addr = pHdr->loopEndOffset + (lbl_80299C20[index].aramAddr << 1);
    lbl_80299C20[index].endAddressLo = addr;
    lbl_80299C20[index].endAddressHi = addr >> 16;

    addr = pHdr->currentAddress + (lbl_80299C20[index].aramAddr << 1);
    lbl_80299C20[index].currentAddressLo = addr;
    lbl_80299C20[index].currentAddressHi = addr >> 16;

    lbl_80299C20[index].coef[0] = pHdr->coef[0];
    lbl_80299C20[index].coef[1] = pHdr->coef[1];
    lbl_80299C20[index].coef[2] = pHdr->coef[2];
    lbl_80299C20[index].coef[3] = pHdr->coef[3];
    lbl_80299C20[index].coef[4] = pHdr->coef[4];
    lbl_80299C20[index].coef[5] = pHdr->coef[5];
    lbl_80299C20[index].coef[6] = pHdr->coef[6];
    lbl_80299C20[index].coef[7] = pHdr->coef[7];
    lbl_80299C20[index].coef[8] = pHdr->coef[8];
    lbl_80299C20[index].coef[9] = pHdr->coef[9];
    lbl_80299C20[index].coef[10] = pHdr->coef[10];
    lbl_80299C20[index].coef[11] = pHdr->coef[11];
    lbl_80299C20[index].coef[12] = pHdr->coef[12];
    lbl_80299C20[index].coef[13] = pHdr->coef[13];
    lbl_80299C20[index].coef[14] = pHdr->coef[14];
    lbl_80299C20[index].coef[15] = pHdr->coef[15];
    lbl_80299C20[index].gain = pHdr->gain;
    lbl_80299C20[index].pred_scale = pHdr->pred_scale;
    lbl_80299C20[index].yn1 = pHdr->yn1;
    lbl_80299C20[index].yn2 = pHdr->yn2;

    ratio = (u32)(((f32)pHdr->sampleRate / 32000.0f) * 65536.0f);
    lbl_80299C20[index].ratioHi = ratio >> 16;
    lbl_80299C20[index].ratioLo = ratio;
    lbl_80299C20[index].currentAddressFrac = 0;
    lbl_80299C20[index].last_samples[0] = 0;
    lbl_80299C20[index].last_samples[1] = 0;
    lbl_80299C20[index].last_samples[2] = 0;
    lbl_80299C20[index].last_samples[3] = 0;
    lbl_80299C20[index].initialized = 1;
}

/* Pools of asm-only fn_80045E40 (retail .rodata 0x801942B0..0x8019436B). */
static const char unk_801942B0[] = "NGCAUDIO -> sampleid <%i> is not initialized, sound will be ignored";
static const char unk_801942F4[] = "NGCAUDIO -> Failed to acquire voice, sound will be ignored";
static const char unk_80194330[] = "NGCAUDIO -> No more sound instances, sound will be ignored";
