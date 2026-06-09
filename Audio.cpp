#include "Audio.h"

#include <algorithm>
#include <iostream>

Audio::Audio()
    : volume(50.f),
      lastChompTimeMs(0)
{
    loadSound("start", "assets/audio/pacman_beginning.wav");
    loadSound("chomp", "assets/audio/pacman_chomp.wav");
    loadSound("death", "assets/audio/pacman_death.wav");
    loadSound("eatfruit", "assets/audio/pacman_eatfruit.wav");
    loadSound("eatghost", "assets/audio/pacman_eatghost.wav");
    loadSound("extralife", "assets/audio/pacman_extrapac.wav");
    loadSound("intermission", "assets/audio/pacman_intermission.wav");
    setVolume(volume);
}

void Audio::loadSound(const std::string& name, const std::string& filename)
{
    auto buffer = std::make_unique<sf::SoundBuffer>();
    if (!buffer->loadFromFile(filename))
    {
        std::cout << "[Audio] Fichier introuvable : " << filename << std::endl;
        return;
    }

    auto sound = std::make_unique<sf::Sound>(*buffer);
    sound->setVolume(volume);

    buffers[name] = std::move(buffer);
    sounds[name] = std::move(sound);
}

void Audio::play(const std::string& name)
{
    auto it = sounds.find(name);
    if (it != sounds.end())
        it->second->play();
}

void Audio::playChomp()
{
    const int now = static_cast<int>(chompClock.getElapsedTime().asMilliseconds());
    if (now - lastChompTimeMs > 120)
    {
        play("chomp");
        lastChompTimeMs = now;
    }
}

void Audio::playStart() { play("start"); }
void Audio::playDeath() { play("death"); }
void Audio::playEatFruit() { play("eatfruit"); }
void Audio::playEatGhost() { play("eatghost"); }
void Audio::playExtraLife() { play("extralife"); }
void Audio::playIntermission() { play("intermission"); }

void Audio::setVolume(float vol)
{
    volume = std::max(0.f, std::min(vol, 100.f));
    for (auto& [name, sound] : sounds)
    {
        if (sound)
            sound->setVolume(volume);
    }
}
