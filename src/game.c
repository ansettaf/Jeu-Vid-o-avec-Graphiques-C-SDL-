#include "game.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void spawn_enemies(Game *g){
    g->enemy_count = 3;
    for (int i=0;i<g->enemy_count;i++){
        int w=36, h=36;
        int x = rand() % (WINDOW_WIDTH - w);
        int y = rand() % (WINDOW_HEIGHT - h);
        int vx = (rand()%2?1:-1) * (120 + rand()%120);
        int vy = (rand()%2?1:-1) * (120 + rand()%120);
        enemy_init(&g->enemies[i], x, y, w, h, vx, vy);
    }
}

static void spawn_coin(Game *g){
    g->coin.w = 20; g->coin.h = 20;
    g->coin.x = 40 + rand() % (WINDOW_WIDTH  - 80 - g->coin.w);
    g->coin.y = 40 + rand() % (WINDOW_HEIGHT - 80 - g->coin.h);
    g->last_coin_time = SDL_GetTicks();
}

int game_init(Game *g){
    srand((unsigned)time(NULL));
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_AUDIO) != 0){
        fprintf(stderr, "SDL_Init error: %s\n", SDL_GetError());
        return -1;
    }
    g->window = SDL_CreateWindow("Mini Jeu SDL — Anas (UM6P)",
                                 SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                 WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (!g->window){
        fprintf(stderr, "SDL_CreateWindow error: %s\n", SDL_GetError());
        return -1;
    }
    g->renderer = SDL_CreateRenderer(g->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!g->renderer){
        fprintf(stderr, "SDL_CreateRenderer error: %s\n", SDL_GetError());
        return -1;
    }

    player_init(&g->player, WINDOW_WIDTH/2-18, WINDOW_HEIGHT/2-18, 36, 36, 260);
    spawn_enemies(g);
    spawn_coin(g);
    g->score = 0;
    g->running = 1;
    return 0;
}

void game_loop(Game *g){
    Uint32 prev = SDL_GetTicks();
    SDL_Event ev;
    while (g->running){
        while (SDL_PollEvent(&ev)){
            if (ev.type == SDL_QUIT) g->running = 0;
        }
        Uint8 const *keys = SDL_GetKeyboardState(NULL);
        Uint32 now = SDL_GetTicks();
        float dt = (now - prev) / 1000.0f;
        prev = now;

        // Update
        player_update(&g->player, dt, keys);
        for (int i=0;i<g->enemy_count;i++) enemy_update(&g->enemies[i], dt, WINDOW_WIDTH, WINDOW_HEIGHT);

        // Collisions: player vs enemies -> reset score
        for (int i=0;i<g->enemy_count;i++){
            if (aabb_intersect(g->player.rect, g->enemies[i].rect)){
                g->score = 0; // reset score on hit
            }
        }

        // Player collects coin
        if (aabb_intersect(g->player.rect, g->coin)){
            g->score += 10;
            spawn_coin(g);
        }

        // Render
        SDL_SetRenderDrawColor(g->renderer, 18, 18, 20, 255);
        SDL_RenderClear(g->renderer);

        // Background boundaries
        SDL_Rect border = {20, 20, WINDOW_WIDTH-40, WINDOW_HEIGHT-40};
        SDL_SetRenderDrawColor(g->renderer, 60, 60, 70, 255);
        SDL_RenderDrawRect(g->renderer, &border);

        // Coin
        SDL_SetRenderDrawColor(g->renderer, 255, 215, 0, 255);
        SDL_RenderFillRect(g->renderer, &g->coin);

        // Player
        SDL_SetRenderDrawColor(g->renderer, 88, 180, 255, 255);
        SDL_RenderFillRect(g->renderer, &g->player.rect);

        // Enemies
        SDL_SetRenderDrawColor(g->renderer, 240, 70, 70, 255);
        for (int i=0;i<g->enemy_count;i++) SDL_RenderFillRect(g->renderer, &g->enemies[i].rect);

        // Top HUD bar
        SDL_SetRenderDrawColor(g->renderer, 30, 30, 35, 255);
        SDL_Rect hud = {0, 0, WINDOW_WIDTH, 32};
        SDL_RenderFillRect(g->renderer, &hud);

        // Draw score as tiny rectangles (fallback without TTF)
        int x = 10;
        int blocks = (g->score/10) % 50;
        SDL_SetRenderDrawColor(g->renderer, 80, 200, 120, 255);
        for (int i=0;i<blocks;i++){
            SDL_Rect b = {x + i*10, 8, 8, 16};
            SDL_RenderFillRect(g->renderer, &b);
        }

        SDL_RenderPresent(g->renderer);
    }
}

void game_quit(Game *g){
    if (g->renderer) SDL_DestroyRenderer(g->renderer);
    if (g->window) SDL_DestroyWindow(g->window);
    SDL_Quit();
}
