#pragma once
#include "particle.h"
#include "anchor.h"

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
    anchor anch;

    rope(particle &p1, particle &p2);

    rope(particle &p1, anchor &a);

    rope(particle &p1, particle &p2, float length);

    void calculate() override;
};