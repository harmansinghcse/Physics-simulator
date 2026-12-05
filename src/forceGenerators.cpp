#include "vec.h"
#include "particle.h"
#include "forceGenerators.h"

vec gravity::calculateForce(particle p1, particle p2)
{
    float distance = p1.position.dist(p2.position);
    vec p12 = p1.position - p2.position;

    p12 = p12.unit() * (G * p1.mass * p2.mass) / (distance * distance);

    vec p21 = p12 * -1;

    p1.accumulated_force = p1.accumulated_force + p12;
    p2.accumulated_force = p2.accumulated_force + p21;

    p1.update();
    p2.update();
}