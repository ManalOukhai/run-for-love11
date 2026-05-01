#include "Player.hpp"

const float Player::kJumpVelocity = -920.f;
const float Player::kGravity = 2000.f;
const float Player::kRunHeight = 180.f;
const float Player::kDownHeight = 120.f;

Player::Player()
    : runTexture(NULL),
      downTexture(NULL),
      sprite(),
      velocity(0.f, 0.f),
      onGround(true),
      crouching(false) {
}

void Player::setup(const sf::Texture& runTextureRef, const sf::Texture& downTextureRef) {
    runTexture = &runTextureRef;
    downTexture = &downTextureRef;
    applyCurrentTexture();
}

void Player::reset(const sf::Vector2f& feetPosition) {
    velocity = sf::Vector2f(0.f, 0.f);
    onGround = true;
    crouching = false;
    applyCurrentTexture();
    placeFeet(feetPosition);
}

void Player::jump() {
    if (!onGround) {
        return;
    }

    velocity.y = kJumpVelocity;
    onGround = false;
}

void Player::setCrouching(bool active) {
    if (!onGround) {
        active = false;
    }

    if (crouching == active) {
        return;
    }

    sf::Vector2f feet = getFeetPosition();
    crouching = active;
    applyCurrentTexture();
    placeFeet(feet);
}

void Player::update(float dt, float groundY) {
    velocity.y += kGravity * dt;
    sprite.move(0.f, velocity.y * dt);

    sf::FloatRect bounds = sprite.getGlobalBounds();
    if (bounds.top + bounds.height >= groundY) {
        sprite.setPosition(bounds.left, groundY - bounds.height);
        velocity.y = 0.f;
        onGround = true;
    } else {
        onGround = false;
    }
}

void Player::draw(sf::RenderWindow& window) const {
    window.draw(sprite);
}

sf::FloatRect Player::getBounds() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();

    bounds.left += bounds.width * 0.22f;
    bounds.width *= 0.48f;

    if (crouching) {
        bounds.top += bounds.height * 0.18f;
        bounds.height *= 0.62f;
    } else {
        bounds.top += bounds.height * 0.08f;
        bounds.height *= 0.84f;
    }

    return bounds;
}

sf::Vector2f Player::getFeetPosition() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();
    return sf::Vector2f(bounds.left + bounds.width * 0.5f,
                        bounds.top + bounds.height);
}

bool Player::isOnGround() const {
    return onGround;
}

void Player::applyCurrentTexture() {
    const sf::Texture* current = NULL;
    float targetHeight = kRunHeight;

    if (crouching && downTexture != NULL) {
        current = downTexture;
        targetHeight = kDownHeight;
    } else if (runTexture != NULL) {
        current = runTexture;
        targetHeight = kRunHeight;
    }

    if (current == NULL) {
        return;
    }

    sprite.setTexture(*current, true);

    sf::Vector2u size = current->getSize();
    if (size.x == 0 || size.y == 0) {
        return;
    }

    float scale = targetHeight / static_cast<float>(size.y);
    sprite.setScale(scale, scale);
}

void Player::placeFeet(const sf::Vector2f& feetPosition) {
    sf::FloatRect bounds = sprite.getGlobalBounds();
    sprite.setPosition(feetPosition.x - bounds.width * 0.5f,
                       feetPosition.y - bounds.height);
}
