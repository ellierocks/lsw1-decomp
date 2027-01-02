#ifndef LSW_DEBRISTYPES_H
#define LSW_DEBRISTYPES_H

#include "lsw/nu2types.h"

// how many pieces a chunk has
#define DEBRIS_PIECES 32
#define DEBRIS_GLASS_PIECES 12
// how many chunks an emitter can have
#define DEBRIS_CHUNKS 32
// how many steps the course of a value has, over the life of a piece
#define DEBRIS_SLOTS 8
// how many sounds and how many emitters of its own a kind can have
#define DEBRIS_SOUNDS 4
#define DEBRIS_KIND_KEYS 8
#define DEBRIS_SPHERES 8 // that an emitter hurts with at once
// what is due is kept in this many lists, one for each of the next frames; a power of two
#define DEBRIS_CONTROL_FRAMES 32
// the place of an effect in the order of drawing, the highest first: by its material
#define DEBRIS_PRIORITY 30000
#define DEBRIS_PRIORITY_MODULATIVE 50000
#define DEBRIS_PRIORITY_SUBTRACTIVE 40000
#define DEBRIS_PRIORITY_GLASS 20000
// the clocks go back by the first number of seconds when they are past the second, so that they stay exact
#define DEBRIS_CLOCK_SLIP 800.0f
#define DEBRIS_CLOCK_MAX 900.0f
#define DEBRIS_NO_SOUND 9999 // debkeydatatype.sound_next: none is due

// debinftype.mat
enum {
    DEBMAT_ADDITIVE = 0,
    DEBMAT_MODULATIVE = 2,
    DEBMAT_SUBTRACTIVE = 3,
    DEBMAT_GLASS = 7,
};

// debkeydatatype.trigger_type, by the menu Switch Type of edptl.c. guess: the names
#define DEBRIS_TRIGGER_NONE 0
#define DEBRIS_TRIGGER_SWITCH 1
#define DEBRIS_ACTIVE_ONCE 2 // debkeydatatype.active: started by its switch. guess: the name
// the states of a switch of the level, as the effects take them. guess: the names
#define DEBRIS_SWITCH_OFF 0
#define DEBRIS_SWITCH_ON 1
#define DEBRIS_SWITCH_START 2    // starts an effect anew, and becomes DEBRIS_SWITCH_STARTED
#define DEBRIS_SWITCH_STARTED 3  // the effect has started
#define DEBRIS_SWITCH_RESTART 4  // starts an effect anew, and goes off again
// added to a place in the texture: then the low bits of the float are the place in sixteenths of a pixel. guess: the
// name
#define DEBRIS_UV_BASE 524288.0f
#define DEBRIS_RENDER_STACKS 5 // a list of what is drawn for each drawflag

// debinftype.drawflag: when it is drawn
enum {
    DRAWFLAG_AFTER_FOG = 0,
    DRAWFLAG_BEFORE_FOG = 1,
    DRAWFLAG_GLASS = 2, // guess: the glass gets it when it is chosen; the menu has no line for it
    DRAWFLAG_SUPER_EARLY = 3,
    DRAWFLAG_PANEL = 4, // in front of the panel, with a clock of its own
};

// debinftype.damage_flags: whom it hurts; by the texts of the editor's menu
enum {
    DEBRIS_DAMAGE_GOOD = 1,
    DEBRIS_DAMAGE_EVIL = 2,
};

// DEBRIS_SOUND.type: when it is played
enum {
    DEBRIS_SOUND_OFF = 0,
    DEBRIS_SOUND_ON_EDGE = 1, // when the emitter goes on
    DEBRIS_SOUND_OFF_EDGE = 2,
    DEBRIS_SOUND_PER_PARTICLE = 3,
    DEBRIS_SOUND_CONTINUOUS = 4,
};

// DebChunkControl.type: what is due. guess: the names, by what DebrisProcessControlChunks does
enum {
    CHUNK_STOP_DRAWING = 0,
    CHUNK_LEAVE_INSTANCE = 1,
    CHUNK_UNLINK = 2,
    CHUNK_FREE = 3,
    CHUNK_BOUNCE_Y = 5, // one piece, index, bounces
    CHUNK_BOUNCE_XZ = 6,
    CHUNK_STOP_DRAWING_GLASS = 7,
    CHUNK_FREE_GLASS = 8,
    CHUNK_UNLINK_GLASS = 9,
};

