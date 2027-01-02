#ifndef LSW_AI_H
#define LSW_AI_H

#include "lsw/nu2compiler.h"
#include "lsw/nu2types.h"
#include "lsw/nugscntypes.h"
#include "lsw/nulisttypes.h"

struct APIOBJECT_s;

/* scripts */
typedef int AISCRIPTCONDITIONINIT(void *system, char *text);

// a word of the scripts that asks something, and the function that answers
typedef struct AISCRIPTCONDITIONDEF_s {
    char *name;
    void *call; // a Condition_ function
    AISCRIPTCONDITIONINIT *init; // turns the condition's parameter into a number once, when the script is loaded
} AISCRIPTCONDITIONDEF_s;

// a state of a script: what is done in it, and the conditions that lead to another one
typedef struct aistate_s {
    void *next;
    void *previous;
    NULISTHDR conditions;
    NULISTHDR actions;
    char *name;
    NULISTHDR references;
} aistate_s;

// guess: the names of this structure and of its members: one test of a state's CONDITIONS
typedef struct AISCRIPTCONDITION_s {
    void *next;
    void *previous;
    float number;
    char compare; // COMPARE_*
    char param; // which one, if is_param
    unsigned short with_next : 1; // "and"
    unsigned short is_param : 1; // the number is one of the script's parameters
    char *text;
    int value;
    AISCRIPTCONDITIONDEF_s *type;
    char *to_name; // the state after "goto"
    aistate_s *to;
} AISCRIPTCONDITION_s;

// guess: the name of the structure
typedef struct AISCRIPTPARAM_s {
    char *name;
    float value;
} AISCRIPTPARAM_s;

// a script as the text file gives it; an AISCRIPTPROCESS_s runs it
typedef struct aiscript_s {
    void *next;
    void *previous;
    char *name;
    int unusedC;
    NULISTHDR states;
    AISCRIPTPARAM_s params[4];
    aistate_s *base; // the state "Base", where the script starts
    int flags;
    NULISTHDR references;
} aiscript_s;

// guess: the names of this structure and of its members: another script that this one goes to and comes back from
typedef struct airefscript_s {
    void *next;
    void *previous;
    char *name;
    aiscript_s *script;
    char *state_name;
    aistate_s *state;
    unsigned int global : 1; // "Source" is "Global"
    unsigned int level : 1; // "Source" is "Level"
    NULISTHDR conditions;
} airefscript_s;

// a script that runs
typedef struct AISCRIPTPROCESS_s {
    aiscript_s *first; // the script it began with
    aiscript_s *script;
    aistate_s *state;
    void *action; // an AISCRIPTACTION_s
    aistate_s *next; // the state to go to
    float params[4];
    float timer; // seconds, for the condition Timer and the action ResetTimer
    airefscript_s *references[4]; // the scripts that it is in now
    int reference_count; // scripts that it has gone into; at most four
    unsigned int fresh : 1; // the action has not begun yet
    float action_timer; // the time that an action still takes
    // evidence: the action SetInterrupt fills them from the script's words priority, id, time and state;
    // AIScriptProcess counts the
    // time down and then goes to the state
    unsigned char interrupt_priority; // another interruption needs at least this
    unsigned char interrupt_id;
    float interrupt_time; // what is left of it
    aistate_s *interrupt_state;
} AISCRIPTPROCESS_s;

/* paths */
// guess: the names of this structure and of its members: one of the ways along a path
typedef struct AIPATHWAY_s {
    char *name;
    unsigned char *places; // where each node stands in the table
    unsigned char *nodes; // guess: the other way round: which node stands at each place. Nothing reads it
    unsigned char *exits; // the nodes where the way ends
    unsigned char node_count;
    unsigned char exit_count;
    char pad12[2];
    unsigned char **table; // the connection to take from one node to another
    uint64 characters; // a bit for each kind of character that may take it
    uint64 unused20; // the same bits; nothing reads them
} AIPATHWAY_s;

