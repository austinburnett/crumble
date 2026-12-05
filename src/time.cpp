#include <cassert>
#include <chrono>

#include "time.hpp"

// TODO: Fix the type casting issues in this module.

void Timer::start()
{
    assert( hasTimerStarted == false );

    // TODO: Check for type casting issues here.
    begin_ = std::chrono::steady_clock::now();
    hasTimerStarted = true;
}

void Timer::stop()
{
    assert( hasTimerStarted == true );

    hasTimerStarted = false;

    // TODO: Check for type casting issues here.
    end_ = std::chrono::steady_clock::now();
    prevElapsedTime_mSec = (end_ - begin_);
}

float Timer::getElapsedTime_mSec()
{
    // TODO: Fix the type casting issue here.
    return std::chrono::duration_cast<std::chrono::milliseconds>(end_ - begin_).count();
}

float Timer::getPrevElapsedTime_mSec()
{
    // TODO: Fix the type casting issue here.
    return prevElapsedTime_mSec.count();
}
