#pragma once
#include "particle.h"
#include <SFML/Graphics.hpp>

class constraint
{
public:
    virtual void calculate() = 0;

    virtual void drawConstraint(sf::RenderWindow &window) = 0;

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

    void drawConstraint(sf::RenderWindow &window) override;
};

class wedge : public constraint
{
public:
    float length;
    particle *p1;
    particle *p2;

    wedge(particle &p1, particle &p2);

    wedge(particle &p1, particle &p2, float length);

    void calculate() override;

    void drawConstraint(sf::RenderWindow &window) override;
};