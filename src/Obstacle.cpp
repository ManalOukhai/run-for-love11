#include "Obstacle.hpp"

Obstacle::Obstacle()
    : sprite(), type(Ground), speed(0.f) {
}

Obstacle::Obstacle(const sf::Texture& texture, Type typeValue, const sf::Vector2f& pos, float speedValue)
    : sprite(), type(typeValue), speed(speedValue) {
    sprite.setTexture(texture, true);

    sf::Vector2u size = texture.getSize();
    if (size.x != 0 && size.y != 0) {
        float targetHeight = (type == Ground) ? 120.f : 120.f;
        float scale = targetHeight / static_cast<float>(size.y);
        sprite.setScale(scale, scale);
    }

    sprite.setPosition(pos);
}

void Obstacle::update(float dt) {
    sprite.move(-speed * dt, 0.f);
}

void Obstacle::draw(sf::RenderWindow& window) const {
    window.draw(sprite);
}

sf::FloatRect Obstacle::getBounds() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();
    bounds.left += bounds.width * 0.14f;
    bounds.width *= 0.72f;
    bounds.top += bounds.height * 0.10f;
    bounds.height *= 0.80f;
    return bounds;
}

bool Obstacle::isOffScreen() const {
    return sprite.getPosition().x + sprite.getGlobalBounds().width < -20.f;
}

Obstacle::Type Obstacle::getType() const {
    return type;
}
