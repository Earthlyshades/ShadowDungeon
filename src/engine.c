#include "../include/engine.h"
#include "../include/entity.h"
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
// #include <stdlib.h>
// #include <stdlib.h>
#include <sys/cdefs.h>
#include <time.h>
#include <unistd.h>

#define RENDER_WIDTH 50
#define RENDER_HEIGHT 18
#define FPS 60
#define THIRTY_TIMER 30*(FPS)
static int status_countdown = THIRTY_TIMER;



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
        case 'u': use_item(p); status_countdown = THIRTY_TIMER; return;
        default: return;
    }

    if (nx < 0 || nx >= MAP_SIZE || ny < 0 || ny >= MAP_SIZE) return;

    Cell *here = &map[ny][nx]; // y first, then x -> row,col
    if (!here->walkable || here->monster) return;

    p->x = nx; p->y = ny;

    if (here->item && add_to_inventory(p, here->item)) here->item = NULL;
}

bool is_monster_close(GameState *CurrentGame, int row, int col){
    Cell **map = CurrentGame->map;

    int r0 = (row-3 < 0) ? 0 : row-3; // Max function between row-3 and 0
    int c0 = (col-3 < 0) ? 0 : col-3;
    int r1 = (row+3 > MAP_SIZE) ? MAP_SIZE : row+3; // Min function between row+3 and MAP_SIZE
    int c1 = (col+3 > MAP_SIZE) ? MAP_SIZE : col+3;

    for(int r = r0; r < r1; r++){
        for(int c = c0; c < c1; c++){
            if(map[r][c].monster) return true;
        }
    }
    return false;
}


void render(GameState *CurrentGame){
    Cell **map = CurrentGame->map;
    Player *player = CurrentGame->p;

    printf("\e[2J");// Clear screen
    printf("\e[1;1H");//Move to upper left corner

    for(int i=0;i<81;i++){printf("=");} printf("\n");

    printf(" SHADOW DUNGEON | Level: %d | Attempt: %d | State: %s\n", 
            CurrentGame->level, CurrentGame->attempts, CurrentGame->state);

    for(int i=0;i<81;i++){printf("=");} printf("\n");

    printf(" X: %d Y: %d", player->x,player->y);
    
    printf("\n");
    
    printf(" ");
    for(int i = 0; i<RENDER_WIDTH+2;i++){ // Top boarder at width +2 
        printf("#");
    }
    printf("\n");

    int top_left_y = player->y - RENDER_HEIGHT / 2;
    int top_left_x = player->x - RENDER_WIDTH  / 2;

    if (top_left_y < 0) top_left_y = 0;
    if (top_left_y > MAP_SIZE - RENDER_HEIGHT) top_left_y = MAP_SIZE - RENDER_HEIGHT;

    if (top_left_x < 0) top_left_x = 0;
    if (top_left_x > MAP_SIZE - RENDER_WIDTH) top_left_x = MAP_SIZE - RENDER_WIDTH;

    for(int row=top_left_y;row<(top_left_y+RENDER_HEIGHT);row++){
        printf(" #");
        for (int col=top_left_x; col<(top_left_x+RENDER_WIDTH); col++) {
            if(player->STATUS==STATUS_BLINDED) {printf(WALL_STYLE " " RESET);continue;}
            Cell *here = &map[row][col];
            monsterType testType = 3;

            if(is_monster_close(CurrentGame, row, col)){
                //TODO: Make a game fighting render
            }

            if(here->x==player->x && here->y == player->y) printf(PLAYER_STYLE "@" RESET);
            else if(here->monster) {
                if (testType == SKELLY) printf(MONSTER_STYLE"$"RESET);
                else printf(MONSTER_STYLE"G"RESET);
            }
            else if(here->item) printf(ITEM_STYLE "!" RESET);
            else if(here->type == CELL_TILE) printf(FLOOR_STYLE"." RESET);
            if(here->type == CELL_WALL) printf(WALL_STYLE" " RESET);

        }
        printf("#\n");
    }


    printf(" ");
    for(int i = 0; i<RENDER_WIDTH+2;i++){ // Bottom boarder at width +2 
        printf("#");
    }
    printf("\n");

    int row = 4;
    printf("\e7");
    printf("\e[%d;55H | Hero: %s",row++, player->name);
    printf("\e[%d;55H | HP: %0.2lf/100",row++, player->HP);
    printf("\e[%d;55H |  ",row++);
    printf("\e[%d;55H | Atk: %0.2lf | Def: %0.2lf",row++, player->att,player->def);
    printf("\e[%d;55H | Status: %s",row++, status_name(player->STATUS));
    printf("\e[%d;55H |  ",row++);
    printf("\e[%d;55H | Inventory: ",row++);row = show_inventory(player,row,55);
    printf("\e[%d;55H |  ",row++);
    printf("\e[%d;55H | Controls:",row++);
    printf("\e[%d;55H |  [WASD] Move",row++);
    printf("\e[%d;55H |  [u] Use Item",row++);
    printf("\e[%d;55H |  [s] Save Game",row++);
    printf("\e8");



    fflush(stdout);
}

void GameRunning(volatile bool *run){
    GameState CurrentGame; // Lets set up the game

    Player *player = newPlayer("ShadowKnight",0, 0); //First up create player at 0,0
    if (!player) run = false; // We need to make sure 0,0 is always a walkable tile
    else CurrentGame.p = player;

    CurrentGame.level = 1; CurrentGame.state = "Playing"; CurrentGame.attempts = 1;

    const char *lev = "maps/level";
    const char *suff = ".map";
    char buff[50];

    // Safely format and concatenate into 'result'
    snprintf(buff, sizeof(buff), "%s%d%s", lev, CurrentGame.level, suff);

    Cell **map = load_map(buff);
    if(!map) run = false;
    else CurrentGame.map = map;

    int monster_count;
    load_monsters_to_map(CurrentGame.map, CurrentGame.level,&monster_count);
    CurrentGame.number_of_monsters = monster_count;

    struct timespec req = {};
    struct timespec rem = {};

    configure_terminal();
    signal(SIGINT, signal_handler);

    while(*run){
        int key = read_input();
        player_movement(CurrentGame.p, key,CurrentGame.map);
        render(&CurrentGame);
        if(player->STATUS != STATUS_NORMAL){
            printf("Effect timer: %0.2lf\n", status_countdown/(double)FPS);
            status_countdown--;
            if(status_countdown<=0) {
                player->STATUS = STATUS_NORMAL;
                status_countdown=THIRTY_TIMER;
            }
        }
        fflush(stdout);

        req.tv_nsec=(1/((double)FPS))*1000000000; // 0.1 seconds
        nanosleep(&req, &rem);
    }
}