//
// Created by Ignas on 26/09/2025.
//
#pragma once

#ifndef ENGINE_H
#define ENGINE_H

#endif //ENGINE_H

#include <SFML/Graphics.hpp>
#include "../constants.h"


inline sf::Vector2i vec2fToI(sf::Vector2f vec2f)
{
    return {static_cast<int>(vec2f.x) , static_cast<int>(vec2f.y)};
}

inline sf::Vector2i vec2FToVec2ICell(sf::Vector2f vec2f)
{
    return{
            static_cast<int>(std::floor(vec2f.x / Constants::cellSize)),
            static_cast<int>(std::floor(vec2f.y / Constants::cellSize))
          };
}
inline size_t cellToHash(sf::Vector2i vec2i) {
    return (std::hash<int>{}(vec2i.x) ^ (std::hash<int>{}(vec2i.y) << 1));
}

inline sf::Vector2f calculateR(sf::Vector2f pos1, sf::Vector2f pos2) {
    return(pos2-pos1);
}