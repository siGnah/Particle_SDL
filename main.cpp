#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

//standard
#include <SDL3/SDL_mouse.h>
#include <vector>
#include <cstdlib>
#include <ctime>

//my stuff
#include "particle.hpp"
#include "renderer.hpp"

int main() {
  std::srand(std::time(nullptr));
  std::vector<Particle> particles;
  
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    return 1;
  }

  SDL_Window* window = SDL_CreateWindow(
    "Particle Simulation",
    800,
    600,
    0
  );

  if (!window) {
    SDL_Quit();
    return 1;
  }

  SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

  if (!renderer) {
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }
  SDL_SetRenderVSync(renderer, 1);

  //Loop
  bool running = true;
  SDL_Event event;

  Uint64 last_time = SDL_GetTicksNS();
  while(running) {
    Uint64 current_time = SDL_GetTicksNS();

    float dt = (current_time - last_time) / 1'000'000'000.0f;

    last_time = current_time;

    while(SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }

      if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.key == SDLK_ESCAPE) {
          running = false;
        }
      }

      if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (event.button.button == SDL_BUTTON_LEFT) {
          float x = event.button.x;
          float y = event.button.y;

          Particle p = create_particle(x, y);
          particles.push_back(p);
        }
      }
    }

    SDL_SetRenderDrawColor(renderer, 30, 30, 46, 255);
    SDL_RenderClear(renderer);

    //update
    for (Particle& particle: particles) {
      move_particle(particle.pos, particle.vel, dt);
      resolve_bounds(particle, 800, 600);
    }

    //renderer
    for (const Particle& particle: particles) {
      draw_particle(renderer, particle, particle.color);
    }

    SDL_RenderPresent(renderer);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
