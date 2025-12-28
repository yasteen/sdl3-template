#include "SDLAdapterWindow.h"

#include <Global/Exceptions.h>
#include <iostream>

namespace asdf {

SDLAdapterWindow::SDLAdapterWindow(const char* title, int w, int h) {
    window = SDL_CreateWindow(title, w, h, 0);
    renderer = SDL_CreateRenderer(window, NULL);

    if (window == NULL || renderer == NULL) {
        if (window != NULL) {
            SDL_DestroyWindow(window);
        } else {
            std::cout << "Window could not be created.\n";
        }

        if (renderer != NULL) {
            SDL_DestroyRenderer(renderer);
        } else {
            std::cout << "Renderer could not be created.\n";
        }

        throw game_init_exception();
    }
}

SDLAdapterWindow::~SDLAdapterWindow() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}

int SDLAdapterWindow::getRefreshRate() {
    int displayIndex = SDL_GetDisplayForWindow(window);
    auto mode = SDL_GetCurrentDisplayMode(displayIndex);
    return mode->refresh_rate;
}

}
