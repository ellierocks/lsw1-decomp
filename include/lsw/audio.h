#ifndef LSW_AUDIO_H
#define LSW_AUDIO_H

/* The sounds and the music (audio.c). guess: the names of the types. */
// guess: the name; how many sounds the game has room for
#define SFX_COUNT 800
// guess: the names. The letters of a sound's name with the 0 at its end, and those that are kept of the name of its
// file
#define SFX_NAME_SIZE 32
#define SFX_FILENAME_LETTERS 48

// a sound effect: 800 of them
typedef struct {
    char *name;
    int id : 15; // guess: the name; the number of its sample, or -1
    unsigned int loop : 1;
    unsigned int in_order : 1; // guess: its group is played in order, not by chance; nothing sets it
    unsigned int global : 1;
    unsigned int disabled : 1;
    unsigned int comment : 1; // a line of the table that does not count
    unsigned int unused4_20 : 1;
    unsigned int loaded : 1; // guess: the name; it was in the table
    int frequency; // guess: the name; 22050
    char priority;
    short unused_e;
    short next; // guess: the name; the next one with the same hash, or -1
    short volume;
    short group; // guess: the name; its place in g_groups, or -1
    short category; // guess: the name; `fcat` in the table
    float pan;
    float pitch_rnd; // how much of the pitch chance changes: 0 to 1
    float volume_rnd; // -1 to 0
    float near_dist; // near and far in the table: 0 to 250
    float far_dist;
    float rumble_small; // how it shakes the pad, as NuSoundAddRumble has it
    int rumble_big;
    float rumble_time;
    float rumble_fade;
    char *file; // the file of its sample
} SOUNDINFO;

// effects of which one is taken at random
typedef struct {
    short first;
    short count;
    short next; // for the sounds that play in order
    short unused6;
} SOUNDGROUP;

// codegen: some callers were compiled with a prototype that returns nothing; with the int their registers differ
#define PLAY_SFX(name, position) ((void (*)(char *, NUVEC *))PlaySfx)(name, position) // guess: the name
// codegen: some callers were compiled with a prototype that returns nothing; with the int their registers differ
#define PLAY_SFX_BY_ID(sfx, position) ((void (*)(int, NUVEC *))PlaySfxById)(sfx, position) // guess: the name

#endif
