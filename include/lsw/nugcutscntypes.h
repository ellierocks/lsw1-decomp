#ifndef LSW_NUGCUTSCNTYPES_H
#define LSW_NUGCUTSCNTYPES_H

#include "lsw/nu2types.h"
#include "lsw/nuanimtypes.h"
#include "lsw/nugscntypes.h"

// a state that changes at some frames
typedef struct NUSTATEANIM_s {
    /* 0x00 */ int nkeys;
    /* 0x04 */ float *frames;
    /* 0x08 */ unsigned char *states;
} NUSTATEANIM; // 0xC bytes

// a camera
typedef struct NUGCUTCAM_s {
    /* 0x00 */ NUMTX mtx;
    /* 0x40 */ unsigned char flags;
    /* 0x41 */ unsigned char pad41;
    /* 0x42 */ unsigned char node;
    /* 0x43 */ char pad43[13];
} NUGCUTCAM; // 0x50 bytes

// from a frame on a camera turns to a target; a negative duration turns it back
typedef struct NUGCUTCAMTGT_s {
    /* 0x00 */ NUVEC *target;
    /* 0x04 */ float frame;
    /* 0x08 */ float duration;
    /* 0x0C */ signed char id;
    /* 0x0D */ char padD[3];
} NUGCUTCAMTGT; // 0x10 bytes

typedef struct NUGCUTCAMSYS_s {
    /* 0x00 */ unsigned int ncameras;
    /* 0x04 */ NUGCUTCAM *cameras;
    /* 0x08 */ NUANIMDATA2 *anim;
    /* 0x0C */ NUSTATEANIM *cuts;
    /* 0x10 */ unsigned char first_camera;
    /* 0x11 */ signed char camera_of_target[3];
} NUGCUTCAMSYS; // 0x14 bytes

// a special object of the scene that the cutscene moves
typedef struct NUGCUTRIGID_s {
    /* 0x00 */ NUMTX mtx;
    /* 0x40 */ char *name;
    /* 0x44 */ NUGSCENE *scene;
    /* 0x48 */ void *special;
    /* 0x4C */ NUANIMDATA2 *anim;
    /* 0x50 */ NUSTATEANIM *visibility;
    /* 0x54 */ int first_locator;
    /* 0x58 */ unsigned char flags;
    /* 0x59 */ unsigned char nlocators;
    /* 0x5A */ unsigned char first_locator_ix; // NUGCUT_NONE
    /* 0x5B */ unsigned char pad5B;
} NUGCUTRIGID; // 0x5C bytes

typedef struct NUGCUTRIGIDSYS_s {
    /* 0x00 */ NUGCUTRIGID *rigids;
    /* 0x04 */ unsigned short nrigids;
    /* 0x06 */ char pad6[0x2];
} NUGCUTRIGIDSYS; // 0x8 bytes

typedef struct NUGCUTLOCATOR_s {
    /* 0x00 */ NUMTX mtx;
    /* 0x40 */ NUVEC offset;
    /* 0x4C */ float rate;
    /* 0x50 */ NUANIMDATA2 *anim;
    /* 0x54 */ int direction;
    /* 0x58 */ unsigned char flags;
    /* 0x59 */ unsigned char type_ix;
    /* 0x5A */ unsigned char joint_ix; // of the character that carries it, NUGCUT_NONE: of no one
    /* 0x5B */ char pad5B[9];
} NUGCUTLOCATOR; // 0x64 bytes

