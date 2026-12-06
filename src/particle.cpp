#include "particle.h"
#include "vec.h"
#include <iostream>

particle::particle(float mass, float radius, vec position, vec velocity)
    : mass(mass), radius(radius), position(position), velocity(velocity)
{
    if (mass <= 0)
        throw std::invalid_argument("Dynamic particle mass must be positive");

    invmass = 1.0f / mass;
    accumulated_force = vec(0, 0, 0);
}

particle::particle(float radius, vec position) : radius(radius), position(position)
{
    invmass = 0;
    mass = 0;
    velocity = vec(0, 0, 0);
    accumulated_force = vec(0, 0, 0);
}

void particle::move(float t)
{
    if (invmass == 0)
        return;

    vec acceleration = accumulated_force * invmass;

    velocity = velocity + acceleration * t;
    position = position + velocity * t;

    accumulated_force = vec(0, 0, 0);
}