#include <SFML/Graphics.hpp>
#include "physcisEngine.h"
#include "renderer.h"
#include "performanceMoniter.h"
#include <iostream>
#include <random>

std::mt19937 rng(42);
std::uniform_real_distribution<float> vdist(-200.0f, 20.0f);
std::uniform_real_distribution<float> vdist2(-600.0f, 600.0f);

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

    PerformanceMonitor monitor;
    monitor.startCSV("performance.csv");
    renderer renderer;
    renderer.setPerformanceMonitor(monitor);

    const int particleCount = 100;

    for (int i = 0; i < particleCount; i++)
    {
        engine.add_particle(
            particle(100, 10, vec(vdist2(rng), vdist2(rng), 0), vec(vdist(rng), vdist(rng), 0)));
    }

    auto globGrav = make_unique<globalGravity>();

    engine.addForce(std::move(globGrav));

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

        monitor.beginFrame();

        // Physics update
        monitor.beginSection();
        engine.update();
        monitor.setPhysicsTime(monitor.endSection());

        monitor.beginSection();

        // Rendering
        window.clear(sf::Color::Black);

        const auto &particles = engine.getParticles();

        renderer.render_particle(window, particles);

        const auto &constraints = engine.getConstraint();

        renderer.render_constraint(window, constraints);
        renderer.renderPerformanceStats(window, view);

        window.display();

        monitor.setRenderingTime(monitor.endSection());

        monitor.setParticleCount(engine.getParticleCount());
        monitor.setCollisionChecks(engine.getCollisionCount());

        monitor.endFrame();
    }

    return 0;
}