// Bits of AIPATHCNX_s.flags. Those with a word of the scripts have its name (ParseAIPathCnxFlag)
#define CNXFLAG_JUMP 1
#define CNXFLAG_DBLJUMP 2
#define CNXFLAG_R2D2GLIDE 4
#define CNXFLAG_ZIPUP 8
#define CNXFLAG_USEHATCH 0x10
#define CNXFLAG_JARJARJUMP 0x20
#define CNXFLAG_HOVERTUBE 0x40
#define CNXFLAG_FORGOODIES 0x80
#define CNXFLAG_FORBADDIES 0x100
#define CNXFLAG_NO_LANDING_TEST 0x200 // guess: the name: it is not tested whether somebody stands at the other end
#define CNXFLAG_JUMP_NOW 0x400
#define CNXFLAG_DONT_JUMP_NOW 0x800
#define CNXFLAG_BIGJUMP 0x1000
#define CNXFLAG_TOO_LONG 0x8000000 // guess: the names of these three: longer than max_length
#define CNXFLAG_HIDDEN 0x10000000 // the object of a node is not visible
#define CNXFLAG_OBSTACLE 0x20000000
#define CNXFLAG_NO_ENTRY 0x40000000 // a character may stay on it, but none sets out in this direction
#define CNXFLAG_BLOCK 0x80000000
#define CNXFLAGS_CLOSED (CNXFLAG_BLOCK | CNXFLAG_HIDDEN | CNXFLAG_TOO_LONG)

// what joins two nodes of a path
typedef struct AIPATHCNX_s {
    unsigned char ends[2]; // the nodes at the two ends
    char pad2[2];
    int flags[2]; // CNXFLAG_*, for the way from each of the two ends
    int start_flags[2]; // flags at the beginning
    short yaw;
    unsigned short ways; // a bit for each way that uses it
    float route_length; // what it counts in the search for the shortest way
    float length;
    char pad20;
    char open; // an obstacle: the way is free
    char pad22[2];
    float max_length; // 0 for none
} AIPATHCNX_s;

#define NODEFLAG_MOVES 2 // characters wait until it is near

// a node of a path: a place to go to, with the connections that meet there
typedef struct AIPATHNODE_s {
    char *name;
    NUVEC position;
    float radius;
    float radius_squared;
    float low; // between which heights it is
    float low_offset; // low and high above position, for nodes that move
    float high;
    float high_offset; // see low_offset
    unsigned char connection_count;
    unsigned char unused29; // these two come from the file, and nothing reads them
    unsigned char has_special; // guess: the name. The GameCube version sets it for a node that has an object
    unsigned char flags; // NODEFLAG_*
    // the connection of the path of the level that begins here, if flags has NODEFLAG_TO_LEVEL_PATH
    unsigned short level_connection;
    unsigned char last_to[2]; // the last two distances asked for
    AIPATHCNX_s **connections;
    float last_distance[2];
    NUHSPECIAL special; // what the node moves with
    NUVEC special_offset; // from the object that carries it
    unsigned short ways; // a bit for each way
    unsigned short way_junctions; // those that one may leave or enter here
} AIPATHNODE_s;

// what a character walks along
typedef struct AIPATH_s {
    char name[0x10];
    unsigned char node_count;
    unsigned char flags;
    unsigned short connection_count;
    unsigned char way_count;
    char pad15[3];
    unsigned char moved[0x20]; // a bit for each node
    unsigned char last_reached[0x20]; // reached, one frame ago
    unsigned char reached[0x20]; // a bit for each node that somebody could get to in this frame
    AIPATHNODE_s *nodes;
    AIPATHCNX_s *connections;
    unsigned char **table; // the connection to take from one node to another
    AIPATHWAY_s *ways;
} AIPATH_s;

// guess: the name of the structure
typedef struct AIPATHSYS_s {
    unsigned char count;
    char pad1[3];
    AIPATH_s **all;
    AIPATH_s *path; // the one that characters without a path of their own take
} AIPATHSYS_s;

// a place on a path
typedef struct AIPATHINFO_s {
    AIPATH_s *path;
    AIPATHCNX_s *connection;
    unsigned char end; // the end of the connection that lies behind
    char unused9;
    short unused_a; // no array: a function with a copy of the structure has no check of the stack on the Xbox
    unsigned short node;
    unsigned short on_path : 1;
    unsigned short was_on_path : 1; // the same a frame before
    unsigned short way_chosen : 1; // for this connection
    unsigned short narrow : 1; // the path is hardly wider than who walks on it
    unsigned short : 12;
    float along; // the part of the connection up to here
    float across; // to its side
} AIPATHINFO_s;

