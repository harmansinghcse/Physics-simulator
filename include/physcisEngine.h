#pragma once
#include "vec.h"
#include <vector>
#include "particle.h"
#include "forceGenerators.h"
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

public:
    gravity g;

    void setBounds(float x, float y);

    void update();

    void add_particle(particle p);

    const vector<particle> &getParticles() const;

    void wall_collision(particle &p);

    void particle_collision(particle &p1, particle &p2);
};