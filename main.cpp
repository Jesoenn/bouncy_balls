#include <SFML/Graphics.hpp>

#include "core/Ring.h"
#include "core/Simulation.h"


int main() {
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;

    sf::RenderWindow* window = new sf::RenderWindow(sf::VideoMode({1600,800}),"Bouncy balls",sf::Style::Default, sf::State::Windowed, settings);

    Simulation simulation(window, 50, 200);
    simulation.setUp();
    simulation.start();

    delete window;
    return 0;
}
