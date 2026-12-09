#include "../include/item.h"
#include "../include/entity.h"


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

Item *create_item(const STATUSES type){
    Item *n = malloc(sizeof(Item));
    n->next = NULL; n->type = type;
    if (type == STATUS_POISONED) n->name = "Poison Potion";
    if (type == STATUS_SHIELDED) n->name = "Shield";
    if (type == STATUS_STRENGTHENED) n->name = "Strength Potion";
    if (type == STATUS_WEAK) n->name = "Weakness Potion";
    if (type == STATUS_BLINDED) n->name = "Blindness Potion";
    if (type == STATUS_NORMAL) n->name = "Normalizer Potion";

    return n;
}

Item *random_item(){
    switch (rand() % 6) {
        case 0:  return create_item(STATUS_NORMAL);
        case 1:  return create_item(STATUS_POISONED);
        case 2:  return create_item(STATUS_BLINDED);
        case 3:  return create_item(STATUS_SHIELDED);
        case 4:  return create_item(STATUS_STRENGTHENED);
        default: return create_item(STATUS_WEAK);
    }
}

bool use_item(Player *p){ //Dequeue, use and delete
    Item *it = p->inventory;

    if(!it){return false;}

    p->inventory = it->next;

    if(it->type == 0) {p->STATUS = 0;}
    else {p->STATUS = it->type;}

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

int show_inventory(Player *p, int row, int col){
    Item *cursor = p->inventory;

    if(!cursor) {printf("Empty"); return row;}

    int n = 1;
    for(int i=0;i<5;i++){
        printf("\e[%d;%dH | - %s",row++, col, cursor->name);
        if (cursor->next) {
            cursor = cursor->next;
        }else return row;
    }
    return row;

    fflush(stdout);
}