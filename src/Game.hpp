#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Hud.hpp"
#include "Level.hpp"

//окно, управление и отрисовка игрового поля
class Game {
public:
    explicit Game(const std::string& assetsDir);
    bool ready() const { return ready_; }
    void run();

private:
    void handleKey(sf::Keyboard::Key key);
    void loadLevel(int number);
    void render();
    void drawField();

    static constexpr int TileSize = 56;
    static constexpr int FieldSize = TileSize * 10;   //поле до 10x10 клеток
    static constexpr int PanelWidth = 290;

    sf::RenderWindow window_;
    Hud hud_;
    Level level_;
    int levelIndex_ = 0;
    sf::Clock clock_;
    float finishTime_ = -1.f;   //-1, пока уровень не завершён
    bool ready_ = false;
};
