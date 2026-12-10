#include <SFML/Graphics.hpp>
#include "physcisEngine.h"
#include "renderer.h"
#include "performanceMoniter.h"
#include <iostream>
#include <random>

std::mt19937 rng(42);
std::uniform_real_distribution<float> vdist(-200.0f, 20.0f);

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

    for (int i = -length / 2 + 100; i < length / 2; i += 40)
    {
        for (int j = -breadth / 2 + 100; j < breadth / 2; j += 50)
        {
            engine.add_particle(
                particle(100, 2, vec(i, j, 0), vec(vdist(rng), vdist(rng), 0)));
        }
    }

    // particle &p1 = engine.add_particle(particle(100, 10, vec(100, 100, 0), vec(20, 10, 0)));
    // particle &p2 = engine.add_particle(particle(100, 10, vec(200, 200, 0), vec(-10, 0, 0)));
    // particle &p3 = engine.add_particle(particle(100, 10, vec(300, 300, 0), vec(-1000, 200, 0)));
    // particle &p4 = engine.add_particle(particle(100, 10, vec(400, 400, 0), vec(-100, 0, 0)));
    // particle &p5 = engine.add_particle(particle(100, 10, vec(500, 500, 0), vec(-10, 0, 0)));
    // particle &anch = engine.add_particle(particle(10, vec(0, 0, 0)));

    // trail_renderer trail1(1000, 10, &p1);
    // trail_renderer trail2(1000, 10, &p2);
    // trail_renderer trail3(1000, 10, &p3);
    // trail_renderer trail4(1000, 10, &p4);
    // trail_renderer trail5(1000, 10, &p5);

    // auto grav = make_unique<gravity>(10);

    auto globGrav = make_unique<globalGravity>();

    engine.addForce(std::move(globGrav));

    // engine.addForce(std::move(grav));

    // auto con1 = make_unique<wedge>(anch, p1);
    // auto con2 = make_unique<wedge>(p2, p1);
    // auto con3 = make_unique<wedge>(p2, anch);
    // auto con4 = make_unique<wedge>(p3, p4);
    // auto con5 = make_unique<wedge>(p2, p5);
    // auto con6 = make_unique<wedge>(p5, anch);

    // engine.addConstraint(std::move(con1));
    // engine.addConstraint(std::move(con2));
    // engine.addConstraint(std::move(con3));
    // engine.addConstraint(std::move(con4));
    // engine.addConstraint(std::move(con5));
    // // engine.addConstraint(std::move(con6));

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

        // trail1.update();
        // trail2.update();
        // trail3.update();
        // trail4.update();
        // trail5.update();

        // Rendering
        window.clear(sf::Color::Black);

        const auto &particles = engine.getParticles();

        renderer.render_particle(window, particles);

        const auto &constraints = engine.getConstraint();

        renderer.render_constraint(window, constraints);
        renderer.renderPerformanceStats(window, view);

        // trail1.render_trail(window);
        // trail2.render_trail(window);
        // trail3.render_trail(window);
        // trail4.render_trail(window);
        // trail5.render_trail(window);

        window.display();

        monitor.setRenderingTime(monitor.endSection());

        monitor.setParticleCount(engine.getParticleCount());
        monitor.setCollisionChecks(engine.getCollisionCount());

        monitor.endFrame();
    }

    return 0;
}