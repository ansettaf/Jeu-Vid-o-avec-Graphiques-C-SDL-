#ifndef GAME_H
#define GAME_H

#include <SDL2/SDL.h>
#include "player.h"
#include "enemy.h"

#define WINDOW_WIDTH  960
#define WINDOW_HEIGHT 540
#define MAX_ENEMIES   5

typedef struct {
    SDL_Window   *window;
    SDL_Renderer *renderer;
    int running;
    Player player;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
    SDL_Rect coin;
    int score;
    Uint32 last_coin_time;
} Game;

int  game_init(Game *g);
void game_loop(Game *g);
void game_quit(Game *g);

#endif // GAME_H
