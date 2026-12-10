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

    vector<unique_ptr<particle>> particles;

    vector<unique_ptr<constraint>> constraints;

    vector<unique_ptr<force>> forces;

    unsigned long long collision_Count = 0;

public:
    void
    setBounds(float x, float y);

    void update();

    particle &add_particle(particle p);

    const vector<unique_ptr<particle>> &getParticles() const;

    const vector<unique_ptr<constraint>> &getConstraint() const;

    void wall_collision(particle &p);

    void particle_collision(particle &p1, particle &p2);

    void addConstraint(unique_ptr<constraint> c);

    void applyConstraint();

    void applyforce();

    void addForce(unique_ptr<force> f);

    void debugPositions(const char *stage);

    int getParticleCount();

    unsigned long long getCollisionCount();
};