#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include<iostream>

#include "head/particle_system.h"

int main()
{
    sf::Clock clock;


    auto window = sf::RenderWindow(sf::VideoMode({800u, 400u}), "speck");
    window.setFramerateLimit(144);

    ParticleSystem particleSystem(3);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }
        float dt = clock.restart().asSeconds();

        particleSystem.updateHashGrid();
        particleSystem.applyForces(dt);

        window.clear();
        particleSystem.draw(window);
        for (size_t i = 0; i < particleSystem.particles.size(); i++) {
            auto& p = particleSystem.particles[i];
            std::cout << "Particle " << i
                      << " pos=(" << p.pos.x << "," << p.pos.y << ") "
                      << "vel=(" << p.vel.x << "," << p.vel.y << ") "
                      << "acc=(" << p.acc.x << "," << p.acc.y << ")\n";
        }
        window.display();
    }
}
