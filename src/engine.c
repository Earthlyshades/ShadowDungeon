#include "../include/engine.h"
#include "../include/entity.h"
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
// #include <stdlib.h>
#include <sys/cdefs.h>
#include <time.h>
#include <unistd.h>

#define RENDER_WIDTH 50
#define RENDER_HEIGHT 18


int read_key(char *buff, int k){
    return (int)buff[k];
} // Technically this always reads any 1-byte character and returns its ASCII code

int read_input(){
    char buff[4096]; // Max buffer for input from keyboard
    int n = read(STDIN_FILENO, buff, sizeof(buff));
    int final_key = 0; 
    /* We only want 1 key input per frame. so for high input demanding times, 
    there may be delays as the key will be caputured on the next frame instead */
    for (int k=0; k<n; k++){
        int key = read_key(buff, k);
        if (key==0) continue;
        final_key = key;
    }
    return final_key;
}

void player_movement(Player *p, int key, Cell **map){
    int nx = p->x, ny = p->y;
    switch (key) {
        case 'W': case 'w': ny--; break; // up = smaller y (row)
        case 'S': case 's': ny++; break; // down = larger y
        case 'A': case 'a': nx--; break;
        case 'D': case 'd': nx++; break;
        default: return;
    }

    if (nx < 0 || nx >= MAP_SIZE || ny < 0 || ny >= MAP_SIZE) return;

    Cell *here = &map[ny][nx]; // y first, then x -> row,col
    if (!here->walkable) return;

    p->x = nx; p->y = ny;

    if (here->item && add_to_inventory(p, here->item)) here->item = NULL;
}


void render(GameState *CurrentGame){
    Cell **map = CurrentGame->map;
    Player *player = CurrentGame->p;

    printf("\e[2J");// Clear screen
    printf("\e[1;1H");//Move to upper left corner

    for(int i = 0; i<RENDER_WIDTH+2;i++){ // Top boarder at width +2 
        printf("X");
    }
    printf("\n");

    int top_left_y = player->y - RENDER_HEIGHT / 2;
    int top_left_x = player->x - RENDER_WIDTH  / 2;

    if (top_left_y < 0) top_left_y = 0;
    if (top_left_y > MAP_SIZE - RENDER_HEIGHT) top_left_y = MAP_SIZE - RENDER_HEIGHT;

    if (top_left_x < 0) top_left_x = 0;
    if (top_left_x > MAP_SIZE - RENDER_WIDTH) top_left_x = MAP_SIZE - RENDER_WIDTH;

    for(int row=top_left_y;row<(top_left_y+RENDER_HEIGHT);row++){
        printf("X");
        for (int col=top_left_x; col<(top_left_x+RENDER_WIDTH); col++) {
            Cell *here = &map[row][col];
            if(here->x==player->x && here->y == player->y) printf(PLAYER_STYLE "@" RESET);
            else if(here->item) printf(ITEM_STYLE "!" RESET);
            else if(here->type == CELL_TILE) printf(FLOOR_STYLE"." RESET);
            if(here->type == CELL_WALL) printf(WALL_STYLE"#" RESET);

        }
        printf("X\n");
    }


    for(int i = 0; i<RENDER_WIDTH+2;i++){ // Bottom boarder at width +2 
        printf("X");
    }
    printf("\n");

    fflush(stdout);
}

void GameRunning(volatile bool *run){
    GameState CurrentGame; // Lets set up the game

    Player *player = newPlayer(0, 0); //First up create player at 0,0
    if (!player) run = false; // We need to make sure 0,0 is always a walkable tile
    else CurrentGame.p = player;

    Cell **map = load_map("maps/level1.map");
    if(!map) run = false;
    else CurrentGame.map = map;

    struct timespec req = {};
    struct timespec rem = {};

    configure_terminal();
    signal(SIGINT, signal_handler);

    while(*run){
        int key = read_input();
        player_movement(CurrentGame.p, key,CurrentGame.map);
        render(&CurrentGame);
        printf("%d : %d\n",  player->x, player->y);

        fflush(stdout);

        req.tv_nsec=0.1*1000000000;
        nanosleep(&req, &rem);
    }
}