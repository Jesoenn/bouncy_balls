//
// Created by jakub on 13.09.2025.
//

#ifndef RING_H
#define RING_H
#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/System/Vector2.hpp"


class Ring {
public:
    Ring(float radius, sf::Vector2f pos);
    void draw(sf::RenderWindow* window) const;

    float getRadius() const;
    sf::Vector2f getPos() const;
    sf::CircleShape getRing();
private:
    const float radius;
    const sf::Vector2f pos;
    sf::CircleShape ring;
    void generateRing();
};



#endif //RING_H
