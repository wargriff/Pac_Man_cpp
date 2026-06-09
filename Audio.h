#pragma once

#include <SFML/Audio.hpp>
#include <map>
#include <memory>
#include <string>

class Audio
{
public:
    Audio();

    void play(const std::string& name);
    void playChomp();
    void playStart();
    void playDeath();
    void playEatFruit();
    void playEatGhost();
    void playExtraLife();
    void playIntermission();
    void setVolume(float volume);

private:
    void loadSound(const std::string& name, const std::string& filename);

    std::map<std::string, std::unique_ptr<sf::SoundBuffer>> buffers;
    std::map<std::string, std::unique_ptr<sf::Sound>> sounds;
    float volume;
    sf::Clock chompClock;
    int lastChompTimeMs;
};
