#include "game/turret.h"

typedef struct { s32 w[16]; } Blk40;
extern void* memset();
extern void (*NuErrorProlog(char*, s32))(char*, ...);
extern char str_SourceFile_Turret[];
extern char str_Assert_Turret_OutOfMemory[];
s32 fn_800716B0(s32);
s32 fn_80071720(s32, s32, s32, s32, s32, f32);
extern f32 lbl_801AEF54[];
void fn_8002D9E8(void*, void*, void*, void*, void*, void*);
void fn_8002DAD0(void*);
void fn_8002DB1C(f32*);
void fn_800716D4(void*);
void fn_80071D90(s32);
extern char lbl_801B0ECC[];
extern char lbl_801B0EF0[];
extern f32 lbl_801AEF4C[];
extern f32 lbl_801AEF50[];
extern Blk40 *NuSpecialGetDrawMtx(void *);
extern Blk40 *fn_800133E4(void *);
extern void NuSpecialSetVisibility(void *, s32);
s32 fn_80013890(s32, void *);
void NewBuzz(s32, f32);
void NewRumbleAllPlayers(f32, f32);
void JudderGameCamera(void *, s32, s32, f32);
void BlowUpForceObject(s32, s32, s32);
extern char MenuHeader[];
extern char *gPlayer1Pointer[];
extern f32 lbl_801AF000[];
extern f32 lbl_801AF004[];
extern f32 lbl_801AF008[];
extern f32 lbl_801AF00C[];

void SetLevelLights(void) {
    struct { char unk0[0xC0]; f32 v[3]; char unkCC[0x78]; } buf;
    f32 out[4];

    memset(&buf, 0, 0x144);
    fn_80071720(*(s32*)((char*)lbl_80409410 + 0x760), (s32)&buf, 0, 0, 0x10, lbl_801AEF4C[0]);
    fn_800716D4(&buf);
    out[0] = buf.v[0];
    out[1] = buf.v[1];
    out[2] = buf.v[2];
    out[3] = lbl_801AEF50[0];
    fn_8002DB1C(out);
}

void ResetLights(s32 arg0, s32 arg1) {
    fn_800716B0(arg1);
    if (arg0 != 0) {
        fn_80071720((*(s32 *)((s8 *)(lbl_80409410) + (0x760))), arg1, arg0, 0, -1, lbl_801AEF54[0]);
    }
}

void SetZeroLights(void) {
    char buf[0xC];

    memset(buf, 0, 0xC);
    fn_8002D9E8(lbl_801B0EF0, buf, lbl_801B0EF0, buf, lbl_801B0EF0, buf);
    fn_8002DAD0(lbl_801B0ECC);
}

void FindAndSetLights(s32 arg0, f32 farg0) {
    char buf[0x144];

    memset(buf, 0, 0x144);
    fn_80071D90(0);
    fn_80071720(*(s32*)((char*)lbl_80409410 + 0x760), (s32)buf, arg0, 0, -1, farg0);
    fn_80071D90(1);
    fn_800716D4(buf);
}

void ResetTurrets(char *arg0) {
    char *base;
    char *p;
    s32 i;
    s32 *cnt;

    if (arg0 != NULL) {
        base = *(char **)(arg0 + 0x578);
        if (base != NULL) {
            cnt = (s32 *)base;
            p = base + 4;
            for (i = 0; i < *cnt; ) {
                char *o;
                s32 next = i + 1;
                char *np = p + 0x78;
                Blk40 *d = NuSpecialGetDrawMtx(p + 0x18);
                *d = *fn_800133E4(p + 0x18);
                *(s32 *)(p + 0x30) = 0;
                *(s32 *)(p + 0x24) = 0;
                o = *(char **)(arg0 + 0x1b4);
                if (o != NULL && ((*(u32 *)(o + 0xd8) >> i) & 1)) {
                    char *e = base + i * 0x78;
                    *(u16 *)(e + 0x72) |= 0x80;
                    NuSpecialSetVisibility(p + 0x18, 0);
                } else {
                    *(u8 *)(p + 0x73) = *(u8 *)(p + 0x74);
                    *(u16 *)(p + 0x6e) = *(u16 *)(p + 0x70);
                    NuSpecialSetVisibility(p + 0x18, 1);
                }
                i = next;
                p = np;
            }
        }
    }
}

