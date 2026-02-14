#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Menu {
public:
    Menu(sf::Font& font);
    void draw(sf::RenderWindow& window);
    int update(const sf::Event& event); // возвращает 0 = игра, 1 = выход
private:
    sf::Text title;
    std::vector<sf::Text> buttons;
    int selectedIndex;
};
#pragma once
