#include "Hud.hpp"

#include <fmt/format.h>

namespace {

struct HealthStyle {
    const char* file;
    const char* title;
    sf::Color color;
};

// порядок совпадает с enum HealthState
const HealthStyle styles[4] = {
    {"health_good.ttf", "Бодрый", sf::Color(110, 220, 120)},
    {"health_tired.ttf", "Устал", sf::Color(240, 220, 90)},
    {"health_hurt.ttf", "Ранен", sf::Color(255, 150, 60)},
    {"health_critical.ttf", "На грани!", sf::Color(255, 80, 80)},
};

sf::String fromUtf8(const std::string& s) {
    return sf::String::fromUtf8(s.begin(), s.end());
}

}

HealthState healthState(int health) {
    if (health > 75) return HealthState::Good;
    if (health > 50) return HealthState::Tired;
    if (health > 25) return HealthState::Hurt;
    return HealthState::Critical;
}

bool Hud::loadFonts(const std::string& fontDir) {
    if (!ui_.loadFromFile(fontDir + "/ui.ttf")) return false;
    for (std::size_t i = 0; i < healthFonts_.size(); ++i)
        if (!healthFonts_[i].loadFromFile(fmt::format("{}/{}", fontDir, styles[i].file)))
            return false;
    return true;
}

void Hud::text(sf::RenderTarget& target, const sf::Font& font,
               const std::string& utf8, unsigned size, sf::Color color,
               sf::Vector2f position) const {
    sf::Text t(fromUtf8(utf8), font, size);
    t.setFillColor(color);
    t.setPosition(position);
    target.draw(t);
}

void Hud::draw(sf::RenderTarget& target, const Level& level, int levelNumber,
               int levelCount, float seconds, float left) const {
    const sf::Color white(235, 235, 235);
    const sf::Color gray(150, 150, 165);
    float y = 20.f;

    text(target, ui_, fmt::format("Уровень {} из {}", levelNumber, levelCount), 22, white, {left, y});
    y += 30.f;
    text(target, ui_, level.name(), 18, gray, {left, y});
    y += 45.f;

    // здоровье: шрифт и цвет зависят от состояния
    const auto state = static_cast<std::size_t>(healthState(level.health()));
    const HealthStyle& style = styles[state];
    text(target, healthFonts_[state], style.title, 34, style.color, {left, y});
    y += 46.f;
    text(target, healthFonts_[state],
         fmt::format("HP {:>3}/{}", level.health(), Level::MaxHealth), 24, style.color, {left, y});
    y += 36.f;

    sf::RectangleShape back({240.f, 14.f});
    back.setPosition(left, y);
    back.setFillColor(sf::Color(60, 60, 72));
    target.draw(back);
    sf::RectangleShape bar({240.f * level.health() / Level::MaxHealth, 14.f});
    bar.setPosition(left, y);
    bar.setFillColor(style.color);
    target.draw(bar);
    y += 34.f;

    // статистика: разные форматы вывода fmt
    const int pushes = level.yellowPushes() + level.redPushes();
    const double pushShare = level.moves() > 0 ? 100.0 * pushes / level.moves() : 0.0;
    const int total = static_cast<int>(seconds);

    const std::string stats = fmt::format(
        "{:<14}{:>6}\n"
        "{:<14}{:>6}\n"
        "{:<14}{:>6}\n"
        "{:<14}{:>5.1f}%\n"
        "{:<14}{:>6}\n"
        "{:<14} {:02}:{:02}\n",
        "Шаги:", level.moves(),
        "Жёлтые:", level.yellowPushes(),
        "Красные:", level.redPushes(),
        "Доля толчков:", pushShare,
        "На местах:", fmt::format("{}/{}", level.boxesOnGoals(), level.boxesTotal()),
        "Время:", total / 60, total % 60);
    // шрифт (как у состояния "Ранен") выравнивает столбцы
    text(target, healthFonts_[2], stats, 17, white, {left, y});
    y += 150.f;

    text(target, ui_,
         fmt::format("Красный ящик: -{} HP\n\n"
                     "Стрелки / WASD: ходить\n"
                     "Z: отменить ход\n"
                     "R: заново\n"
                     "Esc: выход", level.redPushCost()),
         15, gray, {left, y});
}

void Hud::drawMessage(sf::RenderTarget& target, const std::string& title,
                      const std::string& hint, sf::Vector2f area) const {
    sf::RectangleShape shade(area);
    shade.setFillColor(sf::Color(0, 0, 0, 175));
    target.draw(shade);

    auto centered = [&](const std::string& s, unsigned size, float y) {
        sf::Text t(fromUtf8(s), ui_, size);
        const sf::FloatRect b = t.getLocalBounds();
        t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
        t.setPosition(area.x / 2.f, y);
        target.draw(t);
    };
    centered(title, 34, area.y / 2.f - 30.f);
    centered(hint, 18, area.y / 2.f + 30.f);
}
