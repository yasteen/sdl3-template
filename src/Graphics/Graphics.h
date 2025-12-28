#pragma once

#include <SDLAdapter/SDLAdapterResource.h>
#include <SDLAdapter/SDLAdapterWindow.h>
#include <Util/Math.h>

#include <string>

namespace asdf {

class Graphics {
  public:
    const SDLAdapterWindow& window;
    TTF_Font* defaultFont;

    void rawFillRect(const SDL_FRect* rect);
    void rawDrawRect(const SDL_FRect* rect);
    void rawDrawImage(const Texture& texture, const SDL_FRect* src,
                      const SDL_FRect* rect);
    void rawRenderText(const std::string& text, const SDL_FRect* rect,
                       SDL_Color c = {.r = 0, .g = 0, .b = 0});

    Graphics(const SDLAdapterWindow& window);
};

}
