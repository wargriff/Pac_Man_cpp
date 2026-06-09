#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

#include "Audio.h"
#include "Ghost.h"
#include "Map.h"
#include "PacMan.h"

class GamePlay
{
public:
    explicit GamePlay(sf::RenderWindow& window);

    void update(float dt);
    void draw();
    void handleRestart();

    bool isGameOver() const { return gameOver; }
    int getScore() const { return score; }
    int getLives() const { return lives; }
    int getLevel() const { return level; }

private:
    void createLevel();
    void updateTileSize();
    void computeOffset();
    void checkCollisions();
    void checkPelletCollision();
    void checkGhostCollision();
    std::pair<int, int> pixelToGrid(sf::Vector2f pos) const;

    sf::RenderWindow& window;
    Audio audio;
    std::unique_ptr<Map> map;
    PacMan pacman;
    std::vector<std::unique_ptr<Ghost>> ghosts;

    int level;
    int score;
    int lives;
    int tileSize;
    int offsetX;
    int offsetY;
    int hudHeight;

    bool gameOver;
    bool powerMode;
    float powerTimer;
};
