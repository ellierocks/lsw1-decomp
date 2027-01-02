#ifndef LSW_GAMEOBJECT_H
#define LSW_GAMEOBJECT_H

#include "lsw/nu2compiler.h"
#include "lsw/nu2types.h"
#include "lsw/nugscntypes.h"
#include "lsw/socktypes.h"
#include "lsw/nujointtypes.h"
#include "lsw/ai.h"
#include "lsw/apiobject.h"
#include "lsw/ps2ctl.h"
#include "lsw/rtltypes.h"
#include "lsw/terraintypes.h"

#define NO_LAST_HIT 255 // GameObject_s.last_hit. guess: the name

typedef struct GAMEPAD_s GAMEPAD_s;

typedef struct GAMECHARACTER_s GAMECHARACTER_s;

typedef struct FORCETYPE_s FORCETYPE_s;

typedef struct force_s force_s;

typedef struct FORCEGROUP_s FORCEGROUP_s;

typedef struct PART_s PART_s;

typedef struct OBSTACLE_s OBSTACLE_s;

typedef struct PLAYERPACKET_s PLAYERPACKET_s;

typedef struct GameObject_s GameObject_s;

#define PLACE_OF(line, number) ((NUVEC *)((char *)(line)->pts + (number) * (line)->ptsize))

// guess: the shadow of a part of a character
typedef struct {
    float x;
    float y;
    float z;
    unsigned short xrot;
    unsigned short zrot;
    float strength;
} SHADOWPOINT_s;

// guess: where something is, and the plane that mirrors it
typedef struct {
    NUMTX mtx;
    float reflect_height;
} WEAPONPLACE_s;

// the two joints between which a blade draws its streak
typedef struct STREAKLOCATORS_s {
    char from;
    char to;
} STREAKLOCATORS_s;

// the streak of a blade, and the one of its mirror image in the floor
typedef struct STREAKPAIR_s {
    struct streakhdr_s *streak;
    struct streakhdr_s *reflection;
} STREAKPAIR_s;

// a part of an obstacle
typedef struct OBSTACLEOBJ {
    NUHSPECIAL special;
    NUINSTANIM *anim;
    NUVEC origin;
    NUVEC centre;
    float radius;
    float height;
    unsigned char flags;
    unsigned char state; // OBSTSTATE_*
    short plat_id;
} OBSTACLEOBJ;

// what a player has collected
typedef struct {
    unsigned int total;
    float scale; // guess: how large the number is drawn: it grows when it changes
    short i_obj;
} COINCOUNT;

// PARTSTATE.phase: how large the ball is that its flight is tested with. guess: the names
enum {
    PART_FLIES,
    PART_GROWS,   // from nothing to its radius: it starts in the middle of something
    PART_SHRINKS, // to nothing, where it has no place; then it ends
};

// PARTSTATE.all. guess: the names
#define PARTSTATE_USED 0x80000000

// guess: the state of a part, all together or one by one
typedef union {
    int all;
    struct {
        unsigned int used : 1;
        unsigned int stopped : 1;
        unsigned int hit : 1; // guess: the name
        unsigned int lit : 1;
        unsigned int on_platform : 1; // guess: the name
        unsigned int phase : 2; // PART_FLIES, PART_GROWS, PART_SHRINKS
        unsigned int aimed : 1;
        unsigned int below : 1;
        unsigned int seen : 1;
        unsigned int was_seen : 1; // since it began
        unsigned int unused11 : 1;
        unsigned int unused12 : 1;
        unsigned int : 19;
    } bits;
} PARTSTATE;

// the lights of a part: the same three members of RTLIDATA
typedef struct {
    NUVEC colours[3];
    NUVEC directions[3];
    NUVEC ambient;
} PARTLIGHTS;

// guess: the name; the times that a pad still shakes, in seconds and in frames
typedef struct PADSHAKE_s {
    /* 0x00 */ float power;
    /* 0x04 */ float rumble_time;
    /* 0x08 */ float rumble_length;
    /* 0x0C */ float buzz_time;
    /* 0x10 */ unsigned char buzz_frames;
    /* 0x11 */ char pad11[0x3];
} PADSHAKE; // 0x14 bytes

// what a player, or the computer in a player's place, presses
struct GAMEPAD_s {
    NUPAD *pad;
    int held;
    int pressed;
    int stick; // directions of the left stick as buttons
    int stick_pressed;
    int stick_old;
    int stick2; // of the right one
    int stick2_pressed;
    int stick2_old;
    unsigned char connected;
    unsigned char stick_kind; // what moves it: 1: the buttons, or the computer; 2: the stick
    unsigned short angle;
    float speed; // 0 to 1
    float x;
    float z;
    float move_speed; // the last speed that was not 0
    float last_speed; // of the frame before
    float unused3_c;
    PADSHAKE shake;
    NUVEC *look_at;
    union {
        int flags;
        struct {
            unsigned short last_angle;
            unsigned char used : 1;
            unsigned char stand_still : 1; // the script wants it to stay where it is
            unsigned char use_force : 1;
            unsigned char unused5A_3 : 1;
        };
    };
};