/* places of a level */
// a place with a name, and the way that one looks there
typedef struct AILOCATOR_s {
    char name[0x10];
    NUVEC position;
    int yaw;
    AIPATHINFO_s place;
    int yaw_offset; // from the direction of its connection, for one on a path that moves
} AILOCATOR_s;

// a box with a name; each frame notes who is in it
typedef struct AIAREA_s {
    char name[0x10];
    NUVEC position;
    NUVEC size;
    short yaw;
    unsigned char flags; // AIAREAFLAG_*
    char pad2B[5];
    uint64 inside; // a bit for each object
} AIAREA_s;

// AIANTINODE_s.shape. guess: the names
enum {
    ANTINODE_CIRCLE,
    ANTINODE_ELLIPSE,
    ANTINODE_RECTANGLE
};

// something that the characters keep away from
typedef struct AIANTINODE_s {
    NUVEC position;
    float radius;
    float low;
    float low_offset; // low and high above position, for those that move
    float high;
    float high_offset; // see low_offset
    NUHSPECIAL special; // what it moves with
    NUVEC special_offset; // from the object that carries it
    int yaw;
    int yaw_offset; // from the object that carries it
    float half_width; // of an ellipse or a rectangle
    float half_depth;
    unsigned char used;
    unsigned char flags; // ANTINODEFLAG_*
    unsigned char shape; // ANTINODE_*
    unsigned char has_special;
} AIANTINODE_s;

// AICREATURE_s.activation. guess: the names
enum {
    AIACTIVATE_AT_ONCE = 0,
    AIACTIVATE_IN_AREA, // when the player is in activate_area
    AIACTIVATE_BY_SCRIPT
};

// AIPACKET_s.spawn_state. guess: the names
enum {
    AISPAWN_NOT_YET = 0,
    AISPAWN_WAITS, // for spawn_wait
    AISPAWN_THERE,
    AISPAWN_NO_MORE // does not come any more
};

// a character that the level's file puts into the level
typedef struct AICREATURE_s {
    char name[0x10];
    char pad10[0x10];
    char script[0x10];
    NUVEC position;
    int yaw;
    AIPATHINFO_s place;
    int flags; // AICREATUREF_IGNORE_WALL_SPLINES; 2 << i: params[i] counts, and not the one of the script
    char pad5C;
    unsigned char kind;
    unsigned char count; // of a formation; 1 for no formation
    unsigned char columns; // of the formation
    unsigned int members; // a bit for each place in the formation: somebody is there
    float column_gap; // between two of a group side by side
    float row_gap; // between two rows
    float params[4]; // of the script
    AIAREA_s *activate_area; // it comes when the player is in it
    AIAREA_s *area;
    AILOCATOR_s *locator;
    unsigned char activate_difficulty; // it is not there when the game is easier
    char min_respawns; // at the lowest difficulty
    char max_respawns; // at the highest; -1 for ever
    unsigned char activation; // AIACTIVATE_...
    float min_respawn_time; // a new one comes after this time at the least
    float max_respawn_time;
    float member_interval; // between the members of a formation; 0: all at once
    float view_range; // how far it sees
    float hear_distance; // how far it hears
    float max_view_height;
    float min_view_height;
} AICREATURE_s;

/* groups: characters that walk in rows */
// a row of a group, and where it is on its path
typedef struct AIROW_s {
    AIPATHINFO_s place;
    NUVEC position;
    int yaw;
    AIPATHCNX_s *next; // where the row goes on
    unsigned char next_end; // the end of `next` at which the row comes into it: 0 or 1
    unsigned char used;
    char pad2E[2];
    unsigned int turns_left : 1; // at the next node
    unsigned int turning : 1; // the row is turning to walk back
    unsigned int : 30;
} AIROW_s;

// characters that march in rows behind a leader
typedef struct AIGROUP_s {
    struct APIOBJECT_s *leader;
    short turn; // how far a row turns in a frame at most
    unsigned char row_count;
    unsigned char member_count;
    unsigned char columns;
    char pad9[3];
    struct APIOBJECT_s *members[16];
    int alive; // a bit for each member
    unsigned int used : 1;
    unsigned int empty : 1; // nobody is alive
    unsigned int reversed : 1; // it goes from the last row to the first
    unsigned int marching : 1; // its members keep their places
    unsigned int turning : 1;
    unsigned int : 27;
    AIROW_s rows[4];
    float turn_radius; // half the width of a row
    float column_gap; // between two side by side
    float row_gap; // between two rows
    float speed;
} AIGROUP_s;

