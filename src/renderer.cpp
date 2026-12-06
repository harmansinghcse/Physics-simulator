#include "renderer.h"
void renderer::render_particle(
    sf::RenderWindow &window,
    const vector<unique_ptr<particle>> &particles)
{
    for (const auto &p : particles)
    {
        sf::CircleShape circle(p->radius);

        circle.setOrigin({p->radius, p->radius});

        circle.setPosition({p->position.x,
                            p->position.y});

        window.draw(circle);
    }
}

void renderer::render_constraint(
    sf::RenderWindow &window,
    const vector<unique_ptr<constraint>> &constraints)
{
    for (const auto &c : constraints)
    {
        c->drawConstraint(window);
    }
}