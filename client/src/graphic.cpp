#include "../include/graphic.hpp"
#include <SFML/Graphics.hpp>

Graphic::Graphic() {
    window = new sf::RenderWindow(sf::VideoMode(800, 600), "Jetpack Game");

    playerShape = new sf::CircleShape(50);
    playerShape->setFillColor(sf::Color::Green);
    playerShape->setPosition(375, 275);
}

Graphic::~Graphic() {
    delete window;
    delete playerShape;
}

void Graphic::run() {
    while (window->isOpen()) {
        sf::Event event;
        while (window->pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window->close();
        }
        window->clear(sf::Color::Black);
        window->draw(*playerShape);
        window->display();
    }
}
