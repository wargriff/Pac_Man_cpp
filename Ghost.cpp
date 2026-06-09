#include "Ghost.h"
#include "Map.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <random>

namespace fs = std::filesystem;

namespace
{
    const std::map<std::string, std::pair<int, int>> DIRECTIONS = {
        { "right", { 1, 0 } },
        { "left",  { -1, 0 } },
        { "down",  { 0, 1 } },
        { "up",    { 0, -1 } }
    };
}

Ghost::Ghost(int gridX, int gridY, Type type, int tileSize, float speed)
    : ghostType(type),
      spawnX(gridX),
      spawnY(gridY),
      gridX(gridX),
      gridY(gridY),
      tileSize(tileSize),
      speed(speed),
      moveTimer(0.f),
      animTimer(0.f),
      animFrame(0),
      spawnDelay(1.f),
      scaredTimer(0.f),
      scared(false),
      currentDirection("left"),
      sprite(fallbackTexture),
      hasTexture(false)
{
    loadAnimations();
}

void Ghost::loadAnimations()
{
    const std::string base = getSpriteFolder();
    if (!fs::exists(base))
    {
        std::cout << "[Ghost] Dossier introuvable : " << base << std::endl;
        return;
    }

    for (const auto& entry : fs::directory_iterator(base))
    {
        if (!entry.is_directory())
            continue;

        std::string dirLower = entry.path().filename().string();
        std::transform(dirLower.begin(), dirLower.end(), dirLower.begin(), ::tolower);

        if (DIRECTIONS.find(dirLower) == DIRECTIONS.end())
            continue;

        std::vector<fs::path> files;
        for (const auto& file : fs::directory_iterator(entry.path()))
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
                animations[dirLower].push_back(std::move(tex));
            }
        }
    }

    if (!animations.empty())
    {
        currentDirection = animations.begin()->first;
        sprite.setTexture(animations[currentDirection][0], true);
        hasTexture = true;
    }
}

std::string Ghost::getSpriteFolder() const
{
    switch (ghostType)
    {
    case Type::Blinky: return "assets/sprites/Blinky";
    case Type::Pinky:  return "assets/sprites/Pinky";
    case Type::Inky:   return "assets/sprites/Inky";
    case Type::Clyde:  return "assets/sprites/Clyde";
    default:           return "assets/sprites/Blinky";
    }
}

void Ghost::update(float dt, const Map& map, int playerGridX, int playerGridY)
{
    if (spawnDelay > 0.f)
    {
        spawnDelay -= dt;
        updateAnimation(dt);
        return;
    }

    if (scared)
    {
        scaredTimer -= dt;
        if (scaredTimer <= 0.f)
            scared = false;
    }

    moveTimer += dt;
    if (moveTimer < speed)
    {
        updateAnimation(dt);
        return;
    }

    moveTimer = 0.f;

    auto [dx, dy] = chooseDirection(map, playerGridX, playerGridY);
    const int newX = gridX + dx;
    const int newY = gridY + dy;

    if (isValidMove(map, newX, newY))
    {
        gridX = newX;
        gridY = newY;
        updateDirection(dx, dy);
    }
    else
    {
        auto [rdx, rdy] = randomMove(map);
        gridX += rdx;
        gridY += rdy;
        updateDirection(rdx, rdy);
    }

    handleTunnel(map);
    updateAnimation(dt);
}

void Ghost::updateDirection(int dx, int dy)
{
    for (const auto& [name, dir] : DIRECTIONS)
    {
        if (dir.first == dx && dir.second == dy)
        {
            currentDirection = name;
            return;
        }
    }
}

bool Ghost::isValidMove(const Map& map, int x, int y) const
{
    return !map.isWall(x, y);
}

std::pair<int, int> Ghost::chooseDirection(const Map& map, int playerX, int playerY) const
{
    const int distance = std::abs(gridX - playerX) + std::abs(gridY - playerY);

    if (scared)
        return randomMove(map);

    switch (ghostType)
    {
    case Type::Blinky:
        return moveTowards(map, playerX, playerY, false);
    case Type::Pinky:
        return moveTowards(map, playerX + 2, playerY, false);
    case Type::Inky:
    {
        static std::mt19937 rng{ std::random_device{}() };
        if (std::uniform_real_distribution<float>(0.f, 1.f)(rng) < 0.7f)
            return moveTowards(map, playerX, playerY, false);
        return randomMove(map);
    }
    case Type::Clyde:
        if (distance < 5)
            return moveTowards(map, playerX, playerY, true);
        return moveTowards(map, playerX, playerY, false);
    default:
        return randomMove(map);
    }
}

std::pair<int, int> Ghost::moveTowards(const Map& map, int targetX, int targetY, bool reverse) const
{
    std::pair<int, int> bestMove{ 0, 0 };
    int bestDistance = reverse ? -1 : 1000000;

    for (const auto& [name, dir] : DIRECTIONS)
    {
        const int nx = gridX + dir.first;
        const int ny = gridY + dir.second;

        if (!isValidMove(map, nx, ny))
            continue;

        const int dist = std::abs(nx - targetX) + std::abs(ny - targetY);

        if ((!reverse && dist < bestDistance) || (reverse && dist > bestDistance))
        {
            bestDistance = dist;
            bestMove = dir;
        }
    }

    if (bestMove.first == 0 && bestMove.second == 0)
        return randomMove(map);

    return bestMove;
}

std::pair<int, int> Ghost::randomMove(const Map& map) const
{
    std::vector<std::pair<int, int>> moves;
    for (const auto& [name, dir] : DIRECTIONS)
    {
        if (isValidMove(map, gridX + dir.first, gridY + dir.second))
            moves.push_back(dir);
    }

    if (moves.empty())
        return { 0, 0 };

    static std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
    return moves[dist(rng)];
}

void Ghost::handleTunnel(const Map& map)
{
    if (gridX < 0)
        gridX = map.getWidth() - 1;
    else if (gridX >= map.getWidth())
        gridX = 0;
}

void Ghost::updateAnimation(float dt)
{
    if (!hasTexture)
        return;

    auto it = animations.find(currentDirection);
    if (it == animations.end() || it->second.empty())
        return;

    animTimer += dt;
    if (animTimer >= 0.15f)
    {
        animFrame = (animFrame + 1) % static_cast<int>(it->second.size());
        sprite.setTexture(it->second[animFrame], true);
        animTimer = 0.f;
    }
}

void Ghost::draw(sf::RenderWindow& window, int offsetX, int offsetY) const
{
    if (!hasTexture)
        return;

    sf::Sprite drawSprite(sprite.getTexture());
    const float scale = static_cast<float>(tileSize) / static_cast<float>(sprite.getTexture().getSize().x);
    drawSprite.setScale({ scale, scale });
    drawSprite.setPosition({
        static_cast<float>(offsetX + gridX * tileSize),
        static_cast<float>(offsetY + gridY * tileSize)
    });

    if (scared)
        drawSprite.setColor(sf::Color(50, 50, 255));

    window.draw(drawSprite);
}

void Ghost::reset()
{
    gridX = spawnX;
    gridY = spawnY;
    spawnDelay = 2.f;
    scared = false;
    scaredTimer = 0.f;
    moveTimer = 0.f;
}

void Ghost::scare(float duration)
{
    scared = true;
    scaredTimer = duration;
}

void Ghost::unscare()
{
    scared = false;
    scaredTimer = 0.f;
}

void Ghost::setTileSize(int size)
{
    tileSize = size;
}
