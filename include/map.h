#pragma once

#include <stdbool.h>

typedef enum {CELL_TILE, CELL_WALL} CellType;

typedef struct cell{
    CellType type;
    int x,y;
    bool visible, walkable;
} Cell;

Cell *makeCell(CellType,int,int);
void toggleVisibility(Cell*);

Cell **map(const char *);