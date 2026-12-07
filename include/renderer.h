#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "particle.h"
#include "constraint.h"
#include "deque"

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

    void render_trails(
        sf::RenderWindow &window,
        const unique_ptr<constraint> &constraints);
};

class trail_renderer
{
private:
    particle *p;

    std::deque<sf::Vector2f> trailPoints;

    int max_points = 1000;
    int frame_count = 0;
    int frame_interval;

public:
    trail_renderer(int max, int frame_interval, particle *p);

    void update();
    void store_position(vec position);
    void render_trail(sf::RenderWindow &window);
};