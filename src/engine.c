#include "../include/engine.h"
#include "../include/entity.h"
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
// #include <stdlib.h>
#include <sys/cdefs.h>
#include <time.h>
#include <unistd.h>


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
        case 'W': case 'w': ny++; break;
        case 'A': case 'a': nx--; break;
        case 'S': case 's': ny--; break;
        case 'D': case 'd': nx++; break;
        default: return;
    }

    if (nx < 0 || nx >= MAP_SIZE || ny < 0 || ny >= MAP_SIZE) return;

    Cell *here = &map[ny][nx];
    if(!here->walkable) return; // If we walked into a wall dont proceed to update player position

    p->x = nx; p->y = ny;

    if (here->item && add_to_inventory(p, here->item)){ // If there is an item and we can add it to inventory
        here->item = NULL;
    }   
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
        printf("%d : %d\n",  player->x, player->y);
        fflush(stdout);

        req.tv_nsec=0.1*1000000000;
        nanosleep(&req, &rem);
    }
}

