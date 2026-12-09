#include "particle.hpp"
#include "colors.hpp"
#include "random.hpp"

Particle create_particle(int x, int y) {
  Particle p {
    .pos = Vec2(x, y),
    .vel = Vec2(rand_range(200, 1000), rand_range(200, 1000)),
    .rad = float(rand_range(30, 150)),
    .color = colors[rand() % 10]
  };

  return p;
}

void move_particle(Vec2 &pos, const Vec2 &vel, float dt) {
  pos.x += vel.x * dt;
  pos.y += vel.y * dt;
}

void resolve_bounds(Particle& particle, int bx, int by) {
  //x bounds
  if (particle.pos.x + particle.rad > bx) {
    particle.pos.x = bx - particle.rad;
    particle.vel.x  *= -1;
  } else if (particle.pos.x - particle.rad < 0) {
    particle.pos.x = particle.rad;
    particle.vel.x *= -1;
  }

  //y bounds
  if (particle.pos.y + particle.rad > by) {
    particle.pos.y = by - particle.rad;
    particle.vel.y  *= -1;
  } else if (particle.pos.y - particle.rad < 0) {
    particle.pos.y = particle.rad;
    particle.vel.y *= -1;
  }
}
