#pragma once

#include <memory>

#include <SDLAdapter/SDLAdapterWindow.h>
#include <SDLAdapter/SDLAdapterSystems.h>

#include <Game/Game.h>
#include <Input/Input.h>

namespace asdf {

class Engine {
  public:
    bool running;
    SDLAdapterSystems sdlSystems;
    SDLAdapterWindow window;
    Graphics graphics;
    Input input;
    //
    std::unique_ptr<Game> game;
    
    static Engine& getInstance() {
        static Engine instance;
        return instance;
    }

    void start();

  private:
    Engine();
    void renderMetrics(unsigned int fps, unsigned int ups);
};

}
