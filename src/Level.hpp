#pragma once
#include <string>
#include <vector>

// логика игры: здесь нет ни SFML, ни рисования, только правила сокобана

enum class Cell { Wall, Floor, YellowGoal, RedGoal };
enum class Box { None, Yellow, Red };

struct Point {
    int x = 0;
    int y = 0;
};

// описание уровня
// символы карты:  # стена, пробел пол, @ игрок,
//                 $ жёлтый ящик, * красный ящик,
//                 . место для жёлтого, , место для красного
struct LevelData {
    std::string name;
    int redPushCost;
    std::vector<std::string> map;
};

const std::vector<LevelData>& allLevels();

// что произошло в результате хода
enum class MoveResult { Blocked, Walked, PushedYellow, PushedRed };

class Level {
public:
    static constexpr int MaxHealth = 100;

    explicit Level(const LevelData& data);

    MoveResult move(int dx, int dy);
    bool undo();

    bool isWon() const;
    bool isDead() const { return state_.health <= 0; }

    int width() const { return width_; }
    int height() const { return height_; }
    Cell cell(int x, int y) const { return cells_[index(x, y)]; }
    Box box(int x, int y) const { return state_.boxes[index(x, y)]; }
    Point player() const { return state_.player; }

    int health() const { return state_.health; }
    int moves() const { return state_.moves; }
    int yellowPushes() const { return state_.yellowPushes; }
    int redPushes() const { return state_.redPushes; }
    int boxesTotal() const;
    int boxesOnGoals() const;

    const std::string& name() const { return name_; }
    int redPushCost() const { return redPushCost_; }

private:
    // все, что меняется во время игры, копия State = один шаг истории для отмены
    struct State {
        std::vector<Box> boxes;
        Point player;
        int health = MaxHealth;
        int moves = 0;
        int yellowPushes = 0;
        int redPushes = 0;
    };

    int index(int x, int y) const { return y * width_ + x; }
    bool inside(int x, int y) const {
        return x >= 0 && y >= 0 && x < width_ && y < height_;
    }
    bool onOwnGoal(int i) const;

    std::string name_;
    int redPushCost_;
    int width_ = 0;
    int height_ = 0;
    std::vector<Cell> cells_;
    State state_;
    std::vector<State> history_;
};
