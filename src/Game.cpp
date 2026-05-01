#include "../include/Game.hpp"
#include "../include/AssetLoader.hpp"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

#include <cstdlib>
#include <ctime>
#include <sstream>

const unsigned int Game::kWindowWidth = 1280;
const unsigned int Game::kWindowHeight = 720;
const float Game::kGroundY = 635.f;
const float Game::kBaseSpeed = 720.f;
const float Game::kGameDuration = 40.f;

Game::Game()
    : window(sf::VideoMode(kWindowWidth, kWindowHeight), "Run for Love"),
      frameClock(),
      scene(MenuScene),
      menuTexture(),
      aboutTexture(),
      backgroundTexture(),
      menuSprite(),
      aboutSprite(),
      backgroundSprite1(),
      backgroundSprite2(),
      playerRunTexture(),
      playerDownTexture(),
      birdTexture(),
      stumpTexture(),
      goalTexture(),
      heartTexture(),
      coinTexture(),
      player(),
      hud(),
      goalSprite(),
      goalActive(false),
      goalSpeed(kBaseSpeed),
      obstacles(),
      coins(),
      lives(3),
      score(0),
      elapsedTime(0.f),
      obstacleTimer(0.f),
      coinTimer(0.f),
      damageCooldown(0.f),
      backgroundOffset(0.f),
      backgroundTileWidth(static_cast<float>(kWindowWidth)),
      nextObstacleDelay(1.8f),
      nextCoinDelay(1.2f) {
    std::srand(static_cast<unsigned int>(std::time(NULL)));
    window.setFramerateLimit(60);

    AssetLoader::loadTexture(menuTexture, "assets/images/menu.png", "../assets/images/menu.png");
    AssetLoader::loadTexture(aboutTexture, "assets/images/about.png", "../assets/images/about.png");
    AssetLoader::loadTexture(backgroundTexture, "assets/images/background.png", "../assets/images/background.png");
    AssetLoader::loadTexture(playerRunTexture, "assets/images/player_run.png", "../assets/images/player_run.png");
    AssetLoader::loadTexture(playerDownTexture, "assets/images/player_down.png", "../assets/images/player_down.png");
    AssetLoader::loadTexture(birdTexture, "assets/images/bird.png", "../assets/images/bird.png");
    AssetLoader::loadTexture(stumpTexture, "assets/images/obstacle.png", "../assets/images/obstacle.png");
    AssetLoader::loadTexture(goalTexture, "assets/images/goal.png", "../assets/images/goal.png");
    AssetLoader::loadTexture(heartTexture, "assets/images/heart.png", "../assets/images/heart.png");
    AssetLoader::loadTexture(coinTexture, "assets/images/coin.png", "../assets/images/coin.png");

    menuSprite.setTexture(menuTexture, true);
    aboutSprite.setTexture(aboutTexture, true);
    backgroundSprite1.setTexture(backgroundTexture, true);
    backgroundSprite2.setTexture(backgroundTexture, true);
    goalSprite.setTexture(goalTexture, true);

    fitSpriteToWindow(menuSprite, menuTexture);
    fitSpriteToWindow(aboutSprite, aboutTexture);
    fitSpriteToWindow(backgroundSprite1, backgroundTexture);
    fitSpriteToWindow(backgroundSprite2, backgroundTexture);

    // Largeur utile d'une tuile de décor une fois adaptée à la fenêtre.
    backgroundTileWidth = backgroundSprite1.getGlobalBounds().width;
    backgroundSprite1.setPosition(0.f, 0.f);
    backgroundSprite2.setPosition(backgroundTileWidth, 0.f);

    // Réduction de l'image de l'objectif (la princesse)
    if (goalTexture.getSize().x != 0 && goalTexture.getSize().y != 0) {
        float targetHeight = 160.f;
        float scale = targetHeight / static_cast<float>(goalTexture.getSize().y);
        goalSprite.setScale(scale, scale);
    }

    player.setup(playerRunTexture, playerDownTexture);
    hud.setup(heartTexture);
    hud.loadFont();

    resetGame();
}

