#include <SFML/Graphics.hpp>
#include <vector>
#include<string>
#include <cstdlib>
#include <ctime>
#include <iostream>

struct LevelData {
    sf::Texture platformTexture;
};
struct Enemy {
    sf::Sprite sprite;
    bool facingRight;
    int frame;
    float animationTimer;
};

bool displayMainMenu(sf::RenderWindow* window) {
    sf::Texture backgroundtexture;
    if (!backgroundtexture.loadFromFile("background.jpg")) {
        exit(1);
    }
    sf::Sprite backgroundSprite;
    backgroundSprite.setTexture(backgroundtexture);
    backgroundSprite.setScale(
        float(window->getSize().x) / backgroundtexture.getSize().x,
        float(window->getSize().y) / backgroundtexture.getSize().y);

    sf::Font font;
    if (!font.loadFromFile("ARIAL.TTF")) {
        return false;
    }

    sf::Text title("The Knight Game", font, 80);
    title.setFillColor(sf::Color::White);
    title.setPosition(400.f, 200.f);

    sf::Text playButton("Start The Game", font, 50);
    playButton.setFillColor(sf::Color::White);
    playButton.setPosition(700.f, 400.f);

    sf::Text exitButton("Exit The Game", font, 50);
    exitButton.setFillColor(sf::Color::White);
    exitButton.setPosition(700.f, 500.f);

    while (window->isOpen()) {
        sf::Event event;
        while (window->pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window->close();
            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mousePos = window->mapPixelToCoords(sf::Mouse::getPosition(*window));
                if (playButton.getGlobalBounds().contains(mousePos)) {
                    return true;
                }
                if (exitButton.getGlobalBounds().contains(mousePos)) {
                    return false;
                }
            }
        }
        window->clear(sf::Color::Black);
        window->draw(backgroundSprite);
        window->draw(title);
        window->draw(playButton);
        window->draw(exitButton);
        window->display();
    }
    return false;
}

void initializeGameWindow(sf::RenderWindow* window, sf::Sprite* backgroundSprite, sf::Texture* backgroundTexture, int level) {
    window->create(sf::VideoMode(1600, 1000), "THE KNIGHT GAME");
    window->setFramerateLimit(60);
    switch (level) {
    case 1:
    case 2:
        if (!backgroundTexture->loadFromFile("lvl.jpg")) {
            exit(1);
        }
        break;
    case 3:
        if (!backgroundTexture->loadFromFile("boss lvl.jpg")) {
            exit(1);
        }
        break;
    }
    backgroundSprite->setTexture(*backgroundTexture);
    backgroundSprite->setScale(
        float(window->getSize().x) / backgroundTexture->getSize().x,
        float(window->getSize().y) / backgroundTexture->getSize().y);
}

void handlePlayerMovement(sf::RenderWindow* window, sf::Sprite& player, int* level, float& velocityY, bool& canJump, bool haskey, bool& facingRight, bool& inputlocked) {
    sf::Event event;
    while (window->pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window->close();
    }
    if (!inputlocked) {
        float moveSpeed = 5.f;
        sf::FloatRect bounds = player.getGlobalBounds();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            if (bounds.left > 0)
                player.move(-moveSpeed, 0.f);
            facingRight = false;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            if (bounds.left + bounds.width < window->getSize().x + 200)
                player.move(moveSpeed, 0.f);
            facingRight = true;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && canJump) {
            velocityY = -13.f;
            canJump = false;
        }
        if (player.getPosition().x > window->getSize().x && *level < 3 && haskey) {
            (*level)++;
        }
    }
}

