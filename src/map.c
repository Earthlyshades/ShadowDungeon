#include "../include/map.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

Cell *makeCell(CellType type, int Ox, int Oy){
    Cell *c = malloc(sizeof(Cell));
    c->type = type; c->x = Ox; c->y = Oy; c->visible = true;
    if(type == CELL_TILE) {c->walkable = true;}
    if(type == CELL_WALL) {c->walkable = false;}

    return c;
}

void toggleVisibility(Cell *c){
    c->visible = !c->visible;
}

Cell **map(const char *fileName){
    Cell **grid = malloc(50*sizeof(Cell*));
    if(!grid) {printf("Error making grid.\n"); return NULL;}

    for (int i = 0; i < 50; i++){
        grid[i] = malloc(18*sizeof(Cell));
        if(!grid[i]) {printf("Error making grid.\n"); return NULL;}
    }

    FILE *file1 = fopen("fileName", "r");
    if (!file1) {printf("Error opening file.\n"); return NULL;}
    for (int row = 0; row < 50; row++){
        for (int col = 0; col < 18; col++){
            char buff[100];
            if (!fgets(buff, sizeof(buff), file1)) {
                printf("Error reading file.\n");
                fclose(file1); return NULL;
            }


            int raw_vis, raw_walk, raw_type;
            if(sscanf(buff, "%d %d %d %d %d", &raw_type, &grid[row][col].x, &grid[row][col].y, &raw_vis, &raw_walk)) {
                    grid[row][col].type = (CellType)raw_type;
                    grid[row][col].visible = (bool)raw_vis;
                    grid[row][col].walkable = (bool)raw_walk;
            }
        }
    }
    fclose(file1);

    return grid;
}