typedef struct NUGCUTCHAR_s {
    /* 0x00 */ NUMTX mtx;
    /* 0x40 */ char *name;
    /* 0x44 */ NUANIMDATA2 *anim;
    /* 0x48 */ NUANIMDATA2 *joint_anim;
    /* 0x4C */ NUANIMDATA2 *blend_anim;
    /* 0x50 */ void *character; // what FindCutChar found
    /* 0x54 */ union {
                   int ix;
                   NUGCUTLOCATOR *locator; // when the game has found the character
               } first_locator;
    /* 0x58 */ float speed;
    /* 0x5C */ unsigned char flags;
    /* 0x5D */ unsigned char animation;
    /* 0x5E */ unsigned char nlocators;
    /* 0x5F */ unsigned char field5F; // NUGCUT_NONE: CUT_CreateCharacterInstance does nothing
    /* 0x60 */ unsigned char first_locator_ix; // NUGCUT_NONE
    /* 0x61 */ unsigned char blend_frames;
    /* 0x62 */ char pad62;
    /* 0x63 */ signed char start_frame;
} NUGCUTCHAR; // 0x64 bytes

typedef struct NUGCUTCHARSYS_s {
    /* 0x00 */ NUGCUTCHAR *characters;
    /* 0x04 */ unsigned short ncharacters;
    /* 0x06 */ char pad6[0x2];
} NUGCUTCHARSYS; // 0x8 bytes

// flags: 1 debris, 2 a kind that the game knows, 4 a sound; id is its number, 0xFFFF if it is not found
typedef struct NUGCUTLOCATORTYPE_s {
    /* 0x00 */ char *name;
    /* 0x04 */ unsigned char flags;
    /* 0x05 */ unsigned char pad5;
    /* 0x06 */ unsigned short id;
    /* 0x08 */ int pad8;
} NUGCUTLOCATORTYPE; // 0xC bytes

typedef struct NUGCUTLOCATORSYS_s {
    /* 0x00 */ NUGCUTLOCATOR *locators;
    /* 0x04 */ NUGCUTLOCATORTYPE *types;
    /* 0x08 */ unsigned char nlocators;
    /* 0x09 */ unsigned char ntypes;
    /* 0x0A */ char padA[0x2];
} NUGCUTLOCATORSYS; // 0xC bytes

typedef struct NUGCUTTRIGGER_s {
    /* 0x00 */ short ix;
    /* 0x02 */ char pad2[0x2];
    /* 0x04 */ char *name;
    /* 0x08 */ NUSTATEANIM *anim;
} NUGCUTTRIGGER; // 0xC bytes

typedef struct NUGCUTTRIGGERSYS_s {
    /* 0x00 */ int ntriggers;
    /* 0x04 */ NUGCUTTRIGGER *triggers;
} NUGCUTTRIGGERSYS; // 0x8 bytes

// something in the level that sets off scripts
typedef struct NUTRIGGER_s {
    /* 0x00 */ char *triggername;
    /* 0x04 */ int trigger_type;
    /* 0x08 */ short hitpoints;
    /* 0x0A */ char enableflags;
    /* 0x0B */ char padB;
    /* 0x0C */ int scale_transform : 1;
               int display_box : 1;
               int persistant : 1;
               int requires_player_on_ground : 1;
    /* 0x10 */ float radius;
    /* 0x14 */ NUVEC min;
    /* 0x20 */ NUVEC max;
    /* 0x2C */ short numprims;
    /* 0x2E */ short instance_ix;
    /* 0x30 */ void *prims;
} NUTRIGGER; // 0x34 bytes

typedef struct NUTRIGGERSYS_s {
    /* 0x00 */ int version;
    /* 0x04 */ int address_offset;
    /* 0x08 */ int ntriggers;
    /* 0x0C */ NUTRIGGER *triggers;
} NUTRIGGERSYS; // 0x10 bytes

typedef struct instNUTRIGGER_s {
    /* 0x00 */ short hitpoints;
    /* 0x02 */ unsigned char enableflags; // 1: it works
    /* 0x03 */ unsigned char flags; // 1: it was pulled
} instNUTRIGGER; // 0x4 bytes

#define SCRIPT_PARAMS 32 // guess: the name

