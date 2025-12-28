#pragma once

namespace util {

class Timer {
  public:
    /** Stop timer and set everything to 0 */
    void reset();
    /** Start timer with t milliseconds already past */
    void start(int t);
    void start() { start(0); }

    /** Return elapsed time and reset the timer to t, without pausing */
    int restart(int t);
    int restart() { return restart(0); }

    /** Pause timer and return the elapsed time so far*/
    int pause();
    /** Resume timer */
    void unpause();

    /** Returns the elapsed time from pause() without actually pausing */
    int getTime();

    int getStartTime() { return start_time; }
    bool isStarted() { return started; }

  private:
    // The number of milliseconds from the start of the application until the start of
    // the timer. This is 0 when paused.
    int start_time;
    // The number of milliseconds since the previous pause time (or the start time if
    // there have been no pauses). This is 0 when not paused.
    int time_elapsed;
    int paused;
    int started;
};

}