// guess: the names. What AIPACKET_s.move asks for, in this frame
enum {
    AIMOVE_NONE,
    AIMOVE_TO_TARGET,
    AIMOVE_AWAY, // from the target
    AIMOVE_CIRCLE, // around the target, at target_distance
    AIMOVE_WANDER,
    AIMOVE_TO_ROW, // to its place in a formation; becomes AIMOVE_TO_TARGET
    AIMOVE_KEEP_TARGET, // as AIMOVE_TO_TARGET, but target stays what it was
};

/* what a character itself has: a part of GameObject_s */
// guess: the names of these four groups
enum { // AIPACKET_s.range_centre: what the character stays near
    RANGECENTRE_NONE,
    RANGECENTRE_ORIGIN, // where the level put it
    RANGECENTRE_LOCATOR,
};

// AIACTIONOPTIONS_s.speed; guess: the names, after the words of the scripts (GameAIActionParseSpeed)
enum {
    AISPEED_RUN = 0,
    AISPEED_WALK = 1,
    AISPEED_TIPTOE = 2,
};

#define NO_AICREATURE 0xFF // AIPACKET_s.creature of a character that is not one of the level's creatures
#define NO_WAY 0xFF // AIPACKET_s.way of a character that takes no special way

// guess: the names: what the action of a script keeps while it runs; AIScriptProcess clears it for a new action
typedef struct AIACTIONOPTIONS_s {
    unsigned char speed; // AISPEED_*
    unsigned char rotational; // moves as MovePlayer_ROTATIONAL does
    unsigned char option1; // each action has its own meaning for these two
    unsigned char option2;
} AIACTIONOPTIONS_s;

