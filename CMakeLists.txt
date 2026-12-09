cmake_minimum_required(VERSION 3.16)

project(particle_sim LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_executable(particle_sim
  main.cpp
  renderer.cpp
  particle.cpp
)

target_compile_features(particle_sim PRIVATE cxx_std_20)
find_package(SDL3 REQUIRED CONFIG)
target_link_libraries(particle_sim PRIVATE SDL3::SDL3)

add_custom_target(run
  COMMAND particle_sim
  DEPENDS particle_sim
)
