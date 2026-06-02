# 2D Particle Collision Simulation

A real-time 2D particle collision simulation written in C using raylib. The program models elastic collisions between hundreds of moving particles and updates velocities using collision normal/tangent decomposition.

## Features
- Elastic particle collisions
- Wall collisions
- Real-time visualization
- Written from scratch in C

## Technologies
- C
- raylib
- CMake

## Preview

![Simulation Demo](assets/demo.gif)

## Build

Requires raylib and CMake.

```bash
mkdir build
cd build
cmake ..
make
./collisions
```
