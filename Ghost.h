#pragma once

#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <vector>

class Map;

class Ghost
{
public:
    enum class Type
    {
        Blinky,
        Pinky,
        Inky,
        Clyde
    };

    Ghost(int gridX, int gridY, Type type, int tileSize, float speed);

    void update(float dt, const Map& map, int playerGridX, int playerGridY);
    void draw(sf::RenderWindow& window, int offsetX, int offsetY) const;
    void reset();
    void scare(float duration);
    void unscare();
    void setTileSize(int size);

    int getGridX() const { return gridX; }
    int getGridY() const { return gridY; }
    bool isScared() const { return scared; }

private:
    void loadAnimations();
    void updateAnimation(float dt);
    void updateDirection(int dx, int dy);
    bool isValidMove(const Map& map, int x, int y) const;
    std::pair<int, int> chooseDirection(const Map& map, int playerX, int playerY) const;
    std::pair<int, int> moveTowards(const Map& map, int targetX, int targetY, bool reverse) const;
    std::pair<int, int> randomMove(const Map& map) const;
    void handleTunnel(const Map& map);
    std::string getSpriteFolder() const;

    Type ghostType;
    int spawnX;
    int spawnY;
    int gridX;
    int gridY;
    int tileSize;
    float speed;
    float moveTimer;
    float animTimer;
    int animFrame;
    float spawnDelay;
    float scaredTimer;
    bool scared;

    std::string currentDirection;
    std::map<std::string, std::vector<sf::Texture>> animations;
    sf::Texture fallbackTexture;
    sf::Sprite sprite;
    bool hasTexture;
};
