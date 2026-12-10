#define FPS 120

#define MAP_SIZE 100
#define RENDER_WIDTH 50
#define RENDER_HEIGHT 18

#define RESET        "\033[0m"
#define FLOOR_STYLE  "\033[48;5;234m\033[38;5;240m"        // near-black bg, dim gray dot
#define WALL_STYLE   "\033[48;5;238m\033[38;5;246m"        // mid gray bg, lighter gray #
#define PLAYER_STYLE "\033[48;5;234m\033[1m\033[38;5;220m" // floor bg, bold gold @
#define MONSTER_STYLE "\033[48;5;234m\033[1m\033[38;5;196m"   // floor bg, bold bright red
#define ITEM_STYLE   "\033[48;5;234m\033[38;5;45m" 

#define ABILITY1_STYLE "\033[48;5;94m\033[38;5;180m"    // dark amber bg, light tan char
#define ABILITY2_STYLE "\033[48;5;24m\033[38;5;110m"    // deep blue bg, soft blue char
#define ABILITY3_STYLE "\033[48;5;54m\033[38;5;140m"    // dark purple bg, lavender char