#include "Game-Play.h"

#include <iostream>
#include <sstream>

GamePlay::GamePlay(sf::RenderWindow& windowRef)
    : window(windowRef),
      pacman(),
      level(1),
      score(0),
      lives(3),
      tileSize(20),
      offsetX(0),
      offsetY(0),
      hudHeight(40),
      gameOver(false),
      powerMode(false),
      powerTimer(0.f)
{
    createLevel();
    audio.playStart();
}

void GamePlay::createLevel()
{
    std::ostringstream path;
    path << "assets/maps/level" << ((level - 1) % 3 + 1) << ".txt";

    map = std::make_unique<Map>(path.str());
    updateTileSize();

    const auto [spawnX, spawnY] = map->getSpawnTile();
    pacman.setGridPosition(spawnX, spawnY, tileSize, offsetX, offsetY);

    ghosts.clear();
    const float ghostSpeed = std::max(0.15f, 0.35f - level * 0.02f);

    ghosts.push_back(std::make_unique<Ghost>(14, 10, Ghost::Type::Blinky, tileSize, ghostSpeed));
    ghosts.push_back(std::make_unique<Ghost>(13, 10, Ghost::Type::Pinky, tileSize, ghostSpeed));
    ghosts.push_back(std::make_unique<Ghost>(15, 10, Ghost::Type::Inky, tileSize, ghostSpeed));
    ghosts.push_back(std::make_unique<Ghost>(14, 9, Ghost::Type::Clyde, tileSize, ghostSpeed));

    for (auto& ghost : ghosts)
        ghost->setTileSize(tileSize);

    gameOver = false;
    powerMode = false;
    powerTimer = 0.f;
}

void GamePlay::updateTileSize()
{
    const auto size = window.getSize();
    const int mapW = map->getWidth();
    const int mapH = map->getHeight();

    const float scaleX = static_cast<float>(size.x) / static_cast<float>(mapW);
    const float scaleY = static_cast<float>(size.y - hudHeight) / static_cast<float>(mapH);
    tileSize = std::max(12, static_cast<int>(std::min(scaleX, scaleY)));

    map->setTileSize(tileSize);
    computeOffset();
}

void GamePlay::computeOffset()
{
    const auto size = window.getSize();
    const int mapPixelW = map->getWidth() * tileSize;
    const int mapPixelH = map->getHeight() * tileSize;

    offsetX = (static_cast<int>(size.x) - mapPixelW) / 2;
    offsetY = hudHeight + (static_cast<int>(size.y) - hudHeight - mapPixelH) / 2;
}

std::pair<int, int> GamePlay::pixelToGrid(sf::Vector2f pos) const
{
    const int gx = static_cast<int>((pos.x - offsetX) / tileSize);
    const int gy = static_cast<int>((pos.y - offsetY) / tileSize);
    return { gx, gy };
}

void GamePlay::update(float dt)
{
    if (gameOver)
        return;

    if (powerMode)
    {
        powerTimer -= dt;
        if (powerTimer <= 0.f)
        {
            powerMode = false;
            for (auto& ghost : ghosts)
                ghost->unscare();
        }
    }

    pacman.update(dt, *map, tileSize, offsetX, offsetY);

    const auto [playerX, playerY] = pixelToGrid(pacman.getPosition());

    for (auto& ghost : ghosts)
        ghost->update(dt, *map, playerX, playerY);

    checkCollisions();

    if (!map->hasRemainingPellets())
    {
        ++level;
        audio.playIntermission();
        createLevel();
    }
}

void GamePlay::checkCollisions()
{
    checkPelletCollision();
    checkGhostCollision();
}

void GamePlay::checkPelletCollision()
{
    const auto [gx, gy] = pixelToGrid(pacman.getPosition());

    if (!map->isCollectable(gx, gy))
        return;

    const TileType type = map->getTile(gx, gy);
    map->setTile(gx, gy, TileType::Empty);

    if (type == TileType::Pellet)
    {
        score += 10;
        audio.playChomp();
    }
    else if (type == TileType::PowerPellet)
    {
        score += 50;
        powerMode = true;
        powerTimer = 8.f;
        audio.playEatFruit();

        for (auto& ghost : ghosts)
            ghost->scare(8.f);
    }
}

void GamePlay::checkGhostCollision()
{
    const auto [px, py] = pixelToGrid(pacman.getPosition());

    for (auto& ghost : ghosts)
    {
        if (ghost->getGridX() != px || ghost->getGridY() != py)
            continue;

        if (powerMode || ghost->isScared())
        {
            ghost->reset();
            score += 200;
            audio.playEatGhost();
            continue;
        }

        --lives;
        audio.playDeath();
        pacman.resetToSpawn(*map, tileSize, offsetX, offsetY);

        for (auto& g : ghosts)
            g->reset();

        if (lives <= 0)
        {
            gameOver = true;
            std::cout << "Game Over! Score final : " << score << std::endl;
        }

        return;
    }
}

void GamePlay::draw()
{
    window.clear(sf::Color::Black);

    const auto size = window.getSize();

    sf::RectangleShape hud({ static_cast<float>(size.x), static_cast<float>(hudHeight) });
    hud.setFillColor(sf::Color(20, 20, 40));
    window.draw(hud);

    if (map)
        map->draw(window, offsetX, offsetY);

    for (const auto& ghost : ghosts)
        ghost->draw(window, offsetX, offsetY);

    pacman.draw(window);

    if (gameOver)
    {
        sf::RectangleShape overlay({ static_cast<float>(size.x), static_cast<float>(size.y) });
        overlay.setFillColor(sf::Color(0, 0, 0, 180));
        window.draw(overlay);
    }

    window.display();
}

void GamePlay::handleRestart()
{
    if (!gameOver)
        return;

    level = 1;
    score = 0;
    lives = 3;
    createLevel();
    audio.playStart();
}
