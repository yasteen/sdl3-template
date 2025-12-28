#pragma once

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>

namespace asdf {

class SDLAdapterSystems {
  public:
    TTF_Font* font;
    SDLAdapterSystems();
    ~SDLAdapterSystems();
    SDLAdapterSystems(const SDLAdapterSystems&) = delete;
    SDLAdapterSystems operator=(SDLAdapterSystems&) = delete;
};

}
