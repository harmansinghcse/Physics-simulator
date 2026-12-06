#include "vec.h"
#include "particle.h"
#include "forceGenerators.h"
#include <cmath>

gravity::gravity(float g) : G(g) {}

vec gravity::calculateGravity(particle &p1, particle &p2)
{
    float distance = p1.position.dist(p2.position);
    vec p12 = p2.position - p1.position;
    float rad_sum = p1.radius + p2.radius;
    float r2 = distance * distance + rad_sum * rad_sum;

    if (distance < rad_sum)
        return vec(0, 0, 0);

    p12 = p12.unit() * (G * p1.mass * p2.mass) / (r2 * sqrt(r2));

    return p12;
}

void gravity::calculateForce(std::vector<unique_ptr<particle>> &particles)
{

    if (particles.size() < 2)
        return;

    for (int i = 0; i < particles.size(); i++)
    {
        for (int j = i + 1; j < particles.size(); j++)
        {
            vec force = this->calculateGravity(
                *particles[i], *particles[j]);

            particles[i]->accumulated_force = particles[i]->accumulated_force + force;
            particles[j]->accumulated_force = particles[j]->accumulated_force - force;
        }
    }
}

// global gravity
void globalGravity::calculateForce(std::vector<unique_ptr<particle>> &particles)
{
    for (auto &p : particles)
    {
        if (p->invmass == 0)
            continue;
        p->accumulated_force.y = p->accumulated_force.y + p->mass * 1.5;
    }
}