void Game::run() {
    while (window.isOpen()) {
        processEvents();

        float dt = frameClock.restart().asSeconds();
        if (dt > 0.033f) {
            dt = 0.033f;
        }

        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event event;

    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            if (scene == MenuScene) {
                updateMenuClick(event.mouseButton.x, event.mouseButton.y);
            } else if (scene == AboutScene) {
                updateAboutClick(event.mouseButton.x, event.mouseButton.y);
            }
        }

        if (event.type == sf::Event::KeyPressed) {
            if (scene == PlayingScene &&
                (event.key.code == sf::Keyboard::Space || event.key.code == sf::Keyboard::Up)) {
                player.jump();
            }

            if ((scene == WinScene || scene == LoseScene) && event.key.code == sf::Keyboard::Enter) {
                scene = MenuScene;
            }
        }
    }
}

void Game::update(float dt) {
    if (scene != PlayingScene) {
        return;
    }

    updateGameplay(dt);
}

void Game::render() {
    window.clear();

    if (scene == MenuScene) {
        window.draw(menuSprite);
    } else if (scene == AboutScene) {
        window.draw(aboutSprite);
    } else {
        // Le décor se dessine en deux morceaux pour créer un défilement infini.
        window.draw(backgroundSprite1);
        window.draw(backgroundSprite2);

        for (std::size_t i = 0; i < coins.size(); ++i) {
            coins[i].draw(window);
        }

        for (std::size_t i = 0; i < obstacles.size(); ++i) {
            obstacles[i].draw(window);
        }

        if (goalActive) {
            window.draw(goalSprite);
        }

        player.draw(window);
        hud.draw(window, lives, score, kGameDuration - elapsedTime);

        if (scene == WinScene) {
            drawOverlayMessage("VICTOIRE", "Le prince a rejoint sa bien-aimee !", sf::Color(80, 200, 120));
        } else if (scene == LoseScene) {
            drawOverlayMessage("DEFAITE", "Toutes les vies sont perdues. Appuyez sur ENTREE.", sf::Color(210, 80, 80));
        }
    }

    window.display();
}

void Game::updateMenuClick(int mouseX, int mouseY) {
    sf::FloatRect playRect = scaledRect(371.f, 132.f, 275.f, 84.f, menuTexture);
    sf::FloatRect aboutRect = scaledRect(370.f, 247.f, 278.f, 85.f, menuTexture);
    sf::FloatRect exitRect = scaledRect(370.f, 364.f, 280.f, 86.f, menuTexture);

    sf::Vector2f point(static_cast<float>(mouseX), static_cast<float>(mouseY));

    if (playRect.contains(point)) {
        startGame();
    } else if (aboutRect.contains(point)) {
        scene = AboutScene;
    } else if (exitRect.contains(point)) {
        window.close();
    }
}

void Game::updateAboutClick(int mouseX, int mouseY) {
    sf::FloatRect backRect = scaledRect(392.f, 471.f, 241.f, 74.f, aboutTexture);
    if (backRect.contains(static_cast<float>(mouseX), static_cast<float>(mouseY))) {
        scene = MenuScene;
    }
}

void Game::startGame() {
    resetGame();
    scene = PlayingScene;
}

void Game::resetGame() {
    lives = 3;
    score = 0;
    elapsedTime = 0.f;
    obstacleTimer = 0.f;
    coinTimer = 0.f;
    damageCooldown = 0.f;
    goalActive = false;
    goalSpeed = kBaseSpeed;
    backgroundOffset = 0.f;

    // Au démarrage on choisit des délais raisonnables pour laisser de l'espace.
    nextObstacleDelay = randomBetween(1.6f, 2.5f);
    nextCoinDelay = randomBetween(1.0f, 1.8f);

    obstacles.clear();
    coins.clear();

    player.reset(sf::Vector2f(170.f, kGroundY));
    goalSprite.setPosition(kWindowWidth + 450.f, kGroundY - goalSprite.getGlobalBounds().height);
    backgroundSprite1.setPosition(0.f, 0.f);
    backgroundSprite2.setPosition(backgroundTileWidth, 0.f);
}

