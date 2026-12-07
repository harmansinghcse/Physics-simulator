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

    particle &p1 = engine.add_particle(particle(100, 10, vec(200, 100, 0), vec(20, 10, 0)));
    particle &p2 = engine.add_particle(particle(100, 10, vec(200, 200, 0), vec(-10, 0, 0)));
    particle &anch = engine.add_particle(particle(10, vec(0, 0, 0)));

    trail_renderer trail1(1000, 10, &p1);

    auto grav = make_unique<gravity>(10);

    auto globGrav = make_unique<globalGravity>();

    engine.addForce(std::move(globGrav));

    engine.addForce(std::move(grav));

    auto con2 = make_unique<wedge>(p2, p1);
    auto con1 = make_unique<rope>(anch, p1);
    // auto con3 = make_unique<rope>(anch, p2);

    engine.addConstraint(std::move(con2));
    engine.addConstraint(std::move(con1));
    // engine.addConstraint(std::move(con3));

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

        trail1.update();

        // Rendering
        window.clear(sf::Color::Black);

        const auto &particles = engine.getParticles();

        renderer.render_particle(window, particles);

        const auto &constraints = engine.getConstraint();

        renderer.render_constraint(window, constraints);

        trail1.render_trail(window);

        window.display();
    }

    return 0;
}