void HitTurret(s32 a, char *self, s32 b, s32 idx) {
    if (!(*(u16 *)(self + 0x6E) & 1) && *(u8 *)(self + 0x73) != 0) {
        s32 t = *(u8 *)(self + 0x73) - 1;
        *(u8 *)(self + 0x73) = t;
        if ((u8)t == 0) {
            s32 i = 0;
            s32 found = 0;
            char *p;
            JudderGameCamera(MenuHeader, 2, 0, lbl_801AF000[0]);
            NewRumbleAllPlayers(lbl_801AF004[0], lbl_801AF008[0]);
            p = *(char **)((char *)lbl_80409410 + 0x5D4);
            if (p != 0 && i < *(s32 *)((char *)lbl_80409410 + 0x5D8)) {
                do {
                    if (fn_80013890(*(s32 *)p + 4, self + 0x18) != 0) {
                        found = 1;
                        BlowUpForceObject(*(s32 *)p, 1, idx);
                        p = 0;
                    } else {
                        i++;
                        p += *(u16 *)(p + 8);
                    }
                } while (p != 0 && i < *(s32 *)((char *)lbl_80409410 + 0x5D8));
            }
            if (*(u16 *)(self + 0x6E) & 0x20) {
                *(u16 *)(self + 0x6E) |= 0x40;
                NuSpecialSetVisibility(self + 0x18, 1);
                return;
            }
            if (found == 0) {
                NuSpecialSetVisibility(self + 0x18, 0);
            }
            *(u16 *)(self + 0x6E) |= 0x80;
            return;
        }
        if (idx != -1) {
            char *pl = gPlayer1Pointer[idx];
            if (*(s32 *)(pl + 0x20C) & 0x01000000) {
                NewBuzz(**(s32 **)(*(char **)(pl + 0xEEC) + 0x61C), lbl_801AF00C[0]);
            }
        }
    }
}

struct NUTURRET_s* CreateTurretSys(char** cursor, char** end, struct nugscn_s* scene)
{
    struct NUTURRET_s* turret;
    *cursor = (char*)(((u32)*cursor + 3) & ~3);
    turret = (struct NUTURRET_s*)*cursor;
    if (*cursor + sizeof(*turret) >= *end) {
        NuErrorProlog(str_SourceFile_Turret, 0xaa)(str_Assert_Turret_OutOfMemory);
        return NULL;
    }
    *cursor += sizeof(*turret);
    if (turret != NULL) {
        memset(turret, 0, sizeof(*turret));
        turret->scene = scene;
    }
    return turret;
}

#define fn_8002D9E8 ((s32 (*)(s32 *, s32 *, void *, void *, void *, void *))fn_8002D9E8)
#define fn_8002DAD0 ((s32 (*)(s32 *))fn_8002DAD0)
extern s32 lbl_801E1720[];
extern s32 lbl_801E1744[];
extern s32 lbl_801E1768[];

void SetPanelLights(void) {
    fn_8002D9E8(lbl_801E1744, lbl_801E1720, ((s8 *)lbl_801E1744) + 0xC, ((s8 *)lbl_801E1720) + 0xC, ((s8 *)lbl_801E1744) + 0x18, ((s8 *)lbl_801E1720) + 0x18);
    fn_8002DAD0(lbl_801E1768);
}
#undef fn_8002D9E8
#undef fn_8002DAD0

/* Retail .rodata 0x801AEF4C..0x801AF010. */
static const u32 unk_801AEF4C[49] = {
    0x3F800000, 0x43000000, 0x3F800000, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D,
    0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74,
    0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x6E67635F, 0x6F626A2F,
    0x2E2E2F74, 0x75727265, 0x742E6300, 0x4E6F7420, 0x656E6F75, 0x6768206D, 0x656D6F72, 0x7920746F,
    0x20637265, 0x61746520, 0x54757272, 0x65742073, 0x79737465, 0x6D2E2045, 0x656A6974, 0x2E000000,
    0, 0x7F7FFFFF, 0x3F000000, 0x4622F983, 0x41000000, 0xBECCCCCD, 0x3F800000, 0,
    0x3DCCCCCD,
};
