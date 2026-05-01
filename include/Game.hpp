#ifndef GAME_H
#define GAME_H

#include "Coin.hpp"
#include "HUD.hpp"
#include "Obstacle.hpp"
#include "Player.hpp"

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Clock.hpp>
#include <vector>

/*
    Classe principale du jeu.
    Elle gère :
    - les différentes scènes (menu, about, jeu, victoire, défaite)
    - les ressources graphiques
    - la logique du gameplay
    - l'affichage
*/
class Game {
public:
    Game();
    void run();

private:
    enum Scene {
        MenuScene,
        AboutScene,
        PlayingScene,
        WinScene,
        LoseScene
    };

    sf::RenderWindow window;
    sf::Clock frameClock;
    Scene scene;

    // Images de l'interface
    sf::Texture menuTexture;
    sf::Texture aboutTexture;
    sf::Texture backgroundTexture;
    sf::Sprite menuSprite;
    sf::Sprite aboutSprite;
    sf::Sprite backgroundSprite1;
    sf::Sprite backgroundSprite2;

    // Images du jeu
    sf::Texture playerRunTexture;
    sf::Texture playerDownTexture;
    sf::Texture birdTexture;
    sf::Texture stumpTexture;
    sf::Texture goalTexture;
    sf::Texture heartTexture;
    sf::Texture coinTexture;

    Player player;
    HUD hud;
    sf::Sprite goalSprite;
    bool goalActive;
    float goalSpeed;

    std::vector<Obstacle> obstacles;
    std::vector<Coin> coins;

    int lives;
    int score;
    float elapsedTime;
    float obstacleTimer;
    float coinTimer;
    float damageCooldown;

    // Défilement du décor
    float backgroundOffset;
    float backgroundTileWidth;

    // Délais générés une seule fois pour éviter des obstacles collés
    float nextObstacleDelay;
    float nextCoinDelay;

    static const unsigned int kWindowWidth;
    static const unsigned int kWindowHeight;
    static const float kGroundY;
    static const float kBaseSpeed;
    static const float kGameDuration;

    void processEvents();
    void update(float dt);
    void render();

    void updateMenuClick(int mouseX, int mouseY);
    void updateAboutClick(int mouseX, int mouseY);

    void startGame();
    void resetGame();

    void updateGameplay(float dt);
    void updateBackground(float dt);
    void spawnObstacle();
    void spawnCoin();
    void updateGoal(float dt);
    void handleCollisions();
    void removeOffscreenObjects();

    void drawOverlayMessage(const std::string& title,
                            const std::string& subtitle,
                            const sf::Color& color);

    sf::FloatRect scaledRect(float x, float y, float w, float h, const sf::Texture& texture) const;
    void fitSpriteToWindow(sf::Sprite& sprite, const sf::Texture& texture);
    float randomBetween(float minValue, float maxValue) const;
};

#endif
