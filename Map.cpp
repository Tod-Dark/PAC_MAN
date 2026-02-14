#include "Map.h"
#include "Constants.h"
#include <iostream>
using namespace std;
using namespace sf;



Map::Map() {
    layout = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {0,2,2,2,1,2,2,2,2,2,2,2,2,1,2,2,2,2,0},
        {1,2,1,2,1,2,1,1,1,1,1,1,2,1,2,1,2,2,1},
        {1,3,1,2,1,2,2,2,2,1,2,2,2,1,2,1,2,3,1},
        {1,2,1,2,1,2,1,1,2,1,2,1,1,1,2,1,2,2,1},
        {1,2,2,2,2,2,1,2,2,1,2,1,2,2,2,2,2,2,1},
        {1,2,1,1,1,2,1,2,2,1,2,1,2,1,1,1,2,2,1},
        {1,2,2,2,1,2,1,2,1,0,1,1,2,1,2,2,2,2,1},
        {1,1,1,2,1,2,1,1,2,2,2,1,2,1,2,1,1,1,1},
        {0,2,2,2,1,2,2,2,0,0,0,2,2,1,2,2,2,2,0},
        {1,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1},
        {1,2,2,2,2,2,2,2,2,1,2,2,2,2,2,2,2,2,1},
        {1,1,2,1,1,1,1,1,1,1,1,1,1,1,1,2,1,1,1},
        {1,2,2,2,1,2,2,2,2,2,2,2,2,1,2,2,2,2,1},
        {1,2,1,2,1,2,1,1,1,1,1,1,2,1,1,1,2,2,1},
        {1,3,1,2,1,2,2,2,2,1,2,2,2,1,2,1,2,3,1},
        {1,2,1,2,1,2,1,1,2,1,2,1,1,1,2,1,2,2,1},
        {1,2,2,2,2,2,1,2,2,2,2,1,2,2,2,2,2,2,1},
        {1,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1,1},
        {0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

    wallShape.setSize(Vector2f(TILE_SIZE, TILE_SIZE));
    wallShape.setFillColor(Color::Blue);

    boxShape.setSize(Vector2f(TILE_SIZE, TILE_SIZE));
    boxShape.setFillColor(Color(60, 60, 120));

   
    if (!cherryTexture.loadFromFile("resources/pngwing.com (1).png")) {
        cerr << "Warning: cherry texture not found: resources/pngwing.com (1).png\n";
       
    }
}

void Map::draw(RenderWindow& window) {
    for (int y = 0; y < MAP_HEIGHT; ++y) {
        for (int x = 0; x < MAP_WIDTH; ++x) {
            int tile = layout[y][x];
            if (tile == 1) {
                wallShape.setPosition(x * TILE_SIZE, y * TILE_SIZE);
                window.draw(wallShape);
            }
            else if (tile == 2) {
                CircleShape dot(3);
                dot.setFillColor(Color::White);
                dot.setPosition(x * TILE_SIZE + TILE_SIZE / 2 - 3, y * TILE_SIZE + TILE_SIZE / 2 - 3);
                window.draw(dot);
            }
            else if (tile == 3) {
                
                if (cherryTexture.getSize().x > 0) {
                    Sprite cherry(cherryTexture);
                    float sx = (float)TILE_SIZE / cherryTexture.getSize().x;
                    float sy = (float)TILE_SIZE / cherryTexture.getSize().y;
                    cherry.setScale(sx, sy);
                    cherry.setPosition(x * TILE_SIZE, y * TILE_SIZE);
                    window.draw(cherry);
                }
                else {
                    CircleShape bigDot(7);
                    bigDot.setFillColor(Color::White);
                    bigDot.setPosition(x * TILE_SIZE + TILE_SIZE / 2 - 7, y * TILE_SIZE + TILE_SIZE / 2 - 7);
                    window.draw(bigDot);
                }
            }
            else if (tile == 4) {
                boxShape.setPosition(x * TILE_SIZE, y * TILE_SIZE);
                window.draw(boxShape);
            }
        }
    }
}

bool Map::isWall(int x, int y) const {
    if (x < 0 || y < 0 || x >= MAP_WIDTH || y >= MAP_HEIGHT) return true;
    return layout[y][x] == 1;
}

bool Map::isGhostBox(int x, int y) const {
    if (x < 0 || y < 0 || x >= MAP_WIDTH || y >= MAP_HEIGHT) return false;
    return layout[y][x] == 4;
}

int Map::eatPoint(int x, int y) {
    int value = layout[y][x];
    if (value == 2 || value == 3) {
        layout[y][x] = 0;
        return (value == 2) ? 10 : 50;
    }
    return 0;
}

int Map::getTile(int x, int y) const {
    if (x < 0 || y < 0 || x >= MAP_WIDTH || y >= MAP_HEIGHT) return 1;
    return layout[y][x];
}