#ifndef LSW_GAME_OBJ_H
#define LSW_GAME_OBJ_H

#define SURFACE_WATER 12 // who walks in it makes ripples
#define SURFACE_WATER2 13
#define SURFACE_RAIN 24 // the rain makes ripples on it
#define LAYER_WATER 1
#define SURFACE_COUNT 30 // kinds of ground. guess: the name
#define LAYER_COUNT 7
// guess: the names: why a player loses coins, the parameter how of LoseCoins
#define LOSS_KILLED 1 // 2000 of them
#define LOSS_FELL 2 // 1000
// guess: the bit of a character that a player leads
#define IS_PLAYER(p) ((p)->api.is_player)

#endif
