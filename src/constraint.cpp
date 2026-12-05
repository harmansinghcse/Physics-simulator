
#include "constraint.h"
#include <iostream>
#include <cmath>
using namespace std;

rope::rope(particle &p1, particle &p2)
    : length(p1.position.dist(p2.position)), p1(&p1), p2(&p2)
{
}

rope::rope(particle &p1, anchor &anch)
    : length(p1.position.dist(anch.position)), p1(&p1), anch(anch)
{
    p2 = nullptr;
}

rope::rope(particle &p1, particle &p2, float length)
    : length(length), p1(&p1), p2(&p2)
{
}

void rope::calculate()
{
    vec n;

    if (p2 != nullptr)
        n = p2->position - p1->position;
    else
        n = anch.position - p1->position;

    float separation = n.dist();

    if (separation == 0)
        return;

    // Normalize direction
    n = n / separation;

    // Position correction
    if (separation > length)
    {
        float error = separation - length;

        if (p2 != nullptr)
        {
            float invMass1 = 1.0f / p1->mass;
            float invMass2 = 1.0f / p2->mass;

            float totalInvMass = invMass1 + invMass2;

            p1->position = p1->position +
                           n * error * (invMass1 / totalInvMass);

            p2->position = p2->position -
                           n * error * (invMass2 / totalInvMass);
        }
        else
        {
            p1->position = p1->position + n * error;
        }
    }

    // Velocity correction
    // Only when the rope is taut (or nearly taut)
    if (separation < length - 0.0001f)
        return;

    if (p2 != nullptr)
    {
        vec relativeVelocity = p2->velocity - p1->velocity;

        float radialVelocity = relativeVelocity.dot(n);

        // Remove separating velocity
        if (radialVelocity > 0)
        {
            float invMass1 = 1.0f / p1->mass;
            float invMass2 = 1.0f / p2->mass;

            float totalInvMass = invMass1 + invMass2;

            p1->velocity = p1->velocity +
                           n * radialVelocity * (invMass1 / totalInvMass);

            p2->velocity = p2->velocity -
                           n * radialVelocity * (invMass2 / totalInvMass);
        }
    }
    else
    {
        // n points from particle towards anchor
        // Therefore -n points outwards

        vec outward = n * -1.0f;

        float radialVelocity = p1->velocity.dot(outward);

        if (radialVelocity > 0)
        {
            p1->velocity = p1->velocity -
                           outward * radialVelocity;
        }
    }
}