// debkeydatatype.status
enum {
    DEBRIS_ALWAYS_OFF = 0,
    DEBRIS_ALWAYS_ON = 1,
    DEBRIS_ACTIVE = 2, // guess: it is made active in each frame
};

typedef struct uv1deb_s uv1deb;

// a piece of an effect: a point in motion
struct uv1deb_s {
    NUVEC pos;
    float time; // when it began
    NUVEC vel; // its speed
    float etime; // guess: how fast it goes through its 64 states
};

// a chunk: the packet with 32 pieces. The one for glass is shorter, with 12
typedef struct {
    int dmadata[2];
    int unpackdata[2];
    int giftaginfo[4];
    uv1deb debris[DEBRIS_PIECES];
    int mscnt;
    int pad[3];
} uv1debdata;

typedef struct DebChunkControl_s DebChunkControl;

struct DebChunkControl_s {
    uv1debdata *chunk;
    int frames;
    int type;
    struct debkeydatatype_s *debdata;
    DebChunkControl *next; // the next one
    int index; // the number of a piece in the block
    float time; // the time of its last bounce
    short debtype; // the number of its definition
    short refrotz;
    short refroty; // the angle of what it hit
    char pad22[0x2];
    float refoff; // the height of what it hit
    float refbounce; // how much of the speed is kept
};

typedef struct debkeydatatype_s debkeydatatype;

typedef struct debinftype_s debinftype;

typedef void (*DEBRIS_CODE_FN)(debkeydatatype *instance, debinftype *kind, uv1deb *piece);

// what other objects are tested against: a piece of an effect that was thrown out
typedef struct {
    NUVEC pos; // where it started
    NUVEC vel; // its speed
    float t; // when it started
} debrissphere;

struct debkeydatatype_s {
    uv1debdata *chunk[DEBRIS_CHUNKS];
    NUMTX rotmtx;
    NUMTX emitrotmtx;
    short count;
    short type; // the number of a debinftype
    short active;
    short debcount;
    short disposed; // guess: the member of Wreckless that is at this place
    short pointer;
    short reqcount;
    short reqdebcount;
    NUVEC pos;
    NUVEC toff;
    NUVEC toffm;
    NUVEC toff_vel; // guess: the name
    uv1deb *(*genptr)(debkeydatatype *instance, debinftype *kind, float time);
    DEBRIS_CODE_FN gencode; // what changes the speed of a new piece
    debkeydatatype *next; // the next one in its list
    debkeydatatype *prev; // the one before
    short rotory;
    short rotorz;
    int instances; // guess: as disposed, and the next
    short delay;
    char pad15A[0x2];
    float last_on_time;
    float on_time;
    float off_time;
    debrissphere spheres[DEBRIS_SPHERES];
    short sphere_next; // the next one of spheres to be used
    short sphere_next_emit;
    float sphere_time; // guess: the name
    int trigger_type;
    int trigger_id;
    float trigger_var;
    short refrotz;
    short refroty;
    float refoff;
    float refbounce;
    short sound_next[DEBRIS_SOUNDS];
    short group_id;
    short room_id;
    char status;
    char has_sound;
    char rendered; // guess: the name
    char visible;
    char dynamic_priority;
    char game_made; // guess: the name: the game made it, not the editor
    char pad27A[0x2];
    void *gscene;
    float reach;      // how far it reaches; 0: not worked out yet
    NUVEC box_min;     // the corners of its box
    NUVEC box_max;
    NUMTX box_mtx; // and where the box is
    float distance;
    float start_time;
    float emit_time;
    unsigned short priority;
    char pad2EA[0x2];
};

typedef struct {
    float t;
    float value;
} DEBRIS_SLOT; // guess: the name

// a number whose lowest byte is a part of a colour
typedef union {
    float value;
    int word;
    unsigned char part;
} PART_LIST_NUMBER;

// how a piece looks at one moment of its life: two corners, the other two are opposite to them
typedef struct {
    PART_LIST_NUMBER x0; // red
    PART_LIST_NUMBER y0; // green
    PART_LIST_NUMBER dx; // blue
    PART_LIST_NUMBER dy; // how opaque
    float x1;
    float y1;
    int pad18[2];
} PartList;

