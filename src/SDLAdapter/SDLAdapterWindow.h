#pragma once

#include <SDL3/SDL_render.h>

namespace asdf {

const auto setColor = SDL_SetRenderDrawColor;

class SDLAdapterWindow {
  public:
    SDL_Window* window;
    SDL_Renderer* renderer;

    SDLAdapterWindow(const char* title, int w, int h);
    ~SDLAdapterWindow();
    SDLAdapterWindow(const SDLAdapterWindow&) = delete;
    SDLAdapterWindow& operator=(SDLAdapterWindow&) = delete;

    int getRefreshRate();
};

}