// what the game knows of a kind of character, most of it from the character's text file
#define NGC_SPECIAL NUHSPECIAL

struct GAMECHARACTER_s {
    float stop_speed; // below it, it stands
    char pad4[0x4];
    float min_speed;
    float max_speed;
    float tiptoe_speed;
    float walk_speed;
    float run_speed;
    float backwards_factor;
    float air_gravity;
    float water_gravity;
    float lunge_gravity;
    float slam_gravity;
    float glide_gravity;
    float jump_speed;
    float jump_time;
    float jump_height;
    float jump2_speed; // of the second jump
    float jump2_time;
    float jump2_height; // worked out of the two
    float acceleration;
    float unused50;
    float lunge_speed;
    float lunge_jump_speed;
    float slam_jump_speed;
    float jump_speed_double; // read from the file, and not used
    float hover_time;
    float streak_time; // how long the trail of the blade stays
    float shield_radius;
    float max_head_turn;
    float max_head_tilt;
    float head_rot_rate;
    float cloak_up_angle; // radians
    float cloak_down_angle; // radians
    float view_range; // how far it sees
    float hear_distance; // how far it hears
    float max_view_height;
    float min_view_height;
    float blob_shadow_size; // from 99 on: as large as the character
    float turn_rate;
    int layers_special; // what the models show in films
    int layers_high;
    int layers_medium;
    int layers_low;
    int layers_dead; // when it is dead; 0: as alive
    float mediumres_swapdist; // from here on the simpler model
    float lowres_swapdist; // and the simplest
    unsigned short coin_value;
    unsigned short shadow_locators;
    short sfx_die;
    short sfx_hurt;
    short blade_debris; // OBJ_RIPPLE_*: the rings of the Force in the colour of the blade
    unsigned char hit_points;
    unsigned char shield_hit_points;
    unsigned char blob_shadow_alpha; // strength of the round shadow
    unsigned char streak_r;
    unsigned char streak_g;
    unsigned char streak_b;
    unsigned char streak_a;
    char head_joint;
    char cloak_joint;
    char cloak_joint2;
    char weapon_locators[4];
    char weapon_shoot_locators[2];
    STREAKLOCATORS_s streak_locators[4];
    char rocket_locator;
    char rocket_locator2;
    char shield_locator;
    char plasma_bolt_locator;
    char head_locator;
    char tag_locator; // read from the file, and not used
    char collision_locator;
    char thingy_locator; // where the extra model is that grows with thingy_size
    char pod_engine_damage;
    char pod_engine_damage2;
    char blade; // BLADE_*
    char variant; // VARIANT_*
    char padCA[0x6];
};

// a kind of object that the Force moves, from the level's text file
struct FORCETYPE_s {
    int instance; // its place in the scene, -1: none
    int type; // FORCE_
    int i_group; // for a stack: its number in WORLD->forcestacks
    float unused_c;
    float unused10;
    union {
        unsigned int flags;
        struct {
            unsigned char unused14_0 : 1;
            unsigned char unused14_1 : 1;
            unsigned char unused14_2 : 1;
            unsigned char unused14_3 : 1;
            unsigned char pad14_4 : 4;
            unsigned char pad14_8 : 1;
            unsigned char not_by_force : 1; // only something else moves it: a script, a shot, a saber
            unsigned char pad14_10 : 1;
            unsigned char hold : 1; // stays only while the Force holds it
            unsigned char coins_random : 1; // they fly in all directions; else along coin_dir
            unsigned char blows_up : 1;
            unsigned char one_glow : 1; // glows as one, and not each thing of its group
            unsigned char no_shove : 1; // doesn't push characters while it moves
        };
    };
    float unused18;
    float rattle_time; // how long it shakes before it moves
    float wait_time; // until it goes back
    int coins; // what it gives, in all
    unsigned char hearts; // and hearts
    char pad29[0x3];
    float range; // from how far the Force reaches it
    float proximity_range; // for FORCE_PROXIMITY
    union {
        int uses; // FORCEUSE_, the bits below
        struct {
            unsigned char by_jedi : 1;
            unsigned char by_sabre : 1;
            unsigned char by_bolt : 1;
            unsigned char by_dark_jedi : 1;
            unsigned char unused34_4 : 1;
            unsigned char reflects : 1;
            unsigned char by_ai : 1;
            unsigned char through_walls : 1; // the Force reaches it though something is in between
            char pad35[3];
        };
    };
    NUVEC coin_dir;
    float coin_speed;
    float reflect_y; // how much higher the mirror is than the object
    union {
        unsigned char sfx_bits;
        struct {
            unsigned char sfx : 4; // which of WORLD->force_sfx plays while it moves
            unsigned char : 4;
        };
    };
    char pad4D[0x3];
};