void setupLevel1(LevelData& data, sf::Texture& key_texture, std::vector<sf::RectangleShape>& platforms, std::vector<sf::RectangleShape>& keys, sf::RenderWindow* window) {
    platforms.clear();
    keys.clear();
    sf::RectangleShape ground(sf::Vector2f(1800.f, 100.f));
    ground.setTexture(&data.platformTexture);
    ground.setPosition(0.f, 740.f);
    platforms.push_back(ground);
    sf::RectangleShape mid1(sf::Vector2f(200.f, 30.f));
    mid1.setTexture(&data.platformTexture);
    mid1.setPosition(100.f, 600.f);
    platforms.push_back(mid1);
    sf::RectangleShape mid2(sf::Vector2f(200.f, 30.f));
    mid2.setTexture(&data.platformTexture);
    mid2.setPosition(350.f, 550.f);
    platforms.push_back(mid2);
    sf::RectangleShape mid3(sf::Vector2f(200.f, 30.f));
    mid3.setTexture(&data.platformTexture);
    mid3.setPosition(600.f, 450.f);
    platforms.push_back(mid3);
    sf::RectangleShape mid4(sf::Vector2f(200.f, 30.f));
    mid4.setTexture(&data.platformTexture);
    mid4.setPosition(850.f, 350.f);
    platforms.push_back(mid4);
    sf::RectangleShape wall(sf::Vector2f(200.f, 30.f));
    wall.setTexture(&data.platformTexture);
    wall.setPosition(1100.f, 250.f);
    platforms.push_back(wall);
    sf::RectangleShape key(sf::Vector2f(150.f, 50.f));
    key.setTexture(&key_texture);
    key.setPosition(1150, 200.f);
    keys.push_back(key);
}

void setupLevel2(LevelData& data, sf::Texture& key_texture, std::vector<sf::RectangleShape>& platforms, std::vector<sf::RectangleShape>& keys, sf::Sprite* player, sf::RenderWindow* window) {
    platforms.clear();
    keys.clear();
    player->setPosition(0.f, 500.f);
    sf::RectangleShape ground(sf::Vector2f(1800.f, 100.f));
    ground.setTexture(&data.platformTexture);
    ground.setPosition(0.f, 740.f);
    platforms.push_back(ground);
    sf::RectangleShape mid1(sf::Vector2f(200.f, 30.f));
    mid1.setTexture(&data.platformTexture);
    mid1.setPosition(1100.f, 600.f);
    platforms.push_back(mid1);
    sf::RectangleShape mid2(sf::Vector2f(200.f, 30.f));
    mid2.setTexture(&data.platformTexture);
    mid2.setPosition(850.f, 550.f);
    platforms.push_back(mid2);
    sf::RectangleShape mid3(sf::Vector2f(200.f, 30.f));
    mid3.setTexture(&data.platformTexture);
    mid3.setPosition(600.f, 450.f);
    platforms.push_back(mid3);
    sf::RectangleShape mid4(sf::Vector2f(200.f, 30.f));
    mid4.setTexture(&data.platformTexture);
    mid4.setPosition(350.f, 350.f);
    platforms.push_back(mid4);
    sf::RectangleShape wall(sf::Vector2f(200.f, 30.f));
    wall.setTexture(&data.platformTexture);
    wall.setPosition(100.f, 250.f);
    platforms.push_back(wall);
    sf::RectangleShape key(sf::Vector2f(150.f, 50.f));
    key.setTexture(&key_texture);
    key.setPosition(50.f, 200.f);
    keys.push_back(key);
}

void setupLevel3(LevelData& data, std::vector<sf::RectangleShape>& platforms, sf::Sprite* player, std::vector<Enemy>* enemies, sf::Texture& enemytexture) {
    platforms.clear();
    player->setPosition(0.f, 500.f);

    sf::RectangleShape ground(sf::Vector2f(1800.f, 100.f));
    ground.setTexture(&data.platformTexture);
    ground.setPosition(0.f, 740.f);
    platforms.push_back(ground);

    std::vector<sf::Vector2f> enemyPositions = {
        {1400.f, 620.f}, {-300.f, 620.f}, {1800.f, 620.f}, {-100.f, 620.f}, {2000.f, 620.f}
    };

    for (auto& pos : enemyPositions) {
        Enemy enemy;
        enemy.sprite.setTexture(enemytexture);
        enemy.sprite.setPosition(pos);
        enemy.sprite.setScale(2.f, 2.f);
        enemy.facingRight = true;
        enemies->push_back(enemy);
    }


    Enemy boss;
    boss.sprite.setTexture(enemytexture);
    boss.sprite.setPosition(1000.f, 560.f);
    boss.sprite.setScale(3.f, 3.f);
    boss.facingRight = true;
    boss.frame = 0;
    boss.animationTimer = 0.f;
    enemies->push_back(boss);
}

