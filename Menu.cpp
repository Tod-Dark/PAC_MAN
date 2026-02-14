#include "Menu.h"

Menu::Menu(sf::Font& font) : selectedIndex(0) {
    title.setFont(font);
    title.setString("PAC-MAN SFML");
    title.setCharacterSize(48);
    title.setFillColor(sf::Color::Yellow);
    title.setPosition(100, 50);

    std::vector<std::string> names = { "Start", "Quit" };
    for (int i = 0; i < names.size(); ++i) {
        sf::Text t;
        t.setFont(font);
        t.setString(names[i]);
        t.setCharacterSize(36);
        t.setFillColor(sf::Color::White);
        t.setPosition(150, 150 + i * 50);
        buttons.push_back(t);
    }
}

void Menu::draw(sf::RenderWindow& window) {
    window.draw(title);
    for (int i = 0; i < buttons.size(); ++i) {
        if (i == selectedIndex) buttons[i].setFillColor(sf::Color::Yellow);
        else buttons[i].setFillColor(sf::Color::White);
        window.draw(buttons[i]);
    }
}

int Menu::update(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up) selectedIndex = (selectedIndex + buttons.size() - 1) % buttons.size();
        if (event.key.code == sf::Keyboard::Down) selectedIndex = (selectedIndex + 1) % buttons.size();
        if (event.key.code == sf::Keyboard::Enter) return selectedIndex;
    }
    return -1;
}
