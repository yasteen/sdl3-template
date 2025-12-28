#include "SDLAdapterResource.h"

#include <iostream>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>

namespace asdf {

const util::Vec2F Texture::dim() const { return util::Vec2F{(float)w, (float)h}; }

TextureImage::TextureImage(SDL_Renderer* renderer, const char* file) {
    SDL_Surface* loadedSurface = IMG_Load(file);
    if (loadedSurface == NULL) {
        std::cout << "Unable to load image " << file
                  << ". SDL_IMG_Error: " << SDL_GetError() << '\n';
        return;
    }

    texture = SDL_CreateTextureFromSurface(renderer, loadedSurface);
    w = loadedSurface->w;
    h = loadedSurface->h;
    SDL_DestroySurface(loadedSurface);
    if (texture == NULL) {
        std::cout << "Unable to create texture from " << file
                  << ". SDL_Error: " << SDL_GetError() << '\n';
    }
}

TextureText::TextureText(SDL_Renderer* renderer, TTF_Font* font, const std::string text,
                         SDL_Color color) {
    SDL_Surface* textSurface =
        TTF_RenderText_Solid(font, text.c_str(), text.length(), color);
    if (textSurface == NULL) {
        std::cout << "Unable to render text surface. SDL_TTF_Error: " << SDL_GetError()
                  << '\n';
        return;
    }

    texture = SDL_CreateTextureFromSurface(renderer, textSurface);
    w = textSurface->w;
    h = textSurface->h;
    SDL_DestroySurface(textSurface);
    if (texture == NULL) {
        std::cout << "Unable to create texture from rendered text. SDL_Error: "
                  << SDL_GetError() << '\n';
    }
}

// MIX_Audio* load_effect_audio(const char* file) {
//     MIX_Audio* audio = MIX_LoadAudio(file);
//     if (audio == NULL) {
//         std::cout << "Unable to load audio effect " << file
//                   << ". SDL_Mix_Error: " << SDL_GetError() << '\n';
//     }
//     return audio;
// }
//
// MIX_Audio* load_music_audio(const char* file) {
//     MIX_Audio* audio = Mix_LoadMUS(file);
//     if (audio == NULL) {
//         std::cout << "Failed to load music audio " << file
//                   << ". SDL_Mix_Error: " << SDL_GetError() << '\n';
//     }
//     return audio;
// }

}
