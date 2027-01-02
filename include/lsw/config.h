#ifndef LSW_CONFIG_H
#define LSW_CONFIG_H

// a word of a script and the function that takes what follows it; flags: 1 a whole number, 2 a number, 4 the text
typedef struct {
    char *name;
    void (*function)(int number, float value);
    int flags;
} CONFIGCOMMAND_s;

#endif
