#include "vec.h"
#include <vector>
#include "particle.h"
#include "forceGenerators.h"
#include "physcisEngine.h"
using namespace std;
#define dt 0.001

void Engine::update()
{
    for (int i = 0; i < particles.size(); i++)
    {
        vec force;
        for (int j = i + 1; j < particles.size(); j++)
        {
            force = g.calculateForce(particles[i], particles[j]);
            particles[i].accumulated_force = particles[i].accumulated_force + force;
            particles[j].accumulated_force = particles[j].accumulated_force + (force * -1);
        }
    }

    for (particle p : particles)
    {
        p.move(dt);
    }
}

const vector<particle> &Engine::getParticles() const
{
    return particles;
}
