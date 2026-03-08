#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class PacMan
{
public:

    enum class Direction
    {
        Right,
        Left,
        Up,
        Down
    };

    PacMan();

    void update(float dt);
    void draw(sf::RenderWindow& window);

private:

    std::vector<sf::Texture> textures;
    sf::Sprite sprite;

    sf::Vector2f position;

    Direction dir;

    float speed;

    float animTimer;
    int animFrame;

    void loadAnimation(std::string folder);
};