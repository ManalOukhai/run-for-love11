#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

/*
    Un obstacle simple : soit au sol, soit en hauteur.
    Il défile de droite à gauche.
*/
class Obstacle {
public:
    enum Type {
        Ground,
        Flying
    };

    Obstacle();
    Obstacle(const sf::Texture& texture, Type type, const sf::Vector2f& pos, float speed);

    void update(float dt);
    void draw(sf::RenderWindow& window) const;

    sf::FloatRect getBounds() const;
    bool isOffScreen() const;
    Type getType() const;

private:
    sf::Sprite sprite;
    Type type;
    float speed;
};

#endif