// one object that the Force moves
struct force_s {
    char *name;
    NUHSPECIAL special;
    NUVEC origin; // where it stood at first
    float rate;
    unsigned short flags;
    short plat_id; // its platform in the terrain; -1: none
    NUGOBJ *gobj;
    NGC_SPECIAL twin; // what it changes into; 0: nothing
    NGC_SPECIAL shadow; // a second model that lies below it
    NUVEC shadow_origin;
    FORCETYPE_s *info;
    NUVEC offset; // how far it is from origin
    float size_x;
    float size_y;
    float size_z;
    float wait_time;
    FORCEGROUP_s *group;
    float rattle_time;
    float range_sqr; // of its type's range
    NUVEC pos;
    NUVEC low; // the box round it
    NUVEC high;
    NUVEC screen; // where on the picture; for the panel
    GameObject_s *user;
    short index; // in LevForce
    char pad9E[0x1];
    unsigned char paid; // has given its coins
    force_s *below; // in a stack: the part under it
    float unused_a4;
    float base; // height at which it lies in the stack
    char unused_ac;
    char level;
    char moving; // somebody or something moves it now
    char room; // of the portals
    unsigned char on_screen;
    char padB1[0x3];
    NGC_SPECIAL decal; // shown for a moment: decal_time
    float decal_time;
    NUVEC centre;
    int process_sfx;
    int complete_sfx;
    int return_sfx;
    char padD4[0x4];
    float unused_d8;
};

// objects of the Force that count as one
struct FORCEGROUP_s {
    force_s *members[128];
    int count;
    NUVEC centre;
};

// one of the things that a blow-up shows, hides, throws away or waits for.
typedef struct BLOWUPPIECE {
    // special.special is an OBSTACLE_s with BLOWUPPIECEF_OBSTACLE_TRIGGER, a force_s with BLOWUPPIECEF_FORCE_TRIGGER
    NUHSPECIAL special;
    unsigned char flags; // BLOWUPPIECEF_*
} BLOWUPPIECE;

// what happens when a force object breaks; one stands behind the other, each as long as its size says. The members:
// what the text of
// the level (blowup_start ... blowup_end) calls them
typedef struct BLOWUP {
    force_s *force;
    short debris;
    short part;
    unsigned short size;
    unsigned char count;
    unsigned char flags; // BLOWUPF_*
    short sfx;
    float magnitude;
    float player_speed; // so much of the speed of who breaks it is added
    float gravity;
    float within_bounds; // in this part of its box the pieces start; 0: in the middle
    float explode_radius;
    BLOWUPPIECE pieces[1];
} BLOWUP;

// objects that stand on each other, in a level up to eight times
typedef struct FORCESTACK {
    unsigned char state; // FORCESTACK_
    unsigned char count; // parts that lie there
    unsigned char total; // parts that belong to it
    unsigned char complete; // all the pieces that belong to it lie on it
    float height;
    force_s *top; // the part on top
    char padC[0x4];
    PLAYERPACKET_s *packet; // who moves it
} FORCESTACK;

// what AddPart2 is told about a new part; Default_ADDPART has the usual values
typedef struct ADDPART_s {
    NUMTX *mtx; // where it is: this or a position
    NUVEC *pos;
    NUVEC *velocity;
    GameObject_s *owner;
    GameObject_s *target;
    float radius;
    float hit_radius;
    float gravity;
    float bounce; // so much of its speed is left when it hits something
    NUHSPECIAL *special;
    NUGOBJ *gobj;
    int i_obj; // NO_INSTANCE: only effects
    int flags; // PART_*
    void (*extra_fn)(PART_s *part); // the names of these: what the Mac demo calls the functions that stand in them
    void (*move_fn)(PART_s *part, float time);
    void (*deflect_fn)(PART_s *part);
    void (*impact_fn)(PART_s *part);
    void (*collide_fn)(PART_s *part);
    void (*kill_fn)(PART_s *part, int killed);
    void (*update_fn)(PART_s *part);
    void (*stop_fn)(PART_s *part);
    void (*stolen_fn)(PART_s *part); // when a new part takes its place
    int (*draw_fn)(PART_s *part);
    int debris; // an effect that stays with it: this or one that is there already
    int *debris_id;
    int trail; // two effects that it leaves behind it
    int trail2;
    float trail_rate;
    float trail2_rate;
    int hit_debris;
    int hit_part; // a kind of parts that it throws when it hits something
    int kill_debris;
    int *light_id;
    int light;
    float floor; // it goes when it is below this
    float time;
    int character_id;
    RTLIDATA *lights; // the lights that it takes over; 0: none
    float life;
    short max_turn_x; // not an array: with one, Windows' compiler watches the stack (/GS)
    short max_turn_y;
    short max_turn_z;
} ADDPART_s;

