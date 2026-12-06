#include "constraint.h"
#include <SFML/Graphics.hpp>
using namespace std;

// rope implimentation

rope::rope(particle &p1, particle &p2)
    : length(p1.position.dist(p2.position)), p1(&p1), p2(&p2)
{
}

rope::rope(particle &p1, particle &p2, float length)
    : length(length), p1(&p1), p2(&p2)
{
}

void rope::calculate()
{
    vec n = p2->position - p1->position;
    float separation = n.dist();

    if (separation < 1e-6f)
        return;

    n = n / separation;

    float invMass1 = p1->invmass;
    float invMass2 = p2->invmass;
    float totalInvMass = invMass1 + invMass2;

    if (totalInvMass == 0)
        return;

    // Position correction: rope cannot stretch
    if (separation > length)
    {
        float error = separation - length;

        p1->position = p1->position +
                       n * error * (invMass1 / totalInvMass);

        p2->position = p2->position -
                       n * error * (invMass2 / totalInvMass);
    }

    // Velocity correction
    vec relativeVelocity = p2->velocity - p1->velocity;
    float radialVelocity = relativeVelocity.dot(n);

    if (radialVelocity > 0)
    {
        p1->velocity = p1->velocity +
                       n * radialVelocity * (invMass1 / totalInvMass);

        p2->velocity = p2->velocity -
                       n * radialVelocity * (invMass2 / totalInvMass);
    }
}

void rope::drawConstraint(sf::RenderWindow &window)
{
    std::array line = {
        sf::Vertex{sf::Vector2f(p1->position.x, p1->position.y), sf::Color::Red},
        sf::Vertex{sf::Vector2f(p2->position.x, p2->position.y), sf::Color::Red}};

    window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
}

// wedge implimentations
wedge::wedge(particle &p1, particle &p2)
    : length(p1.position.dist(p2.position)), p1(&p1), p2(&p2)
{
}

wedge::wedge(particle &p1, particle &p2, float length)
    : length(length), p1(&p1), p2(&p2)
{
}

void wedge::calculate()
{
    vec n = p2->position - p1->position;
    float separation = n.dist();

    if (separation < 1e-6f)
        return;

    n = n / separation;

    float invMass1 = p1->invmass;
    float invMass2 = p2->invmass;
    float totalInvMass = invMass1 + invMass2;

    if (totalInvMass == 0)
        return;

    // Position correction: rope cannot stretch
    float error = separation - length;

    p1->position = p1->position +
                   n * error * (invMass1 / totalInvMass);

    p2->position = p2->position -
                   n * error * (invMass2 / totalInvMass);

    // Velocity correction

    vec relativeVelocity = p2->velocity - p1->velocity;
    float radialVelocity = relativeVelocity.dot(n);

    p1->velocity = p1->velocity +
                   n * radialVelocity * (invMass1 / totalInvMass);

    p2->velocity = p2->velocity -
                   n * radialVelocity * (invMass2 / totalInvMass);
}

void wedge::drawConstraint(sf::RenderWindow &window)
{
    sf::Vector2f a(p1->position.x, p1->position.y);
    sf::Vector2f b(p2->position.x, p2->position.y);

    sf::Vector2f delta = b - a;

    float distance = std::sqrt(delta.x * delta.x + delta.y * delta.y);

    if (distance < 0.001f)
        return;

    float angle = std::atan2(delta.y, delta.x) * 180.0f / 3.14159265f;

    // Main rod
    sf::RectangleShape rod(sf::Vector2f(distance, 6.0f));
    rod.setOrigin(sf::Vector2f(0, 3.0f));
    rod.setPosition(a);
    rod.setRotation(sf::degrees(angle));
    rod.setFillColor(sf::Color(180, 190, 210));

    // Joint circles
    sf::CircleShape joint1(5.0f);
    joint1.setOrigin(sf::Vector2f(5, 5));
    joint1.setPosition(a);
    joint1.setFillColor(sf::Color(240, 180, 60));

    sf::CircleShape joint2(5.0f);
    joint2.setOrigin(sf::Vector2f(5, 5));
    joint2.setPosition(b);
    joint2.setFillColor(sf::Color(240, 180, 60));

    window.draw(rod);
    window.draw(joint1);
    window.draw(joint2);
}
