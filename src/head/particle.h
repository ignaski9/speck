//
// Created by Ignas on 26/09/2025.
//
#pragma once

#ifndef PARTICLE_H
#define PARTICLE_H

#endif //PARTICLE_H

#include "engine/engine.h"


class Particle
{
public:
    u_int64_t mass;
    sf::Vector2f vel, acc, pos;
    float radius;

    Particle() = default;
    Particle( u_int64_t m, sf::Vector2f v, sf::Vector2f a, sf::Vector2f p) {
        mass = m;
        vel = v;
        acc = a;
        pos = p;
        radius = Constants::radius;
    }

    void update(float dt) {
        vel += acc * dt;
        pos += vel * dt;
    }





};
