#include <fmt/core.h>
#include <filesystem>
#include "Game.hpp"
int main(int, char* argv[]) {
    //Ищем папку assets рядом с исполняемым файлом
    const auto exeDir = std::filesystem::absolute(argv[0]).parent_path();
    Game game((exeDir / "assets").string());

    if (!game.ready()) {
        fmt::print(stderr, "Не удалось загрузить шрифты из папки assets/fonts\n");
        return 1;
    }
    game.run();
    return 0;
}
