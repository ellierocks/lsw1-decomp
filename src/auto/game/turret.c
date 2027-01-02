#include "game/turret.h"

#include "lsw/aiscript.h"
#include "lsw/audio.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/gameflags.h"
#include "lsw/gameids.h"
#include "lsw/nudlisttypes.h"

/* Retail .rodata 0x801AEF4C..0x801AEFEC (stripped/unmatched pool). */
static const u32 unk_801AEF4C[40] = {
    0x3F800000, 0x43000000, 0x3F800000, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D,
    0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74,
    0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x6E67635F, 0x6F626A2F,
    0x2E2E2F74, 0x75727265, 0x742E6300, 0x4E6F7420, 0x656E6F75, 0x6768206D, 0x656D6F72, 0x7920746F,
    0x20637265, 0x61746520, 0x54757272, 0x65742073, 0x79737465, 0x6D2E2045, 0x656A6974, 0x2E000000,
};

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

static const float farthest = 3.40282347e+38f;

extern NUVEC TurretTarget asm("lbl_801E1774");
extern bolt_s Bolt[MAX_BOLTS] asm("lbl_803E8690");
extern int KaminoInside(void);
extern worldinfo_s *WORLD asm("lbl_80409410");
extern int AddBolt(GameObject_s *owner, NUVEC *place, NUMTX *mtx, float bolt_speed, float life, float x, float y,
    int kind, unsigned short flags);
extern void NuMtxPreRotateY(NUMTX *m, int angle) asm("fn_8000E498");
extern void NuMtxPreRotateX(NUMTX *m, int angle) asm("fn_8000E318");
extern void NuMtxPreTranslate_(NUMTX *m, NUVEC *t) asm("NuMtxPreTranslate");
extern int addbolt_nosfx asm("lbl_804091D8");
extern int PlaySfxById(int sfx, NUVEC *position) asm("fn_8006DE5C");
extern unsigned short SeekRot(unsigned short from, unsigned short to, float speed);
extern int hahs asm("lbl_8040B278");
extern NUANG NuAngAdd(NUANG a, NUANG b);
extern float NuAtan2_(float y, float x) asm("NuAtan2");
extern float NuFsqrt_(float x) asm("NuFsqrt");
extern void NuVecInvMtxRotate_(NUVEC *out, NUVEC *v, NUMTX *m) asm("NuVecInvMtxRotate");
extern void NuVecSub_(NUVEC *out, NUVEC *a, NUVEC *b) asm("NuVecSub");
extern void CalculateInterceptVector(NUVEC *from, NUVEC *target, NUVEC *velocity, float speed, NUVEC *to);
extern float BLASTERBOLTTIME asm("lbl_80409198");
extern float BLASTERBOLTSPEED asm("lbl_80409194");
extern float PLASMABOLTTIME asm("lbl_804091B4");
extern float PLASMABOLTSPEED asm("lbl_804091B0");
extern float SPACESHIPBOLTTIME asm("lbl_804091A8");
extern float SPACESHIPBOLTSPEED asm("lbl_804091A4");
extern float TUSKENRAIDERBOLTTIME asm("lbl_804091BC");
extern float TUSKENRAIDERBOLTSPEED asm("lbl_804091B8");
extern GameObject_s *Player[MAX_PLAYERS] asm("gPlayer1Pointer");
extern float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta) asm("fn_8000CD08");
extern GameCamera GameCam asm("MenuHeader");
extern float NuRandFloat(void) asm("fn_8000C038");
extern void *NuSpecialGetMtx(NUHSPECIAL *handle) asm("fn_800133E4");
extern NUMTX *NuSpecialGetDrawMtx_(NUHSPECIAL *handle) asm("NuSpecialGetDrawMtx");

