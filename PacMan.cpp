#include "PacMan.h"
#include <filesystem>

PacMan::PacMan()
{
    texture.loadFromFile("assets/sprites/Pac-Man/right/0.png");

    sprite = sf::Sprite(textures[0]);

    position = { 400.f, 300.f };

    speed = 200.f;

    animTimer = 0.f;
    animFrame = 0;

    dir = Direction::Right;
}

void PacMan::loadAnimation(std::string folder)
{
    textures.clear();

    for (const auto& file : std::filesystem::directory_iterator(folder))
    {
        sf::Texture tex;
        tex.loadFromFile(file.path().string());
        textures.push_back(tex);
    }
}

void PacMan::update(float dt)
{
    animTimer += dt;

    if (animTimer > 0.1f)
    {
        animFrame++;
        if (animFrame >= textures.size())
            animFrame = 0;

        sprite.setTexture(textures[animFrame]);

        animTimer = 0.f;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        position.x += speed * dt;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        position.x -= speed * dt;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
    {
        position.y -= speed * dt;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
    {
        position.y += speed * dt;
    }

    sprite.setPosition(position);
}

void PacMan::draw(sf::RenderWindow& window)
{
    window.draw(sprite);
}