// a part: an object that flies and falls by itself, such as a piece of what breaks
struct PART_s {
    NUMTX mtx;
    NUMTX old_mtx;
    NUVEC velocity; // guess: the name
    NUVEC low; // guess: the names of these two: the box around it
    NUVEC high;
    NUVEC hit_pos; // guess: where it hit something
    NUVEC hit_normal; // of the terrain that it has hit
    NUVEC aim;
    NUVEC start;
    GameObject_s *owner;
    GameObject_s *target;
    float radius; // guess: the name
    float cast_radius; // size of the sphere that looks for the terrain
    float hit_radius; // size for hitting characters
    float gravity; // guess: the name
    float bounce; // share of the speed that it keeps
    float floor; // stops at this height; NO_GROUND: none
    float cast_time; // until the next look at the terrain
    float time; // guess: the name
    float age;
    float life;
    unsigned int flags;
    short max_turn[3];
    short turn[3];
    int spin[2]; // guess: how fast it turns
    unsigned short xrot;
    unsigned short yrot;
    unsigned short zrot;
    short i_obj;
    char pad124[0x2];
    unsigned char spin_axis[2]; // the two axes that it turns round: 1 to 3
    PARTSTATE state;
    NUHSPECIAL special;
    NUHSPECIAL *special_from; // the one that AddPart2 got; 0: none
    NUGOBJ *gobj;
    PARTLIGHTS lights;
    void (*extra_fn)(PART_s *object);
    void (*move_fn)(PART_s *object, float time);
    void (*deflect_fn)(PART_s *object);
    void (*impact_fn)(PART_s *object);
    void (*collide_fn)(PART_s *object);
    void (*kill_fn)(PART_s *object, int killed);
    void (*update_fn)(PART_s *object);
    void (*stop_fn)(PART_s *object);
    void (*stolen_fn)(PART_s *object);
    int (*draw_fn)(PART_s *object);
    int own_debris_id; // for debris_id, where the caller gives no place for it
    int *debris_id;
    int *light_id;
    int trail;
    int trail2;
    float trail_rate;
    float trail2_rate;
    int hit_debris;
    int kill_debris;
    int hit_part; // a kind of parts that it throws when it hits something
    int plat_id; // guess: the platform that it hit
    unsigned short hits;
    signed char holders; // a bit for each player who holds it with the Force; -1: nobody
    char character_id;
    float wait; // guess: the name; the crate of a creature falls when it is over
    int unused1f0;
};

typedef struct GAMEMESSAGE_s GAMEMESSAGE_s;

// a text that flies from one place to another and fades
struct GAMEMESSAGE_s {
    char *text;
    char buffer[0x20];
    NUVEC start; // it flies from here
    NUVEC goal; // to here
    NUVEC pos;
    NUVEC screen_pos;
    float start_size;
    float goal_size;
    float size;
    float screen_size;
    float time;
    float duration;
    float x_adjust; // moves it on the panel
    float z_adjust;
    float unused74;
    float delay; // until it begins
    unsigned short flags;
    short xrot;
    short yrot;
    short zrot;
    unsigned short score; // coins that it brings when it arrives
    short i_obj; // icon; -1: none
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char active;
    unsigned char on_panel;
    unsigned char finished;
    unsigned char offscreen; // the place in the level is behind the camera
    unsigned char align;
    unsigned char alpha;
    char cut;
    char i_player; // who gets the score; -1: nobody
    char id;
    void (*update)(GAMEMESSAGE_s *p);
    void (*end)(GAMEMESSAGE_s *p);
};

#define OBSTSTATE_DONE 2
#define OBSTSFX_NULL -2 // guess: the name: the sound "null" in the text of the level: not even the usual one

// an object of the level that is shot, pushed or switched, and the doors
struct OBSTACLE_s {
    char name[0x10];
    int bits[2];
    unsigned int flags;
    unsigned short size; // bytes of this obstacle with its objects
    unsigned char count; // of objects
    unsigned char state; // OBSTSTATE_*
    unsigned char finished;
    char ter_type; // only who stands on this kind of thing opens it; -1: anybody
    unsigned char type; // OBSTACLETYPE_
    unsigned char on;
    short sfx_open;
    short sfx_open1; // for the first time
    short sfx_close;
    short sfx_locked; // somebody tries it and may not
    short sfx_animating;
    short sfx_animating_reverse;
    char room;
    char trigger_sock; // opens when a player is on this rail; -1: none
    char pad32[0x2];
    NUGSPLINE *magnet_spline; // where who works at it is drawn to
    NUVEC pos;
    float radius;
    float range; // from how far it is opened
    float range_sqr;
    char pad50[0x18];
    NUGSPLINE *lock_spline; // the place of the machine that unlocks it
    NUGSPLINE *camera_spline; // from where the camera shows how it opens
    char cut_scene; // film that plays when it opens; -1: none
    char chain; // obstacles that follow each other; -1: of none
    char chain_phase; // its step in the chain
    char next_phase; // step that the chain goes to after it; -1: the next
    char interface_chain; // its machine works only while this chain
    char interface_phase; // is at this step
    char pad76[0x2];
    float cam_start_time;
    float cam_end_time;
    float cam_blend_in_time;
    float cam_blend_out_time;
    float unused88;
    float timer;
    float close_time; // what is left of it
    float door_close_delay; // how long a door waits before it closes
    float trigger_sock_pos; // from this place on it on
    float start_wait; // waits for so long before it starts
    GameObject_s *user; // who works at it
    float wait_time;
    OBSTACLEOBJ objects[1];
};

