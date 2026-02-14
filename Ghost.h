#pragma once
#include <SFML/Graphics.hpp>
#include "Map.h"
#include "Pacman.h"
#include <vector>
using namespace sf;
using namespace std;

class Ghost {
public:
    Ghost(int x, int y, Color color, int id);

    void update(Map& map, const Pacman& pacman, const vector<Ghost*>& others);
    void draw(RenderWindow& window);

    void respawn();
    void setFrightened(float seconds); 
    bool isFrightenedActive() const { return isScared; }

    int getX() const { return x; }
    int getY() const { return y; }

    bool inBox;

    int ghostID;

private:
    int x, y;
    int spawnX, spawnY;
    int dirX, dirY;
    float frightenedDuration;
    float frightenedTimer;    
    int respawnTimer;
    bool isScared;

    Texture normalTexture;
    Texture scaredTexture;
    Sprite sprite;
    Color baseColor;

    Clock clockScared; 

    bool isCollidingWithOtherGhost(const vector<Ghost*>& others);
    void setSpriteFromTexture(Texture& tex);
};