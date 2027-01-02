#ifndef LSW_MAIN_H
#define LSW_MAIN_H

typedef struct BGPROCINFO_s BGPROCINFO_s;

// guess: an argument of a request, with its kind in front of it
typedef struct {
    int kind;
    union {
        int number;
        float fraction;
        char *text;
    } value;
} BGPROCARGUMENT_s;

#define BGPROC_MAX_DATA 0x400 // guess: the name

// a request to do something in the background
struct BGPROCINFO_s {
    void (*process)(BGPROCINFO_s *);
    void (*finish)(BGPROCINFO_s *);
    unsigned int running : 1;
    unsigned int unused8_1 : 1; // only set to 0
    int unused_c;
    union {
        char bytes[BGPROC_MAX_DATA];
        BGPROCARGUMENT_s arguments[BGPROC_MAX_DATA / 8];
    } data;
    BGPROCARGUMENT_s *arguments;
    int argument_count;
};

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
// guess: the name. A signal that the animated textures of a level wait for
#define TEXANIM_SIGNAL(number) (1 << (number))
#define FADE_NONE -0.1f // the value of Fade when the picture is clear (guess: the name)
#define LOOK_FOR_PADS()

#endif
