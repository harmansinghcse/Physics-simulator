#include "vec.h"
#include "particle.h"
#include "forceGenerators.h"
#include <cmath>

vec gravity::calculateForce(particle p1, particle p2)
{
    float distance = p1.position.dist(p2.position);
    vec p12 = p2.position - p1.position;
    float rad_sum = p1.radius + p2.radius;
    float r2 = distance + rad_sum * rad_sum;

    p12 = p12.unit() * (G * p1.mass * p2.mass) / (r2 * sqrt(r2));

    return p12;
}