#pragma once
#include <SDL3/SDL_pixels.h>

struct Vec2 {
  float x, y;
};

struct Particle {
  Vec2 pos;
  Vec2 vel;
  float rad;
  SDL_Color color;
};

Particle create_particle(int x, int y);
void move_particle(Vec2& pos, const Vec2& vel, float dt);
void resolve_bounds(Particle& particle, int bx, int by);
