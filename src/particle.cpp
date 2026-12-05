#include "particle.h"
#include "vec.h"

particle::particle(float mass, float radius, vec position, vec velocity)
    : mass(mass), radius(radius), position(position), velocity(velocity)
{
    accumulated_force = vec(0, 0, 0);
}

void particle::move(float t)
{
    accumulated_force = accumulated_force / mass;
    velocity = velocity + accumulated_force * t;
    position = position + velocity * t;

    accumulated_force = vec(0, 0, 0);
}
