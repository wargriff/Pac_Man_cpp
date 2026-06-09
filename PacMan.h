#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Map;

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
    void update(float dt, const Map& map, int tileSize, int offsetX, int offsetY);
    void draw(sf::RenderWindow& window);

    sf::Vector2f getPosition() const { return position; }
    void setGridPosition(int gridX, int gridY, int tileSize, int offsetX, int offsetY);
    void resetToSpawn(const Map& map, int tileSize, int offsetX, int offsetY);

private:

    std::vector<sf::Texture> textures;
    sf::Texture fallbackTexture;
    sf::Sprite sprite;

    sf::Vector2f position;
    int gridX;
    int gridY;

    Direction dir;
    Direction nextDir;

    float speed;
    float animTimer;
    int animFrame;

    int tileSize;
    int offsetX;
    int offsetY;

    void loadAnimation(std::string folder);
    void tryChangeDirection(const Map& map);
    void applyMovement(float dt, const Map& map);
    std::string directionFolder(Direction direction) const;
};