// the header of an effect, as the vector unit wants it
typedef struct {
    int DmaHeader[4];
    float p0;
    float grav;
    float p1;
    float gtime; // when it began
    float gs[2];
    float fd;
    float p2;
    int DmaBody[4];
    union {
        struct {
            int u0; // the corners of its texture
            int v0;
            int u1;
            int v1;
            int u2;
            int v2;
            int u3;
            int v3;
        } texture;
        float corners[6][2]; // of a piece of glass
        struct {
            int texture[8];
            NUVEC axis;
            float p7;
        } place; // of a group whose pieces are drawn from a place of its own
    } shape;
    PartList Data[64];
} PartHeader;

// a step of the colour of an effect
typedef struct {
    float t;         // when
    unsigned char r; // red
    unsigned char g;
    unsigned char b;
    unsigned char a;
} DEBRIS_COLOUR_SLOT;

// a sound that goes with an effect
typedef struct {
    int id; // the sound, or -1
    int type; // when it is played
    int delay;
} DEBRIS_SOUND;

struct debinftype_s {
    char id[0x10]; // its name
    char listid; // DEBLIST_...
    char pageid;           // the group it is in
    short debnum;
    short generate;
    char pad16[0x2];
    float ival_offset;
    float ival_on;
    float ival_on_ran;
    float ival_off;
    float ival_off_ran;
    char gensort;
    char gencode;
    char mat;
    char efftab;
    float radius;
    float cuton;
    float cutoff;
    float drawcutoff;
    float soundcutoff;
    float cameracutoff;
    float emitmag;
    NUVEC variable_emit;
    NUVEC variable_start;
    NUVEC start_vel; // guess: the name
    float rsx;
    float rsy;
    float rsz;
    float osx;
    float osy;
    float osz;
    float rvx;
    float rvy;
    float rvz;
    float ovx;
    float ovy;
    float ovz;
    float grav;
    float etime;
    short uw;
    char frames;
    char rate;
    float uvanim;
    float jibxfreq;
    float jibxamp;
    float jibyfreq;
    float jibyamp;
    DEBRIS_COLOUR_SLOT colslot[DEBRIS_SLOTS];
    DEBRIS_SLOT alpslot[DEBRIS_SLOTS];
    float distortx;
    float distorty;
    float minsize;
    float maxsize;
    DEBRIS_SLOT wslot[DEBRIS_SLOTS];
    DEBRIS_SLOT hslot[DEBRIS_SLOTS];
    float minrot;
    float maxrot;
    DEBRIS_SLOT rotslot[DEBRIS_SLOTS];
    DEBRIS_SLOT jibxslot[DEBRIS_SLOTS];
    DEBRIS_SLOT jibyslot[DEBRIS_SLOTS];
    float u1;
    float v1;
    float u2;
    float v2;
    PartHeader *DmaDebTypePointer;
    DEBRIS_SLOT sphereslot[DEBRIS_SLOTS];
    char numspheres;
    char drawflag;
    unsigned char damage_flags;
    char repeat;
    float repeat_x;
    float repeat_y;
    float repeat_z;
    float torus_major;
    float torus_minor;
    float torus_life;
    DEBRIS_SLOT torus_major_slot[DEBRIS_SLOTS];
    DEBRIS_SLOT torus_minor1_slot[DEBRIS_SLOTS];
    DEBRIS_SLOT torus_minor2_slot[DEBRIS_SLOTS];
    short variable_keys[DEBRIS_KIND_KEYS]; // numbers of instances
    DEBRIS_SOUND sounds[DEBRIS_SOUNDS];
    short numghosts;
    short star_points;
    float ghosttime;
    float ramp_time; // guess: the name
    float star_ratio;
};

typedef struct {
    int key; // the number of an instance
    int damage_flags; // DEBRIS_DAMAGE_GOOD and _EVIL
} DEBRIS_COLLIDE; // guess: the name

typedef struct PARTICLE_CHUNK_TO_RENDER_TYPE_s PARTICLE_CHUNK_TO_RENDER_TYPE;

struct PARTICLE_CHUNK_TO_RENDER_TYPE_s {
    uv1debdata *chunk;
    debinftype *debinfo;
    debkeydatatype *debdata;
    NUMTX rotmtx; // where it is, without an instance
    NUVEC pos;
    PARTICLE_CHUNK_TO_RENDER_TYPE *prev; // the one before
    PARTICLE_CHUNK_TO_RENDER_TYPE *next; // the next one
    unsigned short priority;
    char pad62[0x2];
};

#endif