// The one behind it: each has its own size. guess: the name
#define NEXT_OBSTACLE(p) ((OBSTACLE_s *)((char *)(p) + (p)->size))
// guess: the names of these two
#define LOCATOR_COUNT 16 // the joints of a model where something can be held or shown
#define SHADOW_POINTS LOCATOR_COUNT

// what only a character that fights has: its moves, its weapon, its orders
struct PLAYERPACKET_s {
    SHADOWPOINT_s shadow_points[SHADOW_POINTS];
    COINCOUNT coins;
    SOCKANGLES sock_angles;
    WEAPONPLACE_s weapon_place;
    NUMTX locators[LOCATOR_COUNT];
    NUMTX twist_mtx;
    NUVEC weapon_shake;
    union { NUVEC screen_pos; struct { float screen_x; float screen_y; float screen_z; }; };
    NUVEC jump_from; // for a jump to a fixed place: where it starts
    NUVEC jump_to; // and where it ends
    NUVEC glow_pos;
    NUVEC last_safe_pos;
    GAMEPAD_s *controller;
    force_s *force_object;
    SOCKPOSITION *saved_sock;
    struct TELEPORT *teleport;
    struct ZIPUP *zip;
    NUMTX *throw_mtx;
    NUHSPECIAL throw_gobj;
    force_s *force_opponent;
    struct PART_s *near_part; // a flying part that it could ward off
    struct PART_s *blocked_part; // the one that it is warding off
    PART_s *part;
    GameObject_s *freeze_target;
    GameObject_s *force_lightning_target;
    STREAKPAIR_s streak[4];
    GameObject_s *opponent;
    GameObject_s *blocked_attacker;
    GameObject_s *attacker;
    struct bolt_s *incoming_bolt; // a shot that it could ward off
    struct bolt_s *blocked_bolt; // the shot that it is warding off
    OBSTACLE_s *obstacle;
    force_s *throw_force;
    force_s *force_near; // the Force object that it could use now
    force_s *throw_near; // the same for a throw
    GameObject_s *throw_target;
    void *glow_object;
    void *next_glow_object;
    float release_time; // the Force holds on to its object for so long after the button is let go
    float shield_size; // 0 to 1
    float shield_hit_time;
    float thingy_size; // 0 to 1: scale of the model at thingy_locator
    float weapon_time; // what is left of drawing the weapon or putting it away
    float weapon_out_amount; // 0 to 1
    float streak_radius;
    float unused6_bc;
    float turn_time;
    float combo_wait; // after a stroke: how long the next one may still be asked for
    float combo_turn_time;
    float combo_turn_duration;
    char pad6D0[0x4];
    float shoot_time;
    float reload_time; // until the next shot
    float land_time; // what is left of a hard landing
    float allow_jump_time; // it may still jump for so long after it has left the ground
    float jump_wait; // until the next jump is allowed
    float zip_jump_speed;
    float block_time;
    float flash_time; // blinks for so long, after a change of player
    float hover_time;
    float hover_wait; // until the next gliding is allowed
    float hover_ai_time; // how long a Geonosian in the air has been too slow for it
    float speed_scale; // 0 to 1: part of the rail's speed that it takes
    float shade;
    float glare;
    float context_time; // that it has been in the context, or that is left of it
    float context_duration; // length of the animation of this context
    float unused714;
    float unused718;
    float catch_up; // share of extra speed for the one who is behind the other player on a rail
    float jump_end_time;
    float walk_blend_time;
    float sock_speed; // speed of the rail that it rides on
    float boost; // factor of the speed; goes back to 1
    float hover_height;
    float freeze_hold;
    float glow_time;
    float glow_goal; // what glow_time moves to
    float glow_wait;
    float glow_size;
    float deadly_time; // how long it has been above deadly ground
    float transfer_time; // until the next change of character is allowed
    float obstacle_wait; // a droid that speaks: it has just said that there is no machine here, and walks slowly
    float force_volume; // 0 to 1, of the hum of the Force
    float floor_distance;
    float toggle_time; // until the next character when the button is held
    float jump_time;
    float jump_base; // its lower edge when the second jump began
    float offscreen_time; // how long it has been pushed back into the picture
    float boost_time;
    float fall_time; // how long it has been falling
    float chatter_time; // until it says something again
    float deadly_height; // height that it keeps there; NO_GROUND: none
    float kill_time; // how long it has been dying
    float glow_hold; // stays bright for so long
    unsigned short combo_turn_yaw;
    unsigned short turn_heading;
    short force_heading;
    short stick_heading;
    unsigned short zip_turn;
    short block_anim;
    short combo_anim;
    short combo_first_anim;
    short shoot_anim;
    short walk_anim;
    short jump_anim;
    short land_anim;
    short throw_anim;
    short context_animation;
    short glow_type; // OBJ_*
    short twist_roll;
    short twist_pitch;
    short twist_yaw;
    union {
        int flags;
        struct {
            unsigned char boost_sfx : 1;
            unsigned char has_ground : 1;
            unsigned char combo_over : 1; // PACKETF_COMBO_ENDED
            unsigned char sliding : 1;
            unsigned char fire_rocket : 1;
            unsigned char passive : 1;
            unsigned char combo_in_time : 1; // the button was not pressed too early in this stroke
            unsigned char : 1;
            unsigned char start_pos;
        };
        struct {
            char pad7A8[2];
            unsigned char glow_kind;
            unsigned char next_glow_kind;
        };
    };
    unsigned char weapon_out;
    unsigned char combo_ended;
    unsigned char combo_waiting; // a stroke is over, and the next may still come
    unsigned char unused7_af;
    unsigned char combo_can_end; // the animation has come to where it may be left
    unsigned char combo_turned;
    unsigned char has_shot;
    unsigned char block_stage;
    unsigned char shot_kind;
    unsigned char jump_count;
    unsigned char jump_type; // JUMPTYPE_*
    unsigned char jump_turned; // the jump out of a combo is a backflip
    unsigned char shadow_point; // whose turn it is: one of shadow_points is looked at each frame
    unsigned char block_ended;
    unsigned char deflecting;
    unsigned char jump_held;
    unsigned char stick_moved;
    unsigned char shot_side;
    unsigned char second_shot; // the second shot of this animation has been fired
    unsigned char combo_hit;
    unsigned char combo_queued; // the button was pressed during the stroke
    unsigned char teleport_dir;
    unsigned char teleport_phase; // 1: it goes in, 2: it is on the way, 3: it comes out
    unsigned char hover_phase; // HOVERPHASE_
    unsigned char weapon_moving; // 1: out, 2: in
    unsigned char combo_past_hit; // the moment of the hit in the animation is over
    unsigned char second_jump;
    unsigned char i_tube; // index in WORLD->tubes; 255: none
    unsigned char sabre_flags;
    unsigned char hit_damage;
    unsigned char has_hit;
    unsigned char throws_part;
    unsigned char jump_flip; // which of the three animations of a hop, 0: none
    // what kills it slowly: 1: a depth, 2: it sinks into lava, 3: a kind of layer that kills at touch; 0: nothing
    unsigned char kill_state;
    unsigned char shield_hit_points;
    unsigned char hearts;
    unsigned char falling;
    char pad7D1[0x1];
    unsigned char highlighting;
    unsigned char context_phase;
    unsigned char gun_side; // which wing of the star fighter shoots next
    unsigned char hit_side; // HITSIDE_: from where the hit came
    unsigned char was_drawn; // whether the picture before had it
    char context; // CONTEXT_*: what it is doing (CInfo has the flags of each)
    char action;
    char slam_debris; // effect of a slam: by the colour of the blade
    char combo_stage;
    char combo_set;
    char tag_member; // index in Player of whom it could change with (on the map: in Obj); -1: none
    char move_kind; // PLAYTYPE_*
    char wanted_move_kind; // or -1
    char ter_type; // what ShadowInfo says of the ground below: a SURFACE_* or a number behind them; 0: no ground
    char blade_colour[4];
    int force_seen[12];
    float *force_seen_time;
    int light; // moving light of the blade, from rtlDynamicAlloc
    float speed_before;
    float speed_after;
    float rattle_time;
    float ripple_sfx_time;
};

