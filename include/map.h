#pragma once

#include "entity.h"
#include "item.h"
#include <stdbool.h>

#define MAP_SIZE 100
#define RESET        "\033[0m"
#define FLOOR_STYLE  "\033[48;5;234m\033[38;5;240m"        // near-black bg, dim gray dot
#define WALL_STYLE   "\033[48;5;238m\033[38;5;246m"        // mid gray bg, lighter gray #
#define PLAYER_STYLE "\033[48;5;234m\033[1m\033[38;5;220m" // floor bg, bold gold @
#define MONSTER_STYLE "\033[48;5;234m\033[1m\033[38;5;196m"   // floor bg, bold bright red

#define ITEM_STYLE   "\033[48;5;234m\033[38;5;45m" 

typedef enum {CELL_TILE, CELL_WALL} CellType;

typedef struct cell{
    CellType type;
    int x, y; // x is column number y is row number
    bool visible, walkable;
    Item *item; Monster *monster;
} Cell;


Cell *makeCell(CellType,int x,int y);
void toggleVisibility(Cell*);

void load_items_to_map(Cell**);
Cell **load_map(const char *);
void free_map(Cell**);

void load_monsters_to_map(Cell**, int,int*);