#ifndef COIN_H
#define COIN_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

/*
    Petite pièce à collecter pour augmenter le score.
*/
class Coin {
public:
    Coin();
    Coin(const sf::Texture& texture, const sf::Vector2f& pos, float speed);

    void update(float dt);
    void draw(sf::RenderWindow& window) const;

    sf::FloatRect getBounds() const;
    bool isOffScreen() const;

private:
    sf::Sprite sprite;
    float speed;
};

#endif
