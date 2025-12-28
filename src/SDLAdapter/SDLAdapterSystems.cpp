#include "SDLAdapterSystems.h"

#include <iostream>

#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>

#include <Global/Exceptions.h>

namespace asdf {

int init_sdl_systems() {
    // INIT SDL
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        std::cout << "SDL could not initialize. SDL_Error: " << SDL_GetError() << '\n';
        return 0;
    }

    // INIT SDL_MIX
    auto mixerDevice = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (mixerDevice) {
        std::cout << "SDL_mixer could not be initialized. SDL_Mix_Error: "
                  << SDL_GetError() << '\n';
        return 0;
    }

    // INIT SDL_TTF
    if (!TTF_Init()) {
        std::cout << "SDL_ttf could not be initialized. SDL_TTF_Error: " << SDL_GetError()
                  << '\n';
        return 0;
    }

    std::cout << "Libraries successfully initialized" << '\n';
    return 1;
}

void quit_sdl_systems() {
    TTF_Quit();
    SDL_Quit();
}

SDLAdapterSystems::SDLAdapterSystems() {
    int success = init_sdl_systems();
    if (!success) {
        quit_sdl_systems();
        throw game_init_exception();
    }
}

SDLAdapterSystems::~SDLAdapterSystems() {
    if (font) {
        TTF_CloseFont(font);
    }
    quit_sdl_systems();
}

}
