#pragma once
#include "vec.h"
#define dt 0.001;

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

    // particle update
    vec update();
};