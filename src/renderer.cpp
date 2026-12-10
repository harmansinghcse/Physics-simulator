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

void renderer::render_trails(
    sf::RenderWindow &window,
    const unique_ptr<constraint> &p)
{
}

// trail renderer
trail_renderer::trail_renderer(int max, int frame_interval, particle *p)
    : p(p), max_points(max), frame_interval(frame_interval)
{
}

void trail_renderer::store_position(vec position)
{
    trailPoints.push_front(
        sf::Vector2f(position.x, position.y));

    if (trailPoints.size() > max_points)
        trailPoints.pop_back();
}

void trail_renderer::update()
{
    if (!p)
        return;

    frame_count++;

    if (frame_count < frame_interval)
        return;

    frame_count = 0;

    store_position(p->position);
}

void trail_renderer::render_trail(sf::RenderWindow &window)
{
    if (trailPoints.size() < 2)
        return;

    sf::VertexArray trail(sf::PrimitiveType::LineStrip);

    for (size_t i = 0; i < trailPoints.size(); i++)
    {
        float ratio = 1.0f -
                      static_cast<float>(i) /
                          static_cast<float>(trailPoints.size() - 1);

        std::uint8_t alpha = static_cast<std::uint8_t>(255 * ratio);

        trail.append(sf::Vertex{
            trailPoints[i],
            sf::Color(0, 255, 255, alpha)});
    }

    window.draw(trail);
}

void renderer::setPerformanceMonitor(PerformanceMonitor &monitor)
{
    this->monitor = &monitor;
}

void renderer::renderPerformanceStats(sf::RenderWindow &window, const sf::View &view)
{
    if (!monitor)
        return;

    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/consola.ttf"))
        return;

    sf::Text text(font);
    text.setCharacterSize(16);
    text.setFillColor(sf::Color::White);

    std::string stats =
        "Particles: " + std::to_string(monitor->getParticleCount()) +
        "\nFPS: " + std::to_string((int)monitor->getFPS()) +
        "\nAverage FPS: " + std::to_string((int)monitor->getAverageFPS()) +
        "\n1% Low FPS: " + std::to_string((int)monitor->getOnePercentLowFPS()) +
        "\nFrame Time: " + std::to_string(monitor->getFrameTime()) + " ms" +
        "\nPhysics: " + std::to_string(monitor->getPhysicsTime()) + " ms" +
        "\nCollision: " + std::to_string(monitor->getCollisionTime()) + " ms" +
        "\nConstraints: " + std::to_string(monitor->getConstraintTime()) + " ms" +
        "\nRendering: " + std::to_string(monitor->getRenderingTime()) + " ms" +
        "\nCollision Checks: " + std::to_string(monitor->getCollisionChecks());

    float x = view.getCenter().x - view.getSize().x / 2.f;
    float y = view.getCenter().y - view.getSize().y / 2.f;

    text.setString(stats);
    text.setPosition({x + 20.f, y + 20.f});
    window.draw(text);
}