#define STATUS_NORMAL (0 << 0)
#define STATUS_POISONED (1 << 0)
#define STATUS_BLINDED (1 << 1)
#define STATUS_SHIELDED (1 << 2)
#define STATUS_STRENGTHENED (1 << 3)
#define STATUS_WEAK (1 << 4)


#include "engine.h"

typedef struct player{
    char STATUS;
    int x,y;

    double HP;
    double att, def;

    long int *inventory;

} Player;


typedef struct Skelly{
    int x,y;

    double HP;
    double att, def;

} Skelly;

typedef struct goblin{
    int x,y;

    double HP;
    double att, def;

} Goblin;

Player *newPlayer(int,int); // There should be some sort of other engine function to determine 
Skelly *newSkelly(int,int); // these guys should spawn
Goblin *newGoblin(int,int);

void dealDamageToPlayer(Player*, double);
void dealDamageByPlayer(Player*, double*);

void skellyAttack(Player*, Skelly*);
void goblinAttack(Player*, Goblin*);

void seekPlayerSkelly(Player*, Skelly*);
void seekPlayerGoblin(Player*, Goblin*);

void poison(Player*);
void blind(Player*);
void shield(Player*);
void strength(Player*);
void normalize(Player*);
void weaken(Player*);
void toggleStatus(Player*,char);