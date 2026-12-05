#include "constraint.h"

rope::rope(particle &p1, particle &p2) : length(p1.position.dist(p2.position)), p1(&p1), p2(&p2)
{
}

rope::rope(particle &p1, particle &p2, float length) : length(length), p1(&p1), p2(&p2)
{
}

void rope::calculate()
{
    vec n = (p2->position - p1->position);
    float sepration = n.dist();
    n = n.unit();

    if (sepration <= length)
        return;

    float total_mass = p1->mass + p2->mass;

    p1->position = p1->position + n * (sepration - length) * p1->mass / total_mass;
    p2->position = p2->position - n * (sepration - length) * p2->mass / total_mass;
}