// a character in the level: what gameapi knows of it, and behind that what the game adds
struct GameObject_s {
    APIOBJECT_s api;
    AIPACKET_s ai;
    RTLDATA lights; // the lights on it
    NUVEC ambient;
    NUVEC light_colour[3];
    NUVEC light_dir[3];
    SOCKPOSITION sock; // where it is on the rail of the level
    TERIMPACTDATA contact; // the last thing that it touched
    char pad634[0x4];
    uint64 spared; // a bit for each that it doesn't take for an opponent. guess: the name
    union { // what the script sends it to, by goal_kind
        OBSTACLE_s *goal_object;
        struct pickup_s *goal_pickup; // guess: the name
    };
    int goal_kind; // GOAL_
    unsigned char goal_node; // node of the path next to it when the way was looked for
    char pad649[0x3];
    AIPATHINFO_s goal_place; // where it is on the paths
    NUVEC aim_pos; // where the script lets it shoot
    NUVEC last_aim_pos; // the same a frame before, to lead the target
    SPLINEPOS_s spline_position;
    PLAYERPACKET_s ownpacket;
    PLAYERPACKET_s *packet; // its own, or that of the other half
    GameObject_s *shoot_target;
    void (*killed_callback)(GameObject_s *object);
    NUVEC *face_pos; // it turns to this place while it stands; 0: none
    GameObject_s *alerted_by; // whom it has noticed, or a friend has for it
    float alert_time; // until it forgets them
    float speed_factor; // for use_current_speed
    float defend_time; // keeps its guard up for so long after a hit
    float jump_dist; // distance to the end of a jump a frame before: it jumps when that grows
    float run_speed;
    float walk_speed;
    float sock_x; // place across the rail, asked for by the script
    float sock_y; // and above it
    float hidden_time; // how long ray_blocked has stayed the same; then it counts as hidden
    unsigned int was_hit : 1;
    unsigned int unusedEF8_33 : 1;
    unsigned int defensive : 1; // wards off when it is hit
    unsigned int keep_weapon_out : 1;
    unsigned int wants_weapon : 1; // for this frame
    unsigned int button_mash : 1; // attacks again and again
    unsigned int can_hit_force_objects : 1;
    unsigned int shoot_opponents : 1;
    unsigned int can_attack : 1; // what the script allows
    unsigned int attacks : 1; // whether it does in this frame
    unsigned int last_hit_count : 2; // frames for which last_hit, what its shot has hit, still counts
    unsigned int noticed : 1; // others may hear it
    unsigned int second_jump : 1;
    unsigned int jumping : 1;
    unsigned int backwards : 1; // goes along the rail backwards
    unsigned int : 1;
    unsigned int update_sock_pos : 1; // whether its place on the rail follows from where it is
    unsigned int has_aim : 1; // aim_pos is set for this frame
    unsigned int new_aim : 1; // aim_pos belongs to another target: nothing to lead by
    unsigned int lead_aim : 1; // shoots to where the target will be
    unsigned int use_current_speed : 1; // its speed is that of the rail, times speed_factor
    unsigned int immune_to_terrain : 1; // deadly ground doesn't kill it
    unsigned int respawnable : 1;
    unsigned int respawn_at_origin : 1; // else where it died
    unsigned int clip_to_room : 1; // drawn only where its room is seen
    unsigned int update_room : 1; // room follows it; else the script has set it
    unsigned int fights_players_only : 1; // guess: the name
    unsigned int not_taggable : 1;
    unsigned int cannot_drop_in : 1;
    unsigned int boss : 1;
    unsigned int can_shoot_obstructions : 1;
    union {
        unsigned int flags; // evidence: it stands at 0xF14, which is no multiple of 8
        struct {
            unsigned int use_weapon : 1;
            unsigned int prefers_players : 1; // attacks players first
            unsigned int no_gravity : 1;
            unsigned int ignore_shove : 1;
            unsigned int cannot_be_seen : 1; // by the other side
            unsigned int keep_shooting : 1;
            unsigned int bolts_dont_get_deflected_back : 1;
            unsigned int dont_move : 1;
            unsigned int cant_die : 1;
            unsigned int dont_set_stopped : 1;
            unsigned int toggle_failed : 1; // no character of free play can go on here
            unsigned int new_lights : 1;
            unsigned int deflect_players_part : 1; // throws back what a player has thrown
            unsigned int variant : 1;
            unsigned int catching_up : 1; // a helper far from its player: moves at catchup_speed
            unsigned int take_damage : 1;
            unsigned int take_hit_anim : 1; // shows when it is hit
            unsigned int slams : 1; // ends this jump with a slam
            unsigned int walk_backwards : 1;
            unsigned int head_limited : 1; // the head can't turn as far as its target
            unsigned int pod : 1;
            unsigned int pod_damaged : 1;
            unsigned int has_shadow_mtx : 1; // shadow_mtx is right for this frame
            unsigned int seen_on_screen : 1;
            unsigned int ray_blocked : 1; // something stands between it and the camera
            unsigned int hidden : 1;
            unsigned int dropped_in : 1;
            unsigned int invulnerable : 1;
            unsigned int : 4;
            int toggle_blocked_flags; // guess: the name: ai.blocked_flags when the search for another character began
        };
    };
    float jump_arc; // how high a jump to a fixed place goes, as a factor
    float offscreen_time;
    AILOCATOR_s *escape_locator; // where it jumps to from what kills
    NUVEC wanted_velocity; // velocity goes towards it
    NUVEC ground_normal;
    NUVEC facing;
    NUJOINTANIM joints[3];
    NUVEC *head_target;
    NUVEC head_target_position;
    float head_target_time;
    float head_target_wait;
    float min_y; // lower edge of the model at its usual size
    float max_y; // upper edge
    float bottom; // the lower edge now
    float top; // the upper edge now
    float size; // 1, and down to 0 while it dies
    float radius;
    float invulnerable_time;
    float height_scale;
    float death_time;
    float death_duration;
    float respawn_time;
    float reflect_height; // of the mirror; NO_GROUND: none
    float hit_time;
    float camera_distance;
    float camera_distance_sqr;
    float shadow_strength;
    float shadow_size;
    float gravity_height; // height that it hovers at; FLT_MAX: that of its kind
    unsigned int script_flags; // SCRIPTF_*
    unsigned int layers;
    // the terrain writes them: whether the last thing it touched was ground, and whether any was (terrain.c,
    // TerrainImpact)
    union {
        short both_ground_flags;
        unsigned char ground_flags[2];
    };
    unsigned short heading; // turns towards wanted_heading
    unsigned short wanted_heading;
    unsigned short shadow_pitch;
    unsigned short shadow_roll;
    unsigned short ground_pitch;
    unsigned short ground_roll;
    unsigned short shadow_locators;
    short character_id; // a number of GameCData
    short first_character; // with whom the helper began to look for one that can go on
    short room;
    short ground_platform; // the platform below, when the terrain itself gives none
    unsigned char in_contact; // touches the terrain
    unsigned char frames;
    unsigned char rotation_mode; // ROTATION_*
    unsigned char reflect_axis; // 0: no mirror
    unsigned char reflected; // a mirror image was made for this frame
    unsigned char last_hit; // the index of the character that its shot hit last, or NO_LAST_HIT
    unsigned char sets; // a bit for each group of creatures of the scripts
    unsigned char joint_count;
    unsigned char max_hit_points;
    char hit_points;
    char unused105_e;
    char collision_locator;
    char head_target_priority; // a target with less doesn't take its place
    unsigned char first_way; // the way that was blocked when the helper began to look
    char link_move;
    char link_phase;
    float link_wait; // until the next step of link_phase
    short grass_plat; // platform of the grass that it stands in; -1: none
    char pad106A[0x2];
};

