#include <SDL3/SDL.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_main.h>

//standard
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_render.h>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <format>
#include <string>

//my stuff
#include "particle.hpp"
#include "renderer.hpp"

int main(int argc, char* argv[]) {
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

  SDL_Renderer* renderer = SDL_CreateRenderer(window, "direct3d12");

  if (!renderer) {
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  int vsync_value = 0;
  SDL_SetRenderVSync(renderer, vsync_value);

  //Loop
  bool running = true;
  SDL_Event event;

  Uint64 last_time = SDL_GetTicksNS();

  //frame calculation related
  float elapsed_time = 0.0f;
  int frame_count = 0;
  float fps = 0.0f;

  //debug vsync
  int vsync = 0;
  SDL_GetRenderVSync(renderer, &vsync);

  while(running) {
    Uint64 current_time = SDL_GetTicksNS();

    float dt = (current_time - last_time) / 1'000'000'000.0f;

    elapsed_time += dt;
    frame_count++; 

    if (elapsed_time >= 1.0f) {
      fps = frame_count / elapsed_time;

      elapsed_time = 0.0f;
      frame_count = 0;
    }

    last_time = current_time;

    while(SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }

      if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.key == SDLK_ESCAPE) {
          running = false;
        }

        if (event.key.key == SDLK_V) {
          vsync_value = !vsync_value;

          if (!SDL_SetRenderVSync(renderer, vsync_value)) {
            std::cout << SDL_GetError() << '\n';
          }

          int actual_vsync = -99;
          SDL_GetRenderVSync(renderer, &actual_vsync);
          std::cout << "VSync: " << actual_vsync << '\n';
          
          //SDL_SetRenderVSync(renderer, vsync_value);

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

    //render fps
    std::string fps_string = std::format("FPS: {:.0f}", fps);
    SDL_RenderDebugText(renderer, 10, 50, fps_string.c_str());

    std::string vsync_string = std::format("VSync_value: {}", vsync_value);
    SDL_RenderDebugText(renderer, 10, 20, vsync_string.c_str());

    SDL_RenderPresent(renderer);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