// the triggers of a scene that is open, and the parameters of its scripts
typedef struct instNUTRIGGERSYS_s {
    /* 0x00 */ struct instNUTRIGGERSYS_s *next;
    /* 0x04 */ struct instNUTRIGGERSYS_s *prev;
    /* 0x08 */ NUTRIGGERSYS *triggersys;
    /* 0x0C */ instNUTRIGGER *itriggers;
    /* 0x10 */ void *gscene;
    /* 0x14 */ void *scriptset;
    /* 0x18 */ signed char params[SCRIPT_PARAMS];
    /* 0x38 */ int is_disabled : 1;
} instNUTRIGGERSYS; // 0x3C bytes

// the cutscene in the file. One that streams comes in parts, which are loaded in turn into two buffers
typedef struct NUGCUTSCENE_s {
    /* 0x00 */ int version;
    /* 0x04 */ int address_offset;
    /* 0x08 */ float duration;
    /* 0x0C */ int string_table;
    /* 0x10 */ NUGCUTCAMSYS *cameras;
    /* 0x14 */ NUGCUTRIGIDSYS *rigids;
    /* 0x18 */ NUGCUTCHARSYS *characters;
    /* 0x1C */ NUGCUTLOCATORSYS *locators;
    /* 0x20 */ NUVEC *extents;
    /* 0x24 */ NUGCUTTRIGGERSYS *triggers;
    /* 0x28 */ int anim_offset;
    /* 0x2C */ char *filename;
    /* 0x30 */ struct NUGCUTSCENE_s *buffer0;
    /* 0x34 */ struct NUGCUTSCENE_s *buffer1;
    /* 0x38 */ unsigned int streaming : 1;
               unsigned int flag38_1 : 1;
               unsigned int has_sfx : 1;
               unsigned int needs_first_part : 1;
               unsigned int pad4 : 28;
    /* 0x3C */ int buffer_size;
    /* 0x40 */ unsigned char nparts;
    /* 0x41 */ char pad41[3];
    /* 0x44 */ void *scene;
    /* 0x48 */ void *trigger_sys;
    /* 0x4C */ int anim_start;
} NUGCUTSCENE; // 0x50 bytes

typedef struct instNUGCUTCAM_s {
    /* 0x00 */ unsigned char flags;
    /* 0x01 */ unsigned char target_ix;
    /* 0x02 */ unsigned char pad2;
    /* 0x03 */ unsigned char pad3;
} instNUGCUTCAM; // 0x4 bytes

typedef struct instNUGCUTCAMSYS_s {
    /* 0x00 */ NUGCUTCAMTGT *targets;
    /* 0x04 */ instNUGCUTCAM *cameras;
    /* 0x08 */ unsigned char cut_ix;
    /* 0x09 */ signed char current;
    /* 0x0A */ unsigned char target_ix;
    /* 0x0B */ unsigned char padB;
    /* 0x0C */ unsigned char ntargets;
    /* 0x0D */ char padD[0x3];
} instNUGCUTCAMSYS; // 0x10 bytes

typedef struct instNUGCUTRIGID_s {
    /* 0x00 */ NUHSPECIAL special;
    /* 0x0C */ unsigned char visibility_ix;
    /* 0x0D */ signed char visible;
    /* 0x0E */ char padE[2];
} instNUGCUTRIGID; // 0x10 bytes

typedef struct instNUGCUTRIGIDSYS_s {
    /* 0x00 */ instNUGCUTRIGID *rigids;
} instNUGCUTRIGIDSYS; // 0x4 bytes

struct GameObject_s;

struct CHARACTERMODEL_s;

typedef struct instNUGCUTCHAR_s {
    /* 0x00 */ union {
                   struct CHARACTERMODEL_s *model;
                   struct GameObject_s *creature;
               } character;
    /* 0x04 */ float blend;
    /* 0x08 */ char pad8[4];
    /* 0x0C */ float frame;
    /* 0x10 */ float blend_frame;
    /* 0x14 */ unsigned char flags; // 1: it blends to blend_action
    /* 0x15 */ unsigned char last_action; // NUGCUT_NONE
    /* 0x16 */ unsigned char action;
    /* 0x17 */ unsigned char blend_action; // NUGCUT_NONE
} instNUGCUTCHAR; // 0x18 bytes

