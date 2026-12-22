#include "Level.hpp"

#include <algorithm>

const std::vector<LevelData>& allLevels() {
    static const std::vector<LevelData> levels = {
        {"Разминка", 15, {
            "########",
            "#      #",
            "# .$@  #",
            "#      #",
            "# ,*   #",
            "#      #",
            "########",
        }},
        {"Склад", 15, {
            "#########",
            "#   #   #",
            "# $   * #",
            "#  .#,  #",
            "## ### ##",
            "#   @   #",
            "#  $ .  #",
            "#       #",
            "#########",
        }},
        {"Тяжёлый груз", 8, {
            "########",
            "#   #  #",
            "# * $  #",
            "#  ##  #",
            "# . @  #",
            "## *#, #",
            "#  ,   #",
            "########",
        }},
    };
    return levels;
}

Level::Level(const LevelData& data)
    : name_(data.name), redPushCost_(data.redPushCost) {
    height_ = static_cast<int>(data.map.size());
    for (const auto& row : data.map)
        width_ = std::max(width_, static_cast<int>(row.size()));

    cells_.assign(width_ * height_, Cell::Floor);
    state_.boxes.assign(width_ * height_, Box::None);

    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < static_cast<int>(data.map[y].size()); ++x) {
            const int i = index(x, y);
            switch (data.map[y][x]) {
                case '#': cells_[i] = Cell::Wall; break;
                case '.': cells_[i] = Cell::YellowGoal; break;
                case ',': cells_[i] = Cell::RedGoal; break;
                case '$': state_.boxes[i] = Box::Yellow; break;
                case '*': state_.boxes[i] = Box::Red; break;
                case '@': state_.player = {x, y}; break;
                default: break;
            }
        }
    }
}

MoveResult Level::move(int dx, int dy) {
    if (isDead() || isWon()) return MoveResult::Blocked;

    const Point next{state_.player.x + dx, state_.player.y + dy};
    if (!inside(next.x, next.y) || cell(next.x, next.y) == Cell::Wall)
        return MoveResult::Blocked;

    const Box pushed = box(next.x, next.y);
    const Point behind{next.x + dx, next.y + dy};

    // ящик можно толкнуть, только если за ним свободно
    if (pushed != Box::None &&
        (!inside(behind.x, behind.y) || cell(behind.x, behind.y) == Cell::Wall ||
         box(behind.x, behind.y) != Box::None))
        return MoveResult::Blocked;

    history_.push_back(state_);
    state_.player = next;
    ++state_.moves;

    if (pushed == Box::None) return MoveResult::Walked;

    state_.boxes[index(next.x, next.y)] = Box::None;
    state_.boxes[index(behind.x, behind.y)] = pushed;

    if (pushed == Box::Yellow) {
        ++state_.yellowPushes;
        return MoveResult::PushedYellow;
    }
    ++state_.redPushes;
    state_.health = std::max(0, state_.health - redPushCost_);
    return MoveResult::PushedRed;
}

bool Level::undo() {
    if (history_.empty()) return false;
    state_ = history_.back();
    history_.pop_back();
    return true;
}

bool Level::onOwnGoal(int i) const {
    return (state_.boxes[i] == Box::Yellow && cells_[i] == Cell::YellowGoal) ||
           (state_.boxes[i] == Box::Red && cells_[i] == Cell::RedGoal);
}

int Level::boxesTotal() const {
    return static_cast<int>(std::count_if(state_.boxes.begin(), state_.boxes.end(),
                                          [](Box b) { return b != Box::None; }));
}

int Level::boxesOnGoals() const {
    int count = 0;
    for (int i = 0; i < width_ * height_; ++i)
        if (onOwnGoal(i)) ++count;
    return count;
}

bool Level::isWon() const { return boxesOnGoals() == boxesTotal(); }
