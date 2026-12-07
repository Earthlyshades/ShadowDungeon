#include "../include/item.h"
#include <stdlib.h>

Item *createItem(const char *name, const int type){
    Item *n = malloc(sizeof(Item));
    n->name = name; n->next = NULL; n->type = type;
    return n;
}

void useItem(Player *p, Item *it){
    switch (it->type) {
        case (0<<0):
            normalize(p);
            break;
        case (1<<0):
            poison(p);
            break;
        case (1<<1):
            blind(p);
            break;
        case (1<<2):
            shield(p);
            break;
        case (1<<3):
            strength(p);
            break;
        case (1<<4):
            weaken(p);
            break;
        default:
            break;
    }
}