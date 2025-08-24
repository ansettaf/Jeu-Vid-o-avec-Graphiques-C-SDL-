#ifndef ENEMY_H
#define ENEMY_H

#include <SDL2/SDL.h>

typedef struct {
    SDL_Rect rect;
    int vx, vy; // velocity in px/s
} Enemy;

void enemy_init(Enemy *e, int x, int y, int w, int h, int vx, int vy);
void enemy_update(Enemy *e, float dt, int screen_w, int screen_h);

#endif // ENEMY_H
