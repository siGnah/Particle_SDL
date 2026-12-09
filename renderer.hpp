#pragma once
#include "particle.hpp"
#include <SDL3/SDL.h>

void draw_particle(
  SDL_Renderer* renderer,
  const Particle& particle,
  SDL_Color color
);
