#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <string>

#include "Level.hpp"

// панель статистики справа от поля, весь текст форматируется библиотекой fmt.

enum class HealthState { Good = 0, Tired, Hurt, Critical };

HealthState healthState(int health);

class Hud {
public:
    bool loadFonts(const std::string& fontDir);

    void draw(sf::RenderTarget& target, const Level& level, int levelNumber,
              int levelCount, float seconds, float left) const;

    // крупное сообщение поверх поля (победа / поражение)
    void drawMessage(sf::RenderTarget& target, const std::string& title,
                     const std::string& hint, sf::Vector2f area) const;

private:
    void text(sf::RenderTarget& target, const sf::Font& font,
              const std::string& utf8, unsigned size, sf::Color color,
              sf::Vector2f position) const;

    sf::Font ui_;
    std::array<sf::Font, 4> healthFonts_;
};