void deathlevel(std::vector<Enemy>* enemies, sf::Texture& enemytexture) {

    Enemy boss;
    boss.sprite.setTexture(enemytexture);
    boss.sprite.setPosition(2000.f, 350.f);
    boss.sprite.setScale(7.f, 7.f);
    boss.facingRight = true;
    boss.frame = 0;
    boss.animationTimer = 0.f;
    enemies->push_back(boss);
}

bool showGameOverScreen(sf::RenderWindow& window, sf::Font& healthfont, sf::Font font) {
    sf::Text gameOverText("Only in Death,\nDoes Duty End", font, 50);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(200, 150);
    gameOverText.setScale(3.f, 3.f);

    sf::Text tryAgainText("Press T to Try Again", healthfont, 30);
    tryAgainText.setFillColor(sf::Color::White);
    tryAgainText.setPosition(200, 550);

    sf::Text exitText("Press E to Exit", healthfont, 30);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(200, 500);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::T)
                    return true;
                else if (event.key.code == sf::Keyboard::E)
                    return false;
            }
        }

        window.clear();
        window.draw(gameOverText);
        window.draw(tryAgainText);
        window.draw(exitText);
        window.display();
    }

    return false;
}


void drawGame(sf::RenderWindow* window, sf::Sprite* backgroundSprite, sf::Sprite player, const std::vector<sf::RectangleShape>& platforms, const std::vector<sf::RectangleShape>& keys, bool showKey, std::vector<Enemy>* enemies, sf::Text healthtext, sf::Text tiredtext, bool inputlocked)
{

    window->clear(sf::Color::White);
    window->draw(*backgroundSprite);
    window->draw(player);
    for (const auto& platform : platforms)
        window->draw(platform);
    if (showKey) {
        for (const auto& key : keys)
            window->draw(key);
    }
    for (auto& enemy : *enemies)
        window->draw(enemy.sprite);
    if (inputlocked)
        window->draw(tiredtext);
    window->draw(healthtext);
    window->display();
}




