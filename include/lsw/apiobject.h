#ifndef LSW_APIOBJECT_H
#define LSW_APIOBJECT_H

#include "lsw/nu2compiler.h"
#include "lsw/nu2types.h"
#include "lsw/nuhgobjtypes.h"
#include "lsw/apiobject_types.h"

struct GameObject_s;

// the model of a character and its animations
typedef struct CHARACTERMODEL_s {
    short character;
    char unused2;
    char unused3;
    NUHGOBJ *hgobj;
    ANIMLIST_s **animations;
    struct NUANIMDATA2_s **anims; // one for each of the game's animations, or 0. guess: the name
    void **bsa_anims; // the same for the .bsa files, which are for the points of the model
    void *points[16];
} CHARACTERMODEL_s;

// what the game knows of a kind of character
typedef struct CHARACTERDATA {
    int name;
    unsigned int flags; // guess: the names of all here
    char *folder;
    char *file;
    ANIMLIST_s *animations;
    void (*move)(struct GameObject_s *object);
    void (*animate)(struct GameObject_s *object);
    void (*post_animate)(struct GameObject_s *object);
    struct GAMECHARACTER_s *game;
    void *effects;
    float mass; // the heavier pushes the lighter away
    float radius;
    float min_y;
    float max_y;
    float scale;
    char pad58[0x2];
    short i_obj;
    int cnx_flags; // CNXFLAG_: the connections of paths that the AI may take
    int ngc_44;
} CHARACTERDATA;

// all kinds of characters, and the models that are loaded. guess: the name, from APICharacterSysInit
typedef struct APICHARACTERSYS {
    int kinds; // guess: the names of these two
    int character_count;
    int animation_count; // how many each kind has places for
    int characters_kept; // guess: the names of these two: how many stay from level to level, and how many are loaded
    int characters_used;
    int max_anims;
    CHARACTERMODEL_s *characters; // guess: the names of these two: -1 is a kind that is not loaded
    short *indices; // for each kind of character its place in data; -1: not loaded
    CHARACTERDATA *data;
    LOADEDANIM *anims_loaded; // max_anims of them
    int anims_kept; // these stay from level to level
    int anims_used;
    int anims_wanted; // also counts those that had no room
    void (*set_lights)(struct APIOBJECT_s *object); // called before it is drawn
} APICHARACTERSYS;

// the animations that play: one, or two while the first goes over into the second
typedef struct ANIMPACKET_s {
    float time;
    float last_time;
    float passed; // guess: the names of these two: how long the change to the next one runs, and how long it takes
    float length;
    float from_time; // guess: the names of these two
    float to_time;
    float idle_time; // until the next animation of waiting
    float idle_anim_time;
    float idle_length;
    int unused24[6]; // these are no array of characters: a structure on the stack brings no check of the stack with it
    unsigned char flags; // ANIMPACKET_*
    unsigned char blend; // guess: the name
    short from; // guess: the names of these two: the animation that ends and the one that begins
    short to;
    short playing;
    short last_animation;
    short animation; // guess: the name
    short idle; // animation while it waits
    short last_idle;
    char from_backwards;
    char to_backwards;
    char backwards;
    char unused4_f;
    char unused50;
    char unused51;
    short overlay; // a second animation on top; -1: none
    float overlay_part; // how much of it, 0 to 1
} ANIMPACKET_s;

#define ANIMPACKET_BEGUN 4
#define ANIMPACKET_HOLD 0x10 // set by the game: the time stands still in the next frame
#define ANIMPACKET_PAUSED 0x20
#define ANIMPACKET_BLENDED 0x40 // the change to the next animation is complete
#define ANIMPACKET_BLEND_AGAIN 0x80 // set by the game: the animation that plays begins anew, with a blend

// APIOBJECT_s.push_priority: who gives way when two creatures touch (GameAIProcess); guess: the names, after the flags
// they are set for
enum {
    PUSH_AT_TARGET = 0x200,
    PUSH_OFF_PATH = 0x400,
    PUSH_STANDS_STILL = 0x800,
    PUSH_SPECIAL_MOVE_NEXT = 0x1000,
    PUSH_BEFORE_SPECIAL_MOVE = 0x2000,
    PUSH_IN_SPECIAL_MOVE = 0x4000,
    PUSH_NEVER_PUSHED = 0x8000,
};

// on_ground and on_ground_before. guess: the names
#define GROUND_TOUCHED 1
#define GROUND_NEAR 2 // just over it

