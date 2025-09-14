//
// Created by jakub on 13.09.2025.
//

#include "Ball.h"

#include <iostream>
#include <random>


Ball::Ball(const float radius, const float velocity, const sf::CircleShape &ring, std::vector<Ball>& ballsPosVector):
    velocity(velocity),
    radius(radius),
    ballColor(sf::Color::White){
    generateBall(ring, ballsPosVector);
}

void Ball::draw(sf::RenderWindow *window) const {
    if (window!=nullptr) {
        window->draw(ball);

        if (!lines.empty()) {
            sf::VertexArray linesVertex(sf::PrimitiveType::Lines, lines.size());
            for (int i = 0; i < lines.size(); i++) {
                linesVertex[i] = lines[i];
            }
            window->draw(linesVertex);
        }

    } else {
        throw std::invalid_argument("Ball.cpp -> No window!");
    }
}

void Ball::move(const sf::Time deltaTime) {
    float x = ball.getPosition().x + std::cos(angle.asRadians())*velocity*deltaTime.asSeconds();
    float y = ball.getPosition().y + std::sin(angle.asRadians())*velocity*deltaTime.asSeconds();
    ball.setPosition({x,y});

    for (int i = 1; i<lines.size(); i+=2) {
        lines[i].position = getPos();
    }
}

void Ball::move(const float units) {
    const float tmp = velocity;
    velocity = units;

    move(sf::seconds(1));
    velocity = tmp;
}

void Ball::generateLine(sf::Vector2f originPoint) {
    //Move contact point radius further than the ball currently is (contact point would be in air)
    float contactX = getPos().x + std::cos(angle.asRadians())*radius;
    float contactY = getPos().y + std::sin(angle.asRadians())*radius;

    lines.emplace_back(sf::Vector2f(contactX, contactY), ballColor);
    lines.emplace_back(getPos(), ballColor);
}

void Ball::deleteLine(const int i) {
    if (i%2==0 && i<lines.size()) {
        lines.erase(lines.begin()+i);
        lines.erase(lines.begin()+i);
    } else {
        throw std::invalid_argument("Ball.cpp -> cannot delete line at index "+std::to_string(i));
    }
}

float Ball::getVelocity() const {
    return velocity;
}

sf::Angle Ball::getAngle() const {
    return angle;
}

float Ball::getRadius() const {
    return radius;
}

sf::Vector2f Ball::getPos() const {
    return ball.getPosition()+sf::Vector2f(radius,radius);
}

std::vector<sf::Vertex> Ball::getLines() const {
    return lines;
}

void Ball::setAngle(const sf::Angle angle) {
    this->angle = angle;
}

void Ball::setVelocity(float velocity) {
    this->velocity=velocity;
}

void Ball::setPos(sf::Vector2f pos) {
    ball.setPosition(pos-sf::Vector2f(radius,radius));
}

void Ball::generateBall(const sf::CircleShape &ring, std::vector<Ball>& ballsPosVector) {
    const float ringRadius = ring.getRadius();
    const sf::Vector2f ringPos = ring.getPosition() + sf::Vector2f(ringRadius, ringRadius); //ring.getPosition -> top left

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> distR(0, ringRadius-radius);
    std::uniform_real_distribution<float> distAngle(0, 2*3.14); //generate radians


    sf::Vector2f ballPos;
    float angle = 0;
    bool intersectsBall;
    do {
        intersectsBall = false;
        const float r = distR(gen);
        angle = distAngle(gen);
        ballPos = {ringPos.x + r * std::cos(angle), ringPos.y + r * std::sin(angle)};

        for (Ball& i: ballsPosVector) {
            sf::Vector2f diff = {ballPos.x-i.getPos().x,ballPos.y-i.getPos().y};

            float distance = std::sqrt(diff.x*diff.x + diff.y*diff.y);
            if (distance <= 2*radius) {
                std::cout<<"Ball.cpp -> generateBall(): intersects other ball"<<std::endl;
                intersectsBall = true;
                break;
            }
        }

    }while (intersectsBall);
    std::cout<<"Ball.cpp -> generateBall(): X: "<<ballPos.x<<"\t"<<"Y: "<<ballPos.y<<std::endl;


    ballColor = generateColor();
    ball = sf::CircleShape(radius, 30);
    ball.setFillColor(ballColor);
    ball.setPosition(ballPos - sf::Vector2f(radius,radius));  //top left - radius = middle

    //Generate lines within 30 degrees of each other
    for (int i =0; i<3; i++) {
        lines.emplace_back(sf::Vector2f(ringPos.x + ringRadius * std::cos(angle), ringPos.y + ringRadius * std::sin(angle)), ballColor);
        lines.emplace_back(getPos(), ballColor);
        angle += 0.523598f;
    }

    //Generate movement direction
    this->angle = sf::radians(distAngle(gen));
}

sf::Color Ball::generateColor() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(128, 255);

    return sf::Color(dist(gen), dist(gen), dist(gen));
}
