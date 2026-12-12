#include "../include/engine.h"
#include "../include/entity.h"
#include "../include/config.h"
#include <signal.h>
#include <stdbool.h>
// #include <stdexcept>
#include <stdio.h>
// #include <stdlib.h>
// #include <stdlib.h>
#include <stdlib.h>
#include <sys/cdefs.h>
#include <time.h>
#include <unistd.h>

#define THIRTY_TIMER 30*(FPS)
static int status_countdown = THIRTY_TIMER;

int ABILITY_1_TIMER = 10*(FPS);
int ABILITY_2_TIMER = 13*(FPS);
int ABILITY_3_TIMER = 5*(FPS);
int MONSTER_TIMER = 6*FPS;

const char *display_game_state(playerStates state){
    if (state == WALKING ) return "Walking";
    else return "Figting";
}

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

bool CLOSEST_MONSTER_FIGHT = true;

Cell *is_monster_close(GameState *CurrentGame, int row, int col){
    Cell **map = CurrentGame->map;

    int r0 = (row-3 < 0) ? 0 : row-3; // Max function between row-3 and 0
    int c0 = (col-3 < 0) ? 0 : col-3;
    int r1 = (row+3 > MAP_SIZE) ? MAP_SIZE : row+3; // Min function between row+3 and MAP_SIZE
    int c1 = (col+3 > MAP_SIZE) ? MAP_SIZE : col+3;

    for(int r = r0; r < r1; r++){
        for(int c = c0; c < c1; c++){
            if(map[r][c].monster) return &map[r][c];
        }
    }
    return NULL;
}

void kill_player(GameState *CurrentGame){
    CurrentGame->state = WALKING;
    free(CurrentGame->player);
}

bool ability1_render = false;
bool ability2_render = false;
bool ability3_render = false;
bool monster_ability_render = false;
bool ability1_use = true;
bool ability2_use = true;
bool ability3_use = true;

void fight_input(GameState *CurrentGame,Cell *monster_cell, int key){
    switch (key) {
        case '1': 
            if(ability1_use && ability2_use && ability3_use){
                if(ability_one(CurrentGame->player,monster_cell->monster,&ability1_render,&ability1_use)){
                    kill_monster(monster_cell);
                    CurrentGame->number_of_monsters--;
                    CurrentGame->state = WALKING;
                }
            }break;
        case '2':
            if(ability1_use && ability2_use && ability3_use){
                if(ability_two(CurrentGame->player,monster_cell->monster,&ability2_render,&ability2_use)){
                    kill_monster(monster_cell);
                    CurrentGame->number_of_monsters--;
                    CurrentGame->state = WALKING;
                }
            }break;
        case '3':
            if(ability1_use && ability2_use && ability3_use){
                if(ability_three(CurrentGame->player,monster_cell->monster,&ability3_render,&ability3_use)){
                    kill_monster(monster_cell);
                    CurrentGame->number_of_monsters--;
                    CurrentGame->state = WALKING;
                }
            }break;
        case 'u':
            use_item(CurrentGame->player);
    }
}

void monster_fight(GameState *CurrentGame, Cell *monster_cell){
    if(CLOSEST_MONSTER_FIGHT){
        if(dealDamageToPlayer_check_dead(CurrentGame->player, monster_cell->monster)){
            kill_player(CurrentGame);
        }
        CLOSEST_MONSTER_FIGHT = false;
        monster_ability_render = true;
    }
}


void fight_render(GameState *CurrentGame, Monster *monster){
    CurrentGame->state = FIGHTING;

    for(int row=0;row<(RENDER_HEIGHT);row++){
        printf(" #");
        for (int col=0; col<(RENDER_WIDTH); col++) {
            if(row == RENDER_HEIGHT/2 && col == RENDER_WIDTH/4){
                printf(PLAYER_STYLE "@" RESET);
            }else if(row == RENDER_HEIGHT/2 && col == 3*RENDER_WIDTH/4){
                if (monster->MonsterType == SKELLY) printf(MONSTER_STYLE"$"RESET);
                else printf(MONSTER_STYLE"G"RESET);
            }else if(row == RENDER_HEIGHT/2 && (col > RENDER_WIDTH/4 && col < 3*RENDER_WIDTH/4)){
                if(ability1_render) printf(ABILITY1_STYLE" "RESET);
                else if(ability2_render) printf(ABILITY2_STYLE" "RESET);
                else if(ability3_render) printf(ABILITY3_STYLE" "RESET);
                else if(monster_ability_render) printf(MONSTER_STYLE"-"RESET);
                else printf(FLOOR_STYLE" "RESET);
            }else{
                printf(FLOOR_STYLE" "RESET);
            }
        }
        printf("#\n");
    }


    fflush(stdout);
}

