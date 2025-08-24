#include "game.h"
#include <stdio.h>

int main(void){
    Game g = {0};
    if (game_init(&g) != 0){
        fprintf(stderr, "Failed to init game.\n");
        return 1;
    }
    game_loop(&g);
    game_quit(&g);
    return 0;
}
