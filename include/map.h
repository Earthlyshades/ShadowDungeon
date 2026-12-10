#pragma once

#include "entity.h"
#include "item.h"
#include <stdbool.h>

#include "config.h"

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

void kill_monster(Cell *);