# Physics-simulator

A simple 2D particle physics simulator written in C++ and rendered with SFML. Particles interact through Newtonian gravity and elastic collisions inside a bounded window.

## Features

- Circle-circle collision detection with impulse-based resolution
- Mass-weighted positional correction to separate overlapping particles
- Elastic wall collisions, with bounds that follow the window size
- Pairwise gravitational force between particles
- Substepped integration (8 substeps per frame) for better stability
- Real-time rendering with SFML

## Project Structure

```
.
├── main.cpp             # Window setup, scene creation, main loop
├── physcisEngine.h/.cpp # Engine: update loop, collisions, bounds
├── particle.h/.cpp      # Particle: mass, radius, position, velocity, move()
├── forceGenerators.h    # Force calculation (gravity)
├── vec.h/.cpp           # Small 3D vector class (+, -, *, /, dot, dist)
└── renderer.h/.cpp      # Draws particles as SFML circles
```

| Component         | Responsibility                                          |
| ----------------- | ------------------------------------------------------- |
| `vec`             | Vector math used by everything else                     |
| `particle`        | Holds state and integrates motion with `move(dt)`       |
| `forceGenerators` | Computes the force between two particles                |
| `Engine`          | Owns the particles, applies forces, resolves collisions |
| `renderer`        | Converts particle state into drawn circles              |
| `main`            | Creates the window, adds particles, runs the loop       |

## How It Works

Each frame, `Engine::update()` runs 8 substeps. Each substep does the following:

1. Reset the accumulated force on every particle
2. Add the gravitational force for every particle pair
3. Resolve particle-particle collisions
4. Resolve wall collisions
5. Integrate positions and velocities with `particle::move(sub_dt)`

### Collision Resolution

For two overlapping particles:

1. Compute the collision normal `n` from the centers
2. Push the particles apart in proportion to their masses
3. If they are approaching, apply an impulse along `n`:

```
j = -(1 + e) * (v_rel · n) / (1/m1 + 1/m2)
```

where `e` is the restitution coefficient (1.0 means a perfectly elastic collision).

### Gravity

```
F = G * m1 * m2 / r²
```

directed along the line between the two particles.

## Requirements

- C++17 or newer
- [SFML 3](https://www.sfml-dev.org/) (the code uses the SFML 3 event API)

## Build and Run

```bash
g++ -std=c++17 main.cpp particle.cpp vec.cpp physcisEngine.cpp renderer.cpp \
    -o simulator -lsfml-graphics -lsfml-window -lsfml-system
./simulator
```

Adjust the file names and library paths to match your setup.

## Configuration

Scene setup is in `main.cpp`. Particles are created with:

```cpp
particle(mass, radius, position, velocity);
```

Example, a star with one orbiting planet:

```cpp
engine.add_particle(particle(1000000, 25, vec(0, 0, 0), vec(0, 0, 0)));
engine.add_particle(particle(100, 8, vec(150, 0, 0), vec(0, 81.65f, 0)));
```

Tunable values:

| Value         | Location                       | Meaning                     |
| ------------- | ------------------------------ | --------------------------- |
| `dt`          | `physcisEngine.cpp`            | Simulation time per frame   |
| `substeps`    | `Engine::update()`             | Physics substeps per frame  |
| `restitution` | `Engine::particle_collision()` | Bounciness (1.0 is elastic) |
| `G`           | `forceGenerators.h`            | Gravitational constant      |

## Known Limitations

- Collision detection is O(n²), which is fine for small particle counts
- Only circle shapes are supported
- Explicit pair loops with no broadphase or continuous collision detection
