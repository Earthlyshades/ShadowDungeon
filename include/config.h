//GENERAL CONFIGS FOR THE GAME

//Render configs
#define FPS 120

#define MAP_SIZE 100
#define RENDER_WIDTH 75
#define RENDER_HEIGHT 30

#define RESET        "\033[0m"
#define FLOOR_STYLE  "\033[48;5;234m\033[38;5;240m"        // near-black bg, dim gray dot
#define WALL_STYLE   "\033[48;5;238m\033[38;5;246m"        // mid gray bg, lighter gray #
#define PLAYER_STYLE "\033[48;5;234m\033[1m\033[38;5;220m" // floor bg, bold gold @
#define MONSTER_STYLE "\033[48;5;234m\033[1m\033[38;5;196m"   // floor bg, bold bright red
#define ITEM_STYLE   "\033[48;5;234m\033[38;5;45m" 

#define ABILITY1_STYLE "\033[48;5;94m\033[38;5;180m"    // dark amber bg, light tan char
#define ABILITY2_STYLE "\033[48;5;24m\033[38;5;110m"    // deep blue bg, soft blue char
#define ABILITY3_STYLE "\033[48;5;54m\033[38;5;140m"    // dark purple bg, lavender char


//Entity defaults
#define PLAYER_HP 100
#define PLAYER_DEFENCE 10

#define SKELLY_HP 20
#define SKELLY_ATTACK 5
#define SKELLY_DEFENCE 10

#define GOBLIN_HP 30
#define GOBLIN_ATTACK 7
#define GOBLIN_DEFENCE 3

#define MAX_DEFENCE 20
#define MAX_DEFENCE_REDUCTION 0.5f

