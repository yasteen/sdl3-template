#include "Engine.h"

#include <Global/GlobalConstants.h>
//#include <Global/GlobalTextures.h>
#include <SDLAdapter/SDLAdapterResource.h>
#include <Util/Timer.h>

#include <string>

namespace asdf {

#define UPDATE_RATE 60

void Engine::start() {
    // Keep track of time between each update
    util::Timer timer = util::Timer();
    timer.start();

    // FPS/UPS timer
    int fps_counted = 0, ups_counted = 0;
    int fps_display = 0, ups_display = 0;
    util::Timer fps_timer = util::Timer(), ups_timer = util::Timer();
    fps_timer.start();
    ups_timer.start();

    // Variables for limiting FPS
    int updateTimestep = 1000 / UPDATE_RATE;
    int updateAccumulator = 0;

    // LOOP
    SDL_Event e;
    running = true;
    while (running) {
        int startTicks = SDL_GetTicks();
        int frameTime = timer.restart();
        updateAccumulator += frameTime;

        while (updateAccumulator >= updateTimestep) {
            // Calculate UPS for display
            int ups_time = ups_timer.getTime();
            if (ups_time >= 1000) {
                ups_display = ups_counted;
                ups_counted = 0;
                ups_timer.restart(ups_time - 1000);
            }
            ups_counted++;

            // Event handling
            input.resetKeymap();
            while (SDL_PollEvent(&e)) {
                if (e.type == SDL_EVENT_QUIT) {
                    running = false;
                } else if (e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP) {
                    input.handleKeyboard(e);
                }
            }
            input.update();

            // UPDATE game
            game->update(updateTimestep / 1000.0f, input);

            updateAccumulator -= updateTimestep;
        }

        // Calculate FPS for display
        int fps_time = fps_timer.getTime();
        if (fps_time >= 1000) {
            fps_display = fps_counted;
            fps_counted = 0;
            fps_timer.restart(fps_time - 1000);
        }
        fps_counted++;
        {
            // setColor(window.renderer, 0x33, 0x33, 0x55, 0xFF);
            SDL_SetRenderDrawColor(window.renderer, 0x20, 0x16, 0x08, 0xFF);
            SDL_RenderClear(window.renderer);

            game->render(graphics);

            SDL_SetRenderDrawColor(window.renderer, 0x00, 0x00, 0x00, 0xFF);
            renderMetrics(fps_display, ups_display);

            SDL_RenderPresent(window.renderer);
        }

        int frameTicks = SDL_GetTicks() - startTicks;
        int windowRefreshMillis = 1000 / window.getRefreshRate();

        if (frameTicks < windowRefreshMillis) {
            SDL_Delay(windowRefreshMillis - frameTicks);
        }
    }
}

Engine::Engine()
    : running{false}, sdlSystems{SDLAdapterSystems()},
      window{SDLAdapterWindow("RPG", SCREEN_WIDTH, SCREEN_HEIGHT)},
      graphics{Graphics(window)} {
//    registerTextures(window, graphics);
    game = std::unique_ptr<Game>(new Game());
}

void Engine::renderMetrics(unsigned int fps, unsigned int ups) {
    std::string s = "fps: " + std::to_string(fps);
    SDL_Color textColor{.r = 0xEE, .g = 0xEE, .b = 0xEE, .a = 255};
    SDL_FRect rect = {.x = SCREEN_WIDTH - 70, .y = 0, .w = 60, .h = 25};
    graphics.rawRenderText(s, &rect, textColor);

    rect.y = 25;
    graphics.rawRenderText(s, &rect, textColor);
}

}
