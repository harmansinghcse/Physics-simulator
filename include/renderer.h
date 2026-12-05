#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "particle.h"

using namespace std;
using namespace sf;

class renderer
{
public:
    void render_particle(
        sf::RenderWindow &window,
        const vector<unique_ptr<particle>> &particles);
};