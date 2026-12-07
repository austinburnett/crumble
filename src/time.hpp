#ifndef TIME_H
#define TIME_H

#include <cassert>
#include <stdint.h>

#ifdef _WIN32
#include <Windows.h>
#endif // _WIN32

// This module contains windows-specific dependencies.
static_assert(_WIN32);

inline int64_t i64_DivRoundClosest(int64_t n, int64_t d)
{
    assert( d != 0 );

    // Both operands are positive.
    if ( n < 0 == d < 0)
    {
        return (n + ( d / 2 ) ) / d;
    }

    // One or more negative operands.
    else
    {
        return (n - ( d / 2) ) / d;
    }
}

inline int64_t getMonotonicTime_ticks(void)
{
    LARGE_INTEGER count_ticks;
    QueryPerformanceCounter(&count_ticks);

    return count_ticks.QuadPart;
}

inline int64_t nSecFromTicks(int64_t ticks)
{
    constexpr uint32_t nano = 1'000'000'000;

    // This value is 10 MHz on my machine.
    LARGE_INTEGER freq_Hz;
    QueryPerformanceFrequency(&freq_Hz);

    // We have the number of ticks per second and an amount
    // of ticks. We use these to convert from ticks to nSec.
    int64_t period_nSec = i64_DivRoundClosest(nano, freq_Hz.QuadPart);

    return ( ticks * period_nSec );
}

inline int64_t mSecFromTicks(int64_t ticks)
{
    // Returns 0 if the quantity of 10 MHz ticks is less than 1 mSec.
    return ( nSecFromTicks(ticks) / 1'000'000);
}

#endif
