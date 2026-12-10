#pragma once
#include "entity.h"
#include "map.h"
#include <stdbool.h>

typedef struct gamestate{
    Player *p;
    Cell **map;
    int number_of_monsters;
    int level;
    int attempts;
    const char *state;
} GameState;

void player_movement(Player*, int, Cell**);

/*
    Terminal configuration

    These are here because even though they are defined in main.c,
    they are called in engine.c and thus engine.c needs to see them 
*/
void reset_terminal();
void configure_terminal();
void signal_handler(int signum);

//Input reading
int read_key(char*, int);
int read_input();

void GameRunning(volatile bool *run);

bool is_monster_close(GameState *CurrentGame, int row, int col);

void render(GameState*);