#pragma once

#include <SDL3/SDL_events.h>

namespace asdf {

class Input {
  public:
    void resetKeymap() {}
    void update() {}
    void handleKeyboard(const SDL_Event& e) {}

    Input() {}
};

}
