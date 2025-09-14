//
// Created by jakub on 13.09.2025.
//

#include "Ring.h"

Ring::Ring(const float radius, const sf::Vector2f pos):
    radius(radius),
    pos(pos){
    generateRing();
}

void Ring::draw(sf::RenderWindow *window) const {
    if (window!=nullptr) {
        window->draw(ring);
    } else {
        throw std::invalid_argument("Ring.cpp -> No window!");
    }
}

float Ring::getRadius() const {
    return radius;
}

sf::Vector2f Ring::getPos() const {
    return pos;
}

sf::CircleShape Ring::getRing() {
    return ring;
}

void Ring::generateRing() {
    ring = sf::CircleShape(radius, 75);
    ring.setFillColor(sf::Color::Transparent);
    ring.setOutlineColor(sf::Color::White);
    ring.setOutlineThickness(5);
    ring.setPosition(pos-sf::Vector2f(radius,radius));  //top left - radius = middle
}
