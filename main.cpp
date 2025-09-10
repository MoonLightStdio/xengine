#include "./src/engine/core/game_app.h"
#include <spdlog/spdlog.h>
#include <iostream>
int main(int /* argc */, char* /* argv */[]) {
    // spdlog::set_level(spdlog::level::debug);
    std::cout<<"main"<<std::endl;
    engine::core::GameApp app;
    app.run();
    return 0;
}