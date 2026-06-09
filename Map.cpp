#include "Map.h"

#include <fstream>
#include <sstream>
#include <iostream>

Map::Map(const std::string& layoutPath)
    : width(0),
      height(0),
      tileSize(20),
      pelletCount(0),
      hasTextures(false)
{
    load(layoutPath);
    loadTextures();
    countPellets();
}

void Map::load(const std::string& layoutPath)
{
    std::ifstream file(layoutPath);
    if (!file.is_open())
    {
        std::cout << "[Map] Impossible d'ouvrir : " << layoutPath << std::endl;
        return;
    }

    tiles.clear();
    std::string line;

    while (std::getline(file, line))
    {
        if (line.empty())
            continue;

        std::vector<TileType> row;
        std::istringstream iss(line);
        int value = 0;

        while (iss >> value)
            row.push_back(static_cast<TileType>(value));

        if (!row.empty())
            tiles.push_back(row);
    }

    height = static_cast<int>(tiles.size());
    width = height > 0 ? static_cast<int>(tiles[0].size()) : 0;
}

void Map::loadTextures()
{
    hasTextures =
        wallTexture.loadFromFile("assets/textures/wall.png") &&
        pelletTexture.loadFromFile("assets/textures/pellet.png") &&
        powerPelletTexture.loadFromFile("assets/textures/power_pellet.png");
}

void Map::countPellets()
{
    pelletCount = 0;
    for (const auto& row : tiles)
    {
        for (TileType tile : row)
        {
            if (tile == TileType::Pellet || tile == TileType::PowerPellet)
                ++pelletCount;
        }
    }
}

void Map::setTileSize(int size)
{
    tileSize = std::max(8, size);
}

void Map::draw(sf::RenderWindow& window, int offsetX, int offsetY) const
{
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            const TileType type = tiles[y][x];
            const float px = static_cast<float>(offsetX + x * tileSize);
            const float py = static_cast<float>(offsetY + y * tileSize);

            if (hasTextures)
            {
                const sf::Texture* texture = nullptr;
                if (type == TileType::Wall)
                    texture = &wallTexture;
                else if (type == TileType::Pellet)
                    texture = &pelletTexture;
                else if (type == TileType::PowerPellet)
                    texture = &powerPelletTexture;
                else
                    continue;

                sf::Sprite sprite(*texture);
                sprite.setPosition({ px, py });
                sprite.setScale({
                    static_cast<float>(tileSize) / static_cast<float>(texture->getSize().x),
                    static_cast<float>(tileSize) / static_cast<float>(texture->getSize().y)
                });
                window.draw(sprite);
            }
            else
            {
                sf::CircleShape dot;
                if (type == TileType::Wall)
                {
                    sf::RectangleShape wall({ static_cast<float>(tileSize), static_cast<float>(tileSize) });
                    wall.setPosition({ px, py });
                    wall.setFillColor(sf::Color(0, 0, 180));
                    window.draw(wall);
                }
                else if (type == TileType::Pellet)
                {
                    dot.setRadius(static_cast<float>(tileSize) / 8.f);
                    dot.setFillColor(sf::Color::Yellow);
                    dot.setPosition({
                        px + static_cast<float>(tileSize) / 2.f - dot.getRadius(),
                        py + static_cast<float>(tileSize) / 2.f - dot.getRadius()
                    });
                    window.draw(dot);
                }
                else if (type == TileType::PowerPellet)
                {
                    dot.setRadius(static_cast<float>(tileSize) / 4.f);
                    dot.setFillColor(sf::Color::White);
                    dot.setPosition({
                        px + static_cast<float>(tileSize) / 2.f - dot.getRadius(),
                        py + static_cast<float>(tileSize) / 2.f - dot.getRadius()
                    });
                    window.draw(dot);
                }
            }
        }
    }
}

TileType Map::getTile(int x, int y) const
{
    if (x >= 0 && x < width && y >= 0 && y < height)
        return tiles[y][x];
    return TileType::Wall;
}

void Map::setTile(int x, int y, TileType type)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return;

    const TileType old = tiles[y][x];
    if ((old == TileType::Pellet || old == TileType::PowerPellet) &&
        type == TileType::Empty)
    {
        --pelletCount;
    }

    tiles[y][x] = type;
}

bool Map::isWall(int x, int y) const
{
    return getTile(x, y) == TileType::Wall;
}

bool Map::isCollectable(int x, int y) const
{
    const TileType type = getTile(x, y);
    return type == TileType::Pellet || type == TileType::PowerPellet;
}

bool Map::hasRemainingPellets() const
{
    return pelletCount > 0;
}

std::pair<int, int> Map::getSpawnTile() const
{
    const int cx = width / 2;
    const int cy = height / 2;

    if (!isWall(cx, cy))
        return { cx, cy };

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            if (!isWall(x, y))
                return { x, y };
        }
    }

    return { 1, 1 };
}
