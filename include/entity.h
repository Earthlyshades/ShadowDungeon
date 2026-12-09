#pragma once

#define INVENTORY_MAX 5
#include <string.h>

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

    double HP;
    double att, def;
} Monster;

Player *newPlayer(const char*,int,int); // There should be some sort of other engine function to determine 
Monster *newMonster(monsterType,int,int); // where they should spawn

void dealDamageToPlayer(Player*, double);
void dealDamageByPlayer(Player*, double*);

void monsterAttack(Player*, Monster*);

void seekPlayer(Player*, Monster*);

char *status_name(STATUSES);