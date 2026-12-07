#include "../include/item.h"
#include "../include/entity.h"


#include <stdlib.h>

Item *createItem(const char *name, const STATUSES type){
    Item *n = malloc(sizeof(Item));
    n->name = name; n->next = NULL; n->type = type;
    return n;
}

void useItem(Player *p, Item *it){
    if(it->type == 0) {p->STATUS = 0; return;}
    p->STATUS |= it->type;
}