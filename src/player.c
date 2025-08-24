#include "player.h"
#include "utils.h"
#include "game.h" // for window size

void player_init(Player *p, int x, int y, int w, int h, int speed){
    p->rect.x = x; p->rect.y = y; p->rect.w = w; p->rect.h = h;
    p->speed = speed;
}

void player_update(Player *p, float dt, const Uint8 *keystate){
    int dx = 0, dy = 0;
    if (keystate[SDL_SCANCODE_W] || keystate[SDL_SCANCODE_UP])    dy -= 1;
    if (keystate[SDL_SCANCODE_S] || keystate[SDL_SCANCODE_DOWN])  dy += 1;
    if (keystate[SDL_SCANCODE_A] || keystate[SDL_SCANCODE_LEFT])  dx -= 1;
    if (keystate[SDL_SCANCODE_D] || keystate[SDL_SCANCODE_RIGHT]) dx += 1;

    p->rect.x += (int)(dx * p->speed * dt);
    p->rect.y += (int)(dy * p->speed * dt);

    // stay in window
    p->rect.x = clampi(p->rect.x, 0, WINDOW_WIDTH  - p->rect.w);
    p->rect.y = clampi(p->rect.y, 0, WINDOW_HEIGHT - p->rect.h);
}
