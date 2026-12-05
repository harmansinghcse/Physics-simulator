#pragma once
#include "particle.h"

class constraint
{
public:
    virtual void calculate() = 0;

    virtual ~constraint() = default;
};

class rope : public constraint
{
public:
    float length;
    particle *p1;
    particle *p2;

    rope(particle &p1, particle &p2);

    rope(particle &p1, particle &p2, float length);

    void calculate() override;
};