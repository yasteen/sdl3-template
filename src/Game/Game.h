#pragma once

#include <Graphics/Graphics.h>
#include <Input/Input.h>

namespace asdf {

class Game {
  public:
    void render(Graphics& g) const {};
    void update(float delta, const Input& input) {};
};

}
