// #include "../include/history.h"
// #include "../include/item.h"
#include "../include/engine.h"
// #include "../include/entity.h"
// #include "../include/map.h"

#include <termios.h>
#include <time.h>
#include <unistd.h>
// #include <time.h>
// #include <signal.h>
// #include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

static struct termios old_termios, new_termios;
volatile bool running = true;

void reset_terminal(){
    printf("\e[m"); // Reset colors
    printf("\e[?25h"); // Show cursor
    printf("Exit at terminal.\n");
    fflush(stdout);
    tcsetattr(STDIN_FILENO, TCSANOW, &old_termios); // Reset to the way it was before
}

void configure_terminal(){
    tcgetattr(STDIN_FILENO, &old_termios);
    new_termios = old_termios; // Getting and saving to reset on exit

    new_termios.c_lflag &= ~(ICANON | ECHO); //Turn off echo and make it non-cannonical
    new_termios.c_cc[VMIN] = 0; new_termios.c_cc[VTIME] = 0; // No input delay and always checking for next input

    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios); //Set terminal to settings we just made

    printf("\e[?25l"); // ANSI escape code to hide terminal
    atexit(reset_terminal);
}

void signal_handler(__attribute_maybe_unused__ int signum){ //Handling exit signal to properly reset terminal
    running = false;
}

int main(){
    srand(time(NULL));
    GameRunning(&running);

    return 0;
}