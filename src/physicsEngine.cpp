#include "vec.h"
#include <vector>
#include "particle.h"
#include "forceGenerators.h"
#include "physcisEngine.h"
#include "constraint.h"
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
        for (particle &p : particles)
        {
            p.accumulated_force = vec(0, 0, 0);
        }

        // Calculate gravitational forces
        for (int i = 0; i < particles.size(); i++)
        {
            for (int j = i + 1; j < particles.size(); j++)
            {
                vec force = g.calculateForce(
                    particles[i], particles[j]);

                particles[i].accumulated_force = particles[i].accumulated_force + force;
                particles[j].accumulated_force = particles[j].accumulated_force - force;
            }
        }

        // Integrate
        for (particle &p : particles)
        {
            p.move(sub_dt);
        }

        // Particle collisions
        for (int i = 0; i < particles.size(); i++)
        {
            for (int j = i + 1; j < particles.size(); j++)
            {
                particle_collision(particles[i], particles[j]);
            }
        }

        // Wall collisions
        for (particle &p : particles)
        {
            wall_collision(p);
        }

        // contraint
        this->applyConstraint();
    }
}

const vector<particle> &Engine::getParticles() const
{
    return particles;
}

void Engine::add_particle(particle p)
{
    particles.push_back(p);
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
    // 1. Collision detection
    float rad_sum = p1.radius + p2.radius;

    vec n = p1.position - p2.position;
    float distance = n.dist();

    if (distance >= rad_sum || distance == 0.0f)
        return;

    // 2. Collision normal
    n = n / distance;

    // 3. Positional correction
    float penetration = rad_sum - distance;
    float total_mass = p1.mass + p2.mass;

    p1.position = p1.position + n * (penetration * p2.mass / total_mass);
    p2.position = p2.position - n * (penetration * p1.mass / total_mass);

    // 4. Relative velocity
    vec relative_velocity = p1.velocity - p2.velocity;

    float velocity_normal = relative_velocity.dot(n);

    // Already separating
    if (velocity_normal > 0.0f)
        return;

    // 5. Calculate impulse
    float restitution = 1.0f;

    float j = -(1.0f + restitution) * velocity_normal;

    j /= (1.0f / p1.mass + 1.0f / p2.mass);

    // 6. Update velocities
    vec impulse = n * j;

    p1.velocity = p1.velocity + impulse / p1.mass;
    p2.velocity = p2.velocity - impulse / p2.mass;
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