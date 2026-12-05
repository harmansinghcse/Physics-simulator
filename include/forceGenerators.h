#pragma once
#include "vec.h"
#include "particle.h"

class force
{
public:
    virtual vec calculateForce(particle p1, particle p2) = 0;

    // virtual void applyForce(particle p) = 0;
};

class gravity : public force
{
public:
    const float G = 100;

    vec calculateForce(particle p1, particle p2) override;

    //     void applyForce(particle p) override;
};

class electro : public force
{
public:
    vec calculateForce(particle p1, particle p2) override;

    // void applyForce(particle p) override;
};