#ifndef GRAPHIC_HPP
#define GRAPHIC_HPP

#include <SFML/Graphics.hpp>

class Graphic {
public:
    Graphic();
    ~Graphic();
    void run();

private:
    sf::RenderWindow *window;
    sf::CircleShape *playerShape;
};

#endif // GRAPHIC_HPP
