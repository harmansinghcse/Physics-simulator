#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "particle.h"
#include "constraint.h"

using namespace std;
using namespace sf;

class renderer
{
public:
    void render_particle(
        sf::RenderWindow &window,
        const vector<unique_ptr<particle>> &particles);

    void render_constraint(
        sf::RenderWindow &window,
        const vector<unique_ptr<constraint>> &constraints);
};