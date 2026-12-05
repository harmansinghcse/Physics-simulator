#pragma once
#include "vec.h"
#include "particle.h"
#include <vector>
#include <memory>
using namespace std;

class force
{
public:
    virtual void calculateForce(std::vector<unique_ptr<particle>> &particles) = 0;
};

class gravity : public force
{
public:
    float G;

    gravity(float g);

    void calculateForce(std::vector<unique_ptr<particle>> &particles) override;

    vec calculateGravity(particle &p1, particle &p2);
};

class electro : public force
{
public:
    void calculateForce(std::vector<unique_ptr<particle>> &particles) override;
};

class globalGravity : public force
{
public:
    void calculateForce(std::vector<unique_ptr<particle>> &particles) override;
};