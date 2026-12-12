#pragma once
#include "entity.h"
#include "map.h"
#include <stdbool.h>

typedef enum {
    FIGHTING,
    WALKING
}playerStates;

typedef struct gamestate{
    Player *player;
    Cell **map;
    int number_of_monsters;
    int level;
    int attempts;
    playerStates state;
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

Cell *is_monster_close(GameState *CurrentGame, int row, int col);

void fight_input(GameState *CurrentGame,Cell *monster_cell, int key);

void fight_render(GameState *CurrentGame, Monster *);

void render(GameState*);

void cleanup(GameState *CurrentGame);