// what the computer knows about a character of its own
typedef struct AIPACKET_s {
    AISCRIPTPROCESS_s process; // guess: the name
    struct APIOBJECT_s *object; // guess: the name
    struct APIOBJECT_s *nearest_opponent;
    float nearest_opponent_range;
    // the search of this round, which takes several frames; then nearest_opponent takes it over
    struct APIOBJECT_s *next_nearest_opponent;
    float next_nearest_opponent_range;
    struct APIOBJECT_s *opponent; // guess: the name
    float opponent_range; // how far the opponent is
    struct APIOBJECT_s *next_opponent; // likewise
    float next_opponent_range; // the same for the one being looked for in this frame
    uint64 known; // a bit for each character that it has seen
    NUVEC move_position; // where it goes now, to come nearer to target
    float move_position_radius; // so close to the goal is there
    NUVEC next_position; // where it is after this step
    float move_radius; // guess: the name
    short node; // guess: the name
    short animation; // OverrideAnimation: this one is replaced; the number of all animations: each of them
    short to_animation; // by this one
    unsigned char creature; // guess: the name: an index, or NO_AICREATURE
    unsigned char special_move_phase; // of a jump, a tube or an obstacle on the path
    uint64 path_mask; // guess: the name
    AIACTIONOPTIONS_s options;
    union {
        AIPATHNODE_s *goal; // guess: the names of these six
        AILOCATOR_s *goal_locator;
        struct APIOBJECT_s *goal_object;
        NUVEC *goal_position;
        void *goal_trigger;
        struct force_s *goal_force;
    };
    float fire_range;
    float fire_interval; // between two shots
    NUVEC look; // guess: the name
    AIPATHINFO_s place; // guess: the name
    char padD4[4];
    uint64 not_pushed_by; // a bit for each character
    AIGROUP_s *group;
    unsigned char member; // guess: the names of these three: where it stands in the group
    unsigned char column; // place in the formation
    unsigned char row;
    unsigned char next_end; // guess: the name
    AIAREA_s *area; // guess: the name
    AILOCATOR_s *locator; // guess: the name
    NUVEC origin; // guess: the name
    AIPATHINFO_s now; // guess: the name: where the character is
    NUVEC path_position; // the nearest place on the path
    AIPATHNODE_s *to_node; // guess: the name
    float goal_range; // how near it goes to whom it attacks; 0: as its kind
    AIPATHNODE_s *special_move_node; // the one that it jumps or rides to
    AIPATHCNX_s *next; // guess: the name
    float antinode_time; // it goes around an antinode, always to the same side
    AIPATHCNX_s *intersection_from; // the two connections that right_intersection and left_intersection are for
    AIPATHCNX_s *intersection_to;
    NUVEC right_intersection;
    NUVEC left_intersection;
    AILOCATOR_s *respawn_locator;
    unsigned short ways; // guess: the name: a bit for each way that the character may take
    unsigned char way; // guess: the names of these two; an index, or NO_WAY
    unsigned char next_way;
    unsigned char spawn_state; // AISPAWN_...
    char pad15D[3];
    NUVEC target; // guess: the name
    float target_radius; // so close is there
    float target_distance; // how far it is
    AIPATHINFO_s target_place; // guess: the name
    NUVEC *look_at; // 0 for none
    union {
        uint64 all;
        struct {
            unsigned int move : 3; // AIMOVE_*
            unsigned int in_formation : 1;
            unsigned int : 1;
            unsigned int has_right_intersection : 1;
            unsigned int has_left_intersection : 1;
            unsigned int ignore_wall_splines : 1;
            unsigned int : 1;
            unsigned int clockwise : 1; // guess: the name
            unsigned int circling : 1; // goes around its target
            unsigned int opponent_is_threat : 1;
            unsigned int next_opponent_is_threat : 1;
            unsigned int can_be_opponent : 1; // alive, or about to be
            unsigned int draws_attention : 2; // others see it from further away
            unsigned int antinode_turns_positive : 1; // to which side it goes round a place to keep away from
            unsigned int initialised : 1;
            unsigned int requires_los : 1; // attacks only whom it can see
            unsigned int zero_acceleration : 1; // has its speed at once
            unsigned int passes_through : 1; // move_position is not where it stops
            unsigned int no_way : 1; // that leads to target
            unsigned int cannot_use_cnx : 1; // the next connection asks for another character
            unsigned int path_blocked : 1;
            unsigned int dont_jump_now : 1; // it must wait with the jump
            unsigned int formation_commander : 1; // the others of the group follow it
            unsigned int big_jumping : 1;
            unsigned int range_centre : 2; // RANGECENTRE_*
            unsigned int out_of_range : 1; // goes back
            unsigned int before_goal_cnx : 1; // it is not on the connection of its target yet
            unsigned int before_special_move : 1;
            unsigned int in_special_move : 1;
            unsigned int special_move_next : 1; // the next connection asks for one
            unsigned int : 30;
        };
    };
    float max_movement_range; // from range_centre
    int cnx_flags; // CNXFLAG_*: what it can do
    int blocked_flags; // those of the connection that stops it
    unsigned int spawn_count; // how often it has come
    float spawn_wait; // guess: the names of these two: the time until the character comes
    float spline_speed; // what the script asks for
    float off_path_time; // since it was last on its path
    int unused1c4;
} AIPACKET_s;

/* messages: numbers with a name that scripts and the game's code share */
// a number with a name, which scripts and the code of a level tell each other
typedef struct AIMESSAGE_s {
    void *next;
    void *previous;
    char name[0x20];
    float value;
} AIMESSAGE_s;

// all messages of a level
typedef struct AIMESSAGESYS_s {
    int count;
    AIMESSAGE_s *all;
    NULISTHDR unused;
    NULISTHDR used;
} AIMESSAGESYS_s;

/* all that the computer moves in a level */
// what the scripts of a level work with: paths, creatures, places, groups
typedef struct aisys_s {
    char *memory; // its own memory
    char *memory_end;
    int memory_size;
    AIPATHSYS_s *paths;
    int creature_count;
    AICREATURE_s *creatures;
    NULISTHDR scripts;
    int locator_count;
    AILOCATOR_s *locators;
    int area_count;
    AIAREA_s *areas;
    AIGROUP_s groups[16];
    int antinode_count;
    AIANTINODE_s *antinodes;
    unsigned char next_area; // the one to look into, one in a frame
    unsigned char next_enemy; // likewise
    short placed : 1; // the creatures have been placed
    short found_enemy : 1; // in this round over the enemies one was given an opponent, so there is another round
    void *game_data; // guess: the name: what GameAILoad adds
    struct APIOBJECT_s *players[2];
    void *scene;
} aisys_s;

/* what moves the connections of a path while the game runs */
typedef struct AIPATHCNXCONTROLLER_s AIPATHCNXCONTROLLER_s;

typedef struct AIPATHCNXCONTROLSYS_s AIPATHCNXCONTROLSYS_s;

#endif
