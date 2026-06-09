#include <iostream>
#include <SFML/Graphics.hpp>
#include <optional>

#include "Game-Play.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Pac-Man");
    window.setFramerateLimit(60);

    GamePlay game(window);
    sf::Clock clock;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (event->is<sf::Event::KeyPressed>())
            {
                auto key = event->getIf<sf::Event::KeyPressed>();
                if (key && key->code == sf::Keyboard::Key::R)
                    game.handleRestart();
            }
        }

        const float dt = clock.restart().asSeconds();
        game.update(dt);
        game.draw();
    }

    return 0;
}
