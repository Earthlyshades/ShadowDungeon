#include "../include/map.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

Cell *makeCell(CellType type, int Ox, int Oy){
    Cell *c = malloc(sizeof(Cell));
    c->type = type; c->x = Ox; c->y = Oy; c->visible = true; c->item = NULL;
    if(type == CELL_TILE) {c->walkable = true;}
    if(type == CELL_WALL) {c->walkable = false;}

    return c;
}

void toggleVisibility(Cell *c){
    c->visible = !c->visible;
}

void free_map(Cell **map){
    if(!map) return; // Only start looping if the map exists and has rows

    for (int row = 0; row < MAP_SIZE; row++){
        if (map[row]) { // Only start looping if the row exists and has columns
            for (int col = 0; col < MAP_SIZE; col++)
                free(map[row][col].item);
        }
        free(map[row]);
    }
    free(map);
}

Cell **load_map(const char *fileName){
    Cell **grid = malloc(MAP_SIZE*sizeof(Cell*));
    if(!grid) {printf("Error making grid.\n"); return NULL;}

    for (int i = 0; i < MAP_SIZE; i++){
        grid[i] = calloc(MAP_SIZE,sizeof(Cell));
        if(!grid[i]) {printf("Error making grid.\n"); return NULL;}
    }

    FILE *file1 = fopen(fileName, "r");
    if (!file1) {printf("Error opening file.\n"); return NULL;}
    for (int row = 0; row < MAP_SIZE; row++){
        for (int col = 0; col < MAP_SIZE; col++){
            char buff[100];
            if (!fgets(buff, sizeof(buff), file1)) {
                printf("Error reading file.\n");
                fclose(file1); return NULL;
            }
            
            int type, x, y, vis, walk;
            if (sscanf(buff, "%d %d %d %d %d", &type, &x, &y, &vis, &walk) != 5) {
                printf("Bad line at row %d, col %d.\n", row, col);
                free_map(grid); fclose(file1); return NULL;
            }

            Cell *c = &grid[row][col];
            c->type = (CellType)type; c->x = x;c->y = y; c->visible = vis; c->walkable = walk;
            // c->item is already NULL from calloc
        }
    }
    fclose(file1);

    return grid;
}