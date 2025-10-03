//
// Created by Ignas on 26/09/2025.
//

#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H

#endif //PARTICLE_SYSTEM_H

#include "particle.h"
#include "engine/engine.h"
#include "constants.h"

class ParticleSystem
{
public:
    std::vector<Particle> particles;
    std::unordered_map<size_t, std::vector<Particle*>> hashGrid;

    void updateHashGrid() {
        hashGrid.clear();
        for (auto& p : particles) {
            insertParticle(&p);
        }
    }

    void calculateGravitySlow(Particle* p1, Particle* p2) {
        sf::Vector2f R = calculateR(p1->pos, p2->pos);

            if (R.x == 0 && R.y == 0) return;

        float r = sqrt(R.x * R.x + R.y * R.y);
        float scale = 1/(r*r*r);
        p1->acc += Constants::GRAV_CONST * R * static_cast<float>(p2->mass) * scale;
        p2->acc -= Constants::GRAV_CONST * R * static_cast<float>(p1->mass) * scale;
        }

    void applyGravitySlow() {
        for (std::size_t i = 0; i < particles.size(); ++i) {
            for (std::size_t j = i + 1; j < particles.size(); ++j) {
                calculateGravitySlow(&particles[i], &particles[j]);
            }
        }
    }

    void applyForces(float dt) {
        for (auto& p : particles) {
            p.acc = {0.0f, 0.0f};
        }
        applyGravitySlow();
        for (auto& p : particles) {
            p.update(dt);
        }

    updateHashGrid();
    }


    void collisionTransfer(Particle* a, Particle* b) {
    }


    void insertParticle(Particle* p) {
        sf::Vector2i cellPos = vec2FToVec2ICell(p->pos);
        hashGrid[ cellToHash(cellPos)].push_back(p);
    }

    void checkCollisions() {
        for (auto& [hash, bucket] : hashGrid) {
            for (size_t i = 0; i < bucket.size(); i++) {
                Particle* a = bucket[i];

                for (size_t j = i+1; j < bucket.size(); j++) {
                    Particle* b = bucket[j];

                    float dx = a->pos.x - b->pos.x;
                    float dy = a->pos.y - b->pos.y;
                    float r = a->radius + b->radius;
                    if (dx*dx+ dy*dy < r*r) {
                        collisionTransfer(a, b);
                    }
                }

                sf::Vector2i cellPos = vec2FToVec2ICell(a->pos);
            }
        }
    }

    explicit ParticleSystem(int n) {
        particles.reserve(n);
        for (int i =0; i < n; i++) {
            particles.emplace_back(
                 Constants::MASS,
                 sf::Vector2f{},                // vel
                 sf::Vector2f{},                // acc
                 sf::Vector2f{50.f + 200.0f * static_cast<float>(i),
                     300.f * static_cast<float>(std::cos(i*69) )} // pos
             );
        }
        updateHashGrid();
    }

    void draw(sf::RenderWindow& window) {
        for (const auto& p : particles) {
            sf::CircleShape shape(p.radius);
            shape.setFillColor(sf::Color::White);
            shape.setPosition(p.pos);
            window.draw(shape);
        }

    }


};