// what moves in a level; every GameObject_s begins with one
typedef struct APIOBJECT_s {
    struct GameObject_s *object; // the whole of it
    struct AIPACKET_s *packet; // guess: the name: what the computer knows about it
    ANIMPACKET_s anim;
    CHARACTERMODEL_s *model;
    CHARACTERDATA *character;
    int ngc_68;
    NUVEC position; // guess: the names of these two
    NUVEC velocity;
    NUVEC smooth_velocity; // follows velocity slowly
    NUVEC middle; // guess: the names of these two
    NUVEC before; // position in the frame before
    NUVEC middle_before;
    float mass; // guess: the name
    float scale;
    float radius;
    float half_height;
    float full_height;
    NUMTX matrix; // guess: the name
    NUMTX shadow_mtx;
    NUMTX reflect_mtx;
    NUVEC box_min;
    NUVEC box_max;
    NUVEC top;
    NUVEC bottom;
    NUVEC feet; // the lowest point of the model, at position.x and z
    NUVEC safe_position; // where it last stood on safe ground
    NUVEC live_position; // the last one while it was alive
    NUVEC safe_path_position; // the same, on a path
    float stuck_time; // how long it has wanted to walk and couldn't
    float width; // guess: the names of these four
    float height;
    uint64 self; // its own bit
    uint64 touching; // a bit for each object
    union {
        uint64 flags;
        int words[2];
        struct {
            unsigned int low;
            int high;
        } halves;
        struct {
            unsigned int : 17; // from the highest bit to the lowest: APIOBJF_*
            unsigned int can_respawn : 1; // 0x4000: it comes back when it has died
            unsigned int no_shadows : 1; // 0x2000
            unsigned int full_reflection : 1; // 0x1000: guess: the mirror shows it in full detail
            unsigned int not_drawn : 1; // 0x800: off the screen or gone, in this frame
            unsigned int is_creature : 1; // 0x400: comes from the list of creatures of the level
            // 0x200: guess: moves on without the test of the camera, and is not drawn. Nothing sets it
            unsigned int not_shown : 1;
            unsigned int middle_from_model : 1; // 0x100: `middle` is the place of a locator of the model
            // 0x80: guess: touches are noted, but neither object is pushed. Nothing sets it
            unsigned int touch_only : 1;
            unsigned int casts_shadow : 1; // 0x40: not in space
            unsigned int : 3;
            unsigned int is_neutral : 1; // 4: neither side
            unsigned int unused200_1 : 1; // AddCreature sets it, nothing reads it
            unsigned int is_baddie : 1; // 1
            unsigned int exists : 1;
            unsigned int dont_push : 1;
            unsigned int stopped : 1;
            unsigned int shadow_terrain : 1;
            unsigned int flat_terrain : 1;
            unsigned int no_terrain : 1;
            unsigned int no_shadow_terrain : 1;
            unsigned int is_player : 1;
            unsigned int ai_override : 1;
            // sees at any distance and height, unless something is between: a player with a blaster
            unsigned int no_sight_range : 1;
            unsigned int no_los_check : 1; // sees through walls
            unsigned int can_see_behind : 1;
            unsigned int active : 1;
            unsigned int has_safe_path_position : 1;
            unsigned int in_jump : 1;
            unsigned int : 1;
            unsigned int no_root_move : 1; // the animation doesn't move it
            unsigned int ignore_antinodes : 1;
            // guess: the name. Its place on the path is not looked for on the connections around
            unsigned int own_connection_only : 1;
            unsigned int : 13;
        };
    };
    NUVEC push; // guess: the name
    float ground_before;
    float ground; // how high the ground below is; NO_GROUND if there is none
    float layer_height; // of the layer that it is in; NO_GROUND if there is none
    float roof; // how high the roof above is, from ShadRoofY; NO_GROUND if there is none
    float speed; // guess: the names of these two
    float flat_speed; // without the height
    float sight; // guess: the names of these four: how far it sees, and how far it can be seen from
    float hear_distance;
    float highest; // it sees nobody who is higher above it
    float lowest; // or lower below it
    float attention_distance; // others see it from so much further
    NUVEC last_root; // where the animation had moved the figure
    NUVEC last_root_to;
    float last_root_time;
    float last_root_to_time;
    ANIMLIST_s *last_root_anim;
    ANIMLIST_s *last_root_to_anim;
    NUVEC root_move; // what the animation moves it in this frame
    unsigned short pitch;
    unsigned short yaw; // guess: the name
    unsigned short roll;
    short platform; // that it stands on, or -1
    char player_number; // -1 if it is not a player
    char on_ground; // GROUND_
    char on_ground_before;
    char layer; // a number of TerLayer, or -1
    char roof_surface; // from ShadowRoofInfo, or -1
    char surface; // a number of TerSurface
    unsigned char under_layer; // its middle is under water
    unsigned char in_layer; // it stands in water
    unsigned char on_screen;
    char effect_flags;
    char ngc_28e;
    char dead; // 0, or how it died: DEATH_...
    unsigned char drawn;
    unsigned char index; // guess: the name
    char unused28_a;
    char unused28_b;
    unsigned short push_priority; // PUSH_*, and below them the place in the list: who has more pushes the other
    unsigned short pushed_priority; // the highest of those that pushed it in this frame
    struct APIOBJECT_s *ignored; // the two don't push each other
    int unused294;
} APIOBJECT_s;

#define PUT_ON_BOUNDARY(matrix, own)

#endif
