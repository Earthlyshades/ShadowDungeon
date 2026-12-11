#pragma once

#include "config.h"

#include <stdbool.h>
#include <string.h>

#define INVENTORY_MAX 5

typedef enum {
    STATUS_NORMAL = (0 << 0),
    STATUS_POISONED = (1 << 0),
    STATUS_BLINDED = (1 << 1),
    STATUS_SHIELDED = (1 << 2),
    STATUS_STRENGTHENED = (1 << 3),
    STATUS_WEAK = (1 << 4)
} STATUSES;

typedef struct player{
    const char *name;
    unsigned int STATUS;
    int x,y;

    double HP;
    double att, def;

    struct item *inventory;
    int inv_count;
} Player;

typedef enum {SKELLY, GOBLIN} monsterType;

typedef struct monster{
    monsterType MonsterType;
    int x,y;
    bool fight;

    double HP;
    double att, def;
} Monster;

Player *newPlayer(const char*,int,int); // There should be some sort of other engine 
Monster *newMonster(monsterType,int,int); // function to determine where they should spawn


bool dealDamageToPlayer_check_dead(Player*, Monster *);
bool dealDamageByPlayer_check_dead(Player*, Monster *);

bool ability_one(Player *player, Monster *monster,bool*,bool*);
bool ability_two(Player *player, Monster *monster,bool*,bool*);
bool ability_three(Player *player, Monster *monster,bool*,bool*);


char *status_name(STATUSES);

Monster *random_monster(int,int);

