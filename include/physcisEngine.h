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
private:
    struct WorldBounds
    {
        float left;
        float right;
        float bottom;
        float top;
    } bounds;

    vector<particle> particles;

    vector<unique_ptr<constraint>> constraints;

    vector<unique_ptr<force>> forces;

public:
    void
    setBounds(float x, float y);

    void update();

    void add_particle(particle p);

    const vector<particle> &getParticles() const;

    void wall_collision(particle &p);

    void particle_collision(particle &p1, particle &p2);

    void addConstraint(unique_ptr<constraint> c);

    void applyConstraint();

    void applyforce();

    void addForce(unique_ptr<force> f);
};