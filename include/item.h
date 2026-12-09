#pragma once

#include "entity.h"
#include <stdbool.h>

typedef struct item{ // att items are effect items. there are no weapons. js pots
    const char *name;
    int type;
    struct item *next;
} Item;

Item *create_item(const STATUSES);  
Item *random_item();

bool use_item(Player*);

bool add_to_inventory(Player*,Item*);

int show_inventory(Player *, int row,int col); // For rendering