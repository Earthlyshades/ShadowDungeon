#include "../include/entity.h"
#include <stdio.h>
#include <stdlib.h>

Player *newPlayer(const char *name,int Ox,int Oy){
    Player *n = malloc(sizeof(Player));
    if(!n){printf("Error making new player.\n"); return NULL;}

    n->att = 20; n->def = 10;
    n->STATUS = 0; n->HP = 100;
    n->x = Ox; n->y = Oy; n->name = name;
    n->inventory = NULL; n->inv_count = 0;

    if(!n->inventory){printf("Error creating inventory of player.\n"); n->inventory = NULL;}

    return n;
}

Monster *newMonster(monsterType mType, int Ox, int Oy){
    Monster *n = malloc(sizeof(Monster));
    if(!n) {printf("Error creating a new monster.\n"); return NULL;}

    n->MonsterType = mType; n->x = Ox; n->y=Oy;

    if(n->MonsterType == SKELLY){
        n->att = 5; n->def = 7; n->HP = 20;
    } else if (n->MonsterType == GOBLIN){
        n->att = 10; n->def = 3; n->HP = 30;
    }

    return n;
}

void dealDamage(Player *player, double damage){
    if (player->STATUS & STATUS_SHIELDED){
        player->HP -= (damage*0.8);
    } else if (player->STATUS & STATUS_POISONED){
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

void monsterAttack(Player *p, Monster *m){
    dealDamage(p, m->att);
}

void seekPlayer(Player *p, Monster *m){
    if (p->x == m->x){ //Dont change x
        if(p->y > m->y){m->y++;}
        else if(p->y < m->y) {m->y--;}

    }else if(p->x > m->x){
        if(p->y > m->y){m->y++;}
        else if(p->y < m->y) {m->y--;}
        m->x++; // Add goblin's x
        //Without a purely else block, the == option does nothing. As intended.

    }else{
        if(p->y > m->y){m->y++;}
        else if(p->y < m->y) {m->y--;}
        m->x--;
    }
}

char *status_name(STATUSES stat){
    if(stat == STATUS_NORMAL) return "Normal";
    if(stat == STATUS_POISONED) return "Poisoned";
    if(stat == STATUS_BLINDED) return "Blinded";
    if(stat == STATUS_SHIELDED) return "Shielded";
    if(stat == STATUS_STRENGTHENED) return "Strengthened";
    if(stat == STATUS_WEAK) return "Weakened";
    return "Null";
}