#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Map.h"
#include "Pacman.h"
#include "Ghost.h"
#include <vector>
#include <iostream>
#include <sstream>
using namespace std;
using namespace sf;

static const char* ENTER_BUTTON_PATH = "resources/Enter.png";
static const char* EXIT_BUTTON_PATH = "resources/Exit.png";
static const char* TITLE_IMAGE_PATH = "resources/pacman_title.png";
static const char* GAME_BACKGROUND_PATH = "resources/fon.png";


enum GameState { MENU, GAME_PLAY, GAME_OVER, GAME_WIN };

 
enum MenuOption { START_GAME, EXIT_GAME };


void centerText(Text& text, const RenderWindow& window, float yOffset = 0.0f, float xOffset = 0.0f) {
    FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width / 2.0f,
        textRect.top + textRect.height / 2.0f);
    text.setPosition(window.getSize().x / 2.0f + xOffset, window.getSize().y / 2.0f + yOffset);
}


void centerSprite(Sprite& sprite, const RenderWindow& window, float yOffset = 0.0f, float xOffset = 0.0f) {
    FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    sprite.setPosition(window.getSize().x / 2.0f + xOffset, window.getSize().y / 2.0f + yOffset);
}

int main() {
    
    RenderWindow window(VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Pac-Man SFML");

  
    Font font;
    bool fontLoaded = true;
    if (!font.loadFromFile("arial.ttf")) { fontLoaded = false; }


    Map map;


    Pacman pac(9, 15);


    vector<Ghost*> ghosts = {
        new Ghost(9, 7, Color::Red, 1),
        new Ghost(8, 9, Color::Cyan, 2),
        new Ghost(9, 9, Color(255,182,193), 3),
        new Ghost(10,9, Color::Magenta, 4)
    };


    Texture enterTex, exitTex, titleImageTex, gameBgTex;
    bool buttonsLoaded = true;
    if (!enterTex.loadFromFile(ENTER_BUTTON_PATH)) buttonsLoaded = false;
    if (!exitTex.loadFromFile(EXIT_BUTTON_PATH)) buttonsLoaded = false;
    titleImageTex.loadFromFile(TITLE_IMAGE_PATH);
    gameBgTex.loadFromFile(GAME_BACKGROUND_PATH);

 
    Sprite enterSprite(enterTex);
    Sprite exitSprite(exitTex);
    Sprite titleImageSprite(titleImageTex);
    Sprite gameBgSprite(gameBgTex);


    Text scoreText, gameOverText, looseText, winText;
    if (fontLoaded) {
        scoreText.setFont(font);
        scoreText.setCharacterSize(20);
        scoreText.setFillColor(Color::White);
        scoreText.setPosition(8, 0);

        gameOverText.setFont(font);
        gameOverText.setCharacterSize(30);
        gameOverText.setFillColor(Color::White);

        looseText.setFont(font);
        looseText.setCharacterSize(60);
        looseText.setFillColor(Color::White);
        looseText.setString("ТЫ ПРОИГРАЛ");

        winText.setFont(font);
        winText.setCharacterSize(60);
        winText.setFillColor(Color::White);
        winText.setString("ТЫ ВЫИГРАЛ!");
    }

  
    GameState currentState = MENU;
    MenuOption selectedOption = START_GAME;

    Clock clock;
    bool powerConsumed = false; 

    
    auto setScaleAndPosition = [&](Sprite& sprite, const Texture& texture) {
        if (texture.getSize().x > 0)
            sprite.setScale((float)WINDOW_WIDTH / texture.getSize().x,
                (float)WINDOW_HEIGHT / texture.getSize().y);
        };
    setScaleAndPosition(gameBgSprite, gameBgTex);

   
    if (buttonsLoaded) {
        float scale = TILE_SIZE * MAP_WIDTH / (float)enterTex.getSize().x / 1.0f;
        enterSprite.setScale(scale, scale);
        exitSprite.setScale(scale, scale);
    }

 
    if (titleImageTex.getSize().x > 0) {
        float scale = TILE_SIZE * MAP_WIDTH / (float)titleImageTex.getSize().x / 2.0f;
        titleImageSprite.setScale(scale, scale);
    }

   
    auto resetGame = [&]() {
        pac.respawnAt(9, 15);
        pac.score = 0;
        pac.lives = 3;
        for (auto g : ghosts) g->respawn();
        map = Map();
        powerConsumed = false;
        currentState = GAME_PLAY;
        };


    auto resetRound = [&]() {
        pac.respawnAt(9, 15);
        for (auto g : ghosts) g->respawn();
        powerConsumed = false;
        if (pac.lives <= 0) currentState = GAME_OVER;
        };


    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {

        
            if (event.type == Event::Closed) window.close();

          
            if (event.type == Event::KeyPressed) {

                // ------------------- ИГРОВОЙ РЕЖИМ -------------------
                if (currentState == GAME_PLAY) {
                    if (event.key.code == Keyboard::W) pac.setDirection(0, -1);
                    if (event.key.code == Keyboard::S) pac.setDirection(0, 1);
                    if (event.key.code == Keyboard::A) pac.setDirection(-1, 0);
                    if (event.key.code == Keyboard::D) pac.setDirection(1, 0);
                }

                // ------------------------ МЕНЮ ------------------------
                else if (currentState == MENU) {
                    
                    if (event.key.code == Keyboard::W ||
                        event.key.code == Keyboard::S ||
                        event.key.code == Keyboard::Up ||
                        event.key.code == Keyboard::Down)
                    {
                        selectedOption = (selectedOption == START_GAME) ? EXIT_GAME : START_GAME;
                    }

                 
                    if (event.key.code == Keyboard::Space ||
                        event.key.code == Keyboard::Return)
                    {
                        if (selectedOption == START_GAME)
                            resetGame();
                        else
                            window.close();
                    }
                }
            }
        }

        // ---------------- ЛОГИКА ИГРЫ -----------------
        if (currentState == GAME_PLAY) {

 
            if (clock.getElapsedTime().asMilliseconds() > 80) {

                
                pac.update(map);

               
                if (!pac.powerMode) powerConsumed = false;

              
                if (pac.powerMode && !powerConsumed) {
                    for (auto g : ghosts) g->setFrightened(8.0f);
                    powerConsumed = true;
                }

              
                bool pacDied = false;
                for (auto g : ghosts) {
                    g->update(map, pac, ghosts);

                 
                    if (pac.getX() == g->getX() && pac.getY() == g->getY() && !g->inBox) {

                        if (g->isFrightenedActive()) {
                           
                            g->respawn();
                            pac.score += 200;
                        }
                        else {
                          
                            pac.lives--;
                            resetRound();
                            pacDied = true;
                            break;
                        }
                    }
                }

                if (pacDied) clock.restart();
                clock.restart();
            }
        }

        // ------------------ ОТРИСОВКА -------------------
        window.clear();

        // -------------------- ИГРА ----------------------
        if (currentState == GAME_PLAY) {
            if (gameBgTex.getSize().x > 0) window.draw(gameBgSprite);

            map.draw(window);
            pac.draw(window);
            for (auto g : ghosts) g->draw(window);

            if (fontLoaded) {
                scoreText.setString("Score: " + to_string(pac.score) +
                    "    Lives: " + to_string(pac.lives));
                window.draw(scoreText);
            }
        }

        // --------------------- МЕНЮ ---------------------
        else if (currentState == MENU) {
            window.clear(sf::Color::Black);

          
            if (titleImageTex.getSize().x > 0) {
                centerSprite(titleImageSprite, window, -180.0f);
                window.draw(titleImageSprite);
            }

          
            float total_height = enterSprite.getGlobalBounds().height * 2 + 10.0f;
            float button_y_start = (window.getSize().y - total_height) / 2.0f;

            enterSprite.setOrigin(enterSprite.getLocalBounds().width / 2.0f, 0.0f);
            enterSprite.setPosition(window.getSize().x / 2.0f, button_y_start);

            float button_spacing = enterSprite.getGlobalBounds().height + 10.0f;

            if (buttonsLoaded) {
                enterSprite.setColor((selectedOption == START_GAME) ? sf::Color::Yellow : sf::Color::White);
                window.draw(enterSprite);

                exitSprite.setColor((selectedOption == EXIT_GAME) ? sf::Color::Yellow : sf::Color::White);
                exitSprite.setOrigin(exitSprite.getLocalBounds().width / 2.0f, 0.0f);
                exitSprite.setPosition(window.getSize().x / 2.0f, button_y_start + button_spacing);
                window.draw(exitSprite);
            }
        }

        // ----------------- ПРОИГРЫШ / ПОБЕДА --------------------
        else if (currentState == GAME_OVER || currentState == GAME_WIN) {
            window.clear(sf::Color::Blue); 

            Text& mainText = (currentState == GAME_OVER) ? looseText : winText;

            centerText(mainText, window, -50.0f);
            window.draw(mainText);

            gameOverText.setString("Финальный Счет: " + std::to_string(pac.score));
            centerText(gameOverText, window, 20.0f);
            window.draw(gameOverText);

            if (buttonsLoaded) {
                centerSprite(exitSprite, window, 150.0f);
                window.draw(exitSprite);
            }

            if (Keyboard::isKeyPressed(sf::Keyboard::Space) ||
                Keyboard::isKeyPressed(sf::Keyboard::Escape))
                window.close();
        }

        window.display();
    }

  
    for (auto g : ghosts) delete g;

    return 0;
}