// a tube: a round place that lifts whoever steps in, out of the text of the level
typedef struct TUBE {
    char name[16];
    float x;
    float z;
    float bottom;
    float top;
    float radius_squared;
    float speed;
    force_s *trigger_force;
    unsigned char active;
    char trigger_chain; // works only while this chain of obstacles; -1: always
    char trigger_phase; // is at this step
} TUBE;

// a way out of a level; the name is the one in the Mac demo
typedef struct DOOR_s {
    char name[0x40]; // of its spline
    char cam_spline_name[0x20]; // cam_spline, when it is not in this level
    NUGSPLINE *spline; // its corners
    NUVEC centre;
    float radius;
    NUVEC normal; // of the way through
    short level; // where it leads
    char next_sock; // rail on which the next level begins; -1: as it says itself
    unsigned char flags; // DOORF_*
    char cut_scene;
    char area; // of the level
    char episode;
    char pad87[0x1];
    NUGSPLINE *cam_spline;
    float cam_wait; // until the camera moves
    float cam_blend_time;
} DOOR_s;

// the turrets of a level; the names of the two types are the ones in the Mac demo, those of the members are the words
// of its text
typedef struct TURRET_s {
    char pad0[0x8];
    char name[16];
    NUHSPECIAL special;
    int xrot;
    int max_x_rot;
    int min_x_rot;
    int yrot;
    int max_y_rot;
    int min_y_rot;
    int disabled_rot_x; // where it points when it is broken
    int disabled_rot_y;
    NUVEC fire_offset[2]; // the second one is of the second barrel
    float fire_time; // until the next shot
    float fire_interval;
    float view_range;
    float fire_range;
    short plat_id;
    unsigned short flags; // TURRETF_*
    unsigned short start_flags; // flags at the beginning
    char group;
    unsigned char hit_points;
    unsigned char start_hit_points; // for a new start
    unsigned char bolt_type;
    short sfx_fire;
} TURRET_s;

