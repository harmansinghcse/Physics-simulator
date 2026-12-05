#pragma once
#include "vec.h"
#include "particle.h"
#include <vector>
using namespace std;

class force
{
public:
    virtual void calculateForce(vector<particle> &particles) = 0;
};

class gravity : public force
{
public:
    float G;

    gravity(float g);

    void calculateForce(vector<particle> &particles) override;

    vec calculateGravity(particle &p1, particle &p2);
};

class electro : public force
{
public:
    void calculateForce(vector<particle> &particles) override;
};