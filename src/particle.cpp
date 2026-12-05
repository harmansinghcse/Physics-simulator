#include "particle.h"
#include "vec.h"

particle::particle(float mass, float radius, vec position, vec velocity)
    : mass(mass), radius(radius), position(position), velocity(velocity) {}
