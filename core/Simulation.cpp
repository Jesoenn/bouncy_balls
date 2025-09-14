//
// Created by jakub on 13.09.2025.
//

#include "Simulation.h"

#include <cmath>

#include "Ball.h"
#include "Ring.h"

Simulation::Simulation(sf::RenderWindow *window, const int balls, float velocity):
    balls(balls),
    velocity(velocity),
    ring(nullptr){
    this->window = window;
}

void Simulation::start() {
    sf::Clock clock;
    clock.restart();
    sf::Time start = clock.getElapsedTime();

    while (window->isOpen()) {
        if (const std::optional event = window->pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window->close();
            }
        }
        sf::Time deltaTime = clock.getElapsedTime()-start;
        start=clock.getElapsedTime();

        //test
        move(deltaTime);

        window->clear();

        //draw
        ring->draw(window);
        for(const Ball& i: ballsVector) {
            i.draw(window);
        }

        window->display();

    }
}

void Simulation::checkRingCollisions(Ball& ball, sf::Vector2f oldBallPos) const {
    float x = ball.getPos().x - ring->getPos().x;
    float y = ball.getPos().y - ring->getPos().y;
    float distance = std::sqrt(x*x + y*y);
    //Collision with ring
    if (distance >= ring->getRadius()-ball.getRadius()) {
        ball.generateLine(ball.getPos());
        ball.setPos(oldBallPos);

        //"Contact" position. In reality ball is still in bounds, what cannot be seen in low velocities.
        sf::Vector2f normal = ball.getPos() - ring->getPos();
        distance = std::sqrt(normal.x*normal.x + normal.y*normal.y);
        normal /= distance;

        const float vx = std::cos(ball.getAngle().asRadians())*ball.getVelocity();
        const float vy = std::sin(ball.getAngle().asRadians())*ball.getVelocity();

        const float scalar = vx*normal.x + vy*normal.y;
        const sf::Vector2f vReflected = {vx-2*scalar*normal.x, vy-2*scalar*normal.y};

        const float newAngle = std::atan2(vReflected.y, vReflected.x);
        ball.setAngle(sf::radians(newAngle));
    }
}

void Simulation::checkBallCollisions(Ball &ball, sf::Vector2f oldBallPos) {
    for (Ball& i : ballsVector) {
        if (i.getPos() == ball.getPos()) {
            continue;
        }
        float x = ball.getPos().x - i.getPos().x;
        float y = ball.getPos().y - i.getPos().y;
        float distance = std::sqrt(x*x + y*y);

        if (distance <= i.getRadius()+ball.getRadius() ) {
            sf::Vector2f normal = ball.getPos()-i.getPos(); //x2 i, x1 ball
            normal /= distance; //normalized

            sf::Vector2f v1 = {ball.getVelocity()*std::cos(ball.getAngle().asRadians()), ball.getVelocity()*std::sin(ball.getAngle().asRadians())};
            sf::Vector2f v2 = {i.getVelocity()*std::cos(i.getAngle().asRadians()), i.getVelocity()*std::sin(i.getAngle().asRadians())};
            sf::Vector2f vRel = v1 - v2;
            float vAlongNormal = vRel.x*normal.x + vRel.y*normal.y;

            if (vAlongNormal > 0) {
                continue;
            }

            v1 = v1 - vAlongNormal*normal;
            v2 = v2 + vAlongNormal*normal;

            //Constant velocity!
            v1 /= std::sqrt(v1.x * v1.x + v1.y * v1.y);
            v2 /= std::sqrt(v2.x * v2.x + v2.y * v2.y);
            v1 *= ball.getVelocity();
            v2 *= i.getVelocity();

            float alfa = std::atan2(v1.y, v1.x);
            ball.setAngle(sf::radians(alfa));
            alfa = std::atan2(v2.y, v2.x);
            i.setAngle(sf::radians(alfa));

            //position correction
            float penetration = (ball.getRadius() + i.getRadius()) - distance;
            ball.setPos(ball.getPos() + 0.5f * penetration * normal);
            i.setPos(i.getPos() - 0.5f * penetration * normal);
        }
    }
}

void Simulation::checkLineCollisions(const Ball &ball) {
    //for each ball and its line
    for (int iB = 0; iB<ballsVector.size(); iB++) {
        if (ballsVector[iB].getPos() == ball.getPos()) {
            continue;
        }

        std::vector<sf::Vertex> lines = ballsVector[iB].getLines();
        for (int iL =0; iL<lines.size(); iL+=2) {
            sf::Vector2f ab = lines[iL+1].position - lines[iL].position; //vector AB
            sf::Vector2f ap = ball.getPos() - lines[iL].position; //vector AP

            float abSquared = ab.x * ab.x + ab.y * ab.y; //AB^2
            float apScalarAb = ap.x * ab.x + ap.y * ab.y;    //scalar AP*AB
            float t = apScalarAb/abSquared;

            if(t<0.f) {
                t = 0.f;
            } else if(t>1.f) {
                t = 1.f;
            }
            sf::Vector2f closestPoint = lines[iL].position + t*ab; //closest point to my ball on segment
            sf::Vector2f difference = ball.getPos()-closestPoint;
            float distance = std::sqrt(difference.x * difference.x + difference.y * difference.y);
            if (distance<ball.getRadius()) {
                ballsVector[iB].deleteLine(iL);
                lines.erase(lines.begin()+iL);
                lines.erase(lines.begin()+iL);
                iL-=2;

                if (lines.empty()) {
                    ballsVector.erase(ballsVector.begin()+iB);
                    iB--;
                }
            }
        }
    }
}

void Simulation::move(sf::Time deltaTime) {
    for (Ball& i: ballsVector) {
        sf::Vector2f oldBallPos = i.getPos();
        i.move(deltaTime);
        checkRingCollisions(i, oldBallPos);
        checkBallCollisions(i, oldBallPos);
        checkLineCollisions(i);
    }
}

void Simulation::setUp() {
    ring = new Ring(300, {static_cast<float>(window->getSize().x) / 2, static_cast<float>(window->getSize().y) / 2});

    for (int i=0; i<balls; i++) {
        ballsVector.emplace_back(20, velocity, ring->getRing(), ballsVector);
    }
}
