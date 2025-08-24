#ifndef UTILS_H
#define UTILS_H

#include <SDL2/SDL.h>

static inline int clampi(int v, int lo, int hi){
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static inline int aabb_intersect(SDL_Rect a, SDL_Rect b){
    return (a.x < b.x + b.w) && (a.x + a.w > b.x) &&
           (a.y < b.y + b.h) && (a.y + a.h > b.y);
}

#endif // UTILS_H
