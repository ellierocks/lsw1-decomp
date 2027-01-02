#ifndef LSW_WORLD_H
#define LSW_WORLD_H

#include "lsw/nu2compiler.h"
#include "lsw/nu2types.h"
#include "lsw/nugscntypes.h"
#include "lsw/socktypes.h"
#include "lsw/numtltypes.h"
#include "lsw/apiobject_types.h"
#include "lsw/nulisttypes.h"
#include "lsw/ai.h"
#include "lsw/apidebristypes.h"
#include "lsw/nugcutscntypes.h"
#include "lsw/terraintypes.h"
#include "lsw/gameobject.h"
#include "lsw/leveldata.h"
#include "lsw/ripplecolour.h"
#include "lsw/spacelevel.h"

// teleport_start: a way between two places
typedef struct TELEPORT { // guess: the name
    NUGSPLINE *spline;
    float duration;
    float range; // squared
    unsigned char flags; // 1: 1_way, 2: has a range
    NUHSPECIAL obj;
} TELEPORT;

// zipup_start: a place to shoot the rope from, one to go up to and one to land on
typedef struct ZIPUP { // guess: the name
    NUGSPLINE *spline;
    force_s *force; // it has to be done first
    unsigned char on;
    char trigger_chain; // or this chain of obstacles has to be in the phase; -1 for none
    char trigger_phase; // step of the chain at which it works
} ZIPUP;

// equivalentobject_start: objects that stand for each other. The next one begins size bytes later
typedef struct EQUIVALENTOBJECT { // guess: the name
    short nobjs;
    short size; // bytes with all objs
    NUHSPECIAL objs[1];
} EQUIVALENTOBJECT;

// The one behind it: each has its own size. guess: the name
#define NEXT_EQUIVALENTOBJECT(p) ((EQUIVALENTOBJECT *)((char *)(p) + (p)->size))

// rippleeffects_start
typedef struct RIPPLEEFFECT { // guess: the name
    RIPPLECOLOUR start_colour;
    RIPPLECOLOUR end_colour;
    float life;
    float start_radius;
    float end_radius;
    char texture_name[20];
    NUMTL *texture;
} RIPPLEEFFECT;

// a door that opens once enough of its triggers are done
typedef struct DOORTRIGGER {
    OBSTACLE_s *door;
    unsigned short size;
    unsigned char count;
    unsigned char flags; // 1: no_finish
    unsigned char free_play_count; // so many are enough in Free Play
    force_s *forces[2];
    OBSTACLE_s *triggers[1];
} DOORTRIGGER;

typedef struct pickup_s pickup_s;

// a coin, a heart or a piece of a kit that lies in the level
struct pickup_s {
    NUVEC pos;
    NUVEC last_pos;
    union {
        pickup_s *below;
        int below_number; // as it stands in the file
    };
    union {
        pickup_s *above;
        int above_number; // as it stands in the file
    };
    float ground;
    float base_y; // it moves up and down around this
    float life; // until it vanishes
    float respawn_time;
    unsigned short angle;
    short shadow_xrot;
    short shadow_zrot;
    short level_flag; // it is there only when this LevPickupFlag is set; -1 for none
    unsigned char flags;
    unsigned char active;
    char unused3_a;
    char path_state; // 1: it is on no path of the computer, 2: path_node is known
    unsigned char on_screen;
    char path_node;
    char type; // in pickuptable
    char room;
};

// what all pickups of a kind have in common
typedef struct PICKUPTYPE_s {
    char pad0[0x10];
    float height;
    float radius;
    float hit_scale; // hit_radius as a share of height
    int value;
    short i_obj; // its model
    unsigned char flags;
    NUHSPECIAL *special;
    float double_height; // guess: the name
    float half_height;
    float hit_radius;
} PICKUPTYPE;

// MINIKITPART.side; the ends of the names of the pieces (kit_part_ends)
enum { KITSIDE_NEG_X = 0, KITSIDE_POS_X, KITSIDE_NEG_Y, KITSIDE_POS_Y, KITSIDE_NEG_Z, KITSIDE_POS_Z };

