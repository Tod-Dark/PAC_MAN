#include "Pacman.h"
#include "Constants.h"
#include <iostream>
using namespace std;
using namespace sf;


static const char* PACMAN_PATH = "resources/pngwing.com (6).png";

Pacman::Pacman(int x_, int y_)
    : x(x_), y(y_), dirX(0), dirY(0), nextDirX(0), nextDirY(0),
    lives(3), score(0), powerMode(false), powerTimer(0) 
{
    ensureTextureLoaded();
    restoreAppearance();
}

void Pacman::ensureTextureLoaded() {
    
    if (!texture) texture = make_shared<Texture>();

    if (!texture->loadFromFile(PACMAN_PATH)) {
        
        cerr << "Warning: Pacman texture not found: " << PACMAN_PATH << "\n";
        
        Image img;
        img.create(TILE_SIZE, TILE_SIZE, Color::Yellow);
        texture->loadFromImage(img);
    }
}

void Pacman::restoreAppearance() {
   
    sprite.setTexture(*texture);

    
   FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);

    
    if (texture->getSize().x > 0 && texture->getSize().y > 0) {
        float sx = (float)TILE_SIZE / texture->getSize().x;
        float sy = (float)TILE_SIZE / texture->getSize().y;
        sprite.setScale(sx, sy);
    }

   
    sprite.setColor(Color::White);

   
    sprite.setPosition(x * TILE_SIZE + TILE_SIZE / 2.0f, y * TILE_SIZE + TILE_SIZE / 2.0f);
}

void Pacman::respawnAt(int newX, int newY) {
    x = newX;
    y = newY;
    dirX = dirY = nextDirX = nextDirY = 0;
    powerMode = false;
    powerTimer = 0;
  
    ensureTextureLoaded();
    restoreAppearance();
}

void Pacman::setDirection(int dx, int dy) {
    nextDirX = dx;
    nextDirY = dy;
}

void Pacman::update(Map& map) {
 
    if (!map.isWall(x + nextDirX, y + nextDirY) && !map.isGhostBox(x + nextDirX, y + nextDirY)) {
        dirX = nextDirX;
        dirY = nextDirY;
    }

   
    if (!map.isWall(x + dirX, y + dirY) && !map.isGhostBox(x + dirX, y + dirY)) {
        x += dirX;
        y += dirY;
    }

   
   

    
    int pts = map.eatPoint(x, y);
    if (pts == 50) {
        powerMode = true;
        powerTimer = 10 * 5; 
    }
    score += pts;

    if (powerMode) {
        --powerTimer;
        if (powerTimer <= 0) powerMode = false;
    }

  
    updateSpriteRotation();
}

void Pacman::updateSpriteRotation() {
   
    sprite.setPosition(x * TILE_SIZE + TILE_SIZE / 2.0f, y * TILE_SIZE + TILE_SIZE / 2.0f);

   
    if (dirX == 1 && dirY == 0) {
        sprite.setRotation(0.f);     
    }
    else if (dirX == -1 && dirY == 0) {
        sprite.setRotation(180.f);   
    }
    else if (dirX == 0 && dirY == -1) {
        sprite.setRotation(270.f);   
    }
    else if (dirX == 0 && dirY == 1) {
        sprite.setRotation(90.f);   
    }
}

void Pacman::draw(RenderWindow& window) {
    
    sprite.setColor(Color::White);
    window.draw(sprite);
}

int Pacman::getX() const { return x; }
int Pacman::getY() const { return y; }