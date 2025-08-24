#include "enemy.h"

void enemy_init(Enemy *e, int x, int y, int w, int h, int vx, int vy){
    e->rect.x = x; e->rect.y = y; e->rect.w = w; e->rect.h = h;
    e->vx = vx; e->vy = vy;
}

void enemy_update(Enemy *e, float dt, int screen_w, int screen_h){
    e->rect.x += (int)(e->vx * dt);
    e->rect.y += (int)(e->vy * dt);

    if (e->rect.x <= 0){ e->rect.x = 0; e->vx = -e->vx; }
    if (e->rect.x + e->rect.w >= screen_w){ e->rect.x = screen_w - e->rect.w; e->vx = -e->vx; }
    if (e->rect.y <= 0){ e->rect.y = 0; e->vy = -e->vy; }
    if (e->rect.y + e->rect.h >= screen_h){ e->rect.y = screen_h - e->rect.h; e->vy = -e->vy; }
}
