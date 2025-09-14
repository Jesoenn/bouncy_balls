//
// Created by jakub on 13.09.2025.
//

#ifndef BALL_H
#define BALL_H
#include "SFML/Graphics.hpp"


class Ball {
public:
    Ball(float radius, float velocity, const sf::CircleShape &ring, std::vector<Ball>& ballsPosVector);
    void draw(sf::RenderWindow* window) const;
    void move(sf::Time deltaTime);
    void move(float units);
    void generateLine(sf::Vector2f originPoint);
    void deleteLine(int i);

    //Getters
    float getVelocity() const;
    sf::Angle getAngle() const;
    float getRadius() const;
    sf::Vector2f getPos() const;
    std::vector<sf::Vertex> getLines() const;

    //Setters
    void setAngle(sf::Angle angle);
    void setVelocity(float velocity);
    void setPos(sf::Vector2f pos);


private:
    //Movement
    float velocity;
    sf::Angle angle;
    //Position
    float radius;

    sf::CircleShape ball;
    std::vector<sf::Vertex> lines;
    sf::Color ballColor;

    void generateBall(const sf::CircleShape &ring, std::vector<Ball>& ballsPosVector);

    static sf::Color generateColor();
};


#endif //BALL_H
