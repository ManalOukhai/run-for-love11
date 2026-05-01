#include "../include/HUD.hpp"
#include "../include/AssetLoader.hpp"

#include <sstream>

HUD::HUD()
    : font(), fontLoaded(false), heartTexture(NULL) {
}

void HUD::setup(const sf::Texture& heartTextureRef) {
    heartTexture = &heartTextureRef;
}

bool HUD::loadFont() {
    fontLoaded = AssetLoader::loadFont(font);
    return fontLoaded;
}

void HUD::draw(sf::RenderWindow& window, int lives, int score, float timeLeft) const {
    if (heartTexture != NULL) {
        for (int i = 0; i < lives; ++i) {
            sf::Sprite heart;
            heart.setTexture(*heartTexture, true);

            sf::Vector2u size = heartTexture->getSize();
            if (size.x != 0 && size.y != 0) {
                float targetW = 42.f;
                float targetH = 36.f;
                heart.setScale(targetW / size.x, targetH / size.y);
            }

            heart.setPosition(20.f + i * 50.f, 18.f);
            window.draw(heart);
        }
    }

    if (fontLoaded) {
        std::ostringstream scoreStream;
        scoreStream << "Score : " << score;

        std::ostringstream timeStream;
        if (timeLeft < 0.f) {
            timeLeft = 0.f;
        }
        timeStream << "Temps : " << static_cast<int>(timeLeft);

        sf::Text scoreText(scoreStream.str(), font, 24);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setOutlineColor(sf::Color(40, 40, 40));
        scoreText.setOutlineThickness(2.f);
        scoreText.setPosition(20.f, 60.f);
        window.draw(scoreText);

        sf::Text timeText(timeStream.str(), font, 24);
        timeText.setFillColor(sf::Color::White);
        timeText.setOutlineColor(sf::Color(40, 40, 40));
        timeText.setOutlineThickness(2.f);
        timeText.setPosition(1120.f, 20.f);
        window.draw(timeText);
    }
}
