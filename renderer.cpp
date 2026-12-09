#include "renderer.hpp"
#include <cmath>

void draw_particle(
 SDL_Renderer *renderer,
 const Particle &particle,
 SDL_Color color
) {
  SDL_SetRenderDrawColor(
     renderer, color.r, color.g, color.b, color.a
  );

  float cx = particle.pos.x;
  float cy = particle.pos.y;
  float r = particle.rad;

  for (int y = -static_cast<int>(r); y<=r; ++y) {
    float x = std::sqrt(r* r - y * y);

    SDL_RenderLine(
      renderer,
      cx - x, cy + y,
      cx + x, cy + y
    );

  }
}