void render(GameState *CurrentGame){
    Cell **map = CurrentGame->map;
    Player *player = CurrentGame->player;

    printf("\e[2J");// Clear screen
    printf("\e[1;1H");//Move to upper left corner

    for(int i=0;i<(RENDER_WIDTH+31);i++){printf("=");} printf("\n");

    printf(" SHADOW DUNGEON | Level: %d | Attempt: %d | State: %s\n", 
            CurrentGame->level, CurrentGame->attempts, display_game_state(CurrentGame->state));

    for(int i=0;i<(RENDER_WIDTH+31);i++){printf("=");} printf("\n");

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

    if(CurrentGame->state == WALKING){
        for(int row=top_left_y;row<(top_left_y+RENDER_HEIGHT);row++){
            printf(" #");
            for (int col=top_left_x; col<(top_left_x+RENDER_WIDTH); col++) {
                if(player->STATUS==STATUS_BLINDED) {printf(WALL_STYLE " " RESET);continue;}
                Cell *here = &map[row][col];

                if(here->x==player->x && here->y == player->y) printf(PLAYER_STYLE "@" RESET);
                else if(here->monster) {
                    if (here->monster->MonsterType == SKELLY) printf(MONSTER_STYLE"$"RESET);
                    else printf(MONSTER_STYLE"G"RESET);
                }
                else if(here->item) printf(ITEM_STYLE "!" RESET);
                else if(here->type == CELL_TILE) printf(FLOOR_STYLE"." RESET);
                if(here->type == CELL_WALL) printf(WALL_STYLE" " RESET);
            }
            printf("#\n");
        }
    }

    Cell *closest_monster = is_monster_close(CurrentGame, player->y, player->x);

    if(closest_monster){
        fight_render(CurrentGame, closest_monster->monster);
        monster_fight(CurrentGame, closest_monster);
    }


    printf(" ");
    for(int i = 0; i<RENDER_WIDTH+2;i++){ // Bottom boarder at width +2 
        printf("#");
    }
    printf("\n");

    int row = 4;
    printf("\e7");
    printf("\e[%d;%dH | Hero: %s",row++,RENDER_WIDTH+5, player->name);
    printf("\e[%d;%dH | HP: %0.2lf/100",row++,RENDER_WIDTH+5, player->HP);
    printf("\e[%d;%dH |  ",row++,RENDER_WIDTH+5);
    printf("\e[%d;%dH | Def: %0.2lf",row++,RENDER_WIDTH+5,player->def);
    printf("\e[%d;%dH | Status: %s",row++,RENDER_WIDTH+5, status_name(player->STATUS));
    printf("\e[%d;%dH |  ",row++,RENDER_WIDTH+5);
    printf("\e[%d;%dH | Inventory: ",row++,RENDER_WIDTH+5);row = show_inventory(player,row,RENDER_WIDTH+5);
    printf("\e[%d;%dH |  ",row++,RENDER_WIDTH+5);
    printf("\e[%d;%dH | Controls:",row++,RENDER_WIDTH+5);
    printf("\e[%d;%dH |  [WASD] Move",row++,RENDER_WIDTH+5);
    printf("\e[%d;%dH |  [u] Use Item",row++,RENDER_WIDTH+5);
    printf("\e[%d;%dH |  [1] Ability 1 (atk 15)",row++,RENDER_WIDTH+5);
    printf("\e[%d;%dH |  [2] Ability 2 (atk 20)",row++,RENDER_WIDTH+5);
    printf("\e[%d;%dH |  [3] Ability 3 (atk 10)",row++,RENDER_WIDTH+5);
    printf("\e[%d;%dH |  ",row++,RENDER_WIDTH+5);
    if(closest_monster) printf("\e[%d;%dH |  Monster's Health: %0.2lf",row++,RENDER_WIDTH+5,closest_monster->monster->HP);
    printf("\e[%d;%dH |  ",row++,RENDER_WIDTH+5);
    printf("\e[%d;%dH |  Remaining Monsters: %d",row++,RENDER_WIDTH+5, CurrentGame->number_of_monsters);
    printf("\e[%d;%dH |  ",row++,RENDER_WIDTH+5);
    printf("\e[%d;%dH |  [s] Save Game",row++,RENDER_WIDTH+5);
    printf("\e8");



    fflush(stdout);
}

