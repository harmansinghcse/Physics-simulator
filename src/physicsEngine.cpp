#include "vec.h"
#include <vector>
#include "particle.h"
#include "forceGenerators.h"
#include "physcisEngine.h"
#include "constraint.h"
#include <algorithm>
using namespace std;
#define dt 0.01

void Engine::setBounds(float x, float y)
{
    this->bounds.left = -(x / 2.0f);
    this->bounds.bottom = -(y / 2.0f);
    this->bounds.right = x / 2.0f;
    this->bounds.top = y / 2.0f;
}

void Engine::update()
{
    const int substeps = 8;
    float sub_dt = dt / substeps;

    for (int step = 0; step < substeps; step++)
    {
        // Reset forces
        for (auto &p : particles)
        {
            p->accumulated_force = vec(0, 0, 0);
        }

        // Calculate forces
        applyforce();

        // Integrate particles
        for (auto &p : particles)
        {
            p->move(sub_dt);
        }

        collision_Count = 0;
        // sort the particles based on x coordinate
        sort(particles.begin(), particles.end(),
             [](const unique_ptr<particle> &a, const unique_ptr<particle> &b)
             {
                 return a->position.x < b->position.x;
             });

        for (int i = 0; i < particles.size(); i++)
        {
            for (int j = i + 1; j < particles.size(); j++)
            {
                float dx = particles[j]->position.x - particles[i]->position.x;

                if (dx >= particles[i]->radius + particles[j]->radius)
                    break;

                particle_collision(*particles[i], *particles[j]);
            }
        }

        // Wall collisions
        for (auto &p : particles)
        {
            wall_collision(*p);
        }

        // Solve constraints
        applyConstraint();
    }
}

const vector<unique_ptr<particle>> &Engine::getParticles() const
{
    return particles;
}

const vector<unique_ptr<constraint>> &Engine::getConstraint() const
{
    return constraints;
}

particle &Engine::add_particle(particle p)
{
    particles.push_back(make_unique<particle>(std::move(p)));

    return *particles.back();
}

void Engine::wall_collision(particle &p)
{
    if ((p.position.x - p.radius) < bounds.left)
    {
        p.position.x = p.radius + bounds.left;
        p.velocity.x = p.velocity.x * (-1);
    }
    if ((p.position.x + p.radius) > bounds.right)
    {
        p.position.x = bounds.right - p.radius;
        p.velocity.x = p.velocity.x * (-1);
    }
    if ((p.position.y + p.radius) > bounds.top)
    {
        p.position.y = bounds.top - p.radius;
        p.velocity.y = p.velocity.y * (-1);
    }
    if ((p.position.y - p.radius) < bounds.bottom)
    {
        p.position.y = p.radius + bounds.bottom;
        p.velocity.y = p.velocity.y * (-1);
    }
}

void Engine::particle_collision(particle &p1, particle &p2)
{

    collision_Count++;

    float rad_sum = p1.radius + p2.radius;

    vec n = p1.position - p2.position;
    float distance = n.dist();

    if (distance >= rad_sum || distance < 0.0001f)
        return;

    n = n / distance;

    // Inverse-mass weighted positional correction
    float invMassSum = p1.invmass + p2.invmass;

    if (invMassSum == 0.0f)
        return;

    float penetration = rad_sum - distance;

    p1.position = p1.position +
                  n * (penetration * p1.invmass / invMassSum);

    p2.position = p2.position -
                  n * (penetration * p2.invmass / invMassSum);

    // Relative velocity
    vec relative_velocity = p1.velocity - p2.velocity;

    float velocity_normal = relative_velocity.dot(n);

    if (velocity_normal > 0.0f)
        return;

    // Impulse
    float restitution = 1.0f;

    float j = -(1.0f + restitution) * velocity_normal;
    j /= invMassSum;

    vec impulse = n * j;

    p1.velocity = p1.velocity + impulse * p1.invmass;
    p2.velocity = p2.velocity - impulse * p2.invmass;
}

void Engine::addConstraint(unique_ptr<constraint> c)
{
    constraints.push_back(std::move(c));
}

void Engine::applyConstraint()
{
    for (unique_ptr<constraint> &c : constraints)
    {
        c->calculate();
    }
}

void Engine::addForce(unique_ptr<force> f)
{
    forces.push_back(std::move(f));
}

void Engine::applyforce()
{
    for (unique_ptr<force> &f : forces)
    {
        f->calculateForce(particles);
    }
}

int Engine::getParticleCount()
{
    return this->particles.size();
}

unsigned long long Engine::getCollisionCount()
{
    return this->collision_Count;
}