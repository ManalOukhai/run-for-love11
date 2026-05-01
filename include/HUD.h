#ifndef HUD_H
#define HUD_H

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Texture.hpp>

/*
    HUD = affichage des informations : vies, score, temps.
*/
class HUD {
public:
    HUD();
    void setup(const sf::Texture& heartTexture);
    bool loadFont();

    void draw(sf::RenderWindow& window, int lives, int score, float timeLeft) const;

private:
    sf::Font font;
    bool fontLoaded;
    const sf::Texture* heartTexture;
};

#endif
