#include "renderer.h"

void renderer::render_particle(
    sf::RenderWindow &window,
    const vector<particle> &particles)
{
    for (const particle &p : particles)
    {
        sf::CircleShape circle(p.radius);

        circle.setOrigin({p.radius,
                          p.radius});

        circle.setPosition({p.position.x,
                            p.position.y});

        window.draw(circle);
    }
}