int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    sf::RenderWindow window;
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
    sf::Texture key_texture;
    if (!key_texture.loadFromFile("key.png"))
        return 0;



    sf::Texture enemytextureright, enemytextureleft, enemyattackright, enemyattackleft;
    if (!enemytextureright.loadFromFile("enemymoveright.png"))return 0;
    if (!enemytextureleft.loadFromFile("enemymoveleft.png"))return 0;
    if (!enemyattackright.loadFromFile("enemyattackright.png"))return 0;
    if (!enemyattackleft.loadFromFile("enemyattackleft.png"))return 0;

    sf::Sprite keySprite;
    keySprite.setTexture(key_texture);
    LevelData levelData;
    if (!levelData.platformTexture.loadFromFile("ground.jpg")) return 0;


    int level = 1;
    int currentLevel = 1;
    bool hasKey = false;

    sf::Texture idlerightTexture, idleleftTexture, moverightTexture, moveleftTexture, jumprightTexture, jumpleftTexture, attackRightTexture, attackLeftTexture, tired, deathtexture;
    if (!idlerightTexture.loadFromFile("idleright.png")) return 0;
    if (!idleleftTexture.loadFromFile("idleleft.png")) return 0;
    if (!moverightTexture.loadFromFile("runright.png")) return 0;
    if (!moveleftTexture.loadFromFile("runleft.png")) return 0;
    if (!jumprightTexture.loadFromFile("jumpright.png")) return 0;
    if (!jumpleftTexture.loadFromFile("jumpleft.png")) return 0;
    if (!attackRightTexture.loadFromFile("attackright.png")) return 0;
    if (!attackLeftTexture.loadFromFile("attackleft.png")) return 0;
    if (!tired.loadFromFile("tired.png")) return 0;
    if (!deathtexture.loadFromFile("Death.png")) return 0;

    sf::Sprite player;
    player.setTexture(idlerightTexture);
    player.setPosition(0.f, 500.f);
    player.setScale(2.f, 2.5f);

    enum class State { Idle, Move, Jump, Attack };
    State currentState = State::Idle;

    int health = 20;
    sf::Font font, healthfont;
    if (!font.loadFromFile("gothic.TTF")) return false;
    if (!healthfont.loadFromFile("ARIAL.TTF")) return false;

    sf::Text quote("ONLY IN DEATH,\nDOES DUTY END", font, 50);
    sf::Text healthtext("HP: ", healthfont, 20);
    sf::Text tiredtext("YOU ARE TIRED", healthfont, 30);
    tiredtext.setFillColor(sf::Color::Red);
    healthtext.setFillColor(sf::Color::Red);
    quote.setScale(3.f, 3.f);
    quote.setFillColor(sf::Color::Red);
    quote.setPosition(500.f, 300.f);
    healthtext.setScale(1.f, 1.f);

    float timer = 0.f;

    float attacktimer = 0.f, attackholdtimer = 0.f;;
    float velocityY = 0.f;
    const float gravity = 0.5f;
    bool isOnGround = false;
    bool canJump = true;
    bool hit = false;
    bool inputlocked = false;
    bool death = false;
    bool enemyfacingright = true;

    int deathcounter = 1;
    int frame = 0;
    float animationTimer = 0.f;
    const float animationSpeed = 0.05f;
    sf::Vector2i frameSize(64, 64);
    bool isAttacking = false;
    bool facingRight = true;
    bool playagain;

    std::vector<sf::RectangleShape> platforms;
    std::vector<sf::RectangleShape> keys;
    std::vector<Enemy> enemies;


    initializeGameWindow(&window, &backgroundSprite, &backgroundTexture, level);
    setupLevel1(levelData, key_texture, platforms, keys, &window);

    if (!displayMainMenu(&window)) return 0;

    while (window.isOpen()) {
        handlePlayerMovement(&window, player, &level, velocityY, canJump, hasKey, facingRight, inputlocked);

        healthtext.setString("HP:" + std::to_string(health));
        healthtext.setPosition(player.getPosition().x + 40.f, player.getPosition().y - 20.f);
        if (!inputlocked) {
            if (!isAttacking) {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
                    currentState = State::Attack;
                    isAttacking = true;
                    facingRight = false;
                    hit = true;
                    animationTimer = 0.f;
                }
                else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
                    currentState = State::Attack;
                    hit = true;
                    isAttacking = true;
                    facingRight = true;
                    animationTimer = 0.f;
                }
                else
                    hit = false;
            }

            if (!isAttacking) {
                if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) && isOnGround) {
                    currentState = State::Move;
                }
                else if (!isOnGround) {
                    currentState = State::Jump;
                }
                else {
                    currentState = State::Idle;
                }
            }

            switch (currentState) {
            case State::Idle:
                player.setTexture(facingRight ? idlerightTexture : idleleftTexture);
                break;
            case State::Move:
                player.setTexture(facingRight ? moverightTexture : moveleftTexture);
                break;
            case State::Jump:
                player.setTexture(facingRight ? jumprightTexture : jumpleftTexture);
                break;
            case State::Attack:
                player.setTexture(facingRight ? attackRightTexture : attackLeftTexture);
                break;
            }

            animationTimer += animationSpeed;
            if (animationTimer >= animationSpeed) {
                frame++;
                if (frame >= player.getTexture()->getSize().x / frameSize.x) {
                    frame = 0;
                    if (currentState == State::Attack) {
                        isAttacking = false;
                    }
                }
                animationTimer = 0.f;
            }

            player.setTextureRect(sf::IntRect(frame * frameSize.x, 0, frameSize.x, frameSize.y));
            velocityY += gravity;
            player.move(0.f, velocityY);

            isOnGround = false;
            for (auto& platform : platforms) {
                if (player.getGlobalBounds().intersects(platform.getGlobalBounds())) {
                    sf::FloatRect playerBounds = player.getGlobalBounds();
                    sf::FloatRect platformBounds = platform.getGlobalBounds();
                    if (playerBounds.top + playerBounds.height - velocityY <= platformBounds.top) {
                        player.setPosition(player.getPosition().x, platformBounds.top - playerBounds.height);
                        velocityY = 0.f;
                        isOnGround = true;
                        canJump = true;
                    }
                }
            }
        }

        for (auto& key : keys) {
            if ((level == 1 || level == 2) && player.getGlobalBounds().intersects(key.getGlobalBounds())) {
                hasKey = true;
            }
        }
        if (inputlocked) {
            tiredtext.setPosition(player.getPosition().x + 20.f, player.getPosition().y - 60.f);
            player.setTexture(tired);
        }

        for (auto it = enemies.begin(); it != enemies.end(); ) {
            if (player.getGlobalBounds().intersects(it->sprite.getGlobalBounds()) && hit) {
                it = enemies.erase(it);
            }
            else {
                if (player.getPosition().x + 5 > it->sprite.getPosition().x) {
                    it->sprite.move(1.f, 0.f);
                    it->facingRight = true;
                    it->sprite.setTexture(enemytextureright);
                }
                else if (player.getPosition().x + 5 < it->sprite.getPosition().x) {
                    it->sprite.move(-1.f, 0.f);
                    it->facingRight = false;
                    it->sprite.setTexture(enemytextureleft);
                }

                else if (inputlocked && player.getPosition().x + 5 == it->sprite.getPosition().x) {
                    it->sprite.setTexture(enemyattackleft);
                    player.setTexture(deathtexture);
                    death = true;
                }
                if (player.getGlobalBounds().intersects(it->sprite.getGlobalBounds())) {
                    attacktimer += 1.f;
                    if (attacktimer == 30.f) {
                        if (inputlocked)
                            health -= 10;
                        else
                            health--;
                        attacktimer = 0.f;

                        if (it->facingRight)
                            it->sprite.setTexture(enemyattackright);
                        else
                            it->sprite.setTexture(enemyattackleft);
                    }
                }
                ++it;
            }
        }

        if (health <= 0) {
            player.setTexture(deathtexture);
            playagain = showGameOverScreen(window, healthfont, font);
            if (playagain) {
                level = 1;
                currentLevel = 1;
                hasKey = false;
                health = 20;
                player.setPosition(0.f, 500.f);
                enemies.clear();
                keys.clear();
                platforms.clear();
                deathcounter = 1;
                inputlocked = false;
                hit = false;
                death = false;
                velocityY = 0.f;
                initializeGameWindow(&window, &backgroundSprite, &backgroundTexture, level);
                setupLevel1(levelData, key_texture, platforms, keys, &window);
            }
            else {
                return 0;
            }
        }

        if (level != currentLevel) {
            currentLevel = level;
            initializeGameWindow(&window, &backgroundSprite, &backgroundTexture, level);
            player.setPosition(0.f, 700.f);
            hasKey = false;
            if (level == 1)
                setupLevel1(levelData, key_texture, platforms, keys, &window);
            else if (level == 2)
                setupLevel2(levelData, key_texture, platforms, keys, &player, &window);
            else if (level == 3) {
                setupLevel3(levelData, platforms, &player, &enemies, enemytextureright);
                deathcounter++;
            }
        }
        if (deathcounter == 2 && enemies.empty()) {
            setupLevel3(levelData, platforms, &player, &enemies, enemytextureright);
            deathcounter++;
        }

        if (deathcounter == 3 && enemies.empty()) {
            deathcounter++;
            deathlevel(&enemies, enemytextureright);
            inputlocked = true;
            hit = false;
        }


        timer++;
        drawGame(&window, &backgroundSprite, player, platforms, keys, (level == 1 || level == 2) && !hasKey, &enemies, healthtext, tiredtext, inputlocked);
    }
    return 0;
}