#pragma once

#include <exception>

namespace asdf {

class game_init_exception : public std::exception {
  public:
    const char* what() const noexcept { return "Failed to initialize game"; }
};

}