// a piece of a mini kit
typedef struct MINIKITPART { // guess: the name
    NUHSPECIAL obj;
    NUMTX mtx;
    char pad4C[0x18];
    char side; // where it comes from: KITSIDE_...
    char pad65[0x1];
    unsigned char shown; // whether it was found
    unsigned char number; // of those of its kind
} MINIKITPART;

// the mini kit of an area, or the super kit
typedef struct MINIKIT {
    void *scene;
    MINIKITPART *parts;
    unsigned char nparts;
    unsigned char area;
} MINIKIT;

typedef struct SUPERKIT { // guess: the name
    void *scene;
    MINIKITPART *parts; // SUPERKITPIECES of them
} SUPERKIT;

#define MAX_LOOSE_PICKUPS 64 // though only the first 32 are ever used (guess: the name)
#define MAX_OBSTACLES 256
#define MAX_EQUIVALENTOBJECTS 64
#define MAX_CONTROLLER_FRAMES 1024 // of the animation or cutscene that opens a way or turns a locator on
#define MAX_LEVEL_SFX 64

typedef struct LEVELSFX { // guess: the name
    NUVEC position;
    short sfx;
    unsigned char uses;
} LEVELSFX;

// opens and closes a connection of the paths of the computer with an object or a cut scene
struct AIPATHCNXCONTROLLER_s {
    NULISTLNK link; // of the free ones or those in use
    AIPATHCNX_s *cnx;
    NUHSPECIAL obj;
    instNUGCUTSCENE *cut_scene;
    int on; // flags of the way for the first
    int off; // and for the second
    int open_frames[MAX_CONTROLLER_FRAMES / 32]; // bit i / 32 of i % 32: in frame i the way is free
    unsigned int reversed : 1;
    unsigned int both : 1; // CnxController's words
    unsigned int visible : 1;
    unsigned int open_on : 1; // whether the way is open while the object shows
    unsigned int open_off : 1; // and while it doesn't
};

// all that open and close connections of the paths
struct AIPATHCNXCONTROLSYS_s {
    int count;
    AIPATHCNXCONTROLLER_s *controllers;
    NULISTHDR free;
    NULISTHDR used;
};

// shows and hides objects in the frames of an animation
typedef struct OBJECTCONTROLLER_s {
    NULISTLNK link;
    NUHSPECIAL obj; // the one that is animated
    int count;
    NUHSPECIAL objs[16];
    unsigned short on;
    unsigned short off;
    int on_frames[MAX_CONTROLLER_FRAMES / 32]; // as open_frames of AIPATHCNXCONTROLLER_s
    union {
        int flags;
        unsigned int visible : 1; // ObjectController's word
    };
} OBJECTCONTROLLER_s;

// all OBJECTCONTROLLER_s of a level
typedef struct OBJECTCONTROLSYS_s {
    int count;
    OBJECTCONTROLLER_s *controllers;
    NULISTHDR free;
    NULISTHDR used;
    void *scene;
} OBJECTCONTROLSYS_s;

typedef struct LEVELOBJECT { // guess: the name
    NUHSPECIAL obj;
    int platform; // -1 for none
} LEVELOBJECT;

struct RTLFILE;

#define LEVEL_CUTSCENES 8 // guess: the name: so many a level can have
#define OBJECT_COUNT 287 // the length of ObjTab. guess: the name
// WORLDINFO.splines. guess: the names, after those that SplTab looks for in the scene, which stand beside them
#define SPLINE_START 0 // "start": two points for each player: where it stands, and what it looks at

