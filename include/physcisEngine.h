#pragma once
#include "vec.h"
#include <vector>
#include "particle.h"
#include "forceGenerators.h"
#include <memory>
#include "constraint.h"
using namespace std;

class Engine
{

public:
    struct WorldBounds
    {
        float left;
        float right;
        float bottom;
        float top;
    } bounds;

    vector<particle> particles;

    gravity g;

    vector<unique_ptr<constraint>> constraints;

    void
    setBounds(float x, float y);

    void update();

    void add_particle(particle p);

    const vector<particle> &getParticles() const;

    void wall_collision(particle &p);

    void particle_collision(particle &p1, particle &p2);

    void addConstraint(unique_ptr<constraint> c);

    void applyConstraint();
};