// all turrets of a level
typedef struct TURRETSYS_s {
    int count;
    TURRET_s turrets[32];
    void *scene;
} TURRETSYS_s;

// the camera of the game; the name is the one in the Mac demo
typedef struct GameCamera {
    NUMTX twist_mtx;
    NUMTX mtx;
    SOCKPOSITION sock;
    NUVEC right;
    NUVEC up;
    NUVEC forward;
    NUVEC pos;
    NUVEC blend_from; // where it was at the beginning of the blend
    NUVEC goal; // where it wants to be
    NUVEC at; // what it looks at
    NUVEC shake; // follows shake_target, and that shake_goal
    NUVEC shake_seek;
    NUVEC shake_target;
    float judder_time; // the time that is left
    float judder_duration;
    float blend_time; // of the way from the last mode
    float blend_duration;
    float blend_wait; // until that begins
    float shake_size;
    float shake_goal; // what shake_size moves to
    float shake_time;
    float shake_speed;
    float seek_move; // the words of the level: cam_pos_seek, cam_ang_seek
    float seek_turn; // how fast it turns; goes slowly to the level's value
    int xrot;
    int yrot;
    int zrot;
    unsigned short blend_xrot;
    unsigned short goal_xrot;
    unsigned short blend_yrot;
    unsigned short goal_yrot;
    unsigned short blend_zrot;
    unsigned short goal_zrot;
    char mode;
    char last_mode;
    unsigned char judder_up; // the first shake goes up
    unsigned char judder_kind; // round which axis it shakes: 0 x, 1 y, 2 z
    char blend_mode; // last_mode at the beginning of the blend
} GameCamera;

// guess: the names of the three
#define MAX_PLAYERS 8
#define MAX_GAMEPADS 64
#define MAX_GAMEOBJECTS 64

// guess: the names: GameObject_s.rotation_mode: in which order its matrix turns it
enum {
    ROTATION_XYZ,
    ROTATION_YXZ,
    ROTATION_YZX,
    ROTATION_ZXY,
    ROTATION_TWIST, // twist_mtx of its packet
    ROTATION_TWIST_ONLY, // the same, which has the place too
};

// guess: the names: what ObjHitObj returns
enum {
    OBJHIT_NONE,
    OBJHIT_HURT,
    OBJHIT_KILLED,
};

#endif
