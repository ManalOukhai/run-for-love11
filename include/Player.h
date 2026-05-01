#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>

/*
    Classe Player : représente le joueur.
    Le personnage peut courir, sauter et se baisser.
*/
class Player {
public:
    Player();

    void setup(const sf::Texture& runTexture, const sf::Texture& downTexture);
    void reset(const sf::Vector2f& feetPosition);

    void jump();
    void setCrouching(bool active);
    void update(float dt, float groundY);
    void draw(sf::RenderWindow& window) const;

    sf::FloatRect getBounds() const;
    sf::Vector2f getFeetPosition() const;
    bool isOnGround() const;

private:
    const sf::Texture* runTexture;
    const sf::Texture* downTexture;
    sf::Sprite sprite;

    sf::Vector2f velocity;
    bool onGround;
    bool crouching;

    static const float kJumpVelocity;
    static const float kGravity;
    static const float kRunHeight;
    static const float kDownHeight;

    void applyCurrentTexture();
    void placeFeet(const sf::Vector2f& feetPosition);
};

#endif
