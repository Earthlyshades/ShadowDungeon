#pragma once

#include "item.h"
#include <stdbool.h>
#define MAP_SIZE 100

typedef enum {CELL_TILE, CELL_WALL} CellType;

typedef struct cell{
    CellType type;
    int x,y;
    bool visible, walkable;
    Item *item;
} Cell;

Cell *makeCell(CellType,int,int);
void toggleVisibility(Cell*);

Cell **load_map(const char *);
void free_map(Cell**);