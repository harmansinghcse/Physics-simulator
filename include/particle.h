#pragma once
#include "vec.h"

class particle
{
public:
    float mass;
    float radius;
    float invmass;
    vec position;
    vec velocity;

    vec accumulated_force;

    // constructors dyananmic particle
    particle(float mass, float radius, vec position, vec velocity);

    // constructor static particle
    particle(float radius, vec position);

    // move particles
    void move(float t);
};