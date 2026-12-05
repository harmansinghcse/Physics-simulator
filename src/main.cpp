#include <SFML/Graphics.hpp>
#include "physcisEngine.h"
#include "renderer.h"
#include <iostream>
#include <random>
#include <deque>
#include "anchor.h"

std::mt19937 rng(42);
std::uniform_real_distribution<float> vdist(-7.0f, 7.0f);

int main()
{
    const int length = 1200;
    const int breadth = 800;
    sf::RenderWindow window(
        sf::VideoMode({length, breadth}),
        "Physics Simulator");

    sf::View view;
    view.setSize({static_cast<float>(length),
                  static_cast<float>(breadth)});

    view.setCenter({0.0f, 0.0f});

    window.setView(view);

    Engine engine;
    engine.setBounds(length, breadth);
    renderer renderer;

    for (int i = -length / 2 + 100; i < length / 2; i += 500)
    {
        for (int j = -breadth / 2 + 100; j < breadth / 2; j += 500)
        {
            engine.add_particle(
                particle(100, 10, vec(i, j, 0), vec(vdist(rng), vdist(rng), 0)));
        }
    }

    particle &p1 = engine.add_particle(particle(100, 10, vec(100, 100, 0), vec(80, 0, 0)));
    particle &p2 = engine.add_particle(particle(100, 10, vec(200, 200, 0), vec(-10, 0, 0)));

    anchor anch(vec(0, 0, 0));

    auto grav = make_unique<gravity>(10);

    auto globGrav = make_unique<globalGravity>();

    engine.addForce(std::move(globGrav));

    engine.addForce(std::move(grav));

    auto con1 = make_unique<rope>(p1, anch);
    auto con2 = make_unique<rope>(p2, p1);

    engine.addConstraint(std::move(con1));
    engine.addConstraint(std::move(con2));

    deque<sf::Vector2f> trailPoints;
    int max_points = 2500;
    int frame_count = 0;

    while (window.isOpen())
    {
        // Handle events
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto *resized =
                    event->getIf<sf::Event::Resized>())
            {
                view.setSize({static_cast<float>(resized->size.x),
                              static_cast<float>(resized->size.y)});

                engine.setBounds(resized->size.x, resized->size.y);

                view.setCenter({0.0f, 0.0f});

                window.setView(view);
            }
        }

        // Physics update
        engine.update();

        // Rendering
        window.clear(sf::Color::Black);

        const auto &particles = engine.getParticles();

        renderer.render_particle(window, particles);

        if (frame_count % 10 == 0)
        {
            trailPoints.push_front({p2.position.x, p2.position.y});

            if (trailPoints.size() > max_points)
            {
                trailPoints.pop_back(); // Remove the oldest point
            }
        }

        sf::VertexArray trail(sf::PrimitiveType::LineStrip);

        for (size_t i = 0; i < trailPoints.size(); i++)
        {
            float ratio = 1.0f -
                          static_cast<float>(i) / (trailPoints.size() - 1);

            std::uint8_t alpha = static_cast<std::uint8_t>(255 * ratio);

            trail.append(sf::Vertex{
                trailPoints[i],
                sf::Color(0, 255, 255, alpha)});
        }

        window.draw(trail);

        std::array line1 = {
            sf::Vertex{sf::Vector2f(anch.position.x, anch.position.y), sf::Color::Red},
            sf::Vertex{sf::Vector2f(p1.position.x, p1.position.y), sf::Color::Red}};

        window.draw(line1.data(), line1.size(), sf::PrimitiveType::Lines);

        std::array line2 = {
            sf::Vertex{sf::Vector2f(p1.position.x, p1.position.y), sf::Color::Red},
            sf::Vertex{sf::Vector2f(p2.position.x, p2.position.y), sf::Color::Red}};

        window.draw(line1.data(), line1.size(), sf::PrimitiveType::Lines);
        window.draw(line2.data(), line2.size(), sf::PrimitiveType::Lines);

        window.display();
    }

    return 0;
}