void Game::updateGameplay(float dt) {
    elapsedTime += dt;
    obstacleTimer += dt;
    coinTimer += dt;

    float currentSpeed = kBaseSpeed + elapsedTime * 8.f;
    goalSpeed = currentSpeed;

    // Mise à jour du décor qui défile.
    updateBackground(dt);

    player.setCrouching(sf::Keyboard::isKeyPressed(sf::Keyboard::Down));
    player.update(dt, kGroundY);

    // On compare avec un délai tiré une seule fois.
    if (obstacleTimer >= nextObstacleDelay) {
        spawnObstacle();
        obstacleTimer = 0.f;
        nextObstacleDelay = randomBetween(1.6f, 2.6f);
    }

    if (coinTimer >= nextCoinDelay) {
        spawnCoin();
        coinTimer = 0.f;
        nextCoinDelay = randomBetween(0.9f, 1.8f);
    }

    for (std::size_t i = 0; i < obstacles.size(); ++i) {
        obstacles[i].update(dt);
    }

    for (std::size_t i = 0; i < coins.size(); ++i) {
        coins[i].update(dt);
    }

    if (elapsedTime >= 28.f) {
        goalActive = true;
    }

    updateGoal(dt);

    if (damageCooldown > 0.f) {
        damageCooldown -= dt;
    }

    handleCollisions();
    removeOffscreenObjects();

    if (goalActive && player.getBounds().intersects(goalSprite.getGlobalBounds())) {
        scene = WinScene;
    }

    if (lives <= 0) {
        scene = LoseScene;
    }
}

void Game::updateBackground(float dt) {
    float currentSpeed = kBaseSpeed + elapsedTime * 8.f;
    backgroundOffset += currentSpeed * 0.35f * dt;

    if (backgroundOffset >= backgroundTileWidth) {
        backgroundOffset -= backgroundTileWidth;
    }

    backgroundSprite1.setPosition(-backgroundOffset, 0.f);
    backgroundSprite2.setPosition(-backgroundOffset + backgroundTileWidth, 0.f);
}

void Game::spawnObstacle() {
    float currentSpeed = kBaseSpeed + elapsedTime * 8.f;

    // On regarde le dernier obstacle pour forcer une distance minimale.
    float minX = static_cast<float>(kWindowWidth + 50);
    if (!obstacles.empty()) {
        sf::FloatRect lastBounds = obstacles.back().getBounds();
        float requiredGap = (obstacles.back().getType() == Obstacle::Ground) ? 260.f : 320.f;
        float candidate = lastBounds.left + lastBounds.width + requiredGap;
        if (candidate > minX) {
            minX = candidate;
        }
    }

    if (std::rand() % 2 == 0) {
        Obstacle stump(stumpTexture,
                       Obstacle::Ground,
                       sf::Vector2f(minX, kGroundY - 110.f),
                       currentSpeed);
        obstacles.push_back(stump);
    } else {
        Obstacle bird(birdTexture,
                      Obstacle::Flying,
                      sf::Vector2f(minX, kGroundY - 250.f),
                      currentSpeed + 25.f);
        obstacles.push_back(bird);
    }
}

void Game::spawnCoin() {
    float currentSpeed = kBaseSpeed + elapsedTime * 8.f;
    float x = static_cast<float>(kWindowWidth + 60);

    // Si un obstacle arrive juste derrière, on décale la pièce.
    if (!obstacles.empty()) {
        float obstacleRight = obstacles.back().getBounds().left + obstacles.back().getBounds().width;
        if (obstacleRight + 120.f > x) {
            x = obstacleRight + 120.f;
        }
    }

    float y = kGroundY - 150.f - static_cast<float>(std::rand() % 120);
    Coin coin(coinTexture, sf::Vector2f(x, y), currentSpeed);
    coins.push_back(coin);
}

