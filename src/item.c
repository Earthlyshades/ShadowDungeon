#include "../include/item.h"
#include "../include/entity.h"


#include <stdlib.h>
#include <stdbool.h>

Item *createItem(const char *name, const STATUSES type){
    Item *n = malloc(sizeof(Item));
    n->name = name; n->next = NULL; n->type = type;
    return n;
}

bool useItem(Player *p){ //Dequeue, use and delete
    Item *it = p->inventory;

    if(!it){return false;}

    p->inventory = it->next;

    if(it->type == 0) {p->STATUS = 0;}
    else {p->STATUS |= it->type;}

    p->inv_count--;

    free(it);
    return true;
}

bool add_to_inventory(Player *p,Item*it){
    if(p->inv_count == INVENTORY_MAX) {return false;}

    it->next = NULL;
    if(!p->inventory){
        p->inventory = it;
    }
    else {
        struct item *cursor = p->inventory;
        while(cursor->next) cursor = cursor->next;
        cursor->next = it;
    }
    p->inv_count++;

    return true;
}