void UpdateTurretSys(TURRETSYS_s *sys, float dt) {
    NUVEC delta;
    NUVEC ahead;
    NUMTX heading;
    NUMTX muzzle;
    TURRET_s *turret;
    GameObject_s *player;
    NUMTX *place;
    NUMTX *rest;
    NUVEC *target;
    int fire;
    NUVEC *velocity;
    worldinfo_s *world;
    float speed;
    float life;
    float best;
    float distance;
    float flat;
    int xrot;
    int yrot;
    int shots;
    bolt_s *hit;
    long flags;
    int shot;
    int i;
    int j;

    speed = 0.0f;
    world = WORLD;
    life = 0.0f;
    if (world->level == LEVEL_GUNSHIP_B) {
        return;
    }
    turret = sys->turrets;
    for (i = 0; i < sys->count; i++, turret++) {
        if (!(turret->flags & TURRETF_DESTROYED)) {
            target = 0;
            velocity = 0;
            best = farthest;
            fire = 0;
            place = NuSpecialGetDrawMtx_(&turret->special);
            rest = NuSpecialGetMtx(&turret->special);
            NuVecSub_(&delta, (NUVEC *)&place->_30, &GameCam.pos);
            xrot = 0;
            yrot = 0;

            if (!(turret->flags & TURRETF_INACTIVE)) {
                if (turret->flags & TURRETF_DISABLED) {
                    xrot = turret->disabled_rot_x;
                    yrot = turret->disabled_rot_y;
                } else {
                    if (turret->fire_time >= 0.0f) {
                        turret->fire_time -= dt;
                        if (turret->fire_time < 0.0f) {
                            turret->fire_time = (NuRandFloat() + 0.5f) * turret->fire_interval;
                            fire = 1;
                        }
                    }
                    if (TurretTarget.x != farthest) {
                        target = &TurretTarget;
                        velocity = 0;
                        best = NuVecDistSqr(target, (NUVEC *)&place->_30, &delta);
                    } else if (delta.x * GameCam.forward.x + delta.y * GameCam.forward.y +
                        delta.z * GameCam.forward.z > 0.0f) {
                        for (j = 0; j < 8; j++) {
                            player = Player[j];
                            if (player && !player->api.dead && !(player->api.character->flags & CDATA_UNTARGETABLE)) {
                                distance = NuVecDistSqr(&player->api.middle, (NUVEC *)&place->_30, &delta);
                                if (distance < turret->view_range * turret->view_range && distance < best) {
                                    best = distance;
                                    target = &Player[j]->api.middle;
                                    velocity = &Player[j]->api.velocity;
                                }
                            }
                        }
                    }
                }
            }

            if (target) {
                if (turret->bolt_type == BOLT_TUSKENRAIDER) {
                    speed = TUSKENRAIDERBOLTSPEED;
                    life = TUSKENRAIDERBOLTTIME;
                } else if (turret->bolt_type == BOLT_BADGUY_SPACESHIP) {
                    speed = SPACESHIPBOLTSPEED;
                    life = SPACESHIPBOLTTIME;
                } else if (turret->bolt_type == BOLT_SPACESHIP) {
                    speed = PLASMABOLTSPEED;
                    life = PLASMABOLTTIME;
                } else {
                    speed = BLASTERBOLTSPEED;
                    life = BLASTERBOLTTIME;
                }
                if (turret->flags & TURRETF_PREDICTIVE) {
                    CalculateInterceptVector((NUVEC *)&place->_30, target, velocity, speed, &ahead);
                } else {
                    NuVecSub_(&ahead, target, (NUVEC *)&place->_30);
                }
                NuVecInvMtxRotate_(&delta, &ahead, rest);
                flat = NuFsqrt_(delta.x * delta.x + delta.z * delta.z);
                yrot = NuAtan2_(-delta.x, -delta.z) * RADIANS_TO_ANGLE;
                yrot = NuAngAdd(yrot, 0);

                if (turret->max_y_rot && yrot > turret->max_y_rot) {
                    yrot = turret->max_y_rot;
                } else if (turret->min_y_rot && yrot < turret->min_y_rot) {
                    yrot = turret->min_y_rot;
                }
                xrot = NuAtan2_(delta.y, flat) * RADIANS_TO_ANGLE;
                xrot = NuAngAdd(xrot, 0);
                if (turret->max_x_rot && xrot > turret->max_x_rot) {
                    xrot = turret->max_x_rot;
                } else if (turret->min_x_rot && xrot < turret->min_x_rot) {
                    xrot = turret->min_x_rot;
                }
            } else {
                hahs = 0;
            }
            if (turret->flags & TURRETF_SNAP_ROT) {
                turret->xrot = xrot;
                turret->yrot = yrot;
            } else {
                turret->xrot = SeekRot(turret->xrot, xrot, 8.0f);
                turret->yrot = SeekRot(turret->yrot, yrot, 8.0f);
            }

            *place = *rest;
            NuMtxPreRotateY(place, turret->yrot);
            if (!(turret->flags & TURRETF_NO_X_ROT)) {
                NuMtxPreRotateX(place, turret->xrot);
            }

            if (target && fire && best < turret->fire_range * turret->fire_range) {
                if (turret->flags & TURRETF_CAN_HIT_PLATFORMS) {
                    flags = BOLTF_HIT_FORCE2;
                } else {
                    flags = 0;
                }
                shots = turret->flags & TURRETF_TWO_BARRELS ? 2 : 1;
                if (turret->sfx_fire != -1) {
                    PLAY_SFX_BY_ID(turret->sfx_fire, (NUVEC *)&place->_30);
                    addbolt_nosfx = 1;
                }
                for (j = 0; j < shots; j++) {
                    muzzle = *place;
                    if (turret->fire_offset[j].x != 0.0f || turret->fire_offset[j].y != 0.0f ||
                        turret->fire_offset[j].z != 0.0f) {
                        NuMtxPreRotateY(&muzzle, NU_HALF_TURN);
                        NuMtxPreTranslate_(&muzzle, &turret->fire_offset[j]);
                    }
                    heading = *place;
                    if (turret->flags & TURRETF_NO_X_ROT) {
                        NuMtxPreRotateX(&heading, turret->xrot);
                    }
                    NuMtxPreRotateY(&heading, NU_HALF_TURN);
                    shot = AddBolt(0, (NUVEC *)&muzzle._30, &heading, speed, life, 0.0f, 0.0f, turret->bolt_type,
                        flags);
                    if (shot != -1 && WORLD->level == LEVEL_KAMINO_E && !KaminoInside()) {
                        hit = &Bolt[shot];
                        hit->debris = GAMEDEB_K_BOLT;
                    }
                }
            }
        }
    }
    TurretTarget.x = farthest;
}

/* Retail .rodata 0x801AF000..0x801AF010 (stripped/unmatched pool). */
static const u32 unk_801AF000[4] = { 0xBECCCCCD, 0x3F800000, 0, 0x3DCCCCCD };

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