void Game::updateGoal(float dt) {
    if (!goalActive) {
        return;
    }

    goalSprite.move(-goalSpeed * dt, 0.f);
}

void Game::handleCollisions() {
    sf::FloatRect playerBounds = player.getBounds();

    if (damageCooldown <= 0.f) {
        for (std::size_t i = 0; i < obstacles.size(); ++i) {
            if (playerBounds.intersects(obstacles[i].getBounds())) {
                --lives;
                damageCooldown = 0.8f;
                obstacles.erase(obstacles.begin() + i);
                break;
            }
        }
    }

    for (std::size_t i = 0; i < coins.size();) {
        if (playerBounds.intersects(coins[i].getBounds())) {
            score += 10;
            coins.erase(coins.begin() + i);
        } else {
            ++i;
        }
    }
}

void Game::removeOffscreenObjects() {
    for (std::size_t i = 0; i < obstacles.size();) {
        if (obstacles[i].isOffScreen()) {
            obstacles.erase(obstacles.begin() + i);
        } else {
            ++i;
        }
    }

    for (std::size_t i = 0; i < coins.size();) {
        if (coins[i].isOffScreen()) {
            coins.erase(coins.begin() + i);
        } else {
            ++i;
        }
    }
}

void Game::drawOverlayMessage(const std::string& title,
                              const std::string& subtitle,
                              const sf::Color& color) {
    sf::RectangleShape overlay(sf::Vector2f(static_cast<float>(kWindowWidth), static_cast<float>(kWindowHeight)));
    overlay.setFillColor(sf::Color(0, 0, 0, 140));
    window.draw(overlay);

    sf::Font font;
    if (!AssetLoader::loadFont(font)) {
        return;
    }

    sf::Text titleText(title, font, 54);
    titleText.setFillColor(color);
    titleText.setOutlineColor(sf::Color::Black);
    titleText.setOutlineThickness(2.f);
    sf::FloatRect tb = titleText.getLocalBounds();
    titleText.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    titleText.setPosition(kWindowWidth / 2.f, 250.f);
    window.draw(titleText);

    sf::Text subtitleText(subtitle, font, 28);
    subtitleText.setFillColor(sf::Color::White);
    subtitleText.setOutlineColor(sf::Color::Black);
    subtitleText.setOutlineThickness(2.f);
    sf::FloatRect sb = subtitleText.getLocalBounds();
    subtitleText.setOrigin(sb.left + sb.width / 2.f, sb.top + sb.height / 2.f);
    subtitleText.setPosition(kWindowWidth / 2.f, 340.f);
    window.draw(subtitleText);
}

sf::FloatRect Game::scaledRect(float x, float y, float w, float h, const sf::Texture& texture) const {
    float scaleX = static_cast<float>(kWindowWidth) / texture.getSize().x;
    float scaleY = static_cast<float>(kWindowHeight) / texture.getSize().y;
    return sf::FloatRect(x * scaleX, y * scaleY, w * scaleX, h * scaleY);
}

void Game::fitSpriteToWindow(sf::Sprite& sprite, const sf::Texture& texture) {
    if (texture.getSize().x == 0 || texture.getSize().y == 0) {
        return;
    }

    float scaleX = static_cast<float>(kWindowWidth) / texture.getSize().x;
    float scaleY = static_cast<float>(kWindowHeight) / texture.getSize().y;
    sprite.setScale(scaleX, scaleY);
    sprite.setPosition(0.f, 0.f);
}

float Game::randomBetween(float minValue, float maxValue) const {
    float t = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
    return minValue + (maxValue - minValue) * t;
}
