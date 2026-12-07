#pragma once

#include "entity.h"

typedef struct item{ // att items are effect items. there are no weapons. js pots
    const char *name;
    int type;
    struct item *next;
} Item;

Item *createItem(const char*, const STATUSES);   

void useItem(Player*, Item*);