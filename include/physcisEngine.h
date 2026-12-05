#pragma once
#include "vec.h"
#include <vector>
#include "particle.h"
#include "forceGenerators.h"
using namespace std;

class Engine
{

private:
    vector<particle> &particles;

public:
    gravity g;

    void update();

    const vector<particle> &getParticles() const;
};