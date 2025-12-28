#include "Graphics.h"

#include <Global/Exceptions.h>
#include <Global/GlobalConstants.h>

#include <iostream>

namespace asdf {

void Graphics::rawFillRect(const SDL_FRect* rect) {
    SDL_RenderFillRect(window.renderer, rect);
}

void Graphics::rawDrawRect(const SDL_FRect* rect) {
    SDL_RenderRect(window.renderer, rect);
}

void Graphics::rawDrawImage(const Texture& texture, const SDL_FRect* srcrect,
                            const SDL_FRect* rect) {
    SDL_RenderTexture(window.renderer, texture.texture, srcrect, rect);
}

void Graphics::rawRenderText(const std::string& text, const SDL_FRect* rect,
                             SDL_Color c) {
    TextureText texture{window.renderer, defaultFont, text.c_str(), c};
    rawDrawImage(texture, NULL, rect);
}

Graphics::Graphics(const SDLAdapterWindow& window) : window{window} {
    const char fontName[] = "/usr/share/fonts/Adwaita/AdwaitaMono-Bold.ttf";
    defaultFont = TTF_OpenFont(fontName, 20);
    if (defaultFont == NULL) {
        std::cout << "Font " << fontName << " could not be initialized.\n";
        throw game_init_exception();
    }
}

}
