#ifndef LSW_LEVELS_H
#define LSW_LEVELS_H

#include "lsw/nu2compiler.h"
#include "lsw/nu2types.h"
#include "lsw/nugscntypes.h"
#include "lsw/ai.h"
#include "lsw/gameobject.h"

/* What the levels' own functions use. guess: the names of the types that say something. */
// a point of a spline by its number: ptsize is the distance between two
// guess: name: ours
#define POINT(line, number) ((NUVEC *)((char *)(line)->pts + (line)->ptsize * (number)))

// guess: where shots come from and where they go
typedef struct {
    short unused0;
    short place_count;
    AILOCATOR_s *places[32];
    void *goals[32];
    float time; // since the last animal
    short next_wildlife; // index in gungan_a_wildlife
    char pad10A[0x2];
} GUNGAN_A;

// a floor of coloured tiles
typedef struct {
    AIAREA_s *area;
    NUHSPECIAL dot_off[16];
    NUHSPECIAL dot_flash[16];
    NUHSPECIAL dot_select[16];
    NUHSPECIAL dot_on[16];
    OBSTACLE_s *disco_off;
    OBSTACLE_s *disco_on;
    char tile_state[0x10];
    char count;
    char state;
    char lit[2]; // the tiles that are lit
    float time;
    AIMESSAGE_s *next_message;
    AIMESSAGE_s *complete_message;
} KAMINO_DISCO;

#define JEDIB_JANGO 7
#define JEDIB_WANTED 6

// a fighter of the arena: where it waits, and the character that it is once it is needed
typedef struct JEDI_B_OBJ_s {
    NUVEC pos;
    int yaw;
    int type;
    GameObject_s *creature;
    struct JEDI_B_OBJ_s *partner; // guess: the one it stands beside
    AILOCATOR_s locator;
    int layers;
    unsigned int killed : 1;
    unsigned int follower : 1; // comes with another one
    unsigned int variant : 1;
    unsigned int wanted : 1; // its kind is in wanted_types
    unsigned int called : 1;
} JEDI_B_OBJ_s;

// the battle in the arena of Geonosis
typedef struct {
    JEDI_B_OBJ_s objects[256];
    JEDI_B_OBJ_s enemies[8]; // those that stand in the arena; killed is only set to 0 here
    short object_count;
    short enemy_count;
    short phase;
    short phase_state;
    float phase_time;
    unsigned long seed; // the seed of the random numbers
    NUHSPECIAL pillars[3][4];
    GameObject_s *jedi[3];
    AIMESSAGE_s *phase_message;
    AIMESSAGE_s *complete_message;
    AIMESSAGE_s *left_message;
    AIMESSAGE_s *restrain_message[3];
    short wanted_types[JEDIB_WANTED];
    char killed[8];
    GameObject_s *boss;
    float call_time;
    uint64 player_mask;
    unsigned int luminara_came : 1; // guess: the names of these two
    unsigned int shaakti_came : 1;
} JEDI_B;

// a laser beam that goes on and off
typedef struct {
    char *name;
    float on_time;
    float off_time;
    float timer;
    unsigned short on;
    unsigned short disabled; // stays off
} PULSE_s;

// the control room on Mustafar, whose roof comes down in three steps
typedef struct {
    AIMESSAGE_s *control_room_message;
    float time; // what is left
    short stage; // 0: not begun; then the number of the piece of the ceiling that comes down next, up to 3
    short time_added; // shown in the picture for a moment
    int unused_c;
    force_s *props[4];
    AILOCATOR_s *big_jump;
    int was_reset;
} VADER_A;

// the guests of the diner
typedef struct {
    void *areas[5];
    void *paths[5];
    AILOCATOR_s *locators[5][2];
    short area;
    short character_count;
    short table_count;
    short counter_count;
    float create_time;
    GameObject_s *dexter;
    GameObject_s *waitress;
    GameObject_s *customer;
    AIMESSAGE_s *area_message;
    AIMESSAGE_s *serving_message;
    void *counters[2][4]; // the places CounterA_ and CounterB_
    AILOCATOR_s *tables[8];
} MAP_AI;

#define CONVEYOR_STOPS 1 // runs on to FactoryBConveyorStopFrame
#define CONVEYOR_STOPPED 2
#define SFXLOCK(number) (1U << (number)) // guess: the name

#endif
