#include "../include/map.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
// #include <time.h>
#include <unistd.h>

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
            for (int col = 0; col < MAP_SIZE; col++){
                free(map[row][col].item);
                kill_monster(&map[row][col]);
            }
        }
        free(map[row]);
    }
    free(map);
}

void load_items_to_map(Cell **map){
    int count = 30; int placed = 0, attempts = 0;
    while (placed < count && attempts < 10000){
        attempts++;
        int y = rand() % MAP_SIZE;
        int x = rand() % MAP_SIZE;
        Cell *here = &map[y][x];

        if (!here->walkable || here->item) continue;   // walls and taken cells
        if (x == 0 && y == 0) continue;                // spawn tile

        Item *it = random_item();
        if (!it) continue;

        here->item = it;
        placed++;
    }
}

Cell **load_map(int level){
    const char *lev = "maps/level";
    const char *suff = ".map";
    char name[50];

    // Safely format and concatenate into 'buff'
    snprintf(name, sizeof(name), "%s%d%s", lev, level, suff);


    Cell **grid = malloc(MAP_SIZE*sizeof(Cell*));
    if(!grid) {printf("Error making grid.\n"); return NULL;}

    for (int i = 0; i < MAP_SIZE; i++){
        grid[i] = calloc(MAP_SIZE,sizeof(Cell));
        if(!grid[i]) {printf("Error making grid.\n"); return NULL;}
    }

    FILE *file1 = fopen(name, "r");
    if (!file1) {printf("Error opening file.\n"); return NULL;}
    for (int row = 0; row < MAP_SIZE; row++){
        for (int col = 0; col < MAP_SIZE; col++){
            char buff[100];
            if (!fgets(buff, sizeof(buff), file1)) {
                printf("Error reading file.\n");
                fclose(file1); return NULL;
            }
            
            int type, fx, fy, vis, walk;
            if (sscanf(buff, "%d %d %d %d %d", &type, &fx, &fy, &vis, &walk) != 5) { 
                printf("Bad line at row %d, col %d.\n", row, col);
                free_map(grid); fclose(file1); return NULL;
            }

            Cell *cell = &grid[row][col];
            cell->type = (CellType)type;
            cell->x = col;                // x is the column
            cell->y = row;                // y is the row
            cell->visible = vis;
            cell->walkable = walk; // c.next is already NULL since we used calloc
        }
    }
    fclose(file1);

    load_items_to_map(grid);

    return grid;
}

void load_monsters_to_map(Cell **map, int level, int *out_count){
    int count = 10*level*1.4; int placed = 0, attempts = 0;
    while (placed < count && attempts < 10000){
        attempts++;
        int y = rand() % MAP_SIZE;
        int x = rand() % MAP_SIZE;
        Cell *here = &map[y][x];

        if (!here->walkable || here->monster) continue;   // wall and taken cells
        if (x < 3 && y < 3) continue;    // spawn tile

        Monster *it = random_monster(x,y);
        if (!it) continue;

        here->monster = it;
        placed++;
    }
    *out_count=placed;
}

void kill_monster(Cell *c){
    if(c->monster){
        free(c->monster);
        c->monster = NULL;
    }else return;
}