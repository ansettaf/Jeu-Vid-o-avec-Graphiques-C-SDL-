#ifndef PLAYER_H
#define PLAYER_H

#include <SDL2/SDL.h>

typedef struct {
    SDL_Rect rect;
    int speed; // pixels per second
} Player;

void player_init(Player *p, int x, int y, int w, int h, int speed);
void player_update(Player *p, float dt, const Uint8 *keystate);

#endif // PLAYER_H
