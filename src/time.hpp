#ifndef TIME_H
#define TIME_H

#include <chrono>
#include <ratio>

// TODO: Fix the type casting issues in this module.

// Determines the amount of elapsed time that something takes.
class Timer
{
public:
    Timer() = default;
    
    // Start the timer.
    void start();

    // Stop the timer.
    void stop();

    // Returns the elapsed time between calls to stop and start.
    float getElapsedTime_mSec();

    // Returns the previously recorded elapsed time.
    float getPrevElapsedTime_mSec();

private:
    bool hasTimerStarted = 0;

    // TODO: Check for type casting issues here.
    std::chrono::time_point<std::chrono::steady_clock> begin_, end_;
    std::chrono::duration< float, std::milli > prevElapsedTime_mSec;
};

#endif
