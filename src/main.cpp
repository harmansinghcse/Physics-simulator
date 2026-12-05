#include <SFML/Graphics.hpp>
#include "physcisEngine.h"
#include "renderer.h"
#include <iostream>
#include <random>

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

    for (int i = 0; i < engine.particles.size() - 1; i += 2)
    {
        auto r = make_unique<rope>(engine.particles[i], engine.particles[i + 1]);

        engine.addConstraint(std::move(r));
    }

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

        window.display();
    }

    return 0;
}