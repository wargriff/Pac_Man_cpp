#include <iostream>
#include <SFML/Graphics.hpp>
#include "PacMan.h"
#include <optional>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800,600 }), "Pac-Man");

    PacMan pac;

    sf::Clock clock;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        float dt = clock.restart().asSeconds();

        pac.update(dt);

        window.clear();
        pac.draw(window);
        window.display();
    }

    return 0;
}