void GameRunning(volatile bool *run){
    GameState CurrentGame; // Lets set up the game

    Player *player = newPlayer("ShadowKnight",0, 0); //First up create player at 0,0
    if (!player) run = false; // We need to make sure 0,0 is always a walkable tile
    else CurrentGame.player = player;

    CurrentGame.level = 1; CurrentGame.state = WALKING; CurrentGame.attempts = 1;
    if(CurrentGame.level!=1)CurrentGame.player->HP =PLAYER_HP*(1+0.3*CurrentGame.level);

    Cell **map = load_map(CurrentGame.level);
    if(!map) run = false;
    else CurrentGame.map = map;

    int monster_count;
    load_monsters_to_map(CurrentGame.map, CurrentGame.level, &monster_count);
    CurrentGame.number_of_monsters = monster_count;

    struct timespec req = {};
    struct timespec rem = {};

    configure_terminal();
    signal(SIGINT, signal_handler);

    while(*run){
        int key = read_input();
        if(CurrentGame.state == WALKING) player_movement(CurrentGame.player, key,CurrentGame.map);
        else {
            fight_input(&CurrentGame, 
                    is_monster_close(&CurrentGame, player->y, player->x),
                    key);
        }

        render(&CurrentGame);

        if(player->STATUS != STATUS_NORMAL){
            printf("Effect timer: %0.2lf\n", status_countdown/(double)FPS);
            status_countdown--;
            if(status_countdown<=0) {
                player->STATUS = STATUS_NORMAL;
                status_countdown=THIRTY_TIMER;
            }
        }

        if (!ability1_use) {
            printf("1. COOLDOWN: %0.2lf ", ABILITY_1_TIMER/(double)FPS);
            ABILITY_1_TIMER--;
            if(ABILITY_1_TIMER<=8*FPS) ability1_render = false;
            if(ABILITY_1_TIMER<0){
                ability1_use = true;
                ABILITY_1_TIMER = 10*(FPS);
            }
        }if (!ability2_use) {
            printf("2. COOLDOWN: %0.2lf ", ABILITY_2_TIMER/(double)FPS);
            ABILITY_2_TIMER--;
            if(ABILITY_2_TIMER<=10*FPS) ability2_render = false;
            if(ABILITY_2_TIMER<0){
                ABILITY_2_TIMER = 13*FPS;
                ability2_use = true;
            }
        }if (!ability3_use) {
            printf("1. COOLDOWN: %0.2lf ", ABILITY_3_TIMER/(double)FPS);
            ABILITY_3_TIMER--;
            if(ABILITY_3_TIMER<=3*FPS) ability3_render = false;
            if(ABILITY_3_TIMER<=0){
                ABILITY_3_TIMER = 5*FPS;
                ability3_use = true;
            }
        }if (!CLOSEST_MONSTER_FIGHT) {
            printf("Monster Cooldown: %0.2lf ", MONSTER_TIMER/(double)FPS);
            MONSTER_TIMER--;
            if(MONSTER_TIMER<=3*FPS) monster_ability_render = false;
            if(MONSTER_TIMER<=0){
                MONSTER_TIMER = 6*FPS;
                CLOSEST_MONSTER_FIGHT = true;
            }
        }

        if(CurrentGame.number_of_monsters <= 0){
            CurrentGame.player->x = 0; CurrentGame.player->y =0;
            free_map(CurrentGame.map);
            Cell **map = load_map(++CurrentGame.level);
            if(!map) run = false;
            else CurrentGame.map = map;

            int monster_count;
            load_monsters_to_map(CurrentGame.map, CurrentGame.level, &monster_count);
            CurrentGame.number_of_monsters = monster_count;

            CurrentGame.player->HP=PLAYER_HP*(1+0.3*CurrentGame.level);
        }

        fflush(stdout);

        req.tv_nsec=(1/((double)FPS))*1000000000; // 0.1 seconds
        nanosleep(&req, &rem);
    }
    cleanup(&CurrentGame);
}

void cleanup(GameState *CurrentGame){
    if(CurrentGame->map)free_map(CurrentGame->map);
    if(CurrentGame->player)kill_player(CurrentGame);
    if(!CurrentGame->map)free(CurrentGame);
}