#include "Timer.h"

#include <SDL3/SDL_timer.h>

namespace util {

void Timer::reset() {
    start_time = 0;
    time_elapsed = 0;
    paused = 0;
    started = 0;
}

void Timer::start(int t) {
    reset();

    started = 1;
    start_time = SDL_GetTicks() - t;
}

int Timer::restart(int t) {
    int elapsed = 0;
    if (started)
        elapsed += paused ? time_elapsed : time_elapsed + SDL_GetTicks() - start_time;

    start(t);
    return elapsed;
}

int Timer::pause() {
    if (started && !paused) {
        paused = 1;
        time_elapsed += SDL_GetTicks() - start_time;
    }
    return time_elapsed;
}

void Timer::unpause() {
    if (started && paused) {
        paused = 0;
        start_time = SDL_GetTicks();
    }
}

int Timer::getTime() {
    if (started) {
        if (paused) {
            return time_elapsed;
        }

        // If running
        return time_elapsed + SDL_GetTicks() - start_time;
    }
    return 0;
}

}