typedef struct instNUGCUTCHARSYS_s {
    /* 0x00 */ instNUGCUTCHAR *characters;
} instNUGCUTCHARSYS; // 0x4 bytes

typedef struct instNUGCUTLOCATOR_s {
    /* 0x00 */ float emit_count; // how much debris is due
    /* 0x04 */ int debris; // guess: the name; not 0: the debris that comes once was sent
} instNUGCUTLOCATOR; // 0x8 bytes

typedef struct instNUGCUTLOCATORSYS_s {
    /* 0x00 */ instNUGCUTLOCATOR *locators;
} instNUGCUTLOCATORSYS; // 0x4 bytes

typedef struct instNUGCUTTRIGGER_s {
    /* 0x00 */ unsigned char state_ix;
    /* 0x01 */ char pad1[3];
} instNUGCUTTRIGGER; // 0x4 bytes

typedef struct instNUGCUTTRIGGERSYS_s {
    /* 0x00 */ instNUTRIGGERSYS *scene_triggers;
    /* 0x04 */ instNUGCUTTRIGGER *triggers;
} instNUGCUTTRIGGERSYS; // 0x8 bytes

// the bits of flags for the code that has no bit fields
enum instNUGCUTSCENE_FLAGS {
    INSTNUGCUT_PLAYING = 0x40000000,
    INSTNUGCUT_LOOPING = 0x10000000,
    INSTNUGCUT_HAS_MTX = 0x01000000,
    INSTNUGCUT_FINISHED = 0x00080000
};

// a cutscene that plays
typedef struct instNUGCUTSCENE_s {
    /* 0x00 */ struct instNUGCUTSCENE_s *next;
    /* 0x04 */ struct instNUGCUTSCENE_s *prev;
    /* 0x08 */ char name[16];
    /* 0x18 */ NUMTX mtx;
    /* 0x58 */ NUGCUTSCENE *cutscene;
    /* 0x5C */ NUGCUTSCENE *first_part; // guess: the name: the cutscene that it was made of
    /* 0x5C */ NUVEC centre;
    /* 0x68 */ NUVEC sfx_min;
    /* 0x74 */ NUVEC sfx_max;
    /* 0x80 */ float clip_dist_sqr;
    /* 0x84 */ union {
                   int flags;
                   struct {
                       int running : 1;
                       int playing : 1;
                       int paused : 1;
                       int looping : 1;
                       int pingpong : 1;
                       int hold_at_start : 1;
                       int autostart : 1;
                       int has_mtx : 1;
                       int clip_extents : 1;
                       int clip_distance : 1;
                       int visible : 1;
                       int disabled : 1;
                       int finished : 1;
                       int nrepeats : 5;
                       int reversed : 1;
                       int update_count : 8;
                       int part_loaded : 1;
                       unsigned int buffer_ix : 1;
                       int streams : 1;
                       int waits_for_sound : 1;
                       int pad31 : 1;
                   };
               };
    /* 0x88 */ int sound_delay : 4;
               int can_quit : 1;
               int wants_sfx : 1;
               int hold_at_end : 1;
               int loading : 1;
               int pad88_8 : 1;
               int lock_player : 1;
               int quitting : 1;
               int music_held : 1;
               int cam_changed : 1;
               int pad13 : 19;
    /* 0x8C */ float current_frame;
    /* 0x90 */ float display_frame;
    /* 0x94 */ float rate;
    /* 0x98 */ instNUGCUTCAMSYS *cameras;
    /* 0x9C */ instNUGCUTRIGIDSYS *rigids;
    /* 0xA0 */ instNUGCUTCHARSYS *characters;
    /* 0xA4 */ instNUGCUTLOCATORSYS *locators;
    /* 0xA8 */ instNUGCUTTRIGGERSYS *triggers;
    /* 0xAC */ struct instNUGCUTSCENE_s *chained;
    /* 0xB0 */ void (*on_end)(struct instNUGCUTSCENE_s *);
    /* 0xB4 */ int padB4;
    /* 0xB8 */ NUGCUTSCENE *buffers[2];
    /* 0xC0 */ void *scene;
    /* 0xC4 */ instNUTRIGGERSYS *scene_triggers;
    /* 0xC8 */ char padC8[8];
    /* 0xD0 */ short sound_pitch;
    /* 0xD2 */ short padD2;
    /* 0xD4 */ short stream_id;
    /* 0xD6 */ short stream_id_right;
    /* 0xD8 */ short padD8;
    /* 0xDA */ signed char stream_channel;
    /* 0xDB */ unsigned char part;
    /* 0xDC */ float time_before_part;
    // codegen: volatile: 0x00179178 does not load it ahead in a delay slot, 0x00173AE0 takes it from the main loop
    /* 0xE0 */ NUGCUTSCENE *volatile load_buffer;
    /* 0xE4 */ struct instNUGCUTSCENE_s *load_next;
} instNUGCUTSCENE; // 0xE8 bytes

