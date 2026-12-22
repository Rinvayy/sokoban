#include "Game.hpp"
#include <fmt/core.h>

Game::Game(const std::string& assetsDir) : level_(allLevels().front()) {
    ready_ = hud_.loadFonts(assetsDir + "/fonts");
    if (!ready_) return;
    window_.create(sf::VideoMode(FieldSize + PanelWidth, FieldSize),
                   "Sokoban (SFML + fmt)", sf::Style::Titlebar | sf::Style::Close);
    window_.setFramerateLimit(60);
    window_.setKeyRepeatEnabled(false);
    loadLevel(0);
}

void Game::loadLevel(int number) {
    levelIndex_ = number;
    level_ = Level(allLevels()[number]);
    finishTime_ = -1.f;
    clock_.restart();
    fmt::print("Уровень {}: {}\n", number + 1, level_.name());
}

void Game::run() {
    while (window_.isOpen()) {
        sf::Event event;
        while (window_.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window_.close();
            if (event.type == sf::Event::KeyPressed) handleKey(event.key.code);
        }
        render();
    }
}

void Game::handleKey(sf::Keyboard::Key key) {
    using K = sf::Keyboard;

    if (key == K::Escape) { window_.close(); return; }
    if (key == K::R) { loadLevel(levelIndex_); return; }
    if (key == K::Z) {
        if (level_.undo()) finishTime_ = -1.f;
        return;
    }
    if (key == K::Enter && level_.isWon()) {
        const int count = static_cast<int>(allLevels().size());
        loadLevel((levelIndex_ + 1) % count);
        return;
    }

    MoveResult result = MoveResult::Blocked;
    if (key == K::Left || key == K::A) result = level_.move(-1, 0);
    else if (key == K::Right || key == K::D) result = level_.move(1, 0);
    else if (key == K::Up || key == K::W) result = level_.move(0, -1);
    else if (key == K::Down || key == K::S) result = level_.move(0, 1);

    if (result == MoveResult::PushedRed)
        fmt::print("Толчок красного ящика, здоровье: {}/{}\n",
                   level_.health(), Level::MaxHealth);

    if (result != MoveResult::Blocked && (level_.isWon() || level_.isDead())) {
        finishTime_ = clock_.getElapsedTime().asSeconds();
        fmt::print("{}: ходов {}, время {:.2f} с\n",
                   level_.isWon() ? "Победа" : "Поражение", level_.moves(), finishTime_);
    }
}

void Game::drawField() {
    //центрируем уровень в квадрате поля
    const float ox = (FieldSize - level_.width() * TileSize) / 2.f;
    const float oy = (FieldSize - level_.height() * TileSize) / 2.f;
    const sf::Color yellow(245, 200, 40);
    const sf::Color red(210, 55, 55);

    auto square = [&](float x, float y, float size, sf::Color fill) {
        sf::RectangleShape r({size, size});
        const float pad = (TileSize - size) / 2.f;
        r.setPosition(ox + x * TileSize + pad, oy + y * TileSize + pad);
        r.setFillColor(fill);
        window_.draw(r);
    };

    for (int y = 0; y < level_.height(); ++y) {
        for (int x = 0; x < level_.width(); ++x) {
            const Cell cell = level_.cell(x, y);
            square(x, y, TileSize - 2, cell == Cell::Wall ? sf::Color(95, 100, 125)
                                                          : sf::Color(48, 48, 60));

            //место для ящика: цветная рамка
            if (cell == Cell::YellowGoal || cell == Cell::RedGoal) {
                const sf::Color c = cell == Cell::YellowGoal ? yellow : red;
                square(x, y, 30, c);
                square(x, y, 20, sf::Color(48, 48, 60));
            }

            const Box box = level_.box(x, y);
            if (box != Box::None) {
                const sf::Color c = box == Box::Yellow ? yellow : red;
                const bool placed =
                    (box == Box::Yellow && cell == Cell::YellowGoal) ||
                    (box == Box::Red && cell == Cell::RedGoal);
                square(x, y, 46, placed ? sf::Color::White : sf::Color(30, 30, 30));
                square(x, y, 40, c);
                square(x, y, 22, sf::Color(c.r * 3 / 4, c.g * 3 / 4, c.b * 3 / 4));
            }
        }
    }

    //игрок: круг с двумя глазами
    const Point p = level_.player();
    const float cx = ox + (p.x + 0.5f) * TileSize;
    const float cy = oy + (p.y + 0.5f) * TileSize;
    auto circle = [&](float x, float y, float radius, sf::Color color) {
        sf::CircleShape c(radius);
        c.setOrigin(radius, radius);
        c.setPosition(x, y);
        c.setFillColor(color);
        window_.draw(c);
    };
    circle(cx, cy, 21.f, sf::Color(80, 170, 255));
    circle(cx - 7.f, cy - 5.f, 4.f, sf::Color::White);
    circle(cx + 7.f, cy - 5.f, 4.f, sf::Color::White);
}

void Game::render() {
    window_.clear(sf::Color(30, 30, 40));
    drawField();

    const float time = finishTime_ >= 0.f ? finishTime_ : clock_.getElapsedTime().asSeconds();
    const int count = static_cast<int>(allLevels().size());
    hud_.draw(window_, level_, levelIndex_ + 1, count, time, FieldSize + 20.f);
    const sf::Vector2f area(FieldSize, FieldSize);
    if (level_.isWon())
        hud_.drawMessage(window_, "Уровень пройден!",
                         levelIndex_ + 1 < count ? "Enter: следующий уровень"
                                                 : "Enter: начать сначала", area);
    else if (level_.isDead())
        hud_.drawMessage(window_, "Силы закончились",
                         "Z: отменить ход, R: заново", area);

    window_.display();
}
