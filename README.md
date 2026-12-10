# Physics Simulator

A 2D particle physics simulator written in C++ and rendered using SFML 3. Particles interact through Newtonian gravity and elastic collisions inside a bounded simulation space.

The primary goal of this project is to **investigate, implement, and benchmark different algorithms and optimization techniques** for particle simulation, collision detection, and rendering.

The project will document the performance improvements and limitations of each approach as particle counts increase.

## Project Structure

```text
.
├── src/
│   ├── main.cpp
│   ├── physicsEngine.h/.cpp
│   ├── particle.h/.cpp
│   ├── forceGenerators.h/.cpp
│   ├── vec.h/.cpp
│   ├── renderer.h/.cpp
│   └── performanceMonitor.h/.cpp
├── assets/
├── CMakeLists.txt
└── README.md
```

| Component            | Responsibility                                       |
| -------------------- | ---------------------------------------------------- |
| `vec`                | Vector mathematics                                   |
| `particle`           | Particle state, mass, radius, position and velocity  |
| `forceGenerators`    | Calculates gravitational forces                      |
| `Engine`             | Manages particles, simulation updates and collisions |
| `renderer`           | Renders particles and constraints using SFML         |
| `PerformanceMonitor` | Tracks performance metrics and exports CSV data      |
| `main`               | Window setup, scene creation and main loop           |

## How It Works

Each frame, `Engine::update()` executes 8 simulation substeps.

Each substep performs:

1. Reset accumulated forces on all particles.
2. Calculate gravitational forces between particle pairs.
3. Detect and resolve particle-particle collisions.
4. Detect and resolve wall collisions.
5. Integrate particle positions and velocities using `particle::move(sub_dt)`.

## Collision Detection

The initial implementation uses **brute-force collision detection**.

Every unique particle pair is checked for potential overlap.

For `N` particles, the number of pair checks per substep is:

\[
\frac{N(N-1)}{2}
\]

This results in quadratic time complexity:

\[
O(N^2)
\]

This implementation serves as the baseline against which future collision detection algorithms will be benchmarked.

## Performance Monitoring

The project includes a performance monitoring system that records:

- Particle count
- Current FPS and average FPS
- 1% low FPS
- Frame time and peak frame time
- Physics update time
- Collision detection time
- Constraint solving time
- Rendering time
- Collision check count

Performance data is exported to CSV files for further analysis.

## Preview

![Physics Simulator](assets/hero.png)

## Optimization Roadmap

The project will explore different approaches to improving simulation performance.

Planned investigations include:

- [ ] Establish brute-force baseline benchmarks.
- [ ] Optimize collision detection using spatial partitioning.
- [ ] Explore spatial hashing and uniform grids.
- [ ] Investigate multithreading and parallel computing.
- [ ] Explore GPU acceleration using CUDA.
- [ ] Compare performance across different particle counts and algorithms.

Each optimization approach will be documented and benchmarked independently.

## Requirements

- C++17 or newer
- [SFML 3](https://www.sfml-dev.org/)
- CMake
- A compatible C++ compiler

## Building

```bash
cmake -S . -B build
cmake --build build
```
