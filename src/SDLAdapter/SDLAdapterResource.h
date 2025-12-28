#pragma once

#include <Util/Math.h>

#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3/SDL_render.h>

namespace asdf {

struct Texture {
  protected:
    Texture() {}

  public:
    SDL_Texture* texture;
    int w;
    int h;

    const util::Vec2F dim() const;

    Texture(SDL_Texture* texture, int w, int h) : texture{texture}, w{w}, h{h} {}
    ~Texture() {
        if (texture) {
            SDL_DestroyTexture(texture);
        }
    }
    Texture(const Texture&) = delete;
};

struct TextureImage : Texture {
  public:
    TextureImage(SDL_Renderer* renderer, const char* file);
};

struct TextureText : Texture {
  public:
    TextureText(SDL_Renderer* renderer, TTF_Font* font, const std::string text,
                SDL_Color color);
};

//MIX_Audio* load_effect_audio(const char* file);
//MIX_Audio* load_music_audio(const char* file);

}

