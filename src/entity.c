#include "../include/entity.h"
#include <stdio.h>
#include <stdlib.h>

Player *newPlayer(int Ox,int Oy){
    Player *n = malloc(sizeof(Player));
    if(!n){printf("Error making new player.\n"); return NULL;}

    n->att = 20; n->def = 10;
    n->STATUS = 0; n->HP = 100;
    n->x = Ox; n->y = Oy;
    n->inventory = malloc(3*sizeof(char*)); //3 inventory slots for 3 strings of item names

    if(!n->inventory){printf("Error creating inventory of player.\n"); n->inventory = NULL;}

    return n;
}

Skelly *newSkelly(int Ox,int Oy) {
    Skelly *n = malloc(sizeof(Skelly));
    if(!n){printf("Error making new skelly.\n"); return NULL;}
    
    n->att = 5; n->def = 7; n->HP = 30;
    n->x = Ox; n->y = Oy;

    return n;
}

Goblin *newGoblin(int Ox,int Oy) {
    Goblin *n = malloc(sizeof(Goblin));
    if(!n){printf("Error making new goblin.\n"); return NULL;}

    n->att = 10; n->def = 3; n->HP = 20;
    n->x = Ox; n->y = Oy;

    return n;
}

void dealDamage(Player *player, double damage){
    if (player->STATUS & STATUS_SHIELDED){
        player->HP -= (damage*0.8);
    } else if (player->STATUS | STATUS_POISONED){
        player->HP -= (damage*1.2);
    } else {
        player->HP -= damage;
    }
}

void dealDamageByPlayer(Player *p, double *damage){
    if (p->STATUS & STATUS_STRENGTHENED){
        *damage *= 1.2;
    }else if (p->STATUS & STATUS_WEAK){
        *damage *= 0.8;
    }
}


void skellyAttack(Player *p, Skelly *s){
    dealDamage(p,s->att);
}

void goblinAttack(Player *p, Goblin *g){
    dealDamage(p, g->att);
}

void seekPlayerSkelly(Player *p, Skelly *s) {
    if (p->x == s->x){ //Dont change x
        if(p->y > s->y){s->y++;}
        else if(p->y < s->y) {s->y--;}

    }else if(p->x > s->x){
        if(p->y > s->y){s->y++;}
        else if(p->y < s->y) {s->y--;}
        s->x++; // Add skeleton's x
        //Without a purely else block, the == option does nothing. As intended.

    }else{
        if(p->y > s->y){s->y++;}
        else if(p->y < s->y) {s->y--;}
        s->x--;
    }
}

void seekPlayerGoblin(Player *p, Goblin *g) {
    if (p->x == g->x){ //Dont change x
        if(p->y > g->y){g->y++;}
        else if(p->y < g->y) {g->y--;}

    }else if(p->x > g->x){
        if(p->y > g->y){g->y++;}
        else if(p->y < g->y) {g->y--;}
        g->x++; // Add goblin's x
        //Without a purely else block, the == option does nothing. As intended.

    }else{
        if(p->y > g->y){g->y++;}
        else if(p->y < g->y) {g->y--;}
        g->x--;
    }
}

void poison(Player *p) {
    p->STATUS |= STATUS_POISONED;
}

void blind(Player *p) {
    p->STATUS |= STATUS_BLINDED;
}

void shield(Player *p) {
    p->STATUS |= STATUS_SHIELDED;
}

void strength(Player *p) { 
    p->STATUS |= STATUS_STRENGTHENED;
}

void normalize(Player *p) {
    p->STATUS = 0;
}

void weaken(Player *p){
    p->STATUS |= STATUS_WEAK;
}

void toggleStatus(Player *p, char c){
    p->STATUS ^= c;
}