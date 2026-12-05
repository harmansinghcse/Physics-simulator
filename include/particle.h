#pragma once
#include "vec.h"

class particle
{
public:
    float mass;
    float radius;
    vec position;
    vec velocity;

    vec accumulated_force;

    // constructors
    particle(float mass, float radius, vec position, vec velocity);

    // move particles
    void move(float t);
};