#pragma once

#include "entity.h"
#include <stdbool.h>

typedef struct item{ // att items are effect items. there are no weapons. js pots
    const char *name;
    int type;
    struct item *next;
} Item;

Item *createItem(const char*, const STATUSES);   

bool useItem(Player*);

bool add_to_inventory(Player*,Item*);