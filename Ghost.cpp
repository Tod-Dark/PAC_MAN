#include "Ghost.h"
#include "Constants.h"
#include <cstdlib>
#include <cmath>
#include <iostream>
using namespace std;
using namespace sf;


Ghost::Ghost(int x, int y, Color color, int id)
    : x(x), y(y), spawnX(x), spawnY(y), dirX(1), dirY(0),
    baseColor(color), inBox(true), respawnTimer(2 * 3),
    isScared(false), frightenedDuration(0.0f), frightenedTimer(0.0f), ghostID(id)
{
   
    string normalPath;
    if (ghostID == 1) normalPath = "resources/pngwing.com (4).png"; // red
    else if (ghostID == 2) normalPath = "resources/pngwing.com (3).png"; // cyan
    else if (ghostID == 3) normalPath = "resources/pngwing.com (2).png"; // pink
    else if (ghostID == 4) normalPath = "resources/pngwing.com (5).png"; // orange/magenta
    else normalPath = "resources/pngwing.com (4).png";

    
    string scaredPath = "resources/pngwing.com.png";

    if (!normalTexture.loadFromFile(normalPath)) {
        cerr << "Warning: cannot load ghost normal texture: " << normalPath << "\n";
       
        Image img; img.create(TILE_SIZE, TILE_SIZE, baseColor);
        normalTexture.loadFromImage(img);
    }

    if (!scaredTexture.loadFromFile(scaredPath)) {
        cerr << "Warning: cannot load ghost scared texture: " << scaredPath << "\n";
    
        Image img; img.create(TILE_SIZE, TILE_SIZE, sf::Color(100, 100, 255));
        scaredTexture.loadFromImage(img);
    }

    
    setSpriteFromTexture(normalTexture);
}

void Ghost::setSpriteFromTexture(sf::Texture& tex) {
    sprite.setTexture(tex);
   
    FloatRect b = sprite.getLocalBounds();
    sprite.setOrigin(b.width / 2.0f, b.height / 2.0f);
    if (tex.getSize().x > 0) {
        float sx = (float)TILE_SIZE / tex.getSize().x;
        float sy = (float)TILE_SIZE / tex.getSize().y;
        sprite.setScale(sx, sy);
    }
}

void Ghost::setFrightened(float seconds) {
    isScared = true;
    frightenedDuration = seconds;
    clockScared.restart();

    sprite.setTexture(scaredTexture);
}

void Ghost::respawn() {
    x = spawnX;
    y = spawnY;
    inBox = true;
    respawnTimer = 8 * 3;
    isScared = false;
  
    sprite.setTexture(normalTexture);
}

bool Ghost::isCollidingWithOtherGhost(const std::vector<Ghost*>& others) {
    for (auto g : others) {
        if (g->ghostID != ghostID && g->x == x && g->y == y)
            return true;
    }
    return false;
}

void Ghost::update(Map& map, const Pacman& pacman, const std::vector<Ghost*>& others) {
    if (inBox) {
        if (respawnTimer > 0) respawnTimer--;
        if (respawnTimer <= 0) inBox = false;
        return;
    }

   
    if (isScared) {
        float elapsed = clockScared.getElapsedTime().asSeconds();
        if (elapsed >= frightenedDuration) {
            isScared = false;
            sprite.setTexture(normalTexture);
        }
    }

    int tryX = 0, tryY = 0;

    int dx = pacman.getX() - x;
    int dy = pacman.getY() - y;

    if (!isScared && (abs(dx) + abs(dy) < 6)) {
        if (std::abs(dx) > std::abs(dy)) tryX = (dx > 0 ? 1 : -1);
        else tryY = (dy > 0 ? 1 : -1);
    }
    else {
        int dirs[4][2] = { {1,0},{-1,0},{0,1},{0,-1} };
        int idx = rand() % 4;
        tryX = dirs[idx][0];
        tryY = dirs[idx][1];
    }

    if (!map.isWall(x + tryX, y + tryY) && !map.isGhostBox(x + tryX, y + tryY)) {
        x += tryX;
        y += tryY;
        if (isCollidingWithOtherGhost(others)) {
            x -= tryX; y -= tryY;
        }
        else { dirX = tryX; dirY = tryY; }
    }
    else if (!map.isWall(x + dirX, y + dirY) && !map.isGhostBox(x + dirX, y + dirY)) {
        x += dirX;
        y += dirY;
        if (isCollidingWithOtherGhost(others)) { x -= dirX; y -= dirY; }
    }

    if (x < 0) x = MAP_WIDTH - 1;
    if (x >= MAP_WIDTH) x = 0;
}

void Ghost::draw(sf::RenderWindow& window) {
   
    sprite.setPosition(x * TILE_SIZE + TILE_SIZE / 2.0f, y * TILE_SIZE + TILE_SIZE / 2.0f);

    if (isScared) {
      
        sprite.setColor(sf::Color(200, 200, 255));
    }
    else {
        sprite.setColor(sf::Color::White);
    }

    window.draw(sprite);
}