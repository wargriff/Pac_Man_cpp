#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <utility>
#include <vector>

enum class TileType
{
    Wall = 0,
    Empty = 1,
    Pellet = 2,
    PowerPellet = 3
};

class Map
{
public:
    explicit Map(const std::string& layoutPath);

    void draw(sf::RenderWindow& window, int offsetX, int offsetY) const;

    TileType getTile(int x, int y) const;
    void setTile(int x, int y, TileType type);

    bool isWall(int x, int y) const;
    bool isCollectable(int x, int y) const;
    bool hasRemainingPellets() const;

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getTileSize() const { return tileSize; }
    int getPelletCount() const { return pelletCount; }

    void setTileSize(int size);
    std::pair<int, int> getSpawnTile() const;

private:
    void load(const std::string& layoutPath);
    void loadTextures();
    void countPellets();

    std::vector<std::vector<TileType>> tiles;
    int width;
    int height;
    int tileSize;
    int pelletCount;

    sf::Texture wallTexture;
    sf::Texture pelletTexture;
    sf::Texture powerPelletTexture;
    bool hasTextures;
};