// a level in memory, with all that belongs to it
typedef struct worldinfo_s {
    char dir[128]; // guess: the names from here on, but for the words of the text files
    char path[128];
    char pad_path[128]; // a recording of the pads
    unsigned int memory;
    unsigned int memory_pos; // the next free byte
    unsigned int memory_end;
    int config_size; // bytes of the level's text file; 0: none
    int loaded; // its files are in memory
    int initialised; // and it is ready to play
    int level;
    int area;
    int episode;
    int part;
    LEVELDATA *level_data;
    AREADATA *area_data;
    EPISODEDATA *episode_data;
    LEVELPROGRESS *progress;
    APIDEBRISSYS *debris;
    void *part_debris; // the effects of parts that fly off
    NUGSCENE *scene;
    TERRSET *terrain;
    NUGSCENE *vehicle_scene;
    NUHSPECIAL mtt;
    NUHSPECIAL att;
    NUHSPECIAL republicgunship;
    NUHSPECIAL gunganbongo;
    NUHSPECIAL royalnaboostarship;
    MINIKIT minikit;
    SUPERKIT superkit;
    MINIKIT **area_minikits; // in the map: those of all areas
    TELEPORT *teleports;
    int nteleports;
    ZIPUP *zipups;
    int nzipups;
    TUBE *tubes;
    int ntubes;
    OBSTACLE_s *obstacles;
    int nobstacles;
    DOOR_s *doors;
    int ndoors;
    DOORTRIGGER *doortriggers;
    int ndoortriggers;
    unsigned char chain_phase[CHAIN_COUNT]; // of the chains of obstacles
    unsigned char chain_nphases[64]; // how many steps each chain of obstacles has
    EQUIVALENTOBJECT *equivalentobjects;
    int nequivalentobjects;
    int no_socks;
    SOCKSYS *socks;
    APIOBJECTSYS_s *objectsys;
    int no_ai;
    aisys_s *aisys;
    int nprocesses;
    AISCRIPTPROCESS_s processes[8];
    AIPATHCNXCONTROLSYS_s *cnxcontrolsys;
    OBJECTCONTROLSYS_s *objectcontrolsys;
    TURRETSYS_s *turretsys;
    int no_force; // the level does without Force objects
    FORCETYPE_s *forcetypes;
    int nforcetypes;
    int nfile_forcetypes; // from the .for file
    force_s *forces;
    int nforces;
    FORCESTACK *forcestacks;
    FORCEGROUP_s *forcegroups;
    force_s **twin_forces; // Force objects with a second model that is shown instead
    int ntwin_forces;
    char pad544[0x4];
    uint64 force_visible[4]; // the force objects that could be seen at the beginning, a bit for each
    int force_visible_known;
    float *player_memory[2]; // 0x600 bytes for each player
    BLOWUP *blowups;
    int nblowups;
    int nminikit_blowups;
    int debris_page; // what the level added to the effects' editor; -1: nothing
    int part_page; // the same for flying parts
    int anim_page; // the same for animated objects
    char cutscene_ix[96]; // the place in cutscenes, by the number of the cut scene
    CUTINFO cutscenes[LEVEL_CUTSCENES];
    int ncutscenes;
    int no_pickups;
    pickup_s *pickups;
    pickup_s *loose_pickups; // MAX_LOOSE_PICKUPS; those that fell out of something: the last 32
    pickup_s *pickups_of_kind[6];
    int npickups_of_kind[6];
    int npickups;
    int next_loose_pickup; // the next place of loose_pickups
    char pad6F4[0x4];
    RIPPLEEFFECT *rippleeffects;
    int nrippleeffects;
    struct RTLFILE *lights;
    int light; // index of the directional light in lights; -1: none
    NUVEC *light_position; // where its direction stands; 0: none
    LEVELOBJECT objects[OBJECT_COUNT]; // ObjTab has their names
    NUGSPLINE *splines[9]; // SPLINE_...
    int has_space_level;
    spacelevel_s *spacelevel;
    int anakin_c; // Anakin if this level made him, so that he goes with it
    PODRACELEVEL *podrace;
    char pad1930[0x8];
    LEVELSFX sfx[MAX_LEVEL_SFX];
    int nsfx;
    unsigned short removed_sfx[52]; // a bit for each sound: SFX_BIT_WORDS are used
    int force_sfx[4]; // default_sfx, default_form_sfx, default_switch_sfx, default_null_sfx
    int scene_memory; // what LoadWorldInfo finds out after the scene. guess: the name
} worldinfo_s;

#endif
