#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;


class Map {
public:
    Map();
    void draw(RenderWindow& window);
    bool isWall(int x, int y) const;
    bool isGhostBox(int x, int y) const;
    int eatPoint(int x, int y);
    int getTile(int x, int y) const;

private:
    vector<vector<int>> layout;
    RectangleShape wallShape;
    RectangleShape boxShape;

    
    Texture cherryTexture;
};