// CUTDATA.flags. guess: the names. Most are words of the text file of the scene (ConfigureCutScene)
enum CUTDATA_FLAGS {
    CUTDATA_STOP_GAME = 0x1,      // the game waits until the scene is over
    CUTDATA_STOP_DRAW = 0x2,
    CUTDATA_DRAW_WORLD = 0x4,
    CUTDATA_TRANSLATE = 0x8,      // it plays high above the level
    CUTDATA_NO_CONFIG = 0x10,     // the text file does not count
    CUTDATA_LOCK_FOG = 0x20,
    CUTDATA_NO_FOG = 0x40,
    CUTDATA_LEVEL_DEBRIS = 0x80,  // its debris is on the page of the level, not on that of the characters
    CUTDATA_SNAP_OUT = 0x100,
    CUTDATA_CAM_ONLY = 0x200,
    CUTDATA_REPLACE_PLAYERS = 0x400,
    CUTDATA_BURNOUT = 0x800,
    CUTDATA_WIPE_OUT = 0x1000,
    CUTDATA_LOOPING = 0x2000,
    CUTDATA_NEW_MODE = 0x4000
};

// guess: the name; what the game knows about each cutscene
typedef struct CUTDATA_s {
    /* 0x00 */ char *file;
    /* 0x04 */ short music;
    /* 0x06 */ unsigned short music_goes_on; // the next scene plays on with the same music
    /* 0x08 */ char render_group;
    /* 0x09 */ char next_cut;
    /* 0x0A */ unsigned short angle;
    /* 0x0C */ float fps;
    /* 0x10 */ char fog_settings;
    /* 0x11 */ unsigned char blobshadow_alpha;
    /* 0x12 */ short next_level;
    /* 0x14 */ float blobshadow_fadenear;
    /* 0x18 */ float blobshadow_fadefar;
    /* 0x1C */ float reflect_range;
    /* 0x20 */ float burnout_threshold;
    /* 0x24 */ float burnout_intensity;
    /* 0x28 */ float burnout_flare;
    /* 0x2C */ char door[16];
    /* 0x3C */ unsigned int flags;
} CUTDATA; // 0x40 bytes

// guess: the name; a cutscene of the level
typedef struct CUTINFO_s {
    /* 0x00 */ NUGCUTSCENE *file;
    /* 0x04 */ instNUGCUTSCENE *instance;
    /* 0x08 */ CUTDATA *info;
    /* 0x0C */ float fps;
    /* 0x10 */ char render_group;
    /* 0x11 */ char cut;
    /* 0x12 */ unsigned char pad12;
    /* 0x13 */ char pad13;
    /* 0x14 */ float last_frame;
} CUTINFO; // 0x18 bytes

#endif
