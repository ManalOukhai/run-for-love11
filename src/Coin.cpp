#include "../include/Coin.hpp"

Coin::Coin()
    : sprite(), speed(0.f) {
}

Coin::Coin(const sf::Texture& texture, const sf::Vector2f& pos, float speedValue)
    : sprite(), speed(speedValue) {
    sprite.setTexture(texture, true);

    sf::Vector2u size = texture.getSize();
    if (size.x != 0 && size.y != 0) {
        float targetSize = 40.f;
        float scaleX = targetSize / static_cast<float>(size.x);
        float scaleY = targetSize / static_cast<float>(size.y);
        sprite.setScale(scaleX, scaleY);
    }

    sprite.setPosition(pos);
}

void Coin::update(float dt) {
    sprite.move(-speed * dt, 0.f);
}

void Coin::draw(sf::RenderWindow& window) const {
    window.draw(sprite);
}

sf::FloatRect Coin::getBounds() const {
    return sprite.getGlobalBounds();
}

bool Coin::isOffScreen() const {
    return sprite.getPosition().x + sprite.getGlobalBounds().width < -20.f;
}
