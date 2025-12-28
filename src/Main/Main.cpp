#include <iostream>

#include <Engine/Engine.h>
#include <Global/Exceptions.h>

int main(int argc, char* argv[]) {
    try {
        asdf::Engine& engine = asdf::Engine::getInstance();
        engine.start();
    } catch (asdf::game_init_exception& e) {
        std::cout << "Failed: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
