#pragma once
#include <SFML/Graphics.hpp>
#include "Map.h"
#include <memory>
using namespace sf;
using namespace std;


class Pacman {
public:
    Pacman(int x = 0, int y = 0);

    void update(Map& map);
    void setDirection(int dx, int dy);
    void draw(RenderWindow& window);

    int getX() const;
    int getY() const;

    
    int lives;
    int score;
    bool powerMode;
    int powerTimer;

    
    void respawnAt(int newX, int newY);

private:
    int x, y;
    int dirX, dirY;
    int nextDirX, nextDirY;

    
    shared_ptr<Texture> texture;
    Sprite sprite;

    void ensureTextureLoaded();      // загрузка текстуры или fallback
    void restoreAppearance();        // выставляет texture->sprite, origin, scale, color
    void updateSpriteRotation();     // поворот в сторону движения
};