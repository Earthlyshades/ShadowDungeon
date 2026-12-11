#include "../include/entity.h"
#include "../include/config.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

Player *newPlayer(const char *name,int Ox,int Oy){
    Player *n = malloc(sizeof(Player));
    if(!n){printf("Error making new player.\n"); return NULL;}

    n->att = 20; n->def = PLAYER_DEFENCE;
    n->STATUS = 0; n->HP = PLAYER_HP;
    n->x = Ox; n->y = Oy; n->name = name;
    n->inventory = NULL; n->inv_count = 0;

    if(!n->inventory){printf("Error creating inventory of player.\n"); n->inventory = NULL;}

    return n;
}

Monster *newMonster(monsterType mType, int Ox, int Oy){
    Monster *n = malloc(sizeof(Monster));
    if(!n) {printf("Error creating a new monster.\n"); return NULL;}

    n->MonsterType = mType; n->x = Ox; n->y=Oy; n->fight=true;

    if(n->MonsterType == SKELLY){
        n->att = SKELLY_ATTACK; n->def = SKELLY_DEFENCE; n->HP = SKELLY_HP;
    } else if (n->MonsterType == GOBLIN){
        n->att = GOBLIN_ATTACK; n->def = GOBLIN_DEFENCE; n->HP = GOBLIN_HP;
    }

    return n;
}

bool dealDamageToPlayer_check_dead(Player *player, Monster *monster){
    double damage = monster->att;
    double defense_muliplier = 1-((player->def)/MAX_DEFENCE)*(double)MAX_DEFENCE_REDUCTION;

    if (player->STATUS & STATUS_SHIELDED) damage*= 0.8;
    if (player->STATUS & STATUS_POISONED) damage*= 1.2;

    player->HP-=(damage*defense_muliplier);

    if (player->HP <= 0) {
        return true;
    }

    return false;
}

bool dealDamageByPlayer_check_dead(Player *p, Monster *monster){
    double damage = p->att;
    double defense_muliplier = 1-((monster->def)/MAX_DEFENCE)*(double)MAX_DEFENCE_REDUCTION;

    if (p->STATUS & STATUS_STRENGTHENED) damage *= 1.2;
    if (p->STATUS & STATUS_WEAK) damage *= 0.8;

    monster->HP -= (damage*defense_muliplier);

    if (monster->HP <= 0) {
        return true;
    }

    return false;
}

bool ability_one(Player *player, Monster *monster,bool *rendering_ability,bool *ability_usable){
    player->att = 15;
    bool dead = dealDamageByPlayer_check_dead(player, monster);    
    *ability_usable =false;
    *rendering_ability = true;
    return dead;
}

bool ability_two(Player *player, Monster *monster,bool *rendering_ability, bool *ability_usable){
    player->att = 20;
    bool dead = dealDamageByPlayer_check_dead(player, monster);    
    *ability_usable =false;
    *rendering_ability = true;
    return dead;
}

bool ability_three(Player *player, Monster *monster,bool *rendering_ability,bool *ability_usable){
    player->att = 10;
    bool dead = dealDamageByPlayer_check_dead(player, monster);
    *ability_usable =false;
    *rendering_ability = true;
    return dead;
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

Monster *random_monster(int x, int y){
    switch (rand() % 2) { 
        case 0: return newMonster(SKELLY, x, y);
        default: return newMonster(GOBLIN, x, y);
    }
}

