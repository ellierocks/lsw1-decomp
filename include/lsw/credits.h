#ifndef LSW_CREDITS_H
#define LSW_CREDITS_H

typedef struct CreditEntry CreditEntry;

// guess: the names: CreditEntry.kind, the number at the beginning of a line of the text
enum {
    CREDIT_TITLE,   // what somebody did, above the names
    CREDIT_HEADING, // larger, for a whole group
    CREDIT_LEFT,    // left of the middle; CREDIT_RIGHT stands in the same line
    CREDIT_RIGHT,
    CREDIT_CENTRE
};

// a line of the credits
struct CreditEntry {
    char *text;
    float x;
    float y;
    float size;
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char align;
    char kind; // CREDIT_*
};

#endif
