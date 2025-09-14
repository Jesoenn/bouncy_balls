//
// Created by jakub on 13.09.2025.
//

#ifndef SIMULATION_H
#define SIMULATION_H
#include "Ball.h"
#include "Ring.h"
#include "SFML/Graphics.hpp"


class Simulation {
public:
    Simulation(sf::RenderWindow* window, int balls, float velocity);
    void setUp();
    void start();
private:
    int balls;
    const float velocity;
    sf::RenderWindow* window;

    std::vector<Ball> ballsVector;
    Ring* ring;

    void checkRingCollisions(Ball& ball, sf::Vector2f oldBallPos) const;
    void checkBallCollisions(Ball& ball, sf::Vector2f oldBallPos);
    void checkLineCollisions(const Ball& ball);
    void move(sf::Time deltaTime);
};



#endif //SIMULATION_H
