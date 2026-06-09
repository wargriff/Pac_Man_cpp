#include "PacMan.h"
#include "Map.h"

#include <algorithm>
#include <filesystem>
#include <iostream>

PacMan::PacMan()
    : sprite(fallbackTexture),
      position(400.f, 300.f),
      gridX(0),
      gridY(0),
      dir(Direction::Right),
      nextDir(Direction::Right),
      speed(180.f),
      animTimer(0.f),
      animFrame(0),
      tileSize(20),
      offsetX(0),
      offsetY(0)
{
    loadAnimation("assets/sprites/Pac-Man/right");

    if (!textures.empty())
        sprite.setTexture(textures[0], true);
    else if (fallbackTexture.loadFromFile("assets/sprites/Pac-Man/right/0.png"))
        sprite.setTexture(fallbackTexture, true);
    else
        std::cout << "[PacMan] Impossible de charger les sprites." << std::endl;

    sprite.setPosition(position);
}

void PacMan::setGridPosition(int gx, int gy, int ts, int ox, int oy)
{
    gridX = gx;
    gridY = gy;
    tileSize = ts;
    offsetX = ox;
    offsetY = oy;

    position = {
        static_cast<float>(offsetX + gridX * tileSize + tileSize / 2),
        static_cast<float>(offsetY + gridY * tileSize + tileSize / 2)
    };
    sprite.setPosition(position);

    const float scale = static_cast<float>(tileSize) / 16.f;
    sprite.setScale({ scale, scale });
}

void PacMan::resetToSpawn(const Map& map, int ts, int ox, int oy)
{
    const auto [spawnX, spawnY] = map.getSpawnTile();
    setGridPosition(spawnX, spawnY, ts, ox, oy);
}

std::string PacMan::directionFolder(Direction direction) const
{
    switch (direction)
    {
    case Direction::Right: return "assets/sprites/Pac-Man/right";
    case Direction::Left:  return "assets/sprites/Pac-Man/left";
    case Direction::Up:    return "assets/sprites/Pac-Man/up";
    case Direction::Down:  return "assets/sprites/Pac-Man/down";
    default:               return "assets/sprites/Pac-Man/right";
    }
}

void PacMan::loadAnimation(std::string folder)
{
    textures.clear();

    if (!std::filesystem::exists(folder))
        return;

    std::vector<std::filesystem::path> files;
    for (const auto& file : std::filesystem::directory_iterator(folder))
    {
        if (file.path().extension() == ".png")
            files.push_back(file.path());
    }

    std::sort(files.begin(), files.end());

    for (const auto& file : files)
    {
        sf::Texture tex;
        if (tex.loadFromFile(file.string()))
        {
            tex.setSmooth(false);
            textures.push_back(std::move(tex));
        }
    }
}

void PacMan::tryChangeDirection(const Map& map)
{
    int targetX = gridX;
    int targetY = gridY;

    switch (nextDir)
    {
    case Direction::Right: ++targetX; break;
    case Direction::Left:  --targetX; break;
    case Direction::Up:    --targetY; break;
    case Direction::Down:  ++targetY; break;
    }

    if (!map.isWall(targetX, targetY))
    {
        if (dir != nextDir)
        {
            dir = nextDir;
            loadAnimation(directionFolder(dir));
            if (!textures.empty())
            {
                animFrame = 0;
                sprite.setTexture(textures[0], true);
            }
        }
    }
}

void PacMan::applyMovement(float dt, const Map& map)
{
    sf::Vector2f velocity{ 0.f, 0.f };

    switch (dir)
    {
    case Direction::Right: velocity.x = speed; break;
    case Direction::Left:  velocity.x = -speed; break;
    case Direction::Up:    velocity.y = -speed; break;
    case Direction::Down:  velocity.y = speed; break;
    }

    const sf::Vector2f nextPos = position + velocity * dt;
    const int nextGridX = static_cast<int>((nextPos.x - offsetX) / tileSize);
    const int nextGridY = static_cast<int>((nextPos.y - offsetY) / tileSize);

    if (!map.isWall(nextGridX, nextGridY))
    {
        position = nextPos;
        gridX = nextGridX;
        gridY = nextGridY;
    }
    else
    {
        position = {
            static_cast<float>(offsetX + gridX * tileSize + tileSize / 2),
            static_cast<float>(offsetY + gridY * tileSize + tileSize / 2)
        };
    }

    if (gridX < 0)
    {
        gridX = map.getWidth() - 1;
        position.x = static_cast<float>(offsetX + gridX * tileSize + tileSize / 2);
    }
    else if (gridX >= map.getWidth())
    {
        gridX = 0;
        position.x = static_cast<float>(offsetX + gridX * tileSize + tileSize / 2);
    }
}

void PacMan::update(float dt, const Map& map, int ts, int ox, int oy)
{
    tileSize = ts;
    offsetX = ox;
    offsetY = oy;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        nextDir = Direction::Right;
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        nextDir = Direction::Left;
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
        nextDir = Direction::Up;
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
        nextDir = Direction::Down;

    tryChangeDirection(map);
    applyMovement(dt, map);

    const bool moving =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down);

    if (!textures.empty() && moving)
    {
        animTimer += dt;
        if (animTimer > 0.1f)
        {
            animFrame = (animFrame + 1) % static_cast<int>(textures.size());
            sprite.setTexture(textures[animFrame], true);
            animTimer = 0.f;
        }
    }

    sprite.setPosition(position);
}

void PacMan::update(float dt)
{
    if (!textures.empty())
    {
        animTimer += dt;
        if (animTimer > 0.1f)
        {
            animFrame = (animFrame + 1) % static_cast<int>(textures.size());
            sprite.setTexture(textures[animFrame], true);
            animTimer = 0.f;
        }
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        position.x += speed * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        position.x -= speed * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
        position.y -= speed * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
        position.y += speed * dt;

    sprite.setPosition(position);
}

void PacMan::draw(sf::RenderWindow& window)
{
    window